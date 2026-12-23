#!/usr/bin/env python3
import http.server
import json
import os
import re
import socketserver
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_m1_queue as m1
import agy_batch as agy

GHIDRA_CACHE, SYMS_CACHE = m1.load_ghidra_and_symbols()
STATUS_CACHE = {"ts": 0.0, "data": None}
AUDIT_CACHE = {"ts": 0.0, "cleanliness": None, "binary": None}

RAW_CAST_RE = agy.RAW_CAST_RE
GHIDRA_VAR_RE = agy.GHIDRA_VAR_RE
FUNC_DEF_RE = agy.FUNC_DEF_RE
strip_else_asm = agy.strip_else_asm


def run_cmd(cmd):
    try:
        return subprocess.check_output(cmd, cwd=ROOT, stderr=subprocess.DEVNULL, text=True).strip()
    except Exception:
        return ""


def _to_int(s: str) -> int:
    return int(s.replace(",", "").strip())


def parse_cleanliness_audit():
    raw = run_cmd(["python3", "tools/audit_cleanliness.py", "src", "include", "-n", "12", "--core-only"])
    data = {
        "files_scanned": 0,
        "code_lines": 0,
        "tier1_pct": 0.0, "tier1_done": 0, "tier1_total": 0,
        "tier2_pct": 0.0, "tier2_done": 0, "tier2_total": 0,
        "tier3_pct": 0.0, "tier3_done": 0, "tier3_total": 0,
        "extern_lines": 0, "extern_pct": 0.0,
        "standalone_asm": 0, "nm_fallbacks": 0,
        "raw_hits": 0, "synth_hits": 0,
        "zero_asm_files": 0, "zero_asm_total": 0,
        "clean_t3_files": 0, "clean_t3_total": 0,
        "dirtiest": [],
    }
    in_dirtiest = False
    in_core = False
    for line in raw.splitlines():
        if line.startswith("=== Dirtiest"):
            in_dirtiest = True
            in_core = False
            continue
        if in_dirtiest and line.startswith("==="):
            in_dirtiest = False
            continue
        if line.startswith("=== Core GTA Only"):
            in_core = True
            m = re.search(r"Core GTA Only \((\d+) files,\s*([\d,]+) code lines\)", line)
            if m:
                data["files_scanned"] = int(m.group(1))
                data["code_lines"] = _to_int(m.group(2))
            continue
        if line.startswith("==="):
            in_core = False
            continue
        if in_dirtiest:
            m = re.match(
                r"^(\S+)\s+(\d+)\s+(\d+\.\d+)%\s+(\d+\.\d+)%\s+(\d+\.\d+)%\s+(\d+)\s+(\d+)\s+(\d+)\s*$",
                line.strip(),
            )
            if m:
                data["dirtiest"].append({
                    "file": m.group(1),
                    "lines": int(m.group(2)),
                    "t1": float(m.group(3)),
                    "t2": float(m.group(4)),
                    "t3": float(m.group(5)),
                    "asm": int(m.group(6)),
                    "syms": int(m.group(7)),
                    "ext": int(m.group(8)),
                })
            continue

        if not in_core:
            continue
        m = re.search(r"Tier ([123])\b.*?(\d+\.\d+)%\s+\(([\d,]+)\s*/\s*([\d,]+)\)", line)
        if m:
            t = m.group(1)
            data[f"tier{t}_pct"] = float(m.group(2))
            data[f"tier{t}_done"] = _to_int(m.group(3))
            data[f"tier{t}_total"] = _to_int(m.group(4))
            continue
        m = re.search(r"extern/decl boilerplate:\s*([\d,]+)\s+lines\s+\((\d+\.\d+)%", line)
        if m:
            data["extern_lines"] = _to_int(m.group(1))
            data["extern_pct"] = float(m.group(2))
            continue
        m = re.search(r"INCLUDE_ASM stubs:\s*([\d,]+)\s+standalone\s*\|\s*([\d,]+)\s+NON_MATCHING fallbacks", line)
        if m:
            data["standalone_asm"] = _to_int(m.group(1))
            data["nm_fallbacks"] = _to_int(m.group(2))
            continue
        m = re.search(r"Raw D_/FUN_/LAB_ hits:\s*([\d,]+)(?:\s*\(\+([\d,]+)\s+synthetic hex aliases\))?", line)
        if m:
            data["raw_hits"] = _to_int(m.group(1))
            data["synth_hits"] = _to_int(m.group(2)) if m.group(2) else 0
            continue
        m = re.search(r"Files with 0 standalone ASM:\s*(\d+)\s*/\s*(\d+)", line)
        if m:
            data["zero_asm_files"] = int(m.group(1))
            data["zero_asm_total"] = int(m.group(2))
            continue
        m = re.search(r"Files 100% Tier-3 clean:\s*(\d+)\s*/\s*(\d+)", line)
        if m:
            data["clean_t3_files"] = int(m.group(1))
            data["clean_t3_total"] = int(m.group(2))
    return data


def get_cached_audits():
    now = time.time()
    if AUDIT_CACHE["cleanliness"] is None or (now - AUDIT_CACHE["ts"]) > 20.0:
        AUDIT_CACHE["cleanliness"] = parse_cleanliness_audit()
        audit_out = run_cmd(["python3", "tools/audit_binary.py"])
        matched_pct, unmatched_pct, unsplit_pct = 18.69, 64.95, 0.4
        for line in audit_out.splitlines():
            if line.startswith("Matched C++ (src/)"):
                matched_pct = float(line.split()[4].rstrip("%"))
            elif line.startswith("Unmatched C++ (INCLUDE_ASM)"):
                unmatched_pct = float(line.split()[4].rstrip("%"))
            elif line.startswith("Unsplit Game ASM"):
                unsplit_pct = float(line.split()[5].rstrip("%"))
        AUDIT_CACHE["binary"] = (matched_pct, unmatched_pct, unsplit_pct)
        AUDIT_CACHE["ts"] = now
    return AUDIT_CACHE["cleanliness"], AUDIT_CACHE["binary"]


def classify_written_funcs(cpp_path: Path):
    txt = strip_else_asm(cpp_path.read_text(errors="ignore").splitlines())
    clean, dumb = 0, 0
    dumb_list = []
    for m in FUNC_DEF_RE.finditer(txt):
        name = m.group(1)
        if name in ("if", "for", "while", "switch", "else"):
            continue
        start = m.end() - 1
        bdepth, end = 0, start
        for idx in range(start, len(txt)):
            ch = txt[idx]
            if ch == "{":
                bdepth += 1
            elif ch == "}":
                bdepth -= 1
                if bdepth == 0:
                    end = idx + 1
                    break
        body = txt[start:end]
        is_fun = bool(re.match(r"^(?:FUN|func)_[0-9a-fA-F]+$", name.split("::")[-1]))
        has_dumb_body = bool(RAW_CAST_RE.search(body) or GHIDRA_VAR_RE.search(body))
        non_empty = [ln.strip() for ln in body.splitlines() if ln.strip() and not ln.strip().startswith("//")]
        is_thin_wrapper = (
            is_fun
            and not has_dumb_body
            and len(non_empty) <= 10
            and body.count(";") <= 4
            and not re.search(r"\b(?:for|while|switch|goto)\b", body)
            and bool(
                re.search(
                    r"(?:->|~|\bdelete\b|\bnew\b|::|(?<![A-Za-z0-9_])(?!if\b|for\b|while\b|switch\b|return\b|sizeof\b|FUN_[0-9a-fA-F]+\b|func_[0-9a-fA-F]+\b)[A-Za-z_][A-Za-z0-9_]*\s*\()",
                    body,
                )
            )
        )
        if (not is_fun and not has_dumb_body) or is_thin_wrapper:
            clean += 1
        else:
            dumb += 1
            dumb_list.append((len(body), name))
    dumb_list.sort()
    return clean, dumb, dumb_list


def detect_active_runners():
    runners = []
    if run_cmd(["pgrep", "-af", r"unify_batch\.py"]):
        runners.append("UNIFY_BATCH")
    if run_cmd(["pgrep", "-af", r"opencode_batch\.py"]):
        runners.append("OPENCODE_BATCH")
    if not runners and run_cmd(["pgrep", "-af", r"opencode run"]):
        runners.append("OPENCODE")
    if run_cmd(["pgrep", "-af", r"agy_batch\.py"]):
        runners.append("AGY_BATCH")
    return runners


def compute_status():
    remaining_stubs = 0
    total_cpp_files = 0
    clean_cpp_files = 0

    gp_clean = 0
    gp_dumb = 0
    gp_left = 0
    plumbing_left = 0
    gp_units = {}
    gp_cleanup_units = {}
    gp_total_units = 0
    gp_logic_done_units = 0
    gp_func_clean_units = 0

    for cpp in sorted((ROOT / "src").glob("*.cpp")):
        unit = cpp.stem
        total_cpp_files += 1
        txt = cpp.read_text(errors="ignore")
        c = txt.count("INCLUDE_ASM(")
        remaining_stubs += c
        if c == 0:
            clean_cpp_files += 1

        if unit in m1.BANNED_UNITS:
            continue

        _, unwritten = m1.parse_cpp_stubs(cpp)
        unit_real = []
        for asm_dir, fn in unwritten:
            sz, is_real = m1.inspect_asm(ROOT / asm_dir / f"{fn}.s", GHIDRA_CACHE, SYMS_CACHE, fn)
            if is_real:
                unit_real.append((sz, fn))

        is_plumbing = unit.startswith("misc_") or unit in m1.PLUMBING_UNITS
        if is_plumbing:
            plumbing_left += len(unit_real)
            continue

        gp_total_units += 1
        u_clean, u_dumb, u_dumb_list = classify_written_funcs(cpp)
        gp_clean += u_clean
        gp_dumb += u_dumb
        gp_left += len(unit_real)

        if not unit_real:
            gp_logic_done_units += 1
            if u_dumb == 0:
                gp_func_clean_units += 1
            else:
                gp_cleanup_units[unit] = (u_dumb_list, u_clean, u_dumb)
        else:
            unit_real.sort()
            gp_units[unit] = (unit_real, u_clean, u_dumb)

    gp_written = gp_clean + gp_dumb
    gp_total = max(1, gp_written + gp_left)
    logic_pct = round((gp_written / gp_total) * 100, 1)
    func_clean_pct = round((gp_clean / gp_total) * 100, 1)

    cleanliness, (matched_pct, unmatched_pct, unsplit_pct) = get_cached_audits()

    if gp_units:
        next_mode = "decomp"
        ordered_gp = sorted(gp_units.items(), key=lambda kv: (len(kv[1][0]), sum(x[0] for x in kv[1][0])))
        next_units = [
            {
                "unit": u,
                "left": len(funcs),
                "bytes": sum(sz for sz, _ in funcs),
                "clean": uc,
                "dumb": ud,
                "funcs": [f"{fn} ({sz}B)" for sz, fn in funcs[:5]],
            }
            for u, (funcs, uc, ud) in ordered_gp[:12]
        ]
        units_left = len(ordered_gp)
    else:
        next_mode = "cleanup"
        ordered_cleanup = sorted(
            gp_cleanup_units.items(),
            key=lambda kv: (len(kv[1][0]), sum(x[0] for x in kv[1][0])),
        )
        next_units = [
            {
                "unit": u,
                "left": len(funcs),
                "bytes": sum(sz for sz, _ in funcs),
                "clean": uc,
                "dumb": ud,
                "funcs": [f"{fn} ({sz} chars)" for sz, fn in funcs[:5]],
            }
            for u, (funcs, uc, ud) in ordered_cleanup[:12]
        ]
        units_left = len(ordered_cleanup)

    git_raw = run_cmd(["git", "log", "-n", "12", "--pretty=format:%h|%ar|%s"])
    commits = []
    for row in git_raw.splitlines():
        parts = row.split("|", 2)
        if len(parts) == 3:
            commits.append({"hash": parts[0], "when": parts[1], "msg": parts[2]})

    runners = detect_active_runners()
    wt_status = run_cmd(["git", "status", "-s"]) or "(clean working tree)"

    return {
        "runners": runners,
        "next_mode": next_mode,
        "gameplay": {
            "clean_funcs": gp_clean,
            "dumb_funcs": gp_dumb,
            "written_funcs": gp_written,
            "unwritten_funcs": gp_left,
            "total_funcs": gp_total,
            "logic_pct": logic_pct,
            "func_clean_pct": func_clean_pct,
            "plumbing_left": plumbing_left,
            "logic_done_units": gp_logic_done_units,
            "func_clean_units": gp_func_clean_units,
            "total_units": gp_total_units,
            "units_left": units_left,
        },
        "cleanliness": cleanliness,
        "binary": {
            "matched_pct": matched_pct,
            "unmatched_pct": unmatched_pct,
            "unsplit_pct": unsplit_pct,
            "remaining_stubs": remaining_stubs,
            "clean_files": clean_cpp_files,
            "total_files": total_cpp_files,
        },
        "next_units": next_units,
        "commits": commits,
        "wt_status": wt_status,
    }


def get_status():
    now = time.time()
    if STATUS_CACHE["data"] is None or (now - STATUS_CACHE["ts"]) > 8.0:
        STATUS_CACHE["data"] = compute_status()
        STATUS_CACHE["ts"] = now
    return STATUS_CACHE["data"]


HTML_PAGE = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>vcs-decomp — Honest Progress Mission Control</title>
<style>
  :root {
    --bg: #0d1117; --card: #161b22; --border: #30363d;
    --text: #e6edf3; --muted: #8b949e; --green: #3fb950;
    --blue: #58a6ff; --amber: #d29922; --purple: #bc8cff; --red: #f85149;
  }
  * { box-sizing: border-box; }
  body { margin: 0; padding: 20px; font-family: system-ui, -apple-system, sans-serif; background: var(--bg); color: var(--text); }
  .wrap { max-width: 1380px; margin: 0 auto; display: grid; gap: 16px; }
  .header { display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 12px; }
  .title { font-size: 1.4rem; font-weight: 700; display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
  .badge { padding: 4px 10px; border-radius: 999px; font-size: 0.78rem; font-weight: 600; }
  .live { background: rgba(63,185,80,.15); color: var(--green); border: 1px solid rgba(63,185,80,.4); }
  .idle { background: rgba(139,148,158,.15); color: var(--muted); border: 1px solid var(--border); }
  .grid-3 { display: grid; grid-template-columns: repeat(auto-fit, minmax(340px, 1fr)); gap: 16px; }
  .grid-2 { display: grid; grid-template-columns: repeat(auto-fit, minmax(440px, 1fr)); gap: 16px; }
  .grid-units { display: grid; grid-template-columns: repeat(auto-fit, minmax(220px, 1fr)); gap: 10px; }
  .card { background: var(--card); border: 1px solid var(--border); border-radius: 12px; padding: 18px; }
  .card h2 { margin: 0 0 10px; font-size: 0.8rem; text-transform: uppercase; letter-spacing: .05em; color: var(--muted); display: flex; justify-content: space-between; gap: 8px; }
  .big { font-size: 1.75rem; font-weight: 800; margin: 4px 0; display: flex; align-items: baseline; flex-wrap: wrap; gap: 6px; }
  .sub { color: var(--muted); font-size: 0.82rem; line-height: 1.45; }
  .bar { height: 11px; background: #21262d; border-radius: 999px; overflow: hidden; display: flex; margin: 10px 0 8px; }
  .bar-sm { height: 7px; background: #21262d; border-radius: 999px; overflow: hidden; margin: 4px 0 8px; }
  .seg-green { background: var(--green); transition: width .4s; }
  .seg-blue { background: var(--blue); transition: width .4s; }
  .seg-amber { background: var(--amber); transition: width .4s; }
  .tier-row { display: flex; justify-content: space-between; font-size: 0.8rem; color: var(--muted); }
  .tier-row strong { color: var(--text); }
  .legend { display: flex; flex-wrap: wrap; gap: 12px; font-size: 0.8rem; color: var(--muted); }
  .dot { width: 9px; height: 9px; border-radius: 50%; display: inline-block; margin-right: 5px; }
  .u-card { background: #0d1117; border: 1px solid var(--border); border-radius: 10px; padding: 10px 12px; }
  .u-top { display: flex; justify-content: space-between; align-items: baseline; gap: 6px; font-weight: 700; font-size: 0.88rem; margin-bottom: 4px; }
  .u-count { color: var(--blue); font-size: 0.76rem; white-space: nowrap; flex-shrink: 0; }
  .u-qual { font-size: 0.74rem; color: var(--muted); margin-bottom: 5px; }
  .u-funcs { font-family: monospace; font-size: 0.72rem; color: var(--muted); line-height: 1.4; }
  table { width: 100%; border-collapse: collapse; font-size: 0.8rem; }
  th, td { text-align: right; padding: 6px 6px; border-bottom: 1px solid #21262d; }
  th:first-child, td:first-child { text-align: left; font-family: monospace; }
  th { color: var(--muted); font-size: 0.74rem; text-transform: uppercase; letter-spacing: .04em; }
  .commits { list-style: none; padding: 0; margin: 0; display: grid; gap: 8px; }
  .commits li { display: flex; justify-content: space-between; gap: 10px; font-size: 0.82rem; border-bottom: 1px solid #21262d; padding-bottom: 6px; }
  .hash { font-family: monospace; color: var(--purple); }
  pre { background: #0d1117; border: 1px solid var(--border); border-radius: 8px; padding: 12px; font-size: 0.78rem; line-height: 1.45; max-height: 280px; overflow: auto; margin: 0; color: #c9d1d9; }
</style>
</head>
<body>
<div class="wrap">
  <div class="header">
    <div class="title">GTA: Vice City Stories (SLUS_215.90) <span id="runner-badge" class="badge idle">CHECKING...</span></div>
    <div class="sub" id="updated">Refreshing every 5s</div>
  </div>

  <div class="grid-3">
    <div class="card">
      <h2>True Cleanliness (Core GTA Only)</h2>
      <div class="big">
        <span style="color:var(--green)" id="t3-pct">--%</span> <span class="sub">Tier-3 Named</span>
        <span class="sub">·</span>
        <span style="color:var(--amber);font-size:1.3rem" id="raw-hits">--</span> <span class="sub">raw syms</span>
      </div>
      <div class="tier-row"><span>Tier 1 — No Ghidra locals</span><strong id="t1-lbl">--%</strong></div>
      <div class="bar-sm"><div id="t1-bar" class="seg-green" style="width:0%;height:100%"></div></div>
      <div class="tier-row"><span>Tier 2 — + No raw offsets</span><strong id="t2-lbl">--%</strong></div>
      <div class="bar-sm"><div id="t2-bar" class="seg-blue" style="width:0%;height:100%"></div></div>
      <div class="tier-row"><span>Tier 3 — + Fully named real symbols</span><strong id="t3-lbl">--%</strong></div>
      <div class="bar-sm"><div id="t3-bar" class="seg-amber" style="width:0%;height:100%"></div></div>
      <div class="sub">
        <code>extern</code> boilerplate: <strong id="ext-lbl">-</strong> ·
        100% Tier-3 files: <strong id="t3-files">-</strong>
      </div>
    </div>

    <div class="card">
      <h2>Core GTA Gameplay (95 Units — Function-Level)</h2>
      <div class="big">
        <span style="color:var(--blue)" id="logic-pct">--%</span> <span class="sub">Logic</span>
        <span class="sub">|</span>
        <span style="color:var(--green)" id="func-clean-pct">--%</span> <span class="sub">Funcs Cleaned*</span>
      </div>
      <div class="sub">
        Logic-written units: <strong id="units-done">-</strong>/<span id="units-total">-</span> ·
        0-Ghidra-C units: <strong id="units-clean">-</strong>
      </div>
      <div class="bar">
        <div id="gp-clean-bar" class="seg-green" style="width:0%"></div>
        <div id="gp-dumb-bar" class="seg-blue" style="width:0%"></div>
      </div>
      <div class="legend">
        <span><i class="dot" style="background:var(--green)"></i>Cleaned funcs: <strong id="lbl-clean">-</strong></span>
        <span><i class="dot" style="background:var(--blue)"></i>Ghidra-C funcs: <strong id="lbl-dumb">-</strong></span>
        <span><i class="dot" style="background:#21262d;border:1px solid #444"></i>Unwritten: <strong id="lbl-unwritten">-</strong></span>
      </div>
      <div class="sub" style="margin-top:8px">
        *Includes named funcs that still call raw <code>FUN_/D_</code> (see Tier 3).<br>
        Skipped misc_*/PS2 plumbing unwritten: <strong id="lbl-plumb">-</strong>
      </div>
    </div>

    <div class="card">
      <h2>Retail PS2 Binary Oracle (3.67 MB .text)</h2>
      <div class="big">
        <span id="matched-pct">--%</span> <span class="sub">Byte-Matched (<span id="clean-files">-</span>/<span id="total-files">-</span> 0-ASM)</span>
      </div>
      <div class="bar">
        <div id="bar-matched" class="seg-green" style="width:0%"></div>
        <div id="bar-unmatched" class="seg-blue" style="width:0%"></div>
        <div id="bar-unsplit" class="seg-amber" style="width:0%"></div>
      </div>
      <div class="legend" style="margin-bottom:10px">
        <span><i class="dot" style="background:var(--green)"></i>Matched: <strong id="lbl-matched">-</strong></span>
        <span><i class="dot" style="background:var(--blue)"></i>INCLUDE_ASM: <strong id="lbl-unmatched">-</strong></span>
        <span><i class="dot" style="background:var(--amber)"></i>Unsplit: <strong id="lbl-unsplit">-</strong></span>
      </div>
      <div class="sub">
        <code>INCLUDE_ASM</code> split (<strong id="lbl-stubs">-</strong> total):<br>
        • <code>NON_MATCHING</code> fallbacks: <strong id="lbl-nm">-</strong> (C++ written, kept for SHA1)<br>
        • Standalone ASM stubs: <strong id="lbl-standalone">-</strong> (misc_*/plumbing/Lua)
      </div>
    </div>
  </div>

  <div class="grid-2">
    <div class="card">
      <h2 id="next-units-title">Next Core Gameplay Units</h2>
      <div class="grid-units" id="next-units"></div>
    </div>
    <div class="card">
      <h2>Dirtiest Files by Tier 3% (min 20 lines)</h2>
      <table>
        <thead>
          <tr><th>File</th><th>Lines</th><th>T1%</th><th>T2%</th><th>T3%</th><th>Syms</th><th>Ext</th></tr>
        </thead>
        <tbody id="dirtiest-body"></tbody>
      </table>
    </div>
  </div>

  <div class="grid-2">
    <div class="card">
      <h2>Recent Verified Commits (master)</h2>
      <ul class="commits" id="commits"></ul>
    </div>
    <div class="card">
      <h2>Live Working Tree (git status -s)</h2>
      <pre id="wt-status">Loading...</pre>
    </div>
  </div>
</div>

<script>
const esc = s => String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;');
const fmt = n => Number(n || 0).toLocaleString();

async function refresh() {
  try {
    const res = await fetch('/api/status');
    const d = await res.json();

    const badge = document.getElementById('runner-badge');
    const active = d.runners && d.runners.length > 0;
    badge.textContent = active ? d.runners.join(' + ') + ' LIVE' : 'IDLE';
    badge.className = 'badge ' + (active ? 'live' : 'idle');

    const c = d.cleanliness;
    document.getElementById('t3-pct').textContent = c.tier3_pct.toFixed(2) + '%';
    const synthSuffix = c.synth_hits > 0 ? ` (+${fmt(c.synth_hits)} synthetic)` : '';
    document.getElementById('raw-hits').textContent = fmt(c.raw_hits) + synthSuffix;
    document.getElementById('t1-lbl').textContent = `${c.tier1_pct.toFixed(2)}% (${fmt(c.tier1_done)}/${fmt(c.tier1_total)})`;
    document.getElementById('t2-lbl').textContent = `${c.tier2_pct.toFixed(2)}% (${fmt(c.tier2_done)}/${fmt(c.tier2_total)})`;
    document.getElementById('t3-lbl').textContent = `${c.tier3_pct.toFixed(2)}% (${fmt(c.tier3_done)}/${fmt(c.tier3_total)})`;
    document.getElementById('t1-bar').style.width = c.tier1_pct + '%';
    document.getElementById('t2-bar').style.width = c.tier2_pct + '%';
    document.getElementById('t3-bar').style.width = c.tier3_pct + '%';
    document.getElementById('ext-lbl').textContent = `${fmt(c.extern_lines)} lines (${c.extern_pct.toFixed(1)}%)`;
    document.getElementById('t3-files').textContent = `${c.clean_t3_files}/${c.clean_t3_total}`;

    const g = d.gameplay;
    const gTot = Math.max(1, g.total_funcs);
    document.getElementById('logic-pct').textContent = g.logic_pct + '%';
    document.getElementById('func-clean-pct').textContent = g.func_clean_pct + '%';
    document.getElementById('units-done').textContent = g.logic_done_units;
    document.getElementById('units-total').textContent = g.total_units;
    document.getElementById('units-clean').textContent = g.func_clean_units;
    document.getElementById('gp-clean-bar').style.width = (g.clean_funcs / gTot * 100) + '%';
    document.getElementById('gp-dumb-bar').style.width = (g.dumb_funcs / gTot * 100) + '%';
    document.getElementById('lbl-clean').textContent = fmt(g.clean_funcs);
    document.getElementById('lbl-dumb').textContent = fmt(g.dumb_funcs);
    document.getElementById('lbl-unwritten').textContent = fmt(g.unwritten_funcs);
    document.getElementById('lbl-plumb').textContent = fmt(g.plumbing_left);

    const b = d.binary;
    document.getElementById('matched-pct').textContent = b.matched_pct + '%';
    document.getElementById('clean-files').textContent = b.clean_files;
    document.getElementById('total-files').textContent = b.total_files;
    document.getElementById('bar-matched').style.width = b.matched_pct + '%';
    document.getElementById('bar-unmatched').style.width = b.unmatched_pct + '%';
    document.getElementById('bar-unsplit').style.width = b.unsplit_pct + '%';
    document.getElementById('lbl-matched').textContent = b.matched_pct + '%';
    document.getElementById('lbl-unmatched').textContent = b.unmatched_pct + '%';
    document.getElementById('lbl-unsplit').textContent = b.unsplit_pct + '%';
    document.getElementById('lbl-stubs').textContent = fmt(b.remaining_stubs);
    document.getElementById('lbl-nm').textContent = fmt(c.nm_fallbacks);
    document.getElementById('lbl-standalone').textContent = fmt(c.standalone_asm);

    const isCleanup = d.next_mode === 'cleanup';
    document.getElementById('next-units-title').textContent = isCleanup
      ? `Remaining Ghidra-C Funcs (${g.units_left} units left)`
      : `Next Unwritten Stubs (${g.units_left} units left)`;
    const unitLabel = isCleanup ? 'to clean' : 'left';
    document.getElementById('next-units').innerHTML = d.next_units.slice(0, 8).map(u => `
      <div class="u-card">
        <div class="u-top"><span>${esc(u.unit)}</span><span class="u-count">${u.left} ${unitLabel} (${(u.bytes/1024).toFixed(1)} KB)</span></div>
        <div class="u-qual">Clean: <strong style="color:var(--green)">${u.clean}</strong> · Ghidra-C: <strong style="color:var(--blue)">${u.dumb}</strong></div>
        <div class="u-funcs">${u.funcs.map(esc).join('<br>')}</div>
      </div>
    `).join('');

    document.getElementById('dirtiest-body').innerHTML = (c.dirtiest || []).slice(0, 10).map(r => `
      <tr>
        <td>${esc(r.file)}</td>
        <td>${fmt(r.lines)}</td>
        <td>${r.t1.toFixed(1)}%</td>
        <td>${r.t2.toFixed(1)}%</td>
        <td style="color:${r.t3 < 35 ? 'var(--red)' : r.t3 < 65 ? 'var(--amber)' : 'var(--green)'};font-weight:700">${r.t3.toFixed(1)}%</td>
        <td>${fmt(r.syms)}</td>
        <td>${fmt(r.ext)}</td>
      </tr>
    `).join('');

    document.getElementById('commits').innerHTML = d.commits.map(cm =>
      `<li><span><span class="hash">${esc(cm.hash)}</span> ${esc(cm.msg)}</span><span class="sub" style="white-space:nowrap">${esc(cm.when)}</span></li>`
    ).join('');

    document.getElementById('wt-status').textContent = d.wt_status;
    document.getElementById('updated').textContent = 'Updated ' + new Date().toLocaleTimeString();
  } catch (e) {}
}
refresh();
setInterval(refresh, 5000);
</script>
</body>
</html>
"""


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/api/status":
            payload = json.dumps(get_status()).encode("utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(payload)))
            self.end_headers()
            self.wfile.write(payload)
        else:
            body = HTML_PAGE.encode("utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

    def log_message(self, format, *args):
        pass


if __name__ == "__main__":
    port = int(os.environ.get("PORT", "8765"))
    socketserver.TCPServer.allow_reuse_address = True
    with socketserver.TCPServer(("0.0.0.0", port), Handler) as httpd:
        print(f"vcs-decomp dashboard running at http://localhost:{port}")
        httpd.serve_forever()
