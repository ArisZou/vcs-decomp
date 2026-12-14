#ifndef CPED_H
#define CPED_H

#include "CPhysical.h"
#include "CWeapon.h"

class CPed : public CPhysical {
public:
    u8 m_pad160[0x384];         // 0x160..0x4E3
    f32 m_fHealth;              // 0x4E4
    f32 m_fArmour;              // 0x4E8
    u8 m_pad4EC[0x88];          // 0x4EC..0x573
    CWeapon m_Weapons[13];      // 0x574..0x6DF
    u8 m_pad6E0[0xA9];          // 0x6E0..0x788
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
};

class CPlayerPed : public CPed {
public:
};

#endif /* CPED_H */
