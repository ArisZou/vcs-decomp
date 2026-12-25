#include "common.h"
#include "CRunningScript.h"

static inline f32 AbsF(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
    extern s32 CTheScripts_ScriptSpace __asm__("D_0048741C");
    extern s32 D_004CD3D4;
    extern s32 D_004CD3D8;
    extern u8 D_004CD3E7;
    extern void* CTheScripts_pActiveScripts __asm__("D_004CD3C4");
    extern void* CTheScripts_pIdleScripts __asm__("D_004CD3C8");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");

    void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, s32* params) __asm__("FUN_00254b90");
    void* CTheScripts_StartNewScript(s32 ip) __asm__("FUN_00255950");
    void CRunningScript_ReturnFromGosubOrFunction(void* script) __asm__("FUN_00256180");
    void CMissionCleanup_Process(void* self, void* param2, s32 param3) __asm__("FUN_00253f98");
    void CRunningScript_RemoveScriptFromList(CRunningScript* script, void* list) __asm__("FUN_002558f0");
    void CRunningScript_AddScriptToList(CRunningScript* script, void* list) __asm__("FUN_00255928");
    void strncpy(char* dst, const char* src, s32 len) __asm__("FUN_0045db48");

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003ae990);

u16 FUN_003aea40(u16* p) {
    u16 len = 0;
    while (*p != 0) {
        p++;
        len++;
    }
    return len;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aea70);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aeb18);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aebf8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aee80);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003AF018);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af028);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003AF158);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af160);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af240);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af3d0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af468);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af4a0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af508);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af608);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af768);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af980);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af9b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003afbe0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003AFD70);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003afd78);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aff20);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003B0128);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0130);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b02b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b03d0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b05b0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0700);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b08b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0990);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0c80);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0fe8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1070);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b10c8);

int func_003B1170(void) {
    return 0;
}

s64 FUN_003b1178(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] < 0) {
        script->m_nIp = D_004CD3D8 - ScriptParams[0];
    } else {
        script->m_nIp = ScriptParams[0];
    }
    return 0;
}

s64 FUN_003b11d8(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p = ScriptParams[0];
    return 0;
}

s64 FUN_003b1248(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p += ScriptParams[0];
    return 0;
}

s64 FUN_003b12c0(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p += *(f32*)&ScriptParams[0];
    return 0;
}

s64 FUN_003b1338(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p -= ScriptParams[0];
    return 0;
}

s64 FUN_003b13b0(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p -= *(f32*)&ScriptParams[0];
    return 0;
}

s64 FUN_003b1428(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p *= ScriptParams[0];
    return 0;
}

s64 FUN_003b14a0(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p *= *(f32*)&ScriptParams[0];
    return 0;
}

s64 FUN_003b1518(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p /= ScriptParams[0];
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003b15a0(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    *p /= *(f32*)&ScriptParams[0];
    return 0;
}

s64 FUN_003b1620(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    script->UpdateCompareFlag(ScriptParams[0] > ScriptParams[1]);
    return 0;
}

s64 FUN_003b16f0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    script->UpdateCompareFlag(ScriptParams[0] >= ScriptParams[1]);
    return 0;
}

s64 FUN_003b17b8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    script->UpdateCompareFlag(*(f32*)&ScriptParams[0] > *(f32*)&ScriptParams[1]);
    return 0;
}

s64 FUN_003b1898(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    script->UpdateCompareFlag(*(f32*)&ScriptParams[0] >= *(f32*)&ScriptParams[1]);
    return 0;
}

s64 FUN_003b1978(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    script->UpdateCompareFlag(ScriptParams[0] == ScriptParams[1]);
    return 0;
}

s64 FUN_003b1a48(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    f32 delta = *(f32*)&ScriptParams[0] * ms_fTimeStep;
    *p += delta;
    return 0;
}

s64 FUN_003b1ad0(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    f32 delta = *(f32*)&ScriptParams[0] * ms_fTimeStep;
    *p -= delta;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b15a0);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1620);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b16f0);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b17b8);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1898);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1978);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1a48);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1ad0);
#endif

s64 FUN_003b1b58(CRunningScript* script) {
    s32* p1 = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    f32* p2 = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    *p1 = (s32)*p2;
    return 0;
}

s64 FUN_003b1bc0(CRunningScript* script) {
    f32* p1 = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    s32* p2 = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    *p1 = (f32)*p2;
    return 0;
}

s64 FUN_003b1c28(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    *p = (*p < 0) ? -*p : *p;
    return 0;
}

s64 FUN_003b1c60(CRunningScript* script) {
    f32* p = (f32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    *p = AbsF(*p);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003b1c98(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (script->m_bCondResult) {
        if (ScriptParams[0] < 0) {
            script->m_nIp = D_004CD3D8 - ScriptParams[0];
        } else {
            script->m_nIp = ScriptParams[0];
        }
    }
    return 0;
}

s64 FUN_003b1d00(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (!script->m_bCondResult) {
        if (ScriptParams[0] < 0) {
            script->m_nIp = D_004CD3D8 - ScriptParams[0];
        } else {
            script->m_nIp = ScriptParams[0];
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1c98);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1d00);
#endif

s64 FUN_003b1d68(CRunningScript* script) {
    if (script->m_bMissionFlag) {
        D_004CD3E7 = 0;
    }
    CRunningScript_RemoveScriptFromList(script, &CTheScripts_pActiveScripts);
    CRunningScript_AddScriptToList(script, &CTheScripts_pIdleScripts);
    script->m_bIsActive = 0;
    return 1;
}

#ifdef NON_MATCHING
s64 FUN_003b1dc0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    s32 idx = ScriptParams[0];
    if (idx < 0) {
        idx = 0;
    }
    CRunningScript* s = (CRunningScript*)CTheScripts_StartNewScript(idx);
    CRunningScript_CollectParameters(script, &script->m_nIp, 0x60, s->m_anLocalVariables);
    return 0;
}

s64 FUN_003b1e30(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    u16 sp = script->m_nStackPointer;
    script->m_anStack[sp] = script->m_nIp;
    script->m_nStackPointer = sp + 1;
    if (ScriptParams[0] < 0) {
        script->m_nIp = D_004CD3D8 - ScriptParams[0];
    } else {
        script->m_nIp = ScriptParams[0];
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1dc0);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1e30);
#endif

s64 FUN_003b1eb0(CRunningScript* script) {
    CRunningScript_ReturnFromGosubOrFunction(script);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003b1ed0(CRunningScript* script) {
    script->UpdateCompareFlag(true);
    CRunningScript_ReturnFromGosubOrFunction(script);
    return 0;
}

s64 FUN_003b1f58(CRunningScript* script) {
    script->UpdateCompareFlag(false);
    CRunningScript_ReturnFromGosubOrFunction(script);
    return 0;
}

s64 FUN_003b1fe0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    u16 andOr = ScriptParams[0];
    bool nonzero = andOr != 0;
    script->m_nAndOrState = andOr;
    if (nonzero) {
        if (andOr < 9) {
            script->m_bCondResult = 1;
        } else {
            script->m_bCondResult = 0;
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1ed0);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1f58);
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1fe0);
#endif

s64 FUN_003b2048(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CRunningScript* s = (CRunningScript*)CTheScripts_StartNewScript(ScriptParams[0]);
    s->m_bIsMissionScript = 1;
    return 0;
}

s64 FUN_003b2090(CRunningScript* script) {
    if (script->m_bIsMissionScript) {
        CMissionCleanup_Process(CTheScripts_MissionCleanUp, script, 0);
    }
    return 0;
}

s64 FUN_003b20c8(CRunningScript* script) {
    s32* p = (s32*)script->GetPointerToScriptVariable( &script->m_nIp, 0);
    s32 diff = (s32)p - CTheScripts_ScriptSpace;
    D_004CD3D4 = diff;
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003b2100(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    u16 sp = script->m_nStackPointer;
    script->m_anStack[sp] = script->m_nIp;
    script->m_nStackPointer = sp + 1;
    script->m_nIp = ScriptParams[0];
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2100);
#endif

s64 FUN_003b2168(CRunningScript* script) {
    s32 param[4];
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, param);
    const char* name;
    if (param[0] == 0) {
        name = 0;
    } else {
        name = (const char*)(CTheScripts_ScriptSpace + param[0]);
    }
    strncpy(script->m_abScriptName, name, 8);
    for (u8 i = 0; i < 8; i++) {
        if ((u8)(script->m_abScriptName[i] - 'A') < 26) {
            script->m_abScriptName[i] += 0x20;
        }
    }
    return 0;
}

int func_003B2200(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2208);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2358);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b24b0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2538);

int func_003B26A0(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b26a8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b26d8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2748);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b27b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003B2848);

}
