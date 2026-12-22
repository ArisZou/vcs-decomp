#ifndef CRUBBISH_H
#define CRUBBISH_H

#include "common.h"
#include "CVector.h"

class CVehicle;

enum {
    NUM_RUBBISH_SHEETS = 32
};

struct COneSheet {
    CVector m_basePos;       // 0x00..0x0B
    CVector m_animatedPos;   // 0x0C..0x17
    f32 m_targetZ;           // 0x18
    u8 m_state;              // 0x1C
    u8 m_animationType;      // 0x1D
    u8 pad1E[2];             // 0x1E..0x1F
    u32 m_moveStart;         // 0x20
    u32 m_moveDuration;      // 0x24
    f32 m_animHeight;        // 0x28
    f32 m_xDist;             // 0x2C
    f32 m_yDist;             // 0x30
    f32 m_angle;             // 0x34
    s32 m_isVisible;         // 0x38
    s32 m_targetIsVisible;   // 0x3C
    COneSheet* m_next;       // 0x40
    COneSheet* m_prev;       // 0x44

    void AddToList(COneSheet* list) __asm__("FUN_0036c0c0");
    void RemoveFromList(void) __asm__("FUN_0036c0e0");
};

class CRubbish {
public:
    static void Update(void) __asm__("FUN_0036afd0");
    static void Render(void) __asm__("FUN_0036b7e0");
    static void StirUp(CVehicle* veh) __asm__("FUN_0036c100");
    static void SetVisibility(s32 visible) __asm__("FUN_0036c4e8");
};

#endif /* CRUBBISH_H */
