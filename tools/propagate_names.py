#!/usr/bin/env python3
import argparse
import re
from collections import defaultdict
from pathlib import Path

ALIAS_RE = re.compile(
    r'\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]|\([^;]*\))?\s*__asm__\("((?:FUN|D|DAT|func)_[0-9A-Fa-f]{6,8})"\)'
)
RAW_RE = re.compile(r'\b((?:FUN|D|DAT|func)_[0-9A-Fa-f]{6,8})\b')
SKIP_LINE_TOKENS = ("__asm__", "INCLUDE_ASM(")

# Rough guard for C/C++ declarations without initializers or bodies
DECL_START_RE = re.compile(
    r"^\s*(?:extern(?:\s+\"C\")?\s+)?(?:static\s+)?(?:const\s+)?"
    r"(?:void|bool|char|short|int|long|float|double|u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|[A-Za-z_]\w*)"
    r"[\s\*&]+"
)
FUNC_DEF_RE = re.compile(r"\)\s*(?:const\s*)?\{\s*$")
CONTROL_RE = re.compile(r"\b(?:if|for|while|switch|return|else|case|sizeof)\b")

def collect_aliases(roots):
    names = defaultdict(set)
    for root in roots:
        for p in sorted(root.rglob("*")):
            if p.suffix not in (".cpp", ".c", ".h"):
                continue
            for line in p.read_text(errors="ignore").splitlines():
                for new, old in ALIAS_RE.findall(line):
                    if new != old:
                        names[old].add(new)
    unambig = {old: next(iter(news)) for old, news in names.items() if len(news) == 1}
    conflicts = {old: sorted(news) for old, news in names.items() if len(news) > 1}
    return unambig, conflicts

def is_safe_decl(line: str, old: str) -> bool:
    stripped = line.strip()
    if not stripped.endswith(";") or "=" in stripped or CONTROL_RE.search(stripped):
        return False
    if stripped.startswith("//") or stripped.startswith("/*"):
        return False
    if not DECL_START_RE.match(line):
        return False
    # Must look like declaring `old` itself, not calling `old`
    return bool(re.search(rf"[\s\*&]{old}\s*(?:\[[^\]]*\]|\([^;]*\))?\s*;$", line))

def collect_header_symbols():
    syms = set()
    for h in Path("include").rglob("*.h"):
        t = h.read_text(errors="ignore")
        syms.update(re.findall(r"\b[A-Za-z_]\w*\b", t))
    return syms

def transform_file(p: Path, unambig: dict[str, str], header_syms: set[str]):
    orig = p.read_text(errors="ignore")
    file_syms = set(re.findall(r"\b[A-Za-z_]\w*\b", orig))
    out = []
    replacements = 0
    skipped_defs = 0

    for line in orig.splitlines(keepends=True):
        if any(tok in line for tok in SKIP_LINE_TOKENS):
            out.append(line)
            continue
        stripped = line.lstrip()
        if stripped.startswith("//") or stripped.startswith("*"):
            out.append(line)
            continue

        matches = RAW_RE.findall(line)
        if not matches:
            out.append(line)
            continue

        new_line = line
        for old in dict.fromkeys(matches):
            if old not in unambig:
                continue
            new = unambig[old]

            # Avoid colliding with an existing symbol in this file or in include/*.h
            if new in file_syms or new in header_syms:
                continue

            # Skip function definitions to avoid breaking retail linkage
            if FUNC_DEF_RE.search(new_line) and re.search(rf"\b{old}\s*\(", new_line):
                skipped_defs += 1
                continue

            if is_safe_decl(new_line, old):
                new_line = re.sub(
                    rf"\b{old}\b([^;]*);",
                    rf'{new}\1 __asm__("{old}");',
                    new_line,
                    count=1,
                )
                replacements += 1
            else:
                new_line, n = re.subn(rf"\b{old}\b", new, new_line)
                replacements += n

        out.append(new_line)

    new_text = "".join(out)
    return (new_text != orig), new_text, replacements, skipped_defs

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true", help="Write changes to disk")
    ap.add_argument("--files", nargs="*", help="Limit to specific files")
    args = ap.parse_args()

    unambig, conflicts = collect_aliases([Path("src"), Path("include")])
    print(f"Unambiguous aliases: {len(unambig)} | Conflicts skipped: {len(conflicts)}")

    if args.files:
        targets = [Path(f) for f in args.files]
    else:
        targets = sorted(p for p in Path("src").rglob("*") if p.suffix in (".cpp", ".c"))

    total_files = 0
    total_reps = 0
    total_skipped_defs = 0

    header_syms = collect_header_symbols()
    for p in targets:
        changed, new_text, reps, skipped = transform_file(p, unambig, header_syms)
        total_skipped_defs += skipped
        if changed:
            total_files += 1
            total_reps += reps
            print(f"  {p}: {reps} replacements" + (f" ({skipped} defs skipped)" if skipped else ""))
            if args.apply:
                p.write_text(new_text)

    mode = "APPLIED" if args.apply else "DRY-RUN"
    print(f"[{mode}] {total_files} files, {total_reps} replacements, {total_skipped_defs} function defs skipped")

if __name__ == "__main__":
    main()
