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

#endif /* CWEAPON_H */
