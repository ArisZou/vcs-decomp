#pragma once

#include "common.h"

// Streaming buffer queue serviced by the audio DMA thread (misc_00288c80).
struct StreamBufferQueue {
    u32 m_nBase;      // 0x00: decoded buffer pool, stride 0x195000
    u32 m_nSlots;     // 0x04: per-slot headers, stride 0x4CE40
    volatile s32 m_nIndex;   // 0x08: ring write index
    volatile s32 m_nCount;   // 0x0C: number of filled slots (shared with DMA thread)
    s32 m_nCapacity;         // 0x10: number of slots in the ring
};
