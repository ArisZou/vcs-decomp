#ifndef CCRANE_H
#define CCRANE_H

#include "common.h"

struct CCrane {
    u8 pad00[0x6C];          // 0x00
    s32 m_pVehiclePickedUp;  // 0x6C
    u8 pad70[0x04];          // 0x70
    u8 m_nCraneStatus;       // 0x74
    u8 m_nCraneState;        // 0x75
    u8 pad76[0x12];          // 0x76
    u8 m_nSavedCraneStatus;  // 0x88
    u8 m_nSavedCraneState;   // 0x89
    u8 pad8A[0x02];          // 0x8A
};

#endif
