#include "common.h"
#include "CModelInfo.h"

extern "C" {
    extern CXtraCompsModelInfo gXtraCompsModelInfo __asm__("D_004EFBB0");
    extern u8 gXtraCompsModelInfoReg[] __asm__("D_004EFBE8");
    extern u8 CXtraCompsModelInfo_vtable[] __asm__("D_00490090");
    extern const char XtraCompsModelInfoName[] __asm__("D_004AA748");

    void CBaseModelInfo_Init(void* self, s32 type) __asm__("FUN_001ce8e0");
    void RegisterClassType(void* dst, const char* name, void* obj, s32 size) __asm__("FUN_00324950");
    void lua_pushstring(void* L, const char* s) __asm__("FUN_00109f28");
    void lua_pushnumber(void* L, f32 n) __asm__("FUN_00109e80");
    void lua_rawset(void* L, s32 idx) __asm__("FUN_0010a448");

    void CXtraCompsModelInfo_StaticInit(s32 a0, u32 a1) __asm__("FUN_001e5ee8");
    void CXtraCompsModelInfo_StaticInitThunk(void) __asm__("FUN_001e5f58");
    void LuaTable_SetStringField(void* L, const char* k, const char* v) __asm__("FUN_001e6aa0");
    void LuaTable_SetNumberField(void* L, const char* k, s32 v) __asm__("FUN_001e6ae8");
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void CXtraCompsModelInfo_StaticInit(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        CXtraCompsModelInfo* info = &gXtraCompsModelInfo;
        CBaseModelInfo_Init(info, 8);
        info->field_2C = -1;
        info->m_vtable = CXtraCompsModelInfo_vtable;
        info->field_30 = 0;
        RegisterClassType(gXtraCompsModelInfoReg, XtraCompsModelInfoName, info, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e5ee8);
#endif

extern "C" void CXtraCompsModelInfo_StaticInitThunk(void) {
    CXtraCompsModelInfo_StaticInit(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e5f78);

INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e6090);

INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e6210);

INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e6360);

INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e65d8);

INCLUDE_ASM("asm/nonmatchings/xtracomps", FUN_001e67d0);

INCLUDE_ASM("asm/nonmatchings/xtracomps", func_001E6A90);

extern "C" {
    void LuaTable_SetStringField(void* L, const char* k, const char* v) {
        lua_pushstring(L, k);
        lua_pushstring(L, v);
        lua_rawset(L, -3);
    }

    void LuaTable_SetNumberField(void* L, const char* k, s32 v) {
        lua_pushstring(L, k);
        lua_pushnumber(L, (f32)v);
        lua_rawset(L, -3);
    }
}
