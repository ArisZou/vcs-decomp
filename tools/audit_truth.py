#!/usr/bin/env python3
"""Brutally honest source-code quality auditor for vcs-decomp."""

import argparse
import re
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

# Hard defects: a single hit marks the entire function DIRTY.
HARD_PATTERNS = {
    "raw_sym": re.compile(r"\b(?:FUN|DAT|D|LAB|func)_[0-9A-Fa-f]{6,8}\b"),
    "ghidra_local": re.compile(
        r"\b(?:[uifpcblsd]Var\d+|p+[uifpcblsd]Var\d+|auStack_?\w+|"
        r"local_[0-9A-Fa-f]+|param_\d+|in_[A-Za-z0-9_]+|extraout_\w+|"
        r"unaff_\w+|CONCAT\d+|SUB\d+|ZEXT\d+|SEXT\d+|CARRY\d+|SBORROW\d+)\b"
    ),
    "raw_offset": re.compile(
        r"(?:\*\s*\([^)]+\*\)\s*\([^)]*[+-]\s*0x[0-9A-Fa-f]+|"
        r"\(\s*(?:const\s+)?(?:u8|s8|char|unsigned\s+char)\s*\*\s*\)\s*[A-Za-z_]\w*\s*[+-]\s*0x[0-9A-Fa-f]+)"
    ),
    "synthetic_alias": re.compile(
        r"\b(?:[A-Za-z][A-Za-z0-9]*(?:Fn|Func|Str|Dat|Var|Unk|Sub|Lbl)_[0-9A-Fa-f]{6,8}|"
        r"g[A-Z][A-Za-z0-9]*_[0-9A-Fa-f]{6,8})\b"
    ),
    "goto_stmt": re.compile(r"\bgoto\s+[A-Za-z_]\w*\s*;"),
}

# Soft smells: tracked separately; any hit fails GOLD/IDIOMATIC status.
SOFT_PATTERNS = {
    "unk_field": re.compile(
        r"\b(?:m_[a-z]?[Uu]nk\w*|unk_[0-9A-Fa-f]+|field_[0-9A-Fa-f]+|"
        r"m_pad\w*|m_[nbpfus][0-9A-Fa-f]{2,}\b|m_bFlag\d+|m_nFlags\d+_\d+)\b"
    ),
    "void_self": re.compile(
        r"\bvoid\s*\*\s*self\b|\bu8\s*\*\s*\w+\s*=\s*\(\s*u8\s*\*\s*\)\s*self\b"
    ),
    "stub_struct": re.compile(r"\bstruct\s+[A-Za-z_]\w*Stub\b"),
    "magic_rw": re.compile(r"\bRwRenderStateSet\s*\(\s*\d+"),
}

INCLUDE_ASM_RE = re.compile(
    r'\bINCLUDE_ASM\s*\(\s*"[^"]*"\s*,\s*([A-Za-z_]\w*)\s*\)'
)
IFDEF_NM_RE = re.compile(r"^\s*#\s*(?:ifdef\s+NON_MATCHING|if\s+defined\s*\(\s*NON_MATCHING\s*\))")
IF_ANY_RE = re.compile(r"^\s*#\s*if(?:def|ndef)?\b")
ELSE_RE = re.compile(r"^\s*#\s*else\b")
ENDIF_RE = re.compile(r"^\s*#\s*endif\b")
PP_RE = re.compile(r"^\s*#")
TRIVIAL_LINE_RE = re.compile(
    r"^\s*(?:[{}();,]+|else\s*\{?|\}\s*else\s*\{?|do\s*\{?|return\s*;|break\s*;|continue\s*;|"
    r"extern\s*\"C\"\s*\{?|__asm__\s*\(.*\)\s*;)\s*$"
)
EXTERN_DECL_RE = re.compile(r"^\s*extern\b.*(?:\;|\{\s*)$")
PROTO_RE = re.compile(
    r"^\s*(?:static\s+|inline\s+|virtual\s+|extern\s+|const\s+)*"
    r"[A-Za-z_][\w:<>*&\s]*\b[A-Za-z_]\w*\s*\([^;{}]*\)\s*(?:const\s*)?(?:__asm__\s*\([^)]*\)\s*)?;\s*$"
)
CONTROL_KW_RE = re.compile(r"^(?:if|for|while|switch|catch|else|do|namespace|struct|class|union|enum)\b")
FUNC_NAME_RE = re.compile(r"([A-Za-z_~][A-Za-z0-9_:~]*)\s*\([^()]*\)\s*(?:const|volatile|override|final|noexcept|\s)*$")


@dataclass
class FuncReport:
    name: str
    line: int
    is_non_matching: bool
    hard: Counter = field(default_factory=Counter)
    soft: Counter = field(default_factory=Counter)
    stmts: int = 0
    clean_stmts: int = 0
    nm_id: int | None = None
    else_nm_id: int | None = None

    @property
    def is_hard_clean(self) -> bool:
        return sum(self.hard.values()) == 0

    @property
    def is_gold(self) -> bool:
        return (not self.is_non_matching) and self.is_hard_clean and sum(self.soft.values()) == 0


@dataclass
class FileReport:
    path: Path
    is_excluded: bool
    non_comment_lines: int = 0
    extern_decl_lines: int = 0
    standalone_asm: list[str] = field(default_factory=list)
    nm_fallback_asm: int = 0
    funcs: list[FuncReport] = field(default_factory=list)
    hard_hits: Counter = field(default_factory=Counter)
    soft_hits: Counter = field(default_factory=Counter)
    stmts: int = 0
    clean_stmts: int = 0

    def score(self) -> float:
        total_f = len(self.funcs) + len(self.standalone_asm)
        if total_f == 0 and self.stmts == 0:
            return 100.0
        if total_f == 0:
            return 100.0 * (self.clean_stmts / self.stmts)
        hc = sum(1 for f in self.funcs if f.is_hard_clean)
        mc = sum(1 for f in self.funcs if f.is_hard_clean and not f.is_non_matching)
        gold = sum(1 for f in self.funcs if f.is_gold)
        stmt_ratio = (self.clean_stmts / self.stmts) if self.stmts else 0.0
        return 100.0 * (
            0.35 * (hc / total_f)
            + 0.25 * (gold / total_f)
            + 0.20 * (mc / total_f)
            + 0.20 * stmt_ratio
        )


def strip_comments_and_strings(text: str) -> str:
    """Replace comments and string/char literals with spaces, preserving newlines."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        nxt = text[i + 1] if i + 1 < n else ""
        if c == "/" and nxt == "/":
            while i < n and text[i] != "\n":
                out.append(" ")
                i += 1
        elif c == "/" and nxt == "*":
            out.append("  ")
            i += 2
            while i < n:
                if text[i] == "*" and i + 1 < n and text[i + 1] == "/":
                    out.append("  ")
                    i += 2
                    break
                out.append("\n" if text[i] == "\n" else " ")
                i += 1
        elif c in ('"', "'"):
            quote = c
            out.append(" ")
            i += 1
            while i < n:
                if text[i] == "\\" and i + 1 < n:
                    out.append("  ")
                    i += 2
                elif text[i] == quote:
                    out.append(" ")
                    i += 1
                    break
                else:
                    out.append("\n" if text[i] == "\n" else " ")
                    i += 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def is_excluded_file(p: Path) -> bool:
    name = p.name.lower()
    if name.startswith("misc_"):
        return True
    parts = [x.lower() for x in p.parts]
    if "lua" in parts:
        return True
    lua_files = {
        "lapi.c", "lauxlib.c", "lbaselib.c", "lcode.c", "ldblib.c", "ldebug.c",
        "ldo.c", "ldump.c", "lfunc.c", "lgc.c", "linit.c", "liolib.c", "llex.c",
        "lmathlib.c", "lmem.c", "loadlib.c", "lobject.c", "lopcodes.c", "loslib.c",
        "lparser.c", "lstate.c", "lstring.c", "lstrlib.c", "ltable.c", "ltablib.c",
        "ltm.c", "lundump.c", "lvm.c", "lzio.c", "lua.c",
    }
    return name in lua_files or name.replace(".cpp", ".c") in lua_files


def analyze_file(path: Path) -> FileReport:
    raw_text = path.read_text(errors="ignore")
    clean_text = strip_comments_and_strings(raw_text)
    raw_lines = raw_text.splitlines()
    clean_lines = clean_text.splitlines()
    if len(clean_lines) < len(raw_lines):
        clean_lines.extend([""] * (len(raw_lines) - len(clean_lines)))

    rep = FileReport(path=path, is_excluded=is_excluded_file(path))

    # Track preprocessor state for #ifdef NON_MATCHING
    pp_stack: list[tuple[bool, bool, int | None]] = []  # (is_nm_block, in_else, nm_id)
    next_nm_id = 1
    depth = 0
    extern_c_depths: set[int] = set()
    header_buf = ""
    cur_func: FuncReport | None = None
    cur_func_depth = -1

    for lineno, (raw, cln) in enumerate(zip(raw_lines, clean_lines), start=1):
        stripped = cln.strip()
        if stripped:
            rep.non_comment_lines += 1

        # Preprocessor tracking
        if IFDEF_NM_RE.match(raw):
            pp_stack.append((True, False, next_nm_id))
            next_nm_id += 1
            continue
        if IF_ANY_RE.match(raw):
            pp_stack.append((False, False, None))
            continue
        if ELSE_RE.match(raw):
            if pp_stack:
                is_nm, _, nid = pp_stack[-1]
                pp_stack[-1] = (is_nm, True, nid)
            continue
        if ENDIF_RE.match(raw):
            if pp_stack:
                pp_stack.pop()
            continue

        active_nm_id = next((nid for is_nm, in_else, nid in reversed(pp_stack) if is_nm and not in_else), None)
        active_else_nm_id = next((nid for is_nm, in_else, nid in reversed(pp_stack) if is_nm and in_else), None)
        in_nm = active_nm_id is not None
        in_nm_else = active_else_nm_id is not None

        # INCLUDE_ASM tracking (on raw line)
        m_asm = INCLUDE_ASM_RE.search(raw)
        if m_asm:
            if in_nm_else:
                rep.nm_fallback_asm += 1
            else:
                rep.standalone_asm.append(m_asm.group(1))
            continue

        if PP_RE.match(raw):
            continue

        # Extern / prototype boilerplate (outside function bodies)
        if cur_func is None:
            if EXTERN_DECL_RE.match(raw) or (PROTO_RE.match(raw) and "=" not in cln):
                rep.extern_decl_lines += 1

        # Scan braces/semicolons to detect function boundaries
        line_started_func = False
        for ch in cln:
            if ch == "{":
                depth += 1
                hdr = " ".join(header_buf.split())
                if re.search(r'\bextern\s*$', hdr) or (re.search(r'\bextern\s+"C"\s*$', raw.split("{")[0])):
                    extern_c_depths.add(depth)
                    header_buf = ""
                elif cur_func is None and (depth - 1 == 0 or (depth - 1) in extern_c_depths):
                    # Strip constructor initializer list if present
                    hdr_check = hdr.split(":")[0].strip() if " : " in hdr else hdr
                    # Remove trailing __attribute__ / __asm__
                    hdr_check = re.sub(r"__(?:attribute|asm)__\s*\(.*\)\s*$", "", hdr_check).strip()
                    if (
                        hdr_check.endswith(")")
                        and "=" not in hdr_check.split("(")[0]
                        and not CONTROL_KW_RE.match(hdr_check)
                    ):
                        nm_match = FUNC_NAME_RE.search(hdr_check)
                        fname = nm_match.group(1) if nm_match else f"anon_{lineno}"
                        cur_func = FuncReport(
                            name=fname, line=lineno, is_non_matching=in_nm,
                            nm_id=active_nm_id, else_nm_id=active_else_nm_id,
                        )
                        for k in ("raw_sym", "synthetic_alias"):
                            if HARD_PATTERNS[k].search(fname):
                                cur_func.hard[k] += 1
                                rep.hard_hits[k] += 1
                        if SOFT_PATTERNS["void_self"].search(hdr_check):
                            cur_func.soft["void_self"] += 1
                            rep.soft_hits["void_self"] += 1
                        cur_func_depth = depth
                        line_started_func = True
                    header_buf = ""
                else:
                    header_buf = ""
            elif ch == "}":
                if cur_func is not None and depth == cur_func_depth:
                    rep.funcs.append(cur_func)
                    cur_func = None
                    cur_func_depth = -1
                extern_c_depths.discard(depth)
                depth = max(0, depth - 1)
                header_buf = ""
            elif ch == ";":
                if cur_func is None:
                    header_buf = ""
            else:
                if cur_func is None:
                    header_buf += ch

        # Count substantive statements and defects
        if stripped and not TRIVIAL_LINE_RE.match(raw) and not (
            cur_func is None and (EXTERN_DECL_RE.match(raw) or PROTO_RE.match(raw))
        ):
            # Also skip lone function header line ending in '{'
            if not (line_started_func and stripped.endswith("{")):
                line_hard = False
                for k, pat in HARD_PATTERNS.items():
                    hits = len(pat.findall(cln))
                    if hits:
                        line_hard = True
                        rep.hard_hits[k] += hits
                        if cur_func is not None:
                            cur_func.hard[k] += hits
                for k, pat in SOFT_PATTERNS.items():
                    hits = len(pat.findall(cln))
                    if hits:
                        rep.soft_hits[k] += hits
                        if cur_func is not None:
                            cur_func.soft[k] += hits

                rep.stmts += 1
                if not line_hard:
                    rep.clean_stmts += 1
                if cur_func is not None:
                    cur_func.stmts += 1
                    if not line_hard:
                        cur_func.clean_stmts += 1

    # Flush unclosed function if any (e.g. preprocessor mismatch)
    if cur_func is not None:
        rep.funcs.append(cur_func)

    # Drop #ifdef NON_MATCHING functions whose #else branch defines real C++ functions
    matched_else_ids = {f.else_nm_id for f in rep.funcs if f.else_nm_id is not None}
    if matched_else_ids:
        kept = []
        for f in rep.funcs:
            if f.nm_id in matched_else_ids:
                rep.stmts = max(0, rep.stmts - f.stmts)
                rep.clean_stmts = max(0, rep.clean_stmts - f.clean_stmts)
                for k, v in f.hard.items():
                    rep.hard_hits[k] = max(0, rep.hard_hits[k] - v)
                    if rep.hard_hits[k] == 0:
                        del rep.hard_hits[k]
                for k, v in f.soft.items():
                    rep.soft_hits[k] = max(0, rep.soft_hits[k] - v)
                    if rep.soft_hits[k] == 0:
                        del rep.soft_hits[k]
                continue
            kept.append(f)
        rep.funcs = kept

    return rep


def summarize(title: str, reports: list[FileReport]) -> None:
    total_files = len(reports)
    if total_files == 0:
        print(f"\n=== {title}: 0 files ===")
        return

    all_funcs = [f for r in reports for f in r.funcs]
    standalone = sum(len(r.standalone_asm) for r in reports)
    nm_fallbacks = sum(r.nm_fallback_asm for r in reports)
    total_funcs = len(all_funcs) + standalone

    matched = [f for f in all_funcs if not f.is_non_matching]
    nm = [f for f in all_funcs if f.is_non_matching]
    matched_clean = sum(1 for f in matched if f.is_hard_clean)
    nm_clean = sum(1 for f in nm if f.is_hard_clean)
    hard_clean = matched_clean + nm_clean
    gold = sum(1 for f in all_funcs if f.is_gold)

    stmts = sum(r.stmts for r in reports)
    clean_stmts = sum(r.clean_stmts for r in reports)
    non_comment = sum(r.non_comment_lines for r in reports)
    ext_lines = sum(r.extern_decl_lines for r in reports)

    files_no_asm = sum(1 for r in reports if len(r.standalone_asm) == 0)
    files_clean_logic = sum(
        1 for r in reports if len(r.standalone_asm) == 0 and all(f.is_hard_clean for f in r.funcs) and sum(r.hard_hits.values()) == 0
    )
    files_clean_matched = sum(
        1 for r in reports
        if len(r.standalone_asm) == 0
        and all(f.is_hard_clean and not f.is_non_matching for f in r.funcs)
        and sum(r.hard_hits.values()) == 0
    )

    def pct(a: int, b: int) -> str:
        return f"{(100.0 * a / b):6.2f}%" if b else "   N/A "

    composite = 0.0
    if total_funcs and stmts:
        composite = 100.0 * (
            0.35 * (hard_clean / total_funcs)
            + 0.25 * (gold / total_funcs)
            + 0.20 * (matched_clean / total_funcs)
            + 0.20 * (clean_stmts / stmts)
        )

    hard_tot = Counter()
    soft_tot = Counter()
    for r in reports:
        hard_tot.update(r.hard_hits)
        soft_tot.update(r.soft_hits)

    print(f"\n==================== {title} ({total_files} files) ====================")
    print(f"  ULTIMATE TRUTH SCORE:          {composite:6.2f}%   (composite)")
    print(f"  ------------------------------------------------------------------")
    print(f"  Logic written (funcs):         {pct(len(all_funcs), total_funcs)}   ({len(all_funcs):,} / {total_funcs:,})")
    print(f"  Hard-clean funcs (all):        {pct(hard_clean, total_funcs)}   ({hard_clean:,} / {total_funcs:,})")
    print(f"  Matched & hard-clean funcs:    {pct(matched_clean, total_funcs)}   ({matched_clean:,} / {total_funcs:,})")
    print(f"  Gold / idiomatic funcs:        {pct(gold, total_funcs)}   ({gold:,} / {total_funcs:,})")
    print(f"  ------------------------------------------------------------------")
    print(f"  Matched funcs:                 {len(matched):,} ({matched_clean:,} clean, {len(matched) - matched_clean:,} dirty)")
    print(f"  NON_MATCHING funcs:            {len(nm):,} ({nm_clean:,} clean, {len(nm) - nm_clean:,} dirty) | {nm_fallbacks:,} ASM fallbacks")
    print(f"  Standalone INCLUDE_ASM:        {standalone:,}")
    print(f"  ------------------------------------------------------------------")
    print(f"  Clean substantive stmts:       {pct(clean_stmts, stmts)}   ({clean_stmts:,} / {stmts:,} written C++ stmts)")
    print(f"  extern/proto boilerplate:      {ext_lines:,} lines ({pct(ext_lines, non_comment).strip()} of non-comment lines)")
    print(f"  Files 0 standalone ASM:        {files_no_asm:,} / {total_files:,} ({pct(files_no_asm, total_files).strip()})")
    print(f"  Files 100% hard-clean (logic): {files_clean_logic:,} / {total_files:,} ({pct(files_clean_logic, total_files).strip()})")
    print(f"  Files 100% clean & matched:    {files_clean_matched:,} / {total_files:,} ({pct(files_clean_matched, total_files).strip()})")
    print(f"  Hard defect hits:              {dict(hard_tot)}")
    print(f"  Soft smell hits:               {dict(soft_tot)}")


def main() -> None:
    ap = argparse.ArgumentParser(description="Honest source code quality audit")
    ap.add_argument("paths", nargs="*", default=["src"], help="Directories or files to scan")
    ap.add_argument("--top", type=int, default=15, help="Show N dirtiest files")
    ap.add_argument("--file", type=str, help="Inspect one file function-by-function")
    args = ap.parse_args()

    if args.file:
        p = Path(args.file)
        r = analyze_file(p)
        summarize(str(p), [r])
        print(f"\n  Function breakdown ({len(r.funcs)} written, {len(r.standalone_asm)} standalone ASM):")
        for f in r.funcs:
            tag = "GOLD" if f.is_gold else ("CLEAN" if f.is_hard_clean else "DIRTY")
            kind = "NM" if f.is_non_matching else "OK"
            issues = {**f.hard, **({f"~{k}": v for k, v in f.soft.items()})}
            print(f"    L{f.line:<4d} [{kind}][{tag:<5s}] {f.name:42s} ({f.clean_stmts}/{f.stmts} stmts) {issues or ''}")
        for sym in r.standalone_asm:
            print(f"    [ASM ] {sym}")
        return

    files: list[Path] = []
    for raw in args.paths:
        p = Path(raw)
        if p.is_file():
            files.append(p)
        elif p.is_dir():
            files.extend(sorted(x for x in p.rglob("*") if x.suffix in (".cpp", ".c")))

    reports = [analyze_file(f) for f in files]
    core = [r for r in reports if not r.is_excluded]
    excl = [r for r in reports if r.is_excluded]

    summarize("CORE GTA ONLY", core)
    summarize("REPO-WIDE (src/)", reports)
    if excl:
        print(f"\n  (Excluded from Core GTA: {len(excl)} Lua/misc_* files)")

    if args.top > 0 and core:
        ranked = [r for r in core if (len(r.funcs) + len(r.standalone_asm)) >= 3]
        ranked.sort(key=lambda r: r.score())
        print(f"\n=== Dirtiest {args.top} Core GTA Files (min 3 funcs) ===")
        print(f"  {'File':34s} {'Score':>7s} {'Funcs':>6s} {'Clean':>6s} {'Gold':>5s} {'ASM':>5s} {'Stmts%':>7s}")
        for r in ranked[: args.top]:
            tf = len(r.funcs) + len(r.standalone_asm)
            hc = sum(1 for f in r.funcs if f.is_hard_clean)
            g = sum(1 for f in r.funcs if f.is_gold)
            sp = (100.0 * r.clean_stmts / r.stmts) if r.stmts else 0.0
            print(f"  {str(r.path):34s} {r.score():6.2f}% {tf:6d} {hc:6d} {g:5d} {len(r.standalone_asm):5d} {sp:6.1f}%")


if __name__ == "__main__":
    main()
