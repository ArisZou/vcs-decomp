#!/usr/bin/env bash
set -u

cd ~/projects/vcs-decomp || exit 1

MAX_RUNS=${1:-10}
MODEL="ollama/gemma4:12b"
LOG_FILE="auto_decomp.log"

PROMPT="Read AGENTS.md and PROGRESS.md, check splat.yaml to pick the next untouched Rockstar game or engine class (skipping Lua, libc, PS2 SDK, and RenderWare internals), and decompile 1-2 classes following the fast workflow and 2-Retry Rule. Verify the build with tools/check_unit.py and update PROGRESS.md when finished."

for ((i=1; i<=MAX_RUNS; i++)); do
    echo "========================================" | tee -a "$LOG_FILE"
    echo "[$(date '+%Y-%m-%d %H:%M:%S')] Starting batch $i / $MAX_RUNS" | tee -a "$LOG_FILE"

    # Run a single isolated batch with fresh context
    timeout 25m opencode run --auto -m "$MODEL" "$PROMPT" 2>&1 | tee -a "$LOG_FILE"

    # Verify the retail PS2 binary SHA1 still passes
    if make -j"$(nproc)" && make check >> "$LOG_FILE" 2>&1; then
        if [[ -n $(git status --porcelain) ]]; then
            git add -A
            git commit -m "Auto-decomp batch $i" >> "$LOG_FILE" 2>&1
            echo "[$(date '+%Y-%m-%d %H:%M:%S')] Batch $i verified & committed." | tee -a "$LOG_FILE"
        else
            echo "[$(date '+%Y-%m-%d %H:%M:%S')] Batch $i made no file changes; stopping." | tee -a "$LOG_FILE"
            break
        fi
    else
        echo "[$(date '+%Y-%m-%d %H:%M:%S')] ERROR: make check failed after batch $i! Stopping safely." | tee -a "$LOG_FILE"
        exit 1
    fi

    sleep 5
done

echo "All scheduled batches finished." | tee -a "$LOG_FILE"
