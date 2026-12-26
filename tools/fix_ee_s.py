#!/usr/bin/env python3
"""Fix ee-gcc2.95.3 assembly output for modern GNU ee-as (binutils 2.45+):
1. Normalize CRLF line endings from wibo/Windows compiler tools.
2. Convert `move dst,src` to `daddu dst,src,$0` (matches original 2.95.3 encoding).
3. Pad R5900 short loops (< 6 instructions including branch+delay) with `nop`s.
"""
from pathlib import Path
import re
import sys

INCLUDE_RE = re.compile(r'^\s*\.include\s+"([^"]+)"')
FIRST_ADDR_RE = re.compile(r'/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/')
SPLAT_VU0_RE = re.compile(
    r"^(\s*/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+"
    r"([0-9A-Fa-f]{2})([0-9A-Fa-f]{2})([0-9A-Fa-f]{2})(4[AaBb])\s*\*/\s*)"
    r"(v[a-z0-9_.]+.*)$"
)


BRANCH_RE = re.compile(
    r"^\s*(b(?:eq|ne|gez|gtz|lez|ltz|eqz|nez|gezal|ltzal|c1f|c1t)(?:l)?)\b.*[\s,](\$L\w+|\.L\w+)\s*$"
)
LABEL_RE = re.compile(r"^(\$L\w+|\.L\w+):\s*$")
MOVE_RE = re.compile(r"^(\s*)move\s+(\S+),(\S+)\s*$")
JAL_RE = re.compile(r"^(\s*)jal\s+(\S+)\s*$")
JAL_ALIASES = {
    "__muldi3": "FUN_00443bc8",
    "dptofp": "FUN_004453a8",
    "setjmp": "FUN_0045d070",
    "__fixsfdi": "FUN_00443918",
}
MFC1_RE = re.compile(r"^(\s*)mfc1\s+\S+,\S+\s*(?:#.*)?$")
BREAK7_RE = re.compile(r"^(\s*)break\s+7\s*(?:#.*)?$")
LA_SYM_RE = re.compile(r"^(\s*)la\s+(\$\w+),([A-Za-z_.$][\w.$+-]*)\s*(?:#.*)?$")
DSRA32_RE = re.compile(r"^\s*dsra\s+\S+,\S+,(?:3[2-9]|[45]\d|6[0-3])\s*(?:#.*)?$")
JRA_RE = re.compile(r"^\s*j\s+\$31\s*(?:#.*)?$")
DLI_RE = re.compile(r"^(\s*)dli\s+(\S+),0x([0-9a-fA-F]+)\s*(?:#.*)?$")
NON_INSN_RE = re.compile(r"^\s*(?:\.|#|$)")


def expand_dli_bitmask(indent: str, reg: str, hex_str: str) -> list[str] | None:
    """Expand 64-bit `dli` forms using the original PS2 ee-as patterns."""
    val = int(hex_str, 16)
    inv = val ^ 0xFFFFFFFFFFFFFFFF
    if inv != 0 and (inv & (inv - 1)) == 0:
        k = inv.bit_length() - 1
        if 31 <= k <= 47:
            lines = [
                f"{indent}lui\t{reg},0xbfff",
                f"{indent}ori\t{reg},{reg},0xffff",
            ]
            shift = k - 30
            if shift <= 16:
                lines.append(f"{indent}dsll\t{reg},{reg},{shift}")
                lines.append(f"{indent}ori\t{reg},{reg},0x{(1 << shift) - 1:x}")
            else:
                lines.append(f"{indent}dsll\t{reg},{reg},16")
                lines.append(f"{indent}ori\t{reg},{reg},0xffff")
                rem = shift - 16
                lines.append(f"{indent}dsll\t{reg},{reg},{rem}")
                lines.append(f"{indent}ori\t{reg},{reg},0x{(1 << rem) - 1:x}")
            return lines

    # 32-bit sign-inverted constants in [0xffffffff00000001..0xffffffff7fffffff] with LSB 1:
    # Original PS2 ee-as builds `(val >> 1) | 0x80000000` via lui/ori, then `dsll 1; ori 1`.
    if 0xFFFFFFFF00000001 <= val <= 0xFFFFFFFF7FFFFFFF and (val & 1) == 1:
        half = ((val >> 1) | 0x80000000) & 0xFFFFFFFF
        return [
            f"{indent}lui\t{reg},0x{(half >> 16) & 0xffff:x}",
            f"{indent}ori\t{reg},{reg},0x{half & 0xffff:x}",
            f"{indent}dsll\t{reg},{reg},1",
            f"{indent}ori\t{reg},{reg},0x1",
        ]

    # Negative 64-bit constants not fitting in signed 32-bit with top 16 bits in 0x8000..0xfffe:
    # Original PS2 ee-as emits `ori reg, $0, 0x<top16>` then 3x (dsll 16; ori chunk).
    sval = val - (1 << 64) if (val & (1 << 63)) else val
    top16 = (val >> 48) & 0xFFFF
    if not (-0x80000000 <= sval <= 0x7FFFFFFF) and (0x8000 <= top16 <= 0xFFFE):
        lines = [f"{indent}ori\t{reg},$0,0x{top16:x}"]
        for shift in (32, 16, 0):
            lines.append(f"{indent}dsll\t{reg},{reg},16")
            chunk = (val >> shift) & 0xFFFF
            if chunk != 0:
                lines.append(f"{indent}ori\t{reg},{reg},0x{chunk:x}")
        return lines

    return None


def is_instruction(line: str) -> bool:
    stripped = line.strip()
    if not stripped or stripped.startswith("#") or stripped.startswith("."):
        return False
    if stripped.endswith(":"):
        return False
    return True

def sanitize_vu0_include(inc_path: Path) -> None:
    """Convert splat VU0 COP2 macro instructions in an included .s file to .word directives."""
    if not inc_path.is_file():
        return
    raw_lines = inc_path.read_text(errors="replace").splitlines(keepends=True)
    changed = False
    new_lines: list[str] = []
    for raw in raw_lines:
        m = SPLAT_VU0_RE.match(raw.rstrip("\r\n"))
        if m:
            prefix, b0, b1, b2, b3, insn = m.groups()
            word = f"0x{b3.upper()}{b2.upper()}{b1.upper()}{b0.upper()}"
            new_lines.append(f"{prefix}.word {word}  /* {insn.strip()} */\n")
            changed = True
        else:
            new_lines.append(raw)
    if changed:
        inc_path.write_text("".join(new_lines))

def process_lines(lines: list[str]) -> list[str]:
    out: list[str] = []
    in_app = False
    in_noreorder = False
    pending_mfc1_reorder = False
    prev_dsra32 = False
    label_positions: dict[str, int] = {}

    for raw in lines:
        line = raw.rstrip("\r\n")
        stripped = line.strip()

        if stripped == "#APP":
            in_app = True
            out.append(line + "\n")
            continue
        if stripped == "#NO_APP":
            in_app = False
            out.append(line + "\n")
            continue

        if in_app:
            m_inc = INCLUDE_RE.match(line)
            if m_inc:
                inc_path = Path(m_inc.group(1))
                sanitize_vu0_include(inc_path)
                if inc_path.is_file():
                    m_addr = FIRST_ADDR_RE.search(inc_path.read_text(errors="replace"))
                    if m_addr and (int(m_addr.group(1), 16) % 8) == 0:
                        out.append("\t.balign 8\n")
            out.append(line + "\n")
            continue

        if stripped in (".set\tnoreorder", ".set noreorder"):
            if pending_mfc1_reorder:
                pending_mfc1_reorder = False
            in_noreorder = True
        elif stripped in (".set\treorder", ".set reorder"):
            in_noreorder = False

        if stripped.startswith(".ent "):
            label_positions.clear()

        if not in_noreorder and not pending_mfc1_reorder and MFC1_RE.match(line):
            # R5900 hardware interlocks mfc1->GPR; keep mfc1+next insn in noreorder
            # so modern binutils does not insert a MIPS-I/III cop1 nop.
            out.append("\t.set\tnoreorder\n")
            out.append(line + "\n")
            pending_mfc1_reorder = True
            continue

        m_move = MOVE_RE.match(line)
        if m_move:
            line = f"{m_move.group(1)}daddu\t{m_move.group(2)},{m_move.group(3)},$0"

        m_jal = JAL_RE.match(line)
        if m_jal and m_jal.group(2) in JAL_ALIASES:
            line = f"{m_jal.group(1)}jal\t{JAL_ALIASES[m_jal.group(2)]}"

        m_brk = BREAK7_RE.match(line)
        if m_brk:
            line = f"{m_brk.group(1)}break\t0,7"

        m_la = LA_SYM_RE.match(line)
        if m_la:
            ind, reg, sym = m_la.group(1), m_la.group(2), m_la.group(3)
            out.append(f"{ind}lui\t{reg},%hi({sym})\n")
            out.append(f"{ind}addiu\t{reg},{reg},%lo({sym})\n")
            if pending_mfc1_reorder:
                out.append("\t.set\treorder\n")
                pending_mfc1_reorder = False
            continue

        m_dli = DLI_RE.match(line)
        if m_dli:
            expanded = expand_dli_bitmask(m_dli.group(1), m_dli.group(2), m_dli.group(3))
            if expanded is not None:
                for exp_line in expanded:
                    out.append(exp_line + "\n")
                continue

        m_label = LABEL_RE.match(stripped)
        if m_label:
            label_positions[m_label.group(1)] = len(out)
            out.append(line + "\n")
            continue

        m_br = BRANCH_RE.match(line)
        if m_br:
            target = m_br.group(2)
            if target in label_positions:
                start_idx = label_positions[target]
                body_lines = out[start_idx + 1 :]
                if not any(BRANCH_RE.match(l.strip()) or re.match(r"^\s*(?:j|jr|jalr|b)\b", l.strip()) for l in body_lines):
                    body_insns = sum(1 for l in body_lines if is_instruction(l))
                    # Branch + delay slot = 2 instructions; R5900 short-loop rule needs >= 6 total.
                    total = body_insns + 2
                    if total < 6:
                        nops_needed = 6 - total
                        # Insert nops right before any preceding `.set noreorder` / `.set nomacro`.
                        insert_at = len(out)
                        while insert_at > start_idx + 1 and out[insert_at - 1].strip() in (
                            ".set\tnoreorder",
                            ".set noreorder",
                            ".set\tnomacro",
                            ".set nomacro",
                        ):
                            insert_at -= 1
                        nop_lines = ["\tnop\n"] * nops_needed
                        out[insert_at:insert_at] = nop_lines

        if prev_dsra32 and not in_noreorder and not pending_mfc1_reorder and JRA_RE.match(line):
            # Original Sony ee-as does not move dsra >= 32 into `j $31` delay slot.
            out.insert(-1, "\t.set\tnoreorder\n")
            out.append(line + "\n")
            out.append("\tnop\n")
            out.append("\t.set\treorder\n")
            prev_dsra32 = False
            continue
        prev_dsra32 = (not in_noreorder and not pending_mfc1_reorder and bool(DSRA32_RE.match(line)))

        out.append(line + "\n")
        if pending_mfc1_reorder and is_instruction(line):
            out.append("\t.set\treorder\n")
            pending_mfc1_reorder = False

    return out


def main() -> int:
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <file.s>", file=sys.stderr)
        return 1
    path = Path(sys.argv[1])
    lines = path.read_text(errors="replace").splitlines(keepends=True)
    path.write_text("".join(process_lines(lines)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
