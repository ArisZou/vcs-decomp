#ifndef CTIMECYCLE_H
#define CTIMECYCLE_H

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

    inline const CVectorPad& GetSunDirection() const { return m_vecDir[m_nCurrentStoredValue]; }
    inline s32 GetSunCoreRed() const { return m_nCurrentSunCoreRed; }
    inline s32 GetSunCoreGreen() const { return m_nCurrentSunCoreGreen; }
    inline s32 GetSunCoreBlue() const { return m_nCurrentSunCoreBlue; }
    inline f32 GetSpriteBrightness() const { return m_fCurrentSpriteBrightness; }
};

extern "C" {
    extern CTimeCycle* gTimeCycle __asm__("D_00486838");
}

#endif /* CTIMECYCLE_H */
