#ifndef CWEAPON_H
#define CWEAPON_H

#include "common.h"
#include "CVector.h"

struct CWeapon {
    s32 unk0;
    s32 m_eWeaponType;
    s32 m_eWeaponState;
    s32 m_nAmmoInClip;
    s32 m_nAmmoTotal;
    u32 m_nTimer;
    s32 m_bAddRotOffset;

    bool IsTypeMelee() __asm__("FUN_002cea70");
};

struct CWeaponInfo;

struct CWeaponInfoData {
    s32 m_nCount;                // 0x00
    CWeaponInfo* m_pInfos;       // 0x04
};

struct CWeaponInfo {
    union {
        s32 m_nWeaponType;       // 0x00
        u32 m_nFlags;            // 0x00
    };
    s32 m_eWeaponFire;           // 0x04
    f32 m_fRange;                // 0x08
    u32 m_nFiringRate;           // 0x0C
    u32 m_nReload;               // 0x10
    s32 m_nAmountofAmmunition;   // 0x14
    s32 m_nDamage;               // 0x18
    u8 m_pad1C[0x04];            // 0x1C..0x1F
    f32 m_fRadius;               // 0x20
    u8 m_pad24[0x0C];            // 0x24..0x2F
    CVectorPad m_vecFireOffset;  // 0x30..0x3F
    s32 m_AnimToPlay;            // 0x40
    f32 m_fAnimLoopStart;        // 0x44..0x47
    f32 m_fAnimLoopEnd;          // 0x48..0x4B
    u8 m_pad4C[0x14];            // 0x4C..0x5F
    s32 m_nModelId;              // 0x60
    s32 m_nModelId2;             // 0x64
    s32 m_nWeaponSlot;           // 0x68
    u8 m_pad6C[0x04];            // 0x6C..0x6F

    inline bool IsFlagSet(u32 flag) const { return (m_nFlags & flag) != 0; }

    static void LoadWeaponData(CWeaponInfoData* data);
    static CWeaponInfo* GetWeaponInfo(s32 weaponType);
    static void Initialise(s32 initialize_p, s32 priority);
};

#endif /* CWEAPON_H */
