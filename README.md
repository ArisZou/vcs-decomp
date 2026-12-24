# vcs-decomp

A clean, logic-verified **C++ decompilation** of Rockstar Leeds' *Grand Theft Auto: Vice City Stories* (**PS2 USA, `SLUS_215.90`**).

> **No game data or disc images are included in this repository.** You must supply your own legally obtained copy of `SLUS_215.90` to build or verify against the retail binary.

---

## How This Differs from Other VCS Projects

Most public *Vice City Stories* projects are **static recompilations**—they translate machine instructions into runnable C++ to get a native port up and running quickly. **`vcs-decomp` is a true source decompilation**: the goal is human-readable, class-structured, PC-portable C++ (using real Rockstar class names, headers, and typed structs) rather than translated assembly.

| Project | Platform | Approach | Goal |
| :--- | :--- | :--- | :--- |
| **`ArisZou/vcs-decomp`** *(this repo)* | PS2 (`SLUS_215.90`) | **C++ Decompilation** | Readable, class-structured, logic-verified source code |
| `gothamor/gta-vcs-recomp` | PS2 (`SLUS_215.90`) | Static Recompilation | Native Windows/Linux port |
| `vancevcs/VCSPC` | PSP (`ULUS10160`) | Port / Recompilation | PC-style port with mouse/WASD, HD textures, enhancements |
| `OverkillLabs3/vice-city-stories-recomp` | PSP | Static Recompilation | Native Windows/macOS port *(archived Dec 2026)* |
| `codepdbh/PSPRecomp-VCS-Android` | PSP (`ULUS10160` / `ULES00502`) | Static Recompilation | Android ARM64/ARMv7 port |

If you just want to **play** VCS natively on PC or Android right now, use one of the recomp projects above. If you want to **read, study, mod, or port actual game logic** (e.g., `CPlayerInfo`, `CVehicle`, `CPed`, `CWorld`, Empire Building, Gang Wars, HUD, missions), that is what this repo is built for.

---

## Current Progress *(as of Dec 24, 2026)*

### Code Cleanliness (`tools/audit_cleanliness.py`)
**Core GTA Only** (`209` files, `165,579` code lines — excludes Lua/`misc_*` and `extern`/decl boilerplate):
* **Tier 1 — No Ghidra locals:** `99.25%` (`164,345 / 165,579`)
* **Tier 2 — + No raw offsets:** `97.90%` (`162,100 / 165,579`)
* **Tier 3 — + Fully named (real):** `86.73%` (`143,605 / 165,579`)
* **`INCLUDE_ASM` stubs:** `746` standalone | `3,725` `NON_MATCHING` fallbacks
* **Raw `D_`/`FUN_`/`LAB_` hits:** `21,190` (**`0`** synthetic hex aliases)
* **Files with 0 standalone ASM:** `119 / 209` | **100% Tier-3 clean:** `84 / 209`
* **`extern`/decl boilerplate:** `20,939` lines (`11.2%` of non-comment lines, excluded above)

**Repo-Wide** (`265` files, `173,560` code lines):
* **Tier 1:** `99.02%` | **Tier 2:** `97.53%` | **Tier 3:** `85.63%` (`148,625 / 173,560`)
* **`INCLUDE_ASM` stubs:** `1,310` standalone | `3,938` `NON_MATCHING` fallbacks
* **Raw `D_`/`FUN_`/`LAB_` hits:** `23,766` (**`0`** synthetic hex aliases)
* **Files with 0 standalone ASM:** `140 / 265` | **100% Tier-3 clean:** `90 / 265`

### Retail PS2 Binary Oracle (`3,671,376` bytes `.text` — `tools/audit_binary.py`)
* **Matched C++ (`src/`):** `18.69%` `.text` (`22.24%` game est., `686,280` B, `6,713` funcs)
* **Unmatched C++ (`INCLUDE_ASM`):** `64.95%` `.text` (`77.28%` game est., `2,384,528` B, `5,272` funcs)
* **Unsplit Game ASM (`main_*.s`):** `0.40%` `.text` (`0.48%` game est., `14,792` B, `3` chunks)
* **PS2 SDK / Runtime:** `15.94%` `.text` (`585,200` B, `8` SDK `.o`)
* **Total Split C++ (`src/`):** `83.64%` `.text` (`99.52%` game est., `3,070,808` B, `171` units)

*(Note: Core GTA cleanliness excludes third-party Lua and `misc_*` units. Synthetic hex-alias refactors have been removed so remaining unknowns stay grep-able as `FUN_*`/`D_*`.)*

---

## Methodology: Logic-First, Zero-Retry Oracle

Rather than spending time fighting `ee-gcc 2.95.3` register allocation or instruction scheduling quirks, this project uses the retail PS2 binary (**SHA-1:** `e5c94f578cf10b49636d4d2e8763aab2075ccab7`) strictly as a fast automated **semantic oracle**:

1. **Exact pass-1 matches** are kept unwrapped in `src/` with `INCLUDE_ASM` removed.
2. **Logic-verified functions** with register/scheduling-only diffs are wrapped cleanly inside `#ifdef NON_MATCHING` while keeping the retail `#else INCLUDE_ASM(...)` side intact so `make check` continues to match the retail binary byte-for-byte.
3. **Dual verification** runs on every unit batch:
   * `python3 tools/check_logic.py <unit> <func>` — compiles `-DNON_MATCHING` with `ee-gcc 2.95.3` (via `wibo`) and compares `jal` calls, global symbol references, and non-stack struct offsets against retail ASM.
   * `make -j$(nproc) && make check` — verifies the retail PS2 binary SHA-1.

### Scope
* **Included:** Rockstar game and engine modules (`CWorld`, `CStreaming`, `CPhysical`, `CVehicle`, `CAutomobile`, `CBike`, `CPed`, `CTheScripts`, `CRunningScript`, `CPools`, `CCamera`, `CGame`, `CPlayerInfo`, Empire Building, Gang Wars, HUD, missions, etc.).
* **Skipped:** Stock Lua 5.0, `libc`/`libm`/`libgcc`, Sony PS2 SDK (`sce*`), TinyXML, and low-level RenderWare (`Rw*`/`Rp*`) internals—these are replaced natively in PC/modern ports.

---

## Repository Layout

* `src/` — Decompiled C++ units (`.cpp`)
* `include/` — Shared class headers, typed structs, and offset comments
* `tools/` — Verification, auditing, and automation scripts
  * `check_logic.py` — Fast `-DNON_MATCHING` semantic oracle
  * `check_unit.py` — Per-unit `asm-differ` and SHA-1 verification
  * `audit_binary.py` — `.text` byte breakdown from the linker `.map`
  * `vcs_audit.py` — Parallel regression scanner across wrapped `NON_MATCHING` functions
  * `dashboard.py` — Local web dashboard for tracking logic vs. code-quality progress

---

## Verification Commands

```bash
# Compile & semantically verify a single unit or function
python3 tools/check_logic.py <unit>
python3 tools/check_logic.py <unit> <func>

# Check exact byte-matching status for a unit
python3 tools/check_unit.py <unit>

# Audit .text breakdown against build/SLUS_215.90.map
python3 tools/audit_binary.py

# Full retail PS2 build & SHA-1 check
make -j$(nproc) && make check
```

---

## Mirrors

* **Radicle (P2P):** `rad:zg1G4aSP8M9xJN8PteEhRmkZyZSq`

---

## Credits & References

* **`gothamor/gta-vcs-recomp`** — Cross-referencing `SLUS_215.90` function maps, memory hooks, and documentation
* **`reLCS` & `reVC`** — Reference Rockstar class names, method signatures, struct fields, and idiomatic C++ conventions
* **`splat` / `asm-differ` / `wibo`** — Disassembly splitting, diffing, and running `ee-gcc 2.95.3` on Linux
