#ifndef CDOLLARPARTICLES_H
#define CDOLLARPARTICLES_H

#include "common.h"
#include "CPlaceable.h"

struct CDollarParticle {
    s32 m_bActive;              // 0x00
    s32 m_bInAir;               // 0x04
    u32 m_nPad08[2];            // 0x08
    CPlaceable m_placeable;     // 0x10..0x5F
    CVectorPad m_vecVel;        // 0x60..0x6F
    CVectorPad m_vecRotVel;     // 0x70..0x7F
    s32 m_nLife;                // 0x80
    u32 m_nPad84[3];            // 0x84..0x8F
};

class CDollarParticles {
public:
    CDollarParticle m_aParticles[50]; // 0x0000..0x1C1F
    s32 m_nMaxLife;                   // 0x1C20
    u8 m_nNextIndex;                  // 0x1C24
    u8 m_nPad1C25[3];                 // 0x1C25
    void* m_pTexture;                 // 0x1C28
    u32 m_pRaster;                    // 0x1C2C
    s16 m_aIndices[6];                // 0x1C30..0x1C3B
    u8 m_nPad1C3C[4];                 // 0x1C3C..0x1C3F
};

#endif /* CDOLLARPARTICLES_H */
