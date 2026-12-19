#ifndef CPLANE_H
#define CPLANE_H

#include "CAutomobile.h"

class CPlane : public CAutomobile {
public:
    CVector m_vecPropDamage;        // 0x820..0x82B
    f32 m_fPropSpeed;               // 0x82C
    f32 m_fUnk830;                  // 0x830
    u32 m_nUnk834;                  // 0x834
    u32 m_nUnk838;                  // 0x838
    f32 m_fUnk83C;                  // 0x83C
    f32 m_fUnk840;                  // 0x840
    f32 m_fUnk844;                  // 0x844
    f32 m_fUnk848;                  // 0x848
    f32 m_fUnk84C;                  // 0x84C
    f32 m_fUnk850;                  // 0x850
    u32 m_nUnk854;                  // 0x854
    u32 m_nUnk858;                  // 0x858
    f32 m_fRotorSpeed;              // 0x85C
    f32 m_fRotorRotation;           // 0x860
    f32 m_fLandingGearStatus;       // 0x864
    u32 m_nPropSoundCounter;        // 0x868
    u8 m_nUnk86C;                   // 0x86C
    u8 m_pad86D[3];                 // 0x86D..0x86F
    u32 m_nUnk870;                  // 0x870
    u32 m_nUnk874;                  // 0x874
    u8 m_pad878[0x08];              // 0x878..0x87F
    u8 m_bFlag880;                  // 0x880
    u8 m_pad881[0x0F];              // 0x881..0x88F
    CVectorPad m_vecDamagePos;      // 0x890
    f32 m_fUnk8A0;                  // 0x8A0

    CPlane* Construct(s32 id, u8 createdBy) __asm__("FUN_003f4c68");
    void VehicleDamage(f32 impulse, u16 damagedPiece, CEntity* damager, CVector* coors, void* dir, s32 weapon) __asm__("FUN_003f81b8");
    void BlowUpCar(CEntity* culprit) __asm__("FUN_003f97b8");
    void ProcessControl(void) __asm__("FUN_003f50e8");
    void ProcessControlInputs(u8 pad) __asm__("FUN_003f5300");
    void PreRender(void) __asm__("FUN_003f6418");
    void Destroy(s32 inChrg) __asm__("FUN_003f5090");
    void ProcessFlyingCarStuff(void) __asm__("func_003F5B40");
    void Render(void) __asm__("FUN_003f8058");
    void SetGearUp(void) __asm__("FUN_003f8830");
    void SetGearDown(void) __asm__("FUN_003f8880");
    bool CanPedJumpOutCar(void) __asm__("FUN_003f9c68");
    static void UpdatePlanes(void) __asm__("FUN_003f8ff0");
};

#endif /* CPLANE_H */
