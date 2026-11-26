# VCS Matching Decompilation Playbook (`SLUS_215.90`)

## Build & Verification Rules
- **Compiler:** `wibo tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe -x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude`
- **Target Binary Payload:** `skip=0x1000`, `count=0x3cd0a8`, SHA1 `e5c94f578cf10b49636d4d2e8763aab2075ccab7`.
- **Single-Function Diff:** `.venv/bin/python tools/asm-differ/diff.py -mo --no-pager --format plain <func>`
- **Full Integrity Gate:** `make -j$(nproc) && make check` (must pass after every completed `.cpp` unit).

## Known `ee-gcc2.95.3` Codegen Patterns
- **Prologue/Epilogue:** `-fopt-stack` emits 64-bit `sd`/`ld` for callee-saved GPRs instead of 128-bit `sq`/`lq`.
- **Bitfields:** `u64` bitfields pack LSB-first up to the 64-bit boundary, followed by adjacent `u8` bitfields (see `include/CEntity.h` offsets `0x58`–`0x5A`).
- **Loops:** Countdown loops (`for (i = n - 1; i >= 0; i--)` or `while (n--)`) often match register allocation where incrementing loops do not; tight R5900 loops are padded to 6 instructions by `tools/fix_ee_s.py`.
- **Destructors & Vtables:** Uses GCC 2.95.x `__in_chrg` deleting-destructor convention rather than Itanium ABI.

## High-Speed Decompilation Shortcuts
1. **Stock Lua 5.0 (`0x2A7858`+):** Rockstar Leeds embedded stock MIT-licensed Lua 5.0 (`lfunc`, `lvm`, `lapi`, `ltable`, `lparser`, `lstring`, `lgc`, `ldo`, `lmem`, `lstate`). Match contiguous Lua 5.0 files using standard Lua 5.0 structures and conventions rather than guessing from scratch.
2. **GTA: Vice City (`reVC`) Engine Architecture:** Core classes (`CPlaceable`, `CEntity`, `CPhysical`, `CBuilding`, `CDummy`, `CVehicle`, `CPed`, `CPool`, `CPtrList`, `CMatrix`, `CVector`, `CStreaming`, `CTheScripts`, `CRunningScript`) closely mirror *GTA: Vice City* (`reVC`) field layouts and method names.
3. **Ghidra Headless Dumps (`ghidra_proj/`):** For large or complex functions, run Ghidra's headless analyzer (`analyzeHeadless ghidra_proj ...`) to dump C pseudocode, `.rodata` vtables, and string xrefs instead of reading raw MIPS assembly line-by-line.
4. **PC-Port Readiness & `NON_MATCHING`:** Keep PS2 SDK calls (`sceGs*`, `sceDma*`, `sceCd*`, `sceSif*`, VU0/VU1) isolated in platform headers. If a complex function matches functionally but has a stubborn 1–2 instruction register swap after 3 attempts, wrap the matching `INCLUDE_ASM` and `#ifdef NON_MATCHING` C++ implementation so progress never stalls, and move on to the next function.

## Local Reference & Ghidra Dumps (Already on Disk)
- **`refs/lua-5.0/src/`:** Official Lua 5.0 C source (`lfunc.c`, `lvm.c`, `lapi.c`, `ltable.c`, `lparser.c`, `lstring.c`, `lgc.c`, `ldo.c`, `lmem.c`, `lstate.c`, etc.) for matching the embedded Lua VM starting around `0x2A7858`.
- **`refs/reVC/src/` & `refs/re3/src/`:** *GTA: Vice City* and *GTA III* C++ source for matching Rockstar's core engine classes, field layouts, and method signatures.
- **`ghidra_dump/decompiled.c`:** Pre-exported Ghidra C pseudocode for all 9,559 functions in `SLUS_215.90` (grep by function name or address before reading raw `.s` files).
- **`ghidra_dump/strings.txt`:** All `.rodata` strings mapped to their referencing functions.

## Token-Saving Fast Workflow (Mandatory)
- **Before writing C++ for any translation unit:** Run `python3 tools/dump_unit.py <unit>` ONCE to get all function names, Ghidra pseudocode, and referenced strings instead of running multiple `rg`/`cat`/`sed` calls.
- **While iterating on C++ functions:** Run `python3 tools/check_unit.py <unit>` to compile ONLY that `.o` file and diff active C++ functions. It automatically runs `make -j$(nproc) && make check` and checks SHA1 once all active C++ functions match.
- **Keep sessions lean:** Finish 1–2 translation units, update `PROGRESS.md`, and pause cleanly so sessions can be reset without bloating context.

