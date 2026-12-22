#ifndef CBIKE_H
#define CBIKE_H

#include "CAutomobile.h"
#include "CCollision.h"

class CPed;

struct tBikeHandlingData {
    f32 fLeanFwdCOM;                // 0x00
    f32 fLeanFwdForce;              // 0x04
    f32 fLeanBakCOM;                // 0x08
    f32 fLeanBackForce;             // 0x0C
    f32 fMaxLean;                   // 0x10
    f32 fFullAnimLean;              // 0x14
    f32 fDesLean;                   // 0x18
    f32 fSpeedSteer;                // 0x1C
    f32 fSlipSteer;                 // 0x20
    f32 fNoPlayerCOMz;              // 0x24
    f32 fWheelieAng;                // 0x28
    f32 fStoppieAng;                // 0x2C
    f32 fWheelieSteer;              // 0x30
    f32 fWheelieStabMult;           // 0x34
    f32 fStoppieStabMult;           // 0x38
};

struct CBikeRiderAnimState {
    s32 m_nBikeAnimType;            // 0x00
    f32 m_fWheelAngle;              // 0x04
    f32 m_fLeanLRAngle;             // 0x08
    f32 m_fLeanLRAngle2;            // 0x0C
    f32 m_fLeanInput;               // 0x10
    f32 m_fPedLeanAmountLR;         // 0x14
    f32 m_fPedLeanAmountUD;         // 0x18
};

class CBike : public CVehicle {
public:
    s32 m_bLeanMatrixClean;         // 0x3B0
    u8 m_pad3B4[0x0C];              // 0x3B4..0x3BF
    CPlaceable m_sLeanMatrix;       // 0x3C0..0x40F
    CVectorPad m_vecAvgSurfaceNormal; // 0x410..0x41F
    CVectorPad m_vecAvgSurfaceRight;  // 0x420..0x42F
    union {
        f32 m_fUnk430;              // 0x430
        void* m_pBikeHandlingData;  // 0x430
        tBikeHandlingData* m_pBikeHandling; // 0x430
    };
    u8 m_anWheelStatus[2];          // 0x434..0x435
    u8 m_pad436[0x0A];              // 0x436..0x43F
    CColPoint m_aWheelColPoints[4]; // 0x440..0x53F
    f32 m_afWheelSuspHeights[4];    // 0x540..0x54F
    f32 m_afWheelSuspHeightsPrev[4];// 0x550..0x55F
    f32 m_afWheelTimer[4];          // 0x560..0x56F
    union {
        f32 m_fUnk570;              // 0x570
        f32 m_bike_unused1;         // 0x570
    };
    union {
        f32 m_afUnk574[2];          // 0x574..0x57B
        s32 m_anWheelSkidmarkType[2]; // 0x574..0x57B
    };
    union {
        f32 m_afUnk57C[2];          // 0x57C..0x583
        s32 m_abWheelSkidmarkBloody[2]; // 0x57C..0x583
    };
    union {
        f32 m_afUnk584[2];          // 0x584..0x58B
        s32 m_abWheelSkidmarkUnk[2];// 0x584..0x58B
    };
    u32 m_nUnk58C;                  // 0x58C (0x588..0x58F is u64 m_nBikeFlags)
    union {
        f32 m_afUnk590[2];          // 0x590..0x597
        f32 m_afWheelRotation[2];   // 0x590..0x597
    };
    union {
        f32 m_afUnk598[2];          // 0x598..0x59F
        f32 m_afWheelSpeed[2];      // 0x598..0x59F
    };
    f32 m_afWheelPosition[2];       // 0x5A0..0x5A7
    f32 m_afWheelBasePosition[2];   // 0x5A8..0x5AF
    f32 m_afSuspensionSpringLength[4]; // 0x5B0..0x5BF
    f32 m_afSuspensionLineLength[4];   // 0x5C0..0x5CF
    union {
        f32 m_fUnk5D0;              // 0x5D0
        f32 m_fHeightAboveRoad;     // 0x5D0
    };
    union {
        f32 m_fUnk5D4;              // 0x5D4
        f32 m_fTraction;            // 0x5D4
    };
    union {
        CVector m_vecUnk5D8;        // 0x5D8..0x5E3
        struct {
            f32 m_fRearForkLength;  // 0x5D8
            f32 m_fFrontForkY;      // 0x5DC
            f32 m_fFrontForkZ;      // 0x5E0
        };
    };
    union {
        f32 m_fUnk5E4;              // 0x5E4
        f32 m_fFrontForkSlope;      // 0x5E4
    };
    union {
        u64 m_nFlags5E8;                // 0x5E8..0x5EF
        struct {
            u8 m_nUnk5E8;               // 0x5E8
            u8 m_nUnk5E9;               // 0x5E9
            u8 m_nUnk5EA;               // 0x5EA
            u8 m_pad5EB[5];             // 0x5EB..0x5EF
        };
        struct {
            u64 m_nFlags5E8Pad0_50 : 51; // 0x5E8..0x5EE
            u64 m_bDriverLastFrame : 1;  // 0x5EE bit 3
            u64 m_nBombType : 4;         // 0x5EE bits 4..7
            u64 m_nFlags5E8Pad56_63 : 8; // 0x5EF
        };
    };
    union {
        f32 m_fUnk5F0;              // 0x5F0
        CEntity* m_pBombRigger;     // 0x5F0
    };
    union {
        u16 m_nUnk5F4;              // 0x5F4
        u16 m_doingBurnout;         // 0x5F4
    };
    u16 m_nUnk5F6;                  // 0x5F6
    union {
        f32 m_fUnk5F8;              // 0x5F8
        f32 m_fTireTemperature;     // 0x5F8
    };
    union {
        f32 m_fUnk5FC;              // 0x5FC
        f32 m_fBrakeDestabilization;// 0x5FC
    };
    union {
        f32 m_fUnk600;              // 0x600
        f32 m_fVelocityChangeForAudio; // 0x600
    };
    union {
        f32 m_fUnk604;              // 0x604
        f32 m_fFireBlowUpTimer;     // 0x604
    };
    union {
        f32 m_afUnk608[4];          // 0x608..0x617
        CPhysical* m_aGroundPhysical[4]; // 0x608..0x617
    };
    u8 m_pad618[0x08];              // 0x618..0x61F
    CVectorPad m_aWheelColPos[4];   // 0x620..0x65F
    union {
        f32 m_fUnk660;              // 0x660
        CEntity* m_pSetOnFireEntity;// 0x660
    };
    union {
        f32 m_fUnk664;              // 0x664
        s32 m_nWaterSplashSoundPlayed; // 0x664
    };
    union {
        u8 m_nUnk668;               // 0x668
        u8 m_nWheelsOnGround;       // 0x668
    };
    union {
        u8 m_nUnk669;               // 0x669
        u8 m_nDriveWheelsOnGround;  // 0x669
    };
    union {
        u8 m_nUnk66A;               // 0x66A
        u8 m_nDriveWheelsOnGroundPrev; // 0x66A
    };
    u8 m_nUnk66B;                   // 0x66B
    union {
        f32 m_fUnk66C;              // 0x66C
        f32 m_fGasPedalAudio;       // 0x66C
    };
    union {
        f32 m_afUnk670[2];          // 0x670..0x677
        s32 m_anWheelState[2];      // 0x670..0x677
    };
    union {
        CBikeRiderAnimState m_riderAnimState; // 0x678..0x693
        struct {
            s32 m_nBikeAnimType;    // 0x678
            f32 m_fWheelAngle;      // 0x67C
            f32 m_fLeanLRAngle;     // 0x680
            f32 m_fLeanLRAngle2;    // 0x684
            f32 m_fLeanInput;       // 0x688
            f32 m_fPedLeanAmountLR; // 0x68C
            f32 m_fPedLeanAmountUD; // 0x690
        };
    };
    void* m_aBikeNodes[10];         // 0x694..0x6BB
    u32 m_nUnk6BC;                  // 0x6BC

    inline u64& BikeFlags64() { return *(u64*)((u8*)this + 0x588); }
    inline u64& BikeFlags420() { return *(u64*)((u8*)this + 0x420); }

    CBike* Construct(s32 modelIndex, u8 createdBy) __asm__("FUN_00335298");
    void Destroy(s32 inChrg) __asm__("FUN_00335a20");
    void SetModelIndex(u32 modelIndex) __asm__("FUN_00335ab0");
    void SetupModelNodes(void) __asm__("FUN_00335ae0");
    void SetupSuspensionLines(void) __asm__("FUN_00335b28");
    void GetComponentPosition(s32 nodeIdx, CVectorPad* out) __asm__("FUN_00336100");
    void ReduceHornCounter(void) __asm__("FUN_00336ca0");
    void ProcessBuoyancy(void) __asm__("FUN_00336cb8");
    void ProcessControl(void) __asm__("FUN_00337208");
    s32 ProcessEntityCollision(CEntity* ent, CColPoint* colPoints) __asm__("FUN_00343fa8");
    void ProcessControlInputs(u8 pad) __asm__("FUN_00344360");
    bool SetUpWheelColModel(CColModel* colModel) __asm__("FUN_00344af8");
    void BurstTyre(u8 tyre, bool applyForces) __asm__("FUN_00344d28");
    void PlayCarHorn(void) __asm__("FUN_003450d0");
    void Teleport(const CVectorPad& pos) __asm__("FUN_0033d388");
    void ResetSuspension(void) __asm__("FUN_0033d548");
    void AddDamagedVehicleParticles(void) __asm__("FUN_0033d5a0");
    s32 AddWheelDirtAndWater(CColPoint* colpoint, u32 belowEffectSpeed) __asm__("FUN_0033dca0");
    void PreRender(void) __asm__("FUN_0033f010");
    void SetComponentRotation(s32 component, CVector rotation);
    void CalculateLeanMatrix(void) __asm__("FUN_00345200");
    bool IsRoomForPedToLeaveCar(s32 component, CVectorPad* doorOffset) __asm__("FUN_00345828");
    void PedAnimAlignCB(CPed* ped, s32 door) __asm__("FUN_00345e08");
    void AddJumpOnAnimation(CPed* ped) __asm__("FUN_00346680");
    s32 IsMovingFastWithoutDriver(void) __asm__("FUN_00346908");
}; // 0x6C0 bytes

class CBmx : public CBike {
public:
    f32 m_fUnk6C0;                  // 0x6C0
    f32 m_fUnk6C4;                  // 0x6C4
    f32 m_fUnk6C8;                  // 0x6C8
    f32 m_fUnk6CC;                  // 0x6CC
    f32 m_fUnk6D0;                  // 0x6D0
    f32 m_fUnk6D4;                  // 0x6D4
    union {
        f32 m_fUnk6D8;              // 0x6D8
        f32 m_fWheelBase;           // 0x6D8
    };
    union {
        f32 m_fUnk6DC;              // 0x6DC
        f32 m_fPedalOffsetRatio;    // 0x6DC
    };
    union {
        f32 m_fUnk6E0;              // 0x6E0
        s32 m_nUnk6E0;              // 0x6E0
    };
    u8 m_pad6E4[0x0C];              // 0x6E4..0x6EF

    CBmx(s32 modelIndex, u8 createdBy) __asm__("FUN_0024ebc8");
    void Destroy(s32 inChrg) __asm__("FUN_0024ed78");
    void ProcessControl(void) __asm__("FUN_0024edd0");
    s32 ProcessControlSwitch(s32* pFlags, s32 bInit) __asm__("FUN_0024ee20");
    void ProcessRiderAnims(CPed* driver, s32 unused = 0) __asm__("FUN_0024fcd8");
    void PreRender(void) __asm__("FUN_00250bf0");
    f32 GetUnk00252F80(void) __asm__("func_00252F80");
    void BlowUpCar(CEntity* culprit) __asm__("FUN_00252f98");
}; // 0x6F0 bytes

#endif /* CBIKE_H */
