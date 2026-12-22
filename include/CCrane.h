#ifndef CCRANE_H
#define CCRANE_H

#include "common.h"
#include "CVector.h"
#include "CPed.h"

class CEntity;
class CVehicle;
struct CPtrListDoubleLink;

struct CCrane {
    enum CraneState {
        IDLE = 0,
        GOING_TOWARDS_TARGET = 1,
        LIFTING_TARGET = 2,
        GOING_TOWARDS_TARGET_ONLY_HEIGHT = 3,
        ROTATING_TARGET = 4,
        DROPPING_TARGET = 5
    };
    enum CraneStatus {
        NONE = 0,
        ACTIVATED = 1,
        DEACTIVATED = 2
    };

    CEntity* m_pCraneEntity;       // 0x00
    CEntity* m_pHook;              // 0x04
    f32 m_fPickupX1;               // 0x08
    f32 m_fPickupX2;               // 0x0C
    f32 m_fPickupY1;               // 0x10
    f32 m_fPickupY2;               // 0x14
    CVector m_vecDropoffTarget;    // 0x18..0x23
    f32 m_fDropoffHeading;         // 0x24
    f32 m_fPickupAngle;            // 0x28
    f32 m_fDropoffAngle;           // 0x2C
    f32 m_fPickupDistance;         // 0x30
    f32 m_fDropoffDistance;        // 0x34
    f32 m_fPickupHeight;           // 0x38
    f32 m_fDropoffHeight;          // 0x3C
    f32 m_fHookAngle;              // 0x40
    f32 m_fHookOffset;             // 0x44
    f32 m_fHookHeight;             // 0x48
    CVector m_vecHookInitPos;      // 0x4C..0x57
    CVector m_vecHookCurPos;       // 0x58..0x63
    CVector2D m_vecHookVelocity;   // 0x64..0x6B
    CVehicle* m_pVehiclePickedUp;  // 0x6C
    u32 m_nTimeForNextCheck;       // 0x70
    u8 m_nCraneStatus;             // 0x74
    u8 m_nCraneState;              // 0x75
    u8 m_nVehiclesCollected;       // 0x76
    u8 pad77;                      // 0x77
    s32 m_bIsCrusher;              // 0x78
    s32 m_bIsMilitaryCrane;        // 0x7C
    s32 m_bWasMilitaryCrane;       // 0x80
    s32 m_bIsTop;                  // 0x84
    u8 m_nSavedCraneStatus;        // 0x88
    u8 m_nSavedCraneState;         // 0x89
    u8 pad8A[2];                   // 0x8A..0x8B

    void Update() __asm__("FUN_0025f570");
    bool RotateCarriedCarProperly() __asm__("FUN_00260398");
    void FindCarInSectorList(CPtrListDoubleLink* pList) __asm__("FUN_00260610");
    bool DoesCranePickUpThisCarType(s32 model) __asm__("FUN_00260848");
    bool GoTowardsTarget(f32 rot, f32 ext, f32 hookZ, f32 speed) __asm__("FUN_00260a90");
    bool GoTowardsHeightTarget(f32 fTargetHeight, f32 fSpeedMultiplier) __asm__("FUN_00260ca8");
    void FindParametersForTarget(f32 x, f32 y, f32 z, f32* pAngle, f32* pDistance, f32* pHeight) __asm__("FUN_00260d10");
    void CalcHookCoordinates(f32* pX, f32* pY, f32* pZ) __asm__("FUN_00260df8");
    void SetHookMatrix() __asm__("FUN_00260e90");
}; // 0x8C bytes

class CCranes {
public:
    static bool IsThisCarBeingCarriedByAnyCrane(CVehicle* pVehicle) __asm__("FUN_00261280");
    static bool IsThisCarBeingTargettedByAnyCrane(CVehicle* pVehicle) __asm__("FUN_002612e8");
};

#endif
