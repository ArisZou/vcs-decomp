#ifndef POWERUPS_H
#define POWERUPS_H

#include "common.h"
#include "CVector.h"

// 3-word script command descriptor used by the 0x0030c2b8 dispatcher:
//   [0] first argument, [4] target function, [8] extra argument
typedef void (*PowerUpCommandFn)(u32, u32, u32, u32);

struct PowerUpCommand {
    u32 m_nArg0;
    PowerUpCommandFn m_pfn;
    u32 m_nArg2;
};

struct UnkPowerUpB418 {
    u8 m_nUnk0;
    u8 m_pad1[3];
    void* m_pVtbl;
    u8 m_pad8[8];
    CVector4 m_vecPos;
    u8 m_nUnk20;
    s8 m_nUnk21;
};

struct UnkPowerUpB2D0 {
    f32 m_fX;             // 0x00
    f32 m_fY;             // 0x04
    u32 m_nUnk08;         // 0x08
    u32 m_nUnk0C;         // 0x0C
    u32 m_nUnk10;         // 0x10
    u32 m_nUnk14;         // 0x14
    u32 m_nUnk18;         // 0x18
    u32 m_nUnk1C;         // 0x1C
    u32 m_nUnk20;         // 0x20
    s32 m_nStrLen;        // 0x24
    const void* m_pStr;   // 0x28
    s32 m_nUnk2C;         // 0x2C
};

#endif
