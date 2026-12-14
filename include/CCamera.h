#ifndef CCAMERA_H
#define CCAMERA_H

#include "common.h"
#include "CMatrix.h"
#include "CVector.h"

struct CCam {
    f32 FOV;                            // 0x00
    u8 m_pad0004[0x270 - 0x4];
};

struct CCamera {
    CMatrix m_matrix;                   // 0x00..0x3F
    u8 m_pad0040[0x50 - 0x40];
    u8 ActiveCam;                       // 0x50
    u8 m_pad0051[0xF0 - 0x51];
    union {
        CCam Cams[3];                   // 0xF0..0x83F
        struct {
            u8 m_pad00F0[0x7F8 - 0xF0];
            void* m_pTargetEntity;      // 0x7F8
        };
    };
    u8 m_pad0840[0x84C - 0x840];
    s32 m_bTargetIsEntity;              // 0x84C
    u8 m_pad0850[0x990 - 0x850];
    CVectorPad m_vecFixedModeSource;    // 0x990
};

extern "C" {
    extern CCamera D_006F44D0;
}

#endif /* CCAMERA_H */
