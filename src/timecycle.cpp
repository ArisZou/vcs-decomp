#include "common.h"
#include "CVector.h"

struct CTimeCycle {
    CVectorPad m_vecDir[16];          // 0x0000
    f32 m_fSunCoreX[16];              // 0x0100
    f32 m_fSunCoreY[16];              // 0x0140
    f32 m_fSunCoronaX[16];            // 0x0180
    f32 m_fSunCoronaY[16];            // 0x01C0
    f32 m_fSunDistance[16];           // 0x0200
    f32 m_fSunBlocked[16];            // 0x0240
    u8 m_nAmbientRed[24][8];          // 0x0280
    u8 m_nAmbientGreen[24][8];        // 0x0340
    u8 m_nAmbientBlue[24][8];         // 0x0400
    u8 m_nAmbientRed_Obj[24][8];      // 0x04C0
    u8 m_nAmbientGreen_Obj[24][8];    // 0x0580
    u8 m_nAmbientBlue_Obj[24][8];     // 0x0640
    u8 m_nAmbientRed_Bl[24][8];       // 0x0700
    u8 m_nAmbientGreen_Bl[24][8];     // 0x07C0
    u8 m_nAmbientBlue_Bl[24][8];      // 0x0880
    u8 m_nAmbientRed_Obj_Bl[24][8];   // 0x0940
    u8 m_nAmbientGreen_Obj_Bl[24][8]; // 0x0A00
    u8 m_nAmbientBlue_Obj_Bl[24][8];  // 0x0AC0
    u8 m_nDirectionalRed[24][8];      // 0x0B80
    u8 m_nDirectionalGreen[24][8];    // 0x0C40
    u8 m_nDirectionalBlue[24][8];     // 0x0D00
    u8 m_nSkyTopRed[24][8];           // 0x0DC0
    u8 m_nSkyTopGreen[24][8];         // 0x0E80
    u8 m_nSkyTopBlue[24][8];          // 0x0F40
    u8 m_nSkyBottomRed[24][8];        // 0x1000
    u8 m_nSkyBottomGreen[24][8];      // 0x10C0
    u8 m_nSkyBottomBlue[24][8];       // 0x1180
    u8 m_nSunCoreRed[24][8];          // 0x1240
    u8 m_nSunCoreGreen[24][8];        // 0x1300
    u8 m_nSunCoreBlue[24][8];         // 0x13C0
    u8 m_nSunCoronaRed[24][8];        // 0x1480
    u8 m_nSunCoronaGreen[24][8];      // 0x1540
    u8 m_nSunCoronaBlue[24][8];       // 0x1600
    u8 m_fSunSize[24][8];             // 0x16C0
    u8 m_fSpriteSize[24][8];          // 0x1780
    u8 m_fSpriteBrightness[24][8];    // 0x1840
    u8 m_nShadowStrength[24][8];      // 0x1900
    u8 m_nLightShadowStrength[24][8]; // 0x19C0
    u8 m_nPoleShadowStrength[24][8];  // 0x1A80
    s16 m_fFogStart[24][8];           // 0x1B40
    s16 m_fFarClip[24][8];            // 0x1CC0
    u8 m_nRadiosityIntensity[24][8];  // 0x1E40
    u8 m_nRadiosityLimit[24][8];      // 0x1F00
    u8 m_fLightsOnGroundBrightness[24][8]; // 0x1FC0
    u8 m_nLowCloudsRed[24][8];        // 0x2080
    u8 m_nLowCloudsGreen[24][8];      // 0x2140
    u8 m_nLowCloudsBlue[24][8];       // 0x2200
    u8 m_nFluffyCloudsTopRed[24][8];  // 0x22C0
    u8 m_nFluffyCloudsTopGreen[24][8];// 0x2380
    u8 m_nFluffyCloudsTopBlue[24][8]; // 0x2440
    u8 m_nFluffyCloudsBottomRed[24][8];   // 0x2500
    u8 m_nFluffyCloudsBottomGreen[24][8]; // 0x25C0
    u8 m_nFluffyCloudsBottomBlue[24][8];  // 0x2680
    u8 m_fBlurRed[24][8];             // 0x2740
    u8 m_fBlurGreen[24][8];           // 0x2800
    u8 m_fBlurBlue[24][8];            // 0x28C0
    u8 m_fWaterRed[24][8];            // 0x2980
    u8 m_fWaterGreen[24][8];          // 0x2A40
    u8 m_fWaterBlue[24][8];           // 0x2B00
    u8 m_fWaterAlpha[24][8];          // 0x2BC0
    f32 m_fUnk2C80[24][8];            // 0x2C80
    f32 m_fUnk2F80[24][8];            // 0x2F80

    f32 m_fCurrentAmbientRed;         // 0x3280
    f32 m_fCurrentAmbientGreen;       // 0x3284
    f32 m_fCurrentAmbientBlue;        // 0x3288
    f32 m_fCurrentAmbientRed_Obj;     // 0x328C
    f32 m_fCurrentAmbientGreen_Obj;   // 0x3290
    f32 m_fCurrentAmbientBlue_Obj;    // 0x3294
    f32 m_fCurrentAmbientRed_Bl;      // 0x3298
    f32 m_fCurrentAmbientGreen_Bl;    // 0x329C
    f32 m_fCurrentAmbientBlue_Bl;     // 0x32A0
    f32 m_fCurrentAmbientRed_Obj_Bl;  // 0x32A4
    f32 m_fCurrentAmbientGreen_Obj_Bl;// 0x32A8
    f32 m_fCurrentAmbientBlue_Obj_Bl; // 0x32AC
    f32 m_fCurrentDirectionalRed;     // 0x32B0
    f32 m_fCurrentDirectionalGreen;   // 0x32B4
    f32 m_fCurrentDirectionalBlue;    // 0x32B8

    s32 m_nCurrentSkyTopRed;          // 0x32BC
    s32 m_nCurrentSkyTopGreen;        // 0x32C0
    s32 m_nCurrentSkyTopBlue;         // 0x32C4
    s32 m_nCurrentSkyBottomRed;       // 0x32C8
    s32 m_nCurrentSkyBottomGreen;     // 0x32CC
    s32 m_nCurrentSkyBottomBlue;      // 0x32D0
    s32 m_nCurrentBelowHorizonGreyRed;// 0x32D4
    s32 m_nCurrentBelowHorizonGreyGreen;// 0x32D8
    s32 m_nCurrentBelowHorizonGreyBlue; // 0x32DC
    s32 m_nCurrentSunCoreRed;         // 0x32E0
    s32 m_nCurrentSunCoreGreen;       // 0x32E4
    s32 m_nCurrentSunCoreBlue;        // 0x32E8
    s32 m_nCurrentSunCoronaRed;       // 0x32EC
    s32 m_nCurrentSunCoronaGreen;     // 0x32F0
    s32 m_nCurrentSunCoronaBlue;      // 0x32F4
    f32 m_fCurrentSunSize;            // 0x32F8
    f32 m_fCurrentSpriteSize;         // 0x32FC
    f32 m_fCurrentSpriteBrightness;   // 0x3300
    s16 m_nCurrentShadowStrength;     // 0x3304
    s16 m_nCurrentLightShadowStrength;// 0x3306
    s16 m_nCurrentPoleShadowStrength; // 0x3308
    u8 _pad330A[2];                   // 0x330A
    f32 m_fCurrentFogStart;           // 0x330C
    f32 m_fCurrentFarClip;            // 0x3310
    s32 m_nCurrentRadiosityIntensity; // 0x3314
    s32 m_nCurrentRadiosityLimit;     // 0x3318
    f32 m_fCurrentLightsOnGroundBrightness; // 0x331C
    s32 m_nCurrentLowCloudsRed;       // 0x3320
    s32 m_nCurrentLowCloudsGreen;     // 0x3324
    s32 m_nCurrentLowCloudsBlue;      // 0x3328
    s32 m_nCurrentFluffyCloudsTopRed; // 0x332C
    s32 m_nCurrentFluffyCloudsTopGreen;// 0x3330
    s32 m_nCurrentFluffyCloudsTopBlue;// 0x3334
    s32 m_nCurrentFluffyCloudsBottomRed;   // 0x3338
    s32 m_nCurrentFluffyCloudsBottomGreen; // 0x333C
    s32 m_nCurrentFluffyCloudsBottomBlue;  // 0x3340
    f32 m_fCurrentBlurRed;            // 0x3344
    f32 m_fCurrentBlurGreen;          // 0x3348
    f32 m_fCurrentBlurBlue;           // 0x334C
    f32 m_fCurrentWaterRed;           // 0x3350
    f32 m_fCurrentWaterGreen;         // 0x3354
    f32 m_fCurrentWaterBlue;          // 0x3358
    f32 m_fCurrentWaterAlpha;         // 0x335C
    f32 m_fCurrentUnk3360;            // 0x3360
    f32 m_fCurrentUnk3364;            // 0x3364
    s32 m_nCurrentStoredValue;        // 0x3368
    s32 m_nFogReduction;              // 0x336C
    s32 m_nExtraColour;               // 0x3370
    s32 m_bExtraColourOn;             // 0x3374
    f32 m_fExtraColourInter;          // 0x3378
};

extern "C" {
    extern s16 D_004CD29E;
    extern s16 D_004CD2A0;
    extern f32 D_004CD2F0;
    extern f32 D_004EA580;
    extern f32 D_004EA584;
    extern f32 D_004EA588;
    extern f32 D_004EA58C;
    extern u32 D_004CD124;
    extern u8 D_004CD148;
    extern u8 D_004CD149;
    extern u8 D_004CD2C4;
    extern f32 D_004CD110;
    extern s32 D_004CD2F4;
    extern void* D_0048F3D0;
    extern void* D_0048F820;
    extern CTimeCycle* D_00486838;
    extern f32 D_0048683C;
    extern f32 D_00486840;
    extern u8 D_006F44D0[];
    extern CVectorPad D_00711730;

    void FUN_00470fa8(void);
    void FUN_00472cf8(void);
    s32 FUN_002af678(void*);
    f32 FUN_0044a2d0(f32);
    f32 FUN_0044a0e0(f32);
    void FUN_0038da70(CVectorPad*, f32*, f32*, f32*, f32*, f32*, f32*);
    s32 FUN_0040d490(void);
    s32 FUN_0040d478(void);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u64, s32);

    f32 FUN_001ccd00(void* self, u8* a, u8* b);
    f32 FUN_001ccda0(void* self, s16* a, s16* b);
    f32 FUN_001cce48(void* self, f32* a, f32* b);
    void FUN_001ccec0(CTimeCycle* self);
    void FUN_001ccf20(CTimeCycle* self);
    void FUN_001ce6a0(CTimeCycle* self, s32 colour, s32 immediate);
    void FUN_001ce6c8(CTimeCycle* self, s32 fade);
    u32 FUN_001ce738(f32 mult1, f32 mult2, void* unused, s32 minAlpha, s32 maxAlpha);
    void FUN_001ce880(s32 bDelete, s32 count);
    void FUN_001ce8c0(void);
}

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

f32 FUN_001ccd00(void* self, u8* a, u8* b) {
    return D_004EA580 * (f32)a[D_004CD29E] +
           D_004EA588 * (f32)b[D_004CD29E] +
           D_004EA584 * (f32)a[D_004CD2A0] +
           D_004EA58C * (f32)b[D_004CD2A0];
}

f32 FUN_001ccda0(void* self, s16* a, s16* b) {
    return D_004EA580 * (f32)a[D_004CD29E] +
           D_004EA588 * (f32)b[D_004CD29E] +
           D_004EA584 * (f32)a[D_004CD2A0] +
           D_004EA58C * (f32)b[D_004CD2A0];
}

f32 FUN_001cce48(void* self, f32* a, f32* b) {
    return D_004EA580 * a[D_004CD29E] +
           D_004EA588 * b[D_004CD29E] +
           D_004EA584 * a[D_004CD2A0] +
           D_004EA58C * b[D_004CD2A0];
}

#ifdef NON_MATCHING
void FUN_001ccec0(CTimeCycle* self) {
    if ((self->m_fExtraColourInter != 0.0f && self->m_fExtraColourInter != 1.0f) ||
        (D_004CD124 & 0xF) == 0) {
        FUN_001ccf20(self);
    }
}

void FUN_001ccf20(CTimeCycle* self) {
    u32 hour1 = D_004CD148;
    u32 hour2 = (hour1 + 1) % 24;
    f32 timeInterp = ((f32)D_004CD149 + (f32)D_004CD2C4 * (1.0f / 60.0f)) * (1.0f / 60.0f);
    f32 weatherInterp = D_004CD2F0;

    D_004EA58C = timeInterp * weatherInterp;
    D_004EA588 = timeInterp * (1.0f - weatherInterp);
    D_004EA584 = (1.0f - timeInterp) * weatherInterp;
    D_004EA580 = (1.0f - timeInterp) * (1.0f - weatherInterp);

    self->m_nCurrentSkyTopRed = (s32)FUN_001ccd00(self, self->m_nSkyTopRed[hour1], self->m_nSkyTopRed[hour2]);
    self->m_nCurrentSkyTopGreen = (s32)FUN_001ccd00(self, self->m_nSkyTopGreen[hour1], self->m_nSkyTopGreen[hour2]);
    self->m_nCurrentSkyTopBlue = (s32)FUN_001ccd00(self, self->m_nSkyTopBlue[hour1], self->m_nSkyTopBlue[hour2]);
    self->m_nCurrentSkyBottomRed = (s32)FUN_001ccd00(self, self->m_nSkyBottomRed[hour1], self->m_nSkyBottomRed[hour2]);
    self->m_nCurrentSkyBottomGreen = (s32)FUN_001ccd00(self, self->m_nSkyBottomGreen[hour1], self->m_nSkyBottomGreen[hour2]);
    self->m_nCurrentSkyBottomBlue = (s32)FUN_001ccd00(self, self->m_nSkyBottomBlue[hour1], self->m_nSkyBottomBlue[hour2]);

    self->m_fCurrentAmbientRed = FUN_001ccd00(self, self->m_nAmbientRed[hour1], self->m_nAmbientRed[hour2]);
    self->m_fCurrentAmbientGreen = FUN_001ccd00(self, self->m_nAmbientGreen[hour1], self->m_nAmbientGreen[hour2]);
    self->m_fCurrentAmbientBlue = FUN_001ccd00(self, self->m_nAmbientBlue[hour1], self->m_nAmbientBlue[hour2]);
    self->m_fCurrentAmbientRed_Obj = FUN_001ccd00(self, self->m_nAmbientRed_Obj[hour1], self->m_nAmbientRed_Obj[hour2]);
    self->m_fCurrentAmbientGreen_Obj = FUN_001ccd00(self, self->m_nAmbientGreen_Obj[hour1], self->m_nAmbientGreen_Obj[hour2]);
    self->m_fCurrentAmbientBlue_Obj = FUN_001ccd00(self, self->m_nAmbientBlue_Obj[hour1], self->m_nAmbientBlue_Obj[hour2]);
    self->m_fCurrentAmbientRed_Bl = FUN_001ccd00(self, self->m_nAmbientRed_Bl[hour1], self->m_nAmbientRed_Bl[hour2]);
    self->m_fCurrentAmbientGreen_Bl = FUN_001ccd00(self, self->m_nAmbientGreen_Bl[hour1], self->m_nAmbientGreen_Bl[hour2]);
    self->m_fCurrentAmbientBlue_Bl = FUN_001ccd00(self, self->m_nAmbientBlue_Bl[hour1], self->m_nAmbientBlue_Bl[hour2]);
    self->m_fCurrentAmbientRed_Obj_Bl = FUN_001ccd00(self, self->m_nAmbientRed_Obj_Bl[hour1], self->m_nAmbientRed_Obj_Bl[hour2]);
    self->m_fCurrentAmbientGreen_Obj_Bl = FUN_001ccd00(self, self->m_nAmbientGreen_Obj_Bl[hour1], self->m_nAmbientGreen_Obj_Bl[hour2]);
    self->m_fCurrentAmbientBlue_Obj_Bl = FUN_001ccd00(self, self->m_nAmbientBlue_Obj_Bl[hour1], self->m_nAmbientBlue_Obj_Bl[hour2]);
    self->m_fCurrentDirectionalRed = FUN_001ccd00(self, self->m_nDirectionalRed[hour1], self->m_nDirectionalRed[hour2]);
    self->m_fCurrentDirectionalGreen = FUN_001ccd00(self, self->m_nDirectionalGreen[hour1], self->m_nDirectionalGreen[hour2]);
    self->m_fCurrentDirectionalBlue = FUN_001ccd00(self, self->m_nDirectionalBlue[hour1], self->m_nDirectionalBlue[hour2]);

    self->m_nCurrentSunCoreRed = (s32)FUN_001ccd00(self, self->m_nSunCoreRed[hour1], self->m_nSunCoreRed[hour2]);
    self->m_nCurrentSunCoreGreen = (s32)FUN_001ccd00(self, self->m_nSunCoreGreen[hour1], self->m_nSunCoreGreen[hour2]);
    self->m_nCurrentSunCoreBlue = (s32)FUN_001ccd00(self, self->m_nSunCoreBlue[hour1], self->m_nSunCoreBlue[hour2]);
    self->m_nCurrentSunCoronaRed = (s32)FUN_001ccd00(self, self->m_nSunCoronaRed[hour1], self->m_nSunCoronaRed[hour2]);
    self->m_nCurrentSunCoronaGreen = (s32)FUN_001ccd00(self, self->m_nSunCoronaGreen[hour1], self->m_nSunCoronaGreen[hour2]);
    self->m_nCurrentSunCoronaBlue = (s32)FUN_001ccd00(self, self->m_nSunCoronaBlue[hour1], self->m_nSunCoronaBlue[hour2]);

    self->m_fCurrentSunSize = FUN_001ccd00(self, self->m_fSunSize[hour1], self->m_fSunSize[hour2]) * 0.1f;
    self->m_fCurrentSpriteSize = FUN_001ccd00(self, self->m_fSpriteSize[hour1], self->m_fSpriteSize[hour2]) * 0.1f;
    self->m_fCurrentSpriteBrightness = FUN_001ccd00(self, self->m_fSpriteBrightness[hour1], self->m_fSpriteBrightness[hour2]) * 0.1f;

    self->m_nCurrentShadowStrength = (s16)(s32)FUN_001ccd00(self, self->m_nShadowStrength[hour1], self->m_nShadowStrength[hour2]);
    self->m_nCurrentLightShadowStrength = (s16)(s32)FUN_001ccd00(self, self->m_nLightShadowStrength[hour1], self->m_nLightShadowStrength[hour2]);
    self->m_nCurrentPoleShadowStrength = (s16)(s32)FUN_001ccd00(self, self->m_nPoleShadowStrength[hour1], self->m_nPoleShadowStrength[hour2]);

    self->m_fCurrentFogStart = FUN_001ccda0(self, self->m_fFogStart[hour1], self->m_fFogStart[hour2]);
    self->m_fCurrentFarClip = FUN_001ccda0(self, self->m_fFarClip[hour1], self->m_fFarClip[hour2]);

    self->m_fCurrentLightsOnGroundBrightness = FUN_001ccd00(self, self->m_fLightsOnGroundBrightness[hour1], self->m_fLightsOnGroundBrightness[hour2]) * 0.1f;

    self->m_nCurrentLowCloudsRed = (s32)FUN_001ccd00(self, self->m_nLowCloudsRed[hour1], self->m_nLowCloudsRed[hour2]);
    self->m_nCurrentLowCloudsGreen = (s32)FUN_001ccd00(self, self->m_nLowCloudsGreen[hour1], self->m_nLowCloudsGreen[hour2]);
    self->m_nCurrentLowCloudsBlue = (s32)FUN_001ccd00(self, self->m_nLowCloudsBlue[hour1], self->m_nLowCloudsBlue[hour2]);
    self->m_nCurrentFluffyCloudsTopRed = (s32)FUN_001ccd00(self, self->m_nFluffyCloudsTopRed[hour1], self->m_nFluffyCloudsTopRed[hour2]);
    self->m_nCurrentFluffyCloudsTopGreen = (s32)FUN_001ccd00(self, self->m_nFluffyCloudsTopGreen[hour1], self->m_nFluffyCloudsTopGreen[hour2]);
    self->m_nCurrentFluffyCloudsTopBlue = (s32)FUN_001ccd00(self, self->m_nFluffyCloudsTopBlue[hour1], self->m_nFluffyCloudsTopBlue[hour2]);
    self->m_nCurrentFluffyCloudsBottomRed = (s32)FUN_001ccd00(self, self->m_nFluffyCloudsBottomRed[hour1], self->m_nFluffyCloudsBottomRed[hour2]);
    self->m_nCurrentFluffyCloudsBottomGreen = (s32)FUN_001ccd00(self, self->m_nFluffyCloudsBottomGreen[hour1], self->m_nFluffyCloudsBottomGreen[hour2]);
    self->m_nCurrentFluffyCloudsBottomBlue = (s32)FUN_001ccd00(self, self->m_nFluffyCloudsBottomBlue[hour1], self->m_nFluffyCloudsBottomBlue[hour2]);

    self->m_fCurrentBlurRed = FUN_001ccd00(self, self->m_fBlurRed[hour1], self->m_fBlurRed[hour2]);
    self->m_fCurrentBlurGreen = FUN_001ccd00(self, self->m_fBlurGreen[hour1], self->m_fBlurGreen[hour2]);
    self->m_fCurrentBlurBlue = FUN_001ccd00(self, self->m_fBlurBlue[hour1], self->m_fBlurBlue[hour2]);
    self->m_fCurrentWaterRed = FUN_001ccd00(self, self->m_fWaterRed[hour1], self->m_fWaterRed[hour2]);
    self->m_fCurrentWaterGreen = FUN_001ccd00(self, self->m_fWaterGreen[hour1], self->m_fWaterGreen[hour2]);
    self->m_fCurrentWaterBlue = FUN_001ccd00(self, self->m_fWaterBlue[hour1], self->m_fWaterBlue[hour2]);
    self->m_fCurrentWaterAlpha = FUN_001ccd00(self, self->m_fWaterAlpha[hour1], self->m_fWaterAlpha[hour2]);

    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    if (FUN_002af678(D_0048F3D0) == 1) {
        self->m_nCurrentRadiosityIntensity = (s32)(D_0048683C * FUN_001ccd00(self, self->m_nRadiosityIntensity[hour1], self->m_nRadiosityIntensity[hour2]));
        self->m_nCurrentRadiosityLimit = (s32)(D_00486840 * FUN_001ccd00(self, self->m_nRadiosityLimit[hour1], self->m_nRadiosityLimit[hour2]));
    } else {
        self->m_nCurrentRadiosityIntensity = 0;
        self->m_nCurrentRadiosityLimit = 0;
    }

    self->m_fCurrentUnk3360 = FUN_001cce48(self, self->m_fUnk2C80[hour1], self->m_fUnk2C80[hour2]);
    self->m_fCurrentUnk3364 = FUN_001cce48(self, self->m_fUnk2F80[hour1], self->m_fUnk2F80[hour2]);

    if (self->m_nFogReduction != 0) {
        f32 minFog = (f32)self->m_nFogReduction * 10.15625f;
        if (self->m_fCurrentFogStart < minFog) {
            self->m_fCurrentFogStart = minFog;
        }
    }

    self->m_nCurrentStoredValue = (self->m_nCurrentStoredValue + 1) & 0xF;

    f32 minutes = (f32)(D_004CD149 + D_004CD148 * 60) + (f32)D_004CD2C4 * (1.0f / 60.0f);
    if (minutes >= 360.0f && minutes < 720.0f) {
        minutes = (1.0f - FUN_0044a0e0((minutes - 360.0f) * 0.25f * 0.017453294f)) * 360.0f + 360.0f;
    } else if (minutes >= 720.0f && minutes < 1080.0f) {
        minutes = FUN_0044a2d0((minutes - 720.0f) * 0.25f * 0.017453294f) * 360.0f + 720.0f;
    }

    s32 idx = self->m_nCurrentStoredValue;
    f32 angle = minutes * 0.0043633236f;
    self->m_vecDir[idx].x = FUN_0044a2d0(angle);
    self->m_vecDir[idx].y = 1.0f;
    self->m_vecDir[idx].z = 0.4f - FUN_0044a0e0(angle);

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
        f32 v = self->m_fExtraColourInter + D_004CD110 * (1.0f / 120.0f);
        if (v > 1.0f) v = 1.0f;
        self->m_fExtraColourInter = v;
    } else {
        f32 v = self->m_fExtraColourInter - D_004CD110 * (1.0f / 120.0f);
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

    u8* camBlur = D_006F44D0 + 0xBD8;
    if (*(s32*)(camBlur + 0x2C) == 0 || *(s32*)(camBlur + 0x2C) == 2) {
        *(s32*)(camBlur + 0x1C) = 255 - (s32)self->m_fCurrentBlurRed;
        *(s32*)(camBlur + 0x20) = 255 - (s32)self->m_fCurrentBlurGreen;
        *(s32*)(camBlur + 0x24) = 255 - (s32)self->m_fCurrentBlurBlue;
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

    if (*(f32*)(D_006F44D0 + 0x18) < -0.9f) {
        self->m_nFogReduction++;
        if (self->m_nFogReduction > 64) {
            self->m_nFogReduction = 64;
        }
    } else if (D_004CD2F4 != 0) {
        self->m_nFogReduction--;
        if (self->m_nFogReduction < 0) {
            self->m_nFogReduction = 0;
        }
    } else if (FUN_0040d490() != 0 || FUN_0040d478() != 0) {
        self->m_nFogReduction++;
        if (self->m_nFogReduction > 64) {
            self->m_nFogReduction = 64;
        }
    } else {
        if (D_0048F820 == NULL) {
            FUN_00472cf8();
        }
        if (*(s32*)((u8*)D_0048F820 + 0x1C) != 0) {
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

void FUN_001ce6a0(CTimeCycle* self, s32 colour, s32 immediate) {
    self->m_nExtraColour = colour;
    self->m_bExtraColourOn = 1;
    if (immediate == 0) {
        self->m_fExtraColourInter = 1.0f;
    } else {
        self->m_fExtraColourInter = 0.0f;
    }
}

void FUN_001ce6c8(CTimeCycle* self, s32 fade) {
    self->m_bExtraColourOn = 0;
    if (fade == 0) {
        self->m_fExtraColourInter = 0.0f;
    }
    CVectorPad dir;
    dir.x = 0.7f;
    dir.y = 0.7f;
    dir.z = 1.0f;
    f32 invLen = RsqrtF(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x *= invLen;
    dir.y *= invLen;
    dir.z *= invLen;
    D_00711730 = dir;
}

u32 FUN_001ce738(f32 mult1, f32 mult2, void* unused, s32 minAlpha, s32 maxAlpha) {
    CTimeCycle* tc = D_00486838;
    s32 r = (s32)(mult1 * (tc->m_fCurrentAmbientRed_Obj + tc->m_fCurrentDirectionalRed * mult2) * 255.0f);
    s32 g = (s32)(mult1 * (tc->m_fCurrentAmbientGreen_Obj + tc->m_fCurrentDirectionalGreen * mult2) * 255.0f);
    s32 b = (s32)(mult1 * (tc->m_fCurrentAmbientBlue_Obj + tc->m_fCurrentDirectionalBlue * mult2) * 255.0f);

    if (r < 0) r = 0;
    else if (r > 255) r = 255;

    if (g < 0) g = 0;
    else if (g > 255) g = 255;

    if (b < 0) b = 0;
    else if (b > 255) b = 255;

    s32 a = minAlpha + (s32)((FUN_00443bc8(FUN_00408058(), maxAlpha - minAlpha) << 1) >> 32);
    return (r & 0xFF) | ((g & 0xFF) << 8) | ((b & 0xFF) << 16) | (a << 24);
}

void FUN_001ce880(s32 bDelete, s32 count) {
    if (count == 0xFFFF && bDelete != 0) {
        for (s32 i = 15; i >= 0; i--) {
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ccec0);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ccf20);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ce6a0);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ce6c8);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ce738);
INCLUDE_ASM("asm/nonmatchings/timecycle", FUN_001ce880);
#endif

void FUN_001ce8c0(void) {
    FUN_001ce880(1, 0xFFFF);
}
