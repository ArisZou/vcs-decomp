#ifndef CCAMERA_H
#define CCAMERA_H

#include "common.h"
#include "CMatrix.h"
#include "CVector.h"

class CEntity;

struct CMBlur {
    u8 m_pad0000[0x10];                 // 0x00..0x0F
    f32 Drunkness;                      // 0x10
    u8 m_pad0014[0x1C - 0x14];
    s32 m_BlurRed;                      // 0x1C
    s32 m_BlurGreen;                    // 0x20
    s32 m_BlurBlue;                     // 0x24
    s32 m_imotionBlurAddAlpha;          // 0x28
    s32 m_BlurType;                     // 0x2C
    u8 m_pad0030[0x38 - 0x30];
};

struct CCam {
    s16 Mode;                           // 0x00
    u8 m_pad0002[2];
    f32 Distance;                       // 0x04
    u8 m_pad0008[0x10 - 0x08];
    CVectorPad Front;                   // 0x10..0x1F
    CVectorPad Source;                  // 0x20..0x2F
    u8 m_pad0030[0x50 - 0x30];
    CVectorPad SourceBeforeLookBehind;  // 0x50..0x5F
    CVectorPad Up;                      // 0x60..0x6F
    CEntity* CamTargetEntity;           // 0x70
    s32 DirectionWasLooking;            // 0x74
    u8 m_pad0078[0x80 - 0x78];
    f32 m_fUnk80;                       // 0x80
    u8 m_pad0084[0x124 - 0x84];
    f32 m_fTrueBeta;                    // 0x124
    u8 m_pad0128[0x134 - 0x128];
    f32 FOV;                            // 0x134
    u8 m_pad0138[0x1A0 - 0x138];
    CVectorPad m_cvecTargetCoorsForFudgeInter; // 0x1A0..0x1AF
    u8 m_pad01B0[0x270 - 0x1B0];
};

struct CCamera {
    CMatrix m_matrix;                   // 0x00..0x3F
    u8 m_pad0040[0x50 - 0x40];
    u8 ActiveCam;                       // 0x50
    u8 m_pad0051[0x60 - 0x51];
    s32 m_bCameraJustRestored;          // 0x60
    u8 m_pad0064[0x70 - 0x64];
    CCam Cams[3];                       // 0x70..0x7BF
    f32 m_fCamShakeForce;               // 0x7C0
    u32 m_uiCamShakeStart;              // 0x7C4
    u8 m_pad07C8[0x7D0 - 0x7C8];
    f32 GenerationDistMultiplier;       // 0x7D0
    u8 m_pad07D4[0x7DC - 0x7D4];
    f32 LODDistMultiplier;              // 0x7DC
    u8 m_pad07E0[0x7E8 - 0x7E0];
    f32 Orientation;                    // 0x7E8
    u8 m_pad07EC[0x7F4 - 0x7EC];
    void* m_pRwCamera;                  // 0x7F4
    void* m_pTargetEntity;              // 0x7F8
    u8 m_pad07FC[0x810 - 0x7FC];
    CVectorPad m_RealPreviousCameraPosition; // 0x810..0x81F
    u8 m_pad0820[0x840 - 0x820];
    s32 WhoIsInControlOfTheCamera;      // 0x840
    s32 m_WideScreenOn;                 // 0x844
    u8 m_pad0848[0x84C - 0x848];
    s32 m_bTargetIsEntity;              // 0x84C
    u8 m_pad0850[0x874 - 0x850];
    s32 m_bPlayerIsInGarage;            // 0x874
    u8 m_pad0878[0x880 - 0x878];
    s32 m_bJustInitalised;              // 0x880
    u8 m_bJust_Switched;                // 0x884
    u8 m_pad0885[0x888 - 0x885];
    s32 m_bLookingAtPlayer;             // 0x888
    s32 m_bLookingAtVector;             // 0x88C
    s32 m_bMoveCamToAvoidGeom;          // 0x890
    s32 m_bUseNearClipScript;           // 0x894
    u8 m_pad0898[0x8A0 - 0x898];
    s32 m_bTargetJustBeenOnTrain;       // 0x8A0
    u8 m_pad08A4[0x8B8 - 0x8A4];
    s32 m_bWaitForInterpolToFinish;     // 0x8B8
    u8 m_pad08BC[0x8D0 - 0x8BC];
    u8 m_uiTransitionState;             // 0x8D0
    u8 m_pad08D1[0x8D8 - 0x8D1];
    u32 m_uiTimeTransitionStart;        // 0x8D8
    u32 m_uiTransitionDuration;         // 0x8DC
    u32 m_uiTransitionDurationTargetCoors; // 0x8E0
    s32 m_iWorkOutSpeedThisNumFrames;   // 0x8E4
    s32 m_iNumFramesSoFar;              // 0x8E8
    u8 m_pad08EC[0x8FC - 0x8EC];
    f32 DistanceToWater;                // 0x8FC
    u8 m_pad0900[0x908 - 0x900];
    f32 m_fBetaWhenInterPol;            // 0x908
    f32 m_fFOVWhenInterPol;             // 0x90C
    f32 m_fFOVSpeedAtStartInter;        // 0x910
    u8 m_pad0914[0x91C - 0x914];
    f32 m_CameraAverageSpeed;           // 0x91C
    f32 m_CameraSpeedSoFar;             // 0x920
    u8 m_pad0924[0x928 - 0x924];
    f32 m_fNearClipScript;              // 0x928
    u8 m_pad092C[0x944 - 0x92C];
    f32 m_fStartingFOVForInterPol;      // 0x944
    u8 m_pad0948[0x960 - 0x948];
    CVectorPad m_PreviousCameraPosition; // 0x960..0x96F
    u8 m_pad0970[0x990 - 0x970];
    CVectorPad m_vecFixedModeSource;    // 0x990..0x99F
    u8 m_pad09A0[0x9B0 - 0x9A0];
    CVectorPad m_cvecStartingSourceForInterPol; // 0x9B0..0x9BF
    CVectorPad m_cvecStartingTargetForInterPol; // 0x9C0..0x9CF
    CVectorPad m_cvecStartingUpForInterPol;     // 0x9D0..0x9DF
    CVectorPad m_cvecSourceSpeedAtStartInter;   // 0x9E0..0x9EF
    CVectorPad m_cvecTargetSpeedAtStartInter;   // 0x9F0..0x9FF
    CVectorPad m_cvecUpSpeedAtStartInter;       // 0xA00..0xA0F
    CVectorPad m_vecSourceWhenInterPol;         // 0xA10..0xA1F
    CVectorPad m_vecTargetWhenInterPol;         // 0xA20..0xA2F
    CVectorPad m_vecUpWhenInterPol;             // 0xA30..0xA3F
    CVectorPad m_vecClearGeometryVec;           // 0xA40..0xA4F
    CVectorPad m_vecGameCamPos;                 // 0xA50..0xA5F
    u8 m_pad0A60[0xAFC - 0xA60];
    s32 m_vecDoingSpecialInterPolation;         // 0xAFC
    u8 m_pad0B00[0xB04 - 0xB00];
    u8 m_bMusicFading;                          // 0xB04
    u8 m_pad0B05[0xBAC - 0xB05];
    f32 m_fFractionInterToStopMoving;           // 0xBAC
    f32 m_fFractionInterToStopCatchUp;          // 0xBB0
    f32 m_fFractionInterToStopMovingTarget;     // 0xBB4
    f32 m_fFractionInterToStopCatchUpTarget;    // 0xBB8
    u8 m_pad0BBC[0xBD8 - 0xBBC];
    CMBlur m_Blur;                              // 0xBD8..0xC0F

    void Process(void);
};

extern "C" {
    extern CCamera D_006F44D0;
}

#endif /* CCAMERA_H */
