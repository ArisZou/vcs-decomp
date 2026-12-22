#include "common.h"
#include "CPool.h"
#include "CCamera.h"

extern "C" {
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pVehiclePool __asm__("D_00487A98");

    s32 CRunningScript_CollectParameters(void* script, u32* pIp, s16 count, s32* params) __asm__("FUN_00254b90");
    void* CPedPool_GetAt(CPool* pool, s32 handle) __asm__("FUN_00471788");
    void* CVehiclePool_GetAt(CPool* pool, s32 handle) __asm__("FUN_004717d0");
    void FUN_0037c0e8(u8* cam);
}

extern "C" s32 FUN_00288050(void* script) {
    CRunningScript_CollectParameters(script, (u32*)((u8*)script + 0x10), 3, ScriptParams);

    if (ScriptParams[0] > 0) {
        TheCamera.m_pTargetEntity = CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    }
    if (ScriptParams[1] > 0) {
        TheCamera.m_pTargetEntity = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    }
    if (ScriptParams[2] != 0) {
        TheCamera.m_bTargetIsEntity = 1;
    } else {
        TheCamera.m_pTargetEntity = NULL;
        TheCamera.m_bTargetIsEntity = 0;
        FUN_0037c0e8((u8*)&TheCamera);
    }

    return 0;
}
