#include "common.h"
#include "CPhysical.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CObject.h"
#include "CModelInfo.h"
#include "CPathFind.h"
#include "CSpecialCarEntity.h"
#include "CPlayerInfo.h"
#include "CCamera.h"
#include "CShadows.h"
#include "CWorld.h"
#include "CTimer.h"
#include "CTimeCycle.h"
#include "General.h"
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
    void FUN_001ffb20(u8* ped, s32 modelIdx);
    bool FUN_00203d18(f32 rate, u8* ped, f32* pos, s32 force);
    s32 FUN_00292b00(void* cut);
    s32 FUN_003899b0(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist, f32 unk8,
                     u32 id, u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 red, u8 green, u8 blue,
                     s32 temp, f32 upDist, f32 unk19);
    void FUN_003898e8(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, s32 g, void* h, void* pos, s32 r, s32 g2, s32 b2, s32 a2, s32 life);
    s32 FUN_00174838(void* ped);
    void FUN_00348988(void* phys);
    s32 FUN_0034a220(void* phys);
    void FUN_003562c0(void* phys, void* vec);
    void FUN_002c04c8(void* rwMatrix);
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
    CSpecialCarAttachmentData* FUN_0038e9f8(CSpecialCarAttachment* obj, void* pos, void* out);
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
    void FUN_002071a0(f32 a, void* ped, void* pos, s32 b, void* ent, s32 c, s32 d);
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
    void FUN_0038ad60(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, void* ent);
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
    void D_00306010(void* assoc, void* data);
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
    u32 FUN_001fbbf0(u8* ped, f32* dir);
    void FUN_001fbc10(u8* ped, void* ent);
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
extern CPathFind* D_00487490;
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
extern CPlayerInfo D_004E4910[];
extern u8 D_004E49CC[];
extern u8 D_004E49E0[];
extern u8 D_004E49E4[];
extern u8 D_004E49E8[];
extern u8 D_004E49EC[];
extern f32 D_004FE998[2];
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
extern u8 func_00470C20[];

// 0x001f4bf0
#ifdef NON_MATCHING
void CPed::ProcessControl() {
    bool checkWidget = false;
    bool playerSuffersSound = false;
    u8* const selfBytes = reinterpret_cast<u8*>(this);

    FUN_001566e0(m_pRwObject);
    m_nPedFlags2 &= ~0x8000ULL;
    if (IsPlayer() == 0) {
        checkWidget = m_nPedState != PED_DRIVING;
    }

    u32 widgetState[5];
    widgetState[0] = 0;
    widgetState[1] = 0;
    widgetState[2] = 0;
    widgetState[3] = 0;
    widgetState[4] = 0;

    if (m_nField8AC != 0 && m_nField8A8 < D_004CD104 && m_nPedState == 1) {
        m_nField8AC = 0;
        m_nPhysicalFlags2 |= 1ULL;
    }
    if ((((u32)m_nRandomSeed + D_004CD124) & 0x1F) == 0) {
        FUN_0036d5e8(this);
    }

    s32 alpha = FUN_0036ed68(m_pRwObject);
    s32 newAlpha;
    if ((m_nPedFlags0 & 0x8000000000000000ULL) != 0) {
        newAlpha = alpha - 8;
        FUN_00219c00(this);
        if (newAlpha < 0) {
            newAlpha = 0;
            FlagToDestroyWhenNextProcessed();
        }
    } else {
        newAlpha = alpha;
        if (alpha < 0xFF) {
            newAlpha = alpha + 0x10;
            if (newAlpha > 0xFF) {
                newAlpha = 0xFF;
            }
        }
    }
    FUN_0036ed60(m_pRwObject, newAlpha);
    m_nPedFlags0 &= ~0x800000ULL;
    m_nPedFlags &= ~0x400000000000ULL;
    FUN_001eeeb8(this);
    ProcessBuoyancy();
    if (m_nPedState == 0x41) {
        FUN_00174858(this);
        return;
    }

    FUN_002197b0(this);
    typedef void* (*GetHostInfoFn)(CPed*);
    void* hostInfo = reinterpret_cast<GetHostInfoFn*>(m_vtable)[0x78 / 4](this);
    typedef void (*HostUpdateFn)(void*);
    void** hostVtable = *reinterpret_cast<void***>(hostInfo);
    reinterpret_cast<HostUpdateFn*>(hostVtable)[0x18 / 4](hostInfo);

    if (checkWidget) {
        void* widget = &m_sub7E0;
        FUN_003cd5c0(widget, this, widgetState);
        if (FUN_00124c20(widget, this, widgetState) != 0) {
            m_nWidgetAnimIndex = 0xFF;
        }
        FUN_003cd208(widget, widgetState, this);
    }

    if (m_nPedState == PED_DEAD) {
        FUN_0014f420(this);
        if (D_00489F80 != 0 && !m_bIsInWater) {
            f32 checkRadius = 0.0f;
            u32 deadTime = D_004CD104 - m_nDeathTime;
            if (deadTime >= 2000) {
                if (deadTime < 7000) {
                    checkRadius = (f32)(deadTime - 2000) * 0.00015f;
                } else {
                    checkRadius = 0.75000006f;
                }
            }
            for (u32 i = 0; i < m_nNumNearPeds; i = (i + 1) & 0xFFFF) {
                CPed* nearPed = m_apNearPeds[i];
                if (nearPed->m_nPedState != 0x39 && nearPed->m_nPedState != PED_DEAD) {
                    f32 dx = nearPed->m_matrix.pos.x - m_matrix.pos.x;
                    f32 dy = nearPed->m_matrix.pos.y - m_matrix.pos.y;
                    f32 dz = nearPed->m_matrix.pos.z - m_matrix.pos.z;
                    if (dx * dx + dy * dy + dz * dz < checkRadius * checkRadius) {
                        nearPed->m_nDeathTime = 200;
                        nearPed->m_nPedFlags2 = (nearPed->m_nPedFlags2 & ~0x3000ULL) | 0x1000ULL;
                        if (nearPed->IsPlayer() != 0 && (nearPed->m_nPedFlags0 & 0x10) == 0 &&
                            nearPed->m_nPedState != 0x10 && nearPed->m_nPedState != 0x11) {
                            s16 camMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
                            if (camMode != 7 && camMode != 0x2E && camMode != 0x2F && camMode != 8 &&
                                camMode != 0x22 && camMode != 0x10 && camMode != 0x2D &&
                                TheCamera.Cams[TheCamera.ActiveCam].GetWeaponFirstPersonOn() == 0) {
                                FUN_001f0d68(nearPed, this, 1, 0, 0);
                                FUN_00203a70(reinterpret_cast<u8*>(nearPed), 500);
                            }
                        }
                    }
                }
            }
            if (deadTime > 2000) {
                CVectorPad bloodPos = m_matrix.pos;
                u32 dt = deadTime - 2000;
                if (dt < 5000) {
                    FUN_003899b0((f32)dt * 0.00015f, 0.0f, 0.0f, (f32)dt * -0.00015f, 4.0f, 1.0f,
                                 40.0f, 0.0f, reinterpret_cast<u32>(this) + 17, 1, D_00489190,
                                 &bloodPos, 0xFF, 0xFF, 0, 0, 0, 0.0f, 0.0f);
                } else if ((m_nFlags6F0 & 0x100000000ULL) == 0) {
                    FUN_003898e8(0.75000006f, 0.0f, 0.0f, -0.75000006f, 4.0f, 1.0f, 1,
                                 D_00489190, &bloodPos, 0xFF, 0xFF, 0, 0, 40000);
                    m_nFlags6F0 |= 0x100000000ULL;
                }
            }
        }
        if (FUN_00174838(this) != 0) {
            FUN_00174858(this);
        }
        if (m_bIsInWater) {
            m_nPedFlags0 &= ~3ULL;
            FUN_00348988(this);
            return;
        }
        if (FUN_0034a220(this) != 0) {
            return;
        }
        if (m_pMyVehicle != NULL) {
            return;
        }

        CMatrix savedMatrix;
        savedMatrix = m_matrix;
        volatile u64 stackFlags = 0;
        volatile f32 stackValue = 0.0f;
        stackFlags &= ~1ULL;
        stackValue = 0.0f;

        CVectorPad moveSpeed;
        moveSpeed.x = 0.0f;
        moveSpeed.y = 0.0f;
        moveSpeed.z = m_vecFrictionMoveSpeed.z;
        moveSpeed.pad = 0.0f;

        m_nFlags = (m_nFlags & 0xFFFFFFFDFFFD2DFFULL) | 0x200ULL;
        FUN_003562c0(this, &moveSpeed);
        ApplyMoveSpeed();
        if (FUN_0034a220(this) != 0) {
            m_matrix = savedMatrix;
            UpdateRW();
        }
        m_nFlags = (m_nFlags & 0xFFFFFFFFFFFF3DFFULL) | 0x8000ULL;
        FUN_00348988(this);
        if ((stackFlags & 1) != 0 && stackValue != 0.0f) {
            FUN_002c04c8(NULL);
        }
        return;
    }

    FUN_00219898(this);
    m_nPedFlags0 &= ~2ULL;
    if ((m_nPedFlags0 & 1) != 0 && D_004CD140 == 0 && m_pCurrentPhysSurface != NULL &&
        ((m_pCurrentPhysSurface->m_nFlags << 0x11) >> 0x20 & 1) != 0) {
        m_nFlags |= 0x20000ULL;
        return;
    }

    if (!IsPedInControl()) {
        m_nPanicCounter = 0;
    } else if (m_nWaitState == 0 && m_fDistanceTravelled < D_004CD110 * 0.01f) {
        s32 moveState = m_nStoredMoveState;
        if (moveState == 2 || moveState == 4 || moveState == 5) {
            if (m_nPanicCounter < 0x32) {
                m_nPanicCounter++;
            }
        } else {
            m_nPanicCounter = 0;
        }
    } else {
        m_nPanicCounter = 0;
    }

    if (m_fHealth <= 1.0f && m_nPedState < 0x29 && (m_nPedFlags0 & 0x3000) == 0) {
        FUN_0020a3b8(4.0f, 0.0f, this, 0x10, 0);
    }

    m_nPedFlags &= ~0x2000000020ULL;
    u64 pedFlags0 = m_nPedFlags0;
    if ((((s64)m_nFlags << 0x17) >> 0x20 & 1) != 0) {
        bool hasCollision = (m_pDamageEntity != NULL && m_fDamageImpulse > 0.0f);
        if (!hasCollision && IsPlayer() != 0 && (((s64)m_nFlags << 0x12) >> 0x20 & 1) != 0) {
            hasCollision = true;
        }
        if (hasCollision && m_nPedState != 0x39 &&
            FUN_00400370(FUN_003fe718(), this, reinterpret_cast<u32>(m_attractor)) == 0) {
            CEntity* collidingEnt = m_pDamageEntity;
            if (m_nPanicCounter == 0x32 && IsPedInControl()) {
                FUN_0020ed50(this, 0xC, NULL, 0, 0);
                pedFlags0 = m_nPedFlags0;
            } else if (collidingEnt != NULL) {
                u32 entityType = (collidingEnt->m_nFlags >> 1) & 7;
                switch (entityType) {
                case 1:
                case 4:
                case 5: {
                    CColModel* collidingCol = CModelInfo::ms_modelInfoPtrs[collidingEnt->m_nModelIndex]->GetColModel();
                    if ((((!collidingEnt->IsObject() ||
                           reinterpret_cast<CObject*>(collidingEnt)->m_nSpecialCollisionResponseCases == 4) &&
                          (collidingCol->m_boundBox.m_vecMax.x >= 3.0f ||
                           collidingCol->m_boundBox.m_vecMax.y >= 3.0f)) ||
                         IsPlayer() != 0)) {
                        if (IsPlayer() == 0) {
                            f32 angleToFace = FUN_0044a648(m_vecCentreOfMass.x, -m_vecCentreOfMass.y);
                            f32 angleDiff = fabsf(m_fRotationCur - angleToFace);
                            if (angleDiff > 3.1415927f) {
                                angleDiff = 6.2831855f - angleDiff;
                            }
                            f32 oldDestRot = FUN_00369178(m_fRotationDest);
                            if (m_nPedState == 0xB) {
                                if (m_vecCentreOfMass.x * m_matrix.up.x +
                                    m_vecCentreOfMass.y * m_matrix.up.y +
                                    m_vecCentreOfMass.z * m_matrix.up.z < -0.866f) {
                                    if (FUN_002118b0(this, collidingEnt) == 0) {
                                        pedFlags0 = m_nPedFlags0;
                                        goto set_hit_flag;
                                    }
                                    FUN_00212290(this);
                                }
                            } else {
                                bool doObjectCheck = false;
                                if (m_pedInObjective != NULL && (m_objective == 0xC || m_objective == 8)) {
                                    if (IsPlayer() == 0) {
                                        if (m_pLookTarget != NULL) {
                                            FUN_0036d4f8(m_pLookTarget, &m_pLookTarget);
                                        }
                                        m_pLookTarget = m_pedInObjective;
                                        if (m_pLookTarget != NULL) {
                                            FUN_0036d480(m_pLookTarget, &m_pLookTarget);
                                        }
                                        FUN_00203e30(selfBytes);
                                    } else if (angleDiff >= 0.34906587f && m_nPanicCounter < 0xB) {
                                        if (m_pLookTarget != NULL) {
                                            FUN_0036d4f8(m_pLookTarget, &m_pLookTarget);
                                        }
                                        m_pLookTarget = m_pedInObjective;
                                        if (m_pLookTarget != NULL) {
                                            FUN_0036d480(m_pLookTarget, &m_pLookTarget);
                                        }
                                        FUN_00203e30(selfBytes);
                                    } else if (FUN_002118b0(this, collidingEnt, &m_vecCentreOfMass) != 0) {
                                        FUN_00212290(this);
                                    } else if (m_vecCentreOfMass.z <= 0.5f) {
                                        if (m_objective == 8) {
                                            if (m_nPedType == 6 && m_nWaitState != 0xD) {
                                                m_nUnk944++;
                                            }
                                            FUN_0020ed50(this, 0xD, NULL, 0, 0);
                                        } else {
                                            FUN_0020ed50(this, 0x10, NULL, 0, 0);
                                            m_headingRate = 0.0f;
                                            FUN_001f0d68(this, m_pedInObjective, 1, 0, 0);
                                            FUN_00203a70(selfBytes, 3000);
                                            FUN_00174a90(this, 0x9D);
                                        }
                                    }
                                } else {
                                    doObjectCheck = true;
                                }
                                if (doObjectCheck) {
                                    if (m_nPedType != 6 && angleDiff < 0.2617994f && m_nWaitState == 0 &&
                                        (m_nStoredMoveState == 4 || m_nStoredMoveState == 5) &&
                                        m_vecCentreOfMass.z < 0.3f) {
                                        CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                            FUN_002159a8(this, m_pRwObject, 4));
                                        if (assoc == NULL) {
                                            assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                                FUN_002159a8(this, m_pRwObject, 5));
                                        }
                                        if (assoc != NULL && assoc->m_fBlendAmount > 0.9f &&
                                            (assoc->m_nFlags & 1) != 0) {
                                            FUN_0020ed50(this, 9, NULL, 0, 0);
                                        }
                                    }
                                    if (m_nPedState == 8) {
                                        CVector2D fleePos;
                                        fleePos.x = collidingEnt->m_matrix.pos.x;
                                        fleePos.y = collidingEnt->m_matrix.pos.y;
                                        u32 oldFleeTimer = m_fleeTimer;
                                        FUN_00205a68(this, &fleePos, 5000);
                                        if (oldFleeTimer != m_fleeTimer) {
                                            m_nPedStateTimer = D_004CD104 + 500;
                                        }
                                    } else if (m_nPedState == 9 && (angleDiff < 0.43633235f || m_nPanicCounter > 10)) {
                                        m_pLookEntity = collidingEnt;
                                        m_nLookTimer = D_004CD104 + 0x9C4;
                                        FUN_0036d480(collidingEnt, &m_pLookEntity);
                                        if (m_nWaitState != 9) {
                                            FUN_0020ed50(this, 10, NULL, 0, 0);
                                        }
                                        m_nPedStateTimer = D_004CD104 + 5000;
                                        FUN_00205df8(this);
                                    } else if (angleDiff < 1.0471976f) {
                                        CVectorPad probe;
                                        probe.x = m_matrix.pos.x + m_vecCentreOfMass.x * 4.0f;
                                        probe.y = m_matrix.pos.y + m_vecCentreOfMass.y * 4.0f;
                                        probe.z = m_matrix.pos.z;
                                        probe.pad = 0.0f;
                                        s32 nodeIdx = FUN_00268880(100.0f, D_00487490, &probe, 1, 0, 0, 0, 0, 0);
                                        f32 newAngle = 0.0f;
                                        if (m_objective == 8 || m_objective == 9) {
                                            f32 moveAngle = FUN_0044a648(-m_vecCentreOfMass.x, m_vecCentreOfMass.y);
                                            f32 curRot = m_fRotationCur;
                                            if (moveAngle < curRot) {
                                                moveAngle += 6.2831855f;
                                            }
                                            f32 deltaAngle = moveAngle - curRot;
                                            f32 turnRate = m_pedStats->m_fHeadingChangeRate * 0.017453294f;
                                            f32 targetAngle;
                                            if (deltaAngle > 3.1415927f) {
                                                newAngle = curRot - (turnRate + turnRate);
                                                targetAngle = curRot - (6.2831855f - deltaAngle) * 0.5f;
                                            } else {
                                                targetAngle = curRot + deltaAngle * 0.5f;
                                                newAngle = curRot + turnRate + turnRate;
                                            }
                                            m_fRotationCur = newAngle;
                                            m_nPedStateTimer = D_004CD104 + 200;
                                            if (m_nPedType == 6 && m_pedInObjective != NULL) {
                                                CPed* targetPed = m_pedInObjective;
                                                f32 targetAngleToPed = FUN_00369178(FUN_0044a648(
                                                    m_matrix.pos.x - targetPed->m_matrix.pos.x,
                                                    targetPed->m_matrix.pos.y - m_matrix.pos.y));
                                                f32 normalTargetAngle = FUN_00369178(targetAngle);
                                                if (targetAngleToPed < normalTargetAngle) {
                                                    targetAngleToPed += 6.2831855f;
                                                }
                                                if (targetAngleToPed - normalTargetAngle > 2.617994f &&
                                                    targetAngleToPed - normalTargetAngle < 3.6651917f) {
                                                    m_nCopsState = 1;
                                                }
                                            }
                                        } else {
                                            s32 pedState = m_nPedState;
                                            if (pedState == 6 || pedState == 0x18) {
                                                CPathNode* node = &D_00487490->m_pathNodes[nodeIdx];
                                                f32 nx = (f32)node->x * 0.125f;
                                                f32 ny = (f32)node->y * 0.125f;
                                                newAngle = FUN_0044a648(m_matrix.pos.x - nx, ny - m_matrix.pos.y);
                                                CVectorPad dest;
                                                FUN_002189e0(&dest, this);
                                                if ((nx - m_matrix.pos.x) * (dest.x - m_matrix.pos.x) +
                                                    (ny - m_matrix.pos.y) * (dest.y - m_matrix.pos.y) < 0.0f) {
                                                    m_fRotationCur = m_fRotationDest;
                                                    goto done_switch;
                                                }
                                            } else if (pedState == 5) {
                                                FUN_002186b0(this, &D_00487490->m_pathNodes[nodeIdx]);
                                                CVectorPad pos;
                                                FUN_00218bc8(&pos, this);
                                                newAngle = FUN_0044a648(m_matrix.pos.x - pos.x, pos.y - m_matrix.pos.y);
                                            } else if (pedState == 0xB) {
                                                CVectorPad pos;
                                                FUN_00218c20(&pos, this);
                                                newAngle = FUN_0044a648(m_matrix.pos.x - pos.x, pos.y - m_matrix.pos.y);
                                            } else {
                                                CPathNode* node = &D_00487490->m_pathNodes[nodeIdx];
                                                f32 nx = (f32)node->x * 0.125f;
                                                f32 ny = (f32)node->y * 0.125f;
                                                if (nx == 0.0f && ny == 0.0f) {
                                                    nx = m_matrix.pos.x + m_vecCentreOfMass.x * 3.0f +
                                                         ((f32)(FUN_00408058() & 0x1FF) * 0.004f - 1.0f);
                                                    ny = m_matrix.pos.y + m_vecCentreOfMass.y * 3.0f +
                                                         ((f32)(FUN_00408058() & 0x1FF) * 0.004f - 1.0f);
                                                }
                                                newAngle = FUN_0044a648(m_matrix.pos.x - nx, ny - m_matrix.pos.y);
                                                if (m_nPedState != 0xB) {
                                                    m_nPedStateTimer = D_004CD104 + 500;
                                                }
                                            }
                                            f32 rot = FUN_00369178(newAngle);
                                            m_fRotationDest = rot;
                                            if (m_fRotationCur + 3.1415927f < rot) {
                                                rot -= 6.2831855f;
                                                m_fRotationDest = rot;
                                            } else if (rot < m_fRotationCur - 3.1415927f) {
                                                rot += 6.2831855f;
                                                m_fRotationDest = rot;
                                            }
                                            if (oldDestRot == rot && m_nPedStateTimer < D_004CD104) {
                                                m_nPedStateTimer = D_004CD104 + 200;
                                                m_fRotationDest = rot + 1.5707964f;
                                            }
                                        }
                                    }
                                }
                            }
                            if (m_nPedState != 5 && m_nPedState != 9) {
                                FUN_00218750(this);
                            }
                        set_hit_flag:
                            m_nPedFlags0 |= 0x8000ULL;
                            goto done_switch;
                        }
                        SetDirectionToWalkAroundObject(collidingEnt);
                        pedFlags0 = m_nPedFlags0;
                    }
                    break;
                }
                case 2:
                case 7: {
                    if (entityType == 7) {
                        CSpecialCarEntity* specialCar = reinterpret_cast<CSpecialCarEntity*>(collidingEnt);
                        if (specialCar->m_pAttachedEntity->IsType(func_00470C20) == 0) {
                            pedFlags0 = m_nPedFlags0;
                            break;
                        }
                    }
                    CVehicle* collidingVehicle = reinterpret_cast<CVehicle*>(collidingEnt);
                    f32 oldHealth = m_fHealth;
                    playerSuffersSound = false;
                    f32 vehicleSpeedSq = collidingVehicle->m_vecFrictionMoveSpeed.x * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                         collidingVehicle->m_vecFrictionMoveSpeed.y * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                         collidingVehicle->m_vecFrictionMoveSpeed.z * collidingVehicle->m_vecFrictionMoveSpeed.z;
                    if (collidingVehicle == m_pLastVehicle) {
                        m_nPedFlags |= 0x20ULL;
                    }
                    if (collidingVehicle->m_nModelIndex == 0x118 && IsPlayer() != 0 && vehicleSpeedSq > 0.0001f) {
                        f32 dir[2];
                        dir[0] = -collidingVehicle->m_vecFrictionMoveSpeed.x;
                        dir[1] = -collidingVehicle->m_vecFrictionMoveSpeed.y;
                        u32 d = FUN_001fbbf0(selfBytes, dir);
                        m_nPedFlags0 &= ~1ULL;
                        FUN_002022f0(selfBytes, 1000, d + 0x1C, 0);
                        FUN_00174a90(this, 0x67);
                        FUN_001d7940(75.0f, this, collidingVehicle, 0x2A, 0, d & 0xFF, 0);
                    } else if (vehicleSpeedSq > 0.0025000002f) {
                        f32 impact = m_fDamageImpulse;
                        if (IsPlayer() != 0 && (m_nPedFlags0 & 1) != 0) {
                            f32 dot = (m_vecAnimMoveDelta.y * m_matrix.up.x) * m_vecCentreOfMass.x +
                                      (m_vecAnimMoveDelta.y * m_matrix.up.y) * m_vecCentreOfMass.y +
                                      (m_vecAnimMoveDelta.y * m_matrix.up.z) * m_vecCentreOfMass.z;
                            if (dot < 0.0f) {
                                impact += dot * m_fMass;
                                if (impact < 0.0f) {
                                    impact = 0.0f;
                                }
                            }
                        }
                        if (impact > m_fMass * 0.05f) {
                            FUN_002fa458(impact, 1.0f, &D_00520D60, collidingVehicle->m_audioEntityId, 0xA7);
                        }
                        if (IsPlayer() == 0) {
                            FUN_001da320(m_fDamageImpulse, this, collidingVehicle);
                            if (m_pCollidingEntity != collidingVehicle) {
                                m_nPedFlags |= 0x2000000000ULL;
                            }
                        } else {
                            if (impact > 20.0f) {
                                impact = 20.0f;
                            }
                            if (impact > 5.0f) {
                                if (impact > 13.0f) {
                                    FUN_00174a90(this, 0x67);
                                } else {
                                    playerSuffersSound = true;
                                }
                            }
                            f32 vehicleAngle = 0.0f;
                            if (-collidingVehicle->m_matrix.up.x != 0.0f || collidingVehicle->m_matrix.up.y != 0.0f) {
                                vehicleAngle = FUN_0044a648(-collidingVehicle->m_matrix.up.x,
                                                            collidingVehicle->m_matrix.up.y);
                            }
                            CColModel* vehicleCol = CModelInfo::ms_modelInfoPtrs[collidingVehicle->m_nModelIndex]->GetColModel();
                            f32 cx = (vehicleCol->m_boundBox.m_vecMin.x + vehicleCol->m_boundBox.m_vecMax.x) * 0.5f;
                            f32 cy = (vehicleCol->m_boundBox.m_vecMin.y + vehicleCol->m_boundBox.m_vecMax.y) * 0.5f;
                            f32 cz = (vehicleCol->m_boundBox.m_vecMin.z + vehicleCol->m_boundBox.m_vecMax.z) * 0.5f;
                            f32 wx = collidingVehicle->m_matrix.right.x * cx +
                                     collidingVehicle->m_matrix.up.x * cy +
                                     collidingVehicle->m_matrix.at.x * cz +
                                     collidingVehicle->m_matrix.pos.x;
                            f32 wy = collidingVehicle->m_matrix.right.y * cx +
                                     collidingVehicle->m_matrix.up.y * cy +
                                     collidingVehicle->m_matrix.at.y * cz +
                                     collidingVehicle->m_matrix.pos.y;
                            f32 dx = wx - m_matrix.pos.x;
                            f32 dy = wy - m_matrix.pos.y;
                            f32 angleToPed = 0.0f;
                            if (-dx != 0.0f || dy != 0.0f) {
                                angleToPed = FUN_0044a648(-dx, dy);
                            }
                            f32 angleBetween = FUN_00369178(vehicleAngle - angleToPed);
                            f32 boxAngle = 0.0f;
                            if (vehicleCol->m_boundBox.m_vecMax.x - vehicleCol->m_boundBox.m_vecMin.x != 0.0f ||
                                vehicleCol->m_boundBox.m_vecMax.y - vehicleCol->m_boundBox.m_vecMin.y != 0.0f) {
                                boxAngle = FUN_0044a648(
                                    vehicleCol->m_boundBox.m_vecMax.x - vehicleCol->m_boundBox.m_vecMin.x,
                                    vehicleCol->m_boundBox.m_vecMax.y - vehicleCol->m_boundBox.m_vecMin.y);
                            }
                            f32 relX = m_matrix.pos.x - collidingVehicle->m_matrix.pos.x;
                            f32 relY = m_matrix.pos.y - collidingVehicle->m_matrix.pos.y;
                            f32 relZ = m_matrix.pos.z - collidingVehicle->m_matrix.pos.z;
                            f32 relLenSq = relX * relX + relY * relY + relZ * relZ;
                            if (relLenSq > 0.0f) {
                                f32 inv = 1.0f / CVectorSqrt(relLenSq);
                                relX *= inv;
                                relY *= inv;
                                relZ *= inv;
                            } else {
                                relX = 1.0f;
                            }
                            f32 pushDot = 0.0f;
                            if (boxAngle <= fabsf(angleBetween) && fabsf(angleBetween) <= 3.1415927f - boxAngle) {
                                if (angleBetween > 0.0f) {
                                    f32 sideDot = -collidingVehicle->m_matrix.right.x * collidingVehicle->m_vecFrictionMoveSpeed.x -
                                                  collidingVehicle->m_matrix.right.y * collidingVehicle->m_vecFrictionMoveSpeed.y -
                                                  collidingVehicle->m_matrix.right.z * collidingVehicle->m_vecFrictionMoveSpeed.z;
                                    if (vehicleSpeedSq > 0.010000001f && sideDot < 0.1f &&
                                        (collidingVehicle->m_matrix.right.x * m_matrix.up.x +
                                         collidingVehicle->m_matrix.right.y * m_matrix.up.y +
                                         collidingVehicle->m_matrix.right.z * m_matrix.up.z > 0.0f) &&
                                        (relX * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                         relY * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                         relZ * collidingVehicle->m_vecFrictionMoveSpeed.z > 0.0f)) {
                                        FUN_00209908(this, collidingVehicle, 1);
                                    }
                                } else {
                                    f32 sideDot = collidingVehicle->m_matrix.right.x * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                                  collidingVehicle->m_matrix.right.y * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                                  collidingVehicle->m_matrix.right.z * collidingVehicle->m_vecFrictionMoveSpeed.z;
                                    if (vehicleSpeedSq > 0.010000001f && sideDot < 0.1f &&
                                        (collidingVehicle->m_matrix.right.x * m_matrix.up.x +
                                         collidingVehicle->m_matrix.right.y * m_matrix.up.y +
                                         collidingVehicle->m_matrix.right.z * m_matrix.up.z < 0.0f) &&
                                        (relX * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                         relY * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                         relZ * collidingVehicle->m_vecFrictionMoveSpeed.z > 0.0f)) {
                                        FUN_00209908(this, collidingVehicle, 1);
                                    }
                                }
                            } else {
                                pushDot = relX * collidingVehicle->m_vecFrictionMoveSpeed.x +
                                          relY * collidingVehicle->m_vecFrictionMoveSpeed.y +
                                          relZ * collidingVehicle->m_vecFrictionMoveSpeed.z;
                            }
                            if (pushDot > 0.1f) {
                                m_nPedFlags0 &= ~1ULL;
                                f32 dir[2];
                                dir[0] = -collidingVehicle->m_vecFrictionMoveSpeed.x;
                                dir[1] = -collidingVehicle->m_vecFrictionMoveSpeed.y;
                                u32 d = FUN_001fbbf0(selfBytes, dir);
                                FUN_002022f0(selfBytes, 1000, d + 0x1C, 0);
                                f32 damage = 50.0f;
                                if (collidingVehicle->m_nModelIndex != -0x3AB) {
                                    damage = ((pedFlags0 >> 0x25) & 1) ? 10.0f : 20.0f;
                                }
                                FUN_001d7940(damage, this, collidingVehicle, 0x2A, 0, d & 0xFF, 0);
                                if (m_matrix.pos.z < 0.0f && collidingVehicle->m_nModelIndex == -0x3AB) {
                                    FUN_00215190(this);
                                }
                                FUN_00174a90(this, 0x67);
                                if (m_pCollidingEntity != collidingVehicle) {
                                    m_nPedFlags |= 0x2000000000ULL;
                                }
                            } else if (m_nPedState != 0x11) {
                                FUN_001f0d68(this, collidingVehicle, 1, 0, 0);
                                FUN_00203a70(selfBytes, 700);
                                if (m_pCollidingEntity != collidingVehicle) {
                                    m_nPedFlags |= 0x2000000000ULL;
                                }
                            }
                        }
                    } else {
                        s32 objective = m_objective;
                        bool specialObjective = (objective == 0x18 || objective == 0x27 || objective == 0x28 ||
                                                 objective == 0x2B || objective == 0x2C || objective == 0x2D ||
                                                 objective == 0x35 || objective == 0x12 || objective == 0x31 ||
                                                 objective == 0x19);
                        if (!IsPedInControl() || (IsPlayer() != 0 && !specialObjective)) {
                            if (IsPlayer() != 0 && (m_nPedFlags0 & 0x1000) == 0) {
                                u32 flag = 0;
                                if ((collidingVehicle->m_nFlags & 0xE) == 0xE) {
                                    CSpecialCarEntity* specialCar = reinterpret_cast<CSpecialCarEntity*>(collidingEnt);
                                    CSpecialCarAttachment* attachment = specialCar->m_pAttachedEntity;
                                    if (attachment->m_pData == NULL) {
                                        u8 tmp[4];
                                        attachment->m_pData = FUN_0038e9f8(attachment, attachment->m_aKey0A, tmp);
                                        attachment->m_nUnk04 = tmp[0];
                                    }
                                    CSpecialCarAttachmentData* data =
                                        static_cast<CSpecialCarAttachmentData*>(attachment->m_pData);
                                    flag = (u32)(data->m_nFlagsC8 >> 32) & 1;
                                } else {
                                    flag = (collidingVehicle->m_pDriver != NULL) ? 1 : 0;
                                }
                                if (!IsPedInControl() || m_fMoveSpeed != 0.0f ||
                                    (m_nPedFlags0 & 0x10) != 0 || D_004CD104 <= m_lookTimer || flag == 0) {
                                    FUN_001f0d68(this, collidingVehicle, 1, 0, 0);
                                    FUN_00203a70(selfBytes, 500);
                                } else {
                                    FUN_00237ff8(this, 0, 1, 0);
                                    FUN_001f0d68(this, collidingVehicle, 1, 0, 0);
                                    FUN_00203a70(selfBytes, 0x514);
                                    s32 weaponType = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
                                    if (weaponType == 0 ||
                                        FUN_00200148(selfBytes, weaponType) == 3 ||
                                        FUN_00200148(selfBytes, weaponType) == 5 ||
                                        FUN_00200148(selfBytes, weaponType) == 1) {
                                        m_nPedFlags |= 0x100ULL;
                                    }
                                }
                            }
                        } else {
                            if (collidingVehicle == m_pCurrentPhysSurface && IsPlayer() == 0) {
                                if (fabsf(m_fRotationCur - m_fRotationDest) < 0.01f) {
                                    if (FUN_002118b0(this, collidingVehicle, 0) != 0) {
                                        FUN_00212290(this);
                                    }
                                }
                            } else if ((m_nPedFlags0 & 0x10000) == 0 && m_nPedState != 0x11) {
                                bool callWalkAround = false;
                                if ((((s64)collidingVehicle->m_nFlags << 0x1C) >> 0x20 & 0x1F) != 0 ||
                                    CharCreatedBy == 2 ||
                                    D_004CD104 >= D_004E4910[D_004CD128].m_nLastBumpPlayerCarTimer) {
                                    if (m_nPedState == 0x18) {
                                        SetDirectionToWalkAroundObject(collidingVehicle);
                                        D_004E4910[D_004CD128].m_nLastBumpPlayerCarTimer = m_nPedStateTimer;
                                    } else {
                                        callWalkAround = true;
                                    }
                                } else if (m_nPedStateTimer < D_004CD104) {
                                    if (FUN_00218a48(this) != collidingVehicle) {
                                        FUN_00205c20(this, collidingVehicle, 4000);
                                        m_nPedFlags0 &= ~0x40000000ULL;
                                        FUN_001ef918(this, 2);
                                    }
                                } else if (m_nPedState == 0x18) {
                                    SetDirectionToWalkAroundObject(collidingVehicle);
                                    D_004E4910[D_004CD128].m_nLastBumpPlayerCarTimer = m_nPedStateTimer;
                                } else {
                                    callWalkAround = true;
                                }
                                if (callWalkAround) {
                                    FUN_001fbc10(selfBytes, collidingVehicle);
                                }
                            }
                        }
                    }
                    if (m_fHealth < oldHealth && playerSuffersSound) {
                        FUN_00174a90(this, 0x68);
                    }
                    pedFlags0 = m_nPedFlags0;
                    break;
                }
                case 3: {
                    CPed* otherPed = reinterpret_cast<CPed*>(collidingEnt);
                    FUN_001d9268(this, otherPed);
                    if (FUN_0020c310(otherPed) != 0) {
                        FUN_00174a90(this, 0x9B);
                        if (m_nMoveState >= 2 && otherPed->IsPedInControl() &&
                            otherPed->m_fMoveSpeed < 1.0f && (otherPed->m_nPedFlags0 & 0x10) == 0 &&
                            otherPed->m_lookTimer < D_004CD104) {
                            FUN_00237ff8(otherPed, 0);
                            FUN_001f0d68(otherPed, this, 1, 0, 0);
                            FUN_00203a70(reinterpret_cast<u8*>(otherPed), 0x514);
                            s32 weaponType = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
                            if (otherPed->m_Weapons[otherPed->m_nActiveWeaponSlot].m_eWeaponType == 0 ||
                                FUN_00200148(reinterpret_cast<u8*>(otherPed), weaponType) == 3 ||
                                FUN_00200148(reinterpret_cast<u8*>(otherPed), weaponType) == 5 ||
                                FUN_00200148(reinterpret_cast<u8*>(otherPed), weaponType) == 1) {
                                otherPed->m_nPedFlags |= 0x100ULL;
                                goto done_switch;
                            }
                        }
                    }
                    pedFlags0 = m_nPedFlags0;
                    break;
                }
                default:
                done_switch:
                    pedFlags0 = m_nPedFlags0;
                    break;
                }
            }
        }
        s32 pedState = m_nPedState;
        bool doStuck = false;
        if ((pedFlags0 & 0x1000) != 0) {
            doStuck = true;
        } else {
            bool isJumpOrFall = (pedState == 0x2B || pedState == 0x2C);
            if (!isJumpOrFall && m_fDamageImpulse > 0.0f) {
                f32 forceScale = ((m_nPedFlags0 & 1) == 0) ? 0.5f : 4.0f;
                FUN_00347d20(m_vecCentreOfMass.x * forceScale, m_vecCentreOfMass.y * forceScale, 0.0f, this);
            }
            pedFlags0 = m_nPedFlags0;
            if ((pedFlags0 & 0x1000) != 0) {
                doStuck = true;
            } else if ((pedFlags0 & 1) == 0 && (((s64)m_nPedFlags0 << 0x1F) >> 0x20 & 1) == 0 &&
                       pedState == 0x2D) {
                doStuck = true;
            }
        }
        if (doStuck && pedState != 0x39 && pedState != 0x3A) {
            u32 counter = m_nPedStateTimer;
            f32 dx = 0.0f;
            f32 dy = 0.0f;
            f32 dz = 0.0f;
            if (counter - 1 < 1000) {
                dx = m_matrix.pos.x - m_vecLastSafePosition.x;
                dy = m_matrix.pos.y - m_vecLastSafePosition.y;
                dz = m_matrix.pos.z - m_vecLastSafePosition.z;
            } else {
                m_nPedStateTimer = 0;
                m_vecLastSafePosition = m_matrix.pos;
            }
            counter = m_nPedStateTimer + 1;
            m_nPedStateTimer = counter;
            f32 minStep = (D_004CD110 > 0.5f) ? D_004CD110 : 0.5f;
            bool stuck = false;
            if ((f32)counter > 50.0f / (minStep * 4.0f) &&
                dx * dx + dy * dy + dz * dz < (f32)counter * 0.01f) {
                stuck = true;
            } else if (m_nCollisionRecords > 1 &&
                       (f32)counter > 50.0f / (minStep + minStep) &&
                       fabsf(dz) < (f32)counter * 0.004f) {
                stuck = true;
            }
            if (stuck) {
                if (((((u32)(m_nFlags >> 0x36)) + D_004CD124 + 3) & 7) == 0) {
                    CVectorPad pos;
                    pos.x = m_matrix.pos.x;
                    pos.y = m_matrix.pos.y;
                    pos.z = m_matrix.pos.z + 1.0f;
                    pos.pad = m_matrix.pos.pad;
                    CColPoint hit;
                    CEntity* hitEnt = NULL;
                    if (FUN_001921a0(m_matrix.pos.z - 1.04f, &pos, &hit, &hitEnt, 1, 1, 0, 1, 0) != 0) {
                        if ((m_nPedFlags & 0x20000000ULL) == 0 || hit.m_vecPosition.z + 1.04f < m_matrix.pos.z) {
                            m_matrix.pos.z = hit.m_vecPosition.z + 1.04f;
                            UpdateRW();
                            m_nPedFlags &= ~0x20000000ULL;
                        }
                        FUN_00202f98(selfBytes);
                        m_nPedFlags0 |= 1ULL;
                    }
                } else {
                    bool handled = false;
                    if (IsPlayer() != 0 && m_nPedState != 0x2B && m_nPedState != 0x2C) {
                        CPad* pad = static_cast<CPad*>(FUN_002852a8(0));
                        if (FUN_00286050(pad) != 0) {
                            s32 lx = FUN_00285690(static_cast<CPad*>(FUN_002852a8(0)));
                            s32 ly = FUN_002857e8(static_cast<CPad*>(FUN_002852a8(0)));
                            if (fabsf((f32)lx) > 0.0f || fabsf((f32)ly) > 0.0f) {
                                f32 angle = FUN_00369178(FUN_0044a648(-(f32)lx, -(f32)ly) - D_006F4CB8);
                                m_fRotationCur = angle;
                                m_fRotationDest = angle;
                                f32 px = m_matrix.pos.x;
                                f32 py = m_matrix.pos.y;
                                f32 pz = m_matrix.pos.z;
                                f32 sx = FUN_0044a0e0(0.0f);
                                f32 cx = FUN_0044a2d0(0.0f);
                                f32 sy = FUN_0044a0e0(0.0f);
                                f32 cy = FUN_0044a2d0(0.0f);
                                f32 sz = FUN_0044a0e0(angle);
                                f32 cz = FUN_0044a2d0(angle);
                                m_matrix.right.x = sz * sy - cz * cx * cy;
                                m_matrix.right.y = cz * sy + sz * cx * cy;
                                m_matrix.right.z = -sx * cy;
                                m_matrix.up.x = -cz * sx;
                                m_matrix.up.y = sz * sx;
                                m_matrix.up.z = cx;
                                m_matrix.at.x = sz * cy + cz * cx * sy;
                                m_matrix.at.y = cz * cy - sz * cx * sy;
                                m_matrix.at.z = sx * sy;
                                m_matrix.pos.x = px;
                                m_matrix.pos.y = py;
                                m_matrix.pos.z = pz;
                            }
                            FUN_00212290(this);
                            m_nPedStateTimer = 0;
                            m_vecLastSafePosition = m_matrix.pos;
                            handled = true;
                        }
                    }
                    if (!handled) {
                        if (IsPlayer() == 0) {
                            CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                FUN_002159a8(this, m_pRwObject, 0x89));
                            if (assoc == NULL) {
                                assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                    FUN_002159a8(this, m_pRwObject, 0x8C));
                            }
                            if (assoc != NULL) {
                                assoc->m_nFlags |= 4;
                                assoc->m_fBlendDelta = -3.0f;
                            }
                        } else {
                            s32 lx = FUN_00285690(static_cast<CPad*>(FUN_002852a8(0)));
                            s32 ly = FUN_002857e8(static_cast<CPad*>(FUN_002852a8(0)));
                            if (fabsf((f32)lx) > 0.0f || fabsf((f32)ly) > 0.0f) {
                                f32 angle = FUN_00369178(FUN_0044a648(-(f32)lx, -(f32)ly) - D_006F4CB8);
                                m_fRotationCur = angle;
                                m_fRotationDest = angle;
                                f32 px = m_matrix.pos.x;
                                f32 py = m_matrix.pos.y;
                                f32 pz = m_matrix.pos.z;
                                f32 sx = FUN_0044a0e0(0.0f);
                                f32 cx = FUN_0044a2d0(0.0f);
                                f32 sy = FUN_0044a0e0(0.0f);
                                f32 cy = FUN_0044a2d0(0.0f);
                                f32 sz = FUN_0044a0e0(angle);
                                f32 cz = FUN_0044a2d0(angle);
                                m_matrix.right.x = sz * sy - cz * cx * cy;
                                m_matrix.right.y = cz * sy + sz * cx * cy;
                                m_matrix.right.z = -sx * cy;
                                m_matrix.up.x = -cz * sx;
                                m_matrix.up.y = sz * sx;
                                m_matrix.up.z = cx;
                                m_matrix.at.x = sz * cy + cz * cx * sy;
                                m_matrix.at.y = cz * cy - sz * cx * sy;
                                m_matrix.at.z = sx * sy;
                                m_matrix.pos.x = px;
                                m_matrix.pos.y = py;
                                m_matrix.pos.z = pz;
                            }
                            CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                FUN_002159a8(this, m_pRwObject, 0x89));
                            if (assoc == NULL) {
                                assoc = reinterpret_cast<CAnimBlendAssociation*>(
                                    FUN_002159a8(this, m_pRwObject, 0x8C));
                            }
                            if (assoc != NULL) {
                                assoc->m_nFlags |= 4;
                                assoc->m_fBlendDelta = -3.0f;
                            }
                            if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
                                FUN_00219340(this, 1);
                            }
                        }
                    }
                }
            } else if (m_nCollisionRecords == 1 && m_aCollisionRecords[0] != NULL &&
                       m_aCollisionRecords[0]->IsBuilding() &&
                       (f32)counter > 50.0f / (minStep + minStep) &&
                       fabsf(dz) < (f32)counter * 0.004f) {
                f32 sideX = -dy;
                f32 sideY = dx;
                f32 sideZ = 1.0f;
                f32 lenSq = sideX * sideX + sideY * sideY + 1.0f;
                if (lenSq > 0.0f) {
                    f32 inv = 1.0f / CVectorSqrt(lenSq);
                    sideX *= inv;
                    sideY *= inv;
                    sideZ = inv;
                } else {
                    sideX = 1.0f;
                }
                CColPoint hit1;
                CColPoint hit2;
                CEntity* hitEnt = NULL;
                f32 z1 = 500.0f;
                f32 z2 = 501.0f;
                CVectorPad p1;
                p1.x = m_matrix.pos.x + sideX;
                p1.y = m_matrix.pos.y + sideY;
                p1.z = m_matrix.pos.z + sideZ;
                if (FUN_001921a0(-20.0f, &p1, &hit1, &hitEnt, 1, 0, 0, 0, 0) != 0) {
                    z1 = hit1.m_vecPosition.z;
                }
                CVectorPad p2;
                p2.x = m_matrix.pos.x - sideX;
                p2.y = m_matrix.pos.y - sideY;
                p2.z = m_matrix.pos.z - sideZ;
                if (FUN_001921a0(-20.0f, &p2, &hit2, &hitEnt, 1, 0, 0, 0, 0) != 0) {
                    z2 = hit2.m_vecPosition.z;
                }
                s32 side = 0;
                f32 refZ = m_matrix.pos.z - 1.04f;
                if (z1 > refZ && z2 < 500.0f) {
                    side = 1;
                } else if (z1 > refZ && z2 > refZ) {
                    side = 1;
                } else if (z2 > refZ && z1 < 499.0f) {
                    side = 2;
                }
                if (side != 0 && (m_nPedFlags & 0x20000000ULL) == 0) {
                    if (side == 2) {
                        m_matrix.pos = hit2.m_vecPosition;
                    } else {
                        m_matrix.pos = hit1.m_vecPosition;
                    }
                    m_matrix.pos.z += 1.04f;
                    UpdateRW();
                    FUN_00202f98(selfBytes);
                    m_nPedFlags0 |= 1ULL;
                }
                if (z1 < z2) {
                    sideX = -sideX;
                    sideY = -sideY;
                }
                FUN_00347d20(sideX * 4.0f, sideY * 4.0f, 4.0f, this);
                SetPosn(m_matrix.pos.x + sideX * 0.25f, m_matrix.pos.y + sideY * 0.25f,
                        m_matrix.pos.z + sideZ * 0.25f);
                f32 angle = FUN_00369178(FUN_0044a648(-sideX, sideY));
                m_fRotationCur = angle;
                m_fRotationDest = angle;
                f32 px = m_matrix.pos.x;
                f32 py = m_matrix.pos.y;
                f32 pz = m_matrix.pos.z;
                f32 sx = FUN_0044a0e0(0.0f);
                f32 cx = FUN_0044a2d0(0.0f);
                f32 sy = FUN_0044a0e0(0.0f);
                f32 cy = FUN_0044a2d0(0.0f);
                f32 sz = FUN_0044a0e0(angle);
                f32 cz = FUN_0044a2d0(angle);
                m_matrix.right.x = sz * sy - cz * cx * cy;
                m_matrix.right.y = cz * sy + sz * cx * cy;
                m_matrix.right.z = -sx * cy;
                m_matrix.up.x = -cz * sx;
                m_matrix.up.y = sz * sx;
                m_matrix.up.z = cx;
                m_matrix.at.x = sz * cy + cz * cx * sy;
                m_matrix.at.y = cz * cy - sz * cx * sy;
                m_matrix.at.z = sx * sy;
                m_matrix.pos.x = px;
                m_matrix.pos.y = py;
                m_matrix.pos.z = pz;
                if (m_nPedState != 0x2D && (m_nPedFlags0 & 0x20000000ULL) == 0) {
                    FUN_002022f0(selfBytes, 1000, 0x1E, 1);
                }
                m_nPedFlags0 &= ~0x1000ULL;
            } else if (m_vecCentreOfMass.z > 0.4f) {
                if (pedState == 0x2B || pedState == 0x2C) {
                    u32 timer = m_nWaitTimer;
                    if (timer >= 0x7D1) {
                        m_nWaitTimer = 0;
                    } else if (timer <= 999) {
                        m_nWaitTimer = timer + FUN_0030c984(D_004CD110 * 20.0f);
                    }
                }
                f32 nx = m_vecCentreOfMass.x;
                f32 ny = m_vecCentreOfMass.y;
                if (fabsf(nx) + fabsf(ny) > 0.0f) {
                    f32 lenSq = nx * nx + ny * ny;
                    if (lenSq > 0.0f) {
                        f32 inv = 1.0f / CVectorSqrt(lenSq);
                        nx *= inv;
                        ny *= inv;
                    } else {
                        nx = 1.0f;
                    }
                    if ((pedState == 0x2B || pedState == 0x2C) && m_nWaitTimer < 300) {
                        FUN_00347d20(nx * -4.0f, ny * -4.0f, 0.0f, this);
                    } else {
                        FUN_00347d20(nx + nx, ny + ny, 0.0f, this);
                    }
                }
            }
        } else if (!doStuck && m_nPedStateTimer < 0x3E9) {
            m_nPedStateTimer = 0;
        }
    } else {
        u32 counter = m_nPedStateTimer;
        m_nPedFlags0 = pedFlags0 & ~0x8000ULL;
        if (counter < 0x3E9) {
            if (counter < 0x1F5) {
                if ((pedFlags0 & 0x1000) == 0) {
                    m_nPedStateTimer = 0;
                } else if (counter != 0) {
                    m_nPedStateTimer = counter - 1;
                }
            } else {
                m_nPedStateTimer = 0;
            }
        }
    }

    pedFlags0 = m_nPedFlags0;
    if ((pedFlags0 & 0x200000000000ULL) != 0) {
        FUN_0030a318(this);
        pedFlags0 = m_nPedFlags0;
    }
    if ((pedFlags0 & 0x800000000000000ULL) != 0) {
        if (!IsPedInControl()) {
            if (m_nPedState == 0x37) {
                m_nPedFlags0 |= 0x1000000000000ULL;
                FUN_003bb670(this, 0x10, m_pMyVehicle);
                m_nPedFlags0 &= ~0x800000000000000ULL;
            }
        } else {
            FUN_001f2f40(this);
            FUN_00206568(this, static_cast<s8>(m_nPathDir));
            m_nPedFlags0 &= ~0x800000000000000ULL;
        }
    }

    if ((m_nPedFlags0 & 1) == 0 && m_vecFrictionMoveSpeed.z > 0.25f) {
        f32 scale = FUN_0044aa28(0.95f, D_004CD110);
        CVectorPad speed;
        speed.x = scale * m_vecFrictionMoveSpeed.x;
        speed.y = scale * m_vecFrictionMoveSpeed.y;
        speed.z = scale * m_vecFrictionMoveSpeed.z;
        speed.pad = 0.0f;
        FUN_003562c0(this, &speed);
    }

    bool skipPhysics = false;
    if (IsPlayer() == 0 && (m_nPedFlags0 & 1) != 0 &&
        m_vecFrictionMoveSpeed.x == 0.0f && m_vecFrictionMoveSpeed.y == 0.0f &&
        m_vecFrictionMoveSpeed.z == 0.0f &&
        (m_nMoveState == 0 || m_nMoveState == 1) &&
        m_vecAnimMoveDelta.x == 0.0f && m_vecAnimMoveDelta.y == 0.0f &&
        m_nPedState != 0x2B && m_nPedState != 0x2C &&
        (m_nPedFlags0 & 0x1000) == 0) {
        skipPhysics = (m_pCurrentPhysSurface == NULL);
    }
    if (((m_nFlags >> 0x34) & 1) == 0) {
        u64 flags = m_nPhysicalFlags2;
        m_nPhysicalFlags2 = flags & ~2ULL;
        if (((flags << 0x1F) >> 0x20 & 1) != 0) {
            skipPhysics = false;
        }
    } else {
        m_nPhysicalFlags2 |= 2ULL;
    }
    if (skipPhysics) {
        m_fDamageImpulse = 0.0f;
        m_nFlags &= 0xFFFFFFFDFFED6FFFULL;
        m_nCollisionRecords = 0;
        m_nDamagePieceType = 0;
        m_pDamageEntity = NULL;
        m_vecMoveFriction.x = 0.0f;
        m_vecMoveFriction.y = 0.0f;
        m_vecMoveFriction.z = 0.0f;
        m_vecTurnSpeed.x = 0.0f;
        m_vecTurnSpeed.y = 0.0f;
        m_vecTurnSpeed.z = 0.0f;
    } else {
        FUN_00348988(this);
    }

    if (m_nPedState == 0x39 && (m_nPedFlags0 & 0x20000000ULL) == 0) {
        if (((m_nPedFlags0 & 1) != 0 && m_pCurrentPhysSurface != NULL &&
             IsPlayer() == 0 &&
             (reinterpret_cast<CPhysical*>(m_pCurrentPhysSurface)->m_nPhysicalFlags & 0x400000000ULL) == 0) ||
            m_bIsInWater ||
            (((s64)m_nFlags << 0x17) >> 0x20 & 1) == 0) {
            FUN_0020a818(this);
        }
        m_pCurrentPhysSurface = NULL;
        return;
    }

    FUN_001ffd88(selfBytes);
    PlayFootSteps();
    if (m_nPedState != PED_DEAD) {
        FUN_001f1d38(this);
        FUN_001f2df0(this);
    }
    FUN_001f25f0(this);
    if (IsPlayer() != 0) {
        FUN_001aab38(this);
    }

    typedef CBaseModelInfo* (*GetModelInfoFn)(CEntity*);
    CBaseModelInfo* modelInfo = reinterpret_cast<GetModelInfoFn*>(m_vtable)[0x70 / 4](this);
    if (modelInfo != NULL && (modelInfo->m_hashKey >> 9 & 1) == 0 && IsPedInControl() &&
        (m_nPedFlags0 & 1) == 0 && m_pDamageEntity == NULL) {
        if (m_attachedTo == NULL) {
            if (CheckIfInTheAir()) {
                FUN_00202c68(selfBytes);
                m_nPedFlags &= ~0x20000000ULL;
            }
        } else {
            m_nPedFlags0 &= ~0x1000ULL;
        }
    }

    FUN_003bc9a8(this);
    if ((m_nPedFlags2 & 1) == 0) {
        CAnimBlendAssociation* assoc = NULL;
        bool isHeavy = false;
        s32 curWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(curWeapon));
        if (IsPlayer() == 0 && (curWeapon == 0x18 || curWeapon == 0x1A)) {
            isHeavy = true;
        }
        if (weaponInfo != NULL) {
            s32 anim1 = (FUN_00476098(weaponInfo, 0x8000) == 0) ? 0 : 0xD9;
            assoc = reinterpret_cast<CAnimBlendAssociation*>(FUN_002159a8(this, m_pRwObject, anim1));
            if (assoc == NULL) {
                s32 anim2 = (FUN_00476098(weaponInfo, 0x8000) == 0) ? 0 : 0xD8;
                assoc = reinterpret_cast<CAnimBlendAssociation*>(FUN_002159a8(this, m_pRwObject, anim2));
            }
        }
        m_pedIK.m_nFlags &= ~0xF8;
        if ((m_nPedFlags0 & 0x100) != 0 && assoc == NULL && !isHeavy) {
            FUN_001f1438(this);
        }
        if ((m_nPedFlags0 & 0x200) != 0) {
            FUN_001f1610(this);
        }
        if ((m_nPedFlags0 & 0x10) != 0 && m_nPedState != 0x11 && !isHeavy) {
            FUN_001f0f08(this);
        } else if ((m_nPedFlags0 & 0x80) != 0) {
            FUN_001f1258(this);
        }
    }
    if ((m_nPedFlags0 & 0x1000) != 0) {
        FUN_00202d78(selfBytes);
    }
    if ((m_nPedFlags0 & 0x200000) != 0 && m_nPedState != 0x2E && m_nPedState != 0x2D) {
        m_nPedFlags0 &= ~0x200000ULL;
        m_fRotationDest = m_fRotationCur - 1.5707964f;
        m_fRotationCur = m_fRotationCur - 1.5707964f;
    }
    if (m_nWaitState != 0) {
        FUN_0020f638(this);
    }
    FUN_001d47b8(this);

    switch (m_nPedState) {
    case 1:
        FUN_00201fd0(selfBytes);
        break;
    case 2:
    case 3:
        FUN_00203e30(selfBytes);
        break;
    case 5:
        FUN_00206878(this);
        break;
    case 8: {
        f32 pos[2];
        FUN_00218a98(pos, this);
        D_004FE998[0] = pos[0];
        D_004FE998[1] = pos[1];
        FUN_00205df8(this);
        break;
    }
    case 9: {
        CPed* target = reinterpret_cast<CPed*>(FUN_00218a48(this));
        if (target == NULL) {
            m_nPedFlags &= ~0x1000000000ULL;
            FUN_00201ef0(selfBytes);
        } else if (m_nPedStateTimer < D_004CD104) {
            CPed* targetAgain = reinterpret_cast<CPed*>(FUN_00218a48(this));
            D_004FE998[0] = targetAgain->m_matrix.pos.x;
            D_004FE998[1] = targetAgain->m_matrix.pos.y;
            FUN_00205df8(this);
        }
        break;
    }
    case 0xB:
        FUN_002097e8(this);
        break;
    case 0xF:
        FUN_002021b8(selfBytes);
        break;
    case 0x10:
        FUN_001d26c8(this);
        break;
    case 0x11: {
        CPed* target = reinterpret_cast<CPed*>(FUN_001f4a60(this));
        u32 tmp[2];
        tmp[0] = 0;
        tmp[1] = 0;
        if (target != NULL && FUN_001d5878(target, this, tmp) != 0) {
            FUN_002201a0(target, this);
        }
        break;
    }
    case 0x14:
        FUN_0020ab58(this);
        break;
    case 0x16:
    case 0x32: {
        CEntity* ent = m_pPointGunAt;
        if (ent != NULL && (ent->m_nFlags & 0xE) == 6 &&
            FUN_002fce00(2.0943952f, ent, this) != 0) {
            FUN_0021fb38(ent, this);
        }
        FUN_001d06a0(this);
        break;
    }
    case 0x18:
        FUN_0020b558(this);
        break;
    case 0x19:
        FUN_0030a7d0(this);
        break;
    case 0x1D:
        FUN_00210d58(this);
        break;
    case 0x1E:
        FUN_001d6f20(this);
        break;
    case 0x20:
        if (IsPlayer() == 0) {
            u8* fire = reinterpret_cast<u8*>(m_pFire);
            if (fire == NULL) {
                FUN_002190c0(this, 0);
                FUN_00206568(this, 0);
                FUN_0020ed50(this, 0x14, NULL, 0, 0);
            } else if (m_fleeTimer < D_004CD104 && fire[1] == 0) {
                FUN_002be8d0(fire);
            } else {
                f32 pos[2];
                if (FUN_00218a48(this) != NULL) {
                    CPed* target = reinterpret_cast<CPed*>(FUN_00218a48(this));
                    D_004FE998[0] = target->m_matrix.pos.x;
                    D_004FE998[1] = target->m_matrix.pos.y;
                } else {
                    FUN_00218a98(pos, this);
                    D_004FE998[0] = pos[0];
                    D_004FE998[1] = pos[1];
                }
                FUN_00205df8(this);
            }
        }
        break;
    case 0x24:
        FUN_0020b280(this);
        break;
    case 0x27:
        if (FUN_002044e0(selfBytes) != 0) {
            FUN_002045b0(selfBytes);
        }
        break;
    case 0x2C:
        FUN_00212030(this);
        break;
    case 0x2D:
        FUN_00202808(selfBytes);
        break;
    case 0x2E:
        FUN_00203240(selfBytes);
        break;
    case 0x37: {
        CVehicle* vehicle = m_pMyVehicle;
        if (vehicle == NULL) {
            if (m_objective == 0x11 || m_objective == 0x12) {
                FUN_003021c0(this);
            }
            FUN_00219cb8(this, 0);
            FUN_00219340(this, 0);
            FlagToDestroyWhenNextProcessed();
            return;
        }
        if (vehicle->m_pDriver == this) {
            FUN_001dd4b0(this);
            if (m_pMyVehicle == NULL) {
                return;
            }
        } else {
            FUN_0020d7f0(this);
            FUN_0020d9b8(this);
        }
        if (IsPlayer() == 0 && vehicle->m_vehType == 1) {
            CPed* player = reinterpret_cast<CPed*>(FUN_0024a430());
            if (player->m_pCurrentPhysSurface == vehicle &&
                (CharCreatedBy != 2 || (m_nPedFlags & 0x10000000ULL) == 0)) {
                FUN_003bb670(this, 0x32, reinterpret_cast<CPed*>(FUN_0024a430()));
            }
        }
        break;
    }
    case 0x40:
        if ((m_pedStats->m_nPedStatsFlags & 0x80) == 0) {
            if (FUN_002159a8(this, m_pRwObject, 0x9C) == NULL) {
                FUN_00215928(this, m_pRwObject, 0, 0x9C);
                FUN_00174a90(this, 0x76);
            }
        } else {
            if (FUN_002159a8(this, m_pRwObject, 0x9D) == NULL) {
                FUN_00215928(this, m_pRwObject, 0, 0x9D);
                FUN_00214a90(this, 0x76, 0x5DC);
            }
        }
        break;
    case 0x43:
        FUN_00300b88(this);
        return;
    case 0x44:
        FUN_002026f0(selfBytes);
        break;
    }

    FUN_001f4a70(this);
    SetMoveAnim(0);
    if (((m_nPedFlags0 & 0x8000000ULL) != 0 || m_nField78F != 0) && D_00489F80 != 0) {
        if (m_nField78F != 0) {
            m_nField78F--;
        }
        if ((D_004CD124 & 7) == 0) {
            f32 dx = m_matrix.pos.x - TheCamera.m_matrix.pos.x;
            f32 dy = m_matrix.pos.y - TheCamera.m_matrix.pos.y;
            f32 dz = m_matrix.pos.z - TheCamera.m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < 2500.0f) {
                f32 a1 = (f32)(FUN_00408058() & 0x7F) * 0.0015f + 0.15f;
                CVectorPad pos;
                pos.x = m_matrix.pos.x + (f32)(s32)((FUN_00408058() & 0x7F) - 0x40) * 0.007f;
                pos.y = m_matrix.pos.y + (f32)(s32)((FUN_00408058() & 0x7F) - 0x40) * 0.007f;
                pos.z = m_matrix.pos.z + 1.0f;
                pos.pad = 0.0f;
                FUN_003898e8(a1, 0.0f, 0.0f, -a1, 4.0f, 1.0f, 1, D_00489190, &pos,
                             0xFF, 0xFF, 0, 0, (FUN_00408058() & 0xFFF) + 2000);
            }
        }
    }
    FUN_00174858(this);
    if (IsInVehicle() != 0 && m_pMyVehicle == NULL) {
        if (m_objective == 0x11 || m_objective == 0x12) {
            FUN_003021c0(this);
        }
        FUN_00219cb8(this, 0);
    }
    if ((m_nPedFlags & 0x4000000ULL) != 0 && m_pMyVehicle != NULL &&
        m_pMyVehicle->m_pDriver != NULL && IsPlayer() != 0 &&
        FUN_003e9840(m_pMyVehicle) != 0 && (m_nPedFlags & 0x8000000ULL) == 0) {
        m_nPedFlags |= 0x8000000ULL;
        FUN_00174a90(this, 0x77);
    }
    if (m_nDelayedSoundId >= 0 && m_nDelayedSoundTimer < D_004CD104) {
        FUN_00174a90(this, m_nDelayedSoundId);
        m_nDelayedSoundTimer = 0;
        m_nDelayedSoundId = -1;
    }
    if (D_00486D94 != 0 && m_nPedType == 4 && m_leader == NULL) {
        FUN_00211868(this, reinterpret_cast<CPed*>(FUN_0024a430()));
    }
    if (IsPlayer() == 0 && m_Weapons[m_nActiveWeaponSlot].m_eWeaponType == 0xB &&
        m_nPedState != 0x10 && IsInVehicle() == 0) {
        FUN_002fa458(0.0f, 1.0f, &D_00520D60, m_audioEntityId, 0x34);
    }
    if (checkWidget) {
        CBaseModelInfo* modelInfo2 = reinterpret_cast<GetModelInfoFn*>(m_vtable)[0x70 / 4](this);
        FUN_00123b78(modelInfo2, this, widgetState);
    }
    u64 flags = m_nPedFlags2;
    m_nPedFlags2 = (flags & ~0x10000000ULL) | (((flags << 0x11) >> 0x20 & 1ULL) << 0x1C);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f4bf0);
#endif


// 0x001f93b0
#ifdef NON_MATCHING
s32 CPed::ProcessEntityCollision(CEntity* collidingEnt, CColPoint* collidingPoints) {
    bool collidedWithBoat = false;
    s32 belowTorsoCollided = 0;
    f32 gravityEffect = D_004CD110 * -0.15f;

    if (!UsesCollision() && !m_bJustCheckCollision) {
        return 0;
    }

    if (collidingEnt->IsVehicle()) {
        s32 vehicleType = static_cast<CVehicle*>(collidingEnt)->m_vehType;
        if (vehicleType == 1 || vehicleType == 2) {
            collidedWithBoat = true;
        } else if (vehicleType == 8 && m_nPedState == PED_DEAD) {
            return 0;
        }
    }

    if (!m_bIsVehicleBeingShifted && !bSkipLineCol && !collidingEnt->IsPed()) {
        if (!bCollisionProcessed) {
            m_pCurrentPhysSurface = NULL;
            if (bIsStanding) {
                bIsStanding = false;
                bWasStanding = true;
            }
            bCollisionProcessed = true;
            bStillOnValidPoly = false;
            m_fCollisionSpeed += CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                             m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y) * D_004CD110;

            bool checkGround = false;
            if (IsPlayer() == 0) {
                if (m_fCollisionSpeed < 1.0f ||
                    (m_fCollisionSpeed < 2.0f && m_nPedState == 5)) {
                    checkGround = true;
                }
            }
            if (checkGround) {
                CVector pos;
                pos.x = m_matrix.pos.x;
                pos.y = m_matrix.pos.y;
                pos.z = m_matrix.pos.z;
                f32 potentialGroundZ = pos.z - 1.04f;
                if (bWasStanding) {
                    pos.z -= 0.25f;
                }
                CColPoint intersectionPoint;
                if (FUN_002b8d00(potentialGroundZ, &pos, &intersectionPoint, &GetCollPoly()) != 0) {
                    bool headStuck = bHeadStuckInCollision;
                    bStillOnValidPoly = true;
                    if (!headStuck || intersectionPoint.m_vecPosition.z + 1.04f < m_matrix.pos.z) {
                        m_matrix.pos.z = intersectionPoint.m_vecPosition.z + 1.04f;
                        if (headStuck) {
                            bHeadStuckInCollision = false;
                        }
                    }
                    CPedHostInfo* hostInfo = GetPedHostInfo();
                    if (FUN_00125f78(hostInfo) == 0 || m_vecFrictionMoveSpeed.z <= 0.0f) {
                        CVectorPad speed = m_vecFrictionMoveSpeed;
                        speed.z = 0.0f;
                        SetFrictionMoveSpeed(speed);
                        bIsStanding = true;
                    }
                } else {
                    GetCollPoly().valid = false;
                    m_fCollisionSpeed = 0.0f;
                    bHitSteepSlope = false;
                }
            } else {
                GetCollPoly().valid = false;
                m_fCollisionSpeed = 0.0f;
                bHitSteepSlope = false;
            }
        }

        if (!bStillOnValidPoly) {
            CVector potentialCenter;
            potentialCenter.x = m_matrix.pos.x;
            potentialCenter.y = m_matrix.pos.y;
            potentialCenter.z = m_matrix.pos.z - 0.52f;

            CColModel* hisColModel = CModelInfo::ms_modelInfoPtrs[collidingEnt->m_nModelIndex]->GetColModel();
            f32 totalRadius = (hisColModel->m_boundSphere.m_fRadius + 0.52f) - gravityEffect;
            if (bWasStanding) {
                if (collidedWithBoat) {
                    totalRadius += fabsf(gravityEffect);
                    potentialCenter.z += gravityEffect + gravityEffect;
                } else {
                    potentialCenter.z += gravityEffect;
                }
            }

            const CVector& boundCenter = hisColModel->m_boundSphere.m_vecCenter;
            f32 centreX = collidingEnt->m_matrix.right.x * boundCenter.x +
                          collidingEnt->m_matrix.up.x * boundCenter.y +
                          collidingEnt->m_matrix.at.x * boundCenter.z +
                          collidingEnt->m_matrix.pos.x;
            f32 centreY = collidingEnt->m_matrix.right.y * boundCenter.x +
                          collidingEnt->m_matrix.up.y * boundCenter.y +
                          collidingEnt->m_matrix.at.y * boundCenter.z +
                          collidingEnt->m_matrix.pos.y;
            f32 centreZ = collidingEnt->m_matrix.right.z * boundCenter.x +
                          collidingEnt->m_matrix.up.z * boundCenter.y +
                          collidingEnt->m_matrix.at.z * boundCenter.z +
                          collidingEnt->m_matrix.pos.z;
            f32 dx = potentialCenter.x - centreX;
            f32 dy = potentialCenter.y - centreY;
            f32 dz = potentialCenter.z - centreZ;
            if (dx * dx + dy * dy + dz * dz < totalRadius * totalRadius) {
                CColLine ourLine;
                ourLine.m_vecStart.x = m_matrix.pos.x;
                ourLine.m_vecStart.y = m_matrix.pos.y;
                ourLine.m_vecStart.z = m_matrix.pos.z;
                ourLine.m_vecEnd.x = m_matrix.pos.x;
                ourLine.m_vecEnd.y = m_matrix.pos.y;
                ourLine.m_vecEnd.z = m_matrix.pos.z - 1.04f;
                if (bWasStanding) {
                    ourLine.m_vecEnd.z += gravityEffect;
                    ourLine.m_vecStart.z -= 0.25f;
                }

                f32 minDist = 1.0f;
                CColPoint intersectionPoint;
                belowTorsoCollided = FUN_002b8508(&ourLine, collidingEnt, hisColModel,
                                                  &intersectionPoint, &minDist, 0, 0, &GetCollPoly());
                if (collidedWithBoat && bWasStanding && belowTorsoCollided == 0) {
                    ourLine.m_vecStart.z = ourLine.m_vecEnd.z;
                    ourLine.m_vecEnd.z += gravityEffect;
                    belowTorsoCollided = FUN_002b8508(&ourLine, collidingEnt, hisColModel,
                                                      &intersectionPoint, &minDist, 0, 0, &GetCollPoly());
                }
                if (belowTorsoCollided != 0) {
                    bool apply = true;
                    if (bIsStanding) {
                        if (m_matrix.pos.z >= intersectionPoint.m_vecPosition.z + 1.04f) {
                            if (!collidedWithBoat ||
                                m_matrix.pos.z >= intersectionPoint.m_vecPosition.z + 3.12f) {
                                apply = false;
                            }
                        }
                    }

                    if (apply) {
                        if (collidingEnt->IsVehicle() || collidingEnt->IsObject()) {
                            m_pCurrentPhysSurface = collidingEnt;
                            if (collidingEnt != NULL) {
                                collidingEnt->RegisterReference(&m_pCurrentPhysSurface);
                            }
                            m_vecOffsetFromPhysSurface.x = intersectionPoint.m_vecPosition.x - collidingEnt->m_matrix.pos.x;
                            m_vecOffsetFromPhysSurface.y = intersectionPoint.m_vecPosition.y - collidingEnt->m_matrix.pos.y;
                            m_vecOffsetFromPhysSurface.z = intersectionPoint.m_vecPosition.z - collidingEnt->m_matrix.pos.z;
                            m_pCurSurface = collidingEnt;
                            if (collidingEnt != NULL) {
                                collidingEnt->RegisterReference(&m_pCurSurface);
                            }
                            GetCollPoly().valid = false;
                            if (collidingEnt->IsVehicle() &&
                                (static_cast<CVehicle*>(collidingEnt)->m_vehType == 1 ||
                                 static_cast<CVehicle*>(collidingEnt)->m_vehType == 2)) {
                                bOnBoat = true;
                            } else {
                                bOnBoat = false;
                            }
                        } else {
                            m_pCurSurface = collidingEnt;
                            if (collidingEnt != NULL) {
                                collidingEnt->RegisterReference(&m_pCurSurface);
                            }
                            bOnBoat = false;
                            bTryingToReachDryLand = false;
                        }

                        bool headStuck = bHeadStuckInCollision;
                        if ((!headStuck || intersectionPoint.m_vecPosition.z + 1.04f < m_matrix.pos.z) &&
                            m_nPedState != 0x2C) {
                            m_matrix.pos.z = intersectionPoint.m_vecPosition.z + 1.04f;
                            if (headStuck) {
                                bHeadStuckInCollision = false;
                            }
                        }
                    }

                    u8 surface = intersectionPoint.m_nSurfaceTypeB;
                    if (apply) {
                        m_nSurfaceTouched = surface;
                        if (surface == SURFACE_STEEP_CLIFF) {
                            bHitSteepSlope = true;
                            DamageNormal().x = intersectionPoint.m_vecNormal.x;
                            DamageNormal().y = intersectionPoint.m_vecNormal.y;
                            DamageNormal().z = intersectionPoint.m_vecNormal.z;
                            DamageNormal().pad = intersectionPoint.m_vecNormal.pad;
                        }
                    }

                    CAnimBlendAssociation* fallAnim = reinterpret_cast<CAnimBlendAssociation*>(
                        FUN_002159a8(this, m_pRwObject, 0x8B));
                    if (!bWasStanding) {
                        f32 speedX = m_vecFrictionMoveSpeed.x;
                        f32 speedY = m_vecFrictionMoveSpeed.y;
                        f32 verticalSpeed = m_vecFrictionMoveSpeed.z;
                        f32 speed2D = CVectorSqrt(speedX * speedX + speedY * speedY);
                        bool canTakeFallDamage = true;
                        if ((speed2D > 0.66f && !bPushedAlongByCar) || verticalSpeed < -0.25f) {
                            if (m_pCollidingEntity != collidingEnt) {
                                f32 overSpeed = speed2D - 0.25f;
                                f32 fallDamage = (overSpeed > 0.0f) ? overSpeed * 100.0f : 0.0f;
                                f32 damage = fallDamage;
                                if (verticalSpeed < -0.25f) {
                                    damage += (-0.25f - verticalSpeed) * 300.0f;
                                }
                                u32 direction = 2;
                                if (speedX > 0.01f || speedX < -0.01f ||
                                    speedY > 0.01f || speedY < -0.01f) {
                                    f32 dirVec[3] = {-speedX, -speedY, -verticalSpeed};
                                    direction = FUN_001fbbf0(reinterpret_cast<u8*>(this), dirVec);
                                }
                                if (FUN_0036c650(surface) != 0) {
                                    damage *= 0.5f;
                                }
                                InflictDamage(collidingEnt, 0x2F, damage, 0, direction, 0);
                                if (IsPlayer() != 0 && fallDamage > 5.0f) {
                                    FUN_00174a90(this, 0x69);
                                    FUN_002fa458(1.0f, 1.0f, &D_00520D60, m_audioEntityId, 0x24);
                                }
                                canTakeFallDamage = false;
                            }
                        }
                        if (canTakeFallDamage && fallAnim != NULL &&
                            verticalSpeed < D_004CD110 * -0.016f) {
                            InflictDamage(collidingEnt, 0x2F, 15.0f, 0, 2, 0);
                        }
                    }

                    CPedHostInfo* hostInfo = GetPedHostInfo();
                    if (FUN_00125f78(hostInfo) == 0 || m_vecFrictionMoveSpeed.z <= 0.0f) {
                        CVectorPad speed = m_vecFrictionMoveSpeed;
                        speed.z = 0.0f;
                        SetFrictionMoveSpeed(speed);
                        bIsStanding = true;
                    }
                } else {
                    bOnBoat = false;
                }
            }
        }
    }

    CColModel* ourColModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    CColModel* hisColModel = CModelInfo::ms_modelInfoPtrs[collidingEnt->m_nModelIndex]->GetColModel();
    s32 numCollisions = FUN_002b8ed0(this, ourColModel, collidingEnt, hisColModel, collidingPoints, 0, 0);
    s32 result = numCollisions;
    if (collidingEnt->m_nModelIndex == 0x159 && m_nPedState != PED_DEAD) {
        result = 0;
    }
    if (result > 0 || belowTorsoCollided != 0) {
        AddCollisionRecord(collidingEnt);
        if (!collidingEnt->IsBuilding()) {
            static_cast<CPhysical*>(collidingEnt)->AddCollisionRecord(this);
        }
        if (result > 0 && (collidingEnt->IsBuilding() || collidingEnt->GetIsStatic())) {
            m_bHasHitWall = true;
        }
    }
    if ((collidingEnt->IsBuilding() || collidingEnt->GetIsStatic()) &&
        bWasStanding && result > 0) {
        for (s32 i = 0; i < result; i++) {
            CColPoint* colPoint = &collidingPoints[i];
            f32 normalX = colPoint->m_vecNormal.x;
            f32 normalY = colPoint->m_vecNormal.y;
            f32 normalZ = colPoint->m_vecNormal.z;
            if (normalZ < -0.99f && IsPlayer() != 0) {
                f32 speedX = m_vecFrictionMoveSpeed.x;
                f32 speedY = m_vecFrictionMoveSpeed.y;
                f32 speed2D = CVectorSqrt(speedX * speedX + speedY * speedY);
                if (speed2D < 0.001f) {
                    speed2D = 0.001f;
                }
                normalX = -speedX / speed2D;
                normalY = -speedY / speed2D;
                bHeadStuckInCollision = true;
                m_matrix.pos.z -= 0.05f;
                if (normalZ < 0.0f && normalZ > -1.0f) {
                    normalZ = 0.0f;
                }
            } else {
                f32 length2D = CVectorSqrt(normalX * normalX + normalY * normalY);
                if (length2D != 0.0f) {
                    normalX /= length2D;
                    normalY /= length2D;
                }
            }
            f32 lengthSq = normalX * normalX + normalY * normalY + normalZ * normalZ;
            if (lengthSq > 0.0f) {
                f32 invLength = 1.0f / CVectorSqrt(lengthSq);
                normalX *= invLength;
                normalY *= invLength;
                normalZ *= invLength;
            } else {
                normalX = 1.0f;
            }
            colPoint->m_vecNormal.x = normalX;
            colPoint->m_vecNormal.y = normalY;
            colPoint->m_vecNormal.z = normalZ;
            if (colPoint->m_nSurfaceTypeB == SURFACE_STEEP_CLIFF) {
                bHitSteepSlope = true;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001f93b0);
#endif

extern "C" {

// 0x001fa3d8
void FUN_001fa3d8(u8* ped, void* ent) {
    if (*(void**)(ped + 0x820) != NULL) {
        FUN_0036d4f8(*(void**)(ped + 0x820), ped + 0x820);
    }
    *(void**)(ped + 0x820) = ent;
    if (ent != NULL) {
        FUN_0036d480(ent, ped + 0x820);
        __asm__("nop\n");
    }
}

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

}

// 0x001fa480
void particleProduceFootSplash(f32 size, CPed* ped, const CVectorPad& pos, s32 count) __asm__("FUN_001fa480");
#ifdef NON_MATCHING
void particleProduceFootSplash(f32 size, CPed* ped, const CVectorPad& pos, s32 count) {
    u32 rgba = 0x20202020;
    const CVectorPad& forward = ped->GetForward();
    for (s32 i = 0; i < count; i++) {
        CVectorPad p;
        CVectorPad dir;
        p.x = pos.x + FUN_004080b8() * 0.2f - 0.1f;
        p.y = pos.y + FUN_004080b8() * 0.2f - 0.1f;
        p.z = pos.z;
        p.pad = pos.pad;
        dir.x = forward.x * -0.05f;
        dir.y = forward.y * -0.05f;
        dir.z = forward.z * -0.05f;
        dir.pad = 0.0f;
        u32 r = FUN_00408058();
        FUN_001e9078(size, 0x26, &p, &dir, 0, &rgba, 0, 0, r & 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa480);
#endif

// 0x001fa600
void particleProduceFootDust(f32 size, CPed* ped, const CVectorPad& pos, s32 count) __asm__("FUN_001fa600");
#ifdef NON_MATCHING
void particleProduceFootDust(f32 size, CPed* ped, const CVectorPad& pos, s32 count) {
    u32 rgba = 0;
    switch (ped->m_nSurfaceTouched) {
    case SURFACE_TARMAC:
    case SURFACE_GRAVEL:
    case SURFACE_PAVEMENT:
    case SURFACE_SAND:
    case SURFACE_SAND_BEACH:
    case SURFACE_CONCRETE_BEACH:
        for (s32 i = 0; i < count; i++) {
            CVectorPad p;
            CVectorPad dir;
            p.x = pos.x + -0.1f + 0.2f * FUN_004080b8();
            p.y = pos.y + -0.1f + 0.2f * FUN_004080b8();
            p.z = pos.z;
            p.pad = pos.pad;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
            dir.pad = 0.0f;
            FUN_001e9078(size, 0x33, &p, &dir, 0, &rgba, 0, 0, 0);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa600);
#endif

// 0x001fa740
#ifdef NON_MATCHING
void CPed::TransformToNode(CVectorPad& pos, s32 node) {
    void* hier = FUN_0019b478(m_pRwObject);
    s32 idx = FUN_0024e880(hier, m_pFrames[node]->m_nBoneId);
    s32 mats = FUN_0024e878(hier);
    FUN_00175338(&pos, &pos, 1, reinterpret_cast<void*>(mats + idx * 0x40));
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa740);
#endif

extern "C" {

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

}

// 0x001fa830
#ifdef NON_MATCHING
s32 CPed::IsFreeAimBlocked() {
    s32 state = m_nPedState;
    if (state != 0x2D && state != 0x2E) {
        if (state == 0x30) {
            return 1;
        }
        if ((m_nPedFlags0 & 1ULL) == 0) {
            if (state != PED_DEAD && state != 0x39) {
                return 1;
            }
        }
        if ((m_nPedFlags & 0x1000ULL) != 0) {
            if (state != PED_DEAD && state != 0x39) {
                return 1;
            }
        }
        if (state != 0x11) {
            return 0;
        }
        CPedHostInfo* hostInfo = GetPedHostInfo();
        s32 animGroupId = hostInfo->GetAnimGroupId();
        CPedAnimGroupInfo* animGroups = *reinterpret_cast<CPedAnimGroupInfo**>(D_00481960 + 8);
        if (((animGroups[animGroupId].m_nFlags >> 0x2C) & 2) == 0) {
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
void CPed::PlayFootSteps() {
    s32 state = m_nPedState;
    if (state == 0x38 || state == 0x3D || state == 0x3F || state == 0x2E || state == 0x2D || state == 0x30) {
        return;
    }

    bool footPosRValid = false;
    bool footPosLValid = false;
    CAnimBlendAssociation* assocList = reinterpret_cast<CAnimBlendAssociation*>(FUN_001566e0(m_pRwObject));
    CAnimBlendAssociation* walkRunAssoc = NULL;
    CVectorPad footPosR;
    CVectorPad footPosL;
    footPosR.x = 0.0f;
    footPosR.y = 0.0f;
    footPosR.z = 0.0f;
    footPosR.pad = 0.0f;
    footPosL.x = 0.0f;
    footPosL.y = 0.0f;
    footPosL.z = 0.0f;
    footPosL.pad = 0.0f;

    bool isNotSkater = (m_pedStats != *reinterpret_cast<CPedStats**>(D_004CD320 + 0x9C));
    if ((m_nPedFlags2 & 0x3000ULL) != 0) {
        u32 timer = m_nDeathTime;
        if (timer != 0 && timer < 300) {
            m_nDeathTime = timer - 1;
            if (timer - 1 == 0) {
                m_nPedFlags2 &= ~0x3000ULL;
            }
        }
    }
    if (!bIsStanding) {
        return;
    }
    if (m_nMoveState == 5) {
        for (CAnimBlendAssociation* assoc = assocList; assoc != NULL; assoc = assoc->m_pNext) {
            if ((assoc->m_nFlags & ASSOC_WALK) != 0) {
                walkRunAssoc = assoc;
            }
        }
    } else {
        for (CAnimBlendAssociation* assoc = assocList; assoc != NULL; assoc = assoc->m_pNext) {
            s16 animId = assoc->m_nAnimId;
            if (animId == 2 || animId == 3 || animId == 4 || animId == 5) {
                walkRunAssoc = assoc;
            }
        }
    }
    f32 speed = CVectorSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                            m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                            m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z);
    const CVectorPad& forward = m_matrix.up;
    const CVectorPad& right = m_matrix.right;
    if (walkRunAssoc != NULL) {
        f32 currentTime = walkRunAssoc->m_fCurrentTime;
        f32 stepStart = 0.06666667f;
        f32 stepEnd = walkRunAssoc->m_pHierarchy->m_fTotalTime * 0.5f + stepStart;
        f32 timeStep = walkRunAssoc->m_fTimeStep;
        if (isNotSkater) {
            if (currentTime >= stepStart && currentTime - timeStep < stepStart) {
                if (speed > 0.03f) {
                    FUN_002fa458(1.0f, 1.0f, &D_00520D60, m_audioEntityId, 0x21);
                }
                TransformToNode(footPosL, 9);
                footPosLValid = true;
                CVectorPad pos;
                pos.x = footPosL.x + forward.x * 0.2f;
                pos.y = footPosL.y + forward.y * 0.2f;
                pos.z = (footPosL.z - 0.1f) + forward.z * 0.2f;
                pos.pad = footPosL.pad;
                if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                    if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                        FUN_003898e8(forward.x * 0.16f, forward.y * 0.16f, right.x * 0.16f, right.y * 0.16f,
                                     4.0f, 1.0f, 1, D_00489194, &pos, 0xFF, 100, 0, 0, 3000);
                    }
                    u32 timer = m_nDeathTime;
                    if (timer < 0x15) {
                        m_nDeathTime = 0;
                        m_nPedFlags2 &= ~0x3000ULL;
                    } else {
                        m_nDeathTime = timer - 0x14;
                    }
                }
                if (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH) {
                    FUN_003898e8(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.1f, right.y * 0.1f,
                                 4.0f, 1.0f, 1, D_0048916C, &pos, 0x32, 0xFA, 0xFA, 0x32, 5000);
                }
                if (D_004CD144 <= 0.1f || FUN_0040d478() != 0 || FUN_0040d490() != 0) {
                    if (IsPlayer() != 0) {
                        particleProduceFootDust(0.0f, this, pos, 4);
                    }
                }
            } else if (currentTime >= stepEnd && currentTime - timeStep < stepEnd) {
                if (speed > 0.03f) {
                    FUN_002fa458(1.0f, 1.0f, &D_00520D60, m_audioEntityId, 0x22);
                }
                TransformToNode(footPosR, 10);
                footPosRValid = true;
                CVectorPad pos;
                pos.x = footPosR.x + forward.x * 0.2f;
                pos.y = footPosR.y + forward.y * 0.2f;
                pos.z = (footPosR.z - 0.1f) + forward.z * 0.2f;
                pos.pad = footPosR.pad;
                if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                    if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                        FUN_003898e8(forward.x * 0.12f, forward.y * 0.12f, right.x * 0.12f, right.y * 0.12f,
                                     4.0f, 1.0f, 1, D_00489194, &pos, 0xFF, 100, 0, 0, 3000);
                    }
                    u32 timer = m_nDeathTime;
                    if (timer < 0x15) {
                        m_nDeathTime = 0;
                        m_nPedFlags2 &= ~0x3000ULL;
                    } else {
                        m_nDeathTime = timer - 0x14;
                    }
                }
                if (isNotSkater && (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH)) {
                    FUN_003898e8(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.14f, right.y * 0.14f,
                                 4.0f, 1.0f, 1, D_0048916C, &pos, 0x32, 0xFA, 0xFA, 0x32, 5000);
                }
                if (D_004CD144 <= 0.1f || FUN_0040d478() != 0 || FUN_0040d490() != 0) {
                    if (IsPlayer() != 0) {
                        particleProduceFootDust(0.0f, this, pos, 4);
                    }
                } else {
                    particleProduceFootSplash(0.15f, this, pos, 4);
                }
            }
        } else {
            f32 animMid = (walkRunAssoc->m_nAnimId == 2) ? 0.53333336f : 0.33333334f;
            f32 volume = 1.0f;
            switch (FUN_0036c558(m_nSurfaceTouched)) {
            case 3:
                if ((FUN_00408058() & 0x7F) == 0) {
                    SetFall(0, 0x1E, 0);
                } else {
                    m_vecAnimMoveDelta.x *= 0.5f;
                    m_vecAnimMoveDelta.y *= 0.5f;
                }
                volume = 0.5f;
                break;
            case 4:
                if ((FUN_00408058() & 0x3F) == 0) {
                    SetFall(0, 0x1E, 0);
                } else {
                    m_vecAnimMoveDelta.x *= 0.2f;
                    m_vecAnimMoveDelta.y *= 0.2f;
                }
                volume = 0.2f;
                break;
            case 5:
                volume = 0.2f;
                m_vecAnimMoveDelta.x *= 0.3f;
                m_vecAnimMoveDelta.y *= 0.3f;
                break;
            }
            if (volume > 0.2f && ((currentTime > 0.0f && currentTime - timeStep <= 0.0f) ||
                                  (currentTime > animMid && currentTime - timeStep <= animMid))) {
                f32 soundCode = (f32)(((s32)walkRunAssoc->m_nAnimId << 8) | ((s32)(volume * 127.0f) & 0xFF));
                FUN_002fa458(soundCode, 1.0f, &D_00520D60, m_audioEntityId, 0xBE);
            }
        }
        m_fField8FC = walkRunAssoc->m_fCurrentTime;
    } else {
        m_fField8FC = 10.0f;
        if (IsPlayer() != 0 && (m_nPedFlags0 & 0x2000ULL) != 0) {
            if (!footPosLValid) {
                TransformToNode(footPosL, 9);
            }
            CVectorPad posL;
            posL.x = footPosL.x + forward.x * 0.2f;
            posL.y = footPosL.y + forward.y * 0.2f;
            posL.z = (footPosL.z - 0.1f) + forward.z * 0.2f;
            posL.pad = footPosL.pad;
            if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                    FUN_003898e8(forward.x * 0.16f, forward.y * 0.16f, right.x * 0.16f, right.y * 0.16f,
                                 4.0f, 1.0f, 1, D_00489194, &posL, 0xFF, 100, 0, 0, 3000);
                }
                u32 timer = m_nDeathTime;
                if (timer < 0x15) {
                    m_nDeathTime = 0;
                    m_nPedFlags2 &= ~0x3000ULL;
                } else {
                    m_nDeathTime = timer - 0x14;
                }
            }
            if (isNotSkater && (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH)) {
                FUN_003898e8(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.14f, right.y * 0.14f,
                             4.0f, 1.0f, 1, D_0048916C, &posL, 5, 0xFA, 0xFA, 0x32, 5000);
            }
            if (!footPosRValid) {
                TransformToNode(footPosR, 10);
            }
            CVectorPad posR;
            posR.x = footPosR.x + forward.x * 0.2f;
            posR.y = footPosR.y + forward.y * 0.2f;
            posR.z = (footPosR.z - 0.1f) + forward.z * 0.2f;
            posR.pad = footPosR.pad;
            if ((m_nPedFlags2 & 0x3000ULL) != 0) {
                if ((m_nPedFlags2 & 0x3000ULL) == 0x1000ULL) {
                    FUN_003898e8(forward.x * 0.12f, forward.y * 0.12f, right.x * 0.12f, right.y * 0.12f,
                                 4.0f, 1.0f, 1, D_00489194, &posR, 0xFF, 100, 0, 0, 3000);
                }
                u32 timer = m_nDeathTime;
                if (timer < 0x15) {
                    m_nDeathTime = 0;
                    m_nPedFlags2 &= ~0x3000ULL;
                } else {
                    m_nDeathTime = timer - 0x14;
                }
            }
            if (isNotSkater && (m_nSurfaceTouched == SURFACE_SAND || m_nSurfaceTouched == SURFACE_SAND_BEACH)) {
                FUN_003898e8(forward.x * -0.26f, forward.y * -0.26f, right.x * 0.14f, right.y * 0.14f,
                             4.0f, 1.0f, 1, D_0048916C, &posR, 5, 0xFA, 0xFA, 0x32, 5000);
            }
        }
    }
    if (m_nSurfaceTouched != SURFACE_WATER) {
        return;
    }
    u32 waterColor = 0xC4FFFFFF;
    f32 vx = m_vecFrictionMoveSpeed.x;
    f32 vy = m_vecFrictionMoveSpeed.y;
    f32 speedSq = vx * vx + vy * vy;
    if (speedSq > 0.0009f && ((D_004CD124 ^ 1) & 1) != 0 && speedSq > 0.0169f) {
        f32 size = CVectorSqrt(speedSq) * 2.0f;
        if (size < 0.25f) {
            size = 0.25f;
        }
        if (size > 0.75f) {
            size = 0.75f;
        }
        CVectorPad pos;
        pos.x = m_matrix.pos.x + forward.x * 0.3f;
        pos.y = m_matrix.pos.y + forward.y * 0.3f;
        pos.z = (m_matrix.pos.z + forward.z * 0.3f) - 1.2f;
        pos.pad = 0.0f;
        CVectorPad dir;
        dir.x = vx * -0.75f;
        dir.y = vy * -0.75f;
        dir.z = FUN_004080b8() * 0.02f + 0.01f;
        dir.pad = 0.0f;
        u32 rgba = 0;
        FUN_003287d8(&rgba, 0, 0, 0, 0);
        FUN_001e9078(size * 0.5f, 0x2C, &pos, &dir, 0, &rgba, 0, 0, 0);
        FUN_001e9078(size, 0x42, &pos, &dir, 0, &waterColor, 0, 0, 0);
    }
    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        CVectorPad pos;
        pos.x = m_matrix.pos.x;
        pos.y = m_matrix.pos.y;
        pos.z = m_matrix.pos.z - 0.1f;
        pos.pad = m_matrix.pos.pad;
        CVectorPad dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.075f;
        dir.pad = 0.0f;
        u32 rgba[2];
        FUN_003287d8(rgba, 0, 0, 0, 0);
        FUN_001e9078(0.005f, 0x2C, &pos, &dir, 0, rgba, 0, 0, 0);
        dir.x += FUN_004080b8() * 0.1f - 0.05f;
        dir.y += FUN_004080b8() * 0.1f - 0.05f;
        dir.z -= FUN_004080b8() * 0.025f + 0.025f;
        FUN_001e9078(0.5f, 0x42, &pos, &dir, 0, &waterColor, 0, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fa930);
#endif

// 0x001fbaf8
#ifdef NON_MATCHING
u32 CPed::GetLocalDirection(f32 heading, const CVector2D& posOffset) {
    f32 angle = 0.0f;
    if (-posOffset.x != 0.0f || posOffset.y != 0.0f) {
        angle = FUN_0044a648(-posOffset.x, posOffset.y);
    }
    angle = (angle - heading) + 0.7853982f;
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    s32 direction = (s32)(angle * 0.63661975f);
    while (direction > 3) {
        direction -= 4;
    }
    return (u32)(direction & 0xFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbaf8);
#endif

extern "C" {

// 0x001fbbf0
u32 FUN_001fbbf0(u8* ped, f32* dir) {
    return CPed::GetLocalDirection(*reinterpret_cast<f32*>(ped + 0x8E0), *reinterpret_cast<CVector2D*>(dir));
}

// 0x001fbc10
void FUN_001fbc10(u8* ped, void* ent) {
    f32 pos[4];
    if (FUN_00204830(ped) == 0) {
        s32 time = (*(s32*)(ped + 0x8D4) == 2 || *(s32*)(ped + 0x8D4) == 6) ? 2000 : 0xFA;
        FUN_00218990(ped);
        s32 obj = *(s32*)(ped + 0x8A0);
        FUN_002189e0(pos, ped);
        FUN_002071a0(0.0f, ped, pos, *(s32*)(ped + 0x8D4), ent, obj, time);
    }
}

}

// 0x001fbcb0
#ifdef NON_MATCHING
void CPed::SetDirectionToWalkAroundObject(CEntity* obj) {
    if (FUN_00204830(reinterpret_cast<u8*>(this)) != 0 &&
        !obj->IsBuilding() && !obj->IsDummy()) {
        m_nPedStateTimer = FUN_0030c984((f32)CTimer::GetTimeInMilliseconds() + 200.0f);
        return;
    }

    CColModel* objColModel = CModelInfo::ms_modelInfoPtrs[obj->m_nModelIndex]->GetColModel();
    CVectorPad objColMin = objColModel->m_boundBox.m_vecMin;
    CVectorPad objColMax = objColModel->m_boundBox.m_vecMax;
    CVectorPad objColCenter = (objColMin + objColMax) * 0.5f;

    CObjectPlaceable objMatrix;
    objMatrix.m_matrix = obj->m_matrix;
    objMatrix.m_pMatrix = NULL;
    objMatrix.m_nFlags &= ~1ULL;

    f32 dirToSet = 0.0f;
    if (-obj->GetMatrix().up.x != 0.0f || obj->GetMatrix().up.y != 0.0f) {
        dirToSet = CVectorAtan2(-obj->GetMatrix().up.x, obj->GetMatrix().up.y);
    }

    if (m_nMoveState == 1 || m_nMoveState == 0) {
        return;
    }

    const u16* modelIndices = reinterpret_cast<const u16*>(D_0048A040);
    const s16 modelIndex = obj->m_nModelIndex;
    if (CharCreatedBy != MISSION_CHAR && modelIndex == modelIndices[0x36 / 2]) {
        bool isRunning = (m_nMoveState == 4 || m_nMoveState == 5);
        FUN_00205c20(this, obj, 5000);
        m_nPedFlags0 |= 0x40000000ULL;
        FUN_00218750(this);
        if (!isRunning) {
            FUN_001ef918(this, 2);
        }
        return;
    }

    CVectorPad adjustedColMin(objColMin.x - 0.35f, objColMin.y - 0.35f, 0.0f);
    CVectorPad adjustedColMax(objColMax.x + 0.35f, objColMax.y + 0.35f, 0.0f);

    f32 checkIntervalInDist = (objColMax.y - objColMin.y) * 0.1f;
    if (checkIntervalInDist < 0.5f) {
        checkIntervalInDist = 0.5f;
    }
    f32 intervalZ = (objColMax.z - objColMin.z) * 0.5f;
    if (intervalZ < checkIntervalInDist) {
        checkIntervalInDist = intervalZ;
    }
    f32 intervalX = (adjustedColMax.x - adjustedColMin.x) * 0.5f;
    if (intervalX < checkIntervalInDist) {
        checkIntervalInDist = intervalX;
    }

    bool objUpsideDown = (objMatrix.m_matrix.at.z < 0.0f);
    f32 distLimitForTimer = 8.0f;
    bool isTrafficLight =
        modelIndex == modelIndices[2 / 2] ||
        modelIndex == modelIndices[10 / 2] ||
        modelIndex == modelIndices[0xC / 2];
    if (isTrafficLight) {
        checkIntervalInDist = 0.4f;
        if (objMatrix.m_matrix.at.z > 0.57f) {
            objColCenter.x = adjustedColMax.x - 0.25f;
            objColCenter = objMatrix.m_matrix * objColCenter;
            distLimitForTimer = 0.75f;
        } else {
            f32 minXY = (adjustedColMin.y < adjustedColMin.x) ? adjustedColMin.y : adjustedColMin.x;
            f32 maxXY = (adjustedColMax.x < adjustedColMax.y) ? adjustedColMax.y : adjustedColMax.x;
            adjustedColMin.x = minXY * 1.2f;
            adjustedColMax.x = maxXY * 1.2f;
            adjustedColMin.y = objColMin.z * 1.2f;
            adjustedColMax.y = objColMax.z * 1.2f;
            dirToSet = 0.0f;
            if (-objMatrix.m_matrix.at.x != 0.0f || objMatrix.m_matrix.at.y != 0.0f) {
                dirToSet = CVectorAtan2(-objMatrix.m_matrix.at.x, objMatrix.m_matrix.at.y);
            }
            objMatrix.m_matrix.SetRotateZOnly(dirToSet);
            objMatrix.m_matrix.pos = obj->m_matrix.pos;
            objColCenter = obj->GetPosition();
        }
        objUpsideDown = false;
    } else {
        objColCenter = objMatrix.m_matrix * objColCenter;
    }

    const f32 oldRotDest = m_fRotationDest;
    f32 centerDx = objColCenter.x - m_matrix.pos.x;
    f32 centerDy = objColCenter.y - m_matrix.pos.y;
    f32 angleToFaceObjCenter = 0.0f;
    if (-centerDx != 0.0f || centerDy != 0.0f) {
        angleToFaceObjCenter = CVectorAtan2(-centerDx, centerDy);
    }
    f32 angleDiff = CGeneral::LimitRadianAngle(dirToSet - angleToFaceObjCenter);
    f32 objTopRightHeading = 0.0f;
    if ((adjustedColMax.x - adjustedColMin.x) != 0.0f ||
        (adjustedColMax.y - adjustedColMin.y) != 0.0f) {
        objTopRightHeading =
            CVectorAtan2(adjustedColMax.x - adjustedColMin.x,
                         adjustedColMax.y - adjustedColMin.y);
    }

    f32 checkIntervalInTime = 0.0f;
    if (IsPlayer() != 0) {
        if (reinterpret_cast<CPed*>(FUN_0024a430())->m_fMoveSpeed > 0.0f) {
            checkIntervalInTime = 2.0f / reinterpret_cast<CPed*>(FUN_0024a430())->m_fMoveSpeed;
        }
    } else {
        if (m_nMoveState == 4 || m_nMoveState == 5) {
            checkIntervalInTime = 0.5f;
        } else if (m_nMoveState == 2 || m_nMoveState == 6) {
            checkIntervalInTime = 2.0f;
        }
    }

    bool goingToEnterCar = false;
    bool goingToEnterCarAndItsVan = false;
    if (FUN_00218990(this) == obj && obj->IsVehicle() &&
        (m_objective == 0x12 || m_objective == 0x11 || m_objective == 0x1F)) {
        goingToEnterCar = true;
        if (IsPlayer() != 0) {
            checkIntervalInTime = 0.0f;
        }
        goingToEnterCarAndItsVan = static_cast<CVehicle*>(obj)->m_bIsVan != 0;
    }

    u8 corners[4];
    corners[0] = 0;
    corners[1] = 0;
    corners[2] = 0;
    corners[3] = 0;

    if (m_collidingThingTimer < CTimer::GetTimeInMilliseconds() ||
        m_collidingEntityWhileFleeing != obj) {
        bool collidingThingChanged = obj->IsVehicle() && !objUpsideDown;

        if (collidingThingChanged) {
            CEntity* obstacle;
            CVectorPad probePos;

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMin.x + checkIntervalInDist * 0.7f,
                                  adjustedColMax.y - checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[0] = 1;
                else if (mask == 4) corners[0] = 2;
                else corners[0] = 3;
            }

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMax.x - checkIntervalInDist * 0.7f,
                                  adjustedColMax.y - checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[1] = 1;
                else if (mask == 4) corners[1] = 2;
                else corners[1] = 3;
            }

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMax.x - checkIntervalInDist * 0.7f,
                                  adjustedColMin.y + checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[2] = 1;
                else if (mask == 4) corners[2] = 2;
                else corners[2] = 3;
            }

            probePos = objMatrix.m_matrix *
                       CVectorPad(adjustedColMin.x + checkIntervalInDist * 0.7f,
                                  adjustedColMin.y + checkIntervalInDist * 0.7f, 0.0f);
            probePos.z += 0.6f;
            obstacle = CWorld::TestSphereAgainstWorld(checkIntervalInDist, &probePos, obj,
                                                      1, 1, 0, 1, 0, 0, 0, 0);
            if (obstacle != NULL) {
                s32 mask = obstacle->GetEntityTypeMask();
                if (mask == 2) corners[3] = 1;
                else if (mask == 4) corners[3] = 2;
                else corners[3] = 3;
            }

            if (corners[0] == 0 && corners[1] == 0) {
                CVectorPad p1 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMin.x - 0.3f, adjustedColMax.y + 0.3f, 0.0f);
                CVectorPad p2 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMax.x + 0.3f, adjustedColMax.y + 0.3f, 0.0f);
                CColPoint colPoint;
                CEntity* hitEnt = NULL;
                if (CWorld::ProcessLineOfSight(&p1, &p2, &colPoint, &hitEnt,
                                               1, 1, 0, 1, 0, 0, 0, 0, 0)) {
                    s32 mask = hitEnt->GetEntityTypeMask();
                    if (mask == 2) {
                        corners[0] = 1;
                        corners[1] = 1;
                    } else if (mask == 4) {
                        corners[0] = 2;
                        corners[1] = 2;
                    } else if (mask == 8) {
                        corners[0] = 3;
                        corners[1] = 3;
                    }
                }
            }
            if (corners[2] == 0 && corners[3] == 0) {
                CVectorPad p1 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMax.x + 0.3f, adjustedColMin.y - 0.3f, 0.0f);
                CVectorPad p2 = objMatrix.m_matrix *
                                CVectorPad(adjustedColMin.x - 0.3f, adjustedColMin.y - 0.3f, 0.0f);
                CColPoint colPoint;
                CEntity* hitEnt = NULL;
                if (CWorld::ProcessLineOfSight(&p1, &p2, &colPoint, &hitEnt,
                                               1, 1, 0, 1, 0, 0, 0, 0, 0)) {
                    s32 mask = hitEnt->GetEntityTypeMask();
                    if (mask == 2) {
                        corners[2] = 1;
                        corners[3] = 1;
                    } else if (mask == 4) {
                        corners[2] = 2;
                        corners[3] = 2;
                    } else if (mask == 8) {
                        corners[2] = 3;
                        corners[3] = 3;
                    }
                }
            }
        }

        if (corners[0] != 0 && corners[1] != 0 && corners[2] != 0 && corners[3] != 0) {
            corners[0] = 0;
            corners[1] = 0;
            corners[2] = 0;
            corners[3] = 0;
            collidingThingChanged = false;
        }

        if (!collidingThingChanged) {
            m_walkAroundType = 0;
        } else {
            s16 walkAroundType = 0;
            if (fabsf(angleDiff) < objTopRightHeading) {
                if (!(goingToEnterCar &&
                      (m_vehDoor == CAR_DOOR_LF || m_vehDoor == CAR_DOOR_LR)) &&
                    CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) <= 0.0f) {
                    if (corners[2] == 1 ||
                        (corners[2] != 0 && corners[0] == 0 && corners[3] == 0)) {
                        walkAroundType = 1;
                    }
                } else {
                    if (corners[3] == 1 ||
                        (corners[3] != 0 && corners[1] == 0 && corners[2] == 0)) {
                        walkAroundType = 2;
                    }
                }
            } else if (fabsf(angleDiff) > 3.1415927f - objTopRightHeading) {
                if (!(goingToEnterCar &&
                      (m_vehDoor == CAR_DOOR_LF || m_vehDoor == CAR_DOOR_LR)) &&
                    CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) >= 0.0f) {
                    if (corners[1] == 1 ||
                        (corners[1] != 0 && corners[0] == 0 && corners[3] == 0)) {
                        walkAroundType = 4;
                    }
                } else {
                    if (corners[0] == 1 ||
                        (corners[0] != 0 && corners[1] == 0 && corners[2] == 0)) {
                        walkAroundType = 3;
                    }
                }
            } else if ((angleDiff <= 0.0f || objUpsideDown) &&
                       (angleDiff < 0.0f || !objUpsideDown)) {
                if (!goingToEnterCar ||
                    (m_vehDoor != CAR_DOOR_RF && m_vehDoor != CAR_DOOR_RR)) {
                    f32 rotationDiff =
                        CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter);
                    if (rotationDiff < 0.0f) {
                        if (corners[1] == 1 ||
                            (corners[1] != 0 && corners[2] == 0 && corners[3] == 0) ||
                            corners[0] == 1 ||
                            (corners[0] != 0 && corners[2] == 0 && corners[3] == 0)) {
                            walkAroundType = 4;
                        }
                    } else {
                        if (corners[2] == 1 ||
                            (corners[2] != 0 && corners[0] == 0 && corners[1] == 0) ||
                            corners[3] == 1 ||
                            (corners[3] != 0 && corners[0] == 0 && corners[1] == 0)) {
                            walkAroundType = 1;
                        }
                    }
                }
            } else {
                if (!goingToEnterCar ||
                    (m_vehDoor != CAR_DOOR_LF && m_vehDoor != CAR_DOOR_LR)) {
                    f32 rotationDiff =
                        CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter);
                    if (rotationDiff <= 0.0f) {
                        if (corners[3] == 1 ||
                            (corners[3] != 0 && corners[0] == 0 && corners[1] == 0) ||
                            corners[2] == 1 ||
                            (corners[2] != 0 && corners[0] == 0 && corners[1] == 0)) {
                            walkAroundType = 2;
                        }
                    } else {
                        if (corners[0] == 1 ||
                            (corners[0] != 0 && corners[2] == 0 && corners[3] == 0) ||
                            corners[1] == 1 ||
                            (corners[1] != 0 && corners[2] == 0 && corners[3] == 0)) {
                            walkAroundType = 3;
                        }
                    }
                }
            }
            m_walkAroundType = walkAroundType;
        }

        m_collidingEntityWhileFleeing = obj;
        obj->RegisterReference(&m_collidingEntityWhileFleeing);
        m_collidingThingTimer =
            CTimer::GetTimeInMilliseconds() + (CGeneral::GetRandomNumber() & 0xFF) + 0x200;
    }

    CVectorPad localPosToHead;
    localPosToHead.z = 0.0f;
    if (fabsf(angleDiff) < objTopRightHeading) {
        if (goingToEnterCar) {
            const u16 door = m_vehDoor;
            if (goingToEnterCarAndItsVan &&
                (door == CAR_DOOR_LR || door == CAR_DOOR_RR)) {
                return;
            }
            if (door == CAR_DOOR_LF || door == CAR_DOOR_LR ||
                (corners[2] != 0 && corners[3] == 0)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMin.y;
            }
        } else {
            if (m_walkAroundType == 1 || m_walkAroundType == 4 ||
                (m_walkAroundType == 0 &&
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) > 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMin.y;
            }
        }
    } else if (fabsf(angleDiff) <= 3.1415927f - objTopRightHeading) {
        if (angleDiff > 0.0f) {
            if (goingToEnterCar) {
                const u16 door = m_vehDoor;
                if (goingToEnterCarAndItsVan &&
                    (door == CAR_DOOR_LR || door == CAR_DOOR_RR)) {
                    m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                    localPosToHead.x = adjustedColMin.x;
                    localPosToHead.y = adjustedColMin.y;
                    goto got_corner;
                }
                if (door == CAR_DOOR_LF ||
                    (door == CAR_DOOR_LR && !goingToEnterCarAndItsVan)) {
                    return;
                }
            }
            if ((m_walkAroundType != 1 && m_walkAroundType != 2) &&
                (m_walkAroundType != 0 ||
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) <= 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = dirToSet;
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMax.y;
            }
        } else {
            if (goingToEnterCar) {
                const u16 door = m_vehDoor;
                if (goingToEnterCarAndItsVan &&
                    (door == CAR_DOOR_RR || door == CAR_DOOR_LR)) {
                    m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                    localPosToHead.x = adjustedColMax.x;
                    localPosToHead.y = adjustedColMin.y;
                    goto got_corner;
                }
                if (door == CAR_DOOR_RF ||
                    (door == CAR_DOOR_RR && !goingToEnterCarAndItsVan)) {
                    return;
                }
            }
            if (m_walkAroundType == 3 || m_walkAroundType == 4 ||
                (m_walkAroundType == 0 &&
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) > 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMin.y;
            } else {
                m_fRotationDest = dirToSet;
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMax.y;
            }
        }
    } else {
        if (goingToEnterCar &&
            (!goingToEnterCarAndItsVan ||
             (m_vehDoor != CAR_DOOR_LR && m_vehDoor != CAR_DOOR_RR))) {
            const u16 door = m_vehDoor;
            if (door == CAR_DOOR_LF || door == CAR_DOOR_LR ||
                (corners[1] != 0 && corners[0] == 0)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMax.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMax.y;
            }
        } else {
            if (m_walkAroundType == 2 || m_walkAroundType == 3 ||
                (m_walkAroundType == 0 &&
                 CGeneral::LimitRadianAngle(m_fRotationDest - angleToFaceObjCenter) > 0.0f)) {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet - 1.5707964f);
                localPosToHead.x = adjustedColMax.x;
                localPosToHead.y = adjustedColMax.y;
            } else {
                m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 1.5707964f);
                localPosToHead.x = adjustedColMin.x;
                localPosToHead.y = adjustedColMax.y;
            }
        }
    }

got_corner:
    if (objUpsideDown) {
        localPosToHead.x = -localPosToHead.x;
    }
    CVectorPad worldPos = objMatrix.m_matrix * localPosToHead;
    m_actionX = worldPos.x;
    m_actionY = worldPos.y;

    f32 dx = worldPos.x - m_matrix.pos.x;
    f32 dy = worldPos.y - m_matrix.pos.y;
    f32 heading = 0.0f;
    if (-dx != 0.0f || dy != 0.0f) {
        heading = CVectorAtan2(-dx, dy);
    }
    f32 newDest = CGeneral::LimitRadianAngle(heading);
    m_fRotationDest = newDest;
    if (newDest == m_fRotationCur && (m_nPedFlags0 & 0x8000ULL) != 0) {
        if (newDest == oldRotDest) {
            m_fRotationDest = CGeneral::LimitRadianAngle(dirToSet + 3.1415927f);
        } else {
            m_fRotationDest = oldRotDest;
        }
    }

    f32 dist = CVectorSqrt(dx * dx + dy * dy);
    if (dist <= 0.5f) {
        dist = 0.5f;
    }
    if (dist > distLimitForTimer) {
        dist = distLimitForTimer;
    }
    m_nPedStateTimer = FUN_0030c984((f32)CTimer::GetTimeInMilliseconds() +
                                    dist * checkIntervalInTime * 280.0f);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fbcb0);
#endif

// 0x001fd9e0
#ifdef NON_MATCHING
bool CPed::IsPedInControl() {
    return m_nPedState < 0x29 && !bIsInTheAir && !bIsLanding && m_fHealth > 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fd9e0);
#endif

// 0x001fda30
#ifdef NON_MATCHING
bool CPed::CanUsePartialAnim(CAnimBlendAssociation* assoc) {
    switch (m_nPedState) {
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
        return (assoc->m_nFlags & ASSOC_PARTIAL) != 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fda30);
#endif

extern "C" {
// 0x001fda78
bool FUN_001fda78(u8* ped) {
    return *(s32*)(ped + 0x8C4) < 0x32;
}
}

// 0x001fda88
#ifdef NON_MATCHING
bool CPed::CanPedReturnToState() {
    s32 state = m_nPedState;
    if (state < 0x29 && state != 0x16 && state != 0x10 && state != 0x11 &&
        state != 0x1F && state != 0xC && state != 2 && state != 0x27) {
        return true;
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fda88);
#endif

// 0x001fdae0
#ifdef NON_MATCHING
bool CPed::CanSetPedState() {
    if (DyingOrDead()) {
        return false;
    }
    s32 state = m_nPedState;
    if (state == 0x41 || state == 0x3D || state == 0x3B || state == 0x3E) {
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fdae0);
#endif

// 0x001fdb28
#ifdef NON_MATCHING
bool CPed::CanStrafeOrMouseControl() {
    s32 state = m_nPedState;
    return state == 0 || state == 1 || state == 8 || state == 9 ||
           state == 0x10 || state == 0x11 || state == 0x16 ||
           state == 0x2B || state == 0x2C;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fdb28);
#endif

extern "C" {
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FDB98);
}

// 0x001fddb0
#ifdef NON_MATCHING
void CPed::PedLandCB(CAnimBlendAssociation* assoc, CPed* ped) {
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    ped->bIsLanding = false;
    if (ped->m_nPedState == 0x2B || ped->m_nPedState == 0x2C) {
        ped->RestorePreviousState();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fddb0);
#endif

// 0x001fde18
#ifdef NON_MATCHING
void CPed::PedSetOutCarCB(CAnimBlendAssociation* assoc, CPed* ped) {
    CVehicle* veh = ped->m_pMyVehicle;
    bool startedToRun = false;
    ped->m_nFlags = (ped->m_nFlags & ~0x200ULL) | 0x200ULL;
    ped->m_nPhysicalFlags2 |= 1ULL;
    ped->m_actionX = 0.0f;
    ped->m_actionY = 0.0f;
    ped->bVehExitWillBeInstant = false;
    if (veh != NULL && veh->m_vehType == 1) {
        ped->ApplyMoveSpeed();
    }
    if (ped->m_objective == 0x10) {
        ped->RestorePreviousObjective();
    } else if (ped->m_objective == 0x26) {
        ped->m_fHealth = 0.0f;
        FUN_0020a3b8(4.0f, 0.5f, ped, 0x28, 0);
    }
    if (ped->m_objective == 0x11 || ped->m_objective == 0x12) {
        ped->QuitEnteringCar();
    }
    ped->SetInVehicle(0);
    if (veh != NULL && (veh->m_vehType == 0 || veh->m_vehType == 6 || veh->m_vehType == 2)) {
        f32 lowerSphere[6] = {ped->m_matrix.pos.x, ped->m_matrix.pos.y, ped->m_matrix.pos.z - 0.2f, 0.0f, 0.0f, 0.2f};
        bool collided = false;
        D_004CD184 = (s32)veh;
        if (FUN_00197908(0.4f, lowerSphere, veh, 1, 1, 0, 0, 0, 0) != 0) {
            collided = true;
        } else {
            f32 upperSphere[6] = {ped->m_matrix.pos.x, ped->m_matrix.pos.y, ped->m_matrix.pos.z + 0.2f, 0.0f, 0.0f, 0.2f};
            if (FUN_00197908(0.4f, upperSphere, veh, 1, 1, 0, 0, 0, 0) != 0 ||
                FUN_0018fc88(&veh->m_matrix.pos, &ped->m_matrix.pos, 1, 0, 0, 1, 0, 0) == 0) {
                collided = true;
            }
        }
        D_004CD184 = 0;
        if (collided) {
            FUN_0027a2a8(ped);
        }
        D_004CD184 = 0;
    }
    s32 oldPedState = ped->m_nPedState;
    ped->SetPedState(0x45);
    ped->SetMyVehicle(NULL);
    if (oldPedState == 0x3F) {
        if (ped->m_nPedType == PEDTYPE_COP) {
            FUN_00201ef0(reinterpret_cast<u8*>(ped));
            if (ped->m_nUnk928 == 5 && veh != NULL && veh->m_pDriver == ped) {
                FUN_002fa458(0.0f, 1.0f, &D_00520D60, ped->m_audioEntityId, 0x6E);
            }
        } else {
            ped->RestorePreviousState();
        }
        if (!ped->IsPlayer()) {
            u64 flags0 = ped->m_nPedFlags0;
            if (ped->bFleeAfterExitingCar && veh != NULL &&
                (FUN_0020c320(ped) == 0 || ped->CharCreatedBy == 2)) {
                ped->bFleeAfterExitingCar = false;
                f32 fleePos[2] = {veh->m_matrix.pos.x, veh->m_matrix.pos.y};
                FUN_00205a68(ped, fleePos, 12000);
                ped->bUsePedNodeSeek = true;
                FUN_00218750(ped);
                if ((FUN_00408058() & 1) == 0 && ped->m_pedStats->m_fear < 'G') {
                    ped->SetMoveState(4);
                    FUN_00174a90(ped, 0x8E);
                } else {
                    ped->SetMoveState(5);
                    FUN_00174a90(ped, 0x77);
                }
                startedToRun = true;
                FUN_002190c0(ped, 5);
            } else if (ped->bWanderPathAfterExitingCar) {
                s64 r = FUN_00443bc8(FUN_00408058(), 8);
                FUN_00206568(ped, (s8)((u64)(r << 1) >> 0x20));
                ped->bWanderPathAfterExitingCar = false;
                if (ped->m_nPedType == PEDTYPE_PROSTITUTE) {
                    FUN_003bb3d8(ped, 30000);
                }
                FUN_002190c0(ped, 0);
            } else if (ped->bGonnaKillTheCarJacker) {
                ped->m_nPedFlags0 = flags0 & 0xBFFF7FFFFFFFFFFFULL;
                if (FUN_0020c320(ped) != 0 && ped->CharCreatedBy != 2) {
                    CPed* player = reinterpret_cast<CPed*>(FUN_0024a430());
                    f32 dx = ped->m_matrix.pos.x - player->m_matrix.pos.x;
                    f32 dy = ped->m_matrix.pos.y - player->m_matrix.pos.y;
                    f32 dz = ped->m_matrix.pos.z - player->m_matrix.pos.z;
                    if (CVectorSqrt(dx * dx + dy * dy + dz * dz) < 3.5f) {
                        FUN_00219078(ped, reinterpret_cast<CPed*>(FUN_0024a430()));
                    }
                }
                if (ped->m_pedInObjective == NULL) {
                    CPed* driver = veh->m_pDriver;
                    bool enterCar = false;
                    if (driver != NULL && driver != ped) {
                        if (!driver->IsPlayer()) {
                            enterCar = true;
                            if (ped->CharCreatedBy == 1) {
                                s32 driverObjective = driver->m_objective;
                                if ((driverObjective == 8 || driverObjective == 9 || driverObjective == 0x32) &&
                                    FUN_0020c310(driver->m_pedInObjective) != 0) {
                                    enterCar = false;
                                }
                            }
                        } else {
                            enterCar = (FUN_00255da8() == 0);
                        }
                    }
                    if (enterCar) {
                        ped->ClearObjective();
                        FUN_003bb670(ped, 0x12, veh);
                    } else {
                        f32 vehPos[2] = {veh->m_matrix.pos.x, veh->m_matrix.pos.y};
                        FUN_00205a68(ped, vehPos, 14000);
                    }
                    ped->bUsePedNodeSeek = true;
                    FUN_00218750(ped);
                    FUN_00174a90(ped, 0x8E);
                } else if (ped->m_objective != 8) {
                    FUN_003bb670(ped, 8);
                }
                s32 waitTime = 0x5DC;
                startedToRun = true;
                FUN_0020ed50(ped, 0xF, &waitTime, 0, 0);
                ped->SetMoveState(4);
            } else if (ped->m_objective == 0 && ped->CharCreatedBy != 2 &&
                       ped->m_nPedState == 1 && !ped->IsPlayer()) {
                s64 r = FUN_00443bc8(FUN_00408058(), 8);
                FUN_00206568(ped, (s8)((u64)(r << 1) >> 0x20));
            }
        } else {
            FUN_00201ef0(reinterpret_cast<u8*>(ped));
        }
    } else if (ped->m_nPedState == PED_DRIVING) {
        ped->SetPedState(1);
    }
    if (ped->m_nPedState == 0x45) {
        ped->SetPedState(1);
    }
    if (FUN_00219cc0(ped) != 0) {
        ped->SetMyVehicle(veh);
    }
    if (assoc != NULL) {
        assoc->m_fBlendDelta = -1000.0f;
    }
    FUN_001eff60(ped);
    FUN_00219418(ped, 0);
    CVector zeroVelocity;
    zeroVelocity.x = 0.0f;
    zeroVelocity.y = 0.0f;
    zeroVelocity.z = 0.0f;
    FUN_003562c0(ped, &zeroVelocity);
    if (veh != NULL) {
        if (ped->m_nPedType == PEDTYPE_PROSTITUTE && veh->m_pDriver != NULL &&
            ped->IsPlayer() && ped->CharCreatedBy == 1) {
            CPlayerInfo& playerInfo = D_004E4910[D_004CD128];
            playerInfo.m_nFieldD0 = 0;
            playerInfo.m_nUnusedTaxiTimer = 0;
            if (playerInfo.m_pHooker != NULL) {
                playerInfo.m_pHooker->m_nPedMoney += 100;
            }
            playerInfo.m_pHooker = NULL;
            s32 money = playerInfo.m_nMoney - 100;
            if (money < 0) {
                money = 0;
            }
            playerInfo.m_nMoney = money;
        }
        u8 doorInfo[16];
        FUN_002fcc80(doorInfo, veh, ped->m_vehDoor);
        veh->m_nDoorOpenFlags &= ~doorInfo[8];
        if (veh->m_pDriver == ped) {
            veh->RemoveDriver();
            veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x40ULL;
            if (veh->m_nDoorLock == 5) {
                veh->m_nDoorLock = 1;
            }
            if (ped->m_nPedType == PEDTYPE_COP && veh->IsLawEnforcementVehicle()) {
                FUN_003ea0e0(veh, 0);
            }
            s32 vehType = veh->m_vehType;
            if ((vehType == 6 || vehType == 8) &&
                fabsf(veh->m_vecFrictionMoveSpeed.x) < 0.1f &&
                fabsf(veh->m_vecFrictionMoveSpeed.y) < 0.1f) {
                reinterpret_cast<CBike*>(veh)->BikeFlags64() |= 0x200000000ULL;
            }
        } else {
            veh->RemovePassenger(ped);
        }
        if (veh->m_bIsBus && !veh->IsUpsideDown() && !veh->IsOnItsSide()) {
            ped->m_nPedFlags |= 0x8000000000000ULL;
            if (!ped->bBusJacked) {
                ped->SetMoveState(2);
            }
        }
        CVectorPad pedPos = ped->m_matrix.pos;
        if (FUN_0025da50(&pedPos) != 0) {
            veh->m_bLightsOn = false;
        }
    }
    if (ped->IsPlayer()) {
        FUN_001b9420(&D_00514A90);
        ped->m_nPedFlags = (ped->m_nPedFlags & 0xC7FFFFFFFFFFFFFFULL) | 0x2000000000000000ULL;
    }
    FUN_002005c8(reinterpret_cast<u8*>(ped));
    u64 flags0 = ped->m_nPedFlags0;
    ped->m_nPedFlags0 = flags0 & ~0x1000000000000000ULL;
    if (ped->bBusJacked) {
        ped->SetFall(0x5DC, 0x1E, 0);
        ped->bBusJacked = false;
    }
    ped->SetStoredMoveState(0);
    ped->SetMyVehicle(NULL);
    if (!ped->IsPlayer() && ped->CharCreatedBy != 2 && !startedToRun) {
        ped->SetMoveState(2);
    }
    ped->bHeldHostageInCar = false;
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fde18);
#endif

// 0x001fea30
#ifdef NON_MATCHING
void CPed::PedSetDraggedOutCarCB(CAnimBlendAssociation* dragAssoc, CPed* ped) {
    CAnimBlendAssociation* quickJackedAssoc =
        reinterpret_cast<CAnimBlendAssociation*>(FUN_001787e8(ped->m_pRwObject, 0x40));
    FUN_00215150(ped);
    if (dragAssoc != NULL && dragAssoc->m_nAnimId == 0xC5 &&
        ped->m_pMyVehicle != NULL && ped->m_pMyVehicle->m_vehType != 9) {
        u8 doorMask;
        if (ped->m_vehDoor == 10 || ped->m_vehDoor == 8) {
            FUN_00215868(100.0f, ped, ped->m_pRwObject, 0, 0x78);
            doorMask = 5;
        } else {
            FUN_00215868(100.0f, ped, ped->m_pRwObject, 0, 0x79);
            doorMask = 10;
        }
        ped->m_pMyVehicle->m_nDoorOpenFlags &= ~doorMask;
        ped->m_pMyVehicle->RemoveOccupant(0x30, 0, ped, 1);
        return;
    }
    if (ped->m_nPedState != 0x41) {
        FUN_002190c0(ped, 0);
        if (dragAssoc != NULL) {
            dragAssoc->m_fBlendDelta = -1000.0f;
        }
    }
    FUN_001eff60(ped);
    FUN_00219418(ped, 0);
    FUN_00218478(ped, NULL);
    if (ped->m_pMyVehicle != NULL) {
        u8 doorInfo[16];
        FUN_002fcc80(doorInfo, ped->m_pMyVehicle, ped->m_vehDoor);
        ped->m_pMyVehicle->m_nDoorOpenFlags &= ~doorInfo[8];
        if (ped->m_pMyVehicle->m_pDriver == ped) {
            ped->m_pMyVehicle->RemoveDriver();
            if (ped->m_pMyVehicle->m_nDoorLock == 5) {
                ped->m_pMyVehicle->m_nDoorLock = 1;
            }
            if (ped->m_nPedType == PEDTYPE_COP && ped->m_pMyVehicle->IsLawEnforcementVehicle()) {
                FUN_003ea0e0(ped->m_pMyVehicle, 0);
            }
        } else {
            ped->m_pMyVehicle->RemovePassenger(ped);
        }
    }
    if (ped->m_objective == 0x11 || ped->m_objective == 0x12) {
        ped->QuitEnteringCar();
    }
    ped->SetInVehicle(0);
    if (ped->IsPlayer()) {
        FUN_001b9420(&D_00514A90);
    }
    if (ped->m_objective == 0x26) {
        FUN_0018ecd0(dragAssoc, (void*)FUN_00306680, ped);
        ped->m_fHealth = 0.0f;
        s32 animId = ((ped->m_nPedFlags0 & 0x400000ULL) == 0) ? 0x28 : 0x2A;
        FUN_0020a3b8(1000.0f, 0.5f, ped, animId, 0);
    } else {
        if (quickJackedAssoc == NULL) {
            FUN_0018ecd0(dragAssoc, (void*)FUN_00306680, ped);
            if (ped->CanSetPedState()) {
                FUN_00215868(1000.0f, ped, ped->m_pRwObject, 0, 0x84);
            }
        } else {
            FUN_0018ecd0(dragAssoc, (void*)D_00306010, ped);
        }
        FUN_002005c8(reinterpret_cast<u8*>(ped));
        ped->SetStoredMoveState(0);
        ped->bVehExitWillBeInstant = false;
        if (ped->m_carInObjective == NULL) {
            FUN_00219688(ped, ped->m_pMyVehicle);
        }
        ped->SetPedState(0x45);
        ped->SetMyVehicle(NULL);
        ped->SetPedState(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fea30);
#endif
extern "C" {
INCLUDE_ASM("asm/nonmatchings/ped2", func_001FEDC0);

// 0x001fedc8
#ifdef NON_MATCHING
} // extern "C"
void CPed::PedSetInCarCB(CAnimBlendAssociation* assoc, CPed* ped) {
    CVehicle* veh = ped->m_pMyVehicle;
    if (veh == NULL) {
        ped->SetInVehicle(0);
        return;
    }
    FUN_00215150(ped);
    ped->m_nPedFlags2 &= ~7ULL;
    CPed* drv = veh->m_pDriver;
    if (drv != NULL && drv->m_nPedState == PED_DRIVING && drv->m_objective != 0x10 &&
        (ped->m_objective == 0x12 || ped->m_nPedState == 0x3B)) {
        if (ped->IsPlayer() == 0 && (ped->CharCreatedBy != MISSION_CHAR || drv->IsPlayer() != 0)) {
            ped->QuitEnteringCar();
            ped->SetInVehicle(0);
            ped->SetMyVehicle(NULL);
            return;
        }
        if (drv->CharCreatedBy == MISSION_CHAR) {
            CPed::PedSetOutCarCB(NULL, drv);
            if (drv->m_pMyVehicle == NULL) {
                drv->SetMyVehicle(veh);
                FUN_0027a2a8(drv);
                drv->SetMyVehicle(NULL);
            } else {
                FUN_0027a2a8(drv);
            }
            veh->SetDriverWithFreebies(NULL);
        } else {
            FUN_0020a818(drv);
            drv->FlagToDestroyWhenNextProcessed();
            veh->SetDriver(NULL);
        }
    }
    if ((ped->m_nPedFlags & 0x4000000000ULL) != 0) {
        ped->m_nPedFlags &= ~0x4000000000ULL;
        ped->m_nFlags |= 0x100000000ULL;
    }
    if ((ped->m_nPedFlags & 0x100000000000ULL) != 0) {
        ped->m_nPedFlags &= ~0x100000000000ULL;
        CPed* playerPed = reinterpret_cast<CPed*>(FUN_0024a430());
        if (playerPed != NULL) {
            playerPed->m_nLastBusFareCollected += 5;
        }
    }
    if (veh == NULL) return;
    if (veh->m_nEntityStatus == STATUS_WRECKED) return;
    if (ped->DyingOrDead()) return;
    if (ped->m_nPedType == PEDTYPE_PROSTITUTE && veh->m_pDriver != NULL &&
        ped->IsPlayer() != 0 && ped->CharCreatedBy == RANDOM_CHAR) {
        CPlayerInfo& playerInfo = D_004E4910[D_004CD128];
        playerInfo.m_nNextSexFrequencyUpdateTime = D_004CD104 + 3000;
        playerInfo.m_nNextSexMoneyUpdateTime = D_004CD104 + 1000;
        playerInfo.m_nSexFrequency = 1000;
        playerInfo.m_pHooker = ped;
    }
    if (ped->m_objective == 0x12 || ped->m_nPedState == 0x3B) {
        veh->m_bIsBeingCarJacked = false;
    }
    if (veh->m_nNumGettingIn != 0) {
        --veh->m_nNumGettingIn;
    }
    if (ped->IsPlayer() != 0 && ped->m_bAdrenalineActive) {
        FUN_00238038(ped);
    }
    if (veh->m_vehType == 2) veh->SetDriverWithFreebies(ped);
    if (veh->m_vehType == 1) {
        if (ped->IsPlayer() != 0) {
            if (ped->m_bIsInWater) {
                FUN_002fa458(0.0f, 1.0f, &D_00520D60, ped->m_audioEntityId, 0x18);
            }
            FUN_0043b370(veh);
            if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, -0.00001f);
                veh->m_vecMoveSpeed.x = 0.0f;
                veh->m_vecMoveSpeed.y = 0.0f;
                veh->m_vecMoveSpeed.z = 0.0f;
            }
            veh->m_nEntityStatus = STATUS_PLAYER;
            FUN_001b9400(&D_00514A90);
        }
        veh->SetDriverWithFreebies(ped);
        veh->m_bEngineOn = true;
        ped->SetPedState(PED_DRIVING);
        ped->SetInVehicle(1);
        FUN_001eff08(ped);
        FUN_002004b8(reinterpret_cast<u8*>(ped));
        return;
    }
    if (ped->GetVehicleAnim() != NULL) {
        ped->GetVehicleAnim()->m_fBlendDelta = -1000.0f;
    }
    ped->m_nPedFlags2 &= ~0x3000ULL;
    if (veh->m_nAlarmState == 0xFFFF) veh->m_nAlarmState = 15000;
    bool isPlayer = (ped->IsPlayer() != 0);
    if (!isPlayer) {
        if (ped->m_objective == 0x12) {
            if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                veh->m_vecMoveSpeed.x = 0.0f;
                veh->m_vecMoveSpeed.y = 0.0f;
                veh->m_vecMoveSpeed.z = 0.0f;
            }
            veh->m_nEntityStatus = STATUS_PHYSICS;
        }
    } else {
        if (ped->m_objective == 0x12 || veh->m_vehType == 6 || veh->m_vehType == 2) {
            if (veh->m_nEntityStatus == STATUS_SIMPLE) {
                veh->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                veh->m_vecMoveSpeed.x = 0.0f;
                veh->m_vecMoveSpeed.y = 0.0f;
                veh->m_vecMoveSpeed.z = 0.0f;
            }
            veh->m_nEntityStatus = STATUS_PLAYER;
        }
        FUN_001b9400(&D_00514A90);
    }
    if (ped->m_objective == 0x12) {
        for (s32 i = 0; i < (s32)veh->m_nMaxPassengers; i++) {
            if (veh->GetPassenger(i) != NULL &&
                (veh->GetPassenger(i)->m_nPedFlags & 0x80000000ULL) == 0 &&
                (veh->GetPassenger(i)->m_nPedFlags & 0x4000000ULL) == 0 &&
                (veh->GetPassenger(i)->m_leader != ped ||
                 (ped->m_nPedFlags0 & 0x2000000000000ULL) == 0)) {
                FUN_003bb670(veh->GetPassenger(i), 0x10, veh);
                veh->GetPassenger(i)->m_leaveCarTimer = D_004CD104;
            }
        }
    }
    if (ped->m_objective == 0x12 || ped->m_nPedState == 0x3B) {
        veh->SetDriverWithFreebies(ped);
        if (veh->m_nVehicleCreatedBy == PARKED_VEHICLE) {
            veh->m_nVehicleCreatedBy = RANDOM_VEHICLE;
            D_0048A96C++;
            D_0048A978--;
        }
        if (veh->m_bIsAmbulanceOnDuty) {
            veh->m_bIsAmbulanceOnDuty = false;
            D_0048A980--;
        }
        if (veh->m_bIsFireTruckOnDuty) {
            veh->m_bIsFireTruckOnDuty = false;
            D_0048A984--;
        }
        if (ped->m_nPedType == PEDTYPE_COP && FUN_003ea160(veh) != 0) {
            FUN_003ea0e0(veh, 1);
        }
        if (!veh->m_bEngineOn) {
            veh->m_bEngineOn = true;
            FUN_002fa458(1.0f, 1.0f, &D_00520D60, veh->m_audioEntityId, 0x12);
        }
        if (ped->m_objective == 0x12 && ped->CharCreatedBy == RANDOM_CHAR &&
            ped != FUN_0024a430() && ped->m_nPedType != PEDTYPE_EMERGENCY) {
            FUN_0043b580(veh);
            veh->AutoPilot.m_nCarMission = 1;
            veh->AutoPilot.m_nCruiseSpeed = 0x19;
            veh->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
            veh->AutoPilot.m_nTempAction = TEMPACT_NONE;
        }
        ped->SetPedState(PED_DRIVING);
        ped->SetInVehicle(1);
        if (ped->m_objective == 0x12) {
            s32 prev = ped->m_prevObjective;
            if (prev == 0x19 || prev == 0x31 || prev == 0xC || prev == 8) {
                ped->m_prevObjective = 0;
            }
            ped->RestorePreviousObjective();
        }
    } else {
        bool bVar4 = (ped->m_objective == 0x11 && veh->m_pDriver != NULL &&
                      ped->CharCreatedBy == RANDOM_CHAR);
        bool bVar19 = false;
        if (ped->m_nPedState == 0x3B && ped->m_objective == 0x11) {
            if (veh->GetPassenger(0) == NULL) {
                veh->AddPassenger(ped, 0);
            } else {
                veh->AddPassenger(ped);
            }
            bVar19 = true;
            bVar4 = false;
        }
        s32 vt = veh->m_vehType;
        if (vt == 6 || vt == 9) {
            veh->AddPassenger(ped, 0);
        } else if (veh->m_bIsBus) {
            veh->AddPassenger(ped);
        } else {
            switch (ped->m_vehDoor) {
            case 9:
                veh->AddPassenger(ped, 2);
                break;
            case 8:
                veh->AddPassenger(ped, 0);
                break;
            case 0xB:
                veh->AddPassenger(ped, 1);
                break;
            default:
                veh->AddPassenger(ped);
                break;
            }
        }
        ped->SetPedState(PED_DRIVING);
        ped->SetInVehicle(1);
        if (ped->IsPlayer() != 0 && ped->m_objective == 0x11) {
            ped->SetPedState(0x33);
        }
        s32 prev = ped->m_prevObjective;
        if (prev == 0x19 || prev == 0x31 || prev == 0xC || prev == 8) {
            ped->m_prevObjective = 0;
        }
        ped->RestorePreviousObjective();
        if (bVar19) {
            FUN_003bb670(ped, 0x10, veh);
        }
        if (bVar4) {
            veh->AutoPilot.m_nCruiseSpeed = 0x11;
        }
    }
    u8 doorInfo[16];
    FUN_002fcc80(doorInfo, veh, ped->m_vehDoor);
    u8 gettingInFlags = veh->m_nGettingInDoorFlags & ~doorInfo[8];
    veh->m_nGettingInDoorFlags = gettingInFlags;
    if (veh->m_bIsBus && gettingInFlags == 0) {
        FUN_0014fda8(veh, 1000, 1);
    }
    switch (ped->m_objective) {
    case 8: case 9: case 0x10: case 0x13: case 0x17: case 0x18: case 0x19:
    case 0x27: case 0x28: case 0x2B: case 0x2C: case 0x2D: case 0x31: case 0x35:
        break;
    default:
        FUN_003bb4e0(ped, 0);
        break;
    }
    FUN_0030aac8(ped, veh, veh->m_pDriver == ped);
    if (ped->IsPlayer() != 0 && veh->m_vehType == 2) {
        FUN_002004b8(reinterpret_cast<u8*>(ped));
    }
    if (veh->m_bIsBus) {
        ped->bRenderPedInCar = false;
    }
    if (ped->IsPlayer() != 0 && FUN_0043b4a0(veh) == 0 &&
        veh->m_nVehicleCreatedBy != MISSION_VEHICLE) {
        FUN_0043b370(veh);
        if ((veh->m_nFlags260 & 0x400000000000000ULL) == 0 &&
            veh->m_nVehicleCreatedBy != MISSION_VEHICLE) {
            FUN_002792c0(8, 2, veh, ped, 0x5DC);
        }
        veh->m_nFlags260 |= 0x400000000000000ULL;
    }
    ped->m_nPedFlags0 |= 0x100000ULL;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001fedc8);
#endif

// 0x001ffa80
#ifdef NON_MATCHING
} // extern "C"
bool CPed::CanBeDeleted(void) {
    if (IsInVehicle() == 0) {
        return CharCreatedBy != MISSION_CHAR;
    }
    return false;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffa80);
#endif

// 0x001ffad8
#ifdef NON_MATCHING
} // extern "C"
bool CPed::CanBeDeletedEvenInVehicle(void) {
    return CharCreatedBy != MISSION_CHAR;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_001ffad8);
#endif

// 0x001ffb20
#ifdef NON_MATCHING
} // extern "C"
void CPed::AddWeaponModel(s32 modelId) {
    if (modelId == -1) {
        return;
    }
    CBaseModelInfo* mi = CModelInfo::GetModelInfo(modelId);
    if (m_pWeaponModel != NULL) {
        FUN_001ffc90(reinterpret_cast<u8*>(this), -1);
    }
    if (FUN_003cba78(modelId) == 0) {
        FUN_003cb900(modelId, 4, &D_004ABBD8);
        FUN_003cba50(0);
    }
    if (mi->m_pName == NULL) {
        for (s32 i = 99; i >= 0; i--) {
            FUN_00476968(D_004ABBE0, modelId);
        }
    }
    m_pWeaponModel = mi->CreateInstance();
    mi->AddRef();
    if (IsPlayer() != 0 && modelId == 0x16A) {
        CBaseModelInfo* mi2 = CModelInfo::GetModelInfo(0x16E);
        m_pMinigunTopAtomic = mi2->CreateInstance();
    }
}
extern "C" {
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
} // extern "C"
s32 CPed::GiveWeapon(s32 weaponType, s32 ammo, s32 unused) {
    (void)unused;
    s32 slot = FUN_00200148(reinterpret_cast<u8*>(this), weaponType);
    CWeapon* weapon = &m_Weapons[slot];

    if (weapon->m_eWeaponType == weaponType) {
        weapon->m_nAmmoTotal += ammo;
        if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
            if (weapon->m_nAmmoTotal > D_0048A4C0[weaponType]) {
                weapon->m_nAmmoTotal = D_0048A4C0[weaponType];
            }
        } else if (weapon->m_nAmmoTotal > 99999) {
            weapon->m_nAmmoTotal = 99999;
        }
        if (weapon->m_nAmmoTotal >= 10000 && weapon->m_nAmmoTotal < 20000) {
            weapon->m_nAmmoTotal = 9999;
        }
        FUN_002cdfb0(weapon);
        if (weapon->m_eWeaponState == 3 && weapon->m_nAmmoTotal > 0) {
            weapon->m_eWeaponState = 0;
        }
    } else {
        if (weapon->m_eWeaponType != 0) {
            if ((u32)(slot - 4) < 3) {
                ammo += weapon->m_nAmmoTotal;
                if ((u32)(ammo - 10000) < 10000) {
                    ammo = 9999;
                }
            }
            CWeaponInfo* oldInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(weapon->m_eWeaponType));
            FUN_001ffc90(reinterpret_cast<u8*>(this), oldInfo->m_nModelId);
            FUN_002c0ec0(weapon);
        }
        if (weaponType != 0) {
            s32 modelId1 = reinterpret_cast<CWeaponInfo*>(FUN_00407120(weaponType))->m_nModelId;
            s32 modelId2 = reinterpret_cast<CWeaponInfo*>(FUN_00407120(weaponType))->m_nModelId2;
            if ((modelId1 >= 0 && FUN_003cba78(modelId1) == 0) ||
                (modelId2 >= 0 && FUN_003cba78(modelId2) == 0)) {
                if (modelId1 >= 0) {
                    FUN_003cb900(modelId1, 4, &D_004ABBD8);
                }
                if (modelId2 >= 0) {
                    FUN_003cb900(modelId2, 4, &D_004ABBD8);
                }
                FUN_003cba50(0);
            }
        }
        FUN_002c0dc0(weapon, weaponType, ammo);
        if (slot == m_nActiveWeaponSlot && !IsInVehicle()) {
            CWeaponInfo* activeInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
            FUN_001ffb20(reinterpret_cast<u8*>(this), activeInfo->m_nModelId);
        }
    }

    if (weapon->m_eWeaponState != 3) {
        weapon->m_eWeaponState = 0;
    }
    return slot;
}
extern "C" {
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
} // extern "C"
void CPed::GrantAmmo(s32 weaponType, s32 ammo) {
    s32 slot = FUN_00200148(reinterpret_cast<u8*>(this), weaponType);
    if (slot == -1) {
        return;
    }
    CWeapon* weapon = &m_Weapons[slot];
    weapon->m_nAmmoTotal += ammo;
    if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
        if (weapon->m_nAmmoTotal > D_0048A4C0[weaponType]) {
            weapon->m_nAmmoTotal = D_0048A4C0[weaponType];
        }
    } else if (weapon->m_nAmmoTotal > 99999) {
        weapon->m_nAmmoTotal = 99999;
    }
    if (weapon->m_eWeaponState == 3 && weapon->m_nAmmoTotal > 0) {
        weapon->m_eWeaponState = 0;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200268);
#endif

// 0x00200358
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetAmmo(s32 weaponType, s32 ammo) {
    s32 slot = FUN_00200148(reinterpret_cast<u8*>(this), weaponType);
    if (slot == -1) {
        return;
    }
    CWeapon* weapon = &m_Weapons[slot];
    weapon->m_nAmmoTotal = ammo;
    if ((u32)(weaponType - 1) < 0x27 && D_0048A4C0[weaponType] >= 0) {
        if (weapon->m_nAmmoTotal > D_0048A4C0[weaponType]) {
            weapon->m_nAmmoTotal = D_0048A4C0[weaponType];
        }
    } else if (weapon->m_nAmmoTotal > 99999) {
        weapon->m_nAmmoTotal = 99999;
    }
    if (weapon->m_eWeaponState == 3 && weapon->m_nAmmoTotal > 0) {
        weapon->m_eWeaponState = 0;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200358);
#endif

// 0x00200440
void FUN_00200440(u8* ped) {
    FUN_001ffc90(ped, -1);
    for (s16 i = 0; i < 10; i++) {
        FUN_002c0ec0(ped + 0x574 + i * 0x1C);
    }
    FUN_00200238(ped, 0);
}

// 0x002004b8
#ifdef NON_MATCHING
} // extern "C"
void CPed::RemoveWeaponWhenEnteringVehicle() {
    bool hasSlot5Ammo = false;
    if (IsPlayer() == 0) {
        if (m_Weapons[5].m_eWeaponType != 0 && m_Weapons[5].m_nAmmoTotal > 0) {
            hasSlot5Ammo = true;
        }
    } else if (m_Weapons[5].m_eWeaponType != 0 && m_Weapons[5].m_nAmmoTotal > 0) {
        CPlayerInfo* playerInfo = reinterpret_cast<CPlayerInfo*>(FUN_00237fb0(this));
        hasSlot5Ammo = playerInfo->m_bDriveByAllowed != 0;
    }
    if (m_nStoredWeapon == 0x30) {
        m_nStoredWeapon = m_Weapons[m_nActiveWeaponSlot].m_eWeaponType;
    }
    if (hasSlot5Ammo && (FUN_002a9e08() == 0 || D_004CD324 == 0x2D)) {
        FUN_00200238(reinterpret_cast<u8*>(this), m_Weapons[5].m_eWeaponType);
        return;
    }
    CWeaponInfo* info = reinterpret_cast<CWeaponInfo*>(FUN_00407120(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
    FUN_001ffc90(reinterpret_cast<u8*>(this), info->m_nModelId);
    FUN_00200238(reinterpret_cast<u8*>(this), 0);
}
extern "C" {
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
} // extern "C"
void CPed::PreRender() {
    if (m_bFlag52) {
        return;
    }
    if (this == reinterpret_cast<CPed*>(FUN_0024a430()) && m_bFlag51) {
        return;
    }

    bool useWindModifier = false;
    bool isDrivingBikeOrOpenTopCar = false;
    s32 timeIndex = gTimeCycle->m_nCurrentStoredValue;
    FUN_0038ad60(gTimeCycle->m_fSunDistance[timeIndex], gTimeCycle->m_fSunBlocked[timeIndex],
                 gTimeCycle->m_fSunCoreX[timeIndex], gTimeCycle->m_fSunCoreY[timeIndex],
                 gTimeCycle->m_fSunCoronaX[timeIndex], gTimeCycle->m_fSunCoronaY[timeIndex], this);
    UpdateRpHAnim();

    f32 anyDirectionShift = 1.0f;
    if (IsPlayer() != 0) {
        CVectorPad position = m_matrix.pos;
        if (FUN_002d1f38(&position, &anyDirectionShift, &anyDirectionShift) != 0) {
            useWindModifier = (FUN_0040d490() == 0);
        }
    }

    if (m_nPedState == PED_DRIVING && m_pMyVehicle != NULL && m_pMyVehicle->m_vehType == 6) {
        isDrivingBikeOrOpenTopCar = true;
    }

    if (useWindModifier || isDrivingBikeOrOpenTopCar) {
        f32 windMult = 0.0f;
        if (isDrivingBikeOrOpenTopCar) {
            windMult = m_pMyVehicle->m_vecFrictionMoveSpeed.x * m_pMyVehicle->m_matrix.up.x +
                       m_pMyVehicle->m_vecFrictionMoveSpeed.y * m_pMyVehicle->m_matrix.up.y +
                       m_pMyVehicle->m_vecFrictionMoveSpeed.z * m_pMyVehicle->m_matrix.up.z;
            if (windMult > 0.4f) {
                FUN_002fa458((windMult - 0.4f) * 1.6666666f, 1.0f, &D_00520D60, m_audioEntityId, 0xCB);
            }
        }
        if (useWindModifier && windMult < fabsf(anyDirectionShift - 1.0f)) {
            windMult = fabsf(anyDirectionShift - 1.0f);
        }

        void* hier = FUN_0019b478(m_pRwObject);
        CVector scale;

        f32 scaleOffset = D_00486DA4 * windMult;
        scale.x = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        scale.y = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        scale.z = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        FUN_002c04e8(reinterpret_cast<u8*>(FUN_0024e878(hier)) +
                         FUN_0024e880(hier, FUN_003a8270(0x11)) * 0x40, &scale, 1);

        scaleOffset = D_00486DA8 * windMult;
        scale.x = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        scale.y = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        scale.z = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        FUN_002c04e8(reinterpret_cast<u8*>(FUN_0024e878(hier)) +
                         FUN_0024e880(hier, FUN_003a8270(0xF)) * 0x40, &scale, 1);
        FUN_002c04e8(reinterpret_cast<u8*>(FUN_0024e878(hier)) +
                         FUN_0024e880(hier, FUN_003a8270(0x10)) * 0x40, &scale, 1);
        FUN_002c04e8(reinterpret_cast<u8*>(FUN_0024e878(hier)) +
                         FUN_0024e880(hier, FUN_003a8270(1)) * 0x40, &scale, 1);

        scaleOffset = D_00486DAC * windMult;
        scale.x = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        scale.y = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        scale.z = (1.0f - scaleOffset) + (2.0f * scaleOffset) * FUN_004080b8();
        FUN_002c04e8(reinterpret_cast<u8*>(FUN_0024e878(hier)) +
                         FUN_0024e880(hier, FUN_003a8270(3)) * 0x40, &scale, 1);
        FUN_002c04e8(reinterpret_cast<u8*>(FUN_0024e878(hier)) +
                         FUN_0024e880(hier, FUN_003a8270(4)) * 0x40, &scale, 1);
    }

    if (D_00486D90 != 0) {
        void* hier = FUN_0019b478(m_pRwObject);
        s32 idx = FUN_0024e880(hier, FUN_003a8270(2));
        s32 mats = FUN_0024e878(hier);
        CVector scale;
        FUN_0045cfb8(&scale, 0, 0xC);
        scale.x = 2.5f;
        scale.y = 2.5f;
        scale.z = 2.5f;
        FUN_002c04e8(reinterpret_cast<u8*>(mats) + idx * 0x40, &scale, 1);
    }

    if ((m_nPedFlags0 & 0x400000ULL) != 0 && m_nField786 == 2) {
        void* hier = FUN_0019b478(m_pRwObject);
        s32 idx = FUN_0024e880(hier, FUN_003a8270(2));
        s32 mats = FUN_0024e878(hier);
        CVector zeroScale;
        FUN_0045cfb8(&zeroScale, 0, 0xC);
        FUN_002c04e8(reinterpret_cast<u8*>(mats) + idx * 0x40, &zeroScale, 1);
        s32 extraIdx = FUN_0024e880(hier, 6);
        s32 extraMats = FUN_0024e878(hier);
        u8* mat = reinterpret_cast<u8*>(extraMats) + extraIdx * 0x40;
        if (mat != NULL) {
            FUN_002c04e8(mat, &zeroScale, 1);
        }
    }

    if ((m_nPedFlags0 & 0x20400000ULL) == 0x20400000ULL && m_nField786 != -1 &&
        (CTimer::GetFrameCounter() & 7) > 3) {
        CVector bloodPos;
        CVector bloodDir;
        bloodPos.x = 0.0f;
        bloodPos.y = 0.0f;
        bloodPos.z = 0.0f;
        bloodDir.x = 0.0f;
        bloodDir.y = 0.0f;
        bloodDir.z = 0.0f;
        void* hier = FUN_0019b478(m_pRwObject);
        s32 bone = m_pFrames[m_nField786]->m_nBoneId;
        s32 idx = FUN_0024e880(hier, bone);
        s32 mats = FUN_0024e878(hier);
        FUN_00175338(&bloodPos, &bloodPos, 1, reinterpret_cast<u8*>(mats) + idx * 0x40);

        switch (m_nField786) {
        case 2:
            bloodDir.x = 0.1f * m_matrix.at.x;
            bloodDir.y = 0.1f * m_matrix.at.y;
            bloodDir.z = 0.1f * m_matrix.at.z;
            break;
        case 3:
            bloodDir.x = 0.04f * m_matrix.at.x - 0.04f * m_matrix.right.x;
            bloodDir.y = 0.04f * m_matrix.at.y - 0.04f * m_matrix.right.y;
            bloodDir.z = 0.04f * m_matrix.at.z - 0.04f * m_matrix.right.z;
            break;
        case 4:
            bloodDir.x = 0.04f * m_matrix.at.x + 0.04f * m_matrix.right.x;
            bloodDir.y = 0.04f * m_matrix.at.y + 0.04f * m_matrix.right.y;
            bloodDir.z = 0.04f * m_matrix.at.z + 0.04f * m_matrix.right.z;
            break;
        case 7:
        case 8:
            bloodDir.x = 0.04f * m_matrix.at.x + 0.05f * m_matrix.up.x;
            bloodDir.y = 0.04f * m_matrix.at.y + 0.05f * m_matrix.up.y;
            bloodDir.z = 0.04f * m_matrix.at.z + 0.05f * m_matrix.up.z;
            break;
        default:
            break;
        }

        for (u8 i = 0; i < 4; i++) {
            FUN_001e9040(0.0f, 8, &bloodPos, &bloodDir, 0, NULL, 0, 0, 0);
        }
    }

    if (D_004CD144 <= 0.3f || TheCamera.SoundDistUp <= 15.0f) {
        return;
    }
    f32 dx = TheCamera.m_matrix.pos.x - m_matrix.pos.x;
    f32 dy = TheCamera.m_matrix.pos.y - m_matrix.pos.y;
    f32 dz = TheCamera.m_matrix.pos.z - m_matrix.pos.z;
    if (CVectorSqrt(dx * dx + dy * dy + dz * dz) >= 25.0f) {
        return;
    }

    bool doRainSplash = true;
    CColModel* volatile colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    CVector* wind = reinterpret_cast<CVector*>(FUN_0024a238());
    if (fabsf(wind->x) <= 0.05f && fabsf(wind->y) <= 0.05f) {
        if (m_nPedState == 0x2D || m_nPedState == 0x39 || m_nPedState == 0x3A ||
            m_nPedState == 0x10 || m_nPedState == 0x11 ||
            FUN_001d8d78(0.3f, this) == 0 ||
            FUN_002159a8(this, m_pRwObject, 0xC) != NULL) {
            doRainSplash = false;
        }
    } else {
        doRainSplash = false;
    }
    (void)doRainSplash;
    (void)colModel;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00200660);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_002010FC);

// 0x00201300
#ifdef NON_MATCHING
} // extern "C"
void CPed::Render() {
    if (IsInVehicle() != 0 && m_pMyVehicle != NULL &&
        m_nPedState != 0x3F && m_nPedState != 0x3C &&
        m_pMyVehicle->m_vehType != 6 && m_pMyVehicle->m_vehType != 9 &&
        IsPlayer() == 0) {
        if (!bRenderPedInCar) {
            return;
        }
        if (!bDontCullPedInVehicle) {
            f32 dx = D_006F4500 - m_matrix.pos.x;
            f32 dy = D_006F4504 - m_matrix.pos.y;
            f32 dz = D_006F4508 - m_matrix.pos.z;
            s32 vehType = m_pMyVehicle->m_vehType;
            f32 limit = D_006F4CAC * ((vehType == 1 || vehType == 6 || vehType == 2)
                                          ? (D_006F4CAC * 4900.0f)
                                          : (D_006F4CAC * 625.0f));
            if (dx * dx + dy * dy + dz * dz > limit) {
                return;
            }
        }
    }

    void* modelInfo = (m_nModelIndex < D_004CD10C) ? D_00486518[m_nModelIndex] : NULL;
    FUN_00329630(modelInfo, m_aPedColors);
    CEntity::Render();

    if (m_pWeaponModel != NULL && !m_bIsInWater) {
        struct RpAtomicView {
            RwObject object;              // 0x00..0x07 (parent frame at 0x04)
            u8 pad08[0x1C];               // 0x08..0x23
            void (*renderCallback)(void); // 0x24
        };

        RpAtomicView* weaponAtomic = reinterpret_cast<RpAtomicView*>(m_pWeaponModel);
        RpHAnimHierarchy* hier = reinterpret_cast<RpHAnimHierarchy*>(FUN_0019b478(m_pRwObject));
        s32 idx = FUN_0024e880(hier, m_pBoneNodeInfo->m_nBoneId);
        CMatrix* src = reinterpret_cast<CMatrix*>(FUN_0024e878(hier)) + idx;

        RwFrame* frame = reinterpret_cast<RwFrame*>(weaponAtomic->object.parent);
        frame->modelling = *src;
        FUN_001b4688(frame);
        if (weaponAtomic->renderCallback == NULL ||
            weaponAtomic->renderCallback == (void (*)(void))0xAAAAAAAA) {
            FUN_0039ec18();
        } else {
            weaponAtomic->renderCallback();
        }

        if (IsPlayer() != 0 && m_pMinigunTopAtomic != NULL) {
            RpAtomicView* minigunAtomic = reinterpret_cast<RpAtomicView*>(m_pMinigunTopAtomic);
            RwFrame* minigunFrame = reinterpret_cast<RwFrame*>(minigunAtomic->object.parent);
            minigunFrame->modelling = *src;

            f32 angle = m_fGunSpinAngle + m_fGunSpinSpeed * D_004CD110;
            if (angle > 6.2831855f) {
                angle -= 6.2831855f;
            }
            m_fGunSpinAngle = angle;

            CMatrix& dst = minigunFrame->modelling;
            f32 sz = FUN_0044a0e0(angle), cz = FUN_0044a2d0(angle);
            f32 rx = D_004FF1B0 * -0.0781384f;
            f32 ry = D_004FF1B4 * 0.017453294f * D_00486DC0;
            f32 rz = D_004FF1B8 * 0.018570304f;
            f32 sx = FUN_0044a0e0(rx), cx = FUN_0044a2d0(rx);
            f32 sy = FUN_0044a0e0(ry), cy = FUN_0044a2d0(ry);
            f32 sz2 = FUN_0044a0e0(rz), cz2 = FUN_0044a2d0(rz);
            f32 r00 = sz2 * sy - cz2 * cx * cy, r01 = -cz2 * sx, r02 = sz2 * cy + cz2 * cx * sy;
            f32 r10 = cz2 * sy + sz2 * cx * cy, r11 = sz2 * sx, r12 = cz2 * cy - sz2 * cx * sy;
            f32 r20 = -sx * cy, r21 = cx, r22 = sx * sy;
            f32 a00 = r00, a01 = r01 * sz + r02 * cz, a02 = r01 * (-cz) + r02 * sz;
            f32 a10 = r10, a11 = r11 * sz + r12 * cz, a12 = r11 * (-cz) + r12 * sz;
            f32 a20 = r20, a21 = r21 * sz + r22 * cz, a22 = r21 * (-cz) + r22 * sz;
            f32 tx = D_00486DC8, ty = -0.01f, tz = D_00486DC4;

            f32* fm = &dst.right.x;
            f32 m00 = fm[0], m01 = fm[1], m02 = fm[2];
            f32 m10 = fm[4], m11 = fm[5], m12 = fm[6];
            f32 m20 = fm[8], m21 = fm[9], m22 = fm[10];
            fm[0] = m00 * a00 + m10 * a10 + m20 * a20;
            fm[1] = m01 * a00 + m11 * a10 + m21 * a20;
            fm[2] = m02 * a00 + m12 * a10 + m22 * a20;
            fm[4] = m00 * a01 + m10 * a11 + m20 * a21;
            fm[5] = m01 * a01 + m11 * a11 + m21 * a21;
            fm[6] = m02 * a01 + m12 * a11 + m22 * a21;
            fm[8] = m00 * a02 + m10 * a12 + m20 * a22;
            fm[9] = m01 * a02 + m11 * a12 + m21 * a22;
            fm[10] = m02 * a02 + m12 * a12 + m22 * a22;
            fm[12] += m00 * tx + m10 * ty + m20 * tz;
            fm[13] += m01 * tx + m11 * ty + m21 * tz;
            fm[14] += m02 * tx + m12 * ty + m22 * tz;

            FUN_001b4688(minigunFrame);
            if (minigunAtomic->renderCallback == NULL ||
                minigunAtomic->renderCallback == (void (*)(void))0xAAAAAAAA) {
                FUN_0039ec18();
            } else {
                minigunAtomic->renderCallback();
            }
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201300);
#endif
INCLUDE_ASM("asm/nonmatchings/ped2", func_00201DB8);

// 0x00201dc0
#ifdef NON_MATCHING
} // extern "C"
void CPed::ResetToIdle() {
    if (m_nPedState == 0x3D) {
        return;
    }
    SetPedState(0x45);
    SetMyVehicle(NULL);
    m_nFlags |= 0x200ULL;
    SetIdle();

    struct ClumpAnimView {
        u8 pad00[0x18];
        CAnimBlendClumpData* m_pAnimData; // 0x18
    };
    CAnimBlendClumpData* animData = reinterpret_cast<ClumpAnimView*>(m_pRwObject)->m_pAnimData;
    CAnimBlendAssociation* link = animData->m_pNext;
    if (link != NULL) {
        link->m_fBlendDelta = -1000.0f;
        while ((link = link->m_pNext) != NULL) {
            link->m_fBlendDelta = -1000.0f;
        }
    }

    CAnimBlendAssociation* assoc = reinterpret_cast<CAnimBlendAssociation*>(FUN_001566e0(m_pRwObject));
    bool foundIdle = false;
    for (; assoc != NULL; assoc = assoc->m_pNext) {
        if (assoc->m_nAnimId == 6) {
            foundIdle = true;
            assoc->m_fBlendDelta = 1.0f;
            assoc->m_fBlendAmount = 1.0f;
            break;
        }
    }
    if (!foundIdle) {
        FUN_00215928(this, m_pRwObject, 0, 6);
    }
    m_nMoveSpeedZeroTimer = 4;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201dc0);
#endif

// 0x00201ef0
#ifdef NON_MATCHING
} // extern "C"
void CPed::SetIdle() {
    s32 state = m_nPedState;
    if (state == 0x3A || state == 0x39) {
        return;
    }
    if (state != 1 && state != 0x15 && state != 9) {
        if (state == 0x16) {
            FUN_001d0820(this);
        }
        SetPedState(1);
        SetMoveState(1);
        FUN_002190c0(this, 0);
    }
    if (m_nWaitState == 0) {
        s32 rnd = (s32)((u64)(FUN_00443bc8(FUN_00408058(), 2000) << 1) >> 0x20);
        m_nWaitTimer = D_004CD104 + rnd + 2000;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00201ef0);
#endif

// 0x00201fd0
#ifdef NON_MATCHING
} // extern "C"
void CPed::Idle() {
    if (bTurnAroundAfterBus) {
        bTurnAroundAfterBus = false;
        f32 heading = m_fRotationCur + 3.1415927f;
        m_fRotationDest = heading;
        m_fRotationCur = heading;
    }

    CVehicle* veh = m_pMyVehicle;
    if (veh != NULL && veh->m_nDoorOpenFlags != 0) {
        u16 door = m_vehDoor;
        if (door != 0) {
            u8 doorMask = 0;
            if (door == 9) {
                doorMask = 8;
            } else if (door == 10) {
                doorMask = 1;
            } else if (door == 0xB) {
                doorMask = 2;
            } else if (door == 8) {
                doorMask = 4;
            }
            if ((veh->m_nDoorOpenFlags & doorMask) != 0 && m_objective != 8) {
                f32 doorPos[3];
                FUN_00303800(doorPos, veh, door, this);
                f32 dx = m_matrix.pos.x - doorPos[0];
                f32 dy = m_matrix.pos.y - doorPos[1];
                f32 dz = m_matrix.pos.z - doorPos[2];
                if (dx * dx + dy * dy + dz * dz < 0.25f) {
                    SetMoveState(2);
                    return;
                }
            }
        }
    }

    if (m_nMoveState != 1 && !IsPlayer()) {
        SetMoveState(1);
    }
    m_fTargetMoveSpeedY = 0.0f;
    m_fTargetMoveSpeedX = 0.0f;
}
extern "C" {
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
    if (*(s32*)(ped + 0x858) == 0 && reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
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
    if (!reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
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
s32 FUN_00202d28(u8* ped) {
    s32 ret = 0;
    u32* assoc = (u32*)FUN_001566e0(*(void**)(ped + 0x50));
    while (assoc != NULL) {
        if ((assoc[2] & 0x4000) != 0) {
            ret = 1;
            break;
        }
        assoc = (u32*)*assoc;
    }
    return ret;
}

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
        CPed::PedLandCB(NULL, reinterpret_cast<CPed*>(ped));
    } else {
        FUN_0018ece8(assoc, (void*)CPed::PedLandCB, ped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/ped2", FUN_00202f98);
#endif

// 0x00203240
#ifdef NON_MATCHING
void FUN_00203240(u8* ped) {
    if (*(s32*)(ped + 0x8C4) == 0x2E && (*(u64*)(ped + 0x1C8) & 0x400000000000ULL) != 0) return;
    if (!reinterpret_cast<CPed*>(ped)->CanSetPedState()) return;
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
        FUN_00201ef0(reinterpret_cast<u8*>(ped));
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
    if (reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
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
    if (!reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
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
    if (!reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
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
    if (!reinterpret_cast<CPed*>(ped)->IsPedInControl()) {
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
    FUN_00201ef0(reinterpret_cast<u8*>(ped));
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
