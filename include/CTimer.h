#ifndef CTIMER_H
#define CTIMER_H

#include "common.h"

class CTimer {
public:
    static u32 m_snTimeInMilliseconds __asm__("D_004CD104");

    static inline u32 GetTimeInMilliseconds() { return m_snTimeInMilliseconds; }
};

#endif /* CTIMER_H */
