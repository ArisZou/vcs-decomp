#ifndef CPLANEOBJLIST_H
#define CPLANEOBJLIST_H

#include "common.h"

// Small VCS plane-side entry with a byte id and two status fields.
struct CPlaneObj {
    u8  m_nId;          // 0x00
    u8  m_pad01[0x2B];  // 0x01..0x2B
    s32 m_n2C;          // 0x2C
    u32 m_n30;          // 0x30
};

// Globally registered manager holding a growable array of CPlaneObj pointers.
class CPlaneObjList {
public:
    u8            m_pad00[0x08]; // 0x00
    void*         m_pVtable;     // 0x08
    u32           m_n0C;         // 0x0C
    u32           m_n10;         // 0x10
    CPlaneObj**   m_pBegin;      // 0x14
    CPlaneObj**   m_pEnd;        // 0x18
    u8            m_pad1C[0x04]; // 0x1C
    u8*           m_p20;         // 0x20
    s32           m_n24;         // 0x24
    s32           m_n28;         // 0x28
};

#endif /* CPLANEOBJLIST_H */
