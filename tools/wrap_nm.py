#!/usr/bin/env python3
"""Wrap named C++ functions in a source file with #ifdef NON_MATCHING / INCLUDE_ASM.
Usage: wrap_nm.py <src.cpp> <unit> <func> [<func> ...]
"""
import re
import sys

path, unit, *funcs = sys.argv[1:]
src = open(path).read()
for fn in funcs:
    m = re.search(r'^(?!#)[A-Za-z_][^\n;]*\b' + re.escape(fn) + r'\([^\n]*\{\n', src, re.M)
    if not m:
        print(f"[skip] {fn}: not found as active definition")
        continue
    # skip if already wrapped
    pre = src[:m.start()].rstrip().split("\n")[-1]
    if pre.strip() == "#ifdef NON_MATCHING":
        print(f"[skip] {fn}: already wrapped")
        continue
    end = src.index("\n}\n", m.end() - 1) + 3
    body = src[m.start():end]
    new = (f"#ifdef NON_MATCHING\n{body}#else\n"
           f'INCLUDE_ASM("asm/nonmatchings/{unit}", {fn});\n#endif\n')
    src = src[:m.start()] + new + src[end:]
    print(f"[wrap] {fn}")
open(path, "w").write(src)
