#include "common.h"
#include "CRunningScript.h"
#include "ScriptParam.h"

extern "C" {
    extern ScriptParam ScriptParams[] __asm__("D_0050DEF8");
    extern u8 gScriptGarages[] __asm__("D_0050DF80");
    extern void* ms_pVehiclePool __asm__("D_00487A98");
    extern u32 D_0048743C;
    extern u32 D_00487440;

    void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, void* params) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
    s32 AddScriptGarage(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 x3, f32 y3, f32 z2, u8 type, s32 model) __asm__("FUN_0025c8f8");
    void ChangeGarageType(s16 index, u8 type, s32 model) __asm__("FUN_0025cd00");
    void LockGarage(s16 index, s32 target) __asm__("FUN_0025cd30");
    void SetTargetCarForMissonGarage(s16 index, void* entity) __asm__("FUN_0025d228");
    s32 HasCarBeenDroppedOffYet(s16 index) __asm__("FUN_0025d338");
    s32 HasImportExportGarageCollectedThisCar(s16 index, u32 bit) __asm__("FUN_0025d368");
    s32 IsGarageOpen(s16 index) __asm__("FUN_0025d428");
    s32 IsGarageClosed(s16 index) __asm__("FUN_0025d470");
    s32 FUN_0025d4a0(s16 index);
    void SetGarageDoorToRotate(s16 index) __asm__("FUN_0025d4c8");
    void DeActivateGarage(s16 index) __asm__("FUN_0025d550");
    s32 IsThisCarWithinGarageArea(s16 index, void* entity) __asm__("FUN_0025d578");
    void CCranes_ActivateCrane(f32 x1, f32 x2, f32 y1, f32 y2, f32 dropX, f32 dropY, f32 dropZ, f32 heading, s32 isCrusher, s32 isMilitary, f32 px, f32 py) __asm__("FUN_0025edd8");
    void FUN_00424790(void* garage);
    void FUN_004247c0(void* garage);
    void* CVehiclePool_GetAt(void* pool, s32 handle) __asm__("FUN_004717d0");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    void* FUN_002c04a8(void);
    s32 FUN_002c04c8(void* ptr);
    void* FUN_002c0318(u8* param_1, u8* param_2);
    void* FUN_002c0348(u8* param_1, u8* param_2);

    void FUN_002bf588(s32 id, s32 type);

    void FUN_002bf758(void);
    s64 FUN_002bf778(CRunningScript* script);
    s64 FUN_002bf810(CRunningScript* script);
    s64 FUN_002bf888(CRunningScript* script);
    s64 FUN_002bf948(CRunningScript* script);
    s64 FUN_002bf9a0(CRunningScript* script);
    s64 FUN_002bf9f0(CRunningScript* script);
    s64 FUN_002bfaa8(CRunningScript* script);
    s64 FUN_002bfb00(CRunningScript* script);
    s64 FUN_002bfb50(CRunningScript* script);
    s64 FUN_002bfba0(CRunningScript* script);
    s64 FUN_002bfc60(CRunningScript* script);
    s64 FUN_002bfd20(CRunningScript* script);
    s64 FUN_002bfd60(CRunningScript* script);
    s64 FUN_002bfe38(CRunningScript* script);
    s64 FUN_002bfe78(CRunningScript* script);
    s64 FUN_002bff58(CRunningScript* script);
    s64 FUN_002bffb8(CRunningScript* script);
    s64 FUN_002c0008(CRunningScript* script);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bf588);

void FUN_002bf758(void) {
    FUN_002bf588(1, 0xffff);
}

s64 FUN_002bf778(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 9, ScriptParams);
    ScriptParams[0].i = AddScriptGarage(ScriptParams[0].f, ScriptParams[1].f,
                                  ScriptParams[2].f, ScriptParams[3].f,
                                  ScriptParams[4].f, ScriptParams[5].f,
                                  ScriptParams[6].f, ScriptParams[7].f,
                                  ScriptParams[8].ub, 0);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

s64 FUN_002bf810(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (ScriptParams[1].i < 0) {
        SetTargetCarForMissonGarage(ScriptParams[0].h, 0);
    } else {
        void* e = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
        SetTargetCarForMissonGarage(ScriptParams[0].h, e);
    }
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_002bf888(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    bool f = HasCarBeenDroppedOffYet(ScriptParams[0].h) != 0;
    script->UpdateCompareFlag(f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bf888);
#endif

#ifdef NON_MATCHING
s64 FUN_002bf948(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0].i != 0) {
        D_0048743C = 1;
    } else {
        D_0048743C = 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bf948);
#endif

s64 FUN_002bf9a0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    ChangeGarageType(ScriptParams[0].h, ScriptParams[1].ub, 0);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_002bf9f0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 10, ScriptParams);
    f32 fVar1 = ScriptParams[4].f;
    f32 fVar2 = ScriptParams[2].f;
    if (ScriptParams[4].f < ScriptParams[2].f) {
        fVar1 = ScriptParams[2].f;
        fVar2 = ScriptParams[4].f;
    }
    f32 fVar3 = ScriptParams[5].f;
    f32 fVar4 = ScriptParams[3].f;
    if (ScriptParams[5].f < ScriptParams[3].f) {
        fVar3 = ScriptParams[3].f;
        fVar4 = ScriptParams[5].f;
    }
    CCranes_ActivateCrane(fVar2, fVar1, fVar4, fVar3, ScriptParams[6].f, ScriptParams[7].f,
                 ScriptParams[8].f, ScriptParams[9].f * 0.017453294f, 1, 0,
                 ScriptParams[0].f, ScriptParams[1].f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bf9f0);
#endif

#ifdef NON_MATCHING
s64 FUN_002bfaa8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0].i != 0) {
        D_00487440 = 1;
    } else {
        D_00487440 = 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfaa8);
#endif

#ifdef NON_MATCHING
s64 FUN_002bfb00(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    FUN_00424790(gScriptGarages + ScriptParams[0].i * 0xD0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfb00);
#endif

#ifdef NON_MATCHING
s64 FUN_002bfb50(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    FUN_004247c0(gScriptGarages + ScriptParams[0].i * 0xD0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfb50);
#endif

#ifdef NON_MATCHING
s64 FUN_002bfba0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    bool f = IsGarageOpen(ScriptParams[0].h) != 0;
    script->UpdateCompareFlag(f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfba0);
#endif

#ifdef NON_MATCHING
s64 FUN_002bfc60(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    bool f = IsGarageClosed(ScriptParams[0].h) != 0;
    script->UpdateCompareFlag(f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfc60);
#endif

s64 FUN_002bfd20(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    SetGarageDoorToRotate(ScriptParams[0].h);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_002bfd60(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    bool f = HasImportExportGarageCollectedThisCar(ScriptParams[0].h, ScriptParams[1].i - 1) != 0;
    script->UpdateCompareFlag(f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfd60);
#endif

s64 FUN_002bfe38(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    DeActivateGarage(ScriptParams[0].h);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_002bfe78(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* e = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1].i);
    bool f = IsThisCarWithinGarageArea(ScriptParams[0].h, e) != 0;
    script->UpdateCompareFlag(f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002bfe78);
#endif

s64 FUN_002bff58(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    gScriptGarages[ScriptParams[0].i * 0xD0 + 0x3C] = ScriptParams[1].ub;
    return 0;
}

s64 FUN_002bffb8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    LockGarage(ScriptParams[0].h, ScriptParams[1].i != 0);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_002c0008(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    bool f = FUN_0025d4a0(ScriptParams[0].h) != 0;
    script->UpdateCompareFlag(f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0008);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", func_002C00C8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c00d8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0150);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0178);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c01f8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0270);

struct CLinkNode_2c0318 {
    CLinkNode_2c0318* next;
    CLinkNode_2c0318* prev;
};

__asm__(".balign 8\n");
void* FUN_002c0318(u8* param_1, u8* param_2) {
    CLinkNode_2c0318* node = (CLinkNode_2c0318*)(param_2 + 0x1C);
    CLinkNode_2c0318* head = (CLinkNode_2c0318*)(param_1 + 8);
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    *(void**)(param_2 + 0x18) = param_1;
    return param_1;
}

__asm__(".balign 8\n");
void* FUN_002c0348(u8* param_1, u8* param_2) {
    CLinkNode_2c0318* node = (CLinkNode_2c0318*)(param_2 + 0x1C);
    node->prev->next = *(CLinkNode_2c0318**)(param_2 + 0x1C);
    (*(CLinkNode_2c0318**)(param_2 + 0x1C))->prev = node->prev;
    *(void**)(param_2 + 0x18) = NULL;
    return param_1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0370);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c03f8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", func_002C0498);

void* FUN_002c04a8(void) {
    return AllocMemory(0x40);
}

__asm__(".balign 8\n");
s32 FUN_002c04c8(void* ptr) {
    FreeMemory(ptr);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c04e8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c06b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0848);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", func_002C0980);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0988);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0a40);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002bf588", FUN_002c0bd8);
