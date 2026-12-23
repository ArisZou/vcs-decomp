#!/usr/bin/env python3
import argparse
import re
from dataclasses import dataclass
from pathlib import Path

EXTS = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp"}

BLOCK_COMMENT_RE = re.compile(r"/\*.*?\*/", re.DOTALL)
LINE_COMMENT_RE = re.compile(r"//[^\n]*")
ASM_STR_RE = re.compile(r"\b__asm__\s*\([^)]*\)")
INCLUDE_ASM_RE = re.compile(r"\bINCLUDE_ASM\s*\(")

GHIDRA_VAR_RE = re.compile(
    r"\b(?:"
    r"p{0,3}[uifdbclsw]Var\d+|"
    r"param_\d+|"
    r"local_[0-9A-Fa-f]+|"
    r"auStack_[0-9A-Fa-f]+|"
    r"unaff_[A-Za-z0-9_]+|"
    r"extraout_[A-Za-z0-9_]+|"
    r"in_(?:[avts]\d|f\d+|ra|sp|gp|fp|zero|lo|hi|stack_[0-9A-Fa-f]+|register_[0-9A-Fa-f]+)|"
    r"undefined\d*"
    r")\b"
)
RAW_OFFSET_RE = re.compile(
    r"\b(?:field|unk)_[0-9A-Fa-f]+\b|\*\s*\([^)]+\*\s*\)\s*\("
)
RAW_SYM_RE = re.compile(r"\b(?:D|DAT|FUN|func|LAB)_[0-9A-Fa-f]{6,8}\b")
SYNTH_SYM_RE = re.compile(
    r"\b(?:[A-Za-z_]\w*Fn|g(?:[A-Z][A-Za-z0-9_]*)?)_[0-9A-Fa-f]{6,8}\b"
)

LUA_UNITS = {
    "lapi", "lauxlib", "lbaselib", "lcode", "ldblib", "ldebug", "ldo",
    "ldump", "lfunc", "lgc", "linit", "liolib", "llex", "lmathlib",
    "lmem", "loadlib", "lobject", "lopcodes", "loslib", "lparser",
    "lstate", "lstring", "lstrlib", "ltable", "ltablib", "ltm",
    "ltm_2", "lundump", "lvm", "lzio",
}


def is_excluded(path_str: str) -> bool:
    stem = Path(path_str).stem
    return stem in LUA_UNITS or stem.startswith("misc_")


@dataclass
class FileStats:
    path: str
    code_lines: int = 0
    extern_lines: int = 0
    t1_clean: int = 0
    t2_clean: int = 0
    t3_clean: int = 0
    asm_standalone: int = 0
    asm_fallback: int = 0
    raw_syms: int = 0
    synth_syms: int = 0

    def pct(self, val: int) -> float:
        return (val / self.code_lines * 100.0) if self.code_lines else 100.0


def analyze_file(path: Path) -> FileStats:
    st = FileStats(path=str(path))
    text = path.read_text(errors="ignore")
    # Preserve line count when stripping block comments.
    text = BLOCK_COMMENT_RE.sub(lambda m: "\n" * m.group(0).count("\n"), text)

    pp_stack: list[list] = []  # [is_non_matching, in_else]
    in_extern_block = False
    extern_depth = 0
    brace_depth = 0

    for raw_line in text.splitlines():
        line = LINE_COMMENT_RE.sub("", raw_line).strip()
        if not line:
            continue

        # Track #ifdef NON_MATCHING ... #else ... #endif
        if line.startswith("#"):
            if re.match(r"^#\s*if(?:n?def)?\b", line):
                pp_stack.append(["NON_MATCHING" in line, False])
            elif re.match(r"^#\s*else\b", line) and pp_stack:
                pp_stack[-1][1] = True
            elif re.match(r"^#\s*endif\b", line) and pp_stack:
                pp_stack.pop()
            continue

        if INCLUDE_ASM_RE.search(line):
            if any(is_nm and in_else for is_nm, in_else in pp_stack):
                st.asm_fallback += 1
            else:
                st.asm_standalone += 1
            continue

        # Track extern "C" { ... } boilerplate depth
        if re.match(r'^extern\s+"C"\s*\{', line):
            open_depth = brace_depth
            brace_depth += line.count("{") - line.count("}")
            if brace_depth > open_depth:
                in_extern_block = True
                extern_depth = open_depth
            st.extern_lines += 1
            continue

        no_braces = "{" not in line and "}" not in line
        is_extern_decl = False
        if in_extern_block and brace_depth == extern_depth + 1 and line.endswith(";") and no_braces:
            is_extern_decl = True
        elif line.startswith("extern ") and line.endswith(";") and no_braces:
            is_extern_decl = True
        elif brace_depth == 0 and "__asm__" in line and line.endswith(";") and no_braces and not line.startswith(("__asm__", "asm")):
            is_extern_decl = True

        brace_depth += line.count("{") - line.count("}")
        if in_extern_block and brace_depth <= extern_depth:
            in_extern_block = False

        if is_extern_decl:
            st.extern_lines += 1
            continue

        # Skip pure brace/punctuation lines from the denominator
        if not re.search(r"[A-Za-z0-9_]", line):
            continue

        st.code_lines += 1
        cleaned = ASM_STR_RE.sub(" ", line)

        has_var = bool(GHIDRA_VAR_RE.search(cleaned))
        has_off = bool(RAW_OFFSET_RE.search(cleaned))
        syms = RAW_SYM_RE.findall(cleaned)
        synths = SYNTH_SYM_RE.findall(cleaned)
        st.raw_syms += len(syms)
        st.synth_syms += len(synths)
        has_sym = bool(syms or synths)

        if not has_var:
            st.t1_clean += 1
            if not has_off:
                st.t2_clean += 1
                if not has_sym:
                    st.t3_clean += 1

    return st


def main():
    ap = argparse.ArgumentParser(description="Honest tiered cleanliness audit for C/C++ decomp.")
    ap.add_argument("paths", nargs="*", default=["src"], help="Directories to scan (default: src)")
    ap.add_argument("-n", "--top", type=int, default=20, help="Files to show per table (default: 20)")
    ap.add_argument("--all", action="store_true", help="Print all files instead of top/bottom N")
    ap.add_argument("--min-lines", type=int, default=20, help="Ignore tiny files in ranking (default: 20)")
    ap.add_argument("--core-only", action="store_true", help="Restrict file tables to Core GTA files only")
    args = ap.parse_args()

    stats: list[FileStats] = []
    for root in map(Path, args.paths):
        if not root.exists():
            continue
        for p in sorted(root.rglob("*")):
            if p.suffix in EXTS and p.is_file():
                stats.append(analyze_file(p))

    def print_summary(title: str, subset: list[FileStats]):
        tot = FileStats(path="TOTAL")
        for s in subset:
            tot.code_lines += s.code_lines
            tot.extern_lines += s.extern_lines
            tot.t1_clean += s.t1_clean
            tot.t2_clean += s.t2_clean
            tot.t3_clean += s.t3_clean
            tot.asm_standalone += s.asm_standalone
            tot.asm_fallback += s.asm_fallback
            tot.raw_syms += s.raw_syms
            tot.synth_syms += s.synth_syms
        fully_named_files = sum(
            1 for s in subset if s.code_lines > 0 and s.t3_clean == s.code_lines and s.asm_standalone == 0
        )
        no_asm_files = sum(1 for s in subset if s.asm_standalone == 0)
        print(f"\n=== {title} ({len(subset)} files, {tot.code_lines:,} code lines) ===")
        print(f"  Tier 1 — No Ghidra locals:     {tot.pct(tot.t1_clean):6.2f}%  ({tot.t1_clean:,} / {tot.code_lines:,})")
        print(f"  Tier 2 — + No raw offsets:     {tot.pct(tot.t2_clean):6.2f}%  ({tot.t2_clean:,} / {tot.code_lines:,})")
        print(f"  Tier 3 — + Fully named (real): {tot.pct(tot.t3_clean):6.2f}%  ({tot.t3_clean:,} / {tot.code_lines:,})")
        total_lines = tot.code_lines + tot.extern_lines
        ext_pct = (tot.extern_lines / total_lines * 100.0) if total_lines else 0.0
        print(f"  extern/decl boilerplate:       {tot.extern_lines:,} lines ({ext_pct:.1f}% of non-comment lines, excluded above)")
        print(f"  INCLUDE_ASM stubs:             {tot.asm_standalone:,} standalone | {tot.asm_fallback:,} NON_MATCHING fallbacks")
        print(f"  Raw D_/FUN_/LAB_ hits:         {tot.raw_syms:,} (+{tot.synth_syms:,} synthetic hex aliases)")
        print(f"  Files with 0 standalone ASM:   {no_asm_files} / {len(subset)}")
        print(f"  Files 100% Tier-3 clean:       {fully_named_files} / {len(subset)}")

    core_stats = [s for s in stats if not is_excluded(s.path)]
    excl_stats = [s for s in stats if is_excluded(s.path)]

    print_summary("Cleanliness Audit", stats)
    print_summary("Core GTA Only", core_stats)
    print_summary("Excluded (Lua/misc_*)", excl_stats)

    def show_table(title: str, rows: list[FileStats]):
        print(f"\n=== {title} ===")
        print(f"{'File':<34} {'Lines':>6} {'T1%':>6} {'T2%':>6} {'T3%':>6} {'ASM':>4} {'Syms':>6} {'Ext':>5}")
        print("-" * 80)
        for s in rows:
            print(
                f"{s.path:<34} {s.code_lines:>6} {s.pct(s.t1_clean):>5.1f}% "
                f"{s.pct(s.t2_clean):>5.1f}% {s.pct(s.t3_clean):>5.1f}% "
                f"{s.asm_standalone:>4} {s.raw_syms + s.synth_syms:>6} {s.extern_lines:>5}"
            )

    table_pool = core_stats if args.core_only else stats
    eligible = [s for s in table_pool if s.code_lines >= args.min_lines]
    by_dirty = sorted(eligible, key=lambda s: (s.pct(s.t3_clean), -(s.raw_syms + s.synth_syms)))

    if args.all:
        show_table("All Files (sorted by Tier 3%)", by_dirty)
    else:
        show_table(f"Dirtiest {args.top} Files (by Tier 3%, min {args.min_lines} lines)", by_dirty[:args.top])
        show_table(f"Cleanest {args.top} Files (by Tier 3%, min {args.min_lines} lines)", list(reversed(by_dirty[-args.top:])))


if __name__ == "__main__":
    main()
