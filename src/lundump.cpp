#include "lua_core.h"

#define LoadByte(S) ((lu_byte)FUN_002db3c0(S))
#define TESTSIZE(s, w) FUN_002dbc40(S, s, w)
#define V(v) (v) / 16, (v) % 16

#define VERSION  0x50
#define VERSION0 0x50
#define TEST_NUMBER ((lua_Number)3.14159265358979323846E7)

struct LoadState {
    lua_State* L;     // 0x00
    ZIO* Z;           // 0x04
    Mbuffer* b;       // 0x08
    s32 swap;         // 0x0C
    const char* name; // 0x10
};

extern "C" {
    extern const char D_004B30E0[]; // "unexpected end of file in %s"
    extern const char D_004B3100[]; // "bad integer in %s"
    extern const char D_004B3118[]; // "bad nupvalues in %s: read %d; expected %d"
    extern const char D_004B3148[]; // "bad constant type (%d) in %s"
    extern const char D_004B3168[]; // "bad code in %s"
    extern const char D_004B3178[]; // "\033Lua"
    extern const char D_004B3180[]; // "bad signature in %s"
    extern const char D_004B3198[]; // "virtual machine mismatch in %s: size of %s is %d but read %d"
    extern const char D_004B31D8[]; // "%s too new: read version %d.%d; expected at most %d.%d"
    extern const char D_004B3210[]; // "%s too old: read version %d.%d; expected at least %d.%d"
    extern const char D_004B3248[]; // "int"
    extern const char D_004B3250[]; // "size_t"
    extern const char D_004B3258[]; // "Instruction"
    extern const char D_004B3268[]; // "OP"
    extern const char D_004B3270[]; // "A"
    extern const char D_004B3278[]; // "B"
    extern const char D_004B3280[]; // "C"
    extern const char D_004B3288[]; // "number"
    extern const char D_004B3290[]; // "unknown number format in %s"
    extern const char D_004B32B0[]; // "binary string"

    s32 FUN_00387278(ZIO* z);
    u32 FUN_00387360(ZIO* z, void* b, u32 n);
    char* FUN_00387430(lua_State* L, Mbuffer* buff, u32 n);
    TString* luaS_newlstr(lua_State* L, const char* str, u32 l) __asm__("FUN_002bf408");
    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    Proto* luaF_newproto(lua_State* L) __asm__("FUN_003a6a80");
    s32 FUN_002dccb8(const Proto* pt);
    s32 FUN_002dbef0(void);
    void luaG_runerror(lua_State* L, const char* fmt, ...) __asm__("FUN_002dd2e8");

    Proto* FUN_002dbad8(LoadState* S, TString* p);

    void FUN_002db398(LoadState* S) {
        luaG_runerror(S->L, D_004B30E0, S->name);
    }

    s32 FUN_002db3c0(LoadState* S) {
        s32 c = zgetc(S->Z);
        if (c == EOZ) FUN_002db398(S);
        return c;
    }

    void FUN_002db440(LoadState* S, void* b, s32 n) {
        s32 r = FUN_00387360(S->Z, b, n);
        if (r != 0) FUN_002db398(S);
    }

    void FUN_002db478(LoadState* S, void* b, u32 size) {
        if (S->swap) {
            char* p = (char*)b + size - 1;
            s32 n = size;
            while (n--) *p-- = (char)FUN_002db3c0(S);
        }
        else
            FUN_002db440(S, b, size);
    }

    void FUN_002db4f8(LoadState* S, void* b, s32 m, u32 size) {
        if (S->swap) {
            char* q = (char*)b;
            while (m--) {
                char* p = q + size - 1;
                s32 n = size;
                while (n--) *p-- = (char)FUN_002db3c0(S);
                q += size;
            }
        }
        else
            FUN_002db440(S, b, m * size);
    }

    s32 FUN_002db5c8(LoadState* S) {
        s32 x;
        FUN_002db478(S, &x, sizeof(x));
        if (x < 0) luaG_runerror(S->L, D_004B3100, S->name);
        return x;
    }

    u32 FUN_002db618(LoadState* S) {
        u32 x;
        FUN_002db478(S, &x, sizeof(x));
        return x;
    }

    lua_Number FUN_002db640(LoadState* S) {
        lua_Number x;
        FUN_002db478(S, &x, sizeof(x));
        return x;
    }

    TString* FUN_002db668(LoadState* S) {
        u32 size = FUN_002db618(S);
        if (size == 0)
            return NULL;
        else {
            char* s = FUN_00387430(S->L, S->b, size);
            FUN_002db440(S, s, size);
            return luaS_newlstr(S->L, s, size - 1);
        }
    }

    void FUN_002db6e8(LoadState* S, Proto* f) {
        s32 size = FUN_002db5c8(S);
        f->code = luaM_newvector(S->L, size, Instruction);
        f->sizecode = size;
        FUN_002db4f8(S, f->code, size, sizeof(*f->code));
    }

    void FUN_002db758(LoadState* S, Proto* f) {
        s32 i, n;
        n = FUN_002db5c8(S);
        f->locvars = luaM_newvector(S->L, n, LocVar);
        f->sizelocvars = n;
        for (i = 0; i < n; i++) {
            f->locvars[i].varname = FUN_002db668(S);
            f->locvars[i].startpc = FUN_002db5c8(S);
            f->locvars[i].endpc = FUN_002db5c8(S);
        }
    }

    void FUN_002db830(LoadState* S, Proto* f) {
        s32 size = FUN_002db5c8(S);
        f->lineinfo = luaM_newvector(S->L, size, s32);
        f->sizelineinfo = size;
        FUN_002db4f8(S, f->lineinfo, size, sizeof(*f->lineinfo));
    }

    void FUN_002db8a0(LoadState* S, Proto* f) {
        s32 i, n;
        n = FUN_002db5c8(S);
        if (n != 0 && n != f->nups)
            luaG_runerror(S->L, D_004B3118, S->name, n, f->nups);
        f->upvalues = luaM_newvector(S->L, n, TString*);
        f->sizeupvalues = n;
        for (i = 0; i < n; i++) f->upvalues[i] = FUN_002db668(S);
    }

    void FUN_002db958(LoadState* S, Proto* f) {
        s32 i, n;
        n = FUN_002db5c8(S);
        f->k = luaM_newvector(S->L, n, TObject);
        f->sizek = n;
        for (i = 0; i < n; i++) {
            TObject* o = &f->k[i];
            s32 t = LoadByte(S);
            switch (t) {
                case LUA_TNUMBER:
                    setnvalue(o, FUN_002db640(S));
                    break;
                case LUA_TSTRING:
                    setsvalue2n(o, FUN_002db668(S));
                    break;
                case LUA_TNIL:
                    setnilvalue(o);
                    break;
                default:
                    luaG_runerror(S->L, D_004B3148, t, S->name);
                    break;
            }
        }
        n = FUN_002db5c8(S);
        f->p = luaM_newvector(S->L, n, Proto*);
        f->sizep = n;
        for (i = 0; i < n; i++) f->p[i] = FUN_002dbad8(S, f->source);
    }

    Proto* FUN_002dbad8(LoadState* S, TString* p) {
        Proto* f = luaF_newproto(S->L);
        f->source = FUN_002db668(S);
        if (f->source == NULL) f->source = p;
        f->lineDefined = FUN_002db5c8(S);
        f->nups = LoadByte(S);
        f->numparams = LoadByte(S);
        f->is_vararg = LoadByte(S);
        f->maxstacksize = LoadByte(S);
        FUN_002db830(S, f);
        FUN_002db758(S, f);
        FUN_002db8a0(S, f);
        FUN_002db958(S, f);
        FUN_002db6e8(S, f);
        if (!FUN_002dccb8(f)) luaG_runerror(S->L, D_004B3168, S->name);
        return f;
    }

    void FUN_002dbbd0(LoadState* S) {
        const char* s = D_004B3178;
        while (*s != 0 && FUN_002db3c0(S) == *s)
            ++s;
        if (*s != 0) luaG_runerror(S->L, D_004B3180, S->name);
    }

    void FUN_002dbc40(LoadState* S, s32 s, const char* what) {
        s32 r = LoadByte(S);
        if (r != s)
            luaG_runerror(S->L, D_004B3198, S->name, what, s, r);
    }

    void FUN_002dbca0(LoadState* S) {
        s32 version;
        lua_Number x, tx = TEST_NUMBER;
        FUN_002dbbd0(S);
        version = LoadByte(S);
        if (version > VERSION)
            luaG_runerror(S->L, D_004B31D8, S->name, V(version), V(VERSION));
        if (version < VERSION0)
            luaG_runerror(S->L, D_004B3210, S->name, V(version), V(VERSION0));
        S->swap = (FUN_002dbef0() != LoadByte(S));
        TESTSIZE(sizeof(s32), D_004B3248);
        TESTSIZE(sizeof(u32), D_004B3250);
        TESTSIZE(sizeof(Instruction), D_004B3258);
        TESTSIZE(SIZE_OP, D_004B3268);
        TESTSIZE(SIZE_A, D_004B3270);
        TESTSIZE(SIZE_B, D_004B3278);
        TESTSIZE(SIZE_C, D_004B3280);
        TESTSIZE(sizeof(lua_Number), D_004B3288);
        x = FUN_002db640(S);
        if ((long)x != (long)tx)
            luaG_runerror(S->L, D_004B3290, S->name);
    }

    Proto* FUN_002dbe58(LoadState* S) {
        FUN_002dbca0(S);
        return FUN_002dbad8(S, NULL);
    }

    Proto* FUN_002dbe88(lua_State* L, ZIO* Z, Mbuffer* buff) {
        LoadState S;
        const char* s = zname(Z);
        if (*s == '@' || *s == '=')
            S.name = s + 1;
        else if (*s == '\033')
            S.name = D_004B32B0;
        else
            S.name = s;
        S.L = L;
        S.Z = Z;
        S.b = buff;
        return FUN_002dbe58(&S);
    }
}
