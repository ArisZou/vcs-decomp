# Decompilation Progress — Grand Theft Auto: Vice City Stories (PS2 US, `SLUS_215.90`)

## Compiler & Build Configuration
- **Compiler:** `tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe` (`2.95.3 SN BUILD 1.36`) via `wibo`
- **Flags:** `-x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude`
- **Assembler pipeline:** `tools/fix_ee_s.py` + `tools/binutils/ee-as -EL -march=r5900 -mabi=eabi -Iinclude`
- **Verification:** `make -j$(nproc) && make check` (expected SHA1: `e5c94f578cf10b49636d4d2e8763aab2075ccab7`)

## Summary
- **Total `.text` size:** `3,671,368` bytes (`0x380548`)
- **Matched `.text` bytes:** `5,176` bytes (`0x1438`) — **0.1410%**
- **Matched functions:** `43` / `9,559`

## Translation Units

| File | ROM Range | VRAM Range | Matched Functions | Matched Bytes | Status |
| --- | --- | --- | --- | --- | --- |
| [`src/dummy_object.cpp`](src/dummy_object.cpp) | `0x003B70`–`0x003D18` | `0x00102B70`–`0x00102D18` | `4 / 4` (`FUN_00102b70`, `FUN_00102ba8`, `FUN_00102c68`, `FUN_00102cc0`) | `424` (`0x1A8`) | 100% Matched |
| [`src/starter.cpp`](src/starter.cpp) | `0x003D18`–`0x003F18` | `0x00102D18`–`0x00102F18` | `7 / 7` (`FUN_00102d18`, `FUN_00102d38`, `FUN_00102d48`, `FUN_00102d70`, `FUN_00102d80`, `FUN_00102de0`, `FUN_00102ea0`) | `512` (`0x200`) | 100% Matched |
| [`src/placeable.cpp`](src/placeable.cpp) | `0x2A7070`–`0x2A72F8` | `0x003A6070`–`0x003A62F8` | `4 / 5` (`FUN_003a6070`, `FUN_003a60c8`, `FUN_003a61b0`, `FUN_003a6238`; `func_003A61A0` stub in `INCLUDE_ASM`) | `632` (`0x278`) | 4/5 Matched |
| [`src/dummy.cpp`](src/dummy.cpp) | `0x2A72F8`–`0x2A7850` | `0x003A62F8`–`0x003A6850` | `9 / 10` (`FUN_003a62f8`, `FUN_003a6348`, `FUN_003a63a0`, `FUN_003a63c8`, `FUN_003a6668`, `FUN_003a6748`, `FUN_003a6780`, `FUN_003a67d8`, `FUN_003a6830`; `FUN_003a63f0` in `INCLUDE_ASM`) | `736` (`0x2E0`) | 9/10 Matched |
| [`src/lfunc.cpp`](src/lfunc.cpp) | `0x2A7858`–`0x2A7CC8` | `0x003A6858`–`0x003A6CC8` | `11 / 11` (`FUN_003a6858`–`FUN_003a6c40`) | `1,136` (`0x470`) | 100% Matched |
| [`src/entity.cpp`](src/entity.cpp) | `0x2C3280`–`0x2C3ED0` | `0x003C2280`–`0x003C2ED0` | `8 / 13` (`FUN_003c2280`, `FUN_003c22c0`, `FUN_003c22e0`, `FUN_003c26a0`, `FUN_003c29d0`, `FUN_003c2b88`, `FUN_003c2ca8`, `FUN_003c2d30`; `730`, `888`, `9d8`, `9e8`, `d98` in `INCLUDE_ASM`) | `1,736` (`0x6C8`) | 8/13 Matched |

## Reconstructed Types & Headers
- [`include/common.h`](include/common.h) — Base integer/float types and `INCLUDE_ASM` macros.
- [`include/CVector.h`](include/CVector.h) — `CVector` and `CVectorPad`.
- [`include/CMatrix.h`](include/CMatrix.h) — `CMatrix` (`right`, `up`, `at`, `pos`, `SetRotateZOnly`, `SetRotateZ`).
- [`include/CRect.h`](include/CRect.h) — `CRect` (`left`, `top`, `right`, `bottom`).
- [`include/CPool.h`](include/CPool.h) — `CPool` layout and pool helper declarations (`FUN_0047e858`, `FUN_0047e8f0`, `FUN_0047e938`).
- [`include/CPtrList.h`](include/CPtrList.h) — `CPtrNodeDoubleLink`, `CPtrListDoubleLink`, `CEntryInfoNode`, `CSector` (`m_dummies`, `m_dummiesOverlap`).
- [`include/CPlaceable.h`](include/CPlaceable.h) — `CPlaceable` (`0x50` bytes: `m_matrix`, `m_pMatrix`, `m_pEntry`, `m_bOwnsMatrix`).
- [`include/CEntity.h`](include/CEntity.h) — `CEntity` (`0x60` bytes, inherits `CPlaceable`) and `CDummy`.
- [`include/CDummyObject.h`](include/CDummyObject.h) — `CDummyObject` (inherits `CDummy`).
- [`include/lua_func.h`](include/lua_func.h) — Lua 5.0 `TObject`, `GCObject`, `UpVal`, `CClosure`, `LClosure`, `LocVar`, `Proto`, `lua_State`.
