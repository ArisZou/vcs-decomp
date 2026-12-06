#ifndef CSCRIPTEDEFFECT_H
#define CSCRIPTEDEFFECT_H

#include "common.h"

struct CScriptedEffect {
    u8   m_nType;        // 0x00
    u8   m_nUnk1;        // 0x01
    u8   m_nUnk2;        // 0x02
    u8   m_nUnk3;        // 0x03
    void* m_pObject;     // 0x04
    u32  m_nFlags;       // 0x08
    u8   m_pad0C[0x14];  // 0x0C
    f32  m_fMatrix[9];   // 0x20
    u8   m_pad44[0x0C];  // 0x44
    f32  m_fPos[3];      // 0x50
    u8   m_pad5C[0x04];  // 0x5C
    f32  m_fSizeX;       // 0x60
    f32  m_fSizeY;       // 0x64
    f32  m_fRecipX;      // 0x68
    f32  m_fRecipY;      // 0x6C
    f32  m_fUnk70;       // 0x70
    f32  m_fUnk74;       // 0x74
    f32  m_fUnk78;       // 0x78
    f32  m_fUnk7C;       // 0x7C
    f32  m_fUnk80;       // 0x80
    u8   m_pad84[0x0C];  // 0x84
};

#endif /* CSCRIPTEDEFFECT_H */
