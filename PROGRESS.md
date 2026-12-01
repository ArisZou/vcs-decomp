# Decompilation Progress — Grand Theft Auto: Vice City Stories (PS2 US, `SLUS_215.90`)

## Compiler & Build Configuration
- **Compiler:** `tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe` (`2.95.3 SN BUILD 1.36`) via `wibo`
- **Flags:** `-x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude`
- **Assembler pipeline:** `tools/fix_ee_s.py` + `tools/binutils/ee-as -EL -march=r5900 -mabi=eabi -Iinclude`
- **Verification:** `make -j$(nproc) && make check` (expected SHA1: `e5c94f578cf10b49636d4d2e8763aab2075ccab7`)

## Summary
- **Total `.text` size:** `3,671,368` bytes (`0x380548`)
- **Matched `.text` bytes:** `120,052` bytes (`0x1D4F4`) — **3.2700%**
- **Byte-Matched functions:** `1,188` / `9,559`
- **Logic-Verified (`NON_MATCHING`) functions:** `1,065` (`5` in `src/script_math.cpp` + `5` in `src/entity.cpp` + `11` in `src/entity2.cpp` + `23` in `src/physical.cpp` + `19` in `src/physical2.cpp` + `7` in `src/streaming.cpp` + `14` in `src/streaming2.cpp` + `12` in `src/streaming3.cpp` + `3` in `src/building.cpp` + `1` in `src/dummy.cpp` + `7` in `src/eventlist.cpp` + `3` in `src/crime.cpp` + `5` in `src/wanted.cpp` + `11` in `src/cullzones.cpp` + `3` in `src/timer.cpp` + `3` in `src/clock.cpp` + `8` in `src/darkel.cpp` + `1` in `src/weaponinfo.cpp` + `5` in `src/skidmarks.cpp` + `4` in `src/rng.cpp` + `1` in `src/scriptpaths.cpp` + `15` in `src/thezones.cpp` + `1` in `src/explosion.cpp` + `4` in `src/stats.cpp` + `4` in `src/general.cpp` + `3` in `src/pools.cpp` + `59` in `src/world.cpp` + `3` in `src/game.cpp` + `8` in `src/camera.cpp` + `5` in `src/playerinfo.cpp` + `10` in `src/pad.cpp` + `4` in `src/font.cpp` + `5` in `src/hud.cpp` + `54` in `src/radar.cpp` + `47` in `src/garages.cpp` + `30` in `src/thescripts.cpp` + `29` in `src/pathfind.cpp` + `60` in `src/carctrl.cpp` + `27` in `src/population.cpp` + `14` in `src/automobile.cpp` + `24` in `src/ped.cpp` + `26` in `src/pickups.cpp` + `74` in `src/vehicle.cpp` + `55` in `src/playerped.cpp` + `38` in `src/weapon.cpp` + `15` in `src/object.cpp` + `11` in `src/collision.cpp` + `4` in `src/colmodel.cpp` + `1` in `src/modelinfo.cpp` + `25` in `src/renderer.cpp` + `9` in `src/weather.cpp` + `11` in `src/fire.cpp` + `9` in `src/particle.cpp` + `5` in `src/coronas.cpp` + `22` in `src/shadows.cpp` + `16` in `src/bike.cpp` + `7` in `src/boat.cpp` + `7` in `src/heli.cpp` + `55` in `src/frontend.cpp` + `17` in `src/save.cpp` + `1` in `src/gtag.cpp` + `14` in `src/waterlevel.cpp` + `3` in `src/bridges.cpp` + `11` in `src/projectile.cpp` + `16` in `src/glass.cpp` + `32` in `src/specialfx.cpp` + `4` in `src/clouds.cpp` + `9` in `src/sprite2d.cpp` + `11` in `src/cutscene.cpp`; register/scheduling diffs only, still `INCLUDE_ASM` in default build)

## Translation Units

| File | ROM Range | VRAM Range | Matched Functions | Matched Bytes | Status |
| --- | --- | --- | --- | --- | --- |
| [`src/script_math.cpp`](src/script_math.cpp) | `0x001080`–`0x0019F8` | `0x00100080`–`0x001009F8` | `11 / 16` byte-matched (`FUN_00100080`, `138`, `1d0`, `278`, `2f8`, `378`, `3f0`, `628`, `6c8`, `780`, `888`) + `5` logic-verified `NON_MATCHING` (`0c0`, `470`, `530`, `808`, `908`) | `1,496` (`0x5D8`) | CRunningScript (math) complete |
| [`src/dummy_object.cpp`](src/dummy_object.cpp) | `0x003B70`–`0x003D18` | `0x00102B70`–`0x00102D18` | `4 / 4` (`FUN_00102b70`, `FUN_00102ba8`, `FUN_00102c68`, `FUN_00102cc0`) | `424` (`0x1A8`) | 100% Matched |
| [`src/starter.cpp`](src/starter.cpp) | `0x003D18`–`0x003F18` | `0x00102D18`–`0x00102F18` | `7 / 7` (`FUN_00102d18`, `FUN_00102d38`, `FUN_00102d48`, `FUN_00102d70`, `FUN_00102d80`, `FUN_00102de0`, `FUN_00102ea0`) | `512` (`0x200`) | 100% Matched |
| [`src/lapi.cpp`](src/lapi.cpp) | `0x00A4C0`–`0x00BB68` | `0x001094C0`–`0x0010AB68` | `61 / 67` (`FUN_001094c0`–`FUN_0010ab10`; `FUN_00109de0` and 5 stripped 8B stubs in `INCLUDE_ASM`) | `5,624` (`0x15F8`) | 61/67 Matched |
| [`src/radar.cpp`](src/radar.cpp) | `0x0114A0`–`0x01B458` | `0x001104A0`–`0x0011A458` | `5 / 69` byte-matched (`FUN_00110a88`, `1128`, `12b8`, `7110`, `a438`) + `54` logic-verified `NON_MATCHING`; `FUN_00112498` + 9 `func_*` stubs in `INCLUDE_ASM` | `64` (`0x40`) | CRadar complete |
| [`src/object.cpp`](src/object.cpp) | `0x031DC8`–`0x034758` | `0x00130DC8`–`0x00133758` | `10 / 25` byte-matched (`FUN_00130f40`, `1380`, `13a8`, `13d0`, `20d8`, `2318`, `32a8`, `3398`, `3480`, `36b0`) + `15` logic-verified `NON_MATCHING` | `1,280` (`0x500`) | CObject complete |
| [`src/automobile.cpp`](src/automobile.cpp) | `0x034758`–`0x055AB8` | `0x00133758`–`0x00154AB8` | `23 / 79` byte-matched (`func_001337C8`, `7E0`, `FUN_001344d0`, `528`, `558`, `5ae8`, `func_00135B50`, `FUN_00136688`, `748`, `func_001367B0`, `FUN_001367e0`, `func_00136808`, `FUN_00137d68`, `7d70`, `8b50`, `9ed8`, `40af0`, `4d760`, `4e228`, `ee28`, `52338`, `53F28`, `54468`) + `14` logic-verified `NON_MATCHING`; 42 remaining functions/stubs in `INCLUDE_ASM` | `1,764` (`0x6E4`) | CAutomobile (part 1) |
| [`src/lobject.cpp`](src/lobject.cpp) | `0x0AAA20`–`0x0AB090` | `0x001A9A20`–`0x001AA090` | `8 / 9` (`FUN_001a9a20`–`FUN_001a9f38`; `func_001AA080` in `INCLUDE_ASM`) | `1,632` (`0x660`) | 8/9 Matched |
| [`src/world.cpp`](src/world.cpp) | `0x090570`–`0x09ACA0` | `0x0018F570`–`0x00199CA0` | `4 / 70` byte-matched (`FUN_00194180`, `9bb8`, `9bc8`, `9c80`) + `59` logic-verified `NON_MATCHING` (`FUN_0018f570`–`9b68`); 7 orphaned stubs in `INCLUDE_ASM` | `276` (`0x114`) | CWorld complete |
| [`src/modelinfo.cpp`](src/modelinfo.cpp) | `0x0A8BD0`–`0x0A9258` | `0x001A7BD0`–`0x001A8258` | `13 / 15` byte-matched (`FUN_001a7bd0`, `7c30`, `7c50`, `7ce8`, `7d50`, `7d60`, `7e08`–`8198`) + `1` logic-verified `NON_MATCHING` (`FUN_001a7d68`); 1 orphaned 4B stub (`func_001A7CE0`) in `INCLUDE_ASM` | `1,496` (`0x5D8`) | CModelInfo complete |
| [`src/lvm.cpp`](src/lvm.cpp) | `0x0B31D0`–`0x0B5618` | `0x001B21D0`–`0x001B4618` | `16 / 19` (`FUN_001b21d0`–`FUN_001b2cf0`, `FUN_001b2f28`; `FUN_001b2df8`, `FUN_001b3190`, `FUN_001b3350` in `INCLUDE_ASM`) | `3,728` (`0xE90`) | 16/19 Matched |
| [`src/pickups.cpp`](src/pickups.cpp) | `0x0DE8F0`–`0x0E3ED8` | `0x001DD8F0`–`0x001E2ED8` | `10 / 37` byte-matched (`FUN_001dde40`, `ddfc8`, `ddfe8`, `de078`, `df590`, `e15a0`, `e2c30`, `e2c90`, `e2e78`, `e2eb8`) + `26` logic-verified `NON_MATCHING`; 1 orphaned 4B epilogue stub (`func_001E1598`) in `INCLUDE_ASM` | `864` (`0x360`) | CPickups complete |
| [`src/particle.cpp`](src/particle.cpp) | `0x0E90E0`–`0x0ED3A8` | `0x001E80E0`–`0x001EC3A8` | `4 / 14` byte-matched (`FUN_001e9040`, `ebc98`, `ec328`, `ec388`) + `9` logic-verified `NON_MATCHING` (`FUN_001e80e0`, `81c8`, `8e70`, `9078`, `9c90`, `ad88`, `bcf0`, `bd28`, `c068`); 1 orphaned 4B epilogue stub (`func_001E9038`) in `INCLUDE_ASM` | `272` (`0x110`) | CParticle complete |
| [`src/ped.cpp`](src/ped.cpp) | `0x0EE840`–`0x0F5BF0` | `0x001ED840`–`0x001F4BF0` | `24 / 50` byte-matched (`FUN_001eec40`, `c70`, `df0`, `e98`, `f4c0`, `f918`, `f920`, `f928`, `fe90`, `ff08`, `ff60`, `0bb0`, `0c48`, `0cb0`, `0d68`, `1258`, `1298`, `1358`, `13d0`, `1610`, `1698`, `1c50`, `24f0`, `4998`) + `24` logic-verified `NON_MATCHING`; 2 orphaned 4B epilogue stubs (`func_001EEC68`, `func_001EEC98`) in `INCLUDE_ASM` | `2,776` (`0xAD8`) | CPed (part 1) complete |
| [`src/clock.cpp`](src/clock.cpp) | `0x129700`–`0x129A68` | `0x00228700`–`0x00228A68` | `5 / 8` byte-matched (`FUN_002287a8`, `7e8`, `9a0`, `9f0`, `a30`) + `3` logic-verified `NON_MATCHING` (`FUN_00228700`, `750`, `840`) | `344` (`0x158`) | CClock complete |
| [`src/boat.cpp`](src/boat.cpp) | `0x12D718`–`0x130708` | `0x0022C718`–`0x0022F708` | `9 / 18` byte-matched (`FUN_0022c848`, `8a8`, `f80`, `ff0`, `d088`, `func_0022F648`, `f660`, `f6b8`, `f6e8`) + `7` logic-verified `NON_MATCHING`; 2 orphaned epilogue stubs (`func_0022F4A4`, `func_0022F6B0`) in `INCLUDE_ASM` | `568` (`0x238`) | CPlane / Boat slot complete |
| [`src/playerped.cpp`](src/playerped.cpp) | `0x130708`–`0x13BE50` | `0x0022F708`–`0x0023AE50` | `28 / 89` byte-matched (`FUN_0022fb98`, `fe38`, `fe88`, `fef0`, `30328`, `376a8`, `379c0`, `379e0`, `37fb0`, `37fc8`, `38038`, `393a0`, `39420`–`394c0`, `3a2c8`, `3a300`, `3a860`, `3ac08`, `3ada0`–`3adf0`) + `55` logic-verified `NON_MATCHING`; 6 orphaned `func_*` stubs in `INCLUDE_ASM` | `820` (`0x334`) | CPlayerPed complete |
| [`src/ltable.cpp`](src/ltable.cpp) | `0x1433C8`–`0x144350` | `0x002423C8`–`0x00243350` | `20 / 20` (`FUN_002423c8`–`FUN_002432c8`) | `3,976` (`0xF88`) | 100% Matched |
| [`src/playerinfo.cpp`](src/playerinfo.cpp) | `0x1482B0`–`0x14BC48` | `0x002472B0`–`0x0024AC48` | `17 / 29` byte-matched (`FUN_00248d28`, `a060`–`a458`, `a568`–`a880`, `abc0`) + `5` logic-verified `NON_MATCHING` (`FUN_002472b0`, `9f38`, `a4d0`, `a8c0`, `a940`); 7 stubs in `INCLUDE_ASM` | `2,112` (`0x840`) | CPlayerInfo complete |
| [`src/thescripts.cpp`](src/thescripts.cpp) | `0x154980`–`0x157E60` | `0x00253980`–`0x00256E60` | `21 / 54` byte-matched (`FUN_00253980`, `9a8`, `9d8`, `4440`, `4680`, `46f0`, `4738`, `4b40`, `4f70`, `4fe8`, `5168`, `5188`, `58f0`, `5928`, `5950`, `5d88`, `5da8`, `62a8`, `6548`, `6978`, `6b08`) + `30` logic-verified `NON_MATCHING`; 3 orphaned 4B stubs (`func_00254578`, `func_00254678`, `func_00255948`) in `INCLUDE_ASM` | `1,500` (`0x5DC`) | CTheScripts / CRunningScript (core) complete |
| [`src/lstate.cpp`](src/lstate.cpp) | `0x163CE8`–`0x163F78` | `0x00262CE8`–`0x00262F78` | `7 / 10` (`FUN_00262ce8`–`FUN_00262f18`; 3 orphaned stubs in `INCLUDE_ASM`) | `624` (`0x270`) | 7/10 Matched |
| [`src/pathfind.cpp`](src/pathfind.cpp) | `0x167B70`–`0x16C678` | `0x00266B70`–`0x0026B678` | `2 / 32` byte-matched (`FUN_00266b70`, `FUN_00267208`) + `29` logic-verified `NON_MATCHING`; `func_0026B630` data stub in `INCLUDE_ASM` | `336` (`0x150`) | CPathFind complete |
| [`src/eventlist.cpp`](src/eventlist.cpp) | `0x17A1D0`–`0x17AAB8` | `0x002791D0`–`0x00279AB8` | `3 / 11` byte-matched (`FUN_00279630`, `FUN_00279a50`, `FUN_00279a90`) + `7` logic-verified `NON_MATCHING` (`FUN_002791d0`, `FUN_00279240`, `FUN_002792c0`, `FUN_002794d8`, `FUN_00279670`, `FUN_002796a0`, `FUN_00279768`); 1 orphaned 4B epilogue stub (`func_00279AB0`) in `INCLUDE_ASM` | `156` (`0x9C`) | CEventList complete |
| [`src/coronas.cpp`](src/coronas.cpp) | `0x17EC40`–`0x180150` | `0x0027DC40`–`0x0027F150` | `3 / 8` byte-matched (`FUN_0027dc40`, `FUN_0027dd10`, `FUN_0027f130`) + `5` logic-verified `NON_MATCHING` (`FUN_0027dd80`, `FUN_0027e0e8`, `FUN_0027e1c8`, `FUN_0027e430`, `FUN_0027f0f0`) | `348` (`0x15C`) | CCoronas complete |
| [`src/pad.cpp`](src/pad.cpp) | `0x184788`–`0x189050` | `0x00283788`–`0x00288050` | `69 / 133` byte-matched (`FUN_00283788`, `8e8`–`900`, `5070`–`5690`, `57e8`–`5e08`, `5f20`–`60b0`–`62d8`, `63e0`–`6458`, `6578`–`67a8`, `6af0`–`6e58`, `72a8`–`7710`) + `10` logic-verified `NON_MATCHING`; 54 remaining stubs (`UpdatePads`, cheats, camera script ops) in `INCLUDE_ASM` | `4,648` (`0x1228`) | CPad (part 1) |
| [`src/pools.cpp`](src/pools.cpp) | `0x189100`–`0x189440` | `0x00288100`–`0x00288440` | `6 / 11` byte-matched (`FUN_00288220`, `248`, `270`, `298`, `2c0`, `2e8`) + `3` logic-verified `NON_MATCHING` (`FUN_00288100`, `1f0`, `320`); 2 orphaned 4B/12B stubs (`func_002881E8`, `func_00288310`) in `INCLUDE_ASM` | `240` (`0xF0`) | CPools complete |
| [`src/colmodel.cpp`](src/colmodel.cpp) | `0x189440`–`0x189C80` | `0x00288440`–`0x00288C80` | `4 / 9` byte-matched (`FUN_00288440`, `FUN_002884f0`, `FUN_00288b08`, `FUN_00288b98`) + `4` logic-verified `NON_MATCHING` (`FUN_00288540`, `FUN_00288bd0`, `FUN_00288c00`, `FUN_00288c30`); `func_00288B00` 4B stub in `INCLUDE_ASM` | `448` (`0x1C0`) | CColModel complete |
| [`src/stats.cpp`](src/stats.cpp) | `0x18AC20`–`0x18C2C0` | `0x00289C20`–`0x0028B2C0` | `33 / 38` byte-matched (`FUN_0028a270`–`690`, `afc0`–`b0d0`) + `4` logic-verified `NON_MATCHING` (`FUN_00289c20`, `a6b0`, `ace0`, `b270`); 1 orphaned 4B stub (`func_0028A6A8`) in `INCLUDE_ASM` | `1,792` (`0x700`) | CStats complete |
| [`src/darkel.cpp`](src/darkel.cpp) | `0x1AA568`–`0x1ABBE0` | `0x002A9568`–`0x002AABE0` | `8 / 16` byte-matched (`FUN_002a9568`, `578`, `df8`, `e08`, `e20`, `aa820`, `aa850`, `aa868`) + `8` logic-verified `NON_MATCHING` (`FUN_002a9708`, `9bb0`, `9e70`, `aa040`, `aa058`, `aa180`, `aa4a0`, `aa8f0`) | `728` (`0x2D8`) | CDarkel complete |
| [`src/population.cpp`](src/population.cpp) | `0x1B0B60`–`0x1B6D60` | `0x002AFB60`–`0x002B5D60` | `12 / 42` byte-matched (`FUN_002afb60`, `fc20`, `3590`, `36c0`, `3a08`, `3ad8`, `3b90`, `3c80`, `4208`, `4588`, `4590`, `4598`) + `27` logic-verified `NON_MATCHING`; 3 orphaned 4B epilogue stubs (`func_002AFE78`, `func_002B2900`, `func_002B4200`) in `INCLUDE_ASM` | `1,176` (`0x498`) | CPopulation complete |
| [`src/collision.cpp`](src/collision.cpp) | `0x1B7AE0`–`0x1BBF40` | `0x002B6AE0`–`0x002BAF40` | `0 / 11` byte-matched + `11` logic-verified `NON_MATCHING` (`FUN_002b6ae0`–`bab80`) | `0` (`0x0`) | CCollision complete |
| [`src/fire.cpp`](src/fire.cpp) | `0x1BE340`–`0x1C01F8` | `0x002BD340`–`0x002BF1F8` | `12 / 25` byte-matched (`FUN_002bd340`, `438`, `4d8`, `dd68`, `f020`, `f038`, `f080`, `f0e0`, `f140`, `f188`, `f1a8`, `f1d8`) + `11` logic-verified `NON_MATCHING`; 2 orphaned 4B stubs (`func_002BD3C8`, `func_002BF1F0`) in `INCLUDE_ASM` | `808` (`0x328`) | CFireManager complete |
| [`src/weapon.cpp`](src/weapon.cpp) | `0x1C1CE8`–`0x1D18C8` | `0x002C0CE8`–`0x002D08C8` | `13 / 56` byte-matched (`FUN_002c0d40`, `d88`, `1b18`, `5aa8`, `dfb0`, `ea70`, `eb30`, `f818`, `f840`, `fdf8`, `0320`, `07f0`, `0870`) + `38` logic-verified `NON_MATCHING`; 5 orphaned 4B epilogue stubs (`func_002C0D80`, `func_002C5314`, `func_002C9658`, `func_002CA598`, `func_002D0348`) in `INCLUDE_ASM` | `1,092` (`0x444`) | CWeapon complete |
| [`src/lstring.cpp`](src/lstring.cpp) | `0x1C01F8`–`0x1C0588` | `0x002BF1F8`–`0x002BF588` | `4 / 4` (`FUN_002bf1f8`–`FUN_002bf508`) | `912` (`0x390`) | 100% Matched |
| [`src/timecycle.cpp`](src/timecycle.cpp) | `0x0CDD00`–`0x0CF8E0` | `0x001CCD00`–`0x001CE8E0` | `10 / 10` (`FUN_001ccd00`–`FUN_001ce8c0`) | `7,136` (`0x1BE0`) | 100% Matched |
| [`src/lundump.cpp`](src/lundump.cpp) | `0x1DC398`–`0x1DCEF0` | `0x002DB398`–`0x002DBEF0` | `21 / 21` (`FUN_002db398`–`FUN_002dbe88`) | `2,904` (`0xB58`) | 100% Matched |
| [`src/ldebug.cpp`](src/ldebug.cpp) | `0x1DCEF0`–`0x1DE350` | `0x002DBEF0`–`0x002DD350` | `31 / 34` (`FUN_002dbef0`–`FUN_002dc3e8`, `FUN_002dc5d0`–`FUN_002dc7c0`, `FUN_002dccb8`–`FUN_002dd2e8`; `FUN_002dc468`, `func_002DC510`, `FUN_002dc7f8` in `INCLUDE_ASM`) | `3,640` (`0xE38`) | 31/34 Matched |
| [`src/explosion.cpp`](src/explosion.cpp) | `0x1E2140`–`0x1E4568` | `0x002E1140`–`0x002E3568` | `3 / 7` byte-matched (`FUN_002e3398`, `448`, `528`) + `1` logic-verified `NON_MATCHING` (`FUN_002e34c8`); `FUN_002e1140`, `23a0` and 1 28B stub (`func_002E3548`) in `INCLUDE_ASM` | `336` (`0x150`) | CExplosion (partial) |
| [`src/llex.cpp`](src/llex.cpp) | `0x1F2E98`–`0x1F47D0` | `0x002F1E98`–`0x002F37D0` | `12 / 13` (`FUN_002f1e98`–`FUN_002f2808`, `FUN_002f3058`; `FUN_002f2b98` in `INCLUDE_ASM`) | `5,240` (`0x1478`) | 12/13 Matched |
| [`src/timer.cpp`](src/timer.cpp) | `0x1F57C0`–`0x1F5E70` | `0x002F47C0`–`0x002F4E70` | `13 / 16` byte-matched (`FUN_002f47c0`, `818`, `func_002F4840`, `938`, `ca8`–`d98`) + `3` logic-verified `NON_MATCHING` (`FUN_002f4858`, `960`, `de8`) | `468` (`0x1D4`) | CTimer complete |
| [`src/treadable.cpp`](src/treadable.cpp) | `0x21BBA0`–`0x21BCD8` | `0x0031ABA0`–`0x0031ACD8` | `5 / 6` (`FUN_0031aba0`, `FUN_0031abd8`, `FUN_0031ac38`, `FUN_0031ac60`, `FUN_0031acb8`; `func_0031AC30` 4B stub in `INCLUDE_ASM`) | `292` (`0x124`) | CTreadable complete |
| [`src/building.cpp`](src/building.cpp) | `0x22F578`–`0x230528` | `0x0032E578`–`0x0032F528` | `5 / 9` byte-matched (`FUN_0032e5d8`, `FUN_0032e638`, `FUN_0032e6b8`, `FUN_0032f4b0`, `FUN_0032f508`) + `3` logic-verified `NON_MATCHING` (`FUN_0032e578`, `FUN_0032e660`, `FUN_0032e750`); `func_0032E630` 4B stub in `INCLUDE_ASM` | `392` (`0x188`) | CBuilding complete |
| [`src/ldo.cpp`](src/ldo.cpp) | `0x2350F8`–`0x236298` | `0x003340F8`–`0x00335298` | `23 / 23` (`FUN_003340f8`–`FUN_003351f8`) | `4,512` (`0x11A0`) | 100% Matched |
| [`src/bike.cpp`](src/bike.cpp) | `0x236298`–`0x247980` | `0x00335298`–`0x00346980` | `14 / 41` byte-matched (`FUN_00335a20`, `5ab0`, `5ae0`, `6100`, `6ca0`, `d548`, `3f30`, `5078`, `5080`, `51a8`, `6898`, `68d8`, `68f0`, `6908`) + `16` logic-verified `NON_MATCHING`; `FUN_00337208`, `FUN_0033f010`, `FUN_00336180`+`func_00336448`, and 7 `func_*` stubs in `INCLUDE_ASM` | `980` (`0x3D4`) | CBike (part 1) |
| [`src/lzio.cpp`](src/lzio.cpp) | `0x288278`–`0x2884A0` | `0x00387278`–`0x003874A0` | `5 / 5` (`FUN_00387278`–`FUN_00387430`) | `552` (`0x228`) | 100% Matched |
| [`src/shadows.cpp`](src/shadows.cpp) | `0x289FF0`–`0x28F1F8` | `0x00388FF0`–`0x0038E1F8` | `13 / 39` byte-matched (`FUN_00388ff0`, `9270`, `92b8`, `9300`, `9308`, `9310`, `96f8`, `b170`, `d710`, `da30`, `dfe0`, `e0a0`, `e148`) + `22` logic-verified `NON_MATCHING`; `func_00389E88` jump-table + 3 orphaned stubs in `INCLUDE_ASM` | `1,408` (`0x580`) | CShadows complete |
| [`src/physical.cpp`](src/physical.cpp) | `0x247D08`–`0x24BC70` | `0x00346D08`–`0x0034AC70` | `2 / 25` byte-matched (`FUN_00347660` Remove, `FUN_0034a8e8` AddCollisionRecord_Treadable) + `23` logic-verified `NON_MATCHING` (`FUN_00346d08`–`func_0034AAB0`) | `292` (`0x124`) | CPhysical (part 1) complete |
| [`src/physical2.cpp`](src/physical2.cpp) | `0x24BC70`–`0x257448` | `0x0034AC70`–`0x00356448` | `2 / 21` byte-matched (`FUN_003562c0`, `func_00356440`) + `19` logic-verified `NON_MATCHING` (`FUN_0034ac70`–`FUN_003563d0`) | `48` (`0x30`) | CPhysical (part 2) complete |
| [`src/renderer.cpp`](src/renderer.cpp) | `0x25D058`–`0x261E98` | `0x0035C058`–`0x00360E98` | `18 / 46` byte-matched (`FUN_0035c058`, `0c8`, `2c8`, `4b8`, `618`, `710`, `d78`, `560`, `5e8`, `a40`, `b18`, `b48`, `c60`, `d58`, `e50`, `0600`, `0e58`, `0e78`) + `25` logic-verified `NON_MATCHING`; 3 orphaned stubs (`func_0035C308`, `func_0035D0B8`, `func_0035EFD0`) in `INCLUDE_ASM` | `1,640` (`0x668`) | CRenderer complete |
| [`src/thezones.cpp`](src/thezones.cpp) | `0x268450`–`0x269718` | `0x00367450`–`0x00368718` | `7 / 25` byte-matched (`FUN_003680f8`, `158`, `1b8`, `218`, `230`, `248`, `678`) + `15` logic-verified `NON_MATCHING` (`FUN_00367450`–`fb8`, `8260`); 3 orphaned 4B/12B stubs (`func_00367518`, `5B8`, `8670`) in `INCLUDE_ASM` | `520` (`0x208`) | CTheZones complete |
| [`src/general.cpp`](src/general.cpp) | `0x26A0B0`–`0x26A370` | `0x003690B0`–`0x00369370` | `1 / 5` byte-matched (`FUN_003690b0`) + `4` logic-verified `NON_MATCHING` (`FUN_003690e0`, `178`, `258`, `2f0`) | `48` (`0x30`) | CGeneral complete |
| [`src/camera.cpp`](src/camera.cpp) | `0x277988`–`0x27C2C8` | `0x00376988`–`0x0037B2C8` | `14 / 26` byte-matched (`FUN_00376b98`, `6c40`, `6c90`, `6ca0`, `6e98`, `73b0`, `7400`, `7410`, `7460`, `7468`, `74a8`, `7520`, `75c8`, `8d90`) + `8` logic-verified `NON_MATCHING` (`FUN_00376988`, `6a28`, `6d90`, `6ed8`, `7308`, `7418`, `7560`, `75d0`); 4 stubs (`func_00377408`, `FUN_00377938`, `func_0037799C`, `FUN_00378dd8`) in `INCLUDE_ASM` | `976` (`0x3D0`) | CCamera (part 1) |
| [`src/lmem.cpp`](src/lmem.cpp) | `0x2915F0`–`0x2917E0` | `0x003905F0`–`0x003907E0` | `2 / 2` (`FUN_003905f0`, `FUN_003906e0`) | `496` (`0x1F0`) | 100% Matched |
| [`src/placeable.cpp`](src/placeable.cpp) | `0x2A7070`–`0x2A72F8` | `0x003A6070`–`0x003A62F8` | `4 / 5` (`FUN_003a6070`, `FUN_003a60c8`, `FUN_003a61b0`, `FUN_003a6238`; `func_003A61A0` stub in `INCLUDE_ASM`) | `632` (`0x278`) | 4/5 Matched |
| [`src/dummy.cpp`](src/dummy.cpp) | `0x2A72F8`–`0x2A7850` | `0x003A62F8`–`0x003A6850` | `9 / 10` byte-matched (`FUN_003a62f8`, `FUN_003a6348`, `FUN_003a63a0`, `FUN_003a63c8`, `FUN_003a6668`, `FUN_003a6748`, `FUN_003a6780`, `FUN_003a67d8`, `FUN_003a6830`) + `1` logic-verified `NON_MATCHING` (`FUN_003a63f0`) | `736` (`0x2E0`) | CDummy complete |
| [`src/lfunc.cpp`](src/lfunc.cpp) | `0x2A7858`–`0x2A7CC8` | `0x003A6858`–`0x003A6CC8` | `11 / 11` (`FUN_003a6858`–`FUN_003a6c40`) | `1,136` (`0x470`) | 100% Matched |
| [`src/wanted.cpp`](src/wanted.cpp) | `0x2AB608`–`0x2AC280` | `0x003AA608`–`0x003AB280` | `13 / 19` byte-matched (`FUN_003aa608`, `730`, `918`, `ad8`, `b08`, `c38`, `c80`, `da0`, `db0`, `de8`, `e20`, `e58`, `eb0`) + `5` logic-verified `NON_MATCHING` (`FUN_003aa760`, `b80`, `ce0`, `ed8`, `fb0`); 1 orphaned 4B epilogue stub (`func_003AA914`) in `INCLUDE_ASM` | `1,404` (`0x57C`) | CWanted complete |
| [`src/crime.cpp`](src/crime.cpp) | `0x2AC280`–`0x2AC6D8` | `0x003AB280`–`0x003AB6D8` | `1 / 5` byte-matched (`FUN_003ab280`) + `3` logic-verified `NON_MATCHING` (`FUN_003ab2a8`, `FUN_003ab388`, `FUN_003ab458`); 1 orphaned 4B epilogue stub (`func_003AB6D0`) in `INCLUDE_ASM` | `40` (`0x28`) | CWanted (Crime.cpp) complete |
| [`src/scriptpaths.cpp`](src/scriptpaths.cpp) | `0x2AC6D8`–`0x2ACA38` | `0x003AB6D8`–`0x003ABA38` | `7 / 8` byte-matched (`FUN_003ab6d8`, `898`, `928`, `978`, `9b8`, `9d8`, `a18`) + `1` logic-verified `NON_MATCHING` (`FUN_003ab740`) | `520` (`0x208`) | Scripted Paths complete |
| [`src/lcode.cpp`](src/lcode.cpp) | `0x2B3938`–`0x2B5430` | `0x003B2938`–`0x003B4430` | `45 / 48` (`FUN_003b2938`–`FUN_003b3248`, `FUN_003b33c0`, `FUN_003b3558`–`FUN_003b3c80`, `FUN_003b3e08`–`FUN_003b43f0`; `FUN_003b32d0`, `FUN_003b3420`, `FUN_003b3d30` in `INCLUDE_ASM`) | `6,136` (`0x17F8`) | 45/48 Matched |
| [`src/frontend.cpp`](src/frontend.cpp) | `0x2B5430`–`0x2BA9C0` | `0x003B4430`–`0x003B99C0` | `21 / 84` byte-matched (`FUN_003b4588`, `5c0`, `5130`, `62d8`, `6890`–`6910`, `6b18`–`6b28`, `6c20`, `8568`, `85d8`, `8dc0`, `8e78`, `9390`, `9938`–`9998`) + `55` logic-verified `NON_MATCHING`; 8 orphaned `func_*` stubs in `INCLUDE_ASM` | `632` (`0x278`) | CMenuManager complete |
| [`src/game.cpp`](src/game.cpp) | `0x2BA9C0`–`0x2BBD28` | `0x003B99C0`–`0x003BAD28` | `8 / 11` byte-matched (`FUN_003b99c0`, `99d0`, `99f8`, `9ae0`, `a350`, `a8d8`, `acc0`, `acf8`) + `3` logic-verified `NON_MATCHING` (`FUN_003b9b60`, `FUN_003ba0c8`, `FUN_003ba478`) | `1,800` (`0x708`) | CGame complete |
| [`src/entity.cpp`](src/entity.cpp) | `0x2C3280`–`0x2C3ED0` | `0x003C2280`–`0x003C2ED0` | `8 / 13` byte-matched (`FUN_003c2280`, `FUN_003c22c0`, `FUN_003c22e0`, `FUN_003c26a0`, `FUN_003c29d0`, `FUN_003c2b88`, `FUN_003c2ca8`, `FUN_003c2d30`) + `5` logic-verified `NON_MATCHING` (`FUN_003c2730`, `FUN_003c2888`, `FUN_003c29d8`, `FUN_003c29e8`, `FUN_003c2d98`) | `1,736` (`0x6C8`) | CEntity (part 1) complete |
| [`src/entity2.cpp`](src/entity2.cpp) | `0x2C3ED0`–`0x2C5B30` | `0x003C2ED0`–`0x003C4B30` | `4 / 17` byte-matched (`FUN_003c3208`, `FUN_003c3250`, `FUN_003c34d0`, `FUN_003c4b08`) + `11` logic-verified `NON_MATCHING` (`FUN_003c2ed0`, `FUN_003c3290`, `FUN_003c35a8`, `FUN_003c3e58`, `FUN_003c3f58`, `FUN_003c4170`, `FUN_003c42c0`, `FUN_003c4318`, `FUN_003c44a8`, `FUN_003c44e8`, `FUN_003c47d8`); 2 orphaned 4B epilogue stubs (`func_003C44A0`, `func_003C4B00`) in `INCLUDE_ASM` | `296` (`0x128`) | CEntity (part 2) complete |
| [`src/streaming.cpp`](src/streaming.cpp) | `0x2C7598`–`0x2C8678` | `0x003C6598`–`0x003C7678` | `20 / 29` byte-matched (`FUN_003c6598`, `66b0`, `66d0`–`6778`, `6890`, `6c70`, `6c78`, `6d08`, `6eb8`, `6fb0`, `7488`, `7660`) + `7` logic-verified `NON_MATCHING` (`FUN_003c65f0`, `6780`, `68f0`, `6ae0`, `7048`, `72a8`, `7498`); 2 orphaned 4B epilogue stubs (`func_003C66C8`, `func_003C6730`) in `INCLUDE_ASM` | `1,356` (`0x54C`) | CStreaming (part 1) complete |
| [`src/streaming2.cpp`](src/streaming2.cpp) | `0x2C8678`–`0x2CA5D0` | `0x003C7678`–`0x003C95D0` | `11 / 26` byte-matched (`FUN_003c7918`, `7940`, `79a8`, `7ad8`, `7d00`, `7df8`, `89c0`, `8ca8`, `8f28`, `9080`, `9090`) + `14` logic-verified `NON_MATCHING` (`FUN_003c7678`, `79d0`, `7b28`, `7c58`, `7ed8`, `81b0`, `8618`, `88e0`, `8a00`, `8b48`, `8bc8`, `8cd8`, `8f60`, `90e8`); 1 orphaned 4B epilogue stub (`func_003C95C8`) in `INCLUDE_ASM` | `988` (`0x3DC`) | CStreaming (part 2) complete |
| [`src/streaming3.cpp`](src/streaming3.cpp) | `0x2CA5D0`–`0x2CD198` | `0x003C95D0`–`0x003CC198` | `59 / 79` byte-matched (`FUN_003cb168`, `cb760`, `cb7d8`–`cc158`) + `12` logic-verified `NON_MATCHING` (`FUN_003c95d0`–`cb640`); 8 orphaned 4B epilogue stubs in `INCLUDE_ASM` | `2,588` (`0xA1C`) | CStreaming (part 3) complete |
| [`src/vehicle.cpp`](src/vehicle.cpp) | `0x2E6FF8`–`0x2F4A80` | `0x003E5FF8`–`0x003F3A80` | `12 / 92` byte-matched (`FUN_003e6910`, `938`, `998`, `be8`, `9520`, `ef900`, `f2338`, `f3348`, `f3370`, `f3918`, `f3a28`, `f3a58`) + `74` logic-verified `NON_MATCHING`; 6 orphaned stubs in `INCLUDE_ASM` | `556` (`0x22C`) | CVehicle complete |
| [`src/weather.cpp`](src/weather.cpp) | `0x2E4638`–`0x2E6CB0` | `0x003E3638`–`0x003E5CB0` | `7 / 16` byte-matched (`FUN_003e4228`, `4260`, `5a80`, `5ad0`, `5b18`, `5c88`, `5c90`) + `9` logic-verified `NON_MATCHING` | `224` (`0xE0`) | CWeather complete |
| [`src/font.cpp`](src/font.cpp) | `0x2F4A80`–`0x2F5600` | `0x003F3A80`–`0x003F4600` | `35 / 39` byte-matched (`FUN_003f3a80`, `c20`–`d10`, `ff0`–`4010`, `4040`, `4080`–`4280`, `4380`–`45e0`) + `4` logic-verified `NON_MATCHING` (`FUN_003f3d88`, `4020`, `4050`, `4308`) | `2,128` (`0x850`) | CFont complete |
| [`src/hud.cpp`](src/hud.cpp) | `0x21CD98`–`0x220CE8` | `0x0031BD98`–`0x0031FCE8` | `34 / 52` byte-matched (`FUN_0031bd98`, `c0d8`, `c168`–`c320`, `c968`, `ca18`, `da80`, `db00`, `ef00`, `f270`–`f470`, etc.) + `5` logic-verified `NON_MATCHING` (`FUN_0031bf18`, `c180`, `d8a8`, `da98`, `f3f0`); 13 large render/text functions + 2 stubs in `INCLUDE_ASM` | `1,344` (`0x540`) | CHud (part 1) |
| [`src/ltm.cpp`](src/ltm.cpp) | `0x2FB130`–`0x2FB1E8` | `0x003FA130`–`0x003FA1E8` | `2 / 2` (`FUN_003fa130`, `FUN_003fa190`) | `184` (`0xB8`) | 100% Matched |
| [`src/heli.cpp`](src/heli.cpp) | `0x302B58`–`0x304738` | `0x00401B58`–`0x00403738` | `6 / 13` byte-matched (`FUN_00401c28`, `1c90`, `1cb8`, `27a0`, `2d28`, `2e18`) + `7` logic-verified `NON_MATCHING` | `560` (`0x230`) | CHeli complete |
| [`src/weaponinfo.cpp`](src/weaponinfo.cpp) | `0x308110`–`0x308478` | `0x00407110`–`0x00407478` | `3 / 5` byte-matched (`FUN_00407110`, `120`, `458`) + `1` logic-verified `NON_MATCHING` (`FUN_00407150`); 1 orphaned 12B stub (`func_00407140`) in `INCLUDE_ASM` | `72` (`0x48`) | CWeaponInfo (part 1) complete |
| [`src/skidmarks.cpp`](src/skidmarks.cpp) | `0x308478`–`0x309008` | `0x00407478`–`0x00408008` | `0 / 7` byte-matched + `5` logic-verified `NON_MATCHING` (`FUN_00407478`, `590`, `6b0`, `b68`, `fb0`); 2 orphaned 4B stubs (`func_00407580`, `func_00407B60`) in `INCLUDE_ASM` | `0` (`0x0`) | CSkidmarks complete |
| [`src/rng.cpp`](src/rng.cpp) | `0x309028`–`0x309380` | `0x00408028`–`0x00408380` | `1 / 6` byte-matched (`FUN_00408028`) + `4` logic-verified `NON_MATCHING` (`FUN_00408058`, `0b8`, `118`, `1a8`); 1 orphaned 4B stub (`func_00408378`) in `INCLUDE_ASM` | `48` (`0x30`) | RNG (Park-Miller + MT19937) complete |
| [`src/cullzones.cpp`](src/cullzones.cpp) | `0x30DDF8`–`0x30E618` | `0x0040CDF8`–`0x0040D618` | `5 / 17` byte-matched (`FUN_0040d130`, `3e0`, `4a8`, `4b8`, `588`) + `11` logic-verified `NON_MATCHING` (`FUN_0040cdf8`, `e30`, `ff0`, `250`, `3f0`, `408`, `420`, `438`, `450`, `478`, `490`); 1 orphaned 12B stub (`func_0040D468`) in `INCLUDE_ASM` | `664` (`0x298`) | CCullZones complete |
| [`src/lgc.cpp`](src/lgc.cpp) | `0x33E9B0`–`0x33FC10` | `0x0043D9B0`–`0x0043EC10` | `22 / 24` (`FUN_0043da58`–`FUN_0043e4b0`, `FUN_0043e680`–`FUN_0043ebf0`; `FUN_0043d9b0` and `FUN_0043e5b0` in `INCLUDE_ASM`) | `4,328` (`0x10E8`) | 22/24 Matched |
| [`src/garages.cpp`](src/garages.cpp) | `0x31F658`–`0x327088` | `0x0041E658`–`0x00426088` | `4 / 54` byte-matched (`FUN_00423020`, `4790`, `47c0`, `47e8`) + `47` logic-verified `NON_MATCHING`; 3 orphaned 4B epilogue stubs (`func_0041FC08`, `func_00421FB8`, `func_00422D40`) in `INCLUDE_ASM` | `280` (`0x118`) | CGarages complete |
| [`src/carctrl.cpp`](src/carctrl.cpp) | `0x3310E0`–`0x33D968` | `0x004300E0`–`0x0043C968` | `5 / 75` byte-matched (`FUN_0043b520`, `c928`, `c930`, `c948`, `c958`) + `60` logic-verified `NON_MATCHING`; 2 jump-table switches (`FUN_00435fb8`, `FUN_004380e0`) + 8 `func_*` stubs in `INCLUDE_ASM` | `84` (`0x54`) | CCarCtrl complete |
| [`src/save.cpp`](src/save.cpp) | `0x2AD678`–`0x2AF990` | `0x003AC678`–`0x003AE990` | `23 / 45` byte-matched (`FUN_003ac678`, `6b0`, `6d8`, `700`, `800`, `838`, `848`, `930`, `d460`, `d4a0`, `d4f8`, `d668`, `d720`, `d7e0`, `ddf8`, `dee0`, `df68`, `dfa0`, `e148`, `e810`, `e8f8`, `e938`, `e970`) + `17` logic-verified `NON_MATCHING`; 5 orphaned epilogue stubs (`func_003AC830`, `func_003ADAD8`, `func_003ADDF0`, `func_003ADF58`, `func_003AE8F0`) in `INCLUDE_ASM` | `1,532` (`0x5FC`) | CGenericGameStorage complete |
| [`src/gtag.cpp`](src/gtag.cpp) | `0x2331F0`–`0x233648` | `0x003321F0`–`0x00332648` | `1 / 2` byte-matched (`FUN_003325f0`) + `1` logic-verified `NON_MATCHING` (`FUN_003321f0`) | `84` (`0x54`) | GTAG archive loader complete |
| [`src/waterlevel.cpp`](src/waterlevel.cpp) | `0x26A370`–`0x26D4F8` | `0x00369370`–`0x0036C4F8` | `8 / 23` byte-matched (`FUN_00369370`, `93a0`, `9400`, `9430`, `aa10`, `c0c0`, `c0e0`, `c4e8`) + `14` logic-verified `NON_MATCHING`; 1 orphaned 4B stub (`func_0036AFC8`) in `INCLUDE_ASM` | `324` (`0x144`) | cBuoyancy / CWaterCreatures complete |
| [`src/bridges.cpp`](src/bridges.cpp) | `0x0765E0`–`0x0777D8` | `0x001755E0`–`0x001767D8` | `7 / 10` byte-matched (`FUN_001755e0`, `5600`, `6680`, `6770`, `6798`, `67a8`, `67c0`) + `3` logic-verified `NON_MATCHING` (`FUN_00175620`, `6310`, `63e0`) | `392` (`0x188`) | CBridges (Ferris wheel) complete |
| [`src/projectile.cpp`](src/projectile.cpp) | `0x07FFA8`–`0x082C58` | `0x0017EFA8`–`0x00181C58` | `1 / 13` byte-matched (`FUN_0017eff0`) + `11` logic-verified `NON_MATCHING`; `func_00181C50` 4B stub in `INCLUDE_ASM` | `24` (`0x18`) | CProjectileInfo complete |
| [`src/glass.cpp`](src/glass.cpp) | `0x02D2D0`–`0x031DC8` | `0x0012C2D0`–`0x00130DC8` | `7 / 24` byte-matched (`FUN_0012c370`, `ca50`, `dd90`, `eb20`, `ebd8`, `30d58`, `30da8`) + `16` logic-verified `NON_MATCHING`; `func_00130278` 4B stub in `INCLUDE_ASM` | `664` (`0x298`) | CGlass complete |
| [`src/watercannon.cpp`](src/watercannon.cpp) | `0x0879E8`–`0x0889D0` | `0x001869E8`–`0x001879D0` | `9 / 9` (`FUN_001869e8`–`FUN_00187960`) | `4,072` (`0xFE8`) | 100% Matched |
| [`src/specialfx.cpp`](src/specialfx.cpp) | `0x067AE0`–`0x06FEC8` | `0x00166AE0`–`0x0016EEC8` | `16 / 51` byte-matched (`FUN_00166c68`, `6ca0`, `7ea0`, `8f70`, `9080`, `9140`, `9c90`, `9cc0`, `a250`, `af20`, `b130`, `b5e8`, `b800`, `b830`, `bfc8`, `eea0`) + `32` logic-verified `NON_MATCHING`; 3 stubs (`func_0016B9A8`, `func_0016ED20`, `func_0016EEC0`) in `INCLUDE_ASM` | `912` (`0x390`) | CSpecialFX / CBulletTraces / C3dMarkers complete |
| [`src/clouds.cpp`](src/clouds.cpp) | `0x08DCD8`–`0x08F540` | `0x0018CCD8`–`0x0018E540` | `2 / 6` byte-matched (`FUN_0018ccd8`, `FUN_0018dd90`) + `4` logic-verified `NON_MATCHING` (`FUN_0018cd88`, `FUN_0018ce80`, `FUN_0018ddc0`, `FUN_0018e380`) | `220` (`0xDC`) | CClouds complete |
| [`src/sprite2d.cpp`](src/sprite2d.cpp) | `0x2E0B58`–`0x2E1D98` | `0x003DFB58`–`0x003E0D98` | `17 / 28` byte-matched (`FUN_003dfb58`–`c10`, `ce8`–`ff80`, `ffd0`, `0ad0`–`0c90`) + `9` logic-verified `NON_MATCHING`; 2 orphaned 4B stubs (`func_003DFCE0`, `func_003DFF78`) in `INCLUDE_ASM` | `1,728` (`0x6C0`) | CSprite2d complete |
| [`src/cutscene.cpp`](src/cutscene.cpp) | `0x327088`–`0x3299D0` | `0x00426088`–`0x004289D0` | `5 / 19` byte-matched (`FUN_00426188`, `func_0042621C`, `FUN_004277b8`, `FUN_00428110`, `FUN_00428170`) + `11` logic-verified `NON_MATCHING`; jump-table `FUN_00426220`+`func_00426858` and 4B stub `func_00428168` in `INCLUDE_ASM` | `480` (`0x1E0`) | CCutsceneMgr complete |
| [`src/audio.cpp`](src/audio.cpp) | `0x1FB390`–`0x1FBEA0` | `0x002FA390`–`0x002FAEA0` | `58 / 60` byte-matched (`FUN_002fa390`–`FUN_002fae60`; 2 orphaned 4B stubs `func_002FAAA8`, `func_002FAC18` in `INCLUDE_ASM`) | `2,728` (`0xAA8`) | cDMAudio complete |

## Reconstructed Types & Headers
- [`include/common.h`](include/common.h) — Base integer/float types and `INCLUDE_ASM` macros.
- [`include/CVector.h`](include/CVector.h) — `CVector` and `CVectorPad`.
- [`include/CMatrix.h`](include/CMatrix.h) — `CMatrix` (`right`, `up`, `at`, `pos`, `SetRotateZOnly`, `SetRotateZ`).
- [`include/CRect.h`](include/CRect.h) — `CRect` (`left`, `top`, `right`, `bottom`).
- [`include/CPool.h`](include/CPool.h) — `CPool` layout and pool helper declarations (`FUN_0047e858`, `FUN_0047e8f0`, `FUN_0047e938`).
- [`include/CPtrList.h`](include/CPtrList.h) — `CPtrNodeDoubleLink`, `CPtrListDoubleLink`, `CEntryInfoNode`, `CSector` (`m_dummies`, `m_dummiesOverlap`).
- [`include/CPlaceable.h`](include/CPlaceable.h) — `CPlaceable` (`0x50` bytes: `m_matrix`, `m_pMatrix`, `m_pEntry`, `m_bOwnsMatrix`).
- [`include/CEntity.h`](include/CEntity.h) — `CEntity` (`0x60` bytes, inherits `CPlaceable`) and `CDummy`.
- [`include/CBuilding.h`](include/CBuilding.h) — `CBuilding` (inherits `CEntity`).
- [`include/CTreadable.h`](include/CTreadable.h) — `CTreadable` (inherits `CBuilding`).
- [`include/CPhysical.h`](include/CPhysical.h) — `CPhysical` (`0x160` bytes, inherits `CEntity`).
- [`include/CStreaming.h`](include/CStreaming.h) — `CStreamingInfo` (`0x18` bytes), `CStreamingRequest`, and `CStreaming` (`0xFC` bytes, including vehicle ring-buffer fields).
- [`include/CDummyObject.h`](include/CDummyObject.h) — `CDummyObject` (inherits `CDummy`).
- [`include/CEventList.h`](include/CEventList.h) — `eEventType`, `eEventEntity`, and `CEvent` (`0x30` bytes) for `CEventList`.
- [`include/CWanted.h`](include/CWanted.h) — `eCrimeType`, `CCrimeBeingQd` (`0x30` bytes), and `CWanted` (`0x358` bytes).
- [`include/CCullZones.h`](include/CCullZones.h) — `CCullZone` (`0x10` bytes).
- [`include/CSkidmarks.h`](include/CSkidmarks.h) — `CSkidmark` (`0x1A0` bytes).
- [`include/CTheZones.h`](include/CTheZones.h) — `CZone` (`0x38` bytes), `CZoneInfo` (`0x48` bytes), and `CTheZones`.
- [`include/CPathFind.h`](include/CPathFind.h) — `CPathNode` (`0xA` bytes), `CCarPathLink` (`0x4` bytes), `CPathLinkInfo` (`0x14` bytes), `CPathSector` (`0xC` bytes), and `CPathFind`.
- [`include/CAutomobile.h`](include/CAutomobile.h) — `CDamageManager` (`0x20` bytes), `CDoor` (`0x30` bytes), `CVehicle` (`0x3B0` bytes), and `CAutomobile` (`0x820` bytes).
- [`include/CBike.h`](include/CBike.h) — `CBike` (`0x6C0` bytes, inherits `CVehicle`).
- [`include/CObject.h`](include/CObject.h) — `CObject` (`0x220` bytes, inherits `CPhysical`).
- [`include/CCollision.h`](include/CCollision.h) — `CSphere`, `CBox`, `CColSphere`, `CColBox`, `CColSubBox`, `CColLine`, `CColPoint`, `CColTriangle`, `CColTrianglePlane`, `CStoredCollPoly`, and `CColModel`.
- [`include/CModelInfo.h`](include/CModelInfo.h) — `CBaseModelInfo`, `CVehicleModelInfo`, and `CModelInfo`.
- [`include/CFire.h`](include/CFire.h) — `CFire` (`0x40` bytes) and `CFireManager` (`0xA10` bytes, 40-slot fire pool).
- [`include/CParticle.h`](include/CParticle.h) — `CParticle` (`0x50` bytes) and `tParticleSystemData` (`0x84` bytes).
- [`include/CCoronas.h`](include/CCoronas.h) — `CRegisteredCorona` (`0x90` bytes) and `CCoronas`.
- [`include/CShadows.h`](include/CShadows.h) — `CStoredShadow` (`0x40` bytes), `CStaticShadow` (`0x80` bytes), `CPermanentShadow` (`0x40` bytes), and `CShadowPolyVert`.
- [`include/lua_func.h`](include/lua_func.h) — Lua 5.0 `TObject`, `GCObject`, `UpVal`, `CClosure`, `LClosure`, `LocVar`, `Proto`, `lua_State`.
- [`include/lua_core.h`](include/lua_core.h) — Shared Lua 5.0 `Value`, `TObject`, `TString`, `Udata`, `Node`, `Table`, `Proto`, `UpVal`, `Closure`, `CallInfo`, `lua_Debug`, `global_State`, and `lua_State` layouts (`lmem`, `ltable`, `lstring`, `lobject`, `ldo`).

## Phase 1 Priority Queue (Core Singletons First)
Work strictly top-to-bottom. Locate each class's contiguous function block in `splat.yaml`, split, decompile, verify, commit, and mark `[x]`:
- [x] `pools` (`CPools` — locks down `CPool` template/slot layout)
- [x] `world` (`CWorld` — sector lists, entity add/remove, `CEntity`/`CPhysical` offsets)
- [x] `game` (`CGame` — subsystem init/shutdown lifecycle)
- [x] `camera` (`CCamera` — `CMatrix`/`CVector` R5900 EABI conventions)
- [x] `playerinfo` (`CPlayerInfo` — bridges `CWanted`, `CPed`, `CVehicle`)
- [x] `pad` (`CPad` — controller input state)
- [x] `font` (`CFont` — UI text layout)
- [x] `hud` (`CHud` — HUD state & globals)
- [x] `radar` (`CRadar` — blips, zones, vector math)
- [x] `garages` (`CGarages` — vehicle/world interaction)

## Phase 2 Priority Queue
- [x] `thescripts` (`CTheScripts` — SCM bytecode interpreter & mission scripts)
- [x] `streaming` (`CStreaming` — asset/model loading & CD/ISO streaming)
- [x] `pathfind` (`CPathFind` — vehicle & ped navigation nodes)
- [x] `carctrl` (`CCarCtrl` — traffic AI, spawning & pathing)
- [x] `population` (`CPopulation` — ped spawning & zone density)
- [x] `automobile` (`CAutomobile` — 4-wheel vehicle physics & damage)
- [x] `ped` (`CPed` — pedestrian state machine, movement & combat)
- [x] `wanted` (`CWanted` — police star levels & crime response)
- [x] `pickups` (`CPickups` — weapons, health, armor & bribes)
- [x] `stats` (`CStats` — player progress, percentages & records)

## Phase 3 Priority Queue
- [x] `vehicle` (`CVehicle` — base vehicle class shared by cars, bikes, boats & helis)
- [x] `playerped` (`CPlayerPed` — player movement, targeting, stamina & controls)
- [x] `weapon` (`CWeapon` — firing, reloading, projectiles & damage)
- [x] `object` (`CObject` — dynamic world props, breakables & mission objects)
- [x] `collision` (`CCollision` — sphere/box/triangle intersection & physics response)
- [x] `colmodel` (`CColModel` / `CColStore` — collision bounds & streaming)
- [x] `handling` (N/A — pre-compiled into `GTAG` binary archive `FUN_003321f0`)
- [x] `modelinfo` (`CModelInfo` — model descriptors & archetype registry)
- [x] `renderer` (`CRenderer` — frustum culling, visible lists & render pipeline)
- [x] `weather` (`CWeather` — weather transitions, rain, wind & fog state)
- [x] `timecycle` (`CTimeCycle` — sky, ambient & directional lighting tables)
- [x] `fire` (`CFireManager` — fire propagation, burning entities & extinguishers)
- [x] `particle` (`CParticle` — particle emitters, smoke, sparks & blood)
- [x] `coronas` (`CCoronas` — light flares, headlights & streetlamps)
- [x] `shadows` (`CShadows` — dynamic entity & static ground shadows)
- [x] `bike` (`CBike` — two-wheel vehicle physics & rider leaning)
- [x] `boat` (`CBoat` — buoyancy, water physics & wakes)
- [x] `heli` (`CHeli` — rotor physics & helicopter flight handling)
- [x] `frontend` (`CMenuManager` — pause menu, map screen & settings)
- [x] `save` (`CGenericGameStorage` — memory card save/load serialization)

## Phase 4 Matching Pass Priority Queue
- [x] `boat` (0/7 `NON_MATCHING` converted; 7 remain `NON_MATCHING`)
- [x] `heli` (0/7 `NON_MATCHING` converted; 7 remain `NON_MATCHING`)
- [x] `modelinfo` (6/7 `NON_MATCHING` converted; 1 remains `NON_MATCHING`)
- [x] `stats` (3/7 `NON_MATCHING` converted; 4 remain `NON_MATCHING`)
- [x] `game` (5/8 `NON_MATCHING` converted; 3 remain `NON_MATCHING`)
- [x] `weather` (0/9 `NON_MATCHING` converted; 9 remain `NON_MATCHING`)
- [x] `particle` (0/9 `NON_MATCHING` converted; 9 remain `NON_MATCHING`)
- [x] `collision` (0/11 `NON_MATCHING` converted; 8 use VU0 instructions, 3 remain `NON_MATCHING`)
- [x] `camera` (5/13 `NON_MATCHING` converted; 8 remain `NON_MATCHING`)
- [x] `fire` (2/13 `NON_MATCHING` converted; 11 remain `NON_MATCHING`)
- [x] `hud` (9/14 `NON_MATCHING` converted; 5 remain `NON_MATCHING`)
- [x] `playerinfo` (12/17 `NON_MATCHING` converted; 5 remain `NON_MATCHING`)
- [x] `automobile` (6/20 `NON_MATCHING` converted; 14 remain `NON_MATCHING`)
- [x] `object` (6/21 `NON_MATCHING` converted; 15 remain `NON_MATCHING`)
- [x] `bike` (5/21 `NON_MATCHING` converted; 16 remain `NON_MATCHING`)
- [x] `shadows` (3/25 `NON_MATCHING` converted; 22 remain `NON_MATCHING`)
- [x] `renderer` (2/27 `NON_MATCHING` converted; 25 remain `NON_MATCHING`)
- [x] `save` (11/28 `NON_MATCHING` converted; 17 remain `NON_MATCHING`)
- [x] `font` (25/29 `NON_MATCHING` converted; 4 remain `NON_MATCHING`)
- [x] `pickups` (4/30 `NON_MATCHING` converted; 26 remain `NON_MATCHING`)
- [x] `pathfind` (2/31 `NON_MATCHING` converted; 29 remain `NON_MATCHING`)
- [x] `population` (5/32 `NON_MATCHING` converted; 27 remain `NON_MATCHING`)
- [x] `thescripts` (6/36 `NON_MATCHING` converted; 30 remain `NON_MATCHING`)
- [x] `pad` (27/37 `NON_MATCHING` converted; 10 remain `NON_MATCHING`)
- [x] `ped` (14/38 `NON_MATCHING` converted; 24 remain `NON_MATCHING`)
- [-] `weapon` (convert 38 `NON_MATCHING` → byte-matched)
- [-] `garages` (convert 47 `NON_MATCHING` → byte-matched)
- [-] `radar` (convert 54 `NON_MATCHING` → byte-matched)
- [-] `playerped` (convert 55 `NON_MATCHING` → byte-matched)
- [-] `frontend` (convert 55 `NON_MATCHING` → byte-matched)
- [-] `world` (convert 59 `NON_MATCHING` → byte-matched)
- [-] `carctrl` (convert 60 `NON_MATCHING` → byte-matched)
- [-] `vehicle` (convert 74 `NON_MATCHING` → byte-matched)

## Phase 4 Untouched Subsystems & Part 2 Priority Queue
- [x] `gtag` (`FUN_003321f0` pre-compiled `GTAG` binary archive loader)
- [x] `waterlevel` (`CWaterLevel` — ocean/water height, waves & buoyancy)
- [x] `bridges` (`CBridges` — drawbridges & state updates)
- [x] `projectile` (`CProjectileInfo` — rockets, grenades, Molotovs)
- [x] `glass` (`CGlass` — breakable windows & shards)
- [x] `rubbish` (`CRubbish` — street litter & wind physics; already in `src/waterlevel.cpp`)
- [x] `watercannon` (`CWaterCannons` — firetruck water jets)
- [x] `specialfx` (`CSpecialFX` — tracers, motion blur, bullet trails)
- [x] `clouds` (`CClouds` — sky dome, sun/moon & stars)
- [x] `sprite2d` (`CSprite2d` — 2D HUD/menu sprite rendering)
- [x] `cutscene` (`CCutsceneMgr` — cutscene playback & camera tracks)
- [x] `replay` (N/A — `GTA_REPLAY` is PC-only; `CReplay` is stubbed out on PS2 and absent from `CGame::Initialise`/`ShutDown`/`Process`)
- [x] `audio` (`cDMAudio` — 58/58 C++ functions byte-matched; 2 orphaned 4B stubs in `INCLUDE_ASM`)
- [x] `automobile2` (`CAutomobile` part 2a — VRAM `0x00154AB8..0x0015DC50`, ~36 KB)
- [x] `automobile3` (`CAutomobile` part 2b — VRAM `0x0015DC50..0x00166AE0`, ~36 KB)
- [x] `ped2` (`CPed` part 2 — remaining AI tasks & combat state machine)
- [x] `pad2` (`CPad` part 2 — `UpdatePads`, cheats & camera controls)
- [x] `thescripts2` (`CRunningScript` part 2 — remaining mission script opcodes)

## Phase 5 Discovery Priority Queue (Untouched Subsystems & Scoped Part 2 Slices)
- [x] `missionaudio` (`cMusicManager` / PS2 IOP mission & music RPCs — VRAM `0x0010AB68..0x001104A0`, ~22 KB)
- [x] `waypoints` (`CRadar` / GPS waypoint & route helpers — VRAM `0x00356448..0x0035C058`, ~23 KB)
- [x] `empire` (Empire Building & Gang stats/records `PER_COM`/`BAL_BUR` — VRAM `0x0028B2C0..0x002994E8`, ~52 KB)
- [x] `stuntjumps` (`CStuntJumpManager` / Rampages / Red Balloons `MO_USJ`/`MO_RAMP`/`MO_HP` — VRAM `0x0026B678..0x002791D0`, ~56 KB)
- [ ] `audiomgr` (`cAudioManager` core engine after `cDMAudio` — VRAM `0x002FAEA0..0x00308000`, ~53 KB)
- [ ] `ped2` (`CPed` part 2 — AI & combat state machine slice 1, VRAM `0x001F4BF0..0x00205A68`, ~66 KB)
- [ ] `ped3` (`CPed` part 3 — mission/random ped & task helpers slice 2, VRAM `0x00205A68..0x002161F8`, ~69 KB)
- [ ] `tasks` (`CTask` hierarchy & ped intelligence slice 3, VRAM `0x002161F8..0x00228700`, ~75 KB)
- [ ] `thescripts2` (`CRunningScript` part 2 — script opcodes & `GA_19`/`GA_20`, VRAM `0x00256E60..0x00262CE8`, ~48 KB)
- [ ] `world2` (`CWorld` part 2 — sector scans & line-of-sight queries, VRAM `0x00199CA0..0x001A7BD0`, ~57 KB)
- [ ] `camera2` (`CCamera` part 2 — spline/cutscene/mode transitions, VRAM `0x0037B2C8..0x00387278`, ~49 KB)
- [ ] `garages2` (`CGarages` part 2 / cranes / pay-n-spray, VRAM `0x0040D618..0x0041E658`, ~69 KB)
- [ ] `weapon2` (`CWeapon` / script area vehicle & road helpers, VRAM `0x002D08C8..0x002DB398`, ~43 KB)
- [ ] `multiplayer` (Ad-hoc multiplayer game events & peer sync `SYNC_PEER_GROUP`/`GAMESTATE`, VRAM `0x0031FCE8..0x0032E578`, ~59 KB)
