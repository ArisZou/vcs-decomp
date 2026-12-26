#include "lua_core.h"

union L_Udata {
    f64 dummy;
    struct {
        GCObject* next;
        lu_byte tt;
        lu_byte marked;
        Table* metatable;
        u32 len;
    } uv;
};

struct GCObject {
    union {
        GCheader gch;
        L_Udata u;
    };
};

struct GCState {
    GCObject* tmark;   // 0x00
    GCObject* wk;      // 0x04
    GCObject* wv;      // 0x08
    GCObject* wkv;     // 0x0C
    global_State* g;   // 0x10
};

#define BASIC_CI_SIZE    8
#define BASIC_STACK_SIZE 40
#define MINSTRTABSIZE    32
#define LUA_TPROTO       (LUA_TTHREAD + 1)

#define sizeudata(l)     ((lu_mem)(sizeof(Udata) + (l)))

#define setbit(x, b)     ((x) |= (1 << (b)))
#define resetbit(x, b)   ((x) &= (lu_byte)(~(1 << (b))))
#define testbit(x, b)    ((x) & (1 << (b)))

#define unmark(x)        resetbit((x)->gch.marked, 0)
#define ismarked(x)      ((x)->gch.marked & ((1 << 4) | 1))
#define stringmark(s)    setbit((s)->marked, 0)
#define isfinalized(u)   (!testbit((u)->uv.marked, 1))
#define markfinalized(u) resetbit((u)->uv.marked, 1)

#define KEYWEAKBIT       1
#define VALUEWEAKBIT     2
#define KEYWEAK          (1 << KEYWEAKBIT)
#define VALUEWEAK        (1 << VALUEWEAKBIT)

#define iscollectable(o) (ttype(o) >= LUA_TSTRING)
#define setttype(obj, t) (ttype(obj) = (t))

#define gcotou(o)        (&(o)->u)
#define gcotocl(o)       ((Closure*)(o))
#define gcotoh(o)        ((Table*)(o))
#define gcotop(o)        ((Proto*)(o))
#define gcototh(o)       ((lua_State*)(o))

#define markobject(st, o) \
    { if (iscollectable(o) && !ismarked(gcvalue(o))) FUN_0043d9b0(st, gcvalue(o)); }
#define condmarkobject(st, o, c) \
    { if (iscollectable(o) && !ismarked(gcvalue(o)) && (c)) FUN_0043d9b0(st, gcvalue(o)); }
#define markvalue(st, t) \
    { if (!ismarked(valtogco(t))) FUN_0043d9b0(st, valtogco(t)); }

#define fasttm(l, et, e) \
    (((et)->flags & (1u << (e))) ? NULL : FUN_003fa130(et, e, G(l)->tmname[e]))
#define gfasttm(g, et, e) \
    (((et)->flags & (1u << (e))) ? NULL : FUN_003fa130(et, e, (g)->tmname[e]))

#define luaZ_sizebuffer(buff) ((buff)->buffsize)
#define luaZ_resizebuffer(L, buff, size) \
    (luaM_reallocvector(L, (buff)->buffer, (buff)->buffsize, size, char), (buff)->buffsize = size)

extern "C" {
    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    const TObject* FUN_003fa130(Table* events, TMS event, TString* ename);
    char* strchr(const char* s, s32 c) __asm__("FUN_0045d27c");
    void FUN_003343e8(lua_State* L, s32 newsize);
    void FUN_00334370(lua_State* L, s32 newsize);
    void FUN_002bf1f8(lua_State* L, s32 newsize);
    void luaD_call(lua_State* L, StkId func, s32 nResults) __asm__("FUN_00334c20");

    void FUN_0043d9b0(GCState* st, GCObject* o);
    void FUN_0043e5b0(lua_State* L, GCObject* o);
    void luaC_link(lua_State* L, GCObject* o, lu_byte tt) __asm__("FUN_0043ebf0");

#ifdef NON_MATCHING
    /* Uses jtbl_004C8C30 in asm/data/rodata.rodata.s */
#endif
    INCLUDE_ASM("asm/nonmatchings/lgc", FUN_0043d9b0);

    void FUN_0043da58(GCState* st) {
        GCObject* u;
        for (u = st->g->tmudata; u; u = u->gch.next) {
            unmark(u);
            FUN_0043d9b0(st, u);
        }
    }

    u32 FUN_0043dab8(lua_State* L) {
        u32 deadmem = 0;
        GCObject** p = &G(L)->rootudata;
        GCObject* curr;
        GCObject* collected = NULL;
        GCObject** lastcollected = &collected;
        while ((curr = *p) != NULL) {
            if (ismarked(curr) || isfinalized(gcotou(curr)))
                p = &curr->gch.next;
            else if (fasttm(L, gcotou(curr)->uv.metatable, TM_GC) == NULL) {
                markfinalized(gcotou(curr));
                p = &curr->gch.next;
            }
            else {
                deadmem += gcotou(curr)->uv.len + sizeof(Udata);
                *p = curr->gch.next;
                curr->gch.next = NULL;
                *lastcollected = curr;
                lastcollected = &curr->gch.next;
            }
        }
        *lastcollected = G(L)->tmudata;
        G(L)->tmudata = collected;
        return deadmem;
    }

    void FUN_0043dbd0(Node* n) {
        setnilvalue(gval(n));
        if (iscollectable(gkey(n)))
            setttype(gkey(n), LUA_TNONE);
    }

    void FUN_0043dbf0(GCState* st, Table* h) {
        s32 i;
        s32 weakkey = 0;
        s32 weakvalue = 0;
        const TObject* mode;
        markvalue(st, h->metatable);
        mode = gfasttm(st->g, h->metatable, TM_MODE);
        if (mode && ttisstring(mode)) {
            weakkey = (strchr(svalue(mode), 'k') != NULL);
            weakvalue = (strchr(svalue(mode), 'v') != NULL);
            if (weakkey || weakvalue) {
                GCObject** weaklist;
                h->marked &= ~(KEYWEAK | VALUEWEAK);
                h->marked |= (lu_byte)((weakkey << KEYWEAKBIT) | (weakvalue << VALUEWEAKBIT));
                weaklist = (weakkey && weakvalue) ? &st->wkv :
                           (weakkey) ? &st->wk : &st->wv;
                h->gclist = *weaklist;
                *weaklist = valtogco(h);
            }
        }
        if (!weakvalue) {
            i = h->sizearray;
            while (i--)
                markobject(st, &h->array[i]);
        }
        i = sizenode(h);
        while (i--) {
            Node* n = gnode(h, i);
            if (!ttisnil(gval(n))) {
                condmarkobject(st, gkey(n), !weakkey);
                condmarkobject(st, gval(n), !weakvalue);
            }
        }
    }

    void FUN_0043de30(GCState* st, Proto* f) {
        s32 i;
        stringmark(f->source);
        for (i = 0; i < f->sizek; i++) {
            if (ttisstring(f->k + i))
                stringmark(tsvalue(f->k + i));
        }
        for (i = 0; i < f->sizeupvalues; i++)
            stringmark(f->upvalues[i]);
        for (i = 0; i < f->sizep; i++)
            markvalue(st, f->p[i]);
        for (i = 0; i < f->sizelocvars; i++)
            stringmark(f->locvars[i].varname);
    }

    void FUN_0043df88(GCState* st, Closure* cl) {
        if (cl->c.isC) {
            s32 i;
            for (i = 0; i < cl->c.nupvalues; i++)
                markobject(st, &cl->c.upvalue[i]);
        }
        else {
            s32 i;
            markvalue(st, hvalue(&cl->l.g));
            markvalue(st, cl->l.p);
            for (i = 0; i < cl->l.nupvalues; i++) {
                UpVal* u = cl->l.upvals[i];
                if (!u->marked) {
                    markobject(st, &u->value);
                    u->marked = 1;
                }
            }
        }
    }

    void FUN_0043e0d8(lua_State* L, StkId max) {
        s32 used = L->ci - L->base_ci;
        if (4 * used < L->size_ci && 2 * BASIC_CI_SIZE < L->size_ci)
            FUN_003343e8(L, L->size_ci / 2);
        used = max - L->stack;
        if (4 * used < L->stacksize && 2 * (BASIC_STACK_SIZE + EXTRA_STACK) < L->stacksize)
            FUN_00334370(L, L->stacksize / 2);
    }

    void FUN_0043e188(GCState* st, lua_State* L1) {
        StkId o, lim;
        CallInfo* ci;
        markobject(st, gt(L1));
        lim = L1->top;
        for (ci = L1->base_ci; ci <= L1->ci; ci++) {
            if (lim < ci->top)
                lim = ci->top;
        }
        for (o = L1->stack; o < L1->top; o++)
            markobject(st, o);
        for (; o <= lim; o++)
            setnilvalue(o);
        FUN_0043e0d8(L1, lim);
    }

    void FUN_0043e2a8(GCState* st) {
        while (st->tmark) {
            switch (st->tmark->gch.tt) {
                case LUA_TTABLE: {
                    Table* h = gcotoh(st->tmark);
                    st->tmark = h->gclist;
                    FUN_0043dbf0(st, h);
                    break;
                }
                case LUA_TFUNCTION: {
                    Closure* cl = gcotocl(st->tmark);
                    st->tmark = cl->c.gclist;
                    FUN_0043df88(st, cl);
                    break;
                }
                case LUA_TTHREAD: {
                    lua_State* th = gcototh(st->tmark);
                    st->tmark = th->gclist;
                    FUN_0043e188(st, th);
                    break;
                }
                case LUA_TPROTO: {
                    Proto* p = gcotop(st->tmark);
                    st->tmark = p->gclist;
                    FUN_0043de30(st, p);
                    break;
                }
            }
        }
    }

    s32 FUN_0043e3a0(const TObject* o) {
        if (ttisstring(o))
            stringmark(tsvalue(o));
        return !iscollectable(o) || testbit(o->value.gc->gch.marked, 0);
    }

    void FUN_0043e3f0(GCObject* l) {
        while (l) {
            Table* h = gcotoh(l);
            s32 i = sizenode(h);
            while (i--) {
                Node* n = gnode(h, i);
                if (!FUN_0043e3a0(gkey(n)))
                    FUN_0043dbd0(n);
            }
            l = h->gclist;
        }
    }

    void FUN_0043e4b0(GCObject* l) {
        while (l) {
            Table* h = gcotoh(l);
            s32 i = h->sizearray;
            while (i--) {
                TObject* o = &h->array[i];
                if (!FUN_0043e3a0(o))
                    setnilvalue(o);
            }
            i = sizenode(h);
            while (i--) {
                Node* n = gnode(h, i);
                if (!FUN_0043e3a0(gval(n)))
                    FUN_0043dbd0(n);
            }
            l = h->gclist;
        }
    }

#ifdef NON_MATCHING
    /* Uses jtbl_004C8C50 in asm/data/rodata.rodata.s */
#endif
    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lgc", FUN_0043e5b0);

    s32 FUN_0043e680(lua_State* L, GCObject** p, s32 limit) {
        GCObject* curr;
        s32 count = 0;
        while ((curr = *p) != NULL) {
            if (curr->gch.marked > limit) {
                unmark(curr);
                p = &curr->gch.next;
            }
            else {
                count++;
                *p = curr->gch.next;
                FUN_0043e5b0(L, curr);
            }
        }
        return count;
    }

    void FUN_0043e708(lua_State* L, s32 all) {
        s32 i;
        for (i = 0; i < G(L)->strt.size; i++) {
            G(L)->strt.nuse -= FUN_0043e680(L, &G(L)->strt.hash[i], all);
        }
    }

    void FUN_0043e790(lua_State* L, u32 deadmem) {
        if (G(L)->strt.nuse < (ls_nstr)(G(L)->strt.size / 4) &&
            G(L)->strt.size > MINSTRTABSIZE * 2)
            FUN_002bf1f8(L, G(L)->strt.size / 2);
        if (luaZ_sizebuffer(&G(L)->buff) > LUA_MINBUFFER * 2) {
            u32 newsize = luaZ_sizebuffer(&G(L)->buff) / 2;
            luaZ_resizebuffer(L, &G(L)->buff, newsize);
        }
        G(L)->GCthreshold = 2 * G(L)->nblocks - deadmem;
    }

    void FUN_0043e870(lua_State* L, L_Udata* udata) {
        const TObject* tm = fasttm(L, udata->uv.metatable, TM_GC);
        if (tm != NULL) {
            setobj2s(L->top, tm);
            setuvalue(L->top + 1, udata);
            L->top += 2;
            luaD_call(L, L->top - 2, 0);
        }
    }

    void FUN_0043e900(lua_State* L) {
        lu_byte oldah = L->allowhook;
        L->allowhook = 0;
        L->top++;
        while (G(L)->tmudata != NULL) {
            GCObject* o = G(L)->tmudata;
            L_Udata* udata = gcotou(o);
            G(L)->tmudata = udata->uv.next;
            udata->uv.next = G(L)->rootudata;
            G(L)->rootudata = o;
            setuvalue(L->top - 1, udata);
            unmark(o);
            markfinalized(udata);
            FUN_0043e870(L, udata);
        }
        L->top--;
        L->allowhook = oldah;
    }

    void FUN_0043e9c0(lua_State* L, s32 all) {
        if (all) all = 256;
        FUN_0043e680(L, &G(L)->rootudata, all);
        FUN_0043e708(L, all);
        FUN_0043e680(L, &G(L)->rootgc, all);
    }

    void FUN_0043ea20(GCState* st, lua_State* L) {
        global_State* g = st->g;
        markobject(st, defaultmeta(L));
        markobject(st, registry(L));
        FUN_0043e188(st, g->mainthread);
        if (L != g->mainthread)
            markvalue(st, L);
    }

    u32 FUN_0043eae8(lua_State* L) {
        GCState st;
        GCObject* wkv;
        u32 deadmem;
        st.g = G(L);
        st.tmark = NULL;
        st.wkv = st.wk = st.wv = NULL;
        FUN_0043ea20(&st, L);
        FUN_0043e2a8(&st);
        FUN_0043e4b0(st.wkv);
        FUN_0043e4b0(st.wv);
        wkv = st.wkv;
        st.wkv = NULL;
        st.wv = NULL;
        deadmem = FUN_0043dab8(L);
        FUN_0043da58(&st);
        FUN_0043e2a8(&st);
        FUN_0043e3f0(wkv);
        FUN_0043e3f0(st.wk);
        FUN_0043e4b0(st.wv);
        FUN_0043e3f0(st.wkv);
        FUN_0043e4b0(st.wkv);
        return deadmem;
    }

    void FUN_0043eba0(lua_State* L) {
        u32 deadmem = FUN_0043eae8(L);
        FUN_0043e9c0(L, 0);
        FUN_0043e790(L, deadmem);
        FUN_0043e900(L);
    }

    void FUN_0043ebf0(lua_State* L, GCObject* o, lu_byte tt) {
        o->gch.next = G(L)->rootgc;
        G(L)->rootgc = o;
        o->gch.marked = 0;
        o->gch.tt = tt;
    }
}
