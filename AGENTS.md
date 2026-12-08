# VCS Logic-Verified Decompilation Playbook (`SLUS_215.90`)

## Project Goal
Produce clean, verified, PC-portable C++ for Rockstar Leeds *GTA: Vice City Stories* (`SLUS_215.90`) while keeping the PS2 build 100% byte-identical (`make check` SHA1 `e5c94f578cf10b49636d4d2e8763aab2075ccab7`) as an automated structural and logic oracle.

## Scope & Priority (CRITICAL)
1. **SKIP all non-Rockstar libraries:** Do NOT decompile or match any remaining stock **Lua 5.0** (`lcode`, `lparser`, etc.), `libc`/`libm`/`libgcc`, Sony **PS2 SDK** (`sce*`), or low-level **RenderWare** (`Rw*`/`Rp*`) internals. On PC, these are replaced natively (stock Lua 5.0, libc, SDL2, `librw`).
2. **TARGET Rockstar game & engine classes exclusively:** Focus strictly on VCS game logic and engine classes (`CWorld`, `CStreaming`, `CPhysical`, `CVehicle`, `CPed`, `CTheScripts`, `CRunningScript`, `CPools`, `CCamera`, `CGame`, `CPlayerInfo`, Empire Building, Gang Wars, HUD, missions).

## Logic-Verified Functional Mode (The 2-Retry Rule)
- **Compiler:** `wibo tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe -x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude`
- **Every function must be compiled with `ee-gcc2.95.3` and checked with `diff.py`** to guarantee struct offsets, constants, branches, and function calls match the retail binary.
- **Exact match (0 diffs):** Keep the C++ implementation directly and remove `INCLUDE_ASM`.
- **Logic, offset, constant, or call mismatch:** Fix the C++ and re-check until the semantics match.
- **Register-only or scheduling-only mismatch:** Spend at most **2 retries** trying to match register allocation (`$v0` vs `$v1`) or instruction order. If the logic, offsets, and calls are verified identical after 2 attempts, wrap it cleanly and move on immediately:

    #ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
    void CExample::Method() {
        ...
    }
    #else
    INCLUDE_ASM("asm/nonmatchings/<unit>", Method);
    #endif

- **PS2 Integrity Gate:** With `NON_MATCHING` undefined (default), `make -j$(nproc) && make check` MUST pass with SHA1 `e5c94f578cf10b49636d4d2e8763aab2075ccab7` after every completed unit.

## Known `ee-gcc2.95.3` Patterns
- `-fopt-stack` emits 64-bit `sd`/`ld` for callee-saved GPRs instead of 128-bit `sq`/`lq`.
- `u64` bitfields pack LSB-first up to the 64-bit boundary, followed by adjacent `u8` bitfields (`include/CEntity.h`).
- Destructors use GCC 2.95.x `__in_chrg` deleting-destructor convention.
- Keep PS2 hardware calls (`sceGs*`, `sceDma*`, `sceCd*`, `sceSif*`, VU0/VU1) isolated behind thin platform headers.

## Local Reference Assets (Already on Disk)
- **`refs/reLCS/src/` & `refs/reVC/src/`:** Closest architectural blueprints for Rockstar Leeds VCS class layouts, field offsets, and method names.
- **`ghidra_dump/decompiled.c`:** Pre-exported Ghidra C pseudocode for all 9,559 functions.
- **`ghidra_dump/strings.txt`:** All `.rodata` strings mapped to referencing functions.

## Code Quality & Anti-Slop Standards (Mandatory)
1. **Check `refs/reLCS` & `refs/reVC` FIRST:** Before writing or renaming any function, search `refs/reLCS/src/` and `refs/reVC/src/` for the matching class, method, field offsets, and variable names. Never leave raw `FUN_00xxxxxx` or `D_00xxxxxx` names when the Rockstar name is known.
2. **Use shared headers (`include/`), never local throwaway structs:** Never define fake local structs or raw pointer-offset hacks inside a `.cpp` function to access game objects. Put real struct/class fields in the shared headers under `include/`.
3. **Human-readable C++ over compiler gymnastics:** Write natural C++ matching Rockstar's style in `reLCS`/`reVC`. If clean C++ differs only in register choice or instruction scheduling after 2 retries, wrap it in `#ifdef NON_MATCHING` instead of contorting the code.

## Token-Saving Fast Workflow (Mandatory)
1. **Gather context in 1 command:** Run `python3 tools/dump_unit.py <unit>` ONCE per unit instead of multiple `rg`/`cat`/`sed` calls.
2. **Verify in 1 command:** Run `python3 tools/check_unit.py <unit>` to compile ONLY that `.o`, diff active C++ functions, and auto-run full `make check` + SHA1 when green.
3. **Leave `PROGRESS.md` untouched:** Do not read, edit, or pick units from `PROGRESS.md`; progress is tracked automatically via git history, `tools/check_unit.py`, and the active `QUEUE_WAVE*.txt` file.
4. **Keep sessions lean:** Finish the assigned unit (or 1-2 Rockstar classes in manual sessions), verify with `--full`, and stop cleanly.

## Workflow & Token Optimization Rules (Mandatory)
1. **Hard 2-Attempt Cap on Register/Scheduling Diffs:** If a function compiles cleanly and matches original control flow/logic, spend at most **2 edits** attempting to resolve pure register-allocation or instruction-scheduling differences. If it still differs, immediately wrap it in `NON_MATCHING` (`INCLUDE_ASM` with `.balign 8` if required) and move to the next function. Leave pure register swaps for Phase 2/3 (`decomp-permuter`).
2. **Two-Tier Build Verification:**
   - **During iteration:** Run `python3 tools/check_unit.py <unit>` (fast single-`.o` compile and diff only).
   - **Pre-commit gate:** Run `python3 tools/check_unit.py <unit> --full` (full binary link + SHA1 verification) **strictly once** right before `git commit`. Never run `--full` after intermediate edits.
3. **No Raw Ghidra Grepping:** Immediately after `make split`, run `python3 tools/dump_unit.py <unit> && python3 tools/slice_ghidra.py <unit>` and read `tmp/<unit>_ghidra.c`. Do not run `rg` across `ghidra_dump/decompiled.c` unless a specific symbol is reported missing by `slice_ghidra.py`.
4. **Strict Queue Order:** Do not scan random `asm/main_*.s` files or `PROGRESS.md` to choose the next unit. Work strictly on the unit assigned by your prompt or the top unchecked `[ ]` item in the active `QUEUE_WAVE*.txt` file.

## Discovered `ee-gcc 2.95.3` Byte-Matching Idioms
- **Trailing alignment `nop` before `INCLUDE_ASM`:** Add `__asm__(".balign 8\n");` immediately before `INCLUDE_ASM(...)` when a matched C++ function precedes an assembly stub and has a single trailing `nop` mismatch.
- **4-float vector copies (`lqc2`/`sqc2` or 4-word moves):** Use `CVectorPad` (`include/CVector.h`) instead of manual component-by-component copies.
- **Large `u64` bitfield clears:** Split into `~1ULL` and `~0x0080040080000000ULL` style masks when single-mask clears emit wrong immediate loads.
- **Pointer vs. array indexing & `switch` layout:** Avoid caching struct sub-pointers (`driver`/`pass`) across branches when the binary reloads from base; convert `if/else` chains on dense enum/door IDs into `switch` statements to match jump-table/branch ordering.
