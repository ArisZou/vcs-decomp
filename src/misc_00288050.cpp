#include "common.h"
#include "CPool.h"
#include "CCamera.h"

extern "C" {
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern CPool* D_00487A94;
    extern CPool* D_00487A98;

    s32 FUN_00254b90(void* script, u32* pIp, s16 count, s32* params);
    void* FUN_00471788(CPool* pool, s32 handle);
    void* FUN_004717d0(CPool* pool, s32 handle);
    void FUN_0037c0e8(u8* cam);
}

extern "C" s32 FUN_00288050(void* script) {
    FUN_00254b90(script, (u32*)((u8*)script + 0x10), 3, ScriptParams);

    if (ScriptParams[0] > 0) {
        D_006F44D0.m_pTargetEntity = FUN_00471788(D_00487A94, ScriptParams[0]);
    }
    if (ScriptParams[1] > 0) {
        D_006F44D0.m_pTargetEntity = FUN_004717d0(D_00487A98, ScriptParams[1]);
    }
    if (ScriptParams[2] != 0) {
        D_006F44D0.m_bTargetIsEntity = 1;
    } else {
        D_006F44D0.m_pTargetEntity = NULL;
        D_006F44D0.m_bTargetIsEntity = 0;
        FUN_0037c0e8((u8*)&D_006F44D0);
    }

    return 0;
}
