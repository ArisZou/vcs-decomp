#include "common.h"
#include "CRunningScript.h"

extern "C" {
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern u8 D_004B80E8[];
    extern u8 D_004B80F8[];
    extern u8 gScriptNetContext[] __asm__("D_006EDEC0");
    extern u8 D_006F2780[];
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern s32 D_006F4A40[];
    extern u32 D_0048A624;
    extern u32 D_0048A660;

    void* luaL_checkudata(void*, s32, void*) __asm__("FUN_0019a088");
    void luaL_getmetatable(void*, void*) __asm__("FUN_0019a058");
    u16* lua_newuserdata(void*, s32) __asm__("FUN_0010a980");
    s32 lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
    s32 lua_toboolean(void*, s32) __asm__("FUN_00109be8");
    f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
    void ReadLuaVector3(void*, void*, s32, s32) __asm__("FUN_0021a2d8");
    void FUN_0017c438(f32, f32, f32, s32);
    void FUN_0017c4e0(void);
    void CRunningScript_CollectParameters(u8*, u32*, s16, s32*) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(u8*, u32*, s16) __asm__("FUN_00254f70");
    void RemoveWaypoint(void*, s32) __asm__("FUN_00359450");
    void ScriptEffectList_Remove(void*, s32) __asm__("FUN_002285a8");
    void SetWaypointManagerUnk24(void*, s32) __asm__("FUN_00359a00");

    u8* FUN_00332648(u8*, u32);
    void FUN_00332650(u8*);
    void FUN_00332768(u8*);
    s32 FUN_00332840(u8*);
    void FUN_00332ab0(u8*);
    void FUN_00332ae0(u8*, u32);
    u8* FUN_00332b38(u8*, s32);
    s32 FUN_00332e08(u8*);
    s32 FUN_00332f28(u8*);
    u8* FUN_00333020(u8*, s32);
    s32 FUN_00333188(u8*);
    s32 FUN_00333d80(u8*);
    s32 FUN_00333dd0(u8*);
    s32 func_00333EA0(u8*);
    s32 func_00333F10(u8*);

    void FUN_002aadc8(s32);
    void FUN_002aae88(void*, u32, s32, s32);
    void RpClumpForAllAtomics(u8*, u8* (*)(u8*, u32), s32) __asm__("FUN_002c01f8");
    void lua_pushboolean(u8*, s32) __asm__("FUN_0010a148");
}

extern "C" {

u8* FUN_00332648(u8* p, u32) {
    return p;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332650);

void FUN_00332768(u8* p) {
    u32* node = *(u32**)(p + 8);
    u32* head = (u32*)(p + 8);
    while (node != head) {
        u32* next = (u32*)*node;
        FUN_00332650((u8*)node - 0x1C);
        node = next;
    }
}

void FUN_003327c0(u8* p) {
    FUN_00332648(p, 0);
    FUN_00332650(p);
}

void FUN_003327f0(u8* p) {
    RpClumpForAllAtomics(p, FUN_00332648, 0);
    FUN_00332768(p);
}

u8* FUN_00332828(u8* p, u8 a) {
    p[0x60] = a;
    *(u32*)(p + 4) = 0;
    return p;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00332838);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00332840(u8* p) {
    if (*(u32*)(p + 4) != 0)
        return 1;
    u8 b = *(u8*)(p + 0x60);
    if (b == 0) {
        FUN_002aadc8(0);
        b = *(u8*)(p + 0x60);
    }
    FUN_002aae88(D_006F2780 + b * 0x1C0, b, 0, 0x20);
    *(u32*)(p + 4) = 1;
    FUN_00332ab0(p);
    return *(u32*)(p + 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332840);
#endif

void FUN_003328c0(u8* p) {
    *(u32*)(p + 4) = 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_003328c8);

void FUN_00332ab0(u8* p) {
    s32 i = 0x13;
    u32* q = (u32*)(p + 0x54);
    do {
        *q = 0;
        i--;
        q--;
    } while (i >= 0);
    *(u32*)(p + 0x58) = 0;
    *(u32*)(p + 0x5c) = 0;
}

void FUN_00332ae0(u8* script, u32 val) {
    u16* p = lua_newuserdata(script, 2);
    *p = val;
    luaL_getmetatable(script, D_004B80E8);
    lua_setmetatable(script, -2);
}

u8* FUN_00332b38(u8* script, s32 id) {
    return (u8*)luaL_checkudata(script, id, D_004B80E8);
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332b58);

s32 FUN_00332e08(u8* script) {
    u16* p = (u16*)FUN_00332b38(script, 1);
    if (p != 0 && *p != 0xFFFF) {
        u8* base = gScriptNetContext;
        base += 0xD4;
        RemoveWaypoint(base, *p);
        *p = 0xFFFF;
    }
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332e68);

s32 FUN_00332f28(u8* script) {
    s32 v = lua_toboolean(script, 1);
    u8* base = gScriptNetContext;
    base += 0xD4;
    SetWaypointManagerUnk24(base, v != 0);
    return 0;
}

s32 FUN_00332f60(u8* script) {
    f32 v[3];
    ReadLuaVector3(v, script, 1, 1);
    FUN_0017c438(v[0], v[1], v[2], 1);
    return 0;
}

s32 FUN_00332fa0(void) {
    FUN_0017c4e0();
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00332FC0);

void FUN_00332fc8(u8* script, u32 val) {
    u16* p = lua_newuserdata(script, 2);
    *p = val;
    luaL_getmetatable(script, D_004B80F8);
    lua_setmetatable(script, -2);
}

u8* FUN_00333020(u8* script, s32 id) {
    return (u8*)luaL_checkudata(script, id, D_004B80F8);
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333040);

s32 FUN_00333188(u8* script) {
    u16* p = (u16*)FUN_00333020(script, 1);
    if (p != 0 && *p != 0xFFFF) {
        u8* base = gScriptNetContext;
        base += 0xFC;
        ScriptEffectList_Remove(base, *p);
        *p = 0xFFFF;
    }
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_003331E8);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_003331f0);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333710);

s32 FUN_00333ce8(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 6, ScriptParams);
    return 0;
}

s32 FUN_00333d18(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    return 0;
}

s32 FUN_00333d48(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    return 0;
}

s32 func_00333D78(void) {
    return 0;
}

s32 FUN_00333d80(u8* script) {
    ScriptParams[0] = D_006F4A40[0];
    ScriptParams[1] = D_006F4A40[1];
    ScriptParams[2] = D_006F4A40[2];
    CRunningScript_StoreParameters(script, (u32*)(script + 0x10), 3);
    return 0;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00333dd0(u8* script) {
    f32* out = (f32*)ScriptParams;
    out[0] = *(f32*)(TheCamera + 0x570) + *(f32*)(TheCamera + 0x560);
    out[1] = *(f32*)(TheCamera + 0x574) + *(f32*)(TheCamera + 0x564);
    out[2] = *(f32*)(TheCamera + 0x578) + *(f32*)(TheCamera + 0x568);
    CRunningScript_StoreParameters(script, (u32*)(script + 0x10), 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333dd0);
#endif

s32 func_00333E40(void) {
    return 0;
}

s32 func_00333E48(void) {
    return 0;
}

s32 func_00333E50(void) {
    return 0;
}

s32 func_00333E58(void) {
    return 0;
}

s32 func_00333E60(void) {
    return 0;
}

s32 func_00333E68(void) {
    return 0;
}

s32 FUN_00333e70(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    return 0;
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 func_00333EA0(u8* p) {
    u16 t = *(u16*)(p + 0x206);
    u32 an = (*(u8*)(p + 0x20C) != 0);
    if (t == 0) {
        *(u8*)(p + 0x209) = an;
    } else {
        u16 nt = t - 1;
        *(u16*)(p + 0x206) = nt;
        if (t < 9) {
            *(u8*)(p + 0x209) = (*(u8*)(p + 0x209) != 0) ? an : 0;
        } else {
            u8 ns = (*(u8*)(p + 0x209) == 0) ? an : 1;
            *(u8*)(p + 0x209) = ns;
            if (nt < 0x15)
                *(u16*)(p + 0x206) = 0;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00333EA0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 func_00333F10(u8* p) {
    u16 t = *(u16*)(p + 0x206);
    u32 an = (*(u8*)(p + 0x20C) != 0);
    u32 gn = (D_0048A624 != 0);
    u32 ns = an ^ gn;
    if (t == 0) {
        *(u8*)(p + 0x209) = ns;
    } else {
        u16 nt = t - 1;
        *(u16*)(p + 0x206) = nt;
        if (t < 9) {
            *(u8*)(p + 0x209) = (*(u8*)(p + 0x209) != 0) ? ns : 0;
        } else {
            u8 v = (*(u8*)(p + 0x209) == 0) ? ns : 1;
            *(u8*)(p + 0x209) = v;
            if (nt < 0x15)
                *(u16*)(p + 0x206) = 0;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00333F10);
#endif

s32 FUN_00333fa0(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    D_0048A624 = (ScriptParams[0] != 0);
    return 0;
}

s32 func_00333FE8(void) {
    return 0;
}

s32 FUN_00333ff0(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 10, ScriptParams);
    return 0;
}

s32 FUN_00334020(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 6, ScriptParams);
    return 0;
}

s32 FUN_00334050(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    return 0;
}

s32 FUN_00334080(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    return 0;
}

s32 FUN_003340b0(u8* script) {
    CRunningScript_CollectParameters(script, (u32*)(script + 0x10), 1, ScriptParams);
    return 0;
}

s32 func_003340E0(void) {
    D_0048A660 = 1;
    return 0;
}

} // extern "C"
