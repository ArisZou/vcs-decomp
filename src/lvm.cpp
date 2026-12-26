#include "lua_core.h"

#define MAXTAGLOOP 100
#define MAX_SIZET ((u32)(~(u32)0) - 2)
#define lua_assert(c) ((void)0)

#define luaD_checkstack(L, n) \
    if ((char*)(L)->stack_last - (char*)(L)->top <= (s32)((n) * sizeof(TObject))) luaD_growstack(L, n);
#define tostring(L, o) ((ttype(o) == LUA_TSTRING) || (FUN_001b2248(L, o)))
#define l_isfalse(o) (ttisnil(o) || (ttype(o) == LUA_TBOOLEAN && bvalue(o) == 0))
#define fasttm(l, et, e) \
    (((et)->flags & (1u << (e))) ? NULL : FUN_003fa130(et, e, G(l)->tmname[e]))

extern "C" {
    extern const TObject D_004A7360;
    extern const char D_004A7A60[]; // "%.14g"
    extern const char D_004A7A68[]; // "index"
    extern const char D_004A7A70[]; // "loop in gettable"
    extern const char D_004A7A88[]; // "loop in settable"
    extern const char D_004A7AC0[]; // "string size overflow"

    s32 FUN_001a9ba8(const char* s, lua_Number* result);
    s32 FUN_001a9b00(const TObject* t1, const TObject* t2);
    f64 fptodp(f32 x) __asm__("FUN_00445600");
    s32 FormatString(char* s, const char* fmt, ...) __asm__("FUN_0045f378");
    u32 StrLen(const char* s) __asm__("FUN_0045d680");
    s32 FUN_00461b80(const char* s1, const char* s2);
    void* MemCpy(void* dst, const void* src, u32 n) __asm__("FUN_0045ce10");
    TString* luaS_newlstr(lua_State* L, const char* str, u32 l) __asm__("FUN_002bf408");
    void FUN_00334538(lua_State* L, s32 event, s32 line);
    void FUN_002dbfa0(lua_State* L);
    void luaD_growstack(lua_State* L, s32 n) __asm__("FUN_00334488");
    void luaD_call(lua_State* L, StkId func, s32 nResults) __asm__("FUN_00334c20");
    const TObject* FUN_003fa130(Table* events, TMS event, TString* ename);
    const TObject* FUN_003fa190(lua_State* L, const TObject* o, TMS event);
    void FUN_002dcfc0(lua_State* L, const TObject* o, const char* op);
    void luaG_runerror(lua_State* L, const char* fmt, ...) __asm__("FUN_002dd2e8");
    s32 FUN_002dd120(lua_State* L, const TObject* p1, const TObject* p2);
    void FUN_002dd090(lua_State* L, StkId p1, StkId p2);
    const TObject* FUN_002431c0(Table* t, const TObject* key);
    TObject* luaH_set(lua_State* L, Table* t, const TObject* key) __asm__("FUN_00243240");
    char* FUN_00387430(lua_State* L, Mbuffer* buff, u32 n);

    const TObject* FUN_001b26e0(lua_State* L, const TObject* t, TObject* key, s32 loop);

    const TObject* FUN_001b21d0(const TObject* obj, TObject* n) {
        lua_Number num;
        if (ttisnumber(obj)) return obj;
        if (ttisstring(obj) && FUN_001a9ba8(svalue(obj), &num)) {
            setnvalue(n, num);
            return n;
        }
        else
            return NULL;
    }

    s32 FUN_001b2248(lua_State* L, StkId obj) {
        if (!ttisnumber(obj))
            return 0;
        else {
            char s[32];
            FormatString(s, D_004A7A60, fptodp(nvalue(obj)));
            setsvalue2s(obj, luaS_newlstr(L, s, StrLen(s)));
            return 1;
        }
    }

    void FUN_001b22d8(lua_State* L) {
        lu_byte mask = L->hookmask;
        if (mask & LUA_MASKCOUNT) {
            if (L->hookcount == 0) {
                resethookcount(L);
                FUN_00334538(L, LUA_HOOKCOUNT, -1);
                return;
            }
        }
        if (mask & LUA_MASKLINE) {
            CallInfo* ci = L->ci;
            Proto* p = ci_func(ci)->l.p;
            s32 newline = getline(p, pcRel(*ci->u.l.pc, p));
            if (!L->hookinit) {
                FUN_002dbfa0(L);
                return;
            }
            if (pcRel(*ci->u.l.pc, p) == 0)
                ci->u.l.savedpc = *ci->u.l.pc;
            if (*ci->u.l.pc <= ci->u.l.savedpc ||
                newline != getline(p, pcRel(ci->u.l.savedpc, p))) {
                FUN_00334538(L, LUA_HOOKLINE, newline);
                ci = L->ci;
            }
            ci->u.l.savedpc = *ci->u.l.pc;
        }
    }

    void FUN_001b2420(lua_State* L, const TObject* f, const TObject* p1, const TObject* p2) {
        setobj2s(L->top, f);
        setobj2s(L->top + 1, p1);
        setobj2s(L->top + 2, p2);
        luaD_checkstack(L, 3);
        L->top += 3;
        luaD_call(L, L->top - 3, 1);
        L->top--;
    }

    void FUN_001b24c0(lua_State* L, const TObject* f, const TObject* p1, const TObject* p2, const TObject* p3) {
        setobj2s(L->top, f);
        setobj2s(L->top + 1, p1);
        setobj2s(L->top + 2, p2);
        setobj2s(L->top + 3, p3);
        luaD_checkstack(L, 4);
        L->top += 4;
        luaD_call(L, L->top - 4, 0);
    }

    const TObject* FUN_001b2568(lua_State* L, const TObject* t, TObject* key, s32 loop) {
        const TObject* tm = fasttm(L, hvalue(t)->metatable, TM_INDEX);
        if (tm == NULL) return &D_004A7360;
        if (ttisfunction(tm)) {
            FUN_001b2420(L, tm, t, key);
            return L->top;
        }
        else return FUN_001b26e0(L, tm, key, loop);
    }

    const TObject* FUN_001b2628(lua_State* L, const TObject* t, TObject* key, s32 loop) {
        const TObject* tm = FUN_003fa190(L, t, TM_INDEX);
        if (ttisnil(tm))
            FUN_002dcfc0(L, t, D_004A7A68);
        if (ttisfunction(tm)) {
            FUN_001b2420(L, tm, t, key);
            return L->top;
        }
        else return FUN_001b26e0(L, tm, key, loop);
    }

    const TObject* FUN_001b26e0(lua_State* L, const TObject* t, TObject* key, s32 loop) {
        if (loop > MAXTAGLOOP)
            luaG_runerror(L, D_004A7A70);
        if (ttistable(t)) {
            Table* h = hvalue(t);
            const TObject* v = FUN_002431c0(h, key);
            if (!ttisnil(v)) return v;
            else return FUN_001b2568(L, t, key, loop + 1);
        }
        else return FUN_001b2628(L, t, key, loop + 1);
    }

    void FUN_001b2790(lua_State* L, const TObject* t, TObject* key, StkId val) {
        const TObject* tm;
        s32 loop = 0;
        do {
            if (ttistable(t)) {
                Table* h = hvalue(t);
                TObject* oldval = luaH_set(L, h, key);
                if (!ttisnil(oldval))
                    tm = fasttm(L, h->metatable, TM_USEDINDEX);
                else
                    tm = fasttm(L, h->metatable, TM_NEWINDEX);
                if (tm == NULL) {
                    setobj2t(oldval, val);
                    return;
                }
            }
            else if (ttisnil(tm = FUN_003fa190(L, t, TM_NEWINDEX)))
                FUN_002dcfc0(L, t, D_004A7A68);
            if (ttisfunction(tm)) {
                FUN_001b24c0(L, tm, t, key, val);
                return;
            }
            t = tm;
        } while (++loop <= MAXTAGLOOP);
        luaG_runerror(L, D_004A7A88);
    }

    s32 FUN_001b2908(lua_State* L, const TObject* p1, const TObject* p2, StkId res, TMS event) {
        ptrdiff_t result = savestack(L, res);
        const TObject* tm = FUN_003fa190(L, p1, event);
        if (ttisnil(tm))
            tm = FUN_003fa190(L, p2, event);
        if (!ttisfunction(tm)) return 0;
        FUN_001b2420(L, tm, p1, p2);
        res = restorestack(L, result);
        setobjs2s(res, L->top);
        return 1;
    }

    const TObject* FUN_001b29c8(lua_State* L, Table* mt1, Table* mt2, TMS event) {
        const TObject* tm1 = fasttm(L, mt1, event);
        const TObject* tm2;
        if (tm1 == NULL) return NULL;
        if (mt1 == mt2) return tm1;
        tm2 = fasttm(L, mt2, event);
        if (tm2 == NULL) return NULL;
        if (FUN_001a9b00(tm1, tm2))
            return tm1;
        return NULL;
    }

    s32 FUN_001b2ab0(lua_State* L, const TObject* p1, const TObject* p2, TMS event) {
        const TObject* tm1 = FUN_003fa190(L, p1, event);
        const TObject* tm2;
        if (ttisnil(tm1)) return -1;
        tm2 = FUN_003fa190(L, p2, event);
        if (!FUN_001a9b00(tm1, tm2))
            return -1;
        FUN_001b2420(L, tm1, p1, p2);
        return !l_isfalse(L->top);
    }

    s32 FUN_001b2b80(const TString* ls, const TString* rs) {
        const char* l = getstr(ls);
        u32 ll = ls->len;
        const char* r = getstr(rs);
        u32 lr = rs->len;
        for (;;) {
            s32 temp = FUN_00461b80(l, r);
            if (temp != 0) return temp;
            else {
                u32 len = StrLen(l);
                if (len == lr)
                    return (len == ll) ? 0 : 1;
                else if (len == ll)
                    return -1;
                len++;
                l += len; ll -= len; r += len; lr -= len;
            }
        }
    }

    s32 FUN_001b2c18(lua_State* L, const TObject* l, const TObject* r) {
        s32 res;
        if (ttype(l) != ttype(r))
            return FUN_002dd120(L, l, r);
        else if (ttisnumber(l))
            return nvalue(l) < nvalue(r);
        else if (ttisstring(l))
            return FUN_001b2b80(tsvalue(l), tsvalue(r)) < 0;
        else if ((res = FUN_001b2ab0(L, l, r, TM_LT)) != -1)
            return res;
        return FUN_002dd120(L, l, r);
    }

    s32 FUN_001b2cf0(lua_State* L, const TObject* l, const TObject* r) {
        s32 res;
        if (ttype(l) != ttype(r))
            return FUN_002dd120(L, l, r);
        else if (ttisnumber(l))
            return nvalue(l) <= nvalue(r);
        else if (ttisstring(l))
            return FUN_001b2b80(tsvalue(l), tsvalue(r)) <= 0;
        else if ((res = FUN_001b2ab0(L, l, r, TM_LE)) != -1)
            return res;
        else if ((res = FUN_001b2ab0(L, r, l, TM_LT)) != -1)
            return !res;
        return FUN_002dd120(L, l, r);
    }

#ifdef NON_MATCHING
    /* Uses jtbl_004A7AA0 in asm/data/rodata.rodata.s */
#endif
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lvm", FUN_001b2df8);

    void FUN_001b2f28(lua_State* L, s32 total, s32 last) {
        do {
            StkId top = L->base + last + 1;
            s32 n = 2;
            if (!tostring(L, top - 2) || !tostring(L, top - 1)) {
                if (!FUN_001b2908(L, top - 2, top - 1, top - 2, TM_CONCAT))
                    FUN_002dd090(L, top - 2, top - 1);
            } else if (tsvalue(top - 1)->len > 0) {
                lu_mem tl = (lu_mem)tsvalue(top - 1)->len +
                            (lu_mem)tsvalue(top - 2)->len;
                char* buffer;
                s32 i;
                while (n < total && tostring(L, top - n - 1)) {
                    tl += tsvalue(top - n - 1)->len;
                    n++;
                }
                if (tl > MAX_SIZET) luaG_runerror(L, D_004A7AC0);
                buffer = FUN_00387430(L, &G(L)->buff, tl);
                tl = 0;
                for (i = n; i > 0; i--) {
                    u32 l = tsvalue(top - i)->len;
                    MemCpy(buffer + tl, svalue(top - i), l);
                    tl += l;
                }
                setsvalue2s(top - n, luaS_newlstr(L, buffer, tl));
            }
            total -= n - 1;
            last -= n - 1;
        } while (total > 1);
    }

#ifdef NON_MATCHING
    /* Uses jtbl_004A7B10 in asm/data/rodata.rodata.s */
#endif
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lvm", FUN_001b3190);

#ifdef NON_MATCHING
    /* Uses jtbl_004A7BA0 in asm/data/rodata.rodata.s */
#endif
    INCLUDE_ASM("asm/nonmatchings/lvm", FUN_001b3350);
}
