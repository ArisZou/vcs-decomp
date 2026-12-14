#!/usr/bin/env bash
set -euo pipefail

G='\033[1;32m'; B='\033[1;34m'; Y='\033[1;33m'; C='\033[1;36m'; R='\033[1;31m'; D='\033[0;90m'; N='\033[0m'

bar() {
  local pct=$1 width=36
  local fill=$(awk "BEGIN {printf \"%d\", ($pct / 100) * $width}")
  [ "$fill" -gt "$width" ] && fill=$width
  local empty=$((width - fill))
  printf "${G}%s${D}%s${N}" "$(printf '█%.0s' $(seq 1 $fill 2>/dev/null || true))" "$(printf '░%.0s' $(seq 1 $empty 2>/dev/null || true))"
}

if tmux has-session -t decomp 2>/dev/null; then
  STATE="${G}● RUNNING${N} ${D}(tmux: decomp)${N}"
else
  STATE="${R}● STOPPED${N}"
fi

ACTIVE_LINE=$(python3 -c '
import re
from pathlib import Path
log = Path("match_decomp.log")
if not log.exists():
    print("Idle"); raise SystemExit
with log.open("rb") as f:
    f.seek(0, 2)
    f.seek(max(0, f.tell() - 500_000))
    txt = re.sub(r"\x1b\[[0-9;]*[mK]", "", f.read().decode("utf-8", errors="replace"))
hdrs = re.findall(r"\(deepseek/([^)]+)\).*?(?::\s*|for\s+)([^=\n]+)$", txt, re.M)
srcs = re.findall(r"\bsrc/([A-Za-z0-9_]+)\.cpp\b", txt[-30_000:])
mode = f"deepseek/{hdrs[-1][0]}" if hdrs else "deepseek-flash"
bundle = hdrs[-1][1].strip() if hdrs else ""
if srcs and srcs[-1] not in bundle:
    print(f"{srcs[-1]} ({mode})")
elif bundle:
    print(f"{bundle} ({mode})")
elif srcs:
    print(f"{srcs[-1]} ({mode})")
else:
    print("Idle")
')
CLEAN_LOG=$(sed -E 's/\x1b\[[0-9;]*[mK]//g' match_decomp.log 2>/dev/null | tail -n 500 || true)
LAST_CMD=$(echo "$CLEAN_LOG" | grep -E '^\$ |\[DIFF\]' | tail -n 1 | cut -c 1-78 || echo "Working...")

read -r MATCH_PCT MATCH_FUNCS CLEAN_FILES TOTAL_FILES STUBS_LEFT <<< $(python3 -c '
import subprocess
from pathlib import Path
out = subprocess.check_output(["python3", "tools/audit_binary.py"], text=True)
pct, funcs = "11.83", "4134"
for line in out.splitlines():
    if line.startswith("Matched C++ (src/)"):
        p = line.split()
        pct, funcs = p[4].rstrip("%"), p[6]
cpps = list(Path("src").glob("*.cpp"))
stubs = sum(p.read_text(errors="ignore").count("INCLUDE_ASM(") for p in cpps)
clean = sum(1 for p in cpps if "INCLUDE_ASM(" not in p.read_text(errors="ignore"))
print(f"{pct} {funcs} {clean} {len(cpps)} {stubs}")
')

QUEUE_FILE="QUEUE_WAVE6_AG.txt"
[ ! -f "$QUEUE_FILE" ] && QUEUE_FILE="_archive/legacy_scripts/MATCH_QUEUE.txt"

Q_M=$(grep -c '^- \[x\]' "$QUEUE_FILE" 2>/dev/null || echo 0)
Q_S=$(grep -c '^- \[~\]' "$QUEUE_FILE" 2>/dev/null || echo 0)
Q_L=$(grep -c '^- \[ \]' "$QUEUE_FILE" 2>/dev/null || echo 0)
Q_M=${Q_M:-0}; Q_S=${Q_S:-0}; Q_L=${Q_L:-0}
Q_T=$((Q_M + Q_S + Q_L))
Q_PCT=$(awk "BEGIN {printf \"%.1f\", ($Q_T > 0 ? (($Q_M + $Q_S) / $Q_T) * 100 : 0)}")

read -r M1_NM M1_LEFT <<< $(python3 -c '
import tools.build_m1_queue as q
from pathlib import Path
gh, syms = q.load_ghidra_and_symbols()
nm, left = 0, 0
for cpp in Path("src").glob("*.cpp"):
    if cpp.stem in q.BANNED_UNITS: continue
    a, b = q.parse_cpp_stubs(cpp)
    nm += len(a)
    for d, fn in b:
        _, real = q.inspect_asm(Path(d) / f"{fn}.s", gh, syms, fn)
        if real: left += 1
print(f"{nm} {left}")
')
M1_DONE=$((MATCH_FUNCS + M1_NM))
M1_TOT=$((M1_DONE + M1_LEFT))
M1_PCT=$(awk "BEGIN {printf \"%.1f\", ($M1_TOT > 0 ? ($M1_DONE / $M1_TOT) * 100 : 0)}")

clear
echo -e "${C}=== vcs-decomp Live Status ($(date +%H:%M:%S)) ===${N}   $STATE"
echo -e "\n${B}PS2 Binary Matched:${N}  $(bar "$MATCH_PCT") ${G}${MATCH_PCT}%${N}  ${D}(${MATCH_FUNCS} funcs | ${CLEAN_FILES}/${TOTAL_FILES} modules clean | ${STUBS_LEFT} stubs left)${N}"
echo -e "${B}Milestone A Logic: ${N}  $(bar "$M1_PCT") ${C}${M1_PCT}%${N}  ${D}(Exact: ${MATCH_FUNCS} + NON_MATCHING: ${M1_NM} | Rockstar Left: ${M1_LEFT})${N}"
echo -e "${B}Queue Processed:   ${N}  $(bar "$Q_PCT") ${Y}${Q_PCT}%${N}  ${D}(Matched: ${Q_M} | Skipped: ${Q_S} | Left: ${Q_L})${N}"
echo -e "\n${B}Working On:${N}  ${C}${ACTIVE_LINE}${N}"
echo -e "${B}Last Action:${N} ${D}${LAST_CMD}${N}"
echo -e "\n${B}Latest Verified Commits:${N}"
git log -n 5 --pretty=format:"  %C(cyan)%h%C(reset) %s %C(brightblack)(%ar)%C(reset)"
echo ""
