#ifndef CPED_H
#define CPED_H

#include "CPhysical.h"
#include "CWeapon.h"

class CVehicle;

class CPed : public CPhysical {
public:
    u8 m_pad160[0x68];          // 0x160..0x1C7
    u64 m_nPedFlags0;           // 0x1C8..0x1CF
    union {
        u64 m_nPedFlags;        // 0x1D0..0x1D7
        struct {
            u64 m_nPedFlagsPad0_45 : 46;
            u64 bDonePositionOutOfCollision : 1; // 0x1D0 bit 46
            u64 m_nPedFlagsPad47_61 : 15;
            u64 bStayInArea : 1;                 // 0x1D0 bit 62 (0x4000000000000000)
            u64 m_nPedFlagsPad63 : 1;
        };
    };
    union {
        u64 m_nPedFlags2;       // 0x1D8..0x1DF
        struct {
            u64 m_nPedFlags2Pad0_3 : 4;
            u64 bMoveAreaFlag : 1;               // 0x1D8 bit 4 (0x10)
            u64 bHitMoveArea : 1;                // 0x1D8 bit 5 (0x20)
            u64 m_nPedFlags2Pad6_63 : 58;
        };
    };
    u8 m_pad1E0[0xA0];          // 0x1E0..0x27F
    s32 m_prevObjective;        // 0x280..0x283
    u8 m_pad284[0x20];          // 0x284..0x2A3
    CPed* m_leader;             // 0x2A4
    u8 m_pad2A8[0x1D8];         // 0x2A8..0x47F
    CVehicle* m_pMyVehicle;     // 0x480
    CVehicle* m_pLastVehicle;   // 0x484
    u8 m_pad488[0x5C];          // 0x488..0x4E3
    f32 m_fHealth;              // 0x4E4
    f32 m_fArmour;              // 0x4E8
    u8 m_pad4EC[0x88];          // 0x4EC..0x573
    CWeapon m_Weapons[10];      // 0x574..0x68B
    u8 m_pad68C[0x34];          // 0x68C..0x6BF
    u32 m_leaveCarTimer;        // 0x6C0
    u8 m_pad6C4[0xC5];          // 0x6C4..0x788
    s8 m_nActiveWeaponSlot;     // 0x789
    u8 m_pad78A[0xA6];          // 0x78A..0x82F
    f32 m_fSprintStamina;       // 0x830
    u8 m_pad834[0x24];          // 0x834..0x857
    CEntity* m_attachedTo;      // 0x858..0x85B
    u8 m_pad85C[0x48];          // 0x85C..0x8A3
    s32 m_objective;            // 0x8A4..0x8A7
    u8 m_pad8A8[0x0C];          // 0x8A8..0x8B3
    f32 m_fAreaMinX;            // 0x8B4
    f32 m_fAreaMinY;            // 0x8B8
    f32 m_fAreaMaxX;            // 0x8BC
    f32 m_fAreaMaxY;            // 0x8C0
    s32 m_nPedState;            // 0x8C4..0x8C7
    u8 m_pad8C8[0x08];          // 0x8C8..0x8CF
    s32 m_nWaitTimer;           // 0x8D0..0x8D3
    u8 m_pad8D4[0x1E];          // 0x8D4..0x8F1
    u16 m_vehDoor;              // 0x8F2..0x8F3
    u8 m_pad8F4[0x374];         // 0x8F4..0xC67
    f32 m_fMaxBreath;           // 0xC68
    u8 m_padC6C[0x64];          // 0xC6C..0xCCF
    f32 m_fBreath;              // 0xCD0

    inline CWeapon* GetWeapon() {
        return &m_Weapons[m_nActiveWeaponSlot];
    }

    bool PositionPedOutOfCollision();
    bool PositionPedOutOfCollisionFallback();
    bool PositionAnyPedOutOfCollision();
    bool WarpPedToNearLeaderOffScreen();
    bool WarpPedToNearEntityOffScreen(CEntity* warpTo);
    void SetObjective(s32 newObj);
    void ClearObjective();
};

class CPlayerPed : public CPed {
public:
};

#endif /* CPED_H */
