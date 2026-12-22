#!/usr/bin/env python3
import argparse
import re
from collections import Counter, defaultdict
from pathlib import Path

SYM_RE = re.compile(r"\b(D_[0-9A-Fa-f]{8}|FUN_[0-9A-Fa-f]{8})\b")
ALIAS_RE = re.compile(
    r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\]|\([^)]*\))?\s*__asm__\s*\(\s*\"(D_[0-9A-Fa-f]{8}|FUN_[0-9A-Fa-f]{8})\"\s*\)"
)
STRIP_RE = re.compile(
    r"//[^\n]*|/\*.*?\*/|INCLUDE_ASM\s*\([^)]*\)|__asm__\s*\([^)]*\)",
    re.DOTALL,
)
EXTS = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp"}


def scan(paths: list[Path], raw: bool):
    refs = Counter()
    files = defaultdict(set)
    aliases = defaultdict(set)

    for root in paths:
        if not root.exists():
            continue
        for p in root.rglob("*"):
            if p.suffix not in EXTS or not p.is_file():
                continue
            text = p.read_text(errors="ignore")
            for name, sym in ALIAS_RE.findall(text):
                aliases[sym].add(name)
            cleaned = text if raw else STRIP_RE.sub(" ", text)
            for sym in SYM_RE.findall(cleaned):
                refs[sym] += 1
                files[sym].add(str(p))

    return refs, files, aliases


def print_table(title: str, syms: list[str], refs, files, aliases, top: int, by_refs: bool):
    key = (lambda s: (refs[s], len(files[s]))) if by_refs else (lambda s: (len(files[s]), refs[s]))
    ranked = sorted(syms, key=key, reverse=True)[:top]
    total_refs = sum(refs[s] for s in syms)

    print(f"\n=== {title} ({len(syms)} unique, {total_refs} total refs) ===")
    print(f"{'Rank':<5} {'Symbol':<14} {'Files':>5} {'Refs':>6}  Existing alias(es)")
    print("-" * 56)
    for i, sym in enumerate(ranked, 1):
        alias_str = ", ".join(sorted(aliases[sym])) if aliases[sym] else "-"
        print(f"{i:<5} {sym:<14} {len(files[sym]):>5} {refs[sym]:>6}  {alias_str}")


def main():
    ap = argparse.ArgumentParser(description="Rank most-referenced unnamed D_ and FUN_ symbols.")
    ap.add_argument("paths", nargs="*", default=["src", "include"], help="Directories to scan (default: src include)")
    ap.add_argument("-n", "--top", type=int, default=25, help="Rows per table (default: 25)")
    ap.add_argument("--by-refs", action="store_true", help="Sort by total refs instead of unique file count")
    ap.add_argument("--raw", action="store_true", help="Include comments, INCLUDE_ASM, and __asm__ aliases")
    args = ap.parse_args()

    refs, files, aliases = scan([Path(p) for p in args.paths], args.raw)
    d_syms = [s for s in refs if s.startswith("D_")]
    fun_syms = [s for s in refs if s.startswith("FUN_")]

    print_table("Unnamed Globals (D_*)", d_syms, refs, files, aliases, args.top, args.by_refs)
    print_table("Unnamed Functions (FUN_*)", fun_syms, refs, files, aliases, args.top, args.by_refs)


if __name__ == "__main__":
    main()
