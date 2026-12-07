#ifndef CGANGS_H
#define CGANGS_H

#include "common.h"

struct CGangInfo {
    s32 m_nVehicleMI;         // 0x00
    s32 m_nPedModel1MI;       // 0x04
    s32 m_nPedModel2MI;       // 0x08
    s8 m_nPedModelOverride;   // 0x0C
    u8 m_nUnknown0D;          // 0x0D
    u8 m_nUnknown0E;          // 0x0E
    u8 m_nPad0F;              // 0x0F
    s32 m_Weapon1;            // 0x10
    s32 m_Weapon2;            // 0x14
    s16 m_nUnknown18;         // 0x18
    s16 m_nUnknown1A;         // 0x1A
};

struct CRingBuffer {
    u8 m_anData[0x50000];
    s32 m_nHead;
    s32 m_nCount;
    s32 m_nCapacity;
};

#endif
