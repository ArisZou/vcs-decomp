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

extern "C" {
    extern u32 D_004CD104;
    extern u32 D_00488EB4;
    extern u32 D_006F4D44;
    extern u8 D_004CDA08;
    extern u8 D_00487F90[];
    extern u8 D_00487FD0;
    extern u32 D_00487FD4;
    extern u8 D_00487FD8[];
    extern u8 D_003ABB38[];
    extern u8 D_003AC670[];
    extern void* D_0051E490;
    extern u8 D_00514A90[];
    extern u8 func_003ABAA0[];
    extern u8 D_004E41E0[];
    extern s32 D_00481910;
    extern u8 D_00486DF0;
    extern u8 D_0048A654;
    extern s32 D_004CD2AC;
    extern u8 D_004B1A78[];
    extern u8 D_004B1A90[];
    extern u8 D_004B1AA8[];
    extern u8 D_00485AA8[];
    extern u8 D_006F4DA0;
    extern u8 D_00487EA0[];
    extern CVectorPad D_004E52B0;
    extern CVectorPad D_004E52D0;
    extern s32 D_00487E14;
    extern f32 D_00514A34;
    extern f32 D_00514A38;
    extern GsBuffer00520F90 D_00520F90;
    extern u8* D_0048A040;
    extern u8 D_004CD128;
    extern CPlayerInfo D_004E4910[];
    extern CVectorPad D_006F4D00;
    extern f32 D_00487E04;
    extern f32 D_004CD110;
    extern f32 D_00487AC4;
    extern f32 D_00487AC8;
    extern f32 D_00514A48;
    extern CEntity* D_004CD184;
    extern s32 nUsingWhichCamera __asm__("D_00487ACC");
    extern CPed* pStoredCopPed __asm__("D_00487AD0");
    extern const s32 D_004B1950[5];
    extern tLockOnCameraParams D_00487AD8[3];
    extern f32 D_00487488;
    extern f32 D_00487E3C;
    extern f32 D_00487E40;
    extern f32 D_00487E44;
    extern f32 D_00487E48;
    extern f32 D_00487E4C;
    extern f32 D_00487E50;
    extern CVectorPad D_00514A20;
    extern s32 D_00514A30;
    extern void* D_0048F3D0;
    extern s32 D_00489F7C;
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
    void FUN_00194858(f32, const CVectorPad*, s32, s16*, s16, CEntity**, s32, s32, s32, s32, s32, s32);
    s32 FUN_001908c0(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**,
                    s32, s32, s32, s32, s32 = 0, s32 = 0, s32 = 0, s32 = 0, s32 = 0);
    s32 GetWaterZAtXY(f32, f32, f32*) __asm__("FUN_0026f108");
    void FUN_0018f400(f32, void*);
    void* FUN_0024a3e0(void);
    s32 FUN_002a2e30(CCam*);
    f32 FUN_002a4d38(u8*);
    s32 FUN_002a4ec8(CCam*, const CVectorPad*, s32);
    s16 FUN_00286148(void*);
    s32 FUN_00286630(void*);
    s16 FUN_00286af0(void*);
    s16 FUN_00286b20(void*);
    s32 FUN_002852c0(void*);
    s32 FUN_00285460(void*);
    s32 FUN_002866a8(void*);
    s32 FUN_00377560(CCamera*, s32, s32*);
    f32 FUN_003f3410(CVehicle*);
    s32 FUN_002cea98(CWeapon*);
    f32 FUN_0044a548(f32);

    s32 FUN_0010d868(void*);
    s32 FUN_0010de78(void*, u8);
    CPed* FUN_0024a430(void);
    CWeaponInfo* FUN_00407120(s32);
    s32 FUN_002cea70(void*);
    s32 FUN_00219d50(void*);
    CVectorPad* FUN_002962d8(CVectorPad*, void*, void*);
    s32 FUN_00286928(void*);
    s32 FUN_00286a20(void*);
    f32 FUN_00449d60(f32);
    f32 FUN_0044aa28(f32, f32);
    void FUN_00470fa8(void);
    s32 FUN_002af658(void*);
    void FUN_004792c0(void*);
    void FUN_002a5590(CCam*, const CVector*);
    void FUN_002a4d90(CCam*, f32);
    void FUN_0029f960(CCam*);
    s32 FUN_0026ee50(f32, f32, f32, f32*, s32);
    s32 FUN_0026f108(f32, f32, f32, f32*);
    void FUN_0010de00(void*, u8);
    void FUN_0010e258(void*, s32);
    void FUN_0010e2b8(void*, u8);
    void FUN_0010e2c0(void*, u8);
    void FUN_0010e2c8(void*, u8);
    void FUN_0010e2d0(void*, u8);
    void FUN_0010e320(void*, u8);
    void FUN_0010e3e8(void*);
    void FUN_0010e410(void*, u8);
    void FUN_0010e448(void*);
    f32 FUN_001967f8(f32, f32, f32, s32*);
    f32 FUN_004080b8(void);
    void FUN_0036d480(CEntity*, CEntity**);
    s32 FUN_002a40e0(CCam*, CEntity*, CPed*, const CVectorPad*, CVectorPad*);
    s32 FUN_002a4538(CCam*, CEntity*, CEntity*, const CVector*, CVectorPad*);
    s32 FUN_002a4740(CCam*, CEntity*, CPed*, const CVectorPad*, CVectorPad*);
    void FUN_0010e1a0(void*, s32, s32);
    void FUN_0010e128(void*, s32, u32);
    u8 FUN_0010e1c8(void*, u32);
    void FUN_0010e1f8(void*, s32);
    void FUN_0010e328(void*, s32, s32, u32, s32, s32);
    void FUN_0010e3e0(void*, s32, s32);
    void FUN_0010df98(u8*, s32, u32, s32);
    s32 FUN_0010d770(void*, s32);
    void FUN_00154b68(s32, s32);
    void FUN_001b57c8(cAudioManager*);
    void FUN_001c3050(void*);
    void FUN_001c72c0(cAudioManager*);
    void FUN_002a68c0(cAudioManager*, s32);
    void FUN_0017a2e0(void*, void*, void*, s32, void*, s32, void*);
    u32 FUN_0017a748(void*, void*, void*);
    void FUN_00188a20(void*);
    void FUN_00188cc0(u8*);
    void FUN_00188ed0(u8*);
    void FUN_00189310(u8*, s32);
    void FUN_001893e8(u8*);
    f32 FUN_0018f448(void*);
    void FUN_0018f3b0(f32, void*);
    s32 FUN_00197908(f32, const CVectorPad*, void*, s32, s32, s32, s32, s32, s32);
    void FUN_001b5258(cAudioManager*);
    void FUN_001b5490(void*);
    void FUN_001b5590(void*);
    void FUN_001b5598(void*, u32);
    void FUN_001b5b18(void*, u32);
    void FUN_001c7208(void*, u8);
    u32 FUN_0021deb0(void);
    void FUN_0021e170(const void*, const void*, u32, s32);
    void FUN_0027f1b0(cAudioManager*);
    void FUN_0027f1e8(cAudioManager*);
    void FUN_002924a0(CCam*);
    CVectorPad* FUN_00377460(CCamera*);
    void FUN_002a5ea0(u32, u32);
    void* FUN_002a5f78(void*);
    void FUN_002a6ed0(cAudioManager*);
    void FUN_002a75d8(cAudioManager*);
    void FUN_002a7658(void*, s32);
    void FUN_002a78b0(cAudioManager*, u8);
    void FUN_002a7998(cAudioManager*);
    void FUN_002a7cc8(cAudioManager*);
    void FUN_002a8218(cAudioManager*);
    void FUN_002a84c0(cAudioManager*);
    void FUN_002a8e70(cAudioManager*);
    void FUN_002a8ec8(cAudioManager*);
    void FUN_002a8f90(cAudioManager*);
    void FUN_002a90c8(u32, u32);
    void FUN_002a9268(void*, u32*);
    u64 FUN_002a92c0(u64, void*);
    u64 FUN_002a9538(u64, u8*);
    void FUN_002bd1a8(void*);
    void FUN_002f7370(void);
    s32 FUN_0030c984(f32);
    void FUN_00311db8(cAudioManager*);
    void* FUN_002852a8(s32);
    s32 FUN_00285c20(void*);
    s32 FUN_00285dd0(void*);
    s32 FUN_00285940(void*);
    s32 FUN_00285ab0(void*);
    f32 FUN_00369178(f32);
    void FUN_00371938(f32, f32, f32, f32*, f32*, s32);
    f32 FUN_0044a648(f32, f32);
    u8 FUN_00377410(CCamera*);
    s32 FUN_003b5130(void*);
    u32 FUN_00408058(void);
    s32 FUN_0040d450(void);
    f32 FUN_0044a3c0(f32);
    void* FUN_0045ce10(void*, const void*, s32);
    void* FUN_0045cebc(void*, const void*, s32);
    u32 FUN_00478628(void*);
    void FUN_00468318(u32);
    void* FUN_00471400(void);
    bool FUN_002f4d00(void);
    f32 FUN_0044a1e8(f32);
    void FUN_00371a98(f32, CCamera*, CVectorPad*, CVectorPad*, CVectorPad*);
    void FUN_004792c8(void*);
    void FUN_004792f8(void*);
}

extern CVectorPad D_00514A40;
extern CVectorPad D_00514A50;
extern CVectorPad D_00514A60;
extern CVectorPad D_00514A70;

#ifdef NON_MATCHING
// CCam::Process_Player_Fallen_Water
extern "C" void FUN_002994e8(CCam* cam, const CVectorPad* target, f32, f32, f32) {
    D_006F4DA0 = 0;
    cam->FOV = 70.0f;
    cam->Source = cam->m_vecLastAboveWaterCamPosition;
    cam->Source.z += 4.0f;
    cam->Front.x = target->x - cam->Source.x;
    cam->Front.y = target->y - cam->Source.y;
    cam->Front.z = target->z - cam->Source.z;
    cam->Front.Normalise();
    FUN_002924a0(cam);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002994e8);
#endif

#ifdef NON_MATCHING
// CCam::Process_SpecialFixedForSyphon
extern "C" void FUN_00299610(CCam* cam, const CVectorPad* target,
                             f32, f32, f32) {
    cam->Source = cam->m_cvecCamFixedModeSource;
    cam->m_cvecTargetCoorsForFudgeInter = *target;
    cam->m_cvecTargetCoorsForFudgeInter.z += cam->m_fSyphonModeTargetZOffSet;
    cam->Front = *target - cam->Source;

    CVectorPad origSource = cam->Source;
    FUN_00371a98(cam->FOV, &D_006F44D0, &origSource,
                 &cam->m_cvecTargetCoorsForFudgeInter, &cam->Source);
    cam->Front.z += cam->m_fSyphonModeTargetZOffSet;

    FUN_002924a0(cam);

    cam->Up += cam->m_cvecCamFixedModeUpOffSet;
    cam->Up.Normalise();
    CVectorPad left = CrossProduct(cam->Up, cam->Front);
    left.Normalise();
    cam->Front = CrossProduct(left, cam->Up);
    cam->Front.Normalise();
    cam->FOV = 70.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_00299610);
#endif

#ifdef NON_MATCHING
// CCam::Process_WheelCam
extern "C" bool FUN_00299998(CCam* cam, const CVectorPad*, f32, f32, f32) {
    cam->FOV = 70.0f;

    CEntity* target = (CEntity*)cam->CamTargetEntity;
    CVectorPad wheelPos;
    if (target->IsPed()) {
        cam->Source = Multiply3x3(target->m_matrix, CVectorPad(-0.3f, -0.5f, 0.1f));
        cam->Source += target->GetPosition();
        cam->Front = CVectorPad(1.0f, 0.0f, 0.0f);
    } else {
        CBaseModelInfo* model = CModelInfo::ms_modelInfoPtrs[target->m_nModelIndex];
        wheelPos = model->GetColModel()->m_boundBox.m_vecMin;
        wheelPos.x -= D_00487AC4;
        wheelPos.y = -2.3f;
        wheelPos.z = 0.3f;
        cam->Source = target->m_matrix * wheelPos;
        cam->Front = target->GetForward();
    }

    CVehicle* vehicle = (CVehicle*)target;
    CVectorPad newUp;
    CVectorPad right;
    if (target->IsVehicle() &&
        (vehicle->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI ||
         vehicle->GetVehicleAppearance() == VEHICLE_APPEARANCE_PLANE)) {
        wheelPos.x = -1.55f;
        right = target->GetRight();
        newUp = target->GetUp();
        cam->Source = target->m_matrix * wheelPos;
    } else if (target->IsVehicle() &&
               (vehicle->m_vehType == 1 || vehicle->m_vehType == 2)) {
        newUp = CVectorPad(0.0f, 0.0f, 1.0f);
        right = CrossProduct(cam->Front, newUp);
        right.Normalise();
        newUp = CrossProduct(right, cam->Front);
        newUp.Normalise();

        CVectorPad boatCamPos(0.0f, 0.0f, 0.0f);
        if (vehicle->m_pDriver != NULL) {
            CPed* driver = (CPed*)vehicle->m_pDriver;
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
            cam->Source = boatCamPos;
        } else {
            cam->Source.z += D_00514A48 + D_00514A48;
        }
    } else if (target->IsVehicle() && vehicle->m_vehType == 6) {
        newUp = CVectorPad(0.0f, 0.0f, 1.0f);
        cam->Front = CrossProduct(newUp, target->GetRight());
        cam->Front.Normalise();
        right = CrossProduct(cam->Front, newUp);
        right.Normalise();

        wheelPos.x += D_00487AC4 - D_00487AC8;
        cam->Source = target->GetPosition();
        cam->Source += wheelPos.x * target->GetRight();
        cam->Source += wheelPos.y * cam->Front;
        cam->Source += wheelPos.z * newUp;
    } else {
        newUp = CVectorPad(0.0f, 0.0f, 1.0f);
        right = CrossProduct(cam->Front, newUp);
        right.Normalise();
        newUp = CrossProduct(right, cam->Front);
        newUp.Normalise();
    }

    f32 roll = FUN_0044a0e0(
        (f32)(CTimer::GetTimeInMilliseconds() & 0x1FFFF) * 4.79369e-05f);
    f32 rollAngle = roll * 0.4f;
    cam->Up = FUN_0044a0e0(rollAngle) * newUp + FUN_0044a2d0(rollAngle) * right;

    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    D_004CD184 = target;
    s32 blocked = FUN_001908c0(&cam->Source, &target->GetPosition(), &colPoint,
                               &hitEntity, 1, 0, 0, 1);
    D_004CD184 = NULL;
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
extern "C" bool FUN_0029a8f0(CCam* cam) {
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

    cam->FOV = 45.0f;
    CEntity* targetEntity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);

    if (cam->ResetStatics != 0) {
        nUsingWhichCamera = 0;

        CPed* targetPed = NULL;
        if (targetEntity->IsPed()) {
            targetPed = static_cast<CPed*>(targetEntity);
            targetPed->m_pedIK.GetComponentPosition(targetPos, 1);
            if (FUN_0024a430() != NULL &&
                static_cast<CPed*>(FUN_0024a430())->m_pArrestingCop != NULL) {
                cop = static_cast<CPed*>(FUN_0024a430())->m_pArrestingCop;
            }
            if (cop != NULL && FUN_004080b8() > 0.5f) {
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
                static_cast<CPed*>(targetVehicle->m_pDriver)->IsPlayer()) {
                targetPed = static_cast<CPed*>(targetVehicle->m_pDriver);
                targetPed->m_pedIK.GetComponentPosition(targetPos, 1);
            } else {
                targetPed = NULL;
                targetPos = targetEntity->GetPosition();
            }
            if (FUN_0024a430() != NULL &&
                static_cast<CPed*>(FUN_0024a430())->m_pArrestingCop != NULL) {
                cop = static_cast<CPed*>(FUN_0024a430())->m_pArrestingCop;
            }
            if (cop != NULL && FUN_004080b8() > 0.65f) {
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
                    foundPos = FUN_002a40e0(cam, static_cast<CEntity*>(TheCamera.m_pTargetEntity), cop, &targetPos, &camSource);
                    pStoredCopPed = cop;
                    cop = NULL;
                } else if (targetPed != NULL) {
                    for (s32 j = 0; j < targetPed->m_nNumNearPeds; j++) {
                        CPed* nearPed = targetPed->m_apNearPeds[j];
                        if (nearPed->m_nPedState == 0x36) {
                            foundPos = FUN_002a40e0(cam, static_cast<CEntity*>(TheCamera.m_pTargetEntity), nearPed,
                                                    &targetPos, &camSource);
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
                    foundPos = FUN_002a4538(cam, static_cast<CEntity*>(TheCamera.m_pTargetEntity), cop,
                                            reinterpret_cast<const CVector*>(&targetPos),
                                            &camSource);
                    pStoredCopPed = cop;
                    cop = NULL;
                } else if (targetPed != NULL) {
                    for (s32 j = 0; j < targetPed->m_nNumNearPeds; j++) {
                        CPed* nearPed = targetPed->m_apNearPeds[j];
                        if (nearPed->m_nPedState == 0x36) {
                            foundPos = FUN_002a4538(cam, static_cast<CEntity*>(TheCamera.m_pTargetEntity), nearPed,
                                                    reinterpret_cast<const CVector*>(&targetPos),
                                                    &camSource);
                        }
                        if (foundPos != 0) {
                            pStoredCopPed = nearPed;
                            break;
                        }
                    }
                }
                break;
            case ARRESTCAM_LAMPPOST:
                foundPos = FUN_002a4740(cam, static_cast<CEntity*>(TheCamera.m_pTargetEntity), cop, &targetPos, &camSource);
                break;
            }

            if (foundPos != 0) {
                if (pStoredCopPed != NULL) {
                    FUN_0036d480(pStoredCopPed, reinterpret_cast<CEntity**>(&pStoredCopPed));
                }
                nUsingWhichCamera = arrestModes[i];
                if (arrestModes[i] == ARRESTCAM_ALONGGROUND) {
                    f32 rnd = FUN_004080b8() * 5.0f;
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

        cam->Source = camSource;
        origSource = cam->Source;
        FUN_00371a98(cam->FOV, &TheCamera, &origSource, &targetPos, &cam->Source);

        cam->Front = targetPos - cam->Source;
        cam->Front.Normalise();
        cam->Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(cam->Front, cam->Up);
        right.Normalise();
        cam->Up = CrossProduct(right, cam->Front);

        if (nUsingWhichCamera != 0) {
            cam->ResetStatics = 0;
        }
        return true;
    }

    if (targetEntity->IsPed()) {
        static_cast<CPed*>(targetEntity)->m_pedIK.GetComponentPosition(targetPos, 1);
    } else if (targetEntity->IsVehicle()) {
        CVehicle* targetVehicle = static_cast<CVehicle*>(targetEntity);
        if (targetVehicle->m_pDriver != NULL &&
            static_cast<CPed*>(targetVehicle->m_pDriver)->IsPlayer()) {
            static_cast<CPed*>(targetVehicle->m_pDriver)->m_pedIK.GetComponentPosition(targetPos, 1);
        } else {
            targetPos = targetEntity->GetPosition();
        }
    } else {
        return false;
    }

    if (nUsingWhichCamera == ARRESTCAM_OVERSHOULDER && pStoredCopPed != NULL) {
        foundPos = FUN_002a40e0(cam, static_cast<CEntity*>(TheCamera.m_pTargetEntity), pStoredCopPed, &targetPos, &camSource);
        f32 newZ = cam->Source.z + CTimer::GetTimeStep() * 0.1f;
        if (camSource.z > newZ) {
            camSource.z = newZ;
        }
    } else if (nUsingWhichCamera >= ARRESTCAM_ALONGGROUND_RIGHT &&
               nUsingWhichCamera <= ARRESTCAM_ALONGGROUND_LEFT_UP) {
        camSource = cam->Source;
        cam->Front = targetPos - cam->Source;
        cam->Front.Normalise();
        cam->Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(cam->Front, cam->Up);
        right.Normalise();
        if (nUsingWhichCamera == ARRESTCAM_ALONGGROUND_LEFT ||
            nUsingWhichCamera == ARRESTCAM_ALONGGROUND_LEFT_UP) {
            right.x = -right.x;
            right.y = -right.y;
            right.z = -right.z;
        }
        probe = camSource + right * 0.5f;
        if (FUN_00197908(0.4f, &probe, static_cast<CEntity*>(TheCamera.m_pTargetEntity),
                         1, 1, 0, 1, 0, 1) == 0) {
            foundPos = 1;
            camSource += right * (CTimer::GetTimeStep() * 0.1f);
            if (nUsingWhichCamera == ARRESTCAM_ALONGGROUND_RIGHT_UP ||
                nUsingWhichCamera == ARRESTCAM_ALONGGROUND_LEFT_UP) {
                camSource.z += CTimer::GetTimeStep() * 0.05f;
            } else {
                s32 foundGround = 0;
                f32 groundZ = FUN_001967f8(camSource.x, camSource.y, camSource.z,
                                           &foundGround);
                if (foundGround != 0) {
                    camSource.z = groundZ + 0.7f;
                }
            }
        }
    } else if (nUsingWhichCamera == ARRESTCAM_LAMPPOST) {
        camSource = cam->Source;
        cam->Front = targetPos - cam->Source;
        cam->Front.z = 0.0f;
        cam->Front.Normalise();
        cam->Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(cam->Front, cam->Up);
        right.Normalise();
        cam->Front = targetPos - cam->Source + right * 10.0f;
        cam->Front.z = 0.0f;
        cam->Front.Normalise();
        probe = camSource + cam->Front * 0.5f;
        if (FUN_00197908(0.4f, &probe, static_cast<CEntity*>(TheCamera.m_pTargetEntity),
                         1, 1, 0, 1, 0, 1) == 0) {
            foundPos = 1;
            camSource += cam->Front * (CTimer::GetTimeStep() * 0.1f);
        }
    }

    if (foundPos != 0) {
        cam->Source = camSource;
        origSource = cam->Source;
        FUN_00371a98(cam->FOV, &TheCamera, &origSource, &targetPos, &cam->Source);
        cam->Front = targetPos - cam->Source;
        cam->Front.Normalise();
        cam->Up = CVectorPad(0.0f, 0.0f, 1.0f);
        CVectorPad right = CrossProduct(cam->Front, cam->Up);
        right.Normalise();
        cam->Up = CrossProduct(right, cam->Front);
    } else {
        origSource = cam->Source;
        FUN_00371a98(cam->FOV, &TheCamera, &origSource, &targetPos, &cam->Source);
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029a8f0);
#endif

#ifdef NON_MATCHING
// CCam::ProcessArrestCamTwo
extern "C" s32 FUN_0029be08(CCam* cam) {
    if (!cam->ResetStatics) {
        return 1;
    }
    cam->ResetStatics = 0;

    CPlayerPed* player = D_004E4910[D_004CD128].m_pPed;
    f32 sourceX;
    f32 sourceY;
    if (&TheCamera.Cams[TheCamera.ActiveCam] == cam) {
        CCam& other = TheCamera.Cams[(TheCamera.ActiveCam + 1) % 2];
        sourceX = other.Source.x;
        sourceY = other.Source.y;
    } else {
        CCam& active = TheCamera.Cams[TheCamera.ActiveCam];
        sourceX = active.Source.x;
        sourceY = active.Source.y;
    }

    for (s32 i = 0; i <= 1; i++) {
        s32 dir = (i == 0) ? 1 : -1;

        cam->FOV = 60.0f;
        CVectorPad target = player->GetPosition();
        cam->Beta = CVectorAtan2(target.y - sourceY, target.x - sourceX);
        if (cam->Beta < 0.0f) {
            cam->Beta += 6.2831855f;
        }

        f32 betaOffset = (f32)(dir * 0x50) * 0.017453294f;
        f32 angle = cam->Beta + betaOffset;
        cam->Source = target;
        cam->Source.x += 11.5f * FUN_0044a0e0(angle);
        cam->Source.y += 11.5f * FUN_0044a2d0(angle);

        CVectorPad toCamera = cam->Source - target;
        toCamera.Normalise();
        target.x += 0.4f * toCamera.x;
        target.y += 0.4f * toCamera.y;

        if (CWorld::GetIsLineOfSightClear(&cam->Source, &target, 1, 1, 0, 1, 0, 1, 1)) {
            cam->Source.z += 5.5f;
            target.x -= 0.8f * toCamera.x;
            target.y -= 0.8f * toCamera.y;
            target.z += 2.2f;
            cam->m_cvecTargetCoorsForFudgeInter = target;
            cam->Front = target - cam->Source;
            cam->ResetStatics = 0;
            FUN_002924a0(cam);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029be08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam::Process_LockOn (modes MODE_SYPHON / MODE_SYPHON_CRIM_IN_FRONT in VCS)
extern "C" void FUN_0029c280(CCam* cam, const CVectorPad* cameraTarget, f32, f32, f32) {
    if (D_00514A30 == 0) {
        D_00514A20.x = 0.0f;
        D_00514A20.y = 0.0f;
        D_00514A20.z = 0.0f;
        D_00514A30 = 1;
    }

    if (!cam->CamTargetEntity->IsPed()) {
        return;
    }

    CPed* targetPed = static_cast<CPed*>(cam->CamTargetEntity);
    if (!targetPed->IsPlayer()) {
        return;
    }

    CWeapon* weapon = &targetPed->m_Weapons[targetPed->m_nActiveWeaponSlot];
    CWeaponInfo* weaponInfo = FUN_00407120(weapon->m_eWeaponType);
    s32 cameraMode = 0;

    if (FUN_002cea70(weapon) != 0) {
        cameraMode = 2;
    }

    if (targetPed == FUN_0024a430()) {
        CPed* player = FUN_0024a430();
        bool useVehicleMode = false;
        if ((player->m_nPlayerFlagsCC8 & 0x0008000000000000ULL) != 0 &&
            player->m_pMyVehicle != NULL) {
            useVehicleMode = FUN_00219d50(player) != 0;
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
        if (cam->ResetStatics == 0) {
            f32 plus = cam->FOV + CTimer::GetTimeStep();
            if (plus < targetFov) {
                cam->FOV = plus;
            } else {
                f32 minus = cam->FOV - CTimer::GetTimeStep();
                if (targetFov < minus) {
                    cam->FOV = minus;
                } else {
                    cam->FOV = targetFov;
                }
            }
        } else {
            cam->FOV = targetFov;
        }
    }

    f32 verticalOffset;
    f32 horizontalOffset;
    if (weaponInfo->m_eWeaponFire == 0) {
        if (cam->ResetStatics == 0) {
            if (TheCamera.m_uiTransitionState == 0) {
                f32 f = FUN_0044aa28(0.96f, CTimer::GetTimeStep());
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
        f32 halfFovRad = cam->FOV * 0.008726647f;
        f32 tanHalfFov = FUN_0044a3c0(halfFovRad);
        f32 xCross = (TheCamera.m_f3rdPersonCHairMultX - 0.5f) * 2.0f;
        horizontalOffset = FUN_00449d60(xCross * tanHalfFov);

        f32 yCross = 0.5f - TheCamera.m_f3rdPersonCHairMultY;
        f32 invAspect = 1.0f / D_00487488;
        f32 tanHalfFov2 = FUN_0044a3c0(halfFovRad);
        verticalOffset = FUN_00449d60((yCross + yCross) * invAspect * tanHalfFov2);
        D_00487E3C = 0.0f;
    }

    if (cam->ResetStatics != 0) {
        cam->m_bCollisionChecksOn = 1;
        cam->m_nUnkB0 = 0;
        cam->AlphaSpeed = 0.0f;
        cam->BetaSpeed = 0.0f;
        cam->Alpha = D_00487AD8[cameraMode].m_fInitialAlpha;
        if (targetPed->m_pPointGunAt == NULL) {
            cam->Beta = (targetPed->m_fRotationCur - 1.5707964f) + horizontalOffset;
        }
    }

    CVectorPad targetCoors;
    CVectorPad helperTarget;
    FUN_002962d8(&helperTarget, cam, targetPed);
    targetCoors = helperTarget;

    if (cam->m_bResetTarget != 0) {
        cam->m_vecSmoothedTarget = targetCoors;
        cam->m_bResetTarget = 0;
    }

    CVectorPad vec70 = CVectorPad(0.0f, 0.0f, 0.0f);
    bool skipSmoothing = false;
    if (FUN_0024a430() != NULL) {
        if ((FUN_0024a430()->m_nPlayerFlagsCC8 & 0x00200000000000ULL) != 0) {
            if (FUN_0024a430()->m_attachedTo != NULL) {
                skipSmoothing = true;
            }
        }
    }

    if (!skipSmoothing) {
        CVectorPad delta = helperTarget - cam->m_vecSmoothedTarget;
        f32 factor = delta.Magnitude() * 0.2f;
        if (factor > 1.0f) {
            factor = 1.0f;
        }
        CVectorPad scaledNew = helperTarget * factor;
        vec70 = scaledNew;
        CVectorPad scaledOld = cam->m_vecSmoothedTarget * (1.0f - factor);
        targetCoors = scaledNew + scaledOld;
    }
    cam->m_vecSmoothedTarget = targetCoors;

    f32 targetZDelta = targetCoors.z - cameraTarget->z;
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
                smoothAimPoint = cam->ResetStatics == 0;
            }
        } else {
            smoothAimPoint = cam->ResetStatics == 0 && targetPed->m_nPedState == 0x11;
        }

        if (smoothAimPoint) {
            f32 f = FUN_0044aa28(0.9f, CTimer::GetTimeStep());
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
            yawAngle = FUN_0044a648(-aimDelta.x, aimDelta.y);
        }
        f32 targetBeta = yawAngle - 1.5707964f;

        f32 targetAlpha = 0.0f;
        f32 horizDist = CVectorSqrt(aimDelta.x * aimDelta.x + aimDelta.y * aimDelta.y);
        if (aimDelta.z != 0.0f || horizDist != 0.0f) {
            targetAlpha = FUN_0044a648(aimDelta.z, horizDist);
        }

        if (weaponInfo->m_eWeaponFire == 0) {
            targetAlpha *= FUN_0044a0e0(horizontalOffset);
        } else {
            vec70 = targetCoors - cam->Source;
            f32 distSource = vec70.Magnitude();
            f32 distAim = aimDelta.Magnitude();
            f32 minDistance = D_00487AD8[cameraMode].m_fBaseDistance;
            if (distSource < minDistance) {
                minDistance = distSource;
            }
            f32 scale = (minDistance + distAim) / distAim;
            horizontalOffset *= scale;
            verticalOffset *= scale;
        }

        if (targetPed != FUN_0024a430() ||
            ((FUN_0024a430()->m_nPlayerFlagsCC8 & 0x0008000000000000ULL) == 0)) {
            targetBeta += horizontalOffset;
            targetAlpha -= verticalOffset;
        }

        if (targetAlpha < -3.1415927f) {
            targetAlpha += 6.2831855f;
        } else if (targetAlpha > 3.1415927f) {
            targetAlpha -= 6.2831855f;
        }

        f32 step = CTimer::GetTimeStep() * 0.1f;
        if (cam->ResetStatics != 0) {
            step = 1000.0f;
        }

        f32 alphaDiff = targetAlpha - cam->Alpha;
        if (AbsF(alphaDiff) < step) {
            cam->Alpha = targetAlpha;
        } else if (alphaDiff < 0.0f) {
            cam->Alpha = cam->Alpha - step;
        } else {
            cam->Alpha = cam->Alpha + step;
        }

        f32 betaDiff = targetBeta - cam->Beta;
        if (betaDiff > 3.1415927f) {
            targetBeta -= 6.2831855f;
        } else if (betaDiff < -3.1415927f) {
            targetBeta += 6.2831855f;
        }

        f32 betaDiff2 = targetBeta - cam->Beta;
        if (AbsF(betaDiff2) < step) {
            cam->Beta = targetBeta;
        } else if (betaDiff2 < 0.0f) {
            cam->Beta = cam->Beta - step;
        } else {
            cam->Beta = cam->Beta + step;
        }

        cam->AlphaSpeed = 0.0f;
        cam->BetaSpeed = 0.0f;
    } else {
        f32 lookLR = (f32)(-FUN_00286928(FUN_002852a8(0)));
        f32 lookUD = (f32)FUN_00286a20(FUN_002852a8(0));
        f32 absLR = AbsF(lookLR);
        f32 absUD = AbsF(lookUD);
        f32 dt = CTimer::GetTimeStep();
        f32 betaDelta = absLR * (lookLR * 4.9e-5f) * 0.0008928572f * cam->FOV * dt;
        f32 alphaDelta = absUD * (lookUD * 4.9e-5f) * 0.0005357144f * cam->FOV * dt;
        f32 dampParam = D_00487E4C;
        if (absLR < 2.0f && absUD < 2.0f) {
            dampParam = D_00487E50;
        }
        f32 factor = FUN_0044aa28(dampParam, CTimer::GetTimeStep());
        cam->AlphaSpeed = factor * cam->AlphaSpeed + (1.0f - factor) * alphaDelta;
        cam->BetaSpeed = factor * cam->BetaSpeed + (1.0f - factor) * betaDelta;
        cam->Alpha += cam->AlphaSpeed;
        cam->Beta += cam->BetaSpeed;
    }

    cam->Beta = FUN_00369178(cam->Beta);
    if (cam->Beta < 0.0f) {
        cam->Beta += 6.2831855f;
    }

    if ((FUN_0024a430()->m_nPlayerFlagsCC8 & 0x0008000000000000ULL) == 0) {
        f32 maxAlpha = D_00487AD8[cameraMode].m_fMaxAlpha;
        if (maxAlpha < cam->Alpha) {
            cam->Alpha = maxAlpha;
        } else {
            f32 minAlpha = -D_00487AD8[cameraMode].m_fMinAlpha;
            if (cam->Alpha < minAlpha) {
                cam->Alpha = minAlpha;
            }
        }
    }

    f32 alphaForCos = cam->Alpha;
    if (alphaForCos > 0.0f) {
        alphaForCos *= D_00487AD8[cameraMode].m_fAlphaScale;
        if (alphaForCos > 1.5707964f) {
            alphaForCos = 1.5707964f;
        }
    }
    f32 cosAlphaForDistance = FUN_0044a0e0(alphaForCos);
    cameraDistance = D_00487AD8[cameraMode].m_fBaseDistance +
                     D_00487AD8[cameraMode].m_fDistanceScale * cosAlphaForDistance;

    CVectorPad front;
    f32 cosBeta = FUN_0044a0e0(cam->Beta);
    f32 cosAlpha = FUN_0044a0e0(cam->Alpha);
    f32 sinBeta = FUN_0044a2d0(cam->Beta);
    front.x = -cosBeta * cosAlpha;
    f32 cosAlpha2 = FUN_0044a0e0(cam->Alpha);
    front.y = -sinBeta * cosAlpha2;
    f32 sinAlpha = FUN_0044a2d0(cam->Alpha);
    front.z = sinAlpha;
    front.pad = targetCoors.pad;
    cam->Front = front;

    cam->Source.x = targetCoors.x - cameraDistance * cam->Front.x;
    cam->Source.y = targetCoors.y - cameraDistance * cam->Front.y;
    cam->Source.z = targetCoors.z - cameraDistance * cam->Front.z;
    cam->Source.pad = targetCoors.pad;
    cam->m_cvecTargetCoorsForFudgeInter = targetCoors;

    D_004CD184 = cam->CamTargetEntity;
    s32 losHit = FUN_001908c0(&targetCoors, &cam->Source, &colPoint, &hitEntity,
                              1, 1, 1, 1, 0, 0, 1, 0, 0);

    if (losHit != 0) {
        if (targetPed->m_nPedState == 0x11) {
            CVectorPad toSource = cam->Source - targetCoors;
            f32 probeDistance = toSource.Magnitude();
            s32 iterations = 40;

            for (;;) {
                cam->Source.z += 0.2f;
                if (iterations < 20) {
                    cam->Source.z += 0.3f;
                }
                if (iterations < 10) {
                    cam->Source.z += 0.5f;
                }

                CVectorPad direction = cam->Source - targetCoors;
                direction.Normalise();
                CVectorPad probe = targetCoors + direction * (probeDistance + 0.5f);
                cam->Source = probe;

                s32 probeHit = FUN_001908c0(&targetCoors, &cam->Source, &colPoint, &hitEntity,
                                            1, 1, 1, 1, 0, 0, 1, 0, 0);
                if (probeHit == 0) {
                    break;
                }

                f32 dot = -vec70.z;
                if (dot > 0.866f) {
                    cam->Source.x = colPoint.m_vecPosition.x + vec70.x * 0.1f;
                    cam->Source.y = colPoint.m_vecPosition.y + vec70.y * 0.1f;
                    cam->Source.z = colPoint.m_vecPosition.z + vec70.z * 0.1f;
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

            CVectorPad cameraDir = *cameraTarget - cam->Source;
            f32 cameraDirDistance = cameraDir.Magnitude();
            CVectorPad normCameraDir = cameraDir * (1.0f / cameraDirDistance);
            CVectorPad forward = targetPed->GetForward();
            CVectorPad cross = CrossProduct(normCameraDir, forward);
            CVectorPad ortho = CrossProduct(cross, normCameraDir);
            f32 scale = cameraDirDistance * FUN_0044a3c0(cam->FOV * 0.0065449853f);
            CVectorPad scaledOrtho = ortho * scale;
            f32 forwardDot = DotProduct(forward, scaledOrtho);

            f32 targetDistance;
            if (targetPed->m_pPointGunAt == NULL) {
                targetDistance = 10.0f;
            } else {
                CVectorPad aimDiff = D_00514A20 - *cameraTarget;
                targetDistance = aimDiff.Magnitude() * 0.5f;
            }

            CVectorPad targetOffset = targetCoors - *cameraTarget;
            f32 targetToCamera = targetOffset.Magnitude();
            f32 ratio = (f32)(iterations / 40);
            f32 distance = targetDistance * (1.0f - ratio) + targetToCamera * ratio;
            if (forwardDot < distance) {
                distance = forwardDot;
            }
            targetCoors = *cameraTarget + cam->Front * distance;
            targetCoors.pad = cameraTarget->pad;
        } else {
            CVectorPad colToTarget = targetCoors - colPoint.m_vecPosition;
            f32 colDistance = colToTarget.Magnitude();
            f32 remainingDistance = cameraDistance - colDistance;

            if (hitEntity->IsPed() && remainingDistance > 0.2125f) {
                D_004CD184 = hitEntity;
                s32 secondHit = FUN_001908c0(&colPoint.m_vecPosition, &cam->Source,
                                             &colPoint, &hitEntity,
                                             1, 1, 1, 1, 0, 0, 1, 0, 0);
                if (secondHit == 0) {
                    f32 nearClip = remainingDistance - 0.35f;
                    if (nearClip > 0.9f) {
                        nearClip = 0.9f;
                    }
                    FUN_0018f3b0(nearClip, D_0051E490);
                } else {
                    CVectorPad newColToTarget = targetCoors - colPoint.m_vecPosition;
                    colDistance = newColToTarget.Magnitude();
                    if (colDistance < 0.4125f) {
                        f32 nearClip = colDistance - 0.3f;
                        if (nearClip < 0.05f) {
                            nearClip = 0.05f;
                        }
                        FUN_0018f3b0(nearClip, D_0051E490);
                    }
                    cam->Source = colPoint.m_vecPosition;
                }
            } else {
                cam->Source = colPoint.m_vecPosition;
                if (colDistance < 0.4125f) {
                    f32 nearClip = colDistance - 0.3f;
                    if (nearClip <= 0.05f) {
                        nearClip = 0.05f;
                    }
                    FUN_0018f3b0(nearClip, D_0051E490);
                }
            }

            CVectorPad normVec70 = vec70;
            CVectorPad rawVec70 = vec70;
            f32 vec70LenSq = normVec70.MagnitudeSqr();
            if (vec70LenSq <= 0.0f) {
                normVec70.x = 1.0f;
            } else {
                normVec70.Normalise();
            }
            f32 vec70Dot = normVec70.x * rawVec70.x +
                           normVec70.y * rawVec70.y +
                           normVec70.z * rawVec70.z;
            if (vec70Dot < 0.0f) {
                cam->Source.x += normVec70.x * 0.11f;
                cam->Source.y += normVec70.y * 0.11f;
                cam->Source.z += normVec70.z * 0.11f;
            }
        }
    }

    D_004CD184 = NULL;
    FUN_0044a3c0(cam->FOV * 0.008726647f);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    FUN_002af658(D_0048F3D0);
    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    FUN_004792c0(cam);
    FUN_002a5590(cam, reinterpret_cast<const CVector*>(cameraTarget));
    FUN_002a4d90(cam, 0.1f);

    cam->Front = targetCoors - cam->Source;
    FUN_002924a0(cam);
    FUN_0029f960(cam);
    cam->ResetStatics = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029c280);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam::Process_FollowPed
extern "C" void FUN_0029dab0(CCam* cam, const CVectorPad* cameraTarget) {
    CEntity* camTargetEnt = static_cast<CEntity*>(cam->CamTargetEntity);
    if (!camTargetEnt->IsPed()) {
        return;
    }
    CPed* targetPed = static_cast<CPed*>(camTargetEnt);
    if (!targetPed->IsPlayer()) {
        return;
    }

    if (D_00489F7C != 0 && D_00489F7C != 4) {
        FUN_0018f3b0(0.3f, D_0051E490);
        FUN_0018f400(1000.0f, D_0051E490);
    }

    CVectorPad targetCoors = *cameraTarget;
    CEntity* hitEntity = NULL;
    CColPoint colPoint;
    CPad* pad = static_cast<CPad*>(FUN_002852a8(0));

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
        CVectorPad right = CrossProduct(cam->Up, cam->Front);
        right.Normalise();
        right *= 0.17f;

        CVectorPad probeStart = targetCoors;
        probeStart.x -= cam->Front.x * 0.3f;
        probeStart.y -= cam->Front.y * 0.3f;
        probeStart.z -= cam->Front.z * 0.3f;
        probeStart.x -= right.x * 2.0f;
        probeStart.y -= right.y * 2.0f;
        probeStart.z -= right.z * 2.0f;

        s32 blockedCount = 0;
        for (s32 i = 0; i < 5; i++) {
            if (FUN_001908c0(&probeStart, &cam->Source, &colPoint, &hitEntity,
                             1, 0, 0, 0, 0, 0, 0, 0, 0) != 0) {
                CVectorPad delta = cam->Source - colPoint.m_vecPosition;
                if (FUN_0018f448(D_0051E490) < delta.Magnitude()) {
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
        cam->Beta += D_00487E54;
        D_00487E54 *= 0.95f;
    } else {
        D_00487E54 = 0.0f;
    }

    s32 areaIndex = 0;
    if (D_00489F7C != 0) {
        areaIndex = (D_00489F7C != 4) ? 1 : 0;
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
        pitchOffset += cam->m_fFollowPedZoomOffset1;
    } else if (TheCamera.PedZoomIndicator == 2.0f) {
        pitchOffset += cam->m_fFollowPedZoomOffset2;
    } else if (TheCamera.PedZoomIndicator == 3.0f) {
        pitchOffset += cam->m_fFollowPedZoomOffset3;
    }

    f32 behindBoost = 0.0f;

    if (TheCamera.m_uiTransitionState == 0) {
        if (cam->ResetStatics == 0) {
            f32 fovUp = cam->FOV + CTimer::GetTimeStep();
            if (fovUp < 70.0f) {
                cam->FOV = fovUp;
            } else {
                f32 fovDown = cam->FOV - CTimer::GetTimeStep();
                if (70.0f < fovDown) {
                    cam->FOV = fovDown;
                } else {
                    cam->FOV = 70.0f;
                }
            }
        } else {
            cam->FOV = 70.0f;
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

    if (cam->ResetStatics != 0 ||
        TheCamera.m_bCamDirectlyInFront != 0 ||
        TheCamera.m_bCamDirectlyBehind != 0) {
        cam->m_nUnkB0 = 0;
        D_00487E0C = 1000.0f;
        D_00487E10 = 0;
        cam->m_bCollisionChecksOn = 1;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            f32 orient = 0.0f;
            if (-targetPed->m_matrix.up.x != 0.0f || targetPed->m_matrix.up.y != 0.0f) {
                orient = FUN_0044a648(-targetPed->m_matrix.up.x, targetPed->m_matrix.up.y);
            }
            cam->Beta = orient - 1.5707964f;
            if (TheCamera.m_bCamDirectlyBehind != 0) {
                cam->Beta += 3.1415927f;
            }
        }
        cam->BetaSpeed = 0.0f;
        cam->Distance = 1000.0f;
        cam->AlphaSpeed = 0.0f;
        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            cam->Alpha = 0.0f;
        }

        f32 cosBeta = FUN_0044a0e0(cam->Beta);
        f32 cosAlpha1 = FUN_0044a0e0(cam->Alpha);
        f32 frontX = -cosBeta * cosAlpha1;
        f32 sinBeta = FUN_0044a2d0(cam->Beta);
        f32 cosAlpha2 = FUN_0044a0e0(cam->Alpha);
        f32 frontY = -sinBeta * cosAlpha2;
        f32 sinAlpha = FUN_0044a2d0(cam->Alpha);
        cam->Front.x = frontX;
        cam->Front.y = frontY;
        cam->Front.z = sinAlpha;
        cam->Front.pad = targetCoors.pad;

        f32 farDist = (tuning->m_fMaxDistance > initialCamDist)
                          ? tuning->m_fMaxDistance
                          : initialCamDist;
        cam->m_vecSourcePoint0.x = targetCoors.x - farDist * cam->Front.x;
        cam->m_vecSourcePoint0.y = targetCoors.y - farDist * cam->Front.y;
        cam->m_vecSourcePoint0.z = targetCoors.z - farDist * cam->Front.z;
        cam->m_vecSourcePoint0.pad = targetCoors.pad;
        cam->m_aSourcePointTime[0] = CTimer::GetTimeInMilliseconds();

        cam->m_vecSourcePoint1.x = targetCoors.x - initialCamDist * cam->Front.x;
        cam->m_vecSourcePoint1.y = targetCoors.y - initialCamDist * cam->Front.y;
        cam->m_vecSourcePoint1.z = targetCoors.z - initialCamDist * cam->Front.z;
        cam->m_vecSourcePoint1.pad = targetCoors.pad;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            cam->Alpha = -pitchOffset;
        }
    }

    cam->Front = targetCoors - cam->m_vecSourcePoint0;
    cam->Front.pad = targetCoors.pad;
    cam->Front.Normalise();

    CVectorPad source1ToTarget = targetCoors - cam->m_vecSourcePoint1;
    f32 source1Dist = source1ToTarget.Magnitude();
    f32 camDist = initialCamDist;
    if (source1Dist < camDist && tuning->m_fMinDistance < camDist) {
        camDist = (source1Dist > minTurnDist) ? source1Dist : minTurnDist;
    }

    f32 standBeta = 0.0f;
    if (-cam->Front.x != 0.0f || cam->Front.y != 0.0f) {
        standBeta = FUN_0044a648(-cam->Front.x, cam->Front.y);
    }
    standBeta -= 1.5707964f;
    if (standBeta < -3.1415927f) {
        standBeta += 6.2831855f;
    }

    f32 targetBeta = 0.0f;
    if (-targetPed->m_matrix.up.x != 0.0f || targetPed->m_matrix.up.y != 0.0f) {
        targetBeta = FUN_0044a648(-targetPed->m_matrix.up.x, targetPed->m_matrix.up.y);
    }
    targetBeta -= 1.5707964f;
    if (targetBeta - standBeta > 3.1415927f) {
        targetBeta -= 6.2831855f;
    } else if (targetBeta - standBeta < -3.1415927f) {
        targetBeta += 6.2831855f;
    }

    CWeapon* activeWeapon = &targetPed->m_Weapons[targetPed->m_nActiveWeaponSlot];
    CWeaponInfo* weaponInfo = FUN_00407120(activeWeapon->m_eWeaponType);
    if (weaponInfo->m_eWeaponFire == 1 || activeWeapon->m_eWeaponType == 0x21) {
        if (FUN_002cea98(activeWeapon) != 0) {
            if (FUN_00286148(FUN_002852a8(0)) != 0) {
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

    f32 camBeta = cam->Beta;
    if (camBeta + 3.1415927f < standBeta) {
        standBeta -= 6.2831855f;
    } else if (standBeta < camBeta - 3.1415927f) {
        standBeta += 6.2831855f;
    }

    f32 pitchInput = cam->Front.z;
    if (pitchInput > 1.0f) pitchInput = 1.0f;
    if (pitchInput < -1.0f) pitchInput = -1.0f;
    f32 betaSpeed = (standBeta - cam->Beta) / ((1.0f < CTimer::GetTimeStep()) ? CTimer::GetTimeStep() : 1.0f);
    f32 camPitch = FUN_0044a548(pitchInput);

    if (AbsF(targetBeta - standBeta) > 1.5707964f &&
        targetPed->m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.002f) {
        f32 excess = (AbsF(targetBeta - standBeta) - 1.5707964f) * 0.76394373f;
        if (excess > 1.0f) excess = 1.0f;
        f32 limit = 1.5707964f - excess * 1.2217305f;
        f32 smooth = FUN_0044aa28(0.9f, CTimer::GetTimeStep());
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

    f32 alphaEase = FUN_0044aa28(tuning->m_fAlphaSmooth, CTimer::GetTimeStep());
    f32 alphaStepLimit = tuning->m_fAlphaStep * CTimer::GetTimeStep();
    f32 alphaDelta = (1.0f - alphaEase) * (camPitch - cam->Alpha);
    if (alphaDelta > alphaStepLimit) {
        alphaDelta = alphaStepLimit;
    } else if (alphaDelta < -alphaStepLimit) {
        alphaDelta = -alphaStepLimit;
    }

    f32 lookLR = (f32)(-FUN_00286af0(pad));
    f32 lookUD = (f32)FUN_00286b20(pad);
    if (FUN_0024a3e0() != NULL) {
        lookLR = 0.0f;
        lookUD = 0.0f;
    }

    f32 fov = cam->FOV;
    f32 alphaStick = AbsF(lookUD) * lookUD * 4.9e-5f * 0.0005357144f * fov;
    f32 speedSmooth = FUN_0044aa28(tuning->m_fSpeedSmooth, CTimer::GetTimeStep());
    f32 betaStick = AbsF(lookLR) * lookLR * 4.9e-5f * 0.0008928572f * fov;

    betaSpeed += betaStick;
    f32 speedLimit = tuning->m_fSpeedLimit;
    if (betaSpeed > speedLimit) {
        betaSpeed = speedLimit;
    } else if (betaSpeed < -speedLimit) {
        betaSpeed = -speedLimit;
    }
    f32 newBetaSpeed = speedSmooth * cam->BetaSpeed + (1.0f - speedSmooth) * betaSpeed;
    cam->BetaSpeed = newBetaSpeed;
    if (AbsF(newBetaSpeed) < 0.0001f) {
        cam->BetaSpeed = 0.0f;
    }

    if (FUN_002a2e30(cam) == 0) {
        cam->Beta += cam->BetaSpeed * CTimer::GetTimeStep();
    }
    cam->Beta = FUN_00369178(cam->Beta);
    if (cam->Beta < 0.0f) {
        cam->Beta += 6.2831855f;
    }

    f32 newAlphaSpeed = speedSmooth * alphaStick + (1.0f - speedSmooth) * cam->AlphaSpeed;
    cam->AlphaSpeed = newAlphaSpeed;
    if (newAlphaSpeed > speedLimit) {
        cam->AlphaSpeed = speedLimit;
    } else if (newAlphaSpeed < -speedLimit) {
        cam->AlphaSpeed = -speedLimit;
    }
    if (AbsF(cam->AlphaSpeed) < 0.0001f) {
        cam->AlphaSpeed = 0.0f;
    }

    f32 alphaAdvance = cam->AlphaSpeed * CTimer::GetTimeStep();
    f32 newAlpha = cam->Alpha + alphaDelta;
    cam->Alpha = newAlpha;
    if (newAlpha > maxPitchUp) {
        cam->Alpha = maxPitchUp;
        cam->AlphaSpeed = 0.0f;
    } else if (newAlpha < -maxPitchDown) {
        cam->Alpha = -maxPitchDown;
        cam->AlphaSpeed = 0.0f;
    }

    if (AbsF(D_00487E5C - cam->Alpha) < 0.0001f) {
        cam->Alpha = D_00487E5C;
    }
    D_00487E5C = cam->Alpha;
    if (AbsF(D_00487E60 - cam->Beta) < 0.0001f) {
        cam->Beta = D_00487E60;
    }
    D_00487E60 = cam->Beta;

    f32 sourcePitch = camPitch + alphaAdvance + pitchOffset;

    f32 cosBeta2 = FUN_0044a0e0(cam->Beta);
    f32 cosAlpha3 = FUN_0044a0e0(cam->Alpha);
    f32 frontX2 = -cosBeta2 * cosAlpha3;
    f32 sinBeta2 = FUN_0044a2d0(cam->Beta);
    f32 cosAlpha4 = FUN_0044a0e0(cam->Alpha);
    f32 frontY2 = -sinBeta2 * cosAlpha4;
    f32 sinAlpha2 = FUN_0044a2d0(cam->Alpha);
    cam->Front.x = frontX2;
    cam->Front.y = frontY2;
    cam->Front.z = sinAlpha2;
    cam->Front.pad = targetCoors.pad;
    FUN_002924a0(cam);

    cam->Source.x = targetCoors.x - camDist * cam->Front.x;
    cam->Source.y = targetCoors.y - camDist * cam->Front.y;
    cam->Source.z = targetCoors.z - camDist * cam->Front.z;
    cam->Source.pad = targetCoors.pad;

    f32 dirCosBeta0 = FUN_0044a0e0(cam->Beta);
    f32 dirCosPitch0 = FUN_0044a0e0(sourcePitch);
    f32 dirX0 = -dirCosBeta0 * dirCosPitch0;
    f32 dirSinBeta0 = FUN_0044a2d0(cam->Beta);
    f32 dirCosPitch0b = FUN_0044a0e0(sourcePitch);
    f32 dirY0 = -dirSinBeta0 * dirCosPitch0b;
    f32 dirSinPitch0 = FUN_0044a2d0(sourcePitch);
    f32 farDist = (tuning->m_fMaxDistance > initialCamDist)
                      ? tuning->m_fMaxDistance
                      : initialCamDist;
    cam->m_vecSourcePoint0.x = targetCoors.x - farDist * dirX0;
    cam->m_vecSourcePoint0.y = targetCoors.y - farDist * dirY0;
    cam->m_vecSourcePoint0.z = targetCoors.z - farDist * dirSinPitch0;
    cam->m_vecSourcePoint0.pad = targetCoors.pad;

    f32 dirCosBeta1 = FUN_0044a0e0(cam->Beta);
    f32 dirCosPitch1 = FUN_0044a0e0(sourcePitch);
    f32 dirX1 = -dirCosBeta1 * dirCosPitch1;
    f32 dirSinBeta1 = FUN_0044a2d0(cam->Beta);
    f32 dirCosPitch1b = FUN_0044a0e0(sourcePitch);
    f32 dirY1 = -dirSinBeta1 * dirCosPitch1b;
    f32 dirSinPitch1 = FUN_0044a2d0(sourcePitch);
    cam->m_vecSourcePoint1.x = targetCoors.x - camDist * dirX1;
    cam->m_vecSourcePoint1.y = targetCoors.y - camDist * dirY1;
    cam->m_vecSourcePoint1.z = targetCoors.z - camDist * dirSinPitch1;
    cam->m_vecSourcePoint1.pad = targetCoors.pad;

    cam->m_cvecTargetCoorsForFudgeInter = targetCoors;
    D_004CD184 = cam->CamTargetEntity;

    if (shouldPullIn &&
        FUN_001908c0(&targetCoors, &cam->Source, &colPoint, &hitEntity,
                     1, 1, 1, 1, 0, 0, 1, 0, 0) != 0) {
        D_00487E58 = 2;
        f32 margin = FUN_002a4d38(reinterpret_cast<u8*>(cam)) + 0.01f;
        cam->Source = colPoint.m_vecPosition;
        cam->Source.x += margin * colPoint.m_vecNormal.x;
        cam->Source.y += margin * colPoint.m_vecNormal.y;
        cam->Source.z += margin * colPoint.m_vecNormal.z;

        CVectorPad colToTarget = targetCoors - colPoint.m_vecPosition;
        f32 colDist = colToTarget.Magnitude();
        bool hitPed = hitEntity->IsPed();
        if (hitPed && camDist - colDist > 0.2125f) {
            D_004CD184 = hitEntity;
            if (FUN_001908c0(&colPoint.m_vecPosition, &cam->Source, &colPoint, &hitEntity,
                             1, 1, 1, 1, 0, 0, 1, 0, 0) == 0) {
                f32 nearClip = (camDist - colDist) - 0.35f;
                if (nearClip > 0.9f) nearClip = 0.9f;
                FUN_0018f3b0(nearClip, D_0051E490);
            } else {
                CVectorPad dir = targetCoors - colPoint.m_vecPosition;
                dir.Normalise();
                f32 colDist2 = (targetCoors - colPoint.m_vecPosition).Magnitude();
                if (colDist2 < 0.4125f) {
                    f32 nearClip = colDist2 - 0.3f;
                    nearClip = (nearClip < 0.05f) ? 0.05f : nearClip;
                    FUN_0018f3b0(nearClip, D_0051E490);
                }
                cam->Source = colPoint.m_vecPosition;
                cam->Source.x += dir.x * 0.004f;
                cam->Source.y += dir.y * 0.004f;
                cam->Source.z += dir.z * 0.004f;
            }
        } else {
            CVectorPad dir = targetCoors - colPoint.m_vecPosition;
            dir.Normalise();
            cam->Source = colPoint.m_vecPosition;
            cam->Source.x += dir.x * 0.004f;
            cam->Source.y += dir.y * 0.004f;
            cam->Source.z += dir.z * 0.004f;
            if (colDist < 0.4125f) {
                f32 nearClip = colDist - 0.3f;
                if (nearClip < 0.05f) nearClip = 0.05f;
                FUN_0018f3b0(nearClip, D_0051E490);
            }
        }
    }

    D_004CD184 = NULL;
    FUN_0044a3c0(cam->FOV * 0.008726647f);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    FUN_002af658(D_0048F3D0);
    FUN_0018f448(D_0051E490);
    FUN_004792c0(cam);
    FUN_002a5590(cam, reinterpret_cast<const CVector*>(cameraTarget));

    cam->Front = targetCoors - cam->Source;
    cam->Front.pad = targetCoors.pad;
    FUN_002924a0(cam);

    f32 finalDist = (targetCoors - cam->Source).Magnitude();
    if (finalDist <= D_00487E0C + camDist * CTimer::GetTimeStep() * 0.01f) {
        D_00487E0C = finalDist;
    }

    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    cam->ResetStatics = 0;

    if (D_00489F7C != 0 && D_00489F7C != 4) {
        FUN_0018f3b0(0.3f, D_0051E490);
        FUN_0018f400(1000.0f, D_0051E490);
    }

    FUN_002a4ec8(cam, &targetCoors, stickInUse ? 2 : 1);
    if (FUN_00285dd0(FUN_002852a8(0)) == 0) {
        FUN_0029f960(cam);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029dab0);
#endif

#ifdef NON_MATCHING
// CCam::Process_PlayerInsidePed / hide player when camera is inside them
extern "C" void FUN_0029f960(CCam* cam) {
    CVectorPad probe = cam->Source;
    CEntity* entity = (CEntity*)FUN_00197908(1.0f, &probe, NULL, 0, 0, 0, 1, 0, 0);
    if (entity == NULL || !entity->IsPed()) {
        return;
    }
    if (entity == (CEntity*)FUN_0024a430()) {
        CVectorPad delta(
            D_004E52B0.x - cam->Source.x,
            D_004E52B0.y - cam->Source.y,
            D_004E52B0.z - cam->Source.z);
        if (delta.Magnitude() >= FUN_0018f448(D_0051E490) + 0.1f) {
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
// CCam::Process_FollowCar (modes MODE_CAM_ON_A_STRING / MODE_BEHINDBOAT)
extern "C" void FUN_0029faf0(CCam* cam, const CVectorPad* cameraTarget) {
    CEntity* targetEntity = static_cast<CEntity*>(cam->CamTargetEntity);
    if (!targetEntity->IsVehicle()) {
        return;
    }
    CVehicle* car = static_cast<CVehicle*>(targetEntity);
    CVectorPad targetCoors = *cameraTarget;
    CPad* pad = static_cast<CPad*>(FUN_002852a8(0));

    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(car->m_nModelIndex);
    CColModel* colModel = static_cast<CColModel*>(modelInfo->GetColModel());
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
    FUN_00377560(&TheCamera, appearance, &arrPos);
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
    cam->CA_MIN_DISTANCE = 3.5f;
    cam->CA_MAX_DISTANCE = finalNewDistance;

    if (cam->ResetStatics == 0) {
        if (car->m_vehType == 0 || car->m_vehType == 6) {
            f32 fwdSpeed = DotProduct(car->m_vecFrictionMoveSpeed, car->GetForward());
            if (fwdSpeed > 0.4f) {
                cam->FOV += (fwdSpeed - 0.4f) * CTimer::GetTimeStep();
            }
        } else if (car->m_vehType == 2) {
            f32 fwdSpeed = DotProduct(car->m_vecFrictionMoveSpeed, car->GetForward());
            if (fwdSpeed > 0.1f) {
                cam->FOV += (fwdSpeed * 1.1f - 0.1f) * CTimer::GetTimeStep();
            }
        }
        f32 fovNow = cam->FOV;
        if (fovNow > 70.0f) {
            f32 fade = FUN_0044aa28(0.98f, CTimer::GetTimeStep());
            cam->FOV = (cam->FOV - 70.0f) * fade + 70.0f;
        }
        if (cam->FOV > 100.0f) {
            cam->FOV = 100.0f;
        } else if (cam->FOV < 70.0f) {
            cam->FOV = 70.0f;
        }
    } else {
        cam->FOV = 70.0f;
    }

    if (cam->ResetStatics != 0 ||
        TheCamera.m_bCamDirectlyInFront != 0 ||
        TheCamera.m_bCamDirectlyBehind != 0 ||
        FUN_002866a8(FUN_002852a8(0)) != 0) {
        cam->ResetStatics = 0;
        cam->m_bCollisionChecksOn = 1;
        cam->m_nUnkB0 = 0;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            cam->Alpha = 0.0f;
            f32 heading = 0.0f;
            if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                heading = FUN_0044a648(-car->GetForward().x, car->GetForward().y);
            }
            cam->Beta = heading - 1.5707964f;
            if (TheCamera.m_bCamDirectlyBehind != 0) {
                cam->Beta += 3.1415927f;
            }
        }
        cam->BetaSpeed = 0.0f;
        cam->AlphaSpeed = 0.0f;
        cam->Distance = 1000.0f;

        f32 cosBeta = FUN_0044a0e0(cam->Beta);
        f32 cosAlpha = FUN_0044a0e0(cam->Alpha);
        f32 frontX = -cosBeta * cosAlpha;
        f32 sinBeta = FUN_0044a2d0(cam->Beta);
        f32 cosAlpha2 = FUN_0044a0e0(cam->Alpha);
        f32 frontY = -sinBeta * cosAlpha2;
        f32 sinAlpha = FUN_0044a2d0(cam->Alpha);
        cam->Front.x = frontX;
        cam->Front.y = frontY;
        cam->Front.z = sinAlpha;
        cam->Front.pad = targetCoors.pad;

        cam->m_vecSourcePoint0.x = targetCoors.x - nextDistance * cam->Front.x;
        cam->m_vecSourcePoint0.y = targetCoors.y - nextDistance * cam->Front.y;
        cam->m_vecSourcePoint0.z = targetCoors.z - nextDistance * cam->Front.z;
        cam->m_vecSourcePoint0.pad = targetCoors.pad;
        cam->m_aSourcePointTime[0] = CTimer::GetTimeInMilliseconds();

        cam->m_vecSourcePoint1.x = targetCoors.x - finalNewDistance * cam->Front.x;
        cam->m_vecSourcePoint1.y = targetCoors.y - finalNewDistance * cam->Front.y;
        cam->m_vecSourcePoint1.z = targetCoors.z - finalNewDistance * cam->Front.z;
        cam->m_vecSourcePoint1.pad = targetCoors.pad;

        if (TheCamera.m_bJustCameOutOfGarage == 0) {
            cam->Alpha = -zoomModeAlphaOffset;
        }
    }

    cam->Front = targetCoors - cam->m_vecSourcePoint0;
    cam->Front.pad = targetCoors.pad;
    cam->Front.Normalise();

    CVectorPad source1Delta = targetCoors - cam->m_vecSourcePoint1;
    f32 source1Dist = source1Delta.Magnitude();

    f32 camRightHeading = 0.0f;
    if (-cam->Front.x != 0.0f || cam->Front.y != 0.0f) {
        camRightHeading = FUN_0044a648(-cam->Front.x, cam->Front.y);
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
            velocityRightHeading = FUN_0044a648(-forwardX, forwardY) - 1.5707964f;
        }
    } else {
        f32 speedX = car->m_vecFrictionMoveSpeed.x;
        f32 speedY = car->m_vecFrictionMoveSpeed.y;
        if (car->m_vecFrictionMoveSpeed.Magnitude2D() > 0.02f) {
            if (-speedX != 0.0f || speedY != 0.0f) {
                velocityRightHeading = FUN_0044a648(-speedX, speedY) - 1.5707964f;
            }
        }
    }
    if (camRightHeading + 3.1415927f < velocityRightHeading) {
        velocityRightHeading -= 6.2831855f;
    } else if (velocityRightHeading < camRightHeading - 3.1415927f) {
        velocityRightHeading += 6.2831855f;
    }

    f32 speedAlongFront = DotProduct(cam->Front, car->m_vecFrictionMoveSpeed);
    f32 betaTurnLimit = tuning->m_fBetaTurnLimit * CTimer::GetTimeStep();
    CVectorPad speedPerp = car->m_vecFrictionMoveSpeed - cam->Front * speedAlongFront;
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
    if (targetBeta > cam->Beta + 3.1415927f) {
        targetBeta -= 6.2831855f;
    } else if (targetBeta < cam->Beta - 3.1415927f) {
        targetBeta += 6.2831855f;
    }

    if (source1Dist < finalNewDistance && minDistForThisCar < finalNewDistance) {
        finalNewDistance = (source1Dist > minDistForThisCar) ? source1Dist : minDistForThisCar;
    }

    f32 frontZ = cam->Front.z;
    if (frontZ > 1.0f) {
        frontZ = 1.0f;
    }
    if (frontZ < -1.0f) {
        frontZ = -1.0f;
    }
    f32 targetAlpha = FUN_0044a548(frontZ);
    f32 betaSpeedTarget = (targetBeta - cam->Beta) /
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
        if (DotProduct(cam->Front, up) > 0.0f) {
            f32 heightTerm = car->GetHeightAboveRoad() +
                             (targetCoors.z - car->GetPosition().z);
            f32 threshold = 0.0f;
            if (!(colModel->m_boundBox.m_vecMax.x == 0.0f &&
                  -colModel->m_boundBox.m_vecMin.y == 0.0f)) {
                threshold = FUN_0044a648(colModel->m_boundBox.m_vecMax.x,
                                         -colModel->m_boundBox.m_vecMin.y);
            }
            f32 heading = 0.0f;
            if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                heading = FUN_0044a648(-car->GetForward().x, car->GetForward().y);
            }
            f32 bendAngle = AbsF(FUN_0044a2d0(cam->Beta - (heading - 1.5707964f)));
            if (bendAngle < -1.0f) {
                bendAngle = -1.0f;
            } else if (bendAngle > 1.0f) {
                bendAngle = 1.0f;
            }
            bendAngle = FUN_0044a548(bendAngle);

            f32 cosVal;
            f32 numerator;
            if (threshold < bendAngle) {
                f32 angle = 1.5707964f - bendAngle;
                if (angle < 0.0f) {
                    angle = 0.0f;
                }
                cosVal = FUN_0044a0e0(angle);
                numerator = colModel->m_boundBox.m_vecMax.x + D_00487E74;
            } else {
                cosVal = FUN_0044a0e0(bendAngle);
                numerator = D_00487E70 - colModel->m_boundBox.m_vecMin.y;
            }
            f32 v200 = (numerator / cosVal) * D_00487E78;
            f32 heightAngle = 0.0f;
            if (heightTerm != 0.0f || v200 != 0.0f) {
                heightAngle = FUN_0044a648(heightTerm, v200);
            }

            if (car->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI) {
                maxAlphaAllowed = heightAngle;
            } else {
                f32 heading2 = 0.0f;
                if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                    heading2 = FUN_0044a648(-car->GetForward().x, car->GetForward().y);
                }
                f32 cosTerm = FUN_0044a0e0(cam->Beta - (heading2 - 1.5707964f));
                f32 atanTerm = 0.0f;
                if (car->GetForward().z != 0.0f ||
                    car->GetForward().Magnitude2D() != 0.0f) {
                    atanTerm = FUN_0044a648(car->GetForward().z,
                                            car->GetForward().Magnitude2D());
                }
                maxAlphaAllowed = heightAngle + cosTerm * atanTerm;

                if (car->m_vehType == 0 &&
                    static_cast<CAutomobile*>(car)->m_nWheelsOnGround >= 2 &&
                    AbsF(DotProduct(car->m_vecMoveSpeed, car->GetForward())) < 0.05f) {
                    f32 heading3 = 0.0f;
                    if (-car->GetForward().x != 0.0f || car->GetForward().y != 0.0f) {
                        heading3 = FUN_0044a648(-car->GetForward().x, car->GetForward().y);
                    }
                    f32 cosTerm2 = FUN_0044a0e0(
                        (cam->Beta - (heading3 - 1.5707964f)) + 1.5707964f);
                    f32 atanTerm2 = 0.0f;
                    if (car->GetRight().z != 0.0f ||
                        car->GetRight().Magnitude2D() != 0.0f) {
                        atanTerm2 = FUN_0044a648(car->GetRight().z,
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

    f32 alphaEase = FUN_0044aa28(tuning->m_fAlphaPow, CTimer::GetTimeStep());
    f32 alphaStep = tuning->m_fAlphaStep * CTimer::GetTimeStep();
    f32 alphaDelta = (1.0f - alphaEase) * (targetAlpha - cam->Alpha);
    if (alphaDelta > alphaStep) {
        alphaDelta = alphaStep;
    } else if (alphaDelta < -alphaStep) {
        alphaDelta = -alphaStep;
    }

    f32 lookLR = (f32)(-FUN_00286af0(pad));
    f32 lookUD = (f32)FUN_00286b20(pad);
    f32 betaStick = AbsF(lookLR) * lookLR * 4.9000002e-05f * 0.0008928572f * cam->FOV;
    f32 alphaStick = AbsF(lookUD) * lookUD * 4.9000002e-05f * 0.0005357144f * cam->FOV;
    if (cam->DirectionWasLooking != 3) {
        betaStick = 0.0f;
        alphaStick = 0.0f;
    }

    if (camSetArrPos < 2) {
        if (AbsF((f32)FUN_00285460(pad)) > 125.0f &&
            AbsF((f32)FUN_002852c0(pad)) < 20.0f &&
            car->m_pDriver != NULL &&
            static_cast<CPed*>(car->m_pDriver)->m_nPedState == 0x37) {
            f32 steer = (f32)FUN_00285460(pad);
            alphaStick += AbsF(steer) * steer * 2.4500001e-05f * 0.0005357144f * cam->FOV;
        }
    }
    if (camSetArrPos == 7) {
        if (AbsF((f32)FUN_00285460(pad)) > 125.0f &&
            AbsF((f32)FUN_002852c0(pad)) < 20.0f) {
            f32 steer = (f32)FUN_00285460(pad);
            alphaStick += AbsF(steer) * steer * 2.4500001e-05f * 0.0005357144f * cam->FOV;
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
    f32 speedPow = FUN_0044aa28(tuning->m_fSpeedPow, CTimer::GetTimeStep());
    betaSpeedTarget += betaStick * stickScale;
    f32 speedLimit = tuning->m_fSpeedLimit;
    if (betaSpeedTarget > speedLimit) {
        betaSpeedTarget = speedLimit;
    } else if (betaSpeedTarget < -speedLimit) {
        betaSpeedTarget = -speedLimit;
    }
    f32 newBetaSpeed = speedPow * cam->BetaSpeed + (1.0f - speedPow) * betaSpeedTarget;
    cam->BetaSpeed = newBetaSpeed;
    if (AbsF(newBetaSpeed) < D_00487E7C) {
        cam->BetaSpeed = 0.0f;
    }
    cam->Beta += cam->BetaSpeed * CTimer::GetTimeStep();

    if (TheCamera.m_bJustCameOutOfGarage != 0) {
        f32 invHeading = FUN_0044a648(cam->Front.y, cam->Front.x);
        if (invHeading < 0.0f) {
            invHeading += 6.2831855f;
        }
        cam->Beta = invHeading + 3.1415927f;
    }
    cam->Beta = FUN_00369178(cam->Beta);
    if (cam->Beta < 0.0f) {
        cam->Beta += 6.2831855f;
    }

    if (camSetArrPos < 3 && targetAlpha < cam->Alpha && finalNewDistance <= source1Dist) {
        u8 wheelsOnGround = 0;
        if (car->m_vehType == 0) {
            wheelsOnGround = static_cast<CAutomobile*>(car)->m_nWheelsOnGround;
        } else if (car->m_vehType == 6) {
            wheelsOnGround = static_cast<CBike*>(car)->m_nWheelsOnGround;
        }
        if (wheelsOnGround > 1) {
            alphaSpeedTarget += (targetAlpha - cam->Alpha) * D_00487E80;
        }
    }

    f32 newAlphaSpeed = speedPow * cam->AlphaSpeed +
                        (1.0f - speedPow) * alphaSpeedTarget;
    cam->AlphaSpeed = newAlphaSpeed;
    f32 alphaSpeedLimit = speedLimit;
    if (alphaSpeedTarget > 0.0f) {
        alphaSpeedLimit *= 0.5f;
    }
    if (newAlphaSpeed > alphaSpeedLimit) {
        cam->AlphaSpeed = alphaSpeedLimit;
    } else if (newAlphaSpeed < -alphaSpeedLimit) {
        cam->AlphaSpeed = -alphaSpeedLimit;
    }
    if (AbsF(cam->AlphaSpeed) < D_00487E84) {
        cam->AlphaSpeed = 0.0f;
    }

    f32 alphaAdvance = cam->AlphaSpeed * CTimer::GetTimeStep();
    f32 newAlpha = cam->Alpha + alphaDelta;
    cam->Alpha = newAlpha;
    if (newAlpha > maxAlphaAllowed) {
        cam->Alpha = maxAlphaAllowed;
        cam->AlphaSpeed = 0.0f;
    } else if (newAlpha < -tuning->m_fMaxAlphaDown) {
        cam->Alpha = -tuning->m_fMaxAlphaDown;
        cam->AlphaSpeed = 0.0f;
    }

    if (car->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI &&
        FUN_003f3410(car) < 1.5f) {
        if (cam->Alpha > 0.18f) {
            cam->Alpha = 0.18f;
            cam->AlphaSpeed = 0.0f;
        }
    }

    f32 alphaForSnap = cam->Alpha;
    if (AbsF(D_00487E88 - alphaForSnap) < D_00487E90) {
        cam->Alpha = D_00487E88;
    }
    D_00487E88 = cam->Alpha;
    if (AbsF(D_00487E8C - cam->Beta) < D_00487E94) {
        cam->Beta = D_00487E8C;
    }
    D_00487E8C = cam->Beta;

    s32 avoidCollision = 0;
    f32 sourcePitch = targetAlpha + alphaAdvance + zoomModeAlphaOffset;

    f32 cosBeta2 = FUN_0044a0e0(cam->Beta);
    f32 cosAlpha3 = FUN_0044a0e0(cam->Alpha);
    f32 frontX2 = -cosBeta2 * cosAlpha3;
    f32 sinBeta2 = FUN_0044a2d0(cam->Beta);
    f32 cosAlpha4 = FUN_0044a0e0(cam->Alpha);
    f32 frontY2 = -sinBeta2 * cosAlpha4;
    f32 sinAlpha2 = FUN_0044a2d0(cam->Alpha);
    cam->Front.x = frontX2;
    cam->Front.y = frontY2;
    cam->Front.z = sinAlpha2;
    cam->Front.pad = targetCoors.pad;
    FUN_002924a0(cam);
    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;

    cam->Source = targetCoors - finalNewDistance * cam->Front;
    cam->Source.pad = targetCoors.pad;
    cam->m_cvecTargetCoorsForFudgeInter = targetCoors;
    cam->m_vecSourcePoint2 = cam->m_vecSourcePoint0;

    f32 dirCosBeta0 = FUN_0044a0e0(cam->Beta);
    f32 dirCosPitch0 = FUN_0044a0e0(sourcePitch);
    f32 dirX0 = -dirCosBeta0 * dirCosPitch0;
    f32 dirSinBeta0 = FUN_0044a2d0(cam->Beta);
    f32 dirCosPitch0b = FUN_0044a0e0(sourcePitch);
    f32 dirY0 = -dirSinBeta0 * dirCosPitch0b;
    f32 dirSinPitch0 = FUN_0044a2d0(sourcePitch);
    cam->m_vecSourcePoint0.x = targetCoors.x - nextDistance * dirX0;
    cam->m_vecSourcePoint0.y = targetCoors.y - nextDistance * dirY0;
    cam->m_vecSourcePoint0.z = targetCoors.z - nextDistance * dirSinPitch0;
    cam->m_vecSourcePoint0.pad = targetCoors.pad;

    f32 dirCosBeta1 = FUN_0044a0e0(cam->Beta);
    f32 dirCosPitch1 = FUN_0044a0e0(sourcePitch);
    f32 dirX1 = -dirCosBeta1 * dirCosPitch1;
    f32 dirSinBeta1 = FUN_0044a2d0(cam->Beta);
    f32 dirCosPitch1b = FUN_0044a0e0(sourcePitch);
    f32 dirY1 = -dirSinBeta1 * dirCosPitch1b;
    f32 dirSinPitch1 = FUN_0044a2d0(sourcePitch);
    cam->m_vecSourcePoint1.x = targetCoors.x - finalNewDistance * dirX1;
    cam->m_vecSourcePoint1.y = targetCoors.y - finalNewDistance * dirY1;
    cam->m_vecSourcePoint1.z = targetCoors.z - finalNewDistance * dirSinPitch1;
    cam->m_vecSourcePoint1.pad = targetCoors.pad;

    f32 speedEase = FUN_0044aa28(0.99f, CTimer::GetTimeStep());
    D_00487E98 = speedEase * D_00487E98 +
                 (1.0f - speedEase) * car->m_vecFrictionMoveSpeed.Magnitude();
    if (D_00487E98 < 0.1f) {
        avoidCollision = 1;
    }

    D_004CD184 = cam->CamTargetEntity;
    CColPoint colPoint;
    CEntity* hitEntity = NULL;
    if (FUN_001908c0(&targetCoors, &cam->Source, &colPoint, &hitEntity,
                     1, avoidCollision, 0, 1, 0, 1, 1, 0, 0) != 0) {
        CVectorPad colDelta = targetCoors - colPoint.m_vecPosition;
        f32 colDist = colDelta.Magnitude();
        if (!hitEntity->IsPed() || finalNewDistance - colDist <= 0.2125f) {
            cam->Source = colPoint.m_vecPosition;
            if (colDist < 0.41250002f) {
                FUN_0018f3b0(MaxF(colDist - 0.3f, 0.05f), D_0051E490);
            }
        } else {
            D_004CD184 = hitEntity;
            if (FUN_001908c0(&colPoint.m_vecPosition, &cam->Source, &colPoint, &hitEntity,
                             1, avoidCollision, 0, 1, 0, 1, 1, 0, 0) == 0) {
                FUN_0018f3b0(MinF((finalNewDistance - colDist) - 0.35f, 0.9f), D_0051E490);
            } else {
                CVectorPad dir = targetCoors - colPoint.m_vecPosition;
                cam->Source = colPoint.m_vecPosition;
                f32 colDist2 = dir.Magnitude();
                if (colDist2 < 0.41250002f) {
                    FUN_0018f3b0(MaxF(colDist2 - 0.3f, 0.05f), D_0051E490);
                }
            }
        }
    }
    D_004CD184 = NULL;

    f32 tanHalfFov = FUN_0044a3c0(cam->FOV * 0.008726647f);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    FUN_002af658(D_0048F3D0);
    f32 radiusCoeff = tanHalfFov * 1.1f * D_00487488;
    f32 nearClip = FUN_0018f448(D_0051E490);
    CVectorPad probe;
    probe.x = cam->Source.x + nearClip * cam->Front.x;
    probe.y = cam->Source.y + nearClip * cam->Front.y;
    probe.z = cam->Source.z + nearClip * cam->Front.z;
    probe.pad = cam->Source.pad;
    if (FUN_00197908(nearClip * radiusCoeff, &probe, 0, 1, 1, 0, 1, 0, 1) != 0) {
        s32 iteration = 0;
        f32 moveFactor = 0.3f;
        do {
            CVectorPad toTarget;
            toTarget.x = D_004E52B0.x - cam->Source.x;
            toTarget.y = D_004E52B0.y - cam->Source.y;
            toTarget.z = D_004E52B0.z - cam->Source.z;
            f32 dot = DotProduct(toTarget, cam->Front);
            CVectorPad perp = toTarget - cam->Front * dot;
            f32 newNear = perp.Magnitude() / radiusCoeff;
            if (newNear > nearClip) {
                newNear = nearClip;
            }
            if (newNear < 0.1f) {
                newNear = 0.1f;
            }
            if (newNear < nearClip) {
                FUN_0018f3b0(newNear, D_0051E490);
            }
            if (newNear == 0.1f) {
                CVectorPad shift = targetCoors - cam->Source;
                cam->Source.x += shift.x * moveFactor;
                cam->Source.y += shift.y * moveFactor;
                cam->Source.z += shift.z * moveFactor;
                cam->Source.pad = targetCoors.pad;
            }
            iteration++;
            nearClip = FUN_0018f448(D_0051E490);
            f32 tanFov = FUN_0044a3c0(cam->FOV * 0.008726647f);
            probe.x = cam->Source.x + nearClip * cam->Front.x;
            probe.y = cam->Source.y + nearClip * cam->Front.y;
            probe.z = cam->Source.z + nearClip * cam->Front.z;
            probe.pad = cam->Source.pad;
            if (FUN_00197908(nearClip * tanFov, &probe, 0, 1, 1, 0, 1, 0, 1) == 0) {
                break;
            }
            if (iteration > 5) {
                break;
            }
        } while (true);
    }

    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    FUN_004792c0(cam);
    FUN_002a5590(cam, reinterpret_cast<const CVector*>(cameraTarget));
    cam->Front = targetCoors - cam->Source;
    cam->Front.pad = targetCoors.pad;
    FUN_002924a0(cam);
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
        if (FUN_00197908(0.3f, &probe, TheCamera.m_pTargetEntity, 1, 1, 0, 1, 0, 1) == 0) {
            camPos.z += CTimer::ms_fTimeStep * 0.04f;
        }

        CEntity* entity = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
        CVectorPad right = CrossProduct(entity->GetForward(), CVectorPad(0.0f, 0.0f, 1.0f));
        right.z = 0.0f;
        right.Normalise();

        f32 elapsed = (f32)(u32)(CTimer::m_snTimeInMilliseconds - TheCamera.m_uiTimeLastChange);
        f32 waftScalar = (elapsed < 1000.0f ? elapsed : 1000.0f) *
                         FUN_0044a2d0(elapsed * 0.0016666667f) * 0.001f;

        CVectorPad waftPos;
        waftPos.x = targetCoors.x + waftScalar * (right.x + right.x);
        waftPos.y = targetCoors.y + waftScalar * (right.y + right.y);
        waftPos.z = camPos.z;

        CVectorPad waftFront = waftPos - camPos;
        waftFront.Normalise();

        Front = CVectorPad(0.0f, 0.0f, -1.0f);
        Front.Normalise();

        f32 angle = (elapsed * 0.0002f + elapsed * 0.0002f) * 3.1415927f;
        f32 cosAngle = FUN_0044a0e0(angle);
        f32 sinAngle = FUN_0044a2d0(angle);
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
    FUN_00371a98(FOV, &TheCamera, &origSource, &targetCoors, &Source);
    TheCamera.m_bMoveCamToAvoidGeom = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a1de0);
#endif

#ifdef NON_MATCHING
// CCam::RotCamIfInFrontCar
extern "C" s32 FUN_002a2868(f32 targetOrientation, CCam* cam, const CVectorPad* targetCoords) {
    CPhysical* phys = static_cast<CPhysical*>(cam->CamTargetEntity);
    f32 maxSpeed = 0.15f;
    f32 acceleration = 0.007f;
    bool movingForward = false;
    const f32 maxDiffBeta = 2.7925268f; // DEGTORAD(160)

    f32 forwardSpeed = DotProduct(phys->GetForward(), phys->GetSpeed(CVectorPad(0.0f, 0.0f, 0.0f)));
    if (forwardSpeed > 0.02f) {
        movingForward = true;
    }

    if (phys->IsVehicle() && (phys->m_nModelIndex == 0x113 || phys->m_nModelIndex == -0x3e3)) {
        maxSpeed = 0.1f;
        acceleration = 0.003f;
        CVectorPad speed = phys->GetSpeed(CVectorPad(0.0f, 0.0f, 0.0f));
        speed.z = 0.0f;
        if (50.0f * speed.Magnitude() > 3.13f) {
            targetOrientation = FUN_0044a648(speed.y, speed.x);
            if (targetOrientation < 0.0f) {
                targetOrientation += 6.2831855f;
            }
        }
    }

    f32 dist = (cam->Source - *targetCoords).Magnitude2D();
    f32 deltaBeta = FUN_00369178(targetOrientation - cam->Beta);
    if (AbsF(deltaBeta) > 3.1415927f - maxDiffBeta &&
        movingForward &&
        TheCamera.m_uiTransitionState == 0) {
        cam->m_bFixingBeta = 1;
    }

    if (FUN_00285c20(FUN_002852a8(0)) == 0) {
        if (FUN_00285dd0(FUN_002852a8(0)) == 0) {
            if (FUN_00285940(FUN_002852a8(0)) == 0) {
                if (FUN_00285ab0(FUN_002852a8(0)) == 0) {
                    if (cam->DirectionWasLooking != 3) {
                        TheCamera.m_bCamDirectlyInFront = 1;
                    }
                }
            }
        }
    }

    if (cam->m_bFixingBeta == 0 &&
        TheCamera.m_bUseTransitionBeta == 0 &&
        TheCamera.m_bCamDirectlyInFront == 0 &&
        TheCamera.m_bCamDirectlyBehind == 0) {
        return 0;
    }

    bool setBeta = false;
    if (TheCamera.m_bCamDirectlyInFront == 1 ||
        TheCamera.m_bCamDirectlyBehind == 1 ||
        TheCamera.m_bUseTransitionBeta == 1) {
        setBeta = (&TheCamera.Cams[TheCamera.ActiveCam] == cam);
    }

    if (cam->m_bFixingBeta != 0 || setBeta) {
        FUN_00371938(targetOrientation, maxSpeed, acceleration, &cam->Beta, &cam->BetaSpeed, 1);

        if (TheCamera.m_bCamDirectlyInFront == 1 &&
            &TheCamera.Cams[TheCamera.ActiveCam] == cam) {
            cam->Beta = targetOrientation;
        }
        if (TheCamera.m_bCamDirectlyBehind == 1 &&
            &TheCamera.Cams[TheCamera.ActiveCam] == cam) {
            cam->Beta = targetOrientation + 3.1415927f;
        }
        if (TheCamera.m_bUseTransitionBeta != 0 &&
            &TheCamera.Cams[TheCamera.ActiveCam] == cam) {
            cam->Beta = cam->m_fTransitionBeta;
        }

        f32 cosBeta = FUN_0044a0e0(cam->Beta);
        f32 sinBeta = FUN_0044a2d0(cam->Beta);
        cam->Source.x = targetCoords->x + dist * -cosBeta;
        cam->Source.y = targetCoords->y + dist * -sinBeta;

        deltaBeta = FUN_00369178(targetOrientation - cam->Beta);
        if (AbsF(deltaBeta) < 0.03490659f) {
            cam->m_bFixingBeta = 0;
        }
    }

    TheCamera.m_bCamDirectlyBehind = 0;
    TheCamera.m_bCamDirectlyInFront = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2868);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_002a2e30(CCam* cam) {
    if (!D_00488EB4) {
        return 0;
    }
    if (cam->Mode == CCam::MODE_FOLLOWPED) {
        return 1;
    }
    if (!D_006F4D44) {
        return 0;
    }
    if (FUN_0024a430() == NULL) {
        return 0;
    }
    if (((CPed*)FUN_0024a430())->m_nPedState == 0x37) {
        return 0;
    }
    if (cam->Mode == CCam::MODE_TOPDOWN) {
        return 0;
    }
    if ((void*)cam->CamTargetEntity != FUN_0024a430()) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2e30);
#endif

#ifdef NON_MATCHING
// CCam::ProcessSpecialHeightRoutines
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_002a2ed0(CCam* cam) {
    const f32 kNearPedRadius = 2.1f;
    const f32 kCarProbeAngle = 0.48869222f; // DEGTORAD(28.0f)

    bool standingOnBoat = false;

    CEntity* cameraTarget = static_cast<CEntity*>(TheCamera.m_pTargetEntity);
    CVectorPad* gameCamPos = FUN_00377460(&TheCamera);

    f32 toTargetX = cameraTarget->GetPosition().x - gameCamPos->x;
    f32 toTargetY = cameraTarget->GetPosition().y - gameCamPos->y;
    f32 distOnGround = CVectorSqrt(toTargetX * toTargetX + toTargetY * toTargetY);
    f32 betaAngle = FUN_0044a648(toTargetY, toTargetX);
    if (betaAngle < 0.0f) {
        betaAngle += 6.2831855f;
    }

    CPed* player = D_004E4910[D_004CD128].m_pPed;
    if (distOnGround > 10.0f) {
        distOnGround = 10.0f;
    }

    CEntity* camTarget = static_cast<CEntity*>(cam->CamTargetEntity);
    if (camTarget == NULL || !camTarget->IsPed()) {
        return;
    }

    if (((CPed*)FUN_0024a430())->m_pCurSurface != NULL &&
        ((CEntity*)((CPed*)FUN_0024a430())->m_pCurSurface)->IsVehicle()) {
        CVehicle* surface = (CVehicle*)((CPed*)FUN_0024a430())->m_pCurSurface;
        if (surface->m_vehType == 1) {
            standingOnBoat = true;
        } else if (((CVehicle*)((CPed*)FUN_0024a430())->m_pCurSurface)->m_vehType == 2) {
            standingOnBoat = true;
        }
    }

    CVectorPad* camPos = FUN_00377460(&TheCamera);
    f32 camPosZ = camPos->z - cam->m_fCamBufferedHeight;
    s16 mode = cam->Mode;

    if (mode == CCam::MODE_FOLLOWPED || mode == CCam::MODE_FIGHT_CAM || mode == CCam::MODE_PILLOWS_PAPS) {
        f32 foundPedZ = -100.0f;

        for (s32 i = 0; i < player->m_nNumNearPeds; i++) {
            CPed* nearPed = player->m_apNearPeds[i];
            if (nearPed == NULL) {
                continue;
            }
            if (nearPed->m_nPedState == 0x3A) {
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
                    f32 frontSpeed = cam->Front.x * playerSpeed.x +
                                     cam->Front.y * playerSpeed.y +
                                     cam->Front.z * playerSpeed.z;
                    f32 diffX = frontSpeed * cam->Front.x - nearPed->m_vecFrictionMoveSpeed.x;
                    f32 diffY = frontSpeed * cam->Front.y - nearPed->m_vecFrictionMoveSpeed.y;
                    f32 diffZ = frontSpeed * cam->Front.z - nearPed->m_vecFrictionMoveSpeed.z;
                    f32 speedDiff = diffX * dx + diffY * dy + diffZ * dz;

                    if (speedDiff > 0.01f) {
                        if ((cam->m_fPedBetweenCameraHeightOffset > 0.0f &&
                             (dist - kNearPedRadius) / speedDiff < 75.0f) ||
                            (cam->m_fPedBetweenCameraHeightOffset <= 0.0f &&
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

            if (mode == CCam::MODE_FOLLOWPED) {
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
                cam->m_fPedBetweenCameraHeightOffset = offset + 1.3f;
            } else if (mode == CCam::MODE_FIGHT_CAM) {
                cam->m_fPedBetweenCameraHeightOffset = pedZDist + 0.5f + 1.3f;
            } else if (mode == CCam::MODE_PILLOWS_PAPS) {
                cam->m_fPedBetweenCameraHeightOffset = pedZDist + 0.45f + 1.3f;
            }
        } else {
            cam->m_fPedBetweenCameraHeightOffset = 0.0f;
        }
    }

    if (cam->m_bCollisionChecksOn && (mode == CCam::MODE_FOLLOWPED || mode == CCam::MODE_FIGHT_CAM)) {
        bool foundCar = false;
        f32 highestCar = 0.0f;
        f32 testDist = distOnGround + 1.25f;
        if (cam->m_fDimensionOfHighestNearCar > 0.0f) {
            testDist += 0.3f;
        }

        CEntity* hitEntity = NULL;
        CColPoint colPoint;
        const CVectorPad& targetPos = camTarget->GetPosition();
        CVectorPad testBase = targetPos;
        testBase.z -= 0.15f;

        f32 cosAngle = FUN_0044a0e0(betaAngle);
        f32 sinAngle = FUN_0044a2d0(betaAngle);
        CVectorPad testPoint(testBase.x - testDist * cosAngle,
                             testBase.y - testDist * sinAngle,
                             testBase.z);
        if (FUN_001908c0(&targetPos, &testPoint, &colPoint, &hitEntity, 0, 1, 0, 0) &&
            hitEntity->IsVehicle()) {
            foundCar = true;
            highestCar = CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax.z -
                         CModelInfo::ms_modelInfoPtrs[hitEntity->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMin.z;
        }

        cosAngle = FUN_0044a0e0(betaAngle + kCarProbeAngle);
        sinAngle = FUN_0044a2d0(betaAngle + kCarProbeAngle);
        testPoint = CVectorPad(testBase.x - testDist * cosAngle,
                               testBase.y - testDist * sinAngle,
                               testBase.z);
        if (FUN_001908c0(&targetPos, &testPoint, &colPoint, &hitEntity, 0, 1, 0, 0) &&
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

        cosAngle = FUN_0044a0e0(betaAngle - kCarProbeAngle);
        sinAngle = FUN_0044a2d0(betaAngle - kCarProbeAngle);
        testPoint = CVectorPad(testBase.x - testDist * cosAngle,
                               testBase.y - testDist * sinAngle,
                               testBase.z);
        if (FUN_001908c0(&targetPos, &testPoint, &colPoint, &hitEntity, 0, 1, 0, 0) &&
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
            cam->m_fDimensionOfHighestNearCar = highestCar + 0.1f;
            if (mode == CCam::MODE_FIGHT_CAM) {
                cam->m_fDimensionOfHighestNearCar += 0.75f;
            }
        } else {
            cam->m_fDimensionOfHighestNearCar = 0.0f;
        }
    }

    if (standingOnBoat) {
        cam->m_fPedBetweenCameraHeightOffset = 0.0f;
        cam->m_fDimensionOfHighestNearCar = 1.0f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2ed0);
#endif

#ifdef NON_MATCHING
// CCam::Process_LightHouse
extern "C" void FUN_002a39b0(CCam* cam, const CVectorPad* target, f32, f32, f32) {
    cam->Source = *target;
    cam->Source.x = 474.3f;
    cam->Source.y = -1717.6f;

    s32 mode;
    if (target->z > 57.0f && (*target - cam->Source).Magnitude2D() > 3.2f) {
        // Outside at top
        if (D_00487E04 > 0.0f) {
            D_00487E04 -= D_004CD110;
            mode = 1;
        } else {
            D_00487E04 = -24.0f;
            mode = 2;
        }
    } else if (target->z > 57.0f) {
        // Inside at top
        if (D_00487E04 < 0.0f) {
            D_00487E04 += D_004CD110;
            mode = 2;
        } else {
            D_00487E04 = 24.0f;
            mode = 1;
        }
    } else {
        D_00487E04 = 0.0f;
        mode = 0;
    }

    if (mode == 2) {
        cam->Source.z = 57.5f;
        cam->Front = cam->Source - *target;
        cam->Front.Normalise();
        cam->Source.x = target->x - 5.0f * cam->Front.x;
        cam->Source.y = target->y - 5.0f * cam->Front.y;
    } else if (mode == 1) {
        cam->Front = *target - cam->Source;
        cam->Front.Normalise();
        cam->Source.x = target->x - 2.0f * cam->Front.x;
        cam->Source.y = target->y - 2.0f * cam->Front.y;
    } else {
        cam->Source.z += 4.0f;
        cam->Front = *target - cam->Source;
        cam->Front.Normalise();
        cam->Source = cam->Source - cam->Front * 4.0f;
        if (cam->Source.z > 55.0f) {
            cam->Source.z = 55.0f;
        }
        cam->Front = *target - cam->Source;
    }

    cam->m_cvecTargetCoorsForFudgeInter = *target;
    FUN_002924a0(cam);

    cam->Up = CVectorPad(0.0f, 0.0f, 1.0f) + cam->m_cvecCamFixedModeUpOffSet;
    cam->Up.Normalise();
    CVectorPad right = CrossProduct(cam->Front, cam->Up);
    right.Normalise();
    cam->Up = CrossProduct(right, cam->Front);

    cam->FOV = 70.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a39b0);
#endif

#ifdef NON_MATCHING
// CCam::GetLookOverShoulderPos
extern "C" s32 FUN_002a40e0(CCam* cam, CEntity* target, CPed* cop,
                            const CVectorPad* targetCoors, CVectorPad* sourceOut) {
    (void)cam;
    if (target == NULL || cop == NULL) {
        return 0;
    }

    CVectorPad copCoors = cop->GetPosition();
    CVectorPad copToTarget = *targetCoors - copCoors;
    CVectorPad side = CrossProduct(copToTarget, CVectorPad(0.0f, 0.0f, 1.0f));
    side.Normalise();
    copCoors = copCoors + side * 3.0f;
    copToTarget.Normalise();
    if (copToTarget.z < -0.7071f) {
        copToTarget.z = -0.7071f;
        f32 groundDist = copToTarget.Magnitude2D();
        if (groundDist > 0.0f) {
            copToTarget.x *= 0.7071f / groundDist;
            copToTarget.y *= 0.7071f / groundDist;
        }
        copToTarget.Normalise();
    } else if (copToTarget.z > 0.0f) {
        copToTarget.z = 0.0f;
        copToTarget.Normalise();
    }

    copCoors = copCoors - copToTarget * 5.0f;
    copToTarget = *targetCoors - copCoors;
    f32 dist = copToTarget.Magnitude();
    if (dist < 8.0f && dist > 0.0f) {
        copToTarget *= 8.0f / dist;
    }
    *sourceOut = *targetCoors - copToTarget;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a40e0);
#endif

#ifdef NON_MATCHING
// Offsets a search point beside a pedestrian and snaps it to the ground.
extern "C" s32 FUN_002a4538(CCam* cam, CEntity* target, CEntity* entity,
                            const CVector* pos, CVectorPad* out) {
    (void)cam;
    if (target == NULL || entity == NULL) {
        return 0;
    }

    CVectorPad dir(pos->x - entity->GetPosition().x,
                   pos->y - entity->GetPosition().y, 0.0f);
    dir.Normalise();

    out->x = pos->x + dir.x * 5.0f + dir.y * 10.0f;
    out->y = pos->y + dir.y * 5.0f - dir.x * 10.0f;
    out->z = pos->z + 5.0f;

    s32 foundGround = 0;
    f32 groundZ = FUN_001967f8(out->x, out->y, out->z, &foundGround);
    if (foundGround != 0) {
        out->z = groundZ + 0.7f;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4538);
#endif

#ifdef NON_MATCHING
static inline bool IsLampPostModel(s16 model) {
    u8* models = D_0048A040;
    return model == *(u16*)(models + 0x0A) ||
           model == *(u16*)(models + 0x0C) ||
           model == *(u16*)(models + 0x0E) ||
           model == *(u16*)(models + 0xB8) ||
           model == *(u16*)(models + 0xE2) ||
           model == *(u16*)(models + 0x12) ||
           model == *(u16*)(models + 0x14) ||
           model == *(u16*)(models + 0xE8) ||
           model == *(u16*)(models + 0x06) ||
           model == *(u16*)(models + 0x08);
}

// CCam::GetLookFromLampPostPos
extern "C" s32 FUN_002a4740(CCam* cam, CEntity* target, CPed* cop,
                            const CVectorPad* targetCoors, CVectorPad* sourceOut) {
    (void)cam;
    (void)target;
    (void)cop;
    s16 numObjects;
    CEntity* objects[16];
    CEntity* nearestLampPost = NULL;
    FUN_00194858(30.0f, targetCoors, 1, &numObjects, 15, objects,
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
        f32 dist = (object->GetPosition() - *targetCoors).Magnitude2D();
        if (AbsF(17.0f - dist) < nearestDist) {
            CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[object->m_nModelIndex];
            CVectorPad testStart = modelInfo->GetColModel()->m_boundBox.m_vecMax;
            testStart = object->GetMatrix() * testStart;
            CVectorPad testEnd = testStart - *targetCoors;
            testEnd.Normalise();
            testEnd += *targetCoors;
            if (CWorld::GetIsLineOfSightClear(&testStart, &testEnd, 1, 0, 0, 0, 0, 1, 1, 0)) {
                nearestDist = AbsF(17.0f - dist);
                nearestLampPost = object;
                *sourceOut = testStart;
            }
        }
    }
    return nearestLampPost != NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4740);
#endif

#ifdef NON_MATCHING
// Places a camera four units in front of its target at the current clock angle.
extern "C" void FUN_002a4b50(CCam* cam, const CVectorPad* target) {
    cam->FOV = 70.0f;

    f32 c = FUN_0044a0e0(0.7f);
    f32 angle = (f32)(D_004CD104 & 0xfff) * 0.0015339808f;
    cam->Front.x = c * FUN_0044a2d0(angle);

    c = FUN_0044a0e0(0.7f);
    angle = (f32)(D_004CD104 & 0xfff) * 0.0015339808f;
    cam->Front.y = c * FUN_0044a0e0(angle);
    cam->Front.z = -FUN_0044a2d0(0.7f);

    cam->Source.x = target->x - cam->Front.x * 4.0f;
    cam->Source.y = target->y - cam->Front.y * 4.0f;
    cam->Source.z = target->z - cam->Front.z * 4.0f + 1.0f;
    FUN_002924a0(cam);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4b50);
#endif

extern "C" f32 FUN_002a4d38(u8* self) {
    f32 a = FUN_0044a3c0(*(f32*)(self + 0x134) * 0.008726647f);
    f32 b = FUN_0018f448(D_0051E490);
    return (b * a) * 1.15f;
}

#ifdef NON_MATCHING
// CCam::AdjustNearClipForGeometry
extern "C" void FUN_002a4d90(CCam* cam, f32 minNear) {
    for (;;) {
        f32 tanHalfFov = FUN_0044a3c0(cam->FOV * 0.008726647f);
        f32 nearClip = FUN_0018f448(D_0051E490);
        if (nearClip < minNear) {
            return;
        }
        CVectorPad probe(
            cam->Source.x + cam->Front.x * nearClip,
            cam->Source.y + cam->Front.y * nearClip,
            cam->Source.z + cam->Front.z * nearClip);
        if (FUN_00197908(nearClip * tanHalfFov * 1.15f, &probe,
                         cam->CamTargetEntity, 1, 0, 0, 0, 0, 0) == 0) {
            return;
        }
        FUN_0018f3b0(nearClip * 0.75f, D_0051E490);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4d90);
#endif

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A4EC4);

#ifdef NON_MATCHING
// Fits the follow-ped camera's near plane against the world, pushing the
// camera probe out of collisions and shrinking the near clip when blocked.
// Keeps the last good probe in cam->m_vecUnk90 when fitting fails.
extern "C" s32 FUN_002a4ec8(CCam* cam, const CVectorPad* targetPos, s32 mode) {
    f32 tanHalfFov = FUN_0044a3c0(cam->FOV * 0.008726646f);
    f32 nearClip = FUN_0018f448(D_0051E490);
    CVectorPad originalSource = cam->Source;
    s32 failed = 0;
    f32 radius = 0.0f;
    CVectorPad probe;

    for (;;) {
        nearClip = FUN_0018f448(D_0051E490);
        radius = nearClip * tanHalfFov * 1.15f;
        probe = cam->Source + cam->Front * nearClip;

        s32 i = 0;
        for (;;) {
            if (FUN_00197908(radius, &probe, cam->CamTargetEntity,
                             1, 0, 0, 0, 0, 0) == 0) {
                break;
            }
            probe = D_004E52B0 + D_004E52D0 * (radius + 0.01f);
            if (++i == 4) {
                break;
            }
        }

        s32 blocked = 0;
        if (i == 4 &&
            FUN_00197908(radius, &probe, cam->CamTargetEntity,
                         1, 0, 0, 0, 0, 0) != 0) {
            blocked = 1;
        }

        if (!blocked) {
            CColPoint colPoint;
            CEntity* hitEntity = NULL;
            if (FUN_001908c0(&probe, &cam->m_vecUnk90, &colPoint, &hitEntity,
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
                FUN_0018f3b0(nearClip, D_0051E490);
                continue;
            }
        }
        break;
    }

    bool restoreLastGood = false;
    if (failed) {
        restoreLastGood = !(cam->m_vecUnk90.x == 0.0f &&
                            cam->m_vecUnk90.y == 0.0f &&
                            cam->m_vecUnk90.z == 0.0f);
    }

    if (restoreLastGood) {
        D_00487E14 = 1;
        probe = cam->m_vecUnk90;
        nearClip = D_00514A34;
        FUN_0018f3b0(nearClip, D_0051E490);
    } else {
        cam->m_vecUnk90 = probe;
        D_00514A38 = radius;
        D_00514A34 = FUN_0018f448(D_0051E490);
    }

    if (mode != 0) {
        if (mode == 1) {
            cam->Front.x = targetPos->x - probe.x;
            cam->Front.y = targetPos->y - probe.y;
            cam->Front.z = targetPos->z - probe.z;
            cam->Front.pad = probe.pad;
        } else {
            cam->Front.x = targetPos->x - cam->Source.x;
            cam->Front.y = targetPos->y - cam->Source.y;
            cam->Front.z = targetPos->z - cam->Source.z;
            cam->Front.pad = probe.pad;
        }
        cam->Front.Normalise();
        FUN_002924a0(cam);
    }

    cam->Source.x = probe.x - cam->Front.x * nearClip;
    cam->Source.y = probe.y - cam->Front.y * nearClip;
    cam->Source.z = probe.z - cam->Front.z * nearClip;
    cam->Source.pad = probe.pad;

    CVectorPad delta = *targetPos - cam->Source;
    if (delta.MagnitudeSqr() > 8.0f) {
        cam->Source = originalSource;
        cam->m_vecUnk90 = cam->Source;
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
    if (FUN_0026ee50(cam->Source.x, cam->Source.y, cam->Source.z, &waterLevel, 0) != 0 &&
        cam->Source.z < waterLevel + 0.5f) {
        cam->Source.z = waterLevel + 0.5f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5590);
#endif

#ifdef NON_MATCHING
// FindSplinePathPositionVector
extern "C" void FUN_002a5620(f32* out, const f32* spline, u32 time, u32* marker) {
    u32 numFrames = (u32)FUN_0030c984(spline[0]);
    bool canAdvance = (((*marker - 1U) / 10U) <= numFrames);
    if (!canAdvance) {
        *marker = (numFrames - 1) * 10 + 1;
    }

    u32 timeDelta = (u32)FUN_0030c984(
        (spline[*marker] - spline[*marker - 10]) * 1000.0f);
    u32 endTime = (u32)FUN_0030c984(spline[numFrames * 10 - 9] * 1000.0f);

    if (time < endTime && timeDelta < 0x4c && canAdvance) {
        u32 markerValue = *marker;
        for (;;) {
            *marker = markerValue + 10;
            if (numFrames < ((markerValue + 9) / 10)) {
                *marker = (numFrames - 1) * 10 + 1;
                canAdvance = false;
            }
            markerValue = *marker;
            timeDelta = (u32)FUN_0030c984(
                (spline[markerValue] - spline[markerValue - 10]) * 1000.0f);
            if (timeDelta >= 0x4c || !canAdvance) {
                break;
            }
        }
    }

    if ((f32)timeDelta <= 0.0f) {
        timeDelta = 0;
    }
    u32 startTime = (u32)FUN_0030c984(spline[*marker - 10] * 1000.0f);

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
    f32 p0x = spline[*marker - 9];
    f32 p0y = spline[*marker - 8];
    f32 p0z = spline[*marker - 7];
    f32 p1x = spline[*marker - 3];
    f32 p1y = spline[*marker - 2];
    f32 p1z = spline[*marker - 1];
    f32 p2x = spline[*marker + 4];
    f32 p2y = spline[*marker + 5];
    f32 p2z = spline[*marker + 6];
    f32 p3x = spline[*marker + 1];
    f32 p3y = spline[*marker + 2];
    f32 p3z = spline[*marker + 3];

    if (p1x == p0x && p1y == p0y && p1z == p0z) {
        out[0] = p0x + ratio * (p3x - p0x);
        out[1] = p0y + ratio * (p3y - p0y);
        out[2] = p0z + ratio * (p3z - p0z);
    } else {
        f32 invRatioSqr = invRatio * invRatio;
        f32 invRatioCubed = invRatioSqr * invRatio;
        f32 linearBlend = 3.0f * ratio * invRatioSqr;
        f32 quadraticBlend = 3.0f * ratio * ratio;
        f32 ratioCubed = ratio * ratio * ratio;

        out[0] = invRatioCubed * p0x + linearBlend * p1x +
                 quadraticBlend * p2x * invRatio + ratioCubed * p3x;
        out[1] = invRatioCubed * p0y + linearBlend * p1y +
                 quadraticBlend * p2y * invRatio + ratioCubed * p3y;
        out[2] = invRatioCubed * p0z + linearBlend * p1z +
                 quadraticBlend * p2z * invRatio + ratioCubed * p3z;
    }

    out[0] += D_006F4D00.x;
    out[1] += D_006F4D00.y;
    out[2] += D_006F4D00.z;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5620);
#endif

#ifdef NON_MATCHING
// FindSplinePathPositionFloat
extern "C" void FUN_002a5b40(f32* out, const f32* spline, u32 time, u32* marker) {
    u32 numFrames = (u32)FUN_0030c984(spline[0]);
    bool canAdvance = (((*marker - 1u) >> 2) <= numFrames);
    if (!canAdvance) {
        *marker = (numFrames - 1) * 4 + 1;
    }

    f32 timeDeltaF = (spline[*marker] - spline[*marker - 4]) * 1000.0f;
    u32 timeDelta = (u32)FUN_0030c984(timeDeltaF);
    if (timeDelta == 0) {
        timeDeltaF = FUN_0044a1e8(-timeDeltaF);
        timeDelta = (u32)FUN_0030c984(-timeDeltaF);
    }

    u32 endTime = (u32)FUN_0030c984(spline[numFrames * 4 - 3] * 1000.0f);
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
                timeDelta = (u32)FUN_0030c984(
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

    u32 startTime = (u32)FUN_0030c984(spline[*marker - 4] * 1000.0f);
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
// cAudioManager::SetOutputMode
extern "C" void FUN_002a5ea0(u32 enable, u32 mode) {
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
    FUN_002a5ea0(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A5F70);

#ifdef NON_MATCHING
// cAudioManager::cAudioManager
extern "C" void* FUN_002a5f78(void* param_1) {
    cAudioManager* self = (cAudioManager*)param_1;
    cPedComments* pedComments = (cPedComments*)self->m_sPedComments;

    self->m_nScriptObjectEntityTotal = 0;

    for (u32 i = 0; i < 20; i++) {
        for (u32 q = 0; q < 2; q++) {
            pedComments->m_aPedCommentQueue[q][i].m_nLoadingTimeout = -1;
            pedComments->m_aPedCommentQueue[q][i].m_nEmittingVolume = 0;
        }
        pedComments->m_aPedCommentOrderList[0][i] = 20;
        pedComments->m_aPedCommentOrderList[1][i] = 20;
    }
    pedComments->m_nPedCommentCount[0] = 0;
    pedComments->m_nPedCommentCount[1] = 0;
    pedComments->m_nActiveQueue = 0;

    self->m_sPoliceRadioQueue.m_nSamplesInQueue = 0;
    self->m_sPoliceRadioQueue.m_nAddOffset = 0;
    self->m_sPoliceRadioQueue.m_nRemoveOffset = 0;

    for (u32 i = 0; i < 10; i++) {
        cAMCrime& crime = self->m_aCrimes[i];
        crime.type = 0;
        crime.position.x = 0.0f;
        crime.position.y = 0.0f;
        crime.position.z = 0.0f;
        crime.timer = 0;
    }

    for (u32 i = 0; i < 13; i++) {
        FUN_004792c8(self->m_aAudio70F0[i]);
    }
    for (u32 i = 0; i < 13; i++) {
        FUN_004792c8(self->m_aAudio7470[i]);
    }
    FUN_004792c8(self->m_aAudio7800);
    FUN_004792f8(self->m_aAudio70F0);

    self->m_bIsInitialised = 0;
    self->m_bIsSurround = 0;
    self->m_nActiveQueue = 1;
    self->m_nTimeSpent = 0x1e;
    self->m_nActiveSamples = 0x25;
    self->m_fSpeedOfSound = 11.433334f;

    FUN_002a8e70(self);
    self->m_nActiveQueue = 0;
    FUN_002a8e70(self);
    FUN_002a8ec8(self);
    FUN_002a8f90(self);

    self->m_bDynamicAcousticModelingStatus = 1;
    self->m_bUnk05 = 0;

    for (u32 i = 0; i < 250; i++) {
        self->m_asAudioEntities[i].m_bIsUsed = 0;
        self->m_aAudioEntityOrderList[i] = 250;
    }
    self->m_nActiveEntities = 0;
    self->m_FrameCounter = 0;
    self->m_bReduceReleasingPriority = 0;
    self->m_bTimerJustReset = 0;
    self->m_nTimer = 0;
    self->m_nUnk14 = 0;
    self->m_nUnk7BB4 = 0;
    self->m_bUnk6638 = 0;
    self->m_nUnk790C = 0;
    self->m_bUnk02 = 0;
    self->m_nUnk7910 = 0;

    for (u32 i = 0; i < 10; i++) {
        tAudioScriptQueueEntry& entry = self->m_aScriptSoundQueue[i];
        entry.m_nOwner = 0;
        entry.m_nSoundId = 0;
        entry.m_nExpireTime = 0;
    }
    for (u32 i = 0; i < 15; i++) {
        tAudioScriptOneShotSlot& slot = self->m_aScriptOneShotSlots[i];
        slot.m_nOwner = 0;
        slot.m_nSoundId = 0;
        slot.m_nExpireTime = 0;
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5f78);
#endif

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A6328);

#ifdef NON_MATCHING
// cAudioManager::Initialise
extern "C" void FUN_002a6330(cAudioManager* self) {
    if (self->m_bIsInitialised == 0) {
        self->m_bIsInitialised = (u8)FUN_0010d868(&D_004CDA08);
        u32 loadingScreen = FUN_0021deb0();
        FUN_0021e170(D_004B1A78, D_004B1A90, loadingScreen, 0);
        FUN_0021e170(D_004B1A78, D_004B1AA8, 0, 0);
        self->m_bUnk02 = 0;
        if (self->m_bIsInitialised != 0) {
            self->m_nActiveSamples = 0x25;
            FUN_001b5258(self);
            FUN_0010de00(&D_004CDA08, 0);
            FUN_0021e170(D_004B1A78, D_004B1A90, 0, 0);
            FUN_00468318(1000);
            while (FUN_0010de78(&D_004CDA08, 0) != 1) {
                FUN_00468318(1000);
            }
            FUN_0027f1b0(self);
            FUN_0027f1e8(self);
            FUN_00188cc0(D_004E41E0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6330);
#endif

#ifdef NON_MATCHING
// cAudioManager::Terminate
extern "C" void FUN_002a6458(cAudioManager* self) {
    if (!self->m_bIsInitialised) {
        return;
    }
    FUN_00188ed0(D_004E41E0);
    for (u32 i = 0; i < 250; i++) {
        self->m_asAudioEntities[i].m_bIsUsed = 0;
        self->m_aAudioEntityOrderList[i] = 250;
    }
    self->m_nActiveEntities = 0;
    self->m_nScriptObjectEntityTotal = 0;
    FUN_001b5490(self);
    for (u32 i = 0; i < 0x44; i++) {
        u8 bank = (u8)i;
        if (FUN_0010de78(&D_004CDA08, bank) != 0) {
            FUN_0010e410(&D_004CDA08, bank);
        }
    }
    FUN_0010e3e8(&D_004CDA08);
    self->m_bIsInitialised = 0;
    FUN_001b5590(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6458);
#endif

#ifdef NON_MATCHING
// cAudioManager::Service
extern "C" void FUN_002a6538(cAudioManager* self) {
    FUN_002a8f90(self);
    if (self->m_bTimerJustReset) {
        FUN_001b5598(self, self->m_nTimer);
        FUN_00189310(D_004E41E0, self->m_nTimer);
        self->m_bTimerJustReset = 0;
    }
    if (!self->m_bIsInitialised) {
        return;
    }
    self->m_bWasPaused = self->m_bIsPaused;
    void* menu = FUN_00471400();
    s32 menuPaused = FUN_003b5130(menu);
    self->m_bIsPaused = D_00486DF0 | D_0048A654 |
                        (D_004CD2AC != 0 || menuPaused != 0);
    FUN_002a7cc8(self);
    FUN_002a6ed0(self);
    FUN_001893e8(D_004E41E0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6538);
#endif

#ifdef NON_MATCHING
// cAudioManager::CreateEntity
extern "C" s32 FUN_002a65f8(cAudioManager* self, s32 type, void* entity) {
    if (!self->m_bIsInitialised) {
        return -4;
    }
    if (entity == NULL) {
        return -2;
    }
    if (type >= 0x10) {
        return -1;
    }
    for (u32 i = 0; i < 250; i++) {
        tAudioEntity& audioEntity = self->m_asAudioEntities[i];
        if (!audioEntity.m_bIsUsed) {
            audioEntity.m_bIsUsed = 1;
            audioEntity.m_nType = type;
            audioEntity.m_pEntity = entity;
            audioEntity.m_bStatus = 0;
            for (u32 j = 0; j < 4; j++) {
                audioEntity.m_awAudioEvent[j] = 0xef;
            }
            audioEntity.m_AudioEvents = 0;
            self->m_aAudioEntityOrderList[self->m_nActiveEntities++] = i;
            return (s32)i;
        }
    }
    return -3;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a65f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_002a66d0(cAudioManager* self, u8 soundId, const CVectorPad* pos, s32 owner) {
    for (u32 i = 0; i < 10; i++) {
        tAudioScriptQueueEntry& entry = self->m_aScriptSoundQueue[i];
        if (entry.m_nExpireTime < D_004CD104) {
            entry.m_nSoundId = soundId;
            entry.m_vecPos.x = pos->x;
            entry.m_vecPos.y = pos->y;
            entry.m_vecPos.z = pos->z;
            entry.m_vecPos.pad = pos->pad;
            entry.m_nExpireTime = D_004CD104 + 0xfa;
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
extern "C" s32 FUN_002a6740(cAudioManager* self, u32 soundId, const CVectorPad* pos, s32 owner) {
    u8 maskedSound = (u8)soundId;
    for (u32 i = 0; i < 10; i++) {
        tAudioScriptQueueEntry& entry = self->m_aScriptSoundQueue[i];
        if (entry.m_nSoundId == maskedSound &&
            entry.m_vecPos.x == pos->x &&
            entry.m_vecPos.y == pos->y &&
            entry.m_vecPos.z == pos->z &&
            entry.m_nOwner == owner &&
            D_004CD104 < entry.m_nExpireTime) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6740);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_002a67e8(cAudioManager* self, u32 soundId, u32 owner) {
    for (u32 i = 0; i < 15; i++) {
        tAudioScriptOneShotSlot& slot = self->m_aScriptOneShotSlots[i];
        if (slot.m_nExpireTime < D_004CD104) {
            slot.m_nExpireTime = D_004CD104 + 0xfa;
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
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_002a6838(cAudioManager* self, u32 soundId, u32 owner) {
    u32 maskedSound = soundId & 0xff;
    for (u32 i = 0; i < 15; i++) {
        tAudioScriptOneShotSlot& slot = self->m_aScriptOneShotSlots[i];
        if (slot.m_nSoundId == maskedSound && slot.m_nOwner == owner &&
            D_004CD104 < slot.m_nExpireTime) {
            return 1;
        }
        if (slot.m_nOwner == owner && D_004CD104 < slot.m_nExpireTime - 200) {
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
extern "C" void FUN_002a68c0(cAudioManager* self, s32 id) {
    if (self->m_bIsInitialised != 0 && id >= 0 && id < 250 &&
        self->m_asAudioEntities[id].m_bIsUsed != 0) {
        self->m_asAudioEntities[id].m_bIsUsed = 0;
        for (u32 i = 0; i < self->m_nActiveEntities; i++) {
            if ((s32)self->m_aAudioEntityOrderList[i] == id) {
                if (i < 249) {
                    FUN_0045cebc(&self->m_aAudioEntityOrderList[i],
                                 &self->m_aAudioEntityOrderList[i + 1],
                                 (self->m_nActiveEntities - 1 - i) * 4);
                }
                self->m_nActiveEntities--;
                self->m_aAudioEntityOrderList[self->m_nActiveEntities] = 250;
                return;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a68c0);
#endif

extern "C" void FUN_002a69a8(u8* param_1, s32 param_2, u8 param_3) {
    if (param_1[0] != '\0' && param_2 >= 0 && param_2 < 0xfa &&
        param_1[param_2 * 0x38 + 0x2a98] != '\0') {
        param_1[param_2 * 0x38 + 0x2a99] = param_3;
    }
}

#ifdef NON_MATCHING
// cAudioManager::PlayOneShot
extern "C" void FUN_002a69e0(f32 volume, f32 pitch, cAudioManager* self,
                             s32 audioEntity, u16 soundId) {
    if (!self->m_bIsInitialised || audioEntity < 0 || audioEntity >= 250 ||
        soundId >= 0xee) {
        return;
    }
    tAudioEntity& entity = self->m_asAudioEntities[audioEntity];
    if (!entity.m_bIsUsed) {
        return;
    }

    if (entity.m_nType == 4) {
        if (self->m_nScriptObjectEntityTotal < 40) {
            entity.m_awAudioEvent[0] = (s16)soundId;
            entity.m_AudioEvents = 1;
            self->m_anScriptObjectEntityIndices[self->m_nScriptObjectEntityTotal++] = audioEntity;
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
        FUN_0045cebc(&entity.m_awAudioEvent[i + 1], &entity.m_awAudioEvent[i],
                     (3 - i) * (s32)sizeof(s16));
        FUN_0045cebc(&entity.m_afVolume[i + 1], &entity.m_afVolume[i],
                     (3 - i) * (s32)sizeof(f32));
        FUN_0045cebc(&entity.m_afPitch[i + 1], &entity.m_afPitch[i],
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

extern "C" void FUN_002a6c10(void*, u8 param_2) {
    FUN_0010e2b8(&D_004CDA08, param_2);
}

extern "C" void FUN_002a6c38(void*, u8 param_2) {
    FUN_0010e2c0(&D_004CDA08, param_2);
}

extern "C" void FUN_002a6c60(void*, u8 param_2) {
    FUN_0010e2c8(&D_004CDA08, param_2);
}

extern "C" void FUN_002a6c88(void*, u8 param_2) {
    FUN_0010e2d0(&D_004CDA08, param_2);
}

#ifdef NON_MATCHING
// cAudioManager::ResetTimers
extern "C" void FUN_002a6cb0(cAudioManager* self, u32 time) {
    if (self->m_bIsInitialised != 0) {
        self->m_nTimer = time;
        self->m_bTimerJustReset = 1;
        FUN_002a8e70(self);
        if (self->m_nActiveQueue == 0) {
            self->m_nActiveQueue = 1;
            FUN_002a8e70(self);
            self->m_nActiveQueue = 0;
        } else {
            self->m_nActiveQueue = 0;
            FUN_002a8e70(self);
            self->m_nActiveQueue = 1;
        }
        FUN_002a8ec8(self);
        for (u8 i = 0; i < 5; i++) {
            FUN_001c7208(self, i);
        }
        FUN_0010e258(&D_004CDA08, 0x25);
        for (u32 i = 0; i < 5; i++) {
            FUN_0010e258(&D_004CDA08, i + 0x26);
        }
        FUN_0010e258(&D_004CDA08, 0x2b);
        FUN_0010e2c8(&D_004CDA08, 0);
        FUN_0010e2d0(&D_004CDA08, 0);
        FUN_0010e320(&D_004CDA08, 0);
        FUN_00188a20(D_004E41E0);
        self->m_bUnk6638 = 0;
        FUN_0010e448(&D_004CDA08);
        for (s32 i = 0x39; i >= 0; i--) {
            *(s32*)(D_00485AA8 + 0x56C - i * 0x18) = 0;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6cb0);
#endif

#ifdef NON_MATCHING
extern "C" void FUN_002a6e18(u8* param_1) {
    if (param_1[0] == 0) {
        return;
    }
    for (u32 i = 0; i < 0xfa; i++) {
        u8* entry = param_1 + i * 0x38;
        if (entry[0x2a98] != 0) {
            switch (*(u32*)(entry + 0x2a90)) {
            case 4:
                if (*(s32*)(entry + 0x2a94) != 0) {
                    FUN_00154b68(*(s32*)(entry + 0x2a94), 3);
                }
                // fallthrough
            case 0:
            case 1:
            case 3:
            case 9:
            case 10:
                FUN_002a68c0((cAudioManager*)param_1, i);
                break;
            default:
                break;
            }
        }
    }
    *(u32*)(param_1 + 0x6634) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6e18);
#endif

#ifdef NON_MATCHING
// cAudioManager::ServiceSoundEffects
extern "C" void FUN_002a6ed0(cAudioManager* self) {
    self->m_bReduceReleasingPriority = (self->m_FrameCounter++ % 5) == 0;

    if (self->m_bIsPaused && !self->m_bWasPaused) {
        for (u32 i = 0; i < 0x25; i++) {
            FUN_0010e258(&D_004CDA08, (s32)i);
        }
        FUN_0010e1a0(&D_004CDA08, 0x25, 0);
        for (u32 i = 0; i < 5; i++) {
            FUN_0010e1a0(&D_004CDA08, (s32)(0x26 + i), 0);
        }
        FUN_0010e258(&D_004CDA08, 0x2b);

        u32 channel = self->m_bIsSurround ? 0x13 : 0x26;
        for (u32 i = 0; i < 5; i++) {
            FUN_0010e258(&D_004CDA08, (s32)(channel + i));
        }

        FUN_002a8e70(self);
        if (self->m_nActiveQueue != 0) {
            self->m_nActiveQueue = 0;
            FUN_002a8e70(self);
            self->m_nActiveQueue = 1;
        } else {
            self->m_nActiveQueue = 1;
            FUN_002a8e70(self);
            self->m_nActiveQueue = 0;
        }
        FUN_002a8ec8(self);
    }

    self->m_nActiveQueue = (self->m_nActiveQueue == 1) ? 0 : 1;

    FUN_001b57c8(self);
    FUN_002a8e70(self);
    FUN_002a75d8(self);

    if (!self->m_bIsPaused) {
        FUN_001c3050(self->m_sPedComments);
        FUN_00311db8(self);
    }

    FUN_002a8218(self);

    if (!self->m_bIsPaused) {
        FUN_001c72c0(self);
    }

    FUN_002a84c0(self);
    FUN_0010e448(&D_004CDA08);

    for (s32 i = 0; i < self->m_nScriptObjectEntityTotal; i++) {
        s32 id = self->m_anScriptObjectEntityIndices[i];
        s32 object = (s32)self->m_asAudioEntities[id].m_pEntity;
        if (object != 0) {
            FUN_00154b68(object, 3);
        }
        FUN_002a68c0(self, id);
    }
    self->m_nScriptObjectEntityTotal = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6ed0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" u32 FUN_002a7120(f32 maxDistance, f32 distance, void* self, u32 volume) {
    volume &= 0xff;
    if (maxDistance <= 0.0f) {
        return 0;
    }
    f32 minDistance = maxDistance * 0.2f;
    if (distance < minDistance) {
        return volume;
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
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7120);
#endif

#ifdef NON_MATCHING
// cAudioManager::TranslateEntity
extern "C" void FUN_002a71c0(cAudioManager* self, const CVector* in, CVector* out) {
    (void)self;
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
// cAudioManager::ComputeFrontRearMix
extern "C" u32 FUN_002a72c8(f32 dist, cAudioManager* self, const CVector* vec) {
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
        return result;
    }
    u32 result = 0x3f - (u32)D_00487F90[index];
    if (result < 1) {
        result = 0;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a72c8);
#endif

#ifdef NON_MATCHING
// cAudioManager::ComputePan
extern "C" u32 FUN_002a7370(f32 dist, cAudioManager* self, const CVector* vec) {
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
        return result;
    }
    u32 result = 0x3f - (u32)D_00487F90[index];
    if ((s32)result < 0x14) {
        result = 0x14;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7370);
#endif

#ifdef NON_MATCHING
static inline f32 AudioFabs(f32 x) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

// cAudioManager::ComputeDopplerEffectedFrequency
extern "C" u32 FUN_002a7410(cAudioManager* self, u32 oldFreq, f32 position1,
                            f32 position2, f32 speedMultiplier) {
    u32 newFreq = oldFreq;
    if (FUN_00377410(&TheCamera) == 0 && speedMultiplier != 0.0f) {
        f32 dist = position2 - position1;
        if (dist != 0.0f) {
            f32 speedOfSource = (dist / (f32)self->m_nTimeSpent) * speedMultiplier;
            if (self->m_fSpeedOfSound > AudioFabs(speedOfSource)) {
                if (speedOfSource > 1.5f) {
                    speedOfSource = 1.5f;
                } else if (speedOfSource < -1.5f) {
                    speedOfSource = -1.5f;
                }
                newFreq = (u32)FUN_0030c984(((f32)oldFreq * self->m_fSpeedOfSound) /
                                            (speedOfSource + self->m_fSpeedOfSound));
            }
        }
    }
    return newFreq;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7410);
#endif

#ifdef NON_MATCHING
// cAudioManager::RandomDisplacement
extern "C" s32 FUN_002a7560(cAudioManager* self, u32 seed) {
    if (seed == 0) {
        return 0;
    }
    u32 idx = (seed + D_00487FD4) % 5;
    u32 val = self->m_anRandomTable[idx] % seed;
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
// cAudioManager::InterrogateAudioEntities
extern "C" void FUN_002a75d8(cAudioManager* self) {
    if (self->m_nActiveEntities != 0) {
        u32* p = self->m_aAudioEntityOrderList;
        for (u32 i = 0; i < self->m_nActiveEntities; i++, p++) {
            FUN_001b5b18(self, *p);
            self->m_asAudioEntities[*p].m_AudioEvents = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a75d8);
#endif

#ifdef NON_MATCHING
// cAudioManager::AddSampleToRequestedQueue
extern "C" void FUN_002a7658(void* param_1, s32 param_2) {
    cAudioManager* self = (cAudioManager*)param_1;
    u8 lcsFlag = (u8)param_2;

    if (self->m_sQueueSample.m_nSampleIndex >= 0x1752) {
        return;
    }

    u32 finalPriority = self->m_sQueueSample.m_nPriority *
                        (0x7f - (u32)self->m_sQueueSample.m_nVolume);
    u8 sampleIndex = self->m_nRequestedCount[self->m_nActiveQueue];
    if (sampleIndex < self->m_nActiveSamples) {
        self->m_nRequestedCount[self->m_nActiveQueue] = sampleIndex + 1;
    } else {
        sampleIndex = self->m_aRequestedOrderList[self->m_nActiveQueue][self->m_nActiveSamples - 1];
        if (self->m_aRequestedQueue[self->m_nActiveQueue][sampleIndex].m_nFinalPriority <= finalPriority) {
            return;
        }
    }

    self->m_sQueueSample.m_nFinalPriority = finalPriority;
    self->m_sQueueSample.m_bIsPlayingFinished = 0;

    if (self->m_sQueueSample.m_bIs2D != 0 || FUN_0040d450() != 0) {
        self->m_sQueueSample.m_bReflections = 0;
        self->m_sQueueSample.m_bReverb = 0;
    }

    u8 reflections = 0;
    if (self->m_bDynamicAcousticModelingStatus != 0 &&
        self->m_sQueueSample.m_nLoopCount != 0) {
        reflections = self->m_sQueueSample.m_bReflections;
    } else {
        self->m_sQueueSample.m_bReverb = 0;
    }
    self->m_sQueueSample.m_bReflections = 0;

    if (self->m_bIsSurround != 0 && self->m_sQueueSample.m_bIs2D != 0) {
        self->m_sQueueSample.m_nFrontRearPan = 30;
    }

    self->m_sQueueSample.field_51_lcs = lcsFlag;
    self->m_aRequestedQueue[self->m_nActiveQueue][sampleIndex] = self->m_sQueueSample;
    FUN_002a78b0(self, sampleIndex);

    if (reflections != 0) {
        FUN_002a7998(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7658);
#endif

#ifdef NON_MATCHING
// cAudioManager::AddDetailsToRequestedOrderList
extern "C" void FUN_002a78b0(cAudioManager* self, u8 sample) {
    u32 i = 0;
    if (sample > 0) {
        for (; i < sample; i++) {
            u8 other = self->m_aRequestedOrderList[self->m_nActiveQueue][i];
            if (self->m_aRequestedQueue[self->m_nActiveQueue][other].m_nFinalPriority >
                self->m_aRequestedQueue[self->m_nActiveQueue][sample].m_nFinalPriority) {
                break;
            }
        }
        if (i < sample) {
            FUN_0045cebc(&self->m_aRequestedOrderList[self->m_nActiveQueue][i + 1],
                         &self->m_aRequestedOrderList[self->m_nActiveQueue][i],
                         self->m_nActiveSamples - i - 1);
        }
    }
    self->m_aRequestedOrderList[self->m_nActiveQueue][i] = sample;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a78b0);
#endif

#ifdef NON_MATCHING
// cAudioManager::AddReflectionsToRequestedQueue
extern "C" void FUN_002a7998(cAudioManager* self) {
    tSound& sample = self->m_sQueueSample;
    u32 oldCounter = sample.m_nCounter;
    f32 oldDist = sample.m_fDistance;
    CVectorPad oldPos = sample.m_vecPos;

    u32 oldFreq = 0;
    u8 emittingVolume;
    if (FUN_002f4d00()) {
        emittingVolume = sample.m_nVolume;
        oldFreq = sample.m_nFrequency;
    } else {
        emittingVolume = (u8)((sample.m_nVolume * 9) >> 4);
    }
    sample.m_MaxDistance *= 0.5f;
    u32 halfOldFreq = oldFreq >> 1;

    for (u32 i = 0; i < 5; i++) {
        if (FUN_002f4d00()) {
            self->m_afReflectionsDistances[i] =
                (f32)(self->m_anRandomTable[i & 3] % 3) * 6.25f;
        }
        f32 reflectionDistance = self->m_afReflectionsDistances[i];
        if (reflectionDistance > 0.0f && reflectionDistance < 50.0f &&
            reflectionDistance < sample.m_MaxDistance) {
            f32 delay;
            if (FUN_002f4d00()) {
                delay = reflectionDistance * 0.5830903f;
            } else {
                delay = reflectionDistance * 0.29154515f;
            }
            sample.m_nReflectionDelay = (u8)(s32)delay;
            if (sample.m_nReflectionDelay > 3) {
                sample.m_fDistance = reflectionDistance;
                sample.m_nVolume = (u8)FUN_002a7120(
                    sample.m_MaxDistance, reflectionDistance, self, emittingVolume);
                if (sample.m_nVolume > (emittingVolume >> 4)) {
                    sample.m_nCounter = oldCounter + ((i + 1) << 8);
                    if (sample.m_nLoopCount != 0) {
                        if (FUN_002f4d00()) {
                            sample.m_nFrequency =
                                halfOldFreq + (halfOldFreq * i) / 5;
                        } else {
                            s32 noise = FUN_002a7560(self, sample.m_nFrequency >> 5);
                            if (noise > 0) {
                                sample.m_nFrequency -= noise;
                            } else {
                                sample.m_nFrequency += noise;
                            }
                        }
                    }
                    sample.m_nPriority += 20;
                    sample.m_vecPos = self->m_avecReflectionsPos[i];
                    FUN_002a7658(self, 0);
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
// cAudioManager::UpdateReflections
extern "C" void FUN_002a7cc8(cAudioManager* self) {
    CVectorPad camPos;
    CColPoint colPoint;
    CEntity* hitEntity;

    if ((self->m_FrameCounter & 7) == 0) {
        camPos = TheCamera.GetPosition();
        self->m_avecReflectionsPos[0] = camPos;
        self->m_avecReflectionsPos[0].y += 50.0f;
        if (FUN_001908c0(&camPos, &self->m_avecReflectionsPos[0], &colPoint, &hitEntity, 1, 0, 0, 1) != 0) {
            self->m_afReflectionsDistances[0] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            self->m_afReflectionsDistances[0] = 50.0f;
        }
    } else if (((self->m_FrameCounter + 1) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        self->m_avecReflectionsPos[1] = camPos;
        self->m_avecReflectionsPos[1].y -= 50.0f;
        if (FUN_001908c0(&camPos, &self->m_avecReflectionsPos[1], &colPoint, &hitEntity, 1, 0, 0, 1) != 0) {
            self->m_afReflectionsDistances[1] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            self->m_afReflectionsDistances[1] = 50.0f;
        }
    } else if (((self->m_FrameCounter + 2) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        self->m_avecReflectionsPos[2] = camPos;
        self->m_avecReflectionsPos[2].x -= 50.0f;
        if (FUN_001908c0(&camPos, &self->m_avecReflectionsPos[2], &colPoint, &hitEntity, 1, 0, 0, 1) != 0) {
            self->m_afReflectionsDistances[2] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            self->m_afReflectionsDistances[2] = 50.0f;
        }
    } else if (((self->m_FrameCounter + 3) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        self->m_avecReflectionsPos[3] = camPos;
        self->m_avecReflectionsPos[3].x += 50.0f;
        if (FUN_001908c0(&camPos, &self->m_avecReflectionsPos[3], &colPoint, &hitEntity, 1, 0, 0, 1) != 0) {
            self->m_afReflectionsDistances[3] = (colPoint.m_vecPosition - camPos).Magnitude();
        } else {
            self->m_afReflectionsDistances[3] = 50.0f;
        }
    } else if (((self->m_FrameCounter + 4) & 7) == 0) {
        camPos = TheCamera.GetPosition();
        self->m_avecReflectionsPos[4] = camPos;
        self->m_avecReflectionsPos[4].z += 50.0f;
        if (CWorld::ProcessVerticalLine(self->m_avecReflectionsPos[4].z, &camPos, &colPoint,
                                        &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
            self->m_afReflectionsDistances[4] = colPoint.m_vecPosition.z - camPos.z;
        } else {
            self->m_afReflectionsDistances[4] = 50.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7cc8);
#endif

#ifdef NON_MATCHING
// cAudioManager::AddReleasingSounds
extern "C" void FUN_002a8218(cAudioManager* self) {
    u8 queue = self->m_nActiveQueue == 0 ? 1 : 0;
    u8 count = self->m_nRequestedCount[queue];
    if (count == 0) {
        return;
    }

    u8 toProcess[0x25];
    for (u8 i = 0; i < count; i++) {
        tSound& sample = self->m_aRequestedQueue[queue][self->m_aRequestedOrderList[queue][i]];
        if (sample.m_bIsPlayingFinished != 0) {
            continue;
        }

        toProcess[i] = 0;
        for (u8 j = 0; j < self->m_nRequestedCount[self->m_nActiveQueue]; j++) {
            tSound& current = self->m_aRequestedQueue[self->m_nActiveQueue]
                                                  [self->m_aRequestedOrderList[self->m_nActiveQueue][j]];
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
            self->m_sQueueSample = sample;
            FUN_002a7658(self, 0);
            continue;
        }

        if (sample.m_nFramesToPlay == 0) {
            continue;
        }

        if (sample.m_nLoopCount == 0) {
            if (sample.m_nVolumeChange == -1) {
                s32 change = (s32)(sample.m_nVolume / sample.m_nFramesToPlay);
                if (change <= 0) {
                    change = 1;
                }
                sample.m_nVolumeChange = (s8)change;
            }

            u32 volume = sample.m_nVolume;
            u32 change = (u8)sample.m_nVolumeChange;
            if (change >= volume) {
                sample.m_nFramesToPlay = 0;
                continue;
            }
            sample.m_nVolume = (u8)(volume - change);
            sample.m_nFramesToPlay--;

            if (self->m_bReduceReleasingPriority != 0 && sample.m_nPriority < 20) {
                sample.m_nPriority++;
            }
        }

        sample.m_bStatic = 0;
        self->m_sQueueSample = sample;
        FUN_002a7658(self, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8218);
#endif

#ifdef NON_MATCHING
// cAudioManager::ProcessActiveQueues
extern "C" void FUN_002a84c0(cAudioManager* self) {
    u8 channelOffset = 0;
    CVector position;

    for (u32 i = 0; i < self->m_nActiveSamples; i++) {
        self->m_aRequestedQueue[self->m_nActiveQueue][i].m_bIsBeingPlayed = 0;
        self->m_asActiveSamples[i].m_bIsBeingPlayed = 0;
    }

    for (u32 i = 0; i < self->m_nRequestedCount[self->m_nActiveQueue]; i++) {
        tSound& sample = self->m_aRequestedQueue[self->m_nActiveQueue]
            [self->m_aRequestedOrderList[self->m_nActiveQueue][i]];
        if (sample.m_nSampleIndex == (u32)D_00481910 + 0x1752) {
            continue;
        }

        for (u32 j = 0; j < self->m_nActiveSamples; j++) {
            tSound& active = self->m_asActiveSamples[j];
            if (sample.m_nEntityIndex != active.m_nEntityIndex ||
                sample.m_nCounter != active.m_nCounter ||
                sample.m_nSampleIndex != active.m_nSampleIndex) {
                continue;
            }

            if (sample.m_nLoopCount == 0) {
                sample.m_bIsBeingPlayed = 1;
            } else {
                bool flag;
                if (self->m_FrameCounter & 1) {
                    flag = (j & 1) != 0;
                } else {
                    flag = (j & 1) == 0;
                }
                if (flag && FUN_0010e1c8(&D_004CDA08, j) == 0) {
                    sample.m_bIsPlayingFinished = 1;
                    active.m_bIsPlayingFinished = 1;
                    active.m_nEntityIndex = -5;
                    active.m_nSampleIndex = (u32)D_00481910 + 0x1752;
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
                FUN_0010e1c8(&D_004CDA08, j) == 0) {
                sample.m_bIsBeingPlayed = 0;
                active.m_bIsBeingPlayed = 0;
                continue;
            }

            if (sample.m_bIs2D != 0) {
                u32 emittingVolume;
                if (self->m_bUnk05 != 0) {
                    u32 vol = sample.m_nVolume;
                    if (vol >= 0x3f) {
                        vol = 0x3f;
                    }
                    emittingVolume = vol * 2;
                } else {
                    emittingVolume = sample.m_nVolume;
                }
                FUN_0010e1a0(&D_004CDA08, j, sample.m_nFrequency);
                FUN_0010e128(&D_004CDA08, j, sample.m_nPan);
                s32 sampleLength = FUN_0010d770(&D_004CDA08, active.m_nSampleIndex);
                FUN_0010df98((u8*)&D_004CDA08, j, emittingVolume, sampleLength != 0);
                break;
            }

            f32 oldDistance = active.m_fDistance;
            f32 newDistance = sample.m_fDistance;
            active.m_fDistance = newDistance;
            sample.m_nFrequency = FUN_002a7410(
                self, sample.m_nFrequency, oldDistance, newDistance,
                sample.m_fSpeedMultiplier);
            FUN_002f4d00();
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
                if (FUN_002f4d00()) {
                    freq = (u32)(s32)((f32)(s32)freq * 0.75f);
                }
                FUN_0010e1a0(&D_004CDA08, j, freq);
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
                active.m_nVolume = (u8)vol;
            }

            u32 emittingVolume;
            if (self->m_bUnk05 != 0) {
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
                if (self->m_abMissionAudioPhoneCall[k] != 0) {
                    isPhoneCall = true;
                    break;
                }
            }

            if (isPhoneCall) {
                u32 volume = (emittingVolume * self->m_nGlobalSfxVolumeMultiplier) / 0x7f;
                FUN_0010df98((u8*)&D_004CDA08, j, volume & 0xff, 0);
            } else {
                u32 volume = emittingVolume;
                if (self->m_nGlobalSfxVolumeMultiplier < 0x7f) {
                    volume = (emittingVolume * self->m_nGlobalSfxVolumeMultiplier) / 0x7f;
                }
                FUN_0010df98((u8*)&D_004CDA08, j, volume & 0xff, 0);
            }

            FUN_002a71c0(self, (const CVector*)&sample.m_vecPos, &position);

            u32 pan = FUN_002a7370(sample.m_MaxDistance, self, &position);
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
                active.m_nPan = (u8)pan;
            }
            FUN_0010e128(&D_004CDA08, j, active.m_nPan);

            if (self->m_bIsSurround != 0) {
                u32 mix = FUN_002a72c8(sample.m_MaxDistance, self, &position);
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
                    active.m_nFrontRearPan = (u8)mix;
                }
                FUN_0010e3e0(&D_004CDA08, j, active.m_nFrontRearPan);
            }
            break;
        }
    }

    for (u32 i = 0; i < self->m_nActiveSamples; i++) {
        tSound& active = self->m_asActiveSamples[i];
        if (active.m_nSampleIndex != (u32)D_00481910 + 0x1752 && active.m_bIsBeingPlayed == 0) {
            FUN_0010e258(&D_004CDA08, i);
            active.m_nEntityIndex = -5;
            active.m_nSampleIndex = (u32)D_00481910 + 0x1752;
        }
    }

    for (u32 i = 0; i < self->m_nRequestedCount[self->m_nActiveQueue]; i++) {
        tSound& sample = self->m_aRequestedQueue[self->m_nActiveQueue]
            [self->m_aRequestedOrderList[self->m_nActiveQueue][i]];
        if (sample.m_bIsBeingPlayed || sample.m_bIsPlayingFinished) {
            continue;
        }
        if (self->m_asAudioEntities[sample.m_nEntityIndex].m_bIsUsed == 0) {
            continue;
        }
        if (sample.m_nSampleIndex >= (u32)D_00481910 + 0x1752) {
            continue;
        }

        if (sample.m_nCounter >= 0x100 && sample.m_nLoopCount != 0 &&
            sample.m_nReflectionDelay != 0) {
            sample.m_nReflectionDelay--;
            sample.m_nFramesToPlay = 1;
            continue;
        }

        for (u32 j = 0; j < self->m_nActiveSamples; j++) {
            u32 k = (j + self->m_nChannelOffset) % self->m_nActiveSamples;
            tSound& active = self->m_asActiveSamples[k];
            if (active.m_bIsBeingPlayed) {
                continue;
            }

            if (sample.m_nLoopCount != 0) {
                u32 samplesPerFrame = sample.m_nFrequency / self->m_nTimeSpent;
                if (samplesPerFrame == 0) {
                    continue;
                }
                sample.m_nFramesToPlay = 1;
            }

            active = sample;

            if (active.m_bIs2D == 0) {
                FUN_002a71c0(self, (const CVector*)&active.m_vecPos, &position);
                active.m_nPan = (u8)FUN_002a7370(active.m_MaxDistance, self, &position);
            }

            u32 emittingVolume;
            if (self->m_bUnk05 != 0) {
                u32 vol = active.m_nVolume;
                if (vol >= 0x3f) {
                    vol = 0x3f;
                }
                emittingVolume = vol * 2;
            } else {
                emittingVolume = active.m_nVolume;
            }

            FUN_0010e328(&D_004CDA08, k, active.m_nSampleIndex,
                         active.m_nBankIndex, 0, active.field_51_lcs != 0);

            u32 freq = active.m_nFrequency;
            if (active.m_bIs2D == 0 && FUN_002f4d00()) {
                freq = (u32)FUN_0030c984((f32)freq * 0.75f);
            }
            FUN_0010e1a0(&D_004CDA08, k, freq);

            bool isPhoneCall = false;
            for (u32 m = 0; m < 5; m++) {
                if (self->m_abMissionAudioPhoneCall[m] != 0) {
                    isPhoneCall = true;
                    break;
                }
            }

            if (isPhoneCall && active.m_bIs2D == 0) {
                u32 volume = (emittingVolume * self->m_nGlobalSfxVolumeMultiplier) / 0x7f;
                FUN_0010df98((u8*)&D_004CDA08, k, volume & 0xff, 0);
            } else {
                u32 volume = emittingVolume;
                if (self->m_nGlobalSfxVolumeMultiplier < 0x7f) {
                    volume = (emittingVolume * self->m_nGlobalSfxVolumeMultiplier) / 0x7f;
                }
                FUN_0010df98((u8*)&D_004CDA08, k, volume & 0xff, 0);
            }

            FUN_0010e128(&D_004CDA08, k, active.m_nPan);
            if (self->m_bIsSurround != 0) {
                FUN_0010e3e0(&D_004CDA08, k, active.m_nFrontRearPan);
            }
            FUN_0010e1f8(&D_004CDA08, k);

            channelOffset = (u8)(channelOffset + 1);
            active.m_bIsBeingPlayed = 1;
            sample.m_nVolumeChange = -1;
            sample.m_bIsBeingPlayed = 1;
            break;
        }
    }

    self->m_nChannelOffset = (u8)(self->m_nChannelOffset + channelOffset);
    self->m_nChannelOffset %= self->m_nActiveSamples;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a84c0);
#endif

#ifdef NON_MATCHING
// cAudioManager::ClearRequestedQueue
extern "C" void FUN_002a8e70(cAudioManager* self) {
    if (self->m_nActiveSamples != 0) {
        u8* q = &self->m_aRequestedOrderList[0][0];
        for (u32 i = 0; i < self->m_nActiveSamples; i++) {
            q[self->m_nActiveQueue * 0x25 + i] = self->m_nActiveSamples;
        }
    }
    self->m_nRequestedCount[self->m_nActiveQueue] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8e70);
#endif

#ifdef NON_MATCHING
// cAudioManager::InitialiseActiveSamples
extern "C" void FUN_002a8ec8(cAudioManager* self) {
    for (u32 i = 0; i < self->m_nActiveSamples; i++) {
        tSound& sample = self->m_asActiveSamples[i];
        sample.m_nEntityIndex = -5;
        sample.m_nCounter = 0;
        sample.m_nSampleIndex = D_00481910 + 0x1752;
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

// cAudioManager::GenerateIntegerRandomNumberTable
extern "C" void FUN_002a8f90(cAudioManager* self) {
    u32* p = self->m_anRandomTable;
    for (u32 i = 0; i < 5; i++, p++) {
        *p = FUN_00408058();
    }
}

// cAudioManager::LoadBankIfNecessary
extern "C" s32 FUN_002a8fd8(void* self, u8 bank) {
    if (FUN_0010de78(&D_004CDA08, bank) != 0) {
        return 1;
    }
    FUN_0010de00(&D_004CDA08, bank);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_002a9030(cAudioManager* self, u32 sampleIndex, u8 bankIndex, u32 counter,
                             u32 priority, u32 frequency, u8 volume, u32 framesToPlay,
                             s32 centerPan) {
    self->m_sQueueSample.m_nSampleIndex = sampleIndex;
    self->m_sQueueSample.m_bReflections = 0;
    self->m_sQueueSample.m_nLoopCount = 0;
    self->m_sQueueSample.m_bIs2D = 0;
    self->m_sQueueSample.m_bStatic = 0;
    self->m_sQueueSample.m_nPan = 0;
    self->m_sQueueSample.m_nBankIndex = bankIndex;
    self->m_sQueueSample.m_nCounter = counter;
    self->m_sQueueSample.m_nFrequency = frequency;
    self->m_sQueueSample.m_nVolume = volume;
    self->m_sQueueSample.m_nPriority = priority;
    self->m_sQueueSample.m_nFramesToPlay = framesToPlay & 0xff;
    FUN_002a7658((void*)D_00514A90, 0);
    if (centerPan == 0) {
        self->m_sQueueSample.m_nPan = 0x7f;
        FUN_002a7658((void*)D_00514A90, 0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9030);
#endif

extern "C" void FUN_002a90c8(u32 param_1, u32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        FUN_002a5f78(D_00514A90);
    }
}

extern "C" void FUN_002a90f8(void) {
    FUN_002a90c8(1, 0xffff);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void* FUN_002a9118(void* self, u32 count) {
    struct StreamInit {
        u32 m_nCapacity;     // 0x00
        u32 m_nField04;      // 0x04
        u32 m_nField08;      // 0x08
        u32 m_nField0C;      // 0x0C
        u32 m_nField10;      // 0x10
        u32 m_nIndexMask;    // 0x14
    };
    StreamInit* init = (StreamInit*)self;
    u32 capacity = 0x40;
    if (count < 0x41) {
        capacity = count;
    }
    init->m_nCapacity = capacity;
    u32 value = capacity - 1;
    u32 bits = 0;
    while (value != 0) {
        value >>= 1;
        bits++;
    }
    init->m_nField0C = 0;
    init->m_nIndexMask = (1u << ((bits + 2) & 0x1f)) - 1;
    init->m_nField10 = 0;
    init->m_nField04 = 0;
    init->m_nField08 = 0;
    return init;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9118);
#endif

extern "C" void FUN_002a9180(void* param_1, u32 param_2) {
    if (param_2 & 1) {
        FUN_002bd1a8(param_1);
    }
}

__asm__(".balign 8\n");
extern "C" void FUN_002a91a8(s32* a0, void* a1) {
    void* s[5];
    s[0] = (void*)FUN_002a9268;
    s[1] = (void*)FUN_002a92c0;
    s[2] = (void*)FUN_002a9538;
    s[3] = a0;
    s[4] = a1;
    FUN_0017a2e0(a1, (void*)func_003ABAA0, D_003AC670, (*a0 << 2) | 1, D_00487FD8, 0, s);
}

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
    FUN_002f7370();
}

extern "C" void FUN_002a9268(void* a0, u32* a1) {
    u8 buf[16];
    a1[7] = FUN_0017a748(a0, (void*)func_003ABAA0, buf);
    a1[8] = FUN_0017a748(a0, D_003ABB38, buf);
}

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

// Writes the GIF packets for an immediate-geometry block.
extern "C" u64 FUN_002a92c0(u64 program, void* param_2) {
    Im3DBlock* block = (Im3DBlock*)param_2;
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
            u32 freeBytes = FUN_00478628(&D_00520F90);
            u8* dst = NULL;
            if (freeBytes >= 0x40) {
                dst = (u8*)D_00520F90.unk18;
                D_00520F90.unk18 += 0x40;
            }

            u32 size = (dataBytes == 0x100) ? 0 : dataBytes;
            *(u64*)(dst + 0x00) = 0x10000001ULL;
            *(u32*)(dst + 0x08) = 0;
            *(u32*)(dst + 0x0C) = 0x6C018000;
            *(u32*)(dst + 0x10) = count;
            *(u32*)(dst + 0x14) = block->m_nField14;
            *(u32*)(dst + 0x18) = (u32)program;
            *(u64*)(dst + 0x20) = ((u64)block->m_apData[i] << 32) |
                                  (u64)(0x30000000u | size);
            *(u32*)(dst + 0x28) = 0;
            *(u32*)(dst + 0x2C) = (size << 16) | 0x6C008001;
            *(u64*)(dst + 0x30) = 0x30000000ULL;
            *(u32*)(dst + 0x38) = 0;
            *(u32*)(dst + 0x3C) = block->m_nGifNLoop[i] | 0x14000000;
        } else {
            u32 packetBytes = (dataBytes + 4) << 4;
            u32 freeBytes = FUN_00478628(&D_00520F90);
            u8* dst = NULL;
            if (freeBytes >= packetBytes) {
                dst = (u8*)D_00520F90.unk18;
                D_00520F90.unk18 += packetBytes;
            }

            u32 size = (dataBytes == 0x100) ? 0 : dataBytes;
            *(u64*)(dst + 0x00) = 0x10000001ULL;
            *(u32*)(dst + 0x08) = 0;
            *(u32*)(dst + 0x0C) = 0x6C018000;
            *(u32*)(dst + 0x10) = count;
            *(u32*)(dst + 0x14) = block->m_nField14;
            *(u32*)(dst + 0x18) = (u32)program;
            *(u64*)(dst + 0x20) = (u64)(0x10000000u | size);
            *(u32*)(dst + 0x28) = 0;
            *(u32*)(dst + 0x2C) = (size << 16) | 0x6C008001;

            FUN_0045ce10(dst + 0x30, (const void*)block->m_apData[i], (s32)(count << 6));

            u8* tail = dst + 0x30 + (size << 4);
            *(u64*)(tail + 0x00) = 0x30000000ULL;
            *(u32*)(tail + 0x08) = 0;
            *(u32*)(tail + 0x0C) = block->m_nGifNLoop[i] | 0x14000000;
        }

        total += 1 + count * 4;
        mask <<= 1;
    }

    block->m_nField18 = 0;
    return (u64)total;
}
#else
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a92c0);
#endif

extern "C" u64 FUN_002a9538(u64 param_1, u8* param_2) {
    if (*(s32*)(param_2 + 0x18) != 0) {
        return FUN_002a92c0(param_1, param_2);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A9560);
