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
    void FUN_001ef918(void* ped, ...);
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
    void* FUN_0024a430(...);
    void* FUN_00215928(void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_00214a90(void* ped, s32 a, s32 b);
    void FUN_00300b88(void* ped);
    void FUN_001f4a70(void* ped);
    s32 FUN_00219d50(...);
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
    s32 FUN_0018fc88(void* pos1, void* pos2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    void FUN_0027a2a8(void* ped);
    void FUN_002195d8(void* ped, s32 unk);
    s32 FUN_0020c320(void* ped);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_00219078(void* ped, void* target);
    s32 FUN_00255da8(...);
    void FUN_003bc778(void* ped);
    void FUN_003bb3d8(void* ped, s32 time);
    s32 FUN_00219cc0(void* ped);
    void FUN_001eff60(void* ped);
    void FUN_00219418(void* ped, s32 a);
    void FUN_002fcc80(void* out, void* veh, s32 door);
    void FUN_003e8f50(...);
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
    void FUN_00218ff0(...);
    s32 FUN_0021a158(void* ped, void* player);
    void* FUN_00206fd0(void* ped);
    void FUN_004727f0(...);
    void FUN_003cf618(...);
    void FUN_001e3498(...);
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
    s32 FUN_001c9f50(void* unk, void* ped);
    void FUN_003cf9d8(void* unk, s32 a);
    s32 FUN_00218758(void* ped);
    s32 FUN_001908c0(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4, ...);
    void FUN_001ef928(void* ped, s32 a);
    void FUN_00237ff8(void* ped, s32 a, ...);
    void FUN_001fdba0(void* assoc, void* data);
    void FUN_00306680(void* assoc, void* data);
    void FUN_00306010(void* assoc, void* data);
    void FUN_001ffd88(u8* ped);
    void FUN_002004b8(u8* ped);
    void FUN_002005c8(u8* ped);
    void FUN_00201fd0(u8* ped);
    void FUN_002021b8(u8* ped);
    void FUN_002022f0(u8* ped, s32 time, s32 animId, s8 force);
    void FUN_002026f0(u8* ped);
    void FUN_00202808(u8* ped);
    bool FUN_00202ad0(u8* ped);
    void FUN_00202c68(u8* ped);
    void FUN_00202d78(u8* ped);
    bool FUN_00203e30(u8* ped);
    s32 FUN_002044e0(u8* ped);
    void FUN_002045b0(u8* ped);
    void FUN_002045f0(u8* ped);
    void FUN_00204620(f32 dist, u8* ped, s32* moveState);
    void FUN_002047d0(u8* ped, f32* pos);
    s32 FUN_00204830(u8* ped);
    bool FUN_002048f0(u8* ped);
    s32 FUN_00204970(u8* ped);
    void FUN_00204a10(u8* ped);
    void FUN_001fa480(f32 size, u8* colPoint, f32* pos, s32 count);
    void FUN_001fa600(f32 size, u8* colPoint, f32* pos, s32 count);
    void* FUN_001fa740(u8* ped, void* outPos, s32 boneIdx);
    void FUN_001fa930(u8* ped);
    u32 FUN_001fbbf0(u8* ped, f32* dir);
    void FUN_001fbc10(u8* ped, void* ent);
    void FUN_001fbcb0(u8* ped, u8* ent);
    s32 FUN_001fdae0(u8* ped);
    void FUN_001fde18(u8* assoc, u8* ped);
    void FUN_00203240(u8* ped);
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
#ifdef NON_MATCHING
void FUN_001f4bf0(u8* ped) {
    bool bVar1 = false;
    bool bVar12;
    FUN_001566e0(*(void**)(ped + 0x50));
    *(u64*)(ped + 0x1D8) &= ~0x8000ULL;
    if (FUN_0020c310(ped) == 0) {
        bVar1 = *(s32*)(ped + 0x8C4) != 0x37;
    }
    u32 uStack_170 = 0, uStack_16c = 0, uStack_168 = 0, uStack_164 = 0, uStack_160 = 0;
    if (*(s32*)(ped + 0x8AC) != 0 && *(u32*)(ped + 0x8A8) < D_004CD104 && *(s32*)(ped + 0x8C4) == 1) {
        *(s32*)(ped + 0x8AC) = 0;
        *(u64*)(ped + 0x130) |= 1ULL;
    }
    if (((((u32)(*(u64*)(ped + 0x48) >> 0x36)) + D_004CD124) & 0x1F) == 0) {
        FUN_0036d5e8(ped);
    }
    s32 iVar4 = FUN_0036ed68(*(void**)(ped + 0x50));
    s32 iVar13;
    if (*(s64*)(ped + 0x1C8) < 0) {
        iVar13 = iVar4 - 8;
        FUN_00219c00(ped);
        if (iVar13 < 0) {
            iVar13 = 0;
            (*(void (**)(u8*))(*(s32*)(ped + 0x5C) + 0x54))(ped);
        }
    } else {
        iVar13 = iVar4;
        if (iVar4 < 0xFF) {
            iVar13 = iVar4 + 0x10;
            if (iVar13 > 0xFF) iVar13 = 0xFF;
        }
    }
    FUN_0036ed60(*(void**)(ped + 0x50), iVar13);
    *(u64*)(ped + 0x1C8) &= ~0x800000ULL;
    *(u64*)(ped + 0x1D0) &= ~0x400000000000ULL;
    FUN_001eeeb8(ped);
    FUN_001f3390(ped);
    if (*(s32*)(ped + 0x8C4) == 0x41) {
        FUN_00174858(ped);
        return;
    }
    FUN_002197b0(ped);
    void* uVar8 = (*(void* (**)(u8*))(*(s32*)(ped + 0x5C) + 0x78))(ped);
    (*(void (**)(void*))(*(s32*)uVar8 + 0x18))(uVar8);
    if (bVar1) {
        u8* pfVar14 = ped + 0x7E0;
        FUN_003cd5c0(pfVar14, ped, &uStack_170);
        if (FUN_00124c20(pfVar14, ped, &uStack_170) != 0) {
            *(u8*)(ped + 0x80C) = 0xFF;
        }
        FUN_003cd208(pfVar14, &uStack_170, ped);
    }
    if (*(s32*)(ped + 0x8C4) == 0x3A) {
        FUN_0014f420(ped);
        if (D_00489F80 != 0 && ((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
            f32 fVar22 = 0.0f;
            u32 uVar15 = D_004CD104 - *(u32*)(ped + 0x6E8);
            if (uVar15 >= 2000) {
                if (uVar15 < 0x1B59) {
                    fVar22 = (f32)(uVar15 - 2000) * 0.00015f;
                } else {
                    fVar22 = 0.75000006f;
                }
            }
            for (u32 uVar17 = 0; uVar17 < *(u16*)(ped + 0x77A); uVar17 = (uVar17 + 1) & 0xFFFF) {
                u8** pfVar14 = (u8**)(ped + uVar17 * 4 + 0x6F8);
                u8* fVar23 = *pfVar14;
                if (*(s32*)(fVar23 + 0x8C4) != 0x39 && *(s32*)(fVar23 + 0x8C4) != 0x3A) {
                    f32 dx = *(f32*)(fVar23 + 0x30) - *(f32*)(ped + 0x30);
                    f32 dy = *(f32*)(fVar23 + 0x34) - *(f32*)(ped + 0x34);
                    f32 dz = *(f32*)(fVar23 + 0x38) - *(f32*)(ped + 0x38);
                    if (dx * dx + dy * dy + dz * dz < fVar22 * fVar22) {
                        *(s32*)(fVar23 + 0x6E8) = 200;
                        *(u64*)(*pfVar14 + 0x1D8) = (*(u64*)(*pfVar14 + 0x1D8) & ~0x3000ULL) | 0x1000ULL;
                        if (FUN_0020c310(*pfVar14) != 0 && (*(u64*)(*pfVar14 + 0x1C8) & 0x10) == 0 &&
                            *(s32*)(*pfVar14 + 0x8C4) != 0x10 && *(s32*)(*pfVar14 + 0x8C4) != 0x11) {
                            s16 sVar3 = *(s16*)(D_006F4540 + (u32)D_006F4520 * 0x270);
                            if (sVar3 != 7 && sVar3 != 0x2E && sVar3 != 0x2F && sVar3 != 8 &&
                                sVar3 != 0x22 && sVar3 != 0x10 && sVar3 != 0x2D &&
                                FUN_00292b00(D_006F4540 + (u32)D_006F4520 * 0x270) == 0) {
                                FUN_001f0d68(*pfVar14, ped, 1, 0, 0);
                                FUN_00203a70(*pfVar14, 500);
                            }
                        }
                    }
                }
            }
            if (uVar15 > 2000) {
                f32 pos[4];
                pos[0] = *(f32*)(ped + 0x30);
                pos[1] = *(f32*)(ped + 0x34);
                pos[2] = *(f32*)(ped + 0x38);
                pos[3] = *(f32*)(ped + 0x3C);
                u32 dt = uVar15 - 2000;
                if (dt < 5000) {
                    FUN_003899b0((f32)dt * 0.00015f, 0.0f, 0.0f, (f32)dt * -0.00015f, 4.0f, 1.0f,
                                 40.0f, 0, ped + 0x11, 1, D_00489190, pos, 0xFF, 0xFF, 0, 0);
                } else if (((*(u32*)(ped + 0x6F4)) & 1) == 0) {
                    FUN_003898e8(0.75000006f, 0.0f, 0.0f, -0.75000006f, 4.0f, 1.0f, 1, D_00489190, pos,
                                 0xFF, 0xFF, 0, 0, 40000);
                    *(u64*)(ped + 0x6F0) |= 0x100000000ULL;
                }
            }
        }
        if (FUN_00174838(ped) != 0) {
            FUN_00174858(ped);
        }
        if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) {
            *(u64*)(ped + 0x1C8) &= ~3ULL;
            FUN_00348988(ped);
            return;
        }
        if (FUN_0034a220(ped) != 0) return;
        if (*(void**)(ped + 0x480) != NULL) return;
        f32 savedMat[16];
        for (s32 i = 0; i < 16; i++) savedMat[i] = *(f32*)(ped + i * 4);
        u64 uStack_f8 = 0;
        f32 fStack_100 = 0.0f;
        f32 vel[4] = {0.0f, 0.0f, *(f32*)(ped + 0x148), 0.0f};
        *(u64*)(ped + 0x48) = (*(u64*)(ped + 0x48) & 0xFFFFFFFDFFFD2DFFULL) | 0x200ULL;
        FUN_003562c0(ped, vel);
        (*(void (**)(u8*))(*(s32*)(ped + 0x5C) + 0x64))(ped);
        if (FUN_0034a220(ped) != 0) {
            for (s32 i = 0; i < 16; i++) *(f32*)(ped + i * 4) = savedMat[i];
            f32* rwMat = *(f32**)(ped + 0x40);
            if (rwMat != NULL) {
                rwMat[0] = *(f32*)(ped + 0x00); rwMat[1] = *(f32*)(ped + 0x04); rwMat[2] = *(f32*)(ped + 0x08);
                rwMat[4] = *(f32*)(ped + 0x10); rwMat[5] = *(f32*)(ped + 0x14); rwMat[6] = *(f32*)(ped + 0x18);
                rwMat[8] = *(f32*)(ped + 0x20); rwMat[9] = *(f32*)(ped + 0x24); rwMat[10] = *(f32*)(ped + 0x28);
                rwMat[12] = *(f32*)(ped + 0x30); rwMat[13] = *(f32*)(ped + 0x34); rwMat[14] = *(f32*)(ped + 0x38);
            }
        }
        *(u64*)(ped + 0x48) = (*(u64*)(ped + 0x48) & 0xFFFFFFFFFFFF3DFFULL) | 0x8000ULL;
        FUN_00348988(ped);
        if ((uStack_f8 & 1) != 0 && fStack_100 != 0.0f) {
            FUN_002c04c8();
        }
        return;
    }
    FUN_00219898(ped);
    *(u64*)(ped + 0x1C8) &= ~2ULL;
    if ((*(u32*)(ped + 0x1C8) & 1) != 0 && D_004CD140 == 0 && *(u8**)(ped + 0x514) != NULL &&
        (((*(s64*)(*(u8**)(ped + 0x514) + 0x48) << 0x11) >> 0x20) & 1) != 0) {
        *(u64*)(ped + 0x48) |= 0x20000ULL;
        return;
    }
    if (FUN_001fd9e0(ped) == 0) {
        *(u8*)(ped + 0x792) = 0;
    } else if (*(s32*)(ped + 0x8CC) == 0 && *(f32*)(ped + 0x108) < D_004CD110 * 0.01f) {
        s32 ms = *(s32*)(ped + 0x8D8);
        if (ms == 2 || ms == 4 || ms == 5) {
            if (*(u8*)(ped + 0x792) < 0x32) (*(u8*)(ped + 0x792))++;
        } else {
            *(u8*)(ped + 0x792) = 0;
        }
    } else {
        *(u8*)(ped + 0x792) = 0;
    }
    if (*(f32*)(ped + 0x4E4) <= 1.0f && *(s32*)(ped + 0x8C4) < 0x29 && (*(u64*)(ped + 0x1C8) & 0x3000) == 0) {
        FUN_0020a3b8(4.0f, 0.0f, ped, 0x10, 0);
    }
    *(u64*)(ped + 0x1D0) &= ~0x2000000020ULL;
    u64 uVar9 = *(u64*)(ped + 0x1C8);
    if ((((*(s64*)(ped + 0x48) << 0x17) >> 0x20) & 1) != 0) {
        bool hasCol = (*(void**)(ped + 0x150) != NULL && *(f32*)(ped + 0x10C) > 0.0f);
        if (!hasCol && FUN_0020c310(ped) != 0 && (((*(s64*)(ped + 0x48) << 0x12) >> 0x20) & 1) != 0) {
            hasCol = true;
        }
        if (hasCol && *(s32*)(ped + 0x8C4) != 0x39 &&
            FUN_00400370(FUN_003fe718(), ped, *(s32*)(ped + 0x53C)) == 0) {
            u8* pfVar14 = *(u8**)(ped + 0x150);
            if (*(u8*)(ped + 0x792) == 0x32 && FUN_001fd9e0(ped) != 0) {
                FUN_0020ed50(ped, 0xC, NULL, 0, 0);
                uVar9 = *(u64*)(ped + 0x1C8);
            } else if (pfVar14 != NULL) {
                u32 entType = ((*(u64*)(pfVar14 + 0x48) << 0x1F) >> 0x20) & 7;
                switch (entType) {
                case 1:
                case 4:
                case 5: {
                    u8* cm = *(u8**)(*(u32*)(*(s16*)(pfVar14 + 0x56) * 4 + (u8*)D_00486518) + 0x14);
                    if (((((*(u64*)(pfVar14 + 0x48) & 0xE) != 8 || *(u8*)(pfVar14 + 0x1DA) == 4) &&
                          (*(f32*)(cm + 0x20) >= 3.0f || *(f32*)(cm + 0x24) >= 3.0f)) ||
                         FUN_0020c310(ped) != 0)) {
                        if (FUN_0020c310(ped) == 0) {
                            f32 ang = FUN_0044a648(*(f32*)(ped + 0x120), -*(f32*)(ped + 0x124));
                            f32 diff = fabsf(*(f32*)(ped + 0x8E0) - ang);
                            if (diff > 3.1415927f) diff = 6.2831855f - diff;
                            f32 prevRot = FUN_00369178(*(f32*)(ped + 0x8E4));
                            if (*(s32*)(ped + 0x8C4) == 0xB) {
                                if (*(f32*)(ped + 0x120) * *(f32*)(ped + 0x10) + *(f32*)(ped + 0x124) * *(f32*)(ped + 0x14) +
                                    *(f32*)(ped + 0x128) * *(f32*)(ped + 0x18) < -0.866f) {
                                    if (FUN_002118b0(ped, pfVar14) == 0) {
                                        uVar9 = *(u64*)(ped + 0x1C8);
                                        goto lbl_set_8000;
                                    }
                                    FUN_00212290(ped);
                                }
                            } else {
                                bool doObjCheck = false;
                                if (*(void**)(ped + 0x8A0) != NULL && (*(s32*)(ped + 0x8A4) == 0xC || *(s32*)(ped + 0x8A4) == 8)) {
                                    if (FUN_0020c310(ped) == 0) {
                                        if (*(void**)(ped + 0x6B4) != NULL) FUN_0036d4f8(*(void**)(ped + 0x6B4), ped + 0x6B4);
                                        *(void**)(ped + 0x6B4) = *(void**)(ped + 0x8A0);
                                        if (*(void**)(ped + 0x6B4) != NULL) FUN_0036d480(*(void**)(ped + 0x6B4), ped + 0x6B4);
                                        FUN_00203e30(ped);
                                    } else if (diff >= 0.34906587f && *(u8*)(ped + 0x792) < 0xB) {
                                        if (*(void**)(ped + 0x6B4) != NULL) FUN_0036d4f8(*(void**)(ped + 0x6B4), ped + 0x6B4);
                                        *(void**)(ped + 0x6B4) = *(void**)(ped + 0x8A0);
                                        if (*(void**)(ped + 0x6B4) != NULL) FUN_0036d480(*(void**)(ped + 0x6B4), ped + 0x6B4);
                                        FUN_00203e30(ped);
                                    } else if (FUN_002118b0(ped, pfVar14, ped + 0x120) != 0) {
                                        FUN_00212290(ped);
                                    } else if (*(f32*)(ped + 0x128) <= 0.5f) {
                                        if (*(s32*)(ped + 0x8A4) == 8) {
                                            if (*(s32*)(ped + 0x550) == 6 && *(s32*)(ped + 0x8CC) != 0xD) {
                                                (*(s32*)(ped + 0x944))++;
                                            }
                                            FUN_0020ed50(ped, 0xD, NULL, 0, 0);
                                        } else {
                                            FUN_0020ed50(ped, 0x10, NULL, 0, 0);
                                            *(f32*)(ped + 0x8E8) = 0.0f;
                                            FUN_001f0d68(ped, *(void**)(ped + 0x8A0), 1, 0, 0);
                                            FUN_00203a70(ped, 3000);
                                            FUN_00174a90(ped, 0x9D);
                                        }
                                    }
                                } else {
                                    doObjCheck = true;
                                }
                                if (doObjCheck) {
                                    if (*(s32*)(ped + 0x550) != 6 && diff < 0.2617994f && *(s32*)(ped + 0x8CC) == 0 &&
                                        (*(s32*)(ped + 0x8D8) == 4 || *(s32*)(ped + 0x8D8) == 5) && *(f32*)(ped + 0x128) < 0.3f) {
                                        u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 4);
                                        if (assoc == NULL) assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 5);
                                        if (assoc != NULL && *(f32*)(assoc + 0x10) > 0.9f && (*(u32*)(assoc + 8) & 1) != 0) {
                                            FUN_0020ed50(ped, 9, NULL, 0, 0);
                                        }
                                    }
                                    if (*(s32*)(ped + 0x8C4) == 8) {
                                        f32 pos[2] = {*(f32*)(pfVar14 + 0x30), *(f32*)(pfVar14 + 0x34)};
                                        f32 oldDist = *(f32*)(ped + 0x558);
                                        FUN_00205a68(ped, pos, 5000);
                                        if (oldDist != *(f32*)(ped + 0x558)) {
                                            *(u32*)(ped + 0x81C) = D_004CD104 + 500;
                                        }
                                    } else if (*(s32*)(ped + 0x8C4) == 9 && (diff < 0.43633235f || *(u8*)(ped + 0x792) > 10)) {
                                        *(void**)(ped + 0x560) = pfVar14;
                                        *(u32*)(ped + 0x564) = D_004CD104 + 0x9C4;
                                        FUN_0036d480(pfVar14, ped + 0x560);
                                        if (*(s32*)(ped + 0x8CC) != 9) FUN_0020ed50(ped, 10, NULL, 0, 0);
                                        *(u32*)(ped + 0x81C) = D_004CD104 + 5000;
                                        FUN_00205df8(ped);
                                    } else if (diff < 1.0471976f) {
                                        f32 probe[3] = {
                                            *(f32*)(ped + 0x30) + *(f32*)(ped + 0x120) * 4.0f,
                                            *(f32*)(ped + 0x34) + *(f32*)(ped + 0x124) * 4.0f,
                                            *(f32*)(ped + 0x38)
                                        };
                                        s32 nodeIdx = FUN_00268880(100.0f, D_00487490, probe, 1, 0, 0, 0, 0, 0);
                                        f32 newAng = 0.0f;
                                        if (*(s32*)(ped + 0x8A4) == 8 || *(s32*)(ped + 0x8A4) == 9) {
                                            f32 moveAng = FUN_0044a648(-*(f32*)(ped + 0x120), *(f32*)(ped + 0x124));
                                            f32 curRot = *(f32*)(ped + 0x8E0);
                                            if (moveAng < curRot) moveAng += 6.2831855f;
                                            f32 d = moveAng - curRot;
                                            f32 turnRate = *(f32*)(*(u8**)(ped + 0x554) + 8) * 0.017453294f;
                                            f32 targetAng;
                                            if (d > 3.1415927f) {
                                                newAng = curRot - (turnRate + turnRate);
                                                targetAng = curRot - (6.2831855f - d) * 0.5f;
                                            } else {
                                                targetAng = curRot + d * 0.5f;
                                                newAng = curRot + turnRate + turnRate;
                                            }
                                            *(f32*)(ped + 0x8E0) = newAng;
                                            *(u32*)(ped + 0x81C) = D_004CD104 + 200;
                                            if (*(s32*)(ped + 0x550) == 6 && *(u8**)(ped + 0x8A0) != NULL) {
                                                u8* tgt = *(u8**)(ped + 0x8A0);
                                                f32 tgtAng = FUN_00369178(FUN_0044a648(*(f32*)(ped + 0x30) - *(f32*)(tgt + 0x30),
                                                                                      *(f32*)(tgt + 0x34) - *(f32*)(ped + 0x34)));
                                                f32 normTgt = FUN_00369178(targetAng);
                                                if (tgtAng < normTgt) tgtAng += 6.2831855f;
                                                if (tgtAng - normTgt > 2.617994f && tgtAng - normTgt < 3.6651917f) {
                                                    *(s32*)(ped + 0x918) = 1;
                                                }
                                            }
                                        } else {
                                            s32 st = *(s32*)(ped + 0x8C4);
                                            if (st == 6 || st == 0x18) {
                                                s16* node = (s16*)(*(u8**)D_00487490 + nodeIdx * 10);
                                                f32 nx = (f32)node[0] * 0.125f;
                                                f32 ny = (f32)node[1] * 0.125f;
                                                newAng = FUN_0044a648(*(f32*)(ped + 0x30) - nx, ny - *(f32*)(ped + 0x34));
                                                f32 dest[3];
                                                FUN_002189e0(dest, ped);
                                                if ((nx - *(f32*)(ped + 0x30)) * (dest[0] - *(f32*)(ped + 0x30)) +
                                                    (ny - *(f32*)(ped + 0x34)) * (dest[1] - *(f32*)(ped + 0x34)) < 0.0f) {
                                                    *(f32*)(ped + 0x8E0) = *(f32*)(ped + 0x8E4);
                                                    goto lbl_done_switch;
                                                }
                                            } else if (st == 5) {
                                                FUN_002186b0(ped, *(u8**)D_00487490 + nodeIdx * 10);
                                                f32 pos[3];
                                                FUN_00218bc8(pos, ped);
                                                newAng = FUN_0044a648(*(f32*)(ped + 0x30) - pos[0], pos[1] - *(f32*)(ped + 0x34));
                                            } else if (st == 0xB) {
                                                f32 pos[3];
                                                FUN_00218c20(pos, ped);
                                                newAng = FUN_0044a648(*(f32*)(ped + 0x30) - pos[0], pos[1] - *(f32*)(ped + 0x34));
                                            } else {
                                                s16* node = (s16*)(*(u8**)D_00487490 + nodeIdx * 10);
                                                f32 nx = (f32)node[0] * 0.125f;
                                                f32 ny = (f32)node[1] * 0.125f;
                                                if (nx == 0.0f && ny == 0.0f) {
                                                    nx = *(f32*)(ped + 0x30) + *(f32*)(ped + 0x120) * 3.0f +
                                                         ((f32)(FUN_00408058() & 0x1FF) * 0.004f - 1.0f);
                                                    ny = *(f32*)(ped + 0x34) + *(f32*)(ped + 0x124) * 3.0f +
                                                         ((f32)(FUN_00408058() & 0x1FF) * 0.004f - 1.0f);
                                                }
                                                newAng = FUN_0044a648(*(f32*)(ped + 0x30) - nx, ny - *(f32*)(ped + 0x34));
                                                if (*(s32*)(ped + 0x8C4) != 0xB) {
                                                    *(u32*)(ped + 0x81C) = D_004CD104 + 500;
                                                }
                                            }
                                            f32 r = FUN_00369178(newAng);
                                            *(f32*)(ped + 0x8E4) = r;
                                            if (*(f32*)(ped + 0x8E0) + 3.1415927f < r) {
                                                r -= 6.2831855f;
                                                *(f32*)(ped + 0x8E4) = r;
                                            } else if (r < *(f32*)(ped + 0x8E0) - 3.1415927f) {
                                                r += 6.2831855f;
                                                *(f32*)(ped + 0x8E4) = r;
                                            }
                                            if (prevRot == r && *(u32*)(ped + 0x81C) < D_004CD104) {
                                                *(u32*)(ped + 0x81C) = D_004CD104 + 200;
                                                *(f32*)(ped + 0x8E4) = r + 1.5707964f;
                                            }
                                        }
                                    }
                                }
                            }
                            if (*(s32*)(ped + 0x8C4) != 5 && *(s32*)(ped + 0x8C4) != 9) {
                                FUN_00218750(ped);
                            }
                        lbl_set_8000:
                            *(u64*)(ped + 0x1C8) |= 0x8000ULL;
                            goto lbl_done_switch;
                        }
                        FUN_001fbcb0(ped, pfVar14);
                        uVar9 = *(u64*)(ped + 0x1C8);
                    }
                    break;
                }
                case 2:
                case 7: {
                    if (entType == 7 &&
                        (*(s32 (**)(void*, void*))(*(s32*)(*(s32*)(pfVar14 + 0x160) + 0x84) + 0xC))(
                            *(void**)(pfVar14 + 0x160), (void*)0x470C20) == 0) {
                        uVar9 = *(u64*)(ped + 0x1C8);
                        break;
                    }
                    f32 oldTimer = *(f32*)(ped + 0x4E4);
                    bVar12 = false;
                    f32 vehSpd2 = *(f32*)(pfVar14 + 0x140) * *(f32*)(pfVar14 + 0x140) +
                                  *(f32*)(pfVar14 + 0x144) * *(f32*)(pfVar14 + 0x144) +
                                  *(f32*)(pfVar14 + 0x148) * *(f32*)(pfVar14 + 0x148);
                    if (pfVar14 == *(u8**)(ped + 0x484)) {
                        *(u64*)(ped + 0x1D0) |= 0x20ULL;
                    }
                    if (*(s16*)(pfVar14 + 0x56) == 0x118 && FUN_0020c310(ped) != 0 && vehSpd2 > 0.0001f) {
                        f32 dir[2] = {-*(f32*)(pfVar14 + 0x140), -*(f32*)(pfVar14 + 0x144)};
                        u32 d = FUN_001fbbf0(ped, dir);
                        *(u64*)(ped + 0x1C8) &= ~1ULL;
                        FUN_002022f0(ped, 1000, d + 0x1C, 0);
                        FUN_00174a90(ped, 0x67);
                        FUN_001d7940(75.0f, ped, pfVar14, 0x2A, 0, d & 0xFF, 0);
                    } else if (vehSpd2 > 0.0025000002f) {
                        f32 impact = *(f32*)(ped + 0x10C);
                        if (FUN_0020c310(ped) != 0 && (*(u32*)(ped + 0x1C8) & 1) != 0) {
                            f32 dot = (*(f32*)(ped + 0x318) * *(f32*)(ped + 0x10)) * *(f32*)(ped + 0x120) +
                                      (*(f32*)(ped + 0x318) * *(f32*)(ped + 0x14)) * *(f32*)(ped + 0x124) +
                                      (*(f32*)(ped + 0x318) * *(f32*)(ped + 0x18)) * *(f32*)(ped + 0x128);
                            if (dot < 0.0f) {
                                impact += dot * *(f32*)(ped + 0xD0);
                                if (impact < 0.0f) impact = 0.0f;
                            }
                        }
                        if (impact > *(f32*)(ped + 0xD0) * 0.05f) {
                            FUN_002fa458(impact, 1.0f, &D_00520D60, *(s32*)(pfVar14 + 0x60), 0xA7);
                        }
                        if (FUN_0020c310(ped) == 0) {
                            FUN_001da320(*(f32*)(ped + 0x10C), ped, pfVar14);
                            if (*(u8**)(ped + 0x854) != pfVar14) {
                                *(u64*)(ped + 0x1D0) |= 0x2000000000ULL;
                            }
                        } else {
                            if (impact > 20.0f) impact = 20.0f;
                            if (impact > 5.0f) {
                                if (impact > 13.0f) FUN_00174a90(ped, 0x67);
                                else bVar12 = true;
                            }
                            f32 vehAng = 0.0f;
                            if (-*(f32*)(pfVar14 + 0x10) != 0.0f || *(f32*)(pfVar14 + 0x14) != 0.0f) {
                                vehAng = FUN_0044a648(-*(f32*)(pfVar14 + 0x10), *(f32*)(pfVar14 + 0x14));
                            }
                            u8* cm = *(u8**)(*(u32*)(*(s16*)(pfVar14 + 0x56) * 4 + (u8*)D_00486518) + 0x14);
                            f32 cx = (*(f32*)(cm + 0x10) + *(f32*)(cm + 0x20)) * 0.5f;
                            f32 cy = (*(f32*)(cm + 0x14) + *(f32*)(cm + 0x24)) * 0.5f;
                            f32 cz = (*(f32*)(cm + 0x18) + *(f32*)(cm + 0x28)) * 0.5f;
                            f32 wx = *(f32*)(pfVar14 + 0x00) * cx + *(f32*)(pfVar14 + 0x10) * cy + *(f32*)(pfVar14 + 0x20) * cz + *(f32*)(pfVar14 + 0x30);
                            f32 wy = *(f32*)(pfVar14 + 0x04) * cx + *(f32*)(pfVar14 + 0x14) * cy + *(f32*)(pfVar14 + 0x24) * cz + *(f32*)(pfVar14 + 0x34);
                            f32 dx = wx - *(f32*)(ped + 0x30);
                            f32 dy = wy - *(f32*)(ped + 0x34);
                            f32 angToPed = 0.0f;
                            if (-dx != 0.0f || dy != 0.0f) angToPed = FUN_0044a648(-dx, dy);
                            f32 dAng = FUN_00369178(vehAng - angToPed);
                            f32 boxAng = 0.0f;
                            if (*(f32*)(cm + 0x20) - *(f32*)(cm + 0x10) != 0.0f || *(f32*)(cm + 0x24) - *(f32*)(cm + 0x14) != 0.0f) {
                                boxAng = FUN_0044a648(*(f32*)(cm + 0x20) - *(f32*)(cm + 0x10), *(f32*)(cm + 0x24) - *(f32*)(cm + 0x14));
                            }
                            f32 relX = *(f32*)(ped + 0x30) - *(f32*)(pfVar14 + 0x30);
                            f32 relY = *(f32*)(ped + 0x34) - *(f32*)(pfVar14 + 0x34);
                            f32 relZ = *(f32*)(ped + 0x38) - *(f32*)(pfVar14 + 0x38);
                            f32 rlen2 = relX * relX + relY * relY + relZ * relZ;
                            if (rlen2 > 0.0f) {
                                f32 inv = 1.0f / sqrtf(rlen2);
                                relX *= inv; relY *= inv; relZ *= inv;
                            } else {
                                relX = 1.0f;
                            }
                            f32 pushDot = 0.0f;
                            if (boxAng <= fabsf(dAng) && fabsf(dAng) <= 3.1415927f - boxAng) {
                                if (dAng > 0.0f) {
                                    f32 sideDot = -*(f32*)(pfVar14 + 0x00) * *(f32*)(pfVar14 + 0x140) -
                                                   *(f32*)(pfVar14 + 0x04) * *(f32*)(pfVar14 + 0x144) -
                                                   *(f32*)(pfVar14 + 0x08) * *(f32*)(pfVar14 + 0x148);
                                    if (vehSpd2 > 0.010000001f && sideDot < 0.1f &&
                                        (*(f32*)(pfVar14 + 0x00) * *(f32*)(ped + 0x10) + *(f32*)(pfVar14 + 0x04) * *(f32*)(ped + 0x14) + *(f32*)(pfVar14 + 0x08) * *(f32*)(ped + 0x18) > 0.0f) &&
                                        (relX * *(f32*)(pfVar14 + 0x140) + relY * *(f32*)(pfVar14 + 0x144) + relZ * *(f32*)(pfVar14 + 0x148) > 0.0f)) {
                                        FUN_00209908(ped, pfVar14, 1);
                                    }
                                } else {
                                    f32 sideDot = *(f32*)(pfVar14 + 0x00) * *(f32*)(pfVar14 + 0x140) +
                                                  *(f32*)(pfVar14 + 0x04) * *(f32*)(pfVar14 + 0x144) +
                                                  *(f32*)(pfVar14 + 0x08) * *(f32*)(pfVar14 + 0x148);
                                    if (vehSpd2 > 0.010000001f && sideDot < 0.1f &&
                                        (*(f32*)(pfVar14 + 0x00) * *(f32*)(ped + 0x10) + *(f32*)(pfVar14 + 0x04) * *(f32*)(ped + 0x14) + *(f32*)(pfVar14 + 0x08) * *(f32*)(ped + 0x18) < 0.0f) &&
                                        (relX * *(f32*)(pfVar14 + 0x140) + relY * *(f32*)(pfVar14 + 0x144) + relZ * *(f32*)(pfVar14 + 0x148) > 0.0f)) {
                                        FUN_00209908(ped, pfVar14, 1);
                                    }
                                }
                            } else {
                                pushDot = relX * *(f32*)(pfVar14 + 0x140) + relY * *(f32*)(pfVar14 + 0x144) + relZ * *(f32*)(pfVar14 + 0x148);
                            }
                            if (pushDot > 0.1f) {
                                *(u64*)(ped + 0x1C8) &= ~1ULL;
                                f32 dir[2] = {-*(f32*)(pfVar14 + 0x140), -*(f32*)(pfVar14 + 0x144)};
                                u32 d = FUN_001fbbf0(ped, dir);
                                FUN_002022f0(ped, 1000, d + 0x1C, 0);
                                f32 dmg = 50.0f;
                                if (*(s16*)(pfVar14 + 0x56) != -0x3AB) {
                                    dmg = ((uVar9 >> 0x25) & 1) ? 10.0f : 20.0f;
                                }
                                FUN_001d7940(dmg, ped, pfVar14, 0x2A, 0, d & 0xFF, 0);
                                if (*(f32*)(ped + 0x38) < 0.0f && *(s16*)(pfVar14 + 0x56) == -0x3AB) {
                                    FUN_00215190(ped);
                                }
                                FUN_00174a90(ped, 0x67);
                                if (*(u8**)(ped + 0x854) != pfVar14) *(u64*)(ped + 0x1D0) |= 0x2000000000ULL;
                            } else if (*(s32*)(ped + 0x8C4) != 0x11) {
                                FUN_001f0d68(ped, pfVar14, 1, 0, 0);
                                FUN_00203a70(ped, 700);
                                if (*(u8**)(ped + 0x854) != pfVar14) *(u64*)(ped + 0x1D0) |= 0x2000000000ULL;
                            }
                        }
                    } else {
                        s32 ms = *(s32*)(ped + 0x8A4);
                        bool specialMs = (ms == 0x18 || ms == 0x27 || ms == 0x28 || ms == 0x2B || ms == 0x2C ||
                                          ms == 0x2D || ms == 0x35 || ms == 0x12 || ms == 0x31 || ms == 0x19);
                        if (FUN_001fd9e0(ped) == 0 || (FUN_0020c310(ped) != 0 && !specialMs)) {
                            if (FUN_0020c310(ped) != 0 && (*(u64*)(ped + 0x1C8) & 0x1000) == 0) {
                                u32 flag = 0;
                                if ((*(u64*)(pfVar14 + 0x48) & 0xE) == 0xE) {
                                    u8* obj = *(u8**)(pfVar14 + 0x160);
                                    if (*(s32*)(obj + 0x78) == 0) {
                                        u8 tmp[4];
                                        *(s32*)(obj + 0x78) = FUN_0038e9f8(obj, obj + 10, tmp);
                                        *(u8*)(obj + 4) = tmp[0];
                                    }
                                    flag = *(u32*)(*(s32*)(obj + 0x78) + 0xCC) & 1;
                                } else {
                                    flag = (*(s32*)(pfVar14 + 0x384) != 0) ? 1 : 0;
                                }
                                if (FUN_001fd9e0(ped) == 0 || *(s32*)(ped + 0xC64) != 0 ||
                                    (*(u64*)(ped + 0x1C8) & 0x10) != 0 || D_004CD104 <= *(u32*)(ped + 0x6C8) || flag == 0) {
                                    FUN_001f0d68(ped, pfVar14, 1, 0, 0);
                                    FUN_00203a70(ped, 500);
                                } else {
                                    FUN_00237ff8(ped, 0, 1, 0);
                                    FUN_001f0d68(ped, pfVar14, 1, 0, 0);
                                    FUN_00203a70(ped, 0x514);
                                    s32 w = *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578);
                                    if (w == 0 || FUN_00200148(ped, w) == 3 || FUN_00200148(ped, w) == 5 || FUN_00200148(ped, w) == 1) {
                                        *(u64*)(ped + 0x1D0) |= 0x100ULL;
                                    }
                                }
                            }
                        } else {
                            if (pfVar14 == *(u8**)(ped + 0x514) && FUN_0020c310(ped) == 0) {
                                if (fabsf(*(f32*)(ped + 0x8E0) - *(f32*)(ped + 0x8E4)) < 0.01f) {
                                    if (FUN_002118b0(ped, pfVar14, 0) != 0) FUN_00212290(ped);
                                }
                            } else if ((*(u64*)(ped + 0x1C8) & 0x10000) == 0 && *(s32*)(ped + 0x8C4) != 0x11) {
                                if ((((*(s64*)(pfVar14 + 0x48) << 0x1C) >> 0x20) & 0x1F) != 0 ||
                                    *(s32*)(ped + 0x8F4) == 2 ||
                                    D_004CD104 >= *(u32*)(D_004E49D4 + (u32)D_004CD128 * 400)) {
                                    if (*(s32*)(ped + 0x8C4) == 0x18) {
                                        FUN_001fbcb0(ped, pfVar14);
                                        *(u32*)(D_004E49D4 + (u32)D_004CD128 * 400) = *(u32*)(ped + 0x81C);
                                    } else {
                                        FUN_001fbc10(ped, pfVar14);
                                    }
                                } else if (*(u32*)(ped + 0x81C) < D_004CD104) {
                                    if (FUN_00218a48(ped) != pfVar14) {
                                        FUN_00205c20(ped, pfVar14, 4000);
                                        *(u64*)(ped + 0x1C8) &= ~0x40000000ULL;
                                        FUN_001ef918(ped, 2);
                                    }
                                } else if (*(s32*)(ped + 0x8C4) == 0x18) {
                                    FUN_001fbcb0(ped, pfVar14);
                                    *(u32*)(D_004E49D4 + (u32)D_004CD128 * 400) = *(u32*)(ped + 0x81C);
                                } else {
                                    FUN_001fbc10(ped, pfVar14);
                                }
                            }
                        }
                    }
                    if (*(f32*)(ped + 0x4E4) < oldTimer && bVar12) {
                        FUN_00174a90(ped, 0x68);
                    }
                    uVar9 = *(u64*)(ped + 0x1C8);
                    break;
                }
                case 3:
                    FUN_001d9268(ped, pfVar14);
                    if (FUN_0020c310(pfVar14) != 0) {
                        FUN_00174a90(ped, 0x9B);
                        if (*(s32*)(ped + 0x8D4) >= 2 && FUN_001fd9e0(pfVar14) != 0 &&
                            *(f32*)(pfVar14 + 0xC64) < 1.0f && (*(u64*)(pfVar14 + 0x1C8) & 0x10) == 0 &&
                            *(u32*)(pfVar14 + 0x6C8) < D_004CD104) {
                            FUN_00237ff8(pfVar14, 0);
                            FUN_001f0d68(pfVar14, ped, 1, 0, 0);
                            FUN_00203a70(pfVar14, 0x514);
                            s32 w = *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578);
                            if (*(s32*)(pfVar14 + *(s8*)(pfVar14 + 0x789) * 0x1C + 0x578) == 0 ||
                                FUN_00200148(pfVar14, w) == 3 || FUN_00200148(pfVar14, w) == 5 || FUN_00200148(pfVar14, w) == 1) {
                                *(u64*)(pfVar14 + 0x1D0) |= 0x100ULL;
                                goto lbl_done_switch;
                            }
                        }
                    }
                    uVar9 = *(u64*)(ped + 0x1C8);
                    break;
                default:
                lbl_done_switch:
                    uVar9 = *(u64*)(ped + 0x1C8);
                    break;
                }
            }
        }
        s32 state = *(s32*)(ped + 0x8C4);
        bool doStuck = false;
        if ((uVar9 & 0x1000) != 0) {
            doStuck = true;
        } else {
            bVar12 = (state == 0x2B || state == 0x2C);
            if (!bVar12 && *(f32*)(ped + 0x10C) > 0.0f) {
                f32 s = ((*(u32*)(ped + 0x1C8) & 1) == 0) ? 0.5f : 4.0f;
                FUN_00347d20(*(f32*)(ped + 0x120) * s, *(f32*)(ped + 0x124) * s, 0.0f, ped);
            }
            uVar9 = *(u64*)(ped + 0x1C8);
            if ((uVar9 & 0x1000) != 0) {
                doStuck = true;
            } else if (((uVar9 & 1) == 0) && (((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) == 0 && state == 0x2D) {
                doStuck = true;
            }
        }
        if (doStuck && state != 0x39 && state != 0x3A) {
            u32 cnt = *(u32*)(ped + 0x81C);
            f32 dx = 0.0f, dy = 0.0f, dz = 0.0f;
            if (cnt - 1 < 1000) {
                dx = *(f32*)(ped + 0x30) - *(f32*)(ped + 0x6A0);
                dy = *(f32*)(ped + 0x34) - *(f32*)(ped + 0x6A4);
                dz = *(f32*)(ped + 0x38) - *(f32*)(ped + 0x6A8);
            } else {
                *(u32*)(ped + 0x81C) = 0;
                *(f32*)(ped + 0x6A0) = *(f32*)(ped + 0x30);
                *(f32*)(ped + 0x6A4) = *(f32*)(ped + 0x34);
                *(f32*)(ped + 0x6A8) = *(f32*)(ped + 0x38);
                *(f32*)(ped + 0x6AC) = *(f32*)(ped + 0x3C);
            }
            cnt = *(u32*)(ped + 0x81C) + 1;
            *(u32*)(ped + 0x81C) = cnt;
            f32 dtMin = (D_004CD110 > 0.5f) ? D_004CD110 : 0.5f;
            bool stuck = false;
            if ((f32)cnt > 50.0f / (dtMin * 4.0f) && dx * dx + dy * dy + dz * dz < (f32)cnt * 0.01f) {
                stuck = true;
            } else if (*(u8*)(ped + 0x136) > 1 && (f32)cnt > 50.0f / (dtMin + dtMin) && fabsf(dz) < (f32)cnt * 0.004f) {
                stuck = true;
            }
            if (stuck) {
                if (((((u32)(*(u64*)(ped + 0x48) >> 0x36)) + D_004CD124 + 3) & 7) == 0) {
                    f32 pos[4] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38) + 1.0f, *(f32*)(ped + 0x3C)};
                    f32 hit[16];
                    void* hitEnt = NULL;
                    if (FUN_001921a0(*(f32*)(ped + 0x38) - 1.04f, pos, hit, &hitEnt, 1, 1, 0, 1, 0) != 0) {
                        if ((*(u64*)(ped + 0x1D0) & 0x20000000ULL) == 0 || hit[2] + 1.04f < *(f32*)(ped + 0x38)) {
                            *(f32*)(ped + 0x38) = hit[2] + 1.04f;
                            f32* rwMat = *(f32**)(ped + 0x40);
                            if (rwMat != NULL) {
                                rwMat[0] = *(f32*)(ped + 0x00); rwMat[1] = *(f32*)(ped + 0x04); rwMat[2] = *(f32*)(ped + 0x08);
                                rwMat[4] = *(f32*)(ped + 0x10); rwMat[5] = *(f32*)(ped + 0x14); rwMat[6] = *(f32*)(ped + 0x18);
                                rwMat[8] = *(f32*)(ped + 0x20); rwMat[9] = *(f32*)(ped + 0x24); rwMat[10] = *(f32*)(ped + 0x28);
                                rwMat[12] = *(f32*)(ped + 0x30); rwMat[13] = *(f32*)(ped + 0x34); rwMat[14] = *(f32*)(ped + 0x38);
                            }
                            *(u64*)(ped + 0x1D0) &= ~0x20000000ULL;
                        }
                        FUN_00202f98(ped);
                        *(u64*)(ped + 0x1C8) |= 1ULL;
                    }
                } else {
                    bool handled = false;
                    if (FUN_0020c310(ped) != 0 && *(s32*)(ped + 0x8C4) != 0x2B && *(s32*)(ped + 0x8C4) != 0x2C) {
                        void* pad = FUN_002852a8(0);
                        if (FUN_00286050(pad) != 0) {
                            s32 lx = FUN_00285690(pad);
                            s32 ly = FUN_002857e8(pad);
                            if (fabsf((f32)lx) > 0.0f || fabsf((f32)ly) > 0.0f) {
                                f32 ang = FUN_00369178(FUN_0044a648(-(f32)lx, -(f32)ly) - D_006F4CB8);
                                *(f32*)(ped + 0x8E0) = ang;
                                *(f32*)(ped + 0x8E4) = ang;
                                f32 px = *(f32*)(ped + 0x30), py = *(f32*)(ped + 0x34), pz = *(f32*)(ped + 0x38);
                                f32 sx = FUN_0044a0e0(0.0f), cx = FUN_0044a2d0(0.0f);
                                f32 sy = FUN_0044a0e0(0.0f), cy = FUN_0044a2d0(0.0f);
                                f32 sz = FUN_0044a0e0(ang), cz = FUN_0044a2d0(ang);
                                *(f32*)(ped + 0x00) = sz * sy - cz * cx * cy;
                                *(f32*)(ped + 0x04) = cz * sy + sz * cx * cy;
                                *(f32*)(ped + 0x08) = -sx * cy;
                                *(f32*)(ped + 0x10) = -cz * sx;
                                *(f32*)(ped + 0x14) = sz * sx;
                                *(f32*)(ped + 0x18) = cx;
                                *(f32*)(ped + 0x20) = sz * cy + cz * cx * sy;
                                *(f32*)(ped + 0x24) = cz * cy - sz * cx * sy;
                                *(f32*)(ped + 0x28) = sx * sy;
                                *(f32*)(ped + 0x30) = px;
                                *(f32*)(ped + 0x34) = py;
                                *(f32*)(ped + 0x38) = pz;
                            }
                            FUN_00212290(ped);
                            *(u32*)(ped + 0x81C) = 0;
                            *(f32*)(ped + 0x6A0) = *(f32*)(ped + 0x30);
                            *(f32*)(ped + 0x6A4) = *(f32*)(ped + 0x34);
                            *(f32*)(ped + 0x6A8) = *(f32*)(ped + 0x38);
                            *(f32*)(ped + 0x6AC) = *(f32*)(ped + 0x3C);
                            handled = true;
                        }
                    }
                    if (!handled) {
                        if (FUN_0020c310(ped) == 0) {
                            u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x89);
                            if (assoc == NULL) assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8C);
                            if (assoc != NULL) {
                                *(u32*)(assoc + 8) |= 4;
                                *(f32*)(assoc + 0x24) = -3.0f;
                            }
                        } else {
                            void* pad = FUN_002852a8(0);
                            s32 lx = FUN_00285690(pad);
                            s32 ly = FUN_002857e8(pad);
                            if (fabsf((f32)lx) > 0.0f || fabsf((f32)ly) > 0.0f) {
                                f32 ang = FUN_00369178(FUN_0044a648(-(f32)lx, -(f32)ly) - D_006F4CB8);
                                *(f32*)(ped + 0x8E0) = ang;
                                *(f32*)(ped + 0x8E4) = ang;
                                f32 px = *(f32*)(ped + 0x30), py = *(f32*)(ped + 0x34), pz = *(f32*)(ped + 0x38);
                                f32 sx = FUN_0044a0e0(0.0f), cx = FUN_0044a2d0(0.0f);
                                f32 sy = FUN_0044a0e0(0.0f), cy = FUN_0044a2d0(0.0f);
                                f32 sz = FUN_0044a0e0(ang), cz = FUN_0044a2d0(ang);
                                *(f32*)(ped + 0x00) = sz * sy - cz * cx * cy;
                                *(f32*)(ped + 0x04) = cz * sy + sz * cx * cy;
                                *(f32*)(ped + 0x08) = -sx * cy;
                                *(f32*)(ped + 0x10) = -cz * sx;
                                *(f32*)(ped + 0x14) = sz * sx;
                                *(f32*)(ped + 0x18) = cx;
                                *(f32*)(ped + 0x20) = sz * cy + cz * cx * sy;
                                *(f32*)(ped + 0x24) = cz * cy - sz * cx * sy;
                                *(f32*)(ped + 0x28) = sx * sy;
                                *(f32*)(ped + 0x30) = px;
                                *(f32*)(ped + 0x34) = py;
                                *(f32*)(ped + 0x38) = pz;
                            }
                            u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x89);
                            if (assoc == NULL) assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8C);
                            if (assoc != NULL) {
                                *(u32*)(assoc + 8) |= 4;
                                *(f32*)(assoc + 0x24) = -3.0f;
                            }
                            if (*(s32*)(ped + 0x8C4) == 0x2B || *(s32*)(ped + 0x8C4) == 0x2C) {
                                FUN_00219340(ped, 1);
                            }
                        }
                    }
                }
            } else if (*(u8*)(ped + 0x136) == 1 && *(void**)(ped + 0xF0) != NULL &&
                       (*(u64*)(*(u8**)(ped + 0xF0) + 0x48) & 0xE) == 2 &&
                       (f32)cnt > 50.0f / (dtMin + dtMin) && fabsf(dz) < (f32)cnt * 0.004f) {
                f32 sideX = -dy, sideY = dx, sideZ = 1.0f;
                f32 len2 = sideX * sideX + sideY * sideY + 1.0f;
                if (len2 > 0.0f) {
                    f32 inv = 1.0f / sqrtf(len2);
                    sideX *= inv; sideY *= inv; sideZ = inv;
                } else {
                    sideX = 1.0f;
                }
                f32 hit1[16], hit2[16];
                void* hitEnt = NULL;
                f32 z1 = 500.0f, z2 = 501.0f;
                f32 p1[3] = {*(f32*)(ped + 0x30) + sideX, *(f32*)(ped + 0x34) + sideY, *(f32*)(ped + 0x38) + sideZ};
                if (FUN_001921a0(-20.0f, p1, hit1, &hitEnt, 1, 0, 0, 0, 0) != 0) z1 = hit1[2];
                f32 p2[3] = {*(f32*)(ped + 0x30) - sideX, *(f32*)(ped + 0x34) - sideY, *(f32*)(ped + 0x38) - sideZ};
                if (FUN_001921a0(-20.0f, p2, hit2, &hitEnt, 1, 0, 0, 0, 0) != 0) z2 = hit2[2];
                s32 side = 0;
                f32 refZ = *(f32*)(ped + 0x38) - 1.04f;
                if (z1 > refZ && z2 < 500.0f) side = 1;
                else if (z1 > refZ && z2 > refZ) side = 1;
                else if (z2 > refZ && z1 < 499.0f) side = 2;
                if (side != 0 && (*(u64*)(ped + 0x1D0) & 0x20000000ULL) == 0) {
                    if (side == 2) {
                        *(f32*)(ped + 0x30) = hit2[0]; *(f32*)(ped + 0x34) = hit2[1]; *(f32*)(ped + 0x38) = hit2[2]; *(f32*)(ped + 0x3C) = hit2[3];
                    } else {
                        *(f32*)(ped + 0x30) = hit1[0]; *(f32*)(ped + 0x34) = hit1[1]; *(f32*)(ped + 0x38) = hit1[2]; *(f32*)(ped + 0x3C) = hit1[3];
                    }
                    *(f32*)(ped + 0x38) += 1.04f;
                    f32* rwMat = *(f32**)(ped + 0x40);
                    if (rwMat != NULL) {
                        rwMat[0] = *(f32*)(ped + 0x00); rwMat[1] = *(f32*)(ped + 0x04); rwMat[2] = *(f32*)(ped + 0x08);
                        rwMat[4] = *(f32*)(ped + 0x10); rwMat[5] = *(f32*)(ped + 0x14); rwMat[6] = *(f32*)(ped + 0x18);
                        rwMat[8] = *(f32*)(ped + 0x20); rwMat[9] = *(f32*)(ped + 0x24); rwMat[10] = *(f32*)(ped + 0x28);
                        rwMat[12] = *(f32*)(ped + 0x30); rwMat[13] = *(f32*)(ped + 0x34); rwMat[14] = *(f32*)(ped + 0x38);
                    }
                    FUN_00202f98(ped);
                    *(u64*)(ped + 0x1C8) |= 1ULL;
                }
                if (z1 < z2) { sideX = -sideX; sideY = -sideY; }
                FUN_00347d20(sideX * 4.0f, sideY * 4.0f, 4.0f, ped);
                FUN_00472688(*(f32*)(ped + 0x30) + sideX * 0.25f, *(f32*)(ped + 0x34) + sideY * 0.25f,
                             *(f32*)(ped + 0x38) + sideZ * 0.25f, ped);
                f32 ang = FUN_00369178(FUN_0044a648(-sideX, sideY));
                *(f32*)(ped + 0x8E0) = ang;
                *(f32*)(ped + 0x8E4) = ang;
                f32 px = *(f32*)(ped + 0x30), py = *(f32*)(ped + 0x34), pz = *(f32*)(ped + 0x38);
                f32 sx = FUN_0044a0e0(0.0f), cx = FUN_0044a2d0(0.0f);
                f32 sy = FUN_0044a0e0(0.0f), cy = FUN_0044a2d0(0.0f);
                f32 sz = FUN_0044a0e0(ang), cz = FUN_0044a2d0(ang);
                *(f32*)(ped + 0x00) = sz * sy - cz * cx * cy;
                *(f32*)(ped + 0x04) = cz * sy + sz * cx * cy;
                *(f32*)(ped + 0x08) = -sx * cy;
                *(f32*)(ped + 0x10) = -cz * sx;
                *(f32*)(ped + 0x14) = sz * sx;
                *(f32*)(ped + 0x18) = cx;
                *(f32*)(ped + 0x20) = sz * cy + cz * cx * sy;
                *(f32*)(ped + 0x24) = cz * cy - sz * cx * sy;
                *(f32*)(ped + 0x28) = sx * sy;
                *(f32*)(ped + 0x30) = px; *(f32*)(ped + 0x34) = py; *(f32*)(ped + 0x38) = pz;
                if (*(s32*)(ped + 0x8C4) != 0x2D && (*(u64*)(ped + 0x1C8) & 0x20000000ULL) == 0) {
                    FUN_002022f0(ped, 1000, 0x1E, 1);
                }
                *(u64*)(ped + 0x1C8) &= ~0x1000ULL;
            } else if (*(f32*)(ped + 0x128) > 0.4f) {
                if (state == 0x2B || state == 0x2C) {
                    u32 tm = *(u32*)(ped + 0x8D0);
                    if (tm >= 0x7D1) *(u32*)(ped + 0x8D0) = 0;
                    else if (tm <= 999) *(u32*)(ped + 0x8D0) = tm + FUN_0030c984(D_004CD110 * 20.0f);
                }
                f32 nx = *(f32*)(ped + 0x120), ny = *(f32*)(ped + 0x124);
                if (fabsf(nx) + fabsf(ny) > 0.0f) {
                    f32 l2 = nx * nx + ny * ny;
                    if (l2 > 0.0f) {
                        f32 inv = 1.0f / sqrtf(l2);
                        nx *= inv; ny *= inv;
                    } else nx = 1.0f;
                    if ((state == 0x2B || state == 0x2C) && *(u32*)(ped + 0x8D0) < 300) {
                        FUN_00347d20(nx * -4.0f, ny * -4.0f, -0.0f, ped);
                    } else {
                        FUN_00347d20(nx + nx, ny + ny, 0.0f, ped);
                    }
                }
            }
        } else if (!doStuck && *(u32*)(ped + 0x81C) < 0x3E9) {
            *(u32*)(ped + 0x81C) = 0;
        }
    } else {
        u32 cnt = *(u32*)(ped + 0x81C);
        *(u64*)(ped + 0x1C8) = uVar9 & ~0x8000ULL;
        if (cnt < 0x3E9) {
            if (cnt < 0x1F5) {
                if ((uVar9 & 0x1000) == 0) *(u32*)(ped + 0x81C) = 0;
                else if (cnt != 0) *(u32*)(ped + 0x81C) = cnt - 1;
            } else {
                *(u32*)(ped + 0x81C) = 0;
            }
        }
    }

    uVar9 = *(u64*)(ped + 0x1C8);
    if ((uVar9 & 0x200000000000ULL) != 0) {
        FUN_0030a318(ped);
        uVar9 = *(u64*)(ped + 0x1C8);
    }
    if ((uVar9 & 0x800000000000000ULL) != 0) {
        if (FUN_001fd9e0(ped) == 0) {
            if (*(s32*)(ped + 0x8C4) == 0x37) {
                *(u64*)(ped + 0x1C8) |= 0x1000000000000ULL;
                FUN_003bb670(ped, 0x10, *(void**)(ped + 0x480));
                *(u64*)(ped + 0x1C8) &= ~0x800000000000000ULL;
            }
        } else {
            FUN_001f2f40(ped);
            FUN_00206568(ped, *(s8*)(ped + 0x78A));
            *(u64*)(ped + 0x1C8) &= ~0x800000000000000ULL;
        }
    }
    if ((*(u32*)(ped + 0x1C8) & 1) == 0 && *(f32*)(ped + 0x148) > 0.25f) {
        f32 scale = FUN_0044aa28(0.95f, D_004CD110);
        f32 vel[4] = {scale * *(f32*)(ped + 0x140), scale * *(f32*)(ped + 0x144), scale * *(f32*)(ped + 0x148), 0.0f};
        FUN_003562c0(ped, vel);
    }
    bVar12 = false;
    if (FUN_0020c310(ped) == 0 && (*(u32*)(ped + 0x1C8) & 1) != 0 &&
        *(f32*)(ped + 0x140) == 0.0f && *(f32*)(ped + 0x144) == 0.0f && *(f32*)(ped + 0x148) == 0.0f &&
        (*(s32*)(ped + 0x8D4) == 0 || *(s32*)(ped + 0x8D4) == 1) &&
        *(f32*)(ped + 0x318) == 0.0f && *(f32*)(ped + 0x31C) == 0.0f &&
        *(s32*)(ped + 0x8C4) != 0x2B && *(s32*)(ped + 0x8C4) != 0x2C &&
        (*(u64*)(ped + 0x1C8) & 0x1000) == 0) {
        bVar12 = (*(void**)(ped + 0x514) == NULL);
    }
    if (((*(u64*)(ped + 0x48) >> 0x34) & 1) == 0) {
        u64 f = *(u64*)(ped + 0x130);
        *(u64*)(ped + 0x130) = f & ~2ULL;
        if (((f << 0x1F) >> 0x20) & 1) bVar12 = false;
    } else {
        *(u64*)(ped + 0x130) |= 2ULL;
    }
    if (bVar12) {
        *(f32*)(ped + 0x10C) = 0.0f;
        *(u64*)(ped + 0x48) &= 0xFFFFFFFDFFED6FFFULL;
        *(u8*)(ped + 0x136) = 0;
        *(u16*)(ped + 0x132) = 0;
        *(f32*)(ped + 0x150) = 0.0f;
        *(f32*)(ped + 0x90) = 0.0f; *(f32*)(ped + 0x94) = 0.0f; *(f32*)(ped + 0x98) = 0.0f;
        *(f32*)(ped + 0x80) = 0.0f; *(f32*)(ped + 0x84) = 0.0f; *(f32*)(ped + 0x88) = 0.0f;
    } else {
        FUN_00348988(ped);
    }
    if (*(s32*)(ped + 0x8C4) == 0x39 && (*(u64*)(ped + 0x1C8) & 0x20000000ULL) == 0) {
        if (((*(u32*)(ped + 0x1C8) & 1) != 0 && *(u8**)(ped + 0x514) != NULL &&
             FUN_0020c310(ped) == 0 && (*(u64*)(*(u8**)(ped + 0x514) + 0xE8) & 0x400000000ULL) == 0) ||
            (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) ||
            (((*(s64*)(ped + 0x48) << 0x17) >> 0x20) & 1) == 0) {
            FUN_0020a818(ped);
        }
        *(void**)(ped + 0x514) = NULL;
        return;
    }
    FUN_001ffd88(ped);
    FUN_001fa930(ped);
    if (*(s32*)(ped + 0x8C4) != 0x3A) {
        FUN_001f1d38(ped);
        FUN_001f2df0(ped);
    }
    FUN_001f25f0(ped);
    if (FUN_0020c310(ped) != 0) FUN_001aab38(ped);
    s32* modelInfo = (*(s32* (**)(u8*))(*(s32*)(ped + 0x5C) + 0x70))(ped);
    if (((((u32)modelInfo[2] >> 9) & 1) == 0) && FUN_001fd9e0(ped) != 0 &&
        (*(u32*)(ped + 0x1C8) & 1) == 0 && *(void**)(ped + 0x150) == NULL) {
        if (*(void**)(ped + 0x858) == NULL) {
            if (FUN_00202ad0(ped)) {
                FUN_00202c68(ped);
                *(u64*)(ped + 0x1D0) &= ~0x20000000ULL;
            }
        } else {
            *(u64*)(ped + 0x1C8) &= ~0x1000ULL;
        }
    }
    FUN_003bc9a8(ped);
    if ((*(u64*)(ped + 0x1D8) & 1) == 0) {
        void* assoc = NULL;
        bool isHeavy = false;
        s32 curWeapon = *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578);
        u8* wInfo = FUN_00407120(curWeapon);
        if (FUN_0020c310(ped) == 0 && (curWeapon == 0x18 || curWeapon == 0x1A)) {
            isHeavy = true;
        }
        if (wInfo != NULL) {
            s32 a1 = (FUN_00476098(wInfo, 0x8000) == 0) ? 0 : 0xD9;
            assoc = FUN_002159a8(ped, *(void**)(ped + 0x50), a1);
            if (assoc == NULL) {
                s32 a2 = (FUN_00476098(wInfo, 0x8000) == 0) ? 0 : 0xD8;
                assoc = FUN_002159a8(ped, *(void**)(ped + 0x50), a2);
            }
        }
        *(u32*)(ped + 0x35C) &= 0xFFFFFF07;
        if ((*(u64*)(ped + 0x1C8) & 0x100) != 0 && assoc == NULL && !isHeavy) {
            FUN_001f1438(ped);
        }
        if ((*(u64*)(ped + 0x1C8) & 0x200) != 0) {
            FUN_001f1610(ped);
        }
        if ((*(u64*)(ped + 0x1C8) & 0x10) != 0 && *(s32*)(ped + 0x8C4) != 0x11 && !isHeavy) {
            FUN_001f0f08(ped);
        } else if ((*(u64*)(ped + 0x1C8) & 0x80) != 0) {
            FUN_001f1258(ped);
        }
    }
    if ((*(u64*)(ped + 0x1C8) & 0x1000) != 0) {
        FUN_00202d78(ped);
    }
    if ((*(u64*)(ped + 0x1C8) & 0x200000) != 0 && *(s32*)(ped + 0x8C4) != 0x2E && *(s32*)(ped + 0x8C4) != 0x2D) {
        *(u64*)(ped + 0x1C8) &= ~0x200000ULL;
        *(f32*)(ped + 0x8E4) = *(f32*)(ped + 0x8E0) - 1.5707964f;
        *(f32*)(ped + 0x8E0) = *(f32*)(ped + 0x8E0) - 1.5707964f;
    }
    if (*(s32*)(ped + 0x8CC) != 0) {
        FUN_0020f638(ped);
    }
    FUN_001d47b8(ped);
    switch (*(s32*)(ped + 0x8C4)) {
    case 1: FUN_00201fd0(ped); break;
    case 2:
    case 3: FUN_00203e30(ped); break;
    case 5: FUN_00206878(ped); break;
    case 8: {
        f32 pos[2];
        FUN_00218a98(pos, ped);
        D_004FE998 = pos[0];
        D_004FE99C = pos[1];
        FUN_00205df8(ped);
        break;
    }
    case 9: {
        u8* tgt = (u8*)FUN_00218a48(ped);
        if (tgt == NULL) {
            *(u64*)(ped + 0x1D0) &= ~0x1000000000ULL;
            FUN_00201ef0(ped);
        } else if (*(u32*)(ped + 0x81C) < D_004CD104) {
            D_004FE998 = *(f32*)(tgt + 0x30);
            D_004FE99C = *(f32*)(tgt + 0x34);
            FUN_00205df8(ped);
        }
        break;
    }
    case 0xB: FUN_002097e8(ped); break;
    case 0xF: FUN_002021b8(ped); break;
    case 0x10: FUN_001d26c8(ped); break;
    case 0x11: {
        void* tgt = FUN_001f4a60(ped);
        u32 tmp[2] = {0, 0};
        if (tgt != NULL && FUN_001d5878(tgt, ped, tmp) != 0) {
            FUN_002201a0(tgt, ped);
        }
        break;
    }
    case 0x14: FUN_0020ab58(ped); break;
    case 0x16:
    case 0x32: {
        u8* ent = *(u8**)(ped + 0x820);
        if (ent != NULL && (*(u64*)(ent + 0x48) & 0xE) == 6 && FUN_002fce00(2.0943952f, ent, ped) != 0) {
            FUN_0021fb38(ent, ped);
        }
        FUN_001d06a0(ped);
        break;
    }
    case 0x18: FUN_0020b558(ped); break;
    case 0x19: FUN_0030a7d0(ped); break;
    case 0x1D: FUN_00210d58(ped); break;
    case 0x1E: FUN_001d6f20(ped); break;
    case 0x20:
        if (FUN_0020c310(ped) == 0) {
            u8* ptr = *(u8**)(ped + 0x6B0);
            if (ptr == NULL) {
                FUN_002190c0(ped, 0);
                FUN_00206568(ped, 0);
                FUN_0020ed50(ped, 0x14, NULL, 0, 0);
            } else if (*(u32*)(ped + 0x558) < D_004CD104 && ptr[1] == 0) {
                FUN_002be8d0(ptr);
            } else {
                u8* tgt = (u8*)FUN_00218a48(ped);
                f32 pos[2];
                if (tgt == NULL) FUN_00218a98(pos, ped);
                else { pos[0] = *(f32*)(tgt + 0x30); pos[1] = *(f32*)(tgt + 0x34); }
                D_004FE998 = pos[0];
                D_004FE99C = pos[1];
                FUN_00205df8(ped);
            }
        }
        break;
    case 0x24: FUN_0020b280(ped); break;
    case 0x27:
        if (FUN_002044e0(ped) != 0) FUN_002045b0(ped);
        break;
    case 0x2C: FUN_00212030(ped); break;
    case 0x2D: FUN_00202808(ped); break;
    case 0x2E: FUN_00203240(ped); break;
    case 0x37: {
        u8* veh = *(u8**)(ped + 0x480);
        if (veh == NULL) {
            if (*(s32*)(ped + 0x8A4) == 0x11 || *(s32*)(ped + 0x8A4) == 0x12) FUN_003021c0(ped);
            FUN_00219cb8(ped, 0);
            FUN_00219340(ped, 0);
            (*(void (**)(u8*))(*(s32*)(ped + 0x5C) + 0x54))(ped);
            return;
        }
        if (*(u8**)(veh + 0x384) == ped) {
            FUN_001dd4b0(ped);
            if (*(void**)(ped + 0x480) == NULL) return;
        } else {
            FUN_0020d7f0(ped);
            FUN_0020d9b8(ped);
        }
        if (FUN_0020c310(ped) == 0 && *(s32*)(veh + 0x354) == 1) {
            u8* player = (u8*)FUN_0024a430();
            if (*(u8**)(player + 0x514) == veh &&
                (*(s32*)(ped + 0x8F4) != 2 || (*(u64*)(ped + 0x1D0) & 0x10000000ULL) == 0)) {
                FUN_003bb670(ped, 0x32, player);
            }
        }
        break;
    }
    case 0x40:
        if ((*(u16*)(*(u8**)(ped + 0x554) + 0x14) & 0x80) == 0) {
            if (FUN_002159a8(ped, *(void**)(ped + 0x50), 0x9C) == NULL) {
                FUN_00215928(ped, *(void**)(ped + 0x50), 0, 0x9C);
                FUN_00174a90(ped, 0x76);
            }
        } else {
            if (FUN_002159a8(ped, *(void**)(ped + 0x50), 0x9D) == NULL) {
                FUN_00215928(ped, *(void**)(ped + 0x50), 0, 0x9D);
                FUN_00214a90(ped, 0x76, 0x5DC);
            }
        }
        break;
    case 0x43:
        FUN_00300b88(ped);
        return;
    case 0x44:
        FUN_002026f0(ped);
        break;
    }
    FUN_001f4a70(ped);
    (*(void (**)(u8*, s32))(*(s32*)(ped + 0x5C) + 0x80))(ped, 0);
    if (((*(u64*)(ped + 0x1C8) & 0x8000000) != 0 || *(s8*)(ped + 0x78F) != 0) && D_00489F80 != 0) {
        if (*(s8*)(ped + 0x78F) != 0) (*(s8*)(ped + 0x78F))--;
        if ((D_004CD124 & 7) == 0) {
            f32 dx = *(f32*)(ped + 0x30) - D_006F4500;
            f32 dy = *(f32*)(ped + 0x34) - D_006F4504;
            f32 dz = *(f32*)(ped + 0x38) - D_006F4508;
            if (dx * dx + dy * dy + dz * dz < 2500.0f) {
                f32 a1 = (f32)(FUN_00408058() & 0x7F) * 0.0015f + 0.15f;
                f32 pos[3];
                pos[0] = *(f32*)(ped + 0x30) + (f32)(s32)((FUN_00408058() & 0x7F) - 0x40) * 0.007f;
                pos[1] = *(f32*)(ped + 0x34) + (f32)(s32)((FUN_00408058() & 0x7F) - 0x40) * 0.007f;
                pos[2] = *(f32*)(ped + 0x38) + 1.0f;
                FUN_003898e8(a1, 0.0f, 0.0f, -a1, 4.0f, 1.0f, 1, D_00489190, pos, 0xFF, 0xFF, 0, 0,
                             (FUN_00408058() & 0xFFF) + 2000);
            }
        }
    }
    FUN_00174858(ped);
    if (FUN_00219d50(ped) != 0 && *(void**)(ped + 0x480) == NULL) {
        if (*(s32*)(ped + 0x8A4) == 0x11 || *(s32*)(ped + 0x8A4) == 0x12) FUN_003021c0(ped);
        FUN_00219cb8(ped, 0);
    }
    if ((*(u64*)(ped + 0x1D0) & 0x4000000) != 0 && *(u8**)(ped + 0x480) != NULL &&
        *(s32*)(*(u8**)(ped + 0x480) + 0x384) != 0 && FUN_0020c310(ped) != 0 &&
        FUN_003e9840(*(void**)(ped + 0x480)) != 0 && (*(u64*)(ped + 0x1D0) & 0x8000000) == 0) {
        *(u64*)(ped + 0x1D0) |= 0x8000000ULL;
        FUN_00174a90(ped, 0x77);
    }
    if (*(s32*)(ped + 0x7A0) >= 0 && *(u32*)(ped + 0x7A4) < D_004CD104) {
        FUN_00174a90(ped, *(s16*)(ped + 0x7A0));
        *(u32*)(ped + 0x7A4) = 0;
        *(s32*)(ped + 0x7A0) = -1;
    }
    if (D_00486D94 != 0 && *(s32*)(ped + 0x550) == 4 && *(s32*)(ped + 0x2A4) == 0) {
        FUN_00211868(ped, FUN_0024a430());
    }
    if (FUN_0020c310(ped) == 0 && *(s32*)(ped + *(s8*)(ped + 0x789) * 0x1C + 0x578) == 0xB &&
        *(s32*)(ped + 0x8C4) != 0x10 && FUN_00219d50(ped) == 0) {
        FUN_002fa458(0.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x34);
    }
    if (bVar1) {
        void* mi = (*(void* (**)(u8*))(*(s32*)(ped + 0x5C) + 0x70))(ped);
        FUN_00123b78(mi, ped, &uStack_170);
    }
    u64 f = *(u64*)(ped + 0x1D8);
    *(u64*)(ped + 0x1D8) = (f & ~0x10000000ULL) | ((((f << 0x11) >> 0x20) & 1ULL) << 0x1C);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f4bf0);
#endif

// 0x001f93b0
#ifdef NON_MATCHING
s32 FUN_001f93b0(u8* ped, u8* ent, void* colPoint) {
    bool bVar1 = false;
    s32 lVar12 = 0;
    f32 fVar16 = D_004CD110 * -0.15f;
    if ((((*(s64*)(ped + 0x48) << 0x17) >> 0x20) & 1) == 0 && (*(u64*)(ped + 0xE8) & 0x800000000000ULL) == 0) {
        return 0;
    }
    if ((*(u64*)(ent + 0x48) & 0xE) == 4) {
        s32 vtype = *(s32*)(ent + 0x354);
        if (vtype == 1 || vtype == 2) bVar1 = true;
        else if (vtype == 8 && *(s32*)(ped + 0x8C4) == 0x3A) return 0;
    }
    if ((*(u64*)(ped + 0xE8) & 0x500000000000ULL) == 0 && (*(u64*)(ent + 0x48) & 0xE) != 6) {
        if ((((*(s64*)(ped + 0x48) << 0x16) >> 0x20) & 1) == 0) {
            *(void**)(ped + 0x514) = NULL;
            if ((*(u32*)(ped + 0x1C8) & 1) != 0) {
                *(u64*)(ped + 0x1C8) = (*(u64*)(ped + 0x1C8) & ~3ULL) | 2ULL;
            }
            *(u64*)(ped + 0x48) |= 0x400ULL;
            *(u64*)(ped + 0x1C8) &= ~0x100000000000000ULL;
            *(f32*)(ped + 0x1A0) += sqrtf(*(f32*)(ped + 0x140) * *(f32*)(ped + 0x140) + *(f32*)(ped + 0x144) * *(f32*)(ped + 0x144)) * D_004CD110;
            bool doGround = false;
            if (FUN_0020c310(ped) == 0) {
                if (*(f32*)(ped + 0x1A0) < 1.0f || (*(f32*)(ped + 0x1A0) < 2.0f && *(s32*)(ped + 0x8C4) == 5)) {
                    doGround = true;
                }
            }
            if (doGround) {
                f32 pos[3] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38)};
                f32 targetZ = pos[2] - 1.04f;
                if ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) != 0) pos[2] -= 0.25f;
                f32 hit[16];
                if (FUN_002b8d00(targetZ, pos, hit, ped + 0x160) != 0) {
                    u64 f = *(u64*)(ped + 0x1D0) & 0x20000000ULL;
                    *(u64*)(ped + 0x1C8) |= 0x100000000000000ULL;
                    if (f == 0 || hit[2] + 1.04f < *(f32*)(ped + 0x38)) {
                        *(f32*)(ped + 0x38) = hit[2] + 1.04f;
                        if (f != 0) *(u64*)(ped + 0x1D0) &= ~0x20000000ULL;
                    }
                    void* mi = (*(void* (**)(u8*))(*(s32*)(ped + 0x5C) + 0x70))(ped);
                    if (FUN_00125f78(mi) == 0 || *(f32*)(ped + 0x148) <= 0.0f) {
                        f32 vel[4] = {*(f32*)(ped + 0x140), *(f32*)(ped + 0x144), 0.0f, *(f32*)(ped + 0x14C)};
                        FUN_003562c0(ped, vel);
                        *(u64*)(ped + 0x1C8) |= 1ULL;
                    }
                } else {
                    *(u32*)(ped + 0x190) = 0;
                    *(u32*)(ped + 0x1A0) = 0;
                    *(u64*)(ped + 0x1D0) &= ~2ULL;
                }
            } else {
                *(u32*)(ped + 0x190) = 0;
                *(u32*)(ped + 0x1A0) = 0;
                *(u64*)(ped + 0x1D0) &= ~2ULL;
            }
        }
        if ((*(u64*)(ped + 0x1C8) & 0x100000000000000ULL) == 0) {
            f32 pz = *(f32*)(ped + 0x38) - 0.52f;
            u8* cm = *(u8**)(*(u32*)(*(s16*)(ent + 0x56) * 4 + (u8*)D_00486518) + 0x14);
            f32 rad = (*(f32*)(cm + 0xC) + 0.52f) - fVar16;
            if ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) != 0) {
                f32 dzOff = fVar16;
                if (bVar1) {
                    rad += fabsf(fVar16);
                    dzOff = fVar16 + fVar16;
                }
                pz += dzOff;
            }
            f32* c = (f32*)cm;
            f32 wx = *(f32*)(ent + 0x00) * c[0] + *(f32*)(ent + 0x10) * c[1] + *(f32*)(ent + 0x20) * c[2] + *(f32*)(ent + 0x30);
            f32 wy = *(f32*)(ent + 0x04) * c[0] + *(f32*)(ent + 0x14) * c[1] + *(f32*)(ent + 0x24) * c[2] + *(f32*)(ent + 0x34);
            f32 wz = *(f32*)(ent + 0x08) * c[0] + *(f32*)(ent + 0x18) * c[1] + *(f32*)(ent + 0x28) * c[2] + *(f32*)(ent + 0x38);
            f32 dx = *(f32*)(ped + 0x30) - wx, dy = *(f32*)(ped + 0x34) - wy, dz = pz - wz;
            if (dx * dx + dy * dy + dz * dz < rad * rad) {
                f32 pTop[3] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38)};
                f32 pBot[3] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38) - 1.04f};
                if ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) != 0) {
                    pBot[2] += fVar16;
                    pTop[2] -= 0.25f;
                }
                f32 scale = 1.0f;
                f32 hit[16];
                lVar12 = FUN_002b8508(pTop, ent, cm, hit, &scale, 0, 0, ped + 0x160);
                if (bVar1 && ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) != 0) && lVar12 == 0) {
                    pTop[2] = pBot[2];
                    pBot[2] += fVar16;
                    lVar12 = FUN_002b8508(pTop, ent, cm, hit, &scale, 0, 0, ped + 0x160);
                }
                if (lVar12 != 0) {
                    bool apply = true;
                    if ((*(u32*)(ped + 0x1C8) & 1) != 0) {
                        if (*(f32*)(ped + 0x38) >= hit[2] + 1.04f) {
                            if (!bVar1 || *(f32*)(ped + 0x38) >= hit[2] + 3.12f) apply = false;
                        }
                    }
                    if (apply) {
                        if ((*(u64*)(ent + 0x48) & 0xE) == 4 || (*(u64*)(ent + 0x48) & 0xE) == 8) {
                            *(u8**)(ped + 0x514) = ent;
                            if (ent != NULL) FUN_0036d480(ent, ped + 0x514);
                            *(f32*)(ped + 0x520) = hit[0] - *(f32*)(ent + 0x30);
                            *(f32*)(ped + 0x524) = hit[1] - *(f32*)(ent + 0x34);
                            *(f32*)(ped + 0x528) = hit[2] - *(f32*)(ent + 0x38);
                            *(u8**)(ped + 0x530) = ent;
                            if (ent != NULL) FUN_0036d480(ent, ped + 0x530);
                            *(u32*)(ped + 0x190) = 0;
                            if ((*(u64*)(ent + 0x48) & 0xE) == 4 && (*(s32*)(ent + 0x354) == 1 || *(s32*)(ent + 0x354) == 2)) {
                                *(u64*)(ped + 0x1C8) |= 0x1000000000000000ULL;
                            } else {
                                *(u64*)(ped + 0x1C8) &= ~0x1000000000000000ULL;
                            }
                        } else {
                            *(u8**)(ped + 0x530) = ent;
                            if (ent != NULL) FUN_0036d480(ent, ped + 0x530);
                            *(u64*)(ped + 0x1C8) &= ~0x1000000000000000ULL;
                            *(u64*)(ped + 0x1D0) &= ~0x10ULL;
                        }
                        u64 f29 = *(u64*)(ped + 0x1D0) & 0x20000000ULL;
                        if ((f29 == 0 || hit[2] + 1.04f < *(f32*)(ped + 0x38)) && *(s32*)(ped + 0x8C4) != 0x2C) {
                            *(f32*)(ped + 0x38) = hit[2] + 1.04f;
                            if (f29 != 0) *(u64*)(ped + 0x1D0) &= ~0x20000000ULL;
                        }
                        u8 surf = *(u8*)((u8*)hit + 0x32);
                        *(u8*)(ped + 0x137) = surf;
                        if (surf == 0x1A) {
                            *(u64*)(ped + 0x1D0) |= 2ULL;
                            *(f32*)(ped + 0x120) = hit[8];
                            *(f32*)(ped + 0x124) = hit[9];
                            *(f32*)(ped + 0x128) = hit[10];
                            *(f32*)(ped + 0x12C) = hit[11];
                        }
                        void* assoc = FUN_002159a8(ped, *(void**)(ped + 0x50), 0x8B);
                        if ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) == 0) {
                            f32 vx = *(f32*)(ped + 0x140), vy = *(f32*)(ped + 0x144);
                            f32 hspd = sqrtf(vx * vx + vy * vy);
                            if ((hspd > 0.66f && (*(u64*)(ped + 0x1D0) & 0x2000000000ULL) == 0) || *(f32*)(ped + 0x148) < -0.25f) {
                                if (*(u8**)(ped + 0x854) != ent) {
                                    f32 over = hspd - 0.25f;
                                    f32 fallDmg = (over > 0.0f) ? over * 100.0f : 0.0f;
                                    f32 totDmg = fallDmg;
                                    if (*(f32*)(ped + 0x148) < -0.25f) totDmg += (-0.25f - *(f32*)(ped + 0x148)) * 300.0f;
                                    u32 dir = 2;
                                    if (vx > 0.01f || vx < -0.01f || vy > 0.01f || vy < -0.01f) {
                                        f32 vdir[3] = {-vx, -vy, -*(f32*)(ped + 0x148)};
                                        dir = FUN_001fbbf0(ped, vdir);
                                    }
                                    if (FUN_0036c650(surf) != 0) totDmg *= 0.5f;
                                    FUN_001d7940(totDmg, ped, ent, 0x2F, 0, dir, 0);
                                    if (FUN_0020c310(ped) != 0 && fallDmg > 5.0f) {
                                        FUN_00174a90(ped, 0x69);
                                        FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x24);
                                    }
                                }
                            } else if ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) == 0 && assoc != NULL &&
                                       *(f32*)(ped + 0x148) < D_004CD110 * -0.016f) {
                                FUN_001d7940(15.0f, ped, ent, 0x2F, 0, 2, 0);
                            }
                        }
                        void* mi = (*(void* (**)(u8*))(*(s32*)(ped + 0x5C) + 0x70))(ped);
                        if (FUN_00125f78(mi) == 0 || *(f32*)(ped + 0x148) <= 0.0f) {
                            f32 vel[4] = {*(f32*)(ped + 0x140), *(f32*)(ped + 0x144), 0.0f, *(f32*)(ped + 0x14C)};
                            FUN_003562c0(ped, vel);
                            *(u64*)(ped + 0x1C8) |= 1ULL;
                        }
                    }
                } else {
                    *(u64*)(ped + 0x1C8) &= ~0x1000000000000000ULL;
                }
            }
        }
    }
    s32 numCol = FUN_002b8ed0(ped, *(void**)(*(u32*)(*(s16*)(ped + 0x56) * 4 + (u8*)D_00486518) + 0x14),
                              ent, *(void**)(*(u32*)(*(s16*)(ent + 0x56) * 4 + (u8*)D_00486518) + 0x14),
                              colPoint, 0, 0);
    s32 res = numCol;
    if (*(s16*)(ent + 0x56) == 0x159 && *(s32*)(ped + 0x8C4) != 0x3A) res = 0;
    if (res > 0 || lVar12 != 0) {
        FUN_0034a930(ped, ent);
        if ((*(u64*)(ent + 0x48) & 0xE) != 2) FUN_0034a930(ent, ped);
        if (res > 0 && ((*(u64*)(ent + 0x48) & 0xE) == 2 || (*(u64*)(ent + 0x48) & 0x80000000800ULL) != 0)) {
            *(u64*)(ped + 0x48) |= 0x200000000ULL;
        }
    }
    if (((*(u64*)(ent + 0x48) & 0xE) == 2 || (*(u64*)(ent + 0x48) & 0x80000000800ULL) != 0) &&
        ((((*(s64*)(ped + 0x1C8) << 0x1F) >> 0x20) & 1) != 0) && res > 0) {
        f32* cp = (f32*)((u8*)colPoint + 0x20);
        for (s32 i = 0; i < res; i++, cp += 0x10) {
            f32 nx = cp[0], ny = cp[1], nz = cp[2];
            if (nz < -0.99f && FUN_0020c310(ped) != 0) {
                f32 vx = *(f32*)(ped + 0x140), vy = *(f32*)(ped + 0x144);
                f32 h = sqrtf(vx * vx + vy * vy);
                if (h < 0.001f) h = 0.001f;
                nx = -vx / h; ny = -vy / h;
                *(u64*)(ped + 0x1D0) |= 0x20000000ULL;
                *(f32*)(ped + 0x38) -= 0.05f;
                if (nz < 0.0f && nz > -1.0f) nz = 0.0f;
            } else {
                f32 h = sqrtf(nx * nx + ny * ny);
                if (h != 0.0f) { nx /= h; ny /= h; }
            }
            f32 l2 = nx * nx + ny * ny + nz * nz;
            if (l2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(l2);
                nx *= inv; ny *= inv; nz *= inv;
            } else nx = 1.0f;
            cp[0] = nx; cp[1] = ny; cp[2] = nz;
            if (*(u8*)((u8*)cp + 0x12) == 0x1A) *(u64*)(ped + 0x1D0) |= 2ULL;
        }
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f93b0);
#endif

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
#ifdef NON_MATCHING
void FUN_001fa930(u8* ped) {
    s32 st = *(s32*)(ped + 0x8C4);
    if (st == 0x38 || st == 0x3D || st == 0x3F || st == 0x2E || st == 0x2D || st == 0x30) return;
    bool bVar6 = false, bVar5 = false;
    u32* assocList = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    u32* piVar12 = NULL;
    f32 fStack_d0[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 fStack_c0[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    bool bVar4 = (*(void**)(ped + 0x554) != *(void**)(D_004CD320 + 0x9C));
    if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) != 0) {
        u32 t = *(u32*)(ped + 0x6E8);
        if (t != 0 && t < 300) {
            *(u32*)(ped + 0x6E8) = t - 1;
            if (t - 1 == 0) *(u64*)(ped + 0x1D8) &= ~0x3000ULL;
        }
    }
    if ((*(u32*)(ped + 0x1C8) & 1) == 0) return;
    if (*(s32*)(ped + 0x8D4) == 5) {
        for (u32* a = assocList; a != NULL; a = (u32*)*a) {
            if ((*(u8*)((u8*)a + 9) & 1) != 0) piVar12 = a;
        }
    } else {
        for (u32* a = assocList; a != NULL; a = (u32*)*a) {
            s16 id = (s16)a[0xC];
            if (id == 2 || id == 3 || id == 4 || id == 5) piVar12 = a;
        }
    }
    f32 spd = sqrtf(*(f32*)(ped + 0x140) * *(f32*)(ped + 0x140) + *(f32*)(ped + 0x144) * *(f32*)(ped + 0x144) + *(f32*)(ped + 0x148) * *(f32*)(ped + 0x148));
    if (piVar12 != NULL) {
        f32 t = *(f32*)(piVar12 + 10);
        f32 mid = *(f32*)(piVar12[8] + 0x20) * 0.5f + 0.06666667f;
        f32 step = *(f32*)(piVar12 + 3);
        if (bVar4) {
            if (t >= 0.06666667f && t - step < 0.06666667f) {
                if (spd > 0.03f) FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x21);
                FUN_001fa740(ped, fStack_c0, 9);
                bVar5 = true;
                f32 pos[4] = {fStack_c0[0] + *(f32*)(ped + 0x10) * 0.2f, fStack_c0[1] + *(f32*)(ped + 0x14) * 0.2f, (fStack_c0[2] - 0.1f) + *(f32*)(ped + 0x18) * 0.2f, fStack_c0[3]};
                if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) != 0) {
                    if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) == 0x1000ULL) {
                        FUN_003898e8(*(f32*)(ped + 0x10) * 0.16f, *(f32*)(ped + 0x14) * 0.16f, *(f32*)(ped + 0x00) * 0.16f, *(f32*)(ped + 0x04) * 0.16f, 4.0f, 1.0f, 1, D_00489194, pos, 0xFF, 100, 0, 0, 3000);
                    }
                    u32 tm = *(u32*)(ped + 0x6E8);
                    if (tm < 0x15) { *(u32*)(ped + 0x6E8) = 0; *(u64*)(ped + 0x1D8) &= ~0x3000ULL; }
                    else *(u32*)(ped + 0x6E8) = tm - 0x14;
                }
                if (*(u8*)(ped + 0x137) == 0x12 || *(u8*)(ped + 0x137) == 0x21) {
                    FUN_003898e8(*(f32*)(ped + 0x10) * -0.26f, *(f32*)(ped + 0x14) * -0.26f, *(f32*)(ped + 0x00) * 0.1f, *(f32*)(ped + 0x04) * 0.1f, 4.0f, 1.0f, 1, D_0048916C, pos, 0x32, 0xFA, 0xFA, 0x32, 5000);
                }
                if ((D_004CD144 <= 0.1f || FUN_0040d478() != 0 || FUN_0040d490() != 0) && FUN_0020c310(ped) != 0) {
                    FUN_001fa600(0.0f, ped, pos, 4);
                }
            } else if (t >= mid && t - step < mid) {
                if (spd > 0.03f) FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x22);
                FUN_001fa740(ped, fStack_d0, 10);
                bVar6 = true;
                f32 pos[4] = {fStack_d0[0] + *(f32*)(ped + 0x10) * 0.2f, fStack_d0[1] + *(f32*)(ped + 0x14) * 0.2f, (fStack_d0[2] - 0.1f) + *(f32*)(ped + 0x18) * 0.2f, fStack_d0[3]};
                if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) != 0) {
                    if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) == 0x1000ULL) {
                        FUN_003898e8(*(f32*)(ped + 0x10) * 0.12f, *(f32*)(ped + 0x14) * 0.12f, *(f32*)(ped + 0x00) * 0.12f, *(f32*)(ped + 0x04) * 0.12f, 4.0f, 1.0f, 1, D_00489194, pos, 0xFF, 100, 0, 0, 3000);
                    }
                    u32 tm = *(u32*)(ped + 0x6E8);
                    if (tm < 0x15) { *(u32*)(ped + 0x6E8) = 0; *(u64*)(ped + 0x1D8) &= ~0x3000ULL; }
                    else *(u32*)(ped + 0x6E8) = tm - 0x14;
                }
                if (*(u8*)(ped + 0x137) == 0x12 || *(u8*)(ped + 0x137) == 0x21) {
                    FUN_003898e8(*(f32*)(ped + 0x10) * -0.26f, *(f32*)(ped + 0x14) * -0.26f, *(f32*)(ped + 0x00) * 0.14f, *(f32*)(ped + 0x04) * 0.14f, 4.0f, 1.0f, 1, D_0048916C, pos, 0x32, 0xFA, 0xFA, 0x32, 5000);
                }
                if (D_004CD144 <= 0.1f || FUN_0040d478() != 0 || FUN_0040d490() != 0) {
                    if (FUN_0020c310(ped) != 0) FUN_001fa600(0.0f, ped, pos, 4);
                } else {
                    FUN_001fa480(0.15f, ped, pos, 4);
                }
            }
        } else {
            f32 mid2 = ((s16)piVar12[0xC] == 2) ? 0.53333336f : 0.33333334f;
            f32 vol = 1.0f;
            switch (FUN_0036c558(*(u8*)(ped + 0x137))) {
            case 3:
                if ((FUN_00408058() & 0x7F) == 0) FUN_002022f0(ped, 0, 0x1E, 0);
                else { *(f32*)(ped + 0x318) *= 0.5f; *(f32*)(ped + 0x31C) *= 0.5f; }
                vol = 0.5f; break;
            case 4:
                if ((FUN_00408058() & 0x3F) == 0) FUN_002022f0(ped, 0, 0x1E, 0);
                else { *(f32*)(ped + 0x318) *= 0.2f; *(f32*)(ped + 0x31C) *= 0.2f; }
                vol = 0.2f; break;
            case 5:
                vol = 0.2f;
                *(f32*)(ped + 0x318) *= 0.3f; *(f32*)(ped + 0x31C) *= 0.3f;
                break;
            }
            if (vol > 0.2f && ((t > 0.0f && t - step <= 0.0f) || (t > mid2 && t - step <= mid2))) {
                FUN_002fa458((f32)(((s32)(s16)piVar12[0xC] << 8) | ((s32)(vol * 127.0f) & 0xFF)), 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0xBE);
            }
        }
        *(f32*)(ped + 0x8FC) = *(f32*)(piVar12 + 10);
    } else {
        *(f32*)(ped + 0x8FC) = 10.0f;
        if (FUN_0020c310(ped) != 0 && (*(u64*)(ped + 0x1C8) & 0x2000) != 0) {
            if (!bVar5) FUN_001fa740(ped, fStack_c0, 9);
            f32 pos1[4] = {fStack_c0[0] + *(f32*)(ped + 0x10) * 0.2f, fStack_c0[1] + *(f32*)(ped + 0x14) * 0.2f, (fStack_c0[2] - 0.1f) + *(f32*)(ped + 0x18) * 0.2f, fStack_c0[3]};
            if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) != 0) {
                if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) == 0x1000ULL) {
                    FUN_003898e8(*(f32*)(ped + 0x10) * 0.16f, *(f32*)(ped + 0x14) * 0.16f, *(f32*)(ped + 0x00) * 0.16f, *(f32*)(ped + 0x04) * 0.16f, 4.0f, 1.0f, 1, D_00489194, pos1, 0xFF, 100, 0, 0, 3000);
                }
                u32 tm = *(u32*)(ped + 0x6E8);
                if (tm < 0x15) { *(u32*)(ped + 0x6E8) = 0; *(u64*)(ped + 0x1D8) &= ~0x3000ULL; }
                else *(u32*)(ped + 0x6E8) = tm - 0x14;
            }
            if (bVar4 && (*(u8*)(ped + 0x137) == 0x12 || *(u8*)(ped + 0x137) == 0x21)) {
                FUN_003898e8(*(f32*)(ped + 0x10) * -0.26f, *(f32*)(ped + 0x14) * -0.26f, *(f32*)(ped + 0x00) * 0.14f, *(f32*)(ped + 0x04) * 0.14f, 4.0f, 1.0f, 1, D_0048916C, pos1, 5, 0xFA, 0xFA, 0x32, 5000);
            }
            if (!bVar6) FUN_001fa740(ped, fStack_d0, 10);
            f32 pos2[4] = {fStack_d0[0] + *(f32*)(ped + 0x10) * 0.2f, fStack_d0[1] + *(f32*)(ped + 0x14) * 0.2f, (fStack_d0[2] - 0.1f) + *(f32*)(ped + 0x18) * 0.2f, fStack_d0[3]};
            if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) != 0) {
                if ((*(u64*)(ped + 0x1D8) & 0x3000ULL) == 0x1000ULL) {
                    FUN_003898e8(*(f32*)(ped + 0x10) * 0.12f, *(f32*)(ped + 0x14) * 0.12f, *(f32*)(ped + 0x00) * 0.12f, *(f32*)(ped + 0x04) * 0.12f, 4.0f, 1.0f, 1, D_00489194, pos2, 0xFF, 100, 0, 0, 3000);
                }
                u32 tm = *(u32*)(ped + 0x6E8);
                if (tm < 0x15) { *(u32*)(ped + 0x6E8) = 0; *(u64*)(ped + 0x1D8) &= ~0x3000ULL; }
                else *(u32*)(ped + 0x6E8) = tm - 0x14;
            }
            if (bVar4 && (*(u8*)(ped + 0x137) == 0x12 || *(u8*)(ped + 0x137) == 0x21)) {
                FUN_003898e8(*(f32*)(ped + 0x10) * -0.26f, *(f32*)(ped + 0x14) * -0.26f, *(f32*)(ped + 0x00) * 0.14f, *(f32*)(ped + 0x04) * 0.14f, 4.0f, 1.0f, 1, D_0048916C, pos2, 5, 0xFA, 0xFA, 0x32, 5000);
            }
        }
    }
    if (*(u8*)(ped + 0x137) != 0x13) return;
    u32 col = 0xC4FFFFFF;
    f32 vx = *(f32*)(ped + 0x140), vy = *(f32*)(ped + 0x144);
    f32 spd2 = vx * vx + vy * vy;
    if (spd2 > 0.0009f && ((D_004CD124 ^ 1) & 1) != 0 && spd2 > 0.0169f) {
        f32 sz = sqrtf(spd2) * 2.0f;
        if (sz < 0.25f) sz = 0.25f;
        if (sz > 0.75f) sz = 0.75f;
        f32 pos[3] = {*(f32*)(ped + 0x30) + *(f32*)(ped + 0x10) * 0.3f, *(f32*)(ped + 0x34) + *(f32*)(ped + 0x14) * 0.3f, (*(f32*)(ped + 0x38) + *(f32*)(ped + 0x18) * 0.3f) - 1.2f};
        f32 dir[3] = {vx * -0.75f, vy * -0.75f, FUN_004080b8() * 0.02f + 0.01f};
        u8 rgba[4];
        FUN_003287d8(rgba, 0, 0, 0, 0);
        FUN_001e9078(sz * 0.5f, 0x2C, pos, dir, 0, rgba, 0, 0, 0);
        FUN_001e9078(sz, 0x42, pos, dir, 0, &col, 0, 0, 0);
    }
    if (*(s32*)(ped + 0x8C4) == 0x2B || *(s32*)(ped + 0x8C4) == 0x2C) {
        f32 pos[4] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38) - 0.1f, *(f32*)(ped + 0x3C)};
        f32 dir[3] = {0.0f, 0.0f, 0.075f};
        u8 rgba[8];
        FUN_003287d8(rgba, 0, 0, 0, 0);
        FUN_001e9078(0.005f, 0x2C, pos, dir, 0, rgba, 0, 0, 0);
        dir[0] += FUN_004080b8() * 0.1f - 0.05f;
        dir[1] += FUN_004080b8() * 0.1f - 0.05f;
        dir[2] -= FUN_004080b8() * 0.025f + 0.025f;
        FUN_001e9078(0.5f, 0x42, pos, dir, 0, &col, 0, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa930);
#endif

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
#ifdef NON_MATCHING
void FUN_001fbcb0(u8* ped, u8* ent) {
    if (FUN_00204830(ped) != 0 && (*(u64*)(ent + 0x48) & 0xE) != 2 && (*(u64*)(ent + 0x48) & 0xE) != 0xA) {
        *(u32*)(ped + 0x81C) = FUN_0030c984((f32)D_004CD104 + 200.0f);
        return;
    }
    u8* cm = *(u8**)(*(u32*)(*(s16*)(ent + 0x56) * 4 + (u8*)D_00486518) + 0x14);
    f32 minX = *(f32*)(cm + 0x10), minY = *(f32*)(cm + 0x14), minZ = *(f32*)(cm + 0x18);
    f32 maxX = *(f32*)(cm + 0x20), maxY = *(f32*)(cm + 0x24), maxZ = *(f32*)(cm + 0x28);
    f32 cx = (minX + maxX) * 0.5f, cy = (minY + maxY) * 0.5f, cz = (minZ + maxZ) * 0.5f;
    f32 maxD = 8.0f;
    f32 m[12];
    for (s32 i = 0; i < 3; i++) {
        m[i*3+0] = *(f32*)(ent + i*0x10 + 0);
        m[i*3+1] = *(f32*)(ent + i*0x10 + 4);
        m[i*3+2] = *(f32*)(ent + i*0x10 + 8);
    }
    m[9] = *(f32*)(ent + 0x30); m[10] = *(f32*)(ent + 0x34); m[11] = *(f32*)(ent + 0x38);
    f32 entAng = 0.0f;
    if (-*(f32*)(ent + 0x10) != 0.0f || *(f32*)(ent + 0x14) != 0.0f) {
        entAng = FUN_0044a648(-*(f32*)(ent + 0x10), *(f32*)(ent + 0x14));
    }
    s32 ms = *(s32*)(ped + 0x8D4);
    if (ms == 1 || ms == 0) return;
    if (*(s32*)(ped + 0x8F4) != 2 && *(s16*)(ent + 0x56) == *(u16*)(D_0048A040 + 0x36)) {
        bool b = (ms == 4 || ms == 5);
        FUN_00205c20(ped, ent, 5000);
        *(u64*)(ped + 0x1C8) |= 0x40000000ULL;
        FUN_00218750(ped);
        if (!b) FUN_001ef918(ped, 2);
        return;
    }
    minX -= 0.35f; maxX += 0.35f; minY -= 0.35f; maxY += 0.35f;
    f32 probeR = (maxY - minY) * 0.1f;
    if (probeR < 0.5f) probeR = 0.5f;
    if ((maxZ - minZ) * 0.5f < probeR) probeR = (maxZ - minZ) * 0.5f;
    if ((maxX - minX) * 0.5f < probeR) probeR = (maxX - minX) * 0.5f;
    bool flipped = (m[8] < 0.0f);
    u16 mid = *(u16*)(ent + 0x56);
    f32 tgt[3];
    if (mid == *(u16*)(D_0048A040 + 2) || mid == *(u16*)(D_0048A040 + 10) || mid == *(u16*)(D_0048A040 + 0xC)) {
        probeR = 0.4f;
        if (m[8] > 0.57f) {
            f32 lx = maxX - 0.25f;
            maxD = 0.75f;
            tgt[0] = *(f32*)(ent + 0x00)*lx + *(f32*)(ent + 0x10)*cy + *(f32*)(ent + 0x20)*cz + *(f32*)(ent + 0x30);
            tgt[1] = *(f32*)(ent + 0x04)*lx + *(f32*)(ent + 0x14)*cy + *(f32*)(ent + 0x24)*cz + *(f32*)(ent + 0x34);
            tgt[2] = *(f32*)(ent + 0x08)*lx + *(f32*)(ent + 0x18)*cy + *(f32*)(ent + 0x28)*cz + *(f32*)(ent + 0x38);
        } else {
            f32 mn = (minY < minX) ? minY : minX;
            f32 mx = (maxX < maxY) ? maxY : maxX;
            minX = mn * 1.2f; maxX = mx * 1.2f; minY = minZ * 1.2f; maxY = maxZ * 1.2f;
            if (-m[6] != 0.0f || m[7] != 0.0f) entAng = FUN_0044a648(-m[6], m[7]);
            f32 sz = FUN_0044a0e0(entAng), cz2 = FUN_0044a2d0(entAng);
            m[0] = sz; m[1] = cz2; m[2] = 0.0f;
            m[3] = -cz2; m[4] = sz; m[5] = 0.0f;
            m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
            m[9] = *(f32*)(ent + 0x30); m[10] = *(f32*)(ent + 0x34); m[11] = *(f32*)(ent + 0x38);
            tgt[0] = m[9]; tgt[1] = m[10]; tgt[2] = m[11];
        }
        flipped = false;
    } else {
        tgt[0] = *(f32*)(ent + 0x00)*cx + *(f32*)(ent + 0x10)*cy + *(f32*)(ent + 0x20)*cz + *(f32*)(ent + 0x30);
        tgt[1] = *(f32*)(ent + 0x04)*cx + *(f32*)(ent + 0x14)*cy + *(f32*)(ent + 0x24)*cz + *(f32*)(ent + 0x34);
        tgt[2] = *(f32*)(ent + 0x08)*cx + *(f32*)(ent + 0x18)*cy + *(f32*)(ent + 0x28)*cz + *(f32*)(ent + 0x38);
    }
    f32 dx = tgt[0] - *(f32*)(ped + 0x30), dy = tgt[1] - *(f32*)(ped + 0x34);
    f32 prevDest = *(f32*)(ped + 0x8E4);
    f32 angToTgt = (-dx != 0.0f || dy != 0.0f) ? FUN_0044a648(-dx, dy) : 0.0f;
    f32 dAng = FUN_00369178(entAng - angToTgt);
    f32 boxAng = ((maxX - minX) != 0.0f || (maxY - minY) != 0.0f) ? FUN_0044a648(maxX - minX, maxY - minY) : 0.0f;
    f32 speedMul = 0.0f;
    if (FUN_0020c310(ped) == 0) {
        if (ms == 4 || ms == 5) speedMul = 0.5f;
        else if (ms == 2 || ms == 6) speedMul = 2.0f;
    } else {
        u8* p = (u8*)FUN_0024a430();
        if (*(f32*)(p + 0xC64) > 0.0f) speedMul = 2.0f / *(f32*)(p + 0xC64);
    }
    bool bVar5 = false, bVar2 = false;
    if (FUN_00218990(ped) == ent && (*(u64*)(ent + 0x48) & 0xE) == 4 &&
        (*(s32*)(ped + 0x8A4) == 0x12 || *(s32*)(ped + 0x8A4) == 0x11 || *(s32*)(ped + 0x8A4) == 0x1F)) {
        bVar5 = true;
        if (FUN_0020c310(ped) != 0) speedMul = 0.0f;
        bVar2 = (*(u64*)(ent + 0x260) & 0x1000000000000ULL) != 0;
    }
    u8 corners[4] = {0, 0, 0, 0};
    if (*(u32*)(ped + 0x564) < D_004CD104 || *(u8**)(ped + 0x560) != ent) {
        bool bVar4 = ((*(u64*)(ent + 0x48) & 0xE) == 4 && !flipped);
        if (bVar4) {
            f32 lx[4] = {minX + probeR*0.7f, maxX - probeR*0.7f, maxX - probeR*0.7f, minX + probeR*0.7f};
            f32 ly[4] = {maxY - probeR*0.7f, maxY - probeR*0.7f, minY + probeR*0.7f, minY + probeR*0.7f};
            f32 cpos[4][3];
            for (s32 i = 0; i < 4; i++) {
                cpos[i][0] = m[0]*lx[i] + m[3]*ly[i] + m[9];
                cpos[i][1] = m[1]*lx[i] + m[4]*ly[i] + m[10];
                cpos[i][2] = m[2]*lx[i] + m[5]*ly[i] + m[11] + 0.6f;
                void* hit = (void*)FUN_00197908(probeR, cpos[i], ent, 1, 1, 0, 1, 0, 0);
                if (hit != NULL) {
                    u64 t = *(u64*)((u8*)hit + 0x48) & 0xE;
                    corners[i] = (t == 2) ? 1 : ((t == 4) ? 2 : 3);
                }
            }
            u8 colPt[64];
            void* hitEnt = NULL;
            if (corners[0] == 0 && corners[1] == 0) {
                f32 p1[3] = {m[0]*(minX-0.3f) + m[3]*(maxY+0.3f) + m[9], m[1]*(minX-0.3f) + m[4]*(maxY+0.3f) + m[10], m[2]*(minX-0.3f) + m[5]*(maxY+0.3f) + m[11]};
                f32 p2[3] = {m[0]*(maxX+0.3f) + m[3]*(maxY+0.3f) + m[9], m[1]*(maxX+0.3f) + m[4]*(maxY+0.3f) + m[10], m[2]*(maxX+0.3f) + m[5]*(maxY+0.3f) + m[11]};
                if (FUN_001908c0(p1, p2, colPt, &hitEnt, 1, 1, 0, 1) != 0) {
                    u64 t = *(u64*)((u8*)hitEnt + 0x48) & 0xE;
                    u8 v = (t == 4) ? 2 : ((t == 2) ? 1 : 3);
                    corners[0] = v; corners[1] = v;
                }
            }
            if (corners[2] == 0 && corners[3] == 0) {
                f32 p1[3] = {m[0]*(maxX+0.3f) + m[3]*(minY-0.3f) + m[9], m[1]*(maxX+0.3f) + m[4]*(minY-0.3f) + m[10], m[2]*(maxX+0.3f) + m[5]*(minY-0.3f) + m[11]};
                f32 p2[3] = {m[0]*(minX-0.3f) + m[3]*(minY-0.3f) + m[9], m[1]*(minX-0.3f) + m[4]*(minY-0.3f) + m[10], m[2]*(minX-0.3f) + m[5]*(minY-0.3f) + m[11]};
                if (FUN_001908c0(p1, p2, colPt, &hitEnt, 1, 1, 0, 1) != 0) {
                    u64 t = *(u64*)((u8*)hitEnt + 0x48) & 0xE;
                    u8 v = (t == 4) ? 2 : ((t == 2) ? 1 : 3);
                    corners[2] = v; corners[3] = v;
                }
            }
        }
        if (corners[0] && corners[1] && corners[2] && corners[3]) bVar4 = false;
        if (!bVar4) {
            *(u16*)(ped + 0x47E) = 0;
        } else {
            f32 diff = FUN_00369178(*(f32*)(ped + 0x8E4) - angToTgt);
            u16 dirChoice = 0;
            if (fabsf(dAng) < boxAng) {
                if (!bVar5 && *(s16*)(ped + 0x8F2) != 10 && *(s16*)(ped + 0x8F2) != 0xB && diff <= 0.0f) {
                    if (corners[2] == 1 || (corners[2] != 0 && corners[0] == 0 && corners[3] == 0)) dirChoice = 1;
                } else {
                    if (corners[3] == 1 || (corners[3] != 0 && corners[1] == 0 && corners[2] == 0)) dirChoice = 2;
                }
            } else if (fabsf(dAng) > 3.1415927f - boxAng) {
                if (!bVar5 && *(s16*)(ped + 0x8F2) != 10 && *(s16*)(ped + 0x8F2) != 0xB && diff >= 0.0f) {
                    if (corners[1] == 1 || (corners[1] != 0 && corners[0] == 0 && corners[3] == 0)) dirChoice = 4;
                } else {
                    if (corners[0] == 1 || (corners[0] != 0 && corners[1] == 0 && corners[2] == 0)) dirChoice = 3;
                }
            } else if ((dAng > 0.0f && !flipped) || (dAng <= 0.0f && flipped)) {
                if (!bVar5 || (*(s16*)(ped + 0x8F2) != 10 && *(s16*)(ped + 0x8F2) != 0xB)) {
                    if (diff <= 0.0f) {
                        if (corners[3] == 1 || (corners[3] != 0 && corners[0] == 0 && corners[1] == 0) ||
                            corners[2] == 1 || (corners[2] != 0 && corners[0] == 0 && corners[1] == 0)) dirChoice = 2;
                    } else {
                        if (corners[0] == 1 || (corners[0] != 0 && corners[2] == 0 && corners[3] == 0) ||
                            corners[1] == 1 || (corners[1] != 0 && corners[2] == 0 && corners[3] == 0)) dirChoice = 3;
                    }
                }
            } else {
                if (!bVar5 || (*(s16*)(ped + 0x8F2) != 8 && *(s16*)(ped + 0x8F2) != 9)) {
                    if (diff < 0.0f) {
                        if (corners[1] == 1 || (corners[1] != 0 && corners[2] == 0 && corners[3] == 0) ||
                            corners[0] == 1 || (corners[0] != 0 && corners[2] == 0 && corners[3] == 0)) dirChoice = 4;
                    } else {
                        if (corners[2] == 1 || (corners[2] != 0 && corners[0] == 0 && corners[1] == 0) ||
                            corners[3] == 1 || (corners[3] != 0 && corners[0] == 0 && corners[1] == 0)) dirChoice = 1;
                    }
                }
            }
            *(u16*)(ped + 0x47E) = dirChoice;
        }
        *(u8**)(ped + 0x560) = ent;
        FUN_0036d480(ent, ped + 0x560);
        *(u32*)(ped + 0x564) = D_004CD104 + (FUN_00408058() & 0xFF) + 0x200;
    }
    f32 cxOut, cyOut;
    if (fabsf(dAng) < boxAng) {
        if (bVar5) {
            s16 door = *(s16*)(ped + 0x8F2);
            if (bVar2 && (door == 0xB || door == 9)) return;
            if (door == 10 || door == 0xB || (corners[2] != 0 && corners[3] == 0)) {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 1.5707964f);
                cxOut = minX; cyOut = minY;
            } else {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng - 1.5707964f);
                cxOut = maxX; cyOut = minY;
            }
        } else {
            s16 c = *(s16*)(ped + 0x47E);
            if (c == 1 || c == 4 || (c == 0 && FUN_00369178(*(f32*)(ped + 0x8E4) - angToTgt) > 0.0f)) {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 1.5707964f);
                cxOut = minX; cyOut = minY;
            } else {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng - 1.5707964f);
                cxOut = maxX; cyOut = minY;
            }
        }
    } else if (fabsf(dAng) <= 3.1415927f - boxAng) {
        if (dAng > 0.0f) {
            if (bVar5) {
                s16 door = *(s16*)(ped + 0x8F2);
                if (bVar2 && (door == 0xB || door == 9)) {
                    *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 3.1415927f);
                    cxOut = minX; cyOut = minY;
                    goto lbl_got_corner;
                }
                if (door == 10 || (door == 0xB && !bVar2)) return;
            }
            u32 c = *(u16*)(ped + 0x47E);
            if (c - 1 > 1 && (c != 0 || FUN_00369178(*(f32*)(ped + 0x8E4) - angToTgt) <= 0.0f)) {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 3.1415927f);
                cxOut = minX; cyOut = minY;
            } else {
                *(f32*)(ped + 0x8E4) = entAng;
                cxOut = minX; cyOut = maxY;
            }
        } else {
            if (bVar5) {
                s16 door = *(s16*)(ped + 0x8F2);
                if (bVar2 && (door == 9 || door == 0xB)) {
                    *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 3.1415927f);
                    cxOut = maxX; cyOut = minY;
                    goto lbl_got_corner;
                }
                if (door == 8 || (door == 9 && !bVar2)) return;
            }
            u32 c = *(u16*)(ped + 0x47E);
            if (c - 3 < 2 || (c == 0 && FUN_00369178(*(f32*)(ped + 0x8E4) - angToTgt) > 0.0f)) {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 3.1415927f);
                cxOut = maxX; cyOut = minY;
            } else {
                *(f32*)(ped + 0x8E4) = entAng;
                cxOut = maxX; cyOut = maxY;
            }
        }
    } else {
        if (bVar5 && (!bVar2 || (*(s16*)(ped + 0x8F2) != 0xB && *(s16*)(ped + 0x8F2) != 9))) {
            s16 door = *(s16*)(ped + 0x8F2);
            if (door == 10 || door == 0xB || (corners[1] != 0 && corners[0] == 0)) {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 1.5707964f);
                cxOut = minX; cyOut = maxY;
            } else {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng - 1.5707964f);
                cxOut = maxX; cyOut = maxY;
            }
        } else {
            u32 c = *(u16*)(ped + 0x47E);
            if (c - 2 < 2 || (c == 0 && FUN_00369178(*(f32*)(ped + 0x8E4) - angToTgt) > 0.0f)) {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng - 1.5707964f);
                cxOut = maxX; cyOut = maxY;
            } else {
                *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 1.5707964f);
                cxOut = minX; cyOut = maxY;
            }
        }
    }
lbl_got_corner:
    if (flipped) cxOut = -cxOut;
    f32 wx = m[0]*cxOut + m[3]*cyOut + m[9];
    f32 wy = m[1]*cxOut + m[4]*cyOut + m[10];
    *(f32*)(ped + 0x814) = wx;
    *(f32*)(ped + 0x818) = wy;
    f32 ddx = wx - *(f32*)(ped + 0x30), ddy = wy - *(f32*)(ped + 0x34);
    f32 r = FUN_00369178((-ddx != 0.0f || ddy != 0.0f) ? FUN_0044a648(-ddx, ddy) : 0.0f);
    *(f32*)(ped + 0x8E4) = r;
    if (r == *(f32*)(ped + 0x8E0) && (*(u64*)(ped + 0x1C8) & 0x8000ULL) != 0) {
        if (r == prevDest) *(f32*)(ped + 0x8E4) = FUN_00369178(entAng + 3.1415927f);
        else *(f32*)(ped + 0x8E4) = prevDest;
    }
    f32 dist = sqrtf(ddx * ddx + ddy * ddy);
    if (dist <= 0.5f) dist = 0.5f;
    if (dist > maxD) dist = maxD;
    *(u32*)(ped + 0x81C) = FUN_0030c984((f32)D_004CD104 + dist * speedMul * 280.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbcb0);
#endif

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
#ifdef NON_MATCHING
void FUN_001fde18(u8* assoc, u8* ped) {
    u8* veh = *(u8**)(ped + 0x480);
    bool bVar2 = false;
    *(u64*)(ped + 0x48) = (*(u64*)(ped + 0x48) & ~0x200ULL) | 0x200ULL;
    *(u64*)(ped + 0x130) |= 1ULL;
    *(f32*)(ped + 0x814) = 0.0f;
    *(f32*)(ped + 0x818) = 0.0f;
    *(u64*)(ped + 0x1D0) &= ~0x400ULL;
    if (veh != NULL && *(s32*)(veh + 0x354) == 1) {
        (*(void (**)(u8*))(*(s32*)(ped + 0x5C) + 0x64))(ped);
    }
    s32 ms = *(s32*)(ped + 0x8A4);
    if (ms == 0x10) {
        FUN_003bc8f8(ped);
    } else if (ms == 0x26) {
        *(f32*)(ped + 0x4E4) = 0.0f;
        FUN_0020a3b8(4.0f, 0.5f, ped, 0x28, 0);
    }
    if (ms == 0x11 || ms == 0x12) FUN_003021c0(ped);
    FUN_00219cb8(ped, 0);
    if (veh != NULL && (*(s32*)(veh + 0x354) == 0 || *(s32*)(veh + 0x354) == 6 || *(s32*)(veh + 0x354) == 2)) {
        f32 p1[6] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38) - 0.2f, 0.0f, 0.0f, 0.2f};
        bool hit = false;
        D_004CD184 = (s32)veh;
        if (FUN_00197908(0.4f, p1, veh, 1, 1, 0, 0, 0, 0) != 0) {
            hit = true;
        } else {
            f32 p2[6] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38) + 0.2f, 0.0f, 0.0f, 0.2f};
            if (FUN_00197908(0.4f, p2, veh, 1, 1, 0, 0, 0, 0) != 0 || FUN_0018fc88(veh + 0x30, ped + 0x30, 1, 0, 0, 1, 0, 0) == 0) {
                hit = true;
            }
        }
        D_004CD184 = 0;
        if (hit) FUN_0027a2a8(ped);
        D_004CD184 = 0;
    }
    s32 st = *(s32*)(ped + 0x8C4);
    FUN_00219340(ped, 0x45);
    FUN_002195d8(ped, 0);
    if (st == 0x3F) {
        if (*(s32*)(ped + 0x550) == 6) {
            FUN_00201ef0(ped);
            if (*(s32*)(ped + 0x928) == 5 && veh != NULL && *(u8**)(veh + 0x384) == ped) {
                FUN_002fa458(0.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x6E);
            }
        } else {
            FUN_00392f10(ped);
        }
        if (FUN_0020c310(ped) == 0) {
            u64 f = *(u64*)(ped + 0x1C8);
            if ((f & 0x800000000000ULL) != 0 && veh != NULL && (FUN_0020c320(ped) == 0 || *(s32*)(ped + 0x8F4) == 2)) {
                *(u64*)(ped + 0x1C8) &= ~0x800000000000ULL;
                f32 pos[2] = {*(f32*)(veh + 0x30), *(f32*)(veh + 0x34)};
                FUN_00205a68(ped, pos, 12000);
                *(u64*)(ped + 0x1C8) |= 0x40000000ULL;
                FUN_00218750(ped);
                if ((FUN_00408058() & 1) == 0 && *(s8*)(*(u8**)(ped + 0x554) + 0x16) < 'G') {
                    FUN_001ef918(ped, 4);
                    FUN_00174a90(ped, 0x8E);
                } else {
                    FUN_001ef918(ped, 5);
                    FUN_00174a90(ped, 0x77);
                }
                bVar2 = true;
                FUN_002190c0(ped, 5);
            } else if ((f & 0x1000000000000ULL) != 0) {
                s64 r = FUN_00443bc8(FUN_00408058(), 8);
                FUN_00206568(ped, (s8)((u64)(r << 1) >> 0x20));
                *(u64*)(ped + 0x1C8) &= ~0x1000000000000ULL;
                if (*(s32*)(ped + 0x550) == 0x14) FUN_003bb3d8(ped, 30000);
                FUN_002190c0(ped, 0);
            } else if ((f & 0x4000000000000000ULL) != 0) {
                *(u64*)(ped + 0x1C8) = f & 0xBFFF7FFFFFFFFFFFULL;
                if (FUN_0020c320(ped) != 0 && *(s32*)(ped + 0x8F4) != 2) {
                    u8* player = (u8*)FUN_0024a430();
                    f32 dx = *(f32*)(ped + 0x30) - *(f32*)(player + 0x30);
                    f32 dy = *(f32*)(ped + 0x34) - *(f32*)(player + 0x34);
                    f32 dz = *(f32*)(ped + 0x38) - *(f32*)(player + 0x38);
                    if (sqrtf(dx*dx + dy*dy + dz*dz) < 3.5f) FUN_00219078(ped, player);
                }
                if (*(s32*)(ped + 0x8A0) == 0) {
                    u8* drv = *(u8**)(veh + 0x384);
                    bool enter = false;
                    if (drv != NULL && drv != ped) {
                        if (FUN_0020c310(drv) == 0) {
                            enter = true;
                            if (*(s32*)(ped + 0x8F4) == 1) {
                                s32 dms = *(s32*)(drv + 0x8A4);
                                if ((dms == 8 || dms == 9 || dms == 0x32) && FUN_0020c310(*(void**)(drv + 0x8A0)) != 0) enter = false;
                            }
                        } else {
                            enter = (FUN_00255da8() == 0);
                        }
                    }
                    if (enter) {
                        FUN_003bc778(ped);
                        FUN_003bb670(ped, 0x12, veh);
                    } else {
                        f32 pos[2] = {*(f32*)(veh + 0x30), *(f32*)(veh + 0x34)};
                        FUN_00205a68(ped, pos, 14000);
                    }
                    *(u64*)(ped + 0x1C8) |= 0x40000000ULL;
                    FUN_00218750(ped);
                    FUN_00174a90(ped, 0x8E);
                } else if (*(s32*)(ped + 0x8A4) != 8) {
                    FUN_003bb670(ped, 8);
                }
                s32 arg[4] = {0x5DC, 0, 0, 0};
                bVar2 = true;
                FUN_0020ed50(ped, 0xF, arg, 0, 0);
                FUN_001ef918(ped, 4);
            } else if (*(s32*)(ped + 0x8A4) == 0 && *(s32*)(ped + 0x8F4) != 2 && *(s32*)(ped + 0x8C4) == 1 && FUN_0020c310(ped) == 0) {
                s64 r = FUN_00443bc8(FUN_00408058(), 8);
                FUN_00206568(ped, (s8)((u64)(r << 1) >> 0x20));
            }
        } else {
            FUN_00201ef0(ped);
        }
    } else if (*(s32*)(ped + 0x8C4) == 0x37) {
        FUN_00219340(ped, 1);
    }
    if (*(s32*)(ped + 0x8C4) == 0x45) FUN_00219340(ped, 1);
    if (FUN_00219cc0(ped) != 0) FUN_002195d8(ped, (s32)veh);
    if (assoc != NULL) *(f32*)(assoc + 0x24) = -1000.0f;
    FUN_001eff60(ped);
    FUN_00219418(ped, 0);
    f32 zvel[3] = {0.0f, 0.0f, 0.0f};
    FUN_003562c0(ped, zvel);
    if (veh != NULL) {
        if (*(s32*)(ped + 0x550) == 0x14 && *(s32*)(veh + 0x384) != 0 && FUN_0020c310(ped) != 0 && *(s32*)(ped + 0x8F4) == 1) {
            u32 idx = D_004CD128;
            *(u32*)(D_004E49E0 + idx * 400) = 0;
            *(u32*)(D_004E49E4 + idx * 400) = 0;
            u8* p = *(u8**)(D_004E49EC + idx * 400);
            if (p != NULL) *(s16*)(p + 0x77E) += 100;
            *(u32*)(D_004E49EC + idx * 400) = 0;
            s32 sc = *(s32*)(D_004E49CC + idx * 400) - 100;
            if (sc < 0) sc = 0;
            *(s32*)(D_004E49CC + idx * 400) = sc;
        }
        u8 doorInfo[16];
        FUN_002fcc80(doorInfo, veh, *(s16*)(ped + 0x8F2));
        *(u8*)(veh + 0x234) &= ~doorInfo[8];
        if (*(u8**)(veh + 0x384) == ped) {
            FUN_003e8f50(veh);
            *(u64*)(veh + 0x48) = (*(u64*)(veh + 0x48) & ~0x1F0ULL) | 0x40ULL;
            if (*(s32*)(veh + 0x2A0) == 5) *(s32*)(veh + 0x2A0) = 1;
            if (*(s32*)(ped + 0x550) == 6 && FUN_003ea160(veh) != 0) FUN_003ea0e0(veh, 0);
            s32 vt = *(s32*)(veh + 0x354);
            if ((vt == 6 || vt == 8) && fabsf(*(f32*)(veh + 0x140)) < 0.1f && fabsf(*(f32*)(veh + 0x144)) < 0.1f) {
                *(u64*)(veh + 0x588) |= 0x200000000ULL;
            }
        } else {
            FUN_003e8ab8(veh, ped);
        }
        if ((*(u64*)(veh + 0x260) & 0x2000000000000ULL) != 0 && FUN_003e9878(veh) == 0 && FUN_003e98c8(veh) == 0) {
            *(u64*)(ped + 0x1D0) |= 0x8000000000000ULL;
            if ((*(u64*)(ped + 0x1C8) & 0x2000000000000000ULL) == 0) FUN_001ef918(ped, 2);
        }
        f32 pos[4] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38), *(f32*)(ped + 0x3C)};
        if (FUN_0025da50(pos) != 0) *(u64*)(veh + 0x260) &= ~0x400000000000ULL;
    }
    if (FUN_0020c310(ped) != 0) {
        FUN_001b9420(&D_00514A90);
        *(u64*)(ped + 0x1D0) = (*(u64*)(ped + 0x1D0) & 0xC7FFFFFFFFFFFFFFULL) | 0x2000000000000000ULL;
    }
    FUN_002005c8(ped);
    u64 f = *(u64*)(ped + 0x1C8);
    *(u64*)(ped + 0x1C8) = f & ~0x1000000000000000ULL;
    if ((f & 0x2000000000000000ULL) != 0) {
        FUN_002022f0(ped, 0x5DC, 0x1E, 0);
        *(u64*)(ped + 0x1C8) &= ~0x2000000000000000ULL;
    }
    FUN_001ef928(ped, 0);
    FUN_002195d8(ped, 0);
    if (FUN_0020c310(ped) == 0 && *(s32*)(ped + 0x8F4) != 2 && !bVar2) {
        FUN_001ef918(ped, 2);
    }
    *(u64*)(ped + 0x1D0) &= ~0x4000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fde18);
#endif

// 0x001fea30
#ifdef NON_MATCHING
void FUN_001fea30(u8* assoc, u8* ped) {
    void* dieAssoc = FUN_001787e8(*(void**)(ped + 0x50), 0x40);
    FUN_00215150(ped);
    if (assoc != NULL && *(s16*)(assoc + 0x30) == 0xC5 && *(u8**)(ped + 0x480) != NULL &&
        *(s32*)(*(u8**)(ped + 0x480) + 0x354) != 9) {
        u8 mask;
        if (*(s16*)(ped + 0x8F2) == 10 || *(s16*)(ped + 0x8F2) == 8) {
            FUN_00215868(100.0f, ped, *(void**)(ped + 0x50), 0, 0x78);
            mask = 5;
        } else {
            FUN_00215868(100.0f, ped, *(void**)(ped + 0x50), 0, 0x79);
            mask = 10;
        }
        *(u8*)(*(u8**)(ped + 0x480) + 0x234) &= ~mask;
        FUN_003f0a58(*(void**)(ped + 0x480), 0x30, 0, ped, 1);
        return;
    }
    if (*(s32*)(ped + 0x8C4) != 0x41) {
        FUN_002190c0(ped, 0);
        if (assoc != NULL) *(f32*)(assoc + 0x24) = -1000.0f;
    }
    FUN_001eff60(ped);
    FUN_00219418(ped, 0);
    FUN_00218478(ped, NULL);
    u8* veh = *(u8**)(ped + 0x480);
    if (veh != NULL) {
        u8 doorInfo[16];
        FUN_002fcc80(doorInfo, veh, *(s16*)(ped + 0x8F2));
        *(u8*)(veh + 0x234) &= ~doorInfo[8];
        if (*(u8**)(veh + 0x384) == ped) {
            FUN_003e8f50(veh);
            if (*(s32*)(veh + 0x2A0) == 5) *(s32*)(veh + 0x2A0) = 1;
            if (*(s32*)(ped + 0x550) == 6 && FUN_003ea160(veh) != 0) FUN_003ea0e0(veh, 0);
        } else {
            FUN_003e8ab8(veh, ped);
        }
    }
    s32 ms = *(s32*)(ped + 0x8A4);
    if (ms == 0x11 || ms == 0x12) FUN_003021c0(ped);
    FUN_00219cb8(ped, 0);
    if (FUN_0020c310(ped) != 0) FUN_001b9420(&D_00514A90);
    if (*(s32*)(ped + 0x8A4) == 0x26) {
        FUN_0018ecd0(assoc, (void*)FUN_00306680, ped);
        *(f32*)(ped + 0x4E4) = 0.0f;
        s32 animId = ((*(u64*)(ped + 0x1C8) & 0x400000ULL) == 0) ? 0x28 : 0x2A;
        FUN_0020a3b8(1000.0f, 0.5f, ped, animId, 0);
    } else {
        if (dieAssoc == NULL) {
            FUN_0018ecd0(assoc, (void*)FUN_00306680, ped);
            if (FUN_001fdae0(ped) != 0) {
                FUN_00215868(1000.0f, ped, *(void**)(ped + 0x50), 0, 0x84);
            }
        } else {
            FUN_0018ecd0(assoc, (void*)FUN_00306010, ped);
        }
        FUN_002005c8(ped);
        FUN_001ef928(ped, 0);
        *(u64*)(ped + 0x1D0) &= ~0x400ULL;
        if (*(s32*)(ped + 0x484) == 0) FUN_00219688(ped, *(void**)(ped + 0x480));
        FUN_00219340(ped, 0x45);
        FUN_002195d8(ped, 0);
        FUN_00219340(ped, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fea30);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FEDC0);

// 0x001fedc8
#ifdef NON_MATCHING
void FUN_001fedc8(u8* assoc, u8* ped) {
    u8* veh = *(u8**)(ped + 0x480);
    if (veh == NULL) {
        FUN_00219cb8(ped, 0);
        return;
    }
    FUN_00215150(ped);
    *(u64*)(ped + 0x1D8) &= ~7ULL;
    u8* drv = *(u8**)(veh + 0x384);
    if (drv != NULL && *(s32*)(drv + 0x8C4) == 0x37 && *(s32*)(drv + 0x8A4) != 0x10 &&
        (*(s32*)(ped + 0x8A4) == 0x12 || *(s32*)(ped + 0x8C4) == 0x3B)) {
        if (FUN_0020c310(ped) == 0 && (*(s32*)(ped + 0x8F4) != 2 || FUN_0020c310(drv) != 0)) {
            FUN_003021c0(ped);
            FUN_00219cb8(ped, 0);
            FUN_002195d8(ped, 0);
            return;
        }
        if (*(s32*)(drv + 0x8F4) == 2) {
            FUN_001fde18(NULL, drv);
            if (*(s32*)(drv + 0x480) == 0) {
                FUN_002195d8(drv, (s32)veh);
                FUN_0027a2a8(drv);
                FUN_002195d8(drv, 0);
            } else {
                FUN_0027a2a8(drv);
            }
            FUN_003e8c40(veh, NULL);
        } else {
            FUN_0020a818(drv);
            (*(void (**)(u8*))(*(s32*)(drv + 0x5C) + 0x54))(drv);
            FUN_003f3918(veh, NULL);
        }
    }
    if ((*(u64*)(ped + 0x1D0) & 0x4000000000ULL) != 0) {
        *(u64*)(ped + 0x1D0) &= ~0x4000000000ULL;
        *(u64*)(ped + 0x48) |= 0x100000000ULL;
    }
    if ((*(u64*)(ped + 0x1D0) & 0x100000000000ULL) != 0) {
        *(u64*)(ped + 0x1D0) &= ~0x100000000000ULL;
        u8* p = (u8*)FUN_0024a430();
        if (p != NULL) *(s32*)(p + 0xCE0) += 5;
    }
    if (veh == NULL) return;
    if ((((*(s64*)(veh + 0x48) << 0x1C) >> 0x20) & 0x1F) == 5) return;
    if (*(s32*)(ped + 0x8C4) == 0x39 || *(s32*)(ped + 0x8C4) == 0x3A) return;
    if (*(s32*)(ped + 0x550) == 0x14 && *(s32*)(veh + 0x384) != 0 && FUN_0020c310(ped) != 0 && *(s32*)(ped + 0x8F4) == 1) {
        u32 idx = D_004CD128;
        *(u32*)(D_004E49E8 + idx * 400) = 1000;
        *(u32*)(D_004E49E4 + idx * 400) = D_004CD104 + 1000;
        *(u32*)(D_004E49E0 + idx * 400) = D_004CD104 + 3000;
        *(u8**)(D_004E49EC + idx * 400) = ped;
    }
    if (*(s32*)(ped + 0x8A4) == 0x12 || *(s32*)(ped + 0x8C4) == 0x3B) {
        *(u64*)(veh + 0x260) &= ~0x1000000000000000ULL;
    }
    if (*(u8*)(veh + 0x232) != 0) (*(u8*)(veh + 0x232))--;
    if (FUN_0020c310(ped) != 0 && (*(u64*)(ped + 0xCC8) & 0x80000000000ULL) != 0) {
        FUN_00238038(ped);
    }
    if (*(s32*)(veh + 0x354) == 2) FUN_003e8c40(veh, ped);
    if (*(s32*)(veh + 0x354) == 1) {
        if (FUN_0020c310(ped) != 0) {
            if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) != 0) FUN_002fa458(0.0f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0x18);
            FUN_0043b370(veh);
            if ((((*(s64*)(veh + 0x48) << 0x1C) >> 0x20) & 0x1F) == 2) {
                FUN_00356288(0.0f, 0.0f, -0.00001f, veh);
                *(u32*)(veh + 0x70) = 0; *(u32*)(veh + 0x74) = 0; *(u32*)(veh + 0x78) = 0;
            }
            *(u64*)(veh + 0x48) &= ~0x1F0ULL;
            FUN_001b9400(&D_00514A90);
        }
        FUN_003e8c40(veh, ped);
        *(u64*)(veh + 0x260) |= 0x100000000000ULL;
        FUN_00219340(ped, 0x37);
        FUN_00219cb8(ped, 1);
        FUN_001eff08(ped);
        FUN_002004b8(ped);
        return;
    }
    u8* seatAssoc = (u8*)FUN_00219438(ped);
    if (seatAssoc != NULL) *(f32*)(seatAssoc + 0x24) = -1000.0f;
    *(u64*)(ped + 0x1D8) &= ~0x3000ULL;
    if (*(s16*)(veh + 0x22E) == -1) *(s16*)(veh + 0x22E) = 15000;
    bool isPlayer = (FUN_0020c310(ped) != 0);
    if (!isPlayer) {
        if (*(s32*)(ped + 0x8A4) == 0x12) {
            if ((((*(s64*)(veh + 0x48) << 0x1C) >> 0x20) & 0x1F) == 2) {
                FUN_00356288(0.0f, 0.0f, 0.0f, veh);
                *(u32*)(veh + 0x70) = 0; *(u32*)(veh + 0x74) = 0; *(u32*)(veh + 0x78) = 0;
            }
            *(u64*)(veh + 0x48) = (*(u64*)(veh + 0x48) & ~0x1F0ULL) | 0x30ULL;
        }
    } else {
        if (*(s32*)(ped + 0x8A4) == 0x12 || *(s32*)(veh + 0x354) == 6 || *(s32*)(veh + 0x354) == 2) {
            if ((((*(s64*)(veh + 0x48) << 0x1C) >> 0x20) & 0x1F) == 2) {
                FUN_00356288(0.0f, 0.0f, 0.0f, veh);
                *(u32*)(veh + 0x70) = 0; *(u32*)(veh + 0x74) = 0; *(u32*)(veh + 0x78) = 0;
            }
            *(u64*)(veh + 0x48) &= ~0x1F0ULL;
        }
        FUN_001b9400(&D_00514A90);
        if (*(s32*)(ped + 0x8A4) == 0x12) {
            for (s32 i = 0; i < (s32)*(u8*)(veh + 0x235); i++) {
                u8* pass = (u8*)FUN_003f3968(veh, i);
                if (pass != NULL && (*(u64*)(pass + 0x1D0) & 0x80000000ULL) == 0 &&
                    (*(u64*)(pass + 0x1D0) & 0x4000000ULL) == 0 &&
                    (*(u8**)(pass + 0x2A4) != ped || (*(u64*)(ped + 0x1C8) & 0x2000000000000ULL) == 0)) {
                    FUN_003bb670(pass, 0x10, veh);
                    *(u32*)(pass + 0x6C0) = D_004CD104;
                }
            }
        }
    }
    if (*(s32*)(ped + 0x8A4) == 0x12 || *(s32*)(ped + 0x8C4) == 0x3B) {
        if (isPlayer) {
            FUN_003e8c40(veh, ped);
            if (*(u8*)(veh + 0x264) == 3) {
                *(u8*)(veh + 0x264) = 1;
                D_0048A96C++;
                D_0048A978--;
            }
            if ((*(u64*)(veh + 0x260) & 0x20000000000ULL) != 0) {
                *(u64*)(veh + 0x260) &= ~0x20000000000ULL;
                D_0048A980--;
            }
            if ((*(u64*)(veh + 0x260) & 0x40000000000ULL) != 0) {
                *(u64*)(veh + 0x260) &= ~0x40000000000ULL;
                D_0048A984--;
            }
            if (*(s32*)(ped + 0x550) == 6 && FUN_003ea160(veh) != 0) FUN_003ea0e0(veh, 1);
            if ((*(u64*)(veh + 0x260) & 0x100000000000ULL) == 0) {
                *(u64*)(veh + 0x260) |= 0x100000000000ULL;
                FUN_002fa458(1.0f, 1.0f, &D_00520D60, *(s32*)(veh + 0x60), 0x12);
            }
            if (*(s32*)(ped + 0x8A4) == 0x12 && *(s32*)(ped + 0x8F4) == 1 && ped != FUN_0024a430(ped) && *(s32*)(ped + 0x550) != 0x10) {
                FUN_0043b580(veh);
                *(u8*)(veh + 0x215) = 1; *(u8*)(veh + 0x217) = 0x19;
                *(u8*)(veh + 0x214) = 2; *(u8*)(veh + 0x216) = 0;
            }
            FUN_00219340(ped, 0x37);
            FUN_00219cb8(ped, 1);
            if (*(s32*)(ped + 0x8A4) == 0x12) {
                s32 g = *(s32*)(ped + 0x280);
                if (g == 0x19 || g == 0x31 || g == 0xC || g == 8) *(s32*)(ped + 0x280) = 0;
                FUN_003bc8f8(ped);
            }
        } else {
            if (FUN_003f3968(veh, 0) == NULL) FUN_003e8930(veh, ped, 0);
            else FUN_003e87c0(veh, ped);
            FUN_00219340(ped, 0x37);
            FUN_00219cb8(ped, 1);
            s32 g = *(s32*)(ped + 0x280);
            if (g == 0x19 || g == 0x31 || g == 0xC || g == 8) *(s32*)(ped + 0x280) = 0;
            FUN_003bc8f8(ped);
            FUN_003bb670(ped, 0x10, veh);
        }
    } else {
        bool bVar4 = (*(s32*)(ped + 0x8A4) == 0x11 && *(s32*)(veh + 0x384) != 0 && *(s32*)(ped + 0x8F4) == 1);
        s32 vt = *(s32*)(veh + 0x354);
        if (vt == 6 || vt == 9) {
            FUN_003e8930(veh, ped, 0);
        } else if ((*(u64*)(veh + 0x260) & 0x2000000000000ULL) == 0) {
            u16 door = *(u16*)(ped + 0x8F2);
            if (door == 9) FUN_003e8930(veh, ped, 2);
            else if (door == 8) FUN_003e8930(veh, ped, 0);
            else if (door == 0xB) FUN_003e8930(veh, ped, 1);
            else FUN_003e87c0(veh, ped);
        } else {
            FUN_003e87c0(veh, ped);
        }
        FUN_00219340(ped, 0x37);
        FUN_00219cb8(ped, 1);
        if (FUN_0020c310(ped) != 0 && *(s32*)(ped + 0x8A4) == 0x11) FUN_00219340(ped, 0x33);
        s32 g = *(s32*)(ped + 0x280);
        if (g == 0x19 || g == 0x31 || g == 0xC || g == 8) *(s32*)(ped + 0x280) = 0;
        FUN_003bc8f8(ped);
        if (bVar4) *(u8*)(veh + 0x217) = 0x11;
    }
    u8 doorInfo[16];
    FUN_002fcc80(doorInfo, veh, *(s16*)(ped + 0x8F2));
    u8 bVar12 = *(u8*)(veh + 0x233) & ~doorInfo[8];
    *(u8*)(veh + 0x233) = bVar12;
    if ((*(u64*)(veh + 0x260) & 0x2000000000000ULL) != 0 && bVar12 == 0) {
        FUN_0014fda8(veh, 1000, 1);
    }
    switch (*(s32*)(ped + 0x8A4)) {
    case 8: case 9: case 0x10: case 0x13: case 0x17: case 0x18: case 0x19:
    case 0x27: case 0x28: case 0x2B: case 0x2C: case 0x2D: case 0x31: case 0x35:
        break;
    default:
        FUN_003bb4e0(ped, 0);
        break;
    }
    FUN_0030aac8(ped, veh, *(u8**)(veh + 0x384) == ped);
    if (FUN_0020c310(ped) != 0 && *(s32*)(veh + 0x354) == 2) FUN_002004b8(ped);
    if ((*(u64*)(veh + 0x260) & 0x2000000000000ULL) != 0) *(u64*)(ped + 0x1C8) &= ~0x80000ULL;
    if (FUN_0020c310(ped) != 0 && FUN_0043b4a0(veh) == 0 && *(u8*)(veh + 0x264) != 2) {
        FUN_0043b370(veh);
        if ((*(u64*)(veh + 0x260) & 0x400000000000000ULL) == 0 && *(u8*)(veh + 0x264) != 2) {
            FUN_002792c0(8, 2, veh, ped, 0x5DC);
        }
        *(u64*)(veh + 0x260) |= 0x400000000000000ULL;
    }
    *(u64*)(ped + 0x1C8) |= 0x100000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fedc8);
#endif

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
#ifdef NON_MATCHING
void FUN_00200660(u8* ped) {
    if (((*(u64*)(ped + 0x48) >> 0x34) & 1) != 0) return;
    if (ped == FUN_0024a430() && (*(u64*)(ped + 0x48) & 0x8000000000000ULL) != 0) return;
    bool bVar3 = false, bVar2 = false;
    s32 iVar4 = *(s32*)(D_00486838 + 0x3368);
    FUN_0038ad60(*(u32*)(D_00486838 + iVar4 * 4 + 0x200), *(u32*)(D_00486838 + iVar4 * 4 + 0x240),
                 *(u32*)(D_00486838 + iVar4 * 4 + 0x100), *(u32*)(D_00486838 + iVar4 * 4 + 0x140),
                 *(u32*)(D_00486838 + iVar4 * 4 + 0x180), *(u32*)(D_00486838 + iVar4 * 4 + 0x1C0), ped);
    FUN_003c3250(ped);
    f32 afStack_80[4] = {1.0f, 0.0f, 0.0f, 0.0f};
    if (FUN_0020c310(ped) != 0) {
        f32 pos[4] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38), *(f32*)(ped + 0x3C)};
        if (FUN_002d1f38(pos, afStack_80, afStack_80) != 0) {
            bVar2 = (FUN_0040d490() == 0);
        }
    }
    if (*(s32*)(ped + 0x8C4) == 0x37 && *(u8**)(ped + 0x480) != NULL && *(s32*)(*(u8**)(ped + 0x480) + 0x354) == 6) {
        bVar3 = true;
    }
    if (bVar2 || bVar3) {
        f32 intensity = 0.0f;
        if (bVar3) {
            u8* veh = *(u8**)(ped + 0x480);
            intensity = *(f32*)(veh + 0x140) * *(f32*)(veh + 0x10) + *(f32*)(veh + 0x144) * *(f32*)(veh + 0x14) + *(f32*)(veh + 0x148) * *(f32*)(veh + 0x18);
            if (intensity > 0.4f) {
                FUN_002fa458((intensity - 0.4f) * 1.6666666f, 1.0f, &D_00520D60, *(s32*)(ped + 0x60), 0xCB);
            }
        }
        if (bVar2 && intensity < fabsf(afStack_80[0] - 1.0f)) intensity = fabsf(afStack_80[0] - 1.0f);
        void* hier = FUN_0019b478(*(void**)(ped + 0x50));
        f32 sc[4];
        f32 a = D_00486DA4 * intensity;
        sc[0] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        sc[1] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        sc[2] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(0x11)) * 0x40, sc, 1);
        a = D_00486DA8 * intensity;
        sc[0] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        sc[1] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        sc[2] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(0xF)) * 0x40, sc, 1);
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(0x10)) * 0x40, sc, 1);
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(1)) * 0x40, sc, 1);
        a = D_00486DAC * intensity;
        sc[0] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        sc[1] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        sc[2] = (1.0f - a) + (2.0f * a) * FUN_004080b8();
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(3)) * 0x40, sc, 1);
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(4)) * 0x40, sc, 1);
    }
    if (D_00486D90 != 0) {
        void* hier = FUN_0019b478(*(void**)(ped + 0x50));
        f32 sc[4] = {2.5f, 2.5f, 2.5f, 0.0f};
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(2)) * 0x40, sc, 1);
    }
    if ((*(u64*)(ped + 0x1C8) & 0x400000ULL) != 0 && *(s8*)(ped + 0x786) == 2) {
        void* hier = FUN_0019b478(*(void**)(ped + 0x50));
        f32 sc[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        FUN_0045cfb8(sc, 0, 0xC);
        FUN_002c04e8((u8*)FUN_0024e878(hier) + FUN_0024e880(hier, FUN_003a8270(2)) * 0x40, sc, 1);
        s32 idx = FUN_0024e880(hier, 6);
        u8* mat = (u8*)FUN_0024e878(hier) + idx * 0x40;
        if (mat != NULL) FUN_002c04e8(mat, sc, 1);
    }
    if ((*(u64*)(ped + 0x1C8) & 0x20400000ULL) == 0x20400000ULL && *(s8*)(ped + 0x786) != -1 && (D_004CD124 & 7) > 3) {
        f32 pt[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        f32 dir[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void* hier = FUN_0019b478(*(void**)(ped + 0x50));
        s32 bone = *(s32*)(*(u8**)(ped + *(s8*)(ped + 0x786) * 4 + 0x2BC) + 0x14);
        FUN_00175338(pt, pt, 1, (u8*)FUN_0024e878(hier) + FUN_0024e880(hier, bone) * 0x40);
        for (u8 i = 0; i < 4; i++) FUN_001e9040(0.0f, 8, pt, dir, 0, NULL, 0, 0, 0);
    }
    if (D_004CD144 <= 0.3f || D_006F4CF8 <= 15.0f) return;
    f32 dx = D_006F4500 - *(f32*)(ped + 0x30), dy = D_006F4504 - *(f32*)(ped + 0x34), dz = D_006F4508 - *(f32*)(ped + 0x38);
    if (sqrtf(dx*dx + dy*dy + dz*dz) >= 25.0f) return;
    bool doRain = true;
    u8* cm = *(u8**)(*(u32*)(*(s16*)(ped + 0x56) * 4 + (u8*)D_00486518) + 0x14);
    f32* wind = (f32*)FUN_0024a238();
    if (fabsf(wind[0]) <= 0.05f && fabsf(wind[1]) <= 0.05f) {
        s32 st = *(s32*)(ped + 0x8C4);
        if (st != 0x2D && st != 0x39 && st != 0x3A && st != 0x10 && st != 0x11 &&
            FUN_001d8d78(0.3f, ped) != 0 && FUN_002159a8(ped, *(void**)(ped + 0x50), 0xC) != NULL) {
            doRain = false;
        }
    } else {
        doRain = false;
    }
    u8 numSpheres = *(u8*)(cm + 0x34);
    if (!doRain || numSpheres == 0) return;
    f32* spheres = *(f32**)(cm + 0x38);
    for (s32 i = 0; i < (s32)numSpheres; i++) {
        f32* sp = spheres + i * 8;
        u8 b = *(u8*)((u8*)sp + 0x11);
        if (b == 2 || b == 3 || b == 6) {
            f32 wx = *(f32*)(ped + 0x00)*sp[0] + *(f32*)(ped + 0x10)*sp[1] + *(f32*)(ped + 0x20)*sp[2] + *(f32*)(ped + 0x30);
            f32 wy = *(f32*)(ped + 0x04)*sp[0] + *(f32*)(ped + 0x14)*sp[1] + *(f32*)(ped + 0x24)*sp[2] + *(f32*)(ped + 0x34);
            f32 wz = *(f32*)(ped + 0x08)*sp[0] + *(f32*)(ped + 0x18)*sp[1] + *(f32*)(ped + 0x28)*sp[2] + *(f32*)(ped + 0x38) + sp[3] * 0.7f;
            f32 ppos[4] = {wx - 0.15f + 0.3f * FUN_004080b8(), wy - 0.15f + 0.3f * FUN_004080b8(), wz, 0.0f};
            f32 pdir[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            FUN_001e9040(0.0f, 0x26, ppos, pdir, 0, NULL, 0, FUN_00408058() & 1, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200660);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_002010FC);

// 0x00201300
#ifdef NON_MATCHING
void FUN_00201300(u8* ped) {
    if (FUN_00219d50(ped) != 0 && *(u8**)(ped + 0x480) != NULL &&
        *(s32*)(ped + 0x8C4) != 0x3F && *(s32*)(ped + 0x8C4) != 0x3C &&
        *(s32*)(*(u8**)(ped + 0x480) + 0x354) != 6 && *(s32*)(*(u8**)(ped + 0x480) + 0x354) != 9 &&
        FUN_0020c310(ped) == 0) {
        if ((*(u64*)(ped + 0x1C8) & 0x80000ULL) == 0) return;
        if ((*(u64*)(ped + 0x1D8) & 0x4000ULL) == 0) {
            f32 dx = D_006F4500 - *(f32*)(ped + 0x30), dy = D_006F4504 - *(f32*)(ped + 0x34), dz = D_006F4508 - *(f32*)(ped + 0x38);
            s32 vt = *(s32*)(*(u8**)(ped + 0x480) + 0x354);
            f32 lim = D_006F4CAC * ((vt == 1 || vt == 6 || vt == 2) ? (D_006F4CAC * 4900.0f) : (D_006F4CAC * 625.0f));
            if (dx*dx + dy*dy + dz*dz > lim) return;
        }
    }
    void* mi = (*(s16*)(ped + 0x56) < D_004CD10C) ? *(void**)(*(s16*)(ped + 0x56) * 4 + (u8*)D_00486518) : NULL;
    FUN_00329630(mi, ped + 0x4FC);
    FUN_003c3e58(ped);
    if (*(u8**)(ped + 0x304) != NULL && ((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
        void* hier = FUN_0019b478(*(void**)(ped + 0x50));
        s32 idx = FUN_0024e880(hier, *(s32*)(*(u8**)(ped + 0x2D4) + 0x14));
        u32* src = (u32*)((u8*)FUN_0024e878(hier) + idx * 0x40);
        u8* frm = *(u8**)(*(u8**)(ped + 0x304) + 4);
        for (s32 i = 0; i < 16; i++) ((u32*)(frm + 0x10))[i] = src[i];
        FUN_001b4688(frm);
        void (*cb)(void) = *(void (**)(void))(*(u8**)(ped + 0x304) + 0x24);
        if (cb == NULL || cb == (void (*)(void))0xAAAAAAAA) FUN_0039ec18();
        else cb();
        if (FUN_0020c310(ped) != 0 && *(u8**)(ped + 0xCB8) != NULL) {
            u8* frm2 = *(u8**)(*(u8**)(ped + 0xCB8) + 4);
            for (s32 i = 0; i < 16; i++) ((u32*)(frm2 + 0x10))[i] = src[i];
            f32 ang = *(f32*)(ped + 0xCC0) + *(f32*)(ped + 0xCBC) * D_004CD110;
            if (ang > 6.2831855f) ang -= 6.2831855f;
            *(f32*)(ped + 0xCC0) = ang;
            f32* fm = (f32*)(frm2 + 0x10);
            f32 sz = FUN_0044a0e0(ang), cz = FUN_0044a2d0(ang);
            f32 rx = D_004FF1B0 * -0.0781384f;
            f32 ry = D_004FF1B4 * 0.017453294f * D_00486DC0;
            f32 rz = D_004FF1B8 * 0.018570304f;
            f32 sx = FUN_0044a0e0(rx), cx = FUN_0044a2d0(rx);
            f32 sy = FUN_0044a0e0(ry), cy = FUN_0044a2d0(ry);
            f32 sz2 = FUN_0044a0e0(rz), cz2 = FUN_0044a2d0(rz);
            f32 r00 = sz2*sy - cz2*cx*cy, r01 = -cz2*sx, r02 = sz2*cy + cz2*cx*sy;
            f32 r10 = cz2*sy + sz2*cx*cy, r11 = sz2*sx,  r12 = cz2*cy - sz2*cx*sy;
            f32 r20 = -sx*cy,             r21 = cx,      r22 = sx*sy;
            f32 a00 = r00, a01 = r01*sz + r02*cz, a02 = r01*(-cz) + r02*sz;
            f32 a10 = r10, a11 = r11*sz + r12*cz, a12 = r11*(-cz) + r12*sz;
            f32 a20 = r20, a21 = r21*sz + r22*cz, a22 = r21*(-cz) + r22*sz;
            f32 tx = D_00486DC8, ty = -0.01f, tz = D_00486DC4;
            f32 m00 = fm[0], m01 = fm[1], m02 = fm[2];
            f32 m10 = fm[4], m11 = fm[5], m12 = fm[6];
            f32 m20 = fm[8], m21 = fm[9], m22 = fm[10];
            fm[0] = m00*a00 + m10*a10 + m20*a20; fm[1] = m01*a00 + m11*a10 + m21*a20; fm[2] = m02*a00 + m12*a10 + m22*a20;
            fm[4] = m00*a01 + m10*a11 + m20*a21; fm[5] = m01*a01 + m11*a11 + m21*a21; fm[6] = m02*a01 + m12*a11 + m22*a21;
            fm[8] = m00*a02 + m10*a12 + m20*a22; fm[9] = m01*a02 + m11*a12 + m21*a22; fm[10] = m02*a02 + m12*a12 + m22*a22;
            fm[12] += m00*tx + m10*ty + m20*tz; fm[13] += m01*tx + m11*ty + m21*tz; fm[14] += m02*tx + m12*ty + m22*tz;
            FUN_001b4688(frm2);
            void (*cb2)(void) = *(void (**)(void))(*(u8**)(ped + 0xCB8) + 0x24);
            if (cb2 == NULL || cb2 == (void (*)(void))0xAAAAAAAA) FUN_0039ec18();
            else cb2();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201300);
#endif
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
#ifdef NON_MATCHING
void FUN_00203240(u8* ped) {
    if (*(s32*)(ped + 0x8C4) == 0x2E && (*(u64*)(ped + 0x1C8) & 0x400000000000ULL) != 0) return;
    if (FUN_001fdae0(ped) == 0) return;
    if (*(f32*)(ped + 0x4E4) < 1.0f && FUN_001d8d78(-0.3f, ped) == 0) {
        *(f32*)(ped + 0x4E4) = 0.0f;
        if ((*(u64*)(ped + 0x1C8) & 0x400000ULL) == 0) FUN_0020a3b8(4.0f, 0.0f, ped, 0xAD, 0);
        return;
    }
    if ((*(u64*)(ped + 0x1C8) & 0x400000ULL) != 0) {
        *(f32*)(ped + 0x4E4) = 0.0f;
        return;
    }
    if ((*(u64*)(ped + 0x1C8) & 0x200000ULL) != 0) {
        f32 r = FUN_00369178(*(f32*)(ped + 0x8E0));
        *(u64*)(ped + 0x1C8) &= ~0x200000ULL;
        *(f32*)(ped + 0x8E0) = r - 1.5707964f;
    }
    if (*(s32*)(ped + 0x8C4) != 0x2E) {
        FUN_00392e68(ped);
        FUN_00219340(ped, 0x2E);
    }
    f32 pos[4] = {*(f32*)(ped + 0x30), *(f32*)(ped + 0x34), *(f32*)(ped + 0x38), *(f32*)(ped + 0x3C)};
    u8* waterEnt = (u8*)FUN_00406e88(pos);
    bool drown = false;
    if (waterEnt != NULL) {
        s32 vt = *(s32*)(waterEnt + 0x354);
        if (vt != 8 && vt != 9 && vt != 6 && waterEnt != *(u8**)(ped + 0x858)) drown = true;
    }
    if (!drown) {
        u8* groundEnt = *(u8**)(ped + 0x854);
        if (groundEnt != NULL && (*(u64*)(groundEnt + 0x48) & 0xE) == 4) {
            s32 vt = *(s32*)(groundEnt + 0x354);
            if (vt != 8 && vt != 9 && vt != 6) {
                if (((D_004CD124 + (u32)((*(u64*)(ped + 0x48) >> 0x36) & 0xFF) + 5) & 7) != 0 ||
                    FUN_002b8ed0(ped, *(void**)(*(u32*)(*(s16*)(ped + 0x56) * 4 + (u8*)D_00486518) + 0x14),
                                 groundEnt, *(void**)(*(u32*)(*(s16*)(groundEnt + 0x56) * 4 + (u8*)D_00486518) + 0x14),
                                 &D_004FE9B0, 0, 0) > 0) {
                    drown = true;
                }
            }
        }
    }
    if (drown) {
        *(u64*)(ped + 0x1C8) &= ~0x400000000000ULL;
        f32 dmg = D_004CD110;
        if (FUN_0020c310(ped) == 0) {
            u8* pad = (u8*)FUN_002852a8(0);
            if (*(s16*)(pad + 0x96) == 0) return;
            dmg = 1000.0f;
        }
        FUN_001d7940(dmg, ped, NULL, 0x2B, 0, 0, 0);
        return;
    }
    *(void**)(ped + 0x854) = NULL;
    *(u64*)(ped + 0x1C8) |= 0x400000000000ULL;
    *(u64*)(ped + 0x1D0) &= ~0x80400000001ULL;
    u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(ped + 0x50), 5);
    if (assoc != NULL) {
        if (FUN_002159a8(ped, *(void**)(ped + 0x50), 4) == NULL) FUN_00215868(8.0f, ped, *(void**)(ped + 0x50), *(s32*)(ped + 0x308), 6);
        else FUN_00215868(8.0f, ped, *(void**)(ped + 0x50), *(s32*)(ped + 0x308), 4);
        *(u32*)(assoc + 8) |= 4;
    }
    if (*(s32*)(ped + 0x8CC) == 0x1C) {
        *(f32*)(ped + 0x8E8) = 0.0f;
        void* a = FUN_00215868(1000.0f, ped, *(void**)(ped + 0x50), 0, 0x84);
        FUN_0018ece8(a, (void*)FUN_001fdba0, ped);
        return;
    }
    if (FUN_002159a8(ped, *(void**)(ped + 0x50), 0x79) != NULL) {
        f32 ang = 0.0f;
        if (-*(f32*)(ped + 0x10) != 0.0f || *(f32*)(ped + 0x14) != 0.0f) ang = FUN_0044a648(-*(f32*)(ped + 0x10), *(f32*)(ped + 0x14));
        ang += 1.5707964f;
        *(f32*)(ped + 0x8E4) = ang;
        *(f32*)(ped + 0x8E0) = ang;
        f32 px = *(f32*)(ped + 0x30), py = *(f32*)(ped + 0x34), pz = *(f32*)(ped + 0x38);
        f32 sx = FUN_0044a0e0(0.0f), cx = FUN_0044a2d0(0.0f);
        f32 sy = FUN_0044a0e0(0.0f), cy = FUN_0044a2d0(0.0f);
        f32 sz = FUN_0044a0e0(ang), cz = FUN_0044a2d0(ang);
        *(f32*)(ped + 0x00) = sz * sy - cz * cx * cy;
        *(f32*)(ped + 0x04) = cz * sy + sz * cx * cy;
        *(f32*)(ped + 0x08) = -sx * cy;
        *(f32*)(ped + 0x10) = -cz * sx;
        *(f32*)(ped + 0x14) = sz * sx;
        *(f32*)(ped + 0x18) = cx;
        *(f32*)(ped + 0x20) = sz * cy + cz * cx * sy;
        *(f32*)(ped + 0x24) = cz * cy - sz * cx * sy;
        *(f32*)(ped + 0x28) = sx * sy;
        *(f32*)(ped + 0x30) = px; *(f32*)(ped + 0x34) = py; *(f32*)(ped + 0x38) = pz;
    }
    void* a;
    if (((*(u64*)(ped + 0xE8) >> 0x28) & 1) == 0) {
        s32 aid = (FUN_00178828(*(void**)(ped + 0x50), 0x1000) == NULL) ? 0x84 : 0x87;
        a = FUN_00215868(1000.0f, ped, *(void**)(ped + 0x50), 0, aid);
    } else {
        a = FUN_00215868(1000.0f, ped, *(void**)(ped + 0x50), 0x3C, 0x106);
        *(f32*)((u8*)a + 0x2C) = 1.0f;
        *(u32*)((u8*)a + 8) = (*(u32*)((u8*)a + 8) & ~2U) | 8U;
    }
    FUN_0018ece8(a, (void*)FUN_001fdba0, ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00203240);
#endif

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
#ifdef NON_MATCHING
s32 FUN_00204c40(u8* ped) {
    s32 moveState = 0;
    *(u64*)(ped + 0x1D8) |= 0x8000ULL;
    f32 stopDist = *(f32*)(ped + 0x810);
    FUN_00218ff0();
    f32 dest[4];
    FUN_002189e0(dest, ped);
    s32 obj = *(s32*)(ped + 0x8A4);
    s32 st = *(s32*)(ped + 0x8C4);
    if (obj != 0x12 && st != 0x35 && st != 0x34 && st != 0x19 && obj != 0x11 && obj != 0x1F &&
        (*(u64*)(ped + 0x1C8) & 0x80000000000000ULL) == 0) {
        if (*(s32*)(ped + 0x8A0) == 0 || FUN_00219d50() == 0) {
            u32 uVar9 = (u32)(*(u64*)(ped + 0x48) >> 0x20);
            if ((D_004CD124 + ((uVar9 >> 0x16) & 0xFF) + 0x13C & 0x1F) == 0) {
                u8* hit = (u8*)FUN_00197908(0.4f, dest, NULL, 0, 1, 0, 0, 0, 0);
                if (hit != NULL) {
                    if ((*(u64*)(hit + 0x48) & 0xE) == 4 && *(s32*)(hit + 0x354) != 1) {
                        u8* cm = *(u8**)(*(u32*)(*(s16*)(hit + 0x56) * 4 + (u8*)D_00486518) + 0x14);
                        stopDist = (*(f32*)(cm + 0x24) - *(f32*)(cm + 0x14)) * 0.55f;
                    } else {
                        stopDist = 2.5f;
                    }
                }
            }
        }
    }
    FUN_002189e0(dest, ped);
    f32 dx = dest[0] - *(f32*)(ped + 0x30);
    f32 dy = dest[1] - *(f32*)(ped + 0x34);
    if (FUN_00218990(ped) == NULL && *(s32*)(ped + 0x8C4) == 7) {
        FUN_002045f0(ped);
    }
    if (*(s32*)(ped + 0x8A4) == 0xF && *(s32*)(ped + 0x8A0) == 0) {
        *(s32*)(ped + 0x8A4) = 0;
        FUN_003bc778(ped);
        FUN_00206568(ped, 0);
        return 0;
    }
    bool doAvoid = false;
    if (*(s32*)(ped + 0x8D4) != 1) {
        if (FUN_0020c310(ped) != 0 || FUN_0021a158(ped, FUN_0024a430()) != 0) doAvoid = true;
    }
    if (doAvoid) FUN_00204a10(ped);
    void* wp = FUN_00206fd0(ped);
    if (wp == NULL) {
        FUN_002189e0(dest, ped);
    } else {
        f32* fwp = (f32*)wp;
        dest[0] = fwp[0]; dest[1] = fwp[1]; dest[2] = fwp[2]; dest[3] = fwp[3];
    }
    u8 avoidBuf[0x150];
    *(u32*)(avoidBuf + 0x50) = 0;
    *(u32*)(avoidBuf + 0x54) = 0;
    *(f32*)(avoidBuf + 0x70) = 0.3f;
    *(u64*)(avoidBuf + 0x70) = (*(u64*)(avoidBuf + 0x70) & ~0x400000000ULL) | 0x800000000ULL;
    FUN_004727f0();
    FUN_003cf618();
    FUN_001e3498();
    if (doAvoid) {
        u8** refPed = (u8**)(avoidBuf + 0x94);
        if (ped != *refPed) {
            if (*refPed != NULL) FUN_0036d4f8(*refPed, refPed);
            (*(void (**)(u8*))(*(s32*)(avoidBuf + 0x88) + 0x20))(avoidBuf + 0x80);
            *refPed = ped;
            FUN_003cf8a8(avoidBuf + 0x80);
            if (*refPed != NULL) FUN_0036d480(*refPed, refPed);
        }
        u8 tmp[4];
        FUN_0040d678(dest, tmp);
        FUN_00472790(avoidBuf, avoidBuf + 0x80);
        if (*(u8**)(avoidBuf + 0x54) != avoidBuf + 0xE0) {
            FUN_004727f0(avoidBuf);
            *(u8**)(avoidBuf + 0x54) = avoidBuf + 0xE0;
        }
        *(u64*)(avoidBuf + 0x70) = (*(u64*)(avoidBuf + 0x70) & ~0x800000000ULL) | 0x400000000ULL;
        if ((*(u64*)(ped + 0x1C8) & 0x1000000000000000ULL) == 0 && FUN_00204830(ped) != 0) {
            f32 out[4];
            FUN_0017c700(out, ped, dest);
            FUN_0017de38(dest, out, 1);
            FUN_0040d678(dest, tmp);
        }
        if (FUN_002048f0(ped) != 0) {
            f32* dir = (f32*)FUN_00396e60(avoidBuf);
            u8* rp = *refPed;
            if (dir[0] * *(f32*)(rp + 0x10) + dir[1] * *(f32*)(rp + 0x14) + dir[2] * *(f32*)(rp + 0x18) > 0.9396f) {
                f32 p1[4], p2[4], hit[16];
                FUN_003cfa80(p1, avoidBuf + 0x80);
                FUN_003cfa80(p2, avoidBuf + 0x80);
                p2[0] += *(f32*)(rp + 0x10); p2[1] += *(f32*)(rp + 0x14); p2[2] += *(f32*)(rp + 0x18);
                FUN_00396ec0(p1, p2, hit, 1, 1);
                if ((*(u64*)(hit + 16) & 0x100000000ULL) == 0) {
                    dest[0] = *(f32*)(ped + 0x30); dest[1] = *(f32*)(ped + 0x34);
                    dest[2] = *(f32*)(ped + 0x38); dest[3] = *(f32*)(ped + 0x3C);
                }
            }
        }
    }
    if ((*(u64*)(ped + 0x1D0) & 0x4000000000000000ULL) != 0 && (*(u64*)(ped + 0x1D8) & 0x30) == 0x30) {
        f32 out[4];
        FUN_0019b718(out, ped + 0x30, dest, ped + 0x8B4, ped + 0x8BC);
        dx = out[0] - *(f32*)(ped + 0x30);
        dy = out[1] - *(f32*)(ped + 0x34);
        dest[0] = out[0]; dest[1] = out[1]; dest[2] = out[2]; dest[3] = out[3];
    }
    if (doAvoid && FUN_00204970(ped) != 0) {
        if ((((*(s64*)(ped + 0x48) << 0x12) >> 0x20) & 1) != 0 || *(s32*)(ped + 0x8CC) != 0) {
            if ((*(u64*)(ped + 0x1C8) & 0x2000000000ULL) != 0) {
                *(u64*)(ped + 0x1C8) &= ~0x2000000000ULL;
                FUN_002097b8(ped);
                *(u64*)(ped + 0x48) &= ~0x4000ULL;
            }
        }
        s32 idx = FUN_004701b8(D_00487A94, ped);
        if (wp == NULL && (s32)(D_004CD124 & 3) == (idx & 3)) {
            if (FUN_001c9f50(avoidBuf, ped) == 0) {
                FUN_002047d0(ped, dest);
            } else if (*(s16*)(ped + 0x388) == 0) {
                FUN_001ef918(ped, 1);
                goto lbl_after_avoid;
            } else {
                *(u64*)(ped + 0x1C8) |= 0x2000000000ULL;
            }
        }
    }
lbl_after_avoid:
    *(f32*)(ped + 0x420) = dest[0] - *(f32*)(ped + 0x30);
    *(f32*)(ped + 0x424) = dest[1] - *(f32*)(ped + 0x34);
    *(f32*)(ped + 0x428) = dest[2] - *(f32*)(ped + 0x38);
    *(f32*)(ped + 0x42C) = dest[3];
    f32 dist = sqrtf(dx * dx + dy * dy);
    f32 runThresh = 2.0f;
    u64 f12 = ((*(s64*)(ped + 0x1C8) << 0x12) >> 0x20) & 1;
    if (*(s32*)(ped + 0x550) == 6 && *(s32*)(ped + 0x8C4) == 6 && *(s32*)(ped + 0x8A4) == 8 &&
        FUN_0020c310(*(void**)(ped + 0x8A0)) != 0) {
        s32 tms = *(s32*)(*(u8**)(ped + 0x8A0) + 0x8A4);
        if (tms == 0x12 || tms == 0x11 || FUN_00219d50() != 0) {
            runThresh += runThresh;
            f12 = 0;
        }
    }
    if (dist < runThresh || *(s32*)(ped + 0x8A4) == 0x18) {
        if (*(s32*)(ped + 0x8A4) == 0xF) {
            s32 tms = *(s32*)(*(u8**)(ped + 0x8A0) + 0x8D4);
            if (tms != 1) moveState = tms;
        } else {
            moveState = 2;
        }
    } else {
        if (*(s32*)(ped + 0x8A4) == 0xF) {
            if (dist > runThresh) moveState = 4;
            else {
                s32 tms = *(s32*)(*(u8**)(ped + 0x8A0) + 0x8D4);
                if (tms != 1) moveState = tms;
            }
        } else {
            s32 o = *(s32*)(ped + 0x8A4);
            if (o == 0x31) moveState = 5;
            else if (o == 9 || o == 8 || o == 0x19 || o == 0x16 || (*(u64*)(ped + 0x1C8) & 0x4000ULL) != 0) moveState = 4;
            else moveState = 2;
        }
    }
    if (*(s32*)(ped + 0x8C4) == 7) {
        u8* tgt = (u8*)FUN_00218990(ped);
        if ((((*(s64*)(tgt + 0x48) << 0x1F) >> 0x20) & 7) == 3 && FUN_00219d50(tgt) != 0) {
            stopDist += (*(s32*)(ped + 0x550) == 6) ? 1.0f : 2.0f;
        }
    }
    if (wp != NULL || dist >= stopDist) {
        if (f12 != 0 && moveState != 5) moveState = 4;
        FUN_00204620(dist, ped, &moveState);
        if (*(u32*)(ped + 0x81C) < D_004CD104) {
            f32 ang = FUN_0044a648(*(f32*)(ped + 0x30) - dest[0], dest[1] - *(f32*)(ped + 0x34));
            f32 d = fabsf(ang - *(f32*)(ped + 0x8E0));
            *(f32*)(ped + 0x8E4) = ang;
            if (d > 3.1415927f) d = 6.2831855f - d;
            if (d > 1.5707964f) {
                if (dist < 1.0f || d > 2.3561945f) moveState = 1;
                else if (dist < 2.0f) moveState = 2;
            }
        } else if (*(f32*)(ped + 0x814) != 0.0f && *(f32*)(ped + 0x818) != 0.0f) {
            f32 ang = FUN_0044a648(*(f32*)(ped + 0x30) - *(f32*)(ped + 0x814), *(f32*)(ped + 0x818) - *(f32*)(ped + 0x34));
            f32 d = fabsf(ang - *(f32*)(ped + 0x8E0));
            *(f32*)(ped + 0x8E4) = ang;
            if (d > 3.1415927f) d = 6.2831855f - d;
            if (d > 1.5707964f) {
                if (dist < 1.0f) moveState = 1;
                else if (dist < 2.0f) moveState = ((*(u64*)(ped + 0x1C8) & 0x4000ULL) == 0) ? 2 : 4;
            }
            f32 adx = *(f32*)(ped + 0x30) - *(f32*)(ped + 0x814);
            f32 ady = *(f32*)(ped + 0x34) - *(f32*)(ped + 0x818);
            if (sqrtf(adx * adx + ady * ady) < 0.5f) {
                *(u32*)(ped + 0x81C) = 0; *(f32*)(ped + 0x814) = 0.0f; *(f32*)(ped + 0x818) = 0.0f;
            }
        }
        s32 curSt = *(s32*)(ped + 0x8C4);
        if (curSt == 8 || curSt == 9) {
            if (*(s32*)(ped + 0x8D4) < moveState || *(s32*)(ped + 0x8D4) == 6) FUN_001ef918(ped);
        } else if (curSt != 0xB && *(s32*)(ped + 0x8A4) != 0xC && *(s32*)(ped + 0x8CC) == 0) {
            FUN_001ef918(ped, moveState);
        }
        (*(void (**)(u8*, s32))(*(s32*)(ped + 0x5C) + 0x80))(ped, 0);
        *(u8**)(avoidBuf + 0xE8) = &D_00491E78;
        FUN_003cf9d8(avoidBuf + 0x80, 2);
        return 0;
    }
    if (*(s32*)(ped + 0x8A4) == 0xF) {
        s32 tms = *(s32*)(*(u8**)(ped + 0x8A0) + 0x8D4);
        if (tms == 1) {
            if (*(s32*)(ped + 0x8D4) != 1) {
                moveState = 1;
                *(u32*)(ped + 0x81C) = 0; *(f32*)(ped + 0x814) = 0.0f; *(f32*)(ped + 0x818) = 0.0f;
            }
        } else {
            moveState = tms;
        }
    } else if (*(s32*)(ped + 0x8D4) != 1) {
        moveState = 1;
        *(u32*)(ped + 0x81C) = 0; *(f32*)(ped + 0x814) = 0.0f; *(f32*)(ped + 0x818) = 0.0f;
    }
    s32 o = *(s32*)(ped + 0x8A4);
    if (o == 0x18 || o == 0x19 || o == 0x31 || o == 0x17 || o == 0x27 || o == 0x28 ||
        o == 0x2B || o == 0x2C || o == 0x2D || o == 0x35) {
        if (FUN_00218758(ped) == 0) *(u64*)(ped + 0x1C8) |= 0x10000000000ULL;
        else FUN_00218750(ped);
        *(u64*)(ped + 0x1C8) |= 0x40000000ULL;
    }
    *(u8**)(avoidBuf + 0xE8) = &D_00491E78;
    FUN_003cf9d8(avoidBuf + 0x80, 2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00204c40);
#endif

}
