#!/usr/bin/env python3
import glob
import os
import re
import subprocess
import sys

EXPECTED_SHA1 = "e5c94f578cf10b49636d4d2e8763aab2075ccab7"


def run(cmd):
    return subprocess.run(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )


def main():
    if len(sys.argv) < 2:
        print("Usage: python3 tools/check_unit.py <unit_name> [--func <name>] [--full]")
        sys.exit(1)

    unit = os.path.basename(sys.argv[1]).replace(".cpp", "")
    force_full = "--full" in sys.argv
    target_func = None
    if "--func" in sys.argv:
        idx = sys.argv.index("--func")
        if idx + 1 < len(sys.argv):
            target_func = sys.argv[idx + 1]

    obj_target = f"build/src/{unit}.cpp.o"
    src_file = f"src/{unit}.cpp"
    asm_dir = os.path.join("asm", "nonmatchings", unit)

    res = run(["make", obj_target])
    if res.returncode != 0:
        print(f"[COMPILE ERROR] {obj_target}")
        print(res.stdout[-3000:])
        sys.exit(1)

    s_files = sorted(glob.glob(os.path.join(asm_dir, "*.s")))
    all_funcs = []
    for sf in s_files:
        with open(sf, "r", errors="replace") as f:
            for line in f:
                m = re.match(r"^glabel\s+([A-Za-z0-9_]+)", line.strip())
                if m and not m.group(1).startswith("L"):
                    all_funcs.append(m.group(1))
                    break

    stubbed = set()
    if os.path.exists(src_file):
        with open(src_file, "r", errors="replace") as f:
            content = f.read()
        for m in re.finditer(r"INCLUDE_ASM\([^,]+,\s*([A-Za-z0-9_]+)\s*\)", content):
            stubbed.add(m.group(1))

    if target_func:
        cpp_funcs = [target_func]
    else:
        cpp_funcs = [fn for fn in all_funcs if fn not in stubbed]

    if not cpp_funcs:
        print(f"No active C++ functions in {src_file} yet ({len(stubbed)} stubs).")
        sys.exit(0)

    py = ".venv/bin/python" if os.path.exists(".venv/bin/python") else "python3"
    matched = []
    failed = []

    for fn in cpp_funcs:
        d = run([
            py,
            "tools/asm-differ/diff.py",
            "-mo",
            "--no-pager",
            "--format",
            "plain",
            fn,
        ])
        out = d.stdout
        if re.search(r"CURRENT \(0\)", out):
            matched.append(fn)
        else:
            failed.append((fn, out))

    label = f"{unit} ({target_func})" if target_func else unit
    print(
        f"=== {label}: {len(matched)}/{len(cpp_funcs)} C++ functions matched "
        f"({len(stubbed)} stubs remaining) ==="
    )
    for fn in matched:
        print(f"  [MATCH] {fn}")
    for fn, out in failed:
        print(f"  [DIFF]  {fn}")
        lines = out.splitlines()
        print("\n".join(lines[:65]))
        if len(lines) > 65:
            print(f"  ... ({len(lines) - 65} more diff lines truncated) ...")
        print("-" * 60)

    if (not target_func and not failed) or force_full:
        print("\nRunning full binary build & SHA1 verification...")
        chk = run([
            "bash",
            "-c",
            "make -j$(nproc) && make check && sha1sum build/SLUS_215.90.bin",
        ])
        print(chk.stdout.strip())
        if chk.returncode != 0 or EXPECTED_SHA1 not in chk.stdout:
            print("[ERROR] Binary verification failed!")
            sys.exit(1)
        print("[OK] Full binary SHA1 verified!")


if __name__ == "__main__":
    main()
