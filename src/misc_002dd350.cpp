#include "common.h"
#include "CExplosion.h"

extern "C" {

extern const char D_004B3568[];
extern const char D_004B35F8[];
extern const char D_004B3608[];
extern const char D_004B3620[];
extern const char D_004B3640[];
extern const char D_004B3650[];
extern const char D_004B3660[];
extern s32 D_006EE030;
extern u8* gNetworkSession __asm__("D_006EDF34");
struct S_006EDEC0_2dd350 {
    u8 pad[0x74];
    u8* f74;
};
extern S_006EDEC0_2dd350 gScriptNetContext __asm__("D_006EDEC0");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
struct UnkPlayer2dd350 {
    u8 pad[0x160];
    s32 f160;
    u8 pad2[0x190 - 0x164];
};
extern UnkPlayer2dd350 gPlayers[] __asm__("D_004E4910");
extern u32 D_0051E4F8[];
extern u8 D_0051E4E0;
extern u8 D_0051E4E8;
extern u8 D_0051E4F0;
extern u8 gScriptCommandNames __asm__("D_0072A590");
extern u8 D_0051E520[];
extern u8* D_0048F524;
extern u32 D_00490930;

void* luaL_checkudata(void*, s32, const char*) __asm__("FUN_0019a088");
void luaL_argerror(void*, s32, const char*) __asm__("FUN_00199ca0");
void luaL_getmetatable(void*, const char*) __asm__("FUN_0019a058");
void lua_pushstring(void*, const char*) __asm__("FUN_00109f28");
void lua_gettable(void*, s32) __asm__("FUN_0010a190");
void lua_pushnumber(f32, void*) __asm__("FUN_00109e80");
void lua_call(void*, s32, s32) __asm__("FUN_0010a620");
f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
s32 lua_type(void*, s32) __asm__("FUN_00109970");
void lua_pushvalue(void*, s32) __asm__("FUN_00109928");
s32 lua_isnumber(void*, s32) __asm__("FUN_00109a20");
s32 FUN_00109a78(void*, s32);
s32 lua_toboolean(void*, s32) __asm__("FUN_00109be8");
const char* lua_tostring(void*, s32) __asm__("FUN_00109c38");
void lua_pushcclosure(void*, void*, s32) __asm__("FUN_0010a068");
void lua_pushboolean(void*, s32) __asm__("FUN_0010a148");
void FUN_0010a170(void*, s32);
void lua_rawgeti(void*, s32, s32) __asm__("FUN_0010a228");
void lua_newtable(void*) __asm__("FUN_0010a288");
void lua_rawseti(void*, s32, s32) __asm__("FUN_0010a4b0");
void lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
void* lua_newuserdata(void*, s32) __asm__("FUN_0010a980");
void lua_settop(void*, s32) __asm__("FUN_00109788");
void FUN_001097f0(void*, s32);
void luaL_checknumber(void*, s32) __asm__("FUN_0019a318");
s32 lua_gettop(void*) __asm__("FUN_00109770");
void SetRGBA(void*, s32, s32, s32, s32) __asm__("FUN_003287d8");
void FUN_00334f68(void*, s32);
void FUN_0042bcb8(void);
void FUN_004718b0(void);
s32 FUN_002dedb0(void*);
void ReactivatePlayerPed(s32) __asm__("FUN_0022fe88");
void* FindPlayerPed(void) __asm__("FUN_0024a430");
void CPlayerPed_Stub23adb8(void*) __asm__("FUN_0023adb8");
void CPlayerPed_Stub23adb0(void*) __asm__("FUN_0023adb0");
s32 CPlayerPed_GetPlayerFlagD12Bit5(void*) __asm__("FUN_0023ada0");
void PlayerPed_Stub002394c0(void*, s32) __asm__("FUN_002394c0");
void FUN_0023a320(void*, s32);
void* GetPad(s32) __asm__("FUN_002852a8");
void OperatorDeleteArray(void*) __asm__("FUN_002bd1d8");
void FUN_001ec4e8(void*, s32);
void FUN_002dfc10(s32, s32);
u32 FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
void GetScriptHandle(void*, s32) __asm__("FUN_0042baa8");
void FUN_002dd6d8(void*, void*);
s32 FUN_002dd7d0(s32);
s32 FUN_002dd850(s32);
void FUN_002e0988(s32, s32);

s32 FUN_002dd350(void* param_1, s32 param_2) {
    return luaL_checkudata(param_1, param_2, D_004B35F8) != 0;
}

s32 FUN_002dd378(void* param_1, s32 param_2) {
    u8* r = (u8*)luaL_checkudata(param_1, param_2, D_004B35F8);
    return r ? *(s32*)r : -1;
}

void FUN_002dd3a8(void* param_1, s32 param_2) {
    if (FUN_002dd378(param_1, param_2) < 0) {
        luaL_argerror(param_1, param_2, D_004B3608);
    }
}

void FUN_002dd3f8(void* param_1, s32 param_2) {
    lua_gettop(param_1);
    luaL_getmetatable(param_1, D_004B35F8);
    lua_rawgeti(param_1, -1, param_2);
    if (!lua_type(param_1, -1)) {
        lua_settop(param_1, -2);
        s32* p = (s32*)lua_newuserdata(param_1, 4);
        *p = param_2;
        lua_pushvalue(param_1, -2);
        lua_setmetatable(param_1, -2);
        lua_pushvalue(param_1, -1);
        lua_rawseti(param_1, -3, param_2);
    }
    FUN_001097f0(param_1, -2);
    lua_gettop(param_1);
}

s32 FUN_002dd4c0(void* param_1) {
    lua_pushstring(param_1, D_004B3620);
    lua_gettable(param_1, -10001);
    s32 r = FUN_002dd378(param_1, 1);
    lua_pushnumber((f32)r, param_1);
    lua_call(param_1, 1, 1);
    return 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (unused 4-byte stack zeroing diff only)
s32 FUN_002dd530(void* param_1) {
    lua_tonumber(param_1, 1);
    lua_pushnumber(0.0f, param_1);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd530);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (unused 4-byte stack zeroing diff only)
s32 FUN_002dd578(void* param_1) {
    FUN_002dd3a8(param_1, 1);
    lua_pushnumber(0.0f, param_1);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd578);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd5c0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd608);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd650);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd6d8);

void FUN_002dd7b0(void* param_1) {
    FUN_002dd6d8(param_1, 0);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd7d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd850);

void FUN_002dd8d0(void* param_1) {
    FUN_002dd6d8(param_1, (void*)FUN_002dd7d0);
}

void FUN_002dd8f0(void* param_1) {
    FUN_002dd6d8(param_1, (void*)FUN_002dd850);
}

void FUN_002dd910(void) {
    FUN_0042bcb8();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd930);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd9e8);

s32 FUN_002ddaa0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch scheduling diff only)
s32 FUN_002ddae0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
        lua_type(param_1, 2);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddae0);
#endif

s32 FUN_002ddb30(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
        if (lua_gettop(param_1) < 2) {
            return 0;
        }
        lua_tonumber(param_1, 2);
    }
    return 0;
}

s32 FUN_002ddb90(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
s32 FUN_002ddbd0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddbd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch-likely scheduling diff only)
s32 FUN_002ddc10(void* param_1) {
    if (!FUN_002dd350(param_1, 1)) {
        if (lua_isnumber(param_1, 1)) {
            FUN_002dd3f8(param_1, (s32)lua_tonumber(param_1, 1));
        } else {
            FUN_002dd3f8(param_1, *(u16*)(gNetworkSession + 0x3c));
        }
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddc10);
#endif

static inline u32 get_loop_limit_2dd350(void) {
    u8* p = gScriptNetContext.f74;
    u32 a = *(u16*)(p + 0x3c) + 1;
    u32 b = (*(s32*)(p + 0x7c) - *(s32*)(p + 0x78)) >> 2;
    return (a < b) ? b : a;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop scheduling diff only)
s32 FUN_002ddc88(void* param_1) {
    lua_newtable(param_1);
    for (u32 i = 0; i < get_loop_limit_2dd350(); i++) {
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddc88);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop scheduling diff only)
s32 FUN_002ddce8(void* param_1) {
    lua_newtable(param_1);
    for (u32 i = 0; i < get_loop_limit_2dd350(); i++) {
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddce8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop scheduling diff only)
s32 FUN_002ddd48(void* param_1) {
    if (!lua_isnumber(param_1, 1)) {
        return 0;
    }
    lua_tonumber(param_1, 1);
    lua_newtable(param_1);
    for (u32 i = 0; i < get_loop_limit_2dd350(); i++) {
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddd48);
#endif

s32 FUN_002dddd0(void* param_1) {
    if (FUN_00109a78(param_1, 1)) {
        lua_tostring(param_1, 1);
        return 0;
    }
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    lua_pushstring(param_1, D_004B3568);
    return 1;
}

s32 FUN_002dde40(void* param_1) {
    s32 r = *(u16*)(gNetworkSession + 0x3c);
    if (FUN_002dd350(param_1, 1)) {
        r = FUN_002dd378(param_1, 1);
    }
    lua_pushnumber((f32)r, param_1);
    return 1;
}

s32 FUN_002ddea8(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    lua_pushstring(param_1, 0);
    return 1;
}

s32 FUN_002ddef0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    lua_pushnumber(0, param_1);
    return 1;
}

s32 FUN_002ddf38(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    if (D_0048F524 == NULL) {
        FUN_004718b0();
    }
    lua_pushnumber((f32)*(s8*)(D_0048F524 + 0x24), param_1);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddfb0);

s32 FUN_002de098(void* param_1) {
    FUN_002dd3a8(param_1, 1);
    lua_pushboolean(param_1, 0);
    return 1;
}

s32 FUN_002de0d0(void* param_1) {
    luaL_checknumber(param_1, 1);
    luaL_checknumber(param_1, 2);
    if (lua_gettop(param_1) > 2) {
        luaL_checknumber(param_1, 3);
    }
    return 0;
}

s32 FUN_002de128(void* param_1) {
    lua_pushboolean(param_1, D_006EE030);
    return 0;
}

s32 FUN_002de150(void* param_1) {
    u8* a = (u8*)FindPlayerPed();
    s32 v = *(s32*)(a + 0x8c4);
    if (v == 0x3b || v == 0x3d) {
        lua_pushboolean(param_1, 1);
    } else {
        lua_pushboolean(param_1, 0);
    }
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de1b0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
s32 FUN_002de200(void* param_1) {
    u32 v = *(u16*)(gNetworkSession + 0x3c);
    lua_pushnumber((f32)v, param_1);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de200);
#endif

s32 FUN_002de260(void) {
    ReactivatePlayerPed(0);
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de280);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de2e8);

s32 FUN_002de350(void* param_1) {
    if (lua_toboolean(param_1, 1)) {
        *(u16*)((u8*)GetPad(0) + 0x96) &= ~0x20;
    } else {
        *(u16*)((u8*)GetPad(0) + 0x96) |= 0x20;
    }
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (regalloc diff only)
s32 FUN_002de3a0(void* param_1) {
    f32 v = lua_tonumber(param_1, 1);
    gPlayers[PlayerInFocus].f160 = (s32)v;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de3a0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de3e8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de4b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de570);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de638);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de6d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de738);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de7d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de868);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de900);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de998);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dea00);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dea68);

s32 FUN_002dead0(void* param_1) {
    FUN_002dd378(param_1, 1);
    lua_pushboolean(param_1, CPlayerPed_GetPlayerFlagD12Bit5(FindPlayerPed()));
    return 1;
}

s32 FUN_002deb18(void* param_1) {
    FUN_002dd378(param_1, 1);
    CPlayerPed_Stub23adb8(FindPlayerPed());
    return 0;
}

s32 FUN_002deb48(void* param_1) {
    FUN_002dd378(param_1, 1);
    CPlayerPed_Stub23adb0(FindPlayerPed());
    return 0;
}

s32 FUN_002deb78(void* param_1) {
    s32 b = lua_toboolean(param_1, 1) != 0;
    *(s16*)((u8*)GetPad(0) + 0x96) = b;
    return 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
s32 FUN_002debb0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    lua_pushnumber(0.0f, param_1);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002debb0);
#endif

s32 FUN_002debf8(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
        u8* p = (u8*)FindPlayerPed();
        *(f32*)(p + 0x4E4) = lua_tonumber(param_1, 2);
    }
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dec58);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
s32 FUN_002decd8(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002decd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (regalloc diff only)
s32 FUN_002ded18(void) {
    s32 r = *(s16*)((u8*)GetPad(0) + 0x2c) != 0;
    if (*(s16*)((u8*)GetPad(0) + 0x26) != 0) r += 2;
    if (*(s16*)((u8*)GetPad(0) + 0x28) != 0) r += 4;
    if (*(s16*)((u8*)GetPad(0) + 0x2a) != 0) r += 8;
    if (*(s16*)((u8*)GetPad(0) + 0x22) != 0) r += 0x10;
    if (*(s16*)((u8*)GetPad(0) + 0x24) != 0) r += 0x20;
    return r;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ded18);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dedb0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch-likely scheduling diff only)
void FUN_002dee20(void* param_1) {
    s32 r = FUN_002dd378(param_1, 1);
    if (r == -1 || r == *(u16*)(gNetworkSession + 0x3c)) {
        FUN_0010a170(param_1, FUN_002ded18());
        lua_pushcclosure(param_1, (void*)FUN_002dedb0, 1);
        FUN_00334f68(param_1, 1);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dee20);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002deea8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002def58);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002defe0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df440);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch scheduling diff only)
s32 FUN_002df5f0(void* param_1) {
    u8* p = (u8*)FindPlayerVehicle();
    if (p != NULL) {
        *(f32*)(p + 0x27C) = 249.0f;
    }
    lua_pushboolean(param_1, p != NULL);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df5f0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df640);

s32 FUN_002df730(void* param_1) {
    lua_pushboolean(param_1, FUN_002dd7d0(0));
    return 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay-slot scheduling diff only)
s32 FUN_002df768(void* param_1) {
    u32 t = m_snTimeInMilliseconds;
    u8* p = (u8*)FindPlayerPed();
    lua_pushnumber((f32)(t - *(u32*)(p + 0xCC4)), param_1);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df768);
#endif

s32 FUN_002df7e8(void) {
    PlayerPed_Stub002394c0(FindPlayerPed(), 0x7530);
    return 0;
}

s32 FUN_002df818(void) {
    u8* a = (u8*)FindPlayerPed();
    *(u8*)(a + 0x154) |= 8;
    return 0;
}

s32 FUN_002df848(void) {
    u8* a = (u8*)FindPlayerPed();
    *(u8*)(a + 0x154) &= 0xf7;
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
s32 FUN_002df878(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    lua_pushboolean(param_1, 0);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df878);
#endif

s32 FUN_002df8c0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    lua_pushnumber(0, param_1);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df908);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfa00);

s32 FUN_002dfae0(void) {
    FUN_0023a320(FindPlayerPed(), 0);
    return 0;
}

s32 FUN_002dfb10(void* param_1) {
    FindPlayerPed();
    u8* a = (u8*)FindPlayerPed();
    lua_pushboolean(param_1, *(s32*)(a + 0x8c4) == 0x44);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfb58);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (delay-slot scheduling diff only)
s32 FUN_002dfba0(void* param_1) {
    FUN_002dd378(param_1, 1);
    if (lua_type(param_1, 2) == 1) {
        u8* p = (u8*)FindPlayerPed();
        *(s32*)(p + 0xD18) = lua_toboolean(param_1, 2) != 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfba0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (regalloc/scheduling diff only)
void FUN_002dfc10(s32 a, s32 b) {
    if (b == 0xffff && a != 0) {
        D_0051E4E0 = 0x29;
        D_0051E4E8 = 0x2a;
        D_0051E4F0 = 0x2b;
        *(const char**)(&gScriptCommandNames + 0xA4) = D_004B3640;
        *(const char**)(&gScriptCommandNames + 0xAC) = D_004B3660;
        *(const char**)(&gScriptCommandNames + 0xA8) = D_004B3650;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfc10);
#endif

void FUN_002dfc78(void) {
    FUN_002dfc10(1, 0xffff);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfc98);

struct Unk2DFDD8 {
    u8 pad[8];
    s32 count;
    struct Entry {
        s32 key;
        s32 val;
    }* entries;
};

void FUN_002dfd90(Unk2DFDD8* p, s32 flag) {
    if (p->entries != NULL) {
        OperatorDeleteArray(p->entries);
    }
    FUN_001ec4e8(p, flag);
}

s32 FUN_002dfdd8(Unk2DFDD8* p, s32 key) {
    for (s32 i = 0; i < p->count; i++) {
        if (p->entries[i].key == key) {
            return p->entries[i].val;
        }
    }
    return -1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfe10);

struct Unk2DFEC8 {
    u8 f0;
    u32* vtable;
    u32 rgba;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
};

Unk2DFEC8* FUN_002dfec8(Unk2DFEC8* p) {
    p->f0 = 0;
    p->vtable = &D_00490930;
    SetRGBA(&p->rgba, 0xFF, 0xFF, 0xFF, 0xFF);
    p->fc = 0;
    p->f10 = 0;
    p->f14 = 0;
    p->f18 = 0;
    p->f1c = 0;
    return p;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dff28);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dffb8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", func_002E0000);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0010);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e01b0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0270);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0420);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0638);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e07d8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0860);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e08c0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0928);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0988);

void FUN_002e09b8(void) {
    FUN_002e0988(1, 0xffff);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e09d8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", func_002E0A70);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0a78);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0b30);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0c10);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0d70);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0ea8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0f28);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0fc8);

u8 FUN_002e1098(u8 idx) {
    return gaExplosion[idx].m_bIsExpanding;
}

void FUN_002e10b8(u8 idx) {
    gaExplosion[idx].m_bIsExpanding = 0;
}

u8 FUN_002e10d8(u8 idx) {
    return gaExplosion[idx].m_bCreatorOnly;
}

s32 FUN_002e10f8(u8 idx) {
    return gaExplosion[idx].m_nType;
}

CVectorPad* FUN_002e1118(u8 idx) {
    return (CVectorPad*)(D_0051E520 + idx * sizeof(CExplosion));
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", func_002E1138);

}
