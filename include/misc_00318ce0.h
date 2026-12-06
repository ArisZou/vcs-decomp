#pragma once

#include "common.h"

// Opaque 4-byte word stored in .rodata (D_004B6DE0), copied verbatim into the
// IPU/DMA descriptor buffer by FUN_0031a5d0.
struct RawWord4 {
    u8 m_bytes[4];
};

// 0x18-byte DMA command descriptor fed to the IPU stream queue by FUN_0031a560.
struct StreamDmaPacket {
    s64 m_nSrc;    // 0x00
    s64 m_nDst;    // 0x08
    s32 m_nSize;   // 0x10
    s32 m_nFlag;   // 0x14
};
