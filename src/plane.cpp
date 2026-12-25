#include "common.h"
#include "CPlane.h"
#include "CModelInfo.h"
#include "CTimer.h"
#include "CPool.h"
#include "CCamera.h"
#include "CPad.h"
#include "CPed.h"
#include "CCutsceneMgr.h"
#include "General.h"

extern f32 ms_fTimeStep __asm__("D_004CD110");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern f32 D_0048A208[];
extern s16 D_0048A23A;
extern f32 D_0048A23C;
extern f32 D_0048A240;
extern f32 D_0048A244;
extern f32 D_0048A248;
extern f32 D_0048A254;
extern f32 D_0048A258;
extern f32 D_0048A25C;
extern u32 D_0048A260;
extern f32 D_0048A264;
extern f32 D_0048A268;
extern f32 D_0048A26C;
extern f32 D_0048A270;
extern CVector D_00711F60;
extern void* D_00491848[];


struct CPlaneFrame {
    u8 m_pad00[0x40]; // RwFrame header + modelling matrix
    f32 x;            // 0x40
    f32 y;            // 0x44
    f32 z;            // 0x48
};

extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u32 PropertyDamage __asm__("D_004CD150");
extern s32 CCarCtrl_NumAmbulancesOnDuty __asm__("D_0048A980");
extern s32 CCarCtrl_NumFiretrucksOnDuty __asm__("D_0048A984");
extern s16 D_0048A238;
extern s16 D_0048A23A;
extern f32 D_0048A234;
extern f32 D_0048A24C;
extern f32 D_0048A250;
extern f32 D_0048A274;
extern f32 D_0048A278;
extern f32 D_0048A27C;
extern f32 D_0048A280;
extern f32 D_0048A284;
extern f32 D_0048A288;
extern f32 gPlaneMinDamageImpulse __asm__("D_0048A28C");
extern f32 gPlaneDamageBaseMass __asm__("D_0048A290");
extern f32 gPlaneBlowUpImpulse __asm__("D_0048A294");
extern s32 D_0048A230;
extern s32 D_0048A228;
extern u32 D_0048A22C;
extern s32 D_004CD664;
extern s32 CGame_currArea __asm__("D_00489F7C");
extern CCutsceneMgr* gGameState __asm__("D_0048F820");
extern char D_004C2B78[];
extern s32 gPlayers[] __asm__("D_004E4910");
extern u8 gFireManager[] __asm__("D_0051D7D0");

extern "C" {
    void GetFirstVisibleAtomicCallback(void) __asm__("func_001337C8");
    CPlane* CAutomobile_Construct(CPlane* self, s32 id, u8 createdBy, s32 a) __asm__("FUN_001337f0");
    RwObject* GetFirstObject(void* node) __asm__("FUN_0019b298");
    void FUN_00394ba0(void* mi, s32 wheel, void* out, s32 flag);
    void CVehicle_SetHandbrake(void* veh, s32 on) __asm__("FUN_003f3718");
    void* FUN_0024a430(void);
    void* FUN_0024a2d0(void);
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    s32 CAutomobile_VehicleDamage(f32 impulse, void* self, u16 damagedPiece, void* damager, void* coors, void* dir, s32 weapon) __asm__("FUN_00136c10");
    void CAutomobile_dmgDrawCarCollidingParticles(f32 amount, void* self, void* pos) __asm__("FUN_00136868");
    void FUN_003f4af8(void* dm);
    void CAutomobile_SetBumperDamage(CAutomobile* self, s32 nodeId, s32 panel, s32 a) __asm__("FUN_00137e28");
    void CAutomobile_SetDoorDamage(CAutomobile* self, s32 nodeId, s32 door, s32 a) __asm__("FUN_00137ff8");
    s32 FUN_00138280(void* self, s32 nodeId, s32 unk);
    void RwFrameForAllObjects(void* frame, void* cb, void* data) __asm__("FUN_001b47a0");
    void CamShake(void* cam, f32 r, f32 x, f32 y, f32 z) __asm__("FUN_00376a28");
    void FUN_003e9568(void* self, void* culprit, CVectorPad pos);
    void FUN_0014e228(void* self, u64 val);
    void CVehicle_ChangeLawEnforcerState(void* self, s32 a) __asm__("FUN_003ea0e0");
    void CFireManager_StartFireOnEntity(f32 r, void* data, void* a, void* b, s32 c, s32 d) __asm__("FUN_002bd7c8");
    void RegisterCarBlownUpByPlayer(void* self) __asm__("FUN_002aa058");
    void CExplosion_AddExplosion(void* creator, void* target, s32 type, void* pos, s32 radius, s32 a, s32 b, s32 c) __asm__("FUN_002e1140");
}

struct CPlaneLinkNode {
    u32 m_pad00;             // 0x00
    CPlaneLinkNode* m_pNext; // 0x04
};

struct CPlaneLinkList {
    u32 m_pad00;             // 0x00
    CPlaneLinkNode* m_pHead; // 0x04
    CPlaneLinkNode* m_pTail; // 0x08

    void PushFront(CPlaneLinkNode* node) {
        node->m_pNext = m_pHead;
        if (m_pHead == NULL) {
            m_pTail = node;
        }
        m_pHead = node;
    }
};

struct CPlaneLinkListOwner {
    u32 m_pad00;             // 0x00
    CPlaneLinkList m_list;   // 0x04
};

extern CPlaneLinkListOwner* D_0048A298;

extern u16 ms_nCurrentScanCode __asm__("D_00486468");

extern "C" {
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void CColSphere_Set(f32 r, void* out, void* pos, s32 a, s32 b) __asm__("FUN_0031a1e0");
    s32 CWorld_GetIsLineOfSightClear(CVectorPad* p1, CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    void FUN_0013a0a0(void* self);
    void UpdateWakeTrail(u16* p, void* veh) __asm__("FUN_0035aeb8");
    void CAutomobile_Destruct(void* self, s32 inChrg) __asm__("FUN_001344d0");
    void* FUN_002bd148(s32 size);
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    void CVehicle_DeleteFromPool(void* self) __asm__("FUN_003e6910");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    void FUN_003ea6c8(f32, f32, f32, f32, void*, s32);
    f32 FUN_003f3410(void* self);
    void SetPlaneDefaultVector(s32 enabled, s32 key) __asm__("FUN_003f9d50");
    s32 CPad_GetSteeringLeftRight(void* pad) __asm__("FUN_002852c0");
    s32 CPad_GetSteeringUpDown(void* pad) __asm__("FUN_00285460");
    u32 CPad_GetLookRight(void* pad) __asm__("FUN_00285ab0");
    s32 CPad_GetLookLeft(void* pad) __asm__("FUN_00285940");
    s32 FUN_00285fa0(void* pad);
    s32 CPad_GetAccelerate(void* pad) __asm__("FUN_002861d0");
    s32 CPad_GetBrake(void* pad) __asm__("FUN_00286030");
    s32 FUN_00285518(void* pad);
    void FUN_00237c30(void* ped);
    void FUN_003562c0(void* phys, const CVectorPad* vel);
    void CVehicle_PreRenderNoOp(void* self) __asm__("FUN_003ef900");
    void FUN_00152a60(void* self);
    void FUN_00140b28(void* self);
    void HeliDustGenerate(f32 radius, f32 zOff, void* self, s32 count) __asm__("FUN_003ef3b8");
    f32 Asin(f32 x) __asm__("FUN_0044a548");
    f32 PowF(f32 base, f32 exp) __asm__("FUN_0044aa28");
    void DestroyRwMatrix(void* mat) __asm__("FUN_002c04c8");
    void FUN_003f2380(f32 angle, void* frame, s32 axis, s32 reset);
    void CVehicle_SetAtomicFlagCB(void* self, RwObject* obj, s32 alpha) __asm__("FUN_003eee30");
    void CVehicle_UpdateVisualDamage(void* veh, s32 type) __asm__("FUN_0038a118");
    s32 CountFlyingVehicles(void) __asm__("FUN_003f8c40");
    bool IsCameraInPlaneNoSpawnZone(void) __asm__("FUN_003f8ce0");
    bool IsCameraInAirfieldZone(void) __asm__("FUN_003f8eb8");
    void FindPlaneSpawnPosition(CVectorPad* outPos, CVectorPad* outTarget, f32* outHeading, f32* outZOffset, s32 bBig) __asm__("FUN_003f88b8");
    s32 CStreaming_HasModelLoaded(s32 model) __asm__("FUN_003cba78");
    void CStreaming_RequestModel(s32 model, s32 flags, const char* name) __asm__("FUN_003cb900");
    void SetModelIsDeletable(s32 model) __asm__("FUN_003cbeb8");
    void SetModelTxdIsDeletable(s32 model) __asm__("FUN_003cbee0");
    void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
    CVehicle* CEmpireAircraft_Construct(void* mem, s32 id, u8 createdBy) __asm__("FUN_002e62e8");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* ent) __asm__("FUN_00472688");
    void SetVehicleMatrixHeading(f32 angle, CMatrix* mat) __asm__("FUN_003f2918");
    f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
    void CCarCtrl_JoinCarWithRoadSystem(CVehicle* veh) __asm__("FUN_0043b580");
    void CWorld_Add(CEntity* ent) __asm__("FUN_0018f8f8");
    void SetFrictionMoveSpeed(CPhysical* phys, f32 x, f32 y, f32 z) __asm__("FUN_00356288");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    s32 GetVehicleAppearance(void* veh) __asm__("FUN_003e6938");
}

extern "C" {

s32 FUN_003f4600(void* self, s32 component, u32* group, u8* subComp);
void FUN_003f46a8(void* self);
void FUN_003f4700(void* self, u32 light, u32 status);
s32 FUN_003f4730(void* self, u32 light);
void FUN_003f4748(void* self, u32 panel, u32 status);
s32 FUN_003f4778(void* self, u32 panel);
void CDamageManager_SetWheelStatus(void* self, s32 wheel, u8 status) __asm__("FUN_003f4790");
s32 CDamageManager_GetWheelStatus(void* self, s32 wheel) __asm__("FUN_003f47a0");
void CDamageManager_SetDoorStatus(void* self, s32 door, u32 status) __asm__("FUN_003f47b0");
s32 CDamageManager_GetDoorStatus(void* self, s32 door) __asm__("FUN_003f4818");
void FUN_003f4828(void* self, u32 status);
u8 FUN_003f4848(void* self);
s32 FUN_003f4850(void* self, u8 door);
s32 FUN_003f48c0(void* self, u8 panel);
s32 FUN_003f4920(void* self, u8 wheel);
void FUN_003f4bc0(void* self, s32 idx, u32 status);
s32 FUN_003f4bf0(void* self, s32 idx);
s32 FUN_003f4c08(void* self, u8 idx);

}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CDamageManager::GetComponentGroup(s32 component, u32* group, u8* subComp) {
    *subComp = 0xFE;
    if (component >= 0xB) {
        *group = (component >= 0x10) ? 0 : 5;
        *subComp = component - 0xB;
        return true;
    } else if (component >= 5) {
        if (component == 5) {
            *group = 3;
        } else if (component == 6) {
            *group = 4;
        } else {
            *group = 2;
        }
        *subComp = component - 5;
        return true;
    } else if (component > 0) {
        *group = 1;
        *subComp = component - 1;
        return true;
    } else if (component >= 0) {
        *group = 6;
        *subComp = 0;
        return true;
    }
    return false;
}

void CDamageManager::ResetDamageStatus(void) {
    m_nEngineStatus = 0;
    for (s32 i = 3; i >= 0; i--) {
        m_anWheelStatus[i] = 0;
    }
    for (s32 i = 5; i >= 0; i--) {
        m_anDoorStatus[i] = 0;
    }
    m_nLightStatus = 0;
    m_nPanelStatus = 0;
}

void CDamageManager::SetLightStatus(u32 light, u32 status) {
    u32 shift = (light << 1) & 0xFF;
    m_nLightStatus = (m_nLightStatus & ~(3u << shift)) | (status << shift);
}
#else
extern "C" {

s32 FUN_003f4600(void* self, s32 component, u32* group, u8* subComp) {
    *subComp = 0xFE;
    if (component >= 0xB) {
        if (component >= 0x10)
            *group = 0;
        else
            *group = 5;
        *subComp = component - 0xB;
        return 1;
    } else if (component >= 5) {
        if (component == 5)
            *group = 3;
        else if (component == 6)
            *group = 4;
        else
            *group = 2;
        *subComp = component - 5;
        return 1;
    } else if (component > 0) {
        *group = 1;
        *subComp = component - 1;
        return 1;
    } else if (component >= 0) {
        *group = 6;
        *subComp = 0;
        return 1;
    }
    return 0;
}

void FUN_003f46a8(void* self) {
    u8* p = (u8*)self;
    p[5] = 0;
    {
        u8* q = p + 9;
        for (s32 i = 3; i >= 0; i--) {
            *q = 0;
            q--;
        }
    }
    {
        s32 i = 5;
        u8* q = p + 0xF;
        for (; i >= 0; i--) {
            *q = 0;
            q--;
        }
    }
    *(u32*)(p + 0x10) = 0;
    *(u32*)(p + 0x14) = 0;
}

void FUN_003f4700(void* self, u32 light, u32 status) {
    u8* p = (u8*)self;
    u32 shift = (light << 1) & 0xFF;
    *(u32*)(p + 0x10) = (*(u32*)(p + 0x10) & ~(3u << shift)) | (status << shift);
}

}
#endif

#ifdef NON_MATCHING
s32 CDamageManager::GetLightStatus(s32 light) {
    return (m_nLightStatus >> (light << 1)) & 3;
}

void CDamageManager::SetPanelStatus(u32 panel, u32 status) {
    u32 shift = (panel << 2) & 0xFF;
    m_nPanelStatus = (m_nPanelStatus & ~(0xFu << shift)) | (status << shift);
}

s32 CDamageManager::GetPanelStatus(s32 panel) {
    return (m_nPanelStatus >> (panel << 2)) & 0xF;
}
#else
extern "C" {

s32 FUN_003f4730(void* self, u32 light) {
    return (*(u32*)((u8*)self + 0x10) >> (light << 1)) & 3;
}

void FUN_003f4748(void* self, u32 panel, u32 status) {
    u8* p = (u8*)self;
    u32 shift = (panel << 2) & 0xFF;
    *(u32*)(p + 0x14) = (*(u32*)(p + 0x14) & ~(0xFu << shift)) | (status << shift);
}

s32 FUN_003f4778(void* self, u32 panel) {
    return (*(u32*)((u8*)self + 0x14) >> (panel << 2)) & 0xF;
}

}
#endif

#ifdef NON_MATCHING
void CDamageManager::SetWheelStatus(s32 wheel, s32 status) {
    m_anWheelStatus[wheel] = status;
}

s32 CDamageManager::GetWheelStatus(s32 wheel) {
    return m_anWheelStatus[wheel];
}

void CDamageManager::SetDoorStatus(s32 door, s32 status) {
    m_anDoorStatus[door] = status;
    if (m_bSmashedDoorDoesntClose == 0) {
        return;
    }
    if (((m_bSmashedDoorDoesntClose & 1) != 0 && door == 0 && status == 1) ||
        ((m_bSmashedDoorDoesntClose & 2) != 0 && door == 1 && status == 2)) {
        m_anDoorStatus[door]++;
    }
}
#else
extern "C" {

void FUN_003f4790(void* self, s32 wheel, u8 status) {
    *(u8*)((u8*)self + wheel + 6) = status;
}

s32 FUN_003f47a0(void* self, s32 wheel) {
    return *(u8*)((u8*)self + wheel + 6);
}

void FUN_003f47b0(void* self, s32 door, u32 status) {
    u8* p = (u8*)self;
    *(u8*)((u8*)self + door + 10) = status;
    if (p[4] == 0)
        return;
    if ((p[4] & 1) == 0) {
    } else if (door == 0) {
        if (status == 1)
            goto inc;
    }
    if ((p[4] & 2) == 0)
        return;
    if (door != 1)
        return;
    if (status != 2)
        return;
inc:
    u8* q = p + 10;
    q[door] = q[door] + 1;
}

}
#endif

#ifdef NON_MATCHING
s32 CDamageManager::GetDoorStatus(s32 door) {
    return m_anDoorStatus[door];
}

void CDamageManager::SetEngineStatus(s32 status) {
    if ((u32)status > 0xFA) {
        m_nEngineStatus = 0xFA;
    } else {
        m_nEngineStatus = status;
    }
}

u8 CDamageManager::GetEngineStatus(void) {
    return m_nEngineStatus;
}
#else
extern "C" {

s32 FUN_003f4818(void* self, s32 door) {
    return *(u8*)((u8*)self + door + 10);
}

void FUN_003f4828(void* self, u32 status) {
    u8* p = (u8*)self;
    if (status > 0xFA)
        p[5] = 0xFA;
    else
        p[5] = status;
}

u8 FUN_003f4848(void* self) {
    return ((u8*)self)[5];
}

}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CDamageManager::ProgressDoorDamage(u8 door) {
    s32 status = GetDoorStatus(door);
    if (status == 3) {
        return false;
    }
    SetDoorStatus(door, status + 1);
    return true;
}
#else
extern "C" {

s32 FUN_003f4850(void* self, u8 door) {
    s32 status = CDamageManager_GetDoorStatus(self, door);
    if (status == 3)
        return 0;
    CDamageManager_SetDoorStatus(self, door, status + 1);
    return 1;
}

}
#endif

#ifdef NON_MATCHING
bool CDamageManager::ProgressEngineDamage(f32 unused) {
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f48b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CDamageManager::ProgressPanelDamage(s32 panel) {
    u8 status = (u8)GetPanelStatus(panel);
    if (status == 3) {
        return false;
    }
    SetPanelStatus(panel, (u8)(status + 1));
    return true;
}

bool CDamageManager::ProgressWheelDamage(u8 wheel) {
    u8 status = (u8)GetWheelStatus(wheel);
    if (status == 2) {
        return false;
    }
    SetWheelStatus(wheel, (u8)(status + 1));
    return true;
}
#else
extern "C" {

s32 FUN_003f48c0(void* self, u8 panel) {
    u8 status = (u8)FUN_003f4778(self, panel);
    if (status == 3)
        return 0;
    FUN_003f4748(self, panel, (u8)(status + 1));
    return 1;
}

s32 FUN_003f4920(void* self, u8 wheel) {
    u8 status = CDamageManager_GetWheelStatus(self, wheel);
    if (status == 2)
        return 0;
    CDamageManager_SetWheelStatus(self, wheel, (u8)(status + 1));
    return 1;
}

}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CDamageManager::ApplyDamage(s32 component, f32 damage, f32 unused) {
    u32 group;
    u8 subComp;

    FUN_003f4600(this, component, &group, &subComp);
    damage *= D_0048A208[group];
    if (component == 0xF) {
        damage *= 0.6f;
    }
    if (damage > 150.0f) {
        switch (group) {
        case 1:
            FUN_003f4920(this, subComp);
            return true;
        case 3:
            if (damage > 220.0f) {
                ProgressEngineDamage(unused);
            }
        case 2:
        case 4:
            FUN_003f4850(this, subComp);
            return true;
        case 5:
            FUN_003f4700(this, subComp, 1);
        case 0:
            if (damage > 220.0f && ((u32)(component - 0xB) < 2 || component == 0xF)) {
                ProgressEngineDamage(unused);
            }
            FUN_003f48c0(this, subComp);
        default:
            return true;
        }
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4980);
#endif

#ifdef NON_MATCHING
void CDamageManager::FuckCarCompletely(void) {
    for (s32 i = 3; i >= 0; i--) {
        m_anWheelStatus[i] = 2;
    }
    for (s32 i = 5; i >= 0; i--) {
        m_anDoorStatus[i] = 3;
    }
    for (s32 i = 0; i < 3; i++) {
        FUN_003f48c0(this, 0x10);
        FUN_003f48c0(this, 0x11);
    }
    m_nLightStatus = 0;
    m_nPanelStatus = 0;
    FUN_003f4828(this, 0xFA);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4af8);
#endif

#ifdef NON_MATCHING
void CDamageManager::SetPlanePanelStatus(s32 panel, u32 status) {
    u32 shift = ((panel - 0xC) << 1) & 0xFE;
    m_nPanelStatus = (m_nPanelStatus & ~(3u << shift)) | (status << shift);
}

s32 CDamageManager::GetPlanePanelStatus(s32 panel) {
    return (m_nPanelStatus >> ((panel - 0xC) << 1)) & 3;
}

bool CDamageManager::ProgressPlanePanelDamage(u8 panel) {
    u8 status = (u8)GetPlanePanelStatus(panel);
    if (status == 2)
        return false;
    SetPlanePanelStatus(panel, (u8)(status + 1));
    return true;
}
#else
extern "C" {

void FUN_003f4bc0(void* self, s32 idx, u32 status) {
    u8* p = (u8*)self;
    u32 shift = ((idx - 0xC) << 1) & 0xFE;
    *(u32*)(p + 0x14) = (*(u32*)(p + 0x14) & ~(3u << shift)) | (status << shift);
}

s32 FUN_003f4bf0(void* self, s32 idx) {
    return (*(u32*)((u8*)self + 0x14) >> ((idx - 0xC) << 1)) & 3;
}

s32 FUN_003f4c08(void* self, u8 idx) {
    u8 status = (u8)FUN_003f4bf0(self, idx);
    if (status == 2)
        return 0;
    FUN_003f4bc0(self, idx, (u8)(status + 1));
    return 1;
}

}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
CPlane* CPlane::Construct(s32 id, u8 createdBy) {
    CAutomobile_Construct(this, id, createdBy, 1);
    m_vtable = D_00491848;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(id);
    m_vehType = 5;
    m_fUnk830 = 1.0f;
    m_fUnk840 = 15.0f;
    m_fUnk844 = 25.0f;
    m_fUnk848 = 20.0f;
    m_fUnk8A0 = -1.0f;
    m_vecPropDamage.x = 0.0f;
    m_vecPropDamage.y = 0.0f;
    m_vecPropDamage.z = 0.0f;
    m_fPropSpeed = 0.0f;
    m_fRotorSpeed = 0.0f;
    m_fRotorRotation = 0.0f;
    m_fLandingGearStatus = 0.0f;
    m_nUnk838 = 0;
    m_fUnk83C = 0.0f;
    m_fUnk84C = 0.0f;
    m_fUnk850 = 0.0f;
    m_nUnk854 = 0;
    m_nUnk858 = 0;
    m_nUnk834 = 0;

    CVehicleModelInfo* modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((modelInfo->m_nVehicleFlags & 0x40) != 0) {
        u16* pCounter = (u16*)FUN_002bd148(0x184);
        pCounter[0] = 0;
        // (retail clears the remaining 31 entries with an empty loop)
        m_pUnk2CC = pCounter;
    }
    modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    bool isHeli = (modelInfo->m_nVehicleFlags & 0x40) != 0;
    if (!isHeli) {
        m_nPhysicalFlags |= 0x80000000000000ULL;
    }
    m_bIsBig = true;

    CDoor* door = &m_aDoors[DOOR_FRONT_LEFT];
    if (id == -0x3D7 || id == -0x3D4 || id == -0x3D5) {
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_FRONT_LEFT, DOOR_STATUS_OK);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 1;
        door->m_fOpenAngle = 1.8849558f;
        door->m_nDirn = 0;
    } else if (id == -0x3D3) {
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_FRONT_LEFT, DOOR_STATUS_OK);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 1;
        door->m_fOpenAngle = -2.3561945f;
        door->m_nDirn = 0;
        GetFirstObject(m_aCarNodes[CAR_WHEEL_LF])->flags = 0;
    } else if (id == -0x3D0) {
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_FRONT_LEFT, DOOR_STATUS_OK);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 2;
        door->m_fOpenAngle = -1.2566371f;
        door->m_nDirn = 0;
    } else if (!isHeli && id == -0x3D6) {
        CDamageManager_SetDoorStatus(&m_damageManager, DOOR_FRONT_LEFT, DOOR_STATUS_OK);
        door->m_fClosedAngle = 0.0f;
        door->m_nAxis = 1;
        door->m_fOpenAngle = 1.8849558f;
        door->m_nDirn = 0;
        GetFirstObject(m_aCarNodes[CAR_WHEEL_LB])->flags = 0;
        GetFirstObject(m_aCarNodes[CAR_WHEEL_RB])->flags = 0;
    }

    for (s32 i = 0; i < 4; i++) {
        CVectorPad a, b;
        mi->GetWheelPosn(i, a, 0);
        mi->GetWheelPosn(i, b, 1);
        m_aWheelPosition[i] = (m_aWheelPosition[i] - a.z) + b.z;
    }

    m_nUnk86C = 0x10;
    m_nPropSoundCounter = 0;
    m_nUnk870 = 0;
    m_nUnk874 = 0;
    if (m_nModelIndex == -0x3D7) {
        m_nHydraulicTimer = D_0048A238;
    }
    RwObject* rwObject;
    if ((rwObject = GetFirstObject(m_aCarNodes[CAR_WHEEL_LF])) != NULL) rwObject->flags = 0;
    if ((rwObject = GetFirstObject(m_aCarNodes[CAR_WHEEL_RF])) != NULL) rwObject->flags = 0;
    if ((rwObject = GetFirstObject(m_aCarNodes[CAR_WHEEL_LB])) != NULL) rwObject->flags = 0;
    if ((rwObject = GetFirstObject(m_aCarNodes[CAR_WHEEL_RB])) != NULL) rwObject->flags = 0;
    CVehicle_SetHandbrake(this, 1);
    return this;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f4c68);
#endif

#ifdef NON_MATCHING
void CPlane::Destroy(s32 inChrg) {
    m_vtable = D_00491848;
    CAutomobile_Destruct(this, 0);
    if (inChrg & 1) {
        CVehicle_DeleteFromPool(this);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f5090);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlane::ProcessControl(void) {
    if (m_nEntityStatus == 0) {
        if (m_nModelIndex == -0x3D5 || m_nModelIndex == -0x3D6) {
            bool bPlayerPad = false;
            if (m_pDriver != NULL) {
                CPed* driver = (CPed*)m_pDriver;
                bPlayerPad = driver->m_nPedType == 1;
            }
            CPad* pad = CPad::GetPad(bPlayerPad);
            bool pressed = false;
            if (pad->NewState.RightShock != 0) {
                pressed = pad->OldState.RightShock == 0;
            }
            if (pressed) {
                m_bFlag880 = (m_bFlag880 == 0);
            }
        }
    }

    if (m_bFlag880 != 0) {
        if (!m_bEngineOn) {
            m_bFlag880 = 0;
        } else if ((m_nFlags268 & 0x400) != 0) {
            m_bFlag880 = 0;
        } else if (m_pDriver == NULL) {
            m_bFlag880 = 0;
        }
    }

    if (m_nModelIndex == 0x116) {
        for (s32 i = 0; i < 4; i++) {
            CDamageManager_SetWheelStatus(&m_damageManager, i, 2);
        }
    }

    CAutomobile::ProcessControl();

    if (m_pUnk2CC != NULL && m_bIsInWater) {
        f32 spd = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x
                + m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y;
        if (spd > 0.05f) {
            UpdateWakeTrail(m_pUnk2CC, this);
        }
    }

    if (m_nUnk838 != 0) {
        m_nUnk838 = 0;
    }

    CVehicleModelInfo* modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((modelInfo->m_nVehicleFlags & 0x40) != 0) {
        for (s32 i = 3; i >= 0; i--) {
            m_aUnk804[i] = 0;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f50e8);
#endif

#ifdef NON_MATCHING
static inline f32 ClampPlaneControl(f32 val, f32 minVal, f32 maxVal) {
    if (val < minVal) val = minVal;
    if (val > maxVal) val = maxVal;
    return val;
}

// Logic-verified against SLUS_215.90
void CPlane::ProcessControlInputs(u8 padNum) {
    f32 fwdSpeed = m_vecFrictionMoveSpeed.x * m_matrix.up.x
                 + m_vecFrictionMoveSpeed.y * m_matrix.up.y
                 + m_vecFrictionMoveSpeed.z * m_matrix.up.z;

    m_vecPropDamage.z = ClampPlaneControl(
        m_vecPropDamage.z + ((f32)CPad::GetPad(padNum)->GetSteeringLeftRight() * 0.0078125f - m_vecPropDamage.z) * CTimer::GetTimeStep() * 0.2f,
        -1.0f, 1.0f);
    m_vecPropDamage.y = ClampPlaneControl(
        m_vecPropDamage.y + ((f32)CPad::GetPad(padNum)->GetSteeringUpDown() * 0.0078125f - m_vecPropDamage.y) * CTimer::GetTimeStep() * 0.2f,
        -1.0f, 1.0f);

    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((mi->m_nVehicleFlags & 0x40) == 0) {
        f32 yawInput = (f32)CPad_GetLookRight(CPad::GetPad(padNum));
        if (CPad_GetLookLeft(CPad::GetPad(padNum)) != 0) {
            yawInput = -1.0f;
        }
        m_vecPropDamage.x = ClampPlaneControl(
            m_vecPropDamage.x + (yawInput - m_vecPropDamage.x) * CTimer::GetTimeStep() * 0.2f,
            -1.0f, 1.0f);
    } else {
        m_vecPropDamage.x = ClampPlaneControl(
            m_vecPropDamage.x + ((f32)CPad::GetPad(padNum)->GetSteeringLeftRight() * 0.0078125f - m_vecPropDamage.x) * CTimer::GetTimeStep() * 0.2f,
            -1.0f, 1.0f);
    }

    f32 speedScale = 1.0f - fwdSpeed;
    if (speedScale < 0.1f) {
        speedScale = 0.1f;
    }
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    m_fSteerAngle = -m_vecPropDamage.x * 0.017453294f * handling->m_fSteeringLock * speedScale;

    CVehicleModelInfo* mi2 = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((mi2->m_nVehicleFlags & 0x40) != 0) {
        if (CPad::GetPad(padNum)->GetHandBrake() != 0) {
            m_fSteerAngle *= 1.5f;
            m_vecPropDamage.x *= 1.5f;
        }
    }

    s32 accel = CPad::GetPad(padNum)->GetAccelerate();
    s32 brake = CPad::GetPad(padNum)->GetBrake();
    m_fPropSpeed = (f32)(accel - brake) * 0.003921569f;

    CPad* pad = CPad::GetPad(padNum);
    bool bGearJustPressed = false;
    if (pad->NewState.RightShock != 0) {
        bGearJustPressed = (pad->OldState.RightShock == 0);
    }

    tFlyingHandlingData* flyingHandling = (tFlyingHandlingData*)m_pFlyingHandlingData;
    if (bGearJustPressed &&
        m_aWheelSuspHeights[0] == 1.0f &&
        m_aWheelSuspHeights[1] == 1.0f &&
        m_aWheelSuspHeights[2] == 1.0f &&
        m_aWheelSuspHeights[3] == 1.0f &&
        flyingHandling->m_fGearUpR < 1.0f &&
        m_nModelIndex != -0x3D8) {
        if (m_fLandingGearStatus == 0.0f) {
            m_damageManager.m_anWheelStatus[3] = WHEEL_STATUS_MISSING;
            m_damageManager.m_anWheelStatus[0] = WHEEL_STATUS_MISSING;
            m_damageManager.m_anWheelStatus[1] = WHEEL_STATUS_MISSING;
            m_damageManager.m_anWheelStatus[2] = WHEEL_STATUS_MISSING;
            m_fLandingGearStatus += D_0048A24C * CTimer::GetTimeStep();
        } else if (m_fLandingGearStatus == 1.0f) {
            m_fLandingGearStatus = D_0048A24C * CTimer::GetTimeStep() - 1.0f;
        } else {
            m_fLandingGearStatus = -m_fLandingGearStatus;
        }
    } else {
        if (m_fLandingGearStatus < 0.0f) {
            m_fLandingGearStatus += D_0048A24C * CTimer::GetTimeStep();
            if (m_fLandingGearStatus >= 0.0f) {
                SetGearDown();
            }
        } else if (m_fLandingGearStatus > 0.0f && m_fLandingGearStatus < 1.0f) {
            m_fLandingGearStatus += D_0048A24C * CTimer::GetTimeStep();
            if (m_fLandingGearStatus >= 1.0f) {
                SetGearUp();
            }
        }
    }

    if (m_nModelIndex == -0x3D7) {
        f32 gunUD = (f32)CPad::GetPad(padNum)->GetCarGunUpDown();
        if ((gunUD < 0.0f ? -gunUD : gunUD) > 10.0f) {
            s32 newVal = (s32)m_nHydraulicTimer + (s16)(s32)((f32)CPad::GetPad(padNum)->GetCarGunUpDown() * D_0048A250 * CTimer::GetTimeStep() * 0.0078125f);
            if (newVal < 0) {
                newVal = 0;
            }
            m_nHydraulicTimer = (u16)newVal;
            if ((s32)m_nHydraulicTimer > (s32)D_0048A238) {
                m_nHydraulicTimer = D_0048A238;
            }
        }
    }

    CVehicle_SetHandbrake(this, 0);
    m_fGasPedal = 0.0f;
    if (fwdSpeed > m_fGasPedal && CPad::GetPad(padNum)->GetBrake() != 0) {
        if (fwdSpeed > 0.35f) {
            m_fBrakePedal = (f32)CPad::GetPad(padNum)->GetBrake() * 0.0019607844f;
        } else {
            m_fBrakePedal = (f32)CPad::GetPad(padNum)->GetBrake() * 0.003921569f;
        }
    } else {
        if (m_vecFrictionMoveSpeed.Magnitude() < 0.1f &&
            CPad::GetPad(padNum)->GetBrake() < 10 &&
            CPad::GetPad(padNum)->GetAccelerate() < 10) {
            m_fBrakePedal = 0.5f;
        } else {
            m_fBrakePedal = 0.01f;
        }
    }

    if (CPad::GetPad(padNum)->DisablePlayerControls != 0) {
        m_fBrakePedal = 1.0f;
        CVehicle_SetHandbrake(this, 1);
        m_fGasPedal = 0.0f;
        FUN_00237c30(FUN_0024a430());
        f32 spd = m_vecFrictionMoveSpeed.Magnitude();
        if (spd > 0.28f) {
            f32 scale = 0.28f / spd;
            CVectorPad clampedSpeed(m_vecFrictionMoveSpeed.x * scale,
                                    m_vecFrictionMoveSpeed.y * scale,
                                    m_vecFrictionMoveSpeed.z * scale);
            FUN_003562c0(this, &clampedSpeed);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f5300);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPlane::ProcessFlyingCarStuff(void) {
    if (CTimer::GetTimeStep() <= 0.0f)
        return;

    u32 soundStep = (u32)FloatToInt(CTimer::GetTimeStep() * 20.0f);
    f32 minFactor = 1.0f - D_0048A254;
    f32 maxFactor = 1.0f + D_0048A254;
    f32 randFactor = minFactor + (maxFactor - minFactor) * RandFloat01();
    m_nPropSoundCounter += FloatToInt((f32)soundStep * randFactor);

    f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x
                + m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y
                + m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
    f32 propDamageX = m_vecPropDamage.x;
    f32 propDamageY = m_vecPropDamage.y;
    f32 propDamageZ = m_vecPropDamage.z;
    f32 damageScale = 0.0f;

    if (m_fHealth < 250.0f) {
        damageScale = speedSq * 3.0f;
        if (damageScale > 1.0f)
            damageScale = 1.0f;

        if (m_nEntityStatus == 0) {
            FUN_003f4bc0(&m_damageManager, 0xC, 2);
            FUN_003f4bc0(&m_damageManager, 0xD, 2);
            propDamageX += 0.5f;

            f32 firstAngle = (-m_matrix.right.z == 0.0f && m_matrix.at.z == 0.0f)
                ? 0.0f : CVectorAtan2(-m_matrix.right.z, m_matrix.at.z);
            if (firstAngle < 0.0f)
                firstAngle = -firstAngle;
            if (firstAngle < 2.3561945f)
                propDamageZ += 0.75f;

            f32 secondAngle = (-m_matrix.right.z == 0.0f && m_matrix.at.z == 0.0f)
                ? 0.0f : CVectorAtan2(-m_matrix.right.z, m_matrix.at.z);
            if (secondAngle < 0.0f)
                secondAngle = -secondAngle;
            if (secondAngle > 1.5707964f)
                propDamageY += 0.5f;
        }
    }

    // Airframe component damage: loose parts buffet the control surfaces.
    if (m_nModelIndex != -0x3D8) {
        for (s32 nodeId = 0xC; nodeId < 0x1B; nodeId++) {
            s32 damageStatus = FUN_003f4bf0(&m_damageManager, nodeId);
            if (m_aCarNodes[nodeId] != NULL && damageStatus > 0) {
                f32 statusValue = (f32)damageStatus;
                switch (nodeId - 0xC) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (m_fPropSpeed > 0.0f) {
                        f32 minDamageFactor = 1.0f - D_0048A25C;
                        f32 maxDamageFactor = 1.0f + D_0048A25C;
                        f32 damageFactor = minDamageFactor + (maxDamageFactor - minDamageFactor) * RandFloat01();
                        f32 phase = GameSin((f32)m_nPropSoundCounter * 6.2831855f / (f32)D_0048A260);
                        m_fPropSpeed += D_0048A258 * statusValue * statusValue * CTimer::GetTimeStep() * damageFactor * (phase - 1.0f);
                    }
                    break;
                case 4: {
                    m_vecPropDamage.x *= (1.0f - statusValue * 0.2f);
                    f32 amplitude = D_0048A264;
                    f32 randomOffset = -amplitude + (amplitude - (-amplitude)) * RandFloat01();
                    m_vecPropDamage.x += (f32)(damageStatus * damageStatus) * damageScale * randomOffset * CTimer::GetTimeStep();
                    propDamageX = m_vecPropDamage.x;
                    break;
                }
                case 5:
                case 6: {
                    m_vecPropDamage.y *= (1.0f - statusValue * 0.2f);
                    f32 amplitude = D_0048A268;
                    f32 randomOffset = -amplitude + (amplitude - (-amplitude)) * RandFloat01();
                    m_vecPropDamage.y += (f32)(damageStatus * damageStatus) * damageScale * randomOffset * CTimer::GetTimeStep();
                    propDamageY = m_vecPropDamage.y;
                    break;
                }
                case 7:
                case 8: {
                    m_vecPropDamage.z *= (1.0f - statusValue * 0.2f);
                    f32 amplitude = D_0048A26C;
                    f32 randomOffset = -amplitude + (amplitude - (-amplitude)) * RandFloat01();
                    m_vecPropDamage.z += (f32)(damageStatus * damageStatus) * damageScale * randomOffset * CTimer::GetTimeStep();
                    propDamageZ = m_vecPropDamage.z;
                    break;
                }
                default:
                    break;
                }
            }
        }
    }

    u8 entityStatus = m_nEntityStatus;
    if (entityStatus == 0 || entityStatus == 0xC || entityStatus == 3) {
        f32 baseRotorSpeed = D_0048A240;
        f32 targetRotorSpeed;
        if (m_fPropSpeed > 0.0f) {
            targetRotorSpeed = baseRotorSpeed + m_fPropSpeed * (D_0048A244 - baseRotorSpeed);
        } else if (m_fPropSpeed < 0.0f) {
            targetRotorSpeed = baseRotorSpeed + m_fPropSpeed * (baseRotorSpeed - D_0048A23C);
        } else {
            targetRotorSpeed = baseRotorSpeed;
        }
        m_fRotorSpeed += (targetRotorSpeed - m_fRotorSpeed) * D_0048A248 * CTimer::GetTimeStep();

        if (m_nFlags268 & 0x400) {
            m_nFlags260 &= ~(1ULL << 44);
            m_fRotorSpeed = 0.0f;
            m_fPropSpeed = 0.0f;
        }

        // Special-case model only runs the prop-wash effect.
        if (m_nModelIndex == -0x3D8) {
            if ((m_nFlags268 & 0x400) == 0 && (m_nFlags260 & (1ULL << 44)) != 0) {
                FUN_003ea6c8(propDamageX, propDamageY, propDamageZ, m_fPropSpeed, this, 1);
            }
            return;
        }

        if ((m_nFlags260 & (1ULL << 44)) == 0)
            return;

        if (m_fRotorSpeed > D_0048A23C || speedSq > 0.05f) {
            // VTOL model temporarily substitutes the alternate flying handling data.
            if (m_nModelIndex == -0x3D7 && m_nEntityStatus == 0 && (s32)m_nHydraulicTimer >= (s32)D_0048A23A) {
                void* oldFlyingHandlingData = m_pFlyingHandlingData;
                CVehicleModelInfo* vtolModelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(0x113);
                m_pFlyingHandlingData = vtolModelInfo->m_pFlyingHandlingData;
                if (m_fPropSpeed > 0.0f || (m_nUnk7FC < 4 && (m_nPhysicalFlags & (1ULL << 58)) == 0)) {
                    FUN_003ea6c8(propDamageX, propDamageY, -propDamageZ, D_0048A270 * m_fPropSpeed, this, 6);
                }
                m_pFlyingHandlingData = oldFlyingHandlingData;
            } else {
                FUN_003ea6c8(propDamageX, propDamageY, propDamageZ, m_fPropSpeed, this, 3);
            }
        }
    } else {
        if (m_fRotorSpeed > CTimer::GetTimeStep() * 0.001f) {
            if (m_fRotorSpeed > D_0048A240) {
                m_fRotorSpeed -= CTimer::GetTimeStep() * 0.003f;
            } else {
                m_fRotorSpeed -= CTimer::GetTimeStep() * 0.001f;
            }
            m_nStaticFrames = 0;
        } else {
            m_fRotorSpeed = 0.0f;
            m_nFlags260 &= ~(1ULL << 44);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F5B40);
#endif

#ifdef NON_MATCHING
struct CPlaneMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x; right.y = rhs.right.y; right.z = rhs.right.z;
        up.x = rhs.up.x;       up.y = rhs.up.y;       up.z = rhs.up.z;
        at.x = rhs.at.x;       at.y = rhs.at.y;       at.z = rhs.at.z;
        pos.x = rhs.pos.x;     pos.y = rhs.pos.y;     pos.z = rhs.pos.z;
    }

    inline CPlaneMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline ~CPlaneMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline void Attach(CMatrix* mat, bool owner = false) {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            DestroyRwMatrix(m_pMatrix);
        }
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            m_pMatrix->right.x = right.x; m_pMatrix->right.y = right.y; m_pMatrix->right.z = right.z;
            m_pMatrix->up.x = up.x;       m_pMatrix->up.y = up.y;       m_pMatrix->up.z = up.z;
            m_pMatrix->at.x = at.x;       m_pMatrix->at.y = at.y;       m_pMatrix->at.z = at.z;
            m_pMatrix->pos.x = pos.x;     m_pMatrix->pos.y = pos.y;     m_pMatrix->pos.z = pos.z;
        }
    }
};

static inline void PlaneRotateControlNode(CPlaneMatrixAttached& mat, void* node, s32 axis, f32 angle) {
    RwFrame* frame = static_cast<RwFrame*>(node);
    if (frame == NULL) {
        return;
    }
    mat.Attach(&frame->modelling);
    CVectorPad savedPos = mat.GetPosition();
    if (axis == 2) {
        mat.SetRotateZ(angle);
    } else {
        mat.SetRotateX(angle);
    }
    mat.Translate(savedPos);
    mat.UpdateRW();
}

// Logic-verified against SLUS_215.90
void CPlane::PreRender(void) {
    CPlaneMatrixAttached mat;
    RwObject* rwObj = NULL;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);

    CVehicle_PreRenderNoOp(this);

    CVehicleModelInfo* mi2 = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((mi2->m_nVehicleFlags & 0x40) != 0) {
        FUN_00152a60(this);
        FUN_00140b28(this);
        if ((m_nFlags260 & (1ULL << 44)) != 0) {
            CVectorPad playerPos;
            FindPlayerCoors(&playerPos);
            f32 dustRate = 16.0f - CTimer::GetTimeStep() * 4.0f;
            if (dustRate < 2.0f) {
                dustRate = 2.0f;
            }
            HeliDustGenerate(1.0f, playerPos.z, this, (s32)dustRate);
        }
    }

    if ((m_nFlags268 & 0x10) != 0) {
        for (s32 i = 0; i < 4; i++) {
            f32 ratio = 1.0f - m_aWheelSuspSpringLen[i] / m_aWheelSuspLineLen[i];
            f32 susp = (m_aWheelSuspHeights[i] - ratio) / (1.0f - ratio);
            CVectorPad wheelPos;
            FUN_00394ba0(mi, i, &wheelPos, 1);
            f32 z = wheelPos.z + ((tHandlingData*)m_pHandlingData)->m_fSuspensionUpperLimit;
            if (susp > 0.0f) {
                z -= susp * m_aWheelSuspSpringLen[i];
            }
            f32 oldPos = m_aWheelPosition[i];
            if (z <= oldPos) {
                if ((m_nPhysicalFlags & (1ULL << 57)) != 0 && (m_nUnk220 & 0x20000) != 0) {
                    m_aWheelPosition[i] = z;
                } else {
                    m_aWheelPosition[i] = oldPos + (z - oldPos) * 0.75f;
                }
            } else {
                m_aWheelPosition[i] = z;
            }
            if (m_nModelIndex == -0x3D1) {
                f32 rot;
                if (m_aWheelSuspHeights[i] < 1.0f) {
                    f32 d = m_aWheelColPoints[i].m_vecNormal.x * m_matrix.up.x
                          + m_aWheelColPoints[i].m_vecNormal.y * m_matrix.up.y
                          + m_aWheelColPoints[i].m_vecNormal.z * m_matrix.up.z;
                    d = ClampPlaneControl(d, -1.0f, 1.0f);
                    rot = -Asin(d);
                } else {
                    rot = m_aWheelSkid[i] * 0.95f;
                }
                m_aWheelSkid[i] = rot;
            }
        }
    }

    if (m_nEntityStatus == 4) {
        m_vecPropDamage.y *= 0.6f;
        m_vecPropDamage.z *= 0.6f;
        m_vecPropDamage.x *= 0.6f;
    }

    m_fRotorRotation += m_fRotorSpeed * CTimer::GetTimeStep();
    if (m_fRotorRotation > 6.2831855f) {
        do {
            m_fRotorRotation -= 6.2831855f;
        } while (m_fRotorRotation > 6.2831855f);
    }

    f32 alphaScale = (m_fRotorSpeed + m_fRotorSpeed) * 2.546479f;
    if (alphaScale > 1.0f) {
        alphaScale = 1.0f;
    }
    s32 propAlpha = (s32)((1.0f - alphaScale) * 255.0f);

    if (m_nEntityStatus < 5) {
        if (m_aCarNodes[16] != NULL) {
            PlaneRotateControlNode(mat, m_aCarNodes[16], 2, m_vecPropDamage.x * 0.69813174f);
            CVehicleModelInfo* mi3 = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
            if ((mi3->m_nVehicleFlags & 0x40) != 0) {
                PlaneRotateControlNode(mat, m_aCarNodes[24], 2, m_vecPropDamage.x * 0.69813174f);
            }
        }
        PlaneRotateControlNode(mat, m_aCarNodes[19], 0, m_vecPropDamage.y * -0.5235988f);
        PlaneRotateControlNode(mat, m_aCarNodes[20], 0, m_vecPropDamage.y * -0.5235988f);
        PlaneRotateControlNode(mat, m_aCarNodes[18], 0, -m_vecPropDamage.z * 0.43633235f);
        PlaneRotateControlNode(mat, m_aCarNodes[26], 0, -m_vecPropDamage.z * 0.43633235f);
        PlaneRotateControlNode(mat, m_aCarNodes[17], 0, m_vecPropDamage.z * 0.43633235f);
        PlaneRotateControlNode(mat, m_aCarNodes[25], 0, m_vecPropDamage.z * 0.43633235f);
    }

    f32 dir = 1.0f;
    s32 solidIdx = 12;
    s32 blurIdx = 13;
    do {
        if (m_aCarNodes[solidIdx] != NULL) {
            FUN_003f2380((dir + dir) * m_fRotorRotation, m_aCarNodes[solidIdx], 1, 1);
            rwObj = NULL;
            RwFrameForAllObjects(m_aCarNodes[solidIdx], (void*)GetFirstVisibleAtomicCallback, &rwObj);
            if (rwObj != NULL) {
                CVehicle_SetAtomicFlagCB(this, rwObj, propAlpha);
            }
        }
        if (m_aCarNodes[blurIdx] != NULL) {
            FUN_003f2380(-dir * m_fRotorRotation, m_aCarNodes[blurIdx], 1, 1);
            rwObj = NULL;
            RwFrameForAllObjects(m_aCarNodes[blurIdx], (void*)GetFirstVisibleAtomicCallback, &rwObj);
            if (rwObj != NULL) {
                s32 blurAlpha = 0x96 - propAlpha;
                if (blurAlpha < 0) {
                    blurAlpha = 0;
                }
                CVehicle_SetAtomicFlagCB(this, rwObj, blurAlpha);
            }
        }
        if (solidIdx == 12) {
            solidIdx = 14;
            dir = -1.0f;
            blurIdx = 15;
        } else {
            solidIdx = 0;
        }
    } while (solidIdx != 0);

    s32 axis1 = -1;
    s32 axis2 = -1;
    f32 angle2b = 0.0f;
    f32 angle1b = 0.0f;
    f32 angle2a = 0.0f;
    f32 angle1a = 0.0f;
    switch (m_nModelIndex) {
    case -0x3D7:
        axis1 = 0;
        axis2 = 0;
        angle1a = -1.5707964f;
        angle1b = -1.5707964f;
        angle2a = -1.3962635f;
        angle2b = 2.268928f;
        break;
    case -0x3D4:
        axis1 = 1;
        angle1a = -1.4835299f;
        angle1b = 1.4835299f;
        break;
    case -0x3D3:
    case -0x3CF:
        axis1 = 1;
        axis2 = 0;
        angle1a = -1.4835299f;
        angle1b = 1.4835299f;
        angle2a = 2.268928f;
        break;
    case -0x3D1:
        axis1 = 0;
        axis2 = 0;
        angle1a = 2.268928f;
        angle1b = 2.268928f;
        angle2a = -2.268928f;
        break;
    case -0x3D0:
        axis1 = 0;
        angle1a = 1.308997f;
        angle1b = 1.308997f;
        break;
    }

    f32 gearAbs = m_fLandingGearStatus < 0.0f ? -m_fLandingGearStatus : m_fLandingGearStatus;
    if (axis1 >= 0) {
        FUN_003f2380(gearAbs * angle1a, m_aCarNodes[21], axis1, 1);
        FUN_003f2380(gearAbs * angle1b, m_aCarNodes[22], axis1, 1);
    }
    if (axis2 >= 0) {
        FUN_003f2380(gearAbs * angle2a, m_aCarNodes[23], axis2, 1);
        if (angle2b > 0.0f) {
            FUN_003f2380(gearAbs * angle2b, m_aCarNodes[24], axis2, 1);
        }
    }

    if (m_nModelIndex == -0x3D1) {
        FUN_003f2380(D_0048A234 * (f32)m_nHydraulicTimer, m_aCarNodes[24], 0, 1);
    } else if (m_nModelIndex == -0x3D7) {
        f32 thrAng = ((f32)m_nHydraulicTimer * 1.5707964f) / (f32)(s32)D_0048A238;
        FUN_003f2380(thrAng, m_aCarNodes[6], 0, 1);
        FUN_003f2380(thrAng, m_aCarNodes[3], 0, 1);
        if ((m_nFlags260 & (1ULL << 44)) != 0 && (s32)m_nHydraulicTimer >= (s32)D_0048A23A) {
            CVectorPad playerPos;
            FindPlayerCoors(&playerPos);
            f32 dustRate = 16.0f - CTimer::GetTimeStep() * 4.0f;
            if (dustRate < 2.0f) {
                dustRate = 2.0f;
            }
            HeliDustGenerate(2.0f, playerPos.z, this, (s32)dustRate);
        }
    } else {
        CVehicleModelInfo* mi3 = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
        if ((mi3->m_nVehicleFlags & 0x40) != 0 && m_aCarNodes[23] != NULL) {
            CVehicleModelInfo* mi4 = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
            CColModel* colModel = mi4->base.GetColModel();
            CVectorPad wheelPos;
            FUN_00394ba0(mi, 0, &wheelPos, 0);
            mat.Attach((CMatrix*)((u8*)m_aCarNodes[23] + 0x10));

            f32 fwdDot = D_0048A274 * (m_vecFrictionMoveSpeed.x * m_matrix.up.x
                                     + m_vecFrictionMoveSpeed.y * m_matrix.up.y
                                     + m_vecFrictionMoveSpeed.z * m_matrix.up.z);
            f32 rightDot = D_0048A274 * (m_vecFrictionMoveSpeed.x * m_matrix.right.x
                                       + m_vecFrictionMoveSpeed.y * m_matrix.right.y
                                       + m_vecFrictionMoveSpeed.z * m_matrix.right.z);
            mat.at.y = ClampPlaneControl(fwdDot, -D_0048A278, D_0048A278);
            mat.at.x = ClampPlaneControl(rightDot, -D_0048A278, D_0048A278);

            f32 fDamp = PowF(D_0048A27C, CTimer::GetTimeStep());
            CColLine* lines = (CColLine*)colModel->m_pLines;

            f32 pitchTarget = (((m_aWheelPosition[0] - m_aWheelPosition[1]) + (m_aWheelPosition[2] - m_aWheelPosition[3])) * 0.5f)
                            / (lines[0].m_vecStart.y - lines[1].m_vecStart.y);
            pitchTarget = ClampPlaneControl(pitchTarget, -D_0048A280, D_0048A280);
            mat.up.z = fDamp * mat.up.z + (1.0f - fDamp) * pitchTarget;

            f32 rollTarget = (((m_aWheelPosition[2] - m_aWheelPosition[0]) + (m_aWheelPosition[3] - m_aWheelPosition[1])) * 0.5f)
                           / (lines[3].m_vecStart.x - lines[1].m_vecStart.x);
            rollTarget = ClampPlaneControl(rollTarget, -D_0048A284, D_0048A284);
            mat.right.z = fDamp * mat.right.z + (1.0f - fDamp) * rollTarget;

            f32 avgWheelZ = (m_aWheelPosition[0] + m_aWheelPosition[2] + m_aWheelPosition[1] + m_aWheelPosition[3]) * 0.25f;
            f32 scaleZTarget = 1.0f - (avgWheelZ - wheelPos.z) / (mi->m_wheelScale * 0.5f);
            if (scaleZTarget > D_0048A288) {
                scaleZTarget = D_0048A288;
            }
            mat.at.z = fDamp * mat.at.z + (1.0f - fDamp) * scaleZTarget;
            mat.UpdateRW();
        }
    }

    CVehicleModelInfo* mi5 = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((mi5->m_nVehicleFlags & 0x40) != 0) {
        CVehicle_UpdateVisualDamage(this, 0);
    } else if (m_nModelIndex == -0x3CF || m_nModelIndex == -0x3D1) {
        CVehicle_UpdateVisualDamage(this, 5);
    } else {
        CVehicle_UpdateVisualDamage(this, 3);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f6418);
#endif

#ifdef NON_MATCHING
void CPlane::Render(void) {
    m_nSetPieceExtendedRangeTime = CTimer::GetTimeInMilliseconds() + 3000;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    mi->SetVehicleColour(m_aColIndices1, m_aColIndices2);
    CEntity::Render();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8058);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F80D0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F8188);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlane::VehicleDamage(f32 impulse, u16 damagedPiece, CEntity* damager, CVector* coors, void* dir, s32 weapon) {
    f32 damageThreshold = gPlaneBlowUpImpulse;
    bool bWeaponDamage = false;
    f32 damageMultiplier = 0.333f;
    f32 minImpulse = gPlaneMinDamageImpulse;

    CVehicleModelInfo* mi = (m_nModelIndex < ms_numModelInfos)
        ? reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[m_nModelIndex])
        : NULL;
    if ((mi->m_nVehicleFlags & 0x40) != 0) {
        CAutomobile_VehicleDamage(impulse, this, damagedPiece, damager, coors, dir, weapon);
        return;
    }
    if ((m_nFlags260 & 0x4000000000000000ULL) == 0) {
        return;
    }
    if (m_nEntityStatus != 0 && (m_nPhysicalFlags & 0x20000000000000ULL) != 0 &&
        m_pDamageEntity != (CEntity*)FindPlayerPed() && m_pDamageEntity != (CEntity*)FindPlayerVehicle()) {
        return;
    }

    if (impulse == 0.0f) {
        coors = (CVector*)&m_vecDamagePos;
        impulse = m_fDamageImpulse;
        f32 massRatio = m_fMass / gPlaneDamageBaseMass;
        damageMultiplier = 1.0f;
        damageThreshold = damageThreshold * massRatio;
        minImpulse = minImpulse * (massRatio > 1.0f ? massRatio : 1.0f);
        if (impulse <= 0.0f) {
            return;
        }
        if ((m_nPhysicalFlags & 0x8000000000000ULL) != 0) {
            return;
        }
        if (m_pDamageEntity != NULL && m_pDamageEntity->IsPed()) {
            return;
        }
    } else {
        u8 buf[16];
        buf[0] = 0;
        if (!CanBeDamagedBy(damager, weapon, buf)) {
            return;
        }
        if (weapon != 0x12 && weapon != 0x34 && weapon != 0x33 && weapon != 0x2C) {
            return;
        }
        impulse = 0.0f;
        bWeaponDamage = true;
    }

    f32 oldHealth = m_fHealth;
    f32 healthLoss = impulse * ((tHandlingData*)m_pHandlingData)->m_fCollisionDamageMultiplier;
    if (this == (CPlane*)FindPlayerVehicle()) {
        if ((m_nFlags260 & 0x100000000000000ULL) != 0) {
            healthLoss = healthLoss * 0.16666667f;
        } else {
            healthLoss = healthLoss * 0.5f;
        }
    } else if ((m_nFlags260 & 0x100000000000000ULL) != 0) {
        healthLoss = healthLoss * 0.083333336f;
    } else {
        f32 mult = 0.25f;
        if (m_pDamageEntity != NULL && m_pDamageEntity == (CEntity*)FindPlayerVehicle()) {
            mult = 0.6666667f;
        }
        healthLoss = healthLoss * mult;
    }
    m_fHealth = m_fHealth - healthLoss;
    if (m_fHealth <= 0.0f && oldHealth > 0.0f) {
        m_fHealth = 1.0f;
    }

    if (damageThreshold < impulse) {
        CVehicle::BlowUpCar((CEntity*)m_pDriver, 0);
        return;
    }
    if (m_fHealth <= 1.0f && oldHealth > 0.0f) {
        CVehicle::BlowUpCar((CEntity*)m_pDriver, 0);
        return;
    }
    if (impulse <= minImpulse) {
        if (!bWeaponDamage) {
            return;
        }
    }
    if (m_nEntityStatus == 5) {
        return;
    }
    if (m_fMass <= 1000.0f) {
        return;
    }

    f32 bestDist = 1000.0f;
    s32 bestNode = -1;
    f32 rx = coors->x - m_matrix.pos.x;
    f32 ry = coors->y - m_matrix.pos.y;
    f32 rz = coors->z - m_matrix.pos.z;
    f32 lx = m_matrix.right.x * rx + m_matrix.right.y * ry + m_matrix.right.z * rz;
    f32 ly = m_matrix.up.x * rx + m_matrix.up.y * ry + m_matrix.up.z * rz;
    f32 lz = m_matrix.at.x * rx + m_matrix.at.y * ry + m_matrix.at.z * rz;
    for (s32 i = 12; i < 27; i++) {
        CPlaneFrame* frame = (CPlaneFrame*)m_aCarNodes[i];
        if (frame != NULL) {
            f32 dx = frame->x - lx;
            f32 dy = frame->y - ly;
            f32 dz = frame->z - lz;
            f32 distSq = dx * dx + dy * dy + dz * dz;
            if (distSq < bestDist * bestDist) {
                f32 root;
                __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(root) : "f"(distSq));
                bestDist = root;
                bestNode = i;
            }
        }
    }
    if (bestNode < 0) {
        return;
    }
    if (bestNode == 0x10 && (GetRandomNumber() & 1) != 0) {
        if (m_aCarNodes[17] == NULL) {
            if (m_aCarNodes[18] != NULL) {
                bestNode = 0x12;
            }
        } else if ((GetRandomNumber() & 1) != 0) {
            bestNode = 0x11;
        } else if (m_aCarNodes[18] != NULL) {
            bestNode = 0x12;
        }
    }

    if (m_damageManager.ProgressPlanePanelDamage((u8)bestNode)) {
        if (m_damageManager.GetPlanePanelStatus(bestNode) == 1 && bestNode > 15 && bestNode < 23) {
            // fall through to the common damage particle call
        } else if (m_damageManager.GetPlanePanelStatus(bestNode) == 2) {
            SetComponentVisibility((RwFrame*)m_aCarNodes[bestNode], 2);
        }
    }
    CAutomobile_dmgDrawCarCollidingParticles(impulse * damageMultiplier, this, coors);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f81b8);
#endif

#ifdef NON_MATCHING
void CPlane::SetGearUp(void) {
    m_fLandingGearStatus = 1.0f;
    tFlyingHandlingData* flyingHandling = (tFlyingHandlingData*)m_pFlyingHandlingData;
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    m_fAirResistance = flyingHandling->m_fGearUpR * 0.0005f * handling->m_fDragMult;
    m_damageManager.m_anWheelStatus[3] = 2;
    m_damageManager.m_anWheelStatus[0] = 2;
    m_damageManager.m_anWheelStatus[1] = 2;
    m_damageManager.m_anWheelStatus[2] = 2;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8830);
#endif

#ifdef NON_MATCHING
void CPlane::SetGearDown(void) {
    m_fLandingGearStatus = 0.0f;
    tHandlingData* handling = (tHandlingData*)m_pHandlingData;
    m_fAirResistance = handling->m_fDragMult * 0.0005f;
    m_damageManager.m_anWheelStatus[3] = 0;
    m_damageManager.m_anWheelStatus[0] = 0;
    m_damageManager.m_anWheelStatus[1] = 0;
    m_damageManager.m_anWheelStatus[2] = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8880);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Finds a spawn position (outPos) near the player and a target point (outTarget) ahead of the camera
// with a clear line of sight; outHeading receives the heading from outPos to outTarget.
extern "C" void FindPlaneSpawnPosition(CVectorPad* outPos, CVectorPad* outTarget, f32* outHeading, f32* outZOffset, s32 bBig) {
    s32 searchOffset = 0;
    f32 radius, baseHeight;
    if (bBig) {
        radius = 340.0f;
        baseHeight = 200.0f;
    } else {
        radius = 140.0f;
        baseHeight = 25.0f;
    }

    bool found = false;
    do {
        CVectorPad playerPos;
        CColSphere colSphere;
        f32 angle = (f32)((GetRandomNumber() & 0xFFFF) % 360) * 0.017453294f;

        FindPlayerCoors(&playerPos);
        outPos->x = playerPos.x;
        outPos->y = playerPos.y;
        outPos->z = playerPos.z;
        outPos->pad = playerPos.pad;
        *outZOffset = baseHeight + (f32)(GetRandomNumber() & 0xF) + (f32)searchOffset;
        outPos->x += radius * GameCos(angle);
        outPos->y += radius * GameSin(angle);
        outPos->z += *outZOffset;

        FindPlayerCoors(&playerPos);
        outTarget->x = playerPos.x;
        outTarget->y = playerPos.y;
        outTarget->z = playerPos.z;
        outTarget->pad = playerPos.pad;
        f32 targetDistance = (f32)(GetRandomNumber() & 0x1F) + 20.0f;
        outTarget->x += targetDistance * TheCamera.m_matrix.up.x;
        outTarget->y += targetDistance * TheCamera.m_matrix.up.y;
        outTarget->z += targetDistance * TheCamera.m_matrix.up.z;
        outTarget->z += *outZOffset;

        f32 heading = CVectorAtan2(outTarget->y - outPos->y, outTarget->x - outPos->x);
        if (heading < 0.0f) {
            heading += 6.2831855f;
        }
        *outHeading = heading;

        CVectorPad targetOffset;
        targetOffset.x = outTarget->x - outPos->x;
        targetOffset.y = outTarget->y - outPos->y;
        targetOffset.z = outTarget->z - outPos->z;
        CVectorPad rayEnd;
        rayEnd.x = outTarget->x + targetOffset.x;
        rayEnd.y = outTarget->y + targetOffset.y;
        rayEnd.z = outTarget->z + targetOffset.z;

        if (ms_nCurrentScanCode < 0xFFFF) {
            ms_nCurrentScanCode++;
        } else {
            CWorld_ClearScanCodes();
            ms_nCurrentScanCode = 1;
        }
        colSphere.Set(15.0f, *outPos, 0, 0);
        if (CWorld_GetIsLineOfSightClear(outPos, &rayEnd, 1, 0, 0, 0, 0, 0) == 0) {
            searchOffset += 10;
        } else {
            found = true;
        }
    } while (!found && searchOffset < 500);
    *outZOffset += 20.0f;
    outTarget->z += 20.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f88b8);
#endif

#ifdef NON_MATCHING
extern "C" s32 CountFlyingVehicles(void) {
    CPool* vehiclePool = CPools::GetVehiclePool();
    s32 count = 0;
    for (s32 i = vehiclePool->GetSize() - 1; i != -1; i--) {
        CVehicle* veh = vehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh != NULL && (veh->m_vehType == 4 || veh->m_vehType == 5)) {
            count++;
        }
    }
    return count;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8c40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Suppresses ambient plane spawns when the camera is in a restricted area.
extern "C" bool IsCameraInPlaneNoSpawnZone(void) {
    CVectorPad camPos = TheCamera.GetPosition();
    if ((camPos - CVectorPad(-1073.0f, -675.0f, 50.0f)).Magnitude() < 200.0f) {
        return true;
    }
    if (camPos.x > -2743.0f && camPos.x < -2626.0f &&
        camPos.y > 1300.0f && camPos.y < 2200.0f) {
        return true;
    }
    if (camPos.x > -1668.0f && camPos.x < -1122.0f &&
        camPos.y > 541.0f && camPos.y < 1118.0f) {
        return true;
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8ce0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" bool FUN_003f8eb8(void) {
    CVectorPad camPos = TheCamera.GetPosition();
    if ((camPos - CVectorPad(1522.0f, -1237.0f, 0.0f)).Magnitude2D() < 800.0f) {
        return true;
    }
    if ((camPos - CVectorPad(-1836.0f, 659.0f, 0.0f)).Magnitude2D() < 800.0f) {
        return true;
    }
    return false;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8eb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPlane::UpdatePlanes(void) {
    if ((CTimer::GetFrameCounter() & 0x1F) != 0x1E) {
        return;
    }
    if (D_0048A230 == 0) {
        return;
    }

    s32 numPlanes = CountFlyingVehicles();
    if (D_0048A228 == 0) {
        if (CGame_currArea != 0 || numPlanes >= 5 || IsCameraInPlaneNoSpawnZone()) {
            D_0048A22C = CTimer::GetTimeInMilliseconds();
            return;
        }
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (gGameState->m_bLoaded != 0) {
            D_0048A22C = CTimer::GetTimeInMilliseconds();
            return;
        }

        CPed* playerPed = FindPlayerPed();
        if (playerPed->m_nWantedLevel > 3 &&
            FindPlayerVehicle() != NULL &&
            (FindPlayerVehicle()->m_vehType == 5 || FindPlayerVehicle()->m_vehType == 4) &&
            FindPlayerVehicle()->m_nModelIndex != -0x3CF &&
            FindPlayerVehicle()->m_nModelIndex != -0x3D1 &&
            D_0048A22C + 60000 < CTimer::GetTimeInMilliseconds()) {
            s32 policeChopperCount = 0;
            CPool* pool = CPools::GetVehiclePool();
            for (s32 i = pool->GetSize() - 1; i != -1; i--) {
                CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
                if (veh != NULL && veh->AutoPilot.m_nCarMission == 0x21) {
                    policeChopperCount++;
                }
            }
            if (policeChopperCount < 1 || (policeChopperCount < 2 && FindPlayerPed()->m_nWantedLevel > 4)) {
                D_004CD664 = -0x3D7;
                D_0048A228 = 1;
            }
        }

        if (numPlanes > 0 || D_0048A228 != 0) {
            return;
        }

        if (FindPlayerVehicle() == NULL ||
            (FindPlayerVehicle()->GetVehicleAppearance() != 3 && FindPlayerVehicle()->GetVehicleAppearance() != 5)) {
            if (D_0048A22C + 120000 < CTimer::GetTimeInMilliseconds()) {
                switch (CGeneral::GetRandomNumber() & 7) {
                case 0:
                case 1:
                case 2:
                case 7:
                    D_004CD664 = -0x3D4;
                    break;
                case 3:
                case 4:
                    D_004CD664 = -0x3D5;
                    break;
                case 5:
                case 6:
                    D_004CD664 = -0x3CE;
                    break;
                }
                D_0048A228 = 1;
            }
        }

        if (D_0048A228 == 0 && D_0048A22C + 350000 < CTimer::GetTimeInMilliseconds()) {
            D_0048A228 = 1;
            D_004CD664 = 0x105;
        }

        if (D_0048A228 != 0 || CTimer::GetTimeInMilliseconds() <= D_0048A22C + 200000) {
            return;
        }
        if (IsCameraInAirfieldZone()) {
            return;
        }
        if (FindPlayerVehicle() != NULL) {
            if (FindPlayerVehicle()->GetVehicleAppearance() == 3 || FindPlayerVehicle()->GetVehicleAppearance() == 5) {
                return;
            }
        }

        u32 r = CGeneral::GetRandomNumber() & 1;
        if (r == 0) {
            D_004CD664 = -0x3CF;
        } else if (r == 1) {
            D_004CD664 = -0x3D1;
        }
        D_0048A228 = 1;
    } else if (D_0048A228 == 1) {
        if (CStreaming_HasModelLoaded(D_004CD664) == 0) {
            CStreaming_RequestModel(D_004CD664, 4, D_004C2B78);
            return;
        }
        if (D_004CD664 == 0x105) {
            CVectorPad spawnPos, targetPos;
            f32 heading, zOffset;
            FindPlaneSpawnPosition(&spawnPos, &targetPos, &heading, &zOffset, 0);
            CVehicle* veh = CEmpireAircraft_Construct(CVehicle_NewFromPool(0x8C0), D_004CD664, 1);
            veh->SetPosn(spawnPos.x, spawnPos.y, spawnPos.z);
            SetVehicleMatrixHeading(heading, &veh->m_matrix);
            CCarCtrl_JoinCarWithRoadSystem(veh);
            static_cast<CAutomobile*>(veh)->m_aWheelSkidUnk[1] = 0.22f;
            veh->m_nEntityStatus = 3;
            CWorld_Add(veh);
            veh->AutoPilot.m_nCarMission = 0x20;
            CPlane* plane = static_cast<CPlane*>(veh);
            plane->m_fUnk84C = heading;
            plane->m_fUnk840 = zOffset;
            plane->m_fUnk848 = zOffset;
            f32 sx = GameCos(heading) * 0.6666667f;
            f32 sy = GameSin(heading) * 0.6666667f;
            veh->SetFrictionMoveSpeed(sx, sy, 0.0f);
            veh->m_nFlags268 |= 0x100000;
            veh->m_nUnk26E = 0xF0;
            veh->AutoPilot.m_nCruiseSpeed = 0x32;
            if ((veh->m_nFlags268 & 0x400000) == 0) {
                veh->m_nFlags260 |= (1ULL << 44);
            } else {
                veh->m_nFlags260 &= ~(1ULL << 44);
            }
            CGeneral::GetRandomNumber();
        } else {
            s32 bBig = (D_004CD664 == -0x3CF || D_004CD664 == -0x3D1) ? 1 : 0;
            CVectorPad spawnPos, targetPos;
            f32 heading, zOffset;
            FindPlaneSpawnPosition(&spawnPos, &targetPos, &heading, &zOffset, bBig);
            CPlane* plane = static_cast<CPlane*>(CVehicle_NewFromPool(0x8B0))->Construct(D_004CD664, 1);
            plane->SetPosn(spawnPos.x, spawnPos.y, spawnPos.z);
            plane->m_fUnk83C = heading;
            SetVehicleMatrixHeading(heading, &plane->m_matrix);
            CCarCtrl_JoinCarWithRoadSystem(plane);
            plane->m_nEntityStatus = 3;
            CWorld_Add(plane);
            plane->AutoPilot.m_nCarMission = 0x23;
            plane->m_fUnk84C = heading;
            plane->m_fUnk850 = heading;
            plane->m_fUnk840 = zOffset;
            plane->m_fUnk848 = zOffset;
            f32 sx = GameCos(heading) * 0.6666667f;
            f32 sy = GameSin(heading) * 0.6666667f;
            plane->SetFrictionMoveSpeed(sx, sy, 0.0f);
            plane->m_nFlags268 |= 0x100000;
            if (bBig == 0 && D_004CD664 != -0x3D7) {
                plane->m_nUnk26E = 0x96;
            } else {
                plane->m_nUnk26E = 0x168;
                if (bBig != 0) {
                    plane->m_bFlag9 = 0;
                }
            }
            if (D_004CD664 == -0x3D7) {
                plane->m_nHydraulicTimer = 0;
                plane->AutoPilot.m_nCarMission = 0x21;
            }
            plane->SetGearUp();
            if ((plane->m_nFlags268 & 0x400000) == 0) {
                plane->m_nFlags260 |= (1ULL << 44);
            } else {
                plane->m_nFlags260 &= ~(1ULL << 44);
            }
            SetModelIsDeletable(D_004CD664);
            SetModelTxdIsDeletable(D_004CD664);
        }
        D_0048A228 = 0;
        D_0048A22C = CTimer::GetTimeInMilliseconds();
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f8ff0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPlane::BlowUpCar(CEntity* culprit) {
    if ((m_nFlags260 & 0x4000000000000000ULL) == 0) {
        return;
    }
    if (m_nEntityStatus != 0 && AutoPilot.m_nCarMission != 0x22 && m_nModelIndex != -0x3D8) {
        AutoPilot.m_nCarMission = 0x22;
        m_fHealth = 0.0f;
        return;
    }

    if (culprit == (CEntity*)FUN_0024a430() || culprit == (CEntity*)FUN_0024a2d0()) {
        s32 base = (u32)PlayerInFocus * 100;
        gPlayers[base + 85] += 20;
        ((f32*)gPlayers)[base + 86] += 10.0f;
        PropertyDamage += 4000 + (GetRandomNumber() & 0xFFFF) % 6000;
    }

    if (m_nEntityStatus == 0) {
        m_bFlag9 = 0;
        m_bUsesCollision = 0;
        m_vecFrictionMoveSpeed.y = 0.0f;
        m_vecFrictionMoveSpeed.z = 0.0f;
        m_vecMoveSpeed.x = 0.0f;
        m_vecFrictionMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.z = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
    }
    m_nEntityStatus = 5;
    m_bFlag21 = 1;
    m_nSetPieceExtendedRangeTime = m_snTimeInMilliseconds;
    FUN_003f4af8(&m_damageManager);

    if (m_nModelIndex != -0x3D8) {
        CAutomobile_SetBumperDamage((CAutomobile*)this, 0xC, 5, 0);
        CAutomobile_SetBumperDamage((CAutomobile*)this, 0xD, 6, 0);
        CAutomobile_SetDoorDamage((CAutomobile*)this, 0x12, 0, 0);
        CAutomobile_SetDoorDamage((CAutomobile*)this, 0x13, 1, 0);
        CAutomobile_SetDoorDamage((CAutomobile*)this, 10, 2, 0);
        CAutomobile_SetDoorDamage((CAutomobile*)this, 8, 3, 0);
        CAutomobile_SetDoorDamage((CAutomobile*)this, 0xB, 4, 0);
        CAutomobile_SetDoorDamage((CAutomobile*)this, 9, 5, 0);
        FUN_00138280(this, 5, 1);
        if (m_aCarNodes[5] != NULL) {
            RwObject* frame = NULL;
            RwFrameForAllObjects(m_aCarNodes[5], (void*)GetFirstVisibleAtomicCallback, &frame);
            if (frame != NULL) {
                frame->flags = 0;
            }
        }
    }

    m_fHealth = 0.0f;
    m_nBombTimer = 0;
    m_nAutomobileFlags &= 0xFFFFF8FFFFFFFFFFULL;
    CamShake(&TheCamera, 0.4f, m_matrix.pos.x, m_matrix.pos.y, m_matrix.pos.z);
    FUN_003e9568(this, culprit, m_matrix.pos);
    m_bFlag880 = 0;
    m_nFlags2C0 &= 0xFFFFFFFFFFFCFFFFULL;
    m_nFlags260 &= 0xFFFFAFFFFFFFFFFFULL;
    m_nFlags268 &= 0xFFFFFFFFFFDFFFFFULL;
    FUN_0014e228(this, 0);
    if ((m_nFlags260 & 0x20000000000ULL) != 0) {
        m_nFlags260 &= 0xFFFFFDFFFFFFFFFFULL;
        CCarCtrl_NumAmbulancesOnDuty--;
    }
    if ((m_nFlags260 & 0x40000000000ULL) != 0) {
        m_nFlags260 &= 0xFFFFFBFFFFFFFFFFULL;
        CCarCtrl_NumFiretrucksOnDuty--;
    }
    CVehicle_ChangeLawEnforcerState(this, 0);
    CFireManager_StartFireOnEntity(0.8f, gFireManager, this, culprit, 1, 1);
    RegisterCarBlownUpByPlayer(this);
    if (m_nModelIndex == -0x3D8) {
        CExplosion_AddExplosion(this, culprit, 0xC, &m_matrix.pos, 0, 1, 1, 0);
    } else {
        CExplosion_AddExplosion(this, culprit, 6, &m_matrix.pos, 0, 1, 1, 0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f97b8);
#endif

#ifdef NON_MATCHING
bool CAutomobile::IsDoorMissing(s32 door) {
    return (u8)CDamageManager_GetDoorStatus(&m_damageManager, door) == 3;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9c40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
bool CPlane::CanPedJumpOutCar(void) {
    CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(m_nModelIndex);
    if ((mi->m_nVehicleFlags & 0x40) != 0) {
        return m_vecFrictionMoveSpeed.Magnitude2D() > 0.3f;
    }
    if (m_matrix.at.z < 0.3f) {
        return false;
    }
    return FUN_003f3410(this) <= 50.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9c68);
#endif

#ifdef NON_MATCHING
extern "C" void SetPlaneDefaultVector(s32 enabled, s32 key) {
    if (key == 0xFFFF && enabled != 0) {
        D_00711F60.z = 0.0f;
        D_00711F60.x = 0.0f;
        D_00711F60.y = 0.45f;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9d50);
#endif

#ifdef NON_MATCHING
extern "C" void InitPlaneDefaultVector(void) __asm__("FUN_003f9d90");
extern "C" void InitPlaneDefaultVector(void) {
    SetPlaneDefaultVector(1, 0xFFFF);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9d90);
#endif

#ifdef NON_MATCHING
extern "C" CPlaneLinkListOwner* GetPlaneLinkList(void) __asm__("FUN_003f9db0");
extern "C" CPlaneLinkListOwner* GetPlaneLinkList(void) {
    if (D_0048A298 == NULL) {
        CPlaneLinkListOwner* owner = static_cast<CPlaneLinkListOwner*>(AllocMemory(sizeof(CPlaneLinkListOwner)));
        D_0048A298 = owner;
        owner->m_list.m_pTail = NULL;
        owner->m_list.m_pHead = NULL;
    }
    return D_0048A298;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9db0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9DF8);

#ifdef NON_MATCHING
extern "C" void FUN_003f9e00(CPlaneLinkListOwner* owner, CPlaneLinkNode* node) {
    owner->m_list.PushFront(node);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e00);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9E20);

#ifdef NON_MATCHING
void* IdentityPtr(void* value) __asm__("FUN_003f9e48");
void* IdentityPtr(void* value) {
    return value;
}
#else
extern "C" void* FUN_003f9e48(void* self) {
    return self;
}
#endif

#ifdef NON_MATCHING
void RslMatrixSetIdentity(CMatrix* mat) {
    u32* p = (u32*)mat;
    for (s32 i = 0xF; i >= 0; i--) {
        *p++ = 0;
    }
    mat->pos.pad = 1.0f;
    mat->right.x = 1.0f;
    mat->up.y = 1.0f;
    mat->at.z = 1.0f;
}

extern "C" void FUN_003f9e50(void* mat) {
    RslMatrixSetIdentity((CMatrix*)mat);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9e50);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9E90);

#ifdef NON_MATCHING
static inline void RslMatrixSetColumn(f32 x, f32 y, f32 z, f32 w, CMatrix* mat, s32 col) {
    switch (col) {
    case 1:
        mat->right.x = x;
        mat->up.x = y;
        mat->at.x = z;
        mat->pos.x = w;
        break;
    case 2:
        mat->right.y = x;
        mat->up.y = y;
        mat->at.y = z;
        mat->pos.y = w;
        break;
    case 3:
        mat->right.z = x;
        mat->up.z = y;
        mat->at.z = z;
        mat->pos.z = w;
        break;
    case 4:
        mat->right.pad = x;
        mat->up.pad = y;
        mat->at.pad = z;
        mat->pos.pad = w;
        break;
    }
}

extern "C" void FUN_003f9ea0(f32 x, f32 y, f32 z, f32 w, void* mat, s32 col) {
    RslMatrixSetColumn(x, y, z, w, (CMatrix*)mat, col);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9ea0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9F28);

#ifdef NON_MATCHING
void RslMatrixSetTranslate(CMatrix* mat, const CVectorPad* pos) {
    RslMatrixSetIdentity(mat);
    mat->pos = *pos;
    mat->pos.pad = 1.0f;
}

extern "C" void FUN_003f9f48(void* mat, void* pos) {
    RslMatrixSetTranslate((CMatrix*)mat, (const CVectorPad*)pos);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9f48);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003F9F90);

struct RslRect {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
};

#ifdef NON_MATCHING
void RslMatrixSetViewport(f32 nearZ, f32 farZ, f32 offsetX, f32 offsetY, CMatrix* mat, const RslRect* rect) {
    f32 wHalf = rect->w * 0.5f;
    f32 hNegHalf = rect->h * -0.5f;
    f32 posX = wHalf + offsetX + rect->x;
    f32 posY = rect->h * 0.5f + offsetY + rect->y;
    f32 posZ = (nearZ + farZ) * 0.5f;
    f32 scaleZ = (farZ - nearZ) * 0.5f;

    FUN_003f9e50(mat);
    mat->right.x = wHalf;
    mat->up.y = hNegHalf;
    mat->at.z = scaleZ;
    mat->pos.x = posX;
    mat->pos.y = posY;
    mat->pos.z = posZ;
}

extern "C" void FUN_003f9fa0(f32 nearZ, f32 farZ, f32 offsetX, f32 offsetY, CMatrix* mat, const RslRect* rect) {
    RslMatrixSetViewport(nearZ, farZ, offsetX, offsetY, mat, rect);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003f9fa0);
#endif

#ifdef NON_MATCHING
void RslMatrixSetPerspective(f32 nearZ, f32 farZ, f32 viewWindowX, f32 viewWindowY, CMatrix* mat) {
    FUN_003f9e50(mat);
    mat->pos.pad = 0.0f;
    mat->at.pad = 1.0f;
    mat->up.y = viewWindowY / viewWindowX;
    mat->at.z = -(farZ + nearZ) / (nearZ - farZ);
    mat->pos.z = (2.0f * farZ * nearZ) / (nearZ - farZ);
    mat->right.x = 1.0f / viewWindowX;
}

extern "C" void FUN_003fa060(f32 nearZ, f32 farZ, f32 viewWindowX, f32 viewWindowY, CMatrix* mat) {
    RslMatrixSetPerspective(nearZ, farZ, viewWindowX, viewWindowY, mat);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", FUN_003fa060);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/plane", func_003FA118);
