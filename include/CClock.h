#ifndef CCLOCK_H
#define CCLOCK_H

#include "common.h"

class CClock {
public:
    static u8 ms_nGameClockHours __asm__("D_004CD148");
    static u8 ms_nGameClockMinutes __asm__("D_004CD149");

    static inline u8 GetHours() { return ms_nGameClockHours; }
};

#endif /* CCLOCK_H */
