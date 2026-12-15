#ifndef CPLANE_H
#define CPLANE_H

#include "CAutomobile.h"

class CPlane : public CAutomobile {
public:
    CVector m_vecPropDamage;        // 0x820..0x82B
    f32 m_fPropSpeed;               // 0x82C
    u8 m_pad830[0x2C];              // 0x830..0x85B
    f32 m_fRotorSpeed;              // 0x85C
    u8 m_pad860[0x04];              // 0x860..0x863
    f32 m_fLandingGearStatus;       // 0x864
    u32 m_nPropSoundCounter;        // 0x868

    void Destroy(s32 inChrg) __asm__("FUN_003f5090");
    void ProcessFlyingCarStuff(void) __asm__("func_003F5B40");
    void Render(void) __asm__("FUN_003f8058");
    void SetGearUp(void) __asm__("FUN_003f8830");
    void SetGearDown(void) __asm__("FUN_003f8880");
    bool CanPedJumpOutCar(void) __asm__("FUN_003f9c68");
};

#endif /* CPLANE_H */
