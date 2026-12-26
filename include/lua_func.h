#ifndef LUA_FUNC_H
#define LUA_FUNC_H

#include "common.h"

struct TObject {
    s32 tt;
    u32 value;
};

struct GCObject {
    GCObject* next;
    u8 tt;
    u8 marked;
};

struct UpVal {
    GCObject* next;  // 0x00
    u8 tt;           // 0x04
    u8 marked;       // 0x05
    TObject* v;      // 0x08
    TObject value;   // 0x0C..0x13
};

struct CClosure {
    GCObject* next;   // 0x00
    u8 tt;            // 0x04
    u8 marked;        // 0x05
    u8 isC;           // 0x06
    u8 nupvalues;     // 0x07
    GCObject* gclist; // 0x08
    void* f;          // 0x0C
    TObject upvalue[1]; // 0x10
};

struct LClosure {
    GCObject* next;   // 0x00
    u8 tt;            // 0x04
    u8 marked;        // 0x05
    u8 isC;           // 0x06
    u8 nupvalues;     // 0x07
    GCObject* gclist; // 0x08
    struct Proto* p;  // 0x0C
    TObject g;        // 0x10..0x17
    UpVal* upvals[1]; // 0x18
};

struct LocVar {
    void* varname;    // 0x00
    s32 startpc;      // 0x04
    s32 endpc;        // 0x08
};

struct Proto {
    GCObject* next;      // 0x00
    u8 tt;               // 0x04
    u8 marked;           // 0x05
    TObject* k;          // 0x08
    u64* code;           // 0x0C
    Proto** p;           // 0x10
    s32* lineinfo;       // 0x14
    LocVar* locvars;     // 0x18
    void** upvalues;     // 0x1C
    void* source;        // 0x20
    s32 sizeupvalues;    // 0x24
    s32 sizek;           // 0x28
    s32 sizecode;        // 0x2C
    s32 sizelineinfo;    // 0x30
    s32 sizep;           // 0x34
    s32 sizelocvars;     // 0x38
    s32 lineDefined;     // 0x3C
    GCObject* gclist;    // 0x40
    u8 nups;             // 0x44
    u8 numparams;        // 0x45
    u8 is_vararg;        // 0x46
    u8 maxstacksize;     // 0x47
};

struct lua_State {
    u8 pad00[0x48];
    UpVal* openupval;    // 0x48
};

extern "C" {
    void* luaM_realloc_(lua_State* L, void* block, u64 osize, u64 size) __asm__("FUN_003906e0");
    void luaC_link(lua_State* L, void* o, u8 tt) __asm__("FUN_0043ebf0");
}

#endif
