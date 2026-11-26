# Decompilation Progress — Grand Theft Auto: Vice City Stories (PS2 US, `SLUS_215.90`)

## Compiler & Build Configuration
- **Compiler:** `tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe` (`2.95.3 SN BUILD 1.36`) via `wibo`
- **Flags:** `-x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude`
- **Assembler pipeline:** `tools/fix_ee_s.py` + `tools/binutils/ee-as -EL -march=r5900 -mabi=eabi -Iinclude`
- **Verification:** `make -j$(nproc) && make check` (expected SHA1: `e5c94f578cf10b49636d4d2e8763aab2075ccab7`)

## Summary
- **Total `.text` size:** `3,671,368` bytes (`0x380548`)
- **Matched `.text` bytes:** `936` bytes (`0x3A8`) — **0.0255%**
- **Matched functions:** `11` / `9,559`

## Translation Units

| File | ROM Range | VRAM Range | Matched Functions | Matched Bytes | Status |
| --- | --- | --- | --- | --- | --- |
| [`src/dummy_object.cpp`](src/dummy_object.cpp) | `0x003B70`–`0x003D18` | `0x00102B70`–`0x00102D18` | `4 / 4` (`FUN_00102b70`, `FUN_00102ba8`, `FUN_00102c68`, `FUN_00102cc0`) | `424` (`0x1A8`) | 100% Matched |
| [`src/starter.cpp`](src/starter.cpp) | `0x003D18`–`0x003F18` | `0x00102D18`–`0x00102F18` | `7 / 7` (`FUN_00102d18`, `FUN_00102d38`, `FUN_00102d48`, `FUN_00102d70`, `FUN_00102d80`, `FUN_00102de0`, `FUN_00102ea0`) | `512` (`0x200`) | 100% Matched |
