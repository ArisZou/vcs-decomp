#ifndef CSKIDMARKS_H
#define CSKIDMARKS_H

#include "common.h"
#include "CVector.h"

#define NUMSKIDMARKS 32

struct CSkidmark {
    CVectorPad m_pos[16]; // 0x000..0x0FF
    f32 m_sideX[16];      // 0x100..0x13F
    f32 m_sideY[16];      // 0x140..0x17F
    s32 m_id;             // 0x180
    u32 m_lastUpdate;     // 0x184
    u32 m_fadeStart;      // 0x188
    u32 m_fadeEnd;        // 0x18C
    u64 m_type : 32;      // 0x190..0x193
    u64 m_numParts : 16;  // 0x194..0x195
    u64 m_state : 7;      // 0x196 bits 0..6
    u64 m_bActive : 1;    // 0x196 bit 7
    u64 m_pad56 : 8;      // 0x197
    u32 m_pad198;         // 0x198
    u32 m_pad19C;         // 0x19C
};

#endif /* CSKIDMARKS_H */
