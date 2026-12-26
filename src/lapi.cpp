#include "lua_core.h"

#define api_check(L, o)       ((void)0)
#define api_checknelems(L, n) ((void)0)
#define lua_assert(c)         ((void)0)
#define lua_lock(L)           ((void)0)
#define lua_unlock(L)         ((void)0)

#define api_incr_top(L)       ((L)->top++)
#define incr_top(L) \
    { if ((char*)(L)->stack_last - (char*)(L)->top <= (s32)sizeof(TObject)) luaD_growstack(L, 1); (L)->top++; }
#define luaD_checkstack(L, n) \
    if ((char*)(L)->stack_last - (char*)(L)->top <= (s32)((n) * sizeof(TObject))) luaD_growstack(L, n);
#define luaC_checkGC(L) \
    { if (G(L)->nblocks >= G(L)->GCthreshold) FUN_0043eba0(L); }

#define tonumber(o, n)  (ttype(o) == LUA_TNUMBER || (((o) = FUN_001b21d0(o, n)) != NULL))
#define equalobj(L, o1, o2) FUN_001b2c18(L, o1, o2)

#define GCscalel(x)     ((x) >> 10)
#define GCscale(x)      ((s32)GCscalel(x))
#define GCunscale(x)    ((lu_mem)(x) << 10)

typedef char* va_list;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last) - ((7 - __builtin_args_info(0)) * 8))
#define va_end(ap) ((void)0)

struct CallS {
    StkId func;
    s32 nresults;
};

extern "C" {
    extern const char* const D_004C2C48[];
    extern const char D_004996D0[]; // "no value"
    extern const char D_00499700[]; // "?"
    extern const char D_00499718[]; // ""

    void luaD_growstack(lua_State* L, s32 n) __asm__("FUN_00334488");
    void FUN_0043eba0(lua_State* L);
    lua_State* FUN_00262ea8(lua_State* L);
    s32 FUN_001a9b00(const TObject* t1, const TObject* t2);
    const TObject* FUN_001b21d0(const TObject* obj, TObject* n);
    s32 FUN_001b2248(lua_State* L, StkId obj);
    s32 FUN_001b2c18(lua_State* L, const TObject* t1, const TObject* t2);
    s32 FUN_001b26e0(lua_State* L, const TObject* l, const TObject* r);
    void FUN_001b2790(lua_State* L, const TObject* t, TObject* key, StkId val);
    const TObject* FUN_001b26e0_gettable(lua_State* L, const TObject* t, TObject* key, s32 loop);
    void FUN_001b2f28(lua_State* L, s32 total, s32 last);
    TString* luaS_newlstr(lua_State* L, const char* str, u32 l) __asm__("FUN_002bf408");
    Udata* FUN_002bf508(lua_State* L, u32 s);
    const char* FUN_001a9ce0(lua_State* L, const char* fmt, va_list argp);
    Closure* FUN_003a6870(lua_State* L, s32 nelems);
    const TObject* FUN_002431c0(Table* t, const TObject* key);
    const TObject* FUN_002430c8(Table* t, s32 key);
    Table* luaH_new(lua_State* L, s32 narray, s32 lnhash) __asm__("FUN_00242da8");
    TObject* luaH_set(lua_State* L, Table* t, const TObject* key) __asm__("FUN_00243240");
    TObject* FUN_002432c8(lua_State* L, Table* t, s32 key);
    s32 FUN_00242630(lua_State* L, Table* t, StkId key);
    void luaD_call(lua_State* L, StkId func, s32 nResults) __asm__("FUN_00334c20");
    s32 FUN_00335058(lua_State* L, Pfunc func, void* u, ptrdiff_t old_top, ptrdiff_t ef);
    void FUN_00387348(ZIO* z, void* reader, void* data, const char* name);
    s32 FUN_003872e0(ZIO* z);
    s32 FUN_003351f8(lua_State* L, ZIO* z, s32 binary);
    void WritePowerUpDocument(lua_State* L, const Proto* Main, void* w, void* data) __asm__("FUN_0030c860");
    void FUN_002dd228(lua_State* L);
    u32 StrLen(const char* s) __asm__("FUN_0045d680");
    s32 lua_type(lua_State* L, s32 idx) __asm__("FUN_00109970");
    void lua_pushlstring(lua_State* L, const char* s, u32 len) __asm__("FUN_00109ea0");
    void lua_pushnil(lua_State* L) __asm__("FUN_00109e68");

    /* Keep distinct from luaV_lessthan / luaV_gettable - note addresses below! */
    /*Wait: FUN_001b26e0 is luaV_gettable? Check lua_gettable vs FUN_00109b20!*/

    TObject* FUN_001094c0(lua_State* L, s32 idx) {
        if (idx > LUA_REGISTRYINDEX) {
            return L->top + idx;
        }
        else switch (idx) {
            case LUA_REGISTRYINDEX: return registry(L);
            case LUA_GLOBALSINDEX: return gt(L);
            default: {
                TObject* func = (L->base - 1);
                idx = LUA_GLOBALSINDEX - idx;
                return (idx <= clvalue(func)->c.nupvalues)
                    ? &clvalue(func)->c.upvalue[idx - 1]
                    : NULL;
            }
        }
    }

    TObject* FUN_00109530(lua_State* L, s32 idx) {
        if (idx > 0) {
            return L->base + idx - 1;
        }
        else {
            TObject* o = FUN_001094c0(L, idx);
            return o;
        }
    }

    TObject* FUN_00109568(lua_State* L, s32 idx) {
        if (idx > 0) {
            TObject* o = L->base + (idx - 1);
            if (o >= L->top) return NULL;
            else return o;
        }
        else
            return FUN_001094c0(L, idx);
    }

    void FUN_001095b0(lua_State* L, const TObject* o) {
        setobj2s(L->top, o);
        incr_top(L);
    }

    s32 FUN_00109610(lua_State* L, s32 size) {
        s32 res;
        lua_lock(L);
        if ((L->top - L->base + size) > LUA_MAXCSTACK)
            res = 0;
        else {
            luaD_checkstack(L, size);
            if (L->ci->top < L->top + size)
                L->ci->top = L->top + size;
            res = 1;
        }
        lua_unlock(L);
        return res;
    }

    void FUN_001096a0(lua_State* from, lua_State* to, s32 n) {
        s32 i;
        lua_lock(to);
        from->top -= n;
        for (i = 0; i < n; i++) {
            setobj2s(to->top, from->top + i);
            api_incr_top(to);
        }
        lua_unlock(to);
    }

    lua_State* FUN_00109708(lua_State* L) {
        lua_State* L1;
        lua_lock(L);
        luaC_checkGC(L);
        L1 = FUN_00262ea8(L);
        setthvalue(L->top, L1);
        api_incr_top(L);
        lua_unlock(L);
        return L1;
    }

    s32 FUN_00109770(lua_State* L) {
        return (L->top - L->base);
    }

    void FUN_00109788(lua_State* L, s32 idx) {
        lua_lock(L);
        if (idx >= 0) {
            while (L->top < L->base + idx)
                setnilvalue(L->top++);
            L->top = L->base + idx;
        }
        else {
            L->top += idx + 1;
        }
        lua_unlock(L);
    }

    void FUN_001097f0(lua_State* L, s32 idx) {
        StkId p;
        lua_lock(L);
        p = FUN_00109530(L, idx);
        while (++p < L->top) setobjs2s(p - 1, p);
        L->top--;
        lua_unlock(L);
    }

    void FUN_00109860(lua_State* L, s32 idx) {
        StkId p;
        StkId q;
        lua_lock(L);
        p = FUN_00109530(L, idx);
        for (q = L->top; q > p; q--) setobjs2s(q, q - 1);
        setobjs2s(p, L->top);
        lua_unlock(L);
    }

    void FUN_001098d8(lua_State* L, s32 idx) {
        lua_lock(L);
        setobj(FUN_00109530(L, idx), L->top - 1);
        L->top--;
        lua_unlock(L);
    }

    void FUN_00109928(lua_State* L, s32 idx) {
        lua_lock(L);
        setobj2s(L->top, FUN_00109530(L, idx));
        api_incr_top(L);
        lua_unlock(L);
    }

    s32 FUN_00109970(lua_State* L, s32 idx) {
        StkId o = FUN_00109568(L, idx);
        return (o == NULL) ? LUA_TNONE : ttype(o);
    }

    const char* FUN_001099a0(lua_State* L, s32 t) {
        return (t == LUA_TNONE) ? D_004996D0 : D_004C2C48[t];
    }

    s32 FUN_001099d0(lua_State* L, s32 idx) {
        StkId o = FUN_00109568(L, idx);
        return (o == NULL) ? 0 : iscfunction(o);
    }

    s32 FUN_00109a20(lua_State* L, s32 idx) {
        TObject n;
        const TObject* o = FUN_00109568(L, idx);
        return (o != NULL && tonumber(o, &n));
    }

    s32 FUN_00109a78(lua_State* L, s32 idx) {
        s32 t = lua_type(L, idx);
        return (t == LUA_TSTRING || t == LUA_TNUMBER);
    }

    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lapi", func_00109AA0);

    s32 FUN_00109aa8(lua_State* L, s32 index1, s32 index2) {
        StkId o1 = FUN_00109568(L, index1);
        StkId o2 = FUN_00109568(L, index2);
        return (o1 == NULL || o2 == NULL) ? 0 : FUN_001a9b00(o1, o2);
    }

    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lapi", func_00109B18);

    s32 FUN_00109b20(lua_State* L, s32 index1, s32 index2) {
        StkId o1, o2;
        s32 i;
        lua_lock(L);
        o1 = FUN_00109568(L, index1);
        o2 = FUN_00109568(L, index2);
        i = (o1 == NULL || o2 == NULL) ? 0 : equalobj(L, o1, o2);
        lua_unlock(L);
        return i;
    }

    lua_Number FUN_00109b90(lua_State* L, s32 idx) {
        TObject n;
        const TObject* o = FUN_00109568(L, idx);
        if (o != NULL && tonumber(o, &n))
            return nvalue(o);
        else
            return 0;
    }

    s32 FUN_00109be8(lua_State* L, s32 idx) {
        const TObject* o = FUN_00109568(L, idx);
        return (o != NULL) && !l_isfalse(o);
    }

    const char* FUN_00109c38(lua_State* L, s32 idx) {
        StkId o = FUN_00109568(L, idx);
        if (o == NULL)
            return NULL;
        else if (ttisstring(o))
            return svalue(o);
        else {
            const char* s;
            lua_lock(L);
            s = (FUN_001b2248(L, o) ? svalue(o) : NULL);
            luaC_checkGC(L);
            lua_unlock(L);
            return s;
        }
    }

    u32 FUN_00109cd0(lua_State* L, s32 idx) {
        StkId o = FUN_00109568(L, idx);
        if (o == NULL)
            return 0;
        else if (ttisstring(o))
            return tsvalue(o)->len;
        else {
            u32 l;
            lua_lock(L);
            l = (FUN_001b2248(L, o) ? tsvalue(o)->len : 0);
            lua_unlock(L);
            return l;
        }
    }

    INCLUDE_ASM("asm/nonmatchings/lapi", func_00109D40);

    void* FUN_00109d48(lua_State* L, s32 idx) {
        StkId o = FUN_00109568(L, idx);
        if (o == NULL) return NULL;
        switch (ttype(o)) {
            case LUA_TUSERDATA: return (uvalue(o) + 1);
            case LUA_TLIGHTUSERDATA: return pvalue(o);
            default: return NULL;
        }
    }

    lua_State* FUN_00109da0(lua_State* L, s32 idx) {
        StkId o = FUN_00109568(L, idx);
        return (o == NULL || !ttisthread(o)) ? NULL : thvalue(o);
    }

#ifdef NON_MATCHING
    /* Uses jtbl_004996E0 in asm/data/rodata.rodata.s */
#endif
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lapi", FUN_00109de0);

    void FUN_00109e68(lua_State* L) {
        lua_lock(L);
        setnilvalue(L->top);
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_00109e80(lua_State* L, lua_Number n) {
        lua_lock(L);
        setnvalue(L->top, n);
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_00109ea0(lua_State* L, const char* s, u32 len) {
        lua_lock(L);
        luaC_checkGC(L);
        setsvalue2s(L->top, luaS_newlstr(L, s, len));
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_00109f28(lua_State* L, const char* s) {
        if (s == NULL)
            lua_pushnil(L);
        else
            lua_pushlstring(L, s, StrLen(s));
    }

    const char* FUN_00109f80(lua_State* L, const char* fmt, va_list argp) {
        const char* ret;
        lua_lock(L);
        luaC_checkGC(L);
        ret = FUN_001a9ce0(L, fmt, argp);
        lua_unlock(L);
        return ret;
    }

    const char* FUN_00109fe8(lua_State* L, const char* fmt, ...) {
        const char* ret;
        va_list argp;
        lua_lock(L);
        luaC_checkGC(L);
        va_start(argp, fmt);
        ret = FUN_001a9ce0(L, fmt, argp);
        va_end(argp);
        lua_unlock(L);
        return ret;
    }

    void FUN_0010a068(lua_State* L, lua_CFunction fn, s32 n) {
        Closure* cl;
        lua_lock(L);
        luaC_checkGC(L);
        cl = FUN_003a6870(L, n);
        cl->c.f = fn;
        L->top -= n;
        while (n--)
            setobj2n(&cl->c.upvalue[n], L->top + n);
        setclvalue(L->top, cl);
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_0010a148(lua_State* L, s32 b) {
        lua_lock(L);
        setbvalue(L->top, (b != 0));
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_0010a170(lua_State* L, void* p) {
        lua_lock(L);
        setpvalue(L->top, p);
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_0010a190(lua_State* L, s32 idx) {
        StkId t;
        lua_lock(L);
        t = FUN_00109530(L, idx);
        setobj2s(L->top - 1, ((const TObject* (*)(lua_State*, const TObject*, TObject*, s32))FUN_001b26e0)(L, t, L->top - 1, 0));
        lua_unlock(L);
    }

    void FUN_0010a1e0(lua_State* L, s32 idx) {
        StkId t;
        lua_lock(L);
        t = FUN_00109530(L, idx);
        setobj2s(L->top - 1, FUN_002431c0(hvalue(t), L->top - 1));
        lua_unlock(L);
    }

    void FUN_0010a228(lua_State* L, s32 idx, s32 n) {
        StkId o;
        lua_lock(L);
        o = FUN_00109530(L, idx);
        setobj2s(L->top, FUN_002430c8(hvalue(o), n));
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_0010a288(lua_State* L) {
        lua_lock(L);
        luaC_checkGC(L);
        sethvalue(L->top, luaH_new(L, 0, 0));
        api_incr_top(L);
        lua_unlock(L);
    }

    s32 FUN_0010a300(lua_State* L, s32 objindex) {
        const TObject* obj;
        Table* mt = NULL;
        s32 res;
        lua_lock(L);
        obj = FUN_00109568(L, objindex);
        if (obj != NULL) {
            switch (ttype(obj)) {
                case LUA_TTABLE:
                    mt = hvalue(obj)->metatable;
                    break;
                case LUA_TUSERDATA:
                    mt = uvalue(obj)->metatable;
                    break;
            }
        }
        if (mt == NULL || mt == hvalue(defaultmeta(L)))
            res = 0;
        else {
            sethvalue(L->top, mt);
            api_incr_top(L);
            res = 1;
        }
        lua_unlock(L);
        return res;
    }

    void FUN_0010a398(lua_State* L, s32 idx) {
        StkId o;
        lua_lock(L);
        o = FUN_00109530(L, idx);
        setobj2s(L->top, isLfunction(o) ? &clvalue(o)->l.g : gt(L));
        api_incr_top(L);
        lua_unlock(L);
    }

    void FUN_0010a400(lua_State* L, s32 idx) {
        StkId t;
        lua_lock(L);
        t = FUN_00109530(L, idx);
        FUN_001b2790(L, t, L->top - 2, L->top - 1);
        L->top -= 2;
        lua_unlock(L);
    }

    void FUN_0010a448(lua_State* L, s32 idx) {
        StkId t;
        lua_lock(L);
        t = FUN_00109530(L, idx);
        setobj2t(luaH_set(L, hvalue(t), L->top - 2), L->top - 1);
        L->top -= 2;
        lua_unlock(L);
    }

    void FUN_0010a4b0(lua_State* L, s32 idx, s32 n) {
        StkId o;
        lua_lock(L);
        o = FUN_00109530(L, idx);
        setobj2t(FUN_002432c8(L, hvalue(o), n), L->top - 1);
        L->top--;
        lua_unlock(L);
    }

    s32 FUN_0010a520(lua_State* L, s32 objindex) {
        TObject* obj;
        TObject* mt;
        s32 res = 1;
        lua_lock(L);
        obj = FUN_00109530(L, objindex);
        mt = (!ttisnil(L->top - 1)) ? L->top - 1 : defaultmeta(L);
        switch (ttype(obj)) {
            case LUA_TTABLE: {
                hvalue(obj)->metatable = hvalue(mt);
                break;
            }
            case LUA_TUSERDATA: {
                uvalue(obj)->metatable = hvalue(mt);
                break;
            }
            default: {
                res = 0;
                break;
            }
        }
        L->top--;
        lua_unlock(L);
        return res;
    }

    s32 FUN_0010a5a8(lua_State* L, s32 idx) {
        StkId o;
        s32 res = 0;
        lua_lock(L);
        o = FUN_00109530(L, idx);
        L->top--;
        if (isLfunction(o)) {
            res = 1;
            clvalue(o)->l.g = *(L->top);
        }
        lua_unlock(L);
        return res;
    }

    void FUN_0010a620(lua_State* L, s32 nargs, s32 nresults) {
        StkId func;
        lua_lock(L);
        func = L->top - (nargs + 1);
        luaD_call(L, func, nresults);
        lua_unlock(L);
    }

    void FUN_0010a648(lua_State* L, void* ud) {
        CallS* c = (CallS*)ud;
        luaD_call(L, c->func, c->nresults);
    }

    s32 FUN_0010a668(lua_State* L, s32 nargs, s32 nresults, s32 errfunc) {
        CallS c;
        s32 status;
        ptrdiff_t func;
        lua_lock(L);
        func = (errfunc == 0) ? 0 : savestack(L, FUN_00109530(L, errfunc));
        c.func = L->top - (nargs + 1);
        c.nresults = nresults;
        status = FUN_00335058(L, FUN_0010a648, &c, savestack(L, c.func), func);
        lua_unlock(L);
        return status;
    }

    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lapi", func_0010A6F8);

    s32 FUN_0010a700(lua_State* L, void* reader, void* data, const char* chunkname) {
        ZIO z;
        s32 status;
        s32 c;
        lua_lock(L);
        if (!chunkname) chunkname = D_00499700;
        FUN_00387348(&z, reader, data, chunkname);
        c = FUN_003872e0(&z);
        status = FUN_003351f8(L, &z, (c == '\033'));
        lua_unlock(L);
        return status;
    }

    s32 FUN_0010a750(lua_State* L, void* writer, void* data) {
        s32 status;
        TObject* o;
        lua_lock(L);
        o = L->top - 1;
        if (isLfunction(o) && clvalue(o)->l.nupvalues == 0) {
            WritePowerUpDocument(L, clvalue(o)->l.p, writer, data);
            status = 1;
        }
        else
            status = 0;
        lua_unlock(L);
        return status;
    }

    s32 FUN_0010a7b8(lua_State* L) {
        s32 threshold;
        lua_lock(L);
        threshold = GCscale(G(L)->GCthreshold);
        lua_unlock(L);
        return threshold;
    }

    s32 FUN_0010a7d0(lua_State* L) {
        s32 count;
        lua_lock(L);
        count = GCscale(G(L)->nblocks);
        lua_unlock(L);
        return count;
    }

    void FUN_0010a7e8(lua_State* L, s32 newthreshold) {
        lua_lock(L);
        if ((lu_mem)newthreshold > GCscalel(MAX_LUMEM))
            G(L)->GCthreshold = MAX_LUMEM;
        else
            G(L)->GCthreshold = GCunscale(newthreshold);
        luaC_checkGC(L);
        lua_unlock(L);
    }

    INCLUDE_ASM("asm/nonmatchings/lapi", func_0010A840);

    s32 FUN_0010a848(lua_State* L) {
        lua_lock(L);
        FUN_002dd228(L);
        lua_unlock(L);
        return 0;
    }

    s32 FUN_0010a868(lua_State* L, s32 idx) {
        StkId t;
        s32 more;
        lua_lock(L);
        t = FUN_00109530(L, idx);
        more = FUN_00242630(L, hvalue(t), L->top - 1);
        if (more) {
            api_incr_top(L);
        }
        else
            L->top -= 1;
        lua_unlock(L);
        return more;
    }

    void FUN_0010a8c0(lua_State* L, s32 n) {
        lua_lock(L);
        luaC_checkGC(L);
        if (n >= 2) {
            FUN_001b2f28(L, n, L->top - L->base - 1);
            L->top -= (n - 1);
        }
        else if (n == 0) {
            setsvalue2s(L->top, luaS_newlstr(L, NULL, 0));
            api_incr_top(L);
        }
        lua_unlock(L);
    }

    void* FUN_0010a980(lua_State* L, u32 size) {
        Udata* u;
        lua_lock(L);
        luaC_checkGC(L);
        u = FUN_002bf508(L, size);
        setuvalue(L->top, u);
        api_incr_top(L);
        lua_unlock(L);
        return u + 1;
    }

    const char* FUN_0010a9f8(lua_State* L, s32 funcindex, s32 n, TObject** val) {
        Closure* f;
        StkId fi = FUN_00109530(L, funcindex);
        if (!ttisfunction(fi)) return NULL;
        f = clvalue(fi);
        if (f->c.isC) {
            if (n > f->c.nupvalues) return NULL;
            *val = &f->c.upvalue[n - 1];
            return D_00499718;
        }
        else {
            Proto* p = f->l.p;
            if (n > p->sizeupvalues) return NULL;
            *val = f->l.upvals[n - 1]->v;
            return getstr(p->upvalues[n - 1]);
        }
    }

    const char* FUN_0010aab8(lua_State* L, s32 funcindex, s32 n) {
        const char* name;
        TObject* val;
        lua_lock(L);
        name = FUN_0010a9f8(L, funcindex, n, &val);
        if (name) {
            setobj2s(L->top, val);
            api_incr_top(L);
        }
        lua_unlock(L);
        return name;
    }

    const char* FUN_0010ab10(lua_State* L, s32 funcindex, s32 n) {
        const char* name;
        TObject* val;
        lua_lock(L);
        name = FUN_0010a9f8(L, funcindex, n, &val);
        if (name) {
            L->top--;
            setobj(val, L->top);
        }
        lua_unlock(L);
        return name;
    }
}
