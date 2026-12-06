#ifndef CCAMERA_H
#define CCAMERA_H

#include "common.h"
#include "CMatrix.h"

struct CCamera {
    CMatrix m_matrix;                   // 0x00..0x3F
    u8 m_pad0040[0x7F8 - 0x40];
    void* m_pTargetEntity;              // 0x7F8
    u8 m_pad07FC[0x84C - 0x7FC];
    s32 m_bTargetIsEntity;              // 0x84C
};

extern "C" {
    extern CCamera D_006F44D0;
}

#endif /* CCAMERA_H */
