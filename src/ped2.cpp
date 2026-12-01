#include "common.h"
#include "CPhysical.h"
#include <math.h>

extern "C" {
    void* FUN_001566e0(void* clump);
    s32 FUN_0020c310(void* ped);
    void FUN_0036d5e8(void* ent);
    s32 FUN_0036ed68(void* clump);
    void FUN_00219c00(void* ped);
    void FUN_0036ed60(void* clump, s32 alpha);
    void FUN_001eeeb8(void* ped);
    void FUN_001f3390(void* ped);
    void FUN_00174858(void* ped);
    void FUN_002197b0(void* ped);
    void FUN_003cd5c0(void* unk, void* ped, void* out);
    s32 FUN_00124c20(void* unk, void* ped, void* out);
    void FUN_003cd208(void* unk, void* out, void* ped);
    void FUN_0014f420(void* ped);
    void FUN_001f0d68(void* ped, void* target, u64 run, s32 force, s32 forceDead);
    void FUN_00203a70(u8* ped, s32 time);
    s32 FUN_00204830(u8* ped);
    void FUN_001ffc90(u8* ped, s32 modelIdx);
    s32 FUN_001ffe90(u8* ped, s32 weaponType, s32 ammo, s32 flag);
    s32 FUN_00200148(u8* ped, s32 weaponType);
    void FUN_00201ef0(u8* ped);
    void FUN_00203240(u8* ped);
    s32 FUN_00202d28(u8* ped);
    void FUN_00202f98(u8* ped);
    u32 FUN_001fbaf8(f32 heading, f32* dir);
    void FUN_001ffb20(u8* ped, s32 modelIdx);
    s32 FUN_001fd9e0(u8* ped);
    bool FUN_00203d18(f32 rate, u8* ped, f32* pos, s32 force);
    s32 FUN_00292b00(void* cut);
    void FUN_003899b0(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, s32 h, void* i, s32 j, void* k, void* pos, s32 r, s32 g2, s32 b2, s32 a2);
    void FUN_003898e8(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, s32 g, void* h, void* pos, s32 r, s32 g2, s32 b2, s32 a2, s32 life);
    s32 FUN_00174838(void* ped);
    void FUN_00348988(void* phys);
    s32 FUN_0034a220(void* phys);
    void FUN_003562c0(void* phys, void* vec);
    void FUN_002c04c8(void);
    void FUN_00219898(void* ped);
    void FUN_0020a3b8(f32 blend, f32 unk, void* ped, s32 animId, s32 flag);
    void* FUN_003fe718(void);
    s32 FUN_00400370(void* mgr, void* ped, s32 a);
    void FUN_0020ed50(void* ped, s32 a, void* b, s32 c, s32 d);
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_00369178(f32 angle);
    s32 FUN_002118b0(void* ped, void* ent, ...);
    void FUN_00212290(void* ped);
    void* FUN_002159a8(void* ped, void* clump, s32 animId);
    void FUN_00205a68(void* ped, void* pos, s32 time);
    void FUN_0036d480(void* ent, void* refPtr);
    void FUN_0036d4f8(void* ent, void* refPtr);
    void FUN_00205df8(void* ped);
    s32 FUN_00268880(f32 dist, void* paths, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void FUN_002189e0(void* outPos, void* ped);
    void FUN_002186b0(void* ped, void* node);
    void FUN_00218bc8(void* outPos, void* ped);
    u32 FUN_00408058(void);
    void FUN_00218c20(void* outPos, void* ped);
    void FUN_00174a90(void* ped, s32 soundId);
    void FUN_00218750(void* ped);
    void FUN_001d7940(f32 dmg, void* ped, void* attacker, s32 type, s32 b, s32 c, s32 d);
    void FUN_002fa458(f32 unk, f32 vol, void* audio, s32 audioId, s32 soundId);
    void FUN_001da320(f32 speed, void* ped, void* veh);
    void FUN_00209908(void* ped, void* veh, s32 a);
    void FUN_00215190(void* ped);
    s32 FUN_0038e9f8(void* obj, void* pos, void* out);
    void* FUN_00218a48(void* ped);
    void FUN_00205c20(void* ped, void* ent, s32 time);
    void FUN_001ef918(void* ped, s32 state);
    void FUN_001d9268(void* ped, void* other);
    s32 FUN_001921a0(f32 z, void* pos, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5);
    void* FUN_002852a8(s32 padIdx);
    s32 FUN_00286050(void* pad);
    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    f32 FUN_0044a0e0(f32 angle);
    f32 FUN_0044a2d0(f32 angle);
    void FUN_00219340(void* ped, s32 state);
    s32 FUN_0030c984(f32 v);
    void FUN_00347d20(f32 x, f32 y, f32 z, void* phys);
    void FUN_00472688(f32 x, f32 y, f32 z, void* ped);
    void FUN_0030a318(void* ped);
    void FUN_003bb670(void* ped, s32 obj, ...);
    void FUN_001f2f40(void* ped);
    void FUN_00206568(void* ped, s32 a);
    f32 FUN_0044aa28(f32 x, f32 y);
    void FUN_0020a818(void* ped);
    void FUN_001f1d38(void* ped);
    void FUN_001f2df0(void* ped);
    void FUN_001f25f0(void* ped);
    void FUN_001aab38(void* ped);
    void FUN_003bc9a8(void* ped);
    u8* FUN_00407120(s32 weaponType);
    s32 FUN_00476098(void* info, s32 flag);
    void FUN_001f1610(void* ped);
    void FUN_001f1438(void* ped);
    void FUN_001f0f08(void* ped);
    void FUN_001f1258(void* ped);
    void FUN_0020f638(void* ped);
    void FUN_001d47b8(void* ped);
    void FUN_00206878(void* ped);
    void FUN_00218a98(void* outPos, void* ped);
    void FUN_002097e8(void* ped);
    void FUN_001d26c8(void* ped);
    void* FUN_001f4a60(void* ped);
    s32 FUN_001d5878(void* ent, void* ped, void* unk);
    void FUN_002201a0(void* target, void* ped);
    void FUN_0020ab58(void* ped);
    s32 FUN_002fce00(f32 angle, void* ent1, void* ent2);
    void FUN_0021fb38(void* ent, void* ped);
    void FUN_001d06a0(void* ped);
    void FUN_0020b558(void* ped);
    void FUN_0030a7d0(void* ped);
    void FUN_00210d58(void* ped);
    void FUN_001d6f20(void* ped);
    void FUN_002190c0(void* ped, s32 unk);
    void FUN_002be8d0(void* ptr);
    void FUN_0020b280(void* ped);
    void FUN_00212030(void* ped);
    void FUN_003021c0(void* ped);
    void FUN_00219cb8(void* ped, s32 unk);
    void FUN_001dd4b0(void* ped);
    void FUN_0020d7f0(void* ped);
    void FUN_0020d9b8(void* ped);
    void* FUN_0024a430(void);
    void* FUN_00215928(void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_00214a90(void* ped, s32 a, s32 b);
    void FUN_00300b88(void* ped);
    void FUN_001f4a70(void* ped);
    s32 FUN_00219d50(void* ped);
    s32 FUN_003e9840(void* veh);
    void FUN_00211868(void* ped, void* target);
    void FUN_00123b78(void* unk, void* ped, void* out);
    s32 FUN_002b8d00(f32 z, void* pos, void* colPoint, void* unk);
    s32 FUN_00125f78(void* unk);
    s32 FUN_002b8508(void* pos, void* ent, void* colModel, void* colPoint, void* unk1, s32 a, s32 b, void* unk2);
    s32 FUN_0036c650(u8 surface);
    s32 FUN_002b8ed0(void* ent1, void* col1, void* ent2, void* col2, void* colPoint, s32 a, s32 b);
    void FUN_0034a930(void* phys1, void* phys2);
    f32 FUN_004080b8(void);
    void FUN_001e9078(f32 size, s32 type, void* pos, void* dir, s32 a, void* rgba, s32 b, s32 c, s32 d);
    void* FUN_0019b478(void* clump);
    s32 FUN_0024e880(void* hier, s32 id);
    s32 FUN_0024e878(void* hier);
    void FUN_00175338(void* out, void* in, s32 count, void* mat);
    s32 FUN_0036c558(u8 surface);
    s32 FUN_0040d478(void);
    s32 FUN_0040d490(void);
    void FUN_003287d8(void* rgba, u8 r, u8 g, u8 b, u8 a);
    void* FUN_00218990(void* ped);
    void FUN_002071a0(s32 a, void* ped, void* pos, s32 b, void* ent, s32 c, s32 d);
    s32 FUN_00197908(f32 r, void* pos, void* ignore, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5, s32 b6);
    void FUN_00392f10(void* ped);
    void FUN_003bc8f8(void* ped);
    void FUN_0018fc88(void* pos1, void* pos2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void FUN_0027a2a8(void* ped);
    void FUN_002195d8(void* ped, s32 unk);
    s32 FUN_0020c320(void* ped);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_00219078(void* ped, void* target);
    s32 FUN_00255da8(void* ped);
    void FUN_003bc778(void* ped);
    void FUN_003bb3d8(void* ped, s32 time);
    s32 FUN_00219cc0(void* ped);
    void FUN_001eff60(void* ped);
    void FUN_00219418(void* ped, s32 a);
    void FUN_002fcc80(void* out, void* veh, s32 door);
    void FUN_003e8f50(void* veh);
    s32 FUN_003ea160(void* veh);
    void FUN_003ea0e0(void* veh, s32 a);
    void FUN_003e8ab8(void* veh, void* ped);
    s32 FUN_003e9878(void* veh);
    s32 FUN_003e98c8(void* veh);
    s32 FUN_0025da50(void* pos);
    void FUN_001b9420(void* ptr);
    void FUN_001eff08(void* ped);
    void* FUN_001787e8(void* clump, s32 animId);
    void FUN_00215150(void* ped);
    void* FUN_00215868(f32 blendDelta, void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_003f0a58(void* veh, s32 a, s32 b, void* ped, s32 c);
    void FUN_0018ecd0(void* assoc, void* cb, void* data);
    void FUN_00219688(void* ped, void* veh);
    void FUN_003e8c40(void* veh, void* ped);
    void FUN_003f3918(void* veh, void* driver);
    void FUN_00238038(void* ped);
    void FUN_0043b370(void* veh);
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void FUN_001b9400(void* ptr);
    void* FUN_00219438(void* ped);
    void* FUN_003f3968(void* veh, s32 idx);
    void FUN_003e8930(void* veh, void* ped, s32 a);
    void FUN_003e87c0(void* veh, void* ped);
    void FUN_0043b580(void* veh);
    void FUN_0014fda8(void* veh, s32 a, s32 b);
    void FUN_003bb4e0(void* ped, s32 a);
    void FUN_0030aac8(void* ped, void* veh, s32 isDriver);
    s32 FUN_0043b4a0(void* veh);
    void FUN_002792c0(s32 a, s32 b, void* veh, void* ped, s32 time);
    s32 FUN_003cba78(s32 id);
    void FUN_003cb900(s32 id, s32 flags, void* unk);
    void FUN_003cba50(s32 a);
    void FUN_00476968(const char* fmt, ...);
    void FUN_001ceb00(void* modelInfo);
    void* FUN_0036da30(void* atomic);
    void FUN_001ceb28(void* modelInfo);
    void FUN_0039fae8(void* atomic);
    void FUN_001b4a10(void* frame);
    void FUN_002cdfb0(void* weapon);
    void FUN_002c0ec0(void* weapon);
    void FUN_002c0dc0(void* weapon, s32 type, s32 ammo);
    void* FUN_00237fb0(void* ped);
    s32 FUN_002a9e08(void);
    void FUN_0038ad60(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, void* ent);
    void FUN_003c3250(void* ent);
    s32 FUN_002d1f38(void* pos, void* out1, void* out2);
    s32 FUN_003a8270(s32 id);
    void FUN_002c04e8(void* mat, void* scale, s32 a);
    void FUN_0045cfb8(void* dst, s32 val, s32 size);
    void FUN_001e9040(f32 size, s32 type, void* pos, void* dir, s32 a, void* rgba, s32 b, s32 c, s32 d);
    void* FUN_0024a238(void);
    s32 FUN_001d8d78(f32 a, void* ped);
    void FUN_00329630(void* modelInfo, void* nodes);
    void FUN_003c3e58(void* ent);
    void FUN_001b4688(void* frame);
    void FUN_0039ec18(void);
    void FUN_001d0820(void* ped);
    void FUN_00303800(void* out, void* veh, s32 door, void* ped);
    void FUN_001f0e48(void* ped);
    void FUN_001f13d0(void* ped);
    void FUN_00392e68(void* ped);
    void FUN_0018eb70(f32 time, void* assoc);
    void* FUN_00178828(void* clump, s32 flags);
    void FUN_001d1930(void* ped);
    void FUN_0046fe00(void);
    u8* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    void FUN_001786f8(f32 delta, void* clump, s32 flags, s32 mask);
    void FUN_0018ece8(void* assoc, void* cb, void* data);
    void* FUN_00406e88(void* pos);
    s32 FUN_001f1698(void* ped);
    void FUN_002097b8(void* ped);
    void FUN_00218400(s32 type, void* ped);
    void FUN_00218500(void* ped, void* pos);
    void FUN_00218478(void* ped, void* target);
    s32 FUN_0017b800(void* ik);
    f32 FUN_0017bb18(void* ik);
    s32 FUN_00218f98(void* ped);
    u32 FUN_002188e8(void* ped);
    void FUN_00266e80(f32 dist, void* paths, s32 a, void* pos1, s32 b, void* pos2, void* out1, void* out2, s32 c);
    void FUN_002188e0(void* ped, s32 time);
    void FUN_00218ff0(void* ped);
    s32 FUN_0021a158(void* ped, void* player);
    void* FUN_00206fd0(void* ped);
    void FUN_004727f0(void* unk);
    void FUN_003cf618(void* unk);
    void FUN_001e3498(void* unk);
    void FUN_003cf8a8(void* unk);
    void FUN_0040d678(void* pos, void* out);
    void FUN_00472790(void* dst, void* src);
    void FUN_0017c700(void* out, void* ped, void* pos);
    void FUN_0017de38(void* out, void* in, s32 a);
    void* FUN_00396e60(void* unk);
    void FUN_003cfa80(void* out, void* unk);
    void FUN_00396ec0(void* a, void* b, void* c, s32 d, s32 e);
    void FUN_0019b718(void* out, void* p1, void* p2, void* p3, void* p4);
    u32 FUN_004701b8(void* pool, void* ptr);
    void FUN_001c9f50(void* unk, void* ped);
    void FUN_003cf9d8(void* unk, s32 a);
    s32 FUN_00218758(void* ped);
}

extern u8* D_00481960;
extern u8** D_00486518;
extern s32 D_00486D90;
extern s32 D_00486D94;
extern f32 D_00486DA4;
extern f32 D_00486DA8;
extern f32 D_00486DAC;
extern f32 D_00486DC0;
extern f32 D_00486DC4;
extern f32 D_00486DC8;
extern s32 D_00486DCC;
extern s32 D_00486DD0;
extern void* D_00487490;
extern void* D_00487A94;
extern void* D_0048916C;
extern void* D_00489190;
extern void* D_00489194;
extern s32 D_00489F80;
extern u8* D_0048A040;
extern s32 D_0048A4C0[];
extern s32 D_0048A638;
extern s32 D_0048A96C;
extern s32 D_0048A978;
extern s32 D_0048A980;
extern s32 D_0048A984;
extern void* D_0048F048;
extern u8 D_00491E78;
extern u8 D_004ABBD8;
extern const char D_004ABBE0[];
extern u32 D_004CD104;
extern s32 D_004CD10C;
extern f32 D_004CD110;
extern u32 D_004CD124;
extern u8 D_004CD128;
extern u8 D_004CD140;
extern f32 D_004CD144;
extern s32 D_004CD184;
extern u8* D_004CD320;
extern s32 D_004CD324;
extern u8 D_004E49CC[];
extern u8 D_004E49D4[];
extern u8 D_004E49E0[];
extern u8 D_004E49E4[];
extern u8 D_004E49E8[];
extern u8 D_004E49EC[];
extern f32 D_004FE998;
extern f32 D_004FE99C;
extern u8 D_004FE9B0;
extern f32 D_004FF1B0;
extern f32 D_004FF1B4;
extern f32 D_004FF1B8;
extern u8 D_00514A90;
extern u8 D_00520D60;
extern f32 D_006F4500;
extern f32 D_006F4504;
extern f32 D_006F4508;
extern u16 D_006F4520;
extern u8 D_006F4540[];
extern f32 D_006F4CAC;
extern f32 D_006F4CB8;
extern f32 D_006F4CF8;
extern u8* D_00486838;

extern "C" {

// 0x001f4bf0
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f4bf0);

// 0x001f93b0
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f93b0);

// 0x001fa3d8
#ifdef NON_MATCHING
void FUN_001fa3d8(u8* ped, void* ent) {
    if (*(void**)(ped + 0x820) != NULL) {
        FUN_0036d4f8(*(void**)(ped + 0x820), ped + 0x820);
    }
    *(void**)(ped + 0x820) = ent;
    if (ent != NULL) {
        FUN_0036d480(ent, ped + 0x820);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa3d8);
#endif

// 0x001fa430
void FUN_001fa430(u8* ped, void* ent) {
    if (*(void**)(ped + 0x824) != NULL) {
        FUN_0036d4f8(*(void**)(ped + 0x824), ped + 0x824);
    }
    *(void**)(ped + 0x824) = ent;
    if (ent != NULL) {
        FUN_0036d480(ent, ped + 0x824);
    }
}

// 0x001fa480
#ifdef NON_MATCHING
void FUN_001fa480(f32 size, u8* colPoint, f32* pos, s32 count) {
    u32 rgba[4];
    rgba[0] = 0x20202020;
    for (s32 i = 0; i < count; i++) {
        f32 p[4];
        f32 dir[3];
        p[0] = pos[0] + FUN_004080b8() * 0.2f - 0.1f;
        p[1] = pos[1] + FUN_004080b8() * 0.2f - 0.1f;
        p[2] = pos[2];
        p[3] = pos[3];
        dir[0] = *(f32*)(colPoint + 0x10) * -0.05f;
        dir[1] = *(f32*)(colPoint + 0x14) * -0.05f;
        dir[2] = *(f32*)(colPoint + 0x18) * -0.05f;
        u32 r = FUN_00408058();
        FUN_001e9078(size, 0x26, p, dir, 0, rgba, 0, 0, r & 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa480);
#endif

// 0x001fa600
#ifdef NON_MATCHING
void FUN_001fa600(f32 size, u8* colPoint, f32* pos, s32 count) {
    u32 rgba[4];
    rgba[0] = 0;
    switch (*(u8*)(colPoint + 0x137)) {
    case 1:
    case 3:
    case 5:
    case 0x12:
    case 0x21:
    case 0x22:
        for (s32 i = 0; i < count; i++) {
            f32 p[4];
            f32 dir[3];
            p[0] = pos[0] + -0.1f + 0.2f * FUN_004080b8();
            p[1] = pos[1] + -0.1f + 0.2f * FUN_004080b8();
            p[2] = pos[2];
            p[3] = pos[3];
            dir[0] = 0.0f;
            dir[1] = 0.0f;
            dir[2] = 0.0f;
            FUN_001e9078(size, 0x33, p, dir, 0, rgba, 0, 0, 0);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa600);
#endif

// 0x001fa740
#ifdef NON_MATCHING
void* FUN_001fa740(u8* ped, void* outPos, s32 boneIdx) {
    void* hier = FUN_0019b478(*(void**)(ped + 0x50));
    s32 idx = FUN_0024e880(hier, *(s32*)(*(u8**)(ped + boneIdx * 4 + 700) + 0x14));
    s32 mats = FUN_0024e878(hier);
    FUN_00175338(outPos, outPos, 1, (void*)(mats + idx * 0x40));
    return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa740);
#endif

// 0x001fa7d0
s32 FUN_001fa7d0(u8* ped, s32 boneId) {
    void* hier = FUN_0019b478(*(void**)(ped + 0x50));
    s32 idx = FUN_0024e880(hier, boneId);
    s32 mats = FUN_0024e878(hier);
    return mats + idx * 0x40;
}
}
extern "C" {
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FA828);

// 0x001fa830
#ifdef NON_MATCHING
s32 FUN_001fa830(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state != 0x2D && state != 0x2E) {
        if (state == 0x30) {
            return 1;
        }
        if ((*(u64*)(ped + 0x1C8) & 1) == 0) {
            if (state != 0x3A && state != 0x39) {
                return 1;
            }
        }
        if ((*(u64*)(ped + 0x1D0) & 0x1000) != 0) {
            if (state != 0x3A && state != 0x39) {
                return 1;
            }
        }
        if (state != 0x11) {
            return 0;
        }
        u8* weaponInfo = (u8*)(*(s32(**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
        s32 idx = (*(s32(**)(u8*))(*(u8**)(weaponInfo + 0x28) + 8))(weaponInfo);
        if (((*(u64*)(*(s32*)(D_00481960 + 8) + idx * 0x40 + 0x28) >> 0x2C) & 2) == 0) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa830);
#endif

// 0x001fa930
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa930);

// 0x001fbaf8
#ifdef NON_MATCHING
u32 FUN_001fbaf8(f32 heading, f32* dir) {
    f32 angle = 0.0f;
    if (-dir[0] != 0.0f || dir[1] != 0.0f) {
        angle = FUN_0044a648(-dir[0], dir[1]);
    }
    angle = (angle - heading) + 0.7853982f;
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    u32 d = (u32)(angle * 0.63661975f);
    while ((s32)d > 3) {
        d -= 4;
    }
    return d & 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbaf8);
#endif

// 0x001fbbf0
u32 FUN_001fbbf0(u8* ped, f32* dir) {
    return FUN_001fbaf8(*(f32*)(ped + 0x8E0), dir);
}

// 0x001fbc10
#ifdef NON_MATCHING
void FUN_001fbc10(u8* ped, void* ent) {
    u8 pos[16];
    if (FUN_00204830(ped) == 0) {
        s32 time = 0xFA;
        if (*(s32*)(ped + 0x8D4) == 2 || *(s32*)(ped + 0x8D4) == 6) {
            time = 2000;
        }
        FUN_00218990(ped);
        s32 obj = *(s32*)(ped + 0x8A0);
        FUN_002189e0(pos, ped);
        FUN_002071a0(0, ped, pos, *(s32*)(ped + 0x8D4), ent, obj, time);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbc10);
#endif

// 0x001fbcb0
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbcb0);

// 0x001fd9e0
#ifdef NON_MATCHING
s32 FUN_001fd9e0(u8* ped) {
    if (*(s32*)(ped + 0x8C4) < 0x29 && (*(u64*)(ped + 0x1C8) & 0x3000) == 0 && *(f32*)(ped + 0x4E4) > 0.0f) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fd9e0);
#endif

// 0x001fda30
#ifdef NON_MATCHING
bool FUN_001fda30(u8* ped, u8* assoc) {
    switch (*(s32*)(ped + 0x8C4)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xB:
    case 0x18:
    case 0x19:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x37:
        return true;
    default:
        return false;
    case 0x10:
        return (*(u32*)(assoc + 8) & 0x10) != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fda30);
#endif

// 0x001fda78
bool FUN_001fda78(u8* ped) {
    return *(s32*)(ped + 0x8C4) < 0x32;
}

// 0x001fda88
#ifdef NON_MATCHING
s32 FUN_001fda88(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state < 0x29 && state != 0x16 && state != 0x10 && state != 0x11 &&
        state != 0x1F && state != 0xC && state != 2 && state != 0x27) {
        return 1;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fda88);
#endif

// 0x001fdae0
#ifdef NON_MATCHING
s32 FUN_001fdae0(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x39 || state == 0x3A || state == 0x41 ||
        state == 0x3D || state == 0x3B || state == 0x3E) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fdae0);
#endif

// 0x001fdb28
#ifdef NON_MATCHING
s32 FUN_001fdb28(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state != 1 && state != 9 && state != 8 && state != 0 &&
        state != 0x16 && state != 0x10 && state != 0x11 &&
        state != 0x2B && state != 0x2C) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fdb28);
#endif

INCLUDE_ASM("asm/nonmatchings/ped2", func_001FDB98);

// 0x001fddb0
#ifdef NON_MATCHING
void FUN_001fddb0(u8* assoc, u8* ped) {
    if (assoc != NULL) {
        *(f32*)(assoc + 0x24) = -1000.0f;
    }
    *(u64*)(ped + 0x1C8) &= ~0x2000ULL;
    if (*(s32*)(ped + 0x8C4) == 0x2B || *(s32*)(ped + 0x8C4) == 0x2C) {
        FUN_00392f10(ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fddb0);
#endif

// 0x001fde18
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fde18);

// 0x001fea30
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fea30);
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FEDC0);

// 0x001fedc8
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fedc8);

// 0x001ffa80
#ifdef NON_MATCHING
s32 FUN_001ffa80(u8* ped) {
    if (FUN_00219d50(ped) == 0) {
        s32 moveState = *(s32*)(ped + 0x8F4);
        if (moveState == 1 || moveState != 2) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffa80);
#endif

// 0x001ffad8
#ifdef NON_MATCHING
s32 FUN_001ffad8(u8* ped) {
    s32 moveState = *(s32*)(ped + 0x8F4);
    if (moveState == 1 || moveState != 2) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffad8);
#endif

// 0x001ffb20
#ifdef NON_MATCHING
void FUN_001ffb20(u8* ped, s32 modelIdx) {
    if (modelIdx == -1) {
        return;
    }
    u8* mi = (modelIdx < D_004CD10C) ? D_00486518[modelIdx] : NULL;
    if (*(void**)(ped + 0x304) != NULL) {
        FUN_001ffc90(ped, -1);
    }
    if (FUN_003cba78(modelIdx) == 0) {
        FUN_003cb900(modelIdx, 4, &D_004ABBD8);
        FUN_003cba50(0);
    }
    if (*(s32*)(mi + 0xC) == 0) {
        for (s32 i = 99; i >= 0; i--) {
            FUN_00476968(D_004ABBE0, modelIdx);
        }
    }
    void* (*createInst)(u8*) = *(void* (**)(u8*))(*(u8**)(mi + 0x24) + 0x14);
    *(void**)(ped + 0x304) = createInst(mi);
    FUN_001ceb00(mi);
    if (FUN_0020c310(ped) != 0 && modelIdx == 0x16A) {
        u8* mi2 = (D_004CD10C < 0x16F) ? NULL : D_00486518[0x16E];
        void* (*createInst2)(u8*) = *(void* (**)(u8*))(*(u8**)(mi2 + 0x24) + 0x14);
        *(void**)(ped + 0xCB8) = createInst2(mi2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffb20);
#endif

// 0x001ffc90
void FUN_001ffc90(u8* ped, s32 modelIdx) {
    if (*(u8**)(ped + 0x304) != NULL) {
        if (modelIdx != -1) {
            void* mi = FUN_0036da30(*(u8**)(ped + 0x304));
            void* target = (modelIdx < D_004CD10C) ? (void*)D_00486518[modelIdx] : NULL;
            if (mi != target) {
                goto check_extra;
            }
        }
        void* mi = FUN_0036da30(*(u8**)(ped + 0x304));
        FUN_001ceb28(mi);
        void* frame = *(void**)(*(u8**)(ped + 0x304) + 4);
        FUN_0039fae8(*(u8**)(ped + 0x304));
        FUN_001b4a10(frame);
        *(void**)(ped + 0x304) = NULL;
    }
check_extra:
    if (FUN_0020c310(ped) != 0 && (modelIdx == -1 || modelIdx == 0x16A)) {
        u8* extra = *(u8**)(ped + 0xCB8);
        if (extra != NULL) {
            void* frame = *(void**)(extra + 4);
            FUN_0039fae8(extra);
            FUN_001b4a10(frame);
            *(void**)(ped + 0xCB8) = NULL;
        }
    }
}

// 0x001ffd88
void FUN_001ffd88(u8* ped) {
    s32 w = *(s32*)(ped + 0x690);
    if (w != 0x30) {
        s32 m1 = *(s32*)(FUN_00407120(w) + 0x60);
        s32 m2 = *(s32*)(FUN_00407120(*(s32*)(ped + 0x690)) + 0x64);
        if (m1 != -1) {
            FUN_003cb900(m1, 4, &D_004ABBD8);
        }
        if (m2 != -1) {
            FUN_003cb900(m2, 4, &D_004ABBD8);
        }
        if ((m1 == -1 || FUN_003cba78(m1) != 0) && (m2 == -1 || FUN_003cba78(m2) != 0)) {
            FUN_001ffe90(ped, *(s32*)(ped + 0x690), *(s32*)(ped + 0x694), 1);
            *(s32*)(ped + 0x690) = 0x30;
        }
    }
}

// 0x001ffe68
void FUN_001ffe68(u8* ped, s32 weapon, s32 ammo) {
    *(s32*)(ped + 0x690) = weapon;
    *(s32*)(ped + 0x694) = ammo;
    FUN_001ffd88(ped);
}

// 0x001ffe90
#ifdef NON_MATCHING
s32 FUN_001ffe90(u8* ped, s32 weaponType, s32 ammo, s32 flag) {
    s32 slot = FUN_00200148(ped, weaponType);
    u8* w = ped + slot * 0x1C + 0x574;
    if (*(s32*)(w + 4) == weaponType) {
        *(s32*)(w + 0x10) += ammo;
        if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
            if (*(s32*)(w + 0x10) > D_0048A4C0[weaponType]) {
                *(s32*)(w + 0x10) = D_0048A4C0[weaponType];
            }
        } else {
            if (*(s32*)(w + 0x10) > 99999) {
                *(s32*)(w + 0x10) = 99999;
            }
        }
        if (*(s32*)(w + 0x10) >= 10000 && *(s32*)(w + 0x10) < 20000) {
            *(s32*)(w + 0x10) = 9999;
        }
        FUN_002cdfb0(w);
        if (*(s32*)(w + 8) == 3 && *(s32*)(w + 0x10) > 0) {
            *(s32*)(w + 8) = 0;
        }
    } else {
        if (*(s32*)(w + 4) != 0) {
            if ((u32)(slot - 4) < 3) {
                ammo += *(s32*)(w + 0x10);
                if ((u32)(ammo - 10000) < 10000) {
                    ammo = 9999;
                }
            }
            u8* info = FUN_00407120(*(s32*)(w + 4));
            FUN_001ffc90(ped, *(s32*)(info + 0x60));
            FUN_002c0ec0(w);
        }
        if (weaponType != 0) {
            s32 m1 = *(s32*)(FUN_00407120(weaponType) + 0x60);
            s32 m2 = *(s32*)(FUN_00407120(weaponType) + 0x64);
            if ((m1 >= 0 && FUN_003cba78(m1) == 0) || (m2 >= 0 && FUN_003cba78(m2) == 0)) {
                if (m1 >= 0) {
                    FUN_003cb900(m1, 4, &D_004ABBD8);
                }
                if (m2 >= 0) {
                    FUN_003cb900(m2, 4, &D_004ABBD8);
                }
                FUN_003cba50(0);
            }
        }
        FUN_002c0dc0(w, weaponType, ammo);
        if (slot == *(s8*)(ped + 0x789) && FUN_00219d50(ped) == 0) {
            u8* info = FUN_00407120(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
            FUN_001ffb20(ped, *(s32*)(info + 0x60));
        }
    }
    if (*(s32*)(w + 8) != 3) {
        *(s32*)(w + 8) = 0;
    }
    return slot;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffe90);
#endif

// 0x00200148
s32 FUN_00200148(u8* ped, s32 weaponType) {
    return *(s32*)(FUN_00407120(weaponType) + 0x68);
}

// 0x00200168
void FUN_00200168(u8* ped, s32 slot) {
    if (slot == -1) {
        return;
    }
    if (*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578) != 0) {
        u8* info = FUN_00407120(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
        FUN_001ffc90(ped, *(s32*)(info + 0x60));
    }
    *(s8*)(ped + 0x789) = (s8)slot;
    u8* playerInfo = (u8*)FUN_0024a430();
    if (playerInfo != NULL && FUN_0020c310(ped) != 0) {
        *(u8*)(playerInfo + 0xCC8) = *(u8*)(ped + 0x789);
    }
    if (*(s32*)(ped + slot * 0x1C + 0x578) != 0) {
        u8* info = FUN_00407120(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
        FUN_001ffb20(ped, *(s32*)(info + 0x60));
    }
}

// 0x00200238
void FUN_00200238(u8* ped, s32 weaponType) {
    FUN_00200168(ped, FUN_00200148(ped, weaponType));
}

// 0x00200268
#ifdef NON_MATCHING
void FUN_00200268(u8* ped, s32 weaponType, s32 ammo) {
    s32 slot = FUN_00200148(ped, weaponType);
    if (slot == -1) {
        return;
    }
    u8* w = ped + slot * 0x1C + 0x574;
    *(s32*)(w + 0x10) += ammo;
    if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
        if (*(s32*)(w + 0x10) > D_0048A4C0[weaponType]) {
            *(s32*)(w + 0x10) = D_0048A4C0[weaponType];
        }
    } else {
        if (*(s32*)(w + 0x10) > 99999) {
            *(s32*)(w + 0x10) = 99999;
        }
    }
    if (*(s32*)(w + 8) == 3 && *(s32*)(w + 0x10) > 0) {
        *(s32*)(w + 8) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200268);
#endif

// 0x00200358
#ifdef NON_MATCHING
void FUN_00200358(u8* ped, s32 weaponType, s32 ammo) {
    s32 slot = FUN_00200148(ped, weaponType);
    if (slot == -1) {
        return;
    }
    u8* w = ped + slot * 0x1C + 0x574;
    *(s32*)(w + 0x10) = ammo;
    if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
        if (*(s32*)(w + 0x10) > D_0048A4C0[weaponType]) {
            *(s32*)(w + 0x10) = D_0048A4C0[weaponType];
        }
    } else {
        if (*(s32*)(w + 0x10) > 99999) {
            *(s32*)(w + 0x10) = 99999;
        }
    }
    if (*(s32*)(w + 8) == 3 && *(s32*)(w + 0x10) > 0) {
        *(s32*)(w + 8) = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200358);
#endif

// 0x00200440
#ifdef NON_MATCHING
void FUN_00200440(u8* ped) {
    FUN_001ffc90(ped, -1);
    for (s32 i = 0; i < 10; i++) {
        FUN_002c0ec0(ped + 0x574 + i * 0x1C);
    }
    FUN_00200238(ped, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200440);
#endif

// 0x002004b8
#ifdef NON_MATCHING
void FUN_002004b8(u8* ped) {
    bool hasSlot2 = false;
    if (FUN_0020c310(ped) == 0) {
        if (*(s32*)(ped + 0x604) != 0 && *(s32*)(ped + 0x610) > 0) {
            hasSlot2 = true;
        }
    } else if (*(s32*)(ped + 0x604) != 0 && *(s32*)(ped + 0x610) > 0) {
        u8* data = (u8*)FUN_00237fb0(ped);
        hasSlot2 = *(s32*)(data + 0x180) != 0;
    }
    if (*(s32*)(ped + 0x68C) == 0x30) {
        *(s32*)(ped + 0x68C) = *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578);
    }
    if (hasSlot2 && (FUN_002a9e08() == 0 || D_004CD324 == 0x2D)) {
        FUN_00200238(ped, *(s32*)(ped + 0x604));
        return;
    }
    u8* info = FUN_00407120(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
    FUN_001ffc90(ped, *(s32*)(info + 0x60));
    FUN_00200238(ped, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002004b8);
#endif

// 0x002005c8
void FUN_002005c8(u8* ped) {
    if (FUN_0020c310(ped) == 0 ||
        FUN_00200148(ped, *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578)) != 5) {
        u8* info = FUN_00407120(*(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578));
        FUN_001ffb20(ped, *(s32*)(info + 0x60));
    }
    if (*(s32*)(ped + 0x68C) != 0x30) {
        FUN_00200238(ped, *(s32*)(ped + 0x68C));
        *(s32*)(ped + 0x68C) = 0x30;
    }
}

// 0x00200660
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200660);
INCLUDE_ASM("asm/nonmatchings/ped2", func_002010FC);

// 0x00201300
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201300);
INCLUDE_ASM("asm/nonmatchings/ped2", func_00201DB8);

// 0x00201dc0
#ifdef NON_MATCHING
void FUN_00201dc0(u8* ped) {
    if (*(s32*)(ped + 0x8C4) == 0x3D) {
        return;
    }
    FUN_00219340(ped, 0x45);
    FUN_002195d8(ped, 0);
    *(u64*)(ped + 0x48) = (*(u64*)(ped + 0x48) & ~0x200ULL) | 0x200ULL;
    FUN_00201ef0(ped);
    s32* link = (s32*)**(s32**)(*(u8**)(ped + 0x50) + 0x18);
    if (link != NULL) {
        link[9] = (s32)0xC47A0000;
        while ((link = (s32*)*link) != NULL) {
            link[9] = (s32)0xC47A0000;
        }
    }
    u32* assoc = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    bool found = false;
    for (; assoc != NULL; assoc = (u32*)*assoc) {
        if (*(s16*)(assoc + 0xC) == 6) {
            found = true;
            assoc[9] = 0x3F800000;
            assoc[4] = 0x3F800000;
            break;
        }
    }
    if (!found) {
        FUN_00215928(ped, *(void**)(ped + 0x50), 0, 6);
    }
    *(u64*)(ped + 0x1D0) = (*(u64*)(ped + 0x1D0) & 0xC7FFFFFFFFFFFFFFULL) | 0x2000000000000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201dc0);
#endif

// 0x00201ef0
#ifdef NON_MATCHING
void FUN_00201ef0(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x3A || state == 0x39) {
        return;
    }
    if (state != 1 && state != 0x15 && state != 9) {
        if (state == 0x16) {
            FUN_001d0820(ped);
        }
        FUN_00219340(ped, 1);
        FUN_001ef918(ped, 1);
        FUN_002190c0(ped, 0);
    }
    if (*(s32*)(ped + 0x8CC) == 0) {
        s32 rnd = (s32)((u64)(FUN_00443bc8(FUN_00408058(), 2000) << 1) >> 0x20);
        *(u32*)(ped + 0x8D0) = D_004CD104 + rnd + 2000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201ef0);
#endif

// 0x00201fd0
#ifdef NON_MATCHING
void FUN_00201fd0(u8* ped) {
    if ((*(u64*)(ped + 0x1D0) & 0x8000000000000ULL) != 0) {
        *(u64*)(ped + 0x1D0) &= ~0x8000000000000ULL;
        f32 h = *(f32*)(ped + 0x8E0) + 3.1415927f;
        *(f32*)(ped + 0x8E4) = h;
        *(f32*)(ped + 0x8E0) = h;
    }
    u8* veh = *(u8**)(ped + 0x480);
    if (veh != NULL && *(u8*)(veh + 0x234) != 0) {
        u16 door = *(u16*)(ped + 0x8F2);
        if (door != 0) {
            u8 mask = 0;
            if (door == 9) mask = 8;
            else if (door == 10) mask = 1;
            else if (door == 0xB) mask = 2;
            else if (door == 8) mask = 4;
            if ((*(u8*)(veh + 0x234) & mask) != 0 && *(s32*)(ped + 0x8A4) != 8) {
                f32 pos[3];
                FUN_00303800(pos, veh, door, ped);
                f32 dx = *(f32*)(ped + 0x30) - pos[0];
                f32 dy = *(f32*)(ped + 0x34) - pos[1];
                f32 dz = *(f32*)(ped + 0x38) - pos[2];
                if (dx * dx + dy * dy + dz * dz < 0.25f) {
                    FUN_001ef918(ped, 2);
                    return;
                }
            }
        }
    }
    if (*(s32*)(ped + 0x8D4) != 1 && FUN_0020c310(ped) == 0) {
        FUN_001ef918(ped, 1);
    }
    *(u32*)(ped + 0x798) = 0;
    *(u32*)(ped + 0x794) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201fd0);
#endif

// 0x002021b8
#ifdef NON_MATCHING
void FUN_002021b8(u8* ped) {
    *(u32*)(ped + 0x798) = 0;
    *(u32*)(ped + 0x794) = 0;
    if (*(u32*)(ped + 0x6C0) < D_004CD104) {
        FUN_00392f10(ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002021b8);
#endif

// 0x00202208
#ifdef NON_MATCHING
void FUN_00202208(u8* ped) {
    if (*(s32*)(ped + 0x858) == 0 && FUN_001fd9e0(ped) != 0) {
        s32 state = *(s32*)(ped + 0x8C4);
        if (state != 0x3A && state != 0x39 && state != 0x44 &&
            ((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
            FUN_001f0e48(ped);
            FUN_001f13d0(ped);
            FUN_00392e68(ped);
            FUN_00219340(ped, 0x44);
            u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8E);
            if (assoc == NULL) {
                FUN_00215868(4.0f, ped, *(void**)(ped + 0x50), 0, 0x8E);
            } else {
                *(f32*)(assoc + 0x24) = 4.0f;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202208);
#endif

// 0x002022f0
#ifdef NON_MATCHING
void FUN_002022f0(u8* ped, s32 time, s32 animId, s8 force) {
    u8* assoc = NULL;
    if (*(s32*)(ped + 0x858) != 0) {
        return;
    }
    if (FUN_001fd9e0(ped) == 0) {
        if (force == 0) {
            return;
        }
        if (*(s32*)(ped + 0x8C4) == 0x39 || *(s32*)(ped + 0x8C4) == 0x3A) {
            return;
        }
    }
    FUN_001f0e48(ped);
    FUN_001f13d0(ped);
    FUN_00392e68(ped);
    FUN_00219340(ped, 0x2D);
    if (animId == 0xAD) {
        if (FUN_0020c310(ped) != 0) {
            assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x82);
            if (assoc == NULL) {
                assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x83);
            }
        }
    } else {
        assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), animId);
        if (assoc == NULL) {
            if (animId == 0x1E) {
                if (FUN_002159a8(ped, *(void**)(ped + 0x50), 0x113) != NULL) {
                    animId = 0x1C;
                }
            }
            assoc = (u8*)FUN_00215868(8.0f, ped, *(void**)(ped + 0x50), 0, animId);
        } else {
            FUN_0018eb70(0.0f, assoc);
            *(f32*)(assoc + 0x10) = 0.0f;
            *(f32*)(assoc + 0x24) = 8.0f;
            *(u32*)(assoc + 8) |= 1;
        }
        if (animId == 0x79) {
            FUN_0018eb70(0.4f, assoc);
        }
    }
    if (time == -1) {
        *(u32*)(ped + 0x6C4) = 0xFFFFFFFF;
    } else if (FUN_0020c310(ped) == 0) {
        if (assoc != NULL) {
            u32 seed = (u32)((*(u64*)(ped + 0x48) >> 0x36) & 0xFF) + D_004CD124;
            *(s32*)(ped + 0x6C4) = (s32)((f32)D_004CD104 + *(f32*)(*(u8**)(assoc + 0x20) + 0x20) * 1000.0f + (f32)time + (f32)(seed % 1000));
        } else {
            u32 seed = (u32)((*(u64*)(ped + 0x48) >> 0x36) & 0xFF) + D_004CD124;
            *(u32*)(ped + 0x6C4) = D_004CD104 + time + 1000 + (seed % 1000);
        }
    } else if (assoc != NULL) {
        if (*(s16*)(assoc + 0x30) == 0x82 || *(s16*)(assoc + 0x30) == 0x83) {
            *(s32*)(ped + 0x6C4) = (s32)((((f32)D_004CD104 + *(f32*)(*(u8**)(assoc + 0x20) + 0x20) * 1000.0f) - *(f32*)(assoc + 0x28) * 1000.0f) + 100.0f);
        } else {
            *(s32*)(ped + 0x6C4) = (s32)((f32)D_004CD104 + *(f32*)(*(u8**)(assoc + 0x20) + 0x20) * 1000.0f + 500.0f);
        }
    } else {
        u32 seed = (u32)((*(u64*)(ped + 0x48) >> 0x36) & 0xFF) + D_004CD124;
        *(u32*)(ped + 0x6C4) = D_004CD104 + time + 1000 + (seed % 1000);
    }
    *(u64*)(ped + 0x1D0) |= 0x1000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002022f0);
#endif

// 0x002026f0
#ifdef NON_MATCHING
void FUN_002026f0(u8* ped) {
    bool isDying = (*(s32*)(ped + 0x8C4) == 0x3A || *(s32*)(ped + 0x8C4) == 0x39);
    u64 stop = ((*(u64*)(ped + 0xE8) >> 0x28) & 1) ^ 1;
    if (isDying) {
        stop = 1;
    }
    if (FUN_002159a8(ped, *(void**)(ped + 0x50), 0x98) != NULL) {
        stop = 1;
    }
    u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8E);
    if (stop == 0) {
        if (assoc == NULL) {
            FUN_00215868(4.0f, ped, *(void**)(ped + 0x50), 0, 0x8E);
        } else {
            *(f32*)(assoc + 0x24) = 4.0f;
        }
    } else if (assoc != NULL) {
        *(f32*)(assoc + 0x24) = -1000.0f;
    }
    FUN_001d7940(D_004CD110 * 3.0f, ped, 0, 0x2E, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002026f0);
#endif

// 0x00202808
#ifdef NON_MATCHING
void FUN_00202808(u8* ped) {
    if (*(u32*)(ped + 0x6C4) != 0xFFFFFFFF &&
        ((*(u64*)(ped + 0x1C8) & 1) != 0 || ((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) &&
        *(u32*)(ped + 0x6C4) < D_004CD104) {
        FUN_00203240(ped);
    }
    if (FUN_0020c310(ped) != 0) {
        if ((*(u64*)(ped + 0x1D0) & 0x40000000001ULL) == 0) {
            return;
        }
        if ((*(u64*)(ped + 0x1C8) & 1) == 0) {
            u8* assoc = (u8*)FUN_00178828(*(void**)(ped + 0x50), 0x10);
            if (assoc == NULL || (*(s16*)(assoc + 0x30) != 0x8F && *(s16*)(assoc + 0x30) != 0x90)) {
                assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8F);
            }
            if (assoc == NULL) {
                assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x90);
                if (assoc == NULL) {
                    return;
                }
            }
            if (*(f32*)(assoc + 0x10) > 0.3f && *(f32*)(assoc + 0x24) >= 0.0f &&
                *(f32*)(assoc + 0x28) > 0.667f && *(f32*)(assoc + 0x28) - *(f32*)(assoc + 0xC) <= 0.667f) {
                FUN_0018eb70(0.0f, assoc);
                *(u32*)(assoc + 8) |= 1;
            }
            return;
        }
    }
    if ((*(u64*)(ped + 0x1D0) & 0x40000000001ULL) == 0 || (*(u64*)(ped + 0x1C8) & 1) == 0) {
        return;
    }
    u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8F);
    if (assoc == NULL) {
        assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x90);
        if (assoc == NULL) {
            assoc = (u8*)FUN_00178828(*(void**)(ped + 0x50), 0x10);
            if (assoc != NULL && (*(u32*)(assoc + 8) & 1) == 0) {
                *(u64*)(ped + 0x1D0) &= ~0x40000000001ULL;
            }
            return;
        }
    }
    *(u64*)(ped + 0x1D0) &= ~0x40000000001ULL;
    *(f32*)(assoc + 0x2C) = 3.0f;
    if (FUN_0020c310(ped) != 0) {
        FUN_00174a90(ped, 0x69);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202808);
#endif

// 0x00202ad0
#ifdef NON_MATCHING
bool FUN_00202ad0(u8* ped) {
    f32 pos[4];
    u8 colPoint[64];
    f32 pos2[4];
    u8 hitEnt[16];
    pos[0] = *(f32*)(ped + 0x30);
    pos[1] = *(f32*)(ped + 0x34);
    pos[2] = *(f32*)(ped + 0x38);
    pos[3] = *(f32*)(ped + 0x3C);
    if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
        return false;
    }
    if (FUN_00219d50(ped) != 0 || *(s32*)(ped + 0x514) != 0) {
        return false;
    }
    if (FUN_001921a0(pos[2] - 1.54f, pos, colPoint, hitEnt, 1, 1, 0, 1, 0) != 0) {
        return false;
    }
    if (*(s32*)(ped + 0x8C4) == 0x2B || *(s32*)(ped + 0x8C4) == 0x2C) {
        return true;
    }
    pos2[0] = pos[0];
    pos2[1] = pos[1];
    pos2[2] = pos[2] - 1.04f;
    pos2[3] = pos[3];
    return FUN_00197908(0.15f, pos2, ped, 1, 1, 0, 0, 0, 0) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202ad0);
#endif

// 0x00202c68
void FUN_00202c68(u8* ped) {
    if ((*(u64*)(ped + 0x1C8) & 0x1000) == 0) {
        *(f32*)(ped + 0x1C4) = 0.0f;
        *(u64*)(ped + 0x1C8) |= 0x1000ULL;
        if (FUN_00202d28(ped) == 0) {
            if (D_0048F048 == NULL) {
                FUN_0046fe00();
            }
            u8* anim = FUN_00224f98(D_0048F048, 0, 0x8C);
            *(u32*)(anim + 8) = 0x16;
            FUN_00215868(4.0f, ped, *(void**)(ped + 0x50), 0, 0x8C);
        }
        if (*(s32*)(ped + 0x8C4) == 0x10) {
            FUN_001d1930(ped);
            FUN_001d0820(ped);
        }
    }
}

// 0x00202d28
#ifdef NON_MATCHING
s32 FUN_00202d28(u8* ped) {
    u32* assoc = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        if ((assoc[2] & 0x4000) != 0) {
            return 1;
        }
        assoc = (u32*)*assoc;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202d28);
#endif

// 0x00202d78
#ifdef NON_MATCHING
void FUN_00202d78(u8* ped) {
    f32 pos[3];
    f32 colPoint[16];
    u8 hitEnt[16];
    pos[0] = *(f32*)(ped + 0x30);
    pos[1] = *(f32*)(ped + 0x34);
    pos[2] = *(f32*)(ped + 0x38);
    if (*(f32*)(ped + 0x148) < 0.0f && (*(u64*)(ped + 0x1C8) & 0x20000000) == 0 &&
        *(s32*)(ped + 0x8C4) != 0x39 && *(s32*)(ped + 0x8C4) != 0x3A) {
        *(f32*)(ped + 0x1C4) += *(f32*)(ped + 0x108);
        if (FUN_001921a0(pos[2] - 4.04f, pos, colPoint, hitEnt, 1, 1, 0, 1, 0) == 0) {
            if (*(s32*)(ped + 0x8C4) != 0x29) {
                if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
                    if (*(f32*)(ped + 0x1C4) > 10.0f) {
                        u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8E);
                        if (assoc == NULL) {
                            if (FUN_00202d28(ped) == 0) {
                                if (D_0048F048 == NULL) {
                                    FUN_0046fe00();
                                }
                                u8* anim = FUN_00224f98(D_0048F048, 0, 0x8E);
                                *(u32*)(anim + 8) = 0x56;
                                FUN_00215868(4.0f, ped, *(void**)(ped + 0x50), 0, 0x8E);
                            }
                        } else if (*(f32*)(assoc + 0x10) >= 1.0f) {
                            *(f32*)(ped + 0x1C4) = 11.0f;
                        }
                    }
                } else {
                    FUN_00202f98(ped);
                }
            }
        } else if (*(f32*)(ped + 0x38) - colPoint[2] < 1.3f ||
                   (*(u64*)(ped + 0x1C8) & 1) != 0 ||
                   ((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
            FUN_00202f98(ped);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202d78);
#endif

// 0x00202f98
#ifdef NON_MATCHING
void FUN_00202f98(u8* ped) {
    if (*(s32*)(ped + 0x8C4) == 0x39 || *(s32*)(ped + 0x8C4) == 0x3A) {
        return;
    }
    void* assoc = NULL;
    if (FUN_00202d28(ped) == 0) {
        void* hit = FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8B);
        if (hit != NULL && *(s32*)(ped + 0x8C4) == 0x44) {
            return;
        }
        FUN_001786f8(-1000.0f, *(void**)(ped + 0x50), 0x10, 0x40000);
        if (*(f32*)(ped + 0x1C4) >= 11.0f) {
            if (D_0048F048 == NULL) {
                FUN_0046fe00();
            }
            u8* anim = FUN_00224f98(D_0048F048, 0, 0x8B);
            *(u32*)(anim + 8) = 0x54;
            if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
                assoc = FUN_00215928(ped, *(void**)(ped + 0x50), 0, 0x8B);
            } else {
                FUN_00347d20(0.0f, 0.0f, -25.0f, ped);
            }
            if (FUN_0020c310(ped) != 0) {
                FUN_00174a90(ped, 0x69);
                FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x23);
            }
        } else if (hit == NULL && !(*(s32*)(ped + 0x550) == 6 && (*(u64*)(ped + 0x1D0) & 1) != 0)) {
            if ((*(u64*)(ped + 0xE8) & 0x10000000000ULL) == 0) {
                assoc = FUN_00215928(ped, *(void**)(ped + 0x50), 0, 0x8D);
                FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x23);
            }
        } else {
            assoc = FUN_00215928(ped, *(void**)(ped + 0x50), 0, 0x8D);
            FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x24);
            if (FUN_0020c310(ped) != 0) {
                FUN_00174a90(ped, 0x69);
            }
            if (*(s32*)(ped + 0x550) == 6 && (*(u64*)(ped + 0x1D0) & 1) != 0) {
                *(u64*)(ped + 0x1D0) &= ~1ULL;
            }
        }
    }
    *(f32*)(ped + 0x1C4) = 0.0f;
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~0x1000ULL) | 0x2000ULL;
    if (assoc == NULL) {
        FUN_001fddb0(NULL, ped);
    } else {
        FUN_0018ece8(assoc, (void*)FUN_001fddb0, ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202f98);
#endif

// 0x00203240
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203240);

// 0x002038b0
#ifdef NON_MATCHING
void FUN_002038b0(u8* ped) {
    u8* target = (u8*)FUN_00218990(ped);
    if (target == NULL || (*(u64*)(target + 0x48) & 0xE) != 6) {
        FUN_00201ef0(ped);
    } else {
        if ((u32)(*(s32*)(ped + 0x6D0) - 2000) < D_004CD104) {
            FUN_00206568(ped, FUN_00408058() & 7);
            FUN_00205c20(ped, FUN_00218990(ped), 20000);
        } else {
            u8* t = (u8*)FUN_00218990(ped);
            f32 dx = *(f32*)(t + 0x30) - *(f32*)(ped + 0x30);
            f32 dy = *(f32*)(t + 0x34) - *(f32*)(ped + 0x34);
            f32 dz = *(f32*)(t + 0x38) - *(f32*)(ped + 0x38);
            if (sqrtf(dx * dx + dy * dy + dz * dz) > 3.0f) {
                *(s16*)(ped + 0x78C) = 0x32;
            }
            FUN_00174a90(ped, 0x79);
            FUN_00174a90(FUN_00218990(ped), 0x7B);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002038b0);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00203A00);

// 0x00203a08
void FUN_00203a08(u8* ped, void* target) {
    if (FUN_001fd9e0(ped) != 0) {
        FUN_00392e68(ped);
        FUN_00219340(ped, 2);
        FUN_001f0d68(ped, target, 0, 0, 0);
    }
}

// 0x00203a70
void FUN_00203a70(u8* ped, s32 time) {
    if (*(u32*)(ped + 0x6C8) < D_004CD104) {
        *(u32*)(ped + 0x6C8) = D_004CD104 + time;
    }
}

// 0x00203a98
#ifdef NON_MATCHING
void FUN_00203a98(u8* ped, s32 time) {
    u32 maxWait = *(u32*)(ped + 0x4F4);
    if (maxWait == 0) {
        if (D_004CD104 <= *(u32*)(ped + 0x6D0)) {
            return;
        }
        s32 next = *(u32*)(ped + 0x6D4) + time;
        if (*(u32*)(ped + 0x6D4) <= D_004CD104) {
            next = D_004CD104 + time;
        }
        *(s32*)(ped + 0x6D0) = next;
    } else {
        s32 minWait = *(s32*)(ped + 0x4F4);
        s32 r = (s32)((u64)(FUN_00443bc8(FUN_00408058(), (s32)((f32)maxWait * 1.5f) - minWait) << 1) >> 0x20);
        s32 wait = minWait + r;
        if (D_004CD104 <= *(u32*)(ped + 0x6D0)) {
            return;
        }
        s32 next = *(u32*)(ped + 0x6D4) + wait;
        if (*(u32*)(ped + 0x6D4) <= D_004CD104) {
            next = D_004CD104 + wait;
        }
        *(s32*)(ped + 0x6D0) = next;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203a98);
#endif

// 0x00203ba0
#ifdef NON_MATCHING
void FUN_00203ba0(u8* ped, u32 time) {
    u32 maxWait = *(u32*)(ped + 0x4F0);
    if (maxWait == 0) {
        if (D_004CD104 <= *(u32*)(ped + 0x6D4)) {
            return;
        }
        if ((*(u64*)(ped + 0x1C8) & 0x100000000000ULL) != 0) {
            time = FUN_0030c984((f32)time * 1.5f);
        }
        *(u32*)(ped + 0x6D4) = D_004CD104 + time;
    } else {
        s32 minWait = *(s32*)(ped + 0x4F0);
        s32 r = (s32)((u64)(FUN_00443bc8(FUN_00408058(), (s32)((f32)maxWait * 1.5f) - minWait) << 1) >> 0x20);
        if (D_004CD104 <= *(u32*)(ped + 0x6D4)) {
            return;
        }
        *(u32*)(ped + 0x6D4) = D_004CD104 + minWait + r;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203ba0);
#endif

// 0x00203ce8
void FUN_00203ce8(u8* ped) {
    FUN_00392f10(ped);
    FUN_001f0e48(ped);
}

// 0x00203d18
#ifdef NON_MATCHING
bool FUN_00203d18(f32 rate, u8* ped, f32* pos, s32 force) {
    if (*(s32*)(ped + 0x6B4) != 0 || force != 0) {
        *(f32*)(ped + 0x6B8) = FUN_0044a648(*(f32*)(ped + 0x30) - pos[0], pos[1] - *(f32*)(ped + 0x34));
    }
    f32 target = FUN_00369178(*(f32*)(ped + 0x6B8));
    f32 cur = *(f32*)(ped + 0x8E0);
    if (cur + 3.1415927f < target) {
        target -= 6.2831855f;
    } else if (target < cur - 3.1415927f) {
        target += 6.2831855f;
    }
    bool diff = fabsf(cur - target) > 0.05f;
    *(f32*)(ped + 0x8E4) = target;
    if (diff) {
        cur -= (cur - target) / rate;
    }
    *(f32*)(ped + 0x6B8) = target;
    *(f32*)(ped + 0x8E0) = cur;
    return !diff;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203d18);
#endif

// 0x00203e30
bool FUN_00203e30(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state == 0x11) {
        return false;
    }
    f32 rate = 5.0f;
    if (state == 0x16 || state == 0x10) {
        rate = 1.0f;
    }
    return FUN_00203d18(rate, ped, (f32*)(*(u8**)(ped + 0x6B4) + 0x30), 0);
}

// 0x00203e90
#ifdef NON_MATCHING
void FUN_00203e90(s32 obj, u8* ped, f32* pos) {
    f32 p1[4];
    f32 p2[4];
    if (FUN_001fd9e0(ped) == 0) {
        return;
    }
    void* info = (*(void* (**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
    s32 idx = (*(s32 (**)(void*))(*(u8**)((u8*)info + 0x28) + 8))(info);
    if (((*(u64*)(*(s32*)(D_00481960 + 8) + idx * 0x40 + 0x28) >> 0x22) & 1) != 0) {
        return;
    }
    bool same = false;
    if (*(s32*)(ped + 0x8C4) == 6) {
        FUN_002189e0(p1, ped);
        if (p1[0] == pos[0]) {
            FUN_002189e0(p2, ped);
            if (p2[1] == pos[1]) {
                same = true;
            }
        }
    }
    if (!same && *(s32*)(ped + 0x8C4) != 0xB) {
        if (FUN_001f1698(ped) == 0) {
            FUN_001d0820(ped);
        }
        if (*(s32*)(ped + 0x8C4) != 6) {
            FUN_00392e68(ped);
        }
        void* winfo = (*(void* (**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
        (*(void (**)(void*, u8*, s32, s32))(*(u8**)((u8*)winfo + 0x28) + 0x18))(winfo, ped, 0, 1);
        FUN_00219340(ped, 6);
        *(u16*)(ped + 0x38A) = 0;
        *(u16*)(ped + 0x388) = 0;
        if ((*(u64*)(ped + 0x1C8) & 0x2000000000ULL) != 0) {
            FUN_002097b8(ped);
        }
        FUN_00218400(obj, ped);
        FUN_00218500(ped, pos);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203e90);
#endif

// 0x00204038
#ifdef NON_MATCHING
void FUN_00204038(s32 obj, u8* ped, void* target) {
    if (FUN_001fd9e0(ped) == 0) {
        return;
    }
    void* info = (*(void* (**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
    s32 idx = (*(s32 (**)(void*))(*(u8**)((u8*)info + 0x28) + 8))(info);
    if (((*(u64*)(*(s32*)(D_00481960 + 8) + idx * 0x40 + 0x28) >> 0x22) & 1) != 0) {
        return;
    }
    if (*(s32*)(ped + 0x8C4) == 7 && FUN_00218990(ped) == target) {
        return;
    }
    if (*(s32*)(ped + 0x8C4) != 0xB && target != NULL) {
        if (*(s32*)(ped + 0x8C4) != 7) {
            FUN_00392e68(ped);
        }
        void* winfo = (*(void* (**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
        (*(void (**)(void*, u8*, s32, s32))(*(u8**)((u8*)winfo + 0x28) + 0x18))(winfo, ped, 0, 0);
        if ((*(u64*)(ped + 0x1C8) & 0x2000000000ULL) != 0) {
            FUN_002097b8(ped);
        }
        *(u16*)(ped + 0x38A) = 0;
        *(u16*)(ped + 0x388) = 0;
        FUN_00219340(ped, 7);
        FUN_00218400(obj, ped);
        FUN_00218478(ped, target);
        FUN_001ef918(ped, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204038);
#endif

// 0x002041a0
#ifdef NON_MATCHING
bool FUN_002041a0(u8* ped, u8* target) {
    if (*(s32*)(ped + 0x8C4) == 0x11 ||
        (*(u64*)(ped + 0x1C8) & 0x20000000000ULL) != 0 ||
        ((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
        return false;
    }
    f32 dx, dy, dz;
    if (target == NULL) {
        dx = -*(f32*)(ped + 0x10);
        dy = -*(f32*)(ped + 0x14);
        dz = -*(f32*)(ped + 0x18);
    } else {
        dx = *(f32*)(ped + 0x30) - *(f32*)(target + 0x30);
        dy = *(f32*)(ped + 0x34) - *(f32*)(target + 0x34);
        dz = 0.0f;
        f32 len2 = dx * dx + dy * dy;
        if (len2 <= 0.0f) {
            dx = 1.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            dx *= inv;
            dy *= inv;
            dz *= inv;
        }
    }
    f32 pos[3];
    pos[0] = *(f32*)(ped + 0x30) + dx * 0.6f;
    pos[1] = *(f32*)(ped + 0x34) + dy * 0.6f;
    pos[2] = *(f32*)(ped + 0x38) + dz * 0.6f;
    return FUN_00197908(0.25f, pos, ped, 1, 1, 1, 1, 0, 0) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002041a0);
#endif

// 0x002043b8
#ifdef NON_MATCHING
void FUN_002043b8(s32 obj, u8* ped, void* target) {
    if (FUN_001fd9e0(ped) == 0) {
        return;
    }
    void* info = (*(void* (**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
    s32 idx = (*(s32 (**)(void*))(*(u8**)((u8*)info + 0x28) + 8))(info);
    if (((*(u64*)(*(s32*)(D_00481960 + 8) + idx * 0x40 + 0x28) >> 0x22) & 1) == 0 &&
        (*(s32*)(ped + 0x8C4) != 0x27 || FUN_00218990(ped) != target) &&
        target != NULL) {
        void* winfo = (*(void* (**)(u8*))(*(u8**)(ped + 0x5C) + 0x70))(ped);
        (*(void (**)(void*, u8*, s32, s32))(*(u8**)((u8*)winfo + 0x28) + 0x18))(winfo, ped, 0, 0);
        FUN_00219340(ped, 0x27);
        FUN_00218400(obj, ped);
        FUN_00218478(ped, target);
        FUN_001ef918(ped, 6);
        (*(void (**)(u8*, s32))(*(u8**)(ped + 0x5C) + 0x80))(ped, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002043b8);
#endif

// 0x002044e0
#ifdef NON_MATCHING
s32 FUN_002044e0(u8* ped) {
    f32 maxDist = *(f32*)(ped + 0x810);
    u8* target = (u8*)FUN_00218990(ped);
    if (target != NULL) {
        f32 dx = *(f32*)(target + 0x30) - *(f32*)(ped + 0x30);
        f32 dy = *(f32*)(target + 0x34) - *(f32*)(ped + 0x34);
        f32 dz = *(f32*)(target + 0x38) - *(f32*)(ped + 0x38);
        if (dx * dx + dy * dy + dz * dz <= maxDist * maxDist && FUN_002041a0(ped, target) != 0) {
            FUN_001ef918(ped, 6);
            (*(void (**)(u8*, s32))(*(u8**)(ped + 0x5C) + 0x80))(ped, 0);
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002044e0);
#endif

// 0x002045b0
void FUN_002045b0(u8* ped) {
    FUN_001ef918(ped, 1);
    (*(void (**)(u8*, s32))(*(u8**)(ped + 0x5C) + 0x80))(ped, 0);
}

// 0x002045f0
#ifdef NON_MATCHING
void FUN_002045f0(u8* ped) {
    FUN_00201ef0(ped);
    *(u8*)(ped + 0x790) = 0;
    *(u16*)(ped + 0x38A) = 0;
    *(u16*)(ped + 0x388) = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002045f0);
#endif

// 0x00204620
void FUN_00204620(f32 dist, u8* ped, s32* moveState) {
    if (D_0048A638 != 0 && FUN_0017b800(ped + 0x360) == 0) {
        f32 lookDist = FUN_0017bb18(ped + 0x360);
        if (dist < lookDist) {
            if (*moveState >= 2) {
                *moveState = 1;
            }
        } else if (dist < lookDist + lookDist) {
            if (*moveState >= 3) {
                *moveState = 2;
            }
        }
    }
}

// 0x002046d0
#ifdef NON_MATCHING
s32 FUN_002046d0(u8* ped, f32* pos1, f32* pos2) {
    f32 angle = 0.0f;
    f32 dx = pos2[0] - pos1[0];
    f32 dy = pos2[1] - pos1[1];
    if (-dx != 0.0f || dy != 0.0f) {
        angle = FUN_0044a648(-dx, dy);
    }
    f32 norm = ((angle - 0.3926991f) + 3.1415927f) * 0.15915494f;
    if (norm < 0.0f) {
        norm += 1.0f;
    }
    s32 dir = (s32)(norm * 7.999999f) + 5;
    return dir % 8;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002046d0);
#endif

// 0x002047d0
#ifdef NON_MATCHING
void FUN_002047d0(u8* ped, f32* pos) {
    u64 dir = FUN_002046d0(ped, (f32*)(ped + 0x30), pos);
    *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & 0xFFFFFFE3FFFFFFFFULL) | ((dir & 7) << 0x22);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002047d0);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00204828);

// 0x00204830
#ifdef NON_MATCHING
s32 FUN_00204830(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state != 0x3A && state != 0x39 && FUN_00219d50(ped) == 0) {
        if ((*(s32*)(ped + 0x8F4) == 1 && D_00486DCC != 0) ||
            (*(s32*)(ped + 0x8F4) == 2 && (FUN_0020c310(ped) != 0 || (*(u64*)(ped + 0x1C8) & 0x100000000ULL) != 0))) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204830);
#endif

// 0x002048f0
#ifdef NON_MATCHING
bool FUN_002048f0(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state != 0x3A && state != 0x39 && FUN_00219d50(ped) == 0) {
        return (*(u64*)(ped + 0x1C8) & 0x200000000ULL) != 0;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_002048f0);
#endif

// 0x00204970
#ifdef NON_MATCHING
s32 FUN_00204970(u8* ped) {
    s32 state = *(s32*)(ped + 0x8C4);
    if (state != 0x3A && state != 0x39 && FUN_00219d50(ped) == 0) {
        if ((*(u64*)(ped + 0x1C8) & 0x80000000ULL) != 0 || D_00486DD0 != 0) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204970);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00204A08);

// 0x00204a10
#ifdef NON_MATCHING
void FUN_00204a10(u8* ped) {
    f32 pos[4];
    f32 targetPos[4];
    if (*(s32*)(ped + 0x8C4) == 0xB) {
        return;
    }
    if (!(*(s32*)(ped + 0x550) == 10 && *(s32*)(ped + 0x8F4) == 1)) {
        if (*(s32*)(ped + 0x8F4) != 2 && *(s32*)(ped + 0x550) != 10) {
            return;
        }
        if ((*(u64*)(ped + 0x1D8) & 0x20000000000ULL) == 0) {
            return;
        }
    }
    if (FUN_00218f98(ped) != 0) {
        FUN_002189e0(pos, ped);
        f32 dx = pos[0] - *(f32*)(ped + 0x30);
        f32 dy = pos[1] - *(f32*)(ped + 0x34);
        f32 r = (f32)*(s8*)(ped + 0x793);
        if (dx * dx + dy * dy >= r * r && FUN_002188e8(ped) < D_004CD104) {
            pos[0] = *(f32*)(ped + 0x30);
            pos[1] = *(f32*)(ped + 0x34);
            pos[2] = *(f32*)(ped + 0x38);
            pos[3] = *(f32*)(ped + 0x3C);
            FUN_002189e0(targetPos, ped);
            FUN_00266e80(100.0f, D_00487490, 1, pos, -1, targetPos, ped + 0x38C, ped + 0x388, 8);
            *(u16*)(ped + 0x38A) = 0;
            if (*(s16*)(ped + 0x388) < 1) {
                FUN_002188e0(ped, (s32)((f32)D_004CD104 + 8000.0f));
            } else {
                FUN_002188e0(ped, D_004CD104);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204a10);
#endif

// 0x00204c40
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204c40);

}
