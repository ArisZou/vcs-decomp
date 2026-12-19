#include "common.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CFire.h"
#include "CObject.h"
#include "CAutomobile.h"
#define CCAMERA_NO_RAW_CAMERA_GLOBAL
#include "CCamera.h"
#include "CPad.h"
#include "CTimer.h"
#include "CAnimManager.h"
#include "CPool.h"

static inline f32 rsqrtf_ee(f32 x) {
    f32 res;
    __asm__("rsqrt.s\t%0,%1,%2" : "=f"(res) : "f"(1.0f), "f"(x));
    return res;
}

extern "C" {
    extern u8 D_004902A8[];
    extern u8 D_004E4910[];
    extern CAnimManager* D_0048F048;
    extern s32 D_00486F70;
    extern u8 D_004AD778[];
    extern s32 D_004873F0;
    extern f32 D_004CD168;
    extern u8* D_0048A040;
    extern u8 D_006F50A8[];

    void FUN_001ed840(void* ped, s32 pedType);
    void* FUN_002bd148(s32 size);
    void FUN_00329c68(void* ptr);
    void FUN_001865d8(void* ptr);
    void FUN_002ec618(void* ptr);
    void* FUN_0046fc98(s32 size);
    void FUN_002ec690(void* ptr, void* ped);
    void FUN_001eeca0(void* ped, s32 modelIndex);
    void FUN_003aa608(void* wanted);
    void FUN_0023ad28(void* ped, void* target);
    void FUN_00219340(void* ped, s32 state);
    void FUN_0046fe00(void);
    s32 FUN_00224e48(void* animMgr, void* name);
    void* FUN_0023a860(void* ped);
    void FUN_002d66c8(void* ped);
    void FUN_0032aa78(void* ptr, void* ped);
    void FUN_003cc4d8(void* ptr, void* ped);
    void FUN_003aaeb0(void* wanted);
    void FUN_00477700(void* ptr, s32 flags);
    void FUN_0018fa50(void* ent, s32 unk);
    void FUN_001ee918(void* ped, s32 flags);
    void FUN_001eec70(void* ped);
    void* FUN_001eec40(s32 size);
    void FUN_0018f8f8(void* ent);
    void FUN_001ad600(void* ptr);
    void FUN_00218478(void* ped, void* target);
    void FUN_00218500(void* ped, void* vec);
    void FUN_002185d0(void* ped, s32 unk);
    void FUN_00218640(void* ped, void* vec);
    void FUN_001f13d0(void* ped);
    void FUN_001f0e48(void* ped);
    void FUN_002be8d0(void* ptr);
    void FUN_00178750(void* clump);
    void FUN_001ef918(void* ped, s32 state);
    void FUN_002190c0(void* ped, s32 unk);
    void* FUN_00131380(s32 size);
    void* FUN_00130f40(void* mem, s16 modelId, s32 unk);
    void* FUN_002852a8(s32 padIdx);

    extern s32 D_004AD898[];
    extern s32 D_00489F80;
    extern u32 D_004CD124;
    extern f32 D_004CD110;
    extern u32 D_004CD104;
    extern u8* D_00481960;
    extern u8 D_00520D60[];
    extern u8 D_006F44D0[];
    extern u8 D_006F4540[];
    extern u16 D_006F4520;
    extern s32 D_00486F78;

    s32 FUN_00219d50(void* ped);
    void* FUN_002ed8e8(void* ptr);
    void FUN_00238078(void* ped);
    void FUN_00238bb0(void* ped);
    void* FUN_00197908(f32 r, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void FUN_001ad5e0(f32 alpha, void* ptr);
    void FUN_001f4bf0(void* ped);
    void FUN_00239040(void* ped);
    void FUN_00230348(void* ped);
    void* FUN_00230328(void);
    void FUN_003aa760(void* wanted);
    void FUN_0036d5e8(void* ped);
    u8* FUN_00407120(s32 weaponType);
    s32 FUN_00476098(void* info, u32 flag);
    void* FUN_002159a8(void* ped, void* clump, s32 animId);
    s32 FUN_00286148(void* pad);
    void FUN_002fa458(f32 a, f32 b, void* audio, s32 c, s32 d);
    u8* FUN_00120d50(void* pedTypeInfo, void* ped);
    s32 FUN_00125520(void* a, void* b);
    void FUN_0023a320(void* ped, s64 unk);
    void FUN_0020a818(void* ped);
    s32 FUN_003f4818(void* ptr, s32 n);
    f32 FUN_002861d0(void* pad);
    f32 FUN_002852c0(void* pad);
    f32 FUN_00286030(void* pad);
    void* FUN_00215928(void* ped, void* clump, s32 groupId, s32 animId);
    void FUN_0018ece8(void* assoc, void* cb, void* ped);
    void FUN_00237a00(void* ped);
    void FUN_00237ab8(void* ped, void* pad);
    s32 FUN_00286180(void* pad);
    s32 FUN_0037c568(void* cam);
    void FUN_002fa808(void* audio, s32 a, s32 b);
    void FUN_002394d8(void* ped);
    void* FUN_00239888(void* out, void* ped);
    void FUN_00472688(f32 x, f32 y, f32 z, void* ent);
    s32 FUN_002a2e30(void* ptr);
    s32 FUN_0023ad18(void* ped);
    s32 FUN_001fd9e0(void* ped);
    void* FUN_00218990(void* ped);
    s32 FUN_00204c40(void* ped);
    void FUN_00392f10(void* ped);
    void FUN_002189e0(void* out, void* ped);
    s32 FUN_002864a8(void* pad);
    s32 FUN_004776f0(void);
    void FUN_003bc8f8(void* ped);
    void FUN_00233920(void* ped, void* pad);
    void* FUN_00215868(f32 blend, void* ped, void* clump, s32 groupId, s32 animId);
    s32 FUN_00219438(void* ped);
    void FUN_00301500(void* ped);
    s32 FUN_001fda78(void* ped);
    void FUN_00237048(void* ped, void* pad);
    void FUN_002ce018(void* weap, s32 a, void* ped);
    void FUN_00237818(void* ped);
    f32 FUN_0044a648(f32 y, f32 x);
    f32 FUN_00369178(f32 angle);
    void FUN_001f0cb0(f32 angle, void* ped, s32 a, s32 b, s32 c);
    s32 FUN_0030c984(f32 val);
    void FUN_00203a70(void* ped, s32 time);
    void* FUN_0024a430(void);
    void FUN_003c3250(void* ent);
    void* FUN_00224f98(void* animMgr, s32 groupId, s32 animId);
    void FUN_0030a628(void);

    extern u8 D_004E4A78[];
    extern u8 D_004CD128;
    extern u8 D_00481CD8;

    s32 FUN_0023ae08(void* ped);
    void FUN_0018eb70(f32 time, void* assoc);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u32 a, s32 b);
    void FUN_00210720(void* ped);
    void FUN_0018ed00(void* assoc);
    void FUN_0018e610(void* assoc, s32 flags);
    extern f32 D_006F4CB8;
    extern s32 D_006F4D14;
    extern s32 D_004AD940[];
    extern s32 D_00486F84;
    extern s32 D_00486F88;

    s32 FUN_00285690(void* pad);
    s32 FUN_002857e8(void* pad);
    s32 FUN_0023a538(void* ped);
    void FUN_00347d20(f32 x, f32 y, f32 z, void* phys);
    s32 FUN_00123578(void* pedTypeMgr, void* ped);
    void FUN_003562c0(void* phys, void* vec);
    s32 FUN_00286050(void* pad);
    void FUN_001d1930(void* ped);
    void FUN_002159e8(void* ped, void* out);
    void FUN_00212290(void* ped);
    void FUN_00209cd0(void* ped, s32 animId, s32 unk);
    s32 FUN_002838e8(void* pad);
    void FUN_003cbb98(s32 id, s32 unk);
    CAnimBlendAssociation* FUN_001566e0(void* clump);
    void FUN_003cbc88(s32 id);
    f32 FUN_003690b0(f32 x1, f32 y1, f32 x2, f32 y2);
    s32 FUN_00286580(void* pad);
    s32 FUN_00286578(void* pad);
    void FUN_0030a468(void* ped, s32 unk);
    void FUN_0030a150(void* ped, s32 time, s32 unk);
    void FUN_00376b98(void* cam);
    s32 FUN_002d0320(void* weap);
    void FUN_002c0f98(void* weap, void* ped, void* pos);
    s32 FUN_00125f78(void* intel);
    void FUN_0018ecd0(void* assoc, void* cb, void* ped);
    extern f32 D_006F4500;
    extern f32 D_006F4504;
    extern f32 D_006F4508;
    extern f32 D_006F450C;
    extern f32 D_006F44D4;
    extern f32 D_006F44D8;
    extern f32 D_006F44DC;
    extern f32 D_006F44E0;
    extern f32 D_006F44E4;
    extern f32 D_006F44E8;
    extern f32 D_006F44EC;
    extern f32 D_006F44F0;
    extern f32 D_006F44F4;
    extern f32 D_006F44F8;
    extern f32 D_006F44FC;
    extern f32 D_00486F8C;
    extern s32 D_0048A630;

    s32 FUN_00286928(void* pad);
    s32 FUN_00286a20(void* pad);
    void FUN_002962d8(void* out, void* cam, void* ped);
    f32 FUN_0044a448(f32 x);
    f32 FUN_003690e0(f32 angle);
    s32 FUN_001908c0(void* p1, void* p2, void* colPoint, void* hitEnt, s32 b1, s32 b2, s32 b3, s32 b4);
    void FUN_002c04c8(void* colPoint);
    void FUN_00201ef0(void* ped);
    s32 FUN_002ceb08(void* weap);
    s32 FUN_001d25c0(void* ped, void* target);
    s32 FUN_001243d0(void* pedTypeMgr, void* weap);
    void FUN_00121df0(void* ptr, void* ped, void* target, s32 unk);
    void FUN_0032a288(void* ptr, void* ped, void* pad, void* out);
    s32 FUN_00124c20(void* ptr, void* ped, void* out);
    void FUN_0032bc90(void* ptr, void* out, void* ped, s32 unk);
    void FUN_00123b78(void* ptr, void* ped, void* out);
    void FUN_003cd5c0(void* ptr, void* ped, void* out);
    void FUN_003cd208(void* ptr, void* out, void* ped);
    u32 FUN_00329cb0(void* ptr);
    void FUN_00201dc0(void* ped);
    void FUN_0037c488(void* cam, s32 mode, s32 a, s32 b);
    extern u8 D_00486F7C;
    extern s32 D_00488EB4;
    extern s16 D_006F4CC0;
    extern f32 D_00486F80;
    extern f32 D_004CD300;
    extern u8 func_00474108[];

    s32 FUN_00286500(void* pad);
    void FUN_00318f20(void);
    void FUN_001d0820(void* ped);
    s32 FUN_00286100(void* pad);
    void FUN_001d0198(void* ped, s32 a, s32 b);
    void FUN_00392e68(void* ped);
    f32 FUN_0044aa28(f32 a, f32 b);
    void FUN_001d0970(void* ped, void* target);
    s32 FUN_00286e30(void* pad);
    s32 FUN_002d7240(void* ped);
    s32 FUN_002d68c8(void* ped);
    void FUN_00236f80(void* ped);
    void FUN_00318de8(f32 a, void* pos, s32 r, s32 g, s32 b, s32 alpha, void* ent);
    s32 FUN_0023a768(void* ped, void* pos, void* weap);
    void FUN_0023a420(void* ped);
    s32 FUN_00286808(void* pad);
    s32 FUN_00286850(void* pad);
    void FUN_002d6dc0(void* ped, s32 dir);
    void FUN_00381478(void* cam, void* pos);
    s32 FUN_001fa830(void* ped);
    void FUN_002edcd8(void* path, void* outPos, s32 unk);
    void* FUN_0038e9f8(void* modelInfo, void* pos, void* outIdx);
    extern u32* D_00487A98;
    extern s32 D_004CD324;
    extern s32 D_00481CF8;

    s32 FUN_002a9e08(void);
    s32 FUN_00286458(void* pad);
    s32 FUN_00286408(void* pad);
    void FUN_001dd560(f32 a, void* ped);
    void FUN_002376a8(void* ped, s32 slot);
    void FUN_002376e0(void* ped, s32 weaponType);
    void FUN_00200238(void* ped, s32 weaponType);
    s32 FUN_00285700(void* pad);
    s32 FUN_00285858(void* pad);
    s32 FUN_002cea98(void* weap);
    void FUN_003aab80(void* wanted);
    void FUN_003aac80(void* wanted);
    s32 FUN_001ef4c0(void* ped, void* nearPed, s32 unk);
    void FUN_0018ec48(void* dst, void* src);
    void FUN_00212d20(void);
    void FUN_001eeeb8(void* ped);
    s32 FUN_003c4318(void* ped, void* target);
    void FUN_00205c20(void* ped, void* attacker, s32 time);
    void FUN_00218750(void* ped);
    void FUN_003021c0(void* ped);
    void FUN_003bc778(void* ped);
    void FUN_00194858(f32 r, void* pos, s32 a, s16* outCount, s32 max, s32* outArr, s32 b, s32 c, s32 d);
    void FUN_00433378(void* veh);
    extern u8 D_00487490[];
    extern s32 D_00489F8C;

    void FUN_002bf1a8(void* vec);
    void FUN_00406ef8(void* pos, s32 unk);
    s32 FUN_00406e18(f32 z, void* pos, s64 a, s32 b);
    s32 FUN_00268e98(f32 r, void* pathFind, void* pos, s32 a, s32 max, void* outArr, s32 b, s32 c, s32 d);
    f32 FUN_004080b8(void);
    void FUN_00238eb8(f32 dist, void* ped, f32* outPos, u8 idx);
    s32 FUN_0018fc88(void* p1, void* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    s32 FUN_00255da8(void);
    s32 FUN_002b4590(u16 modelId);
    s32 FUN_002b4598(u16 modelId);
    s32 FUN_003ea040(void* veh);
    void FUN_003bb670(void* ped, s32 eventId, void* src);
    void FUN_00174a90(void* ped, s32 soundId);
    extern u8* D_00487AA4;
    extern u8 D_00486F90[];

    u8 FUN_00239420(void* ped);
    u8 FUN_00239430(void* ped);
    u8 FUN_00239440(void* ped);
    void FUN_00219418(void* ped, s32 unk);
    void FUN_00178770(void* clump, s32 unk);
    void* FUN_003f3968(void* veh, s32 seat);
    void FUN_002161f8(void);
    void FUN_001d8e20(void* ped, void* outPos, s32 boneId);
    void FUN_00201300(void* ped);
    void FUN_003aac38(void* wanted);
    s32 FUN_00471818(void* pool, s32 handle);
    s32 FUN_0023a870(f32 amount, void* ped, s64 drain);
    s32 FUN_002861f0(void* pad);
    void* FUN_0023ac08(void* ped);
    void FUN_00217188(void* ped, void* pos);
    void FUN_00216b60(void* ped, void* pos);
    void FUN_00217950(void* ped);
    void FUN_0037bf30(void* cam);
    void FUN_001fa3d8(void* ped, void* target);
    void FUN_0036d4f8(void* ent, void* refPtr);
    void FUN_0036d480(void* ent, void* refPtr);
    void RestoreHeadingRateCB(void* assoc, void* ped) __asm__("func_00210770");

    void FUN_0022fb98(void* ped);
    void FUN_0022ff20(void* ped);
}

#ifdef NON_MATCHING
CPlayerPed* CPlayerPed::Construct(s32 modelIndex) {
    CPed::Construct(0);
    m_vtable = D_004902A8;
    m_fMoveSpeed = 0.0f;
    m_fMaxVerticalCamAngle = 0.0f;
    m_nPlayerFlagsCC8 = (m_nPlayerFlagsCC8 & 0xFF49FFFFFFFFFFFFULL) | 0x400000000000ULL;
    m_fMinVerticalCamAngle = 0.0f;
    m_vecAimCarPos.x = 0.0f;
    m_vecAimCarPos.y = 0.0f;
    m_vecAimCarPos.z = 0.0f;
    m_pSecondaryTarget = NULL;
    m_nFieldD1C = 0;
    m_nPlayerMarkerEnabled = 1;

    CPlayerPedData* data = static_cast<CPlayerPedData*>(FUN_002bd148(0x18B0));
    data->m_nField00 = 0;
    FUN_00329c68(data->m_aSub04);
    FUN_001865d8(data->m_aTask);
    FUN_002ec618(data->m_aSubB0);
    data->m_pListHead = NULL;
    void** list = static_cast<void**>(FUN_0046fc98(0x24));
    list[0] = list;
    list[1] = list;
    data->m_pListHead = list;
    m_pPlayerData = data;
    FUN_002ec690(data->m_aSubB0, this);
    SetModelIndex(static_cast<u32>(modelIndex));
    m_pAimDummy = NULL;
    m_nPlayerFlagsCC8 &= 0xFFF7FFFFFFFFFFFFULL;
    SetInitialState();
    FUN_003aa608(GetWanted());
    m_nChosenWeapon = 0;
    m_pArrestingCop = NULL;
    m_nActiveWeaponSlot = 0;
    m_nSpeedTimer = 0;
    m_nPlayerFlagsCC8 &= 0xFFFFFBFFFFFFFFFFULL;
    FUN_0023ad28(this, NULL);
    SetPedState(1);
    m_bPadCC9 = 0;
    m_fStaminaProgress = 0.0f;
    m_fBreath = 150.0f;
    m_nPlayerFlagsCC8 = (m_nPlayerFlagsCC8 & 0xFFFEDDFFFFFFFFFFULL) | 0x100000000000ULL;
    m_nPedFlags2 &= ~8ULL;
    m_fMaxBreath = 150.0f;
    m_nPlayerFlagsC74 = 0;
    m_nHitAnimDelayTimer = 0;
    m_fAttackButtonCounter = 0.0f;
    m_fWalkAngle = 0.0f;
    m_fFPSMoveHeading = 0.0f;
    m_pMinigunTopAtomic = NULL;
    m_fGunSpinSpeed = 0.0f;
    m_fGunSpinAngle = 0.0f;
    m_nPadDownPressedInMilliseconds = 0;
    for (s32 i = 0; i < 4; i++) {
        m_anTargettableObjects[i] = -1;
    }
    for (s32 i = 0; i < 6; i++) {
        CPlayerPedDataSlot& slot = m_pPlayerData->m_aSlots[i];
        slot.m_vecPos.x = 0.0f;
        slot.m_vecPos.y = 0.0f;
        slot.m_vecPos.z = 0.0f;
        slot.m_vecPos.pad = 0.0f;
        slot.m_pEntity = NULL;
        slot.m_nFlags &= ~1U;
    }
    for (s32 i = 0; i < 6; i++) {
        m_pPlayerData->m_anField1890[i] = 0;
    }
    m_nAttackDirToCheck = 0;
    m_nFieldCE0 = 0;
    if (D_0048F048 == NULL) {
        FUN_0046fe00();
    }
    D_00486F70 = FUN_00224e48(D_0048F048, D_004AD778);
    m_vecAimPos.x = 0.0f;
    m_vecAimPos.y = 0.0f;
    m_vecAimPos.z = 0.0f;
    m_vecAimPos.pad = 0.0f;
    m_nFieldCF0 = 0;
    m_nPlayerFlagsD12 = 0;
    m_nFieldCF4 = 0;
    m_aPlayerFlagBytes[4] = 0;

    struct CPedTaskVtable {
        void* m_aPad00[7];
        void (*m_pAddPed)(void*, CPlayerPed*);
    };
    struct CPedTask {
        CPedTaskVtable* m_pVtable;
    };
    CPedTask* task = static_cast<CPedTask*>(FUN_0023a860(this));
    task->m_pVtable->m_pAddPed(task, this);
    FUN_0022fb98(this);
    FUN_002d66c8(this);
    return this;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022f708);
#endif

extern "C" void FUN_0022fb98(void* ped) {
    u8* p = (u8*)ped;
    FUN_0032aa78(*(u8**)(p + 0xCEC) + 4, ped);
    FUN_003cc4d8(p + 0x7E0, ped);
}

extern "C" void FUN_0022fbd8(void* ped, u32 flags) {
    u8* p = (u8*)ped;
    *(void**)(p + 0x5C) = D_004902A8;
    FUN_003aaeb0(p + 0x900);
    if (*(void**)(p + 0xCEC) != NULL) {
        FUN_00477700(*(void**)(p + 0xCEC), 3);
    }
    *(void**)(p + 0xCEC) = NULL;
    u8* ent = *(u8**)(p + 0xCF8);
    if (ent != NULL) {
        FUN_0018fa50(ent, 1);
        D_004873F0 = 1;
        ent = *(u8**)(p + 0xCF8);
        if (ent != NULL) {
            typedef void (*DtorFn)(void*, s32);
            ((DtorFn)(*(void**)(*(u8**)(ent + 0x5C) + 0x10)))(ent, 3);
        }
        D_004873F0 = 0;
        *(void**)(p + 0xCF8) = NULL;
    }
    FUN_001ee918(ped, 0);
    if (flags & 1) {
        FUN_001eec70(ped);
    }
}

#ifdef NON_MATCHING
void CPlayerPed::SetupPlayerPed(s32 playerIndex, s32 modelIndex) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(D_004E4910);
    CPlayerPed* mem = static_cast<CPlayerPed*>(FUN_001eec40(0xD20));
    CPlayerPed* ped = mem->Construct(modelIndex);
    players[playerIndex].m_pPed = ped;

    CVectorPad savedPos = ped->m_matrix.pos;
    ped->m_matrix.SetRotate(0.0f, 0.0f, 0.0f);
    ped->m_matrix.pos.x = savedPos.x;
    ped->m_matrix.pos.y = savedPos.y;
    ped->m_matrix.pos.z = savedPos.z;

    FUN_0018f8f8(players[playerIndex].m_pPed);
    players[playerIndex].m_pPed->m_nWeaponAccuracy = 100;
    FUN_0022fb98(players[playerIndex].m_pPed);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022fc98);
#endif

extern "C" void FUN_0022fe38(s32 playerIndex) {
    u8* ped = *(u8**)(D_004E4910 + playerIndex * 0x190);
    *(u64*)(ped + 0xCC8) |= 0x80000000000000ULL;
    FUN_0018fa50(*(void**)(D_004E4910 + playerIndex * 0x190), 0);
}

extern "C" void FUN_0022fe88(s32 playerIndex) {
    FUN_0018f8f8(*(void**)(D_004E4910 + playerIndex * 0x190));
    u8* ped = *(u8**)(D_004E4910 + playerIndex * 0x190);
    *(u64*)(ped + 0xCC8) &= ~0x80000000000000ULL;
}

extern "C" void FUN_0022fef0(u8* ped) {
    if (*(void**)(ped + 0xCEC) != NULL) {
        FUN_0032aa78(*(u8**)(ped + 0xCEC) + 4, ped);
    }
}

#ifdef NON_MATCHING
void CPlayerPed::SetInitialState(void) {
    FUN_0022fb98(this);
    m_nDrunkenness = 0;
    m_nPlayerFlagsCC8 &= 0xFFFFFEFFFFFFFFFFULL;
    FUN_001ad600(D_006F44D0 + 0xBD8);
    m_nFadeDrunkenness = 0;
    m_nAdrenalineTime = 0;
    m_bAdrenalineActive = false;
    D_004CD168 = 1.0f;
    FUN_00218478(this, NULL);
    CVector zeroSeekPos = { 0.0f, 0.0f, 0.0f };
    FUN_00218500(this, &zeroSeekPos);
    FUN_002185d0(this, 0);
    CVector zeroFleePos = { 0.0f, 0.0f, 0.0f };
    FUN_00218640(this, &zeroFleePos);
    m_fleeTimer = 0;
    m_objective = 0;
    m_prevObjective = 0;
    m_nPhysicalFlags2 |= 1ULL;
    m_nFlags |= 0x200ULL;
    FUN_001f13d0(this);
    ClearLookFlag();
    m_nPedFlags &= ~0x1000ULL;
    m_nPedFlags0 = (m_nPedFlags0 & ~8ULL) | 0x80000ULL;
    if (m_pFire != NULL) {
        m_pFire->Extinguish();
    }
    FUN_00178750(m_pRwObject);
    SetPedState(1);
    SetMoveState(1);
    FUN_002190c0(this, 0);
    m_fMoveSpeed = 0.0f;
    m_nChosenWeapon = 0;
    m_bPadCC9 = 0;
    m_nPlayerFlagsC74 = 0;
    m_animGroup = 0x1E;
    bIsPedDieAnimPlaying = false;
    SetRealMoveAnim();
    m_bCanBeDamaged = true;
    m_pedStats->m_temper = 50;
    m_fWalkAngle = 0.0f;
    if (m_attachedTo != NULL) {
        m_nFlags |= 0x200ULL;
    }
    m_attachedTo = NULL;
    m_nPlayerFlagsCC8 &= 0xFFF7FFFFFFFFFFFFULL;
    m_nField764 = 0;
    if (m_pAimDummy == NULL) {
        void* mem = FUN_00131380(0x1F0);
        CObject* dummy = static_cast<CObject*>(FUN_00130f40(mem, *(s16*)(D_0048A040 + 0x86), 0));
        m_pAimDummy = dummy;
        dummy->ObjectCreatedBy = 5;
        FUN_0018f8f8(m_pAimDummy);
    }
    CVectorPad zeroPad;
    zeroPad.x = 0.0f;
    zeroPad.y = 0.0f;
    zeroPad.z = 0.0f;
    zeroPad.pad = 0.0f;
    m_vecAimCarPos = zeroPad;

    m_pAimDummy->m_matrix = m_matrix;
    m_pAimDummy->UpdateRW();
    m_pAimDummy->m_nFlags &= ~0x80000ULL;
    m_pAimDummy->m_nFlags &= ~0x200ULL;
    m_pAimDummy->m_nFlags &= ~0x400000000000ULL;
    m_nFlags &= ~0x8000000000000ULL;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0022ff20);
#endif

extern "C" void* FUN_00230328(void) {
    return FUN_002852a8(0);
}

#ifdef NON_MATCHING
void CPlayerPed::UpdatePartnerPed(void) {
    if (m_pPointGunAt != NULL) return;
    if (D_00489F80 == 0) return;
    if (m_nPedState == 0x37) return;
    if (IsInVehicle() != 0) return;
    s32 curWep = GetWeapon()->m_eWeaponType;
    if ((u32)curWep < 32 && ((1U << curWep) & 0x73000U)) return;

    f32 bestDot = 0.0f;
    CPed* bestPed = NULL;
    u16 count = m_nNumNearPeds;
    for (s32 i = 0; i < (s32)count; i++) {
        CPed* nearPed = m_apNearPeds[i];
        f32 dx = nearPed->m_matrix.pos.x - m_matrix.pos.x;
        f32 dy = nearPed->m_matrix.pos.y - m_matrix.pos.y;
        f32 dz = nearPed->m_matrix.pos.z - m_matrix.pos.z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < 2.25f) {
            if (nearPed->m_nPedState != 0x3A) {
                return;
            }
            f32 inv = rsqrtf_ee(d2);
            f32 dot = dx * inv * m_matrix.up.x + dy * inv * m_matrix.up.y + dz * inv * m_matrix.up.z;
            if (bestDot < dot) {
                bestDot = dot;
                bestPed = nearPed;
            }
        }
    }

    CPedHostInfo* host = GetPedHostInfo();
    if (host->m_pTarget == NULL) {
        if (bestPed != NULL) {
            GetPedHostInfo()->SetPartner(this, bestPed, 0);
            bestPed->GetPedHostInfo()->SetPartner(bestPed, this, 0);
        }
    } else {
        CPedHostInfo* host2 = GetPedHostInfo();
        if (host2->m_pTarget->IsPed()) {
            CPedHostInfo* host3 = GetPedHostInfo();
            CPed* partner = static_cast<CPed*>(host3->m_pTarget);
            if (partner->m_nPedState == 0x3A) {
                CPedHostInfo* partnerHost = partner->GetPedHostInfo();
                if (partnerHost->m_pTarget == this) {
                    partner->GetPedHostInfo()->SetPartner(partner, NULL, 0);
                    GetPedHostInfo()->SetPartner(this, NULL, 0);
                }
            }
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00230348);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessControl(void) {
    FUN_002ed8e8(m_pPlayerData->m_aSubB0);
    if (m_nFlags & 0x8000000000000ULL) {
        return;
    }
    if (m_bPadCC9 == 0 || --m_bPadCC9 == 0) {
        m_nPlayerFlagsC74 = 0;
    }
    if (m_nWantedLevel > 0) {
        FUN_00238078(this);
    }
    FUN_00238bb0(this);

    CEntity* ground = m_pCurrentPhysSurface;
    if (ground != NULL && ground->IsVehicle() &&
        static_cast<CVehicle*>(ground)->m_vehType == 1) {
        bTryingToReachDryLand = true;
    } else if (((m_nRandomSeed + CTimer::m_FrameCounter) & 0xF) == 0) {
        CVectorPad pos = m_matrix.pos;
        CEntity* hit = static_cast<CEntity*>(FUN_00197908(7.0f, &pos, 0, 0, 1, 0, 0, 0, 0));
        if (hit != NULL && static_cast<CVehicle*>(hit)->m_vehType == 1) {
            bTryingToReachDryLand = true;
        } else {
            bTryingToReachDryLand = false;
        }
    }

    if (m_nPlayerFlagsCC8 & 0x10000000000ULL) {
        if ((s32)(m_nDrunkenness - 1) < 1) {
            m_nDrunkenness = 0;
            FUN_001ad600(&TheCamera.m_Blur);
            m_nPlayerFlagsCC8 &= ~0x10000000000ULL;
        } else {
            m_nDrunkenness--;
        }
    }
    if (m_nDrunkenness != 0) {
        FUN_001ad5e0((f32)m_nDrunkenness * 0.003921569f, &TheCamera.m_Blur);
    }

    FUN_001f4bf0(this);
    FUN_00239040(this);
    FUN_00230348(this);
    if ((m_nFlags >> 0x11) & 1) {
        return;
    }

    CPad* pad = static_cast<CPad*>(FUN_00230328());
    FUN_003aa760(GetWanted());
    FUN_0036d5e8(this);

    if (GetWeapon()->m_eWeaponType == 0x23) {
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(0x23));
        s32 animId = FUN_00476098(weaponInfo, 0x200000) ? 0x37 : 0xD6;
        CAnimBlendAssociation* animAssoc = static_cast<CAnimBlendAssociation*>(
            FUN_002159a8(this, m_pRwObject, animId));
        f32 spin = m_fGunSpinSpeed;
        if (animAssoc != NULL &&
            animAssoc->m_fCurrentTime - animAssoc->m_fTimeStep < weaponInfo->m_fAnimLoopEnd &&
            m_nPedState == 0x10) {
            if (spin < 0.45f) {
                spin += CTimer::ms_fTimeStep * 0.013f;
                m_fGunSpinSpeed = spin;
                if (spin > 0.45f) {
                    m_fGunSpinSpeed = 0.45f;
                }
            }
            if (FUN_00286148(pad) != 0 && GetWeapon()->m_nAmmoTotal > 0 &&
                weaponInfo->m_fAnimLoopStart <= animAssoc->m_fCurrentTime) {
                FUN_002fa458(0.0f, 1.0f, D_00520D60, m_audioEntityId, 0xBF);
            } else {
                FUN_002fa458(m_fGunSpinSpeed * 2.2222223f, 1.0f, D_00520D60,
                             m_audioEntityId, 0xC0);
            }
        } else if (spin > 0.0f) {
            if (spin >= 0.45f) {
                FUN_002fa458(0.0f, 1.0f, D_00520D60, m_audioEntityId, 0xC1);
            }
            f32 newSpin = m_fGunSpinSpeed - CTimer::ms_fTimeStep * 0.003f;
            m_fGunSpinSpeed = newSpin;
            if (newSpin < 0.0f) {
                m_fGunSpinSpeed = 0.0f;
            }
        }
    }

    if (GetWeapon()->m_eWeaponType == 0xB &&
        m_nPedState != 0x10 &&
        FUN_00219d50(this) == 0) {
        CPedHostInfo* hostInfo = GetPedHostInfo();
        s32 pType = hostInfo->GetAnimGroupId();
        u8* typeInfo = FUN_00120d50(*(u8**)(D_00481960 + 8) + pType * 0x40, this);
        if ((f32)typeInfo[0x14] > 0.0f) {
            bool playedTargetSound = false;
            CPedHostInfo* info1 = GetPedHostInfo();
            if (info1->m_pTarget != NULL) {
                CPedHostInfo* info2 = GetPedHostInfo();
                CPedHostInfo* info3 = GetPedHostInfo();
                if (FUN_00125520(info2, info3->m_pTarget) != 0) {
                    FUN_002fa458(0.0f, 1.0f, D_00520D60, m_audioEntityId, 0x36);
                    playedTargetSound = true;
                }
            }
            if (!playedTargetSound) {
                FUN_002fa458(0.0f, 1.0f, D_00520D60, m_audioEntityId, 0x35);
            }
        } else {
            FUN_002fa458(0.0f, 1.0f, D_00520D60, m_audioEntityId, 0x34);
        }
    }

    if (FUN_00219d50(this) == 0 || m_pMyVehicle == NULL || m_pMyVehicle->m_vehType != 8) {
        s32 moveState = m_nMoveState;
        if (moveState == 4) {
            RestoreSprintEnergy(0.3f);
        } else if (moveState != 5) {
            RestoreSprintEnergy(1.0f);
        }
    }

    s32 state = m_nPedState;
    if (state == 0x3A) {
        FUN_0023a320(this, 0);
        return;
    }
    if (state == 0x39) {
        FUN_0023a320(this, 0);
        if (m_nDeathTime + 4000U < CTimer::m_snTimeInMilliseconds) {
            FUN_0020a818(this);
        }
        return;
    }
    if (state == 0x37 && m_objective != 0x10) {
        CVehicle* vehicle = m_pMyVehicle;
        if (vehicle == NULL) {
            return;
        }
        if (vehicle->m_vehType != 0 && vehicle->m_vehType != 4) {
            return;
        }
        if (static_cast<CAutomobile*>(vehicle)->m_damageManager.GetDoorStatus(2) != 2) {
            return;
        }
        CAnimBlendAssociation* animAssoc = static_cast<CAnimBlendAssociation*>(
            FUN_002159a8(this, m_pRwObject, 0x4B));
        if (!(m_pMyVehicle->m_nDoorOpenFlags & 1)) {
            if (animAssoc == NULL) {
                animAssoc = static_cast<CAnimBlendAssociation*>(
                    FUN_002159a8(this, m_pRwObject, 0x4C));
            }
            if (animAssoc == NULL) {
                if (pad == NULL ||
                    (FUN_002861d0(pad) == 0.0f && FUN_002852c0(pad) == 0.0f &&
                     FUN_00286030(pad) == 0.0f)) {
                    CVehicle* v = m_pMyVehicle;
                    v->m_nDoorOpenFlags |= 1;
                    s32 doorAnimId = v->m_bLowVehicle ? 0x4C : 0x4B;
                    CAnimBlendAssociation* doorAnim = static_cast<CAnimBlendAssociation*>(
                        FUN_00215928(this, m_pRwObject, 0, doorAnimId));
                    FUN_0018ece8(doorAnim, (void*)FUN_0030a628, this);
                }
                return;
            }
        }
        if (animAssoc == NULL) {
            return;
        }
        CVehicle* v = m_pMyVehicle;
        if (v != NULL && !static_cast<tHandlingData*>(v->m_pHandlingData)->m_bNoDoors) {
            typedef void (*ProcessOpenDoorFn)(CVehicle*, f32, s32, s32);
            ((ProcessOpenDoorFn)((void**)v->m_vtable)[0x8C / 4])(
                v, animAssoc->m_fCurrentTime, 10, 0x4B);
        }
        return;
    }

    if (m_objective == 0) {
        FUN_001ef918(this, 1);
    }
    FUN_00237a00(this);
    if (m_nPedFlags0 & 0x2000ULL) {
        FUN_00237ab8(this, pad);
    }

    if (pad != NULL && FUN_00286180(pad) != 0) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        if (FUN_0037c568(&TheCamera) == 0 && !m_bIsInWater) {
            if ((u32)(weaponType - 0x1E) < 2) {
                FUN_002fa808(D_00520D60, 0x3B, 0);
            } else if (weaponType == 0x20) {
                FUN_002fa808(D_00520D60, 0x3C, 0);
            }
        }
    }

    switch (m_nPedState) {
    case 0:
    case 1:
    case 8:
    case 9:
    case 0x10:
    case 0x11:
    case 0x16:
    case 0x24:
    case 0x32:
    case 0x33:
        if (!(m_nPlayerFlagsCC8 & 0x8000000000000ULL) && m_nPedState == 0x33) {
            s32 weaponType = GetWeapon()->m_eWeaponType;
            if ((weaponType == 0x18 || weaponType == 0x19 ||
                 weaponType == 0x1A || weaponType == 0x1B) &&
                (m_nPedFlags2 & 8)) {
                FUN_00219340(this, 0x32);
                FUN_002394d8(this);
                m_nPlayerFlagsCC8 &= ~0x10000000000000ULL;
            }
        }
        if ((m_nPlayerFlagsCC8 & 0x18000000000000ULL) == 0x18000000000000ULL) {
            CVector pos;
            FUN_00239888(&pos, this);
            FUN_00472688(pos.x, pos.y, pos.z, m_pAimDummy);
            m_nPlayerFlagsCC8 &= ~0x10000000000000ULL;
        }
        if (m_attachedTo == NULL || (m_nPlayerFlagsCC8 & 0x20000000000000ULL)) {
            if (FUN_0037c568(&TheCamera) != 0) {
                if (pad != NULL) PlayerControlSniper(pad);
            } else if (FUN_002a2e30(&TheCamera.Cams[0]) != 0) {
                if (pad != NULL) PlayerControl1stPersonRunAround(pad);
            } else if (m_nPedState == 0x11) {
                if (pad != NULL) {
                    CPedHostInfo* hostInfo = GetPedHostInfo();
                    if (FUN_0023ad18(this) == 0 && !((hostInfo->m_nFlags >> 10) & 1)) {
                        PlayerControlZelda(pad);
                    } else {
                        PlayerControlFighter(pad);
                    }
                }
            } else {
                s32 st = m_nPedState;
                if ((m_nPlayerFlagsCC8 & 0x8000000000000ULL) &&
                    (st == 0x16 || st == 0x10 || st == 0x33 || st == 0x32 ||
                     (st == 1 && (m_nPlayerFlagsCC8 & 0x20000000000000ULL) &&
                      m_attachedTo != NULL &&
                      (GetWeapon()->m_eWeaponState == 2 || GetWeapon()->m_eWeaponState == 0)))) {
                    if (pad != NULL) UpdateFreeAimDummy(pad);
                } else {
                    if (pad != NULL && st != 0x33) PlayerControlZelda(pad);
                }
            }
        }
        if (m_nPedState != 0x32) {
            if (FUN_001fd9e0(this) == 0) break;
            if (m_nPedState == 0x24) goto after_switch;
        }
        if (pad != NULL) {
            ProcessPlayerWeapon(pad);
            goto after_switch;
        }
        goto after_fire;

    case 6:
    case 0xB:
        goto handle_jump_fall;
    case 7: {
        FUN_00218990(this);
        CEntity* seekTarget = static_cast<CEntity*>(FUN_00218990(this));
        FUN_00218500(this, &seekTarget->m_matrix.pos);
    }
    handle_jump_fall: {
        s32 moveState = m_nMoveState;
        if (moveState == 4) {
            m_fMoveSpeed = 1.8f;
        } else if (moveState == 2 || moveState == 6) {
            m_fMoveSpeed = 1.0f;
        } else if (moveState == 5) {
            m_fMoveSpeed = 2.5f;
        } else {
            m_fMoveSpeed = 0.0f;
        }
        SetRealMoveAnim();
        if (FUN_00204c40(this) != 0) {
            FUN_00392f10(this);
            FUN_001ef918(this, 1);
        }
    }
        goto after_switch;

    case 0xC:
        if ((u32)(GetWeapon()->m_eWeaponType - 0x1E) < 2) {
            if (pad != NULL) PlayerControlSniper(pad);
        } else {
            if (pad != NULL) PlayerControlM16(pad);
        }
        if (FUN_001fd9e0(this) != 0) {
            if (pad != NULL) {
                ProcessPlayerWeapon(pad);
                goto after_switch;
            }
            goto after_fire;
        }
        break;

    case 0x18:
    case 0x19: {
        CVectorPad t1, t2;
        FUN_002189e0(&t1, this);
        f32 dx = t1.x - m_matrix.pos.x;
        FUN_002189e0(&t2, this);
        f32 dy = t2.y - m_matrix.pos.y;
        if (!(m_nPedFlags0 & 0x20000010000ULL)) {
            f32 dist = CVectorSqrt(dx * dx + dy * dy);
            m_fMoveSpeed = dist + dist;
            if (m_fMoveSpeed > 2.0f) {
                m_fMoveSpeed = 2.0f;
            }
        } else {
            m_fMoveSpeed = 0.0f;
        }
        if (pad != NULL && pad->DisablePlayerControls == 0) {
            bool pressed = false;
            if (FUN_002864a8(pad) != 0) {
                pressed = true;
            } else {
                bool lr = false;
                if (FUN_004776f0() == 0) {
                    lr = (pad->NewState.LeftStickX != 0 && pad->OldState.LeftStickX == 0);
                } else {
                    lr = (pad->NewState.DPadUp != 0 && pad->OldState.DPadUp == 0) ||
                         (pad->NewState.DPadDown != 0 && pad->OldState.DPadDown == 0);
                }
                bool ud = false;
                if (FUN_004776f0() == 0) {
                    ud = (pad->NewState.LeftStickY != 0 && pad->OldState.LeftStickY == 0);
                } else {
                    ud = (pad->NewState.DPadLeft != 0 && pad->OldState.DPadLeft == 0) ||
                         (pad->NewState.DPadRight != 0 && pad->OldState.DPadRight == 0);
                }
                if (lr || ud) {
                    pressed = true;
                }
            }
            if (pressed) {
                FUN_00392f10(this);
                if (m_objective == 0x11 || m_objective == 0x12) {
                    FUN_003bc8f8(this);
                }
            }
        }
        FUN_00233920(this, pad);
        SetRealMoveAnim();
    }
        goto after_switch;

    case 0x2B:
        if (pad != NULL) PlayerControlZelda(pad);
        if (bIsInTheAir) {
            CAnimBlendAssociation* animAssoc = static_cast<CAnimBlendAssociation*>(
                FUN_002159a8(this, m_pRwObject, 0x88));
            if (animAssoc != NULL &&
                animAssoc->m_pHierarchy->m_fTotalTime <= animAssoc->m_fCurrentTime) {
                FUN_00215868(1.0f, this, m_pRwObject, 0, 0x8C);
            }
        }
        if (!(m_nPedFlags0 & 0x2000ULL)) return;
        break;

    case 0x2C:
        if (pad != NULL) {
            PlayerControlZelda(pad);
            goto after_switch;
        }
        goto after_fire;

    case 0x2D:
    case 0x2E:
    case 0x34:
    case 0x35:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
        FUN_0023a320(this, 0);
        goto after_switch;

    case 0x41:
        if (m_nLastPedState == 0x3C && FUN_00219438(this) != 0) {
            FUN_00301500(this);
        }
    default:
        break;
    }

after_switch:
    if (pad != NULL && (FUN_001fda78(this) != 0 || m_nPedState == 0x32) &&
        m_nPedState != 0x24) {
        FUN_00237048(this, pad);
        FUN_002ce018(GetWeapon(), m_audioEntityId, this);
    }

after_fire:
    FUN_00237818(this);
    if (pad != NULL) {
        CCam* cam = &TheCamera.Cams[TheCamera.ActiveCam];
        if (cam->Mode == 4 && cam->DirectionWasLooking == 0) {
            m_lookTimer = 0;
            f32 ang = (-cam->Front.x == 0.0f && cam->Front.y == 0.0f)
                ? 0.0f
                : FUN_0044a648(-cam->Front.x, cam->Front.y);
            f32 targetRot = FUN_00369178(ang);
            s32 state = m_nPedState;
            f32 diff = targetRot - m_fRotationCur;
            if (diff < 0.0f) diff = -diff;
            if (state == 0x10 || state == 0x11 || state == 0x3D || state == 0x3F) {
                FUN_001f0e48(this);
            } else if (diff > 0.5235988f && diff < 5.759587f) {
                if (diff > 2.617994f && diff < 3.6651917f) {
                    f32 r1 = FUN_00369178(m_fRotationCur - 2.617994f);
                    f32 r2 = FUN_00369178(m_fRotationCur + 2.617994f);
                    f32 aim = m_fLookDirection;
                    f32 d1 = r1 - aim;
                    if (d1 < 0.0f) d1 = -d1;
                    f32 d2 = r2 - aim;
                    if (d2 < 0.0f) d2 = -d2;
                    targetRot = (aim == 999999.0f || d1 < d2) ? r1 : r2;
                }
                FUN_001f0cb0(targetRot, this, 1, 0, 0);
                s32 steps = FUN_0030c984(CTimer::ms_fTimeStep * 20.0f);
                FUN_00203a70(this, FUN_0030c984((f32)steps * 5.0f));
            } else {
                FUN_001f0e48(this);
            }
        }
    }

    if (m_nMoveState == 5 && (m_nPedFlags0 & 0x10)) {
        FUN_001f0e48(this);
        FUN_00203a70(this, 0xFA);
    }

    f32 vx = m_vecFrictionMoveSpeed.x;
    f32 vy = m_vecFrictionMoveSpeed.y;
    if (CVectorSqrt(vx * vx + vy * vy) < 0.1f) {
        if (m_nSpeedTimer == 0) {
            m_nSpeedTimer = CTimer::m_snTimeInMilliseconds + 500;
        } else if (m_nSpeedTimer < CTimer::m_snTimeInMilliseconds) {
            m_nPlayerFlagsCC8 |= 0x40000000000ULL;
        }
    } else {
        m_nSpeedTimer = 0;
        m_nPlayerFlagsCC8 &= ~0x40000000000ULL;
    }

    if (D_00486F78 != 0 && this == static_cast<CPed*>(FUN_0024a430())) {
        if (FUN_002864a8(FUN_002852a8(0)) == 0) {
            D_00486F78 = 0;
        }
    }

    s32 curState = m_nPedState;
    if (curState == 0xC || GetWeapon()->m_eWeaponState == 1 || curState == 0x10) {
        m_nPadDownPressedInMilliseconds = CTimer::m_snTimeInMilliseconds;
    }
    if (!(m_nFlags & 0x80000ULL)) {
        FUN_003c3250(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00230640);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPlayerPed::ReApplyMoveAnims(void) {
    s32 anims[6];
    for (s32 i = 0; i < 6; i++) {
        anims[i] = D_004AD898[i];
    }
    for (s32 i = 0; i < 6; i++) {
        CAnimBlendAssociation* curMoveAssoc = static_cast<CAnimBlendAssociation*>(
            FUN_002159a8(this, m_pRwObject, anims[i]));
        if (curMoveAssoc != NULL && (m_animGroup != 0 || anims[i] != 0x2C)) {
            if (D_0048F048 == NULL) {
                FUN_0046fe00();
            }
            CAnimBlendAssociation* defAssoc = static_cast<CAnimBlendAssociation*>(
                FUN_00224f98(D_0048F048, m_animGroup, anims[i]));
            const char* s1 = curMoveAssoc->m_pHierarchy->m_szName;
            const char* s2 = defAssoc->m_pHierarchy->m_szName;
            bool diff = false;
            while (*s1 != '\0') {
                if (*s1 != *s2) {
                    diff = true;
                    break;
                }
                s1++;
                s2++;
            }
            if (!diff && *s2 != '\0') diff = true;
            if (diff) {
                CAnimBlendAssociation* newMoveAssoc = static_cast<CAnimBlendAssociation*>(
                    FUN_00215928(this, m_pRwObject, m_animGroup, anims[i]));
                newMoveAssoc->m_fBlendDelta = curMoveAssoc->m_fBlendDelta;
                newMoveAssoc->m_fBlendAmount = curMoveAssoc->m_fBlendAmount;
                curMoveAssoc->m_fBlendDelta = -1000.0f;
                curMoveAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00231a80);
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetRealMoveAnim(void) {
    if (FUN_0023ae08(this) != 0) {
        return;
    }
    if (m_nPedFlags & 0x3800000000000000ULL) {
        m_fMoveSpeed = 0.0f;
        m_nMoveSpeedZeroTimer--;
    }

    u32 bSprintNotFinished = 0;
    CAnimBlendAssociation* walkAssoc = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 2));
    CAnimBlendAssociation* runAssoc = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 4));
    CAnimBlendAssociation* sprintAssoc = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 5));
    CAnimBlendAssociation* runStopAssoc = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 7));
    CAnimBlendAssociation* idleAssoc = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 6));
    if (runStopAssoc != NULL) {
        bSprintNotFinished = (runStopAssoc->m_nFlags & ASSOC_RUNNING) ^ 1;
    }
    if (idleAssoc == NULL) {
        idleAssoc = static_cast<CAnimBlendAssociation*>(
            FUN_002159a8(this, m_pRwObject, 0x2C));
    }
    CAnimBlendAssociation* startWalkL = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 8));
    CAnimBlendAssociation* startWalkR = static_cast<CAnimBlendAssociation*>(
        FUN_002159a8(this, m_pRwObject, 9));

    if (bResetWalkAnims) {
        if (walkAssoc != NULL) FUN_0018eb70(0.0f, walkAssoc);
        if (runAssoc != NULL) FUN_0018eb70(0.0f, runAssoc);
        if (sprintAssoc != NULL) FUN_0018eb70(0.0f, sprintAssoc);
        bResetWalkAnims = false;
    }

    if (idleAssoc == NULL) {
        idleAssoc = static_cast<CAnimBlendAssociation*>(
            FUN_002159a8(this, m_pRwObject, 0xC));
        if (idleAssoc == NULL) {
            idleAssoc = static_cast<CAnimBlendAssociation*>(
                FUN_002159a8(this, m_pRwObject, 0xD9));
        }
    }

    s32 bMove = 0;
    if ((startWalkL == NULL || !(startWalkL->m_nFlags & ASSOC_RUNNING)) &&
        (startWalkR == NULL || !(startWalkR->m_nFlags & ASSOC_RUNNING))) {
        if ((startWalkL == NULL || startWalkL->m_fBlendDelta < 0.0f) &&
            (startWalkR == NULL || startWalkR->m_fBlendDelta < 0.0f)) {
            if (m_fMoveSpeed == 0.0f) {
                if (sprintAssoc == NULL) {
                    f32 stamina = m_fBreath;
                    if (idleAssoc == NULL) {
                        bool bTired = false;
                        if (stamina < 0.0f && !bIsAimingGun) {
                            CVectorPad pos = m_matrix.pos;
                            if (FUN_00197908(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                                !m_bIsInWater) {
                                bTired = (m_nPedState != 0x11);
                            }
                        }
                        if (bTired) {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                FUN_00215868(4.0f, this, m_pRwObject, 0, 0xC));
                        } else {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                FUN_00215868(4.0f, this, m_pRwObject, m_animGroup, 6));
                        }
                        m_nWaitTimer = CTimer::m_snTimeInMilliseconds +
                            static_cast<s32>((FUN_00443bc8(FUN_00408058(), 0x5DC) << 1) >> 32) + 0x9C4;
                        stamina = m_fBreath;
                    }
                    if (stamina > 0.0f || bIsAimingGun) {
                        if (idleAssoc->m_nAnimId == 0xC) {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                FUN_00215868(4.0f, this, m_pRwObject, m_animGroup, 6));
                            goto after_idle;
                        }
                    }
                    if (m_nPedState != 0x11) {
                        bool bTired = false;
                        if (stamina < 0.0f && !bIsAimingGun && idleAssoc->m_nAnimId != 0xC) {
                            CVectorPad pos = m_matrix.pos;
                            if (FUN_00197908(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                                !m_bIsInWater) {
                                bTired = true;
                            }
                        }
                        if (bTired) {
                            idleAssoc = static_cast<CAnimBlendAssociation*>(
                                FUN_00215868(4.0f, this, m_pRwObject, 0, 0xC));
                        } else {
                            s16 expectedId = m_bIsInWater ? 0xFA : 6;
                            if (idleAssoc->m_nAnimId != expectedId ||
                                (m_nPedState == 0x11 && idleAssoc->m_nAnimId != 0x2C)) {
                                idleAssoc = static_cast<CAnimBlendAssociation*>(
                                    FUN_00215868(4.0f, this, m_pRwObject, m_animGroup, 6));
                            }
                        }
                    }
                after_idle:
                    FUN_001ef918(this, 1);
                    if (runStopAssoc != NULL && runStopAssoc->m_fBlendDelta == 0.0f &&
                        runStopAssoc->m_fBlendAmount == 1.0f &&
                        idleAssoc != NULL && idleAssoc->m_fBlendAmount == 0.0f &&
                        idleAssoc->m_fBlendDelta == 0.0f) {
                        bMove = 1;
                    }
                } else {
                    bMove = 1;
                }
            } else {
                bMove = 1;
            }
        } else {
            if (startWalkL != NULL) {
                startWalkL->m_nFlags |= ASSOC_DELETEFADEDOUT;
                startWalkL->m_fBlendAmount = 1.0f;
                startWalkL->m_fBlendDelta = -8.0f;
            } else if (startWalkR != NULL) {
                startWalkR->m_nFlags |= ASSOC_DELETEFADEDOUT;
                startWalkR->m_fBlendAmount = 1.0f;
                startWalkR->m_fBlendDelta = -8.0f;
            }
            FUN_00210720(this);
            if (idleAssoc == NULL) {
                bool bTired = false;
                if (m_fBreath < 0.0f && !bIsAimingGun) {
                    CVectorPad pos = m_matrix.pos;
                    if (FUN_00197908(0.5f, &pos, 0, 1, 0, 0, 0, 0, 0) == NULL &&
                        !m_bIsInWater) {
                        bTired = true;
                    }
                }
                if (bTired) {
                    idleAssoc = static_cast<CAnimBlendAssociation*>(
                        FUN_00215868(8.0f, this, m_pRwObject, 0, 0xC));
                } else {
                    idleAssoc = static_cast<CAnimBlendAssociation*>(
                        FUN_00215868(8.0f, this, m_pRwObject, m_animGroup, 6));
                }
                m_nWaitTimer = CTimer::m_snTimeInMilliseconds +
                    static_cast<s32>((FUN_00443bc8(FUN_00408058(), 0x5DC) << 1) >> 32) + 0x9C4;
            }
            idleAssoc->m_fBlendAmount = 0.0f;
            idleAssoc->m_fBlendDelta = 8.0f;
        }
    }

    if (bMove != 0) {
        if (idleAssoc != NULL) {
            if (runStopAssoc == NULL) {
                runStopAssoc = static_cast<CAnimBlendAssociation*>(
                    FUN_00215928(this, m_pRwObject, m_animGroup, 7));
            } else {
                runStopAssoc->m_fBlendDelta = 0.0f;
                runStopAssoc->m_fBlendAmount = 1.0f;
            }
            if (walkAssoc != NULL) FUN_0018eb70(0.0f, walkAssoc);
            if (runAssoc != NULL) FUN_0018eb70(0.0f, runAssoc);
            FUN_0018ed00(idleAssoc);
            CAnimBlendAssociation* tired = static_cast<CAnimBlendAssociation*>(
                FUN_002159a8(this, m_pRwObject, 0xC));
            if (tired != NULL ||
                (tired = static_cast<CAnimBlendAssociation*>(
                    FUN_002159a8(this, m_pRwObject, 0xD9))) != NULL) {
                FUN_0018ed00(tired);
            }
            if (sprintAssoc != NULL) {
                FUN_0018e610(sprintAssoc, 3);
                sprintAssoc = NULL;
            }
            FUN_001ef918(this, 2);
        }
        if (startWalkL != NULL) {
            FUN_0018e610(startWalkL, 3);
            FUN_00210720(this);
        }
        if (startWalkR != NULL) {
            FUN_0018e610(startWalkR, 3);
            FUN_00210720(this);
        }
        if (walkAssoc == NULL) {
            walkAssoc = static_cast<CAnimBlendAssociation*>(
                FUN_00215928(this, m_pRwObject, m_animGroup, 2));
            walkAssoc->m_fBlendAmount = 0.0f;
        }
        if (runAssoc == NULL) {
            runAssoc = static_cast<CAnimBlendAssociation*>(
                FUN_00215928(this, m_pRwObject, m_animGroup, 4));
            runAssoc->m_fBlendAmount = 0.0f;
        }
        if (bSprintNotFinished == 0) {
            if (runStopAssoc != NULL) {
                FUN_0018e610(runStopAssoc, 3);
            }
            runStopAssoc = NULL;
            walkAssoc->m_nFlags |= ASSOC_RUNNING;
            runAssoc->m_nFlags |= ASSOC_RUNNING;
        }
        if (m_nMoveState == 5) {
            if (m_fBreath < 0.0f &&
                (m_fBreath <= -100.0f || sprintAssoc == NULL || sprintAssoc->m_fBlendDelta < 0.0f)) {
                FUN_001ef918(this, 1);
            }
            if (runStopAssoc != NULL) {
                FUN_001ef918(this, 1);
            }
        }
        if (sprintAssoc != NULL) {
            if (m_nMoveState == 5 && m_fMoveSpeed >= 0.4f) {
                goto handle_run_stop;
            }
            f32 blend = sprintAssoc->m_fBlendAmount;
            if (blend == 0.0f) {
                sprintAssoc->m_fBlendDelta = -1000.0f;
                sprintAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
            } else {
                if (sprintAssoc->m_fBlendDelta < 0.0f && blend < 0.8f) {
                    if (m_fMoveSpeed < 1.0f) {
                        sprintAssoc->m_fBlendDelta = -8.0f;
                        runAssoc->m_fBlendDelta = 8.0f;
                    }
                    goto after_anim_update;
                }
                if (m_fMoveSpeed < 0.4f) {
                    s32 stopId;
                    if (sprintAssoc->GetProgress() < 0.5f) {
                        stopId = 8;
                    } else {
                        stopId = 9;
                    }
                    CAnimBlendAssociation* stopAssoc = static_cast<CAnimBlendAssociation*>(
                        FUN_00215928(this, m_pRwObject, 0, stopId));
                    stopAssoc->m_fBlendAmount = 1.0f;
                    FUN_0018ecd0(stopAssoc, (void*)RestoreHeadingRateCB, this);
                    m_headingRate = 0.0f;
                    sprintAssoc->m_fBlendDelta = -1000.0f;
                    sprintAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    walkAssoc->m_nFlags &= ~ASSOC_RUNNING;
                    runAssoc->m_nFlags &= ~ASSOC_RUNNING;
                    walkAssoc->m_fBlendAmount = 0.0f;
                    runAssoc->m_fBlendAmount = 0.0f;
                    walkAssoc->m_fBlendDelta = 0.0f;
                    runAssoc->m_fBlendDelta = 0.0f;
                } else if (sprintAssoc->m_fBlendDelta >= 0.0f) {
                    sprintAssoc->m_nFlags |= ASSOC_DELETEFADEDOUT;
                    sprintAssoc->m_fBlendDelta = -1.0f;
                    runAssoc->m_fBlendDelta = 1.0f;
                }
            }
        } else {
        handle_run_stop:
            if (runStopAssoc == NULL) {
                if (m_nMoveState == 5) {
                    if (sprintAssoc == NULL) {
                        walkAssoc->m_fBlendAmount = 0.0f;
                        runAssoc->m_fBlendAmount = 1.0f;
                        sprintAssoc = static_cast<CAnimBlendAssociation*>(
                            FUN_00215868(2.0f, this, m_pRwObject, m_animGroup, 5));
                    } else if (sprintAssoc->m_fBlendDelta < 0.0f) {
                        sprintAssoc->m_fBlendDelta = 2.0f;
                        runAssoc->m_fBlendDelta = -2.0f;
                    }
                    UseSprintEnergy();
                    goto after_anim_update;
                }
                f32 speed = m_fMoveSpeed;
                s32 moveState;
                if (speed < 1.0f) {
                    walkAssoc->m_fBlendAmount = 1.0f;
                    runAssoc->m_fBlendAmount = 0.0f;
                    moveState = 2;
                } else if (speed >= 2.0f) {
                    walkAssoc->m_fBlendAmount = 0.0f;
                    runAssoc->m_fBlendAmount = 1.0f;
                    walkAssoc->m_fBlendDelta = 0.0f;
                    runAssoc->m_fBlendDelta = 0.0f;
                    FUN_001ef918(this, 4);
                    goto after_anim_update;
                } else {
                    walkAssoc->m_fBlendAmount = 2.0f - speed;
                    runAssoc->m_fBlendAmount = speed - 1.0f;
                    moveState = 4;
                }
                walkAssoc->m_fBlendDelta = 0.0f;
                runAssoc->m_fBlendDelta = 0.0f;
                FUN_001ef918(this, moveState);
            } else {
                walkAssoc->m_nFlags &= ~ASSOC_RUNNING;
                runAssoc->m_nFlags &= ~ASSOC_RUNNING;
                walkAssoc->m_fBlendAmount = 0.0f;
                runAssoc->m_fBlendAmount = 0.0f;
            }
        }
    }

after_anim_update:
    if (!m_bAdrenalineActive) {
        if (sprintAssoc != NULL) {
            if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FIXED) {
                sprintAssoc->m_fSpeed = 0.7f;
            } else {
                sprintAssoc->m_fSpeed = 1.0f;
            }
        }
    } else if (m_nAdrenalineTime < CTimer::m_snTimeInMilliseconds) {
        m_bAdrenalineActive = false;
        CTimer::ms_fTimeScale = 1.0f;
        if (runStopAssoc != NULL) runStopAssoc->m_fSpeed = 1.0f;
        if (walkAssoc != NULL) walkAssoc->m_fSpeed = 1.0f;
        if (runAssoc != NULL) runAssoc->m_fSpeed = 1.0f;
        if (sprintAssoc != NULL) sprintAssoc->m_fSpeed = 1.0f;
    } else {
        CTimer::ms_fTimeScale = 0.33333334f;
        if (runStopAssoc != NULL) runStopAssoc->m_fSpeed = 2.0f;
        if (walkAssoc != NULL) walkAssoc->m_fSpeed = 2.0f;
        if (runAssoc != NULL) runAssoc->m_fSpeed = 2.0f;
        if (sprintAssoc != NULL) sprintAssoc->m_fSpeed = 2.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00231c20);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UseSprintEnergy(void) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(D_004E4910);
    if (m_fBreath > -100.0f) {
        if (players[D_004CD128].m_bInfiniteSprint == 0 && !m_bAdrenalineActive) {
            m_fBreath -= CTimer::ms_fTimeStep * 0.5f;
            m_fStaminaProgress += CTimer::ms_fTimeStep * 0.5f;
        }
    }
    if (m_fStaminaProgress >= 500.0f) {
        m_fStaminaProgress = 0.0f;
        if (m_fMaxBreath < 2000.0f) {
            m_fMaxBreath += 10.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232a40);
#endif

#ifdef NON_MATCHING
void CPlayerPed::RestoreSprintEnergy(f32 restoreSpeed) {
    if (D_00481CD8 != 0) {
        restoreSpeed = restoreSpeed / ((f32)D_00481CD8 * 5.0f);
    }
    if (m_fBreath < m_fMaxBreath) {
        m_fBreath += restoreSpeed * CTimer::ms_fTimeStep * 0.5f;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232b28);
#endif

#ifdef NON_MATCHING
f32 CPlayerPed::DoWeaponSmoothSpray(void) {
    if (m_nPedState == 0x10 && m_pPointGunAt == NULL) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(weaponType));
        switch (weaponType) {
        case 3:
        case 4:
        case 6:
            if ((FUN_00476098(weaponInfo, 0x2000) ? 0xD7 : (FUN_00476098(weaponInfo, 0x80000) ? 0xDA : 0)) != 0 &&
                FUN_002159a8(this, m_pRwObject,
                    FUN_00476098(weaponInfo, 0x2000) ? 0xD7 : (FUN_00476098(weaponInfo, 0x80000) ? 0xDA : 0)) != NULL) {
                return 0.01785f;
            }
            return -1.0f;
        case 0xB:
            if ((FUN_00476098(weaponInfo, 0x100000) ? 0xD8 : 0) != 0 &&
                FUN_002159a8(this, m_pRwObject,
                    FUN_00476098(weaponInfo, 0x100000) ? 0xD8 : 0) != NULL) {
                return 0.02454369f;
            }
            if ((FUN_00476098(weaponInfo, 0x2000) ? 0xD7 : (FUN_00476098(weaponInfo, 0x80000) ? 0xDA : 0)) != 0 &&
                FUN_002159a8(this, m_pRwObject,
                    FUN_00476098(weaponInfo, 0x2000) ? 0xD7 : (FUN_00476098(weaponInfo, 0x80000) ? 0xDA : 0)) != NULL) {
                return 0.01785f;
            }
            return 0.03926991f;
        case 0x21:
            return 0.03926991f;
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x19:
        case 0x1B:
        case 0x1C:
        case 0x1D:
            return 0.02805f;
        case 0x22:
        case 0x23:
        case 0x25:
            return 0.01785f;
        default:
            return -1.0f;
        }
    }
    if (bIsDucking) {
        return 0.02805f;
    }
    return -1.0f;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232b90);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlZelda(CPad* pad) {
    bool bSmoothSprayWithoutMove = false;
    f32 smoothSprayRate = DoWeaponSmoothSpray();
    f32 camOrientation = D_006F4CB8;
    f32 leftRight = (f32)FUN_00285690(pad);
    f32 upDown = (f32)FUN_002857e8(pad);

    if (FUN_0023a538(this) != 0) {
        leftRight = 0.0f;
        upDown = 0.0f;
    }

    f32 padMove;
    if (smoothSprayRate > 0.0f && upDown > 0.0f) {
        padMove = 0.0f;
        bSmoothSprayWithoutMove = true;
    } else {
        padMove = CVectorSqrt(leftRight * leftRight + upDown * upDown) * 0.016666668f;
    }

    if (padMove > 0.0f || bSmoothSprayWithoutMove) {
        if (m_nPedFlags & 0x4000000000000ULL) {
            m_nPedFlags &= ~0x4000000000000ULL;
            return;
        }
        f32 padHeading = FUN_0044a648(-leftRight, -upDown);
        f32 neededTurn = FUN_00369178(padHeading - camOrientation);
        if (smoothSprayRate > 0.0f) {
            m_fRotationDest = m_fRotationCur - leftRight * smoothSprayRate * 0.0078125f * CTimer::ms_fTimeStep;
        } else {
            m_fRotationDest = neededTurn;
        }
        f32 maxAcc = CTimer::ms_fTimeStep * 0.07f;
        if (maxAcc < padMove - m_fMoveSpeed) {
            m_fMoveSpeed += maxAcc;
        } else {
            m_fMoveSpeed = padMove;
        }
    } else {
        m_fMoveSpeed = 0.0f;
    }

    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        if (!bIsInTheAir) {
            if (bIsLanding) {
                m_fMoveSpeed = 0.0f;
            }
        } else if (m_bFlag9 && !bHitSteepSlope &&
                   (!bHitSomethingLastFrame || DamageNormal().z > 0.6f) &&
                   m_fDistanceTravelled < CTimer::ms_fTimeStep * 0.02f) {
            CVectorPad& speed = m_vecFrictionMoveSpeed;
            if (speed.x * speed.x + speed.y * speed.y + speed.z * speed.z < 0.010000001f) {
                f32 s = FUN_0044a2d0(m_fRotationCur * 0.9999956f);
                f32 c = FUN_0044a0e0(m_fRotationCur * 0.9999956f);
                ApplyMoveForce(-s * 3.0f, c * 3.0f, 0.05f);
            }
        }
    }

    if (m_nPedState == 0x24) {
        SetRealMoveAnim();
    } else {
        FUN_00233920(this, pad);
        if (FUN_0023ad18(this) == 0 && FUN_00123578(D_00481960, this) != 0) {
            SetRealMoveAnim();
        }
        ProcessJumpOrEvade(pad);
        f32 minVx = (-2100.0f - m_matrix.pos.x) * 0.01f;
        f32 maxVx = (1550.0f - m_matrix.pos.x) * 0.01f;
        f32 minVy = (-1900.0f - m_matrix.pos.y) * 0.01f;
        f32 maxVy = (1900.0f - m_matrix.pos.y) * 0.01f;
        f32 vx = m_vecFrictionMoveSpeed.x;
        f32 vy = m_vecFrictionMoveSpeed.y;
        if (vx > maxVx) vx = maxVx;
        if (vx < minVx) vx = minVx;
        if (vy > maxVy) vy = maxVy;
        if (vy < minVy) vy = minVy;
        CVectorPad clamped;
        clamped.x = vx;
        clamped.y = vy;
        clamped.z = m_vecFrictionMoveSpeed.z;
        clamped.pad = m_vecFrictionMoveSpeed.pad;
        SetFrictionMoveSpeed(clamped);
        if (m_nPedState == 1) {
            PlayIdleAnimations(pad);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00232de8);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessJumpOrEvade(CPad* pad) {
    if ((m_nPlayerFlagsCC8 & 0x8000000000000ULL) || m_nPedState == 0x11) {
        return;
    }
    bool wasInWater = m_bIsInWater;
    if (bIsInTheAir) {
        return;
    }
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(GetWeapon()->m_eWeaponType));
    if (weaponInfo->IsFlagSet(0x200) && !m_bIsInWater) {
        return;
    }
    if (FUN_00286050(pad) == 0) {
        return;
    }
    s32 state = m_nPedState;
    if (state == 0x2B || state == 0x2C) {
        return;
    }

    FUN_001d1930(this);
    FUN_0023a320(this, 0);
    if (m_bPadCC9 != 0 && m_nPlayerFlagsC74 != 0) {
        FUN_00209cd0(this, m_nPlayerFlagsC74, 1);
        m_nPlayerFlagsC74 = 0;
        m_bPadCC9 = 0;
    } else {
        s32 out[8];
        bool ok = true;
        if (wasInWater) {
            FUN_002159e8(this, out);
            if (out[0] == 0) {
                ok = false;
            }
        }
        if (ok) {
            FUN_00212290(this);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233278);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayIdleAnimations(CPad* pad) {
    if (D_006F4D14 != 0 || bIsDucking) {
        pad->m_nLastInputTime = CTimer::GetTimeInMilliseconds();
        return;
    }

    s32 anims[5][2];
    for (s32 i = 0; i < 5; i++) {
        anims[i][0] = D_004AD940[i * 2];
        anims[i][1] = D_004AD940[i * 2 + 1];
    }
    if (D_0048F048 == NULL) {
        FUN_0046fe00();
    }
    CAnimBlock* animBlock = D_0048F048->GetAnimBlock(D_00486F70);
    s32 idleTime = FUN_002838e8(pad);
    s32 weaponType = GetWeapon()->m_eWeaponType;
    bool bHasIdleAnim = false;
    if (idleTime >= 0x7531 &&
        (weaponType < 2 || weaponType == 0xC || weaponType == 0xD || weaponType == 0xE)) {
        FUN_003cbb98(D_00486F70, 1);
        if (animBlock->m_bLoaded == 0) {
            return;
        }
        CAnimBlendAssociation* assoc = FUN_001566e0(m_pRwObject);
        while (assoc != NULL) {
            if (D_0048F048 == NULL) {
                FUN_0046fe00();
            }
            u32 hierarchyAddr = reinterpret_cast<u32>(assoc->m_pHierarchy);
            u32 baseAddr = reinterpret_cast<u32>(D_0048F048->m_pData->m_pAnimations);
            s32 id = (s32)(hierarchyAddr - baseAddr) / 0x28;
            if (id >= animBlock->m_firstIndex && id < animBlock->m_firstIndex + animBlock->m_numAnims) {
                bHasIdleAnim = true;
                break;
            }
            assoc = assoc->m_pNext;
        }
        if (bHasIdleAnim) {
            return;
        }
        if (bIsLooking || bIsRestoringLook) {
            return;
        }
        if (idleTime - D_00486F84 < 0x61A9) {
            return;
        }
        if (m_bIsInWater) {
            D_00486F84 = idleTime;
            return;
        }
        s32 idx = 0;
        for (s32 tries = 0; tries <= 10; tries++) {
            idx = (s32)((FUN_00443bc8(FUN_00408058(), 5) << 1) >> 32);
            if (D_00486F88 != idx) {
                break;
            }
        }
        CAnimBlendAssociation* newAssoc = static_cast<CAnimBlendAssociation*>(
            FUN_00215868(8.0f, this, m_pRwObject, anims[idx][1], anims[idx][0]));
        newAssoc->m_nFlags |= ASSOC_IDLE;
        D_00486F84 = idleTime;
        D_00486F88 = idx;
        return;
    }
    if (animBlock->m_bLoaded == 0) {
        D_00486F84 = 0;
    } else {
        CAnimBlendAssociation* assoc = FUN_001566e0(m_pRwObject);
        while (assoc != NULL) {
            if (assoc->m_nFlags & ASSOC_IDLE) {
                assoc->m_fBlendDelta = -8.0f;
                bHasIdleAnim = true;
            }
            assoc = assoc->m_pNext;
        }
        if (!bHasIdleAnim) {
            FUN_003cbc88(D_00486F70);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002333c0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlFighter(CPad* pad) {
    f32 sx = (f32)FUN_00285690(pad);
    f32 sy = (f32)FUN_002857e8(pad);
    f32 ang = FUN_003690b0(0.0f, 0.0f, -sx, sy);
    f32 mag = CVectorSqrt(sx * sx + sy * sy);
    if (mag > 0.0f) {
        m_fRotationDest = ang * 0.017453294f - D_006F4CB8;
        if (FUN_00286580(pad) != 0 && mag > 60.0f) {
            bIsAttacking = false;
        }
    }

    CPedHostInfo* hostInfo = GetPedHostInfo();
    u32 pedType = (u32)hostInfo->GetAnimGroupId();
    if (pedType == D_00481960[0x1C]) {
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            FUN_00407120(GetWeapon()->m_eWeaponType));
        if ((!weaponInfo->IsFlagSet(0x200) || m_bIsInWater) && FUN_00286050(pad) != 0) {
            if (m_bPadCC9 != 0 && m_nPlayerFlagsC74 != 0) {
                FUN_00209cd0(this, m_nPlayerFlagsC74, 1);
                m_nPlayerFlagsC74 = 0;
                m_bPadCC9 = 0;
                return;
            }
            s32 out[8];
            bool ok = true;
            if (m_bIsInWater) {
                FUN_002159e8(this, out);
                if (out[0] == 0) {
                    ok = false;
                }
            }
            if (ok) {
                FUN_00212290(this);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233728);
#endif

extern "C" void FUN_00233920(void* ped, void* pad) {
    u8* p = (u8*)ped;
    u32* wInfo = (u32*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (!(*wInfo & 0x200) && FUN_00286580(pad) != 0) {
        u8* ground = *(u8**)(p + 0x514);
        if (ground != NULL && (*(u64*)(ground + 0xE8) & 0xC00000000ULL) == 0x400000000ULL) {
            return;
        }
        if (!(*(u64*)(p + 0x1D8) & 0x80ULL)) {
            FUN_001ef918(ped, 5);
        }
    }
}

asm(".balign 8\n");
#ifdef NON_MATCHING
void CPlayerPed::PlayerControl1stPersonRunAround(CPad* pad) {
    f32 camOrientation = D_006F4CB8;
    f32 sx = (f32)FUN_00285690(pad);
    f32 sy = (f32)FUN_002857e8(pad);
    f32 moveSpeed = CVectorSqrt(sx * sx + sy * sy) * 0.016666668f;
    if (moveSpeed > 0.0f) {
        m_fRotationDest = FUN_00369178(-camOrientation);
        f32 maxAcc = D_004CD110 * 0.07f;
        if (maxAcc < moveSpeed - m_fMoveSpeed) {
            m_fMoveSpeed += maxAcc;
        } else {
            m_fMoveSpeed = moveSpeed;
        }
    } else {
        m_fMoveSpeed = 0.0f;
    }

    if (m_nPedState == 0x2B || m_nPedState == 0x2C) {
        if (!bIsInTheAir) {
            if (bIsLanding) {
                m_fMoveSpeed = 0.0f;
            }
        } else if (m_bFlag9 && !bHitSteepSlope &&
                   (!bHitSomethingLastFrame || DamageNormal().z > 0.6f) &&
                   m_fDistanceTravelled < D_004CD110 * 0.02f) {
            CVectorPad& speed = m_vecFrictionMoveSpeed;
            if (speed.x * speed.x + speed.y * speed.y + speed.z * speed.z < 0.010000001f) {
                f32 s = FUN_0044a2d0(m_fRotationCur * 0.9999956f);
                f32 c = FUN_0044a0e0(m_fRotationCur * 0.9999956f);
                ApplyMoveForce(-s * 3.0f, c * 3.0f, 0.05f);
            }
        }
    }

    FUN_00233920(this, pad);
    if (m_nPedState != 0x11 && FUN_00123578(D_00481960, this) != 0) {
        SetRealMoveAnim();
    }
    ProcessJumpOrEvade(pad);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002339d0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlSniper(CPad* pad) {
    FUN_00237048(this, pad);
    if (FUN_00286578(pad) != 0) {
        if (!bIsDucking) {
            if (m_nMoveState != 5) {
                bCrouchWhenShooting = true;
                FUN_0030a150(this, 60000, 1);
            }
        }
    }
    if (bIsDucking) {
        if (FUN_00286578(pad) != 0 || m_nMoveState == 5) {
            FUN_0030a468(this, 1);
            bCrouchWhenShooting = false;
        }
    }
    if (FUN_002864a8(pad) == 0 && m_attachedTo == NULL &&
        !(m_nPlayerFlagsCC8 & 0x20000000000000ULL)) {
        FUN_00392f10(this);
        FUN_00376b98(D_006F44D0);
        return;
    }

    CWeapon* weapon = GetWeapon();
    s32 weaponType = weapon->m_eWeaponType;
    if (weaponType == 0x27) {
        return;
    }
    s32 delay = (weaponType == 0x1F) ? 0x14D : 0x10A;

    if (FUN_00286180(pad) != 0 && weapon->m_nTimer < D_004CD104 &&
        FUN_002d0320(weapon) != 0) {
        CVectorPad firePos[3];
        firePos[0].x = m_matrix.at.x * 0.6f + m_matrix.pos.x;
        firePos[0].y = m_matrix.at.y * 0.6f + m_matrix.pos.y;
        firePos[0].z = m_matrix.at.z * 0.6f + m_matrix.pos.z;
        firePos[1] = firePos[0];
        firePos[2] = firePos[0];
        FUN_002c0f98(weapon, this, firePos);
        m_nPadDownPressedInMilliseconds = D_004CD104;
    } else {
        u32 now = D_004CD104;
        u32 nextShot = (u32)((s32)m_nPadDownPressedInMilliseconds + delay);
        if (nextShot < now &&
            now - (u32)FUN_0030c984(D_004CD110 * 20.0f) < nextShot) {
            FUN_002fa458((f32)weapon->m_eWeaponType, 1.0f, D_00520D60, m_audioEntityId, 0x39);
        } else if (FUN_00286180(pad) != 0 && weapon->m_nTimer < D_004CD104 &&
                   FUN_002d0320(weapon) == 0) {
            FUN_002fa808(D_00520D60, 0x3B, 0);
        }
    }
    FUN_002ce018(weapon, m_audioEntityId, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233c80);
#endif

#ifdef NON_MATCHING
void CPlayerPed::PlayerControlM16(CPad* pad) {
    FUN_00237048(this, pad);
    if (FUN_00286578(pad) != 0) {
        if (!bIsDucking) {
            if (m_nMoveState != 5) {
                bCrouchWhenShooting = true;
                FUN_0030a150(this, 60000, 1);
            }
        }
    }
    if (bIsDucking) {
        if (FUN_00286578(pad) != 0 || m_nMoveState == 5) {
            FUN_0030a468(this, 1);
            bCrouchWhenShooting = false;
        }
    }
    if (FUN_002864a8(pad) == 0 && m_attachedTo == NULL &&
        !(m_nPlayerFlagsCC8 & 0x20000000000000ULL)) {
        FUN_00392f10(this);
        FUN_00376b98(D_006F44D0);
    }

    CWeapon* weapon = GetWeapon();
    if (weapon->m_eWeaponType == 0x27) {
        return;
    }

    u32 now = D_004CD104;
    if (FUN_00286148(pad) != 0 && weapon->m_nTimer < now) {
        if (weapon->m_eWeaponState != 3) {
            CPedHostInfo* hostInfo = GetPedHostInfo();
            if (!((hostInfo->m_nFlags >> 9) & 1) && FUN_00125f78(GetPedHostInfo()) == 0) {
                CPedHostInfo* hostInfo2 = GetPedHostInfo();
                s32 pedType = hostInfo2->GetAnimGroupId();
                CPedAnimGroupInfo* animGroupInfo =
                    reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(D_00481960 + 8)) + pedType;
                if (!((animGroupInfo->m_nFlags >> 34) & 1) &&
                    m_nPedState != 0x2D && m_nPedState != 0x2E) {
                    CVectorPad firePos[3];
                    firePos[0].x = m_matrix.at.x * 0.6f + m_matrix.pos.x;
                    firePos[0].y = m_matrix.at.y * 0.6f + m_matrix.pos.y;
                    firePos[0].z = m_matrix.at.z * 0.6f + m_matrix.pos.z;
                    firePos[1] = firePos[0];
                    firePos[2] = firePos[0];
                    FUN_002c0f98(weapon, this, firePos);
                    m_nPadDownPressedInMilliseconds = D_004CD104;
                    goto done;
                }
            }
        }
        FUN_002fa808(D_00520D60, 0x3B, 0);
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            FUN_00407120(weapon->m_eWeaponType));
        weapon->m_nTimer = D_004CD104 + weaponInfo->m_nFiringRate;
    } else if (weapon->m_nTimer < now &&
               now - (u32)FUN_0030c984(D_004CD110 * 20.0f) < weapon->m_nTimer &&
               weapon->m_eWeaponState != 3) {
        FUN_002fa458((f32)weapon->m_eWeaponType, 1.0f, D_00520D60, m_audioEntityId, 0x39);
    }
done:
    FUN_002ce018(weapon, m_audioEntityId, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00233ff0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UpdateFreeAimDummy(CPad* pad) {
    const u64 kPlayerFlagFreeAim = 0x8000000000000ULL;
    const u64 kPlayerFlagForcedFreeAim = 0x20000000000000ULL;

    f32 lookX = (f32)FUN_00286928(pad);
    f32 lookY = (f32)FUN_00286a20(pad);
    f32 minPitch = 50.0f;
    f32 maxPitch = 110.0f;

    CVehicle* lockTarget = m_pMyVehicle;
    bool bLockedVeh = (m_nPlayerFlagsCC8 & kPlayerFlagFreeAim) != 0 &&
                      lockTarget != NULL && IsInVehicle() != 0;
    if (bLockedVeh) {
        lookX *= 1.5f;
        const CVectorPad& targetPos = lockTarget->m_matrix.pos;
        f32 dx = targetPos.x - m_vecAimCarPos.x;
        f32 dy = targetPos.y - m_vecAimCarPos.y;
        f32 dz = targetPos.z - m_vecAimCarPos.z;
        f32 ax = dx < 0.0f ? -dx : dx;
        f32 ay = dy < 0.0f ? -dy : dy;
        f32 az = dz < 0.0f ? -dz : dz;
        if (ax >= 0.1f || ay >= 0.1f || az >= 0.1f) {
            m_pAimDummy->SetPosn(m_pAimDummy->m_matrix.pos.x + dx,
                                 m_pAimDummy->m_matrix.pos.y + dy,
                                 m_pAimDummy->m_matrix.pos.z + dz);
        }
        minPitch = 70.0f;
        maxPitch = 95.0f;
    } else {
        m_fMoveSpeed = 0.0f;
        SetMoveState(1);
        SetRealMoveAnim();
    }

    if (m_attachedTo != NULL && (m_nPlayerFlagsCC8 & kPlayerFlagForcedFreeAim) != 0) {
        minPitch = 50.0f;
        maxPitch = 110.0f;
        const CVectorPad& targetPos = m_attachedTo->m_matrix.pos;
        f32 dx = targetPos.x - m_vecAimCarPos.x;
        f32 dy = targetPos.y - m_vecAimCarPos.y;
        f32 dz = targetPos.z - m_vecAimCarPos.z;
        m_pAimDummy->SetPosn(m_pAimDummy->m_matrix.pos.x + dx,
                             m_pAimDummy->m_matrix.pos.y + dy,
                             m_pAimDummy->m_matrix.pos.z + dz);
    }

    CVectorPad camAimPos;
    CCam* cam = &TheCamera.Cams[TheCamera.ActiveCam];
    FUN_002962d8(&camAimPos, cam, this);
    f32 ox = camAimPos.x - cam->Source.x;
    f32 oy = camAimPos.y - cam->Source.y;
    f32 oz = camAimPos.z - cam->Source.z;

    CMatrix camMat = TheCamera.m_matrix;
    camMat.pos.x += ox;
    camMat.pos.y += oy;
    camMat.pos.z += oz;

    CMatrix invCamMat;
    invCamMat.right.x = camMat.right.x; invCamMat.right.y = camMat.up.x; invCamMat.right.z = camMat.at.x; invCamMat.right.pad = 0.0f;
    invCamMat.up.x = camMat.right.y; invCamMat.up.y = camMat.up.y; invCamMat.up.z = camMat.at.y; invCamMat.up.pad = 0.0f;
    invCamMat.at.x = camMat.right.z; invCamMat.at.y = camMat.up.z; invCamMat.at.z = camMat.at.z; invCamMat.at.pad = 0.0f;
    invCamMat.pos.x = -(camMat.right.x * camMat.pos.x + camMat.right.y * camMat.pos.y + camMat.right.z * camMat.pos.z);
    invCamMat.pos.y = -(camMat.up.x * camMat.pos.x + camMat.up.y * camMat.pos.y + camMat.up.z * camMat.pos.z);
    invCamMat.pos.z = -(camMat.at.x * camMat.pos.x + camMat.at.y * camMat.pos.y + camMat.at.z * camMat.pos.z);
    invCamMat.pos.pad = 1.0f;

    CObject* aimDummy = m_pAimDummy;
    CVectorPad targetPos = aimDummy->m_matrix.pos;

    CMatrix invPedMat;
    invPedMat.right.x = m_matrix.right.x; invPedMat.right.y = m_matrix.up.x; invPedMat.right.z = m_matrix.at.x; invPedMat.right.pad = 0.0f;
    invPedMat.up.x = m_matrix.right.y; invPedMat.up.y = m_matrix.up.y; invPedMat.up.z = m_matrix.at.y; invPedMat.up.pad = 0.0f;
    invPedMat.at.x = m_matrix.right.z; invPedMat.at.y = m_matrix.up.z; invPedMat.at.z = m_matrix.at.z; invPedMat.at.pad = 0.0f;
    invPedMat.pos.x = -(invPedMat.right.x * m_matrix.pos.x + invPedMat.up.x * m_matrix.pos.y + invPedMat.at.x * m_matrix.pos.z);
    invPedMat.pos.y = -(invPedMat.right.y * m_matrix.pos.x + invPedMat.up.y * m_matrix.pos.y + invPedMat.at.y * m_matrix.pos.z);
    invPedMat.pos.z = -(invPedMat.right.z * m_matrix.pos.x + invPedMat.up.z * m_matrix.pos.y + invPedMat.at.z * m_matrix.pos.z);
    invPedMat.pos.pad = 1.0f;

    f32 lx = invPedMat.right.x * targetPos.x + invPedMat.up.x * targetPos.y + invPedMat.at.x * targetPos.z + invPedMat.pos.x;
    f32 ly = invPedMat.right.y * targetPos.x + invPedMat.up.y * targetPos.y + invPedMat.at.y * targetPos.z + invPedMat.pos.y;
    f32 lz = invPedMat.right.z * targetPos.x + invPedMat.up.z * targetPos.y + invPedMat.at.z * targetPos.z + invPedMat.pos.z;
    f32 l2 = lx * lx + ly * ly + lz * lz;
    if (l2 > 0.0f) {
        f32 inv = 1.0f / sqrtf(l2);
        lx *= inv; ly *= inv; lz *= inv;
    } else {
        lx = 1.0f;
    }
    f32 curPitch = FUN_0044a448(lz) * 57.295776f;

    if (lookY != 0.0f) {
        f32 dx = targetPos.x - camAimPos.x;
        f32 dy = targetPos.y - camAimPos.y;
        f32 dz = targetPos.z - camAimPos.z;
        f32 d = sqrtf(dx * dx + dy * dy + dz * dz);
        CVectorPad newPos = targetPos;
        newPos.z += lookY * d * 0.00033333333f;
        f32 nlx = invPedMat.right.x * newPos.x + invPedMat.up.x * newPos.y + invPedMat.at.x * newPos.z + invPedMat.pos.x;
        f32 nly = invPedMat.right.y * newPos.x + invPedMat.up.y * newPos.y + invPedMat.at.y * newPos.z + invPedMat.pos.y;
        f32 nlz = invPedMat.right.z * newPos.x + invPedMat.up.z * newPos.y + invPedMat.at.z * newPos.z + invPedMat.pos.z;
        f32 nl2 = nlx * nlx + nly * nly + nlz * nlz;
        if (nl2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(nl2);
            nlx *= inv; nly *= inv; nlz *= inv;
        } else {
            nlx = 1.0f;
        }
        f32 newPitch = FUN_0044a448(nlz) * 57.295776f;
        if ((newPitch >= minPitch || newPitch > curPitch) && (newPitch <= maxPitch || newPitch < curPitch)) {
            targetPos = newPos;
            aimDummy->SetPosn(targetPos.x, targetPos.y, targetPos.z);
        }
    }

    if (lookX != 0.0f) {
        f32 cx = invCamMat.right.x * targetPos.x + invCamMat.up.x * targetPos.y + invCamMat.at.x * targetPos.z + invCamMat.pos.x;
        f32 cy = invCamMat.right.y * targetPos.x + invCamMat.up.y * targetPos.y + invCamMat.at.y * targetPos.z + invCamMat.pos.y;
        f32 cz = invCamMat.right.z * targetPos.x + invCamMat.up.z * targetPos.y + invCamMat.at.z * targetPos.z + invCamMat.pos.z;
        f32 cl2 = cx * cx + cy * cy + cz * cz;
        if (cl2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(cl2);
            cx *= inv; cy *= inv; cz *= inv;
        } else {
            cx = 1.0f;
        }
        CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
            FUN_00407120(m_Weapons[m_nActiveWeaponSlot].m_eWeaponType));
        f32 range = weaponInfo->m_fRange;
        f32 rz = range * cz;
        CMatrix rotMat;
        rotMat.SetRotateZ(lookX * 0.0003f);
        f32 rx = rotMat.right.x * (range * cx) + rotMat.up.x * (range * cy) + rotMat.at.x * rz;
        f32 ry = rotMat.right.y * (range * cx) + rotMat.up.y * (range * cy) + rotMat.at.y * rz;
        f32 wx = camMat.right.x * rx + camMat.up.x * ry + camMat.at.x * rz + camMat.pos.x;
        f32 wy = camMat.right.y * rx + camMat.up.y * ry + camMat.at.y * rz + camMat.pos.y;
        f32 wz = camMat.right.z * rx + camMat.up.z * ry + camMat.at.z * rz + camMat.pos.z;
        f32 dx = wx - camAimPos.x;
        f32 dy = wy - camAimPos.y;
        f32 dz = wz - camAimPos.z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(d2);
            dx *= inv; dy *= inv; dz *= inv;
        } else {
            dx = 1.0f;
        }
        f32 yawDiff = FUN_003690e0(
            FUN_003690b0(dx, dy, 0.0f, 0.0f) -
            FUN_003690b0(m_matrix.up.x, m_matrix.up.y, 0.0f, 0.0f));
        if (bLockedVeh || (yawDiff <= 110.0f && yawDiff >= -110.0f) ||
            (yawDiff > 110.0f && yawDiff < D_00486F8C) ||
            (yawDiff < -110.0f && yawDiff > D_00486F8C)) {
            aimDummy->SetPosn(wx, wy, wz);
            D_00486F8C = yawDiff;
        }
    }

    CColPoint colPoint;
    CEntity* hitEnt = NULL;
    if (FUN_001908c0(&camAimPos, &aimDummy->m_matrix.pos, &colPoint, &hitEnt, 1, 1, 1, 1) != 0) {
        if (hitEnt != this && hitEnt != m_pMyVehicle) {
            f32 tx = aimDummy->m_matrix.pos.x;
            f32 ty = aimDummy->m_matrix.pos.y;
            f32 tz = aimDummy->m_matrix.pos.z;
            f32 lx2 = invPedMat.right.x * tx + invPedMat.up.x * ty + invPedMat.at.x * tz + invPedMat.pos.x;
            f32 ly2 = invPedMat.right.y * tx + invPedMat.up.y * ty + invPedMat.at.y * tz + invPedMat.pos.y;
            f32 lz2 = invPedMat.right.z * tx + invPedMat.up.z * ty + invPedMat.at.z * tz + invPedMat.pos.z;
            f32 l2b = lx2 * lx2 + ly2 * ly2 + lz2 * lz2;
            if (l2b > 0.0f) {
                f32 inv = 1.0f / sqrtf(l2b);
                lx2 *= inv; ly2 *= inv; lz2 *= inv;
            } else {
                lx2 = 1.0f;
            }
            f32 deg = FUN_0044a448(lz2) * 57.295776f;
            if (deg >= 45.0f && deg <= 124.0f) {
                aimDummy->SetPosn(colPoint.m_vecPosition.x,
                                  colPoint.m_vecPosition.y,
                                  colPoint.m_vecPosition.z);
            }
        }
    }

    if (bLockedVeh) {
        m_vecAimCarPos = m_pMyVehicle->m_matrix.pos;
        typedef void (*PedVirtualFn)(CPed*);
        ((PedVirtualFn)((void**)m_vtable)[0x84 / 4])(this);
    } else if ((m_nPlayerFlagsCC8 & kPlayerFlagForcedFreeAim) != 0 && m_attachedTo != NULL) {
        m_vecAimCarPos = m_attachedTo->m_matrix.pos;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002343e0);
#endif

#ifdef NON_MATCHING
bool CPlayerPed::DoesPlayerWantNewWeapon(s32 weaponType, bool onlyIfSlotIsEmpty) {
    FUN_00230328();
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(weaponType));
    s32 slot = weaponInfo->m_nWeaponSlot;
    s32 slotWeapon = m_Weapons[slot].m_eWeaponType;
    if (slotWeapon == weaponType) {
        return true;
    }
    if (slotWeapon != 0 && !onlyIfSlotIsEmpty &&
        (m_nPedState == 0x10 || m_nPedState == 0x16)) {
        if (slot != static_cast<s32>(m_nActiveWeaponSlot)) {
            return true;
        }
    }
    return slotWeapon == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235760);
#endif

#ifdef NON_MATCHING
void CPlayerPed::UpdatePlayerTaskState(CPad* pad) {
    bool bAddTask = true;
    CPedHostInfo* hostInfo = GetPedHostInfo();
    CPedAnimGroupInfo* animGroups = reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(D_00481960 + 8));
    u32 origType = (u32)hostInfo->GetAnimGroupId();

    if (m_pPointGunAt == NULL) {
        if ((hostInfo->m_nFlags >> 9) & 1) {
            bAddTask = false;
        } else {
            s32 animGroup = hostInfo->GetAnimGroupId();
            if ((animGroups[animGroup].m_nFlags >> 0x22) & 1) {
                bAddTask = false;
            } else {
                if (hostInfo->m_pTarget != NULL) {
                    s32 targetAnimGroup = hostInfo->GetAnimGroupId();
                    if (targetAnimGroup != D_00481960[0x1C]) {
                        if (targetAnimGroup == D_00481960[0x1D]) {
                            hostInfo->SetPartner(this, NULL, 1);
                        } else {
                            hostInfo->SetPartner(this, NULL, 0);
                        }
                        goto after_target;
                    }
                }
                if (m_nPedState == 0x11) {
                    hostInfo->SetPartner(this, NULL, 1);
                    FUN_00201ef0(this);
                } else {
                    CPed* partner = reinterpret_cast<CPed*>(hostInfo->m_pTarget);
                    if (partner != NULL && partner->IsPed()) {
                        bAddTask = (partner->m_nPedState != 0x3A);
                    }
                }
            }
        }
    } else {
        if (m_nPedState == 0x11 &&
            FUN_002ceb08(GetWeapon()) != 0 &&
            hostInfo->m_pTarget == m_pPointGunAt &&
            hostInfo->m_pTarget->IsPed()) {
            s32 animGroup = hostInfo->GetAnimGroupId();
            if (!((animGroups[animGroup].m_nFlags >> 0x22) & 1) &&
                FUN_001d25c0(this, m_pPointGunAt) == 0) {
                bAddTask = false;
                hostInfo->SetPartner(this, NULL, 1);
                SetPedState(0x16);
            }
        }
        if (bAddTask) {
            hostInfo->SetPartner(this, reinterpret_cast<CPed*>(m_pPointGunAt), 0);
            if (hostInfo->m_pTarget != NULL &&
                FUN_001243d0(D_00481960, GetWeapon()) != 0) {
                SetPedState(0x11);
            }
        }
    }

after_target:
    u32 taskOut[5];
    for (s32 i = 0; i < 5; i++) {
        taskOut[i] = 0;
    }
    if (D_0048A630 == 0) {
        void* mgr = m_pPlayerData->m_aSub04;
        if (bAddTask) {
            FUN_00121df0(mgr, this, m_pPointGunAt, 0);
        }
        FUN_0032a288(mgr, this, pad, taskOut);
        FUN_00124c20(mgr, this, taskOut);
        FUN_0032bc90(mgr, taskOut, this, 0);
        FUN_00123b78(mgr, this, taskOut);
    } else {
        void* mgr = m_sub7E0.m_data;
        FUN_003cd5c0(mgr, this, taskOut);
        if (FUN_00124c20(mgr, this, taskOut) != 0) {
            m_nWidgetAnimIndex = 0xFF;
        }
        FUN_003cd208(mgr, taskOut, this);
        FUN_00123b78(mgr, this, taskOut);
    }

    u32 newType = FUN_00329cb0(m_pPlayerData->m_aSub04);
    if (newType == D_00481960[0x1C] && origType != D_00481960[0x1C] &&
        FUN_0023ad18(this) != 0 && FUN_00219d50(this) == 0 &&
        m_nPedState != 0x37 && m_pMyVehicle == NULL) {
        FUN_00201dc0(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002357f8);
#endif

#ifdef NON_MATCHING
s32 CPlayerPed::SetWeaponCameraMode() {
    s32 weaponType = GetWeapon()->m_eWeaponType;
    s32 mode;
    if (weaponType == 0x20) {
        mode = 8;
    } else if (weaponType == 0x1E || weaponType == 0x1F) {
        mode = 7;
    } else if (weaponType == 0x26) {
        mode = 0x2E;
    } else if (weaponType == 0x27) {
        mode = 0x2F;
    } else {
        FUN_0037c488(D_006F44D0, 0x22, 0, 0);
        return 0;
    }
    FUN_0037c488(D_006F44D0, mode, 0, 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235c70);
#endif

#ifdef NON_MATCHING
struct CFireAttachmentData {
    u8 m_pad00[0x60];
    CVectorPad m_vecVelocity; // 0x60..0x6F
    u8 m_pad70[0xB0 - 0x70];
    s16 m_nFieldB0; // 0xB0
    u8 m_padB2[0xB4 - 0xB2];
    u8 m_nState; // 0xB4
};

struct CFireAttachment {
    u8 m_pad00[0x04];
    u8 m_nUnk04;
    u8 m_pad05[0x05];
    u8 m_aKey0A[4];
    u8 m_pad0E[0x6A];
    CFireAttachmentData* m_pData; // 0x78
    u8 m_pad7C[0x08];
    void** m_vtable; // 0x84
};

struct CSpecialEntity : public CEntity {
    u8 m_pad060[0x100]; // 0x60..0x15F
    CFireAttachment* m_pAttached; // 0x160
};

void CPlayerPed::ProcessPlayerWeapon(CPad* pad) {
    CEntity* lockOn = NULL;
    bool bAiming = false;
    CEntity* target = NULL;
    s32 targetBtn = FUN_00286500(pad);
    if (m_nLockOnTimer != 0 && --m_nLockOnTimer == 0) {
        if (FUN_002864a8(pad) != 0) {
            targetBtn = 1;
        }
    }

    bool bInitialInWater = m_bIsInWater;
    CWeaponInfo* weaponInfo = reinterpret_cast<CWeaponInfo*>(
        FUN_00407120(GetWeapon()->m_eWeaponType));
    if (m_bHasWeaponLockOn &&
        (m_pPointGunAt == NULL || bInitialInWater) &&
        !m_bForceFreeAim) {
        FUN_00376b98(&TheCamera);
        FUN_00318f20();
        FUN_001d0820(this);
    }

    if (FUN_00286578(pad) != 0) {
        if (!bIsDucking && m_nMoveState != 5) {
            bCrouchWhenShooting = true;
            FUN_0030a150(this, 60000, 1);
        }
    }
    if (bIsDucking) {
        if (FUN_00286578(pad) != 0 || m_nMoveState == 5 ||
            FUN_00286580(pad) != 0 || FUN_00286050(pad) != 0 || FUN_00286100(pad) != 0) {
            FUN_0030a468(this, 1);
            bCrouchWhenShooting = false;
        }
    }

    UpdatePlayerTaskState(pad);
    if (bInitialInWater) {
        m_bFreeAimActive = false;
        m_nPedFlags2 = (m_nPedFlags2 & ~(1ULL << 1)) | (1ULL << 2);
        goto clear_target_and_return;
    }

    if (m_bFreeAimActive) {
        if (FUN_002864a8(pad) == 0 && !m_bForceFreeAim) {
            bool bVehLock = (m_bFreeAimActive && m_pMyVehicle != NULL &&
                             FUN_00219d50(this) != 0);
            if (!bVehLock) {
                m_bFreeAimActive = false;
                m_nPedFlags2 = (m_nPedFlags2 & ~(1ULL << 1)) | (1ULL << 2);
                goto clear_target_and_return;
            }
        }
    }

    if (weaponInfo->m_nFlags & 0x40) {
        f32 accuracy = (f32)D_00486F7C * 1.25f;
        if (accuracy > 100.0f) accuracy = 100.0f;
        m_nWeaponAccuracy = (u8)(s32)accuracy;
    } else {
        m_nWeaponAccuracy = 100;
    }

    FUN_002864a8(pad);
    if (D_00488EB4 != 0) {
        D_00488EB4 = 0;
    }
    if (m_pFire == NULL) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        if (weaponType == 0x20 || weaponType == 0x1E || weaponType == 0x1F ||
            weaponType == 0x26 || weaponType == 0x27) {
            if ((FUN_00286500(pad) != 0 && pad->NewState.LeftShoulder1 == 0) ||
                TheCamera.m_bJustJumpedOutOf1stPersonBecauseOfTarget != 0) {
                SetWeaponCameraMode();
                m_fMoveSpeed = 0.0f;
                FUN_00215868(1000.0f, this, m_pRwObject, m_animGroup, 6);
                FUN_00219340(this, 0xC);
                return;
            }
            if (FUN_0037c568(&TheCamera) == 0) {
                if (weaponType == 0x20 || weaponType == 0x1E ||
                    weaponType == 0x1F || weaponType == 0x26) {
                    return;
                }
            }
        }
    }

    if (m_nPedState == 0x33 || m_nPedState == 0x32) {
        s32 weaponType = GetWeapon()->m_eWeaponType;
        if (weaponType != 0x18 && weaponType != 0x19) return;
    }

    if (FUN_00286148(pad) == 0 || m_bIsInWater || m_nMoveState == 5 ||
        (GetWeapon()->m_eWeaponType == 0x27 && D_006F4CC0 == 0x2F)) {
        m_pedIK.m_nFlags &= ~2U;
        if (m_nPedState == 0x10) {
            m_bAttackButtonHeld = true;
            bIsAttacking = false;
            if (m_attachedTo != NULL && FUN_0037c568(&TheCamera) != 0) {
                FUN_001d0198(this, 0, 0);
            }
        }
    } else {
        if (m_bFreeAimActive) {
            if (m_nPedState == 0x32) {
                FUN_00392e68(this);
            }
            bIsAttacking = true;
        }
        if (m_nChosenWeapon == m_nActiveWeaponSlot) {
            if (m_pPointGunAt != NULL && weaponInfo->m_eWeaponFire != 0) {
                if (m_nPedState == 0x10) {
                    m_fAttackButtonCounter *= FUN_0044aa28(D_00486F80, D_004CD110);
                } else {
                    m_fAttackButtonCounter = 0.0f;
                }
                FUN_001d0970(this, m_pPointGunAt);
            } else {
                if (m_nPedState == 0x10) {
                    if (FUN_00286180(pad) != 0) {
                        m_bAttackButtonHeld = true;
                    } else if (!m_bAttackButtonHeld) {
                        m_fAttackButtonCounter += D_004CD300;
                    }
                } else {
                    m_fAttackButtonCounter = 0.0f;
                    m_bAttackButtonHeld = false;
                }
                s32 weaponType = GetWeapon()->m_eWeaponType;
                if (weaponType != 0 && weaponType != 1 && !(weaponInfo->m_nFlags & 0x10000)) {
                    if ((weaponInfo->m_eWeaponFire != 0 && weaponType != 0x24 && weaponType != 0xD) ||
                        FUN_00286180(pad) != 0) {
                        FUN_001d0970(this, NULL);
                    }
                }
            }
        }
    }

    lockOn = m_pPointGunAt;
    if (lockOn != NULL &&
        GetWeapon()->m_eWeaponType == 0xB &&
        lockOn->IsPed() &&
        static_cast<CPed*>(lockOn)->m_fHealth <= 0.0f &&
        !m_bForceFreeAim) {
        FUN_0023a320(this, 0);
    }

    bAiming = (FUN_002864a8(pad) != 0 || m_nPedState == 0x32 ||
                    (m_bForceFreeAim && m_attachedTo != NULL));
    if (bAiming && m_nChosenWeapon == m_nActiveWeaponSlot &&
        !(m_nMoveState == 5 && weaponInfo->m_eWeaponFire != 0) &&
        FUN_0037c568(&TheCamera) == 0 && (weaponInfo->m_nFlags & 0x40)) {
        if (m_bForceFreeAim && m_attachedTo == NULL) {
            return;
        }
        if (m_nLockOnTimer != 0) return;

        if (FUN_00286e30(pad) != 0 && !m_bFreeAimActive &&
            FUN_001fa830(this) == 0 && weaponInfo->m_eWeaponFire != 0 &&
            TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_FIXED &&
            !m_bIsInWater) {
            FUN_002394d8(this);
            goto after_lockon_logic;
        }

        CEntity* curTarget = m_pPointGunAt;
        if (curTarget == NULL && !(D_00489F80 == 0 && m_pSecondaryTarget != NULL)) {
            if (m_bIsInWater) {
                goto clear_target_and_return;
            }
            {
                s32 found = 0;
                if (D_00488EB4 != 0) {
                    if (FUN_002d7240(this) != 0) {
                        FUN_002d68c8(this);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                } else if ((targetBtn != 0 && pad->NewState.LeftShoulder1 == 0) ||
                           TheCamera.m_bJustJumpedOutOf1stPersonBecauseOfTarget != 0) {
                    if (FUN_002d7240(this) != 0) {
                        found = FUN_002d68c8(this);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                    if (found != 0 && (m_nPedFlags0 & (1ULL << 10)) && !m_bFreeAimActive) {
                        CVectorPad tmpPos;
                        FUN_00318de8(0.8f, &tmpPos, 0xFF, 0, 0, 0xFF, m_pPointGunAt);
                    }
                }
            }
        } else {
            if (curTarget != NULL) {
                CPed* targetPed = static_cast<CPed*>(curTarget);
                if (curTarget->IsPed() &&
                    ((FUN_00219d50(this) != 0 &&
                      (targetPed->m_pMyVehicle == NULL ||
                       targetPed->m_pMyVehicle->m_vehType != 6)) ||
                     (D_00489F80 == 0 &&
                      (targetPed->m_nPedState == 0x39 || targetPed->m_nPedState == 0x3A)))) {
                    FUN_0023a320(this, 1);
                    return;
                }
                CVectorPad tPos = curTarget->m_matrix.pos;
                if (FUN_0023a768(this, &tPos, GetWeapon()) != 0) {
                    goto clear_target_and_return;
                }
            }
            s32 pedType = GetPedHostInfo()->GetAnimGroupId();
            CPedAnimGroupInfo* animGroupInfo =
                reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(D_00481960 + 8)) + pedType;
            if (!((animGroupInfo->m_nFlags >> 0xD) & 1)) {
                if (m_pPointGunAt != NULL) {
                    FUN_0023a420(this);
                }
                if ((m_pPointGunAt != NULL || (D_00489F80 == 0 && m_pSecondaryTarget != NULL)) &&
                    !m_bFreeAimActive) {
                    if (FUN_00286808(pad) != 0) {
                        FUN_002d6dc0(this, 1);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                    if (FUN_00286850(pad) != 0) {
                        FUN_002d6dc0(this, 0);
                        if (((1L << (s32)GetWeapon()->m_eWeaponType) & 0xFFF)) {
                            FUN_00236f80(this);
                        }
                    }
                }
            }
            if (D_00488EB4 == 0) {
                FUN_0037c488(&TheCamera, 0xB, 0, 0);
                if (m_pPointGunAt != NULL &&
                    TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_FIXED) {
                    s32 pedType2 = GetPedHostInfo()->GetAnimGroupId();
                    CPedAnimGroupInfo* animGroupInfo2 =
                        reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(D_00481960 + 8)) + pedType2;
                    if (!((animGroupInfo2->m_nFlags >> 0xD) & 1)) {
                        FUN_00381478(&TheCamera, &m_pPointGunAt->m_matrix.pos);
                    }
                }
            }
        }
    } else {
        if (m_pPointGunAt != NULL || (D_00489F80 == 0 && m_pSecondaryTarget != NULL)) {
            if (!m_bFreeAimActive) {
                FUN_0023a320(this, 0);
                m_nLockOnTimer = 6;
            }
        }
    }

after_lockon_logic:
    target = m_pPointGunAt;
    if (target != NULL) {
        CVectorPad targetPos;
        targetPos.x = 0.0f;
        targetPos.y = 0.0f;
        targetPos.z = 0.0f;
        CVectorPad targetVel;
        targetVel.x = 0.0f;
        targetVel.y = 0.0f;
        targetVel.z = 0.0f;
        s32 targetType = target->GetEntityTypeMask();
        if (targetType == 6) {
            CPed* targetPed = static_cast<CPed*>(target);
            FUN_002edcd8(&targetPed->m_pedIK, &targetPos, 1);
            targetVel = static_cast<CPed*>(m_pPointGunAt)->m_vecFrictionMoveSpeed;
        } else if (targetType == 0xE) {
            targetPos = target->m_matrix.pos;
            CSpecialEntity* special = static_cast<CSpecialEntity*>(target);
            CFireAttachment* attachment = special->m_pAttached;
            typedef s32 (*HasComponentFn)(void*, void*);
            if (((HasComponentFn)attachment->m_vtable[3])(attachment, func_00474108) != 0) {
                if (attachment->m_pData == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    attachment->m_pData = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_nUnk04 = outIdx[0];
                }
                CFireAttachmentData* data;
                if (attachment->m_pData->m_nFieldB0 == -1) {
                    data = attachment->m_pData;
                } else if (attachment->m_pData == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    attachment->m_pData = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                } else {
                    data = attachment->m_pData;
                }
                if (data == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    attachment->m_pData = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                } else {
                    data = attachment->m_pData;
                }
                targetVel = data->m_vecVelocity;
            } else {
                CFireAttachmentData* data = attachment->m_pData;
                if (data == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    data = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_pData = data;
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                }
                targetVel = data->m_vecVelocity;
            }
        } else {
            targetPos = target->m_matrix.pos;
        }
        if (!m_bFreeAimActive) {
            if (m_nPedFlags0 & (1ULL << 10)) {
                CVectorPad drawPos = targetPos;
                FUN_00318de8(0.8f, &drawPos, 0xFF, 0, 0, 0xE1, m_pPointGunAt);
            } else {
                CVectorPad drawPos = targetPos;
                FUN_00318de8(0.8f, &drawPos, 0xFF, 0, 0, 0xE1, m_pPointGunAt);
            }
        }
        m_vecAimPos = targetPos;

        if (m_pPointGunAt->GetEntityTypeMask() == 0xE) {
            CSpecialEntity* special = static_cast<CSpecialEntity*>(m_pPointGunAt);
            CFireAttachment* attachment = special->m_pAttached;
            bool bClearTarget = false;
            if (attachment != NULL && (m_nPedState == 0x2B || m_nPedState == 0x2C)) {
                bClearTarget = true;
            } else {
                CFireAttachmentData* data = attachment->m_pData;
                if (data == NULL) {
                    u8 outIdx[4];
                    u32 key;
                    __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
                    data = reinterpret_cast<CFireAttachmentData*>(
                        FUN_0038e9f8(attachment, &key, outIdx));
                    attachment->m_pData = data;
                    attachment->m_nUnk04 = outIdx[0];
                    data = attachment->m_pData;
                }
                if (data->m_nState == 0x30) {
                    bClearTarget = true;
                }
            }
            if (bClearTarget) {
                FUN_0023a320(this, 0);
            }
        }
        if (!(weaponInfo->m_nFlags & 0x80) ||
            (weaponInfo->m_eWeaponFire == 0 &&
             (m_nPedState == 0x11 || m_nPedState == 0x10))) {
            CEntity* aimTarget = m_pPointGunAt;
            f32 dx = aimTarget->m_matrix.pos.x - m_matrix.pos.x;
            f32 dy = aimTarget->m_matrix.pos.y - m_matrix.pos.y;
            s32 pedType = GetPedHostInfo()->GetAnimGroupId();
            CPedAnimGroupInfo* animGroupInfo =
                reinterpret_cast<CPedAnimGroupInfo*>(*(u8**)(D_00481960 + 8)) + pedType;
            if (!((animGroupInfo->m_nFlags >> 0xD) & 1) && FUN_0023ad18(this) != 0) {
                m_fRotationDest = (-dx != 0.0f || dy != 0.0f) ? FUN_0044a648(-dx, dy) : 0.0f;
            }
        }
    }
    if (m_pPointGunAt != NULL) {
        m_bHasWeaponLockOn = true;
    } else {
        m_bHasWeaponLockOn = false;
    }
    return;

clear_target_and_return:
    FUN_0023a320(this, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00235d30);
#endif

#ifdef NON_MATCHING
void CPlayerPed::SetRotationToPointGunAt() {
    if (m_pPointGunAt != NULL) {
        f32 angle = CVectorAtan2(m_matrix.pos.y - m_pPointGunAt->m_matrix.pos.y,
                                 m_matrix.pos.x - m_pPointGunAt->m_matrix.pos.x);
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        angle += 1.5707964f;
        if (angle > 6.2831855f) {
            angle -= 6.2831855f;
        }
        m_fRotationDest = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00236f80);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessWeaponSwitch(CPad* pad) {
    if (FUN_002a9e08() != 0) {
        if (FUN_002a9e08() == 0 || D_004CD324 != 0xD) {
            goto switch_done;
        }
    }
    if (m_attachedTo != NULL) {
        return;
    }
    if (m_pPointGunAt == NULL && D_00486F78 == 0 &&
        GetWeapon()->m_eWeaponType != 0x24 && m_nPedState != 0x37) {
        if (FUN_00286458(pad) != 0 && FUN_002a9e08() == 0) {
            if (TheCamera.m_PlayerWeaponMode_Mode != 0x22 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2A &&
                TheCamera.m_PlayerWeaponMode_Mode != 7 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x27 &&
                TheCamera.m_PlayerWeaponMode_Mode != 8 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x28 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2F) {
                if (TheCamera.m_PlayerWeaponMode_Mode == 0x2E) {
                    goto spent_ammo_check;
                }
                s8 slot = m_nActiveWeaponSlot;
                while (true) {
                    slot++;
                    m_nChosenWeapon = slot;
                    if (slot >= 10) {
                        break;
                    }
                    if (m_Weapons[slot].m_eWeaponType != 0 &&
                        FUN_002d0320(&m_Weapons[slot]) != 0) {
                        goto spent_ammo_check;
                    }
                }
                m_nChosenWeapon = 0;
            }
        } else if (FUN_00286408(pad) != 0 && FUN_002a9e08() == 0) {
            if (TheCamera.m_PlayerWeaponMode_Mode != 0x22 &&
                TheCamera.m_PlayerWeaponMode_Mode != 7 &&
                TheCamera.m_PlayerWeaponMode_Mode != 8 &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2F &&
                TheCamera.m_PlayerWeaponMode_Mode != 0x2E) {
                s8 slot = m_nActiveWeaponSlot - 1;
                m_nChosenWeapon = slot;
                do {
                    if (m_nChosenWeapon < 0) {
                        m_nChosenWeapon = 9;
                    }
                    s8 cur = m_nChosenWeapon;
                    if (cur == 0) {
                        break;
                    }
                    if (m_Weapons[cur].m_eWeaponType != 0 &&
                        FUN_002d0320(&m_Weapons[cur]) != 0) {
                        goto spent_ammo_check;
                    }
                    m_nChosenWeapon = cur - 1;
                } while (m_nChosenWeapon != 0);
            }
        }
    }

spent_ammo_check:
    {
        CWeaponInfo* activeInfo =
            reinterpret_cast<CWeaponInfo*>(FUN_00407120(GetWeapon()->m_eWeaponType));
        if (activeInfo->m_eWeaponFire == 0) {
            CWeapon* activeWeapon = GetWeapon();
            if (activeWeapon->m_eWeaponType != 0x24 || activeWeapon->m_nAmmoTotal < 1) {
                goto switch_done;
            }
        } else {
            if ((FUN_00286148(pad) != 0 && GetWeapon()->m_eWeaponType == 0x23) ||
                GetWeapon()->m_nAmmoTotal > 0) {
                goto switch_done;
            }
        }
        if (TheCamera.m_PlayerWeaponMode_Mode == 0x22 ||
            TheCamera.m_PlayerWeaponMode_Mode == 7 ||
            TheCamera.m_PlayerWeaponMode_Mode == 8) {
            return;
        }
        s8 prevSlot = m_nActiveWeaponSlot - 1;
        if (GetWeapon()->m_eWeaponType == 0x24) {
            CPool* vehiclePool = CPools::ms_pVehiclePool;
            CPed* player = static_cast<CPed*>(FUN_0024a430());
            bool foundBomb = false;
            for (s32 idx = vehiclePool->m_nSize - 1; idx != -1; idx--) {
                CAutomobile* vehicle = vehiclePool->GetSlot<CAutomobile>(idx, 0x8C0);
                if (vehicle != NULL && vehicle->m_vehType == 0 &&
                    vehicle->m_pBombRigger == player) {
                    foundBomb = true;
                    CWeapon* activeWeapon = GetWeapon();
                    s32 ammo = activeWeapon->m_nAmmoTotal + 1;
                    if (ammo > 0) {
                        ammo = 1;
                    }
                    activeWeapon->m_nAmmoTotal = ammo;
                    if (vehicle->m_pBlowUpEntity == player &&
                        vehicle->m_nBombTimer == 0 &&
                        (vehicle->m_nFlags260 & 0x4000000000000000ULL) &&
                        vehicle->m_nEntityStatus == 5) {
                        GetWeapon()->m_nAmmoTotal = 0;
                        m_nChosenWeapon = 2;
                        vehicle->m_pBombRigger = NULL;
                        vehicle->m_pBlowUpEntity = NULL;
                        vehicle->m_nBombType = 0;
                    }
                }
            }
            if (!foundBomb && GetWeapon()->m_nAmmoTotal < 1) {
                m_nChosenWeapon = 2;
            }
        } else {
            m_nChosenWeapon = prevSlot;
        }
        if (m_nChosenWeapon < 0) {
            m_nChosenWeapon = 0;
        } else if (m_nChosenWeapon != 6 || m_Weapons[6].m_eWeaponType != 6) {
            while (true) {
                s32 slot = m_nChosenWeapon;
                if (m_Weapons[slot].m_nAmmoTotal > 0 &&
                    slot != 0x11 && slot != 0x10 && slot != 0xC) {
                    break;
                }
                s8 next = m_nChosenWeapon - 1;
                m_nChosenWeapon = next;
                if (next < 0) {
                    m_nChosenWeapon = 0;
                    break;
                }
                if (next == 6 && m_Weapons[6].m_eWeaponType == 6) {
                    break;
                }
            }
        }
    }

switch_done:
    if (m_attachedTo == NULL && m_nChosenWeapon != m_nActiveWeaponSlot &&
        m_nPedState != 0x10 && m_nPedState != 0x16 &&
        m_nPedState != 0x11 && D_00481CF8 == 0) {
        FUN_001dd560(-1000.0f, this);
        FUN_002376a8(this, m_nChosenWeapon);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237048);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_002375CC);

#ifdef NON_MATCHING
void CPlayerPed::SetNewPlayerWeaponMode() {
    s32 mode;
    switch (GetWeapon()->m_eWeaponType) {
    case 0x1C:
        mode = CCam::MODE_M16_1STPERSON;
        break;
    case 0x1E:
    case 0x1F:
        mode = CCam::MODE_SNIPER;
        break;
    case 0x20:
        mode = CCam::MODE_ROCKETLAUNCHER;
        break;
    case 0x25:
        mode = CCam::MODE_HELICANNON_1STPERSON;
        break;
    case 0x26:
        mode = CCam::MODE_CAMERA;
        break;
    case 0x27:
        mode = 0x2F;
        break;
    default:
        if (!m_bForceFreeAim) {
            FUN_00376b98(&TheCamera);
        }
        return;
    }
    FUN_0037c488(&TheCamera, mode, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002375d0);
#endif

extern "C" void FUN_002376a8(void* ped, s32 slot) {
    u8* p = (u8*)ped;
    if (slot != -1) {
        FUN_002376e0(ped, *(s32*)(p + slot * 0x1C + 0x578));
    }
}

#ifdef NON_MATCHING
void CPlayerPed::MakeChangesForNewWeapon(s32 weaponType) {
    if (m_nPedState == 0xC || m_nPedState == 0xD) {
        FUN_00392f10(this);
        FUN_00376b98(&TheCamera);
    }
    FUN_00200238(this, weaponType);
    m_nChosenWeapon = m_nActiveWeaponSlot;
    CWeapon* activeWeapon = GetWeapon();
    s32 ammo = activeWeapon->m_nAmmoTotal;
    CWeaponInfo* activeInfo =
        reinterpret_cast<CWeaponInfo*>(FUN_00407120(activeWeapon->m_eWeaponType));
    if (ammo >= activeInfo->m_nAmountofAmmunition) {
        ammo = activeInfo->m_nAmountofAmmunition;
    }
    activeWeapon->m_nAmmoInClip = ammo;
    activeInfo = reinterpret_cast<CWeaponInfo*>(FUN_00407120(GetWeapon()->m_eWeaponType));
    if (!activeInfo->IsFlagSet(0x40)) {
        FUN_0023a320(this, 0);
    }
    s32 animId = FUN_00476098(FUN_00407120(0x1E), 0x200000) ? 0x37 : 0xD6;
    CAnimBlendAssociation* assoc =
        static_cast<CAnimBlendAssociation*>(FUN_002159a8(this, m_pRwObject, animId));
    if (assoc != NULL) {
        assoc->m_nFlags |= 9;
    }
    FUN_00376b98(&TheCamera);
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002376e0);
#endif

#ifdef NON_MATCHING
void CPlayerPed::ProcessAnimGroups() {
    CVectorAtan2(-TheCamera.m_matrix.up.x, TheCamera.m_matrix.up.y);
    CPad* pad = static_cast<CPad*>(FUN_002852a8(0));
    s32 x = FUN_00285700(pad);
    s32 y = FUN_00285858(static_cast<CPad*>(FUN_002852a8(0)));
    FUN_0044a648((f32)(-x), -(f32)y);
    CWeapon* activeWeapon = GetWeapon();
    s32 weaponType = activeWeapon->m_eWeaponType;
    if (weaponType == 0x20) {
        if (m_animGroup == 0x1F) {
            return;
        }
        m_animGroup = 0x1F;
    } else if (weaponType == 0x13 || weaponType == 0x14 || weaponType == 0x18 ||
               weaponType == 0x19 || weaponType == 0x1A || weaponType == 0x1B ||
               weaponType == 3 || weaponType == 10 || weaponType == 6 || weaponType == 9) {
        if (m_animGroup == 0x20) {
            return;
        }
        m_animGroup = 0x20;
    } else if (weaponType == 0xB || weaponType == 0x21 || weaponType == 0x23) {
        if (m_animGroup == 0x24) {
            return;
        }
        m_animGroup = 0x24;
    } else if (FUN_002cea98(activeWeapon) == 0) {
        if (m_animGroup == 0x1E) {
            return;
        }
        m_animGroup = 0x1E;
        ReApplyMoveAnims();
        return;
    } else {
        if (m_animGroup == 0x21) {
            return;
        }
        m_animGroup = 0x21;
    }
    ReApplyMoveAnims();
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237818);
#endif

extern "C" void FUN_002379c0(void* ped) {
    FUN_003aab80((u8*)ped + 0x900);
}

extern "C" void FUN_002379e0(void* ped) {
    FUN_003aac80((u8*)ped + 0x900);
}

#ifdef NON_MATCHING
void CPlayerPed::DrawNearbyPedMarkers() {
    for (s32 i = 0; i < (s32)m_nNumNearPeds; i++) {
        CPed* nearPed = m_apNearPeds[i];
        if (FUN_001ef4c0(this, nearPed, 0) != 0) {
            CVectorPad pos = nearPed->m_matrix.pos;
            FUN_00318de8(1.0f, &pos, 0x38, 0, 0x10, 0xFF, NULL);
        }
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237a00);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00237ab8(void* ped, void* pad) {
    u8* p = (u8*)ped;
    u8* assoc = (u8*)FUN_002159a8(ped, *(void**)(p + 0x50), 0x8D);
    if (assoc != NULL && *(f32*)(assoc + 0x28) == 0.0f && *(f32*)(p + 0xC64) > 1.5f && pad != NULL) {
        if ((f32)FUN_00285690(pad) != 0.0f || (f32)FUN_002857e8(pad) != 0.0f) {
            u8* newAssoc = (u8*)FUN_00215928(ped, *(void**)(p + 0x50), 0, 0x8A);
            *(u32*)(newAssoc + 0x10) = *(u32*)(assoc + 0x10);
            *(u32*)(newAssoc + 0x24) = *(u32*)(assoc + 0x24);
            *(u32*)(newAssoc + 8) = *(u32*)(assoc + 8);
            FUN_0018ec48(newAssoc, assoc);
            FUN_0018ece8(newAssoc, (void*)FUN_00212d20, ped);
            *(u32*)(assoc + 8) |= 4;
            *(f32*)(assoc + 0x24) = -1000.0f;
            if (*(s32*)(p + 0x8C4) == 0x2B || *(s32*)(p + 0x8C4) == 0x2C) {
                FUN_00392f10(ped);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237ab8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00237c30(void* ped) {
    u8* p = (u8*)ped;
    FUN_001eeeb8(ped);
    u16 cnt = *(u16*)(p + 0x77A);
    for (s32 i = 0; i < (s32)cnt; i++) {
        u8* nearPed = *(u8**)(p + 0x6F8 + i * 4);
        if (*(s32*)(nearPed + 0x8F4) == 1) {
            s32 st = *(s32*)(nearPed + 0x8C4);
            if (st != 0x37 && st != 0x3A && st != 0x39) {
                if (FUN_003c4318(nearPed, ped) == 0) {
                    typedef void (*Fn)(void*);
                    ((Fn)(*(void**)(*(u8**)(nearPed + 0x5C) + 0x54)))(nearPed);
                } else if (*(s32*)(nearPed + 0x8A4) == 0) {
                    FUN_00205c20(nearPed, ped, 5000);
                    *(u64*)(nearPed + 0x1C8) |= 0x40000000ULL;
                    FUN_00218750(nearPed);
                    FUN_001ef918(nearPed, 2);
                } else {
                    if (st == 0x3B || st == 0x3D) {
                        FUN_003021c0(nearPed);
                    }
                    FUN_003bc778(nearPed);
                }
            }
        }
    }

    CVector refPos;
    if (FUN_00219d50(ped) == 0 || *(void**)(p + 0x480) == NULL) {
        refPos.x = *(f32*)(p + 0x30);
        refPos.y = *(f32*)(p + 0x34);
        refPos.z = *(f32*)(p + 0x38);
    } else {
        u8* veh = *(u8**)(p + 0x480);
        refPos.x = *(f32*)(veh + 0x30);
        refPos.y = *(f32*)(veh + 0x34);
        refPos.z = *(f32*)(veh + 0x38);
    }

    CVectorPad pos = *(CVectorPad*)(p + 0x30);
    s16 foundCount = 0;
    s32 vehs[8];
    FUN_00194858(15.0f, &pos, 1, &foundCount, 6, vehs, 0, 1, 0);
    for (s32 i = 0; i < (s32)foundCount; i++) {
        u8* veh = (u8*)vehs[i];
        u32 modelFlag = (u32)((*(u64*)(veh + 0x48) << 0x1C) >> 0x20) & 0x1F;
        if (veh[0x264] != 2 && modelFlag != 0 && modelFlag != 0xD) {
            f32 dx = *(f32*)(veh + 0x30) - refPos.x;
            f32 dy = *(f32*)(veh + 0x34) - refPos.y;
            f32 dz = *(f32*)(veh + 0x38) - refPos.z;
            if (dx * dx + dy * dy + dz * dz > 25.0f) {
                veh[0x216] = 1;
                *(u32*)(veh + 0x200) = D_004CD104 + 5000;
            } else {
                if (*(f32*)(veh + 0x10) * (-dx) + *(f32*)(veh + 0x14) * (-dy) > 0.0f) {
                    veh[0x216] = 2;
                } else {
                    veh[0x216] = 8;
                }
                *(u32*)(veh + 0x200) = D_004CD104 + 2000;
            }
            FUN_00433378(veh);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00237c30);
#endif

extern "C" void* FUN_00237fb0(void* ped) {
    if (*(void**)D_004E4910 != ped) {
        return NULL;
    }
    return D_004E4910;
}

extern "C" void FUN_00237fc8(void* ped) {
    if (*(s32*)((u8*)ped + 0x8C4) == 0xC) {
        FUN_00376b98(D_006F44D0);
    }
}

extern "C" void FUN_00237ff8(void* ped, s64 flag) {
    u8* data = *(u8**)((u8*)ped + 0x554);
    if ((s8)data[0x17] < 0x34) {
        data[0x17]++;
    } else if (flag != 0) {
        if ((s8)data[0x17] < 0x37) {
            data[0x17]++;
        } else {
            data[0x17] = 0x2E;
        }
    }
}

extern "C" void FUN_00238038(void* ped) {
    u8* p = (u8*)ped;
    if ((*(u64*)(p + 0xCC8) & 0x80000000000ULL) && *(s32*)(p + 0xC88) != 0) {
        *(s32*)(p + 0xC88) = 0;
        D_004CD168 = 1.0f;
    }
}

#ifdef NON_MATCHING
extern "C" void FUN_00238078(void* ped) {
    u8* p = (u8*)ped;
    if (((D_004CD124 + 2) & 0xF) == 0) {
        *(u64*)(p + 0xCC8) &= ~0x40000000000000ULL;
        return;
    }
    if (*(u64*)(p + 0xCC8) & 0x40000000000000ULL) {
        return;
    }
    *(u64*)(p + 0xCC8) |= 0x40000000000000ULL;
    CVector tmp;
    FUN_002bf1a8(&tmp);
    void* nodes[32];
    s32 count = 0;
    for (s32 i = 0; i < 6; i++) {
        u8* entry = *(u8**)(p + 0xCEC) + i * 0x20;
        u8* cop = *(u8**)(entry + 0x17E0);
        if (cop == NULL || *(s32*)(cop + 0x8C4) == 0x3A || *(void**)(cop + 0x8A0) != ped) {
            *(s32*)(entry + 0x17D0) = 0;
            *(s32*)(entry + 0x17D4) = 0;
            *(s32*)(entry + 0x17D8) = 0;
            *(s32*)(entry + 0x17E0) = 0;
            *(u64*)(entry + 0x17E0) &= ~0x100000000ULL;
        }
    }

    CVectorPad pos = *(CVectorPad*)(p + 0x30);
    s16 vehCount = 0;
    s32 vehs[8];
    FUN_00194858(18.0f, &pos, 1, &vehCount, 6, vehs, 1, 0, 0);
    for (s32 i = 0; i < (s32)vehCount; i++) {
        f32* veh = (f32*)vehs[i];
        u16 mid = *(u16*)((u8*)veh + 0x56);
        u16* models = (u16*)D_0048A040;
        bool bIsPoliceModel = (mid == models[0x16/2] || mid == models[0x18/2] || mid == models[0x1A/2] ||
                               mid == models[0x1C/2] || mid == models[0xD2/2] || mid == models[0xD4/2] ||
                               mid == models[0xD6/2] || mid == models[0xD8/2] || mid == models[0xDA/2] ||
                               mid == models[0xDC/2] || mid == models[0xDE/2] || mid == models[0xE0/2]);
        if (((*(u64*)(veh + 0x12) & 0xE) == 8 && *((u8*)veh + 0x1DA) != 4) || bIsPoliceModel) {
            f32 sideOff = 0.0f, fwdOff = 0.0f;
            if (mid == models[2/2] || mid == models[0xEA/2]) {
                sideOff = 2.957f; fwdOff = 0.147f;
            } else if (mid == models[0xA/2] || mid == models[0x10/2] || mid == models[0xD0/2]) {
                sideOff = 0.744f;
            } else if (mid == models[0xC/2]) {
                sideOff = 0.043f;
            } else if (mid == models[0xE/2]) {
                sideOff = 1.143f; fwdOff = 0.145f;
            } else if (mid == models[0xE6/2] || mid == models[0xEC/2] || bIsPoliceModel) {
                sideOff = 0.0f;
            } else {
                continue;
            }
            f32 wx = veh[0xC] + fwdOff * veh[4] + sideOff * veh[0];
            f32 wy = veh[0xD] + fwdOff * veh[5] + sideOff * veh[1];
            f32 wz = veh[0xE];
            f32 dx = *(f32*)(p + 0x30) - wx;
            f32 dy = *(f32*)(p + 0x34) - wy;
            f32 dz = *(f32*)(p + 0x38) - wz;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            if (d2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(d2);
                dx *= inv; dy *= inv; dz *= inv;
            } else {
                dx = 1.0f;
            }
            CVectorPad pt;
            pt.x = wx - (dx + dx);
            pt.y = wy - (dy + dy);
            pt.z = wz - (dz + dz);
            FUN_00406ef8(&pt, 0);
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                u8* entry = *(u8**)(p + 0xCEC) + count * 0x20;
                *(u64*)(entry + 0x17E0) |= 0x100000000ULL;
                *(CVectorPad*)(entry + 0x17D0) = pt;
                count++;
            }
        }
    }

    s32 tries = 0;
    s32 n1 = FUN_00268e98(25.0f, D_00487490, p + 0x30, 1, 0x1E, nodes, 1, 0, 0) - 1;
    for (s32 idx = n1; count < 6 && idx >= 0; ) {
        s16* node = (s16*)nodes[idx];
        CVectorPad pt;
        pt.x = (f32)node[0] * 0.125f;
        pt.y = (f32)node[1] * 0.125f;
        pt.z = (f32)(s8)node[2];
        if ((s8)node[2] < 0) pt.z -= 100.0f;
        pt.x += -1.0f + 2.0f * FUN_004080b8();
        pt.y += -1.0f + 2.0f * FUN_004080b8();
        f32 dx = pt.x - *(f32*)(p + 0x30);
        f32 dy = pt.y - *(f32*)(p + 0x34);
        if (sqrtf(dx * dx + dy * dy) > 3.5f) {
            FUN_00406ef8(&pt, 0);
            tries++;
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                u8* entry = *(u8**)(p + 0xCEC) + count * 0x20;
                *(CVectorPad*)(entry + 0x17D0) = pt;
                *(u64*)(entry + 0x17E0) &= ~0x100000000ULL;
                count++;
                tries = 0;
            }
        }
        if (tries > 2 || tries == 0) idx--;
    }

    s32 n2 = FUN_00268e98(30.0f, D_00487490, p + 0x30, 0, 0x1E, nodes, 1, 0, 0) - 1;
    for (s32 idx = n2; count < 6 && idx >= 0; ) {
        s16* node = (s16*)nodes[idx];
        CVectorPad pt;
        pt.x = (f32)node[0] * 0.125f;
        pt.y = (f32)node[1] * 0.125f;
        pt.z = (f32)(s8)node[2];
        if ((s8)node[2] < 0) pt.z -= 100.0f;
        tries++;
        pt.x += -2.0f + 4.0f * FUN_004080b8();
        pt.y += -2.0f + 4.0f * FUN_004080b8();
        f32 dx = pt.x - *(f32*)(p + 0x30);
        f32 dy = pt.y - *(f32*)(p + 0x34);
        if (sqrtf(dx * dx + dy * dy) > 3.5f) {
            FUN_00406ef8(&pt, 0);
            if (FUN_00406e18(-1.0f, &pt, -1, 0) != 0) {
                u8* entry = *(u8**)(p + 0xCEC) + count * 0x20;
                *(CVectorPad*)(entry + 0x17D0) = pt;
                *(u64*)(entry + 0x17E0) &= ~0x100000000ULL;
                count++;
                tries = 0;
            }
        }
        if (tries > 2 || tries == 0) idx--;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238078);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00238bb0(void* ped) {
    u8* p = (u8*)ped;
    if (((D_004CD124 + ((u32)((*(u64*)(p + 0x48) >> 0x36) & 0xFF)) + 7) & 3) == 0) {
        CVectorPad pt;
        FUN_00238eb8(2.0f, ped, (f32*)&pt, p[0xD10]);
        s16 idx = *(s16*)(p + 0xD10);
        if (FUN_0018fc88(p + 0x30, &pt, 1, 1, 0, 1, 0, 0) == 0) {
            *(void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890) = ped;
        } else {
            CVectorPad pt2 = pt;
            void* cur = *(void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890);
            if (FUN_00197908(0.4f, &pt2, (s32)cur, 1, 1, 0, 1, 0, 0) != NULL) {
                *(void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890) = ped;
            } else {
                void** slot = (void**)(*(u8**)(p + 0xCEC) + idx * 4 + 0x1890);
                if (*slot == ped) *slot = NULL;
            }
        }
        s16 next = *(s16*)(p + 0xD10) + 1;
        *(s16*)(p + 0xD10) = next;
        if (next > 5) *(s16*)(p + 0xD10) = 0;
    }

    for (s32 i = 0; i < 6; i++) {
        void** slot = (void**)(*(u8**)(p + 0xCEC) + i * 4 + 0x1890);
        u8* cop = (u8*)*slot;
        if (cop != NULL && cop != ped) {
            if (*(s32*)(cop + 0x8C4) == 0x3A || *(void**)(cop + 0x8A0) != ped) {
                *slot = NULL;
            } else {
                s32 task = *(s32*)(cop + 0x8A4);
                if (task == 8 || task == 9 || task == 0x32) {
                    CVectorPad pt;
                    FUN_00238eb8(2.0f, ped, (f32*)&pt, (u8)i);
                    f32 dx = pt.x - *(f32*)(p + 0x30);
                    f32 dy = pt.y - *(f32*)(p + 0x34);
                    f32 dz = pt.z - *(f32*)(p + 0x38);
                    if (dx * dx + dy * dy + dz * dz > 12.25f) {
                        *slot = NULL;
                    }
                } else {
                    *slot = NULL;
                }
            }
        }
    }

    u8* extra = *(u8**)(p + 0xCEC);
    if (*(void**)(extra + 0x1890) == ped && *(void**)(extra + 0x1894) == ped &&
        *(void**)(extra + 0x1898) == ped && *(void**)(extra + 0x18A0) == ped &&
        *(void**)(extra + 0x18A4) == ped) {
        *(u64*)(p + 0xCC8) |= 0x200000000000ULL;
    } else {
        *(u64*)(p + 0xCC8) &= ~0x200000000000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238bb0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00238eb8(f32 dist, void* ped, f32* outPos, u8 idx) {
    u8* p = (u8*)ped;
    outPos[0] = *(f32*)(p + 0x30);
    outPos[1] = *(f32*)(p + 0x34);
    outPos[2] = *(f32*)(p + 0x38);
    outPos[3] = *(f32*)(p + 0x3C);
    switch (idx) {
    case 0:
        outPos[1] += dist;
        break;
    case 1:
        outPos[0] += dist * 0.8660254f;
        outPos[1] += dist * 0.5f;
        break;
    case 2:
        outPos[0] += dist * 0.8660254f;
        outPos[1] -= dist * 0.5f;
        break;
    case 3:
        outPos[1] -= dist;
        break;
    case 4:
        outPos[0] -= dist * 0.8660254f;
        outPos[1] -= dist * 0.5f;
        break;
    case 5:
        outPos[0] -= dist * 0.8660254f;
        outPos[1] += dist * 0.5f;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238eb8);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00238ff0(void* ped, void* cop) {
    u8* p = (u8*)ped;
    for (s32 i = 0; i < 6; i++) {
        void** slot = (void**)(*(u8**)(p + 0xCEC) + i * 4 + 0x1890);
        if (*slot == cop) {
            *slot = NULL;
            *(s32*)((u8*)cop + 0x6D0) = 0;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00238ff0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_00239040(void* ped) {
    u8* p = (u8*)ped;
    if (D_00489F8C != 0) return;
    u16 cnt = *(u16*)(p + 0x77A);
    for (s32 i = 0; i < (s32)cnt; i++) {
        u8* nearPed = *(u8**)(p + 0x6F8 + i * 4);
        if (nearPed == NULL || *(u32*)(nearPed + 0x6DC) >= D_004CD104) continue;
        if (FUN_00255da8() != 0) continue;
        u16 mid = *(u16*)(nearPed + 0x56);
        if (FUN_002b4590(mid) != 0) {
            f32 dx = *(f32*)(nearPed + 0x30) - *(f32*)(p + 0x30);
            f32 dy = *(f32*)(nearPed + 0x34) - *(f32*)(p + 0x34);
            f32 dz = *(f32*)(nearPed + 0x38) - *(f32*)(p + 0x38);
            f32 nx = -dx, ny = -dy, nz = -dz;
            f32 l2 = nx * nx + ny * ny + nz * nz;
            if (l2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(l2);
                nx *= inv; ny *= inv; nz *= inv;
            } else {
                nx = 1.0f;
            }
            if (nx * *(f32*)(nearPed + 0x10) + ny * *(f32*)(nearPed + 0x14) + nz * *(f32*)(nearPed + 0x18) > 0.707f &&
                *(f32*)(nearPed + 0x10) * *(f32*)(p + 0x10) + *(f32*)(nearPed + 0x14) * *(f32*)(p + 0x14) + *(f32*)(nearPed + 0x18) * *(f32*)(p + 0x18) < -0.707f &&
                dx * dx + dy * dy + dz * dz < 9.0f &&
                *(s32*)(nearPed + 0x8A4) == 0) {
                FUN_003bb670(nearPed, 0x33, ped);
                *(u32*)(nearPed + 0x6DC) = D_004CD104 + 10000;
                FUN_00174a90(nearPed, 0x93);
            }
        } else if (FUN_002b4598(mid) != 0 && FUN_00219d50(ped) != 0 && *(void**)(p + 0x480) != NULL &&
                   FUN_003ea040(*(void**)(p + 0x480)) != 0) {
            u8* veh = *(u8**)(p + 0x480);
            if (*(s32*)(veh + 0x354) == 0) {
                f32 dx = *(f32*)(nearPed + 0x30) - *(f32*)(veh + 0x30);
                f32 dy = *(f32*)(nearPed + 0x34) - *(f32*)(veh + 0x34);
                f32 dz = *(f32*)(nearPed + 0x38) - *(f32*)(veh + 0x38);
                typedef s32 (*HasSeatFn)(void*, s32, s32);
                if (dx * dx + dy * dy + dz * dz < 25.0f &&
                    ((HasSeatFn)(*(void**)(*(u8**)(veh + 0x5C) + 0xB4)))(veh, 10, 0) != 0 &&
                    *(s32*)(nearPed + 0x8A4) == 0) {
                    FUN_003bb670(nearPed, 0x1F, veh);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239040);
#endif

INCLUDE_ASM("asm/nonmatchings/playerped", func_00239398);

extern "C" void* FUN_002393a0(void* ped) {
    return (u8*)ped + 0xD12;
}

#ifdef NON_MATCHING
extern "C" s32 FUN_002393a8(void* ped) {
    if (FUN_00239420(ped) != 0) return 1;
    if (FUN_00239430(ped) != 0) return 1;
    if (FUN_00239440(ped) != 0) return 1;
    if (FUN_002a9e08() != 0) return 1;
    if ((((u8*)ped)[0xD12] >> 4) & 1) return 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002393a8);
#endif

extern "C" u8 FUN_00239420(void* ped) {
    return ((u8*)ped)[0xD12] & 1;
}

extern "C" u8 FUN_00239430(void* ped) {
    return (((u8*)ped)[0xD12] >> 1) & 1;
}

extern "C" u8 FUN_00239440(void* ped) {
    return (((u8*)ped)[0xD12] >> 2) & 1;
}

#ifdef NON_MATCHING
extern "C" void FUN_00239450(void* ped) {
    u8* p = (u8*)ped;
    if ((p[0xD12] >> 4) & 1) {
        u8* veh = *(u8**)(p + 0x480);
        if (veh != NULL) {
            if (*(s32*)(veh + 0x354) == 0) {
                *(f32*)(veh + 0x744) = 1.0f;
            } else {
                *(f32*)(veh + 0x5D4) = 1.0f;
            }
        }
    }
    *(s32*)(p + 0xCF0) = 0;
    p[0xD12] = 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239450);
#endif

extern "C" {
void FUN_002394a8(void) {
}

void FUN_002394b0(void) {
}

void FUN_002394b8(void) {
}

void FUN_002394c0(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/playerped", func_002394C8);

#ifdef NON_MATCHING
extern "C" void FUN_002394d8(void* ped) {
    u8* p = (u8*)ped;
    p[0x788] = 0xFF;
    *(u64*)(p + 0xCC8) |= 0x8000000000000ULL;
    CVectorPad pos;
    FUN_00239888(&pos, ped);
    FUN_00472688(pos.x, pos.y, pos.z, *(void**)(p + 0xCF8));
    u8* ent = *(u8**)(p + 0xCF8);
    CVectorPad camPos;
    FUN_002962d8(&camPos, D_006F4540 + (u32)D_006F4520 * 0x270, ped);
    f32 dx = *(f32*)(ent + 0x30) - camPos.x;
    f32 dy = *(f32*)(ent + 0x34) - camPos.y;
    f32 dz = *(f32*)(ent + 0x38) - camPos.z;
    f32 diff = FUN_003690e0(FUN_003690b0(dx, dy, 0.0f, 0.0f) - FUN_003690b0(*(f32*)(p + 0x10), *(f32*)(p + 0x14), 0.0f, 0.0f));
    if (diff <= -110.0f || diff >= 110.0f) {
        f32 d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 0.0f) {
            f32 inv = 1.0f / sqrtf(d2);
            dx *= inv; dy *= inv; dz *= inv;
        } else {
            dx = 1.0f;
        }
        f32 ang = FUN_0044a648(-dx, dy);
        *(f32*)(p + 0x8E4) = ang;
        *(f32*)(p + 0x8E0) = ang;
    }
    *(u64*)(p + 0x1C8) |= 0x400ULL;
    CVectorPad drawPos = *(CVectorPad*)(ent + 0x30);
    FUN_00318de8(0.8f, &drawPos, 0xFF, 0xFF, 0xFF, 0xFF, ent);
    typedef void (*Fn)(void*, void*);
    ((Fn)(*(void**)(*(u8**)(p + 0x5C) + 0x7C)))(ped, *(void**)(p + 0xCF8));
    D_00486F78 = 1;
    FUN_001d0198(ped, (s32)*(void**)(p + 0xCF8), 0);
    if ((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) && *(void**)(p + 0x480) != NULL && FUN_00219d50(ped) != 0) {
        u8* veh = *(u8**)(p + 0x480);
        *(CVectorPad*)(p + 0xD00) = *(CVectorPad*)(veh + 0x30);
        FUN_00219418(ped, 0);
        FUN_00178770(*(void**)(p + 0x50), 0);
        if (*(s32*)(veh + 0x354) != 6) {
            void* assoc;
            if (FUN_003f3968(veh, 1) == ped || FUN_003f3968(veh, 3) == ped) {
                *(u64*)(p + 0x1D0) |= 0x8000000000000000ULL;
                assoc = FUN_00215928(ped, *(void**)(p + 0x50), 0x3B, 0xF2);
            } else {
                *(u64*)(p + 0x1D0) &= ~0x8000000000000000ULL;
                assoc = FUN_00215928(ped, *(void**)(p + 0x50), 0x3B, 0xEB);
            }
            FUN_0018ece8(assoc, (void*)FUN_002161f8, ped);
        }
        CVectorPad p2;
        FUN_00239888(&p2, ped);
        FUN_00472688(p2.x, p2.y, p2.z, *(void**)(p + 0xCF8));
        *(u64*)(p + 0x1D8) |= 1ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_002394d8);
#endif

#ifdef NON_MATCHING
extern "C" void* FUN_00239888(void* out, void* ped) {
    u8* p = (u8*)ped;
    CVectorPad* res = (CVectorPad*)out;
    u8* wInfo = FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    u8* veh = *(u8**)(p + 0x480);
    if (!((*(u64*)(p + 0xCC8) & 0x8000000000000ULL) && veh != NULL && FUN_00219d50(ped) != 0)) {
        if (*(s32*)(p + 0x8C4) != 0x33) {
            u8* target = *(u8**)(p + 0x820);
            if (target == NULL) {
                CVectorPad bonePos;
                FUN_001d8e20(ped, &bonePos, 6);
                f32 range = *(f32*)(wInfo + 8);
                res->x = bonePos.x + range * *(f32*)(p + 0x10);
                res->y = bonePos.y + range * *(f32*)(p + 0x14);
                res->z = bonePos.z + range * *(f32*)(p + 0x18);
                res->pad = bonePos.pad;
                return out;
            }
            f32 fx = *(f32*)(p + 0x10);
            f32 fy = *(f32*)(p + 0x14);
            f32 fz = *(f32*)(p + 0x18);
            f32 fl2 = fx * fx + fy * fy + fz * fz;
            if (fl2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(fl2);
                fx *= inv; fy *= inv; fz *= inv;
            } else {
                fx = 1.0f;
            }
            f32 tx = *(f32*)(target + 0x30) - *(f32*)(p + 0x30);
            f32 ty = *(f32*)(target + 0x34) - *(f32*)(p + 0x34);
            f32 tz = *(f32*)(target + 0x38) - *(f32*)(p + 0x38);
            f32 tl2 = tx * tx + ty * ty + tz * tz;
            if (tl2 > 0.0f) {
                f32 inv = 1.0f / sqrtf(tl2);
                tx *= inv; ty *= inv; tz *= inv;
            } else {
                tx = 1.0f;
            }
            f32 dot = fx * tx + fy * ty + fz * tz;
            FUN_0044a448(dot);
            CMatrix* pedMat = (CMatrix*)p;
            CMatrix invPedMat;
            invPedMat.right.x = pedMat->right.x; invPedMat.right.y = pedMat->up.x; invPedMat.right.z = pedMat->at.x; invPedMat.right.pad = 0.0f;
            invPedMat.up.x = pedMat->right.y; invPedMat.up.y = pedMat->up.y; invPedMat.up.z = pedMat->at.y; invPedMat.up.pad = 0.0f;
            invPedMat.at.x = pedMat->right.z; invPedMat.at.y = pedMat->up.z; invPedMat.at.z = pedMat->at.z; invPedMat.at.pad = 0.0f;
            invPedMat.pos.x = -(invPedMat.right.x * pedMat->pos.x + invPedMat.up.x * pedMat->pos.y + invPedMat.at.x * pedMat->pos.z);
            invPedMat.pos.y = -(invPedMat.right.y * pedMat->pos.x + invPedMat.up.y * pedMat->pos.y + invPedMat.at.y * pedMat->pos.z);
            invPedMat.pos.z = -(invPedMat.right.z * pedMat->pos.x + invPedMat.up.z * pedMat->pos.y + invPedMat.at.z * pedMat->pos.z);
            invPedMat.pos.pad = 1.0f;

            if (dot >= FUN_0044a0e0(1.9198622f)) {
                f32 lx = invPedMat.right.x * *(f32*)(target + 0x30) + invPedMat.up.x * *(f32*)(target + 0x34) + invPedMat.at.x * *(f32*)(target + 0x38) + invPedMat.pos.x;
                f32 ly = invPedMat.right.y * *(f32*)(target + 0x30) + invPedMat.up.y * *(f32*)(target + 0x34) + invPedMat.at.y * *(f32*)(target + 0x38) + invPedMat.pos.y;
                f32 lz = invPedMat.right.z * *(f32*)(target + 0x30) + invPedMat.up.z * *(f32*)(target + 0x34) + invPedMat.at.z * *(f32*)(target + 0x38) + invPedMat.pos.z;
                f32 ll2 = lx * lx + ly * ly + lz * lz;
                if (ll2 > 0.0f) {
                    f32 inv = 1.0f / sqrtf(ll2);
                    lx *= inv; ly *= inv; lz *= inv;
                } else {
                    lx = 1.0f;
                }
                lx *= 15.0f; ly *= 15.0f; lz *= 15.0f;
                res->x = pedMat->right.x * lx + pedMat->up.x * ly + pedMat->at.x * lz + pedMat->pos.x;
                res->y = pedMat->right.y * lx + pedMat->up.y * ly + pedMat->at.y * lz + pedMat->pos.y;
                res->z = pedMat->right.z * lx + pedMat->up.z * ly + pedMat->at.z * lz + pedMat->pos.z;
            } else {
                f32 lx = invPedMat.right.x * *(f32*)(target + 0x30) + invPedMat.up.x * *(f32*)(target + 0x34) + invPedMat.at.x * *(f32*)(target + 0x38) + invPedMat.pos.x;
                f32 angDeg = (lx < 0.0f) ? 105.0f : -105.0f;
                f32 c = FUN_0044a0e0(angDeg * 0.017453294f);
                f32 s = FUN_0044a2d0(angDeg * 0.017453294f);
                f32 ux = pedMat->up.x * 15.0f;
                f32 uy = pedMat->up.y * 15.0f;
                res->x = c * ux - s * uy + pedMat->pos.x;
                res->y = s * ux + c * uy + pedMat->pos.y;
                res->z = *(f32*)(target + 0x38);
            }
            return out;
        }
    }
    f32 range = *(f32*)(wInfo + 8);
    if (*(u64*)(p + 0xCC8) & 0x10000000000000ULL) {
        res->x = *(f32*)(veh + 0x30) + range * *(f32*)(veh + 0x10);
        res->y = *(f32*)(veh + 0x34) + range * *(f32*)(veh + 0x14);
        res->z = *(f32*)(veh + 0x38) + range * *(f32*)(veh + 0x18);
    } else if (*(s64*)(p + 0x1D0) < 0) {
        res->x = *(f32*)(veh + 0x30) - range * *(f32*)(veh + 0x0);
        res->y = *(f32*)(veh + 0x34) - range * *(f32*)(veh + 0x4);
        res->z = *(f32*)(veh + 0x38) - range * *(f32*)(veh + 0x8);
    } else {
        res->x = *(f32*)(veh + 0x30) + range * *(f32*)(veh + 0x0);
        res->y = *(f32*)(veh + 0x34) + range * *(f32*)(veh + 0x4);
        res->z = *(f32*)(veh + 0x38) + range * *(f32*)(veh + 0x8);
    }
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_00239888);
#endif

extern "C" void FUN_0023a2c8(void* ped) {
    if (!(*(u64*)((u8*)ped + 0x48) & 0x8000000000000ULL)) {
        FUN_00201300(ped);
    }
}

extern "C" void FUN_0023a300(void* ped) {
    FUN_003aac38((u8*)ped + 0x900);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023a320(void* ped, s64 keepTarget) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x550) == 0) {
        typedef void (*ClearTargetFn)(void*, void*);
        typedef u8* (*GetIntelFn)(void*);
        typedef void (*SetPartnerFn)(void*, void*, void*, s32);
        ((ClearTargetFn)(*(void**)(*(u8**)(p + 0x5C) + 0x7C)))(ped, NULL);
        u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
        if (!((*(u32*)(intel + 8) >> 9) & 1)) {
            u8* i2 = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
            ((SetPartnerFn)(*(void**)(*(u8**)(i2 + 0x28) + 0x18)))(i2, ped, NULL, 0);
        }
        FUN_00376b98(D_006F44D0);
        FUN_00318f20();
    }
    FUN_001d0820(ped);
    *(u64*)(p + 0xCC8) &= ~0x8000000000000ULL;
    if (keepTarget == 0) {
        *(s32*)(p + 0xD14) = 0;
    }
    if (*(u64*)(p + 0x1D8) & 1ULL) {
        *(s32*)(p + 0x6B4) = 0;
        *(u64*)(p + 0x1D8) &= ~1ULL;
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a320);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_0023a420(void* ped) {
    u8* p = (u8*)ped;
    s8* wInfo = (s8*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (*wInfo >= 0 && *(s32*)(p + 0x8C4) != 0x11) {
        typedef u8* (*GetIntelFn)(void*);
        typedef s64 (*GetStateFn)(void*, void*);
        u8* intel = ((GetIntelFn)(*(void**)(*(u8**)(p + 0x5C) + 0x70)))(ped);
        if (((GetStateFn)(*(void**)(*(u8**)(intel + 0x28) + 0x10)))(intel, ped) == 5) {
            u8* tgt = *(u8**)(p + 0x820);
            f32 ang = FUN_0044a648(*(f32*)(p + 0x30) - *(f32*)(tgt + 0x30), *(f32*)(tgt + 0x34) - *(f32*)(p + 0x34));
            f32 diff = FUN_00369178(*(f32*)(p + 0x8E0) - ang);
            if (diff < -0.43633235f) {
                diff += 0.43633235f;
            } else if (diff > 0.43633235f) {
                diff -= 0.43633235f;
            } else {
                return;
            }
            *(f32*)(p + 0x8E0) -= diff;
            *(f32*)(p + 0x8E4) -= diff;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a420);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a538(void* ped) {
    u8* p = (u8*)ped;
    s8* wInfo = (s8*)FUN_00407120(*(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578));
    if (*wInfo >= 0 && *(void**)(p + 0x820) != NULL) {
        return true;
    }
    return (*(u64*)(p + 0xCC8) & 0x8000000000000ULL) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a538);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a5a8(void* ped, f32* pos, u8* weap, s64 bCheckAngle) {
    u8* p = (u8*)ped;
    if (bCheckAngle != 0) {
        f32 ang = FUN_0044a648(*(f32*)(p + 0x30) - pos[0], pos[1] - *(f32*)(p + 0x34));
        f32 diff = FUN_00369178(ang - *(f32*)(p + 0x8E0));
        if (diff < 0.0f) diff = -diff;
        s8* wInfo = (s8*)FUN_00407120(*(s32*)(weap + 4));
        if (*wInfo >= 0 && diff > 1.5707964f) {
            return 0;
        }
    }
    s8* wInfo = (s8*)FUN_00407120(*(s32*)(weap + 4));
    if (*wInfo < 0) {
        return 1;
    }
    f32 dx = pos[0] - *(f32*)(p + 0x30);
    f32 dy = pos[1] - *(f32*)(p + 0x34);
    f32 dz = pos[2] - *(f32*)(p + 0x38);
    if (dz < 0.0f) dz = -dz;
    return (dz <= sqrtf(dx * dx + dy * dy)) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a5a8);
#endif

extern "C" void FUN_0023a6d0(void* ped, s32 pedHandle) {
    s32* arr = (s32*)((u8*)ped + 0xC78);
    for (s32 i = 0; i < 4; i++) {
        if (arr[i] == pedHandle) return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (FUN_00471818(D_00487AA4, arr[i]) == 0) {
            arr[i] = pedHandle;
            return;
        }
    }
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
extern "C" s32 FUN_0023a768(void* ped, void* posPtr, void* weapPtr) {
    u8* p = (u8*)ped;
    f32* pos = (f32*)posPtr;
    u8* weap = (u8*)weapPtr;
    if (*(u64*)(p + 0xCC8) & 0x8000000000000ULL) {
        return 0;
    }
    f32 dx = pos[0] - *(f32*)(p + 0x30);
    f32 dy = pos[1] - *(f32*)(p + 0x34);
    f32 dz = pos[2] - *(f32*)(p + 0x38);
    u8* wInfo = FUN_00407120(*(s32*)(weap + 4));
    return (sqrtf(dx * dx + dy * dy + dz * dz) <= *(f32*)(wInfo + 8)) ? 0 : 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a768);
#endif

extern "C" void* func_0023A810(void* ped) {
    if (D_0048A630 != 0) {
        return (u8*)ped + 0x7E0;
    }
    return *(u8**)((u8*)ped + 0xCEC) + 4;
}

extern "C" void* func_0023A838(void* ped) {
    if (D_0048A630 != 0) {
        return (u8*)ped + 0x7E0;
    }
    return *(u8**)((u8*)ped + 0xCEC) + 4;
}

extern "C" void* FUN_0023a860(void* ped) {
    return *(u8**)((u8*)ped + 0xCEC) + 0x9C;
}

#ifdef NON_MATCHING
extern "C" s32 FUN_0023a870(f32 amount, void* ped, s64 drain) {
    u8* p = (u8*)ped;
    if (drain == 0) {
        f32 s = *(f32*)(p + 0xCD0) + D_004CD110 * amount * 0.5f;
        if (s > *(f32*)(p + 0xC68)) s = *(f32*)(p + 0xC68);
        *(f32*)(p + 0xCD0) = s;
        return 0;
    }
    if (*(s32*)(D_004E4A78 + (u32)D_004CD128 * 0x190) != 0 ||
        (*(u64*)(p + 0xCC8) & 0x80000000000ULL) || amount == 0.0f) {
        return 1;
    }
    if (*(f32*)(p + 0xCD0) > -100.0f) {
        f32 s = *(f32*)(p + 0xCD0) - D_004CD110 * amount;
        if (s < -100.0f) s = -100.0f;
        *(f32*)(p + 0xCD0) = s;
        return 1;
    }
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a870);
#endif

#ifdef NON_MATCHING
extern "C" f32 FUN_0023a948(void* ped, s32 type) {
    u8* p = (u8*)ped;
    void* pad = FUN_00230328();
    bool bCanSprint = false;
    if (!(*(u64*)(p + 0xCC8) & 0x2000000000000ULL)) {
        if (*(f32*)(p + 0x4F8) > 0.0f || *(f32*)(p + 0xCD0) > 0.0f) {
            bCanSprint = true;
        }
    }
    f32* tbl = (f32*)(D_00486F90 + type * 0x20);
    if (FUN_002861f0(pad) != 0 && bCanSprint) {
        f32 s = *(f32*)(p + 0x4F8) + tbl[0];
        if (s > tbl[4]) s = tbl[4];
        *(f32*)(p + 0x4F8) = s;
    } else if (FUN_00286580(pad) != 0 && bCanSprint) {
        f32 s = *(f32*)(p + 0x4F8) - tbl[1] * D_004CD110;
        if (s < 1.0f) s = 1.0f;
        *(f32*)(p + 0x4F8) = s;
    } else if (*(f32*)(p + 0x4F8) > 0.0f) {
        f32 s = *(f32*)(p + 0x4F8) - tbl[2] * D_004CD110;
        if (s < 0.0f) s = 0.0f;
        *(f32*)(p + 0x4F8) = s;
    }

    f32 energy = *(f32*)(p + 0x4F8);
    f32 mult = 0.0f;
    f32 drainRate = 1.0f;
    if (energy > tbl[3]) {
        mult = energy / tbl[3];
        drainRate = tbl[6];
    } else if (energy > 0.0f && bCanSprint) {
        mult = 1.0f;
        drainRate = tbl[5];
    }
    if (mult > 0.0f) {
        if (FUN_0023a870(drainRate, ped, 1) != 0) {
            f32 extra = mult - 1.0f;
            if (extra < 0.0f) extra = 0.0f;
            return tbl[7] * extra + 1.0f;
        }
        *(f32*)(p + 0x4F8) = 0.0f;
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023a948);
#endif

#ifdef NON_MATCHING
extern "C" f32 FUN_0023ab80(void* ped, s32 type) {
    f32 energy = *(f32*)((u8*)ped + 0x4F8);
    if (energy <= 5.0f) {
        return (energy > 0.0f) ? 1.0f : 0.0f;
    }
    f32 extra = energy * 0.2f - 1.0f;
    if (extra < 0.0f) extra = 0.0f;
    f32* tbl = (f32*)(D_00486F90 + type * 0x20);
    return tbl[7] * extra + 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ab80);
#endif

extern "C" void* FUN_0023ac08(void* ped) {
    return *(void**)((u8*)ped + 0xCF8);
}

#ifdef NON_MATCHING
extern "C" void FUN_0023ac10(void* ped) {
    u8* p = (u8*)ped;
    s32 wt = *(s32*)(p + *(s8*)(p + 0x789) * 0x1C + 0x578);
    if (wt == 0x18 || wt == 0x19 || wt == 0x1A || wt == 0x1B) {
        u8* tgt = (u8*)FUN_0023ac08(ped);
        if (*(s32*)(*(u8**)(p + 0x480) + 0x354) == 6) {
            FUN_00217188(ped, tgt + 0x30);
        } else {
            FUN_00216b60(ped, tgt + 0x30);
        }
    } else if (*(u64*)(p + 0x1D8) & 1ULL) {
        FUN_00217950(ped);
        FUN_0023a320(ped, 0);
        FUN_001f0e48(ped);
        FUN_00219340(ped, 0x33);
        FUN_002190c0(ped, 0x33);
        FUN_0037bf30(D_006F44D0);
    }
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ac10);
#endif

#ifdef NON_MATCHING
extern "C" s32 FUN_0023ad18(void* ped) {
    return 0;
}
#else
asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", FUN_0023ad18);
#endif

extern "C" void FUN_0023ad28(void* ped, void* ent) {
    u8* p = (u8*)ped;
    FUN_001fa3d8(ped, ent);
    if (D_00489F80 == 0 && ent != NULL) {
        if (*(void**)(p + 0xD14) != NULL) {
            FUN_0036d4f8(*(void**)(p + 0xD14), p + 0xD14);
        }
        *(void**)(p + 0xD14) = ent;
        FUN_0036d480(ent, p + 0xD14);
    }
}

extern "C" u8 FUN_0023ada0(void* ped) {
    return (((u8*)ped)[0xD12] >> 5) & 1;
}

extern "C" {
void FUN_0023adb0(void) {
}

void FUN_0023adb8(void) {
}
}

extern "C" void FUN_0023adc0(void* ped) {
    *(u64*)((u8*)ped + 0xCC8) &= ~0x8000000000000ULL;
}

extern "C" void* FUN_0023adf0(void* ped) {
    return *(u8**)((u8*)ped + 0xCEC) + 0xB0;
}

asm(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/playerped", func_0023AE00);

extern "C" s32 FUN_0023ae08(void* ped) {
    u32* assoc = (u32*)**(u32***)(*(u8**)((u8*)ped + 0x50) + 0x18);
    while (assoc != NULL) {
        if ((assoc[2] & 0x40000) == 0) {
            assoc = (u32*)assoc[0];
            continue;
        }
        if (!(assoc[2] & 0x10)) {
            return 1;
        }
        assoc = (u32*)assoc[0];
    }
    return 0;
}
