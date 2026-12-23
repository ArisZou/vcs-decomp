#!/usr/bin/env bash
set -euo pipefail

# Locate repo root even if status.sh is moved into tools/ or run from elsewhere
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [[ -d "$SCRIPT_DIR/tools" && -d "$SCRIPT_DIR/src" ]]; then
  REPO_ROOT="$SCRIPT_DIR"
elif [[ -d "$SCRIPT_DIR/../tools" && -d "$SCRIPT_DIR/../src" ]]; then
  REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
else
  REPO_ROOT="$(git rev-parse --show-toplevel 2>/dev/null || pwd)"
fi
cd "$REPO_ROOT"

NO_CLEAR="${NO_CLEAR:-0}"
SKIP_M1="${SKIP_M1:-0}"
for arg in "$@"; do
  case "$arg" in
    --no-clear) NO_CLEAR=1 ;;
    --fast) SKIP_M1=1 ;;
    -h|--help)
      echo "Usage: $(basename "$0") [--no-clear] [--fast]"
      echo "  --no-clear  Do not clear the terminal before printing"
      echo "  --fast      Skip Milestone A scan (tools/build_m1_queue.py)"
      exit 0
      ;;
  esac
done

DASH_ACTIVE=0
if command -v tmux >/dev/null 2>&1 && tmux has-session -t dashboard 2>/dev/null; then
  DASH_ACTIVE=1
fi
RAD_ACTIVE=0
if command -v pgrep >/dev/null 2>&1 && pgrep -x radicle-node >/dev/null 2>&1; then
  RAD_ACTIVE=1
fi

# Detect real terminal BEFORE command substitution captures stdout
USE_COLOR=0
if [[ -t 1 && -z "${NO_COLOR:-}" ]]; then
  USE_COLOR=1
fi

OUTPUT="$(DASH_ACTIVE="$DASH_ACTIVE" RAD_ACTIVE="$RAD_ACTIVE" USE_COLOR="$USE_COLOR" SKIP_M1="$SKIP_M1" python3 - <<'PY'
import datetime
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path.cwd()
sys.path.insert(0, str(ROOT))

if os.environ.get("USE_COLOR") == "1":
    G = "\033[1;32m"
    B = "\033[1;34m"
    Y = "\033[1;33m"
    C = "\033[1;36m"
    R = "\033[1;31m"
    D = "\033[0;90m"
    N = "\033[0m"
else:
    G = B = Y = C = R = D = N = ""

ANSI_RE = re.compile(r"\x1b\[[0-9;]*[A-Za-z]")


def strip_ansi(text: str) -> str:
    return ANSI_RE.sub("", text)


def bar(pct: float, width: int = 32, color: str | None = None) -> str:
    p = max(0.0, min(100.0, float(pct)))
    fill = int(round((p / 100.0) * width))
    fill = max(0, min(width, fill))
    if color is None:
        if p >= 95.0:
            color = G
        elif p >= 75.0:
            color = C
        elif p >= 45.0:
            color = Y
        else:
            color = R
    return f"{color}{'█' * fill}{D}{'░' * (width - fill)}{N}"


def run_text(cmd: list[str], timeout: int = 60) -> str:
    try:
        return subprocess.check_output(
            cmd,
            text=True,
            stderr=subprocess.DEVNULL,
            timeout=timeout,
            errors="replace",
        )
    except Exception:
        return ""


def detect_runner() -> tuple[str, str]:
    procs = run_text(["ps", "-eo", "args="], timeout=5)
    for pat, label in [
        ("tools/unify_batch.py", "UNIFY_BATCH"),
        ("unify_batch.py", "UNIFY_BATCH"),
        ("tools/opencode_batch.py", "OPENCODE_BATCH"),
        ("opencode_batch.py", "OPENCODE_BATCH"),
        ("agy_batch", "AGY_BATCH"),
        ("opencode run", "OPENCODE"),
    ]:
        for line in procs.splitlines():
            if pat in line and "grep" not in line and "python3 -" not in line:
                return label, G
    return "IDLE", D


def latest_log_activity() -> tuple[str, str]:
    candidates = [
        Path("tmp/unify_batch.log"),
        Path("tmp/opencode_batch_console.log"),
        Path("match_decomp.log"),
    ]
    existing = [p for p in candidates if p.exists()]
    if not existing:
        return "None", "No runner log found"
    log = max(existing, key=lambda p: p.stat().st_mtime)
    try:
        with log.open("rb") as f:
            f.seek(0, 2)
            size = f.tell()
            f.seek(max(0, size - 250_000))
            tail = strip_ansi(f.read().decode("utf-8", errors="replace"))
    except Exception:
        return str(log), "Unreadable log"

    lines = [ln.strip() for ln in tail.splitlines() if ln.strip()]
    milestone_re = re.compile(
        r"(\[Run \d+/\d+.*?\]|\[COMMITTED.*?\]|\[RETRY.*?\]|\[FIX PASS.*?\]|"
        r"\[REVERTED.*?\]|\[DONE\].*|\[STOP\].*|\[PUSH\].*|\[ABORT.*?\]|"
        r"^\$ |\[DIFF\])"
    )
    last_action = "Working..."
    for ln in reversed(lines[-400:]):
        if milestone_re.search(ln):
            last_action = ln
            break
    else:
        if lines:
            last_action = lines[-1]

    if len(last_action) > 78:
        last_action = last_action[:75] + "..."
    age_s = max(0, int(datetime.datetime.now().timestamp() - log.stat().st_mtime))
    if age_s < 60:
        age = f"{age_s}s ago"
    elif age_s < 3600:
        age = f"{age_s // 60}m ago"
    else:
        age = f"{age_s // 3600}h{(age_s % 3600) // 60:02d}m ago"
    return f"{log} ({age})", last_action


def parse_cleanliness() -> dict:
    data = {
        "ok": False,
        "files": None,
        "lines": None,
        "t1": None,
        "t2": None,
        "t3": None,
        "extern_lines": None,
        "extern_pct": None,
        "asm_standalone": None,
        "asm_fallback": None,
        "raw_hits": None,
        "zero_asm": None,
        "clean_t3": None,
        "dirtiest": [],
    }
    if not Path("tools/audit_cleanliness.py").exists():
        return data
    out = run_text([sys.executable, "tools/audit_cleanliness.py", "src", "include"], timeout=90)
    if not out:
        return data

    m = re.search(r"Cleanliness Audit \((\d+)\s+files,\s*([\d,]+)\s+code lines\)", out)
    if m:
        data["ok"] = True
        data["files"], data["lines"] = m.group(1), m.group(2)

    for key, tier in [("t1", "1"), ("t2", "2"), ("t3", "3")]:
        mt = re.search(
            rf"Tier {tier}[^:]*:\s*([\d.]+)%\s*\(([\d,]+)\s*/\s*([\d,]+)\)", out
        )
        if mt:
            data[key] = (float(mt.group(1)), mt.group(2), mt.group(3))

    me = re.search(r"extern/decl boilerplate:\s*([\d,]+)\s*lines\s*\(([\d.]+)%\)", out)
    if me:
        data["extern_lines"], data["extern_pct"] = me.group(1), me.group(2)

    ma = re.search(
        r"INCLUDE_ASM stubs:\s*([\d,]+)\s*standalone\s*\|\s*([\d,]+)\s*NON_MATCHING fallbacks",
        out,
    )
    if ma:
        data["asm_standalone"], data["asm_fallback"] = ma.group(1), ma.group(2)

    mr = re.search(r"Raw D_/FUN_/LAB_ hits:\s*([\d,]+)", out)
    if mr:
        data["raw_hits"] = mr.group(1)

    mz = re.search(r"Files with 0 standalone ASM:\s*(\d+)\s*/\s*(\d+)", out)
    if mz:
        data["zero_asm"] = (mz.group(1), mz.group(2))

    mc = re.search(r"Files 100% Tier-3 clean:\s*(\d+)\s*/\s*(\d+)", out)
    if mc:
        data["clean_t3"] = (mc.group(1), mc.group(2))

    in_dirty = False
    row_re = re.compile(
        r"^((?:src|include)/\S+)\s+(\d+)\s+([\d.]+)%\s+([\d.]+)%\s+([\d.]+)%\s+(\d+)\s+(\d+)\s+(\d+)$"
    )
    for line in out.splitlines():
        if "Dirtiest" in line and "Tier 3%" in line:
            in_dirty = True
            continue
        if in_dirty:
            if line.startswith("==="):
                break
            rm = row_re.match(line.strip())
            if rm:
                data["dirtiest"].append(rm.groups())

    return data


def count_bare_varargs() -> tuple[int, int]:
    bare_re = re.compile(r"\(\s*\.\.\.\s*\)")
    total = 0
    tasks = 0
    for d in ("src", "include"):
        base = Path(d)
        if not base.exists():
            continue
        for p in base.rglob("*"):
            if p.suffix not in (".c", ".cc", ".cpp", ".h", ".hpp") or not p.is_file():
                continue
            try:
                hits = len(bare_re.findall(p.read_text(errors="ignore")))
            except Exception:
                continue
            if hits:
                total += hits
                if p.as_posix() == "src/tasks.cpp":
                    tasks += hits
    return total, tasks


def parse_binary_match() -> tuple[float | None, str | None]:
    if not Path("tools/audit_binary.py").exists():
        return None, None
    out = run_text([sys.executable, "tools/audit_binary.py"], timeout=60)
    for line in out.splitlines():
        if line.startswith("Matched C++ (src/)"):
            parts = line.split()
            if len(parts) >= 7:
                try:
                    return float(parts[4].rstrip("%")), parts[6]
                except ValueError:
                    return None, None
    return None, None


def parse_m1_logic(match_funcs_str: str | None) -> tuple[float | None, int | None, int | None]:
    if os.environ.get("SKIP_M1") == "1":
        return None, None, None
    if match_funcs_str is None or not Path("tools/build_m1_queue.py").exists():
        return None, None, None
    try:
        import tools.build_m1_queue as q

        gh, syms = q.load_ghidra_and_symbols()
        nm = 0
        left = 0
        for cpp in Path("src").glob("*.cpp"):
            if cpp.stem in q.BANNED_UNITS:
                continue
            a, b = q.parse_cpp_stubs(cpp)
            nm += len(a)
            for d, fn in b:
                _, real = q.inspect_asm(Path(d) / f"{fn}.s", gh, syms, fn)
                if real:
                    left += 1
        matched = int(re.sub(r"[^\d]", "", match_funcs_str))
        done = matched + nm
        tot = done + left
        pct = (done / tot * 100.0) if tot > 0 else 0.0
        return pct, nm, left
    except Exception:
        return None, None, None


def git_info() -> tuple[str, str, int, list[str]]:
    branch = run_text(["git", "branch", "--show-current"], timeout=5).strip() or "detached"
    head = run_text(["git", "rev-parse", "--short", "HEAD"], timeout=5).strip() or "?"
    dirty_out = run_text(["git", "status", "--porcelain"], timeout=5)
    dirty_n = len([ln for ln in dirty_out.splitlines() if ln.strip()])
    log_out = run_text(
        ["git", "log", "-n", "5", "--pretty=format:%h\t%s\t%ar"], timeout=5
    )
    commits = []
    for ln in log_out.splitlines():
        parts = ln.split("\t", 2)
        if len(parts) == 3:
            commits.append(f"  {C}{parts[0]}{N} {parts[1]} {D}({parts[2]}){N}")
    return branch, head, dirty_n, commits


# Collect & render
now = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
runner, rcol = detect_runner()
dash_on = os.environ.get("DASH_ACTIVE") == "1"
rad_on = os.environ.get("RAD_ACTIVE") == "1"
dash_badge = f"{G}● dashboard:8765{N}" if dash_on else f"{D}○ dashboard{N}"
rad_badge = f"{G}● radicle{N}" if rad_on else f"{D}○ radicle{N}"

clean = parse_cleanliness()
bare_total, bare_tasks = count_bare_varargs()
match_pct, match_funcs = parse_binary_match()
m1_pct, m1_nm, m1_left = parse_m1_logic(match_funcs)
log_src, last_action = latest_log_activity()
branch, head, dirty_n, commits = git_info()
dirty_badge = f"{Y}{dirty_n} dirty{N}" if dirty_n else f"{G}clean{N}"

print(
    f"{C}=== vcs-decomp Cleanliness Status ({now}) ==={N}   "
    f"Runner: {rcol}● {runner}{N}  {dash_badge}  {rad_badge}"
)
print(f"{D}Git: {branch}@{head} ({dirty_badge})  |  Repo: {ROOT}{N}")

# True Line-Level Cleanliness
print(f"\n{B}True Line-Level Cleanliness{N}", end="")
if clean["ok"]:
    print(f" {D}({clean['files']} files, {clean['lines']} code lines){N}")
    for label, key in [
        ("Tier 1 (No Ghidra locals):", "t1"),
        ("Tier 2 (+ No raw offsets):", "t2"),
        ("Tier 3 (+ Real symbols):  ", "t3"),
    ]:
        val = clean[key]
        if val:
            pct, num, den = val
            print(f"  {label} {bar(pct)} {pct:6.2f}%  {D}({num} / {den}){N}")
    meta_parts = []
    if clean["raw_hits"] is not None:
        meta_parts.append(f"Raw D_/FUN_/LAB_: {Y}{clean['raw_hits']}{N}")
    if clean["extern_lines"] is not None:
        meta_parts.append(f"extern: {clean['extern_lines']} ({clean['extern_pct']}%)")
    meta_parts.append(f"bare (...): {bare_total} (tasks: {bare_tasks})")
    print("  " + f"  {D}|{N}  ".join(meta_parts))

    file_parts = []
    if clean["clean_t3"]:
        file_parts.append(f"100% Tier-3 files: {G}{clean['clean_t3'][0]}/{clean['clean_t3'][1]}{N}")
    if clean["zero_asm"]:
        file_parts.append(f"0 standalone ASM files: {clean['zero_asm'][0]}/{clean['zero_asm'][1]}")
    if file_parts:
        print("  " + f"  {D}|{N}  ".join(file_parts))
else:
    print(f" {R}(tools/audit_cleanliness.py unavailable or failed){N}")

# Core/Rockstar Logic (Milestone A)
if m1_pct is not None:
    print(f"\n{B}Core/Rockstar Logic (Milestone A){N}")
    print(
        f"  Logic Written:             {bar(m1_pct)} {m1_pct:6.2f}%  "
        f"{D}(Exact: {match_funcs} + NM: {m1_nm:,} | Left: {m1_left:,}){N}"
    )

# Retail PS2 Binary Oracle
print(f"\n{B}Retail PS2 Binary Oracle (SLUS_215.90){N}")
if match_pct is not None:
    stub_note = ""
    if clean["asm_standalone"] is not None and clean["asm_fallback"] is not None:
        stub_note = f" | {clean['asm_standalone']} standalone ASM | {clean['asm_fallback']} NM fallbacks"
    print(
        f"  Byte-Matched C++:          {bar(match_pct, color=G)} {match_pct:6.2f}%  "
        f"{D}({match_funcs} funcs{stub_note}){N}"
    )
else:
    stub_note = ""
    if clean["asm_standalone"] is not None and clean["asm_fallback"] is not None:
        stub_note = f"Standalone ASM: {clean['asm_standalone']} | NM fallbacks: {clean['asm_fallback']}"
    print(f"  Byte-Matched C++:          {D}N/A (tools/audit_binary.py unavailable) {stub_note}{N}")

# Dirtiest 5 Files by Tier 3%
if clean["dirtiest"]:
    print(f"\n{B}Dirtiest 5 Files (by Tier 3%){N}")
    print(f"  {D}{'File':<32} {'Lines':>6} {'T1%':>6} {'T2%':>6} {'T3%':>6} {'ASM':>4} {'Syms':>5} {'Ext':>4}{N}")
    for fname, lines, t1p, t2p, t3p, asm, syms, ext in clean["dirtiest"][:5]:
        short = fname if len(fname) <= 32 else "…" + fname[-31:]
        print(
            f"  {short:<32} {lines:>6} {t1p:>5}% {t2p:>5}% "
            f"{Y}{t3p:>5}%{N} {asm:>4} {syms:>5} {ext:>4}"
        )

# Active Runner Log
print(f"\n{B}Latest Log:{N}  {C}{log_src}{N}")
print(f"{B}Last Action:{N} {D}{last_action}{N}")

# Recent Commits
if commits:
    print(f"\n{B}Latest Verified Commits:{N}")
    for c in commits:
        print(c)
PY
)"

if [[ "$NO_CLEAR" != "1" && -t 1 ]]; then
  clear
fi
printf '%s\n' "$OUTPUT"
