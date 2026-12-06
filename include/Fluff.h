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

class CScrollBar {
public:
    u8 m_pad0[0x68];         // 0x00
    s32 m_bVisible;          // 0x68
    u8 m_pad6C[0x14];        // 0x6C
};

class CScriptPath {
public:
    s32 m_numNodes;          // 0x00
    void* m_pNode;           // 0x04
    f32 m_fTotalLength;      // 0x08
    f32 m_fSpeed;            // 0x0C
    f32 m_fPosition;         // 0x10
    f32 m_fObjectLength;     // 0x14
    s32 m_state;             // 0x18
    void* m_pObjects[6];     // 0x1C
};

class CEscalator {
public:
    u8 m_pad0[0x90];         // 0x00
    s32 m_bIsActive;         // 0x90
    u8 m_pad94[0x30];        // 0x94
    void* m_pSteps[32];      // 0xC4
    u8 m_pad144[0xC];        // 0x144
};

#endif /* FLUFF_H */
