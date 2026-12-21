#ifndef CARGEN_H
#define CARGEN_H

#include "common.h"

class CCarGenerator {
public:
    s32 m_nModelIndex;
    f32 m_vecPosX;
    f32 m_vecPosY;
    f32 m_vecPosZ;
    f32 m_fAngle;
    s32 m_nColor1;
    s32 m_nColor2;
    u8 m_bForceSpawn;
    u8 m_nAlarm;
    u8 m_nDoorlock;
    u8 pad1F;
    u16 m_nMinDelay;
    u16 m_nMaxDelay;
    u32 m_nTimer;
    s32 m_nVehicleHandle;
    u16 m_nUsesRemaining;
    u8 m_bIsBlocking;
    u8 pad2F;

    void DoInternalProcessing() __asm__("FUN_003d9480");
    void Process() __asm__("FUN_003d9c90");
    void Setup(f32 x, f32 y, f32 z, f32 angle,
               s32 modelId, s32 color1, s32 color2,
               u8 forceSpawn, u8 alarm, u8 doorlock,
               u16 minDelay, u16 maxDelay) __asm__("FUN_003d9db0");
};

#endif
