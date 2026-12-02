#!/usr/bin/env python3
"""Post-splat patcher for SLUS_215.90.ld to pin .sbss and .bss addresses."""

from pathlib import Path
import sys

LD_PATH = Path(__file__).resolve().parent.parent / "SLUS_215.90.ld"

SBSS_ADDR = "0x004CD100"
BSS_ADDR = "0x004CD700"


def main() -> int:
    text = LD_PATH.read_text()
    lines = text.splitlines(keepends=True)
    new_lines: list[str] = []
    changed = False

    for line in lines:
        stripped = line.strip()
        indent = line[: len(line) - len(line.lstrip())]

        if stripped.startswith(".main_bss (NOLOAD)"):
            line = line.replace(".main_bss (NOLOAD)", f".main_bss {SBSS_ADDR} (NOLOAD)", 1)
            changed = True
        elif stripped == "main_BSS_START = .;":
            pin_stmt = f". = {BSS_ADDR} - {SBSS_ADDR};"
            if not (new_lines and new_lines[-1].strip() == pin_stmt):
                new_lines.append(f"{indent}{pin_stmt}\n")
                changed = True

        new_lines.append(line)

    if changed:
        LD_PATH.write_text("".join(new_lines))
        print(f"Patched {LD_PATH.name} with .sbss/.bss origin pins.")
    else:
        print(f"{LD_PATH.name} already has .sbss/.bss origin pins.")

    labels_path = Path(__file__).resolve().parent.parent / "include" / "labels.inc"
    if labels_path.exists():
        ltext = labels_path.read_text()
        if ".macro jlabel label, visibility=local" in ltext:
            labels_path.write_text(
                ltext.replace(".macro jlabel label, visibility=local", ".macro jlabel label, visibility=global", 1)
            )
            print("Patched include/labels.inc: jlabel visibility=global.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
