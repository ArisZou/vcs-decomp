#include "common.h"
#include "CRunningScript.h"

struct lua_State;
struct luaL_Buffer;

struct MatchState {
    const char* src_init;
    const char* src_end;
    lua_State* L;
    s32 level;
    struct {
        const char* init;
        long len;
    } capture[32];
};

#define CAP_UNFINISHED (-1)
#define CAP_POSITION (-2)

extern "C" {
    const char* luaL_checklstring(lua_State*, s32, u32*) __asm__("FUN_0019a218");
    f32 luaL_checknumber(lua_State*, s32) __asm__("FUN_0019a318");
    void lua_pushnumber(lua_State*, f32) __asm__("FUN_00109e80");
    void lua_pushlstring(lua_State*, const char*, u32) __asm__("FUN_00109ea0");
    s32 luaL_error(lua_State*, const char*, ...) __asm__("FUN_00199ea8");
    void luaL_checkstack(lua_State*, s32, const char*) __asm__("FUN_0019a128");
    void luaL_checktype(lua_State*, s32, s32) __asm__("FUN_0019a178");
    void luaL_buffinit(lua_State*, char*) __asm__("FUN_0019aca8");
    s32 FUN_0010a750(lua_State*, s32 (*)(lua_State*), void*);
    void FUN_0019aba0(char*);
    void luaL_addlstring(void*, ...) __asm__("FUN_0019ab08");
    void lua_settop(lua_State*, s32) __asm__("FUN_00109788");
    void lua_pushcclosure(lua_State*, s32 (*)(lua_State*), s32) __asm__("FUN_0010a068");
    void luaL_openlib(lua_State*, const char*, const void*, s32) __asm__("FUN_0019a4f8");
    s32 MemCmp(const void*, const void*, u32) __asm__("FUN_0045cd7c");
    const char* strchr(const char*, s32) __asm__("FUN_0045d27c");
    s32 StrLen(const char*) __asm__("FUN_0045d680");
    void FUN_0045f180(const char*);

    void CRunningScript_CollectParameters(CRunningScript*, u32*, s16, s32*) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(CRunningScript*, u32*, s16) __asm__("FUN_00254f70");
    s32 GetScriptZoneStat(CRunningScript*, u16, u16) __asm__("FUN_00258d38");
    void* GetPad(s32) __asm__("FUN_002852a8");
    s32 CPad_GetLeftStickX(void*) __asm__("FUN_00287640");
    s32 CPad_GetLeftStickY(void*) __asm__("FUN_00287678");

    void* FUN_001ad900(void*);
    void FUN_001ad960(void*);
    void FUN_001ae390(void*);
    void FUN_004718b0(void);
    void* FUN_0031bb00(void*, u8);
    void FUN_0031b830(void*);

    extern s32 D_00489ED4;
    extern u8* D_00489EDC;
    extern s32 D_0070CF84;
    extern u8* D_0070D528;
    extern const char D_004BB610[];
    extern const char D_004BB618[];
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern void* D_0048F524;
    extern void* D_00491650;
    extern const char D_004BBD88[];
    extern const char D_004BBDA8[];
    extern const char D_004BBDC0[];
    extern const char D_004BBEA0[];
    extern const char D_004BBF88[];
    extern const char D_004BC150[];
    extern const u8 D_004BC1B8[];
    extern u8 VU1MicrocodeStart[] __asm__("func_002AC130");
    extern u8 D_002AC3F0[];

    void FUN_003a6db8(const char*);
    s32 FUN_003a8aa0(s32, s32);
    s32 FUN_003a8bd8(s32, const char*, const char*);
    s32 FUN_003a8ce0(s32, const char*, const char*);
    const char* FUN_003a9120(MatchState*, const char*, const char*);
    s32 FUN_003a9858(lua_State*);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a6cc8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a6db8);

    void FUN_003a7138(char* str) {
        if (D_0070CF84 != 0) {
            char* dst = str;
            while (*str != '\0') {
                if (*str == '\x1b') {
                    str++;
                    do {
                    } while (*str++ != 'm');
                } else {
                    *dst++ = *str++;
                }
            }
            *dst = '\0';
        }
    }
    __asm__(".balign 8\n");

    void FUN_003a71b0(void) {
        FUN_003a6db8(D_004BB610);
        FUN_0045f180(D_004BB618);
        FUN_0045f180(D_004BB618);
    }

    void FUN_003a71f0(void) {
        if (D_00489ED4 == 0) {
            FUN_003a71b0();
        }
        *D_00489EDC = 0;
        D_0070D528 = D_00489EDC;
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7230);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a73f8);

    s32 FUN_003a75a8(const char* str) {
        s32 len = StrLen(str);
        while (*str != '\0') {
            if (*str == '\x1b') {
                do {
                    str++;
                    len--;
                } while (*str != 'm');
                len--;
                str++;
            } else {
                str++;
            }
        }
        return len;
    }

    const char* FUN_003a7628(const char* str) {
        const char* p;
        while (1) {
            p = strchr(str, '%');
            if (p == NULL) {
                return NULL;
            }
            if (p[1] != '%') {
                return p;
            }
            str = p + 2;
        }
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7670);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", func_003A79E8);

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
    void FUN_003a7a28(void* pkt) {
        *(u32*)((u8*)pkt + 0x4C) = (((u32)D_002AC3F0 - (u32)VU1MicrocodeStart) >> 3) | 0x14000000;
        *(u64*)pkt = 0x60000004;
        *(u32*)((u8*)pkt + 8) = 0x6C048000;
        *(u32*)((u8*)pkt + 0xC) = 0;
    }
#else
INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7a28);
#endif

    void FUN_003a7a70(void* dst, const f32* src) {
        f32* p = (f32*)((u8*)dst + 0xC);
        u32 i = 0;
        do {
            *p++ = *src++;
            i++;
        } while (i < 16);
    }
    __asm__(".balign 8\n");

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
    s32 FUN_003a7aa0(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
        script->UpdateCompareFlag(GetScriptZoneStat(script, (u16)ScriptParams[0], (u16)ScriptParams[1]) != 0);
        return 0;
    }
#else
INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7aa0);
#endif
    __asm__(".balign 8\n");

    s32 FUN_003a7b78(CRunningScript* script) {
        u8* p = (u8*)GetPad(0);
        ScriptParams[0] = *(u16*)(p + 0x92);
        CRunningScript_StoreParameters(script, &script->m_nIp, 1);
        return 0;
    }

    s32 FUN_003a7bc0(CRunningScript* script) {
        CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
        void* p = GetPad(ScriptParams[0]);
        ScriptParams[0] = CPad_GetLeftStickX(p);
        ScriptParams[1] = CPad_GetLeftStickY(p);
        ScriptParams[2] = *(s16*)((u8*)p + 6);
        ScriptParams[3] = *(s16*)((u8*)p + 8);
        CRunningScript_StoreParameters(script, &script->m_nIp, 4);
        return 0;
    }
    __asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a7c68);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8118);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", func_003A8258);

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (.rodata jump table symbol diff)
    s32 FUN_003a8270(s32 arg) {
        s32 res = -1;
        switch (arg) {
        case 1: res = 3; break;
        case 2: res = 5; break;
        case 3: res = 0x20; break;
        case 4: res = 0x16; break;
        case 5: res = 0x22; break;
        case 6: res = 0x18; break;
        case 7: res = 0x29; break;
        case 8: res = 0x33; break;
        case 9: res = 0x2B; break;
        case 10: res = 0x35; break;
        case 12: res = 0x2A; break;
        case 11: res = 0x34; break;
        case 13: res = 0x21; break;
        case 14: res = 0x17; break;
        case 15: res = 0x1F; break;
        case 16: res = 0x15; break;
        case 17: res = 4; break;
        }
        return res;
    }
#else
INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8270);
#endif

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (mtc1 hazard nop diff only)
    s32 FUN_003a8328(lua_State* L) {
        u32 len;
        luaL_checklstring(L, 1, &len);
        lua_pushnumber(L, (f32)len);
        return 1;
    }
#else
INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8328);
#endif

    long FUN_003a8398(long pos, u32 len) {
        return (pos >= 0) ? pos : (long)len + pos + 1;
    }
    __asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a83b8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a84b0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8580);

    s32 FUN_003a8650(lua_State* L) {
        char buf[1040];
        u32 l;
        const char* s = luaL_checklstring(L, 1, &l);
        s32 n = (s32)luaL_checknumber(L, 2);
        luaL_buffinit(L, buf);
        while (n-- > 0) {
            luaL_addlstring(buf, s, l);
        }
        FUN_0019aba0(buf);
        return 1;
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a86e0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8788);

    s32 FUN_003a8860(lua_State* L, s32 a1, s32 a2, void* ud) {
        luaL_addlstring(ud);
        return 1;
    }

    s32 FUN_003a8880(lua_State* L) {
        char buf[1040];
        luaL_checktype(L, 1, 6);
        luaL_buffinit(L, buf);
        if (FUN_0010a750(L, (s32 (*)(lua_State*))FUN_003a8860, buf) == 0) {
            luaL_error(L, D_004BBD88);
        }
        FUN_0019aba0(buf);
        return 1;
    }
    __asm__(".balign 8\n");

    s32 FUN_003a88f0(MatchState* ms, s32 l) {
        l -= '1';
        if (l < 0 || l >= ms->level || ms->capture[l].len == CAP_UNFINISHED)
            return luaL_error(ms->L, D_004BBDA8);
        return l;
    }

    s32 FUN_003a8950(MatchState* ms) {
        s32 level = ms->level;
        for (level--; level >= 0; level--)
            if (ms->capture[level].len == CAP_UNFINISHED) return level;
        return luaL_error(ms->L, D_004BBDC0);
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a89b0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8aa0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8bd8);

    s32 FUN_003a8ce0(s32 c, const char* p, const char* ep) {
        switch (*p) {
        case '.': return 1;
        case '%': return FUN_003a8aa0(c, p[1]);
        case '[': return FUN_003a8bd8(c, p, ep - 1);
        default: return (u8)*p == c;
        }
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8d60);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a8e20);

    const char* FUN_003a8ed8(MatchState* ms, const char* s, const char* p, const char* ep) {
        for (;;) {
            const char* res = FUN_003a9120(ms, s, ep + 1);
            if (res != NULL) {
                return res;
            }
            if (s < ms->src_end && FUN_003a8ce0((u8)*s, p, ep)) {
                s++;
            } else {
                return NULL;
            }
        }
    }
    __asm__(".balign 8\n");

    const char* FUN_003a8f60(MatchState* ms, const char* s, const char* p, long what) {
        const char* res;
        s32 level = ms->level;
        if (level >= 32) {
            luaL_error(ms->L, D_004BBEA0);
        }
        ms->capture[level].init = s;
        ms->capture[level].len = what;
        ms->level = level + 1;
        if ((res = FUN_003a9120(ms, s, p)) == NULL) {
            ms->level--;
        }
        return res;
    }

    const char* FUN_003a9010(MatchState* ms, const char* s, const char* p) {
        s32 l = FUN_003a8950(ms);
        const char* res;
        ms->capture[l].len = s - ms->capture[l].init;
        if ((res = FUN_003a9120(ms, s, p)) == NULL) {
            ms->capture[l].len = CAP_UNFINISHED;
        }
        return res;
    }
    __asm__(".balign 8\n");

    const char* FUN_003a9098(MatchState* ms, const char* s, s32 l) {
        l = FUN_003a88f0(ms, l);
        s32 len = ms->capture[l].len;
        if ((u32)(ms->src_end - s) >= (u32)len && MemCmp(ms->capture[l].init, s, len) == 0) {
            return s + len;
        }
        return NULL;
    }
    __asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9120);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9400);

    void FUN_003a94c8(MatchState* ms, s32 i) {
        s32 l = ms->capture[i].len;
        if (l == CAP_UNFINISHED) {
            luaL_error(ms->L, D_004BBF88);
        }
        if (l == CAP_POSITION) {
            lua_pushnumber(ms->L, (f32)(ms->capture[i].init - ms->src_init + 1));
        } else {
            lua_pushlstring(ms->L, ms->capture[i].init, l);
        }
    }

    s32 FUN_003a9570(MatchState* ms, const char* s, const char* e) {
        luaL_checkstack(ms->L, ms->level, D_004BBEA0);
        if (ms->level == 0 && s) {
            lua_pushlstring(ms->L, s, e - s);
            return 1;
        } else {
            s32 i;
            for (i = 0; i < ms->level; i++) {
                FUN_003a94c8(ms, i);
            }
            return ms->level;
        }
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9610);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9858);

    s32 FUN_003a9978(lua_State* L) {
        luaL_checklstring(L, 1, NULL);
        luaL_checklstring(L, 2, NULL);
        lua_settop(L, 2);
        lua_pushnumber(L, 0.0f);
        lua_pushcclosure(L, FUN_003a9858, 3);
        return 1;
    }
    __asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a99e8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9b88);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9db8);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003a9f70);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa0e0);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", func_003AA27C);

    s32 FUN_003aa3a8(lua_State* L) {
        luaL_openlib(L, D_004BC150, D_004BC1B8, 0);
        return 1;
    }

    void* FUN_003aa3d8(void* self) {
        FUN_001ad900(self);
        *(void**)((u8*)self + 0x50) = &D_00491650;
        return self;
    }
    __asm__(".balign 8\n");

    void FUN_003aa410(void* self) {
        *(void**)((u8*)self + 0x50) = &D_00491650;
        FUN_001ad960(self);
    }

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa438);

INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa4c8);

    void FUN_003aa598(void* self) {
        FUN_001ae390(self);
    }
    __asm__(".balign 8\n");

#ifdef NON_MATCHING
    // Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
    void FUN_003aa5b8(void* self, u32 idx) {
        if (D_0048F524 == NULL) {
            FUN_004718b0();
        }
        FUN_0031b830(FUN_0031bb00(D_0048F524, (u8)idx));
    }
#else
INCLUDE_ASM("asm/nonmatchings/misc_003a6cc8", FUN_003aa5b8);
#endif
}
