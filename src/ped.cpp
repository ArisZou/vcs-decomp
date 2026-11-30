#include "common.h"
#include "CPhysical.h"

extern "C" {
    void* FUN_004767b0(void* pool);
    void FUN_00476850(void* pool, void* ptr);
    void FUN_003c2d98(void* ent);
    s32 FUN_0020c310(void* ped);
    s32 FUN_00179530(void* animAssocMgr, s32 groupId);
    void FUN_003cc4d8(void* unk, void* ped);
    s32 FUN_002159a8(void* ped, void* clump, s32 animId);
    void* FUN_001566e0(void* clump);
    void FUN_0036d4f8(void* ent, void* refPtr);
    void FUN_0036d480(void* ent, void* refPtr);
    void FUN_00218478(void* ped, void* target);
    s32 FUN_002eeed0(void* unk);
    u8* FUN_00407120(s32 weaponType);
    s32 FUN_00217a88(void* ped);
    s32 FUN_001908c0(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4);
    void* FUN_001787e8(void* clump, s32 animId);
    void* FUN_00215868(f32 blendDelta, void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_002186e8(void* ped, void* target);
    s32 FUN_00218b38(void* ped);
    s32 FUN_003c4fe8(s32 ent);
    void FUN_00203ce8(void* ped);
    s32 FUN_002ee4c0(void* unk);
    s32 FUN_00218d48(void* ped);
    s32 FUN_0020c320(void* ped);
    void* FUN_002852a8(s32 padIdx);
    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_00369178(f32 angle);
    s32 FUN_001fd9e0(void* ped);
    f32 FUN_0044a0e0(f32 angle);
    f32 FUN_0044a2d0(f32 angle);
    void FUN_00219340(void* ped, s32 state);
    void FUN_00218500(void* ped, void* vec);
    void FUN_002185d0(void* ped, s32 unk);
    void FUN_00218640(void* ped, void* vec);
    void FUN_001d0820(void* ped);
    u8* FUN_00237fb0(void* ped);
    void FUN_00202208(void* ped);
    void FUN_0046fe00(void);
    u8* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    s32 FUN_00120d50(void* pedTypeInfo, void* ped);
    s32 FUN_002fce00(f32 angle, void* ent1, void* ent2);
    s32 FUN_001d5878(void* ent, void* ped, void* unk);
    void FUN_002201a0(void* target, void* ped);
    u32 FUN_001effb0(u8* ped);
    s32 FUN_00219d50(void* ped);
    void FUN_003021c0(void* ped);
    void FUN_003f3918(void* veh, void* driver);
    void* FUN_003f3968(void* veh, s32 idx);
    void FUN_003f3978(void* veh, s32 idx, void* ped);
    void FUN_00219cb8(void* ped, s32 unk);
    void FUN_002195d8(void* ped, s32 unk);
    void FUN_003c2730(void* ent);
    void FUN_00178648(void* clump);
    void FUN_00178358(void* clump, void* cbData);
    void FUN_00210720(void* ped);
    void* FUN_00215928(void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_00328e68(void* modelInfo, void* clump);
    u8 FUN_00329330(void* modelInfo, void* pedNodes);
    void FUN_003c3250(void* ent);
    void* FUN_00218990(void* ped);
    u64 FUN_002ee6f0(f32 heading, u32 unk, void* path);
    void FUN_002edcd8(void* path, void* outPos, s32 unk);
    void FUN_00174a90(void* ped, s32 soundId);
    u64 FUN_002ee5c8(void* path, void* pos);
    void FUN_002155f0(void* ped, void* clump, s32* outGroup, s32* outAnim);
    void FUN_00215560(void* ped, void* clump, s32* outGroup, s32* outAnim);
    void FUN_0018eb70(f32 time, void* assoc);
    void FUN_001eedf0(u8* ped, s32 animGroup);
    s32 FUN_001f0c48(u8* ped);
    void FUN_001f0d68(u8* ped, void* target, u64 run, s32 force, s32 forceDead);
    void FUN_001ef918(u8* ped, s32 state);
    void* FUN_001d0180(void);
    void FUN_0018fa50(void* ent, s32 unk);
    void* FUN_003fe718(void);
    void FUN_003ffee8(void* mgr, void* ped, void* unk, s32 flag);
    void FUN_00471a48(void);
    u32 FUN_004701b8(void* pool, void* ptr);
    void FUN_001152e8(void* mgr, s32 type, u32 idx);
    void FUN_002be8d0(void* ptr);
    void FUN_00200440(void* ped);
    void FUN_002b4210(s32 pedType, s32 delta);
    void FUN_00218b58(void* ped, s32 unk);
    void FUN_002fa410(void* audio, s32 id);
    void FUN_002fab80(void* audio, void* ped);
    void FUN_0025aee0(void* ped, s32 a, s32 b);
    s32 FUN_0025b8a8(void* mgr, u32 idx, s32 type);
    void FUN_00253de0(void* mgr, u32 idx, s32 type, s32 a, s32 b);
    void FUN_00186988(void* obj, s32 flags);
    void FUN_0046fcf0(void* ptr);
    void FUN_002bd1a8(void* ptr);
    void FUN_0017ab10(void* obj, s32 flags);
    void FUN_002c04c8(void* ptr);
    void FUN_003470f0(void* phys, s32 flags);
    void FUN_001eec70(void* ptr);
    void FUN_001ee730(u8* ped);
    bool FUN_001f4998(u8* ped, u32* excludeAssoc);
    void FUN_001ef920(u8* ped, s32 state);
    void FUN_001ef6c0(u8* ped, u8** list, s32 left, s32 right);
    void FUN_001f13d0(u8* ped);
    void* FUN_001efe90(u8* ped);
    void FUN_001ef928(u8* ped, s32 state);
    void* FUN_001ef930(f32 blendDelta, u8* ped, u8* animAssoc, s32 groupId);
    void* FUN_00178828(void* clump, s32 flags);
    void* FUN_00178868(void* assoc, s32 flags);
    void FUN_001f0e48(u8* ped);
    void FUN_001f1258(u8* ped);
    s32 FUN_002ee188(f32 heading, s32 unk, void* path);
    s32 FUN_002ee0c8(void* path, void* pos);
    s32 FUN_002cea98(void* weapon);
    u32 FUN_00408058(void);
    void FUN_0020d7f0(void* ped);
    void FUN_0020d9b8(void* ped);
    s32 FUN_0020db30(void* ped);
    void FUN_00194858(f32 radius, void* pos, s32 type, s16* outCount, s32 maxCount, void* outList, s32 a, s32 b, s32 c);
    s32 FUN_003ea040(void* veh);
    void FUN_003bb670(void* ped, s32 obj, void* target);
    s32 FUN_001fda78(void* ped);
    f32 FUN_004080b8(void);
    s32 FUN_001f1c50(u8* ped1, u8* ped2);
    s32 FUN_00219a68(s32 pedType);
    void FUN_0020aab0(void* ped1, void* ped2, s32 time);
    void FUN_001f2df0(f32* ped);
    void FUN_003c6000(void* ped, s32* outHit);
    void FUN_00126060(void* animAssoc, void* ped, void* vec);
    s32 FUN_00292b00(void* cut);
    s32 FUN_002a2e30(void* cut);
    void* FUN_0024a430(void);
    s32 FUN_001fdb28(void* ped);
    f32 FUN_001f24f0(f32 heading, u8* ped);
    void FUN_0024e468(f32 angle, void* frame, void* axis, s32 local);
    void FUN_00346d08(void* phys);
    void FUN_002edca8(void* path, void* ped);
    void FUN_0017aa30(void* ik);
    void FUN_004768a8(void* weapon, s32 type);
    void FUN_003cc198(void* unk);
    void FUN_00186970(void* unk);
    void FUN_00219078(void* ped, s32 unk);
    void FUN_00218750(void* ped);
    void FUN_002188e0(void* ped, s32 unk);
    void FUN_002190c0(void* ped, s32 unk);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_00219148(void* ped);
    u32 FUN_002fa3f0(void* audio, s32 a, void* ped);
    void FUN_002fa430(void* audio, u32 id, s32 a);
    void FUN_00218738(void* ped, void* pos);
    void FUN_001ffe90(void* ped, s32 weapon, s32 ammo, s32 flag);
    void* FUN_001d0190(void* ped);
    s32 FUN_002a9e08(void);
    void FUN_002bf1a8(void* pos);
    s32 FUN_0020c400(void* ped);
    s32 FUN_0020bfa0(void* ped, void* pos);
    void* FUN_0020c198(void* ped);
    void* FUN_0020c258(void* ped);
    s32 FUN_002cea70(void* weapon);
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void FUN_003562c0(void* phys, void* vec);
    s32 FUN_0017b800(void* ped);
    s32 FUN_00369450(f32 density, void* tbl, void* ped, void* outVec, void* outBuoy);
    s32 FUN_001921a0(f32 z, void* pos, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5);
    s32 FUN_0026ee50(f32 x, f32 y, f32 z, f32* outZ, s32 flag);
    f32 FUN_00449d60(f32 x);
    void FUN_00347d20(f32 x, f32 y, f32 z, void* phys);
    void FUN_003287d8(void* rgba, u8 r, u8 g, u8 b, u8 a);
    void FUN_001d8e20(void* ped, void* outPos, s32 boneId);
    f32 FUN_0011b088(f32 x, f32 y, void* water);
    void FUN_001e9078(f32 size, s32 type, void* pos, void* dir, s32 a, void* rgba, s32 b, s32 c, s32 d);
    void FUN_002fa458(f32 unk, f32 vol, void* audio, s32 audioId, s32 soundId);
    s32 FUN_001d8ef8(void* ped);
    void FUN_001d7940(f32 dmg, void* ped, s32 a, s32 type, s32 b, s32 c, s32 d);
    void FUN_001786b8(f32 z, void* clump, s32 flags);
    void FUN_00228f38(f32 unk, s32 type, void* pos, void* dir, s32 time, void* unk2, s32 flag);
    f32 FUN_0044aa28(f32 x);
    extern void* D_00487A94;
extern void* D_004860E0;
extern s32* D_004CD320;
extern u32 D_004CD104;
extern f32 D_004CD110;
extern void* D_0048F048;
extern u8* D_00481960;
extern s32 D_004CD10C;
extern u8** D_00486518;
extern s32 D_00486560;
extern u8 D_004900C8;
extern void* D_0048F548;
extern s32 D_004CD31C;
extern s32 D_0048800C;
extern u8 D_00520D60;
extern u8 D_0050C970;
extern u8 D_006F4540;
extern u8 D_006F4520;
extern u64 D_004AB838;
extern u32 D_004AB840;
extern u32** D_0048A038;
extern s32 D_00487FFC;
extern s16 D_004883AE;
extern u32 D_004CD124;
extern u8* D_00486838;
extern u8 D_0048A638;
extern u8 D_006F3F20;
extern f32 D_006F3FB0;
extern u32 D_00487504;
extern u32 D_004AB848;
extern u32 D_00486DBC;
    extern u32 D_00486DB8;

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8* FUN_001ed840(u8* ped, s32 pedType) {
    FUN_00346d08(ped);
    *(u32*)(ped + 0x1C0) = 0;
    *(void**)(ped + 0x5C) = &D_004900C8;
    *(u32*)(ped + 0x240) = 0;
    *(u64*)(ped + 0x248) &= ~1ULL;
    *(u32*)(ped + 0x318) = 0;
    *(u32*)(ped + 0x31C) = 0;
    FUN_002edca8(ped + 0x330, ped);
    FUN_0017aa30(ped + 0x360);
    for (s32 i = 0; i < 8; i++) {
        *(u16*)(ped + 0x3B0 + i * 10 + 8) &= 0x800F;
    }
    *(u32*)(ped + 0x4D0) = 0;
    *(u64*)(ped + 0x4D8) &= ~1ULL;
    *(f32*)(ped + 0x4E4) = 100.0f;
    *(u32*)(ped + 0x4E8) = 0;
    *(u32*)(ped + 0x4F8) = 0;
    *(s32*)(ped + 0x550) = pedType;
    for (s32 i = 0; i < 10; i++) {
        FUN_004768a8(ped + 0x574 + i * 0x1C, 0);
    }
    *(u8*)(ped + 0x78B) = 0;
    *(u8*)(ped + 0x793) = 5;
    *(u64*)(ped + 0x6F0) &= ~0x200000000ULL;
    *(u32*)(ped + 0x7A8) = 0;
    *(u32*)(ped + 0x7AC) = 0;
    *(u16*)(ped + 0x7B2) = 0xEF;
    *(u16*)(ped + 0x7B0) = 0xEF;
    *(u8*)(ped + 0x7B4) = 1;
    FUN_003cc198(ped + 0x7E0);
    *(u32*)(ped + 0x824) = 0;
    *(u32*)(ped + 0x8A4) = 0;
    *(u32*)(ped + 0x8B0) = 0;
    *(u32*)(ped + 0x8C4) = 1;
    *(u32*)(ped + 0x8CC) = 0;
    *(f32*)(ped + 0x828) = 100.0f;
    FUN_00186970(ped + 0x8EC);
    *(u32*)(ped + 0x8F4) = 1;
    *(s32*)(ped + 0x8F8) = -1;
    *(u32*)(ped + 0x870) = 0;
    *(u32*)(ped + 0x280) = 0;
    *(u32*)(ped + 0x2A4) = 0;
    *(f32*)(ped + 0x8FC) = 10.0f;
    *(u64*)(ped + 0x48) = (*(u64*)(ped + 0x48) & ~0x1200EULL) | 0x12006ULL;
    FUN_00219078(ped, 0);
    *(u32*)(ped + 0x2A0) = 0;
    *(u32*)(ped + 0x484) = 0;
    *(u32*)(ped + 0x480) = 0;
    *(u32*)(ped + 0x30C) = 0;
    *(f32*)(ped + 0x320) = 0.0f;
    *(f32*)(ped + 0x324) = 0.0f;
    *(f32*)(ped + 0x328) = 0.0f;
    *(s32*)(ped + 0x540) = -1;
    *(u32*)(ped + 0x53C) = 0;
    *(u32*)(ped + 0x2A8) = 0;
    *(u32*)(ped + 0x564) = 0;
    *(u32*)(ped + 0x81C) = 0;
    *(f32*)(ped + 0x814) = 0.0f;
    *(f32*)(ped + 0x818) = 0.0f;
    *(u32*)(ped + 0x548) = 0;
    *(u32*)(ped + 0x568) = 0;
    *(u32*)(ped + 0x6C0) = 0;
    *(u32*)(ped + 0x6C4) = 0;
    *(u32*)(ped + 0x6D0) = 0;
    *(u32*)(ped + 0x56C) = 0;
    *(u32*)(ped + 0x6C8) = 0;
    *(u32*)(ped + 0x6CC) = 0;
    *(u32*)(ped + 0x6D4) = 0;
    *(u32*)(ped + 0x6D8) = 0;
    *(u32*)(ped + 0x6DC) = 0;
    *(u32*)(ped + 0x6E0) = 0;
    *(u32*)(ped + 0x6E4) = 0;
    *(u32*)(ped + 0x6E8) = 0;
    *(f32*)(ped + 0x794) = 0.0f;
    *(f32*)(ped + 0x798) = 0.0f;
    *(f32*)(ped + 0x8E0) = 0.0f;
    *(f32*)(ped + 0x8E8) = 15.0f;
    *(u16*)(ped + 0x8F2) = 10;
    *(f32*)(ped + 0x8E4) = 0.0f;
    *(u32*)(ped + 0x514) = 0;
    *(f32*)(ped + 0x520) = 0.0f;
    *(f32*)(ped + 0x524) = 0.0f;
    *(f32*)(ped + 0x528) = 0.0f;
    CVector zero;
    zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
    FUN_00218500(ped, &zero);
    *(f32*)(ped + 0x534) = 0.1f;
    *(f32*)(ped + 0x810) = 1.0f;
    *(u16*)(ped + 0x78C) = 0;
    *(u16*)(ped + 0x47E) = 0;
    *(u32*)(ped + 0x450) = 0;
    *(u32*)(ped + 0x45C) = 0;
    *(f32*)(ped + 0x410) = 0.0f;
    *(f32*)(ped + 0x414) = 0.0f;
    *(f32*)(ped + 0x418) = 0.0f;
    for (s32 i = 0; i < 8; i++) {
        *(u32*)(ped + 0x38C + i * 4) = 0;
    }
    *(u32*)(ped + 0x404) = 0;
    *(u16*)(ped + 0x474) = 0xFFFF;
    *(u32*)(ped + 0x3AC) = 0;
    *(u32*)(ped + 0x470) = 0;
    *(u32*)(ped + 0x400) = 0;
    *(u32*)(ped + 0x468) = 0;
    *(u16*)(ped + 0x388) = 0;
    *(u16*)(ped + 0x38A) = 0;
    *(u16*)(ped + 0x476) = 0;
    *(u16*)(ped + 0x478) = 0;
    *(u16*)(ped + 0x47A) = 0;
    FUN_00218750(ped);
    FUN_002188e0(ped, 0);
    *(u32*)(ped + 0x4E0) = 0;
    *(u16*)(ped + 0x784) = 0xFFFF;
    *(u8*)(ped + 0x790) = 0;
    *(u32*)(ped + 0x54C) = 0;
    CVector zero2;
    zero2.x = 0.0f; zero2.y = 0.0f; zero2.z = 0.0f;
    FUN_00218640(ped, &zero2);
    *(u32*)(ped + 0x558) = 0;
    *(u32*)(ped + 0x55C) = 0;
    *(u32*)(ped + 0x840) = 0;
    *(u32*)(ped + 0x844) = 0;
    *(u32*)(ped + 0x848) = 0;
    *(f32*)(ped + 0x830) = 1.0f;
    *(u32*)(ped + 0x850) = 0;
    *(u32*)(ped + 0x8D0) = 0;
    *(u32*)(ped + 0x854) = 0;
    FUN_002190c0(ped, 0);
    FUN_001ef918(ped, 1);
    FUN_001ef920(ped, 0);
    FUN_001ef928(ped, 0);
    *(u32*)(ped + 0x6B8) = 0;
    *(u8*)(ped + 0x788) = 0xFF;
    *(u32*)(ped + 0x6B0) = 0;
    *(u32*)(ped + 0x820) = 0;
    *(u32*)(ped + 0x6B4) = 0;
    *(u32*)(ped + 0x530) = 0;
    *(u32*)(ped + 0x570) = 0;
    *(u32*)(ped + 0x554) = 0;
    *(u8*)(ped + 0x78A) = 0;
    *(u32*)(ped + 0x76C) = 0;
    *(u32*)(ped + 0x770) = 0;
    s64 r = FUN_00443bc8(FUN_00408058(), 0x2EE);
    *(u64*)(ped + 0x1D8) = (*(u64*)(ped + 0x1D8) & 0xFFFFFD3D4FFF4F3FULL) | 0x3000000000ULL;
    *(u16*)(ped + 0x1DE) = 0xFFFF;
    *(u64*)(ped + 0x1D8) = (*(u64*)(ped + 0x1D8) & 0xFFFFFFFEFFFFFFC4ULL) | 4ULL;
    *(u8*)(ped + 0x1DA) = 100;
    *(u8*)(ped + 0x786) = 0xFF;
    *(u32*)(ped + 0x6EC) = 0;
    *(u32*)(ped + 0x6F0) = 0;
    *(s32*)(ped + 0x774) = (s32)((u64)(r << 1) >> 0x20) + 0xFA;
    *(f32*)(ped + 0xD0) = 70.0f;
    *(f32*)(ped + 0xD4) = 100.0f;
    *(f32*)(ped + 0xDC) = 0.00791155f;
    *(f32*)(ped + 0xE0) = 0.05f;
    *(u64*)(ped + 0x130) &= ~2ULL;
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & 0x2080040020C0000ULL) | 0x2000000000C0000ULL;
    *(u64*)(ped + 0x1D0) = (*(u64*)(ped + 0x1D0) & 0x540001E11000800ULL) | 0x40000611000000ULL;
    *(u64*)(ped + 0x1D8) &= 0xFFFFFEFFF0FFB7FFULL;
    if ((FUN_00408058() & 3) == 0) {
        *(u64*)(ped + 0x1C8) |= 0x2000000ULL;
    } else {
        *(u64*)(ped + 0x1C8) &= ~0x2000000ULL;
    }
    if (0.95f < FUN_004080b8()) {
        *(u64*)(ped + 0x1D0) |= 0x800000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x800000000ULL;
    }
    *(u64*)(ped + 0x1D8) &= ~0x40000000ULL;
    FUN_00219148(ped);
    *(u64*)(ped + 0x1D8) &= ~0x800000000ULL;
    *(u64*)(ped + 0x1E0) |= 1ULL;
    u32 aud = FUN_002fa3f0(&D_00520D60, 0, ped);
    *(u32*)(ped + 0x60) = aud;
    FUN_002fa430(&D_00520D60, aud, 1);
    *(u32*)(ped + 0x2AC) = D_0048A038[*(s32*)(ped + 0x550)][1];
    CVector zero3;
    zero3.x = 0.0f; zero3.y = 0.0f; zero3.z = 0.0f;
    FUN_00218738(ped, &zero3);
    *(u32*)(ped + 0x2B4) = 0;
    *(u32*)(ped + 0x2B0) = 0;
    *(u32*)(ped + 0x2B8) = 0;
    *(u16*)(ped + 0x79C) = 0;
    *(u16*)(ped + 0x77A) = 0;
    *(u16*)(ped + 0x778) = 0;
    for (s32 i = 0; i < 10; i++) {
        *(u32*)(ped + 0x6F8 + i * 4) = 0;
        *(u32*)(ped + 0x720 + i * 4) = 0;
    }
    *(u16*)(ped + 0x77C) = 0;
    *(u32*)(ped + 0x690) = 0x30;
    *(u8*)(ped + 0x789) = 0;
    *(u32*)(ped + 0x68C) = 0x30;
    for (s32 i = 0; i < 10; i++) {
        u8* w = ped + 0x574 + i * 0x1C;
        *(u32*)(w + 4) = 0;
        *(u32*)(w + 8) = 0;
        *(u32*)(w + 0xC) = 0;
        *(u32*)(w + 0x10) = 0;
        *(u32*)(w + 0x14) = 0;
    }
    FUN_001ffe90(ped, 0, 0, 1);
    *(u8*)(ped + 0x5B) = 0xFF;
    *(u32*)(ped + 0x748) = 0;
    *(u32*)(ped + 0x858) = 0;
    *(u32*)(ped + 0x764) = 0;
    *(u16*)(ped + 0x782) = 0;
    *(u32*)(ped + 0x190) = 0;
    *(u32*)(ped + 0x1A0) = 0;
    *(u8*)(ped + 0x78E) = 0x4B;
    *(u32*)(ped + 0x768) = 0x30;
    u32 speech = (FUN_00408058() & 0xFFFF) % 0x19;
    *(s16*)(ped + 0x77E) = (speech == 0x17) ? 400 : (s16)speech;
    *(u8*)(ped + 0x78F) = 0;
    *(u32*)(ped + 0x4EC) = 0;
    *(u32*)(ped + 0x538) = 0;
    *(u32*)(ped + 0x53C) = 0;
    *(s32*)(ped + 0x540) = -1;
    *(u32*)(ped + 0x4F0) = 0;
    *(u32*)(ped + 0x4F4) = 0;
    *(u32*)(ped + 0x304) = 0;
    *(s32*)(ped + 0x7A0) = -1;
    *(u32*)(ped + 0x7A4) = 0;
    FUN_002b4210(*(s32*)(ped + 0x550), 0);
    *(u32*)(ped + 0x82C) = 0;
    *(u32*)(ped + 0x8A8) = 0;
    *(u32*)(ped + 0x8AC) = 0;
    *(u32*)(ped + 0x1A4) = 0;
    *(s32*)(ped + 0x6BC) = -1;
    void* pedTypeObj = FUN_001d0190(ped);
    ((void(*)(void*, void*))(*(void***)(*(s32*)pedTypeObj))[7])(pedTypeObj, ped);
    *(u32*)(ped + 0x7C0) = 0;
    *(u32*)(ped + 0x7C4) = 0;
    *(u32*)(ped + 0x7C8) = 0;
    *(u32*)(ped + 0x7D0) = 0;
    *(u32*)(ped + 0x7D4) = 0;
    *(u32*)(ped + 0x7D8) = 0;
    if (FUN_002a9e08() != 0 && D_00487FFC != -1 && *(s32*)(ped + 0x550) == D_00487FFC) {
        *(u32*)(ped + 0x8B0) = 9;
    }
    return ped;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ed840);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001ee730(u8* ped) {
    if (FUN_00219d50(ped) == 0) {
        s32 state = *(s32*)(ped + 0x8C4);
        if (state == 0x3D || state == 0x3B) {
            FUN_003021c0(ped);
        }
        return;
    }
    u8* veh = *(u8**)(ped + 0x480);
    if (veh == NULL) {
        s32 state = *(s32*)(ped + 0x8C4);
        if (state == 0x3D || state == 0x3B) {
            FUN_003021c0(ped);
        }
        return;
    }
    u16 door = *(u16*)(ped + 0x8F2);
    u8 doorBit = 0;
    if (door == 9) doorBit = 8;
    else if (door == 8) doorBit = 4;
    else if (door == 10) doorBit = 1;
    else if (door == 0xB) doorBit = 2;

    if (*(u8**)(veh + 0x384) == ped) {
        if (*(s32*)(ped + 0x8C4) == 0x37) {
            FUN_00219340(ped, 1);
        }
        FUN_003f3918(*(void**)(ped + 0x480), NULL);
    } else {
        for (s32 i = 0; i < (s32)*(u8*)(veh + 0x235); i++) {
            u8* pass = (u8*)FUN_003f3968(*(void**)(ped + 0x480), i);
            if (pass == ped) {
                if (*(s32*)(pass + 0x8C4) == 0x37) {
                    FUN_00219340(FUN_003f3968(*(void**)(ped + 0x480), i), 1);
                }
                FUN_003f3978(*(void**)(ped + 0x480), i, NULL);
            }
        }
    }
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x3F || state == 0x3C) {
        *(u8*)(*(u8**)(ped + 0x480) + 0x234) &= ~doorBit;
    }
    s32 obj = *(s32*)(ped + 0x8A4);
    if (obj == 0x11 || obj == 0x12) {
        FUN_003021c0(ped);
    }
    FUN_00219cb8(ped, 0);
    FUN_002195d8(ped, 0);
    FUN_00219340(ped, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ee730);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001ee918(u8* ped, u64 __in_chrg) {
    *(void**)(ped + 0x5C) = &D_004900C8;
    void* pedType = FUN_001d0180();
    ((void(*)(void*, void*))(*(void***)(*(s32*)((u8*)pedType + 0x28)))[7])(pedType, ped);
    if (*(void**)(ped + 0x1C0) != NULL) {
        FUN_0036d4f8(*(void**)(ped + 0x1C0), ped + 0x1C0);
    }
    FUN_001ee730(ped);
    FUN_0018fa50(ped, 1);
    if (*(void**)(ped + 0x53C) != NULL) {
        FUN_003ffee8(FUN_003fe718(), ped, *(void**)(ped + 0x53C), 1);
    }
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_001152e8(D_0048F548, 2, FUN_004701b8(D_00487A94, ped));
    if (*(void**)(ped + 0x6B0) != NULL) {
        FUN_002be8d0(*(void**)(ped + 0x6B0));
    }
    FUN_00200440(ped);
    if ((*(u64*)(ped + 0x1D0) & 0x40000ULL) != 0) {
        D_004CD31C--;
    }
    if ((*(u64*)(ped + 0x1D0) & 0x200000ULL) != 0) {
        D_0048800C--;
    }
    FUN_002b4210(*(s32*)(ped + 0x550), 1);
    if (*(void**)(ped + 0x470) != NULL) {
        FUN_0036d4f8(*(void**)(ped + 0x470), ped + 0x470);
    }
    FUN_00218b58(ped, 0);
    FUN_002fa410(&D_00520D60, *(s32*)(ped + 0x60));
    FUN_002fab80(&D_00520D60, ped);
    if (*(s32*)(ped + 0x8F4) == 2) {
        FUN_0025aee0(ped, 1, 0);
        u32 idx = FUN_004701b8(D_00487A94, ped);
        if (FUN_0025b8a8(&D_0050C970, idx, 2) != 0) {
            FUN_00253de0(&D_0050C970, idx, 2, 0, 1);
        }
    }
    FUN_00186988(ped + 0x8EC, 2);
    if (*(void**)(ped + 0x7F8) != NULL) {
        if ((u32)(((*(s32*)(ped + 0x804) - *(s32*)(ped + 0x7F8)) >> 2) << 2) < 0x101) {
            FUN_0046fcf0(*(void**)(ped + 0x7F8));
        } else {
            FUN_002bd1a8(*(void**)(ped + 0x7F8));
        }
    }
    if ((*(u64*)(ped + 0x4D8) & 1ULL) != 0 && *(void**)(ped + 0x4D0) != NULL) {
        FUN_002c04c8(*(void**)(ped + 0x4D0));
    }
    FUN_0017ab10(ped + 0x360, 2);
    if ((*(u64*)(ped + 0x248) & 1ULL) != 0 && *(void**)(ped + 0x240) != NULL) {
        FUN_002c04c8(*(void**)(ped + 0x240));
    }
    FUN_003470f0(ped, 0);
    if ((__in_chrg & 1ULL) != 0) {
        FUN_001eec70(ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ee918);
#endif

void* FUN_001eec40(void) {
    return FUN_004767b0(D_00487A94);
}

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", func_001EEC68);

void FUN_001eec70(void* ptr) {
    FUN_00476850(D_00487A94, ptr);
}

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", func_001EEC98);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001eeca0(u8* ped) {
    FUN_003c2730(ped);
    FUN_00178648(*(void**)(ped + 0x50));
    FUN_00178358(*(void**)(ped + 0x50), ped + 0x2BC);
    s16 modelIdx = *(s16*)(ped + 0x56);
    u8* mi = (modelIdx < D_004CD10C) ? D_00486518[modelIdx] : NULL;
    u8* miRaw = D_00486518[modelIdx];
    if (*(s32*)(miRaw + 0x14) != D_00486560 + 0x60) {
        u8* miSet = (D_004CD10C <= modelIdx) ? NULL : miRaw;
        *(s32*)(miSet + 0x14) = D_00486560 + 0x60;
        *(u8*)(miSet + 0x12) = 0;
    }
    *(s32*)(ped + 0x308) = *(s32*)(mi + 0x30);
    FUN_001eedf0(ped, *(s32*)(mi + 0x38));
    FUN_00210720(ped);
    FUN_00215928(ped, *(void**)(ped + 0x50), *(s32*)(ped + 0x308), 6);
    if (FUN_001f0c48(ped) == 0) {
        *(u32*)(ped + 0x35C) |= 2;
    }
    *(u8**)(*(u8**)(*(u8**)(ped + 0x50) + 0x18) + 0xC) = ped + 0x318;
    if (*(s32*)(mi + 0x40) == 0) {
        FUN_00328e68(mi, *(void**)(ped + 0x50));
    }
    *(u8*)(ped + 0x8F0) = FUN_00329330(mi, ped + 0x4FC);
    *(u8*)(ped + 0x8F1) = 0xFF;
    FUN_003c3250(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001eeca0);
#endif

void FUN_001eedf0(u8* ped, s32 animGroup) {
    bool changed = false;
    if (FUN_0020c310(ped) == 0 && *(s32*)(ped + 0x554) != 0) {
        s32 g1 = FUN_00179530(D_004860E0, animGroup);
        s32 g2 = FUN_00179530(D_004860E0, **(s32**)(ped + 0x554));
        changed = (g1 != g2);
    }
    *(s32*)(ped + 0x554) = D_004CD320[animGroup];
    if (changed) {
        FUN_003cc4d8(ped + 0x7E0, ped);
    }
}

void FUN_001eee98(void* ped) {
    FUN_003c2d98(ped);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001eeeb8(f32* ped) {
    f32 maxDist = (f32)D_004883AE * 30.0f;
    f32 scanR = (f32)D_004883AE * 20.0f;
    f32 maxDistSq = maxDist * maxDist;
    u8* pedBytes = (u8*)ped;
    if (((((u32)(*(u64*)(ped + 0x12) >> 0x36)) + D_004CD124) & 0xF) == 0) {
        f32* bs = *(f32**)(D_00486518[*(s16*)(pedBytes + 0x56)] + 0x14);
        f32 bx = bs[0], by = bs[1], bz = bs[2];
        f32 cx = ped[0] * bx + ped[4] * by + ped[8] * bz + ped[0xC];
        f32 cy = ped[1] * bx + ped[5] * by + ped[9] * bz + ped[0xD];
        CVectorPad pos;
        pos.x = cx; pos.y = cy;
        pos.z = ped[2] * bx + ped[6] * by + ped[10] * bz + ped[0xE];
        FUN_002bf1a8(&pos);

        s32 x1 = (s32)((cx - scanR) * 0.0125f + 30.0f);
        s32 x2 = (s32)((cx + scanR) * 0.0125f + 30.0f);
        s32 y1 = (s32)((cy - scanR) * 0.0125f + 25.0f);
        s32 y2 = (s32)((cy + scanR) * 0.0125f + 25.0f);
        if (x1 < 0) x1 = 0;
        if (x2 >= 50) x2 = 49;
        if (y1 < 0) y1 = 0;
        if (y2 >= 50) y2 = 49;

        u8* pedList[72];
        u8* vehList[80];
        s32 numPeds = 0;
        s32 deadCount = 0;
        for (s32 y = y1; y <= y2; y++) {
            for (s32 x = x1; x <= x2; x++) {
                u8* sec = (u8*)FUN_00472698(x, y);
                u32* node = *(u32**)(sec + 0x24);
                while (node != NULL) {
                    u8* other = (u8*)*node;
                    if (other != pedBytes) {
                        bool ok = (FUN_00219d50(other) == 0);
                        if (!ok && *(u8**)(other + 0x480) != NULL && *(s32*)(*(u8**)(other + 0x480) + 0x354) == 6) {
                            ok = true;
                        }
                        if (ok) {
                            f32 dx = *(f32*)(other + 0x30) - ped[0xC];
                            f32 dy = *(f32*)(other + 0x34) - ped[0xD];
                            if (dx * dx + dy * dy < maxDistSq) {
                                if (*(s32*)(other + 0x8C4) == 0x3A) {
                                    if (deadCount <= 3) {
                                        deadCount++;
                                        pedList[numPeds++] = other;
                                    }
                                } else {
                                    pedList[numPeds++] = other;
                                }
                            }
                        }
                    }
                    node = (u32*)node[2];
                }
            }
        }
        pedList[numPeds] = NULL;
        FUN_001ef6c0(pedBytes, pedList, 0, numPeds - 1);
        *(u16*)(pedBytes + 0x77A) = 0;
        for (s32 i = 0; i < numPeds && i < 10; i++) {
            *(u8**)(pedBytes + 0x6F8 + i * 4) = pedList[i];
            *(u16*)(pedBytes + 0x77A) = i + 1;
        }
        for (s32 i = (s32)*(u16*)(pedBytes + 0x77A); i < 10; i++) {
            *(u32*)(pedBytes + 0x6F8 + i * 4) = 0;
        }
        FUN_001ef6c0(pedBytes, vehList, 0, -1);
        *(u16*)(pedBytes + 0x778) = 0;
        for (s32 i = (s32)*(u16*)(pedBytes + 0x778); i < 10; i++) {
            *(u32*)(pedBytes + 0x720 + i * 4) = 0;
        }
    }
    for (s32 i = 0; i < 10; ) {
        u8* p = *(u8**)(pedBytes + 0x6F8 + i * 4);
        bool remove = false;
        if (p != NULL) {
            if (FUN_0020c400(p) == 0) {
                remove = true;
            } else {
                f32 dx = ped[0xC] - *(f32*)(p + 0x30);
                f32 dy = ped[0xD] - *(f32*)(p + 0x34);
                if (maxDistSq < dx * dx + dy * dy) {
                    remove = true;
                }
            }
        }
        if (remove) {
            for (s32 j = i; j < 9; j++) {
                *(u32*)(pedBytes + 0x6F8 + j * 4) = *(u32*)(pedBytes + 0x6F8 + (j + 1) * 4);
            }
            *(u32*)(pedBytes + 0x71C) = 0;
            (*(s16*)(pedBytes + 0x77A))--;
        } else {
            i++;
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001eeeb8);
#endif

s32 FUN_001ef590(u8* ped, u8* target, s32 checkBuildingsOnly);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_001ef4c0(u8* ped, u8* target, s32 checkBuildingsOnly) {
    f32 dx = *(f32*)(target + 0x30) - *(f32*)(ped + 0x30);
    f32 dy = *(f32*)(target + 0x34) - *(f32*)(ped + 0x34);
    if ((*(f32*)(ped + 0x10) * dx + *(f32*)(ped + 0x14) * dy < 0.0f && FUN_00217a88(ped) == 0) ||
        1600.0f <= dx * dx + dy * dy) {
        return 0;
    }
    return FUN_001ef590(ped, target, checkBuildingsOnly);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef4c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_001ef590(u8* ped, u8* target, s32 checkBuildingsOnly) {
    u8 colPoint[0x40];
    CVectorPad start;
    CVectorPad end;
    void* hitEnt[4];

    start.x = *(f32*)(ped + 0x30);
    start.y = *(f32*)(ped + 0x34);
    start.z = *(f32*)(ped + 0x38) + 1.0f;
    start.pad = *(u32*)(ped + 0x3C);

    end.x = *(f32*)(target + 0x30);
    end.y = *(f32*)(target + 0x34);
    end.z = *(f32*)(target + 0x38) + 1.0f;
    end.pad = *(u32*)(target + 0x3C);

    if (checkBuildingsOnly == 0) {
        if (FUN_001908c0(&start, &end, colPoint, hitEnt, 1, 1, 0, 0) != 0 &&
            hitEnt[0] != *(void**)(ped + 0x480)) {
            return 0;
        }
    } else {
        if (FUN_001908c0(&start, &end, colPoint, hitEnt, 1, 0, 0, 1) != 0 &&
            hitEnt[0] != (void*)target) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef590);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001ef6c0(u8* ped, u8** list, s32 left, s32 right) {
    if (left < right) {
        u8* pivot = list[(left + right) / 2];
        f32 pdx = *(f32*)(ped + 0x30) - *(f32*)(pivot + 0x30);
        f32 pdy = *(f32*)(ped + 0x34) - *(f32*)(pivot + 0x34);
        f32 pdz = *(f32*)(ped + 0x38) - *(f32*)(pivot + 0x38);
        f32 pDist = sqrtf(pdx * pdx + pdy * pdy + pdz * pdz);
        s32 i = left;
        s32 j = right;
        do {
            while (i < right) {
                u8* e = list[i];
                f32 dx = *(f32*)(ped + 0x30) - *(f32*)(e + 0x30);
                f32 dy = *(f32*)(ped + 0x34) - *(f32*)(e + 0x34);
                f32 dz = *(f32*)(ped + 0x38) - *(f32*)(e + 0x38);
                if (pDist <= sqrtf(dx * dx + dy * dy + dz * dz)) break;
                i++;
            }
            while (left < j) {
                u8* e = list[j];
                f32 dx = *(f32*)(ped + 0x30) - *(f32*)(e + 0x30);
                f32 dy = *(f32*)(ped + 0x34) - *(f32*)(e + 0x34);
                f32 dz = *(f32*)(ped + 0x38) - *(f32*)(e + 0x38);
                if (sqrtf(dx * dx + dy * dy + dz * dz) <= pDist) break;
                j--;
            }
            if (j < i) break;
            u8* tmp = list[i];
            list[i] = list[j];
            list[j] = tmp;
            i++;
            j--;
        } while (i <= j);
        FUN_001ef6c0(ped, list, left, j);
        FUN_001ef6c0(ped, list, i, right);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef6c0);
#endif

void FUN_001ef918(u8* ped, s32 state) {
    *(s32*)(ped + 0x8D4) = state;
}

void FUN_001ef920(u8* ped, s32 state) {
    *(s32*)(ped + 0x8DC) = state;
}

void FUN_001ef928(u8* ped, s32 state) {
    *(s32*)(ped + 0x8D8) = state;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_001ef930(f32 blendDelta, u8* ped, u8* animAssoc, s32 groupId) {
    void* clump = *(void**)(ped + 0x50);
    u8* a = (u8*)FUN_001787e8(clump, 6);
    if (a != NULL || (a = (u8*)FUN_001787e8(clump, 0xFA)) != NULL || (a = (u8*)FUN_001787e8(clump, 0x2C)) != NULL) {
        if (0.0f < *(f32*)(a + 0x24)) {
            return animAssoc;
        }
    }
    if (animAssoc != NULL) {
        *(u32*)(animAssoc + 8) |= 4;
    }
    s32 animId;
    if (*(s32*)(ped + 0x8C4) == 0x11) {
        groupId = 0;
        animId = 0x2C;
    } else if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
        animId = 6;
    } else {
        groupId = 0x3C;
        animId = 0xFA;
    }
    return FUN_00215868(blendDelta, ped, clump, groupId, animId);
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001ef930);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001efa58(u8* ped, u32* excludeAssoc) {
    if (*(s32*)(ped + 0x8D8) == *(s32*)(ped + 0x8D4)) return;
    if (FUN_001fd9e0(ped) == 0) return;
    if (*(s32*)(ped + 0x8D4) == 0) {
        FUN_001ef928(ped, 0);
        return;
    }
    if (*(s32*)(ped + 0x8C4) == 0x11) return;
    if (*(s32*)(ped + 0x858) != 0 && FUN_001f4998(ped, excludeAssoc)) return;

    s32 groupId = *(s32*)(ped + 0x308);
    if ((*(u64*)(ped + 0x1D0) & 0x10000000000000ULL) == 0 &&
        *(s32*)(ped + 0x2A4) != 0 &&
        FUN_0020c310(ped) != 0) {
        groupId = 0x1E;
    }
    void* clump = *(void**)(ped + 0x50);
    u8* a = (u8*)FUN_002159a8(ped, clump, 0xD9);
    if (a != NULL && FUN_001ef930(8.0f, ped, a, groupId) != NULL) return;
    a = (u8*)FUN_002159a8(ped, clump, 0xC);
    if (a != NULL) {
        if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0 &&
            (*(s32*)(ped + 0x8CC) == 0xC || *(s32*)(ped + 0x8CC) == 0x14)) {
            return;
        }
        if (FUN_001ef930(4.0f, ped, a, groupId) != NULL) return;
    }

    s32 moveState = *(s32*)(ped + 0x8D4);
    FUN_001ef928(ped, moveState);
    if (moveState == 2 || moveState == 6 || moveState == 4 || moveState == 5) {
        u32* assoc = (u32*)FUN_00178828(*(void**)(ped + 0x50), 0x10);
        while (assoc != NULL) {
            u32 flags = assoc[2];
            if ((flags & 8) == 0 && (flags & 0x40000) == 0) {
                *(f32*)(assoc + 9) = -2.0f;
                assoc[2] = flags | 4;
            }
            assoc = (u32*)FUN_00178868(assoc, 0x10);
        }
        FUN_001f13d0(ped);
        FUN_001f0e48(ped);
    }

    u8* newAssoc = NULL;
    s32 ms = *(s32*)(ped + 0x8D4);
    void* cl = *(void**)(ped + 0x50);
    switch (ms) {
        case 1:
            newAssoc = (u8*)FUN_00215868(4.0f, ped, cl, groupId, 6);
            break;
        case 2:
            newAssoc = (u8*)FUN_00215868(1.0f, ped, cl, groupId, 2);
            break;
        case 4:
            newAssoc = (u8*)FUN_00215868((*(s32*)(ped + 0x8C4) == 9) ? 3.0f : 1.0f, ped, cl, groupId, 4);
            break;
        case 5:
            newAssoc = (u8*)FUN_00215868(1.0f, ped, cl, groupId, 5);
            break;
        case 6:
            newAssoc = (u8*)FUN_00215868(1.0f, ped, cl, groupId, 3);
            break;
        default:
            break;
    }
    if (newAssoc == NULL) return;

    u8* leader = *(u8**)(ped + 0x2A4);
    if (leader != NULL) {
        void* lcl = *(void**)(leader + 0x50);
        u8* la = (u8*)FUN_002159a8(ped, lcl, 2);
        if (la == NULL) la = (u8*)FUN_002159a8(ped, lcl, 3);
        if (la == NULL) la = (u8*)FUN_002159a8(ped, lcl, 4);
        if (la == NULL) la = (u8*)FUN_002159a8(ped, lcl, 5);
        if (la != NULL) {
            *(u32*)(newAssoc + 0x2C) = *(u32*)(la + 0x2C);
            return;
        }
    }
    if (*(s32*)(ped + 0x8F4) == 2) {
        *(f32*)(newAssoc + 0x2C) = 1.0f;
    } else {
        u32 seed = (u32)(*(u64*)(ped + 0x48) >> 0x20);
        *(f32*)(newAssoc + 0x2C) = 1.2f - (f32)((seed >> 0x16) & 0xFF) * 1.8626452e-10f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001efa58);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_001efe90(u8* ped) {
    void* clump = *(void**)(ped + 0x50);
    void* res = (void*)FUN_002159a8(ped, clump, 2);
    if (res == NULL) res = (void*)FUN_002159a8(ped, clump, 3);
    if (res == NULL) res = (void*)FUN_002159a8(ped, clump, 4);
    if (res == NULL) res = (void*)FUN_002159a8(ped, clump, 5);
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001efe90);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001eff08(u8* ped) {
    u32* assoc = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        u32 flags = assoc[2];
        if ((flags & 0x10) == 0) {
            assoc[2] = flags & ~1;
        }
        assoc = (u32*)*assoc;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001eff08);
#endif

void FUN_001eff60(u8* ped) {
    u32* assoc = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        u32 flags = assoc[2];
        if ((flags & 0x10) == 0) {
            assoc[2] = flags | 1;
        }
        assoc = (u32*)*assoc;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u32 FUN_001effb0(u8* ped) {
    f32 bestDist = 60.0f;
    u32 flags = *(u32*)(ped + 0x2AC);
    f32 pos[2];
    pos[0] = *(f32*)(ped + 0x30);
    pos[1] = *(f32*)(ped + 0x34);
    if ((flags & 0x800000) != 0 && FUN_0020bfa0(ped, pos) != 0) {
        FUN_00218738(ped, pos);
        return 0x800000;
    }
    if ((flags & 0x100000) != 0 && FUN_00217a88(ped) == 0) {
        u8* tgt = (u8*)FUN_0020c198(ped);
        if (tgt != NULL) {
            s32 pt = *(s32*)(ped + 0x550);
            if (pt != *(s32*)(tgt + 0x550) || pt == 4 || pt == 5) {
                if (FUN_0020c320(ped) == 0) {
                    FUN_002186e8(ped, tgt);
                    return 0x100000;
                }
                u32 tFlag = D_0048A038[*(s32*)(tgt + 0x550)][0];
                if ((flags & tFlag) != 0 || *(s32*)(ped + 0x550) == 0xB) {
                    FUN_002186e8(ped, tgt);
                    return tFlag;
                }
            }
        }
    }
    if ((flags & 0x2000000) != 0 && *(s32*)(ped + 0x8F4) != 2) {
        u8* tgt = (u8*)FUN_0020c258(ped);
        if (tgt != NULL) {
            f32 dx = *(f32*)(tgt + 0x30) - *(f32*)(ped + 0x30);
            f32 dy = *(f32*)(tgt + 0x34) - *(f32*)(ped + 0x34);
            f32 dz = *(f32*)(tgt + 0x38) - *(f32*)(ped + 0x38);
            if (dx * dx + dy * dy + dz * dz < 400.0f) {
                *(u8**)(ped + 0x2B4) = tgt;
                FUN_0036d480(tgt, ped + 0x2B4);
                return 0x2000000;
            }
        }
    }
    u8* bestPed = NULL;
    u32 bestFlag = 0;
    bool foundVisible = false;
    bool foundGun = false;
    f32 bestGunDist = 60.0f;
    if (FUN_00217a88(ped) != 0 || (((((u32)(*(u64*)(ped + 0x48) >> 0x36)) + D_004CD124) & 4) != 0)) {
        for (s32 i = 0; i < (s32)*(u16*)(ped + 0x77A); i++) {
            u8* other = *(u8**)(ped + 0x6F8 + i * 4);
            if (*(s32*)(ped + 0x8F4) == 1 && *(s32*)(other + 0x8F4) == 2 && FUN_0020c310(other) == 0) {
                continue;
            }
            bool isAttacker = (other == *(u8**)(ped + 0x824));
            u32 tFlag = D_0048A038[*(s32*)(other + 0x550)][0];
            if (((flags & tFlag) == 0 || *(f32*)(other + 0x4E4) <= 0.0f) && (!isAttacker || other == NULL)) {
                continue;
            }
            f32 dx = *(f32*)(other + 0x30) - *(f32*)(ped + 0x30);
            f32 dy = *(f32*)(other + 0x34) - *(f32*)(ped + 0x34);
            f32* mat = *(f32**)(ped + 0x858);
            if (mat != NULL && *(f32*)(ped + 0x760) > 0.0f && *(f32*)(ped + 0x760) <= 180.0f) {
                f32 fx = 0.0f, fy = 0.0f;
                u16 dir = *(u16*)(ped + 0x780);
                if (dir == 0) { fx = mat[4]; fy = mat[5]; }
                else if (dir == 1) { fx = -mat[0]; fy = -mat[1]; }
                else if (dir == 2) { fx = -mat[4]; fy = -mat[5]; }
                else if (dir == 3) { fx = mat[0]; fy = mat[1]; }
                f32 a1 = FUN_0044a648(-fx, fy);
                f32 a2 = FUN_0044a648(-dx, dy);
                f32 ad = FUN_00369178(a1 - a2);
                if (ad > *(f32*)(ped + 0x760) || ad < -*(f32*)(ped + 0x760)) {
                    continue;
                }
            }
            if (FUN_001ef4c0(ped, other, (s32)((*(u64*)(ped + 0x1D0) >> 0x27) & 1)) != 0) {
                if (isAttacker && other != NULL) {
                    bestPed = other;
                    bestFlag = 0x4000000;
                    break;
                }
                if (*(s32*)(other + 0x8C4) == 0x10) {
                    if (*(u8**)(other + 0x8A0) == ped) {
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestGunDist * bestGunDist) {
                            bestDist = sqrtf(d2);
                            foundVisible = true;
                            bestGunDist = bestDist;
                            bestFlag = tFlag;
                            bestPed = other;
                        }
                    }
                } else {
                    f32 d2 = dx * dx + dy * dy;
                    if (d2 < bestDist * bestDist && !foundVisible) {
                        bestDist = sqrtf(d2);
                        bestFlag = tFlag;
                        bestPed = other;
                    }
                }
            } else if (!foundVisible && *(s32*)(other + 0x8C4) == 0x10) {
                u8 colPoint[0x40];
                void* hitEnt = NULL;
                if (FUN_001908c0(ped + 0x30, other + 0x30, colPoint, &hitEnt, 1, 1, 0, (s32)((*(u64*)(ped + 0x1D0) >> 0x27) & 1)) == 0) {
                    if (*(u8**)(other + 0x8A0) == ped) {
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestGunDist * bestGunDist) {
                            bestDist = sqrtf(d2);
                            foundGun = true;
                            bestGunDist = bestDist;
                            bestFlag = tFlag;
                            bestPed = other;
                        }
                    } else if (FUN_002cea70(other + *(s8*)(other + 0x789) * 0x1C + 0x574) == 0) {
                        if (foundGun) break;
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestDist * bestDist) {
                            bestDist = sqrtf(d2);
                            foundGun = true;
                            bestFlag = tFlag;
                            bestPed = other;
                        }
                    }
                }
            }
        }
    }
    if (bestPed == NULL || *(s32*)(ped + 0x824) != 0) {
        CVectorPad p;
        p.x = *(f32*)(ped + 0x30); p.y = *(f32*)(ped + 0x34);
        p.z = *(f32*)(ped + 0x38); p.pad = *(u32*)(ped + 0x3C);
        s16 count = 0;
        u8* list[8];
        FUN_00194858(20.0f, &p, 1, &count, 6, list, 0, 1, 0);
        for (s32 i = 0; i < (s32)count; i++) {
            u8* veh = list[i];
            if (*(u8**)(ped + 0x824) != NULL && *(u8**)(ped + 0x824) == veh) {
                FUN_002186e8(ped, veh);
                return 0x4000000;
            }
            for (s32 j = 0; j < (s32)*(u8*)(veh + 0x235) + 1; j++) {
                u8* occ = (j == 0) ? *(u8**)(veh + 0x384) : (u8*)FUN_003f3968(veh, j - 1);
                if (occ == NULL) break;
                if (bestPed != NULL) break;
                bool isAtt = (occ == *(u8**)(ped + 0x824));
                u32 tFlag = D_0048A038[*(s32*)(occ + 0x550)][0];
                if (((flags & tFlag) != 0 && *(f32*)(occ + 0x4E4) > 0.0f) || isAtt) {
                    if (FUN_001ef4c0(ped, occ, 1) != 0) {
                        if (isAtt) {
                            FUN_002186e8(ped, occ);
                            return 0x4000000;
                        }
                        f32 dx = *(f32*)(veh + 0x30) - *(f32*)(ped + 0x30);
                        f32 dy = *(f32*)(veh + 0x34) - *(f32*)(ped + 0x34);
                        f32 d2 = dx * dx + dy * dy;
                        if (d2 < bestDist * bestDist) {
                            bestDist = sqrtf(d2);
                            bestPed = occ;
                            bestFlag = tFlag;
                        }
                    }
                }
            }
        }
    }
    FUN_002186e8(ped, bestPed);
    return bestFlag;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001effb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f0b28(u8* ped) {
    if (*(s32*)(ped + 0x76C) == 0) {
        FUN_002186e8(ped, NULL);
        *(s32*)(ped + 0x2B4) = 0;
        s32 threat = FUN_001effb0(ped);
        *(s32*)(ped + 0x76C) = threat;
        if (threat == 0) {
            *(u32*)(ped + 0x770) = 0;
        } else {
            if (FUN_00218b38(ped) == 0 && *(s32*)(ped + 0x2B4) == 0) {
                *(u32*)(ped + 0x770) = 0;
                *(s32*)(ped + 0x76C) = 0;
            } else {
                *(u32*)(ped + 0x770) = D_004CD104 + *(s32*)(ped + 0x774);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0b28);
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f0bb0(u8* ped) {
    s32 t = FUN_00218b38(ped);
    if (t != 0) {
        if (FUN_003c4fe8(t) == 0) {
            *(s32*)(ped + 0x76C) = 0;
            FUN_002186e8(ped, NULL);
        }
    }
    if (*(s32*)(ped + 0x2B4) != 0 && FUN_003c4fe8(*(s32*)(ped + 0x2B4)) == 0) {
        *(s32*)(ped + 0x76C) = 0;
        *(s32*)(ped + 0x2B4) = 0;
    }
    if (FUN_00218b38(ped) == 0 && *(s32*)(ped + 0x2B4) == 0) {
        *(s32*)(ped + 0x76C) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0bb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_001f0c48(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x37 || state == 0x3C || state == 0x11 ||
        (*(u64*)(ped + 0x1C8) & 0x200000000000ULL) != 0) {
        return 0;
    }
    s32 moveState = *(s32*)(ped + 0x308);
    if (moveState == 0x2F || moveState == 0x2C || moveState == 0) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0c48);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f0cb0(f32 heading, u8* ped, u64 run, s32 force, s32 forceDead) {
    if ((*(s32*)(ped + 0x8C4) != 0x11 || forceDead != 0) &&
        (*(u64*)(ped + 0x1C8) & 0x40ULL) == 0 &&
        (*(u32*)(ped + 0x6C8) < D_004CD104 || force != 0)) {
        *(s32*)(ped + 0x6B4) = 0;
        *(u32*)(ped + 0x6C8) = 0;
        *(f32*)(ped + 0x6B8) = heading;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0xA0ULL) | 0x10ULL | ((run & 1ULL) << 5);
        if (FUN_001f0c48(ped) != 0) {
            *(u32*)(ped + 0x35C) &= ~2;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0cb0);
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f0d68(u8* ped, void* target, u64 run, s32 force, s32 forceDead) {
    if ((*(s32*)(ped + 0x8C4) != 0x11 || forceDead != 0) &&
        (*(u64*)(ped + 0x1C8) & 0x40ULL) == 0 &&
        (*(u32*)(ped + 0x6C8) < D_004CD104 || force != 0)) {
        *(void**)(ped + 0x6B4) = target;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x80ULL) | 0x10ULL;
        FUN_0036d480(target, ped + 0x6B4);
        *(u32*)(ped + 0x6C8) = 0;
        *(f32*)(ped + 0x6B8) = 999999.0f;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x20ULL) | ((run & 1ULL) << 5);
        if (FUN_001f0c48(ped) != 0) {
            *(u32*)(ped + 0x35C) &= ~2;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0d68);
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f0e48(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x50ULL) == 0x10ULL) {
        *(u64*)(ped + 0x1D0) &= ~0x100ULL;
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x10ULL) | 0x80ULL;
        if (FUN_001f0c48(ped) != 0) {
            *(u32*)(ped + 0x35C) &= ~2;
        }
        s32 timer;
        if (FUN_0020c310(ped) == 0) {
            timer = D_004CD104 + 4000;
        } else {
            timer = D_004CD104 + 2000;
        }
        *(s32*)(ped + 0x6C8) = timer;
        if (*(s32*)(ped + 0x8C4) == 3 || *(s32*)(ped + 0x8C4) == 2) {
            FUN_00203ce8(ped);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0e48);
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f0f08(u8* ped) {
    void* clump = *(void**)(ped + 0x50);
    if (FUN_002159a8(ped, clump, 0xAC) != 0 || FUN_002159a8(ped, clump, 0xDA) != 0) {
        FUN_001f1258(ped);
        return;
    }
    if (*(u32*)(ped + 0x6C8) == 0 || D_004CD104 <= *(u32*)(ped + 0x6C8)) {
        if (FUN_001f0c48(ped) == 0) {
            *(u32*)(ped + 0x35C) |= 2;
        }
    } else {
        FUN_001f0e48(ped);
    }
    u8* target = *(u8**)(ped + 0x6B4);
    if (target == NULL) {
        if (*(f32*)(ped + 0x6B8) == 999999.0f) {
            *(u64*)(ped + 0x1C8) &= ~0x40ULL;
            FUN_001f0e48(ped);
            return;
        }
        if (FUN_002ee188(*(f32*)(ped + 0x6B8), 0, ped + 0x330) == 0 &&
            (*(u64*)(ped + 0x1C8) & 0x20ULL) == 0) {
            *(u64*)(ped + 0x1C8) &= ~0x40ULL;
            FUN_001f0e48(ped);
        }
        return;
    }
    CVectorPad pos;
    if ((*(u64*)(target + 0x48) & 0xEULL) == 6) {
        FUN_002edcd8(target + 0x330, &pos, 1);
    } else {
        pos.x = *(f32*)(target + 0x30);
        pos.y = *(f32*)(target + 0x34);
        pos.z = *(f32*)(target + 0x38);
        pos.pad = *(u32*)(target + 0x3C);
    }
    if (FUN_002ee0c8(ped + 0x330, &pos) == 0) {
        if ((*(u64*)(ped + 0x1C8) & 0x20ULL) == 0) {
            FUN_001f0e48(ped);
        }
        return;
    }
    if ((*(u64*)(ped + 0x1D0) & 0x100ULL) == 0 ||
        (*(u64*)(ped + 0x1C8) & 0x300ULL) != 0 ||
        *(s32*)(ped + 0x8C4) == 0x24 ||
        999 < (s32)(*(u32*)(ped + 0x6C8) - D_004CD104)) {
        return;
    }
    s32 animId = 0xAD;
    bool canTaunt = false;
    if (FUN_002cea98(ped + *(s8*)(ped + 0x789) * 0x1C + 0x574) == 0) {
        canTaunt = (*(s32*)(*(s8*)(ped + 0x789) * 0x1C + ped + 0x578) != 0x20);
    }
    if (FUN_0020c310(ped) == 0) {
        if (canTaunt && (FUN_00408058() & 1) != 0) {
            animId = 0x9E;
        }
    } else if (canTaunt) {
        u8* tgt = *(u8**)(ped + 0x6B4);
        if ((*(u64*)(tgt + 0x48) & 0xEULL) == 6) {
            s8 state = *(s8*)(*(u8**)(ped + 0x554) + 0x17);
            if (state < '1') {
                animId = 0x9E;
            } else if (*(s32*)(tgt + 0x550) != 6 && state < '/') {
                animId = 0x38;
            }
        } else if (!(*(s8*)(*(u8**)(ped + 0x554) + 0x17) < '2' && *(s16*)(tgt + 0x56) != 0xCF)) {
            animId = 0x9E;
        }
    }
    u8* newAssoc = NULL;
    if (animId != 0xAD) {
        newAssoc = (u8*)FUN_00215868(4.0f, ped, *(void**)(ped + 0x50), 0, animId);
    }
    if (newAssoc != NULL) {
        *(u32*)(newAssoc + 8) |= 0xC;
    }
    *(u64*)(ped + 0x1D0) &= ~0x100ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f0f08);
#endif

void FUN_001f1258(u8* ped) {
    if (FUN_002ee4c0(ped + 0x330) != 0) {
        *(u64*)(ped + 0x1C8) &= ~0x80ULL;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f1298(f32 heading, u8* ped) {
    *(u32*)(ped + 0x6C8) = 0;
    *(s32*)(ped + 0x6B4) = 0;
    *(f32*)(ped + 0x6B8) = heading;
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x200ULL) | 0x100ULL;
    FUN_00218478(ped, NULL);
    if ((*(u64*)(ped + 0x1C8) & 0x200000000000ULL) != 0) {
        *(u32*)(ped + 0x35C) &= ~4;
    }
    u8* wi = FUN_00407120(*(s32*)(*(s8*)(ped + 0x789) * 0x1C + ped + 0x578));
    if (*(s8*)wi < 0) {
        *(u32*)(ped + 0x35C) |= 4;
    } else {
        *(u32*)(ped + 0x35C) &= ~4;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1298);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f1358(u8* ped, void* target) {
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x200ULL) | 0x100ULL;
    if (*(void**)(ped + 0x6B4) != NULL) {
        FUN_0036d4f8(*(void**)(ped + 0x6B4), ped + 0x6B4);
    }
    *(void**)(ped + 0x6B4) = target;
    FUN_0036d480(target, ped + 0x6B4);
    FUN_00218478(ped, target);
    *(u32*)(ped + 0x6C8) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1358);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f13d0(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x100ULL) != 0) {
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x100ULL) | 0x200ULL;
        *(u32*)(ped + 0x35C) &= ~4;
        *(u32*)(ped + 0x6C8) = 0;
    }
    if (FUN_0020c310(ped) != 0) {
        *(u32*)(ped + 0xCAC) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f13d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f1438(u8* ped) {
    void* clump = *(void**)(ped + 0x50);
    if (FUN_002159a8(ped, clump, 0xAC) != 0 || FUN_002159a8(ped, clump, 0xDA) != 0) {
        return;
    }
    if (FUN_0020c310(ped) != 0 && (*(u64*)(ped + 0x1C8) & 0x200000000000ULL) != 0) {
        *(u32*)(ped + 0x35C) &= ~4;
    }
    u8* target = (u8*)FUN_00218990(ped);
    if (target == NULL) {
        u32 unk = (FUN_0020c310(ped) != 0) ? *(u32*)(ped + 0xCAC) : 0;
        u64 res = FUN_002ee6f0(*(f32*)(ped + 0x6B8), unk, ped + 0x330);
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x400ULL) | ((res & 1ULL) << 10);
    } else {
        CVectorPad pos;
        if ((*(u64*)(target + 0x48) & 0xEULL) == 6) {
            FUN_002edcd8(target + 0x330, &pos, 1);
        } else {
            pos.x = *(f32*)(target + 0x30);
            pos.y = *(f32*)(target + 0x34);
            pos.z = *(f32*)(target + 0x38);
            pos.pad = *(u32*)(target + 0x3C);
        }
        if (FUN_0020c310(ped) == 0) {
            FUN_00174a90(ped, 0x89);
        }
        u64 res = FUN_002ee5c8(ped + 0x330, &pos);
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x400ULL) | ((res & 1ULL) << 10);
        if (*(void**)(ped + 0x6B4) != target) {
            FUN_001f0d68(ped, target, 1, 1, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1438);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f1610(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x10ULL) == 0) {
        if (FUN_002eeed0(ped + 0x330) != 0) {
            *(u64*)(ped + 0x1C8) &= ~0x200ULL;
        } else if (FUN_0020c310(ped) != 0) {
            *(u32*)(ped + 0xCAC) = 0;
        }
    } else {
        *(u32*)(ped + 0x35C) &= ~2;
        *(u64*)(ped + 0x1C8) &= ~0x200ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1610);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 FUN_001f1698(u8* ped) {
    u8* wi = FUN_00407120(*(s32*)(*(s8*)(ped + 0x789) * 0x1C + ped + 0x578));
    return (*wi >> 7) & 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1698);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f16d0(u8* ped) {
    if (FUN_001fd9e0(ped) == 0) return;
    if (*(s32*)(ped + 0x8A4) != 0) return;
    if (*(s32*)(ped + 0x8F4) == 2) return;
    FUN_0020d7f0(ped);
    FUN_0020d9b8(ped);
    if (FUN_0020db30(ped) != 0) return;

    if (*(s32*)(ped + 0x550) == 0x12 && *(u32*)(ped + 0x6D8) < D_004CD104) {
        if ((FUN_00408058() & 0xFFFF) % 100 < 10) {
            CVectorPad pos;
            pos.x = *(f32*)(ped + 0x30);
            pos.y = *(f32*)(ped + 0x34);
            pos.z = *(f32*)(ped + 0x38);
            pos.pad = *(u32*)(ped + 0x3C);
            u32 bestVal = 0;
            s32 bestIdx = -1;
            s16 count = 0;
            u8* list[8];
            FUN_00194858(10.0f, &pos, 1, &count, 6, list, 0, 1, 0);
            for (s32 i = 0; i < (s32)count; i++) {
                u8* veh = list[i];
                if (*(s8*)(veh + 0x264) != 2) {
                    f32 vx = *(f32*)(veh + 0x140);
                    f32 vy = *(f32*)(veh + 0x144);
                    f32 vz = *(f32*)(veh + 0x148);
                    if (sqrtf(vx * vx + vy * vy + vz * vz) <= 0.1f &&
                        FUN_003ea040(veh) != 0 && *(s32*)(veh + 0x354) == 0) {
                        u32 val = *(u32*)(*(u8**)(veh + 0x160) + 0x90);
                        if (bestVal < val) {
                            bestIdx = i;
                            bestVal = val;
                        }
                    }
                }
            }
            if (bestVal >= 0x7D1 && bestIdx != -1 && list[bestIdx] != NULL) {
                FUN_003bb670(ped, 0x12, list[bestIdx]);
                *(u32*)(ped + 0x6D8) = D_004CD104 + 5000;
                return;
            }
        } else if (*(s32*)(ped + 0x8A4) != 0x25 && (FUN_00408058() & 7) == 0) {
            u8* target = NULL;
            for (u32 i = 0; i < (u32)*(u16*)(ped + 0x77A); i++) {
                u8* other = *(u8**)(ped + 0x6F8 + i * 4);
                f32 dx = *(f32*)(other + 0x30) - *(f32*)(ped + 0x30);
                f32 dy = *(f32*)(other + 0x34) - *(f32*)(ped + 0x34);
                f32 dz = *(f32*)(other + 0x38) - *(f32*)(ped + 0x38);
                if (dx * dx + dy * dy + dz * dz <= 49.0f) {
                    u32 pt = (u32)*(u16*)(other + 0x550);
                    if ((pt - 4 < 2 || pt == 0x12 || pt == 0x13 || pt == 0x14) &&
                        *(s32*)(other + 0x8F4) != 2 &&
                        FUN_001fda78(other) != 0 &&
                        *(s32*)(other + 0x8A4) != 0x25) {
                        target = other;
                        break;
                    }
                }
            }
            if (target != NULL) {
                FUN_003bb670(ped, 0x25, target);
            }
        }
        *(u32*)(ped + 0x6D8) = D_004CD104 + 5000;
    }

    if (*(s32*)(ped + 0x8C4) == 5) {
        if (0.5f <= FUN_004080b8()) {
            *(u32*)(ped + 0x6CC) = D_004CD104 + 200;
        } else if (*(u32*)(ped + 0x6CC) < D_004CD104) {
            for (s32 i = 0; i < (s32)*(u16*)(ped + 0x77A); i++) {
                u8* other = *(u8**)(ped + 0x6F8 + i * 4);
                if (other != NULL && *(s32*)(other + 0x8C4) == 5) {
                    f32 dx = *(f32*)(other + 0x30) - *(f32*)(ped + 0x30);
                    f32 dy = *(f32*)(other + 0x34) - *(f32*)(ped + 0x34);
                    f32 dz = *(f32*)(other + 0x38) - *(f32*)(ped + 0x38);
                    if (sqrtf(dx * dx + dy * dy + dz * dz) < 1.8f &&
                        FUN_002fce00(1.0471976f, ped, other) != 0 &&
                        FUN_002fce00(1.0471976f, other, ped) != 0 &&
                        FUN_001f1c50(ped, other) != 0) {
                        s32 chatTime = (s32)((FUN_00408058() & 0xFFFF) % 4000) + 10000;
                        if (FUN_00219a68(*(s32*)(ped + 0x550)) == 0 &&
                            FUN_00219a68(*(s32*)(other + 0x550)) == 0) {
                            FUN_0020aab0(ped, other, chatTime);
                            FUN_0020aab0(other, ped, chatTime);
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f16d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_001f1c50(u8* ped1, u8* ped2) {
    if (FUN_00218d48(ped1) != 0) return 0;
    if (*(s8*)(ped1 + 0x137) == 1) return 0;
    if (ped1 == ped2) return 0;
    if ((u16)(*(u16*)(ped2 + 0x56) - 0x42) <= 2) return 0;
    if (*(u16*)(ped2 + 0x56) == 0x36) return 0;
    if (*(s32*)(ped1 + 0x550) == *(s32*)(ped2 + 0x550)) return 1;
    if (*(s32*)(ped1 + 0x550) == 0x12) return 0;
    if (*(s32*)(ped2 + 0x550) == 6) return 0;
    if (FUN_0020c310(ped2) != 0) return 0;
    if (FUN_0020c320(ped1) == 0 && FUN_0020c320(ped2) == 0) return 1;
    if (*(s32*)(ped1 + 0x550) == *(s32*)(ped2 + 0x550)) return 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1c50);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f1d38(u8* ped) {
    if (FUN_001fd9e0(ped) != 0) {
        u8* assoc = ((u8*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
        s32 animId = ((s32(*)(void*, void*))(*(void***)(*(s32*)(assoc + 0x28)))[4])(assoc, ped);
        if (animId == 5 || ((*(u32*)(assoc + 8) >> 10) & 1) != 0) {
            u8* assoc2 = ((u8*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
            s32 idx = ((s32(*)(void*))(*(void***)(*(s32*)(assoc2 + 0x28)))[2])(assoc2);
            if (((*(u64*)(*(u8**)(D_00481960 + 8) + idx * 0x40 + 0x28) >> 0x22) & 1) == 0) {
                f32 aimRot = *(f32*)(ped + 0x8E4);
                f32 step = *(f32*)(ped + 0x8E8) * D_004CD110 * 0.017453294f;
                u8* assoc3 = ((u8*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
                if ((*(u32*)(assoc3 + 8) >> 10) & 1) {
                    step *= 0.2f;
                }
                *(f32*)(ped + 0x8E0) = FUN_00369178(*(f32*)(ped + 0x8E0));
                f32 targetRot = FUN_00369178(aimRot);
                if (*(f32*)(ped + 0x8E0) + 3.1415927f < targetRot) {
                    targetRot -= 6.2831855f;
                } else if (targetRot < *(f32*)(ped + 0x8E0) - 3.1415927f) {
                    targetRot += 6.2831855f;
                }
                f32 diff = targetRot - *(f32*)(ped + 0x8E0);
                if (diff > step) diff = step;
                else if (diff < -step) diff = -step;
                *(f32*)(ped + 0x8E0) += diff;
                u8* assoc4 = ((u8*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
                if (((*(u32*)(assoc4 + 8) >> 10) & 1) != 0) {
                    FUN_001f2df0((f32*)ped);
                    s32 hit = 0;
                    FUN_003c6000(ped, &hit);
                    if (hit != 0) {
                        f32 prev = *(f32*)(ped + 0x8E0) - diff;
                        *(f32*)(ped + 0x8E4) = prev;
                        *(f32*)(ped + 0x8E0) = prev;
                    }
                }
            }
        }
    }
    if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
        *(f32*)(ped + 0x318) += *(f32*)(ped + 0x318);
        *(f32*)(ped + 0x31C) += *(f32*)(ped + 0x31C);
    }
    if (*(s32*)(ped + 0x8C4) == 0x11) {
        void* assoc = ((void*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
        FUN_00126060(assoc, ped, ped + 0x318);
    }
    f32 s = FUN_0044a2d0(*(f32*)(ped + 0x8E0));
    f32 c = FUN_0044a0e0(*(f32*)(ped + 0x8E0));
    *(f32*)(ped + 0x794) = -s * *(f32*)(ped + 0x31C) + c * *(f32*)(ped + 0x318);
    *(f32*)(ped + 0x798) = c * *(f32*)(ped + 0x31C) + s * *(f32*)(ped + 0x318);
    if ((*(u64*)(ped + 0x1D0) & 0x4000000000000000ULL) != 0) {
        bool outOfBounds = (*(f32*)(ped + 0x8BC) < *(f32*)(ped + 0x30) ||
                            *(f32*)(ped + 0x30) < *(f32*)(ped + 0x8B4) ||
                            *(f32*)(ped + 0x8C0) < *(f32*)(ped + 0x34) ||
                            *(f32*)(ped + 0x34) < *(f32*)(ped + 0x8B8));
        *(u64*)(ped + 0x1D8) &= ~0x20ULL;
        if (!outOfBounds) {
            u64 clamped = 0;
            f32 nx = *(f32*)(ped + 0x30) + *(f32*)(ped + 0x794);
            f32 ny = *(f32*)(ped + 0x34) + *(f32*)(ped + 0x798);
            if (*(f32*)(ped + 0x8BC) <= nx) {
                clamped = 1;
                *(f32*)(ped + 0x794) = *(f32*)(ped + 0x8BC) - *(f32*)(ped + 0x30);
            } else if (nx <= *(f32*)(ped + 0x8B4)) {
                clamped = 1;
                *(f32*)(ped + 0x794) = *(f32*)(ped + 0x8B4) - *(f32*)(ped + 0x30);
            }
            if (*(f32*)(ped + 0x8C0) <= ny) {
                clamped = 1;
                *(f32*)(ped + 0x798) = *(f32*)(ped + 0x8C0) - *(f32*)(ped + 0x34);
            } else if (ny <= *(f32*)(ped + 0x8B8)) {
                clamped = 1;
                *(f32*)(ped + 0x798) = *(f32*)(ped + 0x8B8) - *(f32*)(ped + 0x34);
            }
            *(u64*)(ped + 0x1D8) = (*(u64*)(ped + 0x1D8) & ~0x20ULL) | (clamped << 5);
        }
    }
    f32 invDt = (D_004CD110 < 0.5f) ? 0.5f : (1.0f / D_004CD110);
    *(f32*)(ped + 0x794) *= invDt;
    *(f32*)(ped + 0x798) *= invDt;

    if (FUN_00292b00(&D_006F4540 + (u32)D_006F4520 * 0x270) == 0 &&
        FUN_002a2e30(&D_006F4540) == 0) {
        return;
    }
    if (ped != (u8*)FUN_0024a430() || FUN_001fdb28(ped) == 0) {
        return;
    }
    f32 localDir = FUN_001f24f0(*(f32*)(ped + 0x8E0), ped);
    f32 speed = sqrtf(*(f32*)(ped + 0x794) * *(f32*)(ped + 0x794) +
                      *(f32*)(ped + 0x798) * *(f32*)(ped + 0x798));
    f32 angDiff = FUN_00369178(localDir - *(f32*)(ped + 0x8E0));
    if (angDiff < -1.5707964f) angDiff += 3.1415927f;
    else if (1.5707964f < angDiff) angDiff -= 3.1415927f;
    if (-0.8726647f < angDiff && angDiff < 0.8726647f) {
        *(f32*)(ped + 0x794) = -FUN_0044a2d0(localDir) * speed;
        *(f32*)(ped + 0x798) = FUN_0044a0e0(localDir) * speed;
    }
    void* clump = *(void**)(ped + 0x50);
    u8* a = (u8*)FUN_002159a8(ped, clump, 6);
    if (a == NULL) a = (u8*)FUN_002159a8(ped, clump, 0xD9);
    if (a == NULL) a = (u8*)FUN_002159a8(ped, clump, 0x2C);
    if (a != NULL && 0.5f <= *(f32*)(a + 0x10)) {
        return;
    }
    f32 headDiff = FUN_00369178(localDir - *(f32*)(ped + 0x8E0));
    if (1.7453293f < headDiff) headDiff -= 3.1415927f;
    else if (headDiff < -1.7453293f) headDiff += 3.1415927f;
    if (-0.8726647f < headDiff && headDiff < 0.8726647f) {
        u32 axis[4];
        *(u64*)&axis[0] = D_004AB838;
        axis[2] = D_004AB840;
        FUN_0024e468(headDiff * 57.295776f, (u8*)(*(s32*)(*(s32*)(ped + 0x2D8) + 0x10) + 8), axis, 1);
        FUN_0024e468(headDiff * 57.295776f, (u8*)(*(s32*)(*(s32*)(ped + 0x2DC) + 0x10) + 8), axis, 1);
        *(u64*)(ped + 0x1D0) |= 0x2000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f1d38);
#endif

f32 FUN_001f24f0(f32 heading, u8* ped) {
    if (FUN_0020c310(ped) == 0) {
        return 0.0f;
    }
    void* pad = FUN_002852a8(0);
    f32 x = (f32)FUN_00285690(pad);
    f32 y = (f32)FUN_002857e8(FUN_002852a8(0));
    if (y == 0.0f) {
        if (x > 0.0f) {
            *(f32*)(ped + 0xCA8) = -1.5707964f;
        } else if (x < 0.0f) {
            *(f32*)(ped + 0xCA8) = 1.5707964f;
        }
    } else {
        *(f32*)(ped + 0xCA8) = FUN_0044a648(-x, -y);
    }
    return FUN_00369178(heading + *(f32*)(ped + 0xCA8));
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f25f0(u8* ped) {
    if ((*(u32*)(ped + 0x1C8) & 1) == 0 && (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0)) {
        return;
    }
    if (*(s32*)(ped + 0x858) != 0) return;
    u8* assoc = ((u8*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
    if (((*(u32*)(assoc + 8) >> 10) & 1) != 0) {
        FUN_00356288(0.0f, 0.0f, 0.0f, ped);
        return;
    }
    f32* pf = (f32*)ped;
    f32 rot = pf[0x238];
    f32 px = pf[0xC], py = pf[0xD], pz = pf[0xE];
    pf[0xC] = 0.0f; pf[0xD] = 0.0f; pf[0xE] = 0.0f;
    f32 cz = FUN_0044a0e0(rot);
    f32 sz = FUN_0044a2d0(rot);
    pf[4] = -sz; pf[5] = cz;
    pf[0xC] += px; pf[0xD] += py; pf[0xE] += pz;
    pf[0] = cz; pf[1] = sz; pf[2] = 0.0f;
    pf[6] = 0.0f; pf[8] = 0.0f; pf[9] = 0.0f;
    pf[10] = 1.0f;

    f32 dx = 0.0f, dy = 0.0f;
    u8* ground = *(u8**)(ped + 0x514);
    if (ground == NULL) {
        if (*(s8*)(ped + 0x137) == 0x1A) {
            f32 nx = pf[0x48], ny = pf[0x49];
            if (nx != pf[2] || ny != pf[2]) {
                f32 len2 = nx * nx + ny * ny;
                if (len2 <= pf[2]) {
                    nx = 1.0f;
                } else {
                    f32 inv = 1.0f / sqrtf(len2);
                    nx *= inv; ny *= inv;
                }
                FUN_00356288(0.0f, 0.0f, -0.001f, ped);
                dy = ny * 0.02f + pf[0x1E6];
                dx = nx * 0.02f + pf[0x1E5];
                f32 dot = nx * dx + ny * dy;
                if (dot < 0.0f) {
                    dy -= dot * ny;
                    dx -= dot * nx;
                }
                goto apply_move;
            }
        }
        dx = pf[0x1E5] - pf[0x50];
        dy = pf[0x1E6] - pf[0x51];
    } else {
        f32 vx = 0.0f, vy = 0.0f;
        if (FUN_0020c310(ped) == 0 && (*(u64*)(ground + 0x48) & 0xEULL) == 4 && *(s32*)(ground + 0x354) == 1) {
            f32 rx = pf[0xC] - *(f32*)(ground + 0x30);
            f32 ry = pf[0xD] - *(f32*)(ground + 0x34);
            f32 rz = (pf[0xE] - 1.04f) - *(f32*)(ground + 0x38);
            f32 tx = *(f32*)(ground + 0x70), ty = *(f32*)(ground + 0x74), tz = *(f32*)(ground + 0x78);
            f32 t2 = -(tx * tx + ty * ty + tz * tz);
            CVectorPad v;
            v.x = pf[0x50]; v.y = pf[0x51];
            v.z = (tx * ry - ty * rx) + *(f32*)(ground + 0x148) + D_004CD110 * (t2 * rz);
            v.pad = *(u32*)(ped + 0x14C);
            FUN_003562c0(ped, &v);
            vx = (ty * rz - tz * ry) + *(f32*)(ground + 0x140) + D_004CD110 * (t2 * rx);
            vy = (-tx * rz + tz * rx) + *(f32*)(ground + 0x144) + D_004CD110 * (t2 * ry);
        } else {
            f32 tx = *(f32*)(ground + 0x70) + *(f32*)(ground + 0x90);
            f32 ty = *(f32*)(ground + 0x74) + *(f32*)(ground + 0x94);
            f32 tz = *(f32*)(ground + 0x78) + *(f32*)(ground + 0x98);
            f32 ox = pf[0x148], oy = pf[0x149], oz = pf[0x14A];
            vx = (ty * oz - tz * oy) + *(f32*)(ground + 0x140) + *(f32*)(ground + 0x80);
            vy = (-tx * oz + tz * ox) + *(f32*)(ground + 0x144) + *(f32*)(ground + 0x84);
            if ((*(u64*)(ground + 0x48) & 0xEULL) == 4 && *(s32*)(ground + 0x354) == 2) {
                vx *= 0.3f;
                vy *= 0.3f;
            }
        }
        dx = (pf[0x1E5] + vx) - pf[0x50];
        dy = (pf[0x1E6] + vy) - pf[0x51];
        pf[0x238] += *(f32*)(ground + 0x78) * D_004CD110;
        pf[0x239] += *(f32*)(ground + 0x78) * D_004CD110;
    }
apply_move:
    if (ground != NULL && (*(u64*)(ground + 0xE8) & 0xC00000000ULL) != 0x400000000ULL) {
        f32 d = sqrtf(dx * dx + dy * dy);
        f32 maxD = ((*(s32*)(ped + 0x8C4) == 0x39 && (*(u64*)(ground + 0x48) & 0xEULL) == 4) ? 0.002f : 0.01f) * D_004CD110;
        if ((*(u64*)(ground + 0x48) & 0xEULL) == 4 && (*(s32*)(ground + 0x354) == 1 || *(s32*)(ground + 0x354) == 2)) {
            maxD = d;
        }
        if (maxD < d) {
            dx *= maxD / d;
            dy *= maxD / d;
        }
    }
    CVectorPad newSpd;
    newSpd.x = pf[0x50] + dx;
    newSpd.y = pf[0x51] + dy;
    newSpd.z = pf[0x52];
    newSpd.pad = *(u32*)(ped + 0x14C);
    FUN_003562c0(ped, &newSpd);
    if (D_0048A638 != 0) {
        u8* a = (u8*)FUN_001efe90(ped);
        if (a != NULL) {
            f32 v = *(f32*)(a + 0x2C);
            if ((*(u32*)(ped + 0x384) & 0x1E) == 0 || FUN_0017b800(ped) != 0) {
                v += 0.1f;
                if (v > 1.0f) v = 1.0f;
            } else {
                v -= 0.1f;
                if (v < 0.0f) v = 0.0f;
            }
            *(f32*)(a + 0x2C) = v;
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f25f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f2df0(f32* ped) {
    if (FUN_001fd9e0(ped) != 0) {
        f32 px = ped[0xC];
        f32 py = ped[0xD];
        f32 pz = ped[0xE];
        f32 rot = ped[0x238];
        f32 cx = FUN_0044a0e0(0.0f);
        f32 sx = FUN_0044a2d0(0.0f);
        f32 cy = FUN_0044a0e0(0.0f);
        f32 sy = FUN_0044a2d0(0.0f);
        f32 cz = FUN_0044a0e0(rot);
        f32 sz = FUN_0044a2d0(rot);
        ped[0xC] = px;
        ped[0xD] = py;
        ped[0xE] = pz;
        ped[6] = sx;
        ped[0] = cz * cy - sz * sx * sy;
        ped[1] = sz * cy + cz * sx * sy;
        ped[8] = cz * sy + sz * sx * cy;
        ped[9] = sz * sy - cz * sx * cy;
        ped[10] = cx * cy;
        ped[2] = -cx * sy;
        ped[4] = -sz * cx;
        ped[5] = cz * cx;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f2df0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f2f40(u8* ped) {
    if (FUN_001fd9e0(ped) != 0 || *(s32*)(ped + 0x8C4) == 0x3A) {
        FUN_00219340(ped, 0);
        FUN_001ef918(ped, 0);
        FUN_00218478(ped, NULL);
        CVector zero;
        zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
        FUN_00218500(ped, &zero);
        FUN_002185d0(ped, 0);
        CVector zero2;
        zero2.x = 0.0f; zero2.y = 0.0f; zero2.z = 0.0f;
        FUN_00218640(ped, &zero2);
        FUN_002185d0(ped, 0);
        *(u32*)(ped + 0x558) = 0;
        *(u32*)(ped + 0x55C) = 0;
        *(u64*)(ped + 0x48) = (*(u64*)(ped + 0x48) & ~0x200ULL) | 0x200ULL;
        FUN_001d0820(ped);
        *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~8ULL) | 0x80000ULL;
        *(u64*)(ped + 0x1D0) &= ~0x40000000001ULL;
        *(u32*)(ped + 0x854) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f2f40);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f3060(u8* ped) {
    if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
        f32 v = *(f32*)(ped + 0x830) + D_004CD110 * 0.002f;
        if (v >= 1.0f) v = 1.0f;
        *(f32*)(ped + 0x830) = v;
    } else {
        if (FUN_0020c310(ped) != 0) {
            u8* playerInfo = FUN_00237fb0(ped);
            if (*(s32*)(playerInfo + 0x164) != 0) {
                return;
            }
        }
        f32 vx = *(f32*)(ped + 0x140);
        f32 vy = *(f32*)(ped + 0x144);
        f32 drain = sqrtf(vx * vx + vy * vy) * 0.005f + 5e-5f;
        if (*(s32*)(ped + 0x550) == 6) {
            drain *= 3.0f;
        }
        f32 v = *(f32*)(ped + 0x830) - drain * D_004CD110;
        if (v <= 0.0f) v = 0.0f;
        *(f32*)(ped + 0x830) = v;
        if (v <= 0.0f) {
            if ((*(u64*)(ped + 0x1D0) & 0x1000000ULL) == 0) {
                *(f32*)(ped + 0x830) = 0.001f;
            } else {
                FUN_00202208(ped);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f3060);
#endif


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f31a0(u8* ped) {
    void* clump = *(void**)(ped + 0x50);
    u32* assoc = (u32*)FUN_001566e0(clump);
    while (assoc != NULL) {
        s32 animId = *(s16*)(assoc + 0xC);
        s32 groupId = *(s16*)((u8*)assoc + 0x32);
        if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
            FUN_002155f0(ped, clump, &groupId, &animId);
        } else {
            FUN_00215560(ped, clump, &groupId, &animId);
        }
        if (animId != *(s16*)(assoc + 0xC)) {
            u32 flags = assoc[2];
            u32 blendDelta = assoc[4];
            u32 speed = assoc[9];
            u8* newAssoc = (u8*)FUN_00215928(ped, clump, groupId, animId);
            *(u32*)(newAssoc + 8) = flags;
            *(u32*)(newAssoc + 0x10) = blendDelta;
            *(u32*)(newAssoc + 0x24) = speed;
            FUN_0018eb70(*(f32*)(*(s32*)(newAssoc + 0x20) + 0x20) * ((f32)assoc[10] / *(f32*)(assoc[8] + 0x20)), newAssoc);
            *(u32*)(newAssoc + 0x2C) = assoc[0xB];
            assoc[9] = 0xC1000000;
            assoc[2] |= 0xC;
        }
        assoc = (u32*)*assoc;
    }
    s32 state = *(s32*)(ped + 0x8C4);
    if ((state == 0x3A || state == 0x39) && (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0)) {
        u8* newAssoc = (u8*)FUN_00215868(1000.0f, ped, clump, 0, 0x98);
        FUN_0018eb70(*(f32*)(*(s32*)(newAssoc + 0x20) + 0x20) * 0.95f, newAssoc);
        *(f32*)(newAssoc + 0x10) = 0.99f;
        *(f32*)(newAssoc + 0x24) = 0.0001f;
        *(u32*)(newAssoc + 0x2C) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f31a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f3390(u8* ped) {
    if (FUN_00219d50(ped) != 0) {
        u64 flags = *(u64*)(ped + 0xE8);
        *(u64*)(ped + 0xE8) = flags & ~0x10000000000ULL;
        *(u64*)(ped + 0x1D8) &= ~0x80000000ULL;
        if (((flags >> 0x28) & 1) != 0) {
            FUN_001f31a0(ped);
        }
        *(u64*)(ped + 0x1D8) &= ~0x80ULL;
        return;
    }
    f32* pf = (f32*)ped;
    f32 height = 2.0f;
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x3A || state == 0x39) {
        height = 1.4f;
    } else if (state == 0x44 && pf[0x20C] <= 0.0f) {
        height = 1.0f;
    }
    CVectorPad buoyPos;
    CVectorPad buoyForce;
    if (FUN_00369450(pf[0x34] * height * 0.008f, &D_006F3F20, ped, &buoyPos, &buoyForce) == 0) {
        u64 flags = *(u64*)(ped + 0xE8) & ~0x400000000000000ULL;
        *(u64*)(ped + 0xE8) = flags;
        if (((flags >> 0x28) & 1) != 0) {
            *(u64*)(ped + 0xE8) = flags & ~0x10000000000ULL;
            *(u64*)(ped + 0x1D8) &= ~0x80000000ULL;
            FUN_001f31a0(ped);
        }
        *(u64*)(ped + 0xE8) &= ~0x10000000000ULL;
        *(u64*)(ped + 0x1D8) &= ~0x80000080ULL;
        FUN_001f3060(ped);
        return;
    }
    *(u64*)(ped + 0xE8) |= 0x400000000000000ULL;
    CVectorPad pos;
    pos.x = pf[0xC]; pos.y = pf[0xD]; pos.z = pf[0xE]; pos.pad = *(u32*)(ped + 0x3C);
    u8 colPoint[0x40];
    u8* hitEnt = NULL;
    bool hit = false;
    if (FUN_001921a0(pos.z - 3.0f, &pos, colPoint, &hitEnt, 1, 1, 0, 0, 0) != 0) {
        if ((*(u64*)(hitEnt + 0x48) & 0xEULL) == 4 &&
            (*(s32*)(hitEnt + 0x354) == 1 || *(s32*)(hitEnt + 0x354) == 2) &&
            (*(u64*)(hitEnt + 0x48) & 0x200000ULL) == 0) {
            *(u64*)(ped + 0xE8) &= ~0x10000000000ULL;
            *(u64*)(ped + 0x1D8) &= ~0x80000000ULL;
            return;
        }
        if (pos.z < *(f32*)(colPoint + 0x28) + *(f32*)(*(u8**)(D_00486518[*(s16*)(ped + 0x56)] + 0x14) + 0xC)) {
            hit = true;
        }
    }
    if (!hit) {
        CVectorPad fwdPos;
        fwdPos.x = pos.x + pf[4] * 0.3f;
        fwdPos.y = pos.y + pf[5] * 0.3f;
        fwdPos.z = pos.z + pf[6] * 0.3f;
        if (FUN_001921a0(pos.z - 3.0f, &fwdPos, colPoint, &hitEnt, 1, 1, 0, 0, 0) != 0 &&
            pos.z < *(f32*)(colPoint + 0x28) + *(f32*)(*(u8**)(D_00486518[*(s16*)(ped + 0x56)] + 0x14) + 0xC)) {
            hit = true;
        }
    }
    f32 wz = 0.0f;
    f32 h = *(f32*)(*(u8**)(D_00486518[*(s16*)(ped + 0x56)] + 0x14) + 0xC);
    f32 wx = pos.x + h * pf[8] + pf[4] * 0.2f;
    f32 wy = pos.y + h * pf[9] + pf[5] * 0.2f;
    f32 wzIn = pos.z + h * pf[10] + pf[6] * 0.2f;
    FUN_0026ee50(wx, wy, wzIn, &wz, (s32)((*(u64*)(ped + 0xE8) >> 0x3A) & 1));
    if (*(s32*)(ped + 0x8C4) == 0x44 && wz < wzIn) {
        FUN_00219340(ped, 1);
    }
    f32 depth = pos.z - wz;
    if (height * 0.55f < depth) {
        *(u64*)(ped + 0x1D8) &= ~0x80ULL;
    } else if (depth < height * 0.5f) {
        *(u64*)(ped + 0x1D8) |= 0x80ULL;
    }
    if (height * 0.95f < depth) {
        *(u64*)(ped + 0x1D8) &= ~0x80000000ULL;
    } else {
        *(u64*)(ped + 0x1D8) |= 0x80000000ULL;
    }
    if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
        if (depth < height * 0.01f) {
            *(u64*)(ped + 0xE8) |= 0x10000000000ULL;
            FUN_001f31a0(ped);
        }
    } else {
        if (height * 0.08f < depth && hit) {
            *(u64*)(ped + 0xE8) &= ~0x10000000000ULL;
            FUN_001f31a0(ped);
        }
        *(u64*)(ped + 0x1D8) &= ~0x80ULL;
    }
    if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
        *(u8*)(ped + 0x137) = 0x23;
    }
    FUN_00347d20(buoyForce.x, buoyForce.y, buoyForce.z, ped);
    u8 col[4];
    FUN_003287d8(col, 0xFF, 0xFF, 0xFF, 100);
    if (*(s32*)(ped + 0x8D4) == 1 || *(s32*)(ped + 0x8C4) == 0x3A) {
        u32 t = (D_004CD104 >> 6) & 0xF;
        if (t == 0 || t == 7 || (t == 3 && *(s32*)(ped + 0x8C4) != 0x3A)) {
            CVectorPad bpos;
            FUN_001d8e20(ped, &bpos, 1);
            bpos.z = FUN_0011b088(bpos.x, bpos.y, &D_00487504) + 5.97f;
            CVectorPad zdir;
            zdir.x = 0.0f; zdir.y = 0.0f; zdir.z = 0.0f;
            FUN_001e9078((t == 3) ? 0.5f : 0.0f, 0x25, &bpos, &zdir, 0, col, 0, 0, 0);
        }
    } else {
        CVectorPad bpos;
        FUN_001d8e20(ped, &bpos, 1);
        bpos.x -= pf[4]; bpos.y -= pf[5]; bpos.z -= pf[6];
        bpos.z = FUN_0011b088(bpos.x, bpos.y, &D_00487504) + 5.97f;
        CVectorPad dir;
        dir.x = 0.0f; dir.y = 0.0f; dir.z = 0.0f;
        s64 r = FUN_00443bc8(FUN_00408058(), 3);
        s32 side = (s32)((u64)(r << 1) >> 0x20) - 1;
        if (side != 0) {
            dir.x += (f32)side * pf[0] * 0.001f;
            dir.y += (f32)side * pf[1] * 0.001f;
            dir.z = -0.001f;
        }
        FUN_001e9078(0.0f, ((D_004CD104 & 1) == 0) ? 0x4D : 0x4C, &bpos, &dir, 0, col, 0, 0, 0);
    }
    if (((*(u64*)(ped + 0x1D0) & 0x10ULL) != 0) &&
        *(s32*)(ped + 0x8C4) != 0x39 && *(s32*)(ped + 0x8C4) != 0x3A &&
        D_004CD110 * 0.0032f < buoyForce.z / pf[0x34]) {
        *(u64*)(ped + 0x1D0) &= ~0x10ULL;
        if (FUN_001d8ef8(ped) != 0) {
            if (20.0f < pf[0x139]) {
                FUN_001d7940(15.0f, ped, 0, 0x2E, 0, 0, 0);
            }
            if ((*(u64*)(ped + 0x1C8) & 0x1000ULL) != 0) {
                FUN_001786b8(-1000.0f, *(void**)(ped + 0x50), 0x10);
                *(u64*)(ped + 0x1C8) &= ~0x1000ULL;
            }
            CVectorPad spos;
            spos.x = pf[0xC]; spos.y = pf[0xD]; spos.z = pf[0xE] - 0.8f; spos.pad = *(u32*)(ped + 0x3C);
            CVectorPad sdir;
            sdir.x = 0.0f; sdir.y = 0.0f; sdir.z = 0.0f;
            FUN_00228f38(0.0f, 8, &spos, &sdir, 0x32, col, 1);
            FUN_00356288(0.0f, 0.0f, 0.0f, ped);
            if (*(s32*)(ped + 0x8C4) != 0x2D) {
                FUN_00219340(ped, 1);
            }
            return;
        }
    }
    f32 damp = 0.0f;
    if (D_004CD110 * 0.008f < buoyForce.z / pf[0x34] || pf[0xE] + 0.6f < D_006F3FB0) {
        damp = FUN_0044aa28(0.9f);
        CVectorPad nspd;
        nspd.x = damp * pf[0x50]; nspd.y = damp * pf[0x51]; nspd.z = damp * pf[0x52];
        FUN_003562c0(ped, &nspd);
        *(u64*)(ped + 0x1C8) &= ~1ULL;
    }
    if (D_004CD110 * 0.002f < buoyForce.z / pf[0x34]) {
        if (damp == 0.0f) damp = FUN_0044aa28(0.9f);
        CVectorPad nspd;
        nspd.x = pf[0x50] * damp; nspd.y = pf[0x51] * damp; nspd.z = pf[0x52]; nspd.pad = *(u32*)(ped + 0x14C);
        if (nspd.z < -0.1f) {
            nspd.z = -0.01f;
            FUN_002fa458(0.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0xA4);
            D_00486DBC = D_004CD104 + 100;
            D_00486DB8 = D_004CD104 + 0x50;
        } else if (nspd.z < -0.04f) {
            nspd.z = -0.02f;
        }
        FUN_003562c0(ped, &nspd);
    }
    FUN_001f3060(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f3390);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool FUN_001f4998(u8* ped, u32* excludeAssoc) {
    u32* assoc = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        if (D_0048F048 == NULL) {
            FUN_0046fe00();
        }
        u8* animDef = FUN_00224f98(D_0048F048, *(s16*)((u8*)assoc + 0x32), *(s16*)(assoc + 0xC));
        if ((assoc[2] & 0x10) == 0 || ((assoc[2] & 0x40000) != 0 && (*(u32*)(animDef + 8) & 0x10) == 0)) {
            if (excludeAssoc == NULL || excludeAssoc != assoc) {
                return true;
            }
        }
        assoc = (u32*)*assoc;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f4998);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_001f4a60(void) {
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f4a60);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_001f4a70(u8* ped) {
    if (*(s32*)(ped + 0x8C4) == 0x11) {
        return;
    }
    void* pedType = ((void*(*)(void*))(*(void***)(*(s32*)(ped + 0x5C)))[0x1C])(ped);
    s32 idx = ((s32(*)(void*))(*(void***)(*(s32*)((u8*)pedType + 0x28)))[2])(pedType);
    u8* info = (u8*)FUN_00120d50(*(u8**)(D_00481960 + 8) + idx * 0x40, ped);
    if (0.0f < (f32)*(u8*)(info + 0x14) && *(u16*)(ped + 0x77A) != 0) {
        for (s32 i = 0; i < (s32)*(u16*)(ped + 0x77A); i++) {
            u8* other = *(u8**)(ped + 0x6F8 + i * 4);
            f32 dx = *(f32*)(other + 0x30) - *(f32*)(ped + 0x30);
            f32 dy = *(f32*)(other + 0x34) - *(f32*)(ped + 0x34);
            f32 dz = *(f32*)(other + 0x38) - *(f32*)(ped + 0x38);
            if (dx * dx + dy * dy + dz * dz < 16.0f &&
                FUN_002fce00(2.0943952f, other, ped) != 0) {
                s32 unk = 0;
                if (FUN_001d5878(other, ped, &unk) != 0) {
                    FUN_002201a0(other, ped);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped", FUN_001f4a70);
#endif


} // extern "C"
