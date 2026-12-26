#include "lua_core.h"

typedef s32 jmp_buf[56] __attribute__((aligned(16)));

struct lua_longjmp {
    lua_longjmp* previous; // 0x00
    jmp_buf b;             // 0x10..0xEF
    volatile s32 status;   // 0xF0
};

struct SParser {
    ZIO* z;       // 0x00
    Mbuffer buff; // 0x04
    s32 bin;      // 0x10
};

#define savestack(L, p) ((char*)(p) - (char*)(L)->stack)
#define restorestack(L, n) ((TObject*)((char*)(L)->stack + (n)))
#define saveci(L, p) ((char*)(p) - (char*)(L)->base_ci)
#define restoreci(L, n) ((CallInfo*)((char*)(L)->base_ci + (n)))

#define luaD_checkstack(L, n) \
    if ((char*)(L)->stack_last - (char*)(L)->top <= (n) * (s32)sizeof(TObject)) \
        luaD_growstack(L, n);

#define incr_top(L) { luaD_checkstack(L, 1); (L)->top++; }
#define luaC_checkGC(L) { if (G(L)->nblocks >= G(L)->GCthreshold) FUN_0043eba0(L); }
#define luaZ_initbuffer(L, buff) ((buff)->buffer = NULL, (buff)->buffsize = 0)
#define luaZ_freebuffer(L, buff) (luaM_reallocvector(L, (buff)->buffer, (buff)->buffsize, 0, char), (buff)->buffsize = 0)

#ifndef GETARG_C
#define GETARG_C(i) ((s32)(((i) >> 6) & 0x1ff))
#endif
#define TM_CALL 15

extern "C" {
    extern const char D_004B8280[];
    extern const char D_004B8298[];
    extern const char D_004B82B0[];
    extern const char D_004B82C0[];
    extern const char D_004B82C8[];
    extern const char D_004B82D0[];
    extern const char D_004B82E8[];
    extern const char D_004B8308[];
    extern const char D_004B8330[];
    extern const char D_004B8368[];

    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    TString* luaS_newlstr(lua_State* L, const char* str, u32 l) __asm__("FUN_002bf408");
    Table* luaH_new(lua_State* L, s32 narray, s32 lnhash) __asm__("FUN_00242da8");
    TObject* luaH_set(lua_State* L, Table* t, const TObject* key) __asm__("FUN_00243240");
    TObject* FUN_002432c8(lua_State* L, Table* t, s32 key);
    void luaD_call(lua_State* L, StkId func, s32 nResults) __asm__("FUN_00334c20");
    void luaG_runerror(lua_State* L, const char* fmt, ...) __asm__("FUN_002dd2e8");
    void FUN_002dcfc0(lua_State* L, const TObject* o, const char* op);
    const TObject* FUN_003fa190(lua_State* L, const TObject* o, s32 event);
    StkId FUN_001b3350(lua_State* L);
    void FUN_003a6a00(lua_State* L, StkId level);
    Closure* FUN_003a68e0(lua_State* L, s32 nelems, TObject* e);
    Proto* luaY_parser(lua_State* L, ZIO* z, Mbuffer* buff) __asm__("FUN_00222a70");
    Proto* FUN_002dbe88(lua_State* L, ZIO* z, Mbuffer* buff);
    void FUN_0043eba0(lua_State* L);
    u32 StrLen(const char* s) __asm__("FUN_0045d680");
    s32 setjmp(jmp_buf env);
    __attribute__((noreturn)) void FUN_0045d0d8(jmp_buf env, s32 val);
    __attribute__((noreturn)) void FUN_004438e8(s32 status);

    void FUN_003343e8(lua_State* L, s32 newsize);
    void luaD_growstack(lua_State* L, s32 n) __asm__("FUN_00334488");

    static void FUN_003340f8(lua_State* L, s32 errcode, StkId oldtop) {
        switch (errcode) {
            case LUA_ERRMEM:
                setsvalue2s(oldtop, luaS_newlstr(L, D_004B8280, 17));
                break;
            case LUA_ERRERR:
                setsvalue2s(oldtop, luaS_newlstr(L, D_004B8298, 23));
                break;
            case LUA_ERRSYNTAX:
            case LUA_ERRRUN:
                setobjs2s(oldtop, L->top - 1);
                break;
        }
        L->top = oldtop + 1;
    }

    void FUN_003341c0(lua_State* L, s32 errcode) {
        if (L->errorJmp) {
            L->errorJmp->status = errcode;
            FUN_0045d0d8(L->errorJmp->b, 1);
        } else {
            G(L)->panic(L);
            FUN_004438e8(1);
        }
    }

    s32 FUN_00334200(lua_State* L, Pfunc f, void* ud) {
        lua_longjmp lj;
        lj.status = 0;
        lj.previous = L->errorJmp;
        L->errorJmp = &lj;
        if (setjmp(lj.b) == 0) {
            (*f)(L, ud);
        }
        L->errorJmp = lj.previous;
        return lj.status;
    }

    static void FUN_00334268(lua_State* L) {
        L->stack_last = L->stack + L->stacksize - 1;
        if (L->size_ci > LUA_MAXCALLS) {
            s32 inuse = L->ci - L->base_ci;
            if (inuse + 1 < LUA_MAXCALLS) {
                FUN_003343e8(L, LUA_MAXCALLS);
            }
        }
    }

    static void FUN_003342d8(lua_State* L, TObject* oldstack) {
        CallInfo* ci;
        UpVal* up;
        L->top = (L->top - oldstack) + L->stack;
        for (up = (UpVal*)L->openupval; up != NULL; up = (UpVal*)up->next) {
            up->v = (up->v - oldstack) + L->stack;
        }
        for (ci = L->base_ci; ci <= L->ci; ci++) {
            ci->top = (ci->top - oldstack) + L->stack;
            ci->base = (ci->base - oldstack) + L->stack;
        }
        L->base = L->ci->base;
    }

    void FUN_00334370(lua_State* L, s32 newsize) {
        TObject* oldstack = L->stack;
        luaM_reallocvector(L, L->stack, L->stacksize, newsize, TObject);
        L->stacksize = newsize;
        L->stack_last = L->stack + newsize - 1 - EXTRA_STACK;
        FUN_003342d8(L, oldstack);
    }

    void FUN_003343e8(lua_State* L, s32 newsize) {
        CallInfo* oldci = L->base_ci;
        luaM_reallocvector(L, L->base_ci, L->size_ci, newsize, CallInfo);
        L->size_ci = (u16)newsize;
        L->ci = (L->ci - oldci) + L->base_ci;
        L->end_ci = L->base_ci + L->size_ci;
    }

    void FUN_00334488(lua_State* L, s32 n) {
        if (n <= L->stacksize) {
            FUN_00334370(L, 2 * L->stacksize);
        } else {
            FUN_00334370(L, L->stacksize + n + EXTRA_STACK);
        }
    }

    static void FUN_003344c8(lua_State* L) {
        if (L->size_ci > LUA_MAXCALLS) {
            FUN_003341c0(L, LUA_ERRERR);
        } else {
            FUN_003343e8(L, 2 * L->size_ci);
            if (L->size_ci > LUA_MAXCALLS) {
                luaG_runerror(L, D_004B82B0);
            }
        }
    }

    void FUN_00334538(lua_State* L, s32 event, s32 line) {
        lua_Hook hook = L->hook;
        if (hook && L->allowhook) {
            ptrdiff_t top = savestack(L, L->top);
            ptrdiff_t ci_top = savestack(L, L->ci->top);
            lua_Debug ar;
            ar.event = event;
            ar.currentline = line;
            if (event == LUA_HOOKTAILRET) {
                ar.i_ci = 0;
            } else {
                ar.i_ci = L->ci - L->base_ci;
            }
            luaD_checkstack(L, LUA_MINSTACK);
            L->ci->top = L->top + LUA_MINSTACK;
            L->allowhook = 0;
            (*hook)(L, &ar);
            L->allowhook = 1;
            L->ci->top = restorestack(L, ci_top);
            L->top = restorestack(L, top);
        }
    }

    static void FUN_00334638(lua_State* L, s32 nfixargs, StkId base) {
        s32 i;
        Table* htab;
        TObject nname;
        s32 actual = L->top - base;
        if (actual < nfixargs) {
            luaD_checkstack(L, nfixargs - actual);
            for (; actual < nfixargs; ++actual) {
                setnilvalue(L->top++);
            }
        }
        actual -= nfixargs;
        htab = luaH_new(L, actual, 1);
        for (i = 0; i < actual; i++) {
            setobj2n(FUN_002432c8(L, htab, i + 1), L->top - actual + i);
        }
        setsvalue(&nname, luaS_newlstr(L, D_004B82C0, 1));
        setnvalue(luaH_set(L, htab, &nname), (lua_Number)actual);
        L->top -= actual;
        sethvalue(L->top, htab);
        incr_top(L);
    }

    static StkId FUN_003347e0(lua_State* L, StkId func) {
        const TObject* tm = FUN_003fa190(L, func, TM_CALL);
        StkId p;
        ptrdiff_t funcr = savestack(L, func);
        if (!ttisfunction(tm)) {
            FUN_002dcfc0(L, func, D_004B82C8);
        }
        for (p = L->top; p > func; p--) setobjs2s(p, p - 1);
        incr_top(L);
        func = restorestack(L, funcr);
        setobj2s(func, tm);
        return func;
    }

    StkId FUN_003348d0(lua_State* L, StkId func) {
        LClosure* cl;
        ptrdiff_t funcr = savestack(L, func);
        if (!ttisfunction(func)) {
            func = FUN_003347e0(L, func);
        }
        if (L->ci + 1 == L->end_ci) FUN_003344c8(L);
        cl = &clvalue(func)->l;
        if (!cl->isC) {
            CallInfo* ci;
            Proto* p = cl->p;
            if (p->is_vararg) {
                FUN_00334638(L, p->numparams, func + 1);
            }
            luaD_checkstack(L, p->maxstacksize);
            ci = ++L->ci;
            L->base = L->ci->base = restorestack(L, funcr) + 1;
            ci->top = L->base + p->maxstacksize;
            ci->u.l.savedpc = p->code;
            ci->u.l.tailcalls = 0;
            ci->state = CI_SAVEDPC;
            while (L->top < ci->top) {
                setnilvalue(L->top++);
            }
            L->top = ci->top;
            return NULL;
        } else {
            CallInfo* ci;
            s32 n;
            luaD_checkstack(L, LUA_MINSTACK);
            ci = ++L->ci;
            L->base = L->ci->base = restorestack(L, funcr) + 1;
            ci->top = L->top + LUA_MINSTACK;
            ci->state = CI_C;
            if (L->hookmask & LUA_MASKCALL) {
                FUN_00334538(L, LUA_HOOKCALL, -1);
            }
            n = (*clvalue(L->base - 1)->c.f)(L);
            return L->top - n;
        }
    }

    static StkId FUN_00334ab0(lua_State* L, StkId firstResult) {
        ptrdiff_t fr = savestack(L, firstResult);
        FUN_00334538(L, LUA_HOOKRET, -1);
        if (!(L->ci->state & CI_C)) {
            while (L->ci->u.l.tailcalls--) {
                FUN_00334538(L, LUA_HOOKTAILRET, -1);
            }
        }
        return restorestack(L, fr);
    }

    void FUN_00334b58(lua_State* L, s32 wanted, StkId firstResult) {
        StkId res;
        if (L->hookmask & LUA_MASKRET) {
            firstResult = FUN_00334ab0(L, firstResult);
        }
        res = L->base - 1;
        L->ci--;
        L->base = L->ci->base;
        while (wanted != 0 && firstResult < L->top) {
            setobjs2s(res++, firstResult++);
            wanted--;
        }
        while (wanted-- > 0) {
            setnilvalue(res++);
        }
        L->top = res;
    }

    void FUN_00334c20(lua_State* L, StkId func, s32 nResults) {
        StkId firstResult;
        if (++L->nCcalls >= LUA_MAXCCALLS) {
            if (L->nCcalls == LUA_MAXCCALLS) {
                luaG_runerror(L, D_004B82D0);
            } else if (L->nCcalls >= (LUA_MAXCCALLS + (LUA_MAXCCALLS >> 3))) {
                FUN_003341c0(L, LUA_ERRERR);
            }
        }
        firstResult = FUN_003348d0(L, func);
        if (firstResult == NULL) {
            firstResult = FUN_001b3350(L);
        }
        FUN_00334b58(L, nResults, firstResult);
        L->nCcalls--;
        luaC_checkGC(L);
    }

    static void FUN_00334d00(lua_State* L, void* ud) {
        StkId firstResult;
        s32 nargs = *(s32*)ud;
        CallInfo* ci = L->ci;
        if (ci == L->base_ci) {
            FUN_003348d0(L, L->top - (nargs + 1));
        } else if (ci->state & CI_C) {
            s32 nresults;
            nresults = GETARG_C(*((ci - 1)->u.l.savedpc - 1)) - 1;
            FUN_00334b58(L, nresults, L->top - nargs);
            if (nresults >= 0) L->top = L->ci->top;
        } else {
            ci->state &= ~CI_YIELD;
        }
        firstResult = FUN_001b3350(L);
        if (firstResult != NULL) {
            FUN_00334b58(L, LUA_MULTRET, firstResult);
        }
    }

    static s32 FUN_00334dd8(lua_State* L, const char* msg) {
        L->top = L->ci->base;
        setsvalue2s(L->top, luaS_newlstr(L, msg, StrLen(msg)));
        incr_top(L);
        return LUA_ERRRUN;
    }

    s32 FUN_00334e70(lua_State* L, s32 nargs) {
        s32 status;
        lu_byte old_allowhooks;
        if (L->ci == L->base_ci) {
            if (nargs >= L->top - L->base) {
                return FUN_00334dd8(L, D_004B82E8);
            }
        } else if (!(L->ci->state & CI_YIELD)) {
            return FUN_00334dd8(L, D_004B8308);
        }
        old_allowhooks = L->allowhook;
        status = FUN_00334200(L, FUN_00334d00, &nargs);
        if (status != 0) {
            L->ci = L->base_ci;
            L->base = L->ci->base;
            L->nCcalls = 0;
            FUN_003a6a00(L, L->base);
            FUN_003340f8(L, status, L->base);
            L->allowhook = old_allowhooks;
            FUN_00334268(L);
        }
        return status;
    }

    s32 FUN_00334f68(lua_State* L, s32 nresults) {
        CallInfo* ci = L->ci;
        if (L->nCcalls > 0) {
            luaG_runerror(L, D_004B8330);
        }
        if (ci->state & CI_C) {
            if ((ci - 1)->state & CI_C) {
                luaG_runerror(L, D_004B8368);
            }
            if (L->top - nresults > L->base) {
                s32 i;
                for (i = 0; i < nresults; i++) {
                    setobjs2s(L->base + i, L->top - nresults + i);
                }
                L->top = L->base + nresults;
            }
        }
        ci->state |= CI_YIELD;
        return -1;
    }

    s32 FUN_00335058(lua_State* L, Pfunc func, void* u, ptrdiff_t old_top, ptrdiff_t ef) {
        s32 status;
        u16 oldnCcalls = L->nCcalls;
        ptrdiff_t old_ci = saveci(L, L->ci);
        lu_byte old_allowhooks = L->allowhook;
        ptrdiff_t old_errfunc = L->errfunc;
        L->errfunc = ef;
        status = FUN_00334200(L, func, u);
        if (status != 0) {
            StkId oldtop = restorestack(L, old_top);
            FUN_003a6a00(L, oldtop);
            FUN_003340f8(L, status, oldtop);
            L->nCcalls = oldnCcalls;
            L->ci = restoreci(L, old_ci);
            L->base = L->ci->base;
            L->allowhook = old_allowhooks;
            FUN_00334268(L);
        }
        L->errfunc = old_errfunc;
        return status;
    }

    static void FUN_00335130(lua_State* L, void* ud) {
        SParser* p;
        Proto* tf;
        Closure* cl;
        luaC_checkGC(L);
        p = (SParser*)ud;
        tf = p->bin ? FUN_002dbe88(L, p->z, &p->buff) : luaY_parser(L, p->z, &p->buff);
        cl = FUN_003a68e0(L, 0, gt(L));
        cl->l.p = tf;
        setclvalue(L->top, cl);
        incr_top(L);
    }

    s32 FUN_003351f8(lua_State* L, ZIO* z, s32 bin) {
        SParser p;
        s32 status;
        ptrdiff_t oldtopr = savestack(L, L->top);
        p.z = z;
        p.bin = bin;
        luaZ_initbuffer(L, &p.buff);
        status = FUN_00334200(L, FUN_00335130, &p);
        luaZ_freebuffer(L, &p.buff);
        if (status != 0) {
            StkId oldtop = restorestack(L, oldtopr);
            FUN_003340f8(L, status, oldtop);
        }
        return status;
    }
}
