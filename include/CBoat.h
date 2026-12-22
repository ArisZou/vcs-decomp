#ifndef CBOAT_H
#define CBOAT_H

#include "CAutomobile.h"

struct tBoatHandlingData {
    f32 m_fThrustY;                  // 0x00
    f32 m_fThrustZ;                  // 0x04
    f32 m_fThrustAppZ;               // 0x08
    f32 m_fAqPlaneForce;             // 0x0C
    f32 m_fAqPlaneLimit;             // 0x10
    f32 m_fAqPlaneOffset;            // 0x14
    f32 m_fWaveAudioMult;            // 0x18
    f32 m_fLookLRBehindCamHeight;    // 0x1C
    CVectorPad m_vecMoveRes;         // 0x20..0x2F
    CVectorPad m_vecTurnRes;         // 0x30..0x3F
    f32 m_aVolumeDistribution[9];    // 0x40..0x63
    u8 m_pad64[0x0C];                // 0x64..0x6F
    CVectorPad m_vecMaxDimAdjust;    // 0x70..0x7F (x/y scale, z offset)
    CVectorPad m_vecMinDimAdjust;    // 0x80..0x8F (x/y scale, z offset)
    f32 m_fSplashSizeMult;           // 0x90
    f32 m_fSplashMoveSpeedMult;      // 0x94
    f32 m_fSplashUpSpeedMult;        // 0x98
    f32 m_fSplashRightSpeedMult;     // 0x9C
    f32 m_fSplashFrontMult;          // 0xA0
    f32 m_fSplashSideOffset;         // 0xA4
    f32 m_fSplashVerticalOffset;     // 0xA8
};

enum eBoatNodes {
    BOAT_MOVING = 1,
    BOAT_WINDSCREEN = 2,
    BOAT_RUDDER = 3,
    BOAT_FLAP_LEFT = 4,
    BOAT_FLAP_RIGHT = 5,
    BOAT_REARFLAP_LEFT = 6,
    BOAT_REARFLAP_RIGHT = 7,
    BOAT_SKIMMER_ENGINE_LEFT = 9,
    BOAT_SKIMMER_ENGINE_RIGHT = 10,
    NUM_BOAT_NODES = 13,
};

class CBoat : public CVehicle {
public:
    f32 m_fMovingRotation;          // 0x3B0
    f32 m_fMovingSpeed;             // 0x3B4
    s32 m_boat_unused1;             // 0x3B8
    RwFrame* m_aBoatNodes[13];      // 0x3BC..0x3EF
    CDoor m_boom;                   // 0x3F0..0x41F
    tBoatHandlingData* pBoatHandling; // 0x420
    union {
        u8 m_nBoatFlags;            // 0x424
        struct {
            u8 bBoatInWater : 1;
            u8 bPropellerInWater : 1;
            u8 m_bIsAnchored : 1;
            u8 m_nBoatFlagsPad : 5;
        };
    };
    union {
        u8 m_bUnk425;               // 0x425
        u8 m_nOutOfWaterCounter;
    };
    u16 m_pad426;                   // 0x426..0x427
    union {
        s32 m_nUnk428;              // 0x428
        f32 m_fSkimmerWakeLevel;
    };
    f32 m_fOrientation;             // 0x42C
    u32 m_nPoliceShoutTimer;        // 0x430
    s32 m_nUnk434;                  // 0x434
    f32 m_fDamage;                  // 0x438
    CEntity* m_pSetOnFireEntity;    // 0x43C
    f32 m_fSkimmerThingTimer;       // 0x440
    s32 m_nUnk444;                  // 0x444
    u8 m_bUnk448;                   // 0x448
    u8 m_pad449[3];                 // 0x449..0x44B
    union {
        s32 m_nUnk44C;              // 0x44C
        f32 m_fSinkOffset;          // 0x44C (temporary buoyancy sink offset)
    };
    CVectorPad m_vecUnk450;         // 0x450..0x45F
    s32 m_nUnk460;                  // 0x460
    u8 m_pad464[0x18];              // 0x464..0x47B
    union {
        s32 m_nUnk47C;              // 0x47C
        f32 m_fAccelerate;
    };
    union {
        s32 m_nUnk480;              // 0x480
        f32 m_fBrake;
    };
    union {
        s32 m_nUnk484;              // 0x484
        f32 m_fSteeringLeftRight;
    };
    u8 m_pad488[4];                 // 0x488..0x48B
    f32 m_fVolumeUnderWater;        // 0x48C
    f32 m_fPrevVolumeUnderWater;    // 0x490
    u8 m_pad494[0x0C];              // 0x494..0x49F

    void ProcessControlInputs(u8 pad) __asm__("FUN_0019f728");
    void ProcessControl() __asm__("FUN_0019fda0");
    void UpdateSkimmerBuoyancy(s32 applyForces) __asm__("FUN_001a3150");
    void Teleport(const CVectorPad& pos) __asm__("FUN_001a3498");
    void ApplyWaterResistance() __asm__("FUN_001a3650");
    void BlowUpCar(CEntity* culprit) __asm__("FUN_001a3ac8");
    void VehicleDamage(f32 impulse, u16 damagedPiece) __asm__("FUN_001a5648");
    CBoat* Construct(s32 modelIndex, u8 createdBy) __asm__("FUN_0019c200");
    void SetModelIndex(u32 modelIndex) __asm__("FUN_0019c5b0");
    void SetupModelNodes() __asm__("FUN_0019c5e0");
    void GetComponentWorldPosition(s32 component, CVector4* pos) __asm__("FUN_0019c628");
    void PreRender() __asm__("FUN_0019c690");
    void Render() __asm__("FUN_0019ecc8");
    void RenderWaterOutPolys() __asm__("FUN_0019ed50");
    void ProcessPedEnterExit(CPed* ped, s32 door) __asm__("FUN_001a4548");
    void KnockOccupantsOff() __asm__("FUN_001a4b20");
    void DamageOccupants() __asm__("FUN_001a4c50");
    bool IsRoomForPedToLeaveCar(u32 component, CVectorPad* doorOffset) __asm__("FUN_001a5068");
};

#endif /* CBOAT_H */
