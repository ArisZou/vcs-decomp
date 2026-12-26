#include "common.h"
#include "CRunningScript.h"
#include "misc_00408380.h"

extern "C" {
    extern f32 CDraw_ms_fFOV __asm__("D_00487484");
    extern f32 CDraw_ms_fAspectRatio __asm__("D_00487488");
    extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
    extern void* gpEmpireHudList __asm__("D_0048F370");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern u8 D_004905A0[];
    extern u8 D_005102C0[];
    extern s32 D_005102EC;
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern u8 D_004AEC70[];
    extern u8 D_004AF470[];
    extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");

    u8* GaragesNode_Init(void*) __asm__("FUN_00410380");
    void GaragesNode_Destroy(void*, void*) __asm__("FUN_00410448");
    void CSprite2d_ctor(void*) __asm__("FUN_003dfb58");
    void CSprite2d_dtor(void*, s32) __asm__("FUN_003dfb68");
    void* MenuWidget_IsFocused(void) __asm__("FUN_004109a0");
    s32 GaragesNode_LoadFromXml(void) __asm__("FUN_00410ab0");
    void FUN_00263100(void*);
    void FUN_00263220(void*);
    void FUN_002654a0(void*);
    void FUN_00265768(void*, u32);
    void FUN_00265858(void);
    void* GetRenderManager(void) __asm__("FUN_00265880");
    void atexit(void (*fn)(void)) __asm__("FUN_00460530");
    void FUN_00263680(void*, u32, void*, s32);
    void FUN_00265918(s32, s32);
    void OperatorNewArray(s32) __asm__("FUN_002bd178");
    void FloatToInt(f32) __asm__("FUN_0030c984");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
    void CEmpireHud_Alloc(void) __asm__("FUN_00470cb0");
    void RGBA_Make(GsRGBA*, u8, u8, u8, u8) __asm__("FUN_00470e40");
    s32 CRunningScript_CollectParameters(CRunningScript*, u32*, s16, s32*) __asm__("FUN_00254b90");
    void EmpireHudList_Clear(void*) __asm__("FUN_00104988");
    void FUN_00105118(void*, s32, s32, s32);
    void FUN_00105170(void*, s32, s32, s32);
    void FUN_001051c8(void*, s32, GsRGBA*);
    void FUN_00105228(void*, s32, GsRGBA*);
    void EmpireHudList_ClearSubEntries(void*, s32) __asm__("FUN_001060a0");
    void FUN_00106250(void*, s32, GsRGBA*);
    void FUN_00106298(void*, s32, f32);
    void FUN_001062d0(void*, s32, s32);
    void FUN_00106310(void*, s32, s32);
    void FUN_00106350(void*, s32, s32, s32);
    void EmpireHudList_RemoveSubEntry(void*, s32) __asm__("FUN_001063a0");
    void FUN_00106570(void*, s32, s8, GsRGBA*);
    void FUN_00106768(void*, s32, s32, s32);
    u32 GsBuffer_GetFreeSpace(void*) __asm__("FUN_00478628");
    u8* FUN_002668f0(u64, u64, u64, u64, void*, s64);
    void FUN_00266838(u64, u64, u64, u64, u8*);
    void* FUN_00266868(s32);
    void FUN_002668d0(s32);

    extern const char D_004AF7D8[];
    extern const char D_004AF7F8[];
    extern const char D_004AF828[];
    extern const char D_004AF848[];
    extern const char D_004AF890[];
    extern const char D_004AF8B8[];
    u32 StrLen(const char*) __asm__("FUN_0045d680");
    void String_Assign(void*, const char*, u32) __asm__("FUN_0046fe48");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_00262f78(u8* p) {
    p = GaragesNode_Init(p);
    *(u8**)(p + 0x28) = D_004905A0;
    CSprite2d_ctor(p + 0xdc);
    *(f32*)(p + 0xe0) = 240.0f;
    *(f32*)(p + 0xe4) = 107.0f;
    *(f32*)(p + 0xf4) = 2.0f;
    *(s32*)(p + 0xe8) = 0;
    *(s32*)(p + 0xec) = 0;
    *(s32*)(p + 0xf0) = 0;
    *(u8*)(p + 0xf8) = 0;
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00262f78);
#endif

void FUN_00262fe8(u8* p, void* b) {
    *(u8**)(p + 0x28) = D_004905A0;
    CSprite2d_dtor(p + 0xdc, 2);
    GaragesNode_Destroy(p, b);
}

void FUN_00263038(void* self) {
    if (MenuWidget_IsFocused() != 0) {
        FUN_00263100(self);
    }
}

void FUN_00263070(void* self) {
    if (MenuWidget_IsFocused() != 0) {
        FUN_00263100(self);
    }
}

void FUN_002630a8(void* self) {
    if (MenuWidget_IsFocused() != 0) {
        FUN_00263220(self);
    }
}

s32 FUN_002630e0(void) {
    return GaragesNode_LoadFromXml() != 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263100);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263220);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00263618(u8* strm) {
    if (strm == NULL) {
        return -2;
    }
    u8* state = *(u8**)(strm + 0x24);
    if (state == NULL) {
        return -2;
    }
    *(u64*)(state + 0x20) = 0;
    *(u64*)(strm + 0x38) = 1;
    *(u64*)(strm + 0x18) = 0;
    *(u64*)(strm + 0x08) = 0;
    *(s32*)(strm + 0x20) = 0;
    u8* p53c = state + 0x53c;
    *(u8**)(state + 0x58) = p53c;
    *(s32*)(state + 0x00) = 0;
    *(s32*)(state + 0x04) = 0;
    *(s32*)(state + 0x0c) = 0;
    *(s32*)(state + 0x2c) = 0;
    *(s32*)(state + 0x30) = 0;
    *(u64*)(state + 0x40) = 0;
    *(s32*)(state + 0x48) = 0;
    *(u8**)(state + 0x78) = p53c;
    *(u8**)(state + 0x5c) = p53c;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263618);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263680);

void FUN_00263798(void* a, void* b, s32 c) {
    FUN_00263680(a, 0xf, b, c);
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
void FUN_002637c0(u8* p) {
    *(u8**)(p + 0x58) = D_004AEC70;
    *(s32*)(p + 0x64) = 5;
    *(s32*)(p + 0x60) = 9;
    *(u8**)(p + 0x5c) = D_004AF470;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002637c0);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002637f0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263948);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_002651D4);

s32 FUN_00265208(u8* strm) {
    if (strm == NULL) {
        return -2;
    }
    u8* state = *(u8**)(strm + 0x24);
    if (state == NULL) {
        return -2;
    }
    void (*zfree)(void*, void*) = *(void (**)(void*, void*))(strm + 0x2c);
    if (zfree == NULL) {
        return -2;
    }
    void* win = *(void**)(state + 0x38);
    if (win != NULL) {
        (*(void (**)(void*, void*))(strm + 0x2c))(*(void**)(strm + 0x30), win);
    }
    (*(void (**)(void*, void*))(strm + 0x2c))(*(void**)(strm + 0x30), *(void**)(strm + 0x24));
    *(void**)(strm + 0x24) = NULL;
    return 0;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 func_00265278(u32 param_1, void* param_2) {
    const char* str;
    switch (param_1) {
    case 0:
        return 1;
    case 1:
        str = D_004AF7D8;
        break;
    case 2:
        str = D_004AF890;
        break;
    case 3:
        str = D_004AF7F8;
        break;
    case 4:
        str = D_004AF828;
        break;
    case 5:
        str = D_004AF848;
        break;
    default:
        str = D_004AF8B8;
        break;
    }
    if (param_2 != NULL) {
        u32 len = (str != NULL) ? StrLen(str) : 0;
        String_Assign(param_2, str, len);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_00265278);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_002653A0);

void FUN_002653e0(f32 value) {
    CDraw_ms_fFOV = value;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
f32 FUN_002653f0(void) {
    CDraw_ms_fAspectRatio = 0.0f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        if (TheCamera_m_WideScreenOn != 0) {
            CDraw_ms_fAspectRatio = 5.0f / 3.0f;
        } else {
            CDraw_ms_fAspectRatio = 16.0f / 9.0f;
        }
    } else {
        if (TheCamera_m_WideScreenOn != 0) {
            CDraw_ms_fAspectRatio = 1.25f;
        } else {
            CDraw_ms_fAspectRatio = 4.0f / 3.0f;
        }
    }
    return CDraw_ms_fAspectRatio;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002653f0);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002654a0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265768);

void FUN_00265858(void) {
    FUN_00265768(D_005102C0, 2);
}

__asm__(".balign 8\n");

void* FUN_00265880(void) {
    if (D_005102EC == 0) {
        FUN_002654a0(D_005102C0);
        D_005102EC = 1;
        atexit(FUN_00265858);
    }
    return D_005102C0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_002658D8);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265918);

void FUN_00265ad0(void) {
    FUN_00265918(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_00265AF0);

s32 FUN_00265b70(void) {
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_Clear(gpEmpireHudList);
    return 0;
}

s32 FUN_00265bb0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00105118(gpEmpireHudList, ScriptParams[0], ScriptParams[1], ScriptParams[2]);
    return 0;
}

s32 FUN_00265c28(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00105170(gpEmpireHudList, ScriptParams[0], ScriptParams[1], ScriptParams[2]);
    return 0;
}

s32 FUN_00265ca0(CRunningScript* script) {
    GsRGBA tmp;
    GsRGBA col;
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    RGBA_Make(&tmp, (u8)ScriptParams[1], (u8)ScriptParams[2], (u8)ScriptParams[3], (u8)ScriptParams[4]);
    col.r = tmp.r;
    col.g = tmp.g;
    col.b = tmp.b;
    col.a = tmp.a;
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_001051c8(gpEmpireHudList, ScriptParams[0], &col);
    return 0;
}

s32 FUN_00265d48(CRunningScript* script) {
    GsRGBA tmp;
    GsRGBA col;
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    RGBA_Make(&tmp, (u8)ScriptParams[1], (u8)ScriptParams[2], (u8)ScriptParams[3], (u8)ScriptParams[4]);
    col.r = tmp.r;
    col.g = tmp.g;
    col.b = tmp.b;
    col.a = tmp.a;
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00105228(gpEmpireHudList, ScriptParams[0], &col);
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265df0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265f20);

s32 FUN_00266080(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_ClearSubEntries(gpEmpireHudList, ScriptParams[0]);
    return 0;
}

s32 FUN_002660e0(CRunningScript* script) {
    GsRGBA tmp;
    GsRGBA col;
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    RGBA_Make(&tmp, (u8)ScriptParams[1], (u8)ScriptParams[2], (u8)ScriptParams[3], (u8)ScriptParams[4]);
    col.r = tmp.r;
    col.g = tmp.g;
    col.b = tmp.b;
    col.a = tmp.a;
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106250(gpEmpireHudList, ScriptParams[0], &col);
    return 0;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00266188(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106298(gpEmpireHudList, ScriptParams[0], *(f32*)&ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266188);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_002661f8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_001062d0(gpEmpireHudList, ScriptParams[0], ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002661f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00266268(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106310(gpEmpireHudList, ScriptParams[0], ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266268);
#endif

s32 FUN_002662d8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106350(gpEmpireHudList, ScriptParams[0], ScriptParams[1], ScriptParams[2]);
    return 0;
}

s32 FUN_00266350(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_RemoveSubEntry(gpEmpireHudList, ScriptParams[0]);
    return 0;
}

s32 FUN_002663b0(CRunningScript* script) {
    GsRGBA tmp;
    GsRGBA col;
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    RGBA_Make(&tmp, (u8)ScriptParams[2], (u8)ScriptParams[3], (u8)ScriptParams[4], (u8)ScriptParams[5]);
    col.r = tmp.r;
    col.g = tmp.g;
    col.b = tmp.b;
    col.a = tmp.a;
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106570(gpEmpireHudList, ScriptParams[0], (s8)ScriptParams[1], &col);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266458);

s32 FUN_00266588(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00106768(gpEmpireHudList, ScriptParams[0], ScriptParams[1], ScriptParams[2]);
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_00266600);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266608);

void FUN_00266738(u64 a, u64 b, u64 c, u64 d, u64 e, u64 f, u64 g, u64 h) {
    u8* p = FUN_002668f0(a, b, g, h, (void*)FUN_00266868, 0);
    FUN_00266838(f, e, d, c, p);
}

void* FUN_002667b0(u64 a, u64 b, u64 c, u64 d, u64 e, u64 f, u64 g, u64 h) {
    u8* p = FUN_002668f0(a, b, g, h, (void*)FUN_002668d0, 1);
    FUN_00266838(f, e, d, c, p);
    return p;
}

void FUN_00266838(u64 a, u64 b, u64 c, u64 d, u8* p) {
    *(u64*)(p + 0x30) = ((d & 0xff) << 24) | ((c & 0xff) << 16) | ((b & 0xff) << 8) | (a & 0xff);
}

void* FUN_00266868(s32 count) {
    u32 ret = GsBuffer.unk18;
    u32 space = GsBuffer_GetFreeSpace(&GsBuffer);
    void* out = NULL;
    s32 bytes = count << 4;
    if ((u32)bytes <= space) {
        GsBuffer.unk18 += bytes;
        out = (void*)ret;
    }
    return out;
}

void FUN_002668d0(s32 x) {
    OperatorNewArray(x << 4);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002668f0);

void FUN_00266b48(f32 x) {
    FloatToInt(x * 16.0f);
}

}
