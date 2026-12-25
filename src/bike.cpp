#include "common.h"
#include "CBike.h"
#include "CCollision.h"
#include "CModelInfo.h"
#include "CCamera.h"
#include "CPed.h"
#include "CPad.h"
#include "CTimer.h"

extern "C" {
    extern void* D_00490F10;
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern void* gAnimManager __asm__("D_0048F048");

    void DestroyHeliDoorData(void* ptr, s32 inChrg) __asm__("FUN_003e5fd0");
    void DestroyRwMatrix(void* ptr) __asm__("FUN_002c04c8");
    void FUN_003e66f8(void* ptr, s32 inChrg);
    void CVehicle_DeleteFromPool(void* ptr) __asm__("FUN_003e6910");
    void FUN_003e6998(void* ptr, u32 modelIndex);
    void CClumpModelInfo_FillFrameArray(void* clump, void* nodes) __asm__("FUN_001072b8");
    void* RwFrameGetLTM(void* frame) __asm__("FUN_001b50b0");
    void FUN_00395190(void* mi, void* a, void* b);
    void CEntity_Render(void* ent) __asm__("FUN_003c3e58");
    void FUN_00174a90(void* audio, s32 sound);
    u32 FUN_00408058(void);
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 FUN_00224fd0(void* mgr, void* a, s32 grp, s32 anim);
    void CPed_SetVehicleAnim(void* ped, s32 assoc) __asm__("FUN_00219418");
    void* CPed_GetVehicleAnim(void* ped) __asm__("FUN_00219438");
    void FUN_0018ece8(void* assoc, void* cb, void* ped);
    void* CVehicle_GetPassenger(void* veh, s32 idx) __asm__("FUN_003f3968");
    void OnEnterCarTaskComplete(void) __asm__("FUN_002fd838");
    void CWorld_Remove(void* ent, s32 a) __asm__("FUN_0018fa50");
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, void* mat) __asm__("FUN_00472688");
    f32 GameCos(f32 a) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 a) __asm__("FUN_0044a2d0");
    void FUN_00356288(f32 x, f32 y, f32 z, void* phys);
    void CWorld_Add(void* ent) __asm__("FUN_0018f8f8");
    s32 FUN_003c3f58(void* a, void* b);
    s32 FUN_002b8ed0(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    void FUN_0036d480(void* ent, void* ref);
    void FUN_0034a930(void* a, void* b);
    void FUN_002c0988(void* dst, void* src, s32 op);
    void CColSphere_Set(f32 r, void* out, void* pos, s32 n1, s32 n2) __asm__("FUN_0031a1e0");
    void DMAudio_PlayOneShot(f32 a, f32 b, void* mgr, s32 id, s32 snd, void* ent = NULL) __asm__("FUN_002fa458");
    void FUN_0043b558(void* veh);
    f32 FUN_004080b8(void);
    void CPhysical_ApplyMoveForce(f32 x, f32 y, f32 z, void* phys) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32 x, f32 y, f32 z, f32 px, f32 py, f32 pz, void* phys) __asm__("FUN_00347e78");
    void CAutomobile_RemoveOccupant(void* veh, s32 a, s32 b, f32 c, s32 d) __asm__("FUN_003f0a58");
    void* FUN_003e5ff8(void* self, u8 createdBy);
    void FUN_0045cfb8(void* dst, s32 val, s32 size);
    void InitHeliDoorData(void* ptr) __asm__("FUN_003e5fa8");
    s32 CAnimManager_GetAnimationBlockIndex(void* mgr, const char* name) __asm__("FUN_00224e48");
    void FUN_003f3790(void* veh);
    void FUN_003f3398(void* veh);
    f32 Tan(f32 a) __asm__("FUN_0044a3c0");
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    s32 FUN_00369450(f32 mod, void* water, void* ent, CVector* outBuoy, CVector* outImp);
    f32 FUN_0044aa28(f32 base, f32 exp);
    void SetFrictionMoveSpeed(void* phys, CVectorPad* vel) __asm__("FUN_003562c0");
    s32 IsPedPlayer(void* ped) __asm__("FUN_0020c310");
    void CPed_InflictDamage(f32 dt, void* ped, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_001d7940");
    void* FUN_0024a2d0(void);
    s32 FUN_00377520(void* cam);
    s32 CCamera_GetLookDirection(void* cam) __asm__("FUN_003774a8");
    void FUN_001e9040(f32 a, s32 id, CVectorPad* pos, CVectorPad* vel, s32 e, s32 f, s32 g, s32 h, s32 i);
    void CParticle_AddParticleColor(f32 a, s32 id, CVectorPad* pos, CVectorPad* vel, s32 e, u32* col, s32 g, s32 h, s32 i) __asm__("FUN_001e9078");
    void CPed_GetPositionToOpenCarDoor(CVectorPad* out, void* veh, s32 door, s32 unk) __asm__("FUN_00303800");
    s32 CWorld_GetIsLineOfSightClear(CVectorPad* p1, CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    s32 CWorld_TestSphereAgainstWorld(f32 r, CVectorPad* p, void* ign, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_00197908");
    s32 CWorld_ProcessVerticalLine(f32 z, CVectorPad* pos, void* outCol, void* outEnt, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_001921a0");
    void CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 a, void* outEnt) __asm__("FUN_0026ee50");
    void* GetPad(s32 pad) __asm__("FUN_002852a8");
    s32 FUN_002860b0(void* pad);
    s32 FUN_00285fa0(void* pad);
    void FUN_003f3718(void* veh, s32 on);
    s32 CPad_GetSteeringLeftRight(void* pad) __asm__("FUN_002852c0");
    s32 CPad_GetSteeringUpDown(void* pad) __asm__("FUN_00285460");
    s32 CPad_GetAccelerate(void* pad) __asm__("FUN_002861d0");
    s32 CPad_GetBrake(void* pad) __asm__("FUN_00286030");
    void* FUN_0024a430(void);
    void FUN_00237c30(void* ped);
    s32 FUN_00225148(f32 speed, void* mgr, void* clump, s32 grp, s32 anim);
    void OnPullOutTaskComplete(void) __asm__("FUN_002fd098");
    void QuitEnteringCar(void* ped) __asm__("FUN_003021c0");
    void CPed_SetFall(void* ped, s32 a, s32 b, s32 c) __asm__("FUN_002022f0");
    void OnJackCarTaskComplete(void) __asm__("FUN_002fd668");
    void SetBeingDraggedFromCar(void* ped, void* veh, s16 door, s32 a) __asm__("FUN_00300818");
    s32 CPed_IsGangMember(void* ped) __asm__("FUN_0020c320");
    void NotifyTargetPedJacked(void* p1, void* p2) __asm__("FUN_00307550");
    void* FUN_001787e8(void* clump, s32 animId);
    void FUN_0018eb70(f32 time, void* assoc);

    void CCoronas_RegisterCorona(u32 id, u8 red, u8 green, u8 blue, u8 alpha, const CVectorPad& coors, f32 size, f32 drawDist, u8 type, u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle, s32 useNearDist, f32 nearDist, void* pAttachedTo) __asm__("FUN_0027dd10");
    void FUN_0027e0e8(u32 id, const CVectorPad& coors, f32 drawDist, f32 someAngle);
    void FUN_0016af98(CVectorPad* pos, CVectorPad* right, CVectorPad* up, CVectorPad* at, u8 type, u8 r, u8 g, u8 b);
    void FUN_0038aa58(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 maxViewAngle, f32 drawDist, f32 scale, void* veh, void* id, void* texture, CVectorPad* pos, u8 red, u8 green, u8 blue, s32 unk15);
    void CPointLights_AddLight(f32 range, f32 r, f32 g, f32 b, s32 fogType, CVectorPad* pos, CVectorPad* dir, s32 a7, s32 a8) __asm__("FUN_0040e1d0");
    void FUN_0038a118(void* veh, s32 type);
    f32 FUN_003e6b68(f32 denom, s32 type, f32* a, f32* b);
    void FUN_00404ce8(void* quat, void* axis, f32 angle);
    void FUN_00404d70(void* quat, void* mat);
    void FUN_00407b68(f32 dirX, f32 dirY, s32 id, const CVectorPad* pos, s32 type, u32* pStop);
    s32 FUN_0036c558(u8 surfaceType);
    void FUN_003ef900(void);
    f32 Acos(f32 x) __asm__("FUN_0044a448");
    f32 FUN_0044a548(f32 x);

    s32 FUN_003e6be8(void* self);
    void FUN_003e9e38(void* self);
    void FUN_0036c100(void* veh);
    void FUN_003eee68(void* self);
    void FUN_0036d5e8(void* ent);
    void FUN_002cf818(void* veh);
    void FUN_00428c48(void* veh);
    void FUN_00348988(void* phys);
    void FUN_00433918(void* veh, s32 bInit);
    void FUN_001c8e58(f32 speed, void* handling, u8* pGear);
    void FUN_004380e0(void* veh);
    void FUN_002c1b18(void* ped);
    s32 FUN_0043c930(f32 x, f32 y);
    s32 FUN_0034a220(void* phys);
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    s32 FUN_0034e0e8(f32 p1, f32 p2, f32 p3, void* self, CVector* normal, CVector* pos, f32* outImpulse);
    s32 FUN_0034e1d8(f32 p1, f32 p2, f32 p3, void* self, CVector* normal, CVector* pos, CVector* dir, f32* outImpulse);
    s32 FUN_0034e348(f32 p1, f32 p2, void* self, CVector* normal, CVector* pos, CVector* dir);
    f32 FUN_001c8960(void* handling, f32* gasPedal, u8* pGear, f32* pChangeGearTime, f32* pFwdSpeed, void* a, void* b, u8 driveWheels, s32 gripCheat);
    f32 FUN_0036c4f8(void* colPoint);
    f32 FUN_0036c5b8(u8 surfaceType);
    void FUN_003e7618(f32 p1, f32 p2, f32 p3, f32 p4, void* self, f32* p6, f32* p7, f32* p8, f32* p9, s32 p10, s8 p11, f32* p12, s32* p13, s32 p14, s16 p15);
    void FUN_003f34f0(void* self, f32* pos);
    s32 FUN_003e9768(void* self);
    s32 FUN_00285e08(void* pad);
    s32 FUN_00285e80(void* pad);
    u32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    void FUN_003e86d0(void* self);
    void FUN_0042b718(void* self);
    void CPad_StartShake(void* pad, s16 duration, u8 strength) __asm__("FUN_00283908");
    void FUN_00433eb0(void* veh);

    extern f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
    extern f32 D_006F2B1C;
    extern f32 D_006F2B18;

    extern f32 D_00487A68;
    extern f32 D_0048878C;
    extern f32 D_00488790;
    extern f32 D_00488794;
    extern f32 D_00488798;
    extern f32 D_0048879C;
    extern f32 D_004887A0;
    extern f32 D_004887A4;
    extern f32 D_004887A8;
    extern f32 D_004887AC;
    extern f32 D_004887B0;
    extern f32 D_004887B4;
    extern void* gpShadowExplosionTex __asm__("D_0048917C");
    extern void* D_00489180;
    extern u32 D_0048A15C;
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 D_004CD138;
    extern f32 WetRoads __asm__("D_004CD13C");
    extern u8 D_004CD140;
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
    extern f32 Foggyness __asm__("D_004CD14C");
    extern u8 D_005147A8[];
    extern u8 D_00520D60[];
    extern f32 D_006F2B00;
    extern s32 D_006F2B08[2];
    extern CVectorPad D_006F2B20;
    extern u8 D_006F3F20[];
    extern f32 TheCamera_LODDistMultiplier __asm__("D_006F4CAC");
    extern char D_004B83C8[];
    extern char D_004B83D0[];
    extern char D_004B83D8[];
}

extern "C" void FUN_00335ab0(CBike* self, u32 modelIndex);
extern "C" void FUN_003451a8(CBike* self);
extern "C" s32 FUN_003468f0(CBike* self);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CBike* CBike::Construct(s32 modelIndex, u8 createdBy) {
    FUN_003e5ff8(this, createdBy);
    m_vtable = &D_00490F10;
    m_sLeanMatrix.m_pMatrix = NULL;
    m_sLeanMatrix.m_bOwnsMatrix = 0;
    InitHeliDoorData(&m_nBikeAnimType);

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(modelIndex));
    s32 animGroup = mi->base.GetAnimFileIndex();
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    if (animGroup == CAnimManager_GetAnimationBlockIndex(gAnimManager, D_004B83C8)) {
        m_nBikeAnimType = 4;
    } else {
        animGroup = mi->base.GetAnimFileIndex();
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        if (animGroup == CAnimManager_GetAnimationBlockIndex(gAnimManager, D_004B83D0)) {
            m_nBikeAnimType = 6;
        } else {
            animGroup = mi->base.GetAnimFileIndex();
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            m_nBikeAnimType = (animGroup == CAnimManager_GetAnimationBlockIndex(gAnimManager, D_004B83D8)) ? 5 : 3;
        }
    }

    m_fFireBlowUpTimer = 0.0f;
    m_doingBurnout = 0;
    m_nUnk358 = 6;
    m_vehType = 6;
    m_nFlags268 &= ~1ULL;
    FUN_00335ab0(this, modelIndex);

    m_pHandlingData = mi->m_pHandlingData;
    m_pBikeHandling = static_cast<tBikeHandlingData*>(mi->m_pBikeHandling);
    m_pFlyingHandlingData = mi->m_pFlyingHandlingData;
    FUN_003f3790(this);
    m_nUnk5EA = 0;
    m_bike_unused1 = 20.0f;
    FUN_003f3398(this);
    m_fRearForkLength = 0.0f;
    m_fFrontForkY = 0.0f;
    m_fFrontForkZ = 0.0f;
    m_fFrontForkSlope = Tan(mi->m_bikeSteerAngle * 0.017453294f);

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    m_fMass = handling->m_fMass;
    m_fTurnMass = handling->m_fTurnMass;
    m_vecTurnSpeedAvg = handling->m_vecCentreOfMass;
    CentreOfMass().z = 0.1f;
    f32 dragMult = handling->m_fDragMult;
    m_fAirResistance = (dragMult > 0.01f) ? (dragMult * 0.0005f) : dragMult;
    m_fElasticity = 0.05f;
    m_fPercentSubmerged = handling->m_fBuoyancy;
    m_nFlags268 &= ~0x60000ULL;
    BikeFlags64() &= ~0x0000001F00000000ULL;
    m_nPhysicalFlags2 &= ~2ULL;
    m_fTireTemperature = 1.0f;
    m_fSteerAngle = 0.0f;
    m_fGasPedal = 0.0f;
    m_fBrakePedal = 0.0f;
    m_fLeanInput = 0.0f;
    m_fWheelAngle = 0.0f;
    m_fLeanLRAngle = 0.0f;
    m_fLeanLRAngle2 = 0.0f;
    m_fPedLeanAmountLR = 0.0f;
    m_fPedLeanAmountUD = 0.0f;
    m_pSetOnFireEntity = NULL;
    m_fGasPedalAudio = 0.0f;
    m_fBrakeDestabilization = 0.0f;
    m_fVelocityChangeForAudio = 0.0f;
    m_fUnk664 = 0.0f;

    for (s32 i = 0; i < 2; i++) {
        m_afWheelRotation[i] = 0.0f;
        m_afWheelSpeed[i] = 0.0f;
        m_anWheelState[i] = 0;
        m_anWheelSkidmarkType[i] = 0;
        m_abWheelSkidmarkBloody[i] = 0;
        m_abWheelSkidmarkUnk[i] = 0;
        m_anWheelStatus[i] = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        m_aGroundPhysical[i] = NULL;
        m_aWheelColPos[i].x = 0.0f;
        m_aWheelColPos[i].y = 0.0f;
        m_aWheelColPos[i].z = 0.0f;
        m_aWheelColPos[i].pad = 0.0f;
        m_afWheelSuspHeights[i] = 1.0f;
        m_afWheelSuspHeightsPrev[i] = 1.0f;
        m_afWheelTimer[i] = 0.0f;
    }
    m_fHeightAboveRoad = 0.0f;
    m_fTraction = 1.0f;
    m_nWheelsOnGround = 0;
    m_nDriveWheelsOnGround = 0;
    m_nDriveWheelsOnGroundPrev = 0;

    CColModel* colModel = mi->base.GetColModel();
    CColLine* lines = colModel->GetLines();
    if (lines == NULL) {
        colModel->m_nNumLines = 4;
        lines = static_cast<CColLine*>(OperatorNewArray(0x80));
        colModel->m_pLines = lines;
    }
    lines[0].m_vecStart.z = 99999.992f;
    SetupSuspensionLines();

    AutoPilot.m_nCarMission = MISSION_NONE;
    AutoPilot.m_nTempAction = 0;
    AutoPilot.m_nAntiReverseTimer = m_snTimeInMilliseconds;
    AutoPilot.m_nFlags &= ~0x40000ULL;
    m_nFlags = (m_nFlags & ~0x121F0ULL) | 0x10020ULL;
    m_nFlags260 &= ~0x000F000000000000ULL;
    m_nFlags5E8 &= ~0x000F000000000000ULL;
    m_pBombRigger = NULL;
    m_bLeanMatrixClean = 0;
    m_sLeanMatrix.m_matrix = m_matrix;
    m_sLeanMatrix.UpdateRW();
    return this;
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00335298);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::Destroy(s32 inChrg) {
    m_vtable = &D_00490F10;
    DestroyHeliDoorData(&m_nBikeAnimType, 2);
    if (m_sLeanMatrix.m_bOwnsMatrix && m_sLeanMatrix.m_pMatrix != NULL) {
        DestroyRwMatrix(m_sLeanMatrix.m_pMatrix);
    }
    FUN_003e66f8(this, 0);
    if (inChrg & 1) {
        CVehicle_DeleteFromPool(this);
    }
}
#else
extern "C" void FUN_00335a20(CBike* self, s32 __in_chrg) {
    *(void**)((u8*)self + 0x5C) = &D_00490F10;
    DestroyHeliDoorData(&self->m_nBikeAnimType, 2);
    CPlaceable* lean = &self->m_sLeanMatrix;
    if (lean->m_bOwnsMatrix && lean->m_pMatrix != NULL) {
        DestroyRwMatrix(lean->m_pMatrix);
    }
    FUN_003e66f8(self, 0);
    if (__in_chrg & 1) {
        CVehicle_DeleteFromPool(self);
    }
}
#endif

extern "C" void FUN_00335ae0(CBike* self);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::SetModelIndex(u32 modelIndex) {
    FUN_003e6998(this, modelIndex);
    SetupModelNodes();
}
#else
extern "C" void FUN_00335ab0(CBike* self, u32 modelIndex) {
    FUN_003e6998(self, modelIndex);
    FUN_00335ae0(self);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::SetupModelNodes(void) {
    for (s32 i = 9; i >= 0; i--) {
        m_aBikeNodes[i] = NULL;
    }
    CClumpModelInfo_FillFrameArray(m_pRwObject, m_aBikeNodes);
}
#else
extern "C" void FUN_00335ae0(CBike* self) {
    s32 i;
    for (i = 9; i >= 0; i--) {
        self->m_aBikeNodes[i] = NULL;
    }
    CClumpModelInfo_FillFrameArray(self->m_pRwObject, self->m_aBikeNodes);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::SetupSuspensionLines(void) {
    const f32 FAKESUSPENSION = 99999.992f;
    const s32 WHEEL_FRONT_NODE = 4;
    const s32 WHEEL_REAR_NODE = 5;
    const s32 FORKS_REAR_NODE = 3;
    const s32 FORKS_FRONT_NODE = 2;

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CColModel* colModel = mi->base.GetColModel();
    CColLine* lines = colModel->GetLines();
    bool initialized = (lines[0].m_vecStart.z != FAKESUSPENSION);
    f32 wheelScale = mi->m_wheelScale;

    for (s32 i = 0; i < 4; i++) {
        CVectorPad posn;
        if (initialized) {
            posn = lines[i].m_vecStart;
            posn.z = (i < 2) ? m_afWheelBasePosition[0] : m_afWheelBasePosition[1];
        } else {
            RwFrame* node = NULL;
            f32 suspOffset = 0.0f;
            switch (i) {
            case 0:
                node = reinterpret_cast<RwFrame*>(m_aBikeNodes[WHEEL_FRONT_NODE]);
                suspOffset = 0.25f * wheelScale;
                break;
            case 1:
                node = reinterpret_cast<RwFrame*>(m_aBikeNodes[WHEEL_FRONT_NODE]);
                suspOffset = -0.25f * wheelScale;
                break;
            case 2:
                node = reinterpret_cast<RwFrame*>(m_aBikeNodes[WHEEL_REAR_NODE]);
                suspOffset = 0.25f * wheelScale;
                break;
            case 3:
                node = reinterpret_cast<RwFrame*>(m_aBikeNodes[WHEEL_REAR_NODE]);
                suspOffset = -0.25f * wheelScale;
                break;
            }

            CMatrix mat = node->modelling;
            for (RwFrame* p = reinterpret_cast<RwFrame*>(node->object.parent); p != NULL; ) {
                FUN_002c0988(&mat, &p->modelling, 2);
                p = reinterpret_cast<RwFrame*>(p->object.parent);
                if (p == node) {
                    p = NULL;
                }
            }
            posn = mat.pos;

            if (i == 0) {
                m_afWheelBasePosition[0] = posn.z;
            } else if (i == 2) {
                m_afWheelBasePosition[1] = posn.z;
                RwFrame* fork = reinterpret_cast<RwFrame*>(m_aBikeNodes[FORKS_REAR_NODE]);
                if (fork != NULL) {
                    CMatrix forkMat = fork->modelling;
                    for (RwFrame* p = reinterpret_cast<RwFrame*>(fork->object.parent); p != NULL; ) {
                        FUN_002c0988(&forkMat, &p->modelling, 2);
                        p = reinterpret_cast<RwFrame*>(p->object.parent);
                        if (p == fork) {
                            p = NULL;
                        }
                    }
                    f32 dy = posn.y - forkMat.pos.y;
                    f32 dz = posn.z - forkMat.pos.z;
                    m_fRearForkLength = CVectorSqrt(dy * dy + dz * dz);
                }
            }
            posn.y += suspOffset;
        }

        tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
        f32 suspUpper = handling->m_fSuspensionUpperLimit;
        f32 suspLower = handling->m_fSuspensionLowerLimit;
        posn.z += suspUpper;
        lines[i].m_vecStart = posn;
        posn.z += suspLower - suspUpper;
        posn.z -= wheelScale * 0.5f;
        lines[i].m_vecEnd = posn;

        m_afSuspensionSpringLength[i] = suspUpper - suspLower;
        m_afSuspensionLineLength[i] = lines[i].m_vecStart.z - lines[i].m_vecEnd.z;
    }

    if (!initialized) {
        RwFrame* fork = reinterpret_cast<RwFrame*>(m_aBikeNodes[FORKS_FRONT_NODE]);
        CMatrix mat = fork->modelling;
        for (RwFrame* p = reinterpret_cast<RwFrame*>(fork->object.parent); p != NULL; ) {
            FUN_002c0988(&mat, &p->modelling, 2);
            p = reinterpret_cast<RwFrame*>(p->object.parent);
            if (p == fork) {
                p = NULL;
            }
        }
        m_fFrontForkY = mat.pos.y;
        m_fFrontForkZ = mat.pos.z;
    }

    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    m_fHeightAboveRoad = m_afSuspensionSpringLength[0] *
                             (1.0f - 1.0f / (handling->m_fSuspensionForceLevel * 4.0f)) -
                         lines[0].m_vecStart.z + wheelScale * 0.5f;
    for (s32 i = 0; i < 2; i++) {
        m_afWheelPosition[i] = wheelScale * 0.5f - m_fHeightAboveRoad;
    }

    if (lines[0].m_vecEnd.z < colModel->m_boundBox.m_vecMin.z) {
        colModel->m_boundBox.m_vecMin.z = lines[0].m_vecEnd.z;
    }
    f32 minRadius = colModel->m_boundBox.m_vecMin.Magnitude();
    f32 maxRadius = colModel->m_boundBox.m_vecMax.Magnitude();
    f32 radius = (minRadius < maxRadius) ? maxRadius : minRadius;
    if (colModel->m_boundSphere.m_fRadius < radius) {
        colModel->m_boundSphere.m_fRadius = radius;
    }
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00335b28);
#endif

#ifdef NON_MATCHING
void CBike::GetComponentPosition(s32 nodeIdx, CVectorPad* out) {
    void* frame = m_aBikeNodes[nodeIdx];
    if (frame != NULL) {
        CMatrix* mat = static_cast<CMatrix*>(RwFrameGetLTM(frame));
        CVectorPad tmp;
        tmp.x = mat->pos.x;
        tmp.y = mat->pos.y;
        tmp.z = mat->pos.z;
        out->x = tmp.x;
        out->y = tmp.y;
        out->z = tmp.z;
        out->pad = tmp.pad;
    }
}
#else
extern "C" void FUN_00336100(CBike* self, s32 nodeIdx, CVectorPad* out) {
    void* frame = self->m_aBikeNodes[nodeIdx];
    if (frame != NULL) {
        CMatrix* mat = (CMatrix*)RwFrameGetLTM(frame);
        CVectorPad* pos = &mat->pos;
        CVectorPad tmp;
        tmp.x = pos->x;
        tmp.y = pos->y;
        tmp.z = pos->z;
        out->x = tmp.x;
        out->y = tmp.y;
        out->z = tmp.z;
        out->pad = tmp.pad;
    }
}
#endif

extern "C" bool func_00336168(CBike* self, s32 nodeIdx) {
    return self->m_aBikeNodes[nodeIdx] != NULL;
}

#ifdef NON_MATCHING
struct CMatrixAttached : public CMatrix {
    CMatrix* m_pMatrix;
    void* m_pEntry;
    u64 m_bOwnsMatrix : 1;
    u64 m_nFlagsRest : 63;

    inline void CopyFromMatrix(const CMatrix& rhs) {
        right.x = rhs.right.x;
        right.y = rhs.right.y;
        right.z = rhs.right.z;
        up.x = rhs.up.x;
        up.y = rhs.up.y;
        up.z = rhs.up.z;
        at.x = rhs.at.x;
        at.y = rhs.at.y;
        at.z = rhs.at.z;
        pos.x = rhs.pos.x;
        pos.y = rhs.pos.y;
        pos.z = rhs.pos.z;
    }

    inline CMatrixAttached() {
        m_pMatrix = NULL;
        m_bOwnsMatrix = 0;
    }

    inline CMatrixAttached(const CMatrix& rhs) {
        m_pMatrix = NULL;
        m_bOwnsMatrix &= ~1ULL;
        CopyFromMatrix(rhs);
    }

    inline CMatrixAttached(CMatrix* mat, bool owner = false) {
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline ~CMatrixAttached() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }

    inline void CopyToMatrix(CMatrix* dst) const {
        dst->right.x = right.x;
        dst->right.y = right.y;
        dst->right.z = right.z;
        dst->up.x = up.x;
        dst->up.y = up.y;
        dst->up.z = up.z;
        dst->at.x = at.x;
        dst->at.y = at.y;
        dst->at.z = at.z;
        dst->pos.x = pos.x;
        dst->pos.y = pos.y;
        dst->pos.z = pos.z;
    }

    inline void Detach() {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            DestroyRwMatrix(m_pMatrix);
        }
        m_bOwnsMatrix = 0;
        m_pMatrix = NULL;
    }

    inline void Attach(CMatrix* mat, bool owner = false) {
        if (m_pMatrix != NULL && m_bOwnsMatrix) {
            DestroyRwMatrix(m_pMatrix);
        }
        m_bOwnsMatrix = owner;
        m_pMatrix = mat;
        CopyFromMatrix(*m_pMatrix);
    }

    inline CMatrixAttached& operator=(const CMatrix& rhs) {
        CopyFromMatrix(rhs);
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
        return *this;
    }

    inline void SetUnity() {
        right = CVectorPad(1.0f, 0.0f, 0.0f);
        up = CVectorPad(0.0f, 1.0f, 0.0f);
        at = CVectorPad(0.0f, 0.0f, 1.0f);
        pos = CVectorPad(0.0f, 0.0f, 0.0f);
    }

    inline void SetRotate(f32 x, f32 y, f32 z) {
        f32 cx = GameCos(x);
        f32 sx = GameSin(x);
        f32 cy = GameCos(y);
        f32 sy = GameSin(y);
        f32 cz = GameCos(z);
        f32 sz = GameSin(z);

        pos = CVectorPad(0.0f, 0.0f, 0.0f);
        right.x = cz * cy - sz * sx * sy;
        right.y = sz * cy + cz * sx * sy;
        right.z = -cx * sy;
        up.x = -sz * cx;
        up.y = cz * cx;
        up.z = sx;
        at.x = cz * sy + sz * sx * cy;
        at.y = sz * sy - cz * sx * cy;
        at.z = cx * cy;
    }

    inline void RotateY(f32 angle) {
        f32 c = GameCos(angle);
        f32 s = GameSin(angle);
        f32 rx = right.x, rz = right.z;
        f32 ux = up.x, uz = up.z;
        f32 ax = at.x, az = at.z;
        f32 px = pos.x, pz = pos.z;

        right.x = c * rx + s * rz;
        right.z = -s * rx + c * rz;
        up.x = c * ux + s * uz;
        up.z = -s * ux + c * uz;
        at.x = c * ax + s * az;
        at.z = -s * ax + c * az;
        pos.x = c * px + s * pz;
        pos.z = -s * px + c * pz;
    }

    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            CopyToMatrix(m_pMatrix);
        }
    }
};

static inline f32 BikeSqrtF(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 BikeInvSqrtF(f32 x) {
    f32 res;
    __asm__("rsqrt.s\t%0,%1,%2" : "=f"(res) : "f"(1.0f), "f"(x));
    return res;
}

static inline CVectorPad TransformVec(const CMatrix& mat, const CVectorPad& v) {
    CVectorPad out;
    out.x = mat.right.x * v.x + mat.up.x * v.y + mat.at.x * v.z + mat.pos.x;
    out.y = mat.right.y * v.x + mat.up.y * v.y + mat.at.y * v.z + mat.pos.y;
    out.z = mat.right.z * v.x + mat.up.z * v.y + mat.at.z * v.z + mat.pos.z;
    return out;
}

static inline CMatrix MultiplyMatrices(const CMatrix& m1, const CMatrix& m2) {
    CMatrix res;
    res.right.x = m1.right.x * m2.right.x + m1.up.x * m2.right.y + m1.at.x * m2.right.z;
    res.right.y = m1.right.y * m2.right.x + m1.up.y * m2.right.y + m1.at.y * m2.right.z;
    res.right.z = m1.right.z * m2.right.x + m1.up.z * m2.right.y + m1.at.z * m2.right.z;

    res.up.x = m1.right.x * m2.up.x + m1.up.x * m2.up.y + m1.at.x * m2.up.z;
    res.up.y = m1.right.y * m2.up.x + m1.up.y * m2.up.y + m1.at.y * m2.up.z;
    res.up.z = m1.right.z * m2.up.x + m1.up.z * m2.up.y + m1.at.z * m2.up.z;

    res.at.x = m1.right.x * m2.at.x + m1.up.x * m2.at.y + m1.at.x * m2.at.z;
    res.at.y = m1.right.y * m2.at.x + m1.up.y * m2.at.y + m1.at.y * m2.at.z;
    res.at.z = m1.right.z * m2.at.x + m1.up.z * m2.at.y + m1.at.z * m2.at.z;

    res.pos.x = m1.right.x * m2.pos.x + m1.up.x * m2.pos.y + m1.at.x * m2.pos.z + m1.pos.x;
    res.pos.y = m1.right.y * m2.pos.x + m1.up.y * m2.pos.y + m1.at.y * m2.pos.z + m1.pos.y;
    res.pos.z = m1.right.z * m2.pos.x + m1.up.z * m2.pos.y + m1.at.z * m2.pos.z + m1.pos.z;
    return res;
}

static inline f32 BikeAbsF(f32 x) {
    return x < 0.0f ? -x : x;
}

static inline f32 BikeClampF(f32 x, f32 lo, f32 hi) {
    if (x < lo) return lo;
    if (x < hi) return x;
    return hi;
}

// Logic-verified against SLUS_215.90
void CBike::SetComponentRotation(s32 component, CVector rotation) {
    CMatrixAttached mat((CMatrix*)((u8*)m_aBikeNodes[component] + 0x10));
    CVectorPad pos = mat.GetPosition();
    mat.SetRotateX(rotation.x * 0.017453294f);
    mat.SetRotateY(rotation.y * 0.017453294f);
    mat.SetRotateZ(rotation.z * 0.017453294f);
    mat.Translate(pos);
    mat.UpdateRW();
}

extern "C" void FUN_00336180(CBike* self, s32 component, CVector* rotation) {
    self->SetComponentRotation(component, *rotation);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00336180);
#endif

INCLUDE_ASM("asm/nonmatchings/bike", func_00336448);

INCLUDE_ASM("asm/nonmatchings/bike", func_00336C98);

#ifdef NON_MATCHING
void CBike::ReduceHornCounter(void) {
    if (m_nCarHornTimer != 0) {
        m_nCarHornTimer--;
    }
}
#else
extern "C" void FUN_00336ca0(CBike* self) {
    s32* timer = (s32*)((u8*)self + 0x2B4);
    if (*timer != 0) {
        (*timer)--;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct cBuoyancy;
extern cBuoyancy mod_Buoyancy __asm__("D_006F3F20");
extern u8 DMAudio[] __asm__("D_00520D60");

s32 cBuoyancy_ProcessBuoyancy(f32 buoyancy, cBuoyancy* self, CPhysical* entity,
                              CVectorPad* outPoint, CVectorPad* outImpulse)
    __asm__("FUN_00369450");
void CPhysical_ApplyMoveForce(f32 fx, f32 fy, f32 fz, CPhysical* self)
    __asm__("FUN_00347d20");
void CPhysical_ApplyTurnForce(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self)
    __asm__("FUN_00347e78");
f32 Pow(f32 base, f32 exponent) __asm__("FUN_0044aa28");
void CVehicle_RemoveOccupant(CVehicle* veh, s32 exitType, s32 dir, CPed* ped, s32 doCrime)
    __asm__("FUN_003f0a58");
void DMAudio_PlayOneShot(f32 volume, f32 unk, void* audioMgr, s32 audioEntity, u16 soundId)
    __asm__("FUN_002fa458");

void CBike::ProcessBuoyancy(void) {
    const s32 WEAPONTYPE_DROWNING = 0x2E;
    const u16 SOUND_WATER_FALL = 0xA5;

    CVectorPad point;
    CVectorPad impulse;

    if (!cBuoyancy_ProcessBuoyancy(m_fPercentSubmerged, &mod_Buoyancy, this, &point, &impulse)) {
        m_bIsDrowning = false;
        m_bIsInWater = false;
        m_bTouchingWater = false;
        m_nWaterSplashSoundPlayed = 0;
        return;
    }

    m_bTouchingWater = true;
    CPhysical_ApplyMoveForce(impulse.x, impulse.y, impulse.z, this);
    CPhysical_ApplyTurnForce(impulse.x, impulse.y, impulse.z,
                             point.x, point.y, point.z, this);

    f32 timeStep = ms_fTimeStep > 0.5f ? ms_fTimeStep : 0.5f;
    f32 impulseRatio = impulse.z / (m_fMass * timeStep * 0.008f);
    f32 waterResistance = Pow(1.0f - impulseRatio * 0.05f, ms_fTimeStep);

    CVectorPad newVelocity;
    newVelocity.x = m_vecFrictionMoveSpeed.x * waterResistance;
    newVelocity.y = m_vecFrictionMoveSpeed.y * waterResistance;
    newVelocity.z = m_vecFrictionMoveSpeed.z * waterResistance;
    newVelocity.pad = m_vecFrictionMoveSpeed.pad;
    SetFrictionMoveSpeed(newVelocity);
    m_vecMoveSpeed.x *= waterResistance;
    m_vecMoveSpeed.y *= waterResistance;
    m_vecMoveSpeed.z *= waterResistance;

    if (impulseRatio <= 0.8f &&
        (impulseRatio <= 0.4f ||
         (m_afWheelSuspHeights[0] != 1.0f &&
          m_afWheelSuspHeights[1] != 1.0f &&
          m_afWheelSuspHeights[2] != 1.0f &&
          m_afWheelSuspHeights[3] != 1.0f))) {
        m_bIsInWater = false;
        m_bIsDrowning = false;
        return;
    }

    m_bIsInWater = true;
    m_bIsDrowning = true;

    if (m_vecFrictionMoveSpeed.z < -0.1f) {
        newVelocity = m_vecFrictionMoveSpeed;
        newVelocity.z = -0.1f;
        SetFrictionMoveSpeed(newVelocity);
    }

    CPed* driver = static_cast<CPed*>(m_pDriver);
    if (driver == NULL) {
        if (!m_nWaterSplashSoundPlayed) {
            m_nWaterSplashSoundPlayed = 1;
            DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, m_audioEntityId, SOUND_WATER_FALL);
        }
    } else {
        driver->m_bTouchingWater = true;
        if (driver->IsPlayer() != 0 || !m_bWaterTight) {
            if (m_afWheelSuspHeights[0] >= 1.0f &&
                m_afWheelSuspHeights[1] >= 1.0f &&
                m_afWheelSuspHeights[2] >= 1.0f &&
                m_afWheelSuspHeights[3] >= 1.0f) {
                CVehicle_RemoveOccupant(this, WEAPONTYPE_DROWNING, 0, driver, 0);
            } else {
                driver->InflictDamage(NULL, WEAPONTYPE_DROWNING, ms_fTimeStep, 0, 0, 0);
            }
        }
    }

    for (s32 i = 0; i < (s32)m_nMaxPassengers; i++) {
        if (GetPassenger(i) != NULL) {
            GetPassenger(i)->m_bTouchingWater = true;
            if (GetPassenger(i)->IsPlayer() != 0 || !m_bWaterTight) {
                if (m_afWheelSuspHeights[0] >= 1.0f &&
                    m_afWheelSuspHeights[1] >= 1.0f &&
                    m_afWheelSuspHeights[2] >= 1.0f &&
                    m_afWheelSuspHeights[3] >= 1.0f) {
                    CVehicle_RemoveOccupant(this, WEAPONTYPE_DROWNING, 0, GetPassenger(i), 0);
                } else {
                    GetPassenger(i)->InflictDamage(NULL, WEAPONTYPE_DROWNING, ms_fTimeStep, 0, 0, 0);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00336cb8);
#endif

#ifdef NON_MATCHING
static inline f32 BikeDot(const CVectorPad& a, const CVectorPad& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline CVectorPad BikeCross(const CVectorPad& a, const CVectorPad& b) {
    CVectorPad r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static inline void BikeNormalise(CVectorPad& v) {
    f32 lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq <= 0.0f) {
        v.x = 1.0f;
    } else {
        f32 inv = BikeInvSqrtF(lenSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline CVectorPad BikeMul3x3(const CMatrix& m, const CVectorPad& v) {
    CVectorPad r;
    r.x = m.right.x * v.x + m.up.x * v.y + m.at.x * v.z;
    r.y = m.right.y * v.x + m.up.y * v.y + m.at.y * v.z;
    r.z = m.right.z * v.x + m.up.z * v.y + m.at.z * v.z;
    return r;
}

static inline CVectorPad BikeMul3x3T(const CVectorPad& v, const CMatrix& m) {
    CVectorPad r;
    r.x = m.right.x * v.x + m.right.y * v.y + m.right.z * v.z;
    r.y = m.up.x * v.x + m.up.y * v.y + m.up.z * v.z;
    r.z = m.at.x * v.x + m.at.y * v.y + m.at.z * v.z;
    return r;
}

static inline f32 BikeMinF(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static inline f32 BikeMaxF(f32 a, f32 b) {
    return (a > b) ? a : b;
}

static inline f32 BikeRandomRange(f32 lo, f32 hi) {
    return lo + (hi - lo) * FUN_004080b8();
}

static inline CVectorPad BikePhysGetSpeed(CPhysical* phys, const CVectorPad& pt) {
    CVectorPad turn(
        phys->m_vecMoveSpeed.x + phys->m_vecMoveFriction.x,
        phys->m_vecMoveSpeed.y + phys->m_vecMoveFriction.y,
        phys->m_vecMoveSpeed.z + phys->m_vecMoveFriction.z
    );
    CVectorPad rot = BikeCross(turn, pt);
    return CVectorPad(
        rot.x + phys->m_vecFrictionMoveSpeed.x + phys->m_vecTurnSpeed.x,
        rot.y + phys->m_vecFrictionMoveSpeed.y + phys->m_vecTurnSpeed.y,
        rot.z + phys->m_vecFrictionMoveSpeed.z + phys->m_vecTurnSpeed.z
    );
}

static inline f32 BikeGetAdhesionDestab(f32 brakeDestab, u8 surfaceB) {
    if (brakeDestab > 0.0f) {
        s32 grp = FUN_0036c558(surfaceB);
        if (grp == 2) {
            return 0.7f;
        }
        if (grp == 1 || grp == 3) {
            return 0.9f;
        }
    }
    return 1.0f;
}

static inline void BikeProcessFrontWheel(
    CBike* bike, tHandlingData* pHandling, s32 frontLine, const CVectorPad& frontContact,
    f32 traction, f32 brake, f32 brakeBiasFront, f32 tractionBiasFront, s32 bStuckInSand
) {
    if (bike->m_afWheelTimer[0] > 0.0f || bike->m_afWheelTimer[1] > 0.0f) {
        s32 spec = (bike->m_afWheelTimer[2] > 0.0f || bike->m_afWheelTimer[3] > 0.0f) ? 0 : 2;
        f32 sa = GameSin(bike->m_fWheelAngle);
        f32 ca = GameCos(bike->m_fWheelAngle);
        CVectorPad localFwd(-sa, ca, 0.0f);
        CVectorPad wheelFwd = BikeMul3x3(bike->m_matrix, localFwd);
        const CVectorPad& n = bike->m_aWheelColPoints[frontLine].m_vecNormal;
        f32 d = BikeDot(wheelFwd, n);
        wheelFwd.x -= d * n.x;
        wheelFwd.y -= d * n.y;
        wheelFwd.z -= d * n.z;
        BikeNormalise(wheelFwd);
        CVectorPad wheelRight = BikeCross(wheelFwd, n);
        BikeNormalise(wheelRight);

        D_006F2B00 = 0.0f;
        bike->m_aWheelColPoints[frontLine].m_nSurfaceTypeA = 0x1D;
        f32 adhesion = traction * FUN_0036c4f8(&bike->m_aWheelColPoints[frontLine]);
        f32 adhesionDestab = BikeGetAdhesionDestab(bike->m_fBrakeDestabilization, bike->m_aWheelColPoints[frontLine].m_nSurfaceTypeB);
        if (bike->m_nEntityStatus == 0) {
            adhesion *= FUN_0036c5b8(bike->m_aWheelColPoints[frontLine].m_nSurfaceTypeB);
        }
        if (bike->m_anWheelStatus[0] == 1) {
            adhesion *= 0.4f;
        }
        D_006F2B08[0] = bike->m_anWheelState[0];
        CVectorPad contactSpeed = BikePhysGetSpeed(bike, frontContact);
        CVectorPad fc = frontContact;
        FUN_003e7618(D_006F2B00, brake * brakeBiasFront, adhesion * tractionBiasFront, adhesionDestab,
                     bike, &wheelFwd.x, &wheelRight.x, &contactSpeed.x, &fc.x,
                     2, 0, &bike->m_afWheelSpeed[0], &D_006F2B08[0], spec, bike->m_anWheelStatus[0]);
        FUN_003f34f0(bike, &fc.x);
        if (bStuckInSand && (u32)(D_006F2B08[0] - 1) < 2) {
            D_006F2B08[0] = 0;
        }
    } else {
        bike->m_afWheelSpeed[0] *= 0.95f;
        bike->m_afWheelRotation[0] += bike->m_afWheelSpeed[0];
    }
}

struct cBuoyancy;
extern f32 fDAxisX __asm__("D_0048878C");
extern f32 fDAxisXExtra __asm__("D_00488790");
extern f32 fInAirXRes __asm__("D_00488794");
extern f32 fDAxisY __asm__("D_00488798");
extern u32 bGripCheat __asm__("D_0048A15C");
extern u8 bIsRecording __asm__("D_004CD138");
extern u8 bForceProcessControl __asm__("D_004CD140");
extern f32 fWheelThrust __asm__("D_006F2B00");
extern s32 aWheelStateScratch[2] __asm__("D_006F2B08");
extern CVectorPad vecTestResistance __asm__("D_006F2B20");

s32 CVehicle_ProcessControlInit(CVehicle* self) __asm__("FUN_003e6be8");
void CVehicle_ProcessAlarm(CVehicle* self) __asm__("FUN_003e9e38");
void CRubbish_StirUp(CVehicle* self) __asm__("FUN_0036c100");
void CVehicle_UpdateClumpAlpha(CVehicle* self) __asm__("FUN_003eee68");
void BikeRegisterReference(CEntity* ent, CEntity** ref) __asm__("FUN_0036d480");
void CPhysical_PruneReferences(CPhysical* self) __asm__("FUN_0036d5e8");
void CVehicle_DoDriveByShootings(CVehicle* self) __asm__("FUN_002cf818");
void CCarAI_UpdateCarAI(CVehicle* self) __asm__("FUN_00428c48");
void CPhysical_ProcessControl(CPhysical* self) __asm__("FUN_00348988");
void CCarCtrl_UpdateCarOnRails(CVehicle* self, s32 bInit) __asm__("FUN_00433918");
f32 CVehicle_ProcessWheelRotation(f32 wheelScale, s32 type, f32* forward, f32* velocity) __asm__("FUN_003e6b68");
void CBike_PlayHornIfNecessary(CBike* self) __asm__("FUN_003451a8");
void CBike_ReduceHornCounter(CBike* self) __asm__("FUN_00336ca0");
void CCarCtrl_SteerAICarWithPhysics(CVehicle* self) __asm__("FUN_004380e0");
void HandleWreckedBombRigger(CEntity* ent) __asm__("FUN_002c1b18");
s32 CCarCtrl_MapCouldMoveInThisArea(f32 x, f32 y) __asm__("FUN_0043c930");
u64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
f32 Asin(f32 x) __asm__("FUN_0044a548");
void Transmission_CalculateGearForSimpleCar(f32 speed, void* handling, u8* gear) __asm__("FUN_001c8e58");
f32 Transmission_CalculateDriveAcceleration(void* handling, f32* gasPedal, u8* gear, f32* changeGearTime, f32* fwdSpeed, void* a, void* b, u8 driveWheels, s32 gripCheat) __asm__("FUN_001c8960");
f32 CSurfaceTable_GetAdhesiveLimit(CColPoint* colPoint) __asm__("FUN_0036c4f8");
f32 CSurfaceTable_GetWetMultiplier(u8 surface) __asm__("FUN_0036c5b8");
s32 CSurfaceTable_GetAdhesionGroup(u8 surface) __asm__("FUN_0036c558");
void CBike_ProcessBikeWheel(f32 thrust, f32 brake, f32 adhesion, f32 adhesionDestab,
                            CBike* self, f32* wheelFwd, f32* wheelRight,
                            f32* contactSpeed, f32* contactPoint, s32 type, s8 wheel,
                            f32* wheelSpeed, s32* wheelState, s32 spec, s16 wheelStatus)
    __asm__("FUN_003e7618");
void CBike_ProcessWheelContact(CBike* self, f32* point) __asm__("FUN_003f34f0");
s32 CVehicle_UsesSiren(CVehicle* self) __asm__("FUN_003e9768");
void CVehicle_ProcessDelayedExplosion(CVehicle* self) __asm__("FUN_003e86d0");
void CCarAI_AlertNearbyCarsToSiren(CVehicle* self) __asm__("FUN_0042b718");
void CCarCtrl_ScanForPedDanger(CVehicle* self) __asm__("FUN_00433eb0");
void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
s32 FloatToInt(f32 value) __asm__("FUN_0030c984");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
f32 RandFloat01(void) __asm__("FUN_004080b8");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
CAnimBlendAssociation* GetAnimBlendAssociation(RwObject* clump, s32 animId) __asm__("FUN_001787e8");
s32 CBike_GetIdleAnimId(CBike* self) __asm__("FUN_003468f0");
s32 CCamera_IsLookingForwardFirstPerson(CCamera* camera) __asm__("FUN_00377520");
void CParticle_AddParticle(f32 size, s32 type, CVectorPad* pos, CVectorPad* dir,
                           s32 e, s32 f, s32 g, s32 h, s32 i) __asm__("FUN_001e9040");
void CVehicle_SetHandbrake(CVehicle* self, s32 on) __asm__("FUN_003f3718");

void CBike::ProcessControl(void) {
    const s32 MODEL_SANCHEZ = 0xCD;
    const s32 PED_STATE_DRAG_FROM_CAR = 0x3C;
    const s32 PED_STATE_EXIT_CAR = 0x3F;
    const s32 ADHESIVE_LOOSE = 3;
    const s32 ADHESIVE_SAND = 4;
    const u64 BIKE_FLAG_BEING_PICKED_UP = 0x0000000100000000ULL;
    const u64 BIKE_FLAG_STANDING = 0x0000000200000000ULL;
    const u64 BIKE_FLAG_EXTRA_SPEED = 0x0000000400000000ULL;
    const u64 BIKE_FLAG_WHEELIE_CAM = 0x0000001000000000ULL;

    s32 i;
    s32 bBalancedByRider = 0;
    s32 bInit = CVehicle_ProcessControlInit(this);
    s32 bStuckInSand = 0;

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CColModel* colModel = mi->base.GetColModel();
    f32 wheelScale = mi->m_wheelScale;

    m_bWarnedPeds = false;
    BikeFlags64() &= ~BIKE_FLAG_EXTRA_SPEED;
    m_bRestingOnPhysical = false;
    m_bLeanMatrixClean = 0;
    m_doingBurnout = 0;

    if ((s8)m_nUnk2BE >= 0) {
        if (--m_nUnk2BF == 0) {
            m_nUnk2BE = 0xFF;
        }
    }

    CVehicle_ProcessAlarm(this);

    if (m_pDriver != NULL) {
        if (m_nBombType == 5) {
            m_nBombTimer = 1000;
            m_pBlowUpEntity = m_pBombRigger;
            if (m_pBlowUpEntity != NULL) {
                BikeRegisterReference(m_pBlowUpEntity, &m_pBlowUpEntity);
            }
            DMAudio_PlayOneShot(1.0f, 1.0f, DMAudio, m_audioEntityId, 0x5D);
        }
        m_bDriverLastFrame = true;
    } else {
        m_bDriverLastFrame = false;
    }

    CRubbish_StirUp(this);
    CVehicle_UpdateClumpAlpha(this);

    AutoPilot.m_nFlags &= ~0x30000ULL;
    s32 unkLocal = 0;
    typedef void (*VtblBCFn)(CBike*, s32*, s32);
    ((VtblBCFn)((void**)m_vtable)[0xBC / 4])(this, &unkLocal, bInit);

    tHandlingData* pHandling = static_cast<tHandlingData*>(m_pHandlingData);

    switch (m_nEntityStatus) {
    case STATUS_PLAYER: {
        bBalancedByRider = 1;
        BikeFlags64() &= ~BIKE_FLAG_BEING_PICKED_UP;
        CPed* playerPed = FindPlayerPed();
        if (playerPed->m_nPedState == PED_STATE_EXIT_CAR) {
            goto after_switch;
        }
        if (FindPlayerPed()->m_nPedState == PED_STATE_DRAG_FROM_CAR) {
            break;
        }
        ProcessControlInputs(0);

        if (m_fLeanInput < 0.0f) {
            CentreOfMass().y = pHandling->m_vecCentreOfMass.y + m_fLeanInput * m_pBikeHandling->fLeanBakCOM;
            if ((m_fBrakePedal == 0.0f && !m_bUnk45) || m_nWheelsOnGround == 0) {
                f32 spd = BikeSqrtF(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                    m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                                    m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z);
                f32 force;
                if (m_nModelIndex == MODEL_SANCHEZ) {
                    force = (m_fGasPedal * 0.7f + 0.3f) * m_fLeanInput * m_fTurnMass *
                            m_pBikeHandling->fLeanBackForce * BikeMinF(spd, 0.1f);
                } else {
                    force = (m_fGasPedal * 0.5f + 0.5f) * m_fLeanInput * m_fTurnMass *
                            m_pBikeHandling->fLeanBackForce * BikeMinF(spd, 0.1f);
                }
                f32 mag = -force * CTimer::GetTimeStep();
                CPhysical_ApplyTurnForce(mag * m_matrix.at.x, mag * m_matrix.at.y, mag * m_matrix.at.z,
                                         CentreOfMass().x + m_matrix.up.x, CentreOfMass().y + m_matrix.up.y,
                                         CentreOfMass().z + m_matrix.up.z, this);
            }
        } else {
            CentreOfMass().y = pHandling->m_vecCentreOfMass.y + m_fLeanInput * m_pBikeHandling->fLeanFwdCOM;
            if (m_fBrakePedal < 0.0f || m_nWheelsOnGround == 0) {
                f32 spd = BikeSqrtF(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                    m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                                    m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z);
                f32 mag = -(m_fLeanInput * m_fTurnMass * m_pBikeHandling->fLeanFwdForce * BikeMinF(spd, 0.1f)) * CTimer::GetTimeStep();
                CPhysical_ApplyTurnForce(mag * m_matrix.at.x, mag * m_matrix.at.y, mag * m_matrix.at.z,
                                         CentreOfMass().x + m_matrix.up.x, CentreOfMass().y + m_matrix.up.y,
                                         CentreOfMass().z + m_matrix.up.z, this);
            }
        }

        CPhysical_PruneReferences(this);
        if (m_nEntityStatus == STATUS_PLAYER && bIsRecording != 1) {
            CVehicle_DoDriveByShootings(this);
        }

        if ((m_afWheelSuspHeights[0] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[0].m_nSurfaceTypeB) == ADHESIVE_SAND) ||
            (m_afWheelSuspHeights[1] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[1].m_nSurfaceTypeB) == ADHESIVE_SAND) ||
            (m_afWheelSuspHeights[2] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[2].m_nSurfaceTypeB) == ADHESIVE_SAND) ||
            (m_afWheelSuspHeights[3] < 1.0f && CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[3].m_nSurfaceTypeB) == ADHESIVE_SAND)) {
            f32 dUp = BikeDot(m_vecFrictionMoveSpeed, m_matrix.at);
            CVectorPad parallelSpeed(
                m_vecFrictionMoveSpeed.x - dUp * m_matrix.at.x,
                m_vecFrictionMoveSpeed.y - dUp * m_matrix.at.y,
                m_vecFrictionMoveSpeed.z - dUp * m_matrix.at.z
            );
            if (m_fGasPedal > 0.3f) {
                if (BikeDot(parallelSpeed, parallelSpeed) < 0.09f) {
                    bStuckInSand = 1;
                }
                f32 dFwd = BikeDot(parallelSpeed, m_matrix.up);
                parallelSpeed.x -= dFwd * m_matrix.up.x;
                parallelSpeed.y -= dFwd * m_matrix.up.y;
                parallelSpeed.z -= dFwd * m_matrix.up.z;
            }
            f32 scale = m_fMass * CTimer::GetTimeStep() * -0.02f;
            CPhysical_ApplyMoveForce(parallelSpeed.x * scale, parallelSpeed.y * scale, parallelSpeed.z * scale, this);
        }
        goto after_switch;
    }

    case STATUS_PLAYER_PLAYBACKFROMBUFFER:
        bBalancedByRider = 1;
        break;

    case STATUS_SIMPLE: {
        CCarAI_UpdateCarAI(this);
        CPhysical_ProcessControl(this);
        CCarCtrl_UpdateCarOnRails(this, bInit);
        m_nDriveWheelsOnGroundPrev = m_nDriveWheelsOnGround;
        m_nDriveWheelsOnGround = 2;
        m_nWheelsOnGround = 2;
        Transmission_CalculateGearForSimpleCar(AutoPilot.m_fMaxTrafficSpeed * 0.02f, m_pHandlingData, &m_nCurrentGear);
        f32 wheelRot = CVehicle_ProcessWheelRotation(wheelScale * 0.5f, 0, &m_matrix.up.x, &m_vecFrictionMoveSpeed.x);
        m_afWheelRotation[0] += wheelRot;
        m_afWheelRotation[1] += wheelRot;
        CBike_PlayHornIfNecessary(this);
        CBike_ReduceHornCounter(this);
        BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
        m_bVehicleColProcessed = false;
        m_bAudioChangingGear = false;
        return;
    }

    case STATUS_PHYSICS:
        bBalancedByRider = 1;
        CCarAI_UpdateCarAI(this);
        CCarCtrl_SteerAICarWithPhysics(this);
        CBike_PlayHornIfNecessary(this);
        BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
        if (m_bIsBeingCarJacked) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
            goto after_switch;
        }
        BikeFlags64() &= ~BIKE_FLAG_BEING_PICKED_UP;
        break;

    case STATUS_ABANDONED: {
        m_fBrakePedal = 0.0f;
        f32 spdSq = BikeDot(m_vecFrictionMoveSpeed, m_vecFrictionMoveSpeed);
        if (spdSq < 0.01f || (BikeFlags64() & BIKE_FLAG_STANDING)) {
            CVehicle_SetHandbrake(this, 1);
        } else {
            CVehicle_SetHandbrake(this, 0);
        }
        m_fGasPedal = 0.0f;
        m_nCarHornTimer = 0;
        if (m_pDriver == NULL) {
            if ((m_nMaxPassengers != 0 && GetPassenger(0) != NULL) ||
                m_bIsBeingCarJacked ||
                m_nGettingInFlags >= 0) {
                bBalancedByRider = ((BikeFlags64() & BIKE_FLAG_STANDING) == 0);
            } else {
                bBalancedByRider = 0;
            }
        } else {
            bBalancedByRider = ((BikeFlags64() & BIKE_FLAG_STANDING) == 0);
        }
        m_fPedLeanAmountLR = 0.0f;
        m_fPedLeanAmountUD = 0.0f;
        BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
        if (m_bIsBeingCarJacked) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
            goto after_switch;
        }
        break;
    }

    case STATUS_WRECKED:
        bBalancedByRider = 0;
        m_fBrakePedal = 0.05f;
        CVehicle_SetHandbrake(this, 1);
        m_fSteerAngle = 0.0f;
        m_fGasPedal = 0.0f;
        m_nCarHornTimer = 0;
        m_fPedLeanAmountLR = 0.0f;
        m_fPedLeanAmountUD = 0.0f;
        BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
        HandleWreckedBombRigger(m_pBombRigger);
        m_pBombRigger = NULL;
        break;

    case STATUS_PLAYER_DISABLED:
        if (BikeDot(m_vecFrictionMoveSpeed, m_vecFrictionMoveSpeed) < 0.01f) {
            m_fBrakePedal = 1.0f;
            CVehicle_SetHandbrake(this, 1);
        } else {
            m_fBrakePedal = 0.0f;
            CVehicle_SetHandbrake(this, 0);
        }
        m_fSteerAngle = 0.0f;
        bBalancedByRider = 1;
        m_fGasPedal = 0.0f;
        BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
        m_nCarHornTimer = 0;
        break;
    }

after_switch:
    if (BikeFlags64() & BIKE_FLAG_STANDING) {
        if (BikeAbsF(m_matrix.right.z) > 0.35f || BikeAbsF(m_matrix.up.z) > 0.5f) {
            BikeFlags64() &= ~BIKE_FLAG_STANDING;
        }
    }

    if (bBalancedByRider || (BikeFlags64() & (BIKE_FLAG_BEING_PICKED_UP | BIKE_FLAG_STANDING))) {
        f32 fDx = fDAxisX;
        CVectorPad res = vecTestResistance;
        CVectorPad localTurnSpeed = BikeMul3x3T(m_vecMoveSpeed, m_matrix);
        if (m_nEntityStatus == STATUS_PLAYER) {
            if (m_afWheelTimer[0] == 0.0f && m_afWheelTimer[1] == 0.0f) {
                fDx = fDAxisXExtra;
                if (!(m_afWheelTimer[2] == 0.0f && m_afWheelTimer[3] == 0.0f) && m_matrix.up.z > 0.0f) {
                    res.x -= BikeMinF(0.25f * BikeAbsF(m_pBikeHandling->fWheelieAng - m_matrix.up.z), 0.07f);
                } else {
                    res.x = fInAirXRes;
                }
            } else if (m_afWheelTimer[2] == 0.0f && m_afWheelTimer[3] == 0.0f) {
                fDx = fDAxisXExtra;
                if (m_matrix.up.z < 0.0f) {
                    res.x *= BikeMinF(0.3f * BikeAbsF(m_pBikeHandling->fStoppieAng - m_matrix.up.z), 0.1f) + 0.9f;
                }
            }
        }
        res.x *= 1.0f / (fDx * localTurnSpeed.x * localTurnSpeed.x + 1.0f);
        res.y *= 1.0f / (fDAxisY * localTurnSpeed.y * localTurnSpeed.y + 1.0f);
        res.x = Pow(res.x, CTimer::GetTimeStep());
        res.y = Pow(res.y, CTimer::GetTimeStep());
        f32 turnX = localTurnSpeed.x * (res.x - 1.0f);
        f32 turnY = localTurnSpeed.y * (res.y - 1.0f);

        CVectorPad worldCOM = BikeMul3x3(m_matrix, CentreOfMass());
        f32 fy = -turnY * m_fTurnMass;
        CPhysical_ApplyTurnForce(fy * m_matrix.at.x, fy * m_matrix.at.y, fy * m_matrix.at.z,
                                 m_matrix.right.x + worldCOM.x, m_matrix.right.y + worldCOM.y,
                                 m_matrix.right.z + worldCOM.z, this);

        f32 fx = turnX * m_fTurnMass;
        CPhysical_ApplyTurnForce(fx * m_matrix.at.x, fx * m_matrix.at.y, fx * m_matrix.at.z,
                                 m_matrix.up.x + worldCOM.x, m_matrix.up.y + worldCOM.y,
                                 m_matrix.up.z + worldCOM.z, this);

        if (m_nEntityStatus != STATUS_PLAYER) {
            CentreOfMass() = pHandling->m_vecCentreOfMass;
        }
    } else {
        CentreOfMass().x = pHandling->m_vecCentreOfMass.x;
        CentreOfMass().y = pHandling->m_vecCentreOfMass.y;
        CentreOfMass().z = m_pBikeHandling->fNoPlayerCOMz;
    }

    s32 skipPhysics = 0;
    if (((m_nFlags >> 46) & 1) == 0 &&
        (m_nEntityStatus == STATUS_ABANDONED || m_nEntityStatus == STATUS_WRECKED) &&
        !(BikeFlags64() & BIKE_FLAG_BEING_PICKED_UP)) {
        s32 makeStatic = 0;
        if (!m_bVehicleColProcessed &&
            m_vecFrictionMoveSpeed.x == 0.0f && m_vecFrictionMoveSpeed.y == 0.0f && m_vecFrictionMoveSpeed.z == 0.0f &&
            m_afWheelSuspHeightsPrev[3] != 1.0f) {
            makeStatic = 1;
        }

        f32 moveSpeedLimit, turnSpeedLimit, distanceLimit;
        if (m_nEntityStatus == STATUS_WRECKED) {
            moveSpeedLimit = 0.006f;
            turnSpeedLimit = 0.0015f;
            distanceLimit = 0.015f;
        } else {
            moveSpeedLimit = 0.003f;
            turnSpeedLimit = 0.0009f;
            distanceLimit = 0.005f;
        }

        m_vecTurnFriction.x = (m_vecTurnFriction.x + m_vecFrictionMoveSpeed.x) * 0.5f;
        m_vecTurnFriction.y = (m_vecTurnFriction.y + m_vecFrictionMoveSpeed.y) * 0.5f;
        m_vecTurnFriction.z = (m_vecTurnFriction.z + m_vecFrictionMoveSpeed.z) * 0.5f;

        m_vecMoveSpeedAvg.x = (m_vecMoveSpeedAvg.x + m_vecMoveSpeed.x) * 0.5f;
        m_vecMoveSpeedAvg.y = (m_vecMoveSpeedAvg.y + m_vecMoveSpeed.y) * 0.5f;
        m_vecMoveSpeedAvg.z = (m_vecMoveSpeedAvg.z + m_vecMoveSpeed.z) * 0.5f;

        f32 moveLim = moveSpeedLimit * CTimer::GetTimeStep();
        f32 turnLim = turnSpeedLimit * CTimer::GetTimeStep();
        if ((BikeDot(m_vecTurnFriction, m_vecTurnFriction) <= moveLim * moveLim &&
             BikeDot(m_vecMoveSpeedAvg, m_vecMoveSpeedAvg) <= turnLim * turnLim &&
             m_fDistanceTravelled < distanceLimit) || makeStatic) {
            m_nStaticFrames++;
            if ((m_nStaticFrames > 10 || makeStatic) &&
                CCarCtrl_MapCouldMoveInThisArea(m_matrix.pos.x, m_matrix.pos.y) == 0) {
                if (!makeStatic || m_nStaticFrames > 10) {
                    m_nStaticFrames = 10;
                }
                skipPhysics = 1;
                SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                m_vecMoveSpeed.x = 0.0f;
                m_vecMoveSpeed.y = 0.0f;
                m_vecMoveSpeed.z = 0.0f;
            }
        } else {
            m_nStaticFrames = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        if (m_aGroundPhysical[i] != NULL) {
            m_bRestingOnPhysical = true;
            if (bForceProcessControl != 0 && m_aGroundPhysical[i]->m_bIsInSafePosition) {
                m_nFlags = (m_nFlags & ~0x20000ULL) | 0x20000ULL;
                return;
            }
        }
    }

    if (m_bRestingOnPhysical) {
        m_nStaticFrames = 0;
        skipPhysics = 0;
    }

    typedef void (*VehicleDamageFn)(CBike*, f32, u16, void*, void*, void*, s32);
    ((VehicleDamageFn)((void**)m_vtable)[0xD4 / 4])(this, 0.0f, 0, NULL, NULL, NULL, 0x2A);

    if ((m_nFlags >> 52) & 1) {
        m_nPhysicalFlags2 |= 2ULL;
    } else {
        m_nPhysicalFlags2 &= ~2ULL;
        if (m_nPhysicalFlags2 & 1ULL) {
            skipPhysics = 0;
        }
    }

    f32 fwdSpeed = 0.0f;
    f32 acceleration = 0.0f;
    f32 brake = 0.0f;

    if (skipPhysics) {
        m_nFlags &= ~0x0000000200129000ULL;
        m_bVehicleColProcessed = false;
        m_bAudioChangingGear = false;
        m_vecTurnSpeed.x = 0.0f;
        m_vecTurnSpeed.y = 0.0f;
        m_vecTurnSpeed.z = 0.0f;
        m_nCollisionRecords = 0;
        m_nDamagePieceType = 0;
        m_pDamageEntity = NULL;
        m_fDamageImpulse = 0.0f;
        m_vecMoveFriction.x = 0.0f;
        m_vecMoveFriction.y = 0.0f;
        m_vecMoveFriction.z = 0.0f;
        m_vecTurnSpeed.x = 0.0f;
        m_vecTurnSpeed.y = 0.0f;
        m_vecTurnSpeed.z = 0.0f;
        if (BikeFlags64() & BIKE_FLAG_STANDING) {
            if (m_fWheelAngle < 0.34906587f) {
                m_fWheelAngle += CTimer::GetTimeStep() * 0.017453294f;
            }
            if (BikeFlags64() & BIKE_FLAG_STANDING) {
                f32 f = Pow(0.97f, CTimer::GetTimeStep());
                f32 rz = BikeClampF(m_matrix.right.z, -1.0f, 1.0f);
                m_fLeanLRAngle2 = m_fLeanLRAngle2 * f - (Asin(rz) + 0.2617994f) * (1.0f - f);
                m_fLeanLRAngle = m_fLeanLRAngle2;
            }
        }
    } else {
        if (!m_bVehicleColProcessed) {
            CMatrixAttached mat(m_matrix);
            m_nFlags &= ~0x000000020002D000ULL;
            m_nPhysicalFlags &= ~0x0000500000000000ULL;
            m_fDistanceTravelled = 0.0f;
            ApplyMoveSpeed();
            ApplyTurnSpeed();
            for (u16 tries = 0; CheckCollision() != 0 && tries < 5; tries++) {
                mat.CopyToMatrix(&m_matrix);
                if (m_pMatrix != NULL) {
                    mat.CopyToMatrix(m_pMatrix);
                }
                ApplyMoveSpeed();
                ApplyTurnSpeed();
            }
            m_nFlags = (m_nFlags & ~0x4000ULL) | 0x8000ULL;
        }

        if (!bBalancedByRider && !(BikeFlags64() & (BIKE_FLAG_BEING_PICKED_UP | BIKE_FLAG_STANDING))) {
            if (m_matrix.right.z < 0.0f) {
                if (m_fSteerAngle > -0.43633235f) {
                    m_fSteerAngle -= CTimer::GetTimeStep() * 0.008726647f;
                }
            } else {
                if (m_fSteerAngle < 0.43633235f) {
                    m_fSteerAngle += CTimer::GetTimeStep() * 0.008726647f;
                }
            }
        }

        f32 savedAirResistance = m_fAirResistance;
        if (m_nEntityStatus == STATUS_PLAYER && m_pDriver != NULL) {
            CPed* driver = static_cast<CPed*>(m_pDriver);
            CAnimBlendAssociation* assoc = GetAnimBlendAssociation(driver->m_pRwObject, 0xC0);
            if (assoc != NULL && assoc->m_fBlendAmount > 0.5f) {
                f32 curTime = assoc->m_fCurrentTime;
                if (curTime > 0.06f && curTime < 0.14f) {
                    m_fAirResistance *= 0.6f;
                    if (m_fGasPedal > 0.5f && BikeDot(m_vecFrictionMoveSpeed, m_matrix.up) > 0.25f) {
                        f32 boost = m_fMass * CTimer::GetTimeStep() * 0.0016f;
                        CPhysical_ApplyMoveForce(boost * m_matrix.up.x, boost * m_matrix.up.y, boost * m_matrix.up.z, this);
                        BikeFlags64() |= BIKE_FLAG_EXTRA_SPEED;
                    }
                }
            }
        }

        CPhysical_ProcessControl(this);
        m_fAirResistance = savedAirResistance;
        ProcessBuoyancy();

        for (i = 0; i < 4; i++) {
            f32 wheelRadius = 1.0f - m_afSuspensionSpringLength[i] / m_afSuspensionLineLength[i];
            m_afWheelSuspHeights[i] = (m_afWheelSuspHeights[i] - wheelRadius) / (1.0f - wheelRadius);
        }

        s32 rnd = 0;
        f32 absFwdSpeed = BikeAbsF(BikeDot(m_vecFrictionMoveSpeed, m_matrix.up));
        CVectorPad contactPoints[4];
        CVectorPad contactSpeeds[4];
        CVectorPad springDirections[4];
        f32 springImpulses[4];
        ZeroMemory(springImpulses, 0, sizeof(springImpulses));

        CColLine* colLines = colModel->GetLines();

        for (i = 0; i < 4; i++) {
            if (m_anWheelStatus[i >> 1] == WHEEL_STATUS_MISSING) {
                m_afWheelSuspHeights[i] = 1.0f;
            } else if (m_anWheelStatus[i >> 1] == WHEEL_STATUS_BURST) {
                if (i == 0 || i == 2) {
                    s32 r = (s32)((Mul64(GetRandomNumber(), ((u16)(s32)(40.0f * absFwdSpeed)) + 0x62) << 1) >> 32);
                    rnd = (r < 100);
                }
                if (rnd) {
                    m_afWheelSuspHeights[i] += 0.3f * (m_afSuspensionLineLength[i] - m_afSuspensionSpringLength[i]) / m_afSuspensionSpringLength[i];
                    if (m_afWheelSuspHeights[i] > 1.0f) {
                        m_afWheelSuspHeights[i] = 1.0f;
                    }
                }
            }

            if (m_afWheelSuspHeights[i] < 1.0f) {
                contactPoints[i].x = m_aWheelColPoints[i].m_vecPosition.x - m_matrix.pos.x;
                contactPoints[i].y = m_aWheelColPoints[i].m_vecPosition.y - m_matrix.pos.y;
                contactPoints[i].z = m_aWheelColPoints[i].m_vecPosition.z - m_matrix.pos.z;
                CVectorPad lineDelta(
                    colLines[i].m_vecEnd.x - colLines[i].m_vecStart.x,
                    colLines[i].m_vecEnd.y - colLines[i].m_vecStart.y,
                    colLines[i].m_vecEnd.z - colLines[i].m_vecStart.z
                );
                springDirections[i] = BikeMul3x3(m_matrix, lineDelta);
                BikeNormalise(springDirections[i]);
            }
        }

        m_anWheelSkidmarkType[0] = 0;
        m_anWheelSkidmarkType[1] = 0;
        m_abWheelSkidmarkUnk[0] = 0;
        m_abWheelSkidmarkUnk[1] = 0;

        for (i = 0; i < 4; i++) {
            if (m_afWheelSuspHeights[i] < 1.0f) {
                f32 bias = pHandling->m_fSuspensionBias;
                if (i == 2 || i == 3) {
                    bias = 1.0f - bias;
                }
                if (m_aWheelColPoints[i].m_vecNormal.z > 0.35f) {
                    ApplySpringCollisionAlt(pHandling->m_fSuspensionForceLevel, m_afWheelSuspHeights[i], bias,
                                            springDirections[i], contactPoints[i],
                                            m_aWheelColPoints[i].m_vecNormal, springImpulses[i]);
                } else {
                    ApplySpringCollision(pHandling->m_fSuspensionForceLevel, m_afWheelSuspHeights[i], bias,
                                         springDirections[i], contactPoints[i], springImpulses[i]);
                }

                u8 surf = m_aWheelColPoints[i].m_nSurfaceTypeB;
                if (surf == SURFACE_GRASS || surf == SURFACE_MUD_DRY) {
                    m_anWheelSkidmarkType[i >> 1] = 1;
                } else if (surf == SURFACE_SAND || surf == SURFACE_SAND_BEACH) {
                    m_abWheelSkidmarkUnk[i >> 1] = 1;
                    m_anWheelSkidmarkType[i >> 1] = 2;
                }
            } else {
                contactPoints[i] = BikeMul3x3(m_matrix, colLines[i].m_vecEnd);
            }
        }

        for (i = 0; i < 4; i++) {
            contactSpeeds[i] = BikePhysGetSpeed(this, contactPoints[i]);
            if (m_aGroundPhysical[i] != NULL) {
                CVectorPad gpSpd = BikePhysGetSpeed(m_aGroundPhysical[i], m_aWheelColPos[i]);
                contactSpeeds[i].x -= gpSpd.x;
                contactSpeeds[i].y -= gpSpd.y;
                contactSpeeds[i].z -= gpSpd.z;
                m_aGroundPhysical[i] = NULL;
            }
        }

        if (m_afWheelSuspHeights[0] < 1.0f || m_afWheelSuspHeights[1] < 1.0f) {
            CVectorPad normal = (m_afWheelSuspHeights[0] < 1.0f) ? m_aWheelColPoints[0].m_vecNormal : m_aWheelColPoints[1].m_vecNormal;
            if (normal.z > 0.35f) {
                springDirections[0].x = -normal.x;
                springDirections[0].y = -normal.y;
                springDirections[0].z = -normal.z;
            }
            normal = (m_afWheelSuspHeights[1] < 1.0f) ? m_aWheelColPoints[1].m_vecNormal : m_aWheelColPoints[0].m_vecNormal;
            if (normal.z > 0.35f) {
                springDirections[1].x = -normal.x;
                springDirections[1].y = -normal.y;
                springDirections[1].z = -normal.z;
            }
        }
        if (m_afWheelSuspHeights[2] < 1.0f || m_afWheelSuspHeights[3] < 1.0f) {
            CVectorPad normal = (m_afWheelSuspHeights[2] < 1.0f) ? m_aWheelColPoints[2].m_vecNormal : m_aWheelColPoints[3].m_vecNormal;
            if (normal.z > 0.35f) {
                springDirections[2].x = -normal.x;
                springDirections[2].y = -normal.y;
                springDirections[2].z = -normal.z;
            }
            normal = (m_afWheelSuspHeights[3] < 1.0f) ? m_aWheelColPoints[3].m_vecNormal : m_aWheelColPoints[2].m_vecNormal;
            if (normal.z > 0.35f) {
                springDirections[3].x = -normal.x;
                springDirections[3].y = -normal.y;
                springDirections[3].z = -normal.z;
            }
        }

        for (i = 0; i < 4; i++) {
            if (m_afWheelSuspHeights[i] < 1.0f) {
                ApplySpringDampening(pHandling->m_fSuspensionDampingLevel, springImpulses[i],
                                     springDirections[i], contactPoints[i], contactSpeeds[i]);
            }
        }

        for (i = 0; i < 4; i++) {
            contactSpeeds[i] = BikePhysGetSpeed(this, contactPoints[i]);
            if (m_aGroundPhysical[i] != NULL) {
                CVectorPad gpSpd = BikePhysGetSpeed(m_aGroundPhysical[i], m_aWheelColPos[i]);
                contactSpeeds[i].x -= gpSpd.x;
                contactSpeeds[i].y -= gpSpd.y;
                contactSpeeds[i].z -= gpSpd.z;
                m_aGroundPhysical[i] = NULL;
            }
        }

        fwdSpeed = BikeDot(m_vecFrictionMoveSpeed, m_matrix.up);
        s32 gripCheat = (bGripCheat != 0) ? 1 : 0;
        acceleration = Transmission_CalculateDriveAcceleration(m_pHandlingData, &m_fGasPedal, &m_nCurrentGear,
                                                               &m_fChangeGearTime, &fwdSpeed, NULL, NULL,
                                                               m_nDriveWheelsOnGround, gripCheat);
        acceleration /= m_fForceMultiplier;

        brake = m_fBrakePedal * pHandling->m_fBrakeDeceleration * CTimer::GetTimeStep();
        s32 neutralHandling = (m_nEntityStatus != STATUS_PLAYER && m_nEntityStatus != STATUS_PLAYER_REMOTE &&
                               (pHandling->m_nHandlingFlags & 8) != 0);
        f32 brakeBiasFront = neutralHandling ? 1.0f : (pHandling->m_fBrakeBias + pHandling->m_fBrakeBias);
        f32 brakeBiasRear = neutralHandling ? 1.0f : (1.0f - pHandling->m_fBrakeBias) * 2.0f;
        f32 tractionBiasFront = neutralHandling ? 1.0f : (pHandling->m_fTractionBias + pHandling->m_fTractionBias);
        f32 tractionBiasRear = neutralHandling ? 1.0f : (2.0f - tractionBiasFront);

        m_nDriveWheelsOnGroundPrev = m_nDriveWheelsOnGround;
        m_nWheelsOnGround = 0;
        m_nDriveWheelsOnGround = 0;
        if (BikeAbsF(acceleration) > 0.0f) {
            m_fEngineEnergy += BikeAbsF(acceleration);
        } else {
            m_fEngineEnergy = 0.0f;
        }

        for (i = 0; i < 4; i++) {
            if (m_afWheelSuspHeights[i] < 1.0f) {
                m_afWheelTimer[i] = 4.0f;
            } else {
                f32 t = m_afWheelTimer[i] - CTimer::GetTimeStep();
                m_afWheelTimer[i] = (t >= 0.0f) ? t : 0.0f;
            }
            if (m_afWheelTimer[i] > 0.0f) {
                m_nWheelsOnGround++;
                if (i == 2 || i == 3) {
                    m_nDriveWheelsOnGround = 1;
                }
                if (m_nWheelsOnGround == 1) {
                    m_vecAvgSurfaceNormal = m_aWheelColPoints[i].m_vecNormal;
                } else {
                    m_vecAvgSurfaceNormal.x += m_aWheelColPoints[i].m_vecNormal.x;
                    m_vecAvgSurfaceNormal.y += m_aWheelColPoints[i].m_vecNormal.y;
                    m_vecAvgSurfaceNormal.z += m_aWheelColPoints[i].m_vecNormal.z;
                }
            }
        }

        if (m_nWheelsOnGround == 0) {
            m_vecAvgSurfaceNormal.x = 0.0f;
            m_vecAvgSurfaceNormal.y = 0.0f;
            m_vecAvgSurfaceNormal.z = 1.0f;
        } else {
            f32 invW = 1.0f / (f32)m_nWheelsOnGround;
            m_vecAvgSurfaceNormal.x *= invW;
            m_vecAvgSurfaceNormal.y *= invW;
            m_vecAvgSurfaceNormal.z *= invW;
            if (BikeDot(m_vecAvgSurfaceNormal, m_matrix.at) < -0.5f) {
                m_vecAvgSurfaceNormal.x = -m_vecAvgSurfaceNormal.x;
                m_vecAvgSurfaceNormal.y = -m_vecAvgSurfaceNormal.y;
                m_vecAvgSurfaceNormal.z = -m_vecAvgSurfaceNormal.z;
            }
        }

        s32 frontLine = (m_afWheelSuspHeights[0] < m_afWheelSuspHeights[1]) ? 0 : 1;
        f32 fcy = colLines[0].m_vecStart.y;
        f32 fcz = (colLines[0].m_vecStart.z - m_afWheelSuspHeights[frontLine] * m_afSuspensionSpringLength[0]) - wheelScale * 0.5f;
        CVectorPad frontContact(
            m_matrix.up.x * fcy + m_matrix.at.x * fcz,
            m_matrix.up.y * fcy + m_matrix.at.y * fcz,
            m_matrix.up.z * fcy + m_matrix.at.z * fcz
        );

        s32 rearLine = (m_afWheelSuspHeights[2] < m_afWheelSuspHeights[3]) ? 2 : 3;
        f32 rcy = colLines[3].m_vecStart.y;
        f32 rcz = (colLines[2].m_vecStart.z - m_afWheelSuspHeights[rearLine] * m_afSuspensionSpringLength[2]) - wheelScale * 0.5f;
        CVectorPad rearContact(
            m_matrix.up.x * rcy + m_matrix.at.x * rcz,
            m_matrix.up.y * rcy + m_matrix.at.y * rcz,
            m_matrix.up.z * rcy + m_matrix.at.z * rcz
        );

        f32 traction = m_fTraction * pHandling->m_fTractionMultiplier * 0.004f * 0.25f;

        if (m_nEntityStatus == STATUS_PLAYER ||
            (BikeFlags64() & (BIKE_FLAG_BEING_PICKED_UP | BIKE_FLAG_STANDING)) != BIKE_FLAG_STANDING) {
            if (BikeAbsF(m_vecFrictionMoveSpeed.x) < 0.01f &&
                BikeAbsF(m_vecFrictionMoveSpeed.y) < 0.01f &&
                m_fSteerAngle == 0.0f) {
                m_fWheelAngle *= Pow(0.96f, CTimer::GetTimeStep());
            } else {
                f32 f;
                if (fwdSpeed > 0.01f && (m_afWheelTimer[0] > 0.0f || m_afWheelTimer[1] > 0.0f) &&
                    m_nEntityStatus == STATUS_PLAYER) {
                    CColPoint tmpPt;
                    tmpPt.m_nSurfaceTypeA = SURFACE_WHEELBASE;
                    tmpPt.m_nSurfaceTypeB = SURFACE_TARMAC;
                    f32 steer = m_pBikeHandling->fSpeedSteer * traction * 4.0f * CSurfaceTable_GetAdhesiveLimit(&tmpPt);
                    if (CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[rearLine].m_nSurfaceTypeB) == ADHESIVE_LOOSE ||
                        CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[rearLine].m_nSurfaceTypeB) == ADHESIVE_SAND) {
                        steer *= m_pBikeHandling->fSlipSteer;
                    }
                    f32 ratio = BikeClampF(steer / (fwdSpeed * fwdSpeed), -1.0f, 1.0f);
                    f = Asin(ratio) / (pHandling->m_fSteeringLock * 0.017453294f);
                    if ((m_fSteerAngle < 0.0f && m_fLeanLRAngle < 0.0f) ||
                        (m_fSteerAngle > 0.0f && m_fLeanLRAngle > 0.0f)) {
                        f += f;
                    }
                    f = BikeMinF(f, 1.0f);
                } else {
                    f = 1.0f;
                }
                if (m_nEntityStatus != STATUS_PLAYER) {
                    f = 1.0f;
                }
                m_fWheelAngle = m_fSteerAngle * f;
            }
        } else if (m_fWheelAngle < 0.34906587f) {
            m_fWheelAngle += CTimer::GetTimeStep() * 0.02617994f;
        }

        CVectorPad initialMoveSpeed = m_vecFrictionMoveSpeed;
        s32 rearWheelsFirst = (pHandling->m_nHandlingFlags >> 29) & 1;

        if (!rearWheelsFirst) {
            BikeProcessFrontWheel(this, pHandling, frontLine, frontContact,
                                  traction, brake, brakeBiasFront, tractionBiasFront, bStuckInSand);
        }

        if (m_afWheelTimer[2] > 0.0f || m_afWheelTimer[3] > 0.0f) {
            f32 rearBrake = brake;
            f32 rearTraction = traction;
            const CVectorPad& n = m_aWheelColPoints[rearLine].m_vecNormal;
            f32 d = BikeDot(m_matrix.up, n);
            CVectorPad wheelFwd(
                m_matrix.up.x - d * n.x,
                m_matrix.up.y - d * n.y,
                m_matrix.up.z - d * n.z
            );
            BikeNormalise(wheelFwd);
            CVectorPad wheelRight = BikeCross(wheelFwd, n);
            BikeNormalise(wheelRight);

            if (m_bUnk45 &&
                (CPad::GetPad(0)->Mode == 2 || CPad::GetPad(0)->Mode == 3 ||
                 BikeAbsF(fwdSpeed) > 0.01f)) {
                rearBrake = 20000.0f;
                m_fTireTemperature = 1.0f;
            } else if (m_doingBurnout) {
                rearBrake = 0.0f;
                rearTraction = 0.0f;
                if (m_nModelIndex != 0xB3 && m_nModelIndex != 0xB2) {
                    f32 mag = m_fSteerAngle * m_fTurnMass * -0.0007f;
                    CPhysical_ApplyTurnForce(contactPoints[2].x, contactPoints[2].y, contactPoints[2].z,
                                             mag * m_matrix.right.x, mag * m_matrix.right.y,
                                             mag * m_matrix.right.z, this);
                }
            } else if (m_fTireTemperature < 1.0f && m_fGasPedal > 0.75f) {
                rearTraction *= m_fTireTemperature;
                f32 mag = (1.0f - m_fTireTemperature) * m_fSteerAngle * m_fTurnMass * -0.0007f;
                CPhysical_ApplyTurnForce(contactPoints[2].x, contactPoints[2].y, contactPoints[2].z,
                                         mag * m_matrix.right.x, mag * m_matrix.right.y,
                                         mag * m_matrix.right.z, this);
            }

            if (fWheelThrust > 0.0f && brake > 0.0f) {
                brake = 0.0f;
            }
            fWheelThrust = acceleration;
            m_aWheelColPoints[rearLine].m_nSurfaceTypeA = SURFACE_WHEELBASE;
            f32 adhesion = rearTraction * CSurfaceTable_GetAdhesiveLimit(&m_aWheelColPoints[rearLine]);
            f32 adhesionDestab = BikeGetAdhesionDestab(m_fBrakeDestabilization, m_aWheelColPoints[rearLine].m_nSurfaceTypeB);
            if (m_nEntityStatus == STATUS_PLAYER) {
                adhesion *= CSurfaceTable_GetWetMultiplier(m_aWheelColPoints[rearLine].m_nSurfaceTypeB);
            }
            if (m_anWheelStatus[1] == WHEEL_STATUS_BURST) {
                adhesion *= 0.4f;
            }
            aWheelStateScratch[1] = m_anWheelState[1];
            CVectorPad contactSpeed = BikePhysGetSpeed(this, rearContact);
            CVectorPad rc = rearContact;
            CBike_ProcessBikeWheel(fWheelThrust, rearBrake * brakeBiasRear, adhesion * tractionBiasRear, adhesionDestab,
                                   this, &wheelFwd.x, &wheelRight.x, &contactSpeed.x, &rc.x,
                                   2, 1, &m_afWheelSpeed[1], &aWheelStateScratch[1], 1, m_anWheelStatus[1]);
            CBike_ProcessWheelContact(this, &rc.x);
            if (bStuckInSand && (u32)(aWheelStateScratch[1] - 1) < 2) {
                aWheelStateScratch[1] = 0;
            }
        } else {
            if (m_bUnk45) {
                m_afWheelSpeed[1] = 0.0f;
            } else if (acceleration > 0.0f) {
                if (m_afWheelSpeed[1] < 2.0f) {
                    m_afWheelSpeed[1] -= 0.2f;
                }
            } else if (m_afWheelSpeed[1] > -2.0f) {
                m_afWheelSpeed[1] += 0.1f;
            }
            m_afWheelRotation[1] += m_afWheelSpeed[1];
        }

        if (m_doingBurnout && m_anWheelState[1] == WHEEL_STATE_SPINNING) {
            m_fTireTemperature -= CTimer::GetTimeStep() * 0.002f;
            if (m_fTireTemperature < 0.0f) {
                m_fTireTemperature = 0.0f;
            }
        } else if (m_fTireTemperature < 1.0f) {
            m_fTireTemperature += CTimer::GetTimeStep() * 0.005f;
        }

        if (rearWheelsFirst) {
            BikeProcessFrontWheel(this, pHandling, frontLine, frontContact,
                                  traction, brake, brakeBiasFront, tractionBiasFront, bStuckInSand);
        }

        f32 idleAngle = 0.0f;
        if (m_pDriver != NULL) {
            CPed* driver = static_cast<CPed*>(m_pDriver);
            CAnimBlendAssociation* assoc = GetAnimBlendAssociation(driver->m_pRwObject, CBike_GetIdleAnimId(this));
            if (assoc != NULL) {
                idleAngle = assoc->m_fBlendAmount * 0.17453294f;
            }
        }

        if (bBalancedByRider || (BikeFlags64() & BIKE_FLAG_BEING_PICKED_UP)) {
            m_vecAvgSurfaceRight = BikeCross(m_matrix.up, m_vecAvgSurfaceNormal);
            BikeNormalise(m_vecAvgSurfaceRight);
            f32 lean;
            if (m_nWheelsOnGround == 0) {
                lean = -(m_fSteerAngle / (pHandling->m_fSteeringLock * 0.017453294f)) * CTimer::GetTimeStep() * 0.004f;
            } else {
                CVectorPad dv(
                    m_vecFrictionMoveSpeed.x - initialMoveSpeed.x,
                    m_vecFrictionMoveSpeed.y - initialMoveSpeed.y,
                    m_vecFrictionMoveSpeed.z - initialMoveSpeed.z
                );
                lean = BikeDot(dv, m_vecAvgSurfaceRight);
            }
            lean /= BikeMaxF(CTimer::GetTimeStep(), 0.5f) * 0.008f;
            f32 maxLean = (m_anWheelStatus[0] == WHEEL_STATUS_BURST) ? (m_pBikeHandling->fMaxLean * 0.6f) : m_pBikeHandling->fMaxLean;
            lean = BikeClampF(lean, -maxLean, maxLean);
            f32 f = Pow(m_pBikeHandling->fDesLean, CTimer::GetTimeStep());
            m_fLeanLRAngle2 = m_fLeanLRAngle2 * f + (1.0f - f) * (Asin(BikeClampF(lean, -1.0f, 1.0f)) - idleAngle);
        } else {
            if (BikeFlags64() & BIKE_FLAG_STANDING) {
                f32 f = Pow(0.97f, CTimer::GetTimeStep());
                f32 rz = BikeClampF(m_matrix.right.z, -1.0f, 1.0f);
                m_fLeanLRAngle2 = m_fLeanLRAngle2 * f - (Asin(rz) + 0.2617994f + idleAngle) * (1.0f - f);
            } else {
                f32 f = Pow(0.95f, CTimer::GetTimeStep());
                m_fLeanLRAngle2 = f * m_fLeanLRAngle2;
            }
        }
        m_fLeanLRAngle = m_fLeanLRAngle2;

        if ((m_afWheelSuspHeights[0] < 1.0f || m_afWheelSuspHeights[1] < 1.0f) &&
            m_fBrakePedal - m_fGasPedal > 0.9f &&
            fwdSpeed > 0.02f &&
            !m_bUnk45) {
            m_fBrakeDestabilization += BikeRandomRange(0.5f, 1.0f) * CTimer::GetTimeStep() * 0.2f;
            if (m_afWheelSuspHeights[2] < 1.0f || m_afWheelSuspHeights[3] < 1.0f) {
                f32 clampedSpd = BikeMinF(BikeMaxF(fwdSpeed, 0.5f), 0.2f);
                f32 forceMag = GameSin(m_fBrakeDestabilization) * clampedSpd * m_fTurnMass * 0.03f;
                CPhysical_ApplyTurnForce(contactPoints[2].x, contactPoints[2].y, contactPoints[2].z,
                                         forceMag * m_matrix.right.x, forceMag * m_matrix.right.y,
                                         forceMag * m_matrix.right.z, this);
            } else {
                f32 clampedSpd = BikeMinF(BikeMaxF(fwdSpeed, 0.5f), 0.2f);
                f32 forceMag = GameSin(m_fBrakeDestabilization) * clampedSpd * m_fTurnMass * 0.007f;
                CPhysical_ApplyTurnForce(contactPoints[2].x, contactPoints[2].y, contactPoints[2].z,
                                         forceMag * m_matrix.right.x, forceMag * m_matrix.right.y,
                                         forceMag * m_matrix.right.z, this);
            }
        } else {
            m_fBrakeDestabilization = 0.0f;
        }

        f32 frontWheelPos = colLines[frontLine].m_vecStart.z;
        if (m_afWheelSuspHeights[frontLine] > 0.0f) {
            frontWheelPos -= m_afWheelSuspHeights[frontLine] * m_afSuspensionSpringLength[frontLine];
        }
        m_afWheelPosition[0] += (frontWheelPos - m_afWheelPosition[0]) * 0.75f;

        f32 rearWheelPos = colLines[rearLine].m_vecStart.z;
        if (m_afWheelSuspHeights[rearLine] > 0.0f) {
            rearWheelPos -= m_afWheelSuspHeights[rearLine] * m_afSuspensionSpringLength[rearLine];
        }
        m_afWheelPosition[1] += (rearWheelPos - m_afWheelPosition[1]) * 0.75f;

        m_anWheelState[0] = aWheelStateScratch[0];
        m_anWheelState[1] = aWheelStateScratch[1];

        if (m_fGasPedal < 0.0f && m_anWheelState[1] == WHEEL_STATE_SPINNING) {
            m_anWheelState[1] = WHEEL_STATE_NORMAL;
        }

        if (m_nEntityStatus == STATUS_PLAYER) {
            if (CVehicle_UsesSiren(this) != 0) {
                CPad& pad = CPad::Pads[0];
                u8 idx = pad.iCurrHornHistory;
                s32 prevIdx = (idx + 7) % 8;
                s32 nextIdx = (idx + 1) % 8;
                if (pad.bHornHistory[idx]) {
                    if (pad.bHornHistory[prevIdx] && pad.bHornHistory[nextIdx]) {
                        m_nCarHornTimer = 1;
                    } else {
                        m_nCarHornTimer = 0;
                    }
                } else {
                    if (pad.bHornHistory[prevIdx] && !pad.bHornHistory[nextIdx]) {
                        m_bSirenOrAlarm = !m_bSirenOrAlarm;
                    }
                    m_nCarHornTimer = 0;
                }
            } else {
                s32 alarmOn = (m_nAlarmState != 0 && m_nAlarmState != 0xFFFF && m_nEntityStatus != STATUS_WRECKED);
                if (!alarmOn) {
                    CPad& pad = CPad::Pads[0];
                    s32 horn = pad.GetHorn();
                    if (m_nUnk354 == 8) {
                        horn = pad.HornJustDown();
                    }
                    m_nCarHornTimer = horn ? 1 : 0;
                }
            }
        } else {
            s32 alarmOn = (m_nAlarmState != 0 && m_nAlarmState != 0xFFFF && m_nEntityStatus != STATUS_WRECKED);
            if (!alarmOn) {
                CBike_ReduceHornCounter(this);
            }
        }
    }

    if (m_fHealth < 250.0f && m_nEntityStatus != STATUS_WRECKED) {
        if (m_nUnk354 == 8) {
            BurstTyre(0xD, 1);
            BurstTyre(0xF, 1);
        } else {
            CVectorPad damagePos;
            CVectorPad fireDir;
            if (this == FindPlayerVehicle() && CCamera_IsLookingForwardFirstPerson(&TheCamera) != 0) {
                damagePos = CVectorPad(0.0f, 1.2f, -0.4f);
                fireDir = CVectorPad(0.0f, 0.0f, BikeRandomRange(0.01125f, 0.09f));
            } else {
                CVehicleModelInfo* curMi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
                damagePos = curMi->m_positions[0];
                damagePos.z -= 0.3f;
                f32 rx = BikeRandomRange(0.02025f, 0.09f);
                f32 ry = BikeRandomRange(0.02025f, 0.18f);
                fireDir.x = rx * m_matrix.right.x - ry * m_matrix.up.x;
                fireDir.y = rx * m_matrix.right.y - ry * m_matrix.up.y;
                fireDir.z = BikeRandomRange(0.00225f, 0.018f);
            }
            damagePos = TransformVec(m_matrix, damagePos);
            CParticle_AddParticle(0.9f, 0x1B, &damagePos, &fireDir, 0, 0, 0, 0, 0);
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            CParticle_AddParticle(0.5f, 0x38, &damagePos, &zeroVel, 0, 0, 0, 0, 0);
            damagePos.x += BikeRandomRange(-0.5625f, 0.5625f);
            damagePos.y += BikeRandomRange(-0.5625f, 0.5625f);
            damagePos.z += BikeRandomRange(0.5625f, 2.25f);
            CParticle_AddParticle(0.0f, 0x39, &damagePos, &zeroVel, 0, 0, 0, 0, 0);
            m_fFireBlowUpTimer += (f32)(u32)FloatToInt(CTimer::GetTimeStep() * 20.0f);
            if (m_fFireBlowUpTimer > 5000.0f) {
                typedef void (*BlowUpFn)(CBike*, CEntity*, s32);
                ((BlowUpFn)((void**)m_vtable)[0xA8 / 4])(this, m_pSetOnFireEntity, 0);
            }
        }
    } else {
        m_fFireBlowUpTimer = 0.0f;
    }

    CVehicle_ProcessDelayedExplosion(this);

    if (m_bSirenOrAlarm && (CTimer::GetFrameCounter() & 7) == 5 && CVehicle_UsesSiren(this) != 0) {
        CCarAI_AlertNearbyCarsToSiren(this);
    }

    f32 suspShake = 0.0f;
    f32 surfShake = 0.0f;
    f32 speedSq = BikeDot(m_vecFrictionMoveSpeed, m_vecFrictionMoveSpeed);
    for (i = 0; i < 4; i++) {
        f32 suspChange = m_afWheelSuspHeightsPrev[i] - m_afWheelSuspHeights[i];
        if (suspChange > 0.3f && (i == 0 || i == 2) && speedSq > 0.04f) {
            if (m_nEntityStatus == STATUS_PLAYER || m_nEntityStatus == STATUS_PHYSICS) {
                if (m_anWheelStatus[i] == WHEEL_STATUS_BURST) {
                    DMAudio_PlayOneShot(suspChange * 0.5f, 1.0f, DMAudio, m_audioEntityId, 0xE);
                } else {
                    DMAudio_PlayOneShot(suspChange * 0.5f, 1.0f, DMAudio, m_audioEntityId, 0xD);
                }
                if (suspChange > suspShake) {
                    suspShake = suspChange;
                }
            }
        }
        if (this == FindPlayerVehicle()) {
            u8 surf = m_aWheelColPoints[i].m_nSurfaceTypeB;
            if (surf == SURFACE_GRAVEL || surf == SURFACE_WATER || surf == SURFACE_HEDGE) {
                if (surfShake < 0.2f) {
                    surfShake = 0.3f;
                }
            } else if (surf == SURFACE_MUD_DRY || surf == SURFACE_SAND || surf == SURFACE_SAND_BEACH) {
                if (surfShake < 0.1f) {
                    surfShake = 0.2f;
                }
            } else if (surf == SURFACE_GRASS) {
                if (surfShake < 0.05f) {
                    surfShake = 0.1f;
                }
            }
        }
        m_afWheelSuspHeightsPrev[i] = m_afWheelSuspHeights[i];
        m_afWheelSuspHeights[i] = 1.0f;
    }

    if ((suspShake > 0.0f || surfShake > 0.0f) && m_nEntityStatus == STATUS_PLAYER) {
        f32 spSq = BikeDot(m_vecFrictionMoveSpeed, m_vecFrictionMoveSpeed);
        if (spSq > 0.01f) {
            f32 sp = BikeSqrtF(spSq);
            if (suspShake > 0.0f) {
                u8 freq = (u8)(s32)BikeMinF((suspShake * sp * 200.0f * 2000.0f) / m_fMass + 100.0f, 250.0f);
                CPad::GetPad(0)->StartShake((s16)(s32)((CTimer::GetTimeStep() * 20000.0f) / (f32)freq), freq);
            } else {
                u8 freq = (u8)(s32)BikeMinF((surfShake * sp * 200.0f * 2000.0f) / m_fMass + 40.0f, 150.0f);
                CPad::GetPad(0)->StartShake((s16)(s32)((CTimer::GetTimeStep() * 5000.0f) / (f32)freq), freq);
            }
        }
    }

    m_bVehicleColProcessed = false;
    m_bAudioChangingGear = false;

    if (!m_bWarnedPeds) {
        CCarCtrl_ScanForPedDanger(this);
    }

    if (m_bInfiniteMass) {
        SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
        m_vecMoveSpeed.x = 0.0f;    m_vecMoveSpeed.y = 0.0f;    m_vecMoveSpeed.z = 0.0f;
        m_vecTurnSpeed.x = 0.0f;    m_vecTurnSpeed.y = 0.0f;    m_vecTurnSpeed.z = 0.0f;
        m_vecMoveFriction.x = 0.0f; m_vecMoveFriction.y = 0.0f; m_vecMoveFriction.z = 0.0f;
    } else if (!skipPhysics && ((acceleration == 0.0f && brake == 0.0f) || m_nEntityStatus == STATUS_WRECKED)) {
        if (BikeAbsF(m_vecFrictionMoveSpeed.x) < 0.005f &&
            BikeAbsF(m_vecFrictionMoveSpeed.y) < 0.005f &&
            BikeAbsF(m_vecFrictionMoveSpeed.z) < 0.005f) {
            SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            m_vecMoveSpeed.z = 0.0f;
        }
    }

    if (bBalancedByRider || (BikeFlags64() & (BIKE_FLAG_BEING_PICKED_UP | BIKE_FLAG_STANDING))) {
        f32 onSideness = BikeClampF(BikeDot(m_matrix.right, m_vecAvgSurfaceNormal), -1.0f, 1.0f);
        CVectorPad worldCOM = BikeMul3x3(m_matrix, CentreOfMass());
        if (bBalancedByRider) {
            f32 mag = -0.07f * onSideness * m_fTurnMass * CTimer::GetTimeStep();
            CPhysical_ApplyTurnForce(mag * m_matrix.at.x, mag * m_matrix.at.y, mag * m_matrix.at.z,
                                     worldCOM.x + m_matrix.right.x, worldCOM.y + m_matrix.right.y,
                                     worldCOM.z + m_matrix.right.z, this);
            BikeFlags64() &= ~BIKE_FLAG_STANDING;
        } else {
            f32 mag = -0.1f * onSideness * m_fTurnMass * CTimer::GetTimeStep();
            CPhysical_ApplyTurnForce(mag * m_matrix.at.x, mag * m_matrix.at.y, mag * m_matrix.at.z,
                                     worldCOM.x + m_matrix.right.x, worldCOM.y + m_matrix.right.y,
                                     worldCOM.z + m_matrix.right.z, this);
        }

        if (m_nEntityStatus == STATUS_PLAYER) {
            if (m_afWheelTimer[0] == 0.0f && m_afWheelTimer[1] == 0.0f && m_matrix.up.z > 0.0f &&
                (m_afWheelTimer[2] != 0.0f || m_afWheelTimer[3] != 0.0f)) {
                f32 wheelie = m_pBikeHandling->fWheelieAng - m_matrix.up.z;
                if (wheelie > 0.15f) {
                    wheelie = BikeMaxF(0.3f - wheelie, 0.0f);
                } else if (wheelie < -0.08f) {
                    wheelie = BikeMinF(-0.14f - wheelie, 0.0f);
                }
                f32 spd = BikeSqrtF(BikeDot(m_vecFrictionMoveSpeed, m_vecFrictionMoveSpeed));
                f32 stab = 0.5f * CTimer::GetTimeStep() * m_pBikeHandling->fWheelieStabMult * BikeMinF(spd, 0.1f) * wheelie * m_fTurnMass;
                CPhysical_ApplyTurnForce(stab * m_matrix.at.x, stab * m_matrix.at.y, stab * m_matrix.at.z,
                                         worldCOM.x + m_matrix.up.x, worldCOM.y + m_matrix.up.y,
                                         worldCOM.z + m_matrix.up.z, this);
                f32 steer = 0.5f * CTimer::GetTimeStep() * m_fWheelAngle * m_pBikeHandling->fWheelieSteer * m_fTurnMass;
                CPhysical_ApplyTurnForce(steer * m_matrix.right.x, steer * m_matrix.right.y, steer * m_matrix.right.z,
                                         worldCOM.x + m_matrix.up.x, worldCOM.y + m_matrix.up.y,
                                         worldCOM.z + m_matrix.up.z, this);
            } else if (m_afWheelTimer[2] == 0.0f && m_afWheelTimer[3] == 0.0f && m_matrix.up.z < 0.0f &&
                       (m_afWheelTimer[0] != 0.0f || m_afWheelTimer[1] != 0.0f)) {
                f32 stoppie = m_pBikeHandling->fStoppieAng - m_matrix.up.z;
                if (stoppie > 0.15f) {
                    stoppie = BikeMaxF(0.3f - stoppie, 0.0f);
                } else if (stoppie < -0.15f) {
                    stoppie = BikeMinF(-0.3f - stoppie, 0.0f);
                }
                f32 spd = BikeSqrtF(BikeDot(m_vecFrictionMoveSpeed, m_vecFrictionMoveSpeed));
                f32 stab = 0.5f * CTimer::GetTimeStep() * m_pBikeHandling->fStoppieStabMult * BikeMinF(spd, 0.1f) * stoppie * m_fTurnMass;
                CPhysical_ApplyTurnForce(stab * m_matrix.at.x, stab * m_matrix.at.y, stab * m_matrix.at.z,
                                         worldCOM.x + m_matrix.up.x, worldCOM.y + m_matrix.up.y,
                                         worldCOM.z + m_matrix.up.z, this);
                f32 steer = 0.5f * BikeMinF(5.0f * spd, 1.0f) * CTimer::GetTimeStep() * m_fWheelAngle * m_pBikeHandling->fWheelieSteer * m_fTurnMass;
                CPhysical_ApplyTurnForce(steer * m_matrix.right.x, steer * m_matrix.right.y, steer * m_matrix.right.z,
                                         worldCOM.x + m_matrix.up.x, worldCOM.y + m_matrix.up.y,
                                         worldCOM.z + m_matrix.up.z, this);
            }
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00337208);

INCLUDE_ASM("asm/nonmatchings/bike", func_0033D380);
#endif

extern "C" void FUN_0033d548(CBike* self);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::Teleport(const CVectorPad& pos) {
    CWorld_Remove(this, 2);
    SetPosn(pos.x, pos.y, pos.z);
    CVectorPad savedPos = m_matrix.pos;
    m_matrix.SetRotate(0.0f, 0.0f, 0.0f);
    m_matrix.pos.x = savedPos.x;
    m_matrix.pos.y = savedPos.y;
    m_matrix.pos.z = savedPos.z;
    SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
    m_vecMoveSpeed.x = 0.0f;
    m_vecMoveSpeed.y = 0.0f;
    m_vecMoveSpeed.z = 0.0f;
    m_vecMoveSpeed.pad = savedPos.pad;
    ResetSuspension();
    CWorld_Add(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033d388);
#endif

#ifdef NON_MATCHING
void CBike::ResetSuspension(void) {
    for (s32 i = 0; i < 2; i++) {
        m_afWheelRotation[i] = 0.0f;
        m_anWheelState[i] = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        m_afWheelSuspHeights[i] = 1.0f;
        m_afWheelTimer[i] = 0.0f;
    }
}
#else
extern "C" void FUN_0033d548(CBike* self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        self->m_afUnk590[i] = 0.0f;
        self->m_afUnk670[i] = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        self->m_afWheelSuspHeights[i] = 1.0f;
        self->m_afWheelTimer[i] = 0.0f;
    }
}
#endif

extern "C" void FUN_00345200(CBike* self);
extern "C" s32 GetBikeEntryAnimId(CBike* self, s32 bRear) __asm__("FUN_00346898");
extern "C" s32 FUN_003468d8(CBike* self);
extern "C" s32 FUN_003468f0(CBike* self);

#ifdef NON_MATCHING
void CBike::AddDamagedVehicleParticles(void) {
    if (this == FindPlayerVehicle() && CCamera_IsLookingForwardFirstPerson(&TheCamera) != 0) {
        return;
    }
    if ((this != FindPlayerVehicle()) &&
        (((static_cast<u32>(m_nRandomSeed) + CTimer::m_FrameCounter) & 1) != 0)) {
        return;
    }
    if (m_fHealth >= 650.0f) {
        return;
    }

    CVectorPad direction = m_vecFrictionMoveSpeed * 0.5f;
    CVehicleModelInfo* mi =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CVectorPad damagePos = mi->GetFrontSeatPosn();
    damagePos.z -= 0.4f;
    damagePos = TransformVec(m_matrix, damagePos);
    CalculateLeanMatrix();

    f32 health = m_fHealth;
    if (health < 250.0f) {
        return;
    }

    const CVectorPad& leanRight = m_sLeanMatrix.m_matrix.right;
    if (health < 320.0f) {
        direction *= 0.2f;
        direction += leanRight * 0.02f;
        CParticle_AddParticle(0.0f, 0x38, &damagePos, &direction, 0, 0, 0, 0, 0);
        return;
    }

    if (health < 390.0f) {
        u32 t = (static_cast<u32>(m_nRandomSeed) + CTimer::m_FrameCounter) & 3;
        if (t == 0 || t == 2) {
            CVectorPad particleDir = direction + leanRight * 0.05f;
            CParticle_AddParticle(0.0f, 0x21, &damagePos, &particleDir, 0, 0, 0, 0, 0);
        }
        direction *= 0.3f;
        direction += leanRight * 0.04f;
        CParticle_AddParticle(0.0f, 0x37, &damagePos, &direction, 0, 0, 0, 0, 0);
        return;
    }

    if (health < 460.0f) {
        u32 t = (static_cast<u32>(m_nRandomSeed) + CTimer::m_FrameCounter) & 3;
        if (t == 0 || t == 2) {
            CVectorPad particlePos = damagePos + leanRight * 0.06f;
            CParticle_AddParticle(0.0f, 0x21, &particlePos, &direction, 0, 0, 0, 0, 0);
        }
        return;
    }

    u32 t = (static_cast<u32>(m_nRandomSeed) + CTimer::m_FrameCounter) & 0xFF;
    if (t < 10 || (t - 0x1A) < 0x2C || (t - 0x65) < 0x3B || (t - 0xB0) < 0x18 || t > 0xEB) {
        return;
    }

    direction.z += 0.05f;
    if (CCamera_GetLookDirection(&TheCamera) != 3) {
        direction += leanRight * 0.08f;
        CParticle_AddParticle(0.1f, 0x21, &damagePos, &direction, 0, 0, 0, 0, 1000);
    } else if (((static_cast<u32>(m_nRandomSeed) + CTimer::m_FrameCounter) & 1) == 0) {
        direction = m_vecFrictionMoveSpeed * 0.8f;
        direction += leanRight * 0.07f;
        CParticle_AddParticle(0.1f, 0x21, &damagePos, &direction, 0, 0, 0, 0, 1000);
    }
}

s32 CBike::AddWheelDirtAndWater(CColPoint* colpoint, u32 belowEffectSpeed) {
    u8 surf = colpoint->m_nSurfaceTypeB;
    if (!belowEffectSpeed && surf != SURFACE_SAND && surf != SURFACE_SAND_BEACH) {
        return 0;
    }

    CVectorPad pos, vel;
    switch (surf) {
    case SURFACE_GRASS: {
        pos = colpoint->m_vecPosition;
        vel.x = m_vecFrictionMoveSpeed.x * -0.05f;
        vel.y = m_vecFrictionMoveSpeed.y * -0.05f;
        u32 col = 0xFF081808;
        for (s32 i = 3; i >= 0; i--) {
            f32 r1 = FUN_004080b8();
            f32 r2 = FUN_004080b8();
            vel.z = (0.04f - 0.03f) * r2 + 0.03f;
            CParticle_AddParticleColor(D_0048879C + (D_004887A0 - D_0048879C) * r1,
                         3, &pos, &vel, 0, &col, 0, 0, 0);
        }
        return 0;
    }
    case SURFACE_GRAVEL: {
        pos = colpoint->m_vecPosition;
        vel.x = m_vecFrictionMoveSpeed.x * -0.05f;
        vel.y = m_vecFrictionMoveSpeed.y * -0.05f;
        u32 col = 0xFF404040;
        for (s32 i = 3; i >= 0; i--) {
            f32 r1 = FUN_004080b8();
            f32 r2 = FUN_004080b8();
            vel.z = (0.04f - 0.03f) * r2 + 0.03f;
            CParticle_AddParticleColor(D_0048879C + (D_004887A0 - D_0048879C) * r1,
                         3, &pos, &vel, 0, &col, 0, 0, 0);
        }
        return 1;
    }
    case SURFACE_MUD_DRY: {
        pos = colpoint->m_vecPosition;
        vel.x = m_vecFrictionMoveSpeed.x * -0.05f;
        vel.y = m_vecFrictionMoveSpeed.y * -0.05f;
        u32 col = 0xFF102040;
        for (s32 i = 3; i >= 0; i--) {
            FUN_004080b8();
            f32 r2 = FUN_004080b8();
            vel.z = 0.03f + (0.04f - 0.03f) * r2;
            CParticle_AddParticleColor(D_0048879C, 3, &pos, &vel, 0, &col, 0, 0, 0);
        }
        return 0;
    }
    case SURFACE_SAND:
    case SURFACE_SAND_BEACH: {
        if ((CTimer::m_FrameCounter & 2) == 0) {
            pos = colpoint->m_vecPosition;
            vel.x = m_vecFrictionMoveSpeed.x * 0.75f;
            vel.y = m_vecFrictionMoveSpeed.y * 0.75f;
            u32 col = 0xFF8CA5AA;
            for (s32 i = 0; i >= 0; i--) {
                f32 vx = m_vecFrictionMoveSpeed.x;
                f32 vy = m_vecFrictionMoveSpeed.y;
                f32 vz = m_vecFrictionMoveSpeed.z;
                f32 sz = BikeSqrtF(vx * vx + vy * vy + vz * vz) * 0.8f;
                f32 r = FUN_004080b8();
                vel.z = 0.02f + (0.055f - 0.02f) * r;
                CParticle_AddParticleColor(sz, 4, &pos, &vel, 0, &col, 0, 0, 0);
            }
        }
        return 0;
    }
    default:
        if (WetRoads > 0.01f) {
            pos = colpoint->m_vecPosition;
            pos.z += 0.25f;
            u32 col = 0x00403030;
            vel.x = pos.x;
            vel.y = pos.y;
            vel.z = pos.z + 0.25f;
            vel.pad = pos.pad;
            CVectorPad zeroVel;
            zeroVel.x = 0.0f;
            zeroVel.y = 0.0f;
            zeroVel.z = FUN_004080b8() * 0.035f + 0.005f;
            CParticle_AddParticleColor(FUN_004080b8() * 0.4f + 0.1f, 0x27,
                         &vel, &zeroVel, 0, &col, 0, 0, 0);
            return 0;
        }
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033d5a0);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033dca0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CBike_GetWalkBackAnimId(CBike* self) __asm__("FUN_003468d8");
CAnimBlendAssociation* CAnimManager_AddAnimation(void* mgr, RwObject* clump, s32 animGroup, s32 animId)
    __asm__("FUN_00224fd0");
CAnimBlendAssociation* CAnimManager_BlendAnimation(f32 blendDelta, void* mgr, RwObject* clump,
                                                   s32 animGroup, s32 animId)
    __asm__("FUN_00225148");
void CAnimBlendAssociation_SetCurrentTime(f32 time, CAnimBlendAssociation* assoc)
    __asm__("FUN_0018eb70");

void CBike_ProcessRiderAnims(CPed* driver, CBike* bike, CBikeRiderAnimState* animState,
                             tBikeHandlingData* handling, s32 unused)
    __asm__("FUN_0033e238");

void CBike_ProcessRiderAnims(CPed* driver, CBike* bike, CBikeRiderAnimState* animState,
                             tBikeHandlingData* handling, s32 unused)
{
    const s32 VEHICLE_TYPE_CAR = 0;
    const s32 VEHICLE_TYPE_BIKE = 6;
    const s32 VEHICLE_TYPE_BMX = 8;
    const s32 VEHICLE_TYPE_CAR_ALT = 9;
    const s32 ANIM_BIKE_LEFT = 0xBD;
    const s32 ANIM_BIKE_RIGHT = 0xBE;
    const s32 ANIM_BIKE_LEANB = 0xBF;
    const s32 ANIM_BIKE_LEANF = 0xC0;
    const s32 ANIM_BIKE_DRIVEBY_LHS = 0xC9;
    const s32 ANIM_BIKE_DRIVEBY_RHS = 0xCA;
    const s32 ANIM_BIKE_DRIVEBY_FORWARD = 0xCB;
    const s32 WEAPONTYPE_FALL = 0x2F;
    const u64 BIKE_FLAG_WHEELIE_CAM = 0x0000001000000000ULL;
    (void)unused;

    CBike* bikeRide = NULL;
    CAutomobile* carRide = NULL;
    u8 wheelsOnGround = 0;
    s32 isPlayer = driver->IsPlayer();
    s32 vehType = bike->m_vehType;
    if (vehType == VEHICLE_TYPE_BIKE || vehType == VEHICLE_TYPE_BMX) {
        wheelsOnGround = bike->m_nWheelsOnGround;
        bikeRide = bike;
    } else if (vehType == VEHICLE_TYPE_CAR || vehType == VEHICLE_TYPE_CAR_ALT) {
        carRide = reinterpret_cast<CAutomobile*>(bike);
        wheelsOnGround = carRide->m_nWheelsOnGround;
    }

    RwObject* clump = driver->m_pRwObject;
    CAnimBlendAssociation* leftAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_LEFT);
    CAnimBlendAssociation* rightAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_RIGHT);
    CAnimBlendAssociation* stillAssoc = GetAnimBlendAssociation(clump, CBike_GetIdleAnimId(bike));
    CAnimBlendAssociation* fwdAssoc = NULL;
    CAnimBlendAssociation* backAssoc = NULL;
    if (isPlayer != 0) {
        fwdAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_LEANF);
        backAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_LEANB);
    }
    CAnimBlendAssociation* walkbackAssoc =
        GetAnimBlendAssociation(clump, CBike_GetWalkBackAnimId(bike));
    CAnimBlendAssociation* drivebyAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_DRIVEBY_LHS);
    if (drivebyAssoc == NULL) {
        drivebyAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_DRIVEBY_RHS);
        if (drivebyAssoc == NULL) {
            drivebyAssoc = GetAnimBlendAssociation(clump, ANIM_BIKE_DRIVEBY_FORWARD);
        }
    }

    f32 fwdSpeed = bike->m_vecFrictionMoveSpeed.x * bike->m_matrix.up.x
                 + bike->m_vecFrictionMoveSpeed.y * bike->m_matrix.up.y
                 + bike->m_vecFrictionMoveSpeed.z * bike->m_matrix.up.z;
    if (bike->m_vehType == VEHICLE_TYPE_BMX &&
        (walkbackAssoc != NULL || drivebyAssoc != NULL)) {
        bike->m_nUnk5E9 = 0;
    }

    f32 speedSq = bike->m_vecMoveSpeed.x * bike->m_vecMoveSpeed.x
                + bike->m_vecMoveSpeed.y * bike->m_vecMoveSpeed.y
                + bike->m_vecMoveSpeed.z * bike->m_vecMoveSpeed.z;
    if (speedSq > 0.3f * 0.3f) {
        CVehicle_RemoveOccupant(bike, WEAPONTYPE_FALL, 0, driver, 0);
        if (bike->GetPassenger(0) != NULL && bike->GetPassenger(0) != driver) {
            CVehicle_RemoveOccupant(bike, WEAPONTYPE_FALL, 0, bike->GetPassenger(0), 0);
        }
    }

    f32 blendRemainder = 1.0f;
    f32 targetUDLean = 0.0f;
    f32 absFwdSpeed = (fwdSpeed < 0.0f) ? -fwdSpeed : fwdSpeed;
    if (drivebyAssoc != NULL || absFwdSpeed >= 0.02f || bike->m_vehType == VEHICLE_TYPE_CAR_ALT) {
        if (fwdSpeed < 0.0f) {
            f32 reverseSpeedThreshold =
                (bike->m_vehType == VEHICLE_TYPE_CAR_ALT) ? 7.0f : 3.5f;
            tHandlingData* handlingData = static_cast<tHandlingData*>(bike->m_pHandlingData);
            if (fwdSpeed >= reverseSpeedThreshold * handlingData->m_fMaxReverseVelocity ||
                (wheelsOnGround == 0 &&
                 (bike->m_matrix.at.z >= -0.5f ||
                  static_cast<u32>(CTimer::GetTimeInMilliseconds() - bike->m_nLastTimeCollided) > 99))) {
                if (bike->m_fGasPedal < 0.0f &&
                    fwdSpeed > handlingData->m_fMaxReverseVelocity * 1.5f) {
                    if (walkbackAssoc == NULL ||
                        (walkbackAssoc->m_fBlendAmount < 1.0f &&
                         walkbackAssoc->m_fBlendDelta <= 0.0f)) {
                        if (gAnimManager == NULL) {
                            CAnimManager_Alloc();
                        }
                        walkbackAssoc = CAnimManager_BlendAnimation(
                            4.0f, gAnimManager, clump, animState->m_nBikeAnimType,
                            CBike_GetWalkBackAnimId(bike));
                    }
                } else {
                    if (isPlayer != 0 &&
                        fwdSpeed < handlingData->m_fMaxReverseVelocity * 1.5f) {
                        targetUDLean = -1.0f;
                    }
                    if (stillAssoc != NULL && stillAssoc->m_fBlendDelta >= 0.0f) {
                        stillAssoc->m_fBlendDelta = -4.0f;
                    }
                    if (walkbackAssoc != NULL && walkbackAssoc->m_fBlendDelta >= 0.0f) {
                        walkbackAssoc->m_fBlendDelta = -4.0f;
                    }
                }
            } else {
                CVehicle_RemoveOccupant(bike, WEAPONTYPE_FALL, 0, driver, 0);
                if (bike->GetPassenger(0) != NULL && bike->GetPassenger(0) != driver) {
                    CVehicle_RemoveOccupant(bike, WEAPONTYPE_FALL, 0, bike->GetPassenger(0), 0);
                }
            }
        } else {
            if (stillAssoc != NULL && stillAssoc->m_fBlendDelta >= 0.0f) {
                stillAssoc->m_fBlendDelta = -4.0f;
            }
            if (walkbackAssoc != NULL && walkbackAssoc->m_fBlendDelta >= 0.0f) {
                walkbackAssoc->m_fBlendDelta = -4.0f;
            }
        }
    } else if (stillAssoc == NULL ||
               (stillAssoc->m_fBlendAmount < 1.0f && stillAssoc->m_fBlendDelta <= 0.0f)) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        stillAssoc = CAnimManager_BlendAnimation(
            2.0f, gAnimManager, clump, animState->m_nBikeAnimType, CBike_GetIdleAnimId(bike));
    }

    if (stillAssoc != NULL) {
        f32 blendAmount = stillAssoc->m_fBlendAmount +
                          stillAssoc->m_fBlendDelta * CTimer::ms_fTimeStepNonClipped * 0.02f;
        if (blendAmount >= 1.0f) {
            blendAmount = 1.0f;
        }
        blendRemainder = 1.0f - blendAmount;
    }
    if (drivebyAssoc != NULL) {
        f32 blendAmount = drivebyAssoc->m_fBlendAmount +
                          drivebyAssoc->m_fBlendDelta * CTimer::ms_fTimeStepNonClipped * 0.02f;
        if (blendAmount >= blendRemainder) {
            blendAmount = blendRemainder;
        }
        blendRemainder -= blendAmount;
    }
    if (walkbackAssoc != NULL) {
        f32 blendAmount = walkbackAssoc->m_fBlendAmount +
                          walkbackAssoc->m_fBlendDelta * CTimer::ms_fTimeStepNonClipped * 0.02f;
        if (blendAmount >= blendRemainder) {
            blendAmount = blendRemainder;
        }
        blendRemainder -= blendAmount;
    }

    f32 targetLRLean = animState->m_fLeanLRAngle / handling->fFullAnimLean;
    if (targetUDLean == -1.0f) {
        targetLRLean = 0.0f;
    }
    if (targetLRLean > 1.0f) {
        targetLRLean = 1.0f;
    } else if (targetLRLean < -1.0f) {
        targetLRLean = -1.0f;
    }
    f32 timeBlend = Pow(0.86f, CTimer::GetTimeStep());
    animState->m_fPedLeanAmountLR =
        targetLRLean * (1.0f - timeBlend) + animState->m_fPedLeanAmountLR * timeBlend;

    if (isPlayer == 0 || bike->GetPassenger(0) != NULL) {
        targetUDLean = 0.0f;
        if (bikeRide != NULL) {
            bikeRide->BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
        }
    } else {
        f32 neededAngForWheelie = 1.0f;
        if (targetUDLean > -1.0f) {
            targetUDLean = animState->m_fLeanInput;
            if (bikeRide == NULL) {
                if (carRide != NULL &&
                    carRide->m_aWheelTimer[0] <= 0.0f &&
                    carRide->m_aWheelTimer[1] <= 0.0f &&
                    carRide->m_matrix.at.z > 0.0f &&
                    (carRide->m_aWheelTimer[2] > 0.0f || carRide->m_aWheelTimer[3] > 0.0f)) {
                    neededAngForWheelie = handling->fWheelieAng - carRide->m_matrix.at.z;
                }
            } else {
                bikeRide->BikeFlags64() &= ~BIKE_FLAG_WHEELIE_CAM;
                if (bikeRide->m_afWheelTimer[0] <= 0.0f) {
                    if (bikeRide->m_afWheelTimer[1] <= 0.0f &&
                        bikeRide->m_matrix.at.z > 0.0f &&
                        (bikeRide->m_afWheelTimer[2] > 0.0f ||
                         bikeRide->m_afWheelTimer[3] > 0.0f)) {
                        neededAngForWheelie =
                            handling->fWheelieAng - bikeRide->m_matrix.at.z;
                        if (neededAngForWheelie < handling->fWheelieAng * 0.5f) {
                            bikeRide->BikeFlags64() |= BIKE_FLAG_WHEELIE_CAM;
                        }
                    } else if ((bikeRide->m_afWheelTimer[2] > 0.0f ||
                                bikeRide->m_afWheelTimer[3] > 0.0f ||
                                bikeRide->m_matrix.at.z <= 0.0f) &&
                               (bikeRide->m_afWheelTimer[0] > 0.0f ||
                                bikeRide->m_afWheelTimer[1] > 0.0f) &&
                               (handling->fStoppieAng - bikeRide->m_matrix.at.z >
                                handling->fStoppieAng * 0.6f)) {
                        bikeRide->BikeFlags64() |= BIKE_FLAG_WHEELIE_CAM;
                    }
                } else {
                    if ((bikeRide->m_afWheelTimer[2] > 0.0f ||
                         bikeRide->m_afWheelTimer[3] > 0.0f ||
                         bikeRide->m_matrix.at.z <= 0.0f) &&
                        (bikeRide->m_afWheelTimer[0] > 0.0f ||
                         bikeRide->m_afWheelTimer[1] > 0.0f) &&
                        (handling->fStoppieAng - bikeRide->m_matrix.at.z >
                         handling->fStoppieAng * 0.6f)) {
                        bikeRide->BikeFlags64() |= BIKE_FLAG_WHEELIE_CAM;
                    }
                }
            }
            if (neededAngForWheelie < 0.15f) {
                if (targetUDLean < 0.25f) {
                    targetUDLean = 0.25f;
                }
            } else if (bike->m_fBrakePedal > 0.5f && fwdSpeed > 0.01f) {
                if (targetUDLean < 0.1f) {
                    targetUDLean = 0.1f;
                }
            } else if (bike->m_fGasPedal > 0.5f && targetUDLean <= 0.0f &&
                       fwdSpeed < static_cast<tHandlingData*>(bike->m_pHandlingData)
                                      ->m_fMaxCruiseVelocity * 0.3f) {
                if (targetUDLean < 0.1f) {
                    targetUDLean = 0.1f;
                }
            }
            f32 absTargetLRLean = (targetLRLean < 0.0f) ? -targetLRLean : targetLRLean;
            if (absTargetLRLean > 0.3f) {
                f32 scale = 1.0f - (absTargetLRLean - 0.3f) * 3.846154f;
                targetUDLean *= (scale > 0.0f) ? scale : 0.0f;
            }
        }
    }

    if (isPlayer == 0) {
        animState->m_fPedLeanAmountUD = 0.0f;
    } else {
        f32 udTimeBlend = Pow(0.89f, CTimer::GetTimeStep());
        animState->m_fPedLeanAmountUD =
            targetUDLean * (1.0f - udTimeBlend) + animState->m_fPedLeanAmountUD * udTimeBlend;
    }

    f32 pedLeanLR = animState->m_fPedLeanAmountLR;
    f32 absPedLeanLR = (pedLeanLR < 0.0f) ? -pedLeanLR : pedLeanLR;
    f32 fwdBackWeight = 0.0f;
    f32 leftRightWeight = 0.0f;
    if (absPedLeanLR > 0.56f || isPlayer == 0) {
        leftRightWeight = 1.0f * blendRemainder;
    } else {
        f32 pedLeanUD = animState->m_fPedLeanAmountUD;
        f32 absPedLeanUD = (pedLeanUD < 0.0f) ? -pedLeanUD : pedLeanUD;
        if (absPedLeanUD > 0.56f) {
            fwdBackWeight = 1.0f;
            leftRightWeight = 0.0f;
        } else {
            f32 leanMagnitude = BikeSqrtF(pedLeanUD * pedLeanUD + pedLeanLR * pedLeanLR);
            if (leanMagnitude > 0.01f) {
                absPedLeanLR = (pedLeanLR / leanMagnitude < 0.0f)
                                   ? -(pedLeanLR / leanMagnitude)
                                   : (pedLeanLR / leanMagnitude);
                fwdBackWeight = (pedLeanUD / leanMagnitude < 0.0f)
                                    ? -(pedLeanUD / leanMagnitude)
                                    : (pedLeanUD / leanMagnitude);
            } else {
                fwdBackWeight = absPedLeanUD;
            }
            leftRightWeight = absPedLeanLR * blendRemainder;
        }
    }

    if (isPlayer != 0) {
        if (fwdAssoc == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            fwdAssoc = CAnimManager_AddAnimation(
                gAnimManager, clump, animState->m_nBikeAnimType, ANIM_BIKE_LEANF);
        }
        if (backAssoc == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            backAssoc = CAnimManager_AddAnimation(
                gAnimManager, clump, animState->m_nBikeAnimType, ANIM_BIKE_LEANB);
        }
        f32 leanUD = animState->m_fPedLeanAmountUD;
        if (leanUD >= 0.0f) {
            fwdAssoc->m_fBlendAmount = fwdBackWeight * blendRemainder;
            CAnimBlendAssociation_SetCurrentTime(
                fwdAssoc->m_pHierarchy->m_fTotalTime * leanUD, fwdAssoc);
            fwdAssoc->m_nFlags &= ~ASSOC_RUNNING;
            backAssoc->m_fBlendAmount = 0.0f;
        } else {
            backAssoc->m_fBlendAmount = fwdBackWeight * blendRemainder;
            CAnimBlendAssociation_SetCurrentTime(
                backAssoc->m_pHierarchy->m_fTotalTime * (-leanUD), backAssoc);
            backAssoc->m_nFlags &= ~ASSOC_RUNNING;
            fwdAssoc->m_fBlendAmount = 0.0f;
        }
    }
    if (leftAssoc == NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        leftAssoc = CAnimManager_AddAnimation(
            gAnimManager, clump, animState->m_nBikeAnimType, ANIM_BIKE_LEFT);
    }
    if (rightAssoc == NULL) {
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        rightAssoc = CAnimManager_AddAnimation(
            gAnimManager, clump, animState->m_nBikeAnimType, ANIM_BIKE_RIGHT);
    }
    f32 leanLR = animState->m_fPedLeanAmountLR;
    if (leanLR >= 0.0f) {
        rightAssoc->m_fBlendAmount = leftRightWeight;
        CAnimBlendAssociation_SetCurrentTime(
            rightAssoc->m_pHierarchy->m_fTotalTime * leanLR, rightAssoc);
        rightAssoc->m_nFlags &= ~ASSOC_RUNNING;
        leftAssoc->m_fBlendAmount = 0.0f;
    } else {
        leftAssoc->m_fBlendAmount = leftRightWeight;
        CAnimBlendAssociation_SetCurrentTime(
            leftAssoc->m_pHierarchy->m_fTotalTime * (-leanLR), leftAssoc);
        leftAssoc->m_nFlags &= ~ASSOC_RUNNING;
        rightAssoc->m_fBlendAmount = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033e238);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CVehicle_PreRenderNoOp(void) __asm__("FUN_003ef900");
void CWorld_AddSkidMark(f32 dirX, f32 dirY, s32 id, const CVectorPad* pos,
                        s32 type, u32* pStop) __asm__("FUN_00407b68");
void CCoronas_RemoveCorona(u32 id, const CVectorPad& coors, f32 drawDist,
                           f32 someAngle) __asm__("FUN_0027e0e8");
void CVehicle_UpdateLightTextures(CVectorPad* pos, CVectorPad* right,
                                  CVectorPad* up, CVectorPad* at, u8 type,
                                  u8 r, u8 g, u8 b) __asm__("FUN_0016af98");
void CShadows_AddShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY,
                        f32 maxViewAngle, f32 drawDist, f32 scale, void* veh,
                        void* id, void* texture, CVectorPad* pos, u8 red,
                        u8 green, u8 blue, s32 unk15) __asm__("FUN_0038aa58");
void CVehicle_UpdateVisualDamage(void* veh, s32 type) __asm__("FUN_0038a118");
void Quaternion_SetFromAxisAngle(void* quat, void* axis, f32 angle)
    __asm__("FUN_00404ce8");
void Quaternion_ToMatrix(void* quat, void* mat) __asm__("FUN_00404d70");
extern f32 fSmokeParticleSize __asm__("D_004887A4");
extern f32 fExhaustParticleThreshold __asm__("D_004887A8");
extern f32 fWheelMatrixTiltScale __asm__("D_00487A68");
extern void* pHeadlightShadowTexture __asm__("D_00489180");
extern f32 fBikeSpeedSqScratch __asm__("D_006F2B18");

void CBike::PreRender(void) {
    CVehicle_PreRenderNoOp();

    // Rear wheel skidmarks & burnout smoke
    if (m_anWheelState[1] != 0 && m_aWheelColPoints[3].m_nSurfaceTypeB != 0x13) {
        if (m_afWheelTimer[3] > 0.0f) {
            CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[m_nModelIndex]);
            CColModel* colModel = mi->base.GetColModel();
            f32 wheelLat = colModel->m_boundBox.m_vecMin.z * GameSin(m_fLeanLRAngle) * 0.8f;

            CVectorPad groundPos = m_aWheelColPoints[3].m_vecPosition;
            if (m_afWheelSuspHeightsPrev[2] < 1.0f) {
                groundPos.x = (groundPos.x + m_aWheelColPoints[2].m_vecPosition.x) * 0.5f;
                groundPos.y = (groundPos.y + m_aWheelColPoints[2].m_vecPosition.y) * 0.5f;
                groundPos.z = (groundPos.z + m_aWheelColPoints[2].m_vecPosition.z) * 0.5f;
            }
            groundPos.x += wheelLat * m_matrix.right.x;
            groundPos.y += wheelLat * m_matrix.right.y;
            groundPos.z += wheelLat * m_matrix.right.z;

            CVectorPad smokePos(groundPos.x, groundPos.y, groundPos.z + 0.25f);
            CVectorPad smokeVel(0.0f, 0.0f, 0.25f);
            CParticle_AddParticle(fSmokeParticleSize, 0x42, &smokePos, &smokeVel, 0, 0, 0, 0, 0);
            CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, reinterpret_cast<s32>(this), &groundPos, m_anWheelSkidmarkType[1], reinterpret_cast<u32*>(&m_abWheelSkidmarkBloody[1]));

            if (m_anWheelState[1] == 1 &&
                (CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[3].m_nSurfaceTypeB) == 1 ||
                 CSurfaceTable_GetAdhesionGroup(m_aWheelColPoints[3].m_nSurfaceTypeB) == 2)) {
                CParticle_AddParticle(0.0f, 0x43, &smokePos, &smokeVel, 0, 0, 0, 0, 0);
                smokeVel.z = 0.05f;
                CParticle_AddParticle(0.0f, 0x43, &smokePos, &smokeVel, 0, 0, 0, 0, 0);
            }
        }
    } else if (m_abWheelSkidmarkBloody[1] != 0 || m_abWheelSkidmarkUnk[1] != 0) {
        CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::ms_modelInfoPtrs[m_nModelIndex]);
        CColModel* colModel = mi->base.GetColModel();
        f32 wheelLat = colModel->m_boundBox.m_vecMin.z * GameSin(m_fLeanLRAngle) * 0.8f;

        CVectorPad groundPos;
        groundPos.x = m_aWheelColPoints[3].m_vecPosition.x + wheelLat * m_matrix.right.x;
        groundPos.y = m_aWheelColPoints[3].m_vecPosition.y + wheelLat * m_matrix.right.y;
        groundPos.z = m_aWheelColPoints[3].m_vecPosition.z + wheelLat * m_matrix.right.z;
        CWorld_AddSkidMark(m_matrix.up.x, m_matrix.up.y, reinterpret_cast<s32>(this), &groundPos, m_anWheelSkidmarkType[1], reinterpret_cast<u32*>(&m_abWheelSkidmarkBloody[1]));
    }

    // Automatic lights & alarm state
    u64 bLightsOn = 0;
    u32 randBits = static_cast<u32>(m_nRandomSeed);
    if (ms_nGameClockHours > 20 ||
        (ms_nGameClockHours > 19 && (randBits & 0x3F) < static_cast<u32>(ms_nGameClockMinutes)) ||
        ms_nGameClockHours < 7 ||
        (ms_nGameClockHours < 8 && static_cast<u32>(ms_nGameClockMinutes) < (randBits & 0x3F)) ||
        static_cast<f32>(randBits) * 2e-05f < Foggyness ||
        static_cast<f32>(randBits) * 2e-05f < WetRoads) {
        bLightsOn = 1;
    }

    if (bLightsOn != ((m_nFlags260 >> 46) & 1) && m_nEntityStatus != 5) {
        if (m_nEntityStatus != 4) {
            m_nFlags260 = (m_nFlags260 & ~0x400000000000ULL) | (bLightsOn << 46);
        } else if ((m_nFlags260 & 0x400000000000ULL) != 0) {
            if (BikeAbsF(TheCamera.m_matrix.pos.x - m_matrix.pos.x) +
                BikeAbsF(TheCamera.m_matrix.pos.y - m_matrix.pos.y) > 100.0f) {
                m_nFlags260 &= ~0x400000000000ULL;
            }
        }
    }

    bool bAlarmBlinkOn = false;
    bool bAlarmBlinkOff = false;
    s16 alarm = static_cast<s16>(m_nAlarmState);
    if (alarm != 0 && alarm != -1 && m_nEntityStatus != 5) {
        if ((CTimer::GetTimeInMilliseconds() & 0x100) == 0) {
            bAlarmBlinkOff = true;
        } else {
            bAlarmBlinkOn = true;
        }
    }

    CMatrixAttached headMat;
    tHandlingData* pHandling = static_cast<tHandlingData*>(m_pHandlingData);

    if (((((m_nFlags260 & 0x500000000000ULL) == 0x500000000000ULL) && m_bGarageTurnedLightsOff == 0) ||
         bAlarmBlinkOn || bAlarmBlinkOff)) {
        CalculateLeanMatrix();

        CVectorPad dirToCam(
            m_matrix.pos.x - TheCamera.m_matrix.pos.x,
            m_matrix.pos.y - TheCamera.m_matrix.pos.y,
            m_matrix.pos.z - TheCamera.m_matrix.pos.z
        );
        f32 camDist = BikeSqrtF(dirToCam.x * dirToCam.x + dirToCam.y * dirToCam.y + dirToCam.z * dirToCam.z);
        CVectorPad dirNorm;
        if (camDist == 0.0f) {
            dirNorm = CVectorPad(1.0f, 0.0f, 0.0f);
        } else {
            f32 invDist = 1.0f / camDist;
            dirNorm = CVectorPad(dirToCam.x * invDist, dirToCam.y * invDist, dirToCam.z * invDist);
        }

        f32 behindness = dirNorm.x * m_matrix.up.x + dirNorm.y * m_matrix.up.y + dirNorm.z * m_matrix.up.z;
        f32 headAngle = BikeAbsF(Acos(BikeClampF(BikeAbsF(behindness), -1.0f, 1.0f)));

        CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        CVectorPad localHeadPos = mi->m_positions[0];

        if (m_nModelIndex == 0x98) {
            CMatrix steerRot;
            steerRot.SetRotateZ(m_fWheelAngle);
            headMat = MultiplyMatrices(m_sLeanMatrix.m_matrix, steerRot);
        } else {
            headMat = m_sLeanMatrix.m_matrix;
        }

        CVectorPad headPos = TransformVec(headMat, localHeadPos);

        if (behindness < 0.0f) {
            f32 streakSize = -behindness * 0.5f + 0.5f;
            f32 streakColorScale = -behindness * 0.5f + 0.3f;
            if (behindness < -0.97f && camDist < 50.0f) {
                if ((pHandling->m_nHandlingFlags & 0x400000) == 0) {
                    CCoronas_RegisterCorona(reinterpret_cast<u32>(this) + 6, 0xA0, 0xA0, 0x8C, 0xC0, headPos,
                                 1.2f, TheCamera.LODDistMultiplier * 90.0f, 4, 0, 1, 0, 0, headAngle, 0, 1.5f, NULL);
                } else {
                    CCoronas_RegisterCorona(reinterpret_cast<u32>(this) + 6, 0x96, 0x96, 0xC3, 0xFF, headPos,
                                 1.2f, TheCamera.LODDistMultiplier * 90.0f, 4, 0, 1, 0, 0, headAngle, 0, 1.5f, NULL);
                }
            }

            f32 streakDist = 0.0f;
            u8 rg = 0, b = 0, a = 0;
            u8 reflStreak = 0;
            if (!bAlarmBlinkOff) {
                streakDist = TheCamera.LODDistMultiplier * 100.0f;
                reflStreak = 1;
                if ((pHandling->m_nHandlingFlags & 0x400000) == 0) {
                    rg = static_cast<u8>(static_cast<s32>(streakColorScale * 210.0f) & 0xFF);
                    b = static_cast<u8>(static_cast<s32>(streakColorScale * 195.0f) & 0xFF);
                    a = 0xFF;
                } else {
                    rg = static_cast<u8>(static_cast<s32>(streakColorScale * 190.0f) & 0xFF);
                    b = static_cast<u8>(static_cast<s32>(streakColorScale * 255.0f) & 0xFF);
                    a = 0xFF;
                }
            }
            CCoronas_RegisterCorona(reinterpret_cast<u32>(this), rg, rg, b, a, headPos, streakSize, streakDist, 8, 0,
                         reflStreak, 0, reflStreak, headAngle, 0, 1.5f, NULL);
        } else {
            CCoronas_RemoveCorona(reinterpret_cast<u32>(this), headPos, TheCamera.LODDistMultiplier * 50.0f, headAngle);
        }

        if (TheCamera.Cams[TheCamera.ActiveCam].Mode != 0x10 || this != FindPlayerVehicle()) {
            CVehicle_UpdateLightTextures(&headPos, &headMat.at, &headMat.right, &headMat.up,
                         pHandling->m_nFrontLights + 4, 0, 0, 0);
        }

        // Taillights
        mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
        CVectorPad localTailPos = mi->m_positions[1];
        CVectorPad tailPos = TransformVec(m_sLeanMatrix.m_matrix, localTailPos);

        if (behindness > 0.0f) {
            f32 tailIntensity = behindness * 0.4f + 0.4f;
            f32 tailSize = (behindness + 1.0f) * 0.5f;
            if (m_fGasPedal >= 0.0f) {
                if (m_fBrakePedal > 0.0f) {
                    tailIntensity += 0.4f;
                    tailSize += 0.3f;
                }
                f32 tailDist = 0.0f;
                u8 r = 0, a = 0;
                u8 reflStreak = 0;
                if (!bAlarmBlinkOff) {
                    tailDist = TheCamera.LODDistMultiplier * 50.0f;
                    r = static_cast<u8>(static_cast<s32>(tailIntensity * 128.0f) & 0xFF);
                    a = 0xFF;
                    reflStreak = 1;
                }
                CCoronas_RegisterCorona(reinterpret_cast<u32>(this) + 0xE, r, 0, 0, a, tailPos, tailSize, tailDist,
                             8, 0, reflStreak, 0, reflStreak, headAngle, 0, 1.5f, NULL);
            }
        } else {
            CCoronas_RemoveCorona(reinterpret_cast<u32>(this) + 0xE, tailPos, 50.0f, headAngle);
        }

        CVehicle_UpdateLightTextures(&tailPos, &m_sLeanMatrix.m_matrix.at, &m_sLeanMatrix.m_matrix.right,
                     &m_sLeanMatrix.m_matrix.up, pHandling->m_nRearLights + 8, 0, 0, 0);

        if (!bAlarmBlinkOff) {
            f32 fwdLenSq = headMat.up.x * headMat.up.x + headMat.up.y * headMat.up.y;
            f32 invFwdLen = (fwdLenSq != 0.0f) ? BikeInvSqrtF(fwdLenSq) : fwdLenSq;
            f32 fx = headMat.up.x * invFwdLen;
            f32 fy = headMat.up.y * invFwdLen;

            CVectorPad shPos(
                m_matrix.pos.x + (localHeadPos.y + 6.0f) * fx,
                m_matrix.pos.y + (localHeadPos.y + 6.0f) * fy,
                m_matrix.pos.z + 2.0f
            );
            CShadows_AddShadow(fx * 4.5f, fy * 4.5f, fy * 2.0f, fx * -2.0f, 7.0f, 0.0f, 1.0f,
                         this, reinterpret_cast<u8*>(this) + 0x16, pHeadlightShadowTexture, &shPos, 0x91, 0x91, 0x91, 0);

            f32 backDist = (localHeadPos.y + 8.0f) - localTailPos.y;
            shPos.x -= backDist * fx;
            shPos.y -= backDist * fy;
            CShadows_AddShadow(2.0f, 0.0f, 0.0f, -2.0f, 4.0f, 0.0f, 1.0f,
                         this, reinterpret_cast<u8*>(this) + 0x19, gpShadowExplosionTex, &shPos, 0x28, 0, 0, 0);

            bool bAddLights = true;
            if (FindPlayerPed() != NULL) {
                CPlaceable* playerPed = static_cast<CPlaceable*>(FindPlayerPed());
                f32 dx = m_matrix.pos.x - playerPed->m_matrix.pos.x;
                f32 dy = m_matrix.pos.y - playerPed->m_matrix.pos.y;
                f32 dz = m_matrix.pos.z - playerPed->m_matrix.pos.z;
                if (dx * dx + dy * dy + dz * dz >= 576.0f) {
                    bAddLights = false;
                }
            }
            if (bAddLights) {
                CVectorPad plPos = m_matrix.pos;
                CVectorPad plDir = m_matrix.up;
                s32 spotFlag = (m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y < 0.20249999f) ? 1 : 0;
                CPointLights_AddLight(20.0f, 1.0f, 1.0f, 1.0f, 1, &plPos, &plDir, spotFlag, 0);

                plPos = CVectorPad(
                    m_matrix.pos.x - m_matrix.up.x * 4.0f,
                    m_matrix.pos.y - m_matrix.up.y * 4.0f,
                    m_matrix.pos.z - m_matrix.up.z * 4.0f
                );
                CVectorPad zeroDir(0.0f, 0.0f, 0.0f);
                if (m_fBrakePedal > 0.0f) {
                    CPointLights_AddLight(10.0f, 1.0f, 0.0f, 0.0f, 0, &plPos, &zeroDir, 0, 0);
                } else {
                    CPointLights_AddLight(7.0f, 0.6f, 0.0f, 0.0f, 0, &plPos, &zeroDir, 0, 0);
                }
            }
        }
    } else {
        // Lights off (still handle brake lights unless wrecked/abandoned/garage-off except police bike)
        bool bSkipBrake = false;
        if (m_nEntityStatus == 4 || m_nEntityStatus == 5 || m_bGarageTurnedLightsOff != 0) {
            if ((m_nFlags268 & 0x200000ULL) == 0 || m_nModelIndex != 0xBF) {
                bSkipBrake = true;
            }
        }
        if (!bSkipBrake) {
            CalculateLeanMatrix();
            CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
            CVectorPad tailPos = TransformVec(m_sLeanMatrix.m_matrix, mi->m_positions[1]);

            if (m_fBrakePedal <= 0.0f && m_fGasPedal >= 0.0f) {
                CCoronas_RemoveCorona(reinterpret_cast<u32>(this) + 0xE, tailPos, TheCamera.LODDistMultiplier * 50.0f, 0.0f);
            } else {
                CVectorPad dirToCam(
                    m_matrix.pos.x - TheCamera.m_matrix.pos.x,
                    m_matrix.pos.y - TheCamera.m_matrix.pos.y,
                    m_matrix.pos.z - TheCamera.m_matrix.pos.z
                );
                f32 lenSq = dirToCam.x * dirToCam.x + dirToCam.y * dirToCam.y + dirToCam.z * dirToCam.z;
                CVectorPad dirNorm;
                if (lenSq <= 0.0f) {
                    dirNorm = CVectorPad(1.0f, dirToCam.y, dirToCam.z);
                } else {
                    f32 invLen = BikeInvSqrtF(lenSq);
                    dirNorm = CVectorPad(dirToCam.x * invLen, dirToCam.y * invLen, dirToCam.z * invLen);
                }

                if (dirNorm.x * m_matrix.up.x + dirNorm.y * m_matrix.up.y + dirNorm.z * m_matrix.up.z > 0.0f) {
                    if (m_fGasPedal >= 0.0f) {
                        CCoronas_RegisterCorona(reinterpret_cast<u32>(this) + 0xE, 0x78, 0, 0, 0xFF, tailPos,
                                     1.2f, TheCamera.LODDistMultiplier * 50.0f, 0, 0, 1, 0, 1, 0.0f, 0, 1.5f, NULL);
                        CVehicle_UpdateLightTextures(&tailPos, &m_sLeanMatrix.m_matrix.at, &m_sLeanMatrix.m_matrix.right,
                                     &m_sLeanMatrix.m_matrix.up, pHandling->m_nRearLights + 8, 0, 0, 0);
                    }
                } else {
                    CCoronas_RemoveCorona(reinterpret_cast<u32>(this) + 0xE, tailPos, TheCamera_LODDistMultiplier * 50.0f, 0.0f);
                }
            }
        }
    }

    // Wheel sparks & dirt particles
    f32 fwdSpeed = (m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                    m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                    m_vecFrictionMoveSpeed.z * m_matrix.up.z) * 179.99986f;
    s32 bForceDirt = (BikeAbsF(fwdSpeed) < 90.0f) ? 1 : 0;

    for (s32 i = 0; i < 2; i++) {
        s32 suspIdx = (i == 1) ? 2 : 0;
        u8 surf = m_aWheelColPoints[suspIdx].m_nSurfaceTypeB;
        bool bDirtSurf = (surf == 2 || surf == 4 || surf == 0x12 || surf == 0x21);

        if (m_anWheelStatus[i] == 1 && m_afWheelSuspHeightsPrev[suspIdx] < 1.0f &&
            (fBikeSpeedSqScratch = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                          m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                          m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z) > 0.01f &&
            !bDirtSurf) {
            f32 dotN = m_aWheelColPoints[suspIdx].m_vecNormal.x * m_vecFrictionMoveSpeed.x +
                       m_aWheelColPoints[suspIdx].m_vecNormal.y * m_vecFrictionMoveSpeed.y +
                       m_aWheelColPoints[suspIdx].m_vecNormal.z * m_vecFrictionMoveSpeed.z;
            CVectorPad sparkVel(
                (m_vecFrictionMoveSpeed.x - dotN * m_aWheelColPoints[suspIdx].m_vecNormal.x) * 0.25f,
                (m_vecFrictionMoveSpeed.y - dotN * m_aWheelColPoints[suspIdx].m_vecNormal.y) * 0.25f,
                (m_vecFrictionMoveSpeed.z - dotN * m_aWheelColPoints[suspIdx].m_vecNormal.z) * 0.25f
            );
            CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[suspIdx].m_vecPosition, &sparkVel, 0, 0, 0, 0, 0);
            if (fBikeSpeedSqScratch > 0.04f) {
                CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[suspIdx].m_vecPosition, &sparkVel, 0, 0, 0, 0, 0);
            }
            if (fBikeSpeedSqScratch > 0.16f) {
                CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[suspIdx].m_vecPosition, &sparkVel, 0, 0, 0, 0, 0);
                CParticle_AddParticle(0.0f, 1, &m_aWheelColPoints[suspIdx].m_vecPosition, &sparkVel, 0, 0, 0, 0, 0);
            }
        } else if (m_afWheelSuspHeightsPrev[suspIdx] < 1.0f &&
                   (fwdSpeed > 0.2f || m_anWheelState[i] == 1) && bDirtSurf) {
            AddWheelDirtAndWater(&m_aWheelColPoints[suspIdx], bForceDirt);
        }
    }

    AddDamagedVehicleParticles();
    CVehicle_UpdateVisualDamage(this, 1);

    // Wheel rotation updates
    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CColModel* colModel = mi->base.GetColModel();
    CColLine* colLines = colModel->GetLines();

    f32 sinSteer = GameSin(m_fSteerAngle);
    f32 cosSteer = GameCos(m_fSteerAngle);
    CVectorPad frontWheelRight(
        m_matrix.right.x * -sinSteer + m_matrix.up.x * cosSteer,
        m_matrix.right.y * -sinSteer + m_matrix.up.y * cosSteer,
        m_matrix.right.z * -sinSteer + m_matrix.up.z * cosSteer
    );
    CVectorPad rearWheelRight = m_matrix.up;

    if (m_afWheelTimer[0] > 0.0f || m_afWheelTimer[1] > 0.0f) {
        f32 minSusp = (m_afWheelSuspHeightsPrev[1] < m_afWheelSuspHeightsPrev[0])
                          ? m_afWheelSuspHeightsPrev[1] : m_afWheelSuspHeightsPrev[0];
        f32 cy = (colLines[0].m_vecStart.y + colLines[1].m_vecStart.y) * 0.5f;
        f32 cz = (colLines[0].m_vecStart.z - minSusp * m_afSuspensionSpringLength[0]) - mi->m_wheelScale * 0.5f;
        CVectorPad turn(m_vecTurnSpeed.x + m_vecTurnFriction.x, m_vecTurnSpeed.y + m_vecTurnFriction.y, m_vecTurnSpeed.z + m_vecTurnFriction.z);
        CVectorPad ptVel(
            (turn.y * cz - turn.z * cy) + m_vecFrictionMoveSpeed.x + m_vecMoveFriction.x,
            (-turn.x * cz) + m_vecFrictionMoveSpeed.y + m_vecMoveFriction.y,
            (turn.x * cy) + m_vecFrictionMoveSpeed.z + m_vecMoveFriction.z
        );
        m_afWheelSpeed[0] = CVehicle_ProcessWheelRotation(mi->m_wheelScale * 0.5f, 0, &frontWheelRight.x, &ptVel.x);
        m_afWheelRotation[0] += m_afWheelSpeed[0];
    }

    if (m_afWheelTimer[2] > 0.0f || m_afWheelTimer[3] > 0.0f) {
        f32 minSusp = (m_afWheelSuspHeightsPrev[3] < m_afWheelSuspHeightsPrev[2])
                          ? m_afWheelSuspHeightsPrev[3] : m_afWheelSuspHeightsPrev[2];
        f32 cy = (colLines[2].m_vecStart.y + colLines[3].m_vecStart.y) * 0.5f;
        f32 cz = (colLines[2].m_vecStart.z - minSusp * m_afSuspensionSpringLength[2]) - mi->m_wheelScale * 0.5f;
        CVectorPad turn(m_vecTurnSpeed.x + m_vecTurnFriction.x, m_vecTurnSpeed.y + m_vecTurnFriction.y, m_vecTurnSpeed.z + m_vecTurnFriction.z);
        CVectorPad ptVel(
            (turn.y * cz - turn.z * cy) + m_vecFrictionMoveSpeed.x + m_vecMoveFriction.x,
            (-turn.x * cz) + m_vecFrictionMoveSpeed.y + m_vecMoveFriction.y,
            (turn.x * cy) + m_vecFrictionMoveSpeed.z + m_vecMoveFriction.z
        );
        m_afWheelSpeed[1] = CVehicle_ProcessWheelRotation(mi->m_wheelScale * 0.5f, m_anWheelState[1], &rearWheelRight.x, &ptVel.x);
        m_afWheelRotation[1] += m_afWheelSpeed[1];
    }

    // Visual component hierarchy updates
    CMatrixAttached compMat;
    CMatrixAttached forkMat;
    forkMat = m_sLeanMatrix.m_matrix;

    // Front forks (node 2)
    CMatrixAttached forkRot;
    if (m_aBikeNodes[2] != NULL) {
        compMat.Attach(&reinterpret_cast<RwFrame*>(m_aBikeNodes[2])->modelling);
        CVectorPad origPos = compMat.pos;
        forkRot.SetUnity();

        f32 s = GameSin(mi->m_bikeSteerAngle * 0.017453294f);
        f32 c = -GameCos(mi->m_bikeSteerAngle * 0.017453294f);
        f32 lenSq = s * s + c * c;
        CVectorPad axis;
        if (lenSq <= 0.0f) {
            axis = CVectorPad(1.0f, s, c);
        } else {
            f32 invLen = BikeInvSqrtF(lenSq);
            axis = CVectorPad(0.0f, s * invLen, c * invLen);
        }
        f32 quat[4];
        Quaternion_SetFromAxisAngle(quat, &axis, -m_fWheelAngle);
        Quaternion_ToMatrix(quat, &forkRot);

        CMatrixAttached unityMat;
        unityMat.SetUnity();
        compMat = MultiplyMatrices(forkRot, unityMat);
        compMat.Translate(origPos);
        compMat.UpdateRW();
        forkMat = compMat;
    }

    // Handlebars (node 7)
    if (m_aBikeNodes[7] != NULL) {
        compMat.Attach(&reinterpret_cast<RwFrame*>(m_aBikeNodes[7])->modelling);
        CVectorPad origPos = compMat.pos;
        if (m_nEntityStatus == 4 || m_nEntityStatus == 5) {
            CMatrixAttached unityMat;
            unityMat.SetUnity();
            compMat = MultiplyMatrices(forkRot, unityMat);
            compMat.Translate(origPos);
        } else {
            compMat.SetUnity();
            compMat.pos = origPos;
        }
        compMat.UpdateRW();
    }

    // Rear forks / swingarm (node 3)
    CVectorPad rearWheelPos;
    if (m_aBikeNodes[3] != NULL) {
        f32 ratio = BikeClampF((m_afWheelPosition[1] - m_afWheelBasePosition[1]) / m_fRearForkLength, -1.0f, 1.0f);
        f32 swingAngle = Asin(ratio);
        compMat.Attach(&reinterpret_cast<RwFrame*>(m_aBikeNodes[3])->modelling);
        CVectorPad origPos = compMat.pos;
        compMat.SetRotate(-swingAngle, 0.0f, 0.0f);
        compMat.pos = origPos;
        compMat.UpdateRW();
    }

    // Front wheel (node 4)
    {
        compMat.Attach(&reinterpret_cast<RwFrame*>(m_aBikeNodes[4])->modelling);
        CVectorPad origPos = compMat.pos;
        rearWheelPos.z = m_afWheelPosition[0] - m_fFrontForkZ;
        rearWheelPos.y = ((colLines[0].m_vecStart.y + colLines[1].m_vecStart.y) * 0.5f - m_fFrontForkY) -
                         (m_afWheelPosition[0] - m_afWheelBasePosition[0]) * m_fFrontForkSlope;
        if (m_anWheelStatus[0] == 1) {
            compMat.SetRotate(m_afWheelRotation[0], 0.0f, GameSin(m_afWheelRotation[0]) * 0.05f);
        } else {
            compMat.SetRotateX(m_afWheelRotation[0]);
        }
        if (fWheelMatrixTiltScale != 1.0f) {
            compMat.right.y *= fWheelMatrixTiltScale;
            compMat.right.z *= fWheelMatrixTiltScale;
            compMat.up.y *= fWheelMatrixTiltScale;
            compMat.up.z *= fWheelMatrixTiltScale;
            compMat.at.y *= fWheelMatrixTiltScale;
            compMat.at.z *= fWheelMatrixTiltScale;
        }
        compMat.Translate(origPos.x, rearWheelPos.y, rearWheelPos.z);
        compMat.UpdateRW();
    }

    // Mudguard (node 6)
    {
        RwFrame* mudNode = reinterpret_cast<RwFrame*>(m_aBikeNodes[6]);
        compMat.Detach();
        compMat.SetUnity();
        if (m_nModelIndex == 0xD4) {
            compMat.right = CVectorPad(0.0f, -1.0f, 0.0f);
            compMat.up = CVectorPad(0.0f, 0.0f, 1.0f);
            compMat.at = CVectorPad(-1.0f, 0.0f, 0.0f);
        }
        compMat.pos = CVectorPad(0.0f, rearWheelPos.y, rearWheelPos.z);
        CMatrix* mudMat = &mudNode->modelling;
        if (mudMat != NULL) {
            compMat.CopyToMatrix(mudMat);
            mudMat->pos.x = 0.0f;
            mudMat->pos.y = rearWheelPos.y;
            mudMat->pos.z = rearWheelPos.z;
        }
    }

    // Rear wheel (node 5)
    {
        compMat.Attach(&reinterpret_cast<RwFrame*>(m_aBikeNodes[5])->modelling);
        CVectorPad origPos = compMat.pos;
        if (m_anWheelStatus[1] == 1) {
            compMat.SetRotate(m_afWheelRotation[1], 0.0f, GameSin(m_afWheelRotation[1]) * 0.07f);
        } else {
            compMat.SetRotateX(m_afWheelRotation[1]);
        }
        if (fWheelMatrixTiltScale != 1.0f) {
            compMat.right.y *= fWheelMatrixTiltScale;
            compMat.right.z *= fWheelMatrixTiltScale;
            compMat.up.y *= fWheelMatrixTiltScale;
            compMat.up.z *= fWheelMatrixTiltScale;
            compMat.at.y *= fWheelMatrixTiltScale;
            compMat.at.z *= fWheelMatrixTiltScale;
        }
        compMat.Translate(origPos);
        compMat.UpdateRW();
    }

    // Kickstand / chassis node (node 1)
    if (m_aBikeNodes[1] != NULL) {
        compMat.Attach(&reinterpret_cast<RwFrame*>(m_aBikeNodes[1])->modelling);
        CVectorPad origPos = compMat.pos;
        origPos.z = colModel->m_boundBox.m_vecMin.z * (1.0f - GameCos(m_fLeanLRAngle)) * 0.9f;
        compMat.SetRotateX(BikeAbsF(m_fLeanLRAngle) * -0.05f);
        compMat.RotateY(m_fLeanLRAngle);
        compMat.Translate(origPos);
        compMat.UpdateRW();
    }

    // Exhaust fumes
    if ((m_nFlags260 & 0x100000000000ULL) != 0 && (pHandling->m_nModelFlags & 0x1000) == 0) {
        f32 exhSpeed = (m_vecFrictionMoveSpeed.x * m_matrix.up.x +
                        m_vecFrictionMoveSpeed.y * m_matrix.up.y +
                        m_vecFrictionMoveSpeed.z * m_matrix.up.z) * 179.99986f;
        if (exhSpeed < 130.0f) {
            CVehicleModelInfo* exhMi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
            CVectorPad exhOffset = exhMi->m_positions[6];
            if (exhOffset.x != 0.0f || exhOffset.y != 0.0f || exhOffset.z != 0.0f) {
                CVectorPad exhVel(0.0f, 0.0f, 0.0f);
                if (exhSpeed < 10.0f) {
                    f32 s = -GameSin(m_fSteerAngle);
                    f32 c = GameCos(m_fSteerAngle);
                    CVectorPad steerFwd(
                        m_matrix.right.x * s + m_matrix.up.x * c,
                        m_matrix.right.y * s + m_matrix.up.y * c,
                        m_matrix.right.z * s + m_matrix.up.z * c
                    );
                    f32 mag = RandFloat01() * 0.03f - 0.06f;
                    exhVel.x = steerFwd.x * mag;
                    exhVel.y = steerFwd.y * mag;
                } else {
                    exhVel.x = m_vecFrictionMoveSpeed.x;
                    exhVel.y = m_vecFrictionMoveSpeed.y;
                }

                CVectorPad exhPos1 = TransformVec(m_matrix, exhOffset);
                CVectorPad exhPos2;
                bool bDoubleExhaust = (pHandling->m_nModelFlags & 0x2000) != 0;
                if (bDoubleExhaust) {
                    CVectorPad exhOffset2(-exhOffset.x, exhOffset.y, exhOffset.z);
                    exhPos2 = TransformVec(m_matrix, exhOffset2);
                }

                if ((m_fGasPedal + 1.1f) * (RandFloat01() * 2.0f + 1.0f) > fExhaustParticleThreshold) {
                    CParticle_AddParticle(0.0f, 0x41, &exhPos1, &exhVel, 0, 0, 0, 0, 0);
                    if (bDoubleExhaust) {
                        CParticle_AddParticle(0.0f, 0x41, &exhPos2, &exhVel, 0, 0, 0, 0, 0);
                    }
                }
            }
        }
    }

    // Police bike sirens (model 0xBF)
    if (m_nModelIndex == 0xBF && (m_nFlags268 & 0x200000ULL) != 0) {
        CVectorPad lightOffsets[5];
        lightOffsets[0] = CVectorPad(-0.237f, 0.423f, 0.0f);
        lightOffsets[1] = CVectorPad(0.234f, 0.423f, 0.0f);
        lightOffsets[2] = CVectorPad(0.31f, -1.043f, 0.954f);
        lightOffsets[3] = CVectorPad(-0.275f, -1.386f, 0.2f);
        lightOffsets[4] = CVectorPad(0.268f, -1.386f, 0.2f);

        u32 red, green, blue;
        if ((CTimer::GetTimeInMilliseconds() & 0x3FF) < 0x200) {
            red = 0x2A;
            blue = 0;
        } else {
            blue = 0x2A;
            red = 0;
        }
        green = 0;

        u32 t = CTimer::GetTimeInMilliseconds() & 0x1FF;
        if (t < 100) {
            red = static_cast<u32>(static_cast<s32>(static_cast<f32>(red) * 0.01f * static_cast<f32>(t)) & 0xFF);
            green = static_cast<u32>(static_cast<s32>(static_cast<f32>(t) * 0.0f) & 0xFF);
            blue = static_cast<u32>(static_cast<s32>(static_cast<f32>(blue) * 0.01f * static_cast<f32>(t)) & 0xFF);
        } else if (t > 0x19C) {
            u32 rem = 0x200 - t;
            red = static_cast<u32>(static_cast<s32>(static_cast<f32>(red) * 0.01f * static_cast<f32>(rem)) & 0xFF);
            green = static_cast<u32>(static_cast<s32>(static_cast<f32>(rem) * 0.0f) & 0xFF);
            blue = static_cast<u32>(static_cast<s32>(static_cast<f32>(blue) * 0.01f * static_cast<f32>(rem)) & 0xFF);
        }

        CVectorPad plPos(
            m_matrix.pos.x + m_matrix.at.x * 2.0f,
            m_matrix.pos.y + m_matrix.at.y * 2.0f,
            m_matrix.pos.z + m_matrix.at.z * 2.0f
        );
        CVectorPad zeroDir(0.0f, 0.0f, 0.0f);
        CPointLights_AddLight(12.0f, static_cast<f32>(red) * 0.02f, static_cast<f32>(green) * 0.02f, static_cast<f32>(blue) * 0.02f, 0, &plPos, &zeroDir, 0, 1);

        for (u32 i = 0; i < 5; i++) {
            if (i < 2) {
                CMatrix forkWorld = MultiplyMatrices(m_sLeanMatrix.m_matrix, forkMat);
                lightOffsets[i] = TransformVec(forkWorld, lightOffsets[i]);
            } else {
                lightOffsets[i] = TransformVec(m_sLeanMatrix.m_matrix, lightOffsets[i]);
            }

            u32 phase = (CTimer::GetTimeInMilliseconds() + i * 0x40) >> 8 & 3;
            u32 id = reinterpret_cast<u32>(this) + 0x15 + i;
            if (phase == 0) {
                u8 flareType = (i == 1) ? 2 : 0;
                CCoronas_RegisterCorona(id, 0xFF, 0, 0, 0xFF, lightOffsets[i],
                             0.4f, 50.0f, 0, flareType, 0, 0, 0, 0.0f, 0, 1.5f, NULL);
            } else if (phase == 2) {
                CCoronas_RegisterCorona(id, 0, 0, 0xFF, 0xFF, lightOffsets[i],
                             0.4f, 50.0f, 0, 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL);
            } else {
                CCoronas_RemoveCorona(id, lightOffsets[i], 50.0f, 0.0f);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_0033f010);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CVehicle_ChooseVehicleColour(CBike* bike) __asm__("FUN_00343f30");

void CVehicle_ChooseVehicleColour(CBike* bike) {
    CVehicleModelInfo* modelInfo = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(bike->m_nModelIndex));
    bike->m_nSetPieceExtendedRangeTime = CTimer::GetTimeInMilliseconds() + 3000;
    modelInfo->SetVehicleColour(bike->m_aColIndices1, bike->m_aColIndices2);
    CEntity_Render(bike);
}
#else
extern "C" void FUN_00343f30(CBike* self) {
    void* mi = (self->m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[self->m_nModelIndex] : NULL;
    *(s32*)((u8*)self + 0x288) = m_snTimeInMilliseconds + 3000;
    FUN_00395190(mi, (u8*)self + 0x224, (u8*)self + 0x228);
    CEntity_Render(self);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CCollision_ProcessColModels(CBike* bike, CColModel* bikeColModel, CEntity* ent,
                                CColModel* entColModel, CColPoint* colPoints,
                                CColPoint* wheelColPoints, f32* wheelSuspHeights)
    __asm__("FUN_002b8ed0");
void BikeRegisterReference(CEntity* ent, CEntity** ref) __asm__("FUN_0036d480");

s32 CBike::ProcessEntityCollision(CEntity* ent, CColPoint* colPoints) {
    if (m_nEntityStatus != STATUS_SIMPLE) {
        m_bVehicleColProcessed = true;
    }
    if (!GetIsTouching(ent)) {
        return 0;
    }

    f32 prevRatios[4];
    for (s32 i = 0; i < 4; i++) {
        prevRatios[i] = m_afWheelSuspHeights[i];
    }

    s32 numWheelCollisions = 0;
    CColModel* selfColModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    CColModel* entColModel = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
    if (!m_bIsVehicleBeingShifted && !bSkipLineCol) {
        if (ent->IsPed()) {
            selfColModel->m_nNumLines = 0;
        } else if (m_nModelIndex == -0x3B6 && ent->IsVehicle()) {
            selfColModel->m_nNumLines = 0;
        }
    } else {
        selfColModel->m_nNumLines = 0;
    }

    s32 numCollisions = CCollision_ProcessColModels(
        this, selfColModel, ent, entColModel, colPoints,
        m_aWheelColPoints, m_afWheelSuspHeights);
    if (selfColModel->m_nNumLines == 0) {
        selfColModel->m_nNumLines = 4;
    } else {
        for (s32 i = 0; i < 4; i++) {
            if (m_afWheelSuspHeights[i] < 1.0f && m_afWheelSuspHeights[i] < prevRatios[i]) {
                numWheelCollisions++;
                if (ent->IsVehicle() || ent->IsObject()) {
                    m_aGroundPhysical[i] = static_cast<CPhysical*>(ent);
                    if (ent != NULL) {
                        BikeRegisterReference(ent, reinterpret_cast<CEntity**>(&m_aGroundPhysical[i]));
                    }
                    m_aWheelColPos[i].x = m_aWheelColPoints[i].m_vecPosition.x - ent->m_matrix.pos.x;
                    m_aWheelColPos[i].y = m_aWheelColPoints[i].m_vecPosition.y - ent->m_matrix.pos.y;
                    m_aWheelColPos[i].z = m_aWheelColPoints[i].m_vecPosition.z - ent->m_matrix.pos.z;
                }
                m_nSurfaceTouched = m_aWheelColPoints[i].m_nSurfaceTypeB;
                if (ent->IsBuilding()) {
                    m_pCurGroundEntity = ent;
                }
            }
        }
    }

    if (numCollisions > 0 || numWheelCollisions > 0) {
        AddCollisionRecord(ent);
        if (!ent->IsBuilding()) {
            static_cast<CPhysical*>(ent)->AddCollisionRecord(this);
        }
        if (numCollisions < 1) {
            return numCollisions;
        }
        if (ent->IsBuilding() ||
            (ent->IsObject() && static_cast<CPhysical*>(ent)->m_bInfiniteMass)) {
            m_bHasHitWall = true;
        }
    }
    return numCollisions;
}
#else
asm(".balign 8");
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00343fa8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CVehicle_SetHandbrake(CVehicle* self, s32 on) __asm__("FUN_003f3718");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
void CPlayerPed_KeepAreaAroundPlayerClear(CPed* ped) __asm__("FUN_00237c30");

void CBike::ProcessControlInputs(u8 pad) {
    f32 fwdSpeed = DotProduct(m_vecFrictionMoveSpeed, m_matrix.up);
    if (CPad::GetPad(pad)->GetExitVehicle() != 0) {
        CVehicle_SetHandbrake(this, 1);
    } else {
        CVehicle_SetHandbrake(this, CPad::GetPad(pad)->GetHandBrake() != 0);
    }

    s32 steerIn = CPad::GetPad(pad)->GetSteeringLeftRight();
    f32 steer = m_fSteerInput +
        (static_cast<f32>(-steerIn) * 0.0078125f - m_fSteerInput) *
        CTimer::GetTimeStep() * 0.2f;
    if (steer < -1.0f) steer = -1.0f;
    if (steer > 1.0f) steer = 1.0f;
    m_fSteerInput = steer;

    s32 leanIn = CPad::GetPad(pad)->GetSteeringUpDown();
    f32 lean = m_fLeanInput +
        (static_cast<f32>(-leanIn) * 0.0078125f - m_fLeanInput) *
        CTimer::GetTimeStep() * 0.2f;
    if (lean < -1.0f) lean = -1.0f;
    if (lean > 1.0f) lean = 1.0f;
    m_fLeanInput = lean;

    s32 accel = CPad::GetPad(pad)->GetAccelerate();
    s32 brake = CPad::GetPad(pad)->GetBrake();
    f32 pedal = static_cast<f32>(accel - brake) * 0.003921569f;
    if (((fwdSpeed < 0.0f) ? -fwdSpeed : fwdSpeed) < 0.01f) {
        if (static_cast<f32>(CPad::GetPad(pad)->GetAccelerate()) > 150.0f &&
            static_cast<f32>(CPad::GetPad(pad)->GetBrake()) > 150.0f) {
            m_fGasPedal = static_cast<f32>(CPad::GetPad(pad)->GetAccelerate()) * 0.003921569f;
            m_doingBurnout = 1;
            m_fBrakePedal = static_cast<f32>(CPad::GetPad(pad)->GetBrake()) * 0.003921569f;
        } else {
            m_fGasPedal = pedal;
            m_fBrakePedal = 0.0f;
        }
    } else if (fwdSpeed >= 0.0f) {
        if (pedal < 0.0f) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = -pedal;
        } else {
            m_fGasPedal = pedal;
            m_fBrakePedal = 0.0f;
        }
    } else {
        if (pedal >= 0.0f) {
            m_fGasPedal = 0.0f;
            m_fBrakePedal = pedal;
        } else {
            m_fGasPedal = pedal;
            m_fBrakePedal = 0.0f;
        }
    }

    f32 steerInput = m_fSteerInput;
    f32 absSteer = (steerInput < 0.0f) ? -steerInput : steerInput;
    D_006F2B1C = absSteer * steerInput;
    tHandlingData* handling = static_cast<tHandlingData*>(m_pHandlingData);
    m_fSteerAngle = D_006F2B1C * 0.017453294f * handling->m_fSteeringLock;

    if (m_bComedyControls) {
        if (((CTimer::GetTimeInMilliseconds() >> 10) & 0xF) < 12) {
            m_fGasPedal = 1.0f;
        }
        if ((((CTimer::GetTimeInMilliseconds() >> 10) + 6) & 0xF) < 12) {
            m_fBrakePedal = 0.0f;
        }
        CVehicle_SetHandbrake(this, 0);
        if ((CTimer::GetTimeInMilliseconds() & 0x800) == 0) {
            m_fSteerAngle -= 0.03f;
        } else {
            m_fSteerAngle += 0.08f;
        }
    }

    if (CPad::GetPad(0)->DisablePlayerControls != 0 ||
        CPad::GetPad(0)->bApplyBrakes != 0 ||
        m_bSuperBrake != 0) {
        m_fBrakePedal = 1.0f;
        CVehicle_SetHandbrake(this, 1);
        m_fGasPedal = 0.0f;
        CPlayerPed_KeepAreaAroundPlayerClear(FindPlayerPed());

        f32 vx = m_vecFrictionMoveSpeed.x;
        f32 vy = m_vecFrictionMoveSpeed.y;
        f32 vz = m_vecFrictionMoveSpeed.z;
        f32 speed = BikeSqrtF(vx * vx + vy * vy + vz * vz);
        if (speed > 0.28f) {
            f32 scale = 0.28f / speed;
            CVectorPad newSpeed;
            newSpeed.x = vx * scale;
            newSpeed.y = vy * scale;
            newSpeed.z = vz * scale;
            SetFrictionMoveSpeed(newSpeed);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00344360);
#endif

INCLUDE_ASM("asm/nonmatchings/bike", func_00344840);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike_ClearGroundPhysical(CBike* bike, CPhysical* entity) __asm__("func_00344AD0");

void CBike_ClearGroundPhysical(CBike* bike, CPhysical* entity) {
    for (s32 i = 0; i < 4; i++) {
        if (bike->m_aGroundPhysical[i] == entity) {
            bike->m_aGroundPhysical[i] = NULL;
        }
    }
}
#else
extern "C" void func_00344AD0(CBike* self, void* ent) {
    void** p = (void**)self->m_afUnk608;
    for (s32 i = 3; i >= 0; i--, p++) {
        if (*p == ent) {
            *p = NULL;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CMatrix_MultiplyFromParent(CMatrix* dst, const CMatrix* src, s32 op) __asm__("FUN_002c0988");

bool CBike::SetUpWheelColModel(CColModel* colModel) {
    RwFrame* chassis = reinterpret_cast<RwFrame*>(m_aBikeNodes[1]);
    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CColModel* vehColModel = mi->base.GetColModel();

    colModel->m_boundSphere = vehColModel->m_boundSphere;
    colModel->m_boundBox = vehColModel->m_boundBox;

    CMatrix mat;
    RwFrame* frame = reinterpret_cast<RwFrame*>(m_aBikeNodes[4]);
    mat = frame->modelling;
    for (RwFrame* parent = reinterpret_cast<RwFrame*>(frame->object.parent);
         parent != NULL; ) {
        CMatrix_MultiplyFromParent(&mat, &parent->modelling, 2);
        parent = reinterpret_cast<RwFrame*>(parent->object.parent);
        if (parent == chassis) {
            parent = NULL;
        }
    }
    CVectorPad pos;
    pos.x = mat.pos.x;
    pos.y = mat.pos.y;
    pos.z = mat.pos.z;
    colModel->m_pSpheres[0].Set(mi->m_wheelScale * 0.5f, pos, SURFACE_RUBBER, 0xD);

    frame = reinterpret_cast<RwFrame*>(m_aBikeNodes[5]);
    mat = frame->modelling;
    for (RwFrame* parent = reinterpret_cast<RwFrame*>(frame->object.parent);
         parent != NULL; ) {
        CMatrix_MultiplyFromParent(&mat, &parent->modelling, 2);
        parent = reinterpret_cast<RwFrame*>(parent->object.parent);
        if (parent == chassis) {
            parent = NULL;
        }
    }
    pos.x = mat.pos.x;
    pos.y = mat.pos.y;
    pos.z = mat.pos.z;
    colModel->m_pSpheres[1].Set(mi->m_wheelScale * 0.5f, pos, SURFACE_RUBBER, 0xF);
    colModel->m_nNumSpheres = 2;
    return true;
}

void CPhysical_ApplyMoveForce(f32 fx, f32 fy, f32 fz, CPhysical* self) __asm__("FUN_00347d20");
void CPhysical_ApplyTurnForce(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self) __asm__("FUN_00347e78");
void DMAudio_PlayOneShot(f32 volume, f32 unk, void* audioMgr, s32 audioEntity, u16 soundId) __asm__("FUN_002fa458");
void CCarCtrl_SwitchVehicleToRealPhysics(CVehicle* veh) __asm__("FUN_0043b558");
void CAutomobile_RemoveOccupant(CBike* bike, s32 weapon, s32 direction, CPed* ped, s32 getBackOn) __asm__("FUN_003f0a58");
f32 RandFloat01(void) __asm__("FUN_004080b8");

void CBike::BurstTyre(u8 wheel, bool applyForces) {
    if (m_bTyresDontBurst) {
        return;
    }

    switch (wheel) {
    case 0xD:
        wheel = 0;
        break;
    case 0xF:
        wheel = 1;
        break;
    }

    u8& status = m_anWheelStatus[wheel];
    if (status == 0) {
        status = 1;
        DMAudio_PlayOneShot(0.0f, 1.0f, D_00520D60, m_audioEntityId, 0xF);
        if (m_nEntityStatus == STATUS_SIMPLE) {
            m_nEntityStatus = STATUS_PHYSICS;
            CCarCtrl_SwitchVehicleToRealPhysics(this);
        }
        if (applyForces) {
            f32 r = RandFloat01();
            f32 range = D_004887AC;
            f32 mag = (-range + (range - (-range)) * r) * m_fMass;
            CPhysical_ApplyMoveForce(mag * m_matrix.right.x, mag * m_matrix.right.y,
                                     mag * m_matrix.right.z, this);
            r = RandFloat01();
            range = D_004887AC;
            mag = (-range + (range - (-range)) * r) * m_fTurnMass;
            CPhysical_ApplyTurnForce(mag * m_matrix.right.x, mag * m_matrix.right.y,
                                     mag * m_matrix.right.z,
                                     m_matrix.up.x, m_matrix.up.y, m_matrix.up.z, this);
        }
    }

    CPed* driver = static_cast<CPed*>(m_pDriver);
    if (driver == NULL) {
        return;
    }
    if (wheel == 0xD) {
        if (m_afWheelSuspHeightsPrev[0] >= 1.0f && m_afWheelSuspHeightsPrev[1] >= 1.0f) {
            return;
        }
    } else {
        if (wheel != 0xE) {
            return;
        }
        if (m_afWheelSuspHeightsPrev[2] >= 1.0f && m_afWheelSuspHeightsPrev[3] >= 1.0f) {
            return;
        }
    }

    f32 vx = m_vecFrictionMoveSpeed.x;
    f32 vy = m_vecFrictionMoveSpeed.y;
    f32 vz = m_vecFrictionMoveSpeed.z;
    f32 speed = BikeSqrtF(vx * vx + vy * vy + vz * vz);
    if (speed > D_004887B0 && (m_nEntityStatus != 0 || speed > D_004887B4)) {
        if (wheel == 0xD) {
            CAutomobile_RemoveOccupant(this, 0x2A, 0, driver, 0);
            if (GetPassenger(0) != NULL) {
                CAutomobile_RemoveOccupant(this, 0x2A, 0, GetPassenger(0), 0);
            }
        } else {
            f32 scale = 2.0f * D_004887AC * m_fTurnMass;
            CPhysical_ApplyTurnForce(scale * m_matrix.right.x, scale * m_matrix.right.y,
                                     scale * m_matrix.right.z,
                                     m_matrix.up.x, m_matrix.up.y, m_matrix.up.z, this);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00344af8);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00344d28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike_NoOp(void) __asm__("FUN_00345078");

void CBike_NoOp(void) {
}
#else
extern "C" void FUN_00345078(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike_Fix(CBike* self) __asm__("FUN_00345080");

void CBike_Fix(CBike* self) {
    self->m_anWheelStatus[1] = 0;
    self->m_anWheelStatus[0] = 0;
    self->m_nFlags260 &= ~0x0200000000000000ULL;
    self->BikeFlags64() &= ~0x0000000800000000ULL;
}
#else
extern "C" void FUN_00345080(CBike* self) {
    self->m_anWheelStatus[1] = 0;
    self->m_anWheelStatus[0] = 0;
    self->m_nFlags260 &= ~0x0200000000000000ULL;
    *(u64*)((u8*)self + 0x588) &= ~0x0000000800000000ULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CPed_Say(CPed* ped, s32 sound) __asm__("FUN_00174a90");
u32 GetRandomNumber(void) __asm__("FUN_00408058");

void CBike::PlayCarHorn(void) {
    bool alarmActive = false;
    if (m_nAlarmState != 0 && m_nAlarmState != 0xFFFF) {
        alarmActive = (m_nEntityStatus != STATUS_WRECKED);
    }
    if (alarmActive || m_nCarHornTimer != 0) {
        return;
    }

    if (m_nCarHornDelay != 0) {
        m_nCarHornDelay--;
        return;
    }

    m_nCarHornDelay = static_cast<u8>((GetRandomNumber() & 0x7F) + 0x96);
    u8 pattern = m_nCarHornDelay & 7;
    if (pattern > 1) {
        CPed* driver = static_cast<CPed*>(m_pDriver);
        if (pattern > 3) {
            if (driver == NULL) {
                return;
            }
            CPed_Say(driver, 0x91);
            return;
        }
        if (driver != NULL) {
            CPed_Say(driver, 0x91);
        }
    }
    m_nCarHornTimer = 0x2D;
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_003450d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike_PlayHornIfNecessary(CBike* self) __asm__("FUN_003451a8");

void CBike_PlayHornIfNecessary(CBike* self) {
    const u64 flags = *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(self) + 0x218);
    if ((flags & (1ULL << 17)) || (flags & (1ULL << 16))) {
        u8* vtable = *reinterpret_cast<u8**>(reinterpret_cast<u8*>(self) + 0x5C);
        typedef void (*HornFn)(CBike*);
        HornFn fn = *reinterpret_cast<HornFn*>(vtable + 200);
        fn(self);
    }
}
#else
extern "C" void FUN_003451a8(CBike* self) {
    if (((u32)(*(u64*)((u8*)self + 0x218) >> 17) & 1) || ((u32)(*(u64*)((u8*)self + 0x218) >> 16) & 1)) {
        typedef void (*Fn)(CBike*);
        Fn fn = *(Fn*)(*(u8**)((u8*)self + 0x5C) + 200);
        fn(self);
    }
}
#endif

INCLUDE_ASM("asm/nonmatchings/bike", func_003451F8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::CalculateLeanMatrix(void) {
    if (m_bLeanMatrixClean != 0) {
        return;
    }

    CMatrix leanRot;
    leanRot.SetRotateX(-0.05f * BikeAbsF(m_fLeanLRAngle));
    leanRot.RotateY(m_fLeanLRAngle);

    m_sLeanMatrix.m_matrix = m_matrix;
    m_sLeanMatrix.UpdateRW();
    m_sLeanMatrix.m_matrix = MultiplyMatrices(m_sLeanMatrix.m_matrix, leanRot);
    m_sLeanMatrix.UpdateRW();

    CVehicleModelInfo* mi = reinterpret_cast<CVehicleModelInfo*>(
        CModelInfo::ms_modelInfoPtrs[m_nModelIndex]);
    CColModel* colModel = mi->base.GetColModel();
    f32 offset = (1.0f - GameCos(m_fLeanLRAngle)) * colModel->m_boundBox.m_vecMin.z;
    m_bLeanMatrixClean = 1;
    m_sLeanMatrix.m_matrix.pos.x += offset * m_matrix.at.x;
    m_sLeanMatrix.m_matrix.pos.y += offset * m_matrix.at.y;
    m_sLeanMatrix.m_matrix.pos.z += offset * m_matrix.at.z;
}

bool CBike::IsRoomForPedToLeaveCar(s32 component, CVectorPad* doorOffset) {
    const s32 BACK_SEAT_POSITION = 5;

    CVehicleModelInfo* mi =
        reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(m_nModelIndex));
    CVectorPad seatPos = mi->GetFrontSeatPosn();
    if (component == CAR_DOOR_RR || component == CAR_DOOR_LR) {
        seatPos = mi->m_positions[BACK_SEAT_POSITION];
    }
    if (component == CAR_DOOR_LF || component == CAR_DOOR_LR) {
        seatPos.x = -seatPos.x;
    }

    CVectorPad seatWorld = TransformVec(m_matrix, seatPos);
    CVectorPad doorPos = seatWorld;
    CPed_GetPositionToOpenCarDoor(&doorPos, this, component, 0);

    CVectorPad target = doorPos;
    if (doorOffset != NULL) {
        CVectorPad off = *doorOffset;
        if (component == CAR_DOOR_RF || component == CAR_DOOR_RR) {
            off.x = -off.x;
        }
        target += BikeMul3x3(m_matrix, off);
    }

    if (m_matrix.at.z < 0.0f) {
        seatWorld.z += 0.5f;
        target.z += 0.5f;
    }

    CVectorPad diff = target - seatWorld;
    target.z += 0.5f;
    f32 length = BikeSqrtF(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    CVectorPad rayEnd = seatWorld + diff * ((length + 0.6f) / length);
    if (CWorld_GetIsLineOfSightClear(&seatWorld, &rayEnd, 1, 0, 0, 1, 0, 0) == 0) {
        return false;
    }
    if (CWorld_TestSphereAgainstWorld(0.6f, &target, this, 1, 1, 0, 1, 0, 0) != 0) {
        return false;
    }

    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    f32 roofZ = 0.0f;
    if (CWorld_ProcessVerticalLine(1000.0f, &target, &colPoint, &hitEntity, 1, 0, 0, 1, 0) != 0) {
        roofZ = colPoint.m_vecPosition.z;
        if (target.z < roofZ && roofZ < target.z + 0.6f) {
            return false;
        }
    }

    f32 groundZ;
    if (!m_bIsInWater) {
        if (CWorld_ProcessVerticalLine(-1000.0f, &target, &colPoint, &hitEntity, 1, 0, 0, 1, 0) == 0) {
            return false;
        }
        groundZ = colPoint.m_vecPosition.z;
    } else {
        CWaterLevel_GetWaterLevel(target.x, target.y, target.z, &groundZ, 0, &hitEntity);
    }
    if (roofZ != 0.0f && groundZ > roofZ) {
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00345200);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00345828);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
typedef void (*PedAnimFinishCallback)(void);
void CAnimBlendAssociation_SetFinishCallback(void* assoc, PedAnimFinishCallback callback, CPed* ped)
    __asm__("FUN_0018ece8");

void CBike::PedAnimAlignCB(CPed* ped, s32 door) {
    const u64 BIKE_FLAG_BEING_PICKED_UP = 0x0000000100000000ULL;
    const s32 PED_STATE_DRIVING = 0x37;
    const s32 PEDTYPE_COP = 6;
    const s32 VEHICLE_TYPE_BIKE = 6;
    const s32 ANIM_BIKE_KICK = 0xC4;
    const s32 ANIM_PICKUP_LHS = 0x72;
    const s32 ANIM_PULLUP_LHS = 0x74;
    const s32 ANIM_PICKUP_RHS = 0x73;
    const s32 ANIM_PULLUP_RHS = 0x75;
    const s32 ANIM_BIKE_ELBOW_LHS = 0x76;
    const s32 ANIM_BIKE_ELBOW_RHS = 0x77;

    CPed* targetPed = NULL;
    if (m_nEntityStatus == STATUS_ABANDONED) {
        if (ped->m_vehDoor == CAR_WINDSCREEN) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 assoc = FUN_00225148(6.0f, gAnimManager, ped->m_pRwObject,
                                     m_nBikeAnimType, ANIM_BIKE_KICK);
            CPed_SetVehicleAnim(ped, assoc);
        } else {
            f32 rightZ = m_matrix.right.z;
            if (rightZ < 0.5f && rightZ > -0.5f && m_matrix.at.z > 0.0f) {
                s32 isLeft = (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) ? 1 : 0;
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                s32 anim = GetBikeEntryAnimId(this, isLeft);
                s32 assoc = FUN_00224fd0(gAnimManager, ped->m_pRwObject,
                                         m_nBikeAnimType, anim);
                CPed_SetVehicleAnim(ped, assoc);
            } else {
                s32 anim;
                if (door == DOOR_FRONT_LEFT || door == DOOR_REAR_LEFT) {
                    anim = (rightZ > 0.0f) ? ANIM_PICKUP_LHS : ANIM_PULLUP_LHS;
                } else {
                    anim = (rightZ < 0.0f) ? ANIM_PICKUP_RHS : ANIM_PULLUP_RHS;
                }
                if (gAnimManager == NULL) {
                    CAnimManager_Alloc();
                }
                s32 assoc = FUN_00224fd0(gAnimManager, ped->m_pRwObject, 0, anim);
                CPed_SetVehicleAnim(ped, assoc);
                CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnPullOutTaskComplete, ped);
                return;
            }
        }
        CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
        BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
        return;
    }

    if (ped->m_vehDoor == CAR_WINDSCREEN) {
        CPed* driver = static_cast<CPed*>(m_pDriver);
        if (driver == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 assoc = FUN_00225148(6.0f, gAnimManager, ped->m_pRwObject,
                                     m_nBikeAnimType, ANIM_BIKE_KICK);
            CPed_SetVehicleAnim(ped, assoc);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
            BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
            return;
        }
        if (driver->m_nPedState != PED_STATE_DRIVING || driver->bDontDragMeOutCar) {
            QuitEnteringCar(ped);
            BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
            return;
        }
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        s32 assoc = FUN_00225148(6.0f, gAnimManager, ped->m_pRwObject,
                                 m_nBikeAnimType, ANIM_BIKE_KICK);
        CPed_SetVehicleAnim(ped, assoc);
        CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
        targetPed = driver;
    } else if (door == DOOR_FRONT_LEFT || door == DOOR_FRONT_RIGHT) {
        CPed* driver = static_cast<CPed*>(m_pDriver);
        if (driver == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 anim = GetBikeEntryAnimId(this, door == DOOR_FRONT_LEFT ? 1 : 0);
            s32 assoc = FUN_00224fd0(gAnimManager, ped->m_pRwObject,
                                     m_nBikeAnimType, anim);
            CPed_SetVehicleAnim(ped, assoc);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
            BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
            return;
        }
        f32 speed = BikeSqrtF(m_vecFrictionMoveSpeed.MagnitudeSqr());
        if (speed > 0.2f) {
            QuitEnteringCar(ped);
            CPed_SetFall(ped, 1000,
                         (ped->m_vehDoor == CAR_DOOR_LF || ped->m_vehDoor == CAR_DOOR_LR) ? 0x1F : 0x1D, 0);
            return;
        }
        if (driver->m_nPedState != PED_STATE_DRIVING || driver->bDontDragMeOutCar) {
            QuitEnteringCar(ped);
            BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
            return;
        }
        if (gAnimManager == NULL) {
            CAnimManager_Alloc();
        }
        s32 anim = (door == DOOR_FRONT_LEFT) ? ANIM_BIKE_ELBOW_LHS : ANIM_BIKE_ELBOW_RHS;
        s32 assoc = FUN_00224fd0(gAnimManager, ped->m_pRwObject, 0, anim);
        CPed_SetVehicleAnim(ped, assoc);
        CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnJackCarTaskComplete, ped);
        targetPed = driver;
        m_nGettingInFlags = -1;
    } else {
        CPed* passenger = GetPassenger(0);
        if (passenger == NULL) {
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 anim = GetBikeEntryAnimId(this, (door == DOOR_REAR_LEFT) ? 1 : 0);
            s32 assoc = FUN_00224fd0(gAnimManager, ped->m_pRwObject,
                                     m_nBikeAnimType, anim);
            CPed_SetVehicleAnim(ped, assoc);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
        } else {
            f32 speed = BikeSqrtF(m_vecFrictionMoveSpeed.MagnitudeSqr());
            if (speed > 0.2f) {
                QuitEnteringCar(ped);
                CPed_SetFall(ped, 1000,
                             (ped->m_vehDoor == CAR_DOOR_LF || ped->m_vehDoor == CAR_DOOR_LR) ? 0x1F : 0x1D, 0);
                return;
            }
            if (passenger->m_nPedState != PED_STATE_DRIVING || passenger->bDontDragMeOutCar) {
                QuitEnteringCar(ped);
                BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
                return;
            }
            if (gAnimManager == NULL) {
                CAnimManager_Alloc();
            }
            s32 anim = (door == DOOR_REAR_LEFT) ? ANIM_BIKE_ELBOW_LHS : ANIM_BIKE_ELBOW_RHS;
            s32 assoc = FUN_00224fd0(gAnimManager, ped->m_pRwObject, 0, anim);
            CPed_SetVehicleAnim(ped, assoc);
            CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnJackCarTaskComplete, ped);
            targetPed = passenger;
            m_nGettingInFlags = -1;
        }
    }

    BikeFlags64() |= BIKE_FLAG_BEING_PICKED_UP;
    if (targetPed != NULL) {
        SetBeingDraggedFromCar(targetPed, this, ped->m_vehDoor, 0);
        if (CPed_IsGangMember(targetPed) != 0) {
            NotifyTargetPedJacked(targetPed, ped);
        }
        if (ped->m_nPedType == PEDTYPE_COP && targetPed == FindPlayerPed() &&
            m_vehType == VEHICLE_TYPE_BIKE) {
            ped->m_nUnk91C = 1;
        }
        if (targetPed == static_cast<CPed*>(m_pDriver) && GetPassenger(0) != NULL) {
            SetBeingDraggedFromCar(GetPassenger(0), this, CAR_DOOR_LR, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00345e08);
#endif

extern "C" s32 GetBikeEntryAnimId(CBike* self, s32 bRear) __asm__("FUN_00346898");

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CBike::AddJumpOnAnimation(CPed* ped) {
    u16 vehDoor = ped->m_vehDoor;
    if (vehDoor == CAR_DOOR_LF || vehDoor == CAR_DOOR_LR) {
        void* animGroup = gAnimManager;
        if (animGroup == NULL) {
            CAnimManager_Alloc();
            animGroup = gAnimManager;
        }
        s32 anim = GetBikeEntryAnimId(this, 1);
        s32 assoc = FUN_00224fd0(animGroup, ped->m_pRwObject, m_nBikeAnimType, anim);
        CPed_SetVehicleAnim(ped, assoc);
    } else {
        void* animGroup = gAnimManager;
        if (animGroup == NULL) {
            CAnimManager_Alloc();
            animGroup = gAnimManager;
        }
        s32 anim = GetBikeEntryAnimId(this, 0);
        s32 assoc = FUN_00224fd0(animGroup, ped->m_pRwObject, m_nBikeAnimType, anim);
        CPed_SetVehicleAnim(ped, assoc);
    }
    CAnimBlendAssociation_SetFinishCallback(CPed_GetVehicleAnim(ped), OnEnterCarTaskComplete, ped);
}

#else
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00346680);
INCLUDE_ASM("asm/nonmatchings/bike", FUN_00346780);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 GetBikeEntryAnimId(CBike* self, s32 isLeft) __asm__("FUN_00346898");

s32 GetBikeEntryAnimId(CBike* self, s32 isLeft) {
    const u64 flags = *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(self) + 0xE8);
    if (self->m_nUnk354 == 2 && (flags & (1ULL << 40))) {
        return isLeft ? 0xD0 : 0xD1;
    }
    return isLeft ? 0xC2 : 0xC3;
}
#else
extern "C" s32 FUN_00346898(CBike* self, s32 bRear) {
    if (self->m_nUnk354 == 2 && ((u32)(*(u64*)((u8*)self + 0xE8) >> 40) & 1)) {
        return (!bRear) ? 0xD1 : 0xD0;
    }
    return (!bRear) ? 0xC3 : 0xC2;
}
#endif

extern "C" s32 FUN_003468d8(CBike* self) {
    return (self->m_nUnk354 != 2) ? 0xC1 : 0xD2;
}

extern "C" s32 FUN_003468f0(CBike* self) {
    return (self->m_nUnk354 != 2) ? 0xBC : 0xD3;
}

#ifdef NON_MATCHING
s32 CBike::IsMovingFastWithoutDriver(void) {
    if (CVehicle_GetPassenger(this, 0) != NULL) {
        return 0;
    }
    const CVectorPad& moveSpeed = m_vecFrictionMoveSpeed;
    f32 speedSq = moveSpeed.x * moveSpeed.x + moveSpeed.y * moveSpeed.y + moveSpeed.z * moveSpeed.z;
    if (speedSq < 0.07f) {
        return 0;
    }
    return 1;
}
#else
extern "C" s32 FUN_00346908(CBike* self) {
    if (CVehicle_GetPassenger(self, 0) != NULL) {
        return 0;
    }
    CVectorPad* v = &self->m_vecFrictionMoveSpeed;
    f32 magSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (magSq < 0.07f) {
        return 0;
    }
    return 1;
}
#endif
