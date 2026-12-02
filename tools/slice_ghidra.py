#!/usr/bin/env python3
import sys
import pathlib
import re

if len(sys.argv) != 2:
    print("Usage: python3 tools/slice_ghidra.py <unit>")
    sys.exit(1)

unit = sys.argv[1]
asm_dir = pathlib.Path("asm/nonmatchings") / unit
ghidra_file = pathlib.Path("ghidra_dump/decompiled.c")
out_file = pathlib.Path("tmp") / f"{unit}_ghidra.c"

if not asm_dir.exists():
    print(f"Error: {asm_dir} not found. Run `make split` first.")
    sys.exit(1)

targets = {p.stem.lower() for p in asm_dir.glob("*.s")}
addr_re = re.compile(r"([0-9a-f]{8})$", re.IGNORECASE)
target_addrs = {m.group(1).lower(): t for t in targets if (m := addr_re.search(t))}
header_re = re.compile(r"^//\s*===\s*(\S+)(?:\s*@\s*([0-9a-f]+))?", re.IGNORECASE)

matched = []
capturing = False
found_targets = set()

with ghidra_file.open("r", encoding="utf-8", errors="replace") as f:
    for line in f:
        m = header_re.match(line)
        if m:
            sym = m.group(1).lower()
            addr = m.group(2).lower().zfill(8) if m.group(2) else None
            if sym in targets:
                capturing = True
                found_targets.add(sym)
            elif addr and addr in target_addrs:
                capturing = True
                found_targets.add(target_addrs[addr])
            else:
                capturing = False
        if capturing:
            matched.append(line)

out_file.parent.mkdir(parents=True, exist_ok=True)
out_file.write_text("".join(matched), encoding="utf-8")

missing = sorted(targets - found_targets)
print(f"Wrote {out_file} ({len(found_targets)}/{len(targets)} functions matched)")
if missing:
    print(f"Missing in Ghidra dump ({len(missing)}): {', '.join(missing[:10])}")
