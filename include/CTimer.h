#ifndef CTIMER_H
#define CTIMER_H

#include "common.h"

class CTimer {
public:
    static u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    static u32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
    static u32 m_snTimeInMillisecondsNonClipped __asm__("D_004CD448");
    static u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
    static u32 m_FrameCounter __asm__("D_004CD124");
    static f32 ms_fTimeScale __asm__("D_004CD168");
    static f32 ms_fTimeStep __asm__("D_004CD110");
    static f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
    static f32 ms_fTimeStepPauseMode __asm__("D_004CD174");
    static s32 m_UserPause __asm__("D_004CD2AC");
    static s32 m_CodePause __asm__("D_004CD11C");

    static void StartHardwareTimer(void) __asm__("FUN_002f47c0");
    static void ResumeHardwareTimer(void) __asm__("FUN_002f4818");
    static void VBlankCallback(void) __asm__("func_002F4840");
    static void Initialise(void) __asm__("FUN_002f4858");
    static void Shutdown(void) __asm__("FUN_002f4938");
    static void Update(void) __asm__("FUN_002f4960");
    static void Suspend(void) __asm__("FUN_002f4ca8");
    static void Resume(void) __asm__("FUN_002f4cc0");
    static u32 GetCyclesPerMillisecond(void) __asm__("FUN_002f4cf0");
    static bool GetIsSlowMotionActive(void) __asm__("FUN_002f4d00");
    static void Stop(void) __asm__("FUN_002f4d30");
    static void StartUserPause(void) __asm__("FUN_002f4d58");
    static void EndUserPause(void) __asm__("FUN_002f4d68");
    static u64 GetCurrentTimeInCycles(void) __asm__("FUN_002f4d78");
    static s32 GetCurrentTimeInMicroseconds(void) __asm__("FUN_002f4d98");
    static f32 GetCurrentTimeInSeconds(void) __asm__("FUN_002f4de8");

    static inline u32 GetTimeInMilliseconds() { return m_snTimeInMilliseconds; }
    static inline f32 GetTimeStep() { return ms_fTimeStep; }
    static inline u32 GetFrameCounter() { return m_FrameCounter; }
};

#endif /* CTIMER_H */
