#include "common.h"
#include "CCamera.h"
#include "CEntity.h"
#include "CAutomobile.h"
#include "CPed.h"
#include "CPlayerInfo.h"
#include "CCutsceneMgr.h"
#include "CWorld.h"
#include "General.h"
#include "CTimeCycle.h"
#include "CHud.h"

static inline f32 CamSqrtf(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 CamFabsf(f32 x) {
    f32 res;
    __asm__("abs.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline void NormaliseVec(CVectorPad& v) {
    f32 len2 = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len2 <= 0.0f) {
        v.x = 1.0f;
    } else {
        f32 inv = 1.0f / CamSqrtf(len2);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline CVectorPad CrossProductVec(const CVectorPad& a, const CVectorPad& b) {
    return CVectorPad(
        a.y * b.z - a.z * b.y,
        -a.x * b.z + a.z * b.x,
        a.x * b.y - a.y * b.x
    );
}

static inline void CopyVec4(CVectorPad& dst, const CVectorPad& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.pad = src.pad;
}

static inline bool IsNonZeroVec(const CVectorPad& v) {
    return v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
}

extern "C" {

extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern f32 D_004CD12C;
extern f32 D_004CD130;
extern f32 D_00481CDC;
extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
extern CTimeCycle* gTimeCycle __asm__("D_00486838");
extern f32 CDraw_ms_fFOV __asm__("D_00487484");
extern f32 CDraw_ms_fAspectRatio __asm__("D_00487488");
extern u8 D_0048748F;
extern f32 D_004887F8;
extern f32 D_00488F6C;
extern u32 D_00488F78;
extern f32 D_00488F90;
extern s32 CMenuManager_m_bWantToRestart __asm__("D_0048A654");
extern CHud* TheHud __asm__("D_0048F374");
extern CCutsceneMgr* gGameState __asm__("D_0048F820");
extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
extern void* Scene_camera __asm__("D_0051E490");
extern u8 gStreamingHeap[] __asm__("D_0051F420");
extern f32 CParticle_m_SinTable[] __asm__("D_0072D658");
extern f32 CParticle_m_CosTable[] __asm__("D_0072E658");

void RwCameraSetNearClipPlane(f32 nearClip, void* camera) __asm__("FUN_0018f3b0");
f32 RwCameraGetFarClipPlane(void* camera) __asm__("FUN_0018f3f8");
void* RwCameraGetFrame(void* camera) __asm__("FUN_0018f440");
f32 RwCameraGetNearClipPlane(void* camera) __asm__("FUN_0018f448");
void FUN_001abae0(void*);
void RwFrameUpdateObjects(RwFrame* frame) __asm__("FUN_001b4688");
void CTimeCycle_Update(void*) __asm__("FUN_001ccf20");
void FlushTaskStreamingAndQueue(void) __asm__("FUN_0021c270");
void LoadSplash(void*) __asm__("FUN_0021dbf0");
void* GetLevelSplashScreen(s32) __asm__("FUN_0021df78");
CVehicle* FUN_0024a2d0(void);
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
void SetFOV(f32 fov) __asm__("FUN_002653e0");
f32 CalcDistanceToWater(f32 x, f32 y) __asm__("FUN_002717f8");
void* GetPad(s32) __asm__("FUN_002852a8");
s32 GetLookBehindForPed(void*) __asm__("FUN_00285dd0");
void FUN_00292b48(void*);
void ProcessCam(CCam* cam) __asm__("FUN_00294540");
void HeapFree(void*, void*) __asm__("FUN_002bc9f8");
void FUN_002bcfc0(void*);
void CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
void RelocatePointers(void) __asm__("FUN_002e5900");
void CStreaming_RegisterPointer(void*, s32, s32) __asm__("FUN_002e5e88");
void CStreaming_UnregisterPointer(void*, s32) __asm__("FUN_002e5f50");
void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
void CTimer_Resume(void) __asm__("FUN_002f4cc0");
void SetRGBA(void*, u8, u8, u8, u8) __asm__("FUN_003287d8");
void MakeAngleLessThan180(f32* angle) __asm__("FUN_00371a68");
void SetPercentAlongCutScene(f32) __asm__("FUN_0037c5e0");
void CStreaming_RequestAtPos3c8a00(void*) __asm__("FUN_003cbe90");
void CSprite2d_DrawRect(void*, void*, s32) __asm__("FUN_003e0b10");
s32 CamStairsForPlayer(void) __asm__("FUN_0040d3f0");
f32 GameCos(f32 angle) __asm__("FUN_0044a0e0");
f32 GameSin(f32 angle) __asm__("FUN_0044a2d0");
f32 Tan(f32) __asm__("FUN_0044a3c0");
f32 Asin(f32) __asm__("FUN_0044a548");
f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
void CHud_Alloc(void) __asm__("FUN_00470cf8");
void CGameState_Alloc(void) __asm__("FUN_00472cf8");

extern u32 CGame_currLevel __asm__("D_004CD118");
extern u32 D_00486DE4;

void CCamera_Process(u8* cam) __asm__("FUN_00378dd8");
void CamShakeNoPos(CCamera* cam, f32 strength) __asm__("FUN_00376988");
s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
void FindPlayerCoors(CVectorPad* outPos) __asm__("FUN_0024a150");
CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
void FUN_0037c478(f32 val, CCamera* cam);
s32 FUN_00383028(CCam* subCam, s32 flag);
s32 CheckObbeCam21(CCam* subCam, s32 flag) __asm__("FUN_00383ca8");
s32 CheckObbeCam22(CCam* subCam, s32 flag) __asm__("FUN_003846c8");
s32 CheckObbeCam26(CCam* subCam, s32 flag) __asm__("FUN_00385b10");
s32 CheckObbeCam27(CCam* subCam, s32 flag) __asm__("FUN_003861d8");
s32 CheckObbeCam28(CCam* subCam, s32 flag) __asm__("FUN_003868c0");
s32 CEntity_GetIsOnScreen(CEntity* ent) __asm__("FUN_003c4318");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min.s/max.s & scheduling diff only)
void CamShakeNoPos(CCamera* cam, f32 strength) {
    f32 curForce = cam->m_fCamShakeForce -
                   (f32)(m_snTimeInMilliseconds - cam->m_uiCamShakeStart) * 0.001f;
    curForce = (2.0f < curForce) ? 2.0f : curForce;
    curForce = (0.0f > curForce) ? 0.0f : curForce;
    if (curForce < strength) {
        cam->m_fCamShakeForce = strength;
        cam->m_uiCamShakeStart = m_snTimeInMilliseconds;
    }
}

} // extern "C"

void CCamera::CamShake(f32 strength, f32 x, f32 y, f32 z) {
    const CCam& cam = Cams[ActiveCam];
    f32 dx = cam.Source.x - x;
    f32 dy = cam.Source.y - y;
    f32 dz = cam.Source.z - z;
    f32 dist2d = CamSqrtf(dx * dx + dy * dy);
    f32 dist = CamSqrtf(dist2d * dist2d + dz * dz);
    if (dist > 100.0f) {
        dist = 100.0f;
    }
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    f32 scale = 1.0f - dist * 0.01f;
    strength *= scale;
    f32 curForce = (m_fCamShakeForce -
                    (f32)(m_snTimeInMilliseconds - m_uiCamShakeStart) * 0.001f) * scale;
    curForce = (2.0f < curForce) ? 2.0f : curForce;
    curForce = (0.0f > curForce) ? 0.0f : curForce;
    if (curForce < strength) {
        m_fCamShakeForce = strength;
        m_uiCamShakeStart = m_snTimeInMilliseconds;
    }
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376988);
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376a28);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CCamera::ClearPlayerWeaponMode(void) {
    if (CWeapon_bPhotographHasBeenTaken != 1) {
        if (m_Blur.m_BlurType == 1) {
            m_Blur.m_BlurType = 0;
        }
        s16 mode = m_PlayerWeaponMode_Mode;
        if (mode == CCam::MODE_SNIPER || mode == CCam::MODE_ROCKETLAUNCHER ||
            mode == CCam::MODE_CAMERA || mode == 0x2F ||
            mode == CCam::MODE_M16_1STPERSON) {
            if (TheHud == NULL) {
                CHud_Alloc();
            }
            TheHud->m_nUnk2C24 = 0;
        }
        m_PlayerWeaponMode_Mode = CCam::MODE_NONE;
    }
}

void CCamera::DeleteCutSceneCamDataMemory(void) {
    if (m_arrPathArray[0] != NULL) {
        CStreaming_UnregisterPointer(&m_arrPathArray[0], 0);
        HeapFree(gStreamingHeap, (u8*)m_arrPathArray[0] - 0x20);
        m_arrPathArray[0] = NULL;
    }
}

void ResetObbeCameraFlag(void) __asm__("FUN_00376c90");
void ResetObbeCameraFlag(void) {
    D_00488F78 = 0;
}
extern "C" {
#else
void FUN_00376b98(u8* cam) {
    if (CWeapon_bPhotographHasBeenTaken != 1) {
        u8* sub = cam + 0xBD8;
        if (*(s32*)(sub + 0x2C) == 1) {
            *(s32*)(sub + 0x2C) = 0;
        }
        u16 mode = *(u16*)(cam + 0x7F0);
        if ((u16)(mode - 7) < 2 || (s16)mode == 0x2E || (s16)mode == 0x2F || (s16)mode == 0x22) {
            if (TheHud == NULL) {
                CHud_Alloc();
            }
            TheHud->m_nUnk2C24 = 0;
        }
        *(s16*)(cam + 0x7F0) = 0;
    }
}

void FUN_00376c40(u8* cam) {
    if (*(void**)(cam + 0xA90) != NULL) {
        CStreaming_UnregisterPointer(cam + 0xA90, 0);
        HeapFree(gStreamingHeap, *(u8**)(cam + 0xA90) - 0x20);
        *(void**)(cam + 0xA90) = NULL;
    }
}

void FUN_00376c90(void) {
    D_00488F78 = 0;
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CCamera::DrawBordersForWideScreen(void) {
    u8 rect[16];
    u8 col[16];
    const f32 width = 480.0f;
    const f32 height = 272.0f;
    const f32 borderHeight = m_fWideScreenReductionAmount * 1.36f;

    CRect_Init(0.0f, borderHeight, width, 0.0f, rect);
    SetRGBA(col, 0, 0, 0, 0xFF);
    CSprite2d_DrawRect(rect, col, 1);

    CRect_Init(0.0f, height, width, height - borderHeight, rect);
    SetRGBA(col + 4, 0, 0, 0, 0xFF);
    CSprite2d_DrawRect(rect, col + 4, 1);
}
extern "C" {
#else
void FUN_00376ca0(u8* cam) {
    u8 rect[16];
    u8 col[16];
    f32 w = 480.0f;
    CRect_Init(0.0f, *(f32*)(cam + 0x824) * 1.36f, w, 0.0f, rect);
    SetRGBA(col, 0, 0, 0, 0xFF);
    CSprite2d_DrawRect(rect, col, 1);
    CRect_Init(0.0f, 272.0f, w, 272.0f - *(f32*)(cam + 0x824) * 1.36f, rect);
    SetRGBA(col + 4, 0, 0, 0, 0xFF);
    CSprite2d_DrawRect(rect, col + 4, 1);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling nop diff only)
} // extern "C"
void CCamera::Fade(f32 timeout, s16 direction) {
    if (GetScreenFadeStatus() == 2 && direction != 0) {
        CTimer_Suspend();
        CCamera_Process(reinterpret_cast<u8*>(this));
        CStreaming_RequestAtPos3c8a00(&m_matrix.pos);
        LoadSplash(GetLevelSplashScreen(CGame_currLevel));
        FlushTaskStreamingAndQueue();
        FUN_002bcfc0(gStreamingHeap);
        RelocatePointers();
        gTimeCycle->m_fExtraColourInter =
            (gTimeCycle->m_bExtraColourOn == 0) ? 0.0f : 1.0f;
        CTimeCycle_Update(gTimeCycle);
        CTimer_Resume();
        D_00486DE4 = 0;
    }
    s32 oldFlags = m_bIgnoreFadingStuffForMusic;
    m_bFading = 1;
    m_bFadeActive = 1;
    m_iFadingDirection = direction;
    m_fTimeToFadeOut = timeout;
    if (oldFlags == 0) {
        m_bMusicFading = 1;
        m_iMusicFadingDirection = direction;
        m_fTimeToFadeMusic = timeout;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376d90);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CCamera::FinishCutscene(void) {
    SetPercentAlongCutScene(100.0f);
    m_bCutsceneFinished = 1;
    m_fPositionAlongSpline = 1.0f;
}
extern "C" {
#else
void FUN_00376e98(u8* cam) {
    SetPercentAlongCutScene(100.0f);
    *(s32*)(cam + 0x85C) = 1;
    *(f32*)(cam + 0x938) = 1.0f;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
} // extern "C"
s32 CCamera::Find3rdPersonCamTargetVector(f32 dist, const CVectorPad* pos,
                                         CVectorPad* source, CVectorPad* target) {
    void* pad = GetPad(0);
    if (GetLookBehindForPed(pad) == 0) {
        f32 aimX = m_f3rdPersonCHairMultX;
        f32 aimY = m_f3rdPersonCHairMultY;
        const CCam& cam = Cams[ActiveCam];
        f32 fovScale = CDraw_ms_fAspectRatio * 1.8f;
        f32 fov = cam.FOV;
        *source = cam.Source;
        *target = cam.Front;
        f32 pitchOffset = Tan((0.5f - aimY) * fov * 0.9f * 0.017453294f);
        target->x += pitchOffset * cam.Up.x;
        target->y += pitchOffset * cam.Up.y;
        target->z += pitchOffset * cam.Up.z;
        f32 yawOffset = Tan((aimX - 0.5f) * fovScale * fov * 0.5f * 0.017453294f);
        CVectorPad cross = CrossProductVec(cam.Front, cam.Up);
        target->x += yawOffset * cross.x;
        target->y += yawOffset * cross.y;
        target->z += yawOffset * cross.z;
        NormaliseVec(*target);
        f32 proj = (pos->x - source->x) * target->x +
                   (pos->y - source->y) * target->y +
                   (pos->z - source->z) * target->z;
        source->x += proj * target->x;
        source->y += proj * target->y;
        source->z += proj * target->z;
        target->x = source->x + dist * target->x;
        target->y = source->y + dist * target->y;
        target->z = source->z + dist * target->z;
        return 1;
    } else {
        *source = *pos;
        const CCam& cam = Cams[ActiveCam];
        const CVectorPad& forward = cam.CamTargetEntity->GetForward();
        target->x = source->x + dist * forward.x;
        target->y = source->y + dist * forward.y;
        target->z = source->z + dist * forward.z;
        return 0;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00376ed8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (min.s/max.s diff only)
} // extern "C"
f32 CCamera::Find3rdPersonQuickAimPitch() {
    const CCam& cam = Cams[ActiveCam];
    f32 aimY = m_f3rdPersonCHairMultY;
    f32 fov = cam.FOV;
    f32 frontZ = cam.Front.z;
    if (frontZ > 1.0f) frontZ = 1.0f;
    if (frontZ < -1.0f) frontZ = -1.0f;
    f32 pitch = Asin(frontZ);
    return -((0.5f - aimY) * fov * 0.9f * 0.017453294f + pitch);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377308);
#endif

#ifdef NON_MATCHING
} // extern "C"
u32 CCamera::GetCutSceneFinishTime() {
    if (Cams[ActiveCam].Mode == CCam::MODE_FLYBY) {
        return Cams[ActiveCam].m_uiFinishTime;
    }
    u8 other = (ActiveCam + 1) & 1;
    if (Cams[other].Mode == CCam::MODE_FLYBY) {
        return Cams[other].m_uiFinishTime;
    }
    return 0;
}

u8 CCamera::GetFading() {
    return m_bFadeActive;
}
extern "C" {
#else
s32 FUN_003773b0(u8* cam) {
    u8 active = *(u8*)(cam + 0x50);
    if (*(s16*)(cam + active * 0x270 + 0x70) == 0x11) {
        return *(s32*)(cam + active * 0x270 + 0x124);
    }
    u8 other = (active + 1) & 1;
    if (*(s16*)(cam + other * 0x270 + 0x70) == 0x11) {
        return *(s32*)(cam + other * 0x270 + 0x124);
    }
    return 0;
}

u8 FUN_00377400(u8* cam) {
    return *(u8*)(cam + 0xAF1);
}
#endif

INCLUDE_ASM("asm/nonmatchings/camera", func_00377408);

#ifdef NON_MATCHING
} // extern "C"
u8 CCamera::GetJustSwitched() {
    return m_bJust_Switched;
}
extern "C" {
#else
u8 FUN_00377410(u8* cam) {
    return *(u8*)(cam + 0x884);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling nop diff only)
} // extern "C"
u32 CCamera::GetScreenFadeStatus() {
    f32 alpha = m_fFLOATingFade;
    if (alpha == 0.0f) {
        return 0;
    }
    if (alpha == 255.0f) {
        return 2;
    }
    return 1;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377418);
#endif

#ifdef NON_MATCHING
} // extern "C"
CVectorPad* CCamera::GetGameCamPosition(void) {
    return &m_vecGameCamPos;
}

s32 CCamera::GetLookingLRBFirstPerson(void) {
    CCam& activeCam = Cams[ActiveCam];
    if (activeCam.Mode == CCam::MODE_1STPERSON && activeCam.DirectionWasLooking != 3) {
        return 1;
    }
    return 0;
}

s32 CCamera::GetLookDirection(void) {
    CCam& activeCam = Cams[ActiveCam];
    if (activeCam.Mode == CCam::MODE_CAM_ON_A_STRING ||
        activeCam.Mode == CCam::MODE_1STPERSON ||
        activeCam.Mode == CCam::MODE_BEHINDBOAT ||
        activeCam.Mode == CCam::MODE_FOLLOWPED) {
        if (activeCam.DirectionWasLooking != 3) {
            return activeCam.DirectionWasLooking;
        }
    }
    return 3;
}
extern "C" {
#else
u8* FUN_00377460(u8* cam) {
    return cam + 0xA50;
}

// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
s32 FUN_00377468(u8* cam) {
    u8* c = *(u8*)(cam + 0x50) * 0x270 + cam;
    if (*(s16*)(c + 0x70) == 0x10 && *(s32*)(c + 0xE4) != 3) {
        return 1;
    }
    return 0;
}

#define ACTIVE_CAM(cam) ((cam) + *(u8*)((cam) + 0x50) * 0x270)
s32 FUN_003774a8(u8* cam) {
    if (*(s16*)(ACTIVE_CAM(cam) + 0x70) == 0x12 ||
        *(s16*)(ACTIVE_CAM(cam) + 0x70) == 0x10 ||
        *(s16*)(ACTIVE_CAM(cam) + 0x70) == 0x16 ||
        *(s16*)(ACTIVE_CAM(cam) + 0x70) == 4) {
        s32 dir = *(s32*)(ACTIVE_CAM(cam) + 0xE4);
        if (dir != 3) {
            return dir;
        }
    }
    return 3;
}
#undef ACTIVE_CAM
#endif

#ifdef NON_MATCHING
} // extern "C"
s32 CCamera::GetLookingForwardFirstPerson(void) {
    if (Cams[ActiveCam].Mode == CCam::MODE_1STPERSON && Cams[ActiveCam].DirectionWasLooking == 3) {
        return 1;
    }
    return 0;
}
extern "C" {
#else
// Logic-verified against ee-gcc2.95.3 (trailing alignment nop before INCLUDE_ASM)
s32 FUN_00377520(u8* cam) {
    u8* c = *(u8*)(cam + 0x50) * 0x270 + cam;
    if (*(s16*)(c + 0x70) == 0x10 && *(s32*)(c + 0xE4) == 3) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table order & alignment nop diff only)
} // extern "C"
s32 CCamera::GetArrPosForVehicleType(s32 appearance, s32* index) {
    switch (appearance) {
        case VEHICLE_APPEARANCE_CAR:
            *index = 0;
            return 1;
        case VEHICLE_APPEARANCE_BIKE:
            *index = 1;
            return 1;
        case VEHICLE_APPEARANCE_HELI:
            *index = 2;
            return 1;
        case VEHICLE_APPEARANCE_BOAT:
            *index = 4;
            return 1;
        case VEHICLE_APPEARANCE_PLANE:
            *index = 3;
            return 1;
        default:
            return 0;
    }
}
extern "C" {
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377560);
#endif

#ifdef NON_MATCHING
} // extern "C"
f32 CCamera::GetPositionAlongSpline(void) {
    return m_fPositionAlongSpline;
}
extern "C" {
#else
f32 FUN_003775c8(u8* cam) {
    return *(f32*)(cam + 0x938);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
} // extern "C"
void CCamera::Init(void) {
    ZeroMemory(this, 0, sizeof(CCamera));
    m_arrPathArray[0] = NULL;
    m_pRwCamera = NULL;
    m_bPlayerWasOnBike = false;
    m_fPositionAlongSpline = 0.0f;
    m_bCameraJustRestored = false;
    m_bFreezePedZoomSwitch = false;
    Cams[0].Init();
    Cams[1].Init();
    Cams[2].Init();
    m_bEnable1rstPersonCamCntrlsScript = false;
    m_bAllow1rstPersonWeaponsCamera = false;
    m_bMoveCamToAvoidGeom = false;
    Cams[1].Mode = CCam::MODE_FOLLOWPED;
    Cams[0].m_fTargetCloseInDist = 0.23378f;
    Cams[0].m_fFollowPedZoomOffset1 = 0.06f;
    Cams[0].m_fFollowPedZoomOffset2 = -0.1f;
    Cams[0].m_fFollowPedZoomOffset3 = -0.07f;
    Cams[0].m_fMinRealGroundDist = 1.85f;
    Cams[0].Mode = CCam::MODE_FOLLOWPED;
    ClearPlayerWeaponMode();
    m_fFractionInterToStopMoving = 0.25f;
    m_fFractionInterToStopCatchUp = 0.75f;
    m_iModeObbeCamIsInForCar = 0x1E; // OBBE_INVALID
    m_fNearClipScript = 0.9f;
    PedZoomIndicator = 2.0f;
    m_bInATunnelAndABigVehicle = false;
    Cams[0].CamTargetEntity = NULL;
    Cams[1].CamTargetEntity = NULL;
    Cams[2].CamTargetEntity = NULL;
    Cams[0].m_fCamBufferedHeight = 0.0f;
    Cams[0].m_fCamBufferedHeightSpeed = 0.0f;
    Cams[1].m_fCamBufferedHeight = 0.0f;
    Cams[1].m_fCamBufferedHeightSpeed = 0.0f;
    Cams[0].m_bCamLookingAtVector = false;
    Cams[1].m_bCamLookingAtVector = false;
    Cams[2].m_bCamLookingAtVector = false;
    m_bScriptParametersSetForInterPol = false;
    m_uiCamShakeStart = 0;
    m_fCamShakeForce = 0.0f;
    m_bIgnoreFadingStuffForMusic = false;
    m_bWaitForInterpolToFinish = false;
    pToGarageWeAreIn = NULL;
    pToGarageWeAreInForHackAvoidFirstPerson = NULL;
    m_bPlayerIsInGarage = false;
    m_bJustCameOutOfGarage = false;
    m_bUseNearClipScript = false;
    m_vecDoingSpecialInterPolation = false;
    m_bAboveGroundTrainNodesLoaded = false;
    m_bBelowGroundTrainNodesLoaded = false;
    m_bMusicFadeFinished = false;
    m_WideScreenOn = false;
    m_bRestoreByJumpCut = false;
    CarZoomIndicator = 2.0f;
    CarZoomValueSmooth = 0.0f;
    m_fPedZoomValueSmooth = 0.0f;
    m_pTargetEntity = NULL;
    if (FUN_0024a2d0() == NULL) {
        m_pTargetEntity = gPlayers[PlayerInFocus].m_pPed;
    } else {
        m_pTargetEntity = FUN_0024a2d0();
    }
    m_bTargetIsEntity = false;
    m_fWideScreenReductionAmount = 0.0f;
    m_WideScreenOn = false;
    m_bWantsToSwitchWidescreenOff = false;
    m_fScreenReductionSpeed = 0.0f;
    m_PedOrientForBehindOrInFront = 0.0f;
    if (CMenuManager_m_bWantToRestart == 0) {
        m_bFading = false;
        m_bFadeActive = false;
        D_0048748F = 0;
        m_fMouseAccelHorzntl = 0.0025f;
        m_fMouseAccelVertical = 0.003f;
        m_fFLOATingFade = 0.0f;
        m_bMusicFading = false;
        m_fTimeToFadeMusic = 0.0f;
        m_fFLOATingFadeMusic = 0.0f;
    }
    if (CMenuManager_m_bWantToRestart == 1) {
        m_fTimeToFadeMusic = 0.0f;
    }
    m_iTypeOfSwitch = 1; // INTERPOLATION
    m_bStartingSpline = false;
    m_bUseScriptZoomValuePed = false;
    m_bUseScriptZoomValueCar = false;
    m_fPedZoomValueScript = 0.0f;
    m_fCarZoomValueScript = 0.0f;
    m_bUseSpecialFovTrain = false;
    m_bJust_Switched = false;
    m_bUseTransitionBeta = false;
    m_matrix.SetUnity();
    m_bTargetJustBeenOnTrain = false;
    m_bInitialNoNodeStaticsSet = false;
    m_uiTimeLastChange = 0;
    m_bIdleOn = false;
    m_bCamDirectlyInFront = false;
    m_bCamDirectlyBehind = false;
    m_bGarageFixedCamPositionSet = false;
    m_iModeToGoTo = CCam::MODE_FOLLOWPED;
    LODDistMultiplier = 1.0f;
    FUN_001abae0(&m_Blur);
    m_CameraAverageSpeed = 0.0f;
    m_bCullZoneChecksOn = false;
    m_bFailedCullZoneTestPreviously = false;
    m_iZoneCullFrameNumWereAt = 0;
    m_CameraSpeedSoFar = 0.0f;
    m_PreviousCameraPosition.x = 0.0f;
    m_PreviousCameraPosition.y = 0.0f;
    m_PreviousCameraPosition.z = 0.0f;
    m_PreviousCameraPosition.pad = 0.0f;
    m_bLookingAtPlayer = true;
    m_bJustInitalised = true;
    m_fFLOATingFade = 255.0f;
    m_iWorkOutSpeedThisNumFrames = 4;
    m_f3rdPersonCHairMultX = 0.53f;
    m_f3rdPersonCHairMultY = 0.47f;
    m_fAvoidTheGeometryProbsTimer = 0.0f;
    m_iNumFramesSoFar = 0;
    m_uiTransitionState = 0;
    m_uiTimeTransitionStart = 0;
    D_0048748F = 0xFF;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_003775d0);
#endif

#ifdef NON_MATCHING
} // extern "C"

static inline bool IsPlayerBoatWithoutSkimmer(const CCamera* cam) {
    CVehicle* veh = FUN_0024a2d0();
    if (veh == NULL) {
        return false;
    }
    if (veh->m_vehType == 1 || veh->m_vehType == 2) {
        CEntity* target = static_cast<CEntity*>(cam->m_pTargetEntity);
        if (target->m_nModelIndex != 0x116) { // MI_SKIMMER
            return true;
        }
    }
    return false;
}

static inline bool IsFixedModeLosClear(const CCamera* cam) {
    CVectorPad playerPos;
    FindPlayerCoors(&playerPos);
    return CWorld_GetIsLineOfSightClear(&playerPos, &cam->m_vecFixedModeSource, 1, 0, 0, 0, 0, 0) != 0;
}

static inline bool IsTargetLosClear(const CCamera* cam) {
    CEntity* target = static_cast<CEntity*>(cam->m_pTargetEntity);
    return CWorld::GetIsLineOfSightClear(&target->m_matrix.pos, &cam->Cams[cam->ActiveCam].Source,
                        1, 0, 0, 0, 0, 0) != 0;
}

static inline void GetPlayerOffsetFromFixedCam(const CCamera* cam, CVectorPad& diff) {
    CVectorPad playerPos;
    FindPlayerCoors(&playerPos);
    diff.x = playerPos.x - cam->m_vecFixedModeSource.x;
    diff.y = playerPos.y - cam->m_vecFixedModeSource.y;
    diff.z = playerPos.z - cam->m_vecFixedModeSource.z;
}

static inline bool IsPlayerMovingAwayFrom(const CVectorPad& diff) {
    CVectorPad* spd = FindPlayerSpeed();
    return (spd->x * diff.x + spd->y * diff.y + spd->z * diff.z) > 0.0f;
}

static inline bool CheckCamLosAndAway(const CCamera* cam, f32 maxDistSq) {
    if (!IsFixedModeLosClear(cam)) {
        return true;
    }
    CVectorPad diff;
    GetPlayerOffsetFromFixedCam(cam, diff);
    f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    if (distSq > maxDistSq && IsPlayerMovingAwayFrom(diff)) {
        return true;
    }
    return false;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only; covers FUN_00377938 + func_0037799C)
bool CCamera::IsItTimeForNewcam(s32 obbeMode, u32 startTime) {
    if (obbeMode < 0) {
        return true;
    }
    if ((u32)obbeMode >= 0x1E) { // OBBE_INVALID
        return false;
    }

    switch (obbeMode) {
    case 0: { // OBBE_WHEEL
        CVehicle* veh = FUN_0024a2d0();
        if (veh == NULL) {
            if (m_snTimeInMilliseconds > startTime + 8000) {
                return true;
            }
            FUN_0037c478(0.6f, this);
            return false;
        }
        CEntity* target = static_cast<CEntity*>(m_pTargetEntity);
        if ((veh->m_vehType == 1 || veh->m_vehType == 2) &&
            target->m_nModelIndex != 0x116) { // MI_SKIMMER
            return true;
        }
        if (veh->m_nModelIndex == 0xF6) { // MI_RHINO
            return true;
        }
        if (!IsTargetLosClear(this)) {
            return true;
        }
        if (m_snTimeInMilliseconds > startTime + 5000) {
            return true;
        }
        FUN_0037c478(0.6f, this);
        return false;
    }
    case 1: { // OBBE_1
        if (IsPlayerBoatWithoutSkimmer(this)) {
            return true;
        }
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 40.0f && IsPlayerMovingAwayFrom(diff)) {
            return true;
        }
        return dist < 2.5f;
    }
    case 2: { // OBBE_2
        if (IsPlayerBoatWithoutSkimmer(this)) {
            return true;
        }
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist < 2.0f) {
            f32 fov = dist * 0.5f;
            if (fov < 0.05f) {
                fov = 0.05f;
            }
            FUN_0037c478(fov, this);
        }
        if (dist > 29.0f && IsPlayerMovingAwayFrom(diff)) {
            return true;
        }
        return dist < 2.0f;
    }
    case 3: // OBBE_3
        return CheckCamLosAndAway(this, 48.0f);
    case 4: // OBBE_1STPERSON
        return m_snTimeInMilliseconds > startTime + 3000;
    case 5: // OBBE_5
        return CheckCamLosAndAway(this, 38.0f);
    case 6: // OBBE_ONSTRING
        return m_snTimeInMilliseconds > startTime + 3000;
    case 7: // OBBE_COPCAR
        if (m_snTimeInMilliseconds <= startTime + 2000) {
            return false;
        }
        return !FUN_0024a2d0()->GetIsOnScreen();
    case 8: { // OBBE_COPCAR_WHEEL
        if (IsPlayerBoatWithoutSkimmer(this)) {
            return true;
        }
        if (!IsTargetLosClear(this)) {
            return true;
        }
        if (m_snTimeInMilliseconds > startTime + 1000) {
            return true;
        }
        FUN_0037c478(0.6f, this);
        return false;
    }
    case 9: // OBBE_9
        return CheckCamLosAndAway(this, 20.0f);
    case 10: // OBBE_10
        return CheckCamLosAndAway(this, 8.0f);
    case 11: // OBBE_11
        return CheckCamLosAndAway(this, 25.0f);
    case 12: // OBBE_12
        return CheckCamLosAndAway(this, 8.0f);
    case 13: // OBBE_13
        return m_snTimeInMilliseconds > startTime + 5000;
    case 14: { // OBBE_14
        if (FUN_0024a2d0() != NULL) {
            if (!IsTargetLosClear(this)) {
                return true;
            }
        }
        if (m_snTimeInMilliseconds > startTime + 8000) {
            return true;
        }
        FUN_0037c478(0.6f, this);
        return false;
    }
    case 15: { // OBBE_15
        if (FUN_0024a2d0() == NULL) {
            return false;
        }
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 44.0f && IsPlayerMovingAwayFrom(diff)) {
            return true;
        }
        return dist < 3.0f;
    }
    case 16: { // OBBE_16
        if (FUN_0024a2d0() == NULL) {
            return false;
        }
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 50.0f) {
            return true;
        }
        return dist < 3.0f;
    }
    case 17: { // OBBE_17
        if (FUN_0024a2d0() == NULL) {
            return false;
        }
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 50.0f && IsPlayerMovingAwayFrom(diff)) {
            return true;
        }
        return dist < 2.0f;
    }
    case 18: { // OBBE_18
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 57.0f) {
            return true;
        }
        return dist < 1.0f;
    }
    case 19: { // OBBE_19
        if (!IsFixedModeLosClear(this)) {
            return true;
        }
        CVectorPad diff;
        GetPlayerOffsetFromFixedCam(this, diff);
        f32 dist = CamSqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (dist > 36.0f) {
            return true;
        }
        return dist < 2.0f;
    }
    case 20:
        return FUN_00383028(&Cams[ActiveCam], 1) == 0;
    case 21:
        return CheckObbeCam21(&Cams[ActiveCam], 1) == 0;
    case 22:
        return CheckObbeCam22(&Cams[ActiveCam], 1) == 0;
    case 23:
    case 24:
    case 25:
        return false;
    case 26:
        return CheckObbeCam26(&Cams[ActiveCam], 1) == 0;
    case 27:
        return CheckObbeCam27(&Cams[ActiveCam], 1) == 0;
    case 28:
        return CheckObbeCam28(&Cams[ActiveCam], 1) == 0;
    case 29: // OBBE_ONSTRING_HELI
        return m_snTimeInMilliseconds > startTime + 5000;
    }
    return false;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00377938);

INCLUDE_ASM("asm/nonmatchings/camera", func_0037799C);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CCamera::LoadPathSplines(f32* data) {
    DeleteCutSceneCamDataMemory();
    m_arrPathArray[0] = data;
    m_bStartingSpline = 0;
    CStreaming_RegisterPointer(m_arrPathArray, 0, 1);
}
extern "C" {
#else
void FUN_00378d90(u8* cam, void* data) {
    FUN_00376c40(cam);
    *(void**)(cam + 0xA90) = data;
    *(u8*)(cam + 0x89C) = 0;
    CStreaming_RegisterPointer(cam + 0xA90, 0, 1);
}
#endif

#ifdef NON_MATCHING
static inline f32 GetATanOfXY(f32 x, f32 y) {
    f32 angle = CVectorAtan2(y, x);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

static inline f32 SmoothInter(f32 t) {
    return 0.5f - GameCos(t * 3.1415927f) * 0.5f;
}

static inline void ClampPlayerMinDist(CVectorPad& src, const CVectorPad& target) {
    f32 dx = src.x - target.x;
    f32 dy = src.y - target.y;
    if (CamSqrtf(dx * dx + dy * dy) < D_00488F90) {
        f32 beta = GetATanOfXY(dx, dy);
        src.x = target.x + D_00488F90 * GameCos(beta);
        src.y = target.y + D_00488F90 * GameSin(beta);
    }
}

static inline void OrthonormaliseBasis(s16 camMode, CVectorPad& camFront, CVectorPad& camUp, CVectorPad& camRight) {
    if (camMode == 1 || camMode == 0x25) {
        NormaliseVec(camFront);
        camRight = CVectorPad(-1.0f, 0.0f, 0.0f);
        camUp = CrossProductVec(camFront, camRight);
        NormaliseVec(camUp);
    } else {
        NormaliseVec(camFront);
        NormaliseVec(camUp);
        camRight = CrossProductVec(camFront, camUp);
        NormaliseVec(camRight);
        camUp = CrossProductVec(camRight, camFront);
        NormaliseVec(camUp);
    }
}

static inline CCutsceneMgr* GetCutsceneMgr(void) {
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    return gGameState;
}
} // extern "C"

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::Process(void) {
    f32 deltaBeta = 0.0f;
    f32 FOV = 0.0f;
    bool lookLRBVehicle = false;
    CVectorPad CamSource;
    CVectorPad CamFront;
    CVectorPad CamUp;
    CVectorPad CamRight;
    CVectorPad Target;

    m_bJust_Switched = 0;
    CopyVec4(m_RealPreviousCameraPosition, m_matrix.pos);

    if (m_bLookingAtPlayer == 1 || m_bTargetJustBeenOnTrain == 1 || WhoIsInControlOfTheCamera == 3) {
        UpdateTargetEntity();
    }
    if (m_pTargetEntity == NULL) {
        m_pTargetEntity = FindPlayerPed();
    }
    if (Cams[ActiveCam].CamTargetEntity == NULL) {
        Cams[ActiveCam].CamTargetEntity = static_cast<CEntity*>(m_pTargetEntity);
    }
    s32 otherCamInit = (ActiveCam + 1) & 1;
    if (Cams[otherCamInit].CamTargetEntity == NULL) {
        Cams[otherCamInit].CamTargetEntity = static_cast<CEntity*>(m_pTargetEntity);
    }

    CamControl();
    ProcessFade();
    if (m_bMusicFading != 0) {
        ProcessMusicFade();
    }
    if (m_WideScreenOn != 0) {
        ProcessWideScreenOn();
    }

    RwCameraSetNearClipPlane(0.1125f, Scene_camera);

    f32 oldBeta;
    if (Cams[ActiveCam].Front.x == 0.0f && Cams[ActiveCam].Front.y == 0.0f) {
        oldBeta = 0.0f;
    } else {
        oldBeta = GetATanOfXY(Cams[ActiveCam].Front.x, Cams[ActiveCam].Front.y);
    }

    ProcessCam(&Cams[ActiveCam]);
    Cams[ActiveCam].ProcessSpecialHeightRoutines();

    f32 newBeta;
    if (Cams[ActiveCam].Front.x == 0.0f && Cams[ActiveCam].Front.y == 0.0f) {
        newBeta = 0.0f;
    } else {
        newBeta = GetATanOfXY(Cams[ActiveCam].Front.x, Cams[ActiveCam].Front.y);
    }

    if (m_uiTransitionState != 0) {
        if (m_uiTimeTransitionStart + m_uiTransitionDuration < m_snTimeInMilliseconds) {
            m_uiTransitionState = 0;
            m_vecDoingSpecialInterPolation = 0;
            m_bWaitForInterpolToFinish = 0;
        }
    }

    if (m_bUseNearClipScript != 0) {
        RwCameraSetNearClipPlane(m_fNearClipScript, Scene_camera);
    }

    deltaBeta = CGeneral::LimitRadianAngle(newBeta - oldBeta);
    if (CamFabsf(deltaBeta) > 0.3f) {
        m_bJust_Switched = 1;
    }

    if (Cams[ActiveCam].DirectionWasLooking != 3 &&
        static_cast<CEntity*>(m_pTargetEntity)->IsVehicle()) {
        lookLRBVehicle = true;
    }

    if (m_uiTransitionState != 0 && !lookLRBVehicle) {
        u32 currentTime = m_snTimeInMilliseconds - m_uiTimeTransitionStart;
        if (currentTime >= m_uiTransitionDuration) {
            currentTime = m_uiTransitionDuration;
        }
        f32 fractionInter = (f32)currentTime / (f32)m_uiTransitionDuration;
        f32 fractionInterTarget = (f32)currentTime / (f32)m_uiTransitionDurationTargetCoors;
        if (fractionInterTarget < 0.0f) {
            fractionInterTarget = 0.0f;
        } else if (fractionInterTarget > 1.0f) {
            fractionInterTarget = 1.0f;
        }

        if (fractionInterTarget <= m_fFractionInterToStopMovingTarget) {
            f32 inter = (m_fFractionInterToStopMovingTarget == 0.0f)
                ? 0.0f
                : (m_fFractionInterToStopMovingTarget - fractionInterTarget) / m_fFractionInterToStopMovingTarget;
            inter = SmoothInter(inter);

            m_vecTargetWhenInterPol.x = m_cvecStartingTargetForInterPol.x + inter * m_cvecTargetSpeedAtStartInter.x;
            m_vecTargetWhenInterPol.y = m_cvecStartingTargetForInterPol.y + inter * m_cvecTargetSpeedAtStartInter.y;
            m_vecTargetWhenInterPol.z = m_cvecStartingTargetForInterPol.z + inter * m_cvecTargetSpeedAtStartInter.z;
            CopyVec4(Target, m_vecTargetWhenInterPol);
        } else if (fractionInterTarget > m_fFractionInterToStopMovingTarget) {
            f32 inter = (m_fFractionInterToStopCatchUp == 0.0f)
                ? 1.0f
                : (fractionInterTarget - m_fFractionInterToStopMovingTarget) / m_fFractionInterToStopCatchUpTarget;
            inter = SmoothInter(inter);

            Target.x = m_vecTargetWhenInterPol.x + inter * (Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.x - m_vecTargetWhenInterPol.x);
            Target.y = m_vecTargetWhenInterPol.y + inter * (Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.y - m_vecTargetWhenInterPol.y);
            Target.z = m_vecTargetWhenInterPol.z + inter * (Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.z - m_vecTargetWhenInterPol.z);
        }

        if (fractionInter <= m_fFractionInterToStopMoving) {
            f32 inter = (m_fFractionInterToStopMoving == 0.0f)
                ? 0.0f
                : (m_fFractionInterToStopMoving - fractionInter) / m_fFractionInterToStopMoving;
            inter = SmoothInter(inter);

            m_vecSourceWhenInterPol.x = m_cvecStartingSourceForInterPol.x + inter * m_cvecSourceSpeedAtStartInter.x;
            m_vecSourceWhenInterPol.y = m_cvecStartingSourceForInterPol.y + inter * m_cvecSourceSpeedAtStartInter.y;
            m_vecSourceWhenInterPol.z = m_cvecStartingSourceForInterPol.z + inter * m_cvecSourceSpeedAtStartInter.z;

            if (m_bLookingAtPlayer) {
                ClampPlayerMinDist(m_vecSourceWhenInterPol, Target);
            }

            m_vecUpWhenInterPol.x = m_cvecStartingUpForInterPol.x + inter * m_cvecUpSpeedAtStartInter.x;
            m_vecUpWhenInterPol.y = m_cvecStartingUpForInterPol.y + inter * m_cvecUpSpeedAtStartInter.y;
            m_vecUpWhenInterPol.z = m_cvecStartingUpForInterPol.z + inter * m_cvecUpSpeedAtStartInter.z;
            m_fFOVWhenInterPol = m_fStartingFOVForInterPol + inter * m_fFOVSpeedAtStartInter;

            CopyVec4(CamSource, m_vecSourceWhenInterPol);
            CamFront.x = Target.x - CamSource.x;
            CamFront.y = Target.y - CamSource.y;
            CamFront.z = Target.z - CamSource.z;
            StoreValuesDuringInterPol(CamSource, m_vecTargetWhenInterPol,
                                      m_vecUpWhenInterPol, m_fFOVWhenInterPol);
            NormaliseVec(CamFront);
            if (m_bLookingAtPlayer == 1) {
                CamUp = CVectorPad(0.0f, 0.0f, 1.0f);
            } else {
                CopyVec4(CamUp, m_vecUpWhenInterPol);
            }
            NormaliseVec(CamUp);

            OrthonormaliseBasis(Cams[ActiveCam].Mode, CamFront, CamUp, CamRight);
            FOV = m_fFOVWhenInterPol;
        } else if (fractionInter > m_fFractionInterToStopMoving && fractionInter <= 1.0f) {
            f32 inter = (m_fFractionInterToStopCatchUp == 0.0f)
                ? 1.0f
                : (fractionInter - m_fFractionInterToStopMoving) / m_fFractionInterToStopCatchUp;
            inter = SmoothInter(inter);

            if (IsNonZeroVec(m_vecSourceWhenInterPol)) {
                CamSource.x = m_vecSourceWhenInterPol.x + inter * (Cams[ActiveCam].Source.x - m_vecSourceWhenInterPol.x);
                CamSource.y = m_vecSourceWhenInterPol.y + inter * (Cams[ActiveCam].Source.y - m_vecSourceWhenInterPol.y);
                CamSource.z = m_vecSourceWhenInterPol.z + inter * (Cams[ActiveCam].Source.z - m_vecSourceWhenInterPol.z);
            } else {
                CopyVec4(CamSource, Cams[ActiveCam].Source);
            }

            if (m_bLookingAtPlayer) {
                ClampPlayerMinDist(CamSource, Target);
            }

            if (m_fFOVWhenInterPol != 0.0f) {
                FOV = m_fFOVWhenInterPol + inter * (Cams[ActiveCam].FOV - m_fFOVWhenInterPol);
            } else {
                FOV = Cams[ActiveCam].FOV;
            }

            if (IsNonZeroVec(m_vecUpWhenInterPol)) {
                CamUp.x = m_vecUpWhenInterPol.x + inter * (Cams[ActiveCam].Up.x - m_vecUpWhenInterPol.x);
                CamUp.y = m_vecUpWhenInterPol.y + inter * (Cams[ActiveCam].Up.y - m_vecUpWhenInterPol.y);
                CamUp.z = m_vecUpWhenInterPol.z + inter * (Cams[ActiveCam].Up.z - m_vecUpWhenInterPol.z);
            } else {
                CopyVec4(CamUp, Cams[ActiveCam].Up);
            }

            deltaBeta = Cams[ActiveCam].m_fTrueBeta - m_fBetaWhenInterPol;
            MakeAngleLessThan180(&deltaBeta);

            CamFront.x = Target.x - CamSource.x;
            CamFront.y = Target.y - CamSource.y;
            CamFront.z = Target.z - CamSource.z;
            StoreValuesDuringInterPol(CamSource, Target, CamUp, FOV);
            NormaliseVec(CamFront);
            if (m_bLookingAtPlayer == 1) {
                CamUp = CVectorPad(0.0f, 0.0f, 1.0f);
            }

            OrthonormaliseBasis(Cams[ActiveCam].Mode, CamFront, CamUp, CamRight);
            if (m_fFOVWhenInterPol != 0.0f) {
                FOV = m_fFOVWhenInterPol;
            } else {
                FOV = Cams[ActiveCam].FOV;
            }
        }

        f32 distX = CamSource.x - Target.x;
        f32 distY = CamSource.y - Target.y;
        f32 distZ = CamSource.z - Target.z;
        f32 distOnGround = CamSqrtf(distX * distX + distY * distY);
        f32 alpha = GetATanOfXY(distOnGround, distZ);
        f32 beta = GetATanOfXY(distX, distY);
        Cams[ActiveCam].KeepTrackOfTheSpeed(CamSource, Target, CamUp, alpha, beta, FOV);
    } else {
        CopyVec4(CamSource, Cams[ActiveCam].Source);
        CopyVec4(CamUp, Cams[ActiveCam].Up);
        if (m_bMoveCamToAvoidGeom) {
            CamSource.x += m_vecClearGeometryVec.x;
            CamSource.y += m_vecClearGeometryVec.y;
            CamSource.z += m_vecClearGeometryVec.z;
            CamFront.x = Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.x - CamSource.x;
            CamFront.y = Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.y - CamSource.y;
            CamFront.z = Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter.z - CamSource.z;
            NormaliseVec(CamFront);
            CVectorPad right = CrossProductVec(CamFront, CamUp);
            NormaliseVec(right);
            CamUp = CrossProductVec(right, CamFront);
            NormaliseVec(CamUp);
        } else {
            CopyVec4(CamFront, Cams[ActiveCam].Front);
            CopyVec4(CamUp, Cams[ActiveCam].Up);
        }
        FOV = Cams[ActiveCam].FOV;
    }

    if (m_uiTransitionState != 0 &&
        m_bLookingAtPlayer == 1 && !m_bLookingAtVector &&
        CamStairsForPlayer() == 0 && m_bPlayerIsInGarage == 0) {
        CEntity* entity = NULL;
        CColPoint colPoint;
        if (CWorld::ProcessLineOfSight(&static_cast<CEntity*>(m_pTargetEntity)->m_matrix.pos,
                                       &CamSource, &colPoint, &entity,
                                       1, 0, 0, 1, 0, 1, 1, 0, 0) != 0) {
            CopyVec4(CamSource, colPoint.m_vecPosition);
            RwCameraSetNearClipPlane(0.05f, Scene_camera);
        }
    }

    f32 drunkness = m_Blur.Drunkness;
    if (drunkness > 0.0f) {
        u32 tableIndex = (u32)(s32)(D_00488F6C * 2.8444445f) & 0x3FF;
        D_00488F6C += 5.0f;
        Cams[ActiveCam].FOV *= (drunkness + 1.0f);

        CamSource.x += -0.02f * drunkness * CParticle_m_CosTable[tableIndex];
        CamSource.z += -0.02f * drunkness * CParticle_m_SinTable[tableIndex];

        CamUp.x += 0.05f * drunkness * CParticle_m_CosTable[tableIndex];
        CamUp.y += 0.05f * drunkness * CParticle_m_SinTable[tableIndex];
        NormaliseVec(CamUp);

        CamFront.x += -0.1f * drunkness * CParticle_m_CosTable[tableIndex];
        CamFront.y += -0.1f * drunkness * CParticle_m_SinTable[tableIndex];
        NormaliseVec(CamFront);
    }

    CamRight = CrossProductVec(CamUp, CamFront);
    m_matrix.right.x = CamRight.x;
    m_matrix.right.y = CamRight.y;
    m_matrix.right.z = CamRight.z;
    m_matrix.up.x = CamFront.x;
    m_matrix.up.y = CamFront.y;
    m_matrix.up.z = CamFront.z;
    m_matrix.at.x = CamUp.x;
    m_matrix.at.y = CamUp.y;
    m_matrix.at.z = CamUp.z;
    m_matrix.pos.x = CamSource.x;
    m_matrix.pos.y = CamSource.y;
    m_matrix.pos.z = CamSource.z;

    f32 shakeStrength = m_fCamShakeForce - (f32)(m_snTimeInMilliseconds - m_uiCamShakeStart) * 0.00028f;
    if (shakeStrength > 2.0f) {
        shakeStrength = 2.0f;
    }
    if (shakeStrength < 0.0f) {
        shakeStrength = 0.0f;
    }
    u16 shakeRand = (u16)CGeneral::GetRandomNumber();
    f32 shakeOffset = shakeStrength * 0.1f;
    m_matrix.pos.x += (f32)((s32)(shakeRand & 0xF) - 7) * shakeOffset;
    m_matrix.pos.y += (f32)((s32)((shakeRand & 0xF0) >> 4) - 7) * shakeOffset;
    m_matrix.pos.z += (f32)((s32)((shakeRand & 0xF00) >> 8) - 7) * shakeOffset;

    if (shakeOffset > 0.0f && m_Blur.m_BlurType != 1) {
        m_Blur.m_BlurType = 0xB;
        s32 alpha = (s32)(shakeStrength * 255.0f) + 25;
        if (alpha > 150) {
            alpha = 150;
        }
        m_Blur.m_imotionBlurAddAlpha = alpha;
    } else if (m_Blur.m_BlurType == 0xB) {
        m_Blur.m_BlurType = 0;
        m_Blur.m_imotionBlurAddAlpha = -1;
    }

    ProcessHighSpeedEffects();
    CalculateDerivedValues();
    SetFOV(FOV + D_00481CDC);

    RwFrame* frame = static_cast<RwFrame*>(RwCameraGetFrame(m_pRwCamera));
    CMatrix& frameMatrix = frame->modelling;
    m_vecGameCamPos.x = m_matrix.pos.x;
    m_vecGameCamPos.y = m_matrix.pos.y;
    m_vecGameCamPos.z = m_matrix.pos.z;
    frameMatrix.pos.x = m_matrix.pos.x;
    frameMatrix.pos.y = m_matrix.pos.y;
    frameMatrix.pos.z = m_matrix.pos.z;
    frameMatrix.at.x = m_matrix.up.x;
    frameMatrix.at.y = m_matrix.up.y;
    frameMatrix.at.z = m_matrix.up.z;
    frameMatrix.up.x = m_matrix.at.x;
    frameMatrix.up.y = m_matrix.at.y;
    frameMatrix.up.z = m_matrix.at.z;
    frameMatrix.right.x = m_matrix.right.x;
    frameMatrix.right.y = m_matrix.right.y;
    frameMatrix.right.z = m_matrix.right.z;
    RwFrameUpdateObjects(frame);
    UpdateWaterHeight();

    if ((m_FrameCounter & 0xF) == 3) {
        DistanceToWater = CalcDistanceToWater(m_matrix.pos.x, m_matrix.pos.y);
    }

    if (!GetCutsceneMgr()->IsRunning() || GetCutsceneMgr()->UseLodMultiplier()) {
        LODDistMultiplier = 70.0f / CDraw_ms_fFOV;

        bool isHeliOrPlane = false;
        if (FindPlayerVehicle() != NULL) {
            tHandlingData* handling = static_cast<tHandlingData*>(FindPlayerVehicle()->m_pHandlingData);
            bool isHeli = (handling->m_nModelFlags & 0x2000000) != 0;
            tHandlingData* handlingForPlane =
                static_cast<tHandlingData*>(FindPlayerVehicle()->m_pHandlingData);
            bool isPlane = (handlingForPlane->m_nModelFlags & 0x4000000) != 0;
            isHeliOrPlane = isHeli || isPlane;
        }
        if ((m_matrix.pos.z > 55.0f && FindPlayerVehicle() != NULL && isHeliOrPlane) ||
            FindPlayerPed()->m_attachedTo != NULL) {
            f32 heightScale = (m_matrix.pos.z - 55.0f) * 0.016666668f;
            if (heightScale < 0.0f) {
                heightScale = 0.0f;
            }
            LODDistMultiplier *= (heightScale + 1.0f);

            f32 heightScale2 = (m_matrix.pos.z - 55.0f) * 0.016666668f;
            if (heightScale2 > 1.0f) {
                heightScale2 = 1.0f;
            }
            f32 newNear = (heightScale2 + 1.0f) * 0.1125f;
            if (RwCameraGetNearClipPlane(Scene_camera) >= 0.1125f) {
                RwCameraSetNearClipPlane(newNear, Scene_camera);
            }
        }
        if (LODDistMultiplier > 2.0f) {
            LODDistMultiplier = 2.0f;
        }
    } else {
        LODDistMultiplier = 1.0f;
    }

    D_004CD130 = RwCameraGetNearClipPlane(m_pRwCamera);
    D_004CD12C = RwCameraGetFarClipPlane(m_pRwCamera);
    GenerationDistMultiplier = LODDistMultiplier;
    LODDistMultiplier *= D_004887F8;

    if (m_bJustInitalised == 1 || m_bJust_Switched == 1) {
        m_PreviousCameraPosition.x = m_matrix.pos.x;
        m_PreviousCameraPosition.y = m_matrix.pos.y;
        m_PreviousCameraPosition.z = m_matrix.pos.z;
        m_bJustInitalised = 0;
    }
    f32 dx = m_matrix.pos.x - m_PreviousCameraPosition.x;
    f32 dy = m_matrix.pos.y - m_PreviousCameraPosition.y;
    f32 dz = m_matrix.pos.z - m_PreviousCameraPosition.z;
    m_CameraSpeedSoFar += CamSqrtf(dx * dx + dy * dy + dz * dz);
    m_iNumFramesSoFar++;
    if (m_iNumFramesSoFar == m_iWorkOutSpeedThisNumFrames) {
        m_CameraAverageSpeed = m_CameraSpeedSoFar / (f32)m_iNumFramesSoFar;
        m_CameraSpeedSoFar = 0.0f;
        m_iNumFramesSoFar = 0;
    }
    m_PreviousCameraPosition.x = m_matrix.pos.x;
    m_PreviousCameraPosition.y = m_matrix.pos.y;
    m_PreviousCameraPosition.z = m_matrix.pos.z;

    if (Cams[ActiveCam].DirectionWasLooking != 3 && Cams[ActiveCam].Mode != 0x25) {
        CopyVec4(Cams[ActiveCam].Source, Cams[ActiveCam].SourceBeforeLookBehind);
        Orientation += 3.1415927f;
    }

    if (m_uiTransitionState != 0) {
        s32 otherCam = (ActiveCam + 1) & 1;
        if (Cams[otherCam].CamTargetEntity != NULL &&
            m_pTargetEntity != NULL &&
            static_cast<CEntity*>(m_pTargetEntity)->IsPed() &&
            !Cams[otherCam].CamTargetEntity->IsVehicle() &&
            Cams[ActiveCam].Mode != 0x25 &&
            Cams[otherCam].DirectionWasLooking != 3) {
            CopyVec4(Cams[otherCam].Source, Cams[ActiveCam & 1].SourceBeforeLookBehind);
            Orientation += 3.1415927f;
        }
    }

    m_bMoveCamToAvoidGeom = 0;
    m_bCameraJustRestored = 0;
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera", FUN_00378dd8);
#endif

} // extern "C"
