#!/usr/bin/env bash
set -u

cd ~/projects/vcs-decomp || exit 1

MAX_RUNS=${1:-100}
LOG_FILE="auto_decomp.log"

PROMPT="Read AGENTS.md and PROGRESS.md. Pick ONE incomplete Rockstar class listed in PROGRESS.md that still has INCLUDE_ASM functions (such as placeable.cpp, dummy.cpp, entity.cpp, or script_math.cpp—skip Lua, libc, PS2 SDK, and RenderWare) and decompile its remaining functions using the fast workflow and 2-Retry Rule. Verify with tools/check_unit.py and update PROGRESS.md when finished. Do not hesitate—pick one file immediately and start."

for ((i=1; i<=MAX_RUNS; i++)); do
    echo "========================================" | tee -a "$LOG_FILE"
    echo "[$(date '+%Y-%m-%d %H:%M:%S')] Starting batch $i / $MAX_RUNS" | tee -a "$LOG_FILE"

    timeout 10m opencode run "$PROMPT" 2>&1 | tee -a "$LOG_FILE"

    if make -j"$(nproc)" && make check >> "$LOG_FILE" 2>&1; then
        if [[ -n $(git status --porcelain) ]]; then
            git add -A
            git commit -m "Auto-decomp batch $i" >> "$LOG_FILE" 2>&1
            echo "[$(date '+%Y-%m-%d %H:%M:%S')] Batch $i verified & committed." | tee -a "$LOG_FILE"
        else
            echo "[$(date '+%Y-%m-%d %H:%M:%S')] Batch $i made no source changes; skipping commit." | tee -a "$LOG_FILE"
        fi
    else
        echo "[$(date '+%Y-%m-%d %H:%M:%S')] Batch $i failed check; rolling back." | tee -a "$LOG_FILE"
        git reset --hard >> "$LOG_FILE" 2>&1
    fi

    sleep 3
done

echo "All scheduled batches finished." | tee -a "$LOG_FILE"
