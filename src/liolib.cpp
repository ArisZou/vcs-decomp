#include "common.h"
#include "misc_00408380.h"

struct lua_State;

extern "C" {
    extern const char D_004B5AB0[];
    extern const char D_004B5AB8[];
    extern const char D_004B5AC0[];
    extern const char D_004B5AC8[];
    extern const char D_004B5AD8[];
    extern const char D_004B5AE8[];
    extern const char D_004B5AF0[];
    extern const char D_004B5B10[];
    extern const char D_004B5B18[];
    extern const char D_004B5B20[];
    extern const char D_004B5B28[];
    extern const char D_004B5B38[];
    extern const char D_004B5B40[];
    extern const char D_004B5B58[];
    extern const char D_004B5B60[];
    extern const char D_004B5B68[];

    struct GsRegPair {
        u64 val;
        u64 reg;
    };

    extern void** D_0048D36C;
    extern s32 GsRegQueueCount __asm__("D_00488308");
    extern s32 D_004883C8;
    extern s32 D_004883CC;
    extern s32 D_004883D0;
    extern u8 D_00520F50[];
    extern s32 D_00520F80;
    extern GsBuffer00520F90 GsBuffer __asm__("D_00520F90");
    extern GsState006EDCA0 GsState __asm__("D_006EDCA0");
    extern u64 D_006EDCD0[];
    extern GsRegPair D_00729510Regs[] __asm__("D_00729510");
    extern f32 D_004E4878;

    s32 lua_gettop(lua_State* L) __asm__("FUN_00109770");
    void lua_pushvalue(lua_State* L, s32 idx) __asm__("FUN_00109928");
    s32 lua_type(lua_State* L, s32 idx) __asm__("FUN_00109970");
    const char* lua_tostring(lua_State* L, s32 idx) __asm__("FUN_00109c38");
    void* lua_touserdata(lua_State* L, s32 idx) __asm__("FUN_00109d48");
    void lua_pushnil(lua_State* L) __asm__("FUN_00109e68");
    void lua_pushnumber(lua_State* L, f32 n) __asm__("FUN_00109e80");
    void lua_pushlstring(lua_State* L, const char* s, u32 len) __asm__("FUN_00109ea0");
    void lua_pushstring(lua_State* L, const char* s) __asm__("FUN_00109f28");
    const char* lua_pushfstring(lua_State* L, const char* fmt, ...) __asm__("FUN_00109fe8");
    void lua_pushcclosure(lua_State* L, void* fn, s32 n) __asm__("FUN_0010a068");
    void lua_pushboolean(lua_State* L, s32 b) __asm__("FUN_0010a148");
    void lua_rawget(lua_State* L, s32 idx) __asm__("FUN_0010a1e0");
    void lua_rawset(lua_State* L, s32 idx) __asm__("FUN_0010a448");
    s32 lua_setmetatable(lua_State* L, s32 idx) __asm__("FUN_0010a520");
    void* lua_newuserdata(lua_State* L, u32 size) __asm__("FUN_0010a980");

    s32 luaL_argerror(lua_State* L, s32 narg, const char* extramsg) __asm__("FUN_00199ca0");
    s32 luaL_error(lua_State* L, const char* fmt, ...) __asm__("FUN_00199ea8");
    void luaL_getmetatable(lua_State* L, const char* tname) __asm__("FUN_0019a058");
    void* luaL_checkudata(lua_State* L, s32 ud, const char* tname) __asm__("FUN_0019a088");
    const char* luaL_checklstring(lua_State* L, s32 narg, u32* len) __asm__("FUN_0019a218");
    const char* luaL_optlstring(lua_State* L, s32 narg, const char* def, u32* len) __asm__("FUN_0019a290");

    void DmaChainAppend(void* addr, void* data) __asm__("FUN_00272268");
    void InitDmacState(void) __asm__("FUN_00272318");
    void DmaSetChannelConfig(s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_002723a0");
    void DmaStartChain(s32, void*) __asm__("FUN_002723e8");
    s32 DmaSyncChannel(s32, s32) __asm__("FUN_00272480");

    void Timer2_BindTexture(s32, s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_002f62b8");
    void Timer2_UploadClut(s32, s32, s32, s32, s32) __asm__("FUN_002f6a78");
    void Timer2_SetTextureLod(s32, s32, s32, s32) __asm__("FUN_002f6f58");
    f32 Timer2_Log2(f32) __asm__("FUN_002f7008");
    void Timer2_SetTextureMatrix(void*) __asm__("FUN_002f7090");
    void Timer2_ResetCounters(void) __asm__("FUN_002f7348");
    void Timer2_SetRenderState(s32) __asm__("FUN_002f7388");

    void WaitVBlank(void) __asm__("FUN_003703b8");
    void RegisterVBlankCallback(void (*)(void), s32) __asm__("FUN_003703f0");
    void WaterLevel_FlipDisplay(void) __asm__("FUN_003706c8");
    u32 WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
    u32 WaterLevel_GetNextDisplayBufferBase(void) __asm__("FUN_00370b38");
    u32 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
    u32 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");

    void CMatrix_ResetOrientation(void*) __asm__("FUN_004037e8");
    void CMatrix_DeletingDtor(void*, s32) __asm__("FUN_00403820");
    void Set2DScaleTranslate(f32, s32, f32, s32, void*) __asm__("FUN_00403848");

    void sceGsResetPath(void) __asm__("FUN_00447548");
    void FUN_00447670(s32, s32, s32, s32);

    s32* FUN_0045cc80(void);
    void* ZeroMemory(void* s, s32 c, u32 n) __asm__("FUN_0045cfb8");
    s32 FUN_0045dd10(void* f);
    s32 FUN_0045ddc8(void* f);
    void* FUN_0045e320(const char* filename, const char* mode);
    s32 FUN_0045e578(void* f, const char* fmt, ...);
    s32 FormatString(char* s, const char* fmt, ...) __asm__("FUN_0045f378");
    void atexit(void (*fn)(void)) __asm__("FUN_00460530");
    const char* FUN_00461c10(s32 errnum);
    void FlushCache(s32 mode);

    s32 FUN_003170c0(lua_State* L, void* f, s32 arg);
    s32 FUN_00317360(lua_State* L);
    s32 FUN_003173f8(lua_State* L, void* f, s32 arg);
    void FUN_00317aa8(void);
    void FUN_00317ac8(GsBuffer00520F90* buf);
    GsBuffer00520F90* FUN_00317740(GsBuffer00520F90* buf);
    GsState006EDCA0* FUN_00317cc0(GsState006EDCA0* state);
    void FUN_00317ce8(GsState006EDCA0* state);

s32 FUN_00316610(lua_State* L, s32 status, const char* filename) {
    if (status) {
        lua_pushboolean(L, 1);
        return 1;
    } else {
        lua_pushnil(L);
        if (filename) {
            lua_pushfstring(L, D_004B5AB0, filename, FUN_00461c10(*FUN_0045cc80()));
        } else {
            lua_pushfstring(L, D_004B5AB8, FUN_00461c10(*FUN_0045cc80()));
        }
        lua_pushnumber(L, *FUN_0045cc80());
        return 3;
    }
}

void** FUN_003166d8(lua_State* L, s32 findex) {
    void** f = (void**)luaL_checkudata(L, findex, D_004B5AC0);
    if (f == NULL) {
        luaL_argerror(L, findex, D_004B5AC8);
    }
    return f;
}

s32 FUN_00316740(lua_State* L) {
    void** f = (void**)luaL_checkudata(L, 1, D_004B5AC0);
    if (f == NULL) {
        lua_pushnil(L);
    } else if (*f == NULL) {
        lua_pushlstring(L, D_004B5AD8, 11);
    } else {
        lua_pushlstring(L, D_004B5AE8, 4);
    }
    return 1;
}

void* FUN_003167c0(lua_State* L, s32 findex) {
    void** f = FUN_003166d8(L, findex);
    if (*f == NULL) {
        luaL_error(L, D_004B5AF0);
    }
    return *f;
}

void** FUN_00316810(lua_State* L) {
    void** pf = (void**)lua_newuserdata(L, 4);
    *pf = NULL;
    luaL_getmetatable(L, D_004B5AC0);
    lua_setmetatable(L, -2);
    return pf;
}

s32 FUN_00316868(lua_State* L) {
    void* f = FUN_003167c0(L, 1);
    if (f == D_0048D36C[1] || f == D_0048D36C[2] || f == D_0048D36C[3]) {
        return 0;
    } else {
        s32 ok = (FUN_0045dd10(f) == 0);
        if (ok) {
            *(void**)lua_touserdata(L, 1) = NULL;
        }
        return ok;
    }
}

s32 FUN_003168f0(lua_State* L) {
    if (lua_type(L, 1) == -1 && lua_type(L, -10002) == 5) {
        lua_pushstring(L, D_004B5B10);
        lua_rawget(L, -10002);
    }
    return FUN_00316610(L, FUN_00316868(L), NULL);
}

#ifdef NON_MATCHING
s32 FUN_00316968(lua_State* L) {
    void** f = FUN_003166d8(L, 1);
    if (*f != NULL) {
        FUN_00316868(L);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316968);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003169a8);

#ifdef NON_MATCHING
s32 FUN_00316a40(lua_State* L) {
    const char* filename = luaL_checklstring(L, 1, NULL);
    const char* mode = luaL_optlstring(L, 2, D_004B5B38, NULL);
    void** pf = FUN_00316810(L);
    *pf = FUN_0045e320(filename, mode);
    return (*pf == NULL) ? FUN_00316610(L, 0, filename) : 1;
}

s32 FUN_00316ae0(lua_State* L) {
    luaL_error(L, D_004B5B40);
    return 0;
}

void* FUN_00316b08(lua_State* L, const char* name) {
    lua_pushstring(L, name);
    lua_rawget(L, -10002);
    return FUN_003167c0(L, -1);
}

s32 FUN_00316b48(lua_State* L, const char* f, const char* mode) {
    if (lua_type(L, 1) > 0) {
        const char* filename = lua_tostring(L, 1);
        lua_pushstring(L, f);
        if (filename) {
            void** pf = FUN_00316810(L);
            *pf = FUN_0045e320(filename, mode);
            if (*pf == NULL) {
                lua_pushfstring(L, D_004B5AB0, filename, FUN_00461c10(*FUN_0045cc80()));
                luaL_argerror(L, 1, lua_tostring(L, -1));
            }
        } else {
            FUN_003167c0(L, 1);
            lua_pushvalue(L, 1);
        }
        lua_rawset(L, -10002);
    }
    lua_pushstring(L, f);
    lua_rawget(L, -10002);
    return 1;
}

s32 FUN_00316c68(lua_State* L) {
    return FUN_00316b48(L, D_004B5B58, D_004B5B38);
}

s32 FUN_00316c90(lua_State* L) {
    return FUN_00316b48(L, D_004B5B10, D_004B5B60);
}

void FUN_00316cb8(lua_State* L, s32 first, s32 toclose) {
    lua_pushlstring(L, D_004B5AC0, 5);
    lua_rawget(L, -10000);
    lua_pushvalue(L, first);
    lua_pushboolean(L, toclose);
    lua_pushcclosure(L, (void*)FUN_00317360, 3);
}

s32 FUN_00316d38(lua_State* L) {
    FUN_003167c0(L, 1);
    FUN_00316cb8(L, 1, 0);
    return 1;
}

s32 FUN_00316d78(lua_State* L) {
    if (lua_type(L, 1) <= 0) {
        lua_pushstring(L, D_004B5B58);
        lua_rawget(L, -10002);
        return FUN_00316d38(L);
    } else {
        const char* filename = luaL_checklstring(L, 1, NULL);
        void** pf = FUN_00316810(L);
        *pf = FUN_0045e320(filename, D_004B5B38);
        if (*pf == NULL) {
            luaL_argerror(L, 1, FUN_00461c10(*FUN_0045cc80()));
        }
        FUN_00316cb8(L, lua_gettop(L), 1);
        return 1;
    }
}

s32 FUN_00316e58(lua_State* L, void* f) {
    f32 d;
    if (FUN_0045e578(f, D_004B5B68, &d) == 1) {
        lua_pushnumber(L, d);
        return 1;
    } else {
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316a40);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316ae0);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316b08);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316b48);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316c68);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316c90);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316cb8);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316d38);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316d78);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316e58);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316ea8);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00316f30);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317000);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003170c0);

#ifdef NON_MATCHING
s32 FUN_003172e8(lua_State* L) {
    return FUN_003170c0(L, FUN_00316b08(L, D_004B5B58), 1);
}

s32 FUN_00317328(lua_State* L) {
    return FUN_003170c0(L, FUN_003167c0(L, 1), 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003172e8);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317328);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317360);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003173f8);

#ifdef NON_MATCHING
s32 FUN_00317538(lua_State* L) {
    return FUN_003173f8(L, FUN_00316b08(L, D_004B5B10), 1);
}

s32 FUN_00317578(lua_State* L) {
    return FUN_003173f8(L, FUN_003167c0(L, 1), 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317538);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317578);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003175b0);

#ifdef NON_MATCHING
s32 FUN_003176b8(lua_State* L) {
    return FUN_00316610(L, FUN_0045ddc8(FUN_00316b08(L, D_004B5B10)) == 0, NULL);
}

s32 FUN_00317700(lua_State* L) {
    return FUN_00316610(L, FUN_0045ddc8(FUN_003167c0(L, 1)) == 0, NULL);
}

GsBuffer00520F90* FUN_00317740(GsBuffer00520F90* buf) {
    ZeroMemory(buf, 0, sizeof(GsBuffer00520F90));
    buf->unk08 = -1;
    buf->unk14 = -1;
    buf->unk0C = *(volatile s32*)&buf->unk08;
    return buf;
}

void FUN_00317788(GsBuffer00520F90* buf) {
    buf->unk1CCD00 = 0;
    InitDmacState();
    DmaSetChannelConfig(1, 1, 1, 0, 0, 0, 0);
    RegisterVBlankCallback(FUN_00317aa8, 0);
}

void FUN_003177e0(u64* pkt) {
    u32 w = WaterLevel_GetCurrentDisplayXOffset();
    u32 h = WaterLevel_GetNextDisplayBufferBase();
    u32 psm = WaterLevel_GetDisplayWidth();
    u32 tex = WaterLevel_GetDisplayHeight();

    pkt[0] = 0x70000005;
    *(u32*)(pkt + 1) = 0;
    pkt[6] = 0;
    *(u32*)((u8*)pkt + 0xc) = 0x50000005;
    pkt[2] = 0x1000000000008004ULL;
    pkt[3] = 0xe;
    pkt[5] = 0x50;
    pkt[7] = 0x51;
    pkt[9] = 0x52;
    pkt[11] = 0x53;
    pkt[10] = 2;
    pkt[4] = ((u64)(psm >> 6) << 48) | ((u64)((w << 11) >> 6) << 32) |
             ((u64)(psm >> 6) << 16) | (u64)((h << 11) >> 6);
    pkt[8] = ((u64)tex << 32) | (u64)psm;
    FlushCache(0);
    DmaStartChain(1, pkt);
    DmaSyncChannel(1, 1000);
}

void FUN_00317900(void) {
    if (D_004883CC != 0) {
        FUN_003177e0(D_006EDCD0);
    }
}

void FUN_00317930(void) {
    D_004883CC = 0;
    if (D_004883D0 != 0 || DmaSyncChannel(1, D_004883C8) != 1) {
        D_004883CC = 1;
        FUN_00447670(0, 1, 2, 0);
        sceGsResetPath();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003176b8);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317700);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317740);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317788);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003177e0);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317900);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317930);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003179a0);

#ifdef NON_MATCHING
void FUN_00317aa8(void) {
    FUN_00317ac8(&GsBuffer);
}

void FUN_00317ac8(GsBuffer00520F90* buf) {
    buf->unk04++;
}

void FUN_00317ae0(GsBuffer00520F90* buf) {
    while (*(volatile s32*)&buf->unk0C != -1) {
        WaitVBlank();
    }
    if (buf->unk08 != -1) {
        FUN_00317930();
    }
}

s32 FUN_00317b50(GsBuffer00520F90* buf, s32 idx) {
    if (buf->unk08 == idx) {
        return DmaSyncChannel(1, 0x20) != 1;
    }
    return (idx == buf->unk14) || (idx == buf->unk0C);
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317aa8);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317ac8);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317ae0);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317b50);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317ba8);

#ifdef NON_MATCHING
void FUN_00317c38(GsBuffer00520F90* buf) {
    buf->unk1CCD00 = 1;
    if (buf->unk14 == -1) {
        s32 idx = buf->unk00 & 1;
        buf->unk14 = idx;
        buf->unk18 = (u32)(buf->buf[idx]);
        buf->unk1C = (u32)(buf->buf[idx] + 0xE6670);
    }
}

void FUN_00317c90(GsBuffer00520F90* buf, u64 reg, u64 val) {
    s32 idx = GsRegQueueCount;
    D_00729510Regs[idx].reg = reg;
    D_00729510Regs[idx].val = val;
    GsRegQueueCount = idx + 1;
}

void FUN_00317ce8(GsState006EDCA0* state);

GsState006EDCA0* FUN_00317cc0(GsState006EDCA0* state) {
    FUN_00317ce8(state);
    return state;
}

void FUN_00317ce8(GsState006EDCA0* state) {
    ZeroMemory(state, 0x88, sizeof(GsState006EDCA0));
    state->unk1C[1] = NULL;
    state->unk1C[0] = NULL;
}

void FUN_00317d20(void) {
    CMatrix_DeletingDtor(D_00520F50, 2);
}

void FUN_00317d48(f32 x, f32 y, f32* cur) {
    if (x != cur[0] || y != cur[1]) {
        cur[1] = y;
        cur[0] = x;
        if (D_00520F80 == 0) {
            CMatrix_ResetOrientation(D_00520F50);
            D_00520F80 = 1;
            atexit(FUN_00317d20);
        }
        Set2DScaleTranslate(x, 0, y, 0, D_00520F50);
        Timer2_SetTextureMatrix(D_00520F50);
    }
}

void FUN_00317e00(GsState006EDCA0* state, u32* a, u32* b) {
    *a = (state->unk08 != 0);
    *b = (state->unk0C != 0);
}

void FUN_00317e20(GsState006EDCA0* state, s32 a, s32 b) {
    if (a != state->unk08 || b != state->unk0C) {
        state->unk08 = a;
        u8 val = (a != 0);
        if (b != 0) {
            val |= 4;
        }
        state->unk0C = b;
        FUN_00317c90(&GsBuffer, 8, val);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317c38);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317c90);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317cc0);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317ce8);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317d20);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317d48);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317e00);
INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317e20);
#endif

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317e80);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317f10);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00317fb8);

void FUN_00318128(void) {
    Timer2_SetRenderState(0x80);
    Timer2_ResetCounters();
}

void FUN_00318150(s32 a, s32 b) {
    if (b == 0xffff && a != 0) {
        FUN_00317740(&GsBuffer);
        FUN_00317cc0(&GsState);
    }
}

void FUN_00318190(void) {
    FUN_00318150(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/liolib", func_003181B0);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_003181d0);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00318528);

INCLUDE_ASM("asm/nonmatchings/liolib", FUN_00318870);

u64 FUN_00318cd0(u64 a) {
    return a;
}

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/liolib", func_00318CD8);
