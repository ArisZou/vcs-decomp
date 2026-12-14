#ifndef CWEAPON_H
#define CWEAPON_H

#include "common.h"

struct CWeapon {
    s32 unk0;
    s32 m_eWeaponType;
    s32 m_eWeaponState;
    s32 m_nAmmoInClip;
    s32 m_nAmmoTotal;
    u32 m_nTimer;
    s32 m_bAddRotOffset;
};

struct CWeaponInfo {
    s32 m_nWeaponType;           // 0x00
    s32 m_eWeaponFire;           // 0x04
    f32 m_fRange;                // 0x08
    u8 m_pad0C[0x08];            // 0x0C..0x13
    s32 m_nAmountofAmmunition;   // 0x14
    s32 m_nDamage;               // 0x18
    u8 m_pad1C[0x44];            // 0x1C..0x5F
    s32 m_nModelId;              // 0x60
    s32 m_nModelId2;             // 0x64
    s32 m_nWeaponSlot;           // 0x68
};

#endif /* CWEAPON_H */
