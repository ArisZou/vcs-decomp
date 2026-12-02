#!/usr/bin/env python3
import os, re, sys, glob

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 tools/dump_unit.py <unit_name>")
        sys.exit(1)

    unit = os.path.basename(sys.argv[1]).replace(".cpp", "")
    asm_dir = os.path.join("asm", "nonmatchings", unit)
    src_file = os.path.join("src", f"{unit}.cpp")

    s_files = sorted(glob.glob(os.path.join(asm_dir, "*.s")))
    funcs = []
    for sf in s_files:
        with open(sf, "r", errors="replace") as f:
            for line in f:
                m = re.match(r"^glabel\s+([A-Za-z0-9_]+)", line.strip())
                if m and not m.group(1).startswith("L"):
                    funcs.append((m.group(1), sf))
                    break

    stubbed = set()
    if os.path.exists(src_file):
        with open(src_file, "r", errors="replace") as f:
            content = f.read()
        for m in re.finditer(r"INCLUDE_ASM\([^,]+,\s*([A-Za-z0-9_]+)\s*\)", content):
            stubbed.add(m.group(1))

    print(f"=== UNIT: {unit} ({len(funcs)} functions, {len(stubbed)} still INCLUDE_ASM) ===")
    for fn, sf in funcs:
        status = "STUB" if fn in stubbed else "CPP "
        print(f"  [{status}] {fn}  ({sf})")

    func_names = {fn for fn, _ in funcs}
    func_addrs = {fn.split("_")[-1].lower() for fn in func_names if "_" in fn}

    strings_path = os.path.join("ghidra_dump", "strings.txt")
    if os.path.exists(strings_path) and func_names:
        print("\n=== REFERENCED STRINGS ===")
        with open(strings_path, "r", errors="replace") as f:
            for line in f:
                low = line.lower()
                if any(fn.lower() in low for fn in func_names) or any(ad in low for ad in func_addrs):
                    print(" ", line.rstrip())

    decomp_path = os.path.join("ghidra_dump", "decompiled.c")
    if os.path.exists(decomp_path) and func_names:
        print("\n=== GHIDRA PSEUDOCODE ===")
        with open(decomp_path, "r", errors="replace") as f:
            lines = f.readlines()

        sig_re = re.compile(r"\b(" + "|".join(re.escape(fn) for fn in func_names) + r")\s*\(")
        i = 0
        n = len(lines)
        while i < n:
            if sig_re.search(lines[i]) and not lines[i].lstrip().startswith("//"):
                start = max(0, i - 2)
                depth = 0
                started = False
                end = i
                for j in range(i, min(n, i + 600)):
                    depth += lines[j].count("{") - lines[j].count("}")
                    if "{" in lines[j]:
                        started = True
                    end = j
                    if started and depth <= 0:
                        break
                print("".join(lines[start:end + 1]))
                print("-" * 60)
                i = end + 1
            else:
                i += 1

if __name__ == "__main__":
    main()

