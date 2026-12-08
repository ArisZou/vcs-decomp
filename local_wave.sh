#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

if tmux has-session -t ag_wave6 2>/dev/null; then
  echo "ERROR: ag_wave6 is running. Stop it first so two workers do not edit src/ at once."
  exit 1
fi

export QUEUE_FILE="${QUEUE_FILE:-QUEUE_WAVE6_AG.txt}"
export LOG_FILE="${LOG_FILE:-match_local.log}"
export TMP_LOG="${TMP_LOG:-tmp/last_local_run.log}"
export MODEL="${MODEL:-ollama/qwen3-coder:30b}"
export MAX_BUNDLE="${MAX_BUNDLE:-1}"

exec ./match_deepseek.sh "$@"
