#ifndef CPROJECTILEINFO_H
#define CPROJECTILEINFO_H

#include "common.h"
#include "CVector.h"

class CEntity;
class CObject;

struct CProjectileInfo {
    s32 m_eWeaponType;     // 0x00
    CEntity* m_pSource;    // 0x04
    u32 m_nExplosionTime;  // 0x08
    u32 m_bInUse;          // 0x0C
    CVectorPad m_vecPos;   // 0x10..0x1F
    u32 m_nUnk20;          // 0x20
    s32 m_nUnk24;          // 0x24
    u8 m_nPad28[8];        // 0x28..0x2F

    static CObject* ms_apProjectile[32] __asm__("D_0072D358");
};

extern "C" {
    extern CProjectileInfo gaProjectileInfo[32] __asm__("D_004E3460");
}

#endif /* CPROJECTILEINFO_H */
