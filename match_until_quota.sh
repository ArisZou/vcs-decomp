#!/usr/bin/env bash
set -euo pipefail

cd ~/projects/vcs-decomp
QUEUE_FILE="MATCH_QUEUE.txt"
LOG_FILE="match_decomp.log"
TMP_LOG="tmp/last_match_run.log"
MODEL="${MODEL:-gemini-4-hydrogen-medium}"
CONSECUTIVE_EMPTY=0

mkdir -p tmp

while true; do
  NEXT_LINE=$(grep -m1 '^- \[ \]' "$QUEUE_FILE" || true)
  if [ -z "$NEXT_LINE" ]; then
    echo "[$(date '+%H:%M:%S')] All units in $QUEUE_FILE processed!" | tee -a "$LOG_FILE"
    break
  fi

  UNIT_NAME=$(echo "$NEXT_LINE" | sed -E 's/^- \[ \] //')
  BEFORE_SHA=$(git rev-parse HEAD)

  echo "==========================================" | tee -a "$LOG_FILE"
  echo "[$(date '+%H:%M:%S')] Matching pass ($MODEL) for: $UNIT_NAME" | tee -a "$LOG_FILE"
  echo "==========================================" | tee -a "$LOG_FILE"

  PROMPT="Byte-match remaining functions in unit ONLY: \`$UNIT_NAME\` (src/${UNIT_NAME}.cpp).
Read AGENTS.md. Do NOT modify splat.yaml or delete asm/ files. Stay lean on tool turns:
1. Read src/${UNIT_NAME}.cpp and inspect the target assembly for all remaining \`#ifdef NON_MATCHING\` and \`INCLUDE_ASM\` functions (use \`asm/nonmatchings/${UNIT_NAME}/\` or \`python3 tools/check_unit.py $UNIT_NAME\`).
2. Edit src/${UNIT_NAME}.cpp (and shared headers in include/ if needed) to byte-match those functions under ee-gcc 2.95.3, removing their \`#ifdef NON_MATCHING\` / \`INCLUDE_ASM\` wrappers once matched.
3. HARD CAP: at most 4 \`python3 tools/check_unit.py $UNIT_NAME\` edit/check iterations. For any function still unmatched at the cap, keep/restore its \`#ifdef NON_MATCHING\` + \`INCLUDE_ASM\` fallback so the build stays clean.
4. If at least 1 new function byte-matched: run \`python3 tools/check_unit.py $UNIT_NAME --full\` ONCE. If green, run \`git add src/ include/ && git add -u undefined_syms.txt && git commit -m \"Match $UNIT_NAME\"\` and exit immediately.
5. If 0 new functions matched, do NOT commit; exit immediately."

  : > "$TMP_LOG"
  agy --dangerously-skip-permissions --model "$MODEL" --print-timeout 25m -p "$PROMPT" 2>&1 \
    | tee "$TMP_LOG" | tee -a "$LOG_FILE" || true

  AFTER_SHA=$(git rev-parse HEAD)

  if [ "$BEFORE_SHA" = "$AFTER_SHA" ]; then
    git checkout -- src/ include/ undefined_syms.txt 2>/dev/null || true
    git clean -fd src/ include/ 2>/dev/null || true

    if grep -qiE "quota|rate.?limit|exhausted|429|authentication required|invalid model selection" "$TMP_LOG"; then
      echo "[$(date '+%H:%M:%S')] Quota/auth limit hit on $UNIT_NAME. Stopping cleanly." | tee -a "$LOG_FILE"
      break
    fi

    CONSECUTIVE_EMPTY=$((CONSECUTIVE_EMPTY + 1))
    sed -i "0,/^- \[ \] $UNIT_NAME$/s//- [~] $UNIT_NAME/" "$QUEUE_FILE"
    echo "[$(date '+%H:%M:%S')] No new matches on $UNIT_NAME (skipped, streak=$CONSECUTIVE_EMPTY)." | tee -a "$LOG_FILE"

    if [ "$CONSECUTIVE_EMPTY" -ge 15 ]; then
      echo "[$(date '+%H:%M:%S')] $CONSECUTIVE_EMPTY consecutive empty runs — stopping to avoid burning quota." | tee -a "$LOG_FILE"
      break
    fi
  else
    CONSECUTIVE_EMPTY=0
    sed -i "0,/^- \[ \] $UNIT_NAME$/s//- [x] $UNIT_NAME/" "$QUEUE_FILE"
    echo "[$(date '+%H:%M:%S')] Committed $(git log -1 --oneline) — moving to next unit..." | tee -a "$LOG_FILE"
    if git push origin master 2>&1 | tee -a "$LOG_FILE"; then
      echo "[$(date '+%H:%M:%S')] Pushed origin/master." | tee -a "$LOG_FILE"
    else
      echo "[$(date '+%H:%M:%S')] WARNING: git push failed (commit kept locally)." | tee -a "$LOG_FILE"
    fi
  fi

  sleep 2
done
