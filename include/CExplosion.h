#ifndef CEXPLOSION_H
#define CEXPLOSION_H

#include "common.h"
#include "CVector.h"

class CEntity;

enum eExplosionType {
    EXPLOSION_GRENADE = 0,
    EXPLOSION_MOLOTOV,
    EXPLOSION_ROCKET,
    EXPLOSION_CAR,
    EXPLOSION_CAR_QUICK,
    EXPLOSION_BOAT,
    EXPLOSION_HELI,
    EXPLOSION_HELI2,
    EXPLOSION_MINE,
    EXPLOSION_BARREL,
    EXPLOSION_TANK_GRENADE,
    EXPLOSION_HELI_BOMB
};

struct CExplosion {
    s32 m_nType;              // 0x00
    u8 pad_04[0x0C];          // 0x04
    CVectorPad m_vecPosition; // 0x10
    f32 m_fRadius;            // 0x20
    f32 m_fPropagationRate;   // 0x24
    CEntity* m_pCreator;      // 0x28
    CEntity* m_pVictim;       // 0x2C
    f32 m_fExpireTime;        // 0x30
    u8 m_nActiveCounter;      // 0x34
    u8 m_bIsExpanding;        // 0x35
    union {
        u8 m_bNoSound;        // 0x36
        u8 m_bIsBoat;         // 0x36
    };
    u8 m_bCreatorOnly;        // 0x37
    f32 m_fCreatedTime;       // 0x38
    s32 m_nActivationTime;    // 0x3C
    f32 m_fPower;             // 0x40
    f32 m_fZshift;            // 0x44
    u8 pad_48[0x08];          // 0x48

    static s32 AddExplosion(CEntity* victim, CEntity* creator, eExplosionType type,
                            const CVectorPad* pos, s32 time, u8 makeSound,
                            u32 unused7, s32 scaleFlag) __asm__("FUN_002e1140");
    static void Update() __asm__("FUN_002e23a0");
}; // size 0x50

extern CExplosion gaExplosion[48] __asm__("D_0051E510");

#endif /* CEXPLOSION_H */
