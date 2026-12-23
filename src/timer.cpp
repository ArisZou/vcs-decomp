#include "common.h"
#include "CTimer.h"

extern "C" {
    extern s32 s_nTimerId __asm__("D_00488288");
    extern s32 s_bVBlankInstalled __asm__("D_0048828C");
    extern s32 s_nVBlankCount __asm__("D_00488290");
    extern s64 s_nLastTicks __asm__("D_00488298");
    extern u32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
    extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern s8 bIsRecording __asm__("D_004CD138");
    extern f32 ms_fTimeScale __asm__("D_004CD168");
    extern u32 m_snPreviousTimeInMilliseconds __asm__("D_004CD16C");
    extern f32 gTimer_004CD174 __asm__("D_004CD174");
    extern s32 m_UserPause __asm__("D_004CD2AC");
    extern f32 ms_fTimeStepNonClipped __asm__("D_004CD300");
    extern s32 gTimer_004CD444 __asm__("D_004CD444");
    extern u32 gTimer_004CD448 __asm__("D_004CD448");
    extern u32 s_nFrameTicks __asm__("D_004CD564");
    extern u32 gTimer_004CD568 __asm__("D_004CD568");
    extern s32 gTimer_00520688 __asm__("D_00520688");
    extern u8 DMAudio[] __asm__("D_00520D60");

    void TimerFn_00450ed8(s32 a) __asm__("FUN_00450ed8");
    s32 TimerFn_004519c0(void) __asm__("FUN_004519c0");
    void TimerFn_00451af0(s32 a, s32 b) __asm__("FUN_00451af0");
    void TimerFn_00451a60(s32 a) __asm__("FUN_00451a60");
    void TimerFn_00451aa8(s32 a) __asm__("FUN_00451aa8");
    s64 TimerFn_00451c00(s32 a) __asm__("FUN_00451c00");
    void TimerFn_003703f0(void (*cb)(void), s32 a) __asm__("FUN_003703f0");
    void TimerFn_002fa8e8(void* audio) __asm__("FUN_002fa8e8");
    s32 FloatToInt(f32 val) __asm__("FUN_0030c984");
    u64 TimerFn_0046e278(void) __asm__("FUN_0046e278");
    u64 TimerFn_00443c30(u64 a, u64 b) __asm__("FUN_00443c30");

    void CTimer_StartHardwareTimer(void) __asm__("FUN_002f47c0");
    void CTimer_ResumeHardwareTimer(void) __asm__("FUN_002f4818");
    void CTimer_VBlankCallback(void) __asm__("func_002F4840");
    void CTimer_Initialise(void) __asm__("FUN_002f4858");
    void CTimer_Shutdown(void) __asm__("FUN_002f4938");
    void CTimer_Update(void) __asm__("FUN_002f4960");
    void CTimer_Suspend(void) __asm__("FUN_002f4ca8");
    void CTimer_Resume(void) __asm__("FUN_002f4cc0");
    u32 TimerFn_002f4cf0(void) __asm__("FUN_002f4cf0");
    bool TimerFn_002f4d00(void) __asm__("FUN_002f4d00");
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void TimerFn_002f4d58(void) __asm__("FUN_002f4d58");
    void TimerFn_002f4d68(void) __asm__("FUN_002f4d68");
    u64 TimerFn_002f4d78(void) __asm__("FUN_002f4d78");
    s32 TimerFn_002f4d98(void) __asm__("FUN_002f4d98");
    f32 TimerFn_002f4de8(void) __asm__("FUN_002f4de8");
}

#ifdef NON_MATCHING
void CTimer::StartHardwareTimer(void) {
    if (s_nTimerId < 0) {
        TimerFn_00450ed8(0);
        s_nTimerId = TimerFn_004519c0();
        TimerFn_00451af0(s_nTimerId, 0);
    }
    TimerFn_00451a60(s_nTimerId);
}
#else
extern "C" void CTimer_StartHardwareTimer(void) {
    if (s_nTimerId < 0) {
        TimerFn_00450ed8(0);
        s_nTimerId = TimerFn_004519c0();
        TimerFn_00451af0(s_nTimerId, 0);
    }
    TimerFn_00451a60(s_nTimerId);
}
#endif

#ifdef NON_MATCHING
void CTimer::ResumeHardwareTimer(void) {
    TimerFn_00451a60(s_nTimerId);
}
#else
extern "C" void CTimer_ResumeHardwareTimer(void) {
    TimerFn_00451a60(s_nTimerId);
}
#endif

#ifdef NON_MATCHING
void CTimer::VBlankCallback(void) {
    s_nVBlankCount++;
}
#else
void CTimer_VBlankCallback(void) {
    s_nVBlankCount++;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CTimer::Initialise(void) {
    if (s_bVBlankInstalled == 0) {
        TimerFn_003703f0(CTimer_VBlankCallback, 0);
        s_bVBlankInstalled = 1;
    }
    ms_fTimeStep = 1.0f;
    gTimer_00520688 = 0;
    m_UserPause = 0;
    m_CodePause = 0;
    m_snTimeInMilliseconds = 1;
    m_snTimeInMillisecondsNonClipped = 0;
    ms_fTimeScale = 1.0f;
    s_nFrameTicks = 0;
    gTimer_004CD568 = 0;
    m_snPreviousTimeInMilliseconds = 0;
    CTimer_StartHardwareTimer();
    if (s_nTimerId >= 0) {
        TimerFn_00451aa8(s_nTimerId);
    }
    m_FrameCounter = 0;
    m_snTimeInMilliseconds = m_snPreviousTimeInMilliseconds;
    TimerFn_002fa8e8(DMAudio);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/timer", FUN_002f4858);
#endif

#ifdef NON_MATCHING
void CTimer::Shutdown(void) {
    TimerFn_00451aa8(s_nTimerId);
}
#else
void CTimer_Shutdown(void) {
    TimerFn_00451aa8(s_nTimerId);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CTimer::Update(void) {
    const u32 cyclesPerMillisecond = 0x24000U;
    const f32 timeStepScale = 1.0f / 2949120.0f;
    const f32 millisecondsScale = 1.0f / 147456.0f;

    m_snPreviousTimeInMilliseconds = m_snTimeInMilliseconds;
    s64 currentTicks = TimerFn_00451c00(s_nTimerId);
    s_nFrameTicks = (u32)(currentTicks - s_nLastTicks);
    m_snTimeInMillisecondsPauseMode += s_nFrameTicks / cyclesPerMillisecond;
    if (m_UserPause != 0 || m_CodePause != 0) {
        ms_fTimeStepPauseMode = (f32)s_nFrameTicks * ms_fTimeScale * timeStepScale;
        s_nFrameTicks = 0;
    }
    s_nLastTicks = currentTicks;
    m_snTimeInMilliseconds += FloatToInt(ms_fTimeScale * (f32)s_nFrameTicks * millisecondsScale);
    m_snTimeInMillisecondsNonClipped += FloatToInt(ms_fTimeScale * (f32)s_nFrameTicks * millisecondsScale);
    ms_fTimeStep = (f32)s_nFrameTicks * ms_fTimeScale * timeStepScale;
    CTimer_StartHardwareTimer();
    if (ms_fTimeStep < 0.5f && m_UserPause == 0 && m_CodePause == 0 && CWeapon_bPhotographHasBeenTaken == 0) {
        ms_fTimeStep = 0.5f;
    }
    ms_fTimeStepNonClipped = ms_fTimeStep;
    CTimer_StartHardwareTimer();
    if (gTimer_004CD444 != 2) {
        if (m_snTimeInMilliseconds >= m_snPreviousTimeInMilliseconds + 60) {
            m_snTimeInMilliseconds = m_snPreviousTimeInMilliseconds + 60;
        }
        if (ms_fTimeStep > (10.0f / 3.0f)) {
            ms_fTimeStep = (10.0f / 3.0f);
        }
    }
    if (bIsRecording == 1) {
        m_snTimeInMilliseconds = m_snPreviousTimeInMilliseconds + 16;
        ms_fTimeStep = 1.0f;
    }
    m_FrameCounter++;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/timer", FUN_002f4960);
#endif

#ifdef NON_MATCHING
void CTimer::Suspend(void) {
    gTimer_00520688++;
}
#else
extern "C" void CTimer_Suspend(void) {
    gTimer_00520688++;
}
#endif

#ifdef NON_MATCHING
void CTimer::Resume(void) {
    gTimer_00520688--;
    if (gTimer_00520688 == 0) {
        CTimer_ResumeHardwareTimer();
    }
}
#else
extern "C" void CTimer_Resume(void) {
    gTimer_00520688--;
    if (gTimer_00520688 == 0) {
        CTimer_ResumeHardwareTimer();
    }
}
#endif

#ifdef NON_MATCHING
u32 CTimer::GetCyclesPerMillisecond(void) {
    return 0x24000;
}
#else
u32 TimerFn_002f4cf0(void) {
    return 0x24000;
}
#endif

#ifdef NON_MATCHING
bool CTimer::GetIsSlowMotionActive(void) {
    return ms_fTimeScale < 1.0f;
}
#else
bool TimerFn_002f4d00(void) {
    return ms_fTimeScale < 1.0f;
}
#endif

#ifdef NON_MATCHING
void CTimer::Stop(void) {
    TimerFn_00451aa8(s_nTimerId);
}
#else
extern "C" void CTimer_Stop(void) {
    TimerFn_00451aa8(s_nTimerId);
}
#endif

#ifdef NON_MATCHING
void CTimer::StartUserPause(void) {
    m_UserPause = 1;
}
#else
void TimerFn_002f4d58(void) {
    m_UserPause = 1;
}
#endif

#ifdef NON_MATCHING
void CTimer::EndUserPause(void) {
    m_UserPause = 0;
}
#else
void TimerFn_002f4d68(void) {
    m_UserPause = 0;
}
#endif

#ifdef NON_MATCHING
u64 CTimer::GetCurrentTimeInCycles(void) {
    return TimerFn_0046e278();
}
#else
u64 TimerFn_002f4d78(void) {
    return TimerFn_0046e278();
}
#endif

#ifdef NON_MATCHING
s32 CTimer::GetCurrentTimeInMicroseconds(void) {
    u64 cycles = GetCurrentTimeInCycles();
    u32 cyclesPerMs = GetCyclesPerMillisecond();
    s32 milliseconds = static_cast<s32>(TimerFn_00443c30(cycles, cyclesPerMs));
    return milliseconds * 1000;
}
#else
s32 TimerFn_002f4d98(void) {
    return (s32)TimerFn_00443c30(TimerFn_002f4d78(), TimerFn_002f4cf0()) * 1000;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
f32 CTimer::GetCurrentTimeInSeconds(void) {
    return (f32)(u32)TimerFn_00443c30(TimerFn_002f4d78(), TimerFn_002f4cf0()) * 0.001f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/timer", FUN_002f4de8);
#endif
