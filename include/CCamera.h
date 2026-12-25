#ifndef CCAMERA_H
#define CCAMERA_H

#include "common.h"
#include "CMatrix.h"
#include "CVector.h"
#include "CPlaceable.h"

class CEntity;
class CPed;
struct CGarage;

struct CMBlur {
    s32 m_nUnk00;                       // 0x00
    s32 m_nUnk04;                       // 0x04
    s32 m_nUnk08;                       // 0x08
    u8 m_pad000C[0x10 - 0x0C];          // 0x0C..0x0F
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
    enum {
        MODE_NONE = 0,
        MODE_TOPDOWN = 1,
        MODE_GTACLASSIC = 2,
        MODE_BEHINDCAR = 3,
        MODE_FOLLOWPED = 4,
        MODE_AIMING = 5,
        MODE_DEBUG = 6,
        MODE_SNIPER = 7,
        MODE_ROCKETLAUNCHER = 8,
        MODE_MODELVIEW = 9,
        MODE_BILL = 10,
        MODE_SYPHON = 11,
        MODE_CIRCLE = 12,
        MODE_CHEESYZOOM = 13,
        MODE_WHEELCAM = 14,
        MODE_FIXED = 15,
        MODE_1STPERSON = 16,
        MODE_FLYBY = 17,
        MODE_CAM_ON_A_STRING = 18,
        MODE_REACTION = 19,
        MODE_FOLLOW_PED_WITH_BIND = 20,
        MODE_CHRIS = 21,
        MODE_BEHINDBOAT = 22,
        MODE_PLAYER_FALLEN_WATER = 23,
        MODE_CAM_ON_TRAIN_ROOF = 24,
        MODE_CAM_RUNNING_SIDE_TRAIN = 25,
        MODE_BLOOD_ON_THE_TRACKS = 26,
        MODE_IM_THE_PASSENGER_WOOWOO = 27,
        MODE_SYPHON_CRIM_IN_FRONT = 28,
        MODE_PED_DEAD_BABY = 29,
        MODE_PILLOWS_PAPS = 30,
        MODE_LOOK_AT_CARS = 31,
        MODE_ARRESTCAM_ONE = 32,
        MODE_ARRESTCAM_TWO = 33,
        MODE_M16_1STPERSON = 34,
        MODE_SPECIAL_FIXED_FOR_SYPHON = 35,
        MODE_FIGHT_CAM = 36,
        MODE_TOP_DOWN_PED = 37,
        MODE_LIGHTHOUSE = 38,
        MODE_SNIPER_RUNABOUT = 39,
        MODE_ROCKETLAUNCHER_RUNABOUT = 40,
        MODE_1STPERSON_RUNABOUT = 41,
        MODE_M16_1STPERSON_RUNABOUT = 42,
        MODE_FIGHT_CAM_RUNABOUT = 43,
        MODE_EDITOR = 44,
        MODE_HELICANNON_1STPERSON = 45,
        MODE_CAMERA = 46,
    };

    s16 Mode;                           // 0x00
    u8 m_pad0002[2];
    f32 Distance;                       // 0x04
    u8 m_pad0008[0x10 - 0x08];
    CVectorPad Front;                   // 0x10..0x1F
    CVectorPad Source;                  // 0x20..0x2F
    CVectorPad m_vecSmoothedTarget;     // 0x30..0x3F
    s32 m_bResetTarget;                 // 0x40
    u8 m_pad0044[0x50 - 0x44];          // 0x44..0x4F
    CVectorPad SourceBeforeLookBehind;  // 0x50..0x5F
    CVectorPad Up;                      // 0x60..0x6F
    CEntity* CamTargetEntity;           // 0x70
    s32 DirectionWasLooking;            // 0x74
    f32 Alpha;                          // 0x78
    f32 Beta;                           // 0x7C
    f32 m_fUnk80;                       // 0x80
    s32 LookingBehind;                  // 0x84
    s32 LookingLeft;                    // 0x88
    s32 LookingRight;                   // 0x8C
    CVectorPad m_vecUnk90;              // 0x90..0x9F
    s32 m_bCamLookingAtVector;          // 0xA0
    s32 m_bCollisionChecksOn;           // 0xA4
    s32 m_bFixingBeta;                  // 0xA8
    s32 ResetStatics;                   // 0xAC
    s32 m_nUnkB0;                       // 0xB0
    u32 m_uiFinishTime;                 // 0xB4
    s32 m_iDoCollisionCheckEveryNumOfFrames; // 0xB8
    s32 m_iFrameNumWereAt;              // 0xBC
    u8 m_pad00C0[0x08];                 // 0xC0..0xC7
    f32 f_max_role_angle;               // 0xC8
    f32 f_Roll;                         // 0xCC
    f32 f_rollSpeed;                    // 0xD0
    f32 m_fSyphonModeTargetZOffSet;     // 0xD4
    f32 m_fAlphaSpeedOverOneFrame;      // 0xD8
    f32 m_fBetaSpeedOverOneFrame;       // 0xDC
    f32 m_fBufferedTargetOrientation;      // 0xE0
    f32 m_fBufferedTargetOrientationSpeed; // 0xE4
    f32 m_fCamBufferedHeight;              // 0xE8
    f32 m_fCamBufferedHeightSpeed;         // 0xEC
    f32 m_fCloseInPedHeightOffset;         // 0xF0
    f32 m_fCloseInPedHeightOffsetSpeed;    // 0xF4
    f32 m_fCloseInCarHeightOffset;         // 0xF8
    f32 m_fCloseInCarHeightOffsetSpeed;    // 0xFC
    f32 m_fDimensionOfHighestNearCar;      // 0x100
    f32 m_fFovSpeedOverOneFrame;           // 0x104
    f32 m_fPedBetweenCameraHeightOffset;   // 0x108
    f32 m_fRealGroundDist;                 // 0x10C
    f32 m_fTargetBeta;                     // 0x110
    f32 m_fTimeElapsedFloat;               // 0x114
    f32 m_fTilt;                           // 0x118
    f32 m_fTiltSpeed;                      // 0x11C
    f32 m_fTransitionBeta;              // 0x120
    f32 m_fTrueBeta;                    // 0x124
    f32 m_fTrueAlpha;                   // 0x128
    f32 m_fInitialPlayerOrientation;    // 0x12C
    f32 AlphaSpeed;                     // 0x130
    f32 FOV;                            // 0x134
    f32 m_fLODDistMultiplier;           // 0x138
    f32 FOVSpeed;                       // 0x13C
    f32 BetaSpeed;                      // 0x140
    f32 CA_MIN_DISTANCE;                // 0x144
    f32 CA_MAX_DISTANCE;                // 0x148
    f32 SpeedVar;                       // 0x14C
    f32 m_fFollowPedZoomOffset1;        // 0x150
    f32 m_fFollowPedZoomOffset2;        // 0x154
    f32 m_fFollowPedZoomOffset3;        // 0x158
    f32 m_fMinRealGroundDist;           // 0x15C
    f32 m_fTargetCloseInDist;           // 0x160
    u8 m_pad0164[0x170 - 0x164];        // 0x164..0x16F
    CVectorPad m_cvecSourceSpeedOverOneFrame; // 0x170..0x17F
    CVectorPad m_cvecTargetSpeedOverOneFrame; // 0x180..0x18F
    CVectorPad m_cvecUpOverOneFrame;          // 0x190..0x19F
    CVectorPad m_cvecTargetCoorsForFudgeInter; // 0x1A0..0x1AF
    CVectorPad m_cvecCamFixedModeVector;      // 0x1B0..0x1BF
    CVectorPad m_cvecCamFixedModeSource;      // 0x1C0..0x1CF
    CVectorPad m_cvecCamFixedModeUpOffSet;    // 0x1D0..0x1DF
    CVectorPad m_vecLastAboveWaterCamPosition; // 0x1E0..0x1EF
    u8 m_pad01F0[0x30];                 // 0x1F0..0x21F
    CVectorPad m_vecSourcePoint0;       // 0x220..0x22F
    CVectorPad m_vecSourcePoint1;       // 0x230..0x23F
    CVectorPad m_vecSourcePoint2;       // 0x240..0x24F
    CVectorPad m_vecSourcePoint3;       // 0x250..0x25F
    u32 m_aSourcePointTime[4];          // 0x260..0x26F

    void Init(void) __asm__("FUN_00292b48");
    void ClipIfPedInFrontOfPlayer(void) __asm__("FUN_002921d8");
    s32 GetWeaponFirstPersonOn(void) __asm__("FUN_00292b00");
    s32 IsTargetInWater(s32 fallback = 0) __asm__("FUN_00292cf0");
    s32 Process_ObbeLampPost(s32 flag);
    s32 Process_ObbeTwoLampPosts(s32 flag);
    void Process_Fight_Cam(const CVectorPad* CameraTarget, f32 TargetOrientation);
    void GetVectorsReadyForRW(void);
    void LookBehind(void);
    void LookLeftRight(s32 dir);
    void Process(void);
    void ProcessSpecialHeightRoutines(void) __asm__("FUN_002a2ed0");
    void KeepTrackOfTheSpeed(const CVectorPad& source, const CVectorPad& target,
                             const CVectorPad& up, const f32& alpha,
                             const f32& beta, const f32& fov) __asm__("FUN_00294140");
    void Process_1stPerson(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar);
    void Process_1stPersonWeapon(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar);
    void Process_FlyBy(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar);
    void Process_BehindCar(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_00296618");
    void Process_Fixed(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_00296dc8");
    bool Process_WheelCam(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_00299998");
    void Process_Player_Fallen_Water(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_002994e8");
    void Process_SpecialFixedForSyphon(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_00299610");
    void Process_LockOn(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_0029c280");
    void Process_FollowPed(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_0029dab0");
    void Process_FollowCar_SA(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_0029faf0");
    bool RotCamIfInFrontCar(const CVectorPad& TargetCoors, f32 TargetOrientation) __asm__("FUN_002a2868");
    bool Using3rdPersonMouseCam(void) __asm__("FUN_002a2e30");
    void Process_PlayerInsidePed(void) __asm__("FUN_0029f960");
    void GetFirstPersonAlphaLimits(f32* outMax, f32* outMin) __asm__("FUN_00297bc8");
    void ProcessPedsDeadBaby(void) __asm__("FUN_002a1de0");
    bool ProcessArrestCamOne(void) __asm__("FUN_0029a8f0");
    bool ProcessArrestCamTwo(void) __asm__("FUN_0029be08");
    void Process_LightHouse(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_002a39b0");
    bool GetLookOverShoulderPos(CEntity* Target, CPed* Cop, const CVectorPad& TargetCoors, CVectorPad& SourceOut) __asm__("FUN_002a40e0");
    bool GetLookAlongGroundPos(CEntity* Target, CPed* Cop, const CVectorPad& TargetCoors, CVectorPad& SourceOut) __asm__("FUN_002a4538");
    bool GetLookFromLampPostPos(CEntity* Target, CPed* Cop, const CVectorPad& TargetCoors, CVectorPad& SourceOut) __asm__("FUN_002a4740");
    void Process_Circle(const CVectorPad& CameraTarget, f32 TargetOrientation, f32 SpeedVar, f32 TargetSpeedVar) __asm__("FUN_002a4b50");
    f32 GetNearClipMargin(void) __asm__("FUN_002a4d38");
    void AdjustNearClipForGeometry(f32 minNear) __asm__("FUN_002a4d90");
    s32 FitNearClipToWorld(const CVectorPad& TargetPos, s32 mode) __asm__("FUN_002a4ec8");
};

struct CCamera {
    CMatrix m_matrix;                   // 0x00..0x3F
    u8 m_pad0040[0x50 - 0x40];
    u8 ActiveCam;                       // 0x50
    u8 m_pad0051[0x54 - 0x51];
    f32 m_fAvoidTheGeometryProbsTimer;  // 0x54
    s32 m_bCamDirectlyInFront;          // 0x58
    s32 m_bFreezePedZoomSwitch;         // 0x5C
    s32 m_bCameraJustRestored;          // 0x60
    f32 CamFrontXNorm;                  // 0x64
    f32 CamFrontYNorm;                  // 0x68
    u8 m_pad006C[0x70 - 0x6C];          // 0x6C..0x6F
    CCam Cams[3];                       // 0x70..0x7BF
    f32 m_fCamShakeForce;               // 0x7C0
    u32 m_uiCamShakeStart;              // 0x7C4
    f32 CarZoomIndicator;               // 0x7C8
    s32 m_bFadeToBlack;                 // 0x7CC
    f32 GenerationDistMultiplier;       // 0x7D0
    s32 m_bInATunnelAndABigVehicle;     // 0x7D4
    s32 m_bJustJumpedOutOf1stPersonBecauseOfTarget; // 0x7D8
    f32 LODDistMultiplier;              // 0x7DC
    s32 m_bObbeCinematicCarCamOn;       // 0x7E0
    s32 m_bObbeCinematicPedCamOn;       // 0x7E4
    f32 Orientation;                    // 0x7E8
    f32 PedZoomIndicator;               // 0x7EC
    s16 m_PlayerWeaponMode_Mode;        // 0x7F0
    u8 m_pad07F2[0x7F4 - 0x7F2];
    void* m_pRwCamera;                  // 0x7F4
    void* m_pTargetEntity;              // 0x7F8
    CGarage* pToGarageWeAreIn;          // 0x7FC
    CGarage* pToGarageWeAreInForHackAvoidFirstPerson; // 0x800
    u8 m_pad0804[0x810 - 0x804];
    CVectorPad m_RealPreviousCameraPosition; // 0x810..0x81F
    s32 m_bRestoreByJumpCut;            // 0x820
    f32 m_fWideScreenReductionAmount;   // 0x824
    f32 SoundDistUp;                    // 0x828
    u8 m_pad082C[0x830 - 0x82C];
    CVectorPad m_vecUnk830;             // 0x830..0x83F
    s32 WhoIsInControlOfTheCamera;      // 0x840
    s32 m_WideScreenOn;                 // 0x844
    f32 m_fScreenReductionSpeed;        // 0x848
    s32 m_bTargetIsEntity;              // 0x84C
    s32 m_bAboveGroundTrainNodesLoaded; // 0x850
    s32 m_bBelowGroundTrainNodesLoaded; // 0x854
    s32 m_bCamDirectlyBehind;           // 0x858
    s32 m_bCutsceneFinished;            // 0x85C
    s32 m_bCullZoneChecksOn;            // 0x860
    s32 m_bFirstPersonBeingUsed;        // 0x864
    s32 m_bIdleOn;                      // 0x868
    s32 m_bInitialNoNodeStaticsSet;     // 0x86C
    s32 m_bIgnoreFadingStuffForMusic;   // 0x870
    s32 m_bPlayerIsInGarage;            // 0x874
    s32 m_bPlayerWasOnBike;             // 0x878
    s32 m_bJustCameOutOfGarage;         // 0x87C
    s32 m_bJustInitalised;              // 0x880
    u8 m_bJust_Switched;                // 0x884
    u8 m_pad0885[0x888 - 0x885];
    s32 m_bLookingAtPlayer;             // 0x888
    s32 m_bLookingAtVector;             // 0x88C
    s32 m_bMoveCamToAvoidGeom;          // 0x890
    s32 m_bUseNearClipScript;           // 0x894
    s32 m_bStartInterScript;            // 0x898
    u8 m_bStartingSpline;               // 0x89C
    u8 m_pad089D[0x8A0 - 0x89D];
    s32 m_bTargetJustBeenOnTrain;       // 0x8A0
    s32 m_bTargetJustCameOffTrain;      // 0x8A4
    s32 m_bUseSpecialFovTrain;          // 0x8A8
    s32 m_bUseTransitionBeta;           // 0x8AC
    s32 m_bUseScriptZoomValuePed;       // 0x8B0
    s32 m_bUseScriptZoomValueCar;       // 0x8B4
    s32 m_bWaitForInterpolToFinish;     // 0x8B8
    s32 m_bWantsToSwitchWidescreenOff;  // 0x8BC
    s32 m_bEnable1rstPersonCamCntrlsScript; // 0x8C0
    s32 m_bAllow1rstPersonWeaponsCamera; // 0x8C4
    s32 m_bFailedCullZoneTestPreviously; // 0x8C8
    u8 m_pad08CC[0x8D0 - 0x8CC];
    u8 m_uiTransitionState;             // 0x8D0
    u8 m_pad08D1[0x8D4 - 0x8D1];
    u32 m_uiTimeLastChange;             // 0x8D4
    u32 m_uiTimeTransitionStart;        // 0x8D8
    u32 m_uiTransitionDuration;         // 0x8DC
    u32 m_uiTransitionDurationTargetCoors; // 0x8E0
    s32 m_iWorkOutSpeedThisNumFrames;   // 0x8E4
    s32 m_iNumFramesSoFar;              // 0x8E8
    u8 m_pad08EC[0x8F0 - 0x8EC];       // 0x8EC..0x8EF
    s32 m_iZoneCullFrameNumWereAt;      // 0x8F0
    f32 CarZoomValue;                   // 0x8F4
    f32 CarZoomValueSmooth;             // 0x8F8
    f32 DistanceToWater;                // 0x8FC
    f32 m_fAlphaDuringInterPol;         // 0x900
    f32 m_fBetaDuringInterPol;          // 0x904
    f32 m_fBetaWhenInterPol;            // 0x908
    f32 m_fFOVWhenInterPol;             // 0x90C
    f32 m_fFOVSpeedAtStartInter;        // 0x910
    f32 m_fStartingAlphaForInterPol;    // 0x914
    f32 m_PedOrientForBehindOrInFront;  // 0x918
    f32 m_CameraAverageSpeed;           // 0x91C
    f32 m_CameraSpeedSoFar;             // 0x920
    f32 m_fCarZoomValueScript;          // 0x924
    f32 m_fNearClipScript;              // 0x928
    f32 m_fPedZoomValue;                // 0x92C
    f32 m_fPedZoomValueScript;          // 0x930
    f32 m_fPedZoomValueSmooth;          // 0x934
    f32 m_fPositionAlongSpline;         // 0x938
    f32 SoundDistUpAsRead;              // 0x93C
    f32 SoundDistUpAsReadOld;           // 0x940
    f32 m_fStartingFOVForInterPol;      // 0x944
    f32 m_fMouseAccelHorzntl;           // 0x948
    f32 m_fMouseAccelVertical;          // 0x94C
    f32 m_f3rdPersonCHairMultX;         // 0x950
    f32 m_f3rdPersonCHairMultY;         // 0x954
    s16 m_PlayerMode_Mode;              // 0x958
    u16 m_pad095A;                      // 0x95A
    u8 m_pad095C[0x960 - 0x95C];        // 0x95C..0x95F
    CVectorPad m_PreviousCameraPosition; // 0x960..0x96F
    CVectorPad m_cvecAimingTargetCoors; // 0x970..0x97F
    CVectorPad m_vecFixedModeVector;    // 0x980..0x98F
    CVectorPad m_vecFixedModeSource;    // 0x990..0x99F
    CVectorPad m_vecFixedModeUpOffSet;  // 0x9A0..0x9AF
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
    CVectorPad SourceDuringInter;               // 0xA60..0xA6F
    CVectorPad TargetDuringInter;               // 0xA70..0xA7F
    CVectorPad UpDuringInter;                   // 0xA80..0xA8F
    f32* m_arrPathArray[4];                      // 0xA90..0xA9F
    CMatrix m_cameraMatrix;                     // 0xAA0..0xADF
    CMatrix* m_pCameraMatrixRw;                 // 0xAE0
    u8 m_pad0AE4[0xAE8 - 0xAE4];                // 0xAE4..0xAE7
    u64 m_nCameraMatrixFlags;                   // 0xAE8..0xAEF
    u8 m_bFading;                               // 0xAF0
    u8 m_bFadeActive;                           // 0xAF1
    u8 m_pad0AF2[0xAF4 - 0xAF2];                // 0xAF2..0xAF3
    f32 m_fFLOATingFade;                        // 0xAF4
    s32 m_bGarageFixedCamPositionSet;           // 0xAF8
    s32 m_vecDoingSpecialInterPolation;         // 0xAFC
    s32 m_bScriptParametersSetForInterPol;      // 0xB00
    u8 m_bMusicFading;                          // 0xB04
    u8 m_bMusicFadeFinished;                    // 0xB05
    u8 m_pad0B06[0xB10 - 0xB06];                // 0xB06..0xB0F
    CPlaceable m_placeable;                     // 0xB10..0xB5F
    CVectorPad m_vecFrustumNormals[4];          // 0xB60..0xB9F
    f32 m_fFLOATingFadeMusic;                   // 0xBA0
    f32 m_fTimeToFadeOut;                       // 0xBA4
    f32 m_fTimeToFadeMusic;                     // 0xBA8
    f32 m_fFractionInterToStopMoving;           // 0xBAC
    f32 m_fFractionInterToStopCatchUp;          // 0xBB0
    f32 m_fFractionInterToStopMovingTarget;     // 0xBB4
    f32 m_fFractionInterToStopCatchUpTarget;    // 0xBB8
    f32 m_fScriptPercentageInterToStopMoving;   // 0xBBC
    f32 m_fScriptPercentageInterToCatchUp;      // 0xBC0
    u32 m_fScriptTimeForInterPolation;          // 0xBC4
    s16 m_iFadingDirection;                     // 0xBC8
    u8 m_pad0BCA[0x02];                         // 0xBCA..0xBCB
    s32 m_iModeObbeCamIsInForCar;               // 0xBCC
    s16 m_iModeToGoTo;                          // 0xBD0
    s16 m_iMusicFadingDirection;                // 0xBD2
    s16 m_iTypeOfSwitch;                        // 0xBD4
    u8 m_pad0BD6[0xBD8 - 0xBD6];
    CMBlur m_Blur;                              // 0xBD8..0xC0F

    inline const CVectorPad& GetPosition() const { return m_matrix.pos; }
    inline const CVectorPad& GetForward() const { return m_matrix.up; }
    void Init(void) __asm__("FUN_003775d0");
    void ClearPlayerWeaponMode(void) __asm__("FUN_00376b98");
    void DeleteCutSceneCamDataMemory(void) __asm__("FUN_00376c40");
    void DrawBordersForWideScreen(void) __asm__("FUN_00376ca0");
    void FinishCutscene(void) __asm__("FUN_00376e98");
    s32 GetArrPosForVehicleType(s32 appearance, s32* index) __asm__("FUN_00377560");
    bool IsItTimeForNewcam(s32 obbeMode, u32 time) __asm__("FUN_00377938");
    void Process(void) __asm__("FUN_00378dd8");
    void UpdateTargetEntity(void) __asm__("FUN_0037d928");
    void CamControl(void) __asm__("FUN_00372450");
    void ProcessFade(void) __asm__("FUN_0037b620");
    void ProcessMusicFade(void) __asm__("FUN_0037b778");
    void ProcessObbeCinemaCameraCar(void) __asm__("FUN_0037b938");
    void ProcessObbeCinemaCameraBoat(void) __asm__("FUN_0037bab8");
    void ProcessObbeCinemaCameraHeli(void) __asm__("FUN_0037bc38");
    void ProcessObbeCinemaCameraPed(void) __asm__("FUN_0037bdc0");
    void ProcessWideScreenOn(void) __asm__("FUN_0037bef0");
    void RenderMotionBlur(void) __asm__("FUN_0037bf10");
    void Restore(void) __asm__("FUN_0037bf30");
    void RestoreWithJumpCut(void) __asm__("FUN_0037c0e8");
    void SetTargetPosition(const CVectorPad& pos) __asm__("FUN_0037c2a0");
    void SetCameraDirectlyInFrontForFollowPed_CamOnAString(void) __asm__("FUN_0037c2c8");
    void SetCameraDirectlyBehindForFollowPed_CamOnAString(void) __asm__("FUN_0037c338");
    void StoreValuesDuringInterPol(CVectorPad& source, CVectorPad& target,
                                   CVectorPad& up, f32& fov) __asm__("FUN_0037d598");
    void SetPercentAlongCutScene(f32 percent) __asm__("FUN_0037c5e0");
    void SetRwCamera(void* pRwCamera) __asm__("FUN_0037c6d0");
    void SetWideScreenOn(void) __asm__("FUN_0037c7b8");
    void SetWideScreenOff(void) __asm__("FUN_0037c800");
    void SetZoomValueFollowPedScript(s16 dist) __asm__("FUN_0037c898");
    void SetZoomValueCamStringScript(s16 dist) __asm__("FUN_0037c8e8");
    void ProcessHighSpeedEffects(void) __asm__("FUN_0037df48");
    s32 TryToStartNewCamMode(s32 obbeMode) __asm__("FUN_0037e210");
    void SetCamPositionForFixedMode(const CVectorPad& pos, const CVectorPad& up) __asm__("FUN_0037c3a8");
    void SetFadeColour(u8 r, u8 g, u8 b) __asm__("FUN_0037c3f8");
    void SetNearClipScript(f32 nearClip) __asm__("FUN_0037c478");
    void SetNewPlayerWeaponMode(s16 mode) __asm__("FUN_0037c488");
    bool Using1stPersonWeaponMode(void) __asm__("FUN_0037c568");
    void SetParametersForScriptInterpolation(f32 stopMovingPercent, f32 catchUpPercent, u32 time) __asm__("FUN_0037c5b0");
    void CalculateDerivedValues(void) __asm__("FUN_0037b2c8");
    void UpdateWaterHeight(void) __asm__("FUN_0037d6f0");
    void TakeControl(CEntity* target, s16 mode, s16 typeOfSwitch, s32 controller) __asm__("FUN_0037dda0");
    void TakeControlNoEntity(const CVectorPad& fixedModeVector, s16 typeOfSwitch, s32 whoIsInControlOfTheCamera) __asm__("FUN_0037dea8");
    void TakeControlWithSpline(s16 typeOfSwitch) __asm__("FUN_0037df20");
    void SetAimingTargetCoors(const CVectorPad& target) __asm__("FUN_00381478");
    void StartTransition(s16 newMode);
    void Fade(f32 timeout, s16 direction) __asm__("FUN_00376d90");
    void CamShake(f32 strength, f32 x, f32 y, f32 z) __asm__("FUN_00376a28");
    u32 GetCutSceneFinishTime(void) __asm__("FUN_003773b0");
    u8 GetFading(void) __asm__("FUN_00377400");
    u8 GetJustSwitched(void) __asm__("FUN_00377410");
    u32 GetScreenFadeStatus(void) __asm__("FUN_00377418");
    CVectorPad* GetGameCamPosition(void) __asm__("FUN_00377460");
    s32 GetLookingLRBFirstPerson(void) __asm__("FUN_00377468");
    s32 GetLookDirection(void) __asm__("FUN_003774a8");
    s32 GetLookingForwardFirstPerson(void) __asm__("FUN_00377520");
    f32 GetPositionAlongSpline(void) __asm__("FUN_003775c8");
    void LoadPathSplines(f32* data) __asm__("FUN_00378d90");
    s32 Find3rdPersonCamTargetVector(f32 dist, const CVectorPad* pos, CVectorPad* source, CVectorPad* target) __asm__("FUN_00376ed8");
    f32 Find3rdPersonQuickAimPitch(void) __asm__("FUN_00377308");
    bool IsSphereVisible(f32 radius, const CVectorPad* pos, const CMatrix* mat) __asm__("FUN_003816f8");
};

extern "C" {
#if !defined(CCAMERA_NO_RAW_CAMERA_GLOBAL) && !defined(NON_MATCHING)
    extern CCamera D_006F44D0;
#endif
    extern CCamera TheCamera __asm__("D_006F44D0");
}

#endif /* CCAMERA_H */
