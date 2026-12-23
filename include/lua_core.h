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
typedef const char* (*lua_Chunkreader)(lua_State* L, void* ud, u32* sz);

enum TMS {
    TM_INDEX,
    TM_NEWINDEX,
    TM_USEDINDEX,
    TM_GC,
    TM_MODE,
    TM_EQ,
    TM_ADD,
    TM_SUB,
    TM_MUL,
    TM_DIV,
    TM_POW,
    TM_UNM,
    TM_LT,
    TM_LE,
    TM_CONCAT,
    TM_CALL,
    TM_N
};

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
    u32 buffsize;     // 0x04
}; // size = 0x08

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

struct LocVar {
    TString* varname;    // 0x00
    s32 startpc;         // 0x04
    s32 endpc;           // 0x08
}; // size = 0x0C

struct ZIO {
    u32 n;                   // 0x00
    const char* p;           // 0x04
    lua_Chunkreader reader;  // 0x08
    void* data;              // 0x0C
    const char* name;        // 0x10
}; // size = 0x14

#define LUA_MINBUFFER 32

#define EOZ (-1)
#define char2int(c) ((s32)((u8)(c)))
#define zgetc(z) (((z)->n--) > 0 ? char2int(*(z)->p++) : FUN_00387278(z))
#define zname(z) ((z)->name)
#define luaZ_buffer(buff) ((buff)->buffer)
#define luaZ_sizebuffer(buff) ((buff)->buffsize)
#define luaZ_resizebuffer(L, buff, size) \
    (luaM_reallocvector(L, (buff)->buffer, (buff)->buffsize, size, char), (buff)->buffsize = size)

struct Proto {
    GCObject* next;      // 0x00
    lu_byte tt;          // 0x04
    lu_byte marked;      // 0x05
    TObject* k;          // 0x08
    Instruction* code;   // 0x0C
    Proto** p;           // 0x10
    s32* lineinfo;       // 0x14
    LocVar* locvars;     // 0x18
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
    TString* tmname[TM_N];// 0x6C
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
#define registry(L) (&G(L)->_registry)
#define defaultmeta(L) (&G(L)->_defaultmeta)
#define valtogco(v) ((GCObject*)(v))

#define LUA_REGISTRYINDEX (-10000)
#define LUA_GLOBALSINDEX  (-10001)
#define LUA_TNONE          (-1)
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
#define LUA_MAXCSTACK  2048
#define MAX_LUMEM      ((lu_mem)(~(lu_mem)0))
#define LUA_MAXCALLS   4096
#define LUA_MAXCCALLS  200
#define LUA_MULTRET    (-1)
#define EXTRA_STACK    5
#define MAXSTACK       250
#define LUA_IDSIZE     60

#define MAX_INT        (0x7FFFFFFF - 2)
#define MAXVARS        200
#define MAXUPVALUES    32
#define MAXPARAMS      100
#define LFIELDS_PER_FLUSH 32
#define LUA_MAXPARSERLEVEL 200
#define NO_REG         MAXARG_A

#define SIZE_C         9
#define SIZE_B         9
#define SIZE_Bx        (SIZE_C + SIZE_B)
#define SIZE_A         8
#define SIZE_OP        6
#define POS_OP         0
#define POS_C          (POS_OP + SIZE_OP)
#define POS_B          (POS_C + SIZE_C)
#define POS_Bx         POS_C
#define POS_A          (POS_B + SIZE_B)

#define MAXARG_Bx      ((1 << SIZE_Bx) - 1)
#define MAXARG_sBx     (MAXARG_Bx >> 1)
#define MAXARG_A       ((1 << SIZE_A) - 1)
#define MAXARG_B       ((1 << SIZE_B) - 1)
#define MAXARG_C       ((1 << SIZE_C) - 1)

#define MASK1(n, p)    ((~((~(Instruction)0) << (n))) << (p))
#define MASK0(n, p)    (~MASK1(n, p))

typedef enum {
    OP_MOVE,
    OP_LOADK,
    OP_LOADBOOL,
    OP_LOADNIL,
    OP_GETUPVAL,
    OP_GETGLOBAL,
    OP_GETTABLE,
    OP_SETGLOBAL,
    OP_SETUPVAL,
    OP_SETTABLE,
    OP_NEWTABLE,
    OP_SELF,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_POW,
    OP_UNM,
    OP_NOT,
    OP_CONCAT,
    OP_JMP,
    OP_EQ,
    OP_LT,
    OP_LE,
    OP_TEST,
    OP_CALL,
    OP_TAILCALL,
    OP_RETURN,
    OP_FORLOOP,
    OP_TFORLOOP,
    OP_TFORPREP,
    OP_SETLIST,
    OP_SETLISTO,
    OP_CLOSE,
    OP_CLOSURE
} OpCode;

#define GET_OPCODE(i)  ((OpCode)((i) & MASK1(SIZE_OP, 0)))
#define SET_OPCODE(i, o) ((i) = (((i) & MASK0(SIZE_OP, 0)) | (Instruction)(o)))
#define GETARG_A(i)    ((s32)((i) >> POS_A))
#define SETARG_A(i, u) ((i) = (((i) & MASK0(SIZE_A, POS_A)) | (((Instruction)(u) << POS_A) & MASK1(SIZE_A, POS_A))))
#define GETARG_B(i)    ((s32)(((i) >> POS_B) & MASK1(SIZE_B, 0)))
#define SETARG_B(i, b) ((i) = (((i) & MASK0(SIZE_B, POS_B)) | (((Instruction)(b) << POS_B) & MASK1(SIZE_B, POS_B))))
#define GETARG_C(i)    ((s32)(((i) >> POS_C) & MASK1(SIZE_C, 0)))
#define SETARG_C(i, b) ((i) = (((i) & MASK0(SIZE_C, POS_C)) | (((Instruction)(b) << POS_C) & MASK1(SIZE_C, POS_C))))
#define GETARG_Bx(i)   ((s32)(((i) >> POS_Bx) & MASK1(SIZE_Bx, 0)))
#define SETARG_Bx(i, b) ((i) = (((i) & MASK0(SIZE_Bx, POS_Bx)) | (((Instruction)(b) << POS_Bx) & MASK1(SIZE_Bx, POS_Bx))))
#define GETARG_sBx(i)  (GETARG_Bx(i) - MAXARG_sBx)
#define SETARG_sBx(i, b) SETARG_Bx((i), (u32)((b) + MAXARG_sBx))
#define CREATE_ABC(o, a, b, c) \
    ((Instruction)(o) | ((Instruction)(a) << POS_A) | ((Instruction)(b) << POS_B) | ((Instruction)(c) << POS_C))
#define CREATE_ABx(o, a, bc) \
    ((Instruction)(o) | ((Instruction)(a) << POS_A) | ((Instruction)(bc) << POS_Bx))

enum OpMode { iABC, iABx, iAsBx };
enum OpModeMask {
    OpModeBreg = 2,
    OpModeBrk,
    OpModeCrk,
    OpModesetA,
    OpModeK,
    OpModeT
};

#define getstr(ts)         ((const char*)((ts) + 1))
#define svalue(o)          getstr(tsvalue(o))
#define ci_func(ci)        (clvalue((ci)->base - 1))
#define pcRel(pc, p)       ((s32)((pc) - (p)->code) - 1)
#define getline(f, pc)     (((f)->lineinfo) ? (f)->lineinfo[pc] : 0)
#define resethookcount(L)  ((L)->hookcount = (L)->basehookcount)
#define savestack(L, p)    ((char*)(p) - (char*)(L)->stack)
#define restorestack(L, n) ((TObject*)((char*)(L)->stack + (n)))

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
#define ttistable(o) (ttype(o) == LUA_TTABLE)
#define ttisfunction(o) (ttype(o) == LUA_TFUNCTION)
#define ttisuserdata(o) (ttype(o) == LUA_TUSERDATA)
#define ttislightuserdata(o) (ttype(o) == LUA_TLIGHTUSERDATA)
#define ttisthread(o) (ttype(o) == LUA_TTHREAD)
#define iscfunction(o) (ttype(o) == LUA_TFUNCTION && clvalue(o)->c.isC)
#define isLfunction(o) (ttype(o) == LUA_TFUNCTION && !clvalue(o)->c.isC)
#define l_isfalse(o) (ttisnil(o) || (ttype(o) == LUA_TBOOLEAN && bvalue(o) == 0))

#define gcvalue(o) ((o)->value.gc)
#define pvalue(o) ((o)->value.p)
#define nvalue(o) ((o)->value.n)
#define tsvalue(o) ((TString*)(o)->value.gc)
#define uvalue(o) ((Udata*)(o)->value.gc)
#define clvalue(o) ((Closure*)(o)->value.gc)
#define hvalue(o) ((Table*)(o)->value.gc)
#define bvalue(o) ((o)->value.b)
#define thvalue(o) ((lua_State*)(o)->value.gc)

#define setnilvalue(obj) ((obj)->tt = LUA_TNIL)
#define setnvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TNUMBER; i_o->value.n = (x); }
#define setbvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TBOOLEAN; i_o->value.b = (x); }
#define setpvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TLIGHTUSERDATA; i_o->value.p = (x); }
#define setsvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TSTRING; i_o->value.gc = (GCObject*)(x); }
#define sethvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TTABLE; i_o->value.gc = (GCObject*)(x); }
#define setclvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TFUNCTION; i_o->value.gc = (GCObject*)(x); }
#define setthvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TTHREAD; i_o->value.gc = (GCObject*)(x); }
#define setuvalue(obj, x) { TObject* i_o = (obj); i_o->tt = LUA_TUSERDATA; i_o->value.gc = (GCObject*)(x); }
#define setobj(obj1, obj2) { const TObject* o2 = (obj2); TObject* o1 = (obj1); o1->tt = o2->tt; o1->value = o2->value; }
#define setsvalue2s setsvalue
#define setsvalue2n setsvalue
#define setobjs2s setobj
#define setobj2s setobj
#define setobjt2t setobj
#define setobj2t setobj
#define setobj2n setobj

struct FuncState;

#define FIRST_RESERVED 257

enum RESERVED {
    TK_AND = FIRST_RESERVED,
    TK_BREAK,
    TK_DO,
    TK_ELSE,
    TK_ELSEIF,
    TK_END,
    TK_FALSE,
    TK_FOR,
    TK_FUNCTION,
    TK_IF,
    TK_IN,
    TK_LOCAL,
    TK_NIL,
    TK_NOT,
    TK_OR,
    TK_REPEAT,
    TK_RETURN,
    TK_THEN,
    TK_TRUE,
    TK_UNTIL,
    TK_WHILE,
    TK_NAME,
    TK_CONCAT,
    TK_DOTS,
    TK_EQ,
    TK_GE,
    TK_LE,
    TK_NE,
    TK_NE2,
    TK_NUMBER,
    TK_STRING,
    TK_EOS
};

#define NUM_RESERVED ((s32)(TK_WHILE - FIRST_RESERVED + 1))

union SemInfo {
    lua_Number r;
    TString* ts;
};

struct Token {
    s32 token;       // 0x00
    SemInfo seminfo; // 0x04
}; // size = 0x08

struct LexState {
    s32 current;       // 0x00
    s32 linenumber;    // 0x04
    s32 lastline;      // 0x08
    Token t;           // 0x0C
    Token lookahead;   // 0x14
    FuncState* fs;     // 0x1C
    lua_State* L;      // 0x20
    ZIO* z;            // 0x24
    Mbuffer* buff;     // 0x28
    TString* source;   // 0x2C
    s32 nestlevel;     // 0x30
}; // size = 0x34

typedef enum {
    VVOID,
    VNIL,
    VTRUE,
    VFALSE,
    VK,
    VLOCAL,
    VUPVAL,
    VGLOBAL,
    VINDEXED,
    VJMP,
    VRELOCABLE,
    VNONRELOC,
    VCALL
} expkind;

struct expdesc {
    expkind k;    // 0x00
    s32 info;     // 0x04
    s32 aux;      // 0x08
    s32 t;        // 0x0C
    s32 f;        // 0x10
}; // size = 0x14

struct BlockCnt {
    BlockCnt* previous;  // 0x00
    s32 breaklist;       // 0x04
    s32 nactvar;         // 0x08
    s32 upval;           // 0x0C
    s32 isbreakable;     // 0x10
};

struct FuncState {
    Proto* f;                       // 0x00
    Table* h;                       // 0x04
    FuncState* prev;                // 0x08
    LexState* ls;                   // 0x0C
    lua_State* L;                   // 0x10
    BlockCnt* bl;                   // 0x14
    s32 pc;                         // 0x18
    s32 lasttarget;                 // 0x1C
    s32 jpc;                        // 0x20
    s32 freereg;                    // 0x24
    s32 nk;                         // 0x28
    s32 np;                         // 0x2C
    s32 nlocvars;                   // 0x30
    s32 nactvar;                    // 0x34
    expdesc upvalues[MAXUPVALUES];  // 0x38
    s32 actvar[MAXVARS];            // 0x2B8
}; // size = 0x5D8

#define NO_JUMP (-1)

typedef enum BinOpr {
    OPR_ADD, OPR_SUB, OPR_MULT, OPR_DIV, OPR_POW,
    OPR_CONCAT,
    OPR_NE, OPR_EQ,
    OPR_LT, OPR_LE, OPR_GT, OPR_GE,
    OPR_AND, OPR_OR,
    OPR_NOBINOPR
} BinOpr;

typedef enum UnOpr {
    OPR_MINUS, OPR_NOT, OPR_NOUNOPR
} UnOpr;

#define luaM_reallocvector(L, v, oldn, n, t) \
    ((v) = (t*)luaM_realloc_(L, v, (lu_mem)(oldn) * sizeof(t), (lu_mem)(n) * sizeof(t)))
#define luaM_growvector(L, v, nelems, size, t, limit, e) \
    if ((nelems) + 1 > (size)) \
        ((v) = (t*)FUN_003905f0(L, v, &(size), sizeof(t), limit, e))
#define luaM_freearray(L, b, n, t) luaM_realloc_(L, b, (lu_mem)(n) * sizeof(t), 0)
#define luaM_freelem(L, t) luaM_realloc_(L, t, sizeof(*(t)), 0)
#define luaM_new(L, t) ((t*)luaM_realloc_(L, NULL, 0, sizeof(t)))
#define luaM_newvector(L, n, t) ((t*)luaM_realloc_(L, NULL, 0, (lu_mem)(n) * sizeof(t)))

#endif
