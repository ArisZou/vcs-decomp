#ifndef CPHYSICAL_H
#define CPHYSICAL_H

#include "CEntity.h"
#include "CPtrList.h"

enum {
    PHYSICAL_MAX_COLLISIONRECORDS = 6
};

class CPhysical : public CEntity {
public:
    s32 m_audioEntityId;                        // 0x60
    f32 m_phys_unused1;                         // 0x64
    u32 m_nLastTimeCollided;                    // 0x68
    u32 m_nPad6C;                               // 0x6C
    CVectorPad m_vecMoveSpeed;                  // 0x70
    CVectorPad m_vecTurnSpeed;                  // 0x80
    CVectorPad m_vecMoveFriction;               // 0x90
    CVectorPad m_vecTurnFriction;               // 0xA0
    CVectorPad m_vecMoveSpeedAvg;               // 0xB0
    CVectorPad m_vecTurnSpeedAvg;               // 0xC0
    f32 m_fMass;                                // 0xD0
    f32 m_fTurnMass;                            // 0xD4
    f32 m_fForceMultiplier;                     // 0xD8
    f32 m_fAirResistance;                       // 0xDC
    f32 m_fElasticity;                          // 0xE0
    CEntryInfoNode* m_pEntryInfoList;           // 0xE4
    u64 m_nPhysicalFlags;                       // 0xE8 (64-bit flags + movingListNode? check!)
    CEntity* m_aCollisionRecords[PHYSICAL_MAX_COLLISIONRECORDS]; // 0xF0..0x107
    f32 m_fDistanceTravelled;                   // 0x108
    f32 m_fDamageImpulse;                       // 0x10C
    f32 m_fBuoyancy;                            // 0x110 (init -1.0f in ctor!)
    u8 m_pad114[0x0C];                          // 0x114..0x11F
    CVectorPad m_vecCentreOfMass;               // 0x120
    u64 m_nPhysicalFlags2;                      // 0x130?
    u8 m_nPad138[0x08];                         // 0x138..0x13F
    CVectorPad m_vecFrictionMoveSpeed;          // 0x140..0x14F
    u8 m_nPad150[0x10];                         // 0x150..0x15F

    CPhysical() __asm__("FUN_00346d08");
};

#endif /* CPHYSICAL_H */
