#ifndef CGARAGE_H
#define CGARAGE_H

#include "common.h"
#include "CVector.h"

class CEntity;
class CVehicle;

struct CSSVehicle {
    u8 m_pad00[0x80];                // 0x00..0x7F
    CVehicle* m_pVehicle;            // 0x80
};

enum eGarageState {
    GS_FULLYCLOSED = 0,
    GS_OPENED,
    GS_CLOSING,
    GS_OPENING,
    GS_OPENEDCONTAINSCAR,
    GS_CLOSEDCONTAINSCAR,
    GS_AFTERDROPOFF,
    GS_WAITINGFORCAR
};

struct CGarage {
    CEntity* m_pDoor1;               // 0x00
    CEntity* m_pDoor2;               // 0x04
    CVehicle* m_pSSTargetCar;        // 0x08
    CSSVehicle* m_pSSVehicle;        // 0x0C
    f32 m_fInfX;                     // 0x10
    f32 m_fSupX;                     // 0x14
    f32 m_fInfY;                     // 0x18
    f32 m_fSupY;                     // 0x1C
    f32 m_fDoor1X;                   // 0x20
    f32 m_fDoor1Y;                   // 0x24
    f32 m_fDoor2X;                   // 0x28
    f32 m_fDoor2Y;                   // 0x2C
    f32 m_fCorner1X;                 // 0x30
    f32 m_fCorner1Y;                 // 0x34
    f32 m_fInfZ;                     // 0x38
    u8 m_nMaxStoredCars;             // 0x3C
    u8 m_eGarageType;                // 0x3D
    u8 m_eGarageState;               // 0x3E
    u8 field_3F;                     // 0x3F
    s32 m_bClosingWithoutTargetCar;  // 0x40
    s32 m_nTargetModelIndex;         // 0x44
    s32 m_bResprayHappened;          // 0x48
    s32 m_nModelIndex;               // 0x4C
    u8 m_bDoor1IsDummy;              // 0x50
    u8 m_bDoor2IsDummy;              // 0x51
    u8 pad52[0x02];                  // 0x52
    s32 field_54;                    // 0x54
    s32 field_58;                    // 0x58
    s32 field_5C;                    // 0x5C
    s32 m_bRotatedDoor;              // 0x60
    s32 m_bDeactivated;              // 0x64
    f32 m_vDir1X;                    // 0x68
    f32 m_vDir1Y;                    // 0x6C
    f32 m_vDir2X;                    // 0x70
    f32 m_vDir2Y;                    // 0x74
    f32 m_fSupZ;                     // 0x78
    u8 pad7C[0x04];                  // 0x7C
    CVector m_vecSSGaragePos;        // 0x80
    f32 m_fSSGarageAngle;            // 0x8C
    f32 m_fDir1Len;                  // 0x90
    f32 m_fDir2Len;                  // 0x94
    u32 m_nTimeCrusherCraneActivated;// 0x98
    union {
        f32 m_fDoorPos2;             // 0x9C (legacy name used by garages.cpp)
        f32 m_fDoorPos;              // 0x9C
    };
    f32 m_fDoorHeight;               // 0xA0
    f32 m_fDoor1Z;                   // 0xA4
    f32 m_fDoor2Z;                   // 0xA8
    u32 m_nTimeToStartAction;        // 0xAC
    u8 field_B0;                     // 0xB0
    u8 padB1[0x03];                  // 0xB1
    CEntity* m_pTarget;              // 0xB4
    union {
        u8 field_B8;                 // 0xB8 (legacy name used by garages.cpp)
        u8 m_bInitialized;           // 0xB8
    };
    u8 padB9[0x03];                  // 0xB9
    s32 m_bSSGarageAcceptedVehicle;  // 0xBC
    s32 m_bLocked;                   // 0xC0
    u8 m_nSSGarageState;             // 0xC4
    u8 padC5[0x03];                  // 0xC5
    s32 m_bSSGarageStateChanging;    // 0xC8
    u8 padCC[0x04];                  // 0xCC
};

class CGarages {
public:
    static s32 hGarages __asm__("D_0048746C");
};

#endif
