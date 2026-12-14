#ifndef CBIKE_H
#define CBIKE_H

#include "CAutomobile.h"

class CBike : public CVehicle {
public:
    u8 m_pad3B0[0x10];              // 0x3B0..0x3BF
    CPlaceable m_sLeanMatrix;       // 0x3C0..0x40F
    u8 m_pad410[0x20];              // 0x410..0x42F
    f32 m_fUnk430;                  // 0x430
    u8 m_anWheelStatus[2];          // 0x434..0x435
    u8 m_pad436[0x10A];             // 0x436..0x53F
    f32 m_afWheelSuspHeights[4];    // 0x540..0x54F
    f32 m_afWheelSuspHeightsPrev[4];// 0x550..0x55F
    f32 m_afWheelTimer[4];          // 0x560..0x56F
    f32 m_fUnk570;                  // 0x570
    f32 m_afUnk574[2];              // 0x574..0x57B
    f32 m_afUnk57C[2];              // 0x57C..0x583
    f32 m_afUnk584[2];              // 0x584..0x58B
    u32 m_nUnk58C;                  // 0x58C (0x588..0x58F is u64 m_nBikeFlags)
    f32 m_afUnk590[2];              // 0x590..0x597
    f32 m_afUnk598[2];              // 0x598..0x59F
    u8 m_pad5A0[0x30];              // 0x5A0..0x5CF
    f32 m_fUnk5D0;                  // 0x5D0
    f32 m_fUnk5D4;                  // 0x5D4
    CVector m_vecUnk5D8;            // 0x5D8..0x5E3
    f32 m_fUnk5E4;                  // 0x5E4
    u64 m_nFlags5E8;                // 0x5E8..0x5EF
    f32 m_fUnk5F0;                  // 0x5F0
    u16 m_nUnk5F4;                  // 0x5F4
    u16 m_nUnk5F6;                  // 0x5F6
    f32 m_fUnk5F8;                  // 0x5F8
    f32 m_fUnk5FC;                  // 0x5FC
    f32 m_fUnk600;                  // 0x600
    f32 m_fUnk604;                  // 0x604
    f32 m_afUnk608[4];              // 0x608..0x617
    u8 m_pad618[0x08];              // 0x618..0x61F
    CVectorPad m_aWheelColPos[4];   // 0x620..0x65F
    f32 m_fUnk660;                  // 0x660
    f32 m_fUnk664;                  // 0x664
    u8 m_nUnk668;                   // 0x668
    u8 m_nUnk669;                   // 0x669
    u8 m_nUnk66A;                   // 0x66A
    u8 m_nUnk66B;                   // 0x66B
    f32 m_fUnk66C;                  // 0x66C
    f32 m_afUnk670[2];              // 0x670..0x677
    s32 m_nBikeAnimType;            // 0x678
    u8 m_pad67C[0x18];              // 0x67C..0x693
    void* m_aBikeNodes[10];         // 0x694..0x6BB
    u32 m_nUnk6BC;                  // 0x6BC

    void SetComponentRotation(s32 component, CVector rotation);
}; // 0x6C0 bytes

#endif /* CBIKE_H */
