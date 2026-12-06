#ifndef FLUFF_H
#define FLUFF_H

#include "common.h"
#include "CVector.h"

class CMovingThing {
public:
    CMovingThing* m_pNext;   // 0x00
    CMovingThing* m_pPrev;   // 0x04
    s16 m_nType;             // 0x08
    s16 m_farAway;           // 0x0A
    CVectorPad m_vecPosn;    // 0x0C
    void* m_pEntity;         // 0x1C
};

class CPlaneTrail {
public:
    CVectorPad m_pos[16];    // 0x000
    s32 m_time[16];          // 0x100
};

class CPlaneBanner {
public:
    CVectorPad m_pos[8];     // 0x00
};

#endif /* FLUFF_H */
