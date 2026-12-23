#include "common.h"

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 gClock_004CD114 __asm__("D_004CD114");
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
    extern u16 ms_nGameClockSeconds __asm__("D_004CD2C4");
    extern u32 CClock_ms_nMillisecondsPerGameMinute __asm__("D_004CD344");
    extern u32 CClock_ms_nLastClockTick __asm__("D_004CD348");
    extern s32 gClock_004CD34C __asm__("D_004CD34C");
    extern u8 gClock_004CD350 __asm__("D_004CD350");
    extern u8 gClock_004CD351 __asm__("D_004CD351");
    extern u16 gClock_004CD352 __asm__("D_004CD352");
    extern u32 CStats_DaysPassed __asm__("D_004CD354");
    extern s32 gbFastTime __asm__("D_0048A618");

    u8* GetPad(s32 idx) __asm__("FUN_002852a8");

    void Initialise(u32 msPerGameMinute) __asm__("FUN_00228700");
    void SetGameClock(u8 hours, u8 mins) __asm__("FUN_00228750");
    u32 GetGameClockMinutesUntil(u8 hours, u8 mins) __asm__("FUN_002287a8");
    s32 GetIsTimeInRange(u8 hourA, u8 hourB) __asm__("FUN_002287e8");
    void Update(void) __asm__("FUN_00228840");
    void ClockFn_002289a0(void) __asm__("FUN_002289a0");
    void StoreClock(void) __asm__("FUN_002289f0");
    void RestoreClock(void) __asm__("FUN_00228a30");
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
    CClock_ms_nMillisecondsPerGameMinute = msPerGameMinute;
    CClock_ms_nLastClockTick = GetTimeInMilliseconds();
    ms_nGameClockHours = 12;
    ms_nGameClockMinutes = 0;
    ms_nGameClockSeconds = 0;
    gClock_004CD34C = 0;
    gClock_004CD114 = 1.0f;
}

void CClock::SetGameClock(u8 hours, u8 minutes) {
    CClock_ms_nLastClockTick = GetTimeInMilliseconds();
    ms_nGameClockHours = hours % 24;
    ms_nGameClockMinutes = minutes % 60;
    ms_nGameClockSeconds = 0;
}

u32 CClock::GetGameClockMinutesUntil(u8 hours, u8 minutes) {
    u32 target = hours * 60 + minutes;
    u32 current = ms_nGameClockHours * 60 + ms_nGameClockMinutes;
    if (target < current) {
        target += 24 * 60;
    }
    return target - current;
}
#else
// CClock::Initialise
extern "C" {
    void Initialise(u32 msPerGameMinute) __asm__("FUN_00228700");
    void SetGameClock(u8 hours, u8 mins) __asm__("FUN_00228750");
    u32 GetGameClockMinutesUntil(u8 hours, u8 mins) __asm__("FUN_002287a8");
    s32 GetIsTimeInRange(u8 hourA, u8 hourB) __asm__("FUN_002287e8");
    void Update(void) __asm__("FUN_00228840");
    void ClockFn_002289a0(void) __asm__("FUN_002289a0");
    void StoreClock(void) __asm__("FUN_002289f0");
    void RestoreClock(void) __asm__("FUN_00228a30");
}

void Initialise(u32 msPerGameMinute) {
    CClock_ms_nMillisecondsPerGameMinute = msPerGameMinute;
    CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    ms_nGameClockHours = 12;
    ms_nGameClockMinutes = 0;
    ms_nGameClockSeconds = 0;
    gClock_004CD34C = 0;
    gClock_004CD114 = 1.0f;
}

void SetGameClock(u8 hours, u8 mins) {
    CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    ms_nGameClockHours = hours % 24;
    ms_nGameClockMinutes = mins % 60;
    ms_nGameClockSeconds = 0;
}

u32 GetGameClockMinutesUntil(u8 hours, u8 mins) {
    u32 target = hours * 60 + mins;
    u32 current = ms_nGameClockHours * 60 + ms_nGameClockMinutes;
    if (target < current) {
        target += 24 * 60;
    }
    return target - current;
}
#endif

#ifdef NON_MATCHING
s32 CClock::GetIsTimeInRange(u8 hourA, u8 hourB) {
    if (hourA > hourB) {
        return ms_nGameClockHours >= hourA || ms_nGameClockHours < hourB;
    }
    return ms_nGameClockHours >= hourA && ms_nGameClockHours < hourB;
}

void CClock::Update(void) {
    struct CPadState {
        u8 pad[0xE];
        s16 rightShoulder1;
    };
    CPadState* pad = reinterpret_cast<CPadState*>(GetPad(1));
    if (pad->rightShoulder1 != 0) {
        ms_nGameClockMinutes += 8;
        CClock_ms_nLastClockTick = GetTimeInMilliseconds();
        if (ms_nGameClockMinutes >= 60) {
            ms_nGameClockMinutes = 0;
            ms_nGameClockHours++;
            if (ms_nGameClockHours >= 24) {
                ms_nGameClockHours = 0;
            }
        }
    } else if (GetTimeInMilliseconds() - CClock_ms_nLastClockTick > CClock_ms_nMillisecondsPerGameMinute || gbFastTime != 0) {
        ms_nGameClockMinutes++;
        CClock_ms_nLastClockTick += CClock_ms_nMillisecondsPerGameMinute;
        if (gbFastTime != 0) {
            CClock_ms_nLastClockTick = GetTimeInMilliseconds();
        }
        if (ms_nGameClockMinutes >= 60) {
            ms_nGameClockMinutes = 0;
            ms_nGameClockHours++;
            if (ms_nGameClockHours >= 24) {
                ms_nGameClockHours = 0;
                CStats_DaysPassed++;
            }
        }
    }
    ms_nGameClockSeconds = 60 * (GetTimeInMilliseconds() - CClock_ms_nLastClockTick) / CClock_ms_nMillisecondsPerGameMinute;
}
#else
s32 GetIsTimeInRange(u8 hourA, u8 hourB) {
    if (hourA <= hourB) {
        if (ms_nGameClockHours >= hourA && ms_nGameClockHours < hourB) {
            return 1;
        }
    } else {
        if (ms_nGameClockHours >= hourA || ms_nGameClockHours < hourB) {
            return 1;
        }
    }
    return 0;
}

// CClock::Update
void Update(void) {
    if (*(s16*)(GetPad(1) + 0xE) != 0) {
        ms_nGameClockMinutes += 8;
        CClock_ms_nLastClockTick = GetTimeInMilliseconds();
        if (ms_nGameClockMinutes >= 60) {
            ms_nGameClockMinutes = 0;
            ms_nGameClockHours++;
            if (ms_nGameClockHours >= 24) {
                ms_nGameClockHours = 0;
            }
        }
    } else if (GetTimeInMilliseconds() - CClock_ms_nLastClockTick > CClock_ms_nMillisecondsPerGameMinute || gbFastTime != 0) {
        ms_nGameClockMinutes++;
        CClock_ms_nLastClockTick += CClock_ms_nMillisecondsPerGameMinute;
        if (gbFastTime != 0) {
            CClock_ms_nLastClockTick = GetTimeInMilliseconds();
        }
        if (ms_nGameClockMinutes >= 60) {
            ms_nGameClockMinutes = 0;
            ms_nGameClockHours++;
            if (ms_nGameClockHours >= 24) {
                ms_nGameClockHours = 0;
                CStats_DaysPassed++;
            }
        }
    }
    ms_nGameClockSeconds = 60 * (GetTimeInMilliseconds() - CClock_ms_nLastClockTick) / CClock_ms_nMillisecondsPerGameMinute;
}
#endif

void ClockFn_002289a0(void) {
    f32 v = 1.0f - AbsF((f32)ms_nGameClockHours * (1.0f / 24.0f) - 0.5f);
    gClock_004CD114 = v * v;
}

#ifdef NON_MATCHING
void CClock::StoreClock(void) {
    gClock_004CD350 = ms_nGameClockHours;
    gClock_004CD351 = ms_nGameClockMinutes;
    gClock_004CD352 = ms_nGameClockSeconds;
    gClock_004CD34C = 1;
}
#else
void StoreClock(void) {
    gClock_004CD350 = ms_nGameClockHours;
    gClock_004CD351 = ms_nGameClockMinutes;
    gClock_004CD352 = ms_nGameClockSeconds;
    gClock_004CD34C = 1;
}
#endif

#ifdef NON_MATCHING
void CClock::RestoreClock(void) {
    ms_nGameClockHours = gClock_004CD350;
    ms_nGameClockMinutes = gClock_004CD351;
    ms_nGameClockSeconds = gClock_004CD352;
}
#else
void RestoreClock(void) {
    ms_nGameClockHours = gClock_004CD350;
    ms_nGameClockMinutes = gClock_004CD351;
    ms_nGameClockSeconds = gClock_004CD352;
}
#endif
