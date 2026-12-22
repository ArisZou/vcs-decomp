#ifndef CAUTOMOBILE_H
#define CAUTOMOBILE_H

#include "CPhysical.h"
#include "CCollision.h"

class CPed;
class CVehicle;
class CObject;
class CFire;
struct CPtrListDoubleLink;
struct CPathNode;
struct RwRGBA;

enum eCarMission {
    MISSION_NONE = 0,
    MISSION_CRUISE,
    MISSION_RAMPLAYER_FARAWAY,
    MISSION_RAMPLAYER_CLOSE,
    MISSION_BLOCKPLAYER_FARAWAY,
    MISSION_BLOCKPLAYER_CLOSE,
    MISSION_BLOCKPLAYER_HANDBRAKESTOP,
    MISSION_WAITFORDELETION,
    MISSION_GOTOCOORDS,
    MISSION_GOTOCOORDS_STRAIGHT,
    MISSION_EMERGENCYVEHICLE_STOP,
    MISSION_STOP_FOREVER,
    MISSION_GOTOCOORDS_ACCURATE,
    MISSION_GOTO_COORDS_STRAIGHT_ACCURATE,
    MISSION_GOTOCOORDS_ASTHECROWSWIMS,
    MISSION_RAMCAR_FARAWAY,
    MISSION_RAMCAR_CLOSE,
    MISSION_BLOCKCAR_FARAWAY,
    MISSION_BLOCKCAR_CLOSE,
    MISSION_BLOCKCAR_HANDBRAKESTOP,
    MISSION_HELI_FLYTOCOORS,
    MISSION_ATTACKPLAYER,
    MISSION_PLANE_FLYTOCOORS,
    MISSION_HELI_LAND,
    MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1,
    MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_2,
    MISSION_BLOCKPLAYER_FORWARDANDBACK,
};

enum eVehicleAppearance {
    VEHICLE_APPEARANCE_NONE = 0,
    VEHICLE_APPEARANCE_CAR,
    VEHICLE_APPEARANCE_BIKE,
    VEHICLE_APPEARANCE_HELI,
    VEHICLE_APPEARANCE_BOAT,
    VEHICLE_APPEARANCE_PLANE,
};

struct tHandlingData {
    u8 m_pad00[0x48];               // 0x00..0x47
    f32 m_fEngineAcceleration;      // 0x48 (Transmission.fEngineAcceleration)
    u8 m_pad4C[0x08];               // 0x4C..0x53
    f32 m_fMaxCruiseVelocity;       // 0x54
    f32 m_fMaxReverseVelocity;      // 0x58
    s8 m_nEngineType;               // 0x5C
    u8 m_pad5D[0x03];               // 0x5D..0x5F
    f32 m_fBrakeDeceleration;       // 0x60
    f32 m_fBrakeBias;               // 0x64
    f32 m_fSteeringLock;            // 0x68
    f32 m_fTractionLoss;            // 0x6C
    f32 m_fTractionBias;            // 0x70
    f32 m_fSuspensionForceLevel;    // 0x74
    f32 m_fSuspensionDampingLevel;  // 0x78
    f32 m_fSuspensionUpperLimit;    // 0x7C
    f32 m_fSuspensionLowerLimit;    // 0x80
    f32 m_fSuspensionBias;          // 0x84
    f32 m_fSuspensionAntidiveMultiplier; // 0x88
    f32 m_fSeatOffsetDistance;      // 0x8C
    union {
        u8 m_pad90[0x04];           // 0x90..0x93
        u32 m_nMonetaryValue;       // 0x90..0x93
    };
    u8 m_nFrontLights;              // 0x94
    u8 m_nRearLights;               // 0x95
    u8 m_pad96[0x02];               // 0x96..0x97
    f32 m_fDragMult;                // 0x98
    u8 m_pad9C[0x04];               // 0x9C..0x9F
    CVectorPad m_vecCentreOfMass;   // 0xA0..0xAF
    u8 m_nPercentSubmerged;         // 0xB0
    u8 m_padB1[0x03];               // 0xB1..0xB3
    f32 m_fBuoyancy;                // 0xB4
    u8 m_padB8[0x04];               // 0xB8..0xBB
    f32 m_fMass;                    // 0xBC
    f32 m_fTurnMass;                // 0xC0
    f32 m_fTractionMultiplier;      // 0xC4
    f32 m_fCollisionDamageMultiplier; // 0xC8
    u32 m_nHandlingFlags;           // 0xCC..0xCF
    union {
        u32 m_nModelFlags;          // 0xD0..0xD3
        struct {
            u8 m_bIsVan : 1;        // 0xD0 bit 0
            u8 m_bIsBus : 1;        // 0xD0 bit 1
            u8 m_bLowVehicle : 1;   // 0xD0 bit 2
            u8 m_bIsBig : 1;        // 0xD0 bit 3
            u8 m_bRevBonnet : 1;    // 0xD0 bit 4
            u8 m_bHangingBoot : 1;  // 0xD0 bit 5
            u8 m_bTailgateBoot : 1; // 0xD0 bit 6
            u8 m_bNoSwingBoot : 1;  // 0xD0 bit 7
            u8 m_bNoDoors : 1;      // 0xD1 bit 0
        };
    };
};

struct tFlyingHandlingData {
    f32 m_fThrust;                  // 0x00
    f32 m_fThrustFallOff;           // 0x04
    f32 m_fYaw;                     // 0x08
    f32 m_fYawStab;                 // 0x0C
    f32 m_fSideSlip;                // 0x10
    f32 m_fRoll;                    // 0x14
    f32 m_fRollStab;                // 0x18
    f32 m_fPitch;                   // 0x1C
    f32 m_fPitchStab;               // 0x20
    f32 m_fFormLift;                // 0x24
    f32 m_fAttackLift;              // 0x28
    f32 m_fMoveRes;                 // 0x2C
    CVectorPad m_vecTurnRes;        // 0x30..0x3F
    CVectorPad m_vecSpeedRes;       // 0x40..0x4F
    f32 m_fGearUpR;                 // 0x50
    f32 m_fGearDownLiftMult;        // 0x54
    f32 m_fUnk58;                   // 0x58
};

enum tComponent {
    COMPONENT_DEFAULT = 0,
    COMPONENT_WHEEL_FRONT_LEFT,
    COMPONENT_WHEEL_FRONT_RIGHT,
    COMPONENT_WHEEL_REAR_LEFT,
    COMPONENT_WHEEL_REAR_RIGHT,
    COMPONENT_DOOR_BONNET,
    COMPONENT_DOOR_BOOT,
    COMPONENT_DOOR_FRONT_LEFT,
    COMPONENT_DOOR_FRONT_RIGHT,
    COMPONENT_DOOR_REAR_LEFT,
    COMPONENT_DOOR_REAR_RIGHT,
    COMPONENT_PANEL_FRONT_LEFT,
    COMPONENT_PANEL_FRONT_RIGHT,
    COMPONENT_PANEL_REAR_LEFT,
    COMPONENT_PANEL_REAR_RIGHT,
    COMPONENT_PANEL_WINDSCREEN,
    COMPONENT_BUMPER_FRONT,
    COMPONENT_BUMPER_REAR,
};

enum ePanels {
    VEHPANEL_FRONT_LEFT = 0,
    VEHPANEL_FRONT_RIGHT,
    VEHPANEL_REAR_LEFT,
    VEHPANEL_REAR_RIGHT,
    VEHPANEL_WINDSCREEN,
    VEHBUMPER_FRONT,
    VEHBUMPER_REAR,
};

enum ePanelStatus {
    PANEL_STATUS_OK = 0,
    PANEL_STATUS_SMASHED1,
    PANEL_STATUS_SMASHED2,
    PANEL_STATUS_MISSING,
};

enum eEngineStatus {
    ENGINE_STATUS_STEAM1 = 100,
    ENGINE_STATUS_STEAM2 = 150,
    ENGINE_STATUS_SMOKE = 200,
    ENGINE_STATUS_ON_FIRE = 225,
};

enum eLightStatus {
    LIGHT_STATUS_OK = 0,
    LIGHT_STATUS_BROKEN = 1,
};

enum eLights {
    VEHLIGHT_FRONT_LEFT = 0,
    VEHLIGHT_FRONT_RIGHT,
    VEHLIGHT_REAR_LEFT,
    VEHLIGHT_REAR_RIGHT,
};

enum eWheelStatus {
    WHEEL_STATUS_OK = 0,
    WHEEL_STATUS_BURST = 1,
    WHEEL_STATUS_MISSING = 2,
};

enum eDoorStatus {
    DOOR_STATUS_OK = 0,
    DOOR_STATUS_SMASHED = 1,
    DOOR_STATUS_SWINGING = 2,
    DOOR_STATUS_MISSING = 3,
};

struct CDamageManager {
    f32 m_fWheelDamageEffect; // 0x00 (0x3B0)
    u8 m_bSmashedDoorDoesntClose; // 0x04 (0x3B4)
    u8 m_nEngineStatus;       // 0x05 (0x3B5)
    u8 m_anWheelStatus[4];    // 0x06..0x09 (0x3B6..0x3B9)
    u8 m_anDoorStatus[6];     // 0x0A..0x0F (0x3BA..0x3BF)
    u32 m_nLightStatus;       // 0x10..0x13 (0x3C0..0x3C3)
    u32 m_nPanelStatus;       // 0x14..0x17 (0x3C4..0x3C7)
    u8 m_bDamaged;            // 0x18 (0x3C8)
    u8 m_pad19[7];            // 0x19..0x1F (0x3C9..0x3CF)

    s32 GetDoorStatus(s32 door) __asm__("FUN_003f4818");
    void SetDoorStatus(s32 door, s32 status) __asm__("FUN_003f47b0");
    bool GetComponentGroup(s32 component, u32* group, u8* subComp) __asm__("FUN_003f4600");
    void SetLightStatus(u32 light, u32 status) __asm__("FUN_003f4700");
    s32 GetLightStatus(s32 light) __asm__("FUN_003f4730");
    void SetPanelStatus(u32 panel, u32 status) __asm__("FUN_003f4748");
    s32 GetPanelStatus(s32 panel) __asm__("FUN_003f4778");
    s32 GetWheelStatus(s32 wheel) __asm__("FUN_003f47a0");
    void SetWheelStatus(s32 wheel, s32 status) __asm__("FUN_003f4790");
    void ResetDamageStatus(void) __asm__("FUN_003f46a8");
    u8 GetEngineStatus(void) __asm__("FUN_003f4848");
    void SetEngineStatus(s32 status) __asm__("FUN_003f4828");
    bool ApplyDamage(s32 component, f32 damage, f32 unused) __asm__("FUN_003f4980");
    bool ProgressDoorDamage(u8 door) __asm__("FUN_003f4850");
    bool ProgressPanelDamage(s32 panel) __asm__("FUN_003f48c0");
    bool ProgressWheelDamage(u8 wheel) __asm__("FUN_003f4920");
    bool ProgressEngineDamage(f32 unused) __asm__("FUN_003f48b0");
    void FuckCarCompletely(void) __asm__("FUN_003f4af8");
    void SetPlanePanelStatus(s32 panel, u32 status) __asm__("FUN_003f4bc0");
    s32 GetPlanePanelStatus(s32 panel) __asm__("FUN_003f4bf0");
    bool ProgressPlanePanelDamage(u8 panel) __asm__("FUN_003f4c08");
}; // 0x20 bytes

struct CDoor {
    f32 m_fAngle;             // 0x00
    f32 m_fPrevAngle;         // 0x04
    f32 m_fVelAngle;          // 0x08
    u8 m_pad0C[0x14];         // 0x0C..0x1F
    f32 m_fOpenAngle;         // 0x20
    f32 m_fClosedAngle;       // 0x24
    u8 m_nDirn;               // 0x28
    u8 m_nAxis;               // 0x29
    u8 m_nDoorState;          // 0x2A
    u8 m_pad2B[5];            // 0x2B..0x2F

    inline void Init(f32 minAngle, f32 maxAngle, u8 dirn, u8 axis) {
        m_fClosedAngle = minAngle;
        m_fOpenAngle = maxAngle;
        m_nDirn = dirn;
        m_nAxis = axis;
    }
}; // 0x30 bytes (verified: loop stride 0x30 * 6 = 0x120)

struct CAutoPilotPathNode {
    s16 m_nAttachedNode;            // 0x00
    s16 m_nLinkIndex;               // 0x02
    s8 m_nDirection;                // 0x04
    union {
        u8 m_pad05;                 // 0x05 (legacy alias)
        u8 m_nLane;                 // 0x05
    };
};

enum eCarTempAction {
    TEMPACT_NONE = 0,
    TEMPACT_WAIT = 1,
    TEMPACT_REVERSE = 2,
    TEMPACT_HANDBRAKETURNLEFT = 3,
    TEMPACT_HANDBRAKETURNRIGHT = 4,
    TEMPACT_HANDBRAKESTRAIGHT = 5,
    TEMPACT_TURNLEFT = 6,
    TEMPACT_TURNRIGHT = 7,
    TEMPACT_GOFORWARD = 8,
    TEMPACT_SWERVELEFT = 9,
    TEMPACT_SWERVERIGHT = 10,
};

enum eCarDrivingStyle {
    DRIVINGSTYLE_STOP_FOR_CARS = 0,
    DRIVINGSTYLE_SLOW_DOWN_FOR_CARS,
    DRIVINGSTYLE_AVOID_CARS,
    DRIVINGSTYLE_PLOUGH_THROUGH,
    DRIVINGSTYLE_STOP_FOR_CARS_IGNORE_LIGHTS,
};

enum eVehicleCreatedBy {
    RANDOM_VEHICLE = 1,
    MISSION_VEHICLE = 2,
    PARKED_VEHICLE = 3,
    PERMANENT_VEHICLE = 4,
};

enum eCarLock {
    CARLOCK_NOT_USED = 0,
    CARLOCK_UNLOCKED,
    CARLOCK_LOCKED,
    CARLOCK_LOCKOUT_PLAYER_ONLY,
    CARLOCK_LOCKED_PLAYER_INSIDE,
    CARLOCK_LOCKED_INITIALLY,
    CARLOCK_FORCE_SHUT_DOORS,
    CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED,
};

struct CAutoPilot {
    union {
        u8 m_pad00[0x20];           // 0x00..0x1F (0x180..0x19F)
        CPathNode* m_aPathFindNodesInfo[8]; // 0x00..0x1F (path-find node pointers)
    };
    CAutoPilotPathNode m_aPathNodeInfo[3]; // 0x20..0x31 (0x1A0..0x1B1)
    union {
        u8 m_pad32[0x06];           // 0x32..0x37 (0x1B2..0x1B7)
        CAutoPilotPathNode m_nextPathNode; // 0x32..0x37 (0x1B2..0x1B7)
    };
    CVehicle* m_pTargetCar;         // 0x38 (0x1B8)
    s16 m_nPathFindNodesCount;      // 0x3C..0x3D (0x1BC..0x1BD)
    u8 m_nSwitchDistance;           // 0x3E (0x1BE)
    u8 m_pad3F;                     // 0x3F (0x1BF)
    CVector m_vecDestinationCoors;  // 0x40..0x4B (0x1C0..0x1CB)
    union {
        u8 m_pad4C[0x48];           // 0x4C..0x93 (0x1CC..0x213)
        struct {
            u8 m_pad4C_0[0x24];     // 0x4C..0x6F (0x1CC..0x1EF)
            s32 m_nTimeEnteredCurve; // 0x70..0x73 (0x1F0..0x1F3)
            s32 m_nTimeToSpendOnCurrentCurve; // 0x74..0x77 (0x1F4..0x1F7)
            u32 m_nAntiReverseTimer; // 0x78..0x7B (0x1F8..0x1FB)
            u32 m_nTimeToStartMission; // 0x7C..0x7F (0x1FC..0x1FF)
            u32 m_nTimeTempAction;  // 0x80..0x83 (0x200..0x203)
            u32 m_pad84;            // 0x84..0x87 (0x204..0x207)
            f32 m_fMaxTrafficSpeed; // 0x88 (0x208)
            f32 m_fCruiseSpeedMultiplier; // 0x8C (0x20C)
            f32 m_fPositionAlongCurrentCurve; // 0x90 (0x210)
        };
    };
    s8 m_nDrivingStyle;             // 0x94 (0x214)
    u8 m_nCarMission;               // 0x95 (0x215)
    u8 m_nTempAction;               // 0x96 (0x216)
    s8 m_nCruiseSpeed;              // 0x97 (0x217)
    union {
        u64 m_nFlags;               // 0x98 (0x218)
        struct {
            u8 m_nCruiseSpeedMultiplierType; // 0x98 (0x218)
            u8 m_nUnk219;                   // 0x99 (0x219)
            u8 m_padFlags2_7[6];            // 0x9A..0x9F (0x21A..0x21F)
        };
        struct {
            u64 m_nPadFlags0_15 : 16;
            u64 m_bSlowedDownBecauseOfPeds : 1; // bit 16
            u64 m_bSlowedDownBecauseOfCars : 1; // bit 17
            u64 m_bStayInCurrentLevel : 1; // bit 18
            u64 m_bStayInFastLane : 1; // bit 19
            u64 m_bIgnorePathfinding : 1; // bit 20
            u64 m_nPadFlags21_63 : 43;
        };
    };

    inline CAutoPilotPathNode& GetPreviousPathNode(s32 slot) {
        return m_aPathNodeInfo[slot];
    }
    inline CAutoPilotPathNode& GetCurrentPathNode(s32 slot) {
        return (slot < 2) ? m_aPathNodeInfo[slot + 1] : m_nextPathNode;
    }

    void Init() __asm__("FUN_002d1120");
    void SetSwitchDistance(u8 distance) __asm__("FUN_002d1e68");
}; // 0xA0 bytes (0x180..0x21F)

class CVehicle : public CPhysical {
public:
    void* m_pHandlingData;          // 0x160
    void* m_pFlyingHandlingData;    // 0x164
    void* m_pHandling168;           // 0x168
    void* m_pBikeHandlingData;      // 0x16C
    void* m_pUnk170;                // 0x170
    union {
        void* m_pUnk174;                // 0x174
        f32 m_fAudioVelocityChange;     // 0x174
    };
    f32 m_fGasPedalAudio;           // 0x178
    u8 m_pad17C[0x04];              // 0x17C..0x17F
    CAutoPilot AutoPilot;           // 0x180..0x21F
    u32 m_nUnk220;                  // 0x220..0x223
    union {
        u8 m_aColIndices1[4];       // 0x224..0x227
        u32 m_nColIndices1_32;      // 0x224..0x227
    };
    u8 m_aColIndices2[4];           // 0x228..0x22B
    u8 m_nVariationA;               // 0x22C
    u8 m_nVariationB;               // 0x22D
    u16 m_nAlarmState;              // 0x22E..0x22F
    s16 m_nRouteSeed;               // 0x230..0x231
    union {
        u8 m_nUnk232;               // 0x232
        u8 m_nNumGettingIn;         // 0x232
    };
    u8 m_nGettingInDoorFlags;       // 0x233
    u8 m_nDoorOpenFlags;            // 0x234
    u8 m_nMaxPassengers;            // 0x235
    u8 m_pad236[0x1A];              // 0x236..0x24F
    CEntity* m_pCurGroundEntity;    // 0x250..0x253
    CFire* m_pCarFire;              // 0x254..0x257
    f32 m_fSteerAngle;              // 0x258
    union {
        f32 m_fUnk25C;              // 0x25C
        f32 m_fGasPedal;            // 0x25C
    };
    union {
        u64 m_nFlags260;            // 0x260
        f32 m_fBrakePedal;          // 0x260..0x263
        struct {
            u32 m_nFlags260Lo;      // 0x260..0x263
            u8 m_nVehicleCreatedBy; // 0x264
            u8 m_pad265[3];         // 0x265..0x267
        };
        struct {
            u64 m_nFlags260Pad0_39 : 40;
            u64 m_bIsLawEnforcer : 1; // 0x260 bit 40
            u64 m_bIsAmbulanceOnDuty : 1; // 0x260 bit 41
            u64 m_bIsFireTruckOnDuty : 1; // 0x260 bit 42
            u64 m_bIsLocked : 1;     // 0x260 bit 43
            u64 m_bEngineOn : 1;     // 0x260 bit 44
            u64 m_bUnk45 : 1;        // 0x260 bit 45 (handbrake)
            u64 m_bLightsOn : 1;     // 0x260 bit 46
            u64 m_bFreebies : 1;     // 0x260 bit 47
            u64 m_bIsVan : 1;        // 0x260 bit 48
            u64 m_bIsBus : 1;        // 0x260 bit 49
            u64 m_bIsBig : 1;        // 0x260 bit 50
            u64 m_bLowVehicle : 1;   // 0x260 bit 51
            u64 m_bComedyControls : 1; // 0x260 bit 52
            u64 m_bWarnedPeds : 1;   // 0x260 bit 53
            u64 m_nFlags260Pad54 : 1;
            u64 m_bExtendedRange : 1; // 0x260 bit 55
            u64 m_bTakeLessDamage : 1; // 0x260 bit 56
            u64 m_bIsDamaged : 1;       // 0x260 bit 57
            u64 m_nFlags260Pad58 : 1;   // 0x260 bit 58
            u64 m_bFadeOut : 1;         // 0x260 bit 59
            u64 m_bIsBeingCarJacked : 1; // 0x260 bit 60
            u64 m_bCreateRoadBlockPeds : 1; // 0x260 bit 61
            u64 m_bCanBeDamaged : 1; // 0x260 bit 62
            u64 m_bUsingSpecialColModel : 1; // 0x260 bit 63
        };
    };
    union {
        u64 m_nFlags268;            // 0x268
        struct {
            u32 m_nFlags268Lo;      // 0x268..0x26B
            s8 m_nGettingInFlags;   // 0x26C
            u8 m_nGettingOutFlags;  // 0x26D
            u16 m_nUnk26E;          // 0x26E..0x26F
        };
        struct {
            u64 m_bFixedColour : 1;         // 0x268 bit 0
            u64 m_nFlags268Pad1_3 : 3;
            u64 m_bVehicleColProcessed : 1; // 0x268 bit 4
            u64 m_nFlags268Pad5_7 : 3;
            u64 m_bUnk268_8 : 1;            // 0x268 bit 8 (heli tilt/hover mode)
            u64 m_bAudioChangingGear : 1; // 0x268 bit 9
            u64 m_bIsDrowning : 1;   // 0x268 bit 10
            u64 m_bTyresDontBurst : 1; // 0x268 bit 11
            u64 m_nFlags268Pad12 : 1;
            u64 m_bRestingOnPhysical : 1; // 0x268 bit 13
            u64 m_bParking : 1;      // 0x268 bit 14
            u64 m_bCanPark : 1;      // 0x268 bit 15
            u64 m_nFlags268Pad16 : 1;
            u64 m_bWaterTight : 1;   // 0x268 bit 17
            u64 m_bMoreResistantToDamage : 1; // 0x268 bit 18
            u64 m_nFlags268Pad19_20 : 2;
            u64 m_bSirenOrAlarm : 1;  // 0x268 bit 21
            u64 m_nFlags268Pad22_28 : 7;
            u64 m_bVehicleTouchingWater : 1; // 0x268 bit 29
            u64 m_nFlags268Pad30_63 : 34;
        };
    };
    union {
        u8 m_nUnk270;               // 0x270
        u8 m_numPedsUseItAsCover;   // 0x270
    };
    u8 m_nAmmoInClip;               // 0x271 (used by boat guns)
    u8 m_nRoadblockType;            // 0x272
    u8 m_bGarageTurnedLightsOff;    // 0x273
    f32 m_fWheelSpin;               // 0x274..0x277
    f32 m_fMaxHealth;               // 0x278..0x27B
    union {
        f32 m_fUnk27C;              // 0x27C..0x27F
        f32 m_fHealth;              // 0x27C..0x27F
    };
    f32 m_fEngineEnergy;            // 0x280
    f32 m_fChangeGearTime;          // 0x284
    u32 m_nSetPieceExtendedRangeTime; // 0x288
    u32 m_nGunFiringTime;           // 0x28C..0x28F (last time when gun on vehicle was fired)
    u32 m_nTimeOfDeath;             // 0x290..0x293
    CEntity* m_pBlowUpEntity;       // 0x294
    f32 m_fMapObjectHeightAhead;    // 0x298..0x29B
    f32 m_fMapObjectHeightBehind;   // 0x29C..0x29F
    union {
        s32 m_nDoorLock;            // 0x2A0
        s32 m_nCreatedBy;           // legacy alias (same field)
    };
    union {
        u8 m_pad2A4[0x04];          // 0x2A4..0x2A7
        u32 m_nUnk2A4;              // 0x2A4..0x2A7
    };
    CEntity* m_pLastDamageEntity;   // 0x2A8..0x2AB
    union {
        u8 m_pad2AC[0x04];          // 0x2AC..0x2AF
        struct {
            u16 m_nUnk2AC;          // 0x2AC..0x2AD
            u16 m_nTimeBlocked;     // 0x2AE..0x2AF
        };
    };
    s16 m_nBombTimer;               // 0x2B0..0x2B1
    u8 m_pad2B2[0x02];              // 0x2B2..0x2B3
    s32 m_nCarHornTimer;            // 0x2B4..0x2B7
    u8 m_nCarHornPattern;           // 0x2B8
    u8 m_nCurrentGear;              // 0x2B9
    u8 m_nRadioStation;             // 0x2BA
    union {
        u8 m_pad2BB[0x03];          // 0x2BB..0x2BD
        struct {
            u8 m_nUnk2BB;           // 0x2BB
            u8 m_nUnk2BC;           // 0x2BC
            u8 m_nUnk2BD;           // 0x2BD
        };
    };
    u8 m_nUnk2BE;                   // 0x2BE
    u8 m_nUnk2BF;                   // 0x2BF
    union {
        u64 m_nFlags2C0;                // 0x2C0
        struct {
            u8 m_pad2C0;                // 0x2C0
            u8 m_nCarHornDelay;         // 0x2C1
            u8 m_pad2C2;                // 0x2C2
            u8 m_nComedyControlState;   // 0x2C3
            u32 m_pad2C4;               // 0x2C4..0x2C7
        };
    };
    union {
        u8 m_pad2C8[0x04];          // 0x2C8..0x2CB
        u32 m_nUnk2C8;              // 0x2C8..0x2CB
    };
    u16* m_pUnk2CC;                 // 0x2CC
    u8 m_pad2D0[0x30];              // 0x2D0..0x2FF
    f32 m_fUnk300;                  // 0x300..0x303 (poly[0].valid)
    u8 m_pad304[0x3C];              // 0x304..0x33F
    f32 m_fUnk340;                  // 0x340..0x343 (poly[1].valid)
    u8 m_pad344[0x0C];              // 0x344..0x34F

    inline CStoredCollPoly* GetStoredCollPolys() {
        return reinterpret_cast<CStoredCollPoly*>(m_pad2D0);
    }
    inline CStoredCollPoly& GetStoredCollPoly(s32 index) {
        return GetStoredCollPolys()[index];
    }

    f32 m_fSteerInput;              // 0x350
    union {
        u32 m_nUnk354;              // 0x354
        s32 m_vehType;              // 0x354
    };
    union {
        u32 m_nUnk358;              // 0x358
        f32 m_fGasPedal358;         // 0x358
    };
    union {
        u32 m_nUnk35C;              // 0x35C..0x35F
        u32 m_bSuperBrake;          // 0x35C..0x35F
    };
    u32 m_nUnk360;                  // 0x360..0x363
    u8 m_pad364[0x0C];              // 0x364..0x36F
    CVectorPad m_vecUnk370;         // 0x370..0x37F
    s8 m_currentColour1;            // 0x380
    s8 m_currentColour2;            // 0x381
    u8 m_pad382[0x02];              // 0x382..0x383
    CPed* m_pDriver;                // 0x384
    void* m_apPassengers[8];        // 0x388..0x3A7
    u8 m_pad3A8[0x08];              // 0x3A8..0x3AF

    inline CVehicle() {}
    CVehicle(u8 CreatedBy) __asm__("FUN_003e5ff8");
    void Destroy(s32 inChrg) __asm__("FUN_003e66f8");
    bool CanBeDeleted(void) __asm__("FUN_003e69f0");
    static f32 ProcessWheelRotation(f32 radius, s32 state, const CVectorPad& fwd, const CVectorPad& speed) __asm__("FUN_003e6b68");
    void ProcessWheel(f32 thrust, f32 brake, f32 adhesion,
                      const CVectorPad& wheelFwd, const CVectorPad& wheelRight,
                      const CVectorPad& wheelContactSpeed, const CVectorPad& wheelContactPoint,
                      s32 wheelsOnGround, s8 wheelId, f32* wheelSpeed,
                      s32* wheelState, s16 wheelStatus) __asm__("FUN_003e6c18");
    void ProcessBikeWheel(f32 thrust, f32 brake, f32 adhesion, f32 destabTraction,
                          const CVectorPad& wheelFwd, const CVectorPad& wheelRight,
                          const CVectorPad& wheelContactSpeed, const CVectorPad& wheelContactPoint,
                          s32 wheelsOnGround, s8 wheelId, f32* wheelSpeed,
                          s32* wheelState, s32 special, s16 wheelStatus) __asm__("FUN_003e7618");
    s32 FindTyreNearestPoint(f32 x, f32 y) __asm__("FUN_003e7ef8");
    bool CanBeDamagedBy(CEntity* damager, s32 weaponType, u8* out) __asm__("FUN_003e7fc0");
    void InflictDamage(CEntity* damagedBy, s32 weaponType, f32 damage, const CVectorPad* pos) __asm__("FUN_003e80a0");
    void ProcessDelayedExplosion(void) __asm__("FUN_003e86d0");
    bool AddPassenger(CPed* passenger) __asm__("FUN_003e87c0");
    bool AddPassenger(CPed* passenger, u8 seat) __asm__("FUN_003e8930");
    void RemovePassenger(CPed* passenger) __asm__("FUN_003e8ab8");
    void SetDriverWithFreebies(CPed* driver) __asm__("FUN_003e8c40");
    void RemoveDriver() __asm__("FUN_003e8f50");
    CPed* SetUpDriver() __asm__("FUN_003e90e8");
    CPed* SetupPassenger(s32 seat) __asm__("FUN_003e91b0");
    bool IsPassenger(CPed* ped) __asm__("FUN_003e9418");
    bool IsPassenger(s32 modelIndex) __asm__("FUN_003e9498");
    bool IsDriver(CPed* ped) __asm__("FUN_003e9520");
    void MakeNonDraggedPedsLeaveVehicle(CPed* ped1, CPed* ped2, CPed** player, CPed** cop) __asm__("FUN_003ef018");
    static void HeliDustGenerate(f32 radius, f32 ground, CVehicle* heli, u32 rnd) __asm__("FUN_003ef3b8");
    s32 GetVehicleAppearance() __asm__("FUN_003e6938");
    void SetModelIndex(u32 modelIndex) __asm__("FUN_003e6998");
    s32 TestAndClearFlag26() __asm__("FUN_003e6be8");
    void SetDriver(CPed* driver) __asm__("FUN_003f3918");
    CPed* CVehicle_GetPassenger(s32 idx) __asm__("FUN_003f3968");
    CPed* GetPassenger(s32 idx) { return CVehicle_GetPassenger(idx); }
    void SetPassenger(s32 idx, CPed* ped) __asm__("FUN_003f3978");
    inline void BlowUpCar(CEntity* culprit) {
        ((void (*)(CVehicle*, CEntity*))((void**)m_vtable)[0xA8 / 4])(this, culprit);
    }
    inline void BlowUpCar(CEntity* culprit, s32 bRemote) {
        ((void (*)(CVehicle*, CEntity*, s32))((void**)m_vtable)[0xA8 / 4])(this, culprit, bRemote);
    }
    s32 CanPedJumpOutCar() {
        return ((s32 (*)(CVehicle*))((void**)m_vtable)[0xD0 / 4])(this);
    }

    inline void ProcessControlInputs(u8 pad) {
        ((void (*)(CVehicle*, u8))((void**)m_vtable)[0x7C / 4])(this, pad);
    }
    inline void GetComponentWorldPosition(s32 component, CVectorPad& pos) {
        ((void (*)(CVehicle*, s32, CVectorPad*))((void**)m_vtable)[0x80 / 4])(this, component, &pos);
    }
    inline bool IsComponentPresent(s32 component) {
        return ((s32 (*)(CVehicle*, s32))((void**)m_vtable)[0x84 / 4])(this, component) != 0;
    }
    inline bool IsDoorFullyOpenVirtual(s32 door) {
        return ((s32 (*)(CVehicle*, s32))((void**)m_vtable)[0x94 / 4])(this, door) != 0;
    }
    inline bool IsDoorMissingVirtual(s32 door) {
        return ((s32 (*)(CVehicle*, s32))((void**)m_vtable)[0x9C / 4])(this, door) != 0;
    }
    inline bool IsOpenTopCarVirtual() {
        return ((s32 (*)(CVehicle*))((void**)m_vtable)[0xA0 / 4])(this) != 0;
    }
    inline s32 GetAnimGroupIdVirtual() {
        return ((s32 (*)(CVehicle*))((void**)m_vtable)[0xC0 / 4])(this);
    }
    void StartPedEnterCarAnim(CPed* ped, s32 door) __asm__("FUN_003efd28");
    void PlayPedDoorCloseAnim(CPed* ped) __asm__("FUN_003f04c8");
    void PlayPedDoorOpenAnim(CPed* ped) __asm__("FUN_003f07f8");
    CPed* RemoveOccupant(u32 weaponType, u8 direction, CPed* ped, s32 bGetBackOn) __asm__("FUN_003f0a58");
    inline void BurstTyre(u8 wheel, s32 bBurst) {
        ((void (*)(CVehicle*, u8, s32))((void**)m_vtable)[44])(this, wheel, bBurst);
    }
    inline f32 GetHeightAboveRoad() {
        return ((f32 (*)(CVehicle*))((void**)m_vtable)[0xC4 / 4])(this);
    }
    inline bool IsRoomForPedToLeaveCar(u32 component, CVectorPad* doorOffset) {
        return ((bool (*)(CVehicle*, u32, CVectorPad*))((void**)m_vtable)[0xB4 / 4])(this, component, doorOffset) != 0;
    }
    s32 IsDriver(s32 modelIndex) __asm__("FUN_003e9540");
    void KillPedsInVehicle(void) __asm__("FUN_003e9568");
    s32 HasAnyPassenger(void) __asm__("FUN_003e9700");
    s32 IsOpenTopVehicle(void) __asm__("FUN_003e9768");
    bool IsVehicleAllowed(void) __asm__("FUN_003e9840");
    bool IsUpsideDown(void) __asm__("FUN_003e9878");
    bool IsOnItsSide(void) __asm__("FUN_003e98c8");
    bool CanPedOpenLocks(CPed* ped) __asm__("FUN_003e9930");
    bool CanDoorsBeDamaged(void) __asm__("FUN_003e99a8");
    bool CanPedEnterCar(void) __asm__("FUN_003e99d0");
    bool CanPedExitCar(bool jumpExit) __asm__("FUN_003e9ad8");
    bool CanPedJumpOutCarBase(void) __asm__("FUN_003e9d68");
    bool IsVehicleNormal(void) __asm__("FUN_003ea040");
    bool IsLawEnforcementVehicle(void) __asm__("FUN_003ea160");
    bool ShufflePassengersToMakeSpace(void) __asm__("FUN_003ea1a0");
    void ExtinguishCarFire(void) __asm__("FUN_003ea548");
    void FlyingControl(f32 steerLR, f32 steerUD, f32 unused, f32 throttle, s32 flightModel) __asm__("FUN_003ea6c8");
    s32 DoBladeCollision(f32 radius, f32 damageMultiplier, CVectorPad* pos, CMatrix* matrix, s16 rotorType) __asm__("FUN_003eda48");
    s32 BladeColSectorList(f32 radius, f32 damageMultiplier, CPtrListDoubleLink* list, CColModel* rotorColModel,
                           CMatrix* matrix, const CVectorPad* worldPos, CColPoint* colPoints,
                           CVectorPad* turnSpeed, s16 rotorType) __asm__("FUN_003ee308");
    void UpdateClumpAlpha(void) __asm__("FUN_003eee68");
    bool IsClearToDriveAway(void) __asm__("FUN_003eeee0");
    void GetBikeDoorPosition(CVectorPad& out, const CVectorPad& doorOffset, const CVectorPad& doorPos) __asm__("FUN_003f1b80");
    static void SetRotorMatrix(f32 p1, f32 p2, RwFrame* frame, const CVectorPad* dir, s32 flip) __asm__("FUN_003f1fa8");
    static void SetComponentRotation(f32 angle, RwFrame* frame, s32 axis, s32 reset) __asm__("FUN_003f2380");
    void AddWaterSplashes(f32 deltaVolume, const RwRGBA* jetColor, const RwRGBA* splashColor) __asm__("FUN_003f29d8");
    u8 ChooseVehicleColour(void) __asm__("FUN_003f3398");
    f32 GetHeightAboveGround(void) __asm__("FUN_003f3410");
    void BumpPedUnderWheel(const CVectorPad* pos) __asm__("FUN_003f34f0");
    void InitRadioStation(void) __asm__("FUN_003f3790");
    s32 GetNumPassengers(void) __asm__("FUN_003f39f0");
}; // 0x3B0 bytes

bool IsVehiclePointerValid(CVehicle* pVehicle) __asm__("FUN_003e9fb0");
void DestroyVehicleAndDriverAndPassengers(CVehicle* pVehicle) __asm__("FUN_003e9ec8");
f32 GetFlyingHeightLimit(f32 height, s32 unused, s32 flightModel) __asm__("FUN_003ea618");

class CAutomobile : public CVehicle {
public:
    CDamageManager m_damageManager; // 0x3B0..0x3CF
    CDoor m_aDoors[6];              // 0x3D0..0x4EF
    void* m_aCarNodes[29];          // 0x4F0..0x563
    u8 m_pad564[0x0C];              // 0x564..0x56F
    CColPoint m_aWheelColPoints[4]; // 0x570..0x66F
    f32 m_aWheelSuspHeights[4];     // 0x670..0x67F
    f32 m_aWheelSuspHeightsPrev[4]; // 0x680..0x68F
    f32 m_aWheelTimer[4];           // 0x690..0x69F
    f32 m_fUnk6A0;                  // 0x6A0
    f32 m_fUnk6A4;                  // 0x6A4
    f32 m_fUnk6A8;                  // 0x6A8
    union {
        f32 m_aWheelRot[4];            // 0x6AC..0x6BB
        s32 m_aWheelSkidmarkType[4];   // 0x6AC..0x6BB
    };
    union {
        f32 m_aWheelSpeed[4];          // 0x6BC..0x6CB
        s32 m_aWheelSkidmarkBloody[4]; // 0x6BC..0x6CB
    };
    union {
        u8 m_pad6CC[0x10];             // 0x6CC..0x6DB
        s32 m_aWheelSkidmarkUnk[4];    // 0x6CC..0x6DB
    };
    union {
        f32 m_aWheelSkid[4];           // 0x6DC..0x6EB
        f32 m_aWheelRotation[4];       // 0x6DC..0x6EB
    };
    f32 m_aWheelPosition[4];        // 0x6EC..0x6FB
    f32 m_aWheelSkidUnk[3];         // 0x6FC..0x707
    union {
        u64 m_nAutomobileFlags;     // 0x708..0x70F
        struct {
            u64 m_nAutomobileFlagsPad0_39 : 40;
            u64 m_nBombType : 3;    // 0x708 bits 40..42
            u64 m_bTaxiLight : 1;   // 0x708 bit 43
            u64 m_bDriverLastFrame : 1; // 0x708 bit 44
            u64 m_bBigWheels : 1;   // 0x708 bit 45
            u64 m_bNotDamagedUpsideDown : 1; // 0x708 bit 46
            u64 m_nAutomobileFlagsPad47 : 1;
            u64 m_bStuckInSand : 1; // 0x708 bit 48
            u64 m_bHeliDestroyed : 1; // 0x708 bit 49
            u64 m_nAutomobileFlagsPad50_63 : 14;
        };
    };
    union {
        u32 m_nUnk710;              // 0x710
        void* m_pBombRigger;        // 0x710
    };
    union {
        u16 m_nUnk714;              // 0x714
        u16 m_doingBurnout;         // 0x714
    };
    u16 m_nHydraulicTimer;          // 0x716
    u32 m_nBusDoorTimerEnd;         // 0x718
    u32 m_nBusDoorTimerStart;       // 0x71C
    f32 m_aWheelSuspSpringLen[4];   // 0x720..0x72F
    f32 m_aWheelSuspLineLen[4];     // 0x730..0x73F
    f32 m_fHeightAboveRoad;         // 0x740
    f32 m_fTraction;                // 0x744
    f32 m_fTireTemperature;         // 0x748
    f32 m_fOrientation;             // 0x74C
    union {
        u32 m_nUnk750;              // 0x750
        f32 m_fPlaneSteer;          // 0x750
    };
    f32 m_fVelocityChangeForAudio;  // 0x754
    f32 m_aRandom[6];               // 0x758..0x76F
    union {
        u32 m_nUnk770;              // 0x770
        f32 m_fFireBlowUpTimer;     // 0x770
    };
    union {
        u32 m_aUnk774[4];           // 0x774..0x783
        CEntity* m_aGroundPhysical[4]; // 0x774..0x783
    };
    u8 m_pad784[0x0C];              // 0x784..0x78F
    CVectorPad m_aGroundOffset[4];  // 0x790..0x7CF
    union {
        u32 m_nUnk7D0;              // 0x7D0
        CEntity* m_pSetOnFireEntity; // 0x7D0
    };
    f32 m_fUnk7D4;                  // 0x7D4
    f32 m_fUnk7D8;                  // 0x7D8
    f32 m_fUnk7DC;                  // 0x7DC
    f32 m_fUnk7E0;                  // 0x7E0
    union {
        f32 m_fUnk7E4;              // 0x7E4
        f32 m_fHeliOrientation;     // 0x7E4
    };
    s32 m_nUnk7E8;                  // 0x7E8
    union {
        u32 m_nUnk7EC;              // 0x7EC
        f32 m_fUnk7EC;              // 0x7EC
    };
    u8 m_nUnk7F0;                   // 0x7F0
    u8 m_pad7F1[3];                 // 0x7F1..0x7F3
    union {
        u32 m_nUnk7F4;              // 0x7F4
        f32 m_fPropellerRotation;   // 0x7F4
    };
    u8 m_pad7F8[4];                 // 0x7F8..0x7FB
    union { u8 m_nUnk7FC; u8 m_nWheelsOnGround; };       // 0x7FC
    union { u8 m_nUnk7FD; u8 m_nDriveWheelsOnGround; };  // 0x7FD
    union { u8 m_nUnk7FE; u8 m_nDriveWheelsOnGroundPrev; }; // 0x7FE
    u8 m_pad7FF;                    // 0x7FF
    u32 m_nUnk800;                  // 0x800
    union {
        u32 m_aUnk804[4];           // 0x804..0x813
        s32 m_aWheelState[4];       // 0x804..0x813
    };
    u8 m_pad814[0x0C];              // 0x814..0x81F

    inline bool IsRealHeli() const {
        return (((tHandlingData*)m_pHandlingData)->m_nModelFlags & 0x2000000) != 0;
    }
    inline void GetComponentWorldPosition(s32 component, CVectorPad& pos) {
        ((void (*)(CAutomobile*, s32, CVectorPad*))((void**)m_vtable)[0x80 / 4])(this, component, &pos);
    }
    inline void OpenDoor(s32 component, s32 door, f32 openRatio) {
        ((void (*)(CAutomobile*, s32, s32, f32))((void**)m_vtable)[0x88 / 4])(this, component, door, openRatio);
    }
    CAutomobile* Construct(s32 id, u8 createdBy, s32 bSetupSuspension) __asm__("FUN_001337f0");
    void OpenDoorInternal(s32 component, s32 door, f32 openRatio) __asm__("FUN_00135b68");
    void ProcessOpenDoorInternal(u32 component, u32 anim, f32 time) __asm__("FUN_00135f90");
    inline void ProcessOpenDoor(s32 component, s32 anim, f32 time) {
        ((void (*)(CAutomobile*, s32, s32, f32))((void**)m_vtable)[0x8C / 4])(this, component, anim, time);
    }
    inline s32 IsDoorReady(s32 door) {
        return ((s32 (*)(CAutomobile*, s32))((void**)m_vtable)[0x90 / 4])(this, door);
    }
    inline s32 IsDoorClosed(s32 door) {
        return ((s32 (*)(CAutomobile*, s32))((void**)m_vtable)[0x98 / 4])(this, door);
    }
    inline s32 IsDoorMissingV(s32 door) {
        return ((s32 (*)(CAutomobile*, s32))((void**)m_vtable)[0x9C / 4])(this, door);
    }
    inline void RemoveWheel(s32 component) {
        ((void (*)(CAutomobile*, s32))((void**)m_vtable)[0xD8 / 4])(this, component);
    }
    bool IsDoorMissing(s32 door) __asm__("FUN_003f9c40");
    s32 AddWheelDirtAndWater(CColPoint* colpoint, u32 belowEffectSpeed) __asm__("FUN_001419d0");
    void BurstTyre(u8 wheel, s32 applyForces) __asm__("FUN_0014dd60");
    void Fix(void) __asm__("FUN_0014df68");
    void ScanForCrimes(void) __asm__("FUN_0014e3e0");
    void ProcessHornForTraffic(void) __asm__("FUN_0014e370");
    void BlowUpCar(CEntity* culprit) __asm__("FUN_0014d070");
    bool IsRoomForPedToLeaveCar(u32 component, CVectorPad* doorOffset) __asm__("FUN_0014e508");
    bool SetUpWheelColModel(CColModel* colModel) __asm__("FUN_0014d788");
    s32 RcbanditCheckHitWheels(void);
    s32 RcbanditCheck1CarWheels(CPtrListDoubleLink& list) __asm__("FUN_0014ee68");
    CPed* KnockPedOutCar(s32 weapon, u16 door, CPed* ped);
    void VehicleDamage(f32 impulse, u16 damagedPiece) __asm__("FUN_00136c10");
    void SetBusDoorTimer(u32 duration, u8 type) __asm__("FUN_0014fda8");
    void ProcessAutoBusDoors(void);
    void ProcessAutoPilotRoute(void) __asm__("FUN_001544e8");
    void ProcessBoatPropulsion(void) __asm__("FUN_00153f30");
    void ProcessBuoyancy(void) __asm__("FUN_00138b68");
    void ProcessControl(void) __asm__("FUN_0013a0a0");
    void Render(void);
    void PreRender(void) __asm__("FUN_00141fe8");
    void PlaceOnRoadProperly(void);
    void PopBoot(void);
    void PopBootUsingPhysics(void) __asm__("FUN_00152338");
    void CloseBoot(void);
    void CloseBonnet(void);
    void CloseAllDoors(void) __asm__("FUN_00152908");
    void BlowUpCarsInPath(void) __asm__("FUN_00151928");
    void dmgDrawCarCollidingParticles(f32 amount, const CVectorPad* pos);
    s32 ProcessEntityCollision(CEntity* ent, CColPoint* colpoints);
    void ProcessSwingingDoor(s32 component, s32 door);
    void ProcessControlInputs(u8 pad) __asm__("FUN_0014ca80");
    void DoHoverSuspensionRatios(void);
    void Teleport(const CVectorPad& pos) __asm__("FUN_001402d8");
    void ResetSuspension(void) __asm__("FUN_00140af0");
    void ClearGroundPhysical(CEntity* entity) __asm__("func_0014D760");
    void SetTaxiLight(bool on) __asm__("FUN_0014e228");
    CObject* RemoveBonnetInPedCollision(void) __asm__("FUN_00140a38");
    void AddDamagedVehicleParticles(void) __asm__("FUN_00140b28");
    void SetupSuspensionLines(void);
    CObject* SpawnFlyingComponent(s32 component, u32 type) __asm__("FUN_00138280");
    void TellHeliToGoToCoors(f32 x, f32 y, f32 z, u8 speed) __asm__("FUN_00137c78");
    void TellPlaneToGoToCoors(f32 x, f32 y, f32 z, u8 speed) __asm__("FUN_00137d80");
    bool IsDoorReadyInternal(s32 door) __asm__("FUN_00136688");
    bool IsDoorFullyOpenInternal(s32 door) __asm__("FUN_00136748");
    void SetBumperDamage(s32 component, s32 panel, bool noFlyingComponents) __asm__("FUN_00137e28");
    void SetDoorDamage(s32 component, s32 door, bool noFlyingComponents) __asm__("FUN_00137ff8");
    void SetPanelDamage(s32 component, s32 panel, bool noFlyingComponents) __asm__("FUN_00137ee0");
    void SetComponentVisibility(RwFrame* frame, u32 flags) __asm__("FUN_003f2340");
    void TankControl(void) __asm__("FUN_00150c90");
    void ForkliftControl(void) __asm__("FUN_00150078");
    void HydraulicControl(void);
    void ProcessCarWheelPair(s32 leftWheel, s32 rightWheel, f32 steerAngle,
                             CVectorPad* contactSpeeds, CVectorPad* contactPoints,
                             f32 traction, f32 acceleration, f32 brake, bool bFront)
        __asm__("FUN_00152e18");
}; // 0x820 bytes

enum eDoors {
    DOOR_BONNET = 0,
    DOOR_BOOT = 1,
    DOOR_FRONT_LEFT = 2,
    DOOR_FRONT_RIGHT = 3,
    DOOR_REAR_LEFT = 4,
    DOOR_REAR_RIGHT = 5,
};

enum tWheelState {
    WHEEL_STATE_NORMAL = 0,
    WHEEL_STATE_SPINNING,
    WHEEL_STATE_SKIDDING,
    WHEEL_STATE_FIXED,
};

enum eCarNodes {
    CAR_WHEEL_RF = 2,
    CAR_WHEEL_RM = 3,
    CAR_WHEEL_RB = 4,
    CAR_WHEEL_LF = 5,
    CAR_WHEEL_LM = 6,
    CAR_WHEEL_LB = 7,
    CAR_DOOR_RF = 8,
    CAR_DOOR_RR = 9,
    CAR_DOOR_LF = 10,
    CAR_DOOR_LR = 11,
    CAR_BUMP_FRONT = 12,
    CAR_BUMP_REAR = 13,
    CAR_WING_RF = 14,
    CAR_WING_LF = 15,
    CAR_WING_RR = 16,
    CAR_WING_LR = 17,
    CAR_BONNET = 18,
    CAR_BOOT = 19,
    CAR_WINDSCREEN = 20,
};

enum {
    CAR_DOOR_FLAG_LF = 0x1,
    CAR_DOOR_FLAG_LR = 0x2,
    CAR_DOOR_FLAG_RF = 0x4,
    CAR_DOOR_FLAG_RR = 0x8,
};

enum eCarPieces {
    CAR_PIECE_BONNET = 1,
    CAR_PIECE_BOOT,
    CAR_PIECE_BUMP_FRONT,
    CAR_PIECE_BUMP_REAR,
    CAR_PIECE_DOOR_LF,
    CAR_PIECE_DOOR_RF,
    CAR_PIECE_DOOR_LR,
    CAR_PIECE_DOOR_RR,
    CAR_PIECE_WING_LF,
    CAR_PIECE_WING_RF,
    CAR_PIECE_WING_LR,
    CAR_PIECE_WING_RR,
    CAR_PIECE_WHEEL_LF,
    CAR_PIECE_WHEEL_RF,
    CAR_PIECE_WHEEL_LR,
    CAR_PIECE_WHEEL_RR,
    CAR_PIECE_WINDSCREEN,
};

#endif /* CAUTOMOBILE_H */
