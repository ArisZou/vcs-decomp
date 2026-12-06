#ifndef MISC_0031ACD8_H
#define MISC_0031ACD8_H

#include "common.h"

// Large manager object constructed by FUN_0031bcf0 (vtable at 0x08).
// It owns a fixed array of 0x48 entries followed by a small state block.
struct CPlaneObjManager {
    u8      m_pad00[0x08];               // 0x00
    void*   m_pVtable;                   // 0x08
    u8      m_pad0C[0x2AE4 - 0x0C];      // 0x0C..0x2AE3
    u32     m_n2AE4[0x48];               // 0x2AE4..0x2C03
    u8      m_n2C04;                     // 0x2C04
    u8      m_n2C05;                     // 0x2C05
    u8      m_n2C06;                     // 0x2C06
    u8      m_n2C07;                     // 0x2C07
    u8      m_pad2C08[0x04];             // 0x2C08..0x2C0B
    u8      m_n2C0C;                     // 0x2C0C
    u8      m_n2C0D;                     // 0x2C0D
    u8      m_n2C0E;                     // 0x2C0E
    u8      m_pad2C0F;                   // 0x2C0F
    u16     m_n2C10;                     // 0x2C10
    u8      m_n2C12;                     // 0x2C12
    u8      m_pad2C13;                   // 0x2C13
    u32     m_n2C14;                     // 0x2C14
    u32     m_n2C18;                     // 0x2C18
    u8      m_pad2C1C[0x2C34 - 0x2C1C];  // 0x2C1C..0x2C33
    u32     m_n2C34;                     // 0x2C34
};

#endif /* MISC_0031ACD8_H */
