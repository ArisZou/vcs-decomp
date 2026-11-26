#ifndef LUA_CORE_H
#define LUA_CORE_H

#include "common.h"

typedef f32 lua_Number;
typedef u64 lu_mem;
typedef u32 lu_hash;
typedef u8 lu_byte;
typedef s64 ls_nstr;
typedef s32 ptrdiff_t;
typedef u64 Instruction;

struct GCObject;
struct lua_State;
struct lua_Debug;
struct ZIO;
struct Proto;
struct UpVal;

typedef s32 (*lua_CFunction)(lua_State* L);
typedef void (*lua_Hook)(lua_State* L, lua_Debug* ar);
typedef void (*Pfunc)(lua_State* L, void* ud);

union Value {
    GCObject* gc;
    void* p;
    lua_Number n;
    s32 b;
};

struct TObject {
    s32 tt;
    Value value;
};

typedef TObject* StkId;

struct GCheader {
    GCObject* next;
    lu_byte tt;
    lu_byte marked;
};

struct TString {
    GCObject* next;   // 0x00
    lu_byte tt;       // 0x04
    lu_byte marked;   // 0x05
    lu_byte reserved; // 0x06
    lu_hash hash;     // 0x08
    u32 len;          // 0x0C
};

struct Udata {
    GCObject* next;     // 0x00
    lu_byte tt;         // 0x04
    lu_byte marked;     // 0x05
    struct Table* metatable; // 0x08
    u32 len;            // 0x0C
};

struct stringtable {
    GCObject** hash;  // 0x00
    ls_nstr nuse;     // 0x08
    s32 size;         // 0x10
}; // size = 0x18

struct Mbuffer {
    char* buffer;     // 0x00
    u32 n;            // 0x04
    u32 buffsize;     // 0x08
}; // size = 0x0C

struct Node {
    TObject i_key;    // 0x00
    TObject i_val;    // 0x08
    Node* next;       // 0x10
}; // size = 0x14

struct Table {
    GCObject* next;   // 0x00
    lu_byte tt;       // 0x04
    lu_byte marked;   // 0x05
    lu_byte flags;    // 0x06
    lu_byte lsizenode;// 0x07
    Table* metatable; // 0x08
    TObject* array;   // 0x0C
    Node* node;       // 0x10
    Node* firstfree;  // 0x14
    GCObject* gclist; // 0x18
    s32 sizearray;    // 0x1C
}; // size = 0x20

struct UpVal {
    GCObject* next;   // 0x00
    lu_byte tt;       // 0x04
    lu_byte marked;   // 0x05
    TObject* v;       // 0x08
    TObject value;    // 0x0C
};

struct CClosure {
    GCObject* next;   // 0x00
    lu_byte tt;       // 0x04
    lu_byte marked;   // 0x05
    lu_byte isC;      // 0x06
    lu_byte nupvalues;// 0x07
    GCObject* gclist; // 0x08
    lua_CFunction f;  // 0x0C
    TObject upvalue[1]; // 0x10
};

struct LClosure {
    GCObject* next;   // 0x00
    lu_byte tt;       // 0x04
    lu_byte marked;   // 0x05
    lu_byte isC;      // 0x06
    lu_byte nupvalues;// 0x07
    GCObject* gclist; // 0x08
    Proto* p;         // 0x0C
    TObject g;        // 0x10
    UpVal* upvals[1]; // 0x18
};

union Closure {
    CClosure c;
    LClosure l;
};

struct Proto {
    GCObject* next;      // 0x00
    lu_byte tt;          // 0x04
    lu_byte marked;      // 0x05
    TObject* k;          // 0x08
    Instruction* code;   // 0x0C
    Proto** p;           // 0x10
    s32* lineinfo;       // 0x14
    void* locvars;       // 0x18
    TString** upvalues;  // 0x1C
    TString* source;     // 0x20
    s32 sizeupvalues;    // 0x24
    s32 sizek;           // 0x28
    s32 sizecode;        // 0x2C
    s32 sizelineinfo;    // 0x30
    s32 sizep;           // 0x34
    s32 sizelocvars;     // 0x38
    s32 lineDefined;     // 0x3C
    GCObject* gclist;    // 0x40
    lu_byte nups;        // 0x44
    lu_byte numparams;   // 0x45
    lu_byte is_vararg;   // 0x46
    lu_byte maxstacksize;// 0x47
};

struct CallInfo {
    StkId base;          // 0x00
    StkId top;           // 0x04
    s32 state;           // 0x08
    union {
        struct {
            const Instruction* savedpc; // 0x0C
            const Instruction** pc;     // 0x10
            s32 tailcalls;              // 0x14
        } l;
        struct {
            s32 dummy;
        } c;
    } u;
}; // size = 0x18

#define CI_C       (1 << 0)
#define CI_HASFRAME (1 << 1)
#define CI_CALLING (1 << 2)
#define CI_SAVEDPC (1 << 3)
#define CI_YIELD   (1 << 4)

struct lua_Debug {
    s32 event;           // 0x00
    const char* name;    // 0x04
    const char* namewhat;// 0x08
    const char* what;    // 0x0C
    const char* source;  // 0x10
    s32 currentline;     // 0x14
    s32 nups;            // 0x18
    s32 linedefined;     // 0x1C
    char short_src[60];  // 0x20
    s32 i_ci;            // 0x5C
};

struct global_State {
    stringtable strt;     // 0x00
    GCObject* rootgc;     // 0x18
    GCObject* rootudata;  // 0x1C
    GCObject* tmudata;    // 0x20
    Mbuffer buff;         // 0x24
    lu_mem GCthreshold;   // 0x30
    lu_mem nblocks;       // 0x38
    lua_CFunction panic;  // 0x40
    TObject _registry;    // 0x44
    TObject _defaultmeta; // 0x4C
    lua_State* mainthread;// 0x54
    Node dummynode[1];    // 0x58
};

struct lua_longjmp;

struct lua_State {
    GCObject* next;          // 0x00
    lu_byte tt;              // 0x04
    lu_byte marked;          // 0x05
    StkId top;               // 0x08
    StkId base;              // 0x0C
    global_State* l_G;       // 0x10
    CallInfo* ci;            // 0x14
    StkId stack_last;        // 0x18
    StkId stack;             // 0x1C
    s32 stacksize;           // 0x20
    CallInfo* end_ci;        // 0x24
    CallInfo* base_ci;       // 0x28
    u16 size_ci;             // 0x2C
    u16 nCcalls;             // 0x2E
    lu_byte hookmask;        // 0x30
    lu_byte allowhook;       // 0x31
    lu_byte hookinit;        // 0x32
    s32 basehookcount;       // 0x34
    s32 hookcount;           // 0x38
    lua_Hook hook;           // 0x3C
    TObject _gt;             // 0x40
    GCObject* openupval;     // 0x48
    GCObject* gclist;        // 0x4C
    lua_longjmp* errorJmp;   // 0x50
    ptrdiff_t errfunc;       // 0x54
};

#define G(L) ((L)->l_G)
#define gt(L) (&(L)->_gt)
#define defaultmeta(L) (&G(L)->_defaultmeta)
#define valtogco(v) ((GCObject*)(v))

#define LUA_TNIL           0
#define LUA_TBOOLEAN       1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER        3
#define LUA_TSTRING        4
#define LUA_TTABLE         5
#define LUA_TFUNCTION      6
#define LUA_TUSERDATA      7
#define LUA_TTHREAD        8

#define LUA_YIELD     1
#define LUA_ERRRUN    1
#define LUA_ERRFILE   2
#define LUA_ERRSYNTAX 3
#define LUA_ERRMEM    4
#define LUA_ERRERR    5

#define LUA_MINSTACK   20
#define LUA_MAXCALLS   4096
#define LUA_MAXCCALLS  200
#define LUA_MULTRET    (-1)
#define EXTRA_STACK    5

#define LUA_HOOKCALL    0
#define LUA_HOOKRET     1
#define LUA_HOOKLINE    2
#define LUA_HOOKCOUNT   3
#define LUA_HOOKTAILRET 4

#define LUA_MASKCALL  (1 << LUA_HOOKCALL)
#define LUA_MASKRET   (1 << LUA_HOOKRET)
#define LUA_MASKLINE  (1 << LUA_HOOKLINE)
#define LUA_MASKCOUNT (1 << LUA_HOOKCOUNT)

#define twoto(x) (1 << (x))
#define sizenode(t) (twoto((t)->lsizenode))
#define lmod(s, size) ((s) & ((size)-1))

#define gnode(t, i) (&(t)->node[i])
#define gkey(n) (&(n)->i_key)
#define gval(n) (&(n)->i_val)

#define ttype(o) ((o)->tt)
#define ttisnil(o) (ttype(o) == LUA_TNIL)
#define ttisnumber(o) (ttype(o) == LUA_TNUMBER)
#define ttisstring(o) (ttype(o) == LUA_TSTRING)
#define ttisfunction(o) (ttype(o) == LUA_TFUNCTION)

#define gcvalue(o) ((o)->value.gc)
#define pvalue(o) ((o)->value.p)
#define nvalue(o) ((o)->value.n)
#define tsvalue(o) ((TString*)(o)->value.gc)
#define clvalue(o) ((Closure*)(o)->value.gc)
#define hvalue(o) ((Table*)(o)->value.gc)
#define bvalue(o) ((o)->value.b)

#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setnvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TNUMBER; i_o->value.n = (x); }
#define setbvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TBOOLEAN; i_o->value.b = (x); }
#define setsvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TSTRING; i_o->value.gc = (GCObject*)(x); }
#define sethvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TTABLE; i_o->value.gc = (GCObject*)(x); }
#define setclvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TFUNCTION; i_o->value.gc = (GCObject*)(x); }
#define setobj(obj1, obj2) { const TObject* o2 = (obj2); TObject* o1 = (obj1); o1->tt = o2->tt; o1->value = o2->value; }
#define setsvalue2s setsvalue
#define setobjs2s setobj
#define setobj2s setobj
#define setobjt2t setobj
#define setobj2t setobj
#define setobj2n setobj

#define luaM_reallocvector(L, v, oldn, n, t) \
    ((v) = (t*)FUN_003906e0(L, v, (lu_mem)(oldn) * sizeof(t), (lu_mem)(n) * sizeof(t)))
#define luaM_freearray(L, b, n, t) FUN_003906e0(L, b, (lu_mem)(n) * sizeof(t), 0)
#define luaM_freelem(L, t) FUN_003906e0(L, t, sizeof(*(t)), 0)
#define luaM_new(L, t) ((t*)FUN_003906e0(L, NULL, 0, sizeof(t)))
#define luaM_newvector(L, n, t) ((t*)FUN_003906e0(L, NULL, 0, (lu_mem)(n) * sizeof(t)))

#endif
