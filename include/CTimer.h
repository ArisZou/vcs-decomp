#ifndef CTIMER_H
#define CTIMER_H

#include "common.h"

class CTimer {
public:
    static u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    static f32 ms_fTimeStep __asm__("D_004CD110");
    static u32 m_FrameCounter __asm__("D_004CD124");

    static inline u32 GetTimeInMilliseconds() { return m_snTimeInMilliseconds; }
    static inline f32 GetTimeStep() { return ms_fTimeStep; }
    static inline u32 GetFrameCounter() { return m_FrameCounter; }
};

#endif /* CTIMER_H */
