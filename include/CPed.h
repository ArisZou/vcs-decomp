#ifndef CPED_H
#define CPED_H

#include "CPhysical.h"
#include "CWeapon.h"

class CVehicle;

class CPed : public CPhysical {
public:
    u8 m_pad160[0x144];         // 0x160..0x2A3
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
    u8 m_pad834[0x434];         // 0x834..0xC67
    f32 m_fMaxBreath;           // 0xC68
    u8 m_padC6C[0x64];          // 0xC6C..0xCCF
    f32 m_fBreath;              // 0xCD0

    inline CWeapon* GetWeapon() {
        return &m_Weapons[m_nActiveWeaponSlot];
    }

    bool PositionPedOutOfCollision();
    bool PositionAnyPedOutOfCollision();
    bool WarpPedToNearLeaderOffScreen();
    bool WarpPedToNearEntityOffScreen(CEntity* warpTo);
};

class CPlayerPed : public CPed {
public:
};

#endif /* CPED_H */
