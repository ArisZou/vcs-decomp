#include "common.h"
#include "CTimeCycle.h"
#include "CCamera.h"
#include "CCutsceneMgr.h"
#include "CClock.h"
#include "CTimer.h"
#include "CWeather.h"

extern "C" {
    extern s16 OldWeatherType __asm__("D_004CD29E");
    extern s16 NewWeatherType __asm__("D_004CD2A0");
    extern f32 D_004EA580;
    extern f32 D_004EA584;
    extern f32 D_004EA588;
    extern f32 D_004EA58C;
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
    extern u8 ms_nGameClockSeconds __asm__("D_004CD2C4");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");
    extern CTimeCycle* gTimeCycle __asm__("D_00486838");
    extern f32 D_0048683C;
    extern f32 D_00486840;
    extern CVectorPad D_00711730;

    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    s32 FUN_002af678(void*);
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    void FUN_0038da70(CVectorPad*, f32*, f32*, f32*, f32*, f32*, f32*);
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Mul64(u64, s32) __asm__("FUN_00443bc8");

#ifdef NON_MATCHING
    f32 CTimeCycle_InterpolateU8(const CTimeCycle* self, const u8* from, const u8* to) __asm__("FUN_001ccd00");
    f32 CTimeCycle_InterpolateS16(const CTimeCycle* self, const s16* from, const s16* to) __asm__("FUN_001ccda0");
    f32 CTimeCycle_InterpolateF32(const CTimeCycle* self, const f32* from, const f32* to) __asm__("FUN_001cce48");
#else
    f32 FUN_001ccd00(void* self, u8* a, u8* b);
    f32 FUN_001ccda0(void* self, s16* a, s16* b);
    f32 FUN_001cce48(void* self, f32* a, f32* b);
#endif
    void FUN_001ccec0(CTimeCycle* self);
    void CTimeCycle_Update(CTimeCycle* self) __asm__("FUN_001ccf20");
    void FUN_001ce6a0(CTimeCycle* self, s32 colour, s32 immediate);
    void CTimeCycle_StopExtraColour(CTimeCycle* self, s32 fade) __asm__("FUN_001ce6c8");
    u32 CTimeCycle_GetParticleColour(f32 mult1, f32 mult2, void* unused, s32 minAlpha, s32 maxAlpha) __asm__("FUN_001ce738");
#ifdef NON_MATCHING
    void CTimeCycle_ReleaseRadiosity(s32 bDelete, s32 count) __asm__("FUN_001ce880");
    void CTimeCycle_Shutdown(void) __asm__("FUN_001ce8c0");
#else
    void FUN_001ce880(s32 bDelete, s32 count);
    void FUN_001ce8c0(void);
#endif
}

#ifdef NON_MATCHING
static inline f32 CTimeCycle_Interpolate(const CTimeCycle* self, const u8* a, const u8* b) { return CTimeCycle_InterpolateU8(self, a, b); }
static inline f32 CTimeCycle_Interpolate(const CTimeCycle* self, const s16* a, const s16* b) { return CTimeCycle_InterpolateS16(self, a, b); }
static inline f32 CTimeCycle_Interpolate(const CTimeCycle* self, const f32* a, const f32* b) { return CTimeCycle_InterpolateF32(self, a, b); }
#endif

static inline f32 RsqrtF(f32 x) {
    f32 r;
    __asm__("rsqrt.s\t%0,%1,%2" : "=f"(r) : "f"(1.0f), "f"(x));
    return r;
}

static inline f32 SqrtF(f32 x) {
    f32 r;
    __asm__("sqrt.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

#ifdef NON_MATCHING
f32 CTimeCycle_InterpolateU8(const CTimeCycle* self, const u8* from, const u8* to) {
    return D_004EA580 * (f32)from[OldWeatherType] +
           D_004EA588 * (f32)to[OldWeatherType] +
           D_004EA584 * (f32)from[NewWeatherType] +
           D_004EA58C * (f32)to[NewWeatherType];
}

f32 CTimeCycle_InterpolateS16(const CTimeCycle* self, const s16* from, const s16* to) {
    return D_004EA580 * (f32)from[OldWeatherType] +
           D_004EA588 * (f32)to[OldWeatherType] +
           D_004EA584 * (f32)from[NewWeatherType] +
           D_004EA58C * (f32)to[NewWeatherType];
}

f32 CTimeCycle_InterpolateF32(const CTimeCycle* self, const f32* from, const f32* to) {
    return D_004EA580 * from[OldWeatherType] +
           D_004EA588 * to[OldWeatherType] +
           D_004EA584 * from[NewWeatherType] +
           D_004EA58C * to[NewWeatherType];
}

#else
f32 FUN_001ccd00(void* self, u8* a, u8* b) {
    return D_004EA580 * (f32)a[OldWeatherType] +
           D_004EA588 * (f32)b[OldWeatherType] +
           D_004EA584 * (f32)a[NewWeatherType] +
           D_004EA58C * (f32)b[NewWeatherType];
}

f32 FUN_001ccda0(void* self, s16* a, s16* b) {
    return D_004EA580 * (f32)a[OldWeatherType] +
           D_004EA588 * (f32)b[OldWeatherType] +
           D_004EA584 * (f32)a[NewWeatherType] +
           D_004EA58C * (f32)b[NewWeatherType];
}

f32 FUN_001cce48(void* self, f32* a, f32* b) {
    return D_004EA580 * a[OldWeatherType] +
           D_004EA588 * b[OldWeatherType] +
           D_004EA584 * a[NewWeatherType] +
           D_004EA58C * b[NewWeatherType];
}

#endif

#ifdef NON_MATCHING
void FUN_001ccec0(CTimeCycle* self) {
    if ((self->m_fExtraColourInter != 0.0f && self->m_fExtraColourInter != 1.0f) ||
        (m_FrameCounter & 0xF) == 0) {
        CTimeCycle_Update(self);
    }
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CTimeCycle_Update(CTimeCycle* self) {
    u32 hour1 = CClock::GetHours();
    u32 hour2 = (hour1 + 1) % 24;
    f32 timeInterp = ((f32)ms_nGameClockMinutes + (f32)ms_nGameClockSeconds * (1.0f / 60.0f)) * (1.0f / 60.0f);
    f32 weatherInterp = CWeather::InterpolationValue;

    D_004EA58C = timeInterp * weatherInterp;
    D_004EA588 = timeInterp * (1.0f - weatherInterp);
    D_004EA584 = (1.0f - timeInterp) * weatherInterp;
    D_004EA580 = (1.0f - timeInterp) * (1.0f - weatherInterp);

    self->m_nCurrentSkyTopRed = (s32)CTimeCycle_Interpolate(self, self->m_nSkyTopRed[hour1], self->m_nSkyTopRed[hour2]);
    self->m_nCurrentSkyTopGreen = (s32)CTimeCycle_Interpolate(self, self->m_nSkyTopGreen[hour1], self->m_nSkyTopGreen[hour2]);
    self->m_nCurrentSkyTopBlue = (s32)CTimeCycle_Interpolate(self, self->m_nSkyTopBlue[hour1], self->m_nSkyTopBlue[hour2]);
    self->m_nCurrentSkyBottomRed = (s32)CTimeCycle_Interpolate(self, self->m_nSkyBottomRed[hour1], self->m_nSkyBottomRed[hour2]);
    self->m_nCurrentSkyBottomGreen = (s32)CTimeCycle_Interpolate(self, self->m_nSkyBottomGreen[hour1], self->m_nSkyBottomGreen[hour2]);
    self->m_nCurrentSkyBottomBlue = (s32)CTimeCycle_Interpolate(self, self->m_nSkyBottomBlue[hour1], self->m_nSkyBottomBlue[hour2]);

    self->m_fCurrentAmbientRed = CTimeCycle_Interpolate(self, self->m_nAmbientRed[hour1], self->m_nAmbientRed[hour2]);
    self->m_fCurrentAmbientGreen = CTimeCycle_Interpolate(self, self->m_nAmbientGreen[hour1], self->m_nAmbientGreen[hour2]);
    self->m_fCurrentAmbientBlue = CTimeCycle_Interpolate(self, self->m_nAmbientBlue[hour1], self->m_nAmbientBlue[hour2]);
    self->m_fCurrentAmbientRed_Obj = CTimeCycle_Interpolate(self, self->m_nAmbientRed_Obj[hour1], self->m_nAmbientRed_Obj[hour2]);
    self->m_fCurrentAmbientGreen_Obj = CTimeCycle_Interpolate(self, self->m_nAmbientGreen_Obj[hour1], self->m_nAmbientGreen_Obj[hour2]);
    self->m_fCurrentAmbientBlue_Obj = CTimeCycle_Interpolate(self, self->m_nAmbientBlue_Obj[hour1], self->m_nAmbientBlue_Obj[hour2]);
    self->m_fCurrentAmbientRed_Bl = CTimeCycle_Interpolate(self, self->m_nAmbientRed_Bl[hour1], self->m_nAmbientRed_Bl[hour2]);
    self->m_fCurrentAmbientGreen_Bl = CTimeCycle_Interpolate(self, self->m_nAmbientGreen_Bl[hour1], self->m_nAmbientGreen_Bl[hour2]);
    self->m_fCurrentAmbientBlue_Bl = CTimeCycle_Interpolate(self, self->m_nAmbientBlue_Bl[hour1], self->m_nAmbientBlue_Bl[hour2]);
    self->m_fCurrentAmbientRed_Obj_Bl = CTimeCycle_Interpolate(self, self->m_nAmbientRed_Obj_Bl[hour1], self->m_nAmbientRed_Obj_Bl[hour2]);
    self->m_fCurrentAmbientGreen_Obj_Bl = CTimeCycle_Interpolate(self, self->m_nAmbientGreen_Obj_Bl[hour1], self->m_nAmbientGreen_Obj_Bl[hour2]);
    self->m_fCurrentAmbientBlue_Obj_Bl = CTimeCycle_Interpolate(self, self->m_nAmbientBlue_Obj_Bl[hour1], self->m_nAmbientBlue_Obj_Bl[hour2]);
    self->m_fCurrentDirectionalRed = CTimeCycle_Interpolate(self, self->m_nDirectionalRed[hour1], self->m_nDirectionalRed[hour2]);
    self->m_fCurrentDirectionalGreen = CTimeCycle_Interpolate(self, self->m_nDirectionalGreen[hour1], self->m_nDirectionalGreen[hour2]);
    self->m_fCurrentDirectionalBlue = CTimeCycle_Interpolate(self, self->m_nDirectionalBlue[hour1], self->m_nDirectionalBlue[hour2]);

    self->m_nCurrentSunCoreRed = (s32)CTimeCycle_Interpolate(self, self->m_nSunCoreRed[hour1], self->m_nSunCoreRed[hour2]);
    self->m_nCurrentSunCoreGreen = (s32)CTimeCycle_Interpolate(self, self->m_nSunCoreGreen[hour1], self->m_nSunCoreGreen[hour2]);
    self->m_nCurrentSunCoreBlue = (s32)CTimeCycle_Interpolate(self, self->m_nSunCoreBlue[hour1], self->m_nSunCoreBlue[hour2]);
    self->m_nCurrentSunCoronaRed = (s32)CTimeCycle_Interpolate(self, self->m_nSunCoronaRed[hour1], self->m_nSunCoronaRed[hour2]);
    self->m_nCurrentSunCoronaGreen = (s32)CTimeCycle_Interpolate(self, self->m_nSunCoronaGreen[hour1], self->m_nSunCoronaGreen[hour2]);
    self->m_nCurrentSunCoronaBlue = (s32)CTimeCycle_Interpolate(self, self->m_nSunCoronaBlue[hour1], self->m_nSunCoronaBlue[hour2]);

    self->m_fCurrentSunSize = CTimeCycle_Interpolate(self, self->m_fSunSize[hour1], self->m_fSunSize[hour2]) * 0.1f;
    self->m_fCurrentSpriteSize = CTimeCycle_Interpolate(self, self->m_fSpriteSize[hour1], self->m_fSpriteSize[hour2]) * 0.1f;
    self->m_fCurrentSpriteBrightness = CTimeCycle_Interpolate(self, self->m_fSpriteBrightness[hour1], self->m_fSpriteBrightness[hour2]) * 0.1f;

    self->m_nCurrentShadowStrength = (s16)(s32)CTimeCycle_Interpolate(self, self->m_nShadowStrength[hour1], self->m_nShadowStrength[hour2]);
    self->m_nCurrentLightShadowStrength = (s16)(s32)CTimeCycle_Interpolate(self, self->m_nLightShadowStrength[hour1], self->m_nLightShadowStrength[hour2]);
    self->m_nCurrentPoleShadowStrength = (s16)(s32)CTimeCycle_Interpolate(self, self->m_nPoleShadowStrength[hour1], self->m_nPoleShadowStrength[hour2]);

    self->m_fCurrentFogStart = CTimeCycle_Interpolate(self, self->m_fFogStart[hour1], self->m_fFogStart[hour2]);
    self->m_fCurrentFarClip = CTimeCycle_Interpolate(self, self->m_fFarClip[hour1], self->m_fFarClip[hour2]);

    self->m_fCurrentLightsOnGroundBrightness = CTimeCycle_Interpolate(self, self->m_fLightsOnGroundBrightness[hour1], self->m_fLightsOnGroundBrightness[hour2]) * 0.1f;

    self->m_nCurrentLowCloudsRed = (s32)CTimeCycle_Interpolate(self, self->m_nLowCloudsRed[hour1], self->m_nLowCloudsRed[hour2]);
    self->m_nCurrentLowCloudsGreen = (s32)CTimeCycle_Interpolate(self, self->m_nLowCloudsGreen[hour1], self->m_nLowCloudsGreen[hour2]);
    self->m_nCurrentLowCloudsBlue = (s32)CTimeCycle_Interpolate(self, self->m_nLowCloudsBlue[hour1], self->m_nLowCloudsBlue[hour2]);
    self->m_nCurrentFluffyCloudsTopRed = (s32)CTimeCycle_Interpolate(self, self->m_nFluffyCloudsTopRed[hour1], self->m_nFluffyCloudsTopRed[hour2]);
    self->m_nCurrentFluffyCloudsTopGreen = (s32)CTimeCycle_Interpolate(self, self->m_nFluffyCloudsTopGreen[hour1], self->m_nFluffyCloudsTopGreen[hour2]);
    self->m_nCurrentFluffyCloudsTopBlue = (s32)CTimeCycle_Interpolate(self, self->m_nFluffyCloudsTopBlue[hour1], self->m_nFluffyCloudsTopBlue[hour2]);
    self->m_nCurrentFluffyCloudsBottomRed = (s32)CTimeCycle_Interpolate(self, self->m_nFluffyCloudsBottomRed[hour1], self->m_nFluffyCloudsBottomRed[hour2]);
    self->m_nCurrentFluffyCloudsBottomGreen = (s32)CTimeCycle_Interpolate(self, self->m_nFluffyCloudsBottomGreen[hour1], self->m_nFluffyCloudsBottomGreen[hour2]);
    self->m_nCurrentFluffyCloudsBottomBlue = (s32)CTimeCycle_Interpolate(self, self->m_nFluffyCloudsBottomBlue[hour1], self->m_nFluffyCloudsBottomBlue[hour2]);

    self->m_fCurrentBlurRed = CTimeCycle_Interpolate(self, self->m_fBlurRed[hour1], self->m_fBlurRed[hour2]);
    self->m_fCurrentBlurGreen = CTimeCycle_Interpolate(self, self->m_fBlurGreen[hour1], self->m_fBlurGreen[hour2]);
    self->m_fCurrentBlurBlue = CTimeCycle_Interpolate(self, self->m_fBlurBlue[hour1], self->m_fBlurBlue[hour2]);
    self->m_fCurrentWaterRed = CTimeCycle_Interpolate(self, self->m_fWaterRed[hour1], self->m_fWaterRed[hour2]);
    self->m_fCurrentWaterGreen = CTimeCycle_Interpolate(self, self->m_fWaterGreen[hour1], self->m_fWaterGreen[hour2]);
    self->m_fCurrentWaterBlue = CTimeCycle_Interpolate(self, self->m_fWaterBlue[hour1], self->m_fWaterBlue[hour2]);
    self->m_fCurrentWaterAlpha = CTimeCycle_Interpolate(self, self->m_fWaterAlpha[hour1], self->m_fWaterAlpha[hour2]);

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (FUN_002af678(gpMenuPrefs) == 1) {
        self->m_nCurrentRadiosityIntensity = (s32)(D_0048683C * CTimeCycle_Interpolate(self, self->m_nRadiosityIntensity[hour1], self->m_nRadiosityIntensity[hour2]));
        self->m_nCurrentRadiosityLimit = (s32)(D_00486840 * CTimeCycle_Interpolate(self, self->m_nRadiosityLimit[hour1], self->m_nRadiosityLimit[hour2]));
    } else {
        self->m_nCurrentRadiosityIntensity = 0;
        self->m_nCurrentRadiosityLimit = 0;
    }

    self->m_fCurrentUnk3360 = CTimeCycle_Interpolate(self, self->m_fUnk2C80[hour1], self->m_fUnk2C80[hour2]);
    self->m_fCurrentUnk3364 = CTimeCycle_Interpolate(self, self->m_fUnk2F80[hour1], self->m_fUnk2F80[hour2]);

    if (self->m_nFogReduction != 0) {
        f32 minFog = (f32)self->m_nFogReduction * 10.15625f;
        if (self->m_fCurrentFogStart < minFog) {
            self->m_fCurrentFogStart = minFog;
        }
    }

    self->m_nCurrentStoredValue = (self->m_nCurrentStoredValue + 1) & 0xF;

    f32 minutes = (f32)(ms_nGameClockMinutes + CClock::GetHours() * 60) + (f32)ms_nGameClockSeconds * (1.0f / 60.0f);
    if (minutes >= 360.0f && minutes < 720.0f) {
        minutes = (1.0f - GameCos((minutes - 360.0f) * 0.25f * 0.017453294f)) * 360.0f + 360.0f;
    } else if (minutes >= 720.0f && minutes < 1080.0f) {
        minutes = GameSin((minutes - 720.0f) * 0.25f * 0.017453294f) * 360.0f + 720.0f;
    }

    s32 idx = self->m_nCurrentStoredValue;
    f32 angle = minutes * 0.0043633236f;
    self->m_vecDir[idx].x = GameSin(angle);
    self->m_vecDir[idx].y = 1.0f;
    self->m_vecDir[idx].z = 0.4f - GameCos(angle);

    CVectorPad* dir = &self->m_vecDir[self->m_nCurrentStoredValue];
    f32 lenSq = dir->x * dir->x + dir->y * dir->y + dir->z * dir->z;
    if (lenSq > 0.0f) {
        f32 invLen = 1.0f / SqrtF(lenSq);
        dir->x *= invLen;
        dir->y *= invLen;
        dir->z *= invLen;
    } else {
        dir->x = 1.0f;
    }

    if (self->m_bExtraColourOn != 0) {
        f32 v = self->m_fExtraColourInter + CTimer::GetTimeStep() * (1.0f / 120.0f);
        if (v > 1.0f) v = 1.0f;
        self->m_fExtraColourInter = v;
    } else {
        f32 v = self->m_fExtraColourInter - CTimer::GetTimeStep() * (1.0f / 120.0f);
        if (v < 0.0f) v = 0.0f;
        self->m_fExtraColourInter = v;
    }

    if (self->m_fExtraColourInter > 0.0f) {
        s32 extra = self->m_nExtraColour;
        f32 invInter = 1.0f - self->m_fExtraColourInter;
        if (self->m_nSkyTopRed[extra][6] != 0 || self->m_nSkyTopGreen[extra][6] != 0 || self->m_nSkyTopBlue[extra][6] != 0) {
            f32 inter = self->m_fExtraColourInter;
            self->m_nCurrentSkyTopRed = (s32)((f32)self->m_nCurrentSkyTopRed * invInter + (f32)self->m_nSkyTopRed[extra][6] * inter);
            self->m_nCurrentSkyTopGreen = (s32)((f32)self->m_nCurrentSkyTopGreen * invInter + (f32)self->m_nSkyTopGreen[extra][6] * inter);
            self->m_nCurrentSkyTopBlue = (s32)((f32)self->m_nCurrentSkyTopBlue * invInter + (f32)self->m_nSkyTopBlue[extra][6] * inter);
            self->m_nCurrentSkyBottomRed = (s32)((f32)self->m_nCurrentSkyBottomRed * invInter + (f32)self->m_nSkyBottomRed[extra][6] * inter);
            self->m_nCurrentSkyBottomGreen = (s32)((f32)self->m_nCurrentSkyBottomGreen * invInter + (f32)self->m_nSkyBottomGreen[extra][6] * inter);
            self->m_nCurrentSkyBottomBlue = (s32)((f32)self->m_nCurrentSkyBottomBlue * invInter + (f32)self->m_nSkyBottomBlue[extra][6] * inter);
            self->m_nCurrentSunCoreRed = (s32)((f32)self->m_nCurrentSunCoreRed * invInter + (f32)self->m_nSunCoreRed[extra][6] * inter);
            self->m_nCurrentSunCoreGreen = (s32)((f32)self->m_nCurrentSunCoreGreen * invInter + (f32)self->m_nSunCoreGreen[extra][6] * inter);
            self->m_nCurrentSunCoreBlue = (s32)((f32)self->m_nCurrentSunCoreBlue * invInter + (f32)self->m_nSunCoreBlue[extra][6] * inter);
            self->m_nCurrentSunCoronaRed = (s32)((f32)self->m_nCurrentSunCoronaRed * invInter + (f32)self->m_nSunCoronaRed[extra][6] * inter);
            self->m_nCurrentSunCoronaGreen = (s32)((f32)self->m_nCurrentSunCoronaGreen * invInter + (f32)self->m_nSunCoronaGreen[extra][6] * inter);
            self->m_nCurrentSunCoronaBlue = (s32)((f32)self->m_nCurrentSunCoronaBlue * invInter + (f32)self->m_nSunCoronaBlue[extra][6] * inter);
            self->m_fCurrentSunSize = self->m_fCurrentSunSize * invInter + (f32)self->m_fSunSize[extra][6] * inter * 0.1f;
            self->m_nCurrentLowCloudsRed = (s32)((f32)self->m_nCurrentLowCloudsRed * invInter + (f32)self->m_nLowCloudsRed[extra][6] * inter);
            self->m_nCurrentLowCloudsGreen = (s32)((f32)self->m_nCurrentLowCloudsGreen * invInter + (f32)self->m_nLowCloudsGreen[extra][6] * inter);
            self->m_nCurrentLowCloudsBlue = (s32)((f32)self->m_nCurrentLowCloudsBlue * invInter + (f32)self->m_nLowCloudsBlue[extra][6] * inter);
            self->m_nCurrentFluffyCloudsTopRed = (s32)((f32)self->m_nCurrentFluffyCloudsTopRed * invInter + (f32)self->m_nFluffyCloudsTopRed[extra][6] * inter);
            self->m_nCurrentFluffyCloudsTopGreen = (s32)((f32)self->m_nCurrentFluffyCloudsTopGreen * invInter + (f32)self->m_nFluffyCloudsTopGreen[extra][6] * inter);
            self->m_nCurrentFluffyCloudsTopBlue = (s32)((f32)self->m_nCurrentFluffyCloudsTopBlue * invInter + (f32)self->m_nFluffyCloudsTopBlue[extra][6] * inter);
            self->m_nCurrentFluffyCloudsBottomRed = (s32)((f32)self->m_nCurrentFluffyCloudsBottomRed * invInter + (f32)self->m_nFluffyCloudsBottomRed[extra][6] * inter);
            self->m_nCurrentFluffyCloudsBottomGreen = (s32)((f32)self->m_nCurrentFluffyCloudsBottomGreen * invInter + (f32)self->m_nFluffyCloudsBottomGreen[extra][6] * inter);
            self->m_nCurrentFluffyCloudsBottomBlue = (s32)((f32)self->m_nCurrentFluffyCloudsBottomBlue * invInter + (f32)self->m_nFluffyCloudsBottomBlue[extra][6] * inter);
            self->m_fCurrentWaterRed = self->m_fCurrentWaterRed * invInter + (f32)self->m_fWaterRed[extra][6] * inter;
            self->m_fCurrentWaterGreen = self->m_fCurrentWaterGreen * invInter + (f32)self->m_fWaterGreen[extra][6] * inter;
            self->m_fCurrentWaterBlue = self->m_fCurrentWaterBlue * invInter + (f32)self->m_fWaterBlue[extra][6] * inter;
            self->m_fCurrentWaterAlpha = self->m_fCurrentWaterAlpha * invInter + (f32)self->m_fWaterAlpha[extra][6] * inter;
        }
        f32 inter = self->m_fExtraColourInter;
        self->m_fCurrentAmbientRed = self->m_fCurrentAmbientRed * invInter + (f32)self->m_nAmbientRed[extra][6] * inter;
        self->m_fCurrentAmbientGreen = self->m_fCurrentAmbientGreen * invInter + (f32)self->m_nAmbientGreen[extra][6] * inter;
        self->m_fCurrentAmbientBlue = self->m_fCurrentAmbientBlue * invInter + (f32)self->m_nAmbientBlue[extra][6] * inter;
        self->m_fCurrentAmbientRed_Obj = self->m_fCurrentAmbientRed_Obj * invInter + (f32)self->m_nAmbientRed_Obj[extra][6] * inter;
        self->m_fCurrentAmbientGreen_Obj = self->m_fCurrentAmbientGreen_Obj * invInter + (f32)self->m_nAmbientGreen_Obj[extra][6] * inter;
        self->m_fCurrentAmbientBlue_Obj = self->m_fCurrentAmbientBlue_Obj * invInter + (f32)self->m_nAmbientBlue_Obj[extra][6] * inter;
        self->m_fCurrentAmbientRed_Bl = self->m_fCurrentAmbientRed_Bl * invInter + (f32)self->m_nAmbientRed_Bl[extra][6] * inter;
        self->m_fCurrentAmbientGreen_Bl = self->m_fCurrentAmbientGreen_Bl * invInter + (f32)self->m_nAmbientGreen_Bl[extra][6] * inter;
        self->m_fCurrentAmbientBlue_Bl = self->m_fCurrentAmbientBlue_Bl * invInter + (f32)self->m_nAmbientBlue_Bl[extra][6] * inter;
        self->m_fCurrentAmbientRed_Obj_Bl = self->m_fCurrentAmbientRed_Obj_Bl * invInter + (f32)self->m_nAmbientRed_Obj_Bl[extra][6] * inter;
        self->m_fCurrentAmbientGreen_Obj_Bl = self->m_fCurrentAmbientGreen_Obj_Bl * invInter + (f32)self->m_nAmbientGreen_Obj_Bl[extra][6] * inter;
        self->m_fCurrentAmbientBlue_Obj_Bl = self->m_fCurrentAmbientBlue_Obj_Bl * invInter + (f32)self->m_nAmbientBlue_Obj_Bl[extra][6] * inter;
        self->m_fCurrentDirectionalRed = self->m_fCurrentDirectionalRed * invInter + (f32)self->m_nDirectionalRed[extra][6] * inter;
        self->m_fCurrentDirectionalGreen = self->m_fCurrentDirectionalGreen * invInter + (f32)self->m_nDirectionalGreen[extra][6] * inter;
        self->m_fCurrentDirectionalBlue = self->m_fCurrentDirectionalBlue * invInter + (f32)self->m_nDirectionalBlue[extra][6] * inter;
        self->m_fCurrentSpriteSize = self->m_fCurrentSpriteSize * invInter + (f32)self->m_fSpriteSize[extra][6] * (inter * 0.1f);
        self->m_fCurrentSpriteBrightness = self->m_fCurrentSpriteBrightness * invInter + (f32)self->m_fSpriteBrightness[extra][6] * (inter * 0.1f);
        self->m_nCurrentShadowStrength = (s16)(s32)((f32)self->m_nCurrentShadowStrength * invInter + (f32)self->m_nShadowStrength[extra][6] * inter);
        self->m_nCurrentLightShadowStrength = (s16)(s32)((f32)self->m_nCurrentLightShadowStrength * invInter + (f32)self->m_nLightShadowStrength[extra][6] * inter);
        self->m_nCurrentPoleShadowStrength = (s16)(s32)((f32)self->m_nCurrentPoleShadowStrength * invInter + (f32)self->m_nPoleShadowStrength[extra][6] * inter);
        self->m_fCurrentFogStart = self->m_fCurrentFogStart * invInter + (f32)self->m_fFogStart[extra][6] * inter;
        self->m_fCurrentFarClip = self->m_fCurrentFarClip * invInter + (f32)self->m_fFarClip[extra][6] * inter;
        self->m_nCurrentRadiosityIntensity = (s32)((f32)self->m_nCurrentRadiosityIntensity * invInter + (f32)self->m_nRadiosityIntensity[extra][6] * inter);
        self->m_nCurrentRadiosityLimit = (s32)((f32)self->m_nCurrentRadiosityLimit * invInter + (f32)self->m_nRadiosityLimit[extra][6] * inter);
        self->m_fCurrentLightsOnGroundBrightness = self->m_fCurrentLightsOnGroundBrightness * invInter + (f32)self->m_fLightsOnGroundBrightness[extra][6] * (inter * 0.1f);
        self->m_fCurrentBlurRed = self->m_fCurrentBlurRed * invInter + (f32)self->m_fBlurRed[extra][6] * inter;
        self->m_fCurrentBlurGreen = self->m_fCurrentBlurGreen * invInter + (f32)self->m_fBlurGreen[extra][6] * inter;
        self->m_fCurrentBlurBlue = self->m_fCurrentBlurBlue * invInter + (f32)self->m_fBlurBlue[extra][6] * inter;
    }

    CMBlur& blur = TheCamera.m_Blur;
    if (blur.m_BlurType == 0 || blur.m_BlurType == 2) {
        blur.m_BlurRed = 255 - (s32)self->m_fCurrentBlurRed;
        blur.m_BlurGreen = 255 - (s32)self->m_fCurrentBlurGreen;
        blur.m_BlurBlue = 255 - (s32)self->m_fCurrentBlurBlue;
    }

    self->m_fCurrentAmbientRed *= (1.0f / 255.0f);
    self->m_fCurrentAmbientGreen *= (1.0f / 255.0f);
    self->m_fCurrentAmbientBlue *= (1.0f / 255.0f);
    self->m_fCurrentAmbientRed_Obj *= (1.0f / 255.0f);
    self->m_fCurrentDirectionalBlue *= (1.0f / 255.0f);
    self->m_fCurrentAmbientGreen_Obj *= (1.0f / 255.0f);
    self->m_fCurrentAmbientBlue_Obj *= (1.0f / 255.0f);
    self->m_fCurrentAmbientRed_Bl *= (1.0f / 255.0f);
    self->m_fCurrentAmbientGreen_Bl *= (1.0f / 255.0f);
    self->m_fCurrentAmbientBlue_Bl *= (1.0f / 255.0f);
    self->m_fCurrentAmbientRed_Obj_Bl *= (1.0f / 255.0f);
    self->m_fCurrentAmbientGreen_Obj_Bl *= (1.0f / 255.0f);
    self->m_fCurrentAmbientBlue_Obj_Bl *= (1.0f / 255.0f);
    self->m_fCurrentDirectionalRed *= (1.0f / 255.0f);
    self->m_fCurrentDirectionalGreen *= (1.0f / 255.0f);

    self->m_nCurrentBelowHorizonGreyRed = (self->m_nCurrentSkyTopRed + self->m_nCurrentSkyBottomRed * 2) / 3;
    self->m_nCurrentBelowHorizonGreyGreen = (self->m_nCurrentSkyTopGreen + self->m_nCurrentSkyBottomGreen * 2) / 3;
    self->m_nCurrentBelowHorizonGreyBlue = (self->m_nCurrentSkyTopBlue + self->m_nCurrentSkyBottomBlue * 2) / 3;

    CVectorPad curDir = self->m_vecDir[self->m_nCurrentStoredValue];
    s32 curIdx = self->m_nCurrentStoredValue;
    FUN_0038da70(&curDir,
                 &self->m_fSunCoreX[curIdx],
                 &self->m_fSunCoreY[curIdx],
                 &self->m_fSunCoronaX[curIdx],
                 &self->m_fSunCoronaY[curIdx],
                 &self->m_fSunDistance[curIdx],
                 &self->m_fSunBlocked[curIdx]);

    if (TheCamera.m_matrix.up.z < -0.9f) {
        self->m_nFogReduction++;
        if (self->m_nFogReduction > 64) {
            self->m_nFogReduction = 64;
        }
    } else if (CWeather::bScriptsForceRain != 0) {
        self->m_nFogReduction--;
        if (self->m_nFogReduction < 0) {
            self->m_nFogReduction = 0;
        }
    } else if (CCullZones_PlayerNoRain() != 0 || CCullZones_CamNoRain() != 0) {
        self->m_nFogReduction++;
        if (self->m_nFogReduction > 64) {
            self->m_nFogReduction = 64;
        }
    } else {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (gGameState->m_bRunning != 0) {
            self->m_nFogReduction++;
            if (self->m_nFogReduction > 64) {
                self->m_nFogReduction = 64;
            }
        } else {
            self->m_nFogReduction--;
            if (self->m_nFogReduction < 0) {
                self->m_nFogReduction = 0;
            }
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ccec0);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ccf20);
#endif

void FUN_001ce6a0(CTimeCycle* self, s32 colour, s32 immediate) {
    self->m_nExtraColour = colour;
    self->m_bExtraColourOn = 1;
    if (immediate != 0) {
        self->m_fExtraColourInter = 0.0f;
    } else {
        self->m_fExtraColourInter = 1.0f;
    }
}

#ifdef NON_MATCHING
void CTimeCycle_StopExtraColour(CTimeCycle* self, s32 fade) {
    self->m_bExtraColourOn = 0;
    if (fade == 0) {
        self->m_fExtraColourInter = 0.0f;
    }
    CVectorPad dir;
    dir.x = 0.7f;
    dir.y = 0.7f;
    dir.z = 1.0f;
    f32 invLen = RsqrtF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    D_00711730.x = dir.x * invLen;
    D_00711730.y = dir.y * invLen;
    D_00711730.z = dir.z * invLen;
    D_00711730.pad = dir.pad;
}

u32 CTimeCycle_GetParticleColour(f32 mult1, f32 mult2, void* unused, s32 minAlpha, s32 maxAlpha) {
    CTimeCycle* tc = gTimeCycle;
    s32 r = (s32)((tc->m_fCurrentAmbientRed_Obj + tc->m_fCurrentDirectionalRed * mult2) * 255.0f * mult1);
    s32 g = (s32)((tc->m_fCurrentAmbientGreen_Obj + tc->m_fCurrentDirectionalGreen * mult2) * 255.0f * mult1);
    s32 b = (s32)((tc->m_fCurrentAmbientBlue_Obj + tc->m_fCurrentDirectionalBlue * mult2) * 255.0f * mult1);

    if (r < 0) r = 0;
    else if (r > 255) r = 255;

    if (g < 0) g = 0;
    else if (g > 255) g = 255;

    if (b < 0) b = 0;
    else if (b > 255) b = 255;

    return (r & 0xFF) | ((g & 0xFF) << 8) | ((b & 0xFF) << 16) |
           ((minAlpha + (s32)((Mul64(GetRandomNumber(), maxAlpha - minAlpha) << 1) >> 32)) << 24);
}
#else
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ce6c8);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ce738);
#endif

#ifdef NON_MATCHING
void CTimeCycle_ReleaseRadiosity(s32 bDelete, s32 count) {
    if (count == 0xFFFF && bDelete != 0) {
        for (s32 i = 15; i != -1; i--) {
        }
    }
}

void CTimeCycle_Shutdown(void) {
    CTimeCycle_ReleaseRadiosity(1, 0xFFFF);
}
#else
void FUN_001ce880(s32 bDelete, s32 count) {
    if (count == 0xFFFF && bDelete != 0) {
        for (s32 i = 15; i != -1; i--) {
        }
    }
}

void FUN_001ce8c0(void) {
    FUN_001ce880(1, 0xFFFF);
}
#endif
