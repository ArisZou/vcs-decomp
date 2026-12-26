#include "lua_core.h"

#define isLua(ci)   (!((ci)->state & CI_C))
#ifndef NO_REG
#define NO_REG      ((1 << SIZE_A) - 1)
#endif
#define lua_assert(c) ((void)0)
#define lua_lock(L)   ((void)0)
#define lua_unlock(L) ((void)0)
#define incr_top(L) \
    { if ((char*)(L)->stack_last - (char*)(L)->top <= (s32)sizeof(TObject)) luaD_growstack(L, 1); (L)->top++; }

typedef char* va_list;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last) - ((7 - __builtin_args_info(0)) * 8))
#define va_end(ap) ((void)0)

extern "C" {
    extern const char* const D_004C2C48[];

    extern const char D_004B32D0[]; // "=[C]"
    extern const char D_004B32D8[]; // "C"
    extern const char D_004B32E0[]; // "main"
    extern const char D_004B32E8[]; // "Lua"
    extern const char D_004B32F0[]; // ""
    extern const char D_004B32F8[]; // "tail"
    extern const char D_004B3300[]; // "=(tail call)"
    extern const char D_004B3310[]; // "global"
    extern const char D_004B33B0[]; // "value for `lua_getinfo' is not a function"
    extern const char D_004B3468[]; // "?"
    extern const char D_004B3470[]; // "local"
    extern const char D_004B3478[]; // "field"
    extern const char D_004B3480[]; // "method"
    extern const char D_004B3488[]; // "attempt to %s %s `%s' (a %s value)"
    extern const char D_004B34B0[]; // "attempt to %s a %s value"
    extern const char D_004B34D0[]; // "concatenate"
    extern const char D_004B34E0[]; // "perform arithmetic on"
    extern const char D_004B34F8[]; // "attempt to compare two %s values"
    extern const char D_004B3520[]; // "attempt to compare %s with %s"
    extern const char D_004B3540[]; // "%s:%d: %s"

    const char* FUN_003a6c40(const Proto* f, s32 local_number, s32 pc);
    void FUN_001095b0(lua_State* L, const TObject* f);
    void FUN_001a9f38(char* out, const char* source, u32 bufflen);
    s32 FUN_001a9b00(const TObject* t1, const TObject* t2);
    const char* FUN_001a9ce0(lua_State* L, const char* fmt, va_list argp);
    const char* luaO_pushfstring(lua_State* L, const char* fmt, ...) __asm__("FUN_001a9ef0");
    char* strchr(const char* s, s32 c) __asm__("FUN_0045d27c");
    void luaD_growstack(lua_State* L, s32 n) __asm__("FUN_00334488");
    const TObject* FUN_001b21d0(const TObject* obj, TObject* n);
    void FUN_003341c0(lua_State* L, s32 errcode);
    void luaD_call(lua_State* L, StkId func, s32 nResults) __asm__("FUN_00334c20");

    s32 FUN_002dc468(lua_State* L, const char* what, lua_Debug* ar, StkId f, CallInfo* ci);
    Instruction FUN_002dc7f8(const Proto* pt, s32 lastpc, s32 reg);
    void luaG_runerror(lua_State* L, const char* fmt, ...) __asm__("FUN_002dd2e8");
    void FUN_002dd228(lua_State* L);

    s32 FUN_002dbef0(void) {
        return 1;
    }

    s32 FUN_002dbef8(CallInfo* ci) {
        if (!isLua(ci)) return -1;
        if (ci->state & CI_HASFRAME)
            ci->u.l.savedpc = *ci->u.l.pc;
        return pcRel(ci->u.l.savedpc, ci_func(ci)->l.p);
    }

    s32 FUN_002dbf48(CallInfo* ci) {
        s32 pc = FUN_002dbef8(ci);
        if (pc < 0)
            return -1;
        else
            return getline(ci_func(ci)->l.p, pc);
    }

    void FUN_002dbfa0(lua_State* L) {
        CallInfo* ci;
        for (ci = L->ci; ci != L->base_ci; ci--)
            FUN_002dbef8(ci);
        L->hookinit = 1;
    }

    s32 FUN_002dbff8(lua_State* L, lua_Hook func, s32 mask, s32 count) {
        if (func == NULL || mask == 0) {
            mask = 0;
            func = NULL;
        }
        L->hook = func;
        L->basehookcount = count;
        resethookcount(L);
        L->hookmask = (lu_byte)mask;
        L->hookinit = 0;
        return 1;
    }

    lua_Hook FUN_002dc030(lua_State* L) {
        return L->hook;
    }

    s32 FUN_002dc038(lua_State* L) {
        return L->hookmask;
    }

    s32 FUN_002dc040(lua_State* L) {
        return L->basehookcount;
    }

    s32 FUN_002dc048(lua_State* L, s32 level, lua_Debug* ar) {
        s32 status;
        CallInfo* ci;
        lua_lock(L);
        for (ci = L->ci; level > 0 && ci > L->base_ci; ci--) {
            level--;
            if (!(ci->state & CI_C))
                level -= ci->u.l.tailcalls;
        }
        if (level > 0 || ci == L->base_ci) status = 0;
        else if (level < 0) {
            status = 1;
            ar->i_ci = 0;
        }
        else {
            status = 1;
            ar->i_ci = ci - L->base_ci;
        }
        lua_unlock(L);
        return status;
    }

    Proto* FUN_002dc0e0(CallInfo* ci) {
        return (isLua(ci) ? ci_func(ci)->l.p : NULL);
    }

    const char* FUN_002dc110(lua_State* L, const lua_Debug* ar, s32 n) {
        const char* name;
        CallInfo* ci;
        Proto* fp;
        lua_lock(L);
        name = NULL;
        ci = L->base_ci + ar->i_ci;
        fp = FUN_002dc0e0(ci);
        if (fp) {
            name = FUN_003a6c40(fp, n, FUN_002dbef8(ci));
            if (name)
                FUN_001095b0(L, ci->base + (n - 1));
        }
        lua_unlock(L);
        return name;
    }

    const char* FUN_002dc1c0(lua_State* L, const lua_Debug* ar, s32 n) {
        const char* name;
        CallInfo* ci;
        Proto* fp;
        lua_lock(L);
        name = NULL;
        ci = L->base_ci + ar->i_ci;
        fp = FUN_002dc0e0(ci);
        L->top--;
        if (fp) {
            name = FUN_003a6c40(fp, n, FUN_002dbef8(ci));
            if (!name || name[0] == '(')
                name = NULL;
            else
                setobjs2s(ci->base + (n - 1), L->top);
        }
        lua_unlock(L);
        return name;
    }

    void FUN_002dc298(lua_Debug* ar, StkId func) {
        Closure* cl = clvalue(func);
        if (cl->c.isC) {
            ar->source = D_004B32D0;
            ar->linedefined = -1;
            ar->what = D_004B32D8;
        }
        else {
            ar->source = getstr(cl->l.p->source);
            ar->linedefined = cl->l.p->lineDefined;
            ar->what = (ar->linedefined == 0) ? D_004B32E0 : D_004B32E8;
        }
        FUN_001a9f38(ar->short_src, ar->source, LUA_IDSIZE);
    }

    const char* FUN_002dc328(lua_State* L, const TObject* o) {
        Table* g = hvalue(gt(L));
        s32 i = sizenode(g);
        while (i--) {
            Node* n = gnode(g, i);
            if (FUN_001a9b00(o, gval(n)) && ttisstring(gkey(n)))
                return getstr(tsvalue(gkey(n)));
        }
        return NULL;
    }

    void FUN_002dc3e8(lua_State* L, lua_Debug* ar) {
        ar->name = ar->namewhat = D_004B32F0;
        ar->what = D_004B32F8;
        ar->linedefined = ar->currentline = -1;
        ar->source = D_004B3300;
        FUN_001a9f38(ar->short_src, ar->source, LUA_IDSIZE);
        ar->nups = 0;
        setnilvalue(L->top);
    }

#ifdef NON_MATCHING
    /* Uses jtbl_004B3320 in asm/data/rodata.rodata.s */
#endif
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/ldebug", FUN_002dc468);
    INCLUDE_ASM("asm/nonmatchings/ldebug", func_002DC510);

    s32 FUN_002dc5d0(lua_State* L, const char* what, lua_Debug* ar) {
        s32 status = 1;
        lua_lock(L);
        if (*what == '>') {
            StkId f = L->top - 1;
            if (!ttisfunction(f))
                luaG_runerror(L, D_004B33B0);
            status = FUN_002dc468(L, what + 1, ar, f, NULL);
            L->top--;
        }
        else if (ar->i_ci != 0) {
            CallInfo* ci = L->base_ci + ar->i_ci;
            lua_assert(ttisfunction(ci->base - 1));
            status = FUN_002dc468(L, what, ar, ci->base - 1, ci);
        }
        else
            FUN_002dc3e8(L, ar);
        if (strchr(what, 'f')) incr_top(L);
        lua_unlock(L);
        return status;
    }

#define check(x)       if (!(x)) return 0;
#define checkreg(pt,r) check((r) < (pt)->maxstacksize)

    s32 FUN_002dc6f8(const Proto* pt) {
        check(pt->maxstacksize <= MAXSTACK);
        check(pt->sizelineinfo == pt->sizecode || pt->sizelineinfo == 0);
        lua_assert(pt->numparams + pt->is_vararg <= pt->maxstacksize);
        check(GET_OPCODE(pt->code[pt->sizecode - 1]) == OP_RETURN);
        return 1;
    }

    s32 FUN_002dc750(const Proto* pt, s32 pc) {
        Instruction i = pt->code[pc + 1];
        switch (GET_OPCODE(i)) {
            case OP_CALL:
            case OP_TAILCALL:
            case OP_RETURN: {
                check(GETARG_B(i) == 0);
                return 1;
            }
            case OP_SETLISTO: return 1;
            default: return 0;
        }
    }

    s32 FUN_002dc7c0(const Proto* pt, s32 r) {
        return (r < pt->maxstacksize || (r >= MAXSTACK && r - MAXSTACK < pt->sizek));
    }

#ifdef NON_MATCHING
    /* Uses jtbl_004B33E0 in asm/data/rodata.rodata.s */
#endif
    INCLUDE_ASM("asm/nonmatchings/ldebug", FUN_002dc7f8);

    s32 FUN_002dccb8(const Proto* pt) {
        return FUN_002dc7f8(pt, pt->sizecode, NO_REG);
    }

    const char* FUN_002dcce0(Proto* p, s32 c) {
        c = c - MAXSTACK;
        if (c >= 0 && ttisstring(&p->k[c]))
            return svalue(&p->k[c]);
        else
            return D_004B3468;
    }

    const char* FUN_002dcd20(CallInfo* ci, s32 stackpos, const char** name) {
        if (isLua(ci)) {
            Proto* p = ci_func(ci)->l.p;
            s32 pc = FUN_002dbef8(ci);
            Instruction i;
            *name = FUN_003a6c40(p, stackpos + 1, pc);
            if (*name)
                return D_004B3470;
            i = FUN_002dc7f8(p, pc, stackpos);
            lua_assert(pc != -1);
            switch (GET_OPCODE(i)) {
                case OP_GETGLOBAL: {
                    s32 g = GETARG_Bx(i);
                    lua_assert(ttisstring(&p->k[g]));
                    *name = svalue(&p->k[g]);
                    return D_004B3310;
                }
                case OP_MOVE: {
                    s32 a = GETARG_A(i);
                    s32 b = GETARG_B(i);
                    if (b < a)
                        return FUN_002dcd20(ci, b, name);
                    break;
                }
                case OP_GETTABLE: {
                    s32 k = GETARG_C(i);
                    *name = FUN_002dcce0(p, k);
                    return D_004B3478;
                }
                case OP_SELF: {
                    s32 k = GETARG_C(i);
                    *name = FUN_002dcce0(p, k);
                    return D_004B3480;
                }
                default: break;
            }
        }
        return NULL;
    }

    const char* FUN_002dcec8(CallInfo* ci, const char** name) {
        Instruction i;
        if ((isLua(ci) && ci->u.l.tailcalls > 0) || !isLua(ci - 1))
            return NULL;
        ci--;
        i = ci_func(ci)->l.p->code[FUN_002dbef8(ci)];
        if (GET_OPCODE(i) == OP_CALL || GET_OPCODE(i) == OP_TAILCALL)
            return FUN_002dcd20(ci, GETARG_A(i), name);
        else
            return NULL;
    }

    s32 FUN_002dcf80(CallInfo* ci, const TObject* o) {
        StkId p;
        for (p = ci->base; p < ci->top; p++)
            if (o == p) return 1;
        return 0;
    }

    void FUN_002dcfc0(lua_State* L, const TObject* o, const char* op) {
        const char* name = NULL;
        const char* t = D_004C2C48[ttype(o)];
        const char* kind = (FUN_002dcf80(L->ci, o)) ?
            FUN_002dcd20(L->ci, o - L->base, &name) : NULL;
        if (kind)
            luaG_runerror(L, D_004B3488, op, kind, name, t);
        else
            luaG_runerror(L, D_004B34B0, op, t);
    }

    void FUN_002dd090(lua_State* L, StkId p1, StkId p2) {
        if (ttisstring(p1)) p1 = p2;
        lua_assert(!ttisstring(p1));
        FUN_002dcfc0(L, p1, D_004B34D0);
    }

    void FUN_002dd0c0(lua_State* L, const TObject* p1, const TObject* p2) {
        TObject temp;
        if (FUN_001b21d0(p1, &temp) == NULL)
            p2 = p1;
        FUN_002dcfc0(L, p2, D_004B34E0);
    }

    s32 FUN_002dd120(lua_State* L, const TObject* p1, const TObject* p2) {
        const char* t1 = D_004C2C48[ttype(p1)];
        const char* t2 = D_004C2C48[ttype(p2)];
        if (t1[2] == t2[2])
            luaG_runerror(L, D_004B34F8, t1);
        else
            luaG_runerror(L, D_004B3520, t1, t2);
        return 0;
    }

    void FUN_002dd190(lua_State* L, const char* msg) {
        CallInfo* ci = L->ci;
        if (isLua(ci)) {
            char buff[LUA_IDSIZE];
            s32 line = FUN_002dbf48(ci);
            FUN_001a9f38(buff, getstr(FUN_002dc0e0(ci)->source), LUA_IDSIZE);
            luaO_pushfstring(L, D_004B3540, buff, line, msg);
        }
    }

    void FUN_002dd228(lua_State* L) {
        if (L->errfunc != 0) {
            StkId errfunc = restorestack(L, L->errfunc);
            if (!ttisfunction(errfunc)) FUN_003341c0(L, LUA_ERRERR);
            setobjs2s(L->top, L->top - 1);
            setobjs2s(L->top - 1, errfunc);
            incr_top(L);
            luaD_call(L, L->top - 2, 1);
        }
        FUN_003341c0(L, LUA_ERRRUN);
    }

    void FUN_002dd2e8(lua_State* L, const char* fmt, ...) {
        va_list argp;
        va_start(argp, fmt);
        FUN_002dd190(L, FUN_001a9ce0(L, fmt, argp));
        va_end(argp);
        FUN_002dd228(L);
    }
}
