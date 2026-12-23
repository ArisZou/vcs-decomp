#include "common.h"
#include "cAudioManager.h"
#include "CCamera.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CCollision.h"
#include "CModelInfo.h"
#include "CWorld.h"
#include "misc_00408380.h"
#include "CPlayerInfo.h"
#include "CTimer.h"
#include "CPad.h"
#include "General.h"

static inline f32 AbsF(f32 x) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 MinF(f32 a, f32 b) {
    f32 res;
    __asm__("min.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

static inline f32 MaxF(f32 a, f32 b) {
    f32 res;
    __asm__("max.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

struct tLockOnCameraParams {
    f32 m_fBaseDistance;        // 0x00
    f32 m_fDistanceScale;       // 0x04
    f32 m_fAlphaScale;          // 0x08
    f32 m_fInitialAlpha;        // 0x0C
    f32 m_fHeightOffset;        // 0x10
    f32 m_fMaxAlpha;            // 0x14
    f32 m_fMinAlpha;            // 0x18
};

struct tFollowPedCamTuning {
    f32 m_fTargetHeightOffset;  // 0x00
    f32 m_fBaseDistance;        // 0x04
    f32 m_fPitchOffset;         // 0x08
    f32 m_fMinDistance;         // 0x0C
    f32 m_fMaxDistance;         // 0x10
    f32 m_fAlphaSmooth;         // 0x14
    f32 m_fAlphaStep;           // 0x18
    f32 m_fUnk1C;               // 0x1C
    f32 m_fSpeedSmooth;         // 0x20
    f32 m_fSpeedLimit;          // 0x24
    f32 m_fTurnRate;            // 0x28
    f32 m_fTurnCap;             // 0x2C
    f32 m_fUnk30;               // 0x30
    f32 m_fMaxPitchUp;          // 0x34
    f32 m_fMaxPitchDown;        // 0x38
};

struct tCarCamTuning {
    f32 m_fRadiusMul;           // 0x00
    f32 m_fBaseDistance;        // 0x04
    f32 m_fRadiusOffset;        // 0x08
    f32 m_fLengthMul;           // 0x0C
    f32 m_fMinDistance;         // 0x10
    f32 m_fAlphaPow;            // 0x14
    f32 m_fAlphaStep;           // 0x18
    f32 m_fUnk1C;               // 0x1C
    f32 m_fSpeedPow;            // 0x20
    f32 m_fSpeedLimit;          // 0x24
    f32 m_fBetaTurnRate;        // 0x28
    f32 m_fBetaTurnLimit;       // 0x2C
    f32 m_fStickScale;          // 0x30
    f32 m_fMaxAlphaUp;          // 0x34
    f32 m_fMaxAlphaDown;        // 0x38
};

struct Im3DBlock;

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 D_00488EB4;
    extern u32 D_006F4D44;
    extern u8 SampleManager __asm__("D_004CDA08");
    extern u8 D_00487F90[];
    extern u8 D_00487FD0;
    extern u32 D_00487FD4;
    extern u8 D_00487FD8[];
    extern u8 D_003ABB38[];
    extern u8 D_003AC670[];
    extern void* Scene_camera __asm__("D_0051E490");
    extern u8 AudioManager[] __asm__("D_00514A90");
    extern u8 func_003ABAA0[];
    extern u8 MusicManager[] __asm__("D_004E41E0");
    extern s32 gSfxSampleCount __asm__("D_00481910");
    extern u8 D_00486DF0;
    extern u8 CMenuManager_m_bWantToRestart __asm__("D_0048A654");
    extern s32 m_UserPause __asm__("D_004CD2AC");
    extern u8 D_004B1A78[];
    extern u8 D_004B1A90[];
    extern u8 D_004B1AA8[];
    extern u8 D_00485AA8[];
    extern u8 D_006F4DA0;
    extern u8 D_00487EA0[];
    extern CVectorPad gTempColPoint __asm__("D_004E52B0");
    extern CVectorPad D_004E52D0;
    extern s32 D_00487E14;
    extern f32 D_00514A34;
    extern f32 D_00514A38;
    extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern CVectorPad D_006F4D00;
    extern f32 D_00487E04;
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern f32 D_00487AC4;
    extern f32 D_00487AC8;
    extern f32 D_00514A48;
    extern CEntity* CWorld_pIgnoreEntity __asm__("D_004CD184");
    extern s32 nUsingWhichCamera __asm__("D_00487ACC");
    extern CPed* pStoredCopPed __asm__("D_00487AD0");
    extern const s32 D_004B1950[5];
    extern tLockOnCameraParams D_00487AD8[3];
    extern f32 CDraw_ms_fAspectRatio __asm__("D_00487488");
    extern f32 D_00487E3C;
    extern f32 D_00487E40;
    extern f32 D_00487E44;
    extern f32 D_00487E48;
    extern f32 D_00487E4C;
    extern f32 D_00487E50;
    extern CVectorPad D_00514A20;
    extern s32 D_00514A30;
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern s32 CGame_currArea __asm__("D_00489F7C");
    extern f32 D_00487E54;
    extern s32 D_00487E58;
    extern f32 D_00487E08;
    extern s32 D_00487E10;
    extern f32 D_00487E0C;
    extern f32 D_00487E5C;
    extern f32 D_00487E60;
    extern f32 D_00487E64;
    extern f32 D_00487E68;
    extern tFollowPedCamTuning D_00487B30[2];
    extern tCarCamTuning D_00487BE8[9];
    extern f32 D_00487E6C;
    extern f32 D_00487E70;
    extern f32 D_00487E74;
    extern f32 D_00487E78;
    extern f32 D_00487E7C;
    extern f32 D_00487E80;
    extern f32 D_00487E84;
    extern f32 D_00487E88;
    extern f32 D_00487E8C;
    extern f32 D_00487E90;
    extern f32 D_00487E94;
    extern f32 D_00487E98;
    extern const f32 D_004B1978[];
    extern const f32 D_004B1990[];
    extern const f32 D_004B19A8[];
    void CWorld_FindObjectsInRange(f32, const CVectorPad*, s32, s16*, s16, CEntity**, s32, s32, s32, s32, s32, s32) __asm__("FUN_00194858");
    s32 FUN_001908c0(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**,
                    s32, s32, s32, s32, s32 = 0, s32 = 0, s32 = 0, s32 = 0, s32 = 0);
    s32 GetWaterZAtXY(f32, f32, f32*) __asm__("FUN_0026f108");
    void RwCameraSetFarClipPlane(f32, void*) __asm__("FUN_0018f400");
    void* FindPlayerTrain(void) __asm__("FUN_0024a3e0");
    f32 FUN_002a4d38(u8*);
    s16 FUN_00286148(void*);
    s32 FUN_00286630(void*);
    s16 FUN_00286af0(void*);
    s16 FUN_00286b20(void*);
    s32 CPad_GetSteeringLeftRight(void*) __asm__("FUN_002852c0");
    s32 CPad_GetSteeringUpDown(void*) __asm__("FUN_00285460");
    s32 FUN_002866a8(void*);
    s32 FUN_00377560(CCamera*, s32, s32*);
    f32 FUN_003f3410(CVehicle*);
    s32 CWeapon_IsType2Handed(CWeapon*) __asm__("FUN_002cea98");
    f32 Asin(f32) __asm__("FUN_0044a548");

    s32 InitialiseSfxSystem(void*) __asm__("FUN_0010d868");
    s32 QueryAudioChannelStatus(void*, u8) __asm__("FUN_0010de78");
    CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
    CWeaponInfo* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
    s32 CWeapon_IsTypeMelee(void*) __asm__("FUN_002cea70");
    s32 IsPedInVehicle(void*) __asm__("FUN_00219d50");
    CVectorPad* GetLockOnCameraTarget(CVectorPad*, void*, void*) __asm__("FUN_002962d8");
    s32 FUN_00286928(void*);
    s32 FUN_00286a20(void*);
    f32 FUN_00449d60(f32);
    f32 PowF(f32, f32) __asm__("FUN_0044aa28");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
    void FUN_004792c0(void*);
    void FUN_002a5590(CCam*, const CVector*);
    s32 CWaterLevel_GetWaterLevel(f32, f32, f32, f32*, s32) __asm__("FUN_0026ee50");
    s32 FUN_0026f108(f32, f32, f32, f32*);
    void TriggerAudioChannel(void*, u8) __asm__("FUN_0010de00");
    void SetSfxChannelFlag14(void*, s32) __asm__("FUN_0010e258");
    void FUN_0010e2b8(void*, u8);
    void FUN_0010e2c0(void*, u8);
    void FUN_0010e2c8(void*, u8);
    void SetMasterVolume(void*, u8) __asm__("FUN_0010e2d0");
    void SetFadeVolume(void*, u8) __asm__("FUN_0010e320");
    void ResetIopAudio(void*) __asm__("FUN_0010e3e8");
    void MissionAudioStub(void*, u8) __asm__("FUN_0010e410");
    void ServiceMissionAudio(void*) __asm__("FUN_0010e448");
    f32 CWorld_FindGroundZFor3DCoord(f32, f32, f32, s32*) __asm__("FUN_001967f8");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void CEntity_RegisterReference(CEntity*, CEntity**) __asm__("FUN_0036d480");
    void SetChannelFrequency(void*, s32, s32) __asm__("FUN_0010e1a0");
    void SetChannelPan(void*, s32, u32) __asm__("FUN_0010e128");
    u8 QuerySfxChannel(void*, u32) __asm__("FUN_0010e1c8");
    void SetSfxChannelFlag0C(void*, s32) __asm__("FUN_0010e1f8");
    void SetSfxChannelParams(void*, s32, s32, u32, s32, s32) __asm__("FUN_0010e328");
    void MissionAudioNoOp(void*, s32, s32) __asm__("FUN_0010e3e0");
    void SetChannelVolume(u8*, s32, u32, s32) __asm__("FUN_0010df98");
    s32 IsMusicSampleId(void*, s32) __asm__("FUN_0010d770");
    void DestroyAudioScriptObject(s32, s32) __asm__("FUN_00154b68");
    void FUN_001b57c8(cAudioManager*);
    void FUN_001c3050(void*);
    void FUN_001c72c0(cAudioManager*);
    void FUN_0017a2e0(void*, void*, void*, s32, void*, s32, void*);
    u32 VU1Program_Find(void*, void*, void*) __asm__("FUN_0017a748");
    void FUN_00188a20(void*);
    void FUN_00188cc0(u8*);
    void FUN_00188ed0(u8*);
    void FUN_00189310(u8*, s32);
    void FUN_001893e8(u8*);
    f32 RwCameraGetNearClipPlane(void*) __asm__("FUN_0018f448");
    void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
    CEntity* CWorld_TestSphereAgainstWorld(f32, const CVectorPad*, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
    void FUN_001b5258(cAudioManager*);
    void FUN_001b5490(void*);
    void FUN_001b5590(void*);
    void FUN_001b5598(void*, u32);
    void FUN_001b5b18(void*, u32);
    void MissionAudio_Clear(void*, u8) __asm__("FUN_001c7208");
    u32 GetRandomSplashScreen(void) __asm__("FUN_0021deb0");
    void LoadingScreen(const void*, const void*, u32, s32) __asm__("FUN_0021e170");
    void ClearPoliceRadioZones(cAudioManager*) __asm__("FUN_0027f1b0");
    void FUN_0027f1e8(cAudioManager*);
    void FUN_002924a0(CCam*);
    CVectorPad* GetGameCamPosition(CCamera*) __asm__("FUN_00377460");
    void InitialiseWheelCamOffsets(u32, u32) __asm__("FUN_002a5ea0");
    cAudioManager* ConstructAudioManager(cAudioManager*) __asm__("FUN_002a5f78");
    void FUN_002a6ed0(cAudioManager*);
    u32 FUN_002a7120(f32, f32, void*, u32);
    void FUN_002a71c0(cAudioManager*, const CVector*, CVector*);
    u32 FUN_002a72c8(f32, cAudioManager*, const CVector*);
    u32 FUN_002a7370(f32, cAudioManager*, const CVector*);
    u32 FUN_002a7410(cAudioManager*, u32, f32, f32, f32);
    s32 FUN_002a7560(cAudioManager*, u32);
    void FUN_002a75d8(cAudioManager*);
    void FUN_002a7658(void*, s32);
    void FUN_002a8f90(cAudioManager*);
    void FUN_002a90c8(u32, u32);
    void FUN_002a9268(void*, u32*);
    u64 WriteIm3DBlockPackets(u64 program, Im3DBlock* block) __asm__("FUN_002a92c0");
    u64 FUN_002a9538(u64, u8*);
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void Timer2_SetRenderFlagDirty(void) __asm__("FUN_002f7370");
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    void ProcessActiveCollisions(cAudioManager*) __asm__("FUN_00311db8");
    void* GetPad(s32) __asm__("FUN_002852a8");
    s32 FUN_00285c20(void*);
    s32 FUN_00285dd0(void*);
    s32 CPad_GetLookLeft(void*) __asm__("FUN_00285940");
    s32 CPad_GetLookRight(void*) __asm__("FUN_00285ab0");
    f32 NormaliseAngle(f32) __asm__("FUN_00369178");
    s32 CWorld_ProcessLineOfSight(const CVectorPad* start, const CVectorPad* end, void* colPoint, CEntity** hitEnt, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i) __asm__("FUN_001908c0");
    void WellBufferMe(f32, f32, f32, f32*, f32*, s32) __asm__("FUN_00371938");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    u8 GetJustSwitched(CCamera*) __asm__("FUN_00377410");
    s32 CMenuManager_GetIsMenuActive(void*) __asm__("FUN_003b5130");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s32 CCullZones_InRoomForAudio(void) __asm__("FUN_0040d450");
    f32 Tan(f32) __asm__("FUN_0044a3c0");
    void* MemCpy(void*, const void*, s32) __asm__("FUN_0045ce10");
    void* MemMoveBytes(void*, const void*, s32) __asm__("FUN_0045cebc");
    u32 GsBuffer_GetFreeSpace(void*) __asm__("FUN_00478628");
    void DelayThread(u32) __asm__("FUN_00468318");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    bool GetIsSlowMotionActive(void) __asm__("FUN_002f4d00");
    f32 FloorF(f32) __asm__("FUN_0044a1e8");
    void CCamera_AvoidTheGeometry(f32, CCamera*, CVectorPad*, CVectorPad*, CVectorPad*) __asm__("FUN_00371a98");
    void FUN_004792c8(void*);
    void FUN_004792f8(void*);
}

extern CVectorPad D_00514A40;
extern CVectorPad D_00514A50;
extern CVectorPad D_00514A60;
extern CVectorPad D_00514A70;

#ifdef NON_MATCHING
void CCam::Process_Player_Fallen_Water(const CVectorPad& CameraTarget, f32, f32, f32) {
    D_006F4DA0 = 0;
    FOV = 70.0f;
    Source = m_vecLastAboveWaterCamPosition;
    Source.z += 4.0f;
    Front = CameraTarget - Source;
    Front.Normalise();
    FUN_002924a0(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002994e8);
#endif

#ifdef NON_MATCHING
void CCam::Process_SpecialFixedForSyphon(const CVectorPad& CameraTarget, f32, f32, f32) {
    Source = m_cvecCamFixedModeSource;
    m_cvecTargetCoorsForFudgeInter = CameraTarget;
    m_cvecTargetCoorsForFudgeInter.z += m_fSyphonModeTargetZOffSet;
    Front = CameraTarget - Source;

    CVectorPad origSource = Source;
    CCamera_AvoidTheGeometry(FOV, &TheCamera, &origSource,
                 &m_cvecTargetCoorsForFudgeInter, &Source);
    Front.z += m_fSyphonModeTargetZOffSet;

    FUN_002924a0(this);

    Up += m_cvecCamFixedModeUpOffSet;
    Up.Normalise();
    CVectorPad left = CrossProduct(Up, Front);
    left.Normalise();
    Front = CrossProduct(left, Up);
    Front.Normalise();
    FOV = 70.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_00299610);
#endif

#ifdef NON_MATCHING
bool CCam::Process_WheelCam(const CVectorPad&, f32, f32, f32) {
    FOV = 70.0f;

    CEntity* target = CamTargetEntity;
    CVectorPad wheelPos;
    if (target->IsPed()) {
        Source = Multiply3x3(target->GetMatrix(), CVectorPad(-0.3f, -0.5f, 0.1f));
        Source += target->GetPosition();
        Front = CVectorPad(1.0f, 0.0f, 0.0f);
    } else {
        CBaseModelInfo* model = CModelInfo::ms_modelInfoPtrs[target->m_nModelIndex];
        wheelPos = model->GetColModel()->m_boundBox.m_vecMin;
        wheelPos.x -= D_00487AC4;
        wheelPos.y = -2.3f;
        wheelPos.z = 0.3f;
        Source = target->GetMatrix() * wheelPos;
        Front = target->GetForward();
    }

    CVehicle* vehicle = static_cast<CVehicle*>(target);
    CVectorPad newUp;
    CVectorPad right;
    if (target->IsVehicle() &&
        (vehicle->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI ||
         vehicle->GetVehicleAppearance() == VEHICLE_APPEARANCE_PLANE)) {
        wheelPos.x = -1.55f;
        right = target->GetRight();
        newUp = target->GetUp();
        Source = target->GetMatrix() * wheelPos;
    } else if (target->IsVehicle() &&
               (vehicle->m_vehType == 1 || vehicle->m_vehType == 2)) {
        newUp = CVectorPad(0.0f, 0.0f, 1.0f);
        right = CrossProduct(Front, newUp);
        right.Normalise();
        newUp = CrossProduct(right, Front);
        newUp.Normalise();

        CVectorPad boatCamPos(0.0f, 0.0f, 0.0f);
        if (vehicle->m_pDriver != NULL) {
            CPed* driver = vehicle->m_pDriver;
            driver->m_pedIK.GetComponentPosition(boatCamPos, 2);
            boatCamPos += vehicle->m_vecFrictionMoveSpeed * CTimer::GetTimeStep();
            boatCamPos += D_00514A40.x * right;
            boatCamPos += D_00514A40.y * target->GetForward();
            boatCamPos.z += D_00514A40.z;
            if (target->m_nModelIndex == 0xdb) {
                boatCamPos += D_00514A50.x * right;
                boatCamPos += D_00514A50.y * target->GetForward();
                boatCamPos.z += D_00514A50.z;
            }
            Source = boatCamPos;
        } else {
            Source.z += D_00514A48 + D_00514A48;
        }
    } else if (target->IsVehicle() && vehicle->m_vehType == 6) {
        newUp = CVectorPad(0.0f, 0.0f, 1.0f);
        Front = CrossProduct(newUp, target->GetRight());
        Front.Normalise();
        right = CrossProduct(Front, newUp);
        right.Normalise();

        wheelPos.x += D_00487AC4 - D_00487AC8;
        Source = target->GetPosition();
        Source += wheelPos.x * target->GetRight();
        Source += wheelPos.y * Front;
        Source += wheelPos.z * newUp;
    } else {
        newUp = CVectorPad(0.0f, 0.0f, 1.0f);
        right = CrossProduct(Front, newUp);
        right.Normalise();
        newUp = CrossProduct(right, Front);
        newUp.Normalise();
    }

    f32 roll = GameCos(
        (f32)(CTimer::GetTimeInMilliseconds() & 0x1FFFF) * 4.79369e-05f);
    f32 rollAngle = roll * 0.4f;
    Up = GameCos(rollAngle) * newUp + GameSin(rollAngle) * right;

    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    CWorld_pIgnoreEntity = target;
    s32 blocked = CWorld::ProcessLineOfSight(&Source, &target->GetPosition(),
                                             &colPoint, &hitEntity,
                                             1, 0, 0, 1, 0, 0, 0, 0, 0);
    CWorld_pIgnoreEntity = NULL;
    return blocked == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_00299998);
#endif

#ifdef NON_MATCHING
enum eArrestCamMode {
    ARRESTCAM_OVERSHOULDER = 1,
    ARRESTCAM_ALONGGROUND,
    ARRESTCAM_ALONGGROUND_RIGHT,
    ARRESTCAM_ALONGGROUND_RIGHT_UP,
    ARRESTCAM_ALONGGROUND_LEFT,
    ARRESTCAM_ALONGGROUND_LEFT_UP,
    ARRESTCAM_LAMPPOST,
};

// CCam::ProcessArrestCamOne
bool CCam::ProcessArrestCamOne(void) {
    CVectorPad targetPos;
    CVectorPad camSource;
    CVectorPad origSource;
    CVectorPad probe;
    CPed* cop = NULL;
    s32 foundPos = 0;
    s32 arrestModes[5] = {
        D_004B1950[0], D_004B1950[1], D_004B1950[2],
        D_004B1950[3], D_004B1950[4]
    };

    FOV = 45.0f;
    CEntity* targetEntity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);

    if (ResetStatics != 0) {
        nUsingWhichCamera = 0;

        CPed* targetPed = NULL;
        if (targetEntity->IsPed()) {
            targetPed = static_cast<CPed*>(targetEntity);
            targetPed->m_pedIK.GetComponentPosition(targetPos, 1);
            if (FindPlayerPed() != NULL && FindPlayerPed()->m_pArrestingCop != NULL) {
                cop = FindPlayerPed()->m_pArrestingCop;
            }
            if (cop != NULL && RandFloat01() > 0.5f) {
                arrestModes[0] = ARRESTCAM_OVERSHOULDER;
                arrestModes[1] = ARRESTCAM_ALONGGROUND;
                arrestModes[2] = ARRESTCAM_OVERSHOULDER;
                arrestModes[3] = ARRESTCAM_LAMPPOST;
            } else {
                arrestModes[0] = ARRESTCAM_ALONGGROUND;
                arrestModes[1] = ARRESTCAM_OVERSHOULDER;
                arrestModes[2] = ARRESTCAM_LAMPPOST;
            }
        } else if (targetEntity->IsVehicle()) {
            CVehicle* targetVehicle = static_cast<CVehicle*>(targetEntity);
            if (targetVehicle->m_pDriver != NULL &&
                targetVehicle->m_pDriver->IsPlayer()) {
                targetPed = targetVehicle->m_pDriver;
                targetPed->m_pedIK.GetComponentPosition(targetPos, 1);
            } else {
                targetPed = NULL;
                targetPos = targetEntity->GetPosition();
            }
            if (FindPlayerPed() != NULL && FindPlayerPed()->m_pArrestingCop != NULL) {
                cop = FindPlayerPed()->m_pArrestingCop;
            }
            if (cop != NULL && RandFloat01() > 0.65f) {
                arrestModes[0] = ARRESTCAM_OVERSHOULDER;
                arrestModes[1] = ARRESTCAM_LAMPPOST;
                arrestModes[2] = ARRESTCAM_ALONGGROUND;
                arrestModes[3] = ARRESTCAM_OVERSHOULDER;
            } else {
                arrestModes[0] = ARRESTCAM_LAMPPOST;
                arrestModes[1] = ARRESTCAM_ALONGGROUND;
                arrestModes[2] = ARRESTCAM_OVERSHOULDER;
            }
        } else {
            return false;
        }

        for (s32 i = 0; nUsingWhichCamera == 0 && i < 5 && arrestModes[i] > 0; i++) {
            switch (arrestModes[i]) {
            case ARRESTCAM_OVERSHOULDER:
                if (cop != NULL) {
                    foundPos = GetLookOverShoulderPos(static_cast<CEntity*>(TheCamera.m_pTargetEntity), cop,
                                                      targetPos, camSource);
                    pStoredCopPed = cop;
                    cop = NULL;
                } else if (targetPed != NULL) {
                    for (s32 j = 0; j < targetPed->m_nNumNearPeds; j++) {
                        CPed* nearPed = targetPed->m_apNearPeds[j];
                        if (nearPed->GetPedState() == CPed::PED_ARREST_PLAYER) {
                            foundPos = GetLookOverShoulderPos(static_cast<CEntity*>(TheCamera.m_pTargetEntity), nearPed,
                                                              targetPos, camSource);
                        }
                        if (foundPos != 0) {
                            pStoredCopPed = nearPed;
                            break;
                        }
                    }
                }
                break;
            case ARRESTCAM_ALONGGROUND:
                if (cop != NULL) {
                    foundPos = GetLookAlongGroundPos(static_cast<CEntity*>(TheCamera.m_pTargetEntity), cop,
                                                     targetPos, camSource);
                    pStoredCopPed = cop;
                    cop = NULL;
                } else if (targetPed != NULL) {
                    for (s32 j = 0; j < targetPed->m_nNumNearPeds; j++) {
                        CPed* nearPed = targetPed->m_apNearPeds[j];
                        if (nearPed->GetPedState() == CPed::PED_ARREST_PLAYER) {
                            foundPos = GetLookAlongGroundPos(static_cast<CEntity*>(TheCamera.m_pTargetEntity), nearPed,
                                                             targetPos, camSource);
                        }
                        if (foundPos != 0) {
                            pStoredCopPed = nearPed;
                            break;
                        }
                    }
                }
                break;
            case ARRESTCAM_LAMPPOST:
                foundPos = GetLookFromLampPostPos(static_cast<CEntity*>(TheCamera.m_pTargetEntity), cop, targetPos, camSource);
                break;
            }

            if (foundPos != 0) {
                if (pStoredCopPed != NULL) {
                    pStoredCopPed->RegisterReference(reinterpret_cast<CEntity**>(&pStoredCopPed));
                }
                nUsingWhichCamera = arrestModes[i];
                if (arrestModes[i] == ARRESTCAM_ALONGGROUND) {
                    f32 rnd = RandFloat01() * 5.0f;
                    if (rnd < 1.0f) {
                        nUsingWhichCamera = ARRESTCAM_ALONGGROUND;
                    } else if (rnd < 2.0f) {
                        nUsingWhichCamera = ARRESTCAM_ALONGGROUND_RIGHT;
                    } else if (rnd < 3.0f) {
                        nUsingWhichCamera = ARRESTCAM_ALONGGROUND_RIGHT_UP;
                    } else if (rnd < 4.0f) {
                        nUsingWhichCamera = ARRESTCAM_ALONGGROUND_LEFT;
                    } else {
                        nUsingWhichCamera = ARRESTCAM_ALONGGROUND_LEFT_UP;
                    }
                }
            } else {
                pStoredCopPed = NULL;
            }
        }

        Source = camSource;
        origSource = Source;
        CCamera_AvoidTheGeometry(FOV, &TheCamera, &origSource, &targetPos, &Source);

        Front = targetPos - Source;
        Front.Normalise();
        Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(Front, Up);
        right.Normalise();
        Up = CrossProduct(right, Front);

        if (nUsingWhichCamera != 0) {
            ResetStatics = 0;
        }
        return true;
    }

    if (targetEntity->IsPed()) {
        static_cast<CPed*>(targetEntity)->m_pedIK.GetComponentPosition(targetPos, 1);
    } else if (targetEntity->IsVehicle()) {
        CVehicle* targetVehicle = static_cast<CVehicle*>(targetEntity);
        if (targetVehicle->m_pDriver != NULL &&
            targetVehicle->m_pDriver->IsPlayer()) {
            targetVehicle->m_pDriver->m_pedIK.GetComponentPosition(targetPos, 1);
        } else {
            targetPos = targetEntity->GetPosition();
        }
    } else {
        return false;
    }

    if (nUsingWhichCamera == ARRESTCAM_OVERSHOULDER && pStoredCopPed != NULL) {
        foundPos = GetLookOverShoulderPos(static_cast<CEntity*>(TheCamera.m_pTargetEntity), pStoredCopPed,
                                          targetPos, camSource);
        f32 newZ = Source.z + CTimer::GetTimeStep() * 0.1f;
        if (camSource.z > newZ) {
            camSource.z = newZ;
        }
    } else if (nUsingWhichCamera >= ARRESTCAM_ALONGGROUND_RIGHT &&
               nUsingWhichCamera <= ARRESTCAM_ALONGGROUND_LEFT_UP) {
        camSource = Source;
        Front = targetPos - Source;
        Front.Normalise();
        Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(Front, Up);
        right.Normalise();
        if (nUsingWhichCamera == ARRESTCAM_ALONGGROUND_LEFT ||
            nUsingWhichCamera == ARRESTCAM_ALONGGROUND_LEFT_UP) {
            right.x = -right.x;
            right.y = -right.y;
            right.z = -right.z;
        }
        probe = camSource + right * 0.5f;
        if (CWorld_TestSphereAgainstWorld(0.4f, &probe, static_cast<CEntity*>(TheCamera.m_pTargetEntity),
                         1, 1, 0, 1, 0, 1) == 0) {
            foundPos = 1;
            camSource += right * (CTimer::GetTimeStep() * 0.1f);
            if (nUsingWhichCamera == ARRESTCAM_ALONGGROUND_RIGHT_UP ||
                nUsingWhichCamera == ARRESTCAM_ALONGGROUND_LEFT_UP) {
                camSource.z += CTimer::GetTimeStep() * 0.05f;
            } else {
                s32 foundGround = 0;
                f32 groundZ = CWorld::FindGroundZFor3DCoord(camSource.x, camSource.y, camSource.z,
                                                            &foundGround);
                if (foundGround != 0) {
                    camSource.z = groundZ + 0.7f;
                }
            }
        }
    } else if (nUsingWhichCamera == ARRESTCAM_LAMPPOST) {
        camSource = Source;
        Front = targetPos - Source;
        Front.z = 0.0f;
        Front.Normalise();
        Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(Front, Up);
        right.Normalise();
        Front = targetPos - Source + right * 10.0f;
        Front.z = 0.0f;
        Front.Normalise();
        probe = camSource + Front * 0.5f;
        if (CWorld_TestSphereAgainstWorld(0.4f, &probe, static_cast<CEntity*>(TheCamera.m_pTargetEntity),
                         1, 1, 0, 1, 0, 1) == 0) {
            foundPos = 1;
            camSource += Front * (CTimer::GetTimeStep() * 0.1f);
        }
    }

    if (foundPos != 0) {
        Source = camSource;
        origSource = Source;
        CCamera_AvoidTheGeometry(FOV, &TheCamera, &origSource, &targetPos, &Source);
        Front = targetPos - Source;
        Front.Normalise();
        Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(Front, Up);
        right.Normalise();
        Up = CrossProduct(right, Front);
    } else {
        origSource = Source;
        CCamera_AvoidTheGeometry(FOV, &TheCamera, &origSource, &targetPos, &Source);
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029a8f0);
#endif

#ifdef NON_MATCHING
bool CCam::ProcessArrestCamTwo(void) {
    CPlayerPed* player = gPlayers[PlayerInFocus].m_pPed;
    if (!ResetStatics) {
        return true;
    }
    ResetStatics = false;

    CVectorPad source;
    if (&TheCamera.Cams[TheCamera.ActiveCam] == this) {
        source = TheCamera.Cams[(TheCamera.ActiveCam + 1) % 2].Source;
    } else {
        source = TheCamera.Cams[TheCamera.ActiveCam].Source;
    }

    for (s32 i = 0; i <= 1; i++) {
        s32 dir = (i == 0) ? 1 : -1;

        FOV = 60.0f;
        CVectorPad target = player->GetPosition();
        Beta = CVectorAtan2(target.y - source.y, target.x - source.x);
        if (Beta < 0.0f) {
            Beta += 6.2831855f;
        }

        f32 betaOffset = (f32)(dir * 80) * 0.017453294f;
        f32 angle = Beta + betaOffset;
        Source = target;
        Source.x += 11.5f * GameCos(angle);
        Source.y += 11.5f * GameSin(angle);

        CVectorPad toCamera = Source - target;
        toCamera.Normalise();
        target.x += 0.4f * toCamera.x;
        target.y += 0.4f * toCamera.y;

        if (CWorld::GetIsLineOfSightClear(&Source, &target, 1, 1, 0, 1, 0, 1, 1)) {
            Source.z += 5.5f;
            target.x -= 0.8f * toCamera.x;
            target.y -= 0.8f * toCamera.y;
            target.z += 2.2f;
            m_cvecTargetCoorsForFudgeInter = target;
            Front = target - Source;
            ResetStatics = false;
            FUN_002924a0(this);
            return true;
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029be08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam::Process_LockOn (modes MODE_SYPHON / MODE_SYPHON_CRIM_IN_FRONT in VCS)
void CCam::Process_LockOn(const CVectorPad& CameraTarget, f32, f32, f32) {
    if (D_00514A30 == 0) {
        D_00514A20.x = 0.0f;
        D_00514A20.y = 0.0f;
        D_00514A20.z = 0.0f;
        D_00514A30 = 1;
    }

    if (!CamTargetEntity->IsPed()) {
        return;
    }

    CPed* targetPed = static_cast<CPed*>(CamTargetEntity);
    if (!targetPed->IsPlayer()) {
        return;
    }

    CWeapon* weapon = &targetPed->m_Weapons[targetPed->m_nActiveWeaponSlot];
    CWeaponInfo* weaponInfo = GetWeaponInfoForType(weapon->m_eWeaponType);
    s32 cameraMode = 0;

    if (weapon->IsTypeMelee()) {
        cameraMode = 2;
    }

    if (targetPed == FindPlayerPed()) {
        CPed* player = FindPlayerPed();
        bool useVehicleMode = false;
        if (player->m_bFreeAimActive &&
            player->m_pMyVehicle != NULL) {
            useVehicleMode = IsPedInVehicle(player) != 0;
        }
        if (useVehicleMode) {
            cameraMode = 1;
        }
    }

    f32 targetFov = 70.0f;
    if (weapon->m_eWeaponType == 0x1d || weapon->m_eWeaponType == 0x1c) {
        targetFov = 50.0f;
    }

    if (TheCamera.m_uiTransitionState == 0) {
        if (ResetStatics == 0) {
            f32 plus = FOV + CTimer::GetTimeStep();
            if (plus < targetFov) {
                FOV = plus;
            } else {
                f32 minus = FOV - CTimer::GetTimeStep();
                if (targetFov < minus) {
                    FOV = minus;
                } else {
                    FOV = targetFov;
                }
            }
        } else {
            FOV = targetFov;
        }
    }

    f32 verticalOffset;
    f32 horizontalOffset;
    if (weaponInfo->m_eWeaponFire == 0) {
        if (ResetStatics == 0) {
            if (TheCamera.m_uiTransitionState == 0) {
                f32 f = PowF(0.96f, CTimer::GetTimeStep());
                D_00487E3C = f * D_00487E3C;
                D_00487E44 = f * D_00487E44 + (1.0f - f) * 20.0f;
                D_00487E40 = f * D_00487E40 + (1.0f - f) * 3.0f;
            }
        } else {
            D_00487E40 = 3.0f;
            D_00487E44 = 20.0f;
            D_00487E3C = 0.0f;
        }

        verticalOffset = D_00487E40 * 0.017453294f;
        horizontalOffset = D_00487E44 * 0.017453294f;
    } else {
        f32 halfFovRad = FOV * 0.008726647f;
        f32 tanHalfFov = Tan(halfFovRad);
        f32 xCross = (TheCamera.m_f3rdPersonCHairMultX - 0.5f) * 2.0f;
        horizontalOffset = FUN_00449d60(xCross * tanHalfFov);

        f32 yCross = 0.5f - TheCamera.m_f3rdPersonCHairMultY;
        f32 invAspect = 1.0f / CDraw_ms_fAspectRatio;
        f32 tanHalfFov2 = Tan(halfFovRad);
        verticalOffset = FUN_00449d60((yCross + yCross) * invAspect * tanHalfFov2);
        D_00487E3C = 0.0f;
    }

    if (ResetStatics != 0) {
        m_bCollisionChecksOn = 1;
        m_nUnkB0 = 0;
        AlphaSpeed = 0.0f;
        BetaSpeed = 0.0f;
        Alpha = D_00487AD8[cameraMode].m_fInitialAlpha;
        if (targetPed->m_pPointGunAt == NULL) {
            Beta = (targetPed->m_fRotationCur - 1.5707964f) + horizontalOffset;
        }
    }

    CVectorPad targetCoors;
    CVectorPad helperTarget;
    GetLockOnCameraTarget(&helperTarget, this, targetPed);
    targetCoors = helperTarget;

    if (m_bResetTarget != 0) {
        m_vecSmoothedTarget = targetCoors;
        m_bResetTarget = 0;
    }

    CVectorPad cameraOffset = CVectorPad(0.0f, 0.0f, 0.0f);
    bool skipSmoothing = false;
    if (FindPlayerPed() != NULL) {
        if (FindPlayerPed()->m_bForceFreeAim) {
            if (FindPlayerPed()->m_attachedTo != NULL) {
                skipSmoothing = true;
            }
        }
    }

    if (!skipSmoothing) {
        CVectorPad delta = helperTarget - m_vecSmoothedTarget;
        f32 factor = delta.Magnitude() * 0.2f;
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        CVectorPad scaledNew = helperTarget * factor;
        cameraOffset = scaledNew;
        CVectorPad scaledOld = m_vecSmoothedTarget * (1.0f - factor);
        targetCoors = scaledNew + scaledOld;
    }
    m_vecSmoothedTarget = targetCoors;

    f32 targetZDelta = targetCoors.z - CameraTarget.z;
    f32 cameraDistance = 0.0f;
    CColPoint colPoint;
    CEntity* hitEntity = NULL;

    if (targetPed->m_pPointGunAt != NULL) {
        CVectorPad gunPoint;
        gunPoint.x = 0.0f;
        gunPoint.y = 0.0f;
        gunPoint.z = 0.0f;

        CEntity* gunTarget = targetPed->m_pPointGunAt;
        if (gunTarget->IsPed()) {
            if (weaponInfo->m_eWeaponFire != 0) {
                static_cast<CPed*>(gunTarget)->m_pedIK.GetComponentPosition(gunPoint, 1);
            } else {
                gunPoint = gunTarget->GetPosition();
            }
        } else {
            gunPoint = gunTarget->GetPosition();
        }

        if (weaponInfo->m_eWeaponFire == 0) {
            gunPoint.z += D_00487E48 * targetZDelta;
        }

        bool smoothAimPoint = false;
        if (targetPed->m_nPedState == 0x16 || targetPed->m_nPedState == 0x32) {
            if ((gunTarget->m_nFlags & 0x0E) == 0x0E) {
                smoothAimPoint = ResetStatics == 0;
            }
        } else {
            smoothAimPoint = ResetStatics == 0 && targetPed->m_nPedState == 0x11;
        }

        if (smoothAimPoint) {
            f32 f = PowF(0.9f, CTimer::GetTimeStep());
            f32 inv = 1.0f - f;
            D_00514A20.x = f * D_00514A20.x + inv * gunPoint.x;
            D_00514A20.y = f * D_00514A20.y + inv * gunPoint.y;
            D_00514A20.z = f * D_00514A20.z + inv * gunPoint.z;
        } else {
            D_00514A20 = gunPoint;
        }

        CVectorPad aimDelta = D_00514A20 - targetCoors;
        f32 yawAngle = 0.0f;
        if (-aimDelta.x != 0.0f || aimDelta.y != 0.0f) {
            yawAngle = CVectorAtan2(-aimDelta.x, aimDelta.y);
        }
        f32 targetBeta = yawAngle - 1.5707964f;

        f32 targetAlpha = 0.0f;
        f32 horizDist = CVectorSqrt(aimDelta.x * aimDelta.x + aimDelta.y * aimDelta.y);
        if (aimDelta.z != 0.0f || horizDist != 0.0f) {
            targetAlpha = CVectorAtan2(aimDelta.z, horizDist);
        }

        if (weaponInfo->m_eWeaponFire == 0) {
            targetAlpha *= GameCos(horizontalOffset);
        } else {
            cameraOffset = targetCoors - Source;
            f32 distSource = cameraOffset.Magnitude();
            f32 distAim = aimDelta.Magnitude();
            f32 minDistance = D_00487AD8[cameraMode].m_fBaseDistance;
            if (distSource < minDistance) {
                minDistance = distSource;
            }
            f32 scale = (minDistance + distAim) / distAim;
            horizontalOffset *= scale;
            verticalOffset *= scale;
        }

        if (targetPed != FindPlayerPed() ||
            (!FindPlayerPed()->m_bFreeAimActive)) {
            targetBeta += horizontalOffset;
            targetAlpha -= verticalOffset;
        }

        if (targetAlpha < -3.1415927f) {
            targetAlpha += 6.2831855f;
        } else if (targetAlpha > 3.1415927f) {
            targetAlpha -= 6.2831855f;
        }

        f32 step = CTimer::GetTimeStep() * 0.1f;
        if (ResetStatics != 0) {
            step = 1000.0f;
        }

        f32 alphaDiff = targetAlpha - Alpha;
        if (AbsF(alphaDiff) < step) {
            Alpha = targetAlpha;
        } else if (alphaDiff < 0.0f) {
            Alpha = Alpha - step;
        } else {
            Alpha = Alpha + step;
        }

        f32 betaDiff = targetBeta - Beta;
        if (betaDiff > 3.1415927f) {
            targetBeta -= 6.2831855f;
        } else if (betaDiff < -3.1415927f) {
            targetBeta += 6.2831855f;
        }

        f32 betaDiff2 = targetBeta - Beta;
        if (AbsF(betaDiff2) < step) {
            Beta = targetBeta;
        } else if (betaDiff2 < 0.0f) {
            Beta = Beta - step;
        } else {
            Beta = Beta + step;
        }

        AlphaSpeed = 0.0f;
        BetaSpeed = 0.0f;
    } else {
        f32 lookLR = static_cast<f32>(-FUN_00286928(GetPad(0)));
        f32 lookUD = static_cast<f32>(FUN_00286a20(GetPad(0)));
        f32 absLR = AbsF(lookLR);
        f32 absUD = AbsF(lookUD);
        f32 dt = CTimer::GetTimeStep();
        f32 betaDelta = absLR * (lookLR * 4.9e-5f) * 0.0008928572f * FOV * dt;
        f32 alphaDelta = absUD * (lookUD * 4.9e-5f) * 0.0005357144f * FOV * dt;
        f32 dampParam = D_00487E4C;
        if (absLR < 2.0f && absUD < 2.0f) {
            dampParam = D_00487E50;
        }
        f32 factor = PowF(dampParam, CTimer::GetTimeStep());
        AlphaSpeed = factor * AlphaSpeed + (1.0f - factor) * alphaDelta;
        BetaSpeed = factor * BetaSpeed + (1.0f - factor) * betaDelta;
        Alpha += AlphaSpeed;
        Beta += BetaSpeed;
    }

    Beta = NormaliseAngle(Beta);
    if (Beta < 0.0f) {
        Beta += 6.2831855f;
    }

    if (!FindPlayerPed()->m_bFreeAimActive) {
        f32 maxAlpha = D_00487AD8[cameraMode].m_fMaxAlpha;
        if (maxAlpha < Alpha) {
            Alpha = maxAlpha;
        } else {
            f32 minAlpha = -D_00487AD8[cameraMode].m_fMinAlpha;
            if (Alpha < minAlpha) {
                Alpha = minAlpha;
            }
        }
    }

    f32 alphaForCos = Alpha;
    if (alphaForCos > 0.0f) {
        alphaForCos *= D_00487AD8[cameraMode].m_fAlphaScale;
        if (alphaForCos > 1.5707964f) {
            alphaForCos = 1.5707964f;
        }
    }
    f32 cosAlphaForDistance = GameCos(alphaForCos);
    cameraDistance = D_00487AD8[cameraMode].m_fBaseDistance +
                     D_00487AD8[cameraMode].m_fDistanceScale * cosAlphaForDistance;

    CVectorPad front;
    f32 cosBeta = GameCos(Beta);
    f32 cosAlpha = GameCos(Alpha);
    f32 sinBeta = GameSin(Beta);
    front.x = -cosBeta * cosAlpha;
    f32 cosAlpha2 = GameCos(Alpha);
    front.y = -sinBeta * cosAlpha2;
    f32 sinAlpha = GameSin(Alpha);
    front.z = sinAlpha;
    front.pad = targetCoors.pad;
    Front = front;

    Source.x = targetCoors.x - cameraDistance * Front.x;
    Source.y = targetCoors.y - cameraDistance * Front.y;
    Source.z = targetCoors.z - cameraDistance * Front.z;
    Source.pad = targetCoors.pad;
    m_cvecTargetCoorsForFudgeInter = targetCoors;

    CWorld_pIgnoreEntity = CamTargetEntity;
    s32 losHit = CWorld_ProcessLineOfSight(&targetCoors, &Source, &colPoint, &hitEntity,
                              1, 1, 1, 1, 0, 0, 1, 0, 0);

    if (losHit != 0) {
        if (targetPed->m_nPedState == 0x11) {
            CVectorPad toSource = Source - targetCoors;
            f32 probeDistance = toSource.Magnitude();
            s32 iterations = 40;

            for (;;) {
                Source.z += 0.2f;
                if (iterations < 20) {
                    Source.z += 0.3f;
                }
                if (iterations < 10) {
                    Source.z += 0.5f;
                }

                CVectorPad direction = Source - targetCoors;
                direction.Normalise();
                CVectorPad probe = targetCoors + direction * (probeDistance + 0.5f);
                Source = probe;

                s32 probeHit = CWorld_ProcessLineOfSight(&targetCoors, &Source, &colPoint, &hitEntity,
                                            1, 1, 1, 1, 0, 0, 1, 0, 0);
                if (probeHit == 0) {
                    break;
                }

                f32 dot = -cameraOffset.z;
                if (dot > 0.866f) {
                    Source.x = colPoint.m_vecPosition.x + cameraOffset.x * 0.1f;
                    Source.y = colPoint.m_vecPosition.y + cameraOffset.y * 0.1f;
                    Source.z = colPoint.m_vecPosition.z + cameraOffset.z * 0.1f;
                    break;
                }

                --iterations;
                if (iterations < 10) {
                    probeDistance *= 0.8f;
                }
                if (iterations == 0) {
                    break;
                }
            }

            CVectorPad cameraDir = CameraTarget - Source;
            f32 cameraDirDistance = cameraDir.Magnitude();
            CVectorPad normCameraDir = cameraDir * (1.0f / cameraDirDistance);
            CVectorPad forward = targetPed->GetForward();
            CVectorPad cross = CrossProduct(normCameraDir, forward);
            CVectorPad ortho = CrossProduct(cross, normCameraDir);
            f32 scale = cameraDirDistance * Tan(FOV * 0.0065449853f);
            CVectorPad scaledOrtho = ortho * scale;
            f32 forwardDot = DotProduct(forward, scaledOrtho);

            f32 targetDistance;
            if (targetPed->m_pPointGunAt == NULL) {
                targetDistance = 10.0f;
            } else {
                CVectorPad aimDiff = D_00514A20 - CameraTarget;
                targetDistance = aimDiff.Magnitude() * 0.5f;
            }

            CVectorPad targetOffset = targetCoors - CameraTarget;
            f32 targetToCamera = targetOffset.Magnitude();
            f32 ratio = static_cast<f32>(iterations / 40);
            f32 distance = targetDistance * (1.0f - ratio) + targetToCamera * ratio;
            if (forwardDot < distance) {
                distance = forwardDot;
            }
            targetCoors = CameraTarget + Front * distance;
            targetCoors.pad = CameraTarget.pad;
        } else {
            CVectorPad colToTarget = targetCoors - colPoint.m_vecPosition;
            f32 colDistance = colToTarget.Magnitude();
            f32 remainingDistance = cameraDistance - colDistance;

            if (hitEntity->IsPed() && remainingDistance > 0.2125f) {
                CWorld_pIgnoreEntity = hitEntity;
                s32 secondHit = CWorld_ProcessLineOfSight(&colPoint.m_vecPosition, &Source,
                                             &colPoint, &hitEntity,
                                             1, 1, 1, 1, 0, 0, 1, 0, 0);
                if (secondHit == 0) {
                    f32 nearClip = remainingDistance - 0.35f;
                    if (nearClip > 0.9f) {
                        nearClip = 0.9f;
                    }
                    RwCameraSetNearClipPlane(nearClip, Scene_camera);
                } else {
                    CVectorPad newColToTarget = targetCoors - colPoint.m_vecPosition;
                    colDistance = newColToTarget.Magnitude();
                    if (colDistance < 0.4125f) {
                        f32 nearClip = colDistance - 0.3f;
                        if (nearClip < 0.05f) {
                            nearClip = 0.05f;
                        }
                        RwCameraSetNearClipPlane(nearClip, Scene_camera);
                    }
                    Source = colPoint.m_vecPosition;
                }
            } else {
                Source = colPoint.m_vecPosition;
                if (colDistance < 0.4125f) {
                    f32 nearClip = colDistance - 0.3f;
                    if (nearClip <= 0.05f) {
                        nearClip = 0.05f;
                    }
                    RwCameraSetNearClipPlane(nearClip, Scene_camera);
                }
            }

            CVectorPad normalisedOffset = cameraOffset;
            CVectorPad rawOffset = cameraOffset;
            f32 offsetLenSq = normalisedOffset.MagnitudeSqr();
            if (offsetLenSq <= 0.0f) {
                normalisedOffset.x = 1.0f;
            } else {
                normalisedOffset.Normalise();
            }
            f32 offsetDot = normalisedOffset.x * rawOffset.x +
                            normalisedOffset.y * rawOffset.y +
                            normalisedOffset.z * rawOffset.z;
            if (offsetDot < 0.0f) {
                Source.x += normalisedOffset.x * 0.11f;
                Source.y += normalisedOffset.y * 0.11f;
                Source.z += normalisedOffset.z * 0.11f;
            }
        }
    }

    CWorld_pIgnoreEntity = NULL;
    Tan(FOV * 0.008726647f);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    MenuPrefs_GetWidescreen(gpMenuPrefs);
    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    FUN_004792c0(this);
    FUN_002a5590(this, reinterpret_cast<const CVector*>(&CameraTarget));
    AdjustNearClipForGeometry(0.1f);

    Front = targetCoors - Source;
    FUN_002924a0(this);
    Process_PlayerInsidePed();
    ResetStatics = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029c280);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam::Process_FollowPed
void CCam::Process_FollowPed(const CVectorPad& CameraTarget, f32, f32, f32) {
    CEntity* camTargetEnt = CamTargetEntity;
    if (!camTargetEnt->IsPed()) {
        return;
    }
    CPed* targetPed = static_cast<CPed*>(camTargetEnt);
    if (!targetPed->IsPlayer()) {
        return;
    }

    if (CGame_currArea != 0 && CGame_currArea != 4) {
        RwCameraSetNearClipPlane(0.3f, Scene_camera);
        RwCameraSetFarClipPlane(1000.0f, Scene_camera);
    }

    CVectorPad targetCoors = CameraTarget;
    CEntity* hitEntity = NULL;
    CColPoint colPoint;
    CPad* pad = static_cast<CPad*>(GetPad(0));

    if (D_00487E14 != 0) {
        D_00487E14 = 0;
        D_00487E54 = 0.0f;
    }

    bool stickInUse = false;
    if (pad->NewState.LeftShoulder1 != 0) {
        stickInUse = true;
    } else {
        s16 rightX = pad->NewState.RightStickX;
        s16 rightY = pad->NewState.RightStickY;
        if (rightX < 0) rightX = -rightX;
        if (rightY < 0) rightY = -rightY;
        if (rightX + rightY > 0) {
            stickInUse = true;
        }
    }

    bool targetMoving = targetPed->m_vecFrictionMoveSpeed.Magnitude() > 0.0f;
    bool shouldPullIn = false;
    if (!stickInUse && D_00487E58 == 0) {
        CVectorPad right = CrossProduct(Up, Front);
        right.Normalise();
        right *= 0.17f;

        CVectorPad probeStart = targetCoors;
        probeStart.x -= Front.x * 0.3f;
        probeStart.y -= Front.y * 0.3f;
        probeStart.z -= Front.z * 0.3f;
        probeStart.x -= right.x * 2.0f;
        probeStart.y -= right.y * 2.0f;
        probeStart.z -= right.z * 2.0f;

        s32 blockedCount = 0;
        for (s32 i = 0; i < 5; i++) {
            if (CWorld_ProcessLineOfSight(&probeStart, &Source, &colPoint, &hitEntity,
                             1, 0, 0, 0, 0, 0, 0, 0, 0) != 0) {
                CVectorPad delta = Source - colPoint.m_vecPosition;
                if (RwCameraGetNearClipPlane(Scene_camera) < delta.Magnitude()) {
                    if (targetMoving) {
                        D_00487E54 += (f32)(i - 2) * 0.03f;
                    }
                    blockedCount++;
                }
            }
            probeStart.x += right.x;
            probeStart.y += right.y;
            probeStart.z += right.z;
        }
        shouldPullIn = (blockedCount == 5);
    } else {
        shouldPullIn = true;
    }

    if (D_00487E58 != 0) {
        D_00487E58--;
    }
    if (!shouldPullIn) {
        Beta += D_00487E54;
        D_00487E54 *= 0.95f;
    } else {
        D_00487E54 = 0.0f;
    }

    s32 areaIndex = 0;
    if (CGame_currArea != 0) {
        areaIndex = (CGame_currArea != 4) ? 1 : 0;
    }
    tFollowPedCamTuning* tuning = &D_00487B30[areaIndex];

    f32 initialCamDist = TheCamera.m_fPedZoomValueSmooth + tuning->m_fBaseDistance;
    f32 maxPitchUp = tuning->m_fMaxPitchUp;
    f32 maxPitchDown = tuning->m_fMaxPitchDown;
    f32 minTurnDist = tuning->m_fMinDistance;
    if (D_00487E08 < initialCamDist) {
        minTurnDist = initialCamDist;
    }
    D_00487E08 = initialCamDist;

    f32 pitchOffset = tuning->m_fPitchOffset;
    if (TheCamera.PedZoomIndicator == 1.0f) {
        pitchOffset += m_fFollowPedZoomOffset1;
    } else if (TheCamera.PedZoomIndicator == 2.0f) {
        pitchOffset += m_fFollowPedZoomOffset2;
    } else if (TheCamera.PedZoomIndicator == 3.0f) {
        pitchOffset += m_fFollowPedZoomOffset3;
    }

    f32 behindBoost = 0.0f;

    if (TheCamera.m_uiTransitionState == 0) {
        if (ResetStatics == 0) {
            f32 fovUp = FOV + CTimer::GetTimeStep();
            if (fovUp < 70.0f) {
                FOV = fovUp;
            } else {
                f32 fovDown = FOV - CTimer::GetTimeStep();
                if (70.0f < fovDown) {
                    FOV = fovDown;
                } else {
                    FOV = 70.0f;
                }
            }
        } else {
            FOV = 70.0f;
        }
    }

    targetCoors.z += tuning->m_fTargetHeightOffset;

    if (targetPed->m_bIsInWater) {
        f32 waterZ;
        if (GetWaterZAtXY(targetCoors.x, targetCoors.y, &waterZ) != 0) {
            waterZ += 0.5f;
            if (targetCoors.z < waterZ) {
                targetCoors.z = waterZ;
            }
        }
    }

    if (ResetStatics != 0 ||
        TheCamera.m_bCamDirectlyInFront != 0 ||
        TheCamera.m_bCamDirectlyBehind != 0) {
        m_nUnkB0 = 0;
        D_00487E0C = 1000.0f;
        D_00487E10 = 0;
        m_bCollisionChecksOn = 1;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            f32 orient = 0.0f;
            if (-targetPed->m_matrix.up.x != 0.0f || targetPed->m_matrix.up.y != 0.0f) {
                orient = CVectorAtan2(-targetPed->m_matrix.up.x, targetPed->m_matrix.up.y);
            }
            Beta = orient - 1.5707964f;
            if (TheCamera.m_bCamDirectlyBehind != 0) {
                Beta += 3.1415927f;
            }
        }
        BetaSpeed = 0.0f;
        Distance = 1000.0f;
        AlphaSpeed = 0.0f;
        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            Alpha = 0.0f;
        }

        f32 cosBeta = GameCos(Beta);
        f32 cosAlpha1 = GameCos(Alpha);
        f32 frontX = -cosBeta * cosAlpha1;
        f32 sinBeta = GameSin(Beta);
        f32 cosAlpha2 = GameCos(Alpha);
        f32 frontY = -sinBeta * cosAlpha2;
        f32 sinAlpha = GameSin(Alpha);
        Front.x = frontX;
        Front.y = frontY;
        Front.z = sinAlpha;
        Front.pad = targetCoors.pad;

        f32 farDist = (tuning->m_fMaxDistance > initialCamDist)
                          ? tuning->m_fMaxDistance
                          : initialCamDist;
        m_vecSourcePoint0.x = targetCoors.x - farDist * Front.x;
        m_vecSourcePoint0.y = targetCoors.y - farDist * Front.y;
        m_vecSourcePoint0.z = targetCoors.z - farDist * Front.z;
        m_vecSourcePoint0.pad = targetCoors.pad;
        m_aSourcePointTime[0] = CTimer::GetTimeInMilliseconds();

        m_vecSourcePoint1.x = targetCoors.x - initialCamDist * Front.x;
        m_vecSourcePoint1.y = targetCoors.y - initialCamDist * Front.y;
        m_vecSourcePoint1.z = targetCoors.z - initialCamDist * Front.z;
        m_vecSourcePoint1.pad = targetCoors.pad;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            Alpha = -pitchOffset;
        }
    }

    Front = targetCoors - m_vecSourcePoint0;
    Front.pad = targetCoors.pad;
    Front.Normalise();

    CVectorPad source1ToTarget = targetCoors - m_vecSourcePoint1;
    f32 source1Dist = source1ToTarget.Magnitude();
    f32 camDist = initialCamDist;
    if (source1Dist < camDist && tuning->m_fMinDistance < camDist) {
        camDist = (source1Dist > minTurnDist) ? source1Dist : minTurnDist;
    }

    f32 standBeta = 0.0f;
    if (-Front.x != 0.0f || Front.y != 0.0f) {
        standBeta = CVectorAtan2(-Front.x, Front.y);
    }
    standBeta -= 1.5707964f;
    if (standBeta < -3.1415927f) {
        standBeta += 6.2831855f;
    }

    f32 targetBeta = 0.0f;
    if (-targetPed->m_matrix.up.x != 0.0f || targetPed->m_matrix.up.y != 0.0f) {
        targetBeta = CVectorAtan2(-targetPed->m_matrix.up.x, targetPed->m_matrix.up.y);
    }
    targetBeta -= 1.5707964f;
    if (targetBeta - standBeta > 3.1415927f) {
        targetBeta -= 6.2831855f;
    } else if (targetBeta - standBeta < -3.1415927f) {
        targetBeta += 6.2831855f;
    }

    CWeapon* activeWeapon = &targetPed->m_Weapons[targetPed->m_nActiveWeaponSlot];
    CWeaponInfo* weaponInfo = GetWeaponInfoForType(activeWeapon->m_eWeaponType);
    if (weaponInfo->m_eWeaponFire == 1 || activeWeapon->m_eWeaponType == 0x21) {
        if (CWeapon_IsType2Handed(activeWeapon) != 0) {
            if (FUN_00286148(GetPad(0)) != 0) {
                behindBoost = 2.5f;
                D_00487E10 = 1;
            }
        }
    }

    if (FUN_00286630(pad) != 0 || targetPed->m_nPedState == 0x3f) {
        D_00487E10 = 1;
    } else if (D_00487E10 != 0) {
        if (targetPed->m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.001f ||
            AbsF(targetBeta - standBeta) < 0.01f) {
            D_00487E10 = 0;
        }
    }
    f32 absDelta = AbsF(targetBeta - standBeta);

    f32 turnFactorCapped = 0.0f;
    f32 turnLimit = 0.0f;
    if (absDelta < 2.9670599f || D_00487E10 != 0 || behindBoost != 0.0f) {
        turnLimit = tuning->m_fTurnCap * CTimer::GetTimeStep();
        f32 turnFactor = tuning->m_fTurnRate * CTimer::GetTimeStep();
        if (D_00487E10 == 0 && behindBoost == 0.0f) {
            CPhysical* surface = static_cast<CPhysical*>(targetPed->m_pCurSurface);
            if (surface == NULL) {
                turnFactor = targetPed->m_vecFrictionMoveSpeed.Magnitude() * turnFactor;
            } else {
                CVectorPad speedDelta = targetPed->m_vecFrictionMoveSpeed - surface->m_vecFrictionMoveSpeed;
                turnFactor = speedDelta.Magnitude() * turnFactor;
            }
            turnFactorCapped = (turnFactor < 1.0f) ? turnFactor : 1.0f;
        } else {
            turnFactor *= D_00487E64;
            turnLimit *= D_00487E68;
            turnFactorCapped = (turnFactor < 1.0f) ? turnFactor : 1.0f;
            if (behindBoost != 0.0f) {
                turnLimit *= behindBoost;
                turnFactorCapped *= behindBoost;
            }
        }
        f32 betaTurn = turnFactorCapped * (targetBeta - standBeta);
        if (betaTurn > turnLimit) {
            betaTurn = turnLimit;
        } else if (betaTurn < -turnLimit) {
            betaTurn = -turnLimit;
        }
        standBeta += betaTurn;
    }

    f32 camBeta = Beta;
    if (camBeta + 3.1415927f < standBeta) {
        standBeta -= 6.2831855f;
    } else if (standBeta < camBeta - 3.1415927f) {
        standBeta += 6.2831855f;
    }

    f32 pitchInput = Front.z;
    if (pitchInput > 1.0f) pitchInput = 1.0f;
    if (pitchInput < -1.0f) pitchInput = -1.0f;
    f32 betaSpeed = (standBeta - Beta) / ((1.0f < CTimer::GetTimeStep()) ? CTimer::GetTimeStep() : 1.0f);
    f32 camPitch = Asin(pitchInput);

    if (AbsF(targetBeta - standBeta) > 1.5707964f &&
        targetPed->m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.002f) {
        f32 excess = (AbsF(targetBeta - standBeta) - 1.5707964f) * 0.76394373f;
        if (excess > 1.0f) excess = 1.0f;
        f32 limit = 1.5707964f - excess * 1.2217305f;
        f32 smooth = PowF(0.9f, CTimer::GetTimeStep());
        if (limit < camPitch) {
            camPitch = smooth * camPitch + (1.0f - smooth) * limit;
        } else if (camPitch < -limit) {
            camPitch = smooth * camPitch - (1.0f - smooth) * limit;
        }
    }

    if (D_00487E10 != 0 && (targetPed->m_nPedFlags0 & 1ULL) != 0) {
        if (turnFactorCapped > 1.0f) turnFactorCapped = 1.0f;
        turnLimit *= 4.0f;
        f32 pitchTurn = turnFactorCapped * (-camPitch);
        if (pitchTurn > turnLimit) {
            pitchTurn = turnLimit;
        } else if (pitchTurn < -turnLimit) {
            pitchTurn = -turnLimit;
        }
        camPitch += pitchTurn;
    }

    camPitch -= pitchOffset;
    if (camPitch > maxPitchUp) {
        camPitch = maxPitchUp;
    } else if (camPitch < -maxPitchDown) {
        camPitch = -maxPitchDown;
    }

    f32 alphaEase = PowF(tuning->m_fAlphaSmooth, CTimer::GetTimeStep());
    f32 alphaStepLimit = tuning->m_fAlphaStep * CTimer::GetTimeStep();
    f32 alphaDelta = (1.0f - alphaEase) * (camPitch - Alpha);
    if (alphaDelta > alphaStepLimit) {
        alphaDelta = alphaStepLimit;
    } else if (alphaDelta < -alphaStepLimit) {
        alphaDelta = -alphaStepLimit;
    }

    f32 lookLR = (f32)(-FUN_00286af0(pad));
    f32 lookUD = (f32)FUN_00286b20(pad);
    if (FindPlayerTrain() != NULL) {
        lookLR = 0.0f;
        lookUD = 0.0f;
    }

    f32 fov = FOV;
    f32 alphaStick = AbsF(lookUD) * lookUD * 4.9e-5f * 0.0005357144f * fov;
    f32 speedSmooth = PowF(tuning->m_fSpeedSmooth, CTimer::GetTimeStep());
    f32 betaStick = AbsF(lookLR) * lookLR * 4.9e-5f * 0.0008928572f * fov;

    betaSpeed += betaStick;
    f32 speedLimit = tuning->m_fSpeedLimit;
    if (betaSpeed > speedLimit) {
        betaSpeed = speedLimit;
    } else if (betaSpeed < -speedLimit) {
        betaSpeed = -speedLimit;
    }
    f32 newBetaSpeed = speedSmooth * BetaSpeed + (1.0f - speedSmooth) * betaSpeed;
    BetaSpeed = newBetaSpeed;
    if (AbsF(newBetaSpeed) < 0.0001f) {
        BetaSpeed = 0.0f;
    }

    if (!Using3rdPersonMouseCam()) {
        Beta += BetaSpeed * CTimer::GetTimeStep();
    }
    Beta = NormaliseAngle(Beta);
    if (Beta < 0.0f) {
        Beta += 6.2831855f;
    }

    f32 newAlphaSpeed = speedSmooth * alphaStick + (1.0f - speedSmooth) * AlphaSpeed;
    AlphaSpeed = newAlphaSpeed;
    if (newAlphaSpeed > speedLimit) {
        AlphaSpeed = speedLimit;
    } else if (newAlphaSpeed < -speedLimit) {
        AlphaSpeed = -speedLimit;
    }
    if (AbsF(AlphaSpeed) < 0.0001f) {
        AlphaSpeed = 0.0f;
    }

    f32 alphaAdvance = AlphaSpeed * CTimer::GetTimeStep();
    f32 newAlpha = Alpha + alphaDelta;
    Alpha = newAlpha;
    if (newAlpha > maxPitchUp) {
        Alpha = maxPitchUp;
        AlphaSpeed = 0.0f;
    } else if (newAlpha < -maxPitchDown) {
        Alpha = -maxPitchDown;
        AlphaSpeed = 0.0f;
    }

    if (AbsF(D_00487E5C - Alpha) < 0.0001f) {
        Alpha = D_00487E5C;
    }
    D_00487E5C = Alpha;
    if (AbsF(D_00487E60 - Beta) < 0.0001f) {
        Beta = D_00487E60;
    }
    D_00487E60 = Beta;

    f32 sourcePitch = camPitch + alphaAdvance + pitchOffset;

    f32 cosBeta2 = GameCos(Beta);
    f32 cosAlpha3 = GameCos(Alpha);
    f32 frontX2 = -cosBeta2 * cosAlpha3;
    f32 sinBeta2 = GameSin(Beta);
    f32 cosAlpha4 = GameCos(Alpha);
    f32 frontY2 = -sinBeta2 * cosAlpha4;
    f32 sinAlpha2 = GameSin(Alpha);
    Front.x = frontX2;
    Front.y = frontY2;
    Front.z = sinAlpha2;
    Front.pad = targetCoors.pad;
    FUN_002924a0(this);

    Source.x = targetCoors.x - camDist * Front.x;
    Source.y = targetCoors.y - camDist * Front.y;
    Source.z = targetCoors.z - camDist * Front.z;
    Source.pad = targetCoors.pad;

    f32 dirCosBeta0 = GameCos(Beta);
    f32 dirCosPitch0 = GameCos(sourcePitch);
    f32 dirX0 = -dirCosBeta0 * dirCosPitch0;
    f32 dirSinBeta0 = GameSin(Beta);
    f32 dirCosPitch0b = GameCos(sourcePitch);
    f32 dirY0 = -dirSinBeta0 * dirCosPitch0b;
    f32 dirSinPitch0 = GameSin(sourcePitch);
    f32 farDist = (tuning->m_fMaxDistance > initialCamDist)
                      ? tuning->m_fMaxDistance
                      : initialCamDist;
    m_vecSourcePoint0.x = targetCoors.x - farDist * dirX0;
    m_vecSourcePoint0.y = targetCoors.y - farDist * dirY0;
    m_vecSourcePoint0.z = targetCoors.z - farDist * dirSinPitch0;
    m_vecSourcePoint0.pad = targetCoors.pad;

    f32 dirCosBeta1 = GameCos(Beta);
    f32 dirCosPitch1 = GameCos(sourcePitch);
    f32 dirX1 = -dirCosBeta1 * dirCosPitch1;
    f32 dirSinBeta1 = GameSin(Beta);
    f32 dirCosPitch1b = GameCos(sourcePitch);
    f32 dirY1 = -dirSinBeta1 * dirCosPitch1b;
    f32 dirSinPitch1 = GameSin(sourcePitch);
    m_vecSourcePoint1.x = targetCoors.x - camDist * dirX1;
    m_vecSourcePoint1.y = targetCoors.y - camDist * dirY1;
    m_vecSourcePoint1.z = targetCoors.z - camDist * dirSinPitch1;
    m_vecSourcePoint1.pad = targetCoors.pad;

    m_cvecTargetCoorsForFudgeInter = targetCoors;
    CWorld_pIgnoreEntity = CamTargetEntity;

    if (shouldPullIn &&
        CWorld_ProcessLineOfSight(&targetCoors, &Source, &colPoint, &hitEntity,
                     1, 1, 1, 1, 0, 0, 1, 0, 0) != 0) {
        D_00487E58 = 2;
        f32 margin = GetNearClipMargin() + 0.01f;
        Source = colPoint.m_vecPosition;
        Source.x += margin * colPoint.m_vecNormal.x;
        Source.y += margin * colPoint.m_vecNormal.y;
        Source.z += margin * colPoint.m_vecNormal.z;

        CVectorPad colToTarget = targetCoors - colPoint.m_vecPosition;
        f32 colDist = colToTarget.Magnitude();
        bool hitPed = hitEntity->IsPed();
        if (hitPed && camDist - colDist > 0.2125f) {
            CWorld_pIgnoreEntity = hitEntity;
            if (CWorld_ProcessLineOfSight(&colPoint.m_vecPosition, &Source, &colPoint, &hitEntity,
                             1, 1, 1, 1, 0, 0, 1, 0, 0) == 0) {
                f32 nearClip = (camDist - colDist) - 0.35f;
                if (nearClip > 0.9f) nearClip = 0.9f;
                RwCameraSetNearClipPlane(nearClip, Scene_camera);
            } else {
                CVectorPad dir = targetCoors - colPoint.m_vecPosition;
                dir.Normalise();
                f32 colDist2 = (targetCoors - colPoint.m_vecPosition).Magnitude();
                if (colDist2 < 0.4125f) {
                    f32 nearClip = colDist2 - 0.3f;
                    nearClip = (nearClip < 0.05f) ? 0.05f : nearClip;
                    RwCameraSetNearClipPlane(nearClip, Scene_camera);
                }
                Source = colPoint.m_vecPosition;
                Source.x += dir.x * 0.004f;
                Source.y += dir.y * 0.004f;
                Source.z += dir.z * 0.004f;
            }
        } else {
            CVectorPad dir = targetCoors - colPoint.m_vecPosition;
            dir.Normalise();
            Source = colPoint.m_vecPosition;
            Source.x += dir.x * 0.004f;
            Source.y += dir.y * 0.004f;
            Source.z += dir.z * 0.004f;
            if (colDist < 0.4125f) {
                f32 nearClip = colDist - 0.3f;
                if (nearClip < 0.05f) nearClip = 0.05f;
                RwCameraSetNearClipPlane(nearClip, Scene_camera);
            }
        }
    }

    CWorld_pIgnoreEntity = NULL;
    Tan(FOV * 0.008726647f);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    MenuPrefs_GetWidescreen(gpMenuPrefs);
    RwCameraGetNearClipPlane(Scene_camera);
    FUN_004792c0(this);
    FUN_002a5590(this, reinterpret_cast<const CVector*>(&CameraTarget));

    Front = targetCoors - Source;
    Front.pad = targetCoors.pad;
    FUN_002924a0(this);

    f32 finalDist = (targetCoors - Source).Magnitude();
    if (finalDist <= D_00487E0C + camDist * CTimer::GetTimeStep() * 0.01f) {
        D_00487E0C = finalDist;
    }

    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    ResetStatics = 0;

    if (CGame_currArea != 0 && CGame_currArea != 4) {
        RwCameraSetNearClipPlane(0.3f, Scene_camera);
        RwCameraSetFarClipPlane(1000.0f, Scene_camera);
    }

    FitNearClipToWorld(targetCoors, stickInUse ? 2 : 1);
    if (FUN_00285dd0(GetPad(0)) == 0) {
        Process_PlayerInsidePed();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029dab0);
#endif

#ifdef NON_MATCHING
// CCam::Process_PlayerInsidePed / hide player when camera is inside them
void CCam::Process_PlayerInsidePed(void) {
    CVectorPad probe = Source;
    CEntity* entity = CWorld_TestSphereAgainstWorld(1.0f, &probe, NULL, 0, 0, 0, 1, 0, 0);
    if (entity == NULL || !entity->IsPed()) {
        return;
    }
    if (entity == FindPlayerPed()) {
        CVectorPad delta(
            gTempColPoint.x - Source.x,
            gTempColPoint.y - Source.y,
            gTempColPoint.z - Source.z);
        if (delta.Magnitude() >= RwCameraGetNearClipPlane(Scene_camera) + 0.1f) {
            return;
        }
    }
    entity->m_bUsesCollision = 0;
    entity->m_bFlag50 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029f960);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam::Process_FollowCar_SA (modes MODE_CAM_ON_A_STRING / MODE_BEHINDBOAT)
void CCam::Process_FollowCar_SA(const CVectorPad& CameraTarget, f32, f32, f32) {
    if (!CamTargetEntity->IsVehicle()) {
        return;
    }
    CVehicle* car = static_cast<CVehicle*>(CamTargetEntity);
    CVectorPad targetCoors = CameraTarget;
    CPad* pad = CPad::GetPad(0);

    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(car->m_nModelIndex);
    CColModel* colModel = modelInfo->GetColModel();
    s16 modelIndex = car->m_nModelIndex;

    u32 camSetArrPos;
    if (modelIndex == -0x3af || modelIndex == -0x3d8) {
        camSetArrPos = 7;
    } else if (modelIndex == -0x3cc || modelIndex == -0x3cb) {
        camSetArrPos = 8;
    } else {
        camSetArrPos = 0;
        if (car->m_vehType == 6 || modelIndex == 0xe6) {
            camSetArrPos = 2;
        } else if (car->m_vehType == 1) {
            camSetArrPos = 5;
        } else if (modelIndex == 0xc2) {
            camSetArrPos = 1;
        } else if (car->m_vehType == 2) {
            camSetArrPos = 6;
        }
    }

    tCarCamTuning* tuning = &D_00487BE8[camSetArrPos];
    s32 arrPos = 0;
    f32 zoomModeAlphaOffset = 0.0f;
    f32 newDistance = TheCamera.CarZoomValueSmooth + tuning->m_fBaseDistance;
    s32 appearance = car->GetVehicleAppearance();
    TheCamera.GetArrPosForVehicleType(appearance, &arrPos);
    if (car->m_nEntityStatus == STATUS_PLAYER_REMOTE) {
        zoomModeAlphaOffset = D_004B1990[arrPos];
    } else if (TheCamera.CarZoomIndicator == 1.0f) {
        zoomModeAlphaOffset = D_004B1978[arrPos];
    } else if (TheCamera.CarZoomIndicator == 2.0f) {
        zoomModeAlphaOffset = D_004B1990[arrPos];
    } else if (TheCamera.CarZoomIndicator == 3.0f) {
        zoomModeAlphaOffset = D_004B19A8[arrPos];
    }

    f32 colMaxZ = colModel->m_boundBox.m_vecMax.z;
    f32 approxCarLength = AbsF(colModel->m_boundBox.m_vecMin.y) +
                          AbsF(colModel->m_boundBox.m_vecMin.y);
    if (TheCamera.CarZoomIndicator == 1.0f && camSetArrPos == 6) {
        colMaxZ += colMaxZ;
        approxCarLength *= 1.5f;
    }
    newDistance += approxCarLength;
    f32 minDistForThisCar = tuning->m_fLengthMul * approxCarLength;
    f32 finalNewDistance = newDistance;

    appearance = car->GetVehicleAppearance();
    if (appearance == VEHICLE_APPEARANCE_HELI && car->m_nEntityStatus != STATUS_PLAYER_REMOTE) {
        CVectorPad upOffset = car->GetUp();
        upOffset *= 0.6f;
        upOffset *= colMaxZ;
        targetCoors += upOffset;
    } else {
        f32 radiusToStayOutside = colMaxZ * tuning->m_fRadiusMul - tuning->m_fRadiusOffset;
        if (radiusToStayOutside > 0.0f) {
            finalNewDistance = newDistance + radiusToStayOutside;
            targetCoors.z += radiusToStayOutside;
            zoomModeAlphaOffset +=
                (D_00487E6C * radiusToStayOutside) / finalNewDistance;
        }
    }

    f32 minDistForVehType = tuning->m_fMinDistance;
    if (TheCamera.CarZoomIndicator == 1.0f &&
        (camSetArrPos == 0 || camSetArrPos == 2 || camSetArrPos == 1)) {
        minDistForVehType *= 0.65f;
    }
    f32 nextDistance = (finalNewDistance >= minDistForVehType) ? finalNewDistance
                                                               : minDistForVehType;
    CA_MIN_DISTANCE = 3.5f;
    CA_MAX_DISTANCE = finalNewDistance;

    if (ResetStatics == 0) {
        if (car->m_vehType == 0 || car->m_vehType == 6) {
            f32 fwdSpeed = DotProduct(car->m_vecFrictionMoveSpeed, car->GetForward());
            if (fwdSpeed > 0.4f) {
                FOV += (fwdSpeed - 0.4f) * CTimer::GetTimeStep();
            }
        } else if (car->m_vehType == 2) {
            f32 fwdSpeed = DotProduct(car->m_vecFrictionMoveSpeed, car->GetForward());
            if (fwdSpeed > 0.1f) {
                FOV += (fwdSpeed * 1.1f - 0.1f) * CTimer::GetTimeStep();
            }
        }
        f32 fovNow = FOV;
        if (fovNow > 70.0f) {
            f32 fade = PowF(0.98f, CTimer::GetTimeStep());
            FOV = (FOV - 70.0f) * fade + 70.0f;
        }
        if (FOV > 100.0f) {
            FOV = 100.0f;
        } else if (FOV < 70.0f) {
            FOV = 70.0f;
        }
    } else {
        FOV = 70.0f;
    }

    if (ResetStatics != 0 ||
        TheCamera.m_bCamDirectlyInFront != 0 ||
        TheCamera.m_bCamDirectlyBehind != 0 ||
        FUN_002866a8(CPad::GetPad(0)) != 0) {
        ResetStatics = 0;
        m_bCollisionChecksOn = 1;
        m_nUnkB0 = 0;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            Alpha = 0.0f;
            f32 heading = 0.0f;
            if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                heading = CVectorAtan2(-car->GetForward().x, car->GetForward().y);
            }
            Beta = heading - 1.5707964f;
            if (TheCamera.m_bCamDirectlyBehind != 0) {
                Beta += 3.1415927f;
            }
        }
        BetaSpeed = 0.0f;
        AlphaSpeed = 0.0f;
        Distance = 1000.0f;

        f32 cosBeta = GameCos(Beta);
        f32 cosAlpha = GameCos(Alpha);
        f32 frontX = -cosBeta * cosAlpha;
        f32 sinBeta = GameSin(Beta);
        f32 cosAlpha2 = GameCos(Alpha);
        f32 frontY = -sinBeta * cosAlpha2;
        f32 sinAlpha = GameSin(Alpha);
        Front.x = frontX;
        Front.y = frontY;
        Front.z = sinAlpha;
        Front.pad = targetCoors.pad;

        m_vecSourcePoint0.x = targetCoors.x - nextDistance * Front.x;
        m_vecSourcePoint0.y = targetCoors.y - nextDistance * Front.y;
        m_vecSourcePoint0.z = targetCoors.z - nextDistance * Front.z;
        m_vecSourcePoint0.pad = targetCoors.pad;
        m_aSourcePointTime[0] = CTimer::GetTimeInMilliseconds();

        m_vecSourcePoint1.x = targetCoors.x - finalNewDistance * Front.x;
        m_vecSourcePoint1.y = targetCoors.y - finalNewDistance * Front.y;
        m_vecSourcePoint1.z = targetCoors.z - finalNewDistance * Front.z;
        m_vecSourcePoint1.pad = targetCoors.pad;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            Alpha = -zoomModeAlphaOffset;
        }
    }

    Front = targetCoors - m_vecSourcePoint0;
    Front.pad = targetCoors.pad;
    Front.Normalise();

    CVectorPad source1Delta = targetCoors - m_vecSourcePoint1;
    f32 source1Dist = source1Delta.Magnitude();

    f32 camRightHeading = 0.0f;
    if (-Front.x != 0.0f || Front.y != 0.0f) {
        camRightHeading = CVectorAtan2(-Front.x, Front.y);
    }
    camRightHeading -= 1.5707964f;
    if (camRightHeading < -3.1415927f) {
        camRightHeading += 6.2831855f;
    }

    f32 velocityRightHeading = camRightHeading;
    if (car->m_vehType == 4) {
        f32 forwardX = car->GetForward().x;
        f32 forwardY = car->GetForward().y;
        if (-forwardX != 0.0f || forwardY != 0.0f) {
            velocityRightHeading = CVectorAtan2(-forwardX, forwardY) - 1.5707964f;
        }
    } else {
        f32 speedX = car->m_vecFrictionMoveSpeed.x;
        f32 speedY = car->m_vecFrictionMoveSpeed.y;
        if (car->m_vecFrictionMoveSpeed.Magnitude2D() > 0.02f) {
            if (-speedX != 0.0f || speedY != 0.0f) {
                velocityRightHeading = CVectorAtan2(-speedX, speedY) - 1.5707964f;
            }
        }
    }
    if (camRightHeading + 3.1415927f < velocityRightHeading) {
        velocityRightHeading -= 6.2831855f;
    } else if (velocityRightHeading < camRightHeading - 3.1415927f) {
        velocityRightHeading += 6.2831855f;
    }

    f32 speedAlongFront = DotProduct(Front, car->m_vecFrictionMoveSpeed);
    f32 betaTurnLimit = tuning->m_fBetaTurnLimit * CTimer::GetTimeStep();
    CVectorPad speedPerp = car->m_vecFrictionMoveSpeed - Front * speedAlongFront;
    f32 betaTurnShare = speedPerp.Magnitude() * tuning->m_fBetaTurnRate * CTimer::GetTimeStep();
    if (betaTurnShare > 1.0f) {
        betaTurnShare = 1.0f;
    }
    if (car->m_vehType == 4 && betaTurnShare < 0.2f) {
        betaTurnShare = 0.2f;
    }
    f32 betaChange = betaTurnShare * (velocityRightHeading - camRightHeading);
    if (betaChange > betaTurnLimit) {
        betaChange = betaTurnLimit;
    } else if (betaChange < -betaTurnLimit) {
        betaChange = -betaTurnLimit;
    }
    f32 targetBeta = camRightHeading + betaChange;
    if (targetBeta > Beta + 3.1415927f) {
        targetBeta -= 6.2831855f;
    } else if (targetBeta < Beta - 3.1415927f) {
        targetBeta += 6.2831855f;
    }

    if (source1Dist < finalNewDistance && minDistForThisCar < finalNewDistance) {
        finalNewDistance = (source1Dist > minDistForThisCar) ? source1Dist : minDistForThisCar;
    }

    f32 frontZ = Front.z;
    if (frontZ > 1.0f) {
        frontZ = 1.0f;
    }
    if (frontZ < -1.0f) {
        frontZ = -1.0f;
    }
    f32 targetAlpha = Asin(frontZ);
    f32 betaSpeedTarget = (targetBeta - Beta) /
                          ((CTimer::GetTimeStep() > 1.0f) ? CTimer::GetTimeStep() : 1.0f);

    f32 maxAlphaAllowed = tuning->m_fMaxAlphaUp;
    if (modelIndex == 0xc2 ||
        car->m_vecFrictionMoveSpeed.MagnitudeSqr() >= 0.040000003f) {
        targetAlpha -= zoomModeAlphaOffset;
    } else if (car->m_vehType == 6 &&
               static_cast<CBike*>(car)->m_nWheelsOnGround < 4) {
        targetAlpha -= zoomModeAlphaOffset;
    } else if (car->m_vehType == 4) {
        targetAlpha -= zoomModeAlphaOffset;
    } else if (car->m_vehType == 5 &&
               static_cast<CAutomobile*>(car)->m_nWheelsOnGround == 0) {
        targetAlpha -= zoomModeAlphaOffset;
    } else {
        CVectorPad left = CrossProduct(car->GetForward(), CVectorPad(0.0f, 0.0f, 1.0f));
        left.Normalise();
        CVectorPad up = CrossProduct(left, car->GetForward());
        up.Normalise();
        if (DotProduct(Front, up) > 0.0f) {
            f32 heightTerm = car->GetHeightAboveRoad() +
                             (targetCoors.z - car->GetPosition().z);
            f32 threshold = 0.0f;
            if (!(colModel->m_boundBox.m_vecMax.x == 0.0f &&
                  -colModel->m_boundBox.m_vecMin.y == 0.0f)) {
                threshold = CVectorAtan2(colModel->m_boundBox.m_vecMax.x,
                                         -colModel->m_boundBox.m_vecMin.y);
            }
            f32 heading = 0.0f;
            if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                heading = CVectorAtan2(-car->GetForward().x, car->GetForward().y);
            }
            f32 bendAngle = AbsF(GameSin(Beta - (heading - 1.5707964f)));
            if (bendAngle < -1.0f) {
                bendAngle = -1.0f;
            } else if (bendAngle > 1.0f) {
                bendAngle = 1.0f;
            }
            bendAngle = Asin(bendAngle);

            f32 cosVal;
            f32 numerator;
            if (threshold < bendAngle) {
                f32 angle = 1.5707964f - bendAngle;
                if (angle < 0.0f) {
                    angle = 0.0f;
                }
                cosVal = GameCos(angle);
                numerator = colModel->m_boundBox.m_vecMax.x + D_00487E74;
            } else {
                cosVal = GameCos(bendAngle);
                numerator = D_00487E70 - colModel->m_boundBox.m_vecMin.y;
            }
            f32 v200 = (numerator / cosVal) * D_00487E78;
            f32 heightAngle = 0.0f;
            if (heightTerm != 0.0f || v200 != 0.0f) {
                heightAngle = CVectorAtan2(heightTerm, v200);
            }

            if (car->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI) {
                maxAlphaAllowed = heightAngle;
            } else {
                f32 heading2 = 0.0f;
                if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                    heading2 = CVectorAtan2(-car->GetForward().x, car->GetForward().y);
                }
                f32 cosTerm = GameCos(Beta - (heading2 - 1.5707964f));
                f32 atanTerm = 0.0f;
                if (car->GetForward().z != 0.0f ||
                    car->GetForward().Magnitude2D() != 0.0f) {
                    atanTerm = CVectorAtan2(car->GetForward().z,
                                            car->GetForward().Magnitude2D());
                }
                maxAlphaAllowed = heightAngle + cosTerm * atanTerm;

                if (car->m_vehType == 0 &&
                    static_cast<CAutomobile*>(car)->m_nWheelsOnGround >= 2 &&
                    AbsF(DotProduct(car->m_vecMoveSpeed, car->GetForward())) < 0.05f) {
                    f32 heading3 = 0.0f;
                    if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                        heading3 = CVectorAtan2(-car->GetForward().x, car->GetForward().y);
                    }
                    f32 cosTerm2 = GameCos(
                        (Beta - (heading3 - 1.5707964f)) + 1.5707964f);
                    f32 atanTerm2 = 0.0f;
                    if (car->GetRight().z != 0.0f ||
                        car->GetRight().Magnitude2D() != 0.0f) {
                        atanTerm2 = CVectorAtan2(car->GetRight().z,
                                                 car->GetRight().Magnitude2D());
                    }
                    maxAlphaAllowed += cosTerm2 * atanTerm2;
                }
            }
        }
        targetAlpha -= zoomModeAlphaOffset;
    }

    if (maxAlphaAllowed < targetAlpha) {
        targetAlpha = maxAlphaAllowed;
    } else {
        f32 minAlpha = -tuning->m_fMaxAlphaDown;
        if (targetAlpha < minAlpha) {
            targetAlpha = minAlpha;
        }
    }

    f32 alphaEase = PowF(tuning->m_fAlphaPow, CTimer::GetTimeStep());
    f32 alphaStep = tuning->m_fAlphaStep * CTimer::GetTimeStep();
    f32 alphaDelta = (1.0f - alphaEase) * (targetAlpha - Alpha);
    if (alphaDelta > alphaStep) {
        alphaDelta = alphaStep;
    } else if (alphaDelta < -alphaStep) {
        alphaDelta = -alphaStep;
    }

    f32 lookLR = static_cast<f32>(-FUN_00286af0(pad));
    f32 lookUD = static_cast<f32>(FUN_00286b20(pad));
    f32 betaStick = AbsF(lookLR) * lookLR * 4.9000002e-05f * 0.0008928572f * FOV;
    f32 alphaStick = AbsF(lookUD) * lookUD * 4.9000002e-05f * 0.0005357144f * FOV;
    if (DirectionWasLooking != 3) {
        betaStick = 0.0f;
        alphaStick = 0.0f;
    }

    if (camSetArrPos < 2) {
        if (AbsF(static_cast<f32>(pad->GetSteeringUpDown())) > 125.0f &&
            AbsF(static_cast<f32>(pad->GetSteeringLeftRight())) < 20.0f &&
            car->m_pDriver != NULL &&
            car->m_pDriver->m_nPedState == 0x37) {
            f32 steer = static_cast<f32>(pad->GetSteeringUpDown());
            alphaStick += AbsF(steer) * steer * 2.4500001e-05f * 0.0005357144f * FOV;
        }
    }
    if (camSetArrPos == 7) {
        if (AbsF(static_cast<f32>(pad->GetSteeringUpDown())) > 125.0f &&
            AbsF(static_cast<f32>(pad->GetSteeringLeftRight())) < 20.0f) {
            f32 steer = static_cast<f32>(pad->GetSteeringUpDown());
            alphaStick += AbsF(steer) * steer * 2.4500001e-05f * 0.0005357144f * FOV;
        }
    }

    if (modelIndex == 0xf6) {
        alphaStick = 0.0f;
        betaStick = 0.0f;
    }
    if (alphaStick > 0.0f) {
        alphaStick *= 0.5f;
    }

    f32 stickScale = tuning->m_fStickScale;
    f32 alphaSpeedTarget = alphaStick * stickScale;
    f32 speedPow = PowF(tuning->m_fSpeedPow, CTimer::GetTimeStep());
    betaSpeedTarget += betaStick * stickScale;
    f32 speedLimit = tuning->m_fSpeedLimit;
    if (betaSpeedTarget > speedLimit) {
        betaSpeedTarget = speedLimit;
    } else if (betaSpeedTarget < -speedLimit) {
        betaSpeedTarget = -speedLimit;
    }
    f32 newBetaSpeed = speedPow * BetaSpeed + (1.0f - speedPow) * betaSpeedTarget;
    BetaSpeed = newBetaSpeed;
    if (AbsF(newBetaSpeed) < D_00487E7C) {
        BetaSpeed = 0.0f;
    }
    Beta += BetaSpeed * CTimer::GetTimeStep();

    if (TheCamera.m_bJustCameOutOfGarage != 0) {
        f32 invHeading = CVectorAtan2(Front.y, Front.x);
        if (invHeading < 0.0f) {
            invHeading += 6.2831855f;
        }
        Beta = invHeading + 3.1415927f;
    }
    Beta = CGeneral::LimitRadianAngle(Beta);
    if (Beta < 0.0f) {
        Beta += 6.2831855f;
    }

    if (camSetArrPos < 3 && targetAlpha < Alpha && finalNewDistance <= source1Dist) {
        u8 wheelsOnGround = 0;
        if (car->m_vehType == 0) {
            wheelsOnGround = static_cast<CAutomobile*>(car)->m_nWheelsOnGround;
        } else if (car->m_vehType == 6) {
            wheelsOnGround = static_cast<CBike*>(car)->m_nWheelsOnGround;
        }
        if (wheelsOnGround > 1) {
            alphaSpeedTarget += (targetAlpha - Alpha) * D_00487E80;
        }
    }

    f32 newAlphaSpeed = speedPow * AlphaSpeed +
                        (1.0f - speedPow) * alphaSpeedTarget;
    AlphaSpeed = newAlphaSpeed;
    f32 alphaSpeedLimit = speedLimit;
    if (alphaSpeedTarget > 0.0f) {
        alphaSpeedLimit *= 0.5f;
    }
    if (newAlphaSpeed > alphaSpeedLimit) {
        AlphaSpeed = alphaSpeedLimit;
    } else if (newAlphaSpeed < -alphaSpeedLimit) {
        AlphaSpeed = -alphaSpeedLimit;
    }
    if (AbsF(AlphaSpeed) < D_00487E84) {
        AlphaSpeed = 0.0f;
    }

    f32 alphaAdvance = AlphaSpeed * CTimer::GetTimeStep();
    f32 newAlpha = Alpha + alphaDelta;
    Alpha = newAlpha;
    if (newAlpha > maxAlphaAllowed) {
        Alpha = maxAlphaAllowed;
        AlphaSpeed = 0.0f;
    } else if (newAlpha < -tuning->m_fMaxAlphaDown) {
        Alpha = -tuning->m_fMaxAlphaDown;
        AlphaSpeed = 0.0f;
    }

    if (car->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI &&
        car->GetHeightAboveGround() < 1.5f) {
        if (Alpha > 0.18f) {
            Alpha = 0.18f;
            AlphaSpeed = 0.0f;
        }
    }

    f32 alphaForSnap = Alpha;
    if (AbsF(D_00487E88 - alphaForSnap) < D_00487E90) {
        Alpha = D_00487E88;
    }
    D_00487E88 = Alpha;
    if (AbsF(D_00487E8C - Beta) < D_00487E94) {
        Beta = D_00487E8C;
    }
    D_00487E8C = Beta;

    s32 avoidCollision = 0;
    f32 sourcePitch = targetAlpha + alphaAdvance + zoomModeAlphaOffset;

    f32 cosBeta2 = GameCos(Beta);
    f32 cosAlpha3 = GameCos(Alpha);
    f32 frontX2 = -cosBeta2 * cosAlpha3;
    f32 sinBeta2 = GameSin(Beta);
    f32 cosAlpha4 = GameCos(Alpha);
    f32 frontY2 = -sinBeta2 * cosAlpha4;
    f32 sinAlpha2 = GameSin(Alpha);
    Front.x = frontX2;
    Front.y = frontY2;
    Front.z = sinAlpha2;
    Front.pad = targetCoors.pad;
    FUN_002924a0(this);
    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;

    Source = targetCoors - finalNewDistance * Front;
    Source.pad = targetCoors.pad;
    m_cvecTargetCoorsForFudgeInter = targetCoors;
    m_vecSourcePoint2 = m_vecSourcePoint0;

    f32 dirCosBeta0 = GameCos(Beta);
    f32 dirCosPitch0 = GameCos(sourcePitch);
    f32 dirX0 = -dirCosBeta0 * dirCosPitch0;
    f32 dirSinBeta0 = GameSin(Beta);
    f32 dirCosPitch0b = GameCos(sourcePitch);
    f32 dirY0 = -dirSinBeta0 * dirCosPitch0b;
    f32 dirSinPitch0 = GameSin(sourcePitch);
    m_vecSourcePoint0.x = targetCoors.x - nextDistance * dirX0;
    m_vecSourcePoint0.y = targetCoors.y - nextDistance * dirY0;
    m_vecSourcePoint0.z = targetCoors.z - nextDistance * dirSinPitch0;
    m_vecSourcePoint0.pad = targetCoors.pad;

    f32 dirCosBeta1 = GameCos(Beta);
    f32 dirCosPitch1 = GameCos(sourcePitch);
    f32 dirX1 = -dirCosBeta1 * dirCosPitch1;
    f32 dirSinBeta1 = GameSin(Beta);
    f32 dirCosPitch1b = GameCos(sourcePitch);
    f32 dirY1 = -dirSinBeta1 * dirCosPitch1b;
    f32 dirSinPitch1 = GameSin(sourcePitch);
    m_vecSourcePoint1.x = targetCoors.x - finalNewDistance * dirX1;
    m_vecSourcePoint1.y = targetCoors.y - finalNewDistance * dirY1;
    m_vecSourcePoint1.z = targetCoors.z - finalNewDistance * dirSinPitch1;
    m_vecSourcePoint1.pad = targetCoors.pad;

    f32 speedEase = PowF(0.99f, CTimer::GetTimeStep());
    D_00487E98 = speedEase * D_00487E98 +
                 (1.0f - speedEase) * car->m_vecFrictionMoveSpeed.Magnitude();
    if (D_00487E98 < 0.1f) {
        avoidCollision = 1;
    }

    CWorld_pIgnoreEntity = CamTargetEntity;
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    if (CWorld_ProcessLineOfSight(&targetCoors, &Source, &colPoint, &hitEntity,
                     1, avoidCollision, 0, 1, 0, 1, 1, 0, 0) != 0) {
        CVectorPad colDelta = targetCoors - colPoint.m_vecPosition;
        f32 colDist = colDelta.Magnitude();
        if (!hitEntity->IsPed() || finalNewDistance - colDist <= 0.2125f) {
            Source = colPoint.m_vecPosition;
            if (colDist < 0.41250002f) {
                RwCameraSetNearClipPlane(MaxF(colDist - 0.3f, 0.05f), Scene_camera);
            }
        } else {
            CWorld_pIgnoreEntity = hitEntity;
            if (CWorld_ProcessLineOfSight(&colPoint.m_vecPosition, &Source, &colPoint, &hitEntity,
                             1, avoidCollision, 0, 1, 0, 1, 1, 0, 0) == 0) {
                RwCameraSetNearClipPlane(MinF((finalNewDistance - colDist) - 0.35f, 0.9f), Scene_camera);
            } else {
                CVectorPad dir = targetCoors - colPoint.m_vecPosition;
                Source = colPoint.m_vecPosition;
                f32 colDist2 = dir.Magnitude();
                if (colDist2 < 0.41250002f) {
                    RwCameraSetNearClipPlane(MaxF(colDist2 - 0.3f, 0.05f), Scene_camera);
                }
            }
        }
    }
    CWorld_pIgnoreEntity = NULL;

    f32 tanHalfFov = Tan(FOV * 0.008726647f);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    MenuPrefs_GetWidescreen(gpMenuPrefs);
    f32 radiusCoeff = tanHalfFov * 1.1f * CDraw_ms_fAspectRatio;
    f32 nearClip = RwCameraGetNearClipPlane(Scene_camera);
    CVectorPad probe;
    probe.x = Source.x + nearClip * Front.x;
    probe.y = Source.y + nearClip * Front.y;
    probe.z = Source.z + nearClip * Front.z;
    probe.pad = Source.pad;
    if (CWorld_TestSphereAgainstWorld(nearClip * radiusCoeff, &probe, 0, 1, 1, 0, 1, 0, 1) != 0) {
        s32 iteration = 0;
        f32 moveFactor = 0.3f;
        do {
            CVectorPad toTarget;
            toTarget.x = gTempColPoint.x - Source.x;
            toTarget.y = gTempColPoint.y - Source.y;
            toTarget.z = gTempColPoint.z - Source.z;
            f32 dot = DotProduct(toTarget, Front);
            CVectorPad perp = toTarget - Front * dot;
            f32 newNear = perp.Magnitude() / radiusCoeff;
            if (newNear > nearClip) {
                newNear = nearClip;
            }
            if (newNear < 0.1f) {
                newNear = 0.1f;
            }
            if (newNear < nearClip) {
                RwCameraSetNearClipPlane(newNear, Scene_camera);
            }
            if (newNear == 0.1f) {
                CVectorPad shift = targetCoors - Source;
                Source.x += shift.x * moveFactor;
                Source.y += shift.y * moveFactor;
                Source.z += shift.z * moveFactor;
                Source.pad = targetCoors.pad;
            }
            iteration++;
            nearClip = RwCameraGetNearClipPlane(Scene_camera);
            f32 tanFov = Tan(FOV * 0.008726647f);
            probe.x = Source.x + nearClip * Front.x;
            probe.y = Source.y + nearClip * Front.y;
            probe.z = Source.z + nearClip * Front.z;
            probe.pad = Source.pad;
            if (CWorld_TestSphereAgainstWorld(nearClip * tanFov, &probe, 0, 1, 1, 0, 1, 0, 1) == 0) {
                break;
            }
            if (iteration > 5) {
                break;
            }
        } while (true);
    }

    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    FUN_004792c0(this);
    FUN_002a5590(this, reinterpret_cast<const CVector*>(&CameraTarget));
    Front = targetCoors - Source;
    Front.pad = targetCoors.pad;
    FUN_002924a0(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029faf0);
#endif

#ifdef NON_MATCHING
void CCam::ProcessPedsDeadBaby(void) {
    CEntity* targetEntity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
    CVectorPad targetCoors;

    if (targetEntity->IsPed()) {
        CPed* ped = static_cast<CPed*>(targetEntity);
        if (ped->m_pRwObject != NULL) {
            ped->m_pedIK.GetComponentPosition(targetCoors, 1);
        } else {
            targetCoors = targetEntity->GetPosition();
        }
    } else if (targetEntity->IsVehicle()) {
        targetCoors = targetEntity->GetPosition();
        CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[targetEntity->m_nModelIndex];
        targetCoors.z += modelInfo->GetColModel()->m_boundBox.m_vecMax.z;
    } else {
        return;
    }

    CVectorPad camPos;

    if (ResetStatics == 0) {
        camPos = Source;

        CVectorPad probe = camPos;
        probe.z += 0.2f;
        if (CWorld_TestSphereAgainstWorld(0.3f, &probe, TheCamera.m_pTargetEntity, 1, 1, 0, 1, 0, 1) == 0) {
            camPos.z += CTimer::ms_fTimeStep * 0.04f;
        }

        CEntity* entity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
        CVectorPad right = CrossProduct(entity->GetForward(), CVectorPad(0.0f, 0.0f, 1.0f));
        right.z = 0.0f;
        right.Normalise();

        f32 elapsed = (f32)(u32)(CTimer::m_snTimeInMilliseconds - TheCamera.m_uiTimeLastChange);
        f32 waftScalar = (elapsed < 1000.0f ? elapsed : 1000.0f) *
                         GameSin(elapsed * 0.0016666667f) * 0.001f;

        CVectorPad waftPos;
        waftPos.x = targetCoors.x + waftScalar * (right.x + right.x);
        waftPos.y = targetCoors.y + waftScalar * (right.y + right.y);
        waftPos.z = camPos.z;

        CVectorPad waftFront = waftPos - camPos;
        waftFront.Normalise();

        Front = CVectorPad(0.0f, 0.0f, -1.0f);
        Front.Normalise();

        f32 angle = (elapsed * 0.0002f + elapsed * 0.0002f) * 3.1415927f;
        f32 cosAngle = GameCos(angle);
        f32 sinAngle = GameSin(angle);
        right = CVectorPad(
            cosAngle * right.x - sinAngle * right.y,
            sinAngle * right.x + cosAngle * right.y,
            right.z);

        Up = CrossProduct(right, Front);
        Up.Normalise();
    } else {
        TheCamera.m_uiTimeLastChange = CTimer::m_snTimeInMilliseconds;
        camPos = targetCoors;
        camPos.z += 2.0f;

        f32 waterZ = 0.0f;
        if (FUN_0026f108(targetCoors.x, targetCoors.y, camPos.z, &waterZ) != 0) {
            if (camPos.z < waterZ + 1.5f) {
                camPos.z = waterZ + 1.5f;
            }
        }

        CEntity* entity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
        CVectorPad right = CrossProduct(entity->GetForward(), CVectorPad(0.0f, 0.0f, 1.0f));
        right.z = 0.0f;
        right.Normalise();

        Front = targetCoors - camPos;
        Front.Normalise();
        Up = CrossProduct(right, Front);
        Up.Normalise();
        ResetStatics = 0;
    }

    Source = camPos;
    CVectorPad origSource = Source;
    CCamera_AvoidTheGeometry(FOV, &TheCamera, &origSource, &targetCoors, &Source);
    TheCamera.m_bMoveCamToAvoidGeom = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a1de0);
#endif

#ifdef NON_MATCHING
// Rotate cam behind the car when the car is moving forward
bool CCam::RotCamIfInFrontCar(const CVectorPad& TargetCoors, f32 TargetOrientation) {
    CPhysical* phys = static_cast<CPhysical*>(CamTargetEntity);
    f32 BetaMaxSpeed = 0.15f;
    f32 BetaAcceleration = 0.007f;
    bool MovingForward = false;
    const f32 MaxDiffBeta = 2.7925268f; // DEGTORAD(160.0f)

    f32 ForwardSpeed = DotProduct(phys->GetForward(), phys->GetSpeed(CVectorPad(0.0f, 0.0f, 0.0f)));
    if (ForwardSpeed > 0.02f) {
        MovingForward = true;
    }

    if (phys->IsVehicle() && (phys->m_nModelIndex == 0x113 || phys->m_nModelIndex == -0x3e3)) {
        BetaMaxSpeed = 0.1f;
        BetaAcceleration = 0.003f;
        CVectorPad speed = phys->GetSpeed(CVectorPad(0.0f, 0.0f, 0.0f));
        speed.z = 0.0f;
        if (50.0f * speed.Magnitude() > 3.13f) {
            TargetOrientation = CVectorAtan2(speed.y, speed.x);
            if (TargetOrientation < 0.0f) {
                TargetOrientation += 6.2831855f;
            }
        }
    }

    f32 Dist = (Source - TargetCoors).Magnitude2D();
    f32 DeltaBeta = CGeneral::LimitRadianAngle(TargetOrientation - Beta);
    if (AbsF(DeltaBeta) > 3.1415927f - MaxDiffBeta &&
        MovingForward &&
        TheCamera.m_uiTransitionState == 0) {
        m_bFixingBeta = 1;
    }

    if (CPad::GetPad(0)->GetLookBehindForCar() == 0) {
        if (CPad::GetPad(0)->GetLookBehindForPed() == 0) {
            if (CPad::GetPad(0)->GetLookLeft() == 0) {
                if (CPad::GetPad(0)->GetLookRight() == 0) {
                    if (DirectionWasLooking != 3) {
                        TheCamera.m_bCamDirectlyInFront = 1;
                    }
                }
            }
        }
    }

    if (m_bFixingBeta == 0 &&
        TheCamera.m_bUseTransitionBeta == 0 &&
        TheCamera.m_bCamDirectlyInFront == 0 &&
        TheCamera.m_bCamDirectlyBehind == 0) {
        return false;
    }

    bool SetBeta = false;
    if (TheCamera.m_bCamDirectlyInFront == 1 ||
        TheCamera.m_bCamDirectlyBehind == 1 ||
        TheCamera.m_bUseTransitionBeta == 1) {
        SetBeta = (&TheCamera.Cams[TheCamera.ActiveCam] == this);
    }

    if (m_bFixingBeta != 0 || SetBeta) {
        WellBufferMe(TargetOrientation, BetaMaxSpeed, BetaAcceleration, &Beta, &BetaSpeed, 1);

        if (TheCamera.m_bCamDirectlyInFront == 1 &&
            &TheCamera.Cams[TheCamera.ActiveCam] == this) {
            Beta = TargetOrientation;
        }
        if (TheCamera.m_bCamDirectlyBehind == 1 &&
            &TheCamera.Cams[TheCamera.ActiveCam] == this) {
            Beta = TargetOrientation + 3.1415927f;
        }
        if (TheCamera.m_bUseTransitionBeta != 0 &&
            &TheCamera.Cams[TheCamera.ActiveCam] == this) {
            Beta = m_fTransitionBeta;
        }

        f32 cosBeta = GameCos(Beta);
        f32 sinBeta = GameSin(Beta);
        Source.x = TargetCoors.x + Dist * -cosBeta;
        Source.y = TargetCoors.y + Dist * -sinBeta;

        DeltaBeta = CGeneral::LimitRadianAngle(TargetOrientation - Beta);
        if (AbsF(DeltaBeta) < 0.03490659f) {
            m_bFixingBeta = 0;
        }
    }

    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2868);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CCam::Using3rdPersonMouseCam(void) {
    if (!D_00488EB4) {
        return false;
    }
    if (Mode == MODE_FOLLOWPED) {
        return true;
    }
    if (!TheCamera.m_bPlayerIsInGarage) {
        return false;
    }
    if (FindPlayerPed() == NULL) {
        return false;
    }
    if (FindPlayerPed()->m_nPedState == CPed::PED_DRIVING) {
        return false;
    }
    if (Mode == MODE_TOPDOWN) {
        return false;
    }
    if (CamTargetEntity != FindPlayerPed()) {
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2e30);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCam::ProcessSpecialHeightRoutines(void) {
    const f32 kNearPedRadius = 2.1f;
    const f32 kCarProbeAngle = 0.48869222f; // DEGTORAD(28.0f)

    bool standingOnBoat = false;

    CEntity* cameraTarget = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
    CVectorPad* gameCamPos = GetGameCamPosition(&TheCamera);

    f32 toTargetX = cameraTarget->GetPosition().x - gameCamPos->x;
    f32 toTargetY = cameraTarget->GetPosition().y - gameCamPos->y;
    f32 distOnGround = CVectorSqrt(toTargetX * toTargetX + toTargetY * toTargetY);
    f32 betaAngle = CVectorAtan2(toTargetY, toTargetX);
    if (betaAngle < 0.0f) {
        betaAngle += 6.2831855f;
    }

    CPed* player = gPlayers[PlayerInFocus].m_pPed;
    if (distOnGround > 10.0f) {
        distOnGround = 10.0f;
    }

    CEntity* camTarget = CamTargetEntity;
    if (camTarget == NULL || !camTarget->IsPed()) {
        return;
    }

    if (FindPlayerPed()->m_pCurSurface != NULL &&
        FindPlayerPed()->m_pCurSurface->IsVehicle()) {
        CVehicle* surface = static_cast<CVehicle*>(FindPlayerPed()->m_pCurSurface);
        if (surface->m_vehType == 1) {
            standingOnBoat = true;
        } else if (static_cast<CVehicle*>(FindPlayerPed()->m_pCurSurface)->m_vehType == 2) {
            standingOnBoat = true;
        }
    }

    CVectorPad* camPos = GetGameCamPosition(&TheCamera);
    f32 camPosZ = camPos->z - m_fCamBufferedHeight;
    s16 camMode = Mode;

    if (camMode == MODE_FOLLOWPED || camMode == MODE_FIGHT_CAM || camMode == MODE_PILLOWS_PAPS) {
        f32 foundPedZ = -100.0f;

        for (s32 i = 0; i < player->m_nNumNearPeds; i++) {
            CPed* nearPed = player->m_apNearPeds[i];
            if (nearPed == NULL) {
                continue;
            }
            if (nearPed->m_nPedState == CPed::PED_DEAD) {
                continue;
            }

            const CVectorPad& nearPos = nearPed->GetPosition();
            f32 dx = nearPos.x - camPos->x;
            f32 dy = nearPos.y - camPos->y;
            f32 dz = nearPos.z - camPosZ;
            if (AbsF(dz) < 1.0f) {
                f32 distSq = dx * dx + dy * dy + dz * dz;
                if (distSq < kNearPedRadius * kNearPedRadius) {
                    if (nearPos.z > foundPedZ) {
                        foundPedZ = nearPos.z;
                    }
                } else {
                    f32 dist = CVectorSqrt(distSq);
                    f32 invDist = 1.0f / dist;
                    dx *= invDist;
                    dy *= invDist;
                    dz *= invDist;

                    const CVectorPad& playerSpeed = player->m_vecFrictionMoveSpeed;
                    f32 frontSpeed = Front.x * playerSpeed.x +
                                     Front.y * playerSpeed.y +
                                     Front.z * playerSpeed.z;
                    f32 diffX = frontSpeed * Front.x - nearPed->m_vecFrictionMoveSpeed.x;
                    f32 diffY = frontSpeed * Front.y - nearPed->m_vecFrictionMoveSpeed.y;
                    f32 diffZ = frontSpeed * Front.z - nearPed->m_vecFrictionMoveSpeed.z;
                    f32 speedDiff = diffX * dx + diffY * dy + diffZ * dz;

                    if (speedDiff > 0.01f) {
                        if ((m_fPedBetweenCameraHeightOffset > 0.0f &&
                             (dist - kNearPedRadius) / speedDiff < 75.0f) ||
                            (m_fPedBetweenCameraHeightOffset <= 0.0f &&
                             (dist - kNearPedRadius) / speedDiff < 7.5f)) {
                            if (nearPos.z > foundPedZ) {
                                foundPedZ = nearPos.z;
                            }
                        }
                    }
                }
            }
        }

        if (foundPedZ > -99.0f) {
            f32 pedZDist = 0.0f;
            if (player->GetPosition().z < foundPedZ) {
                pedZDist = foundPedZ - player->GetPosition().z;
            }

            if (camMode == MODE_FOLLOWPED) {
                f32 offset = 0.0f;
                if (TheCamera.PedZoomIndicator == 1.0f &&
                    player->m_nPedState != 0x3D && player->m_nPedState != 0x3B) {
                    offset = pedZDist + 0.45f;
                }
                if (TheCamera.PedZoomIndicator == 2.0f || TheCamera.PedZoomIndicator == 1.0f) {
                    offset = pedZDist + 0.35f;
                }
                if (TheCamera.PedZoomIndicator == 3.0f) {
                    offset = pedZDist + 0.25f;
                }
                m_fPedBetweenCameraHeightOffset = offset + 1.3f;
            } else if (camMode == MODE_FIGHT_CAM) {
                m_fPedBetweenCameraHeightOffset = pedZDist + 0.5f + 1.3f;
            } else if (camMode == MODE_PILLOWS_PAPS) {
                m_fPedBetweenCameraHeightOffset = pedZDist + 0.45f + 1.3f;
            }
        } else {
            m_fPedBetweenCameraHeightOffset = 0.0f;
        }
    }

    if (m_bCollisionChecksOn && (camMode == MODE_FOLLOWPED || camMode == MODE_FIGHT_CAM)) {
        bool foundCar = false;
        f32 highestCar = 0.0f;
        f32 testDist = distOnGround + 1.25f;
        if (m_fDimensionOfHighestNearCar > 0.0f) {
            testDist += 0.3f;
        }

        CEntity* hitEntity = NULL;
        CColPoint colPoint;
        const CVectorPad& targetPos = camTarget->GetPosition();
        CVectorPad testBase = targetPos;
        testBase.z -= 0.15f;

        f32 cosAngle = GameCos(betaAngle);
        f32 sinAngle = GameSin(betaAngle);
        CVectorPad testPoint(testBase.x - testDist * cosAngle,
                             testBase.y - testDist * sinAngle,
                             testBase.z);
        if (CWorld::ProcessLineOfSight(&targetPos, &testPoint, &colPoint, &hitEntity,
                                       0, 1, 0, 0, 0, 0, 0, 0, 0) &&
            hitEntity->IsVehicle()) {
            foundCar = true;
            highestCar = CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.z -
                         CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMin.z;
        }

        cosAngle = GameCos(betaAngle + kCarProbeAngle);
        sinAngle = GameSin(betaAngle + kCarProbeAngle);
        testPoint = CVectorPad(testBase.x - testDist * cosAngle,
                               testBase.y - testDist * sinAngle,
                               testBase.z);
        if (CWorld::ProcessLineOfSight(&targetPos, &testPoint, &colPoint, &hitEntity,
                                       0, 1, 0, 0, 0, 0, 0, 0, 0) &&
            hitEntity->IsVehicle()) {
            f32 height = CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.z -
                         CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMin.z;
            if (foundCar) {
                if (height > highestCar) {
                    highestCar = height;
                }
            } else {
                foundCar = true;
                highestCar = height;
            }
        }

        cosAngle = GameCos(betaAngle - kCarProbeAngle);
        sinAngle = GameSin(betaAngle - kCarProbeAngle);
        testPoint = CVectorPad(testBase.x - testDist * cosAngle,
                               testBase.y - testDist * sinAngle,
                               testBase.z);
        if (CWorld::ProcessLineOfSight(&targetPos, &testPoint, &colPoint, &hitEntity,
                                       0, 1, 0, 0, 0, 0, 0, 0, 0) &&
            hitEntity->IsVehicle()) {
            f32 height = CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.z -
                         CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMin.z;
            if (foundCar) {
                if (height > highestCar) {
                    highestCar = height;
                }
            } else {
                foundCar = true;
                highestCar = height;
            }
        }

        if (foundCar) {
            m_fDimensionOfHighestNearCar = highestCar + 0.1f;
            if (camMode == MODE_FIGHT_CAM) {
                m_fDimensionOfHighestNearCar += 0.75f;
            }
        } else {
            m_fDimensionOfHighestNearCar = 0.0f;
        }
    }

    if (standingOnBoat) {
        m_fPedBetweenCameraHeightOffset = 0.0f;
        m_fDimensionOfHighestNearCar = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2ed0);
#endif

#ifdef NON_MATCHING
void CCam::Process_LightHouse(const CVectorPad& CameraTarget, f32, f32, f32) {
    Source = CameraTarget;
    Source.x = 474.3f;
    Source.y = -1717.6f;

    s32 camMode;
    if (CameraTarget.z > 57.0f && (CameraTarget - Source).Magnitude2D() > 3.2f) {
        // Outside at top
        if (D_00487E04 > 0.0f) {
            D_00487E04 -= ms_fTimeStep;
            camMode = 1;
        } else {
            D_00487E04 = -24.0f;
            camMode = 2;
        }
    } else if (CameraTarget.z > 57.0f) {
        // Inside at top
        if (D_00487E04 < 0.0f) {
            D_00487E04 += ms_fTimeStep;
            camMode = 2;
        } else {
            D_00487E04 = 24.0f;
            camMode = 1;
        }
    } else {
        D_00487E04 = 0.0f;
        camMode = 0;
    }

    if (camMode == 2) {
        Source.z = 57.5f;
        Front = Source - CameraTarget;
        Front.Normalise();
        Source.x = CameraTarget.x - 5.0f * Front.x;
        Source.y = CameraTarget.y - 5.0f * Front.y;
    } else if (camMode == 1) {
        Front = CameraTarget - Source;
        Front.Normalise();
        Source.x = CameraTarget.x - 2.0f * Front.x;
        Source.y = CameraTarget.y - 2.0f * Front.y;
    } else {
        Source.z += 4.0f;
        Front = CameraTarget - Source;
        Front.Normalise();
        Source = Source - Front * 4.0f;
        if (Source.z > 55.0f) {
            Source.z = 55.0f;
        }
        Front = CameraTarget - Source;
    }

    m_cvecTargetCoorsForFudgeInter = CameraTarget;
    FUN_002924a0(this);

    Up = CVectorPad(0.0f, 0.0f, 1.0f) + m_cvecCamFixedModeUpOffSet;
    Up.Normalise();
    CVectorPad right = CrossProduct(Front, Up);
    right.Normalise();
    Up = CrossProduct(right, Front);

    FOV = 70.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a39b0);
#endif

#ifdef NON_MATCHING
bool CCam::GetLookOverShoulderPos(CEntity* Target, CPed* Cop,
                                  const CVectorPad& TargetCoors, CVectorPad& SourceOut) {
    if (Target == NULL || Cop == NULL) {
        return false;
    }

    CVectorPad CopCoors = Cop->GetPosition();
    CVectorPad CopToTarget = TargetCoors - CopCoors;
    CVectorPad Side = CrossProduct(CopToTarget, CVectorPad(0.0f, 0.0f, 1.0f));
    Side.Normalise();
    CopCoors = CopCoors + Side * 3.0f;
    CopToTarget.Normalise();
    if (CopToTarget.z < -0.7071f) {
        CopToTarget.z = -0.7071f;
        f32 GroundDist = CopToTarget.Magnitude2D();
        if (GroundDist > 0.0f) {
            CopToTarget.x *= 0.7071f / GroundDist;
            CopToTarget.y *= 0.7071f / GroundDist;
        }
        CopToTarget.Normalise();
    } else if (CopToTarget.z > 0.0f) {
        CopToTarget.z = 0.0f;
        CopToTarget.Normalise();
    }

    CopCoors = CopCoors - CopToTarget * 5.0f;
    CopToTarget = TargetCoors - CopCoors;
    f32 Dist = CopToTarget.Magnitude();
    if (Dist < 8.0f && Dist > 0.0f) {
        CopToTarget *= 8.0f / Dist;
    }
    SourceOut = TargetCoors - CopToTarget;
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a40e0);
#endif

#ifdef NON_MATCHING
bool CCam::GetLookAlongGroundPos(CEntity* Target, CPed* Cop,
                                 const CVectorPad& TargetCoors, CVectorPad& SourceOut) {
    if (Target == NULL || Cop == NULL) {
        return false;
    }

    CVectorPad Dir(TargetCoors.x - Cop->GetPosition().x,
                   TargetCoors.y - Cop->GetPosition().y, 0.0f);
    Dir.Normalise();

    SourceOut.x = TargetCoors.x + Dir.x * 5.0f + Dir.y * 10.0f;
    SourceOut.y = TargetCoors.y + Dir.y * 5.0f - Dir.x * 10.0f;
    SourceOut.z = TargetCoors.z + 5.0f;

    s32 foundGround = 0;
    f32 groundZ = CWorld::FindGroundZFor3DCoord(SourceOut.x, SourceOut.y, SourceOut.z, &foundGround);
    if (foundGround != 0) {
        SourceOut.z = groundZ + 0.7f;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4538);
#endif

#ifdef NON_MATCHING
// Model index values for the lamp post, street light and traffic light objects.
struct tLampPostModelIndices {
    u8 m_pad00[0x06];
    u16 m_nTrafficLightsMiami;            // 0x06
    u16 m_nTrafficLightsTwoVertical;      // 0x08
    u16 m_nSingleStreetLights1;           // 0x0A
    u16 m_nSingleStreetLights2;           // 0x0C
    u16 m_nSingleStreetLights3;           // 0x0E
    u8 m_pad10[0x02];
    u16 m_nStreetLamp1;                   // 0x12
    u16 m_nStreetLamp2;                   // 0x14
    u8 m_pad16[0xB8 - 0x16];
    u16 m_nBollardLight;                  // 0xB8
    u8 m_padBA[0xE2 - 0xBA];
    u16 m_nMLampPost;                     // 0xE2
    u8 m_padE4[0xE8 - 0xE4];
    u16 m_nTelPole02;                     // 0xE8
};

static inline bool IsLampPostModel(s16 model) {
    const tLampPostModelIndices* indices =
        reinterpret_cast<const tLampPostModelIndices*>(gpModelIndices);
    return model == indices->m_nSingleStreetLights1 ||
           model == indices->m_nSingleStreetLights2 ||
           model == indices->m_nSingleStreetLights3 ||
           model == indices->m_nBollardLight ||
           model == indices->m_nMLampPost ||
           model == indices->m_nStreetLamp1 ||
           model == indices->m_nStreetLamp2 ||
           model == indices->m_nTelPole02 ||
           model == indices->m_nTrafficLightsMiami ||
           model == indices->m_nTrafficLightsTwoVertical;
}

bool CCam::GetLookFromLampPostPos(CEntity* target, CPed* cop,
                                  const CVectorPad& targetCoors, CVectorPad& sourceOut) {
    (void)target;
    (void)cop;
    s16 numObjects;
    CEntity* objects[16];
    CEntity* nearestLampPost = NULL;
    CWorld_FindObjectsInRange(30.0f, &targetCoors, 1, &numObjects, 15, objects,
                 0, 0, 0, 1, 1, 0);
    f32 nearestDist = 10000.0f;
    for (s32 i = 0; i < numObjects; i++) {
        CEntity* object = objects[i];
        if (!object->GetIsStatic() || object->GetUp().z <= 0.9f) {
            continue;
        }
        if (!IsLampPostModel(object->m_nModelIndex)) {
            continue;
        }
        f32 dist = (object->GetPosition() - targetCoors).Magnitude2D();
        if (AbsF(17.0f - dist) < nearestDist) {
            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[object->m_nModelIndex];
            CVectorPad testStart = modelInfo->GetColModel()->m_boundBox.m_vecMax;
            testStart = object->GetMatrix() * testStart;
            CVectorPad testEnd = testStart - targetCoors;
            testEnd.Normalise();
            testEnd += targetCoors;
            if (CWorld::GetIsLineOfSightClear(&testStart, &testEnd, 1, 0, 0, 0, 0, 1, 1, 0)) {
                nearestDist = AbsF(17.0f - dist);
                nearestLampPost = object;
                sourceOut = testStart;
            }
        }
    }
    return nearestLampPost != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4740);
#endif

#ifdef NON_MATCHING
// Places the circle camera four units in front of its target at the current clock angle.
void CCam::Process_Circle(const CVectorPad& CameraTarget, f32, f32, f32) {
    FOV = 70.0f;

    f32 cosPitch = GameCos(0.7f);
    f32 angle = (f32)(CTimer::GetTimeInMilliseconds() & 0xfff) * 0.0015339808f;
    Front.x = cosPitch * GameSin(angle);

    cosPitch = GameCos(0.7f);
    angle = (f32)(CTimer::GetTimeInMilliseconds() & 0xfff) * 0.0015339808f;
    Front.y = cosPitch * GameCos(angle);
    Front.z = -GameSin(0.7f);

    Source.x = CameraTarget.x - Front.x * 4.0f;
    Source.y = CameraTarget.y - Front.y * 4.0f;
    Source.z = CameraTarget.z - Front.z * 4.0f + 1.0f;
    FUN_002924a0(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4b50);
#endif

#ifdef NON_MATCHING
f32 CCam::GetNearClipMargin() {
    f32 tanHalfFov = Tan(FOV * 0.008726647f);
    f32 nearClip = RwCameraGetNearClipPlane(Scene_camera);
    return (nearClip * tanHalfFov) * 1.15f;
}
#else
extern "C" f32 FUN_002a4d38(u8* self) {
    f32 a = Tan(*(f32*)(self + 0x134) * 0.008726647f);
    f32 b = RwCameraGetNearClipPlane(Scene_camera);
    return (b * a) * 1.15f;
}
#endif

#ifdef NON_MATCHING
void CCam::AdjustNearClipForGeometry(f32 minNear) {
    for (;;) {
        f32 tanHalfFov = Tan(FOV * 0.008726647f);
        f32 nearClip = RwCameraGetNearClipPlane(Scene_camera);
        if (nearClip < minNear) {
            return;
        }
        CVectorPad probe(
            Source.x + Front.x * nearClip,
            Source.y + Front.y * nearClip,
            Source.z + Front.z * nearClip);
        if (CWorld_TestSphereAgainstWorld(nearClip * tanHalfFov * 1.15f, &probe,
                         CamTargetEntity, 1, 0, 0, 0, 0, 0) == 0) {
            return;
        }
        RwCameraSetNearClipPlane(nearClip * 0.75f, Scene_camera);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4d90);
#endif

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A4EC4);

#ifdef NON_MATCHING
// Fits the follow-ped camera's near plane against the world, pushing the
// camera probe out of collisions and shrinking the near clip when blocked.
// Keeps the last good probe in m_vecUnk90 when fitting fails.
s32 CCam::FitNearClipToWorld(const CVectorPad& targetPos, s32 mode) {
    f32 tanHalfFov = Tan(FOV * 0.008726646f);
    f32 nearClip = RwCameraGetNearClipPlane(Scene_camera);
    CVectorPad originalSource = Source;
    s32 failed = 0;
    f32 radius = 0.0f;
    CVectorPad probe;

    for (;;) {
        nearClip = RwCameraGetNearClipPlane(Scene_camera);
        radius = nearClip * tanHalfFov * 1.15f;
        probe = Source + Front * nearClip;

        s32 i = 0;
        for (;;) {
            if (CWorld_TestSphereAgainstWorld(radius, &probe, CamTargetEntity,
                             1, 0, 0, 0, 0, 0) == 0) {
                break;
            }
            probe = gTempColPoint + D_004E52D0 * (radius + 0.01f);
            if (++i == 4) {
                break;
            }
        }

        s32 blocked = 0;
        if (i == 4 &&
            CWorld_TestSphereAgainstWorld(radius, &probe, CamTargetEntity,
                         1, 0, 0, 0, 0, 0) != 0) {
            blocked = 1;
        }

        if (!blocked) {
            CColPoint colPoint;
            CEntity* hitEntity = NULL;
            if (CWorld_ProcessLineOfSight(&probe, &m_vecUnk90, &colPoint, &hitEntity,
                             1, 0, 0, 0, 0, 0, 0, 0, 0) != 0) {
                CVectorPad delta = colPoint.m_vecPosition - probe;
                if (DotProduct(delta, colPoint.m_vecNormal) > 0.0f) {
                    blocked = 1;
                }
            }
        }

        if (blocked) {
            nearClip *= 0.75f;
            if (nearClip < 0.15f) {
                failed = 1;
            } else {
                RwCameraSetNearClipPlane(nearClip, Scene_camera);
                continue;
            }
        }
        break;
    }

    bool restoreLastGood = false;
    if (failed) {
        restoreLastGood = !(m_vecUnk90.x == 0.0f &&
                            m_vecUnk90.y == 0.0f &&
                            m_vecUnk90.z == 0.0f);
    }

    if (restoreLastGood) {
        D_00487E14 = 1;
        probe = m_vecUnk90;
        nearClip = D_00514A34;
        RwCameraSetNearClipPlane(nearClip, Scene_camera);
    } else {
        m_vecUnk90 = probe;
        D_00514A38 = radius;
        D_00514A34 = RwCameraGetNearClipPlane(Scene_camera);
    }

    if (mode != 0) {
        if (mode == 1) {
            Front.x = targetPos.x - probe.x;
            Front.y = targetPos.y - probe.y;
            Front.z = targetPos.z - probe.z;
            Front.pad = probe.pad;
        } else {
            Front.x = targetPos.x - Source.x;
            Front.y = targetPos.y - Source.y;
            Front.z = targetPos.z - Source.z;
            Front.pad = probe.pad;
        }
        Front.Normalise();
        FUN_002924a0(this);
    }

    Source.x = probe.x - Front.x * nearClip;
    Source.y = probe.y - Front.y * nearClip;
    Source.z = probe.z - Front.z * nearClip;
    Source.pad = probe.pad;

    CVectorPad delta = targetPos - Source;
    if (delta.MagnitudeSqr() > 8.0f) {
        Source = originalSource;
        m_vecUnk90 = Source;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4ec8);
#endif

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A5588);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_002a5590(CCam* cam, const CVector* targetPos) {
    if (targetPos->z < -2.0f) {
        return;
    }
    f32 waterLevel = -6000.0f;
    if (CWaterLevel_GetWaterLevel(cam->Source.x, cam->Source.y, cam->Source.z, &waterLevel, 0) != 0 &&
        cam->Source.z < waterLevel + 0.5f) {
        cam->Source.z = waterLevel + 0.5f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5590);
#endif

#ifdef NON_MATCHING
void FindSplinePathPositionVector(CVectorPad* out, const f32* spline, u32 time,
                                  u32& marker) __asm__("FUN_002a5620");
void FindSplinePathPositionVector(CVectorPad* out, const f32* spline, u32 time,
                                  u32& marker) {
    u32 numFrames = (u32)FloatToInt(spline[0]);
    bool canAdvance = (((marker - 1U) / 10U) <= numFrames);
    if (!canAdvance) {
        marker = (numFrames - 1) * 10 + 1;
    }

    u32 timeDelta = (u32)FloatToInt(
        (spline[marker] - spline[marker - 10]) * 1000.0f);
    u32 endTime = (u32)FloatToInt(spline[numFrames * 10 - 9] * 1000.0f);

    if (time < endTime && timeDelta < 0x4c && canAdvance) {
        u32 markerValue = marker;
        for (;;) {
            marker = markerValue + 10;
            if (numFrames < ((markerValue + 9) / 10)) {
                marker = (numFrames - 1) * 10 + 1;
                canAdvance = false;
            }
            markerValue = marker;
            timeDelta = (u32)FloatToInt(
                (spline[markerValue] - spline[markerValue - 10]) * 1000.0f);
            if (timeDelta >= 0x4c || !canAdvance) {
                break;
            }
        }
    }

    if ((f32)timeDelta <= 0.0f) {
        timeDelta = 0;
    }
    u32 startTime = (u32)FloatToInt(spline[marker - 10] * 1000.0f);

    f32 ratio = ((f32)time - (f32)startTime) / (f32)timeDelta;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    if (endTime < time) {
        ratio = 1.0f;
    }

    f32 invRatio = 1.0f - ratio;
    f32 p0x = spline[marker - 9];
    f32 p0y = spline[marker - 8];
    f32 p0z = spline[marker - 7];
    f32 p1x = spline[marker - 3];
    f32 p1y = spline[marker - 2];
    f32 p1z = spline[marker - 1];
    f32 p2x = spline[marker + 4];
    f32 p2y = spline[marker + 5];
    f32 p2z = spline[marker + 6];
    f32 p3x = spline[marker + 1];
    f32 p3y = spline[marker + 2];
    f32 p3z = spline[marker + 3];

    if (p1x == p0x && p1y == p0y && p1z == p0z) {
        out->x = p0x + ratio * (p3x - p0x);
        out->y = p0y + ratio * (p3y - p0y);
        out->z = p0z + ratio * (p3z - p0z);
    } else {
        f32 invRatioSqr = invRatio * invRatio;
        f32 invRatioCubed = invRatioSqr * invRatio;
        f32 linearBlend = 3.0f * ratio * invRatioSqr;
        f32 quadraticBlend = 3.0f * ratio * ratio;
        f32 ratioCubed = ratio * ratio * ratio;

        out->x = invRatioCubed * p0x + linearBlend * p1x +
                 quadraticBlend * p2x * invRatio + ratioCubed * p3x;
        out->y = invRatioCubed * p0y + linearBlend * p1y +
                 quadraticBlend * p2y * invRatio + ratioCubed * p3y;
        out->z = invRatioCubed * p0z + linearBlend * p1z +
                 quadraticBlend * p2z * invRatio + ratioCubed * p3z;
    }

    out->x += D_006F4D00.x;
    out->y += D_006F4D00.y;
    out->z += D_006F4D00.z;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5620);
#endif

#ifdef NON_MATCHING
// FindSplinePathPositionFloat
void FindSplinePathPositionFloat(f32* out, const f32* spline, u32 time,
                                 u32* marker) __asm__("FUN_002a5b40");
void FindSplinePathPositionFloat(f32* out, const f32* spline, u32 time,
                                 u32* marker) {
    u32 numFrames = (u32)FloatToInt(spline[0]);
    bool canAdvance = (((*marker - 1u) >> 2) <= numFrames);
    if (!canAdvance) {
        *marker = (numFrames - 1) * 4 + 1;
    }

    f32 timeDeltaF = (spline[*marker] - spline[*marker - 4]) * 1000.0f;
    u32 timeDelta = (u32)FloatToInt(timeDeltaF);
    if (timeDelta == 0) {
        timeDeltaF = FloorF(-timeDeltaF);
        timeDelta = (u32)FloatToInt(-timeDeltaF);
    }

    u32 endTime = (u32)FloatToInt(spline[numFrames * 4 - 3] * 1000.0f);
    u32 markerValue = *marker;
    if (time < endTime && timeDelta < 0x4c) {
        if (canAdvance) {
            for (;;) {
                *marker = markerValue + 4;
                if (numFrames < ((markerValue + 3) >> 2)) {
                    *marker = (numFrames - 1) * 4 + 1;
                    canAdvance = false;
                }
                markerValue = *marker;
                timeDelta = (u32)FloatToInt(
                    (spline[markerValue] - spline[markerValue - 4]) * 1000.0f);
                if (timeDelta >= 0x4c) {
                    break;
                }
                if (!canAdvance) {
                    break;
                }
            }
        }
    }

    u32 startTime = (u32)FloatToInt(spline[*marker - 4] * 1000.0f);
    f32 ratio = ((f32)time - (f32)startTime) / (f32)timeDelta;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    if (endTime < time) {
        ratio = 1.0f;
    }

    f32 invRatio = 1.0f - ratio;
    f32 p0 = spline[*marker - 3];
    f32 p1 = spline[*marker - 1];
    f32 p2 = spline[*marker + 2];
    f32 p3 = spline[*marker + 1];
    if (p1 == p0) {
        *out = p0 + ratio * (p3 - p0);
    } else {
        *out = invRatio * invRatio * invRatio * p0 +
               3.0f * ratio * invRatio * invRatio * p1 +
               3.0f * ratio * ratio * invRatio * p2 +
               ratio * ratio * ratio * p3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5b40);
#endif

#ifdef NON_MATCHING
// Initialises the wheel camera boat offsets and related vectors.
void InitialiseWheelCamOffsets(u32 enable, u32 mode) {
    if (mode == 0xffff && enable != 0) {
        D_00514A40.x = -0.5f;
        D_00514A40.y = -0.8f;
        D_00514A40.z = 0.3f;
        D_00514A50.x = 0.2f;
        D_00514A50.y = -0.2f;
        D_00514A50.z = -0.3f;
        D_00514A60.x = 0.0f;
        D_00514A60.y = 0.0f;
        D_00514A60.z = 0.0f;
        D_00514A70.x = 0.0f;
        D_00514A70.y = 0.0f;
        D_00514A70.pad = 0.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5ea0);
#endif

extern "C" void FUN_002a5f50(void) {
    InitialiseWheelCamOffsets(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A5F70);

#ifdef NON_MATCHING
// cAudioManager::cAudioManager
cAudioManager* ConstructAudioManager(cAudioManager* audioManager) {
    audioManager->m_nScriptObjectEntityTotal = 0;

    cPedComments& pedComments = audioManager->m_sPedComments;
    for (u32 i = 0; i < 20; i++) {
        for (u32 q = 0; q < 2; q++) {
            pedComments.m_aPedCommentQueue[q][i].m_nLoadingTimeout = -1;
            pedComments.m_aPedCommentQueue[q][i].m_nEmittingVolume = 0;
        }
        pedComments.m_aPedCommentOrderList[0][i] = 20;
        pedComments.m_aPedCommentOrderList[1][i] = 20;
    }
    pedComments.m_nPedCommentCount[0] = 0;
    pedComments.m_nPedCommentCount[1] = 0;
    pedComments.m_nActiveQueue = 0;

    audioManager->m_sPoliceRadioQueue.m_nSamplesInQueue = 0;
    audioManager->m_sPoliceRadioQueue.m_nAddOffset = 0;
    audioManager->m_sPoliceRadioQueue.m_nRemoveOffset = 0;

    for (u32 i = 0; i < 10; i++) {
        cAMCrime& crime = audioManager->m_aCrimes[i];
        crime.type = 0;
        crime.position.x = 0.0f;
        crime.position.y = 0.0f;
        crime.position.z = 0.0f;
        crime.timer = 0;
    }

    for (u32 i = 0; i < 13; i++) {
        FUN_004792c8(audioManager->m_aAudio70F0[i]);
    }
    for (u32 i = 0; i < 13; i++) {
        FUN_004792c8(audioManager->m_aAudio7470[i]);
    }
    FUN_004792c8(audioManager->m_aAudio7800);
    FUN_004792f8(audioManager->m_aAudio70F0);

    audioManager->m_bIsInitialised = 0;
    audioManager->m_bIsSurround = 0;
    audioManager->m_nActiveQueue = 1;
    audioManager->m_nTimeSpent = 0x1e;
    audioManager->m_nActiveSamples = 0x25;
    audioManager->m_fSpeedOfSound = 11.433334f;

    audioManager->ClearRequestedQueue();
    audioManager->m_nActiveQueue = 0;
    audioManager->ClearRequestedQueue();
    audioManager->ClearActiveSamples();
    FUN_002a8f90(audioManager);

    audioManager->m_bDynamicAcousticModelingStatus = 1;
    audioManager->m_bUnk05 = 0;

    for (u32 i = 0; i < 250; i++) {
        audioManager->m_asAudioEntities[i].m_bIsUsed = 0;
        audioManager->m_aAudioEntityOrderList[i] = 250;
    }
    audioManager->m_nActiveEntities = 0;
    audioManager->m_FrameCounter = 0;
    audioManager->m_bReduceReleasingPriority = 0;
    audioManager->m_bTimerJustReset = 0;
    audioManager->m_nTimer = 0;
    audioManager->m_nUnk14 = 0;
    audioManager->m_nUnk7BB4 = 0;
    audioManager->m_bUnk6638 = 0;
    audioManager->m_nUnk790C = 0;
    audioManager->m_bUnk02 = 0;
    audioManager->m_nUnk7910 = 0;

    for (u32 i = 0; i < 10; i++) {
        tAudioScriptQueueEntry& entry = audioManager->m_aScriptSoundQueue[i];
        entry.m_nOwner = 0;
        entry.m_nSoundId = 0;
        entry.m_nExpireTime = 0;
    }
    for (u32 i = 0; i < 15; i++) {
        tAudioScriptOneShotSlot& slot = audioManager->m_aScriptOneShotSlots[i];
        slot.m_nOwner = 0;
        slot.m_nSoundId = 0;
        slot.m_nExpireTime = 0;
    }
    return audioManager;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5f78);
#endif

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A6328);

#ifdef NON_MATCHING
// cAudioManager::Initialise
void cAudioManager::Initialise() {
    if (m_bIsInitialised == 0) {
        m_bIsInitialised = static_cast<u8>(InitialiseSfxSystem(&SampleManager));
        u32 loadingScreen = GetRandomSplashScreen();
        LoadingScreen(D_004B1A78, D_004B1A90, loadingScreen, 0);
        LoadingScreen(D_004B1A78, D_004B1AA8, 0, 0);
        m_bUnk02 = 0;
        if (m_bIsInitialised != 0) {
            m_nActiveSamples = 0x25;
            FUN_001b5258(this);
            TriggerAudioChannel(&SampleManager, 0);
            LoadingScreen(D_004B1A78, D_004B1A90, 0, 0);
            DelayThread(1000);
            while (QueryAudioChannelStatus(&SampleManager, 0) != 1) {
                DelayThread(1000);
            }
            ClearPoliceRadioZones(this);
            FUN_0027f1e8(this);
            FUN_00188cc0(MusicManager);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6330);
#endif

#ifdef NON_MATCHING
// cAudioManager::Terminate
void cAudioManager::Terminate() {
    if (!m_bIsInitialised) {
        return;
    }
    FUN_00188ed0(MusicManager);
    for (u32 i = 0; i < 250; i++) {
        m_asAudioEntities[i].m_bIsUsed = 0;
        m_aAudioEntityOrderList[i] = 250;
    }
    m_nActiveEntities = 0;
    m_nScriptObjectEntityTotal = 0;
    FUN_001b5490(this);
    for (u32 i = 0; i < 0x44; i++) {
        u8 bank = static_cast<u8>(i);
        if (QueryAudioChannelStatus(&SampleManager, bank) != 0) {
            MissionAudioStub(&SampleManager, bank);
        }
    }
    ResetIopAudio(&SampleManager);
    m_bIsInitialised = 0;
    FUN_001b5590(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6458);
#endif

#ifdef NON_MATCHING
// cAudioManager::Service
void cAudioManager::Service() {
    FUN_002a8f90(this);
    if (m_bTimerJustReset) {
        FUN_001b5598(this, m_nTimer);
        FUN_00189310(MusicManager, m_nTimer);
        m_bTimerJustReset = 0;
    }
    if (!m_bIsInitialised) {
        return;
    }
    m_bWasPaused = m_bIsPaused;
    void* menu = CMenuManager_GetInstance();
    s32 menuPaused = CMenuManager_GetIsMenuActive(menu);
    m_bIsPaused = D_00486DF0 | CMenuManager_m_bWantToRestart |
                  (m_UserPause != 0 || menuPaused != 0);
    UpdateReflections();
    FUN_002a6ed0(this);
    FUN_001893e8(MusicManager);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6538);
#endif

#ifdef NON_MATCHING
// cAudioManager::CreateEntity
s32 cAudioManager::CreateEntity(s32 type, void* entity) {
    if (!m_bIsInitialised) {
        return -4;
    }
    if (entity == NULL) {
        return -2;
    }
    if (type >= 0x10) {
        return -1;
    }
    for (u32 i = 0; i < 250; i++) {
        tAudioEntity& audioEntity = m_asAudioEntities[i];
        if (!audioEntity.m_bIsUsed) {
            audioEntity.m_bIsUsed = 1;
            audioEntity.m_nType = type;
            audioEntity.m_pEntity = entity;
            audioEntity.m_bStatus = 0;
            for (u32 j = 0; j < 4; j++) {
                audioEntity.m_awAudioEvent[j] = 0xef;
            }
            audioEntity.m_AudioEvents = 0;
            m_aAudioEntityOrderList[m_nActiveEntities++] = i;
            return static_cast<s32>(i);
        }
    }
    return -3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a65f8);
#endif

#ifdef NON_MATCHING
// cAudioManager::QueueScriptSound
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void cAudioManager::QueueScriptSound(u8 soundId, const CVectorPad& pos, s32 owner) {
    for (u32 i = 0; i < 10; i++) {
        tAudioScriptQueueEntry& entry = m_aScriptSoundQueue[i];
        if (entry.m_nExpireTime < m_snTimeInMilliseconds) {
            entry.m_nSoundId = soundId;
            entry.m_vecPos = pos;
            entry.m_nExpireTime = m_snTimeInMilliseconds + 0xfa;
            entry.m_nOwner = owner;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a66d0);
#endif

#ifdef NON_MATCHING
// cAudioManager::IsScriptSoundPlaying
s32 cAudioManager::IsScriptSoundPlaying(u32 soundId, const CVectorPad& pos, s32 owner) {
    u8 maskedSound = static_cast<u8>(soundId);
    for (u32 i = 0; i < 10; i++) {
        tAudioScriptQueueEntry& entry = m_aScriptSoundQueue[i];
        if (entry.m_nSoundId == maskedSound &&
            entry.m_vecPos.x == pos.x &&
            entry.m_vecPos.y == pos.y &&
            entry.m_vecPos.z == pos.z &&
            entry.m_nOwner == owner &&
            m_snTimeInMilliseconds < entry.m_nExpireTime) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6740);
#endif

#ifdef NON_MATCHING
// cAudioManager::AddScriptOneShot
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void cAudioManager::AddScriptOneShot(u32 soundId, u32 owner) {
    for (u32 i = 0; i < 15; i++) {
        tAudioScriptOneShotSlot& slot = m_aScriptOneShotSlots[i];
        if (slot.m_nExpireTime < m_snTimeInMilliseconds) {
            slot.m_nExpireTime = m_snTimeInMilliseconds + 0xfa;
            slot.m_nSoundId = soundId;
            slot.m_nOwner = owner;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a67e8);
#endif

#ifdef NON_MATCHING
// cAudioManager::IsScriptOneShotPlaying
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 cAudioManager::IsScriptOneShotPlaying(u32 soundId, u32 owner) {
    u32 maskedSound = soundId & 0xff;
    for (u32 i = 0; i < 15; i++) {
        tAudioScriptOneShotSlot& slot = m_aScriptOneShotSlots[i];
        if (slot.m_nSoundId == maskedSound && slot.m_nOwner == owner &&
            m_snTimeInMilliseconds < slot.m_nExpireTime) {
            return 1;
        }
        if (slot.m_nOwner == owner && m_snTimeInMilliseconds < slot.m_nExpireTime - 200) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6838);
#endif

#ifdef NON_MATCHING
// cAudioManager::DestroyEntity
void cAudioManager::DestroyEntity(s32 id) {
    if (m_bIsInitialised != 0 && id >= 0 && id < 250 &&
        m_asAudioEntities[id].m_bIsUsed != 0) {
        m_asAudioEntities[id].m_bIsUsed = 0;
        for (u32 i = 0; i < m_nActiveEntities; i++) {
            if (static_cast<s32>(m_aAudioEntityOrderList[i]) == id) {
                if (i < 249) {
                    MemMoveBytes(&m_aAudioEntityOrderList[i],
                                 &m_aAudioEntityOrderList[i + 1],
                                 (m_nActiveEntities - 1 - i) * 4);
                }
                m_nActiveEntities--;
                m_aAudioEntityOrderList[m_nActiveEntities] = 250;
                return;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a68c0);
#endif

#ifdef NON_MATCHING
void cAudioManager::SetEntityStatus(s32 id, u8 status) {
    if (m_bIsInitialised != 0 && id >= 0 && id < 250 &&
        m_asAudioEntities[id].m_bIsUsed != 0) {
        m_asAudioEntities[id].m_bStatus = status;
    }
}
#else
extern "C" void FUN_002a69a8(u8* param_1, s32 param_2, u8 param_3) {
    if (param_1[0] != '\0' && param_2 >= 0 && param_2 < 0xfa &&
        param_1[param_2 * 0x38 + 0x2a98] != '\0') {
        param_1[param_2 * 0x38 + 0x2a99] = param_3;
    }
}
#endif

#ifdef NON_MATCHING
void cAudioManager::PlayOneShot(f32 volume, f32 pitch, s32 audioEntity, u16 soundId) {
    if (!m_bIsInitialised || audioEntity < 0 || audioEntity >= 250 ||
        soundId >= 0xee) {
        return;
    }
    tAudioEntity& entity = m_asAudioEntities[audioEntity];
    if (!entity.m_bIsUsed) {
        return;
    }

    if (entity.m_nType == 4) {
        if (m_nScriptObjectEntityTotal < 40) {
            entity.m_awAudioEvent[0] = (s16)soundId;
            entity.m_AudioEvents = 1;
            m_anScriptObjectEntityIndices[m_nScriptObjectEntityTotal++] = audioEntity;
        }
        return;
    }

    u8 count = entity.m_AudioEvents;
    u8 i = 0;
    if (count != 0) {
        for (; i < count; i++) {
            if (D_00487EA0[soundId] < D_00487EA0[(u16)entity.m_awAudioEvent[i]]) {
                break;
            }
        }
    }
    if (i == count && count >= 4) {
        return;
    }

    if (i < count && i < 3) {
        MemMoveBytes(&entity.m_awAudioEvent[i + 1], &entity.m_awAudioEvent[i],
                     (3 - i) * (s32)sizeof(s16));
        MemMoveBytes(&entity.m_afVolume[i + 1], &entity.m_afVolume[i],
                     (3 - i) * (s32)sizeof(f32));
        MemMoveBytes(&entity.m_afPitch[i + 1], &entity.m_afPitch[i],
                     (3 - i) * (s32)sizeof(f32));
    }

    entity.m_awAudioEvent[i] = (s16)soundId;
    entity.m_afVolume[i] = volume;
    entity.m_afPitch[i] = pitch;
    if (count < 4) {
        entity.m_AudioEvents = count + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a69e0);
#endif

#ifdef NON_MATCHING
void cAudioManager::SetAudioFlag4(u8 value) {
    FUN_0010e2b8(&SampleManager, value);
}
#else
extern "C" void FUN_002a6c10(void*, u8 param_2) {
    FUN_0010e2b8(&SampleManager, param_2);
}
#endif

#ifdef NON_MATCHING
void cAudioManager::SetAudioFlag5(u8 value) {
    FUN_0010e2c0(&SampleManager, value);
}
#else
extern "C" void FUN_002a6c38(void*, u8 param_2) {
    FUN_0010e2c0(&SampleManager, param_2);
}
#endif

#ifdef NON_MATCHING
void cAudioManager::SetAudioFlag6(u8 value) {
    FUN_0010e2c8(&SampleManager, value);
}
#else
extern "C" void FUN_002a6c60(void*, u8 param_2) {
    FUN_0010e2c8(&SampleManager, param_2);
}
#endif

#ifdef NON_MATCHING
void cAudioManager::SetAudioFlag7(u8 value) {
    SetMasterVolume(&SampleManager, value);
}
#else
extern "C" void FUN_002a6c88(void*, u8 param_2) {
    SetMasterVolume(&SampleManager, param_2);
}
#endif

#ifdef NON_MATCHING
void cAudioManager::ResetTimers(u32 time) {
    if (m_bIsInitialised != 0) {
        m_nTimer = time;
        m_bTimerJustReset = 1;
        ClearRequestedQueue();
        if (m_nActiveQueue == 0) {
            m_nActiveQueue = 1;
            ClearRequestedQueue();
            m_nActiveQueue = 0;
        } else {
            m_nActiveQueue = 0;
            ClearRequestedQueue();
            m_nActiveQueue = 1;
        }
        ClearActiveSamples();
        for (u8 i = 0; i < 5; i++) {
            MissionAudio_Clear(this, i);
        }
        SetSfxChannelFlag14(&SampleManager, 0x25);
        for (u32 i = 0; i < 5; i++) {
            SetSfxChannelFlag14(&SampleManager, i + 0x26);
        }
        SetSfxChannelFlag14(&SampleManager, 0x2b);
        FUN_0010e2c8(&SampleManager, 0);
        SetMasterVolume(&SampleManager, 0);
        SetFadeVolume(&SampleManager, 0);
        FUN_00188a20(MusicManager);
        m_bUnk6638 = 0;
        ServiceMissionAudio(&SampleManager);
        for (s32 i = 0x39; i >= 0; i--) {
            *reinterpret_cast<s32*>(D_00485AA8 + 0x56C - i * 0x18) = 0;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6cb0);
#endif

#ifdef NON_MATCHING
void cAudioManager::DestroyAllGameCreatedEntities() {
    if (!m_bIsInitialised) {
        return;
    }
    for (u32 i = 0; i < 0xfa; i++) {
        tAudioEntity& entity = m_asAudioEntities[i];
        if (!entity.m_bIsUsed) {
            continue;
        }
        switch (entity.m_nType) {
        case 4:
            if (entity.m_pEntity != NULL) {
                DestroyAudioScriptObject(reinterpret_cast<s32>(entity.m_pEntity), 3);
            }
            // fallthrough
        case 0:
        case 1:
        case 3:
        case 9:
        case 10:
            DestroyEntity(i);
            break;
        default:
            break;
        }
    }
    m_nScriptObjectEntityTotal = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6e18);
#endif

#ifdef NON_MATCHING
void cAudioManager::ServiceSoundEffects() {
    m_bReduceReleasingPriority = (m_FrameCounter++ % 5) == 0;

    if (m_bIsPaused && !m_bWasPaused) {
        for (u32 i = 0; i < 0x25; i++) {
            SetSfxChannelFlag14(&SampleManager, (s32)i);
        }
        SetChannelFrequency(&SampleManager, 0x25, 0);
        for (u32 i = 0; i < 5; i++) {
            SetChannelFrequency(&SampleManager, (s32)(0x26 + i), 0);
        }
        SetSfxChannelFlag14(&SampleManager, 0x2b);

        u32 channel = m_bIsSurround ? 0x13 : 0x26;
        for (u32 i = 0; i < 5; i++) {
            SetSfxChannelFlag14(&SampleManager, (s32)(channel + i));
        }

        ClearRequestedQueue();
        if (m_nActiveQueue != 0) {
            m_nActiveQueue = 0;
            ClearRequestedQueue();
            m_nActiveQueue = 1;
        } else {
            m_nActiveQueue = 1;
            ClearRequestedQueue();
            m_nActiveQueue = 0;
        }
        ClearActiveSamples();
    }

    m_nActiveQueue = (m_nActiveQueue == 1) ? 0 : 1;

    FUN_001b57c8(this);
    ClearRequestedQueue();
    FUN_002a75d8(this);

    if (!m_bIsPaused) {
        FUN_001c3050(&m_sPedComments);
        ProcessActiveCollisions(this);
    }

    AddReleasingSounds();

    if (!m_bIsPaused) {
        FUN_001c72c0(this);
    }

    ProcessActiveQueues();
    ServiceMissionAudio(&SampleManager);

    for (s32 i = 0; i < m_nScriptObjectEntityTotal; i++) {
        s32 id = m_anScriptObjectEntityIndices[i];
        void* object = m_asAudioEntities[id].m_pEntity;
        if (object != NULL) {
            DestroyAudioScriptObject(reinterpret_cast<s32>(object), 3);
        }
        DestroyEntity(id);
    }
    m_nScriptObjectEntityTotal = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6ed0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
u8 cAudioManager::ComputeVolume(u8 emittingVolume, f32 maxDistance, f32 distance) {
    u32 volume = emittingVolume & 0xff;
    if (maxDistance <= 0.0f) {
        return 0;
    }
    f32 minDistance = maxDistance * 0.2f;
    if (distance < minDistance) {
        return (u8)volume;
    }
    f32 ratio = ((maxDistance - minDistance) - (distance - minDistance)) /
                (maxDistance - minDistance);
    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    u32 result = (u32)(s32)(ratio * ratio * (f32)volume) & 0xff;
    if (result > 0x7f) {
        result = 0x7f;
    }
    return (u8)result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7120);
#endif

#ifdef NON_MATCHING
void cAudioManager::TranslateEntity(const CVector* in, CVector* out) {
    const CMatrix& mat = TheCamera.m_matrix;
    f32 dx = in->x - mat.pos.x;
    f32 dy = in->y - mat.pos.y;
    f32 dz = in->z - mat.pos.z;
    out->x = mat.right.x * dx + mat.right.y * dy + mat.right.z * dz;
    out->y = mat.up.x * dx + mat.up.y * dy + mat.up.z * dz;
    out->z = mat.at.x * dx + mat.at.y * dy + mat.at.z * dz;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a71c0);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ComputeFrontRearMix(f32 dist, CVector* vec) {
    s32 index = (s32)(vec->y / (dist * 0.015625f));
    if (index < 0) {
        index = -index;
    }
    if (index > 63) {
        index = 63;
    }
    if (vec->y <= 0.0f) {
        u32 result = (u32)D_00487F90[index] + 0x3f;
        if (result > 0x7f) {
            result = 0x7f;
        }
        return (s32)result;
    }
    s32 result = 0x3f - (s32)D_00487F90[index];
    if (result < 1) {
        result = 0;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a72c8);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::ComputePan(f32 dist, CVector* vec) {
    s32 index = (s32)(vec->x / (dist * 0.015625f));
    if (index < 0) {
        index = -index;
    }
    if (index > 63) {
        index = 63;
    }
    if (vec->x <= 0.0f) {
        u32 result = (u32)D_00487F90[index] + 0x3f;
        if (result > 0x6b) {
            result = 0x6b;
        }
        return (s32)result;
    }
    s32 result = 0x3f - (s32)D_00487F90[index];
    if (result < 0x14) {
        result = 0x14;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7370);
#endif

#ifdef NON_MATCHING
u32 cAudioManager::ComputeDopplerEffectedFrequency(u32 oldFreq, f32 position1,
                                                   f32 position2, f32 speedMultiplier) {
    u32 newFreq = oldFreq;
    if (GetJustSwitched(&TheCamera) == 0 && speedMultiplier != 0.0f) {
        f32 dist = position2 - position1;
        if (dist != 0.0f) {
            f32 speedOfSource = (dist / (f32)m_nTimeSpent) * speedMultiplier;
            if (m_fSpeedOfSound > AbsF(speedOfSource)) {
                if (speedOfSource > 1.5f) {
                    speedOfSource = 1.5f;
                } else if (speedOfSource < -1.5f) {
                    speedOfSource = -1.5f;
                }
                newFreq = (u32)FloatToInt(((f32)oldFreq * m_fSpeedOfSound) /
                                            (speedOfSource + m_fSpeedOfSound));
            }
        }
    }
    return newFreq;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7410);
#endif

#ifdef NON_MATCHING
s32 cAudioManager::RandomDisplacement(u32 seed) {
    if (seed == 0) {
        return 0;
    }
    u32 idx = (seed + D_00487FD4) % 5;
    u32 val = m_anRandomTable[idx] % seed;
    D_00487FD4 += val;
    if (val & 1) {
        D_00487FD0 = !D_00487FD0;
    }
    return D_00487FD0 ? (s32)val : -(s32)val;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7560);
#endif

#ifdef NON_MATCHING
void cAudioManager::InterrogateAudioEntities() {
    if (m_nActiveEntities == 0) {
        return;
    }
    u32* entity = m_aAudioEntityOrderList;
    for (u32 i = 0; i < m_nActiveEntities; i++, entity++) {
        FUN_001b5b18(this, *entity);
        m_asAudioEntities[*entity].m_AudioEvents = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a75d8);
#endif

#ifdef NON_MATCHING
void cAudioManager::AddSampleToRequestedQueue(u8 lcsFlag) {
    if (m_sQueueSample.m_nSampleIndex >= 0x1752) {
        return;
    }

    u32 finalPriority = m_sQueueSample.m_nPriority *
                        (0x7f - (u32)m_sQueueSample.m_nVolume);
    u8 sampleIndex = m_nRequestedCount[m_nActiveQueue];
    if (sampleIndex < m_nActiveSamples) {
        m_nRequestedCount[m_nActiveQueue] = sampleIndex + 1;
    } else {
        sampleIndex = m_aRequestedOrderList[m_nActiveQueue][m_nActiveSamples - 1];
        if (m_aRequestedQueue[m_nActiveQueue][sampleIndex].m_nFinalPriority <= finalPriority) {
            return;
        }
    }

    m_sQueueSample.m_nFinalPriority = finalPriority;
    m_sQueueSample.m_bIsPlayingFinished = 0;

    if (m_sQueueSample.m_bIs2D != 0 || CCullZones_InRoomForAudio() != 0) {
        m_sQueueSample.m_bReflections = 0;
        m_sQueueSample.m_bReverb = 0;
    }

    u8 reflections = 0;
    if (m_bDynamicAcousticModelingStatus != 0 && m_sQueueSample.m_nLoopCount != 0) {
        reflections = m_sQueueSample.m_bReflections;
    } else {
        m_sQueueSample.m_bReverb = 0;
    }
    m_sQueueSample.m_bReflections = 0;

    if (m_bIsSurround != 0 && m_sQueueSample.m_bIs2D != 0) {
        m_sQueueSample.m_nFrontRearPan = 30;
    }

    m_sQueueSample.field_51_lcs = lcsFlag;
    m_aRequestedQueue[m_nActiveQueue][sampleIndex] = m_sQueueSample;
    AddDetailsToRequestedOrderList(sampleIndex);

    if (reflections != 0) {
        AddReflectionsToRequestedQueue();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7658);
#endif

#ifdef NON_MATCHING
void cAudioManager::AddDetailsToRequestedOrderList(u8 sample) {
    u32 i = 0;
    if (sample > 0) {
        for (; i < sample; i++) {
            u8 other = m_aRequestedOrderList[m_nActiveQueue][i];
            if (m_aRequestedQueue[m_nActiveQueue][other].m_nFinalPriority >
                m_aRequestedQueue[m_nActiveQueue][sample].m_nFinalPriority) {
                break;
            }
        }
        if (i < sample) {
            MemMoveBytes(&m_aRequestedOrderList[m_nActiveQueue][i + 1],
                         &m_aRequestedOrderList[m_nActiveQueue][i],
                         m_nActiveSamples - i - 1);
        }
    }
    m_aRequestedOrderList[m_nActiveQueue][i] = sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a78b0);
#endif

#ifdef NON_MATCHING
void cAudioManager::AddReflectionsToRequestedQueue() {
    tSound& sample = m_sQueueSample;
    u32 oldCounter = sample.m_nCounter;
    f32 oldDist = sample.m_fDistance;
    CVectorPad oldPos = sample.m_vecPos;

    u32 oldFreq = 0;
    u8 emittingVolume;
    if (GetIsSlowMotionActive()) {
        emittingVolume = sample.m_nVolume;
        oldFreq = sample.m_nFrequency;
    } else {
        emittingVolume = static_cast<u8>((sample.m_nVolume * 9) >> 4);
    }
    sample.m_MaxDistance *= 0.5f;
    u32 halfOldFreq = oldFreq >> 1;

    for (u32 i = 0; i < 5; i++) {
        if (GetIsSlowMotionActive()) {
            m_afReflectionsDistances[i] =
                static_cast<f32>(m_anRandomTable[i & 3] % 3) * 6.25f;
        }
        f32 reflectionDistance = m_afReflectionsDistances[i];
        if (reflectionDistance > 0.0f && reflectionDistance < 50.0f &&
            reflectionDistance < sample.m_MaxDistance) {
            f32 delay;
            if (GetIsSlowMotionActive()) {
                delay = reflectionDistance * 0.5830903f;
            } else {
                delay = reflectionDistance * 0.29154515f;
            }
            sample.m_nReflectionDelay = static_cast<u8>(static_cast<s32>(delay));
            if (sample.m_nReflectionDelay > 3) {
                sample.m_fDistance = reflectionDistance;
                sample.m_nVolume = ComputeVolume(emittingVolume, sample.m_MaxDistance,
                                                 reflectionDistance);
                if (sample.m_nVolume > (emittingVolume >> 4)) {
                    sample.m_nCounter = oldCounter + ((i + 1) << 8);
                    if (sample.m_nLoopCount != 0) {
                        if (GetIsSlowMotionActive()) {
                            sample.m_nFrequency =
                                halfOldFreq + (halfOldFreq * i) / 5;
                        } else {
                            s32 noise = RandomDisplacement(sample.m_nFrequency >> 5);
                            if (noise > 0) {
                                sample.m_nFrequency -= noise;
                            } else {
                                sample.m_nFrequency += noise;
                            }
                        }
                    }
                    sample.m_nPriority += 20;
                    sample.m_vecPos = m_avecReflectionsPos[i];
                    AddSampleToRequestedQueue(0);
                }
            }
        }
    }

    sample.m_vecPos = oldPos;
    sample.m_fDistance = oldDist;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7998);
#endif

#ifdef NON_MATCHING
void cAudioManager::UpdateReflections() {
    CVectorPad camPos;
    CColPoint colPoint;
    CEntity* hitEntity;

    if ((m_FrameCounter & 7) == 0) {
        camPos = TheCamera.GetPosition();
        m_avecReflectionsPos[0] = camPos;
        m_avecReflectionsPos[0].y += 50.0f;
        if (CWorld::ProcessLineOfSight(&camPos, &m_avecReflectionsPos[0], &colPoint, &hitEntity,
                                       1, 0, 0, 1, 0, 1, 1, 0, 0) != 0) {
            m_afReflectionsDistances[0] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            m_afReflectionsDistances[0] = 50.0f;
        }
    } else if (((m_FrameCounter + 1) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        m_avecReflectionsPos[1] = camPos;
        m_avecReflectionsPos[1].y -= 50.0f;
        if (CWorld::ProcessLineOfSight(&camPos, &m_avecReflectionsPos[1], &colPoint, &hitEntity,
                                       1, 0, 0, 1, 0, 1, 1, 0, 0) != 0) {
            m_afReflectionsDistances[1] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            m_afReflectionsDistances[1] = 50.0f;
        }
    } else if (((m_FrameCounter + 2) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        m_avecReflectionsPos[2] = camPos;
        m_avecReflectionsPos[2].x -= 50.0f;
        if (CWorld::ProcessLineOfSight(&camPos, &m_avecReflectionsPos[2], &colPoint, &hitEntity,
                                       1, 0, 0, 1, 0, 1, 1, 0, 0) != 0) {
            m_afReflectionsDistances[2] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            m_afReflectionsDistances[2] = 50.0f;
        }
    } else if (((m_FrameCounter + 3) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        m_avecReflectionsPos[3] = camPos;
        m_avecReflectionsPos[3].x += 50.0f;
        if (CWorld::ProcessLineOfSight(&camPos, &m_avecReflectionsPos[3], &colPoint, &hitEntity,
                                       1, 0, 0, 1, 0, 1, 1, 0, 0) != 0) {
            m_afReflectionsDistances[3] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            m_afReflectionsDistances[3] = 50.0f;
        }
    } else if (((m_FrameCounter + 4) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        m_avecReflectionsPos[4] = camPos;
        m_avecReflectionsPos[4].z += 50.0f;
        if (CWorld::ProcessVerticalLine(m_avecReflectionsPos[4].z, &camPos, &colPoint,
                                        &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
            m_afReflectionsDistances[4] = colPoint.m_vecPosition.z - camPos.z;
        } else {
            m_afReflectionsDistances[4] = 50.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7cc8);
#endif

#ifdef NON_MATCHING
void cAudioManager::AddReleasingSounds() {
    u8 queue = m_nActiveQueue == 0 ? 1 : 0;
    u8 count = m_nRequestedCount[queue];
    if (count == 0) {
        return;
    }

    u8 toProcess[0x25];
    for (u8 i = 0; i < count; i++) {
        tSound& sample = m_aRequestedQueue[queue][m_aRequestedOrderList[queue][i]];
        if (sample.m_bIsPlayingFinished != 0) {
            continue;
        }

        toProcess[i] = 0;
        for (u8 j = 0; j < m_nRequestedCount[m_nActiveQueue]; j++) {
            tSound& current = m_aRequestedQueue[m_nActiveQueue]
                                            [m_aRequestedOrderList[m_nActiveQueue][j]];
            if (sample.m_nEntityIndex == current.m_nEntityIndex &&
                sample.m_nCounter == current.m_nCounter) {
                toProcess[i] = 1;
                break;
            }
        }
        if (toProcess[i] != 0) {
            continue;
        }

        if (sample.m_nCounter >= 0x100 && sample.m_bReverb != 0) {
            m_sQueueSample = sample;
            AddSampleToRequestedQueue(0);
            continue;
        }

        if (sample.m_nFramesToPlay == 0) {
            continue;
        }

        if (sample.m_nLoopCount == 0) {
            if (sample.m_nVolumeChange == -1) {
                s32 change = static_cast<s32>(sample.m_nVolume / sample.m_nFramesToPlay);
                if (change <= 0) {
                    change = 1;
                }
                sample.m_nVolumeChange = static_cast<s8>(change);
            }

            u32 volume = sample.m_nVolume;
            u32 change = static_cast<u8>(sample.m_nVolumeChange);
            if (change >= volume) {
                sample.m_nFramesToPlay = 0;
                continue;
            }
            sample.m_nVolume = static_cast<u8>(volume - change);
            sample.m_nFramesToPlay--;

            if (m_bReduceReleasingPriority != 0 && sample.m_nPriority < 20) {
                sample.m_nPriority++;
            }
        }

        sample.m_bStatic = 0;
        m_sQueueSample = sample;
        AddSampleToRequestedQueue(0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8218);
#endif

#ifdef NON_MATCHING
// cAudioManager::ProcessActiveQueues
void cAudioManager::ProcessActiveQueues() {
    u8 channelOffset = 0;
    CVector position;

    for (u32 i = 0; i < m_nActiveSamples; i++) {
        m_aRequestedQueue[m_nActiveQueue][i].m_bIsBeingPlayed = 0;
        m_asActiveSamples[i].m_bIsBeingPlayed = 0;
    }

    for (u32 i = 0; i < m_nRequestedCount[m_nActiveQueue]; i++) {
        tSound& sample = m_aRequestedQueue[m_nActiveQueue]
            [m_aRequestedOrderList[m_nActiveQueue][i]];
        if (sample.m_nSampleIndex == static_cast<u32>(gSfxSampleCount) + 0x1752) {
            continue;
        }

        for (u32 j = 0; j < m_nActiveSamples; j++) {
            tSound& active = m_asActiveSamples[j];
            if (sample.m_nEntityIndex != active.m_nEntityIndex ||
                sample.m_nCounter != active.m_nCounter ||
                sample.m_nSampleIndex != active.m_nSampleIndex) {
                continue;
            }

            if (sample.m_nLoopCount == 0) {
                sample.m_bIsBeingPlayed = 1;
            } else {
                bool flag;
                if (m_FrameCounter & 1) {
                    flag = (j & 1) != 0;
                } else {
                    flag = (j & 1) == 0;
                }
                if (flag && QuerySfxChannel(&SampleManager, j) == 0) {
                    sample.m_bIsPlayingFinished = 1;
                    active.m_bIsPlayingFinished = 1;
                    active.m_nEntityIndex = -5;
                    active.m_nSampleIndex = static_cast<u32>(gSfxSampleCount) + 0x1752;
                    continue;
                }
                sample.m_bIsBeingPlayed = 1;
            }

            active.m_bIsBeingPlayed = 1;
            sample.m_nVolumeChange = -1;

            if (sample.m_bStatic != 0) {
                sample.m_bIsBeingPlayed = 0;
                active.m_bIsBeingPlayed = 0;
                continue;
            }
            if (sample.m_nLoopCount == 0 &&
                QuerySfxChannel(&SampleManager, j) == 0) {
                sample.m_bIsBeingPlayed = 0;
                active.m_bIsBeingPlayed = 0;
                continue;
            }

            if (sample.m_bIs2D != 0) {
                u32 emittingVolume;
                if (m_bUnk05 != 0) {
                    u32 vol = sample.m_nVolume;
                    if (vol >= 0x3f) {
                        vol = 0x3f;
                    }
                    emittingVolume = vol * 2;
                } else {
                    emittingVolume = sample.m_nVolume;
                }
                SetChannelFrequency(&SampleManager, j, sample.m_nFrequency);
                SetChannelPan(&SampleManager, j, sample.m_nPan);
                s32 sampleLength = IsMusicSampleId(&SampleManager, active.m_nSampleIndex);
                SetChannelVolume(&SampleManager, j, emittingVolume, sampleLength != 0);
                break;
            }

            f32 oldDistance = active.m_fDistance;
            f32 newDistance = sample.m_fDistance;
            active.m_fDistance = newDistance;
            sample.m_nFrequency = FUN_002a7410(
                this, sample.m_nFrequency, oldDistance, newDistance,
                sample.m_fSpeedMultiplier);
            GetIsSlowMotionActive();
            if (sample.m_nFrequency != active.m_nFrequency) {
                u32 freq = sample.m_nFrequency;
                u32 activeFreq = active.m_nFrequency;
                if (activeFreq < freq) {
                    u32 maxFreq = activeFreq + 0x1770;
                    if (maxFreq < freq) {
                        freq = maxFreq;
                    }
                } else {
                    u32 minFreq = activeFreq - 0x1770;
                    if (freq < minFreq) {
                        freq = minFreq;
                    }
                }
                active.m_nFrequency = freq;
                if (GetIsSlowMotionActive()) {
                    freq = static_cast<u32>(static_cast<s32>(static_cast<f32>(static_cast<s32>(freq)) * 0.75f));
                }
                SetChannelFrequency(&SampleManager, j, freq);
            }

            if (sample.m_nVolume != active.m_nVolume) {
                u32 vol = sample.m_nVolume;
                u32 activeVol = active.m_nVolume;
                if (activeVol < vol) {
                    u32 maxVol = activeVol + 10;
                    if (maxVol < vol) {
                        vol = maxVol;
                    }
                } else {
                    u32 minVol = activeVol - 10;
                    if (vol < minVol) {
                        vol = minVol;
                    }
                }
                active.m_nVolume = static_cast<u8>(vol);
            }

            u32 emittingVolume;
            if (m_bUnk05 != 0) {
                u32 vol = active.m_nVolume;
                if (vol >= 0x3f) {
                    vol = 0x3f;
                }
                emittingVolume = vol * 2;
            } else {
                emittingVolume = active.m_nVolume;
            }

            bool isPhoneCall = false;
            for (u32 k = 0; k < 5; k++) {
                if (m_abMissionAudioPhoneCall[k] != 0) {
                    isPhoneCall = true;
                    break;
                }
            }

            if (isPhoneCall) {
                u32 volume = (emittingVolume * m_nGlobalSfxVolumeMultiplier) / 0x7f;
                SetChannelVolume(&SampleManager, j, volume & 0xff, 0);
            } else {
                u32 volume = emittingVolume;
                if (m_nGlobalSfxVolumeMultiplier < 0x7f) {
                    volume = (emittingVolume * m_nGlobalSfxVolumeMultiplier) / 0x7f;
                }
                SetChannelVolume(&SampleManager, j, volume & 0xff, 0);
            }

            FUN_002a71c0(this, reinterpret_cast<const CVector*>(&sample.m_vecPos), &position);

            u32 pan = FUN_002a7370(sample.m_MaxDistance, this, &position);
            if (pan != active.m_nPan) {
                u32 oldPan = active.m_nPan;
                if (oldPan < pan) {
                    u32 maxPan = oldPan + 10;
                    if (maxPan < pan) {
                        pan = maxPan;
                    }
                } else {
                    u32 minPan = oldPan - 10;
                    if (pan < minPan) {
                        pan = minPan;
                    }
                }
                active.m_nPan = static_cast<u8>(pan);
            }
            SetChannelPan(&SampleManager, j, active.m_nPan);

            if (m_bIsSurround != 0) {
                u32 mix = FUN_002a72c8(sample.m_MaxDistance, this, &position);
                if (mix != active.m_nFrontRearPan) {
                    u32 oldMix = active.m_nFrontRearPan;
                    if (oldMix < mix) {
                        u32 maxMix = oldMix + 10;
                        if (maxMix < mix) {
                            mix = maxMix;
                        }
                    } else {
                        u32 minMix = oldMix - 10;
                        if (mix < minMix) {
                            mix = minMix;
                        }
                    }
                    active.m_nFrontRearPan = static_cast<u8>(mix);
                }
                MissionAudioNoOp(&SampleManager, j, active.m_nFrontRearPan);
            }
            break;
        }
    }

    for (u32 i = 0; i < m_nActiveSamples; i++) {
        tSound& active = m_asActiveSamples[i];
        if (active.m_nSampleIndex != static_cast<u32>(gSfxSampleCount) + 0x1752 && active.m_bIsBeingPlayed == 0) {
            SetSfxChannelFlag14(&SampleManager, i);
            active.m_nEntityIndex = -5;
            active.m_nSampleIndex = static_cast<u32>(gSfxSampleCount) + 0x1752;
        }
    }

    for (u32 i = 0; i < m_nRequestedCount[m_nActiveQueue]; i++) {
        tSound& sample = m_aRequestedQueue[m_nActiveQueue]
            [m_aRequestedOrderList[m_nActiveQueue][i]];
        if (sample.m_bIsBeingPlayed || sample.m_bIsPlayingFinished) {
            continue;
        }
        if (m_asAudioEntities[sample.m_nEntityIndex].m_bIsUsed == 0) {
            continue;
        }
        if (sample.m_nSampleIndex >= static_cast<u32>(gSfxSampleCount) + 0x1752) {
            continue;
        }

        if (sample.m_nCounter >= 0x100 && sample.m_nLoopCount != 0 &&
            sample.m_nReflectionDelay != 0) {
            sample.m_nReflectionDelay--;
            sample.m_nFramesToPlay = 1;
            continue;
        }

        for (u32 j = 0; j < m_nActiveSamples; j++) {
            u32 k = (j + m_nChannelOffset) % m_nActiveSamples;
            tSound& active = m_asActiveSamples[k];
            if (active.m_bIsBeingPlayed) {
                continue;
            }

            if (sample.m_nLoopCount != 0) {
                u32 samplesPerFrame = sample.m_nFrequency / m_nTimeSpent;
                if (samplesPerFrame == 0) {
                    continue;
                }
                sample.m_nFramesToPlay = 1;
            }

            active = sample;

            if (active.m_bIs2D == 0) {
                FUN_002a71c0(this, reinterpret_cast<const CVector*>(&active.m_vecPos), &position);
                active.m_nPan = static_cast<u8>(FUN_002a7370(active.m_MaxDistance, this, &position));
            }

            u32 emittingVolume;
            if (m_bUnk05 != 0) {
                u32 vol = active.m_nVolume;
                if (vol >= 0x3f) {
                    vol = 0x3f;
                }
                emittingVolume = vol * 2;
            } else {
                emittingVolume = active.m_nVolume;
            }

            SetSfxChannelParams(&SampleManager, k, active.m_nSampleIndex,
                         active.m_nBankIndex, 0, active.field_51_lcs != 0);

            u32 freq = active.m_nFrequency;
            if (active.m_bIs2D == 0 && GetIsSlowMotionActive()) {
                freq = static_cast<u32>(FloatToInt(static_cast<f32>(freq) * 0.75f));
            }
            SetChannelFrequency(&SampleManager, k, freq);

            bool isPhoneCall = false;
            for (u32 m = 0; m < 5; m++) {
                if (m_abMissionAudioPhoneCall[m] != 0) {
                    isPhoneCall = true;
                    break;
                }
            }

            if (isPhoneCall && active.m_bIs2D == 0) {
                u32 volume = (emittingVolume * m_nGlobalSfxVolumeMultiplier) / 0x7f;
                SetChannelVolume(&SampleManager, k, volume & 0xff, 0);
            } else {
                u32 volume = emittingVolume;
                if (m_nGlobalSfxVolumeMultiplier < 0x7f) {
                    volume = (emittingVolume * m_nGlobalSfxVolumeMultiplier) / 0x7f;
                }
                SetChannelVolume(&SampleManager, k, volume & 0xff, 0);
            }

            SetChannelPan(&SampleManager, k, active.m_nPan);
            if (m_bIsSurround != 0) {
                MissionAudioNoOp(&SampleManager, k, active.m_nFrontRearPan);
            }
            SetSfxChannelFlag0C(&SampleManager, k);

            channelOffset = static_cast<u8>(channelOffset + 1);
            active.m_bIsBeingPlayed = 1;
            sample.m_nVolumeChange = -1;
            sample.m_bIsBeingPlayed = 1;
            break;
        }
    }

    m_nChannelOffset = static_cast<u8>(m_nChannelOffset + channelOffset);
    m_nChannelOffset %= m_nActiveSamples;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a84c0);
#endif

#ifdef NON_MATCHING
// cAudioManager::ClearRequestedQueue
void cAudioManager::ClearRequestedQueue() {
    for (u32 i = 0; i < m_nActiveSamples; i++) {
        m_aRequestedOrderList[m_nActiveQueue][i] = static_cast<u8>(m_nActiveSamples);
    }
    m_nRequestedCount[m_nActiveQueue] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8e70);
#endif

#ifdef NON_MATCHING
// cAudioManager::ClearActiveSamples
void cAudioManager::ClearActiveSamples() {
    for (u32 i = 0; i < m_nActiveSamples; i++) {
        tSound& sample = m_asActiveSamples[i];
        sample.m_nEntityIndex = -5;
        sample.m_nCounter = 0;
        sample.m_nSampleIndex = static_cast<u32>(gSfxSampleCount) + 0x1752;
        sample.m_nBankIndex = 0x45;
        sample.m_bIs2D = 0;
        sample.m_nPriority = 5;
        sample.m_nFrequency = 0;
        sample.m_nVolume = 0;
        sample.m_fDistance = 0.0f;
        sample.m_nLoopCount = 1;
        sample.m_fSpeedMultiplier = 0.0f;
        sample.m_MaxDistance = 200.0f;
        sample.m_bStatic = 0;
        sample.m_vecPos.x = 0.0f;
        sample.m_vecPos.y = 0.0f;
        sample.m_vecPos.z = 0.0f;
        sample.m_bReverb = 0;
        sample.m_bReflections = 0;
        sample.m_nPan = 0x3f;
        sample.m_nFramesToPlay = 0;
        sample.m_bIsBeingPlayed = 0;
        sample.m_bIsPlayingFinished = 0;
        sample.m_nFinalPriority = 0;
        sample.m_nVolumeChange = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8ec8);
#endif

#ifdef NON_MATCHING
// cAudioManager::GenerateIntegerRandomNumberTable
void cAudioManager::GenerateIntegerRandomNumberTable() {
    u32* p = m_anRandomTable;
    for (u32 i = 0; i < 5; i++, p++) {
        *p = GetRandomNumber();
    }
}
#else
// cAudioManager::GenerateIntegerRandomNumberTable
extern "C" void FUN_002a8f90(cAudioManager* self) {
    u32* p = self->m_anRandomTable;
    for (u32 i = 0; i < 5; i++, p++) {
        *p = GetRandomNumber();
    }
}
#endif

#ifdef NON_MATCHING
// cAudioManager::LoadBankIfNecessary
s32 cAudioManager::LoadBankIfNecessary(u8 bank) {
    if (QueryAudioChannelStatus(&SampleManager, bank) != 0) {
        return 1;
    }
    TriggerAudioChannel(&SampleManager, bank);
    return 0;
}
#else
// cAudioManager::LoadBankIfNecessary
extern "C" s32 FUN_002a8fd8(void* self, u8 bank) {
    if (QueryAudioChannelStatus(&SampleManager, bank) != 0) {
        return 1;
    }
    TriggerAudioChannel(&SampleManager, bank);
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// cAudioManager::DirectlyEnqueueSample
void cAudioManager::DirectlyEnqueueSample(u32 sample, u8 bank, u32 counter,
                                          u32 priority, u32 freq, u8 volume,
                                          u8 framesToPlay, u32 notStereo) {
    m_sQueueSample.m_nSampleIndex = sample;
    m_sQueueSample.m_bReflections = 0;
    m_sQueueSample.m_nLoopCount = 0;
    m_sQueueSample.m_bIs2D = 0;
    m_sQueueSample.m_bStatic = 0;
    m_sQueueSample.m_nPan = 0;
    m_sQueueSample.m_nBankIndex = bank;
    m_sQueueSample.m_nCounter = counter;
    m_sQueueSample.m_nFrequency = freq;
    m_sQueueSample.m_nVolume = volume;
    m_sQueueSample.m_nPriority = priority;
    m_sQueueSample.m_nFramesToPlay = static_cast<u8>(framesToPlay);
    reinterpret_cast<cAudioManager*>(AudioManager)->AddSampleToRequestedQueue(0);
    if (notStereo == 0) {
        m_sQueueSample.m_nPan = 0x7f;
        reinterpret_cast<cAudioManager*>(AudioManager)->AddSampleToRequestedQueue(0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9030);
#endif

#ifdef NON_MATCHING
static void ConstructAudioManagerIfNeeded(u32 shouldConstruct, u32 flag) __asm__("FUN_002a90c8");
static void ConstructAudioManagerIfNeeded(u32 shouldConstruct, u32 flag) {
    if (flag == 0xffff && shouldConstruct != 0) {
        ConstructAudioManager(reinterpret_cast<cAudioManager*>(AudioManager));
    }
}
#else
extern "C" void FUN_002a90c8(u32 param_1, u32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        ConstructAudioManager(reinterpret_cast<cAudioManager*>(AudioManager));
    }
}
#endif

#ifdef NON_MATCHING
void InitAudioManagerGlobal(void) __asm__("FUN_002a90f8");
void InitAudioManagerGlobal(void) {
    FUN_002a90c8(1, 0xffff);
}
#else
extern "C" void FUN_002a90f8(void) {
    FUN_002a90c8(1, 0xffff);
}
#endif

#ifdef NON_MATCHING
struct Im3DBuffer {
    u32 m_nCapacity;     // 0x00
    u32 m_nField04;      // 0x04
    u32 m_nField08;      // 0x08
    u32 m_nField0C;      // 0x0C
    u32 m_nField10;      // 0x10
    u32 m_nIndexMask;    // 0x14
    u32 m_nField18;      // 0x18
    u32 m_nField1C;      // 0x1C
    u32 m_nField20;      // 0x20
};

Im3DBuffer* Im3DBufferInit(Im3DBuffer* buffer, u32 count) __asm__("FUN_002a9118");

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
Im3DBuffer* Im3DBufferInit(Im3DBuffer* buffer, u32 count) {
    u32 capacity = 0x40;
    if (count < 0x41) {
        capacity = count;
    }
    buffer->m_nCapacity = capacity;
    u32 value = capacity - 1;
    u32 bits = 0;
    while (value != 0) {
        value >>= 1;
        bits++;
    }
    buffer->m_nField0C = 0;
    buffer->m_nIndexMask = (1u << ((bits + 2) & 0x1f)) - 1;
    buffer->m_nField10 = 0;
    buffer->m_nField04 = 0;
    buffer->m_nField08 = 0;
    return buffer;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9118);
#endif

#ifdef NON_MATCHING
void Im3DBufferDelete(void* buffer, u32 flags) __asm__("FUN_002a9180");
void Im3DBufferDelete(void* buffer, u32 flags) {
    if (flags & 1) {
        FreeMemory(buffer);
    }
}
#else
extern "C" void FUN_002a9180(void* param_1, u32 param_2) {
    if (param_2 & 1) {
        FreeMemory(param_1);
    }
}
#endif

#ifdef NON_MATCHING
struct Im3DBufferCallbackArgs {
    void* m_pOnInit;
    void* m_pOnWritePackets;
    void* m_pOnCallback3;
    Im3DBuffer* m_pBuffer;
    void* m_pTarget;
};

void RegisterIm3DBufferCallbacks(Im3DBuffer* buffer, void* target) __asm__("FUN_002a91a8");
void RegisterIm3DBufferCallbacks(Im3DBuffer* buffer, void* target) {
    Im3DBufferCallbackArgs args;
    args.m_pOnInit = (void*)FUN_002a9268;
    args.m_pOnWritePackets = (void*)WriteIm3DBlockPackets;
    args.m_pOnCallback3 = (void*)FUN_002a9538;
    args.m_pBuffer = buffer;
    args.m_pTarget = target;
    FUN_0017a2e0(target, (void*)func_003ABAA0, D_003AC670, (buffer->m_nCapacity << 2) | 1, D_00487FD8, 0, &args);
}
#else
__asm__(".balign 8\n");
extern "C" void FUN_002a91a8(s32* a0, void* a1) {
    void* s[5];
    s[0] = (void*)FUN_002a9268;
    s[1] = (void*)WriteIm3DBlockPackets;
    s[2] = (void*)FUN_002a9538;
    s[3] = a0;
    s[4] = a1;
    FUN_0017a2e0(a1, (void*)func_003ABAA0, D_003AC670, (*a0 << 2) | 1, D_00487FD8, 0, s);
}
#endif

#ifdef NON_MATCHING
struct Im3DBlock {
    u32 m_nField00;        // 0x00
    u32 m_apData[2];       // 0x04, 0x08
    u32 m_nFlags;          // 0x0C
    u32 m_nCount;          // 0x10
    u32 m_nField14;        // 0x14
    u32 m_nField18;        // 0x18
    u32 m_nGifNLoop[2];    // 0x1C, 0x20
};

void SetupIm3DBlock(Im3DBlock* block, u32 data, u32 count, s32 flags) __asm__("FUN_002a9228");
void SetupIm3DBlock(Im3DBlock* block, u32 data, u32 count, s32 flags) {
    block->m_nField18 = 1;
    block->m_nFlags = (flags != 0) ? 1 : 0;
    block->m_nCount = count;
    block->m_apData[0] = data;
    block->m_apData[1] = 0;
    Timer2_SetRenderFlagDirty();
}
#else
extern "C" void FUN_002a9228(u32* self, u32 a1, u32 a2, s32 a3) {
    self[6] = 1;
    if (a3 != 0) {
        self[3] = 1;
    } else {
        self[3] = 0;
    }
    self[4] = a2;
    self[1] = a1;
    self[2] = 0;
    Timer2_SetRenderFlagDirty();
}
#endif

#ifdef NON_MATCHING
void InitIm3DBlockGifNLoops(void* target, Im3DBlock* block) __asm__("FUN_002a9268");
void InitIm3DBlockGifNLoops(void* target, Im3DBlock* block) {
    u8 buf[16];
    block->m_nGifNLoop[0] = VU1Program_Find(target, (void*)func_003ABAA0, buf);
    block->m_nGifNLoop[1] = VU1Program_Find(target, D_003ABB38, buf);
}
#else
extern "C" void FUN_002a9268(void* a0, u32* a1) {
    u8 buf[16];
    a1[7] = VU1Program_Find(a0, (void*)func_003ABAA0, buf);
    a1[8] = VU1Program_Find(a0, D_003ABB38, buf);
}
#endif

#ifdef NON_MATCHING
struct Im3DPacketHeader {
    u64 m_nDmaTag;         // 0x00
    u32 m_nPad08;          // 0x08
    u32 m_nVifCode0;       // 0x0C
    u32 m_nCount;          // 0x10
    u32 m_nField14;        // 0x14
    u32 m_nProgram;        // 0x18
    u32 m_nPad1C;          // 0x1C
    union {
        u64 m_nRefTag;     // 0x20
        struct {
            u32 m_nRefVifCode; // 0x20
            u32 m_nRefAddress; // 0x24
        };
    };
    u32 m_nPad28;          // 0x28
    u32 m_nVifCode1;       // 0x2C
}; // 0x30

struct Im3DPacketTail {
    u64 m_nStreamTag;      // 0x00
    u32 m_nPad08;          // 0x08
    u32 m_nCallCode;       // 0x0C
}; // 0x10

static inline void InitIm3DPacketHeader(Im3DPacketHeader* header, const Im3DBlock* block,
                                        u32 count, u32 size, u64 program) {
    header->m_nDmaTag = 0x10000001ULL;
    header->m_nPad08 = 0;
    header->m_nVifCode0 = 0x6C018000;
    header->m_nCount = count;
    header->m_nField14 = block->m_nField14;
    header->m_nProgram = static_cast<u32>(program);
    header->m_nPad28 = 0;
    header->m_nVifCode1 = (size << 16) | 0x6C008001;
}

// Writes the GIF packets for an immediate-geometry block.
u64 WriteIm3DBlockPackets(u64 program, Im3DBlock* block) {
    u32 total = 0;
    u32 mask = 1;

    for (s32 i = 0; i < 2; i++) {
        if (block->m_apData[i] == 0) {
            mask <<= 1;
            continue;
        }

        u32 count = block->m_nCount;
        u32 dataBytes = count << 2;

        if ((block->m_nFlags & mask) == 0) {
            u32 freeBytes = GsBuffer_GetFreeSpace(&GsBuffer);
            Im3DPacketHeader* packet = NULL;
            if (freeBytes >= 0x40) {
                packet = reinterpret_cast<Im3DPacketHeader*>(GsBuffer.GetPacketCursor());
                GsBuffer.AdvancePacketCursor(0x40);
            }

            u32 size = (dataBytes == 0x100) ? 0 : dataBytes;
            InitIm3DPacketHeader(packet, block, count, size, program);
            packet->m_nRefVifCode = 0x30000000u | size;
            packet->m_nRefAddress = block->m_apData[i];
            Im3DPacketTail* tail = reinterpret_cast<Im3DPacketTail*>(packet + 1);
            tail->m_nStreamTag = 0x30000000ULL;
            tail->m_nPad08 = 0;
            tail->m_nCallCode = block->m_nGifNLoop[i] | 0x14000000;
        } else {
            u32 packetBytes = (dataBytes + 4) << 4;
            u32 freeBytes = GsBuffer_GetFreeSpace(&GsBuffer);
            Im3DPacketHeader* packet = NULL;
            if (freeBytes >= packetBytes) {
                packet = reinterpret_cast<Im3DPacketHeader*>(GsBuffer.GetPacketCursor());
                GsBuffer.AdvancePacketCursor(packetBytes);
            }

            u32 size = (dataBytes == 0x100) ? 0 : dataBytes;
            InitIm3DPacketHeader(packet, block, count, size, program);
            packet->m_nRefTag = static_cast<u64>(0x10000000u | size);

            MemCpy(reinterpret_cast<void*>(packet + 1),
                         reinterpret_cast<const void*>(static_cast<u32>(block->m_apData[i])),
                         static_cast<s32>(count << 6));

            Im3DPacketTail* tail = reinterpret_cast<Im3DPacketTail*>(
                reinterpret_cast<u8*>(packet) + sizeof(Im3DPacketHeader) + (size << 4));
            tail->m_nStreamTag = 0x30000000ULL;
            tail->m_nPad08 = 0;
            tail->m_nCallCode = block->m_nGifNLoop[i] | 0x14000000;
        }

        total += 1 + count * 4;
        mask <<= 1;
    }

    block->m_nField18 = 0;
    return static_cast<u64>(total);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a92c0);
#endif

#ifdef NON_MATCHING
u64 FlushIm3DBlockPackets(u64 program, Im3DBlock* block) __asm__("FUN_002a9538");
u64 FlushIm3DBlockPackets(u64 program, Im3DBlock* block) {
    if (block->m_nField18 != 0) {
        return WriteIm3DBlockPackets(program, block);
    }
    return 0;
}
#else
extern "C" u64 FUN_002a9538(u64 param_1, u8* param_2) {
    if (*(s32*)(param_2 + 0x18) != 0) {
        return WriteIm3DBlockPackets(param_1, reinterpret_cast<Im3DBlock*>(param_2));
    }
    return 0;
}
#endif

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A9560);
