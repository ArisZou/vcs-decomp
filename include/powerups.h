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

#endif
