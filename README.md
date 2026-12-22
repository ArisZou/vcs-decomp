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

## Current Progress *(as of Dec 22, 2026)*

### Core GTA Gameplay (Milestone A)
* **Logic Written:** `100%` (`95/95` core gameplay units)
* **Clean & Named (Rust-Ready):** `~83.6%` (`4,693` clean functions / `920` remaining Ghidra-C functions; `68` Rust-clean units)
* **Unwritten ASM (Core Gameplay):** `0`

### Retail PS2 Binary Oracle (`3.67 MB` `.text`)
* **Byte-Matched C++:** `~18.69%` (`17/171` files with zero `INCLUDE_ASM`)
* **`INCLUDE_ASM` (`-DNON_MATCHING` wrapped):** `64.95%` (`5,248` stubs)
* **Unsplit ASM:** `0.4%`

*(Note: Core gameplay figures exclude third-party/non-Rockstar code and lower-priority PS2 plumbing units.)*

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

* **GitHub:** `[https://github.com/ArisZou/vcs-decomp](https://github.com/ArisZou/vcs-decomp)`
* **Radicle (P2P):** `rad:zg1G4aSP8M9xJN8PteEhRmkZyZSq`

---

## Credits & References

* **`gothamor/gta-vcs-recomp`** — Cross-referencing `SLUS_215.90` function maps, memory hooks, and documentation
* **`reLCS` & `reVC`** — Reference Rockstar class names, method signatures, struct fields, and idiomatic C++ conventions
* **`splat` / `asm-differ` / `wibo`** — Disassembly splitting, diffing, and running `ee-gcc 2.95.3` on Linux
