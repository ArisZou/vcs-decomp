#ifndef CPLANE_H
#define CPLANE_H

#include "CAutomobile.h"

class CPlane : public CAutomobile {
public:
    CVector m_vecPropDamage;        // 0x820..0x82B
    f32 m_fPropSpeed;               // 0x82C
    u8 m_pad830[0x2C];              // 0x830..0x85B
    f32 m_fRotorSpeed;              // 0x85C
    u8 m_pad860[0x08];              // 0x860..0x867
    u32 m_nPropSoundCounter;        // 0x868

    void ProcessFlyingCarStuff(void) __asm__("func_003F5B40");
};

#endif /* CPLANE_H */
