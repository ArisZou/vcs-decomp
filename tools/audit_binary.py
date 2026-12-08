#!/usr/bin/env python3
"""
Audit .text byte breakdown for SLUS_215.90 from GNU ld .map and .ld files.

Categories:
  - matched_cpp     : C++ functions compiled from src/*.cpp (not INCLUDE_ASM)
  - unmatched_cpp   : INCLUDE_ASM functions inside split src/*.cpp units
  - unsplit_game    : Unsplit asm/main_*.s.o (and other non-SDK asm) game code
  - ps2_sdk_runtime : Sony PS2 SDK, crt0, libc, libm, libgcc (by path, symbol, or --sdk-start)
  - alignment_fill  : Linker *fill* padding between .text input sections
"""

import argparse
import json
import os
import re
import sys
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple

# --- Regexes for GNU ld (binutils / ee-ld) .map parsing ---
# Output section header starts at column 0: ".text           0x00100000   0x380500"
RE_OUT_SEC = re.compile(r"^(\.[A-Za-z0-9_.$]+)\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)")
# Single-line input section: " .text          0x00100100      0x450 build/src/clock.cpp.o"
RE_IN_SEC_ONE = re.compile(
    r"^\s+(\.[A-Za-z0-9_.$*]+)\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)\s+(.+?)\s*$"
)
# Wrapped input section line 1: " .gnu.linkonce.t.Foo"
RE_IN_SEC_WRAP1 = re.compile(r"^\s+(\.[A-Za-z0-9_.$]+)\s*$")
# Wrapped input section line 2: "                0x00100100      0x450 build/src/clock.cpp.o"
RE_IN_SEC_WRAP2 = re.compile(
    r"^\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)\s+(.+?)\s*$"
)
# Linker *fill* line: " *fill*         0x00100550        0x8 00"
RE_FILL = re.compile(r"^\s+\*fill\*\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)")
# Symbol line inside an input section: "                0x00100100                FUN_00100100"
RE_SYM = re.compile(r"^\s+(0x[0-9a-fA-F]+)\s+([A-Za-z0-9_.$:~<>(),*&\s]+?)\s*$")

# INCLUDE_ASM("asm/nonmatchings/unit", FUN_00123456);
RE_INCLUDE_ASM = re.compile(
    r'INCLUDE_ASM\s*\(\s*"[^"]+"\s*,\s*([A-Za-z0-9_]+)\s*\)'
)

# Linker script object reference: build/asm/main_00100000.s.o(.text)
RE_LD_OBJ = re.compile(r"([^\s(]+?\.o)\s*\(\s*\.text")

# Heuristics for Sony PS2 SDK / runtime libraries
SDK_PATH_TOKENS = (
    "sdk/", "/sdk", "libkernel", "libdma", "libvu0", "libpad", "libcdvd",
    "libsdr", "libgraph", "libpkt", "libmpeg", "libmc", "libmtap", "libdev",
    "libscf", "libipu", "libpc", "liblout", "libssyn", "libmsin", "libsd",
    "libc", "libm", "libgcc", "libstdc++", "crt0", "crti", "crtn",
    "ee/lib", "ps2sdk", 
    "main_001b4618", "main_003907e0", "main_001ce8e0",
    "main_002aabe0", "main_00181c58", "main_00368718", "lualibs",
)

SDK_SYM_PREFIXES = (
     "_sce", "Sif", "_Sif", "Dma", "_Dma", "FlushCache", "iFlushCache",
    "CreateThread", "DeleteThread", "StartThread", "ExitThread", "SleepThread",
    "WakeupThread", "CreateSema", "WaitSema", "SignalSema", "PollSema",
    "AddIntcHandler", "AddDmacHandler", "EnableIntc", "EnableDmac",
    "SetAlarm", "ReleaseAlarm", "LoadExecPS2", "Exit", "_exit",
    "__divdi3", "__moddi3", "__udivdi3", "__umoddi3", "__muldi3",
    "__ashldi3", "__ashrdi3", "__lshrdi3", "__fixdfdi", "__floatdidf",
    "__gcc_", "__builtin_", "__cxa_", "__eh_", "__throw",
    "_vfprintf", "_vsprintf", "_dtoa", "_malloc_r", "_free_r",
)

SDK_EXACT_SYMS = {
    "printf", "sprintf", "snprintf", "vsprintf", "vsnprintf", "sscanf",
    "memcpy", "memmove", "memset", "memcmp", "memchr",
    "strcpy", "strncpy", "strcat", "strncat", "strcmp", "strncmp", "strlen", "strchr", "strstr",
    "malloc", "calloc", "realloc", "free", "qsort", "bsearch", "atoi", "atof", "strtol",
    "sin", "cos", "tan", "sinf", "cosf", "tanf", "atan2", "atan2f", "sqrt", "sqrtf", "pow", "powf",
    "fopen", "fclose", "fread", "fwrite", "fseek", "ftell",
}


@dataclass
class InputSection:
    sec_name: str
    addr: int
    size: int
    obj_path: str
    symbols: List[Tuple[int, str]] = field(default_factory=list)


def is_sdk_path(obj_path: str) -> bool:
    p = obj_path.lower().replace("\\", "/")
    return any(tok in p for tok in SDK_PATH_TOKENS)


def is_sdk_symbol(sym: str) -> bool:
    s = sym.strip()
    if s in SDK_EXACT_SYMS:
        return True
    return any(s.startswith(pref) for pref in SDK_SYM_PREFIXES)


def collect_include_asms(src_dir: Path) -> Dict[str, Set[str]]:
    """Map unit stem (e.g. 'clock') -> set of INCLUDE_ASM function names."""
    unit_asms: Dict[str, Set[str]] = defaultdict(set)
    if not src_dir.exists():
        return unit_asms
    for path in src_dir.rglob("*"):
        if path.suffix in (".c", ".cpp", ".cc", ".cxx"):
            try:
                text = path.read_text(encoding="utf-8", errors="ignore")
            except OSError:
                continue
            matches = RE_INCLUDE_ASM.findall(text)
            if matches:
                unit_asms[path.stem].update(matches)
    return unit_asms


def parse_ld_text_order(ld_path: Path) -> List[str]:
    """Extract ordered list of .o paths referenced with (.text) in SLUS_215.90.ld."""
    if not ld_path.exists():
        return []
    objs: List[str] = []
    for line in ld_path.read_text(encoding="utf-8", errors="ignore").splitlines():
        m = RE_LD_OBJ.search(line)
        if m:
            objs.append(m.group(1))
    return objs


def is_text_input_sec(sec_name: str) -> bool:
    return (
        sec_name == ".text"
        or sec_name.startswith(".text.")
        or sec_name.startswith(".gnu.linkonce.t.")
    )


def parse_map_text(map_path: Path) -> Tuple[int, int, List[InputSection], int]:
    """
    Parse all .text-class input sections from a GNU ld / splat .map file,
    regardless of whether the parent output section is named '.text', 'main', etc.
    Returns: (text_vma, text_total_size, input_sections, fill_bytes)
    """
    in_map = False
    sections: List[InputSection] = []
    fill_bytes = 0
    pending_sec_name: Optional[str] = None
    current: Optional[InputSection] = None
    last_was_text = False

    with map_path.open("r", encoding="utf-8", errors="ignore") as f:
        for raw_line in f:
            line = raw_line.rstrip("\r\n")

            if not in_map:
                if "Linker script and memory map" in line:
                    in_map = True
                continue

            # Stop at non-alloc / debug / output trailer if present
            if line.startswith("OUTPUT(") or line.startswith("Cross Reference Table"):
                break

            # Column-0 output section header resets current input section
            if line and not line[0].isspace():
                current = None
                pending_sec_name = None
                last_was_text = False
                continue

            # Handle wrapped input section line 2
            if pending_sec_name is not None:
                m_w2 = RE_IN_SEC_WRAP2.match(line)
                if m_w2:
                    if is_text_input_sec(pending_sec_name):
                        addr = int(m_w2.group(1), 16)
                        size = int(m_w2.group(2), 16)
                        obj = m_w2.group(3).strip()
                        current = InputSection(pending_sec_name, addr, size, obj)
                        sections.append(current)
                        last_was_text = True
                    else:
                        current = None
                        last_was_text = False
                    pending_sec_name = None
                    continue
                pending_sec_name = None

            # Handle *fill* only when inside a run of .text input sections
            m_fill = RE_FILL.match(line)
            if m_fill:
                if last_was_text:
                    fill_bytes += int(m_fill.group(2), 16)
                current = None
                continue

            # Single-line input section
            m_one = RE_IN_SEC_ONE.match(line)
            if m_one:
                sec_name = m_one.group(1)
                if is_text_input_sec(sec_name):
                    addr = int(m_one.group(2), 16)
                    size = int(m_one.group(3), 16)
                    obj = m_one.group(4).strip()
                    current = InputSection(sec_name, addr, size, obj)
                    sections.append(current)
                    last_was_text = True
                else:
                    current = None
                    last_was_text = False
                continue

            # Wrapped input section line 1
            m_w1 = RE_IN_SEC_WRAP1.match(line)
            if m_w1:
                pending_sec_name = m_w1.group(1)
                continue

            # Symbol line inside current .text input section
            if current is not None:
                m_sym = RE_SYM.match(line)
                if m_sym:
                    sym_addr = int(m_sym.group(1), 16)
                    sym_name = m_sym.group(2).strip()
                    if "=" not in sym_name and not sym_name.startswith("0x"):
                        current.symbols.append((sym_addr, sym_name))

    if sections:
        text_vma = min(s.addr for s in sections)
        text_end = max(s.addr + s.size for s in sections)
        text_total = text_end - text_vma
    else:
        text_vma = 0
        text_total = 0

    return text_vma, text_total, sections, fill_bytes

def split_section_by_symbols(
    sec: InputSection,
) -> List[Tuple[int, int, List[str]]]:
    """
    Partition an InputSection's [addr, addr + size) into (start, byte_len, [sym_names])
    using the sorted unique symbol addresses inside it.
    """
    end = sec.addr + sec.size
    if not sec.symbols:
        return [(sec.addr, sec.size, [])]

    by_addr: Dict[int, List[str]] = defaultdict(list)
    for a, name in sec.symbols:
        if sec.addr <= a < end:
            by_addr[a].append(name)

    if not by_addr:
        return [(sec.addr, sec.size, [])]

    addrs = sorted(by_addr.keys())
    spans: List[Tuple[int, int, List[str]]] = []

    # Leading bytes before first symbol (if any)
    if addrs[0] > sec.addr:
        spans.append((sec.addr, addrs[0] - sec.addr, []))

    for i, a in enumerate(addrs):
        nxt = addrs[i + 1] if i + 1 < len(addrs) else end
        spans.append((a, nxt - a, by_addr[a]))

    return spans


def unit_stem_from_obj(obj_path: str) -> str:
    """'build/src/clock.cpp.o' -> 'clock'."""
    name = os.path.basename(obj_path)
    for suf in (".cpp.o", ".cc.o", ".cxx.o", ".c.o", ".s.o", ".o"):
        if name.endswith(suf):
            return name[: -len(suf)]
    return Path(name).stem


def is_src_cpp_obj(obj_path: str) -> bool:
    p = obj_path.replace("\\", "/")
    return "/src/" in p or p.startswith("src/") or p.endswith((".cpp.o", ".c.o", ".cc.o"))


def fmt_pct(part: int, whole: int) -> str:
    return f"{(100.0 * part / whole):6.2f}%" if whole else "  0.00%"


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Audit SLUS_215.90 .text byte breakdown from .map and .ld"
    )
    ap.add_argument("--map", default=str(Path(__file__).resolve().parent.parent / "build/SLUS_215.90.map"), help="Path to linker .map file")
    ap.add_argument("--ld", default=str(Path(__file__).resolve().parent.parent / "SLUS_215.90.ld"), help="Path to linker .ld script")
    ap.add_argument("--src", default=str(Path(__file__).resolve().parent.parent / "src"), help="Path to C/C++ src directory")
    ap.add_argument(
        "--sdk-start",
        type=lambda x: int(x, 0),
        default=None,
        help="Optional hex VMA where Sony PS2 SDK / runtime begins (e.g. 0x00410000)",
    )
    ap.add_argument(
        "--top-unsplit",
        type=int,
        default=20,
        help="Number of largest unsplit main_*.s chunks to display (default: 20)",
    )
    ap.add_argument("--units", action="store_true", help="Print per-unit C++ breakdown")
    ap.add_argument("--json", dest="json_out", action="store_true", help="Emit JSON summary")
    args = ap.parse_args()

    map_path = Path(args.map)
    ld_path = Path(args.ld)
    src_dir = Path(args.src)

    if not map_path.exists():
        print(f"Error: map file not found: {map_path}", file=sys.stderr)
        return 1

    text_vma, text_total, sections, fill_bytes = parse_map_text(map_path)
    include_asms = collect_include_asms(src_dir)
    ld_objs = parse_ld_text_order(ld_path)
    ld_obj_set = set(ld_objs)

    totals = {
        "matched_cpp": 0,
        "unmatched_cpp": 0,
        "unsplit_game": 0,
        "ps2_sdk_runtime": 0,
        "alignment_fill": fill_bytes,
    }
    counts = defaultdict(int)
    unit_stats: Dict[str, Dict[str, int]] = defaultdict(lambda: {"matched": 0, "unmatched": 0, "funcs": 0})
    unsplit_chunks: List[Dict] = []
    sdk_objs: List[Tuple[int, int, str]] = []
    map_objs: Set[str] = set()

    for sec in sections:
        if sec.size == 0:
            continue
        map_objs.add(sec.obj_path)
        spans = split_section_by_symbols(sec)

        # 1. Explicit SDK/runtime object or address >= --sdk-start
        if is_sdk_path(sec.obj_path) or (args.sdk_start is not None and sec.addr >= args.sdk_start):
            totals["ps2_sdk_runtime"] += sec.size
            counts["sdk_objs"] += 1
            sdk_objs.append((sec.addr, sec.size, sec.obj_path))
            continue

        # 2. Split C/C++ unit from src/
        if is_src_cpp_obj(sec.obj_path):
            stem = unit_stem_from_obj(sec.obj_path)
            nm_set = include_asms.get(stem, set())
            counts["cpp_objs"] += 1
            for start, length, syms in spans:
                unit_stats[stem]["funcs"] += 1
                if any(s in nm_set or s.endswith(".NON_MATCHING") for s in syms):
                    totals["unmatched_cpp"] += length
                    unit_stats[stem]["unmatched"] += length
                    counts["unmatched_cpp_funcs"] += 1
                elif syms and all(s.startswith("func_") for s in syms) and length <= 16:
                    totals["alignment_fill"] += length
                else:
                    totals["matched_cpp"] += length
                    unit_stats[stem]["matched"] += length
                    counts["matched_cpp_funcs"] += 1
            continue

        # 3. Unsplit assembly (e.g. build/asm/main_*.s.o)
        # Partition spans inside unsplit asm if SDK symbols are present
        chunk_game = 0
        chunk_sdk = 0
        detected_sdk_syms: List[str] = []

        for start, length, syms in spans:
            if args.sdk_start is not None and start >= args.sdk_start:
                chunk_sdk += length
            elif any(is_sdk_symbol(s) for s in syms):
                chunk_sdk += length
                detected_sdk_syms.extend(s for s in syms if is_sdk_symbol(s))
            else:
                chunk_game += length

        totals["unsplit_game"] += chunk_game
        totals["ps2_sdk_runtime"] += chunk_sdk
        counts["unsplit_objs"] += 1
        unsplit_chunks.append(
            {
                "addr": sec.addr,
                "end": sec.addr + sec.size,
                "size": sec.size,
                "game_bytes": chunk_game,
                "sdk_bytes": chunk_sdk,
                "obj": sec.obj_path,
                "sdk_syms": detected_sdk_syms[:5],
            }
        )

    accounted = sum(totals.values())
    game_cpp_total = totals["matched_cpp"] + totals["unmatched_cpp"]
    all_game_est = game_cpp_total + totals["unsplit_game"]

    if args.json_out:
        out = {
            "text_vma": hex(text_vma),
            "text_total_bytes": text_total,
            "accounted_bytes": accounted,
            "totals": totals,
            "counts": dict(counts),
            "top_unsplit": sorted(unsplit_chunks, key=lambda c: c["size"], reverse=True)[: args.top_unsplit],
        }
        print(json.dumps(out, indent=2))
        return 0

    # --- Human-readable report ---
    print(f"SLUS_215.90 .text Breakdown (VMA {text_vma:#010x} .. {text_vma + text_total:#010x})")
    print(f"Map: {map_path} | LD: {ld_path}")
    print("=" * 82)
    print(f"{'Category':<28} {'Bytes':>12} {'% .text':>9} {'% Game Est':>11} {'Detail':>18}")
    print("-" * 82)

    rows = [
        ("Matched C++ (src/)", totals["matched_cpp"], f"{counts['matched_cpp_funcs']} funcs"),
        ("Unmatched C++ (INCLUDE_ASM)", totals["unmatched_cpp"], f"{counts['unmatched_cpp_funcs']} funcs"),
        ("Unsplit Game ASM (main_*.s)", totals["unsplit_game"], f"{counts['unsplit_objs']} chunks"),
        ("PS2 SDK / Runtime", totals["ps2_sdk_runtime"], f"{counts['sdk_objs']} sdk .o"),
        ("Linker *fill* Padding", totals["alignment_fill"], ""),
    ]
    for label, b, detail in rows:
        game_pct = fmt_pct(b, all_game_est) if "SDK" not in label and "fill" not in label else "      -"
        print(f"{label:<28} {b:>12,} {fmt_pct(b, text_total):>9} {game_pct:>11} {detail:>18}")

    print("-" * 82)
    print(f"{'Total Split C++ (src/)':<28} {game_cpp_total:>12,} {fmt_pct(game_cpp_total, text_total):>9} {fmt_pct(game_cpp_total, all_game_est):>11} {counts['cpp_objs']:>13} units")
    print(f"{'Total Accounted':<28} {accounted:>12,} {fmt_pct(accounted, text_total):>9}")
    print(f"{'Linker .text Header Size':<28} {text_total:>12,}")
    if accounted != text_total:
        print(f"  [!] Delta between accounted and .text header: {text_total - accounted:+,} B")

    # Cross-check .ld vs .map
    if ld_obj_set:
        missing_from_map = sorted(o for o in ld_obj_set if o not in map_objs)
        if missing_from_map:
            print(f"\n[i] {len(missing_from_map)} .ld (.text) entries not matched by exact path in .map (e.g. {missing_from_map[0]})")

    # Largest unsplit chunks (useful for finding SDK boundaries & remaining game gaps)
    if unsplit_chunks:
        print(f"\nTop {min(args.top_unsplit, len(unsplit_chunks))} Largest Unsplit ASM Chunks (by size)")
        print("-" * 92)
        print(f"{'Range':<25} {'Total B':>10} {'Game B':>10} {'SDK B':>9}  {'Object / Detected SDK Syms'}")
        print("-" * 92)
        for c in sorted(unsplit_chunks, key=lambda x: x["size"], reverse=True)[: args.top_unsplit]:
            rng = f"{c['addr']:#010x}-{c['end']:#010x}"
            note = c["obj"]
            if c["sdk_syms"]:
                note += f"  [SDK: {', '.join(c['sdk_syms'])}]"
            print(f"{rng:<25} {c['size']:>10,} {c['game_bytes']:>10,} {c['sdk_bytes']:>9,}  {note}")

    if args.units and unit_stats:
        print("\nSplit C++ Units (sorted by remaining unmatched bytes)")
        print("-" * 74)
        print(f"{'Unit':<24} {'Matched B':>11} {'Unmatched B':>12} {'Done':>8} {'Funcs':>7}")
        print("-" * 74)
        for u, st in sorted(unit_stats.items(), key=lambda kv: kv[1]["unmatched"], reverse=True):
            tot = st["matched"] + st["unmatched"]
            print(
                f"{u:<24} {st['matched']:>11,} {st['unmatched']:>12,} {fmt_pct(st['matched'], tot):>8} {st['funcs']:>7}"
            )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
