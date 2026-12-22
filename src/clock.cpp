#include "common.h"

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 D_004CD114;
    extern u8 D_004CD148;
    extern u8 D_004CD149;
    extern u16 D_004CD2C4;
    extern u32 D_004CD344;
    extern u32 D_004CD348;
    extern s32 D_004CD34C;
    extern u8 D_004CD350;
    extern u8 D_004CD351;
    extern u16 D_004CD352;
    extern u32 D_004CD354;
    extern s32 D_0048A618;

    u8* GetPad(s32 idx) __asm__("FUN_002852a8");

    void FUN_00228700(u32 msPerGameMinute);
    void FUN_00228750(u8 hours, u8 mins);
    u32 FUN_002287a8(u8 hours, u8 mins);
    s32 FUN_002287e8(u8 hourA, u8 hourB);
    void FUN_00228840(void);
    void FUN_002289a0(void);
    void FUN_002289f0(void);
    void FUN_00228a30(void);
}

static inline f32 AbsF(f32 x) {
    f32 r;
    __asm__("abs.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline u32 GetTimeInMilliseconds(void) {
    return m_snTimeInMilliseconds;
}

#ifdef NON_MATCHING
class CClock {
public:
    static void Initialise(u32 msPerGameMinute) __asm__("FUN_00228700");
    static void SetGameClock(u8 hours, u8 minutes) __asm__("FUN_00228750");
    static u32 GetGameClockMinutesUntil(u8 hours, u8 minutes) __asm__("FUN_002287a8");
    static s32 GetIsTimeInRange(u8 hourA, u8 hourB) __asm__("FUN_002287e8");
    static void Update(void) __asm__("FUN_00228840");
    static void StoreClock(void) __asm__("FUN_002289f0");
    static void RestoreClock(void) __asm__("FUN_00228a30");
};

void CClock::Initialise(u32 msPerGameMinute) {
    D_004CD344 = msPerGameMinute;
    D_004CD348 = GetTimeInMilliseconds();
    D_004CD148 = 12;
    D_004CD149 = 0;
    D_004CD2C4 = 0;
    D_004CD34C = 0;
    D_004CD114 = 1.0f;
}

void CClock::SetGameClock(u8 hours, u8 minutes) {
    D_004CD348 = GetTimeInMilliseconds();
    D_004CD148 = hours % 24;
    D_004CD149 = minutes % 60;
    D_004CD2C4 = 0;
}

u32 CClock::GetGameClockMinutesUntil(u8 hours, u8 minutes) {
    u32 target = hours * 60 + minutes;
    u32 current = D_004CD148 * 60 + D_004CD149;
    if (target < current) {
        target += 24 * 60;
    }
    return target - current;
}
#else
// CClock::Initialise
void FUN_00228700(u32 msPerGameMinute) {
    D_004CD344 = msPerGameMinute;
    D_004CD348 = m_snTimeInMilliseconds;
    D_004CD148 = 12;
    D_004CD149 = 0;
    D_004CD2C4 = 0;
    D_004CD34C = 0;
    D_004CD114 = 1.0f;
}

void FUN_00228750(u8 hours, u8 mins) {
    D_004CD348 = m_snTimeInMilliseconds;
    D_004CD148 = hours % 24;
    D_004CD149 = mins % 60;
    D_004CD2C4 = 0;
}

u32 FUN_002287a8(u8 hours, u8 mins) {
    u32 target = hours * 60 + mins;
    u32 current = D_004CD148 * 60 + D_004CD149;
    if (target < current) {
        target += 24 * 60;
    }
    return target - current;
}
#endif

#ifdef NON_MATCHING
s32 CClock::GetIsTimeInRange(u8 hourA, u8 hourB) {
    if (hourA > hourB) {
        return D_004CD148 >= hourA || D_004CD148 < hourB;
    }
    return D_004CD148 >= hourA && D_004CD148 < hourB;
}

void CClock::Update(void) {
    struct CPadState {
        u8 pad[0xE];
        s16 rightShoulder1;
    };
    CPadState* pad = reinterpret_cast<CPadState*>(GetPad(1));
    if (pad->rightShoulder1 != 0) {
        D_004CD149 += 8;
        D_004CD348 = GetTimeInMilliseconds();
        if (D_004CD149 >= 60) {
            D_004CD149 = 0;
            D_004CD148++;
            if (D_004CD148 >= 24) {
                D_004CD148 = 0;
            }
        }
    } else if (GetTimeInMilliseconds() - D_004CD348 > D_004CD344 || D_0048A618 != 0) {
        D_004CD149++;
        D_004CD348 += D_004CD344;
        if (D_0048A618 != 0) {
            D_004CD348 = GetTimeInMilliseconds();
        }
        if (D_004CD149 >= 60) {
            D_004CD149 = 0;
            D_004CD148++;
            if (D_004CD148 >= 24) {
                D_004CD148 = 0;
                D_004CD354++;
            }
        }
    }
    D_004CD2C4 = 60 * (GetTimeInMilliseconds() - D_004CD348) / D_004CD344;
}
#else
s32 FUN_002287e8(u8 hourA, u8 hourB) {
    if (hourA <= hourB) {
        if (D_004CD148 >= hourA && D_004CD148 < hourB) {
            return 1;
        }
    } else {
        if (D_004CD148 >= hourA || D_004CD148 < hourB) {
            return 1;
        }
    }
    return 0;
}

// CClock::Update
void FUN_00228840(void) {
    if (*(s16*)(GetPad(1) + 0xE) != 0) {
        D_004CD149 += 8;
        D_004CD348 = GetTimeInMilliseconds();
        if (D_004CD149 >= 60) {
            D_004CD149 = 0;
            D_004CD148++;
            if (D_004CD148 >= 24) {
                D_004CD148 = 0;
            }
        }
    } else if (GetTimeInMilliseconds() - D_004CD348 > D_004CD344 || D_0048A618 != 0) {
        D_004CD149++;
        D_004CD348 += D_004CD344;
        if (D_0048A618 != 0) {
            D_004CD348 = GetTimeInMilliseconds();
        }
        if (D_004CD149 >= 60) {
            D_004CD149 = 0;
            D_004CD148++;
            if (D_004CD148 >= 24) {
                D_004CD148 = 0;
                D_004CD354++;
            }
        }
    }
    D_004CD2C4 = 60 * (GetTimeInMilliseconds() - D_004CD348) / D_004CD344;
}
#endif

void FUN_002289a0(void) {
    f32 v = 1.0f - AbsF((f32)D_004CD148 * (1.0f / 24.0f) - 0.5f);
    D_004CD114 = v * v;
}

#ifdef NON_MATCHING
void CClock::StoreClock(void) {
    D_004CD350 = D_004CD148;
    D_004CD351 = D_004CD149;
    D_004CD352 = D_004CD2C4;
    D_004CD34C = 1;
}
#else
void FUN_002289f0(void) {
    D_004CD350 = D_004CD148;
    D_004CD351 = D_004CD149;
    D_004CD352 = D_004CD2C4;
    D_004CD34C = 1;
}
#endif

#ifdef NON_MATCHING
void CClock::RestoreClock(void) {
    D_004CD148 = D_004CD350;
    D_004CD149 = D_004CD351;
    D_004CD2C4 = D_004CD352;
}
#else
void FUN_00228a30(void) {
    D_004CD148 = D_004CD350;
    D_004CD149 = D_004CD351;
    D_004CD2C4 = D_004CD352;
}
#endif
