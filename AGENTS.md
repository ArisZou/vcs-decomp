# VCS Milestone A Playbook — Logic-Complete Portable C++ (`SLUS_215.90`)

## Primary Mission (Milestone A)
Produce clean, idiomatic, logic-verified, PC-portable C++ for Rockstar Leeds *GTA: Vice City Stories* (`SLUS_215.90`).
The PS2 compiler (`ee-gcc 2.95.3`) and retail binary (`make check`, SHA1 `e5c94f578cf10b49636d4d2e8763aab2075ccab7`) are used strictly as a fast automated oracle for struct offsets, constants, control flow, and function calls—NOT for wasting time chasing PS2 register allocation.

## Scope & Strict Skip List
1. SKIP non-Rockstar libraries: Do NOT decompile stock Lua 5.0 (`lapi`, `lcode`, `lparser`, or Lua blocks mixed inside `tasks.cpp`), `libc`/`libm`/`libgcc`, Sony PS2 SDK (`sce*`), TinyXML, or low-level RenderWare (`Rw*`/`Rp*`) internals. On PC these are replaced natively (stock Lua 5.0, SDL2, `librw`).
2. SKIP splat/data fragments: Skip stubs under 16 bytes, stubs without `jr $ra`, and `.rodata` jump-table fragments.
3. TARGET Rockstar game & engine classes exclusively: `CWorld`, `CStreaming`, `CPhysical`, `CVehicle`, `CAutomobile`, `CBike`, `CPed`, `CTheScripts`, `CRunningScript`, `CPools`, `CCamera`, `CGame`, `CPlayerInfo`, Empire Building, Gang Wars, HUD, missions, and Rockstar Leeds engine modules.

## Zero-Retry Logic-Verified Rule (CRITICAL FOR SPEED)
- Compiler: `wibo tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe -x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude`
- NEVER edit `AGENTS.md`, `splat.yaml`, `asm/`, or `PROGRESS.md`. Put scratch files in `tmp/`.
- Exact match on pass 1 (0 diffs): Keep unwrapped C++ and remove `INCLUDE_ASM`.
- Logic, struct offset, constant, branch, or `jal` call mismatch: Fix the C++ until semantics are 100% verified.
- Register-only, scheduling-only, or alignment-only diff: Spend ZERO extra retries. Do NOT write `__asm__(".balign 8\n")` hacks or contort clean C++ to appease `ee-gcc 2.95.3`. Wrap cleanly on the first pass and move on immediately:

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CExample::Method() {
    ...
}
#else
INCLUDE_ASM("asm/nonmatchings/<unit>", Method);
#endif

## Mandatory Dual-Verification Gate
1. Per-function (fast, <1s): Run `python3 tools/check_logic.py <unit> <func>` (compiles `-DNON_MATCHING` AND compares `jal` calls, global refs, and non-stack struct offsets against retail ASM).
2. Per-batch pre-commit (strictly ONCE per unit batch of 10–15 functions):
   - Verify `-DNON_MATCHING` compiles cleanly for every modified `.cpp` file.
   - Verify `make -j$(nproc) && make check` passes with SHA1 `e5c94f578cf10b49636d4d2e8763aab2075ccab7`.
   - Commit the batch cleanly to `master` (interactive runs only; when invoked by a headless runner script, do NOT run `git commit` or `git push`—the runner owns commits and rollbacks).

## Reference Priority (Check Before Writing)
1. `refs/vcs-recomp/` (EXACT `SLUS_215.90` binary!): Run `python3 tools/lookup_recomp.py <addr>` to check `game/vcs/` function maps, `src/` memory hooks/offsets, and `docs/`.
2. `refs/reLCS/src/` & `refs/reVC/src/`: Use for Rockstar class names, method signatures, struct fields, and idiomatic C++ style.
3. `tmp/<unit>_ghidra.c` & `asm/nonmatchings/<unit>/<func>.s`: Use `python3 tools/slice_func.py <unit> <func>` (never grep full `ghidra_dump/decompiled.c` unless missing).
4. Shared headers (`include/`) & Proper C++ Standard (MANDATORY):
   - Always read the matching `refs/reLCS/src/` (and `refs/reVC/src/`) file BEFORE writing code.
   - Add real named fields to shared class headers in `include/` (e.g., `CPlayerInfo`, `CCamera`, `CExplosion`, `CRadar`)—do NOT leave raw `(u8*)param_1 + 0xNN` byte-offset arithmetic when a struct can be typed cleanly.
   - Use Rockstar's real function/method/variable names from `reLCS`/`reVC` (keeping a thin `FUN_00xxxxxx` forwarding wrapper only if existing `src/` callers still reference it, so `-DNON_MATCHING` compiles cleanly).

## Batching & Token Hygiene
- Work on 10–15 unwritten functions within the SAME `.cpp` unit per batch (taken from `tmp/m1_gameplay_queue.tsv (Core GTA Gameplay only — skip misc_* and PS2/Leeds plumbing)`) so headers and reference files are read once.
- When running interactively, stop cleanly after committing the unit batch so the user can `/clear` context before the next unit.

## Milestone B Mode — Byte-Matching Promotion (`tools/match_runner.py`)
When explicitly tasked with promoting an existing `#ifdef NON_MATCHING` function to an exact 0-byte match:
- Override the Zero-Retry rule for that single target function only (max 5 compile/diff iterations).
- Keep code clean and readable: do NOT add `__asm__(".balign ...")`, gratuitous `volatile`, dead dummy locals, or bogus casts just to appease `ee-gcc 2.95.3`. If a match requires ugly contortions, revert and skip.
- Remove both the `#ifdef NON_MATCHING` / `#else` / `#endif` wrapper and `INCLUDE_ASM(...)` only when `make check` matches SHA1 `e5c94f578cf10b49636d4d2e8763aab2075ccab7` and `python3 tools/check_logic.py <unit>` passes.
