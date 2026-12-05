#!/usr/bin/env bash
set -euo pipefail

WORK_DIR="${WORK_DIR:-$(pwd)}"
cd "$WORK_DIR"

QUEUE_FILE="${QUEUE_FILE:-MATCH_QUEUE.txt}"
LOG_FILE="${LOG_FILE:-match_decomp.log}"
TMP_LOG="${TMP_LOG:-tmp/last_match_run.log}"
MODEL="${MODEL:-deepseek/deepseek-flash}"
MAX_BUNDLE="${MAX_BUNDLE:-1}"
MAX_BUNDLE_STUBS="${MAX_BUNDLE_STUBS:-4}"
SMALL_UNIT_MAX_STUBS="${SMALL_UNIT_MAX_STUBS:-2}"
MERGE_LOCK="${MERGE_LOCK:-}"
MAIN_REPO="${MAIN_REPO:-}"
DRY_RUN=0
CONSECUTIVE_EMPTY=0

if [ "${1:-}" = "--dry-run" ]; then
  DRY_RUN=1
fi

mkdir -p tmp

count_stubs() {
  local f="src/${1}.cpp"
  if [ ! -f "$f" ]; then
    echo 99
    return
  fi
  local n
  n=$(grep -c 'INCLUDE_ASM(' "$f" 2>/dev/null) || n=0
  echo "$n"
}

build_batch() {
  local -n _remaining=$1
  local _start=$2
  local -n _out_batch=$3
  local -n _out_stubs=$4

  _out_batch=("${_remaining[$_start]}")
  _out_stubs=$(count_stubs "${_remaining[$_start]}")

  if [ "$_out_stubs" -ge 1 ] && [ "$_out_stubs" -le "$SMALL_UNIT_MAX_STUBS" ] && [ "$MAX_BUNDLE" -gt 1 ]; then
    local idx=$((_start + 1))
    while [ "$idx" -lt "${#_remaining[@]}" ] && [ "${#_out_batch[@]}" -lt "$MAX_BUNDLE" ]; do
      local cand="${_remaining[$idx]}"
      local cand_stubs
      cand_stubs=$(count_stubs "$cand")
      if [ "$cand_stubs" -ge 1 ] && [ "$cand_stubs" -le "$SMALL_UNIT_MAX_STUBS" ] && [ $((_out_stubs + cand_stubs)) -le "$MAX_BUNDLE_STUBS" ]; then
        _out_batch+=("$cand")
        _out_stubs=$((_out_stubs + cand_stubs))
        idx=$((idx + 1))
      else
        break
      fi
    done
  fi
}

if [ "$DRY_RUN" -eq 1 ]; then
  mapfile -t REMAINING < <(sed -nE 's/^- \[ \] (.+)$/\1/p' "$QUEUE_FILE")
  if [ "${#REMAINING[@]}" -eq 0 ]; then
    echo "No unchecked units remaining in $QUEUE_FILE."
    exit 0
  fi
  echo "Dry-run schedule for $QUEUE_FILE (max $MAX_BUNDLE small files / $MAX_BUNDLE_STUBS stubs per bundle):"
  pos=0
  run_num=1
  while [ "$pos" -lt "${#REMAINING[@]}" ]; do
    BATCH=()
    BATCH_STUBS=0
    build_batch REMAINING "$pos" BATCH BATCH_STUBS
    BATCH_LABEL=$(IFS=', '; echo "${BATCH[*]}")
    if [ "${#BATCH[@]}" -gt 1 ]; then
      echo "  Run $run_num [BUNDLE x${#BATCH[@]}, ${BATCH_STUBS} stubs]: $BATCH_LABEL"
    else
      echo "  Run $run_num [SOLO, ${BATCH_STUBS} stubs]: $BATCH_LABEL"
    fi
    pos=$((pos + ${#BATCH[@]}))
    run_num=$((run_num + 1))
  done
  exit 0
fi

while true; do
  mapfile -t REMAINING < <(sed -nE 's/^- \[ \] (.+)$/\1/p' "$QUEUE_FILE")
  if [ "${#REMAINING[@]}" -eq 0 ]; then
    echo "[$(date '+%H:%M:%S')] All units in $QUEUE_FILE processed!" | tee -a "$LOG_FILE"
    break
  fi

  BATCH=()
  BATCH_STUBS=0
  build_batch REMAINING 0 BATCH BATCH_STUBS
  BATCH_LABEL=$(IFS=', '; echo "${BATCH[*]}")
  BEFORE_SHA=$(git rev-parse HEAD)

  echo "==========================================" | tee -a "$LOG_FILE"
  if [ "${#BATCH[@]}" -gt 1 ]; then
    echo "[$(date '+%H:%M:%S')] Bundled matching pass ($MODEL) for ${#BATCH[@]} small units (${BATCH_STUBS} stubs): $BATCH_LABEL" | tee -a "$LOG_FILE"
  else
    echo "[$(date '+%H:%M:%S')] Matching pass ($MODEL) for: $BATCH_LABEL" | tee -a "$LOG_FILE"
  fi
  echo "==========================================" | tee -a "$LOG_FILE"

  if [ "${#BATCH[@]}" -eq 1 ]; then
    UNIT_NAME="${BATCH[0]}"
    PROMPT="Byte-match remaining functions in unit ONLY: \`$UNIT_NAME\` (src/${UNIT_NAME}.cpp).
Read AGENTS.md (including Code Quality & Anti-Slop Standards). AGENTS.md and PROGRESS.md are strictly read-only — NEVER modify either file, splat.yaml, or asm/ files. Stay lean on tool turns (put any scratch files in local tmp/, never /tmp/):
1. Check refs/reLCS/src/ and refs/reVC/src/ first for real Rockstar class, method, and variable names; put shared struct fields in include/ (never throwaway local structs).
2. Read src/${UNIT_NAME}.cpp and tmp/${UNIT_NAME}_ghidra.c (if present), and inspect target assembly for remaining \`#ifdef NON_MATCHING\` and \`INCLUDE_ASM\` functions (use \`asm/nonmatchings/${UNIT_NAME}/\` or \`python3 tools/check_unit.py $UNIT_NAME\`).
3. Edit src/${UNIT_NAME}.cpp (and shared headers in include/ if needed) to byte-match those functions under ee-gcc 2.95.3, removing their \`#ifdef NON_MATCHING\` / \`INCLUDE_ASM\` wrappers once matched.
4. HARD CAP: at most 4 \`python3 tools/check_unit.py $UNIT_NAME\` edit/check iterations. For any function still unmatched at the cap, keep/restore its clean \`#ifdef NON_MATCHING\` + \`INCLUDE_ASM\` fallback so the build stays clean.
5. If at least 1 new function byte-matched: run \`python3 tools/check_unit.py $UNIT_NAME --full\` ONCE. If green, run \`git add src/ include/ && git add -u undefined_syms.txt && git commit -m \"Match $UNIT_NAME\"\` and exit immediately.
6. If 0 new functions matched, do NOT commit; exit immediately."
  else
    UNIT_LIST=$(printf '  - `%s` (src/%s.cpp)\n' $(for u in "${BATCH[@]}"; do echo "$u" "$u"; done))
    LAST_UNIT="${BATCH[${#BATCH[@]}-1]}"
    PROMPT="Byte-match remaining functions across these small units ONLY (in order):
${UNIT_LIST}
Read AGENTS.md (including Code Quality & Anti-Slop Standards). AGENTS.md and PROGRESS.md are strictly read-only — NEVER modify either file, splat.yaml, or asm/ files. Stay lean on tool turns (put any scratch files in local tmp/, never /tmp/):
1. For each unit, check refs/reLCS/src/ and refs/reVC/src/ first for real Rockstar names; put shared struct fields in include/ (never throwaway local structs).
2. Inspect remaining \`#ifdef NON_MATCHING\` and \`INCLUDE_ASM\` functions and test each unit with \`python3 tools/check_unit.py <unit>\` (HARD CAP: at most 2 edit/check iterations per unit).
3. For any function still unmatched after 2 tries, keep/restore its clean \`#ifdef NON_MATCHING\` + \`INCLUDE_ASM\` fallback and move to the next unit in the bundle.
4. If at least 1 new function byte-matched across the bundle: run \`python3 tools/check_unit.py ${LAST_UNIT} --full\` ONCE at the end to verify full binary SHA1. If green, run \`git add src/ include/ && git add -u undefined_syms.txt && git commit -m \"Match ${BATCH_LABEL}\"\` and exit immediately.
5. If 0 new functions matched across all units in the bundle, do NOT commit; exit immediately."
  fi

  : > "$TMP_LOG"
  timeout 25m opencode run -m "$MODEL" "$PROMPT" 2>&1 \
    | tee "$TMP_LOG" | tee -a "$LOG_FILE" || true

  AFTER_SHA=$(git rev-parse HEAD)

  if [ "$BEFORE_SHA" = "$AFTER_SHA" ]; then
    PATCH_TAG=$(echo "${BATCH[0]}" | tr -c 'A-Za-z0-9_' '_')
    if ! git diff --quiet -- src/ include/ undefined_syms.txt 2>/dev/null; then
      git diff --binary -- src/ include/ undefined_syms.txt > "tmp/${PATCH_TAG}.partial.patch"
      echo "[$(date '+%H:%M:%S')] Saved partial diff to tmp/${PATCH_TAG}.partial.patch before rollback." | tee -a "$LOG_FILE"
    fi
    git checkout -- src/ include/ undefined_syms.txt 2>/dev/null || true
    git clean -fd src/ include/ 2>/dev/null || true

    if grep -qiE "insufficient_balance|status[=: ]+402|status[=: ]+429|http[ /]+402|http[ /]+429|rate_limit_exceeded|rate limit exceeded|invalid_api_key|invalid api key|authentication_error|authentication required|invalid model selection" "$TMP_LOG"; then
      echo "[$(date '+%H:%M:%S')] Quota/auth/model error hit on ${BATCH_LABEL}. Stopping cleanly." | tee -a "$LOG_FILE"
      break
    fi

    CONSECUTIVE_EMPTY=$((CONSECUTIVE_EMPTY + 1))
    for u in "${BATCH[@]}"; do
      sed -i "0,/^- \[ \] ${u}$/s//- [~] ${u}/" "$QUEUE_FILE"
    done
    echo "[$(date '+%H:%M:%S')] No new matches on ${BATCH_LABEL} (skipped, streak=$CONSECUTIVE_EMPTY)." | tee -a "$LOG_FILE"

    if [ "$CONSECUTIVE_EMPTY" -ge 15 ]; then
      echo "[$(date '+%H:%M:%S')] $CONSECUTIVE_EMPTY consecutive empty runs — stopping to avoid burning quota." | tee -a "$LOG_FILE"
      break
    fi
  else
    CONSECUTIVE_EMPTY=0
    CHANGED_FILES=$(git diff --name-only "$BEFORE_SHA" "$AFTER_SHA" || true)
    for u in "${BATCH[@]}"; do
      if echo "$CHANGED_FILES" | grep -qxF "src/${u}.cpp"; then
        sed -i "0,/^- \[ \] ${u}$/s//- [x] ${u}/" "$QUEUE_FILE"
      else
        sed -i "0,/^- \[ \] ${u}$/s//- [~] ${u}/" "$QUEUE_FILE"
      fi
    done
    echo "[$(date '+%H:%M:%S')] Committed $(git log -1 --oneline)" | tee -a "$LOG_FILE"

    if [ -n "$MERGE_LOCK" ] && [ -n "$MAIN_REPO" ]; then
      (
        flock -x 200
        git -C "$MAIN_REPO" cherry-pick "$AFTER_SHA"
        make -C "$MAIN_REPO" check
        git -C "$MAIN_REPO" push origin master
        git reset --hard "$(git -C "$MAIN_REPO" rev-parse HEAD)"
      ) 200>"$MERGE_LOCK" 2>&1 | tee -a "$LOG_FILE"
      echo "[$(date '+%H:%M:%S')] Merged, verified SHA1, and pushed to origin/master." | tee -a "$LOG_FILE"
    else
      if git push origin master 2>&1 | tee -a "$LOG_FILE"; then
        echo "[$(date '+%H:%M:%S')] Pushed origin/master." | tee -a "$LOG_FILE"
      else
        echo "[$(date '+%H:%M:%S')] WARNING: git push failed (commit kept locally)." | tee -a "$LOG_FILE"
      fi
    fi
  fi

  sleep 2
done
