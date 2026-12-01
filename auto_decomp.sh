#!/usr/bin/env bash
set -u

cd ~/projects/vcs-decomp || exit 1

MAX_RUNS=${1:-5}
TARGET_UNIT=${2:-}
LOG_FILE="auto_decomp.log"

for ((i=1; i<=MAX_RUNS; i++)); do
    if [[ -n "$TARGET_UNIT" ]]; then
        UNIT="$TARGET_UNIT"
        DESC=$(grep -m1 "^\- \[ \] \`$UNIT\`" PROGRESS.md || echo "- [ ] \`$UNIT\`")
    else
        DESC=$(grep -m1 '^- \[ \]' PROGRESS.md || true)
        if [[ -z "$DESC" ]]; then
            echo "[$(date '+%H:%M:%S')] No unchecked items left in PROGRESS.md." | tee -a "$LOG_FILE"
            break
        fi
        UNIT=$(echo "$DESC" | sed -E 's/^- \[ \] `([^`]+)`.*/\1/')
    fi

    PROMPT="You are decompiling unit \`$UNIT\` ($DESC) in ~/projects/vcs-decomp. Do NOT pick any other unit or touch [-] items in PROGRESS.md.
Execute these exact steps:
1. Read AGENTS.md.
2. Add \`$UNIT\` to splat.yaml using the VRAM range in ($DESC) (ROM offset = VRAM - 0xFF000) if not already split, then run: make split && python3 tools/dump_unit.py $UNIT && python3 tools/slice_ghidra.py $UNIT
3. Read tmp/${UNIT}_ghidra.c and implement the C++ functions in src/${UNIT}.cpp (adding declarations to include/ as needed). Follow the 2-Attempt Cap: if register allocation or instruction scheduling still differs after 2 edits, wrap the function in #ifdef NON_MATCHING with INCLUDE_ASM immediately.
4. Iterate with: python3 tools/check_unit.py $UNIT
5. Once all functions are either matched or wrapped in NON_MATCHING, run ONCE: python3 tools/check_unit.py $UNIT --full
6. Check off \`$UNIT\` (- [x]) in PROGRESS.md and stop immediately."

    echo "========================================" | tee -a "$LOG_FILE"
    echo "[$(date '+%H:%M:%S')] [local/gemma4-decomp] Batch $i / $MAX_RUNS -> $UNIT" | tee -a "$LOG_FILE"

    systemd-inhibit --what=idle:sleep \
      timeout 20m opencode run "$PROMPT" 2>&1 | tee -a "$LOG_FILE" || true

    if [[ -n $(git status --porcelain src/ include/ asm/ splat.yaml PROGRESS.md) ]]; then
        if make -j"$(nproc)" && make check >> "$LOG_FILE" 2>&1; then
            git add src/ include/ asm/ splat.yaml PROGRESS.md
            git commit -m "Local auto-decomp ($UNIT) via gemma4-decomp" >> "$LOG_FILE" 2>&1
            echo "[$(date '+%H:%M:%S')] $UNIT verified & committed." | tee -a "$LOG_FILE"
        else
            echo "[$(date '+%H:%M:%S')] $UNIT failed make check; rolling back cleanly." | tee -a "$LOG_FILE"
            git reset --hard >> "$LOG_FILE" 2>&1
            git clean -fd src/ include/ asm/ tmp/ >> "$LOG_FILE" 2>&1
        fi
    else
        echo "[$(date '+%H:%M:%S')] $UNIT produced no source changes; cleaning tmp/ and stopping." | tee -a "$LOG_FILE"
        git clean -fd tmp/ >> "$LOG_FILE" 2>&1
        break
    fi

    [[ -n "$TARGET_UNIT" ]] && break
    sleep 2
done
