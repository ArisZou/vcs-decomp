#include "lua_core.h"

#define MAXBITS 24
#define toobig(x) ((((x) - 1) >> MAXBITS) != 0)
#define lua_number2int(i, n) ((i) = (s32)(n))

#define hashpow2(t, n) (gnode(t, lmod((n), sizenode(t))))
#define hashstr(t, str) hashpow2(t, (str)->hash)
#define hashboolean(t, p) hashpow2(t, p)
#define hashmod(t, n) (gnode(t, ((n) % ((sizenode(t) - 1) | 1))))
#define hashpointer(t, p) hashmod(t, (u32)(p))
#define numints ((s32)(sizeof(lua_Number) / sizeof(s32)))

extern "C" {
    extern const TObject D_004A7360;
    extern const char D_004ADCC0[];
    extern const char D_004ADCD8[];
    extern const char D_004ADCE8[];

    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    void luaG_runerror(lua_State* L, const char* fmt, ...) __asm__("FUN_002dd2e8");
    s32 luaO_log2(u32 x) __asm__("FUN_001a9a58");
    s32 FUN_001a9b00(const TObject* t1, const TObject* t2);
    void luaC_link(lua_State* L, GCObject* o, lu_byte tt) __asm__("FUN_0043ebf0");
    void* memcpy(void* dst, const void* src, u32 n);

    const TObject* FUN_002431c0(Table* t, const TObject* key);
    TObject* luaH_set(lua_State* L, Table* t, const TObject* key) __asm__("FUN_00243240");
    TObject* FUN_002432c8(lua_State* L, Table* t, s32 key);

    Node* FUN_002423c8(const Table* t, lua_Number n) {
        u32 a[numints];
        s32 i;
        n += 1;
        memcpy(a, &n, sizeof(a));
        for (i = 1; i < numints; i++) a[0] += a[i];
        return hashmod(t, (lu_hash)a[0]);
    }

    Node* FUN_00242420(const Table* t, const TObject* key) {
        switch (ttype(key)) {
            case LUA_TNUMBER:
                return FUN_002423c8(t, nvalue(key));
            case LUA_TSTRING:
                return hashstr(t, tsvalue(key));
            case LUA_TBOOLEAN:
                return hashboolean(t, bvalue(key));
            case LUA_TLIGHTUSERDATA:
                return hashpointer(t, pvalue(key));
            default:
                return hashpointer(t, gcvalue(key));
        }
    }

    static s32 FUN_00242518(const TObject* key) {
        if (ttisnumber(key)) {
            s32 k;
            lua_number2int(k, nvalue(key));
            if ((lua_Number)k == nvalue(key) && k >= 1 && !toobig(k)) {
                return k;
            }
        }
        return -1;
    }

    static s32 FUN_00242570(lua_State* L, Table* t, StkId key) {
        s32 i;
        if (ttisnil(key)) return -1;
        i = FUN_00242518(key);
        if (0 <= i && i <= t->sizearray) {
            return i - 1;
        } else {
            const TObject* v = FUN_002431c0(t, key);
            if (v == &D_004A7360) {
                luaG_runerror(L, D_004ADCC0);
            }
            i = (s32)(((const lu_byte*)v - (const lu_byte*)gval(gnode(t, 0))) / sizeof(Node));
            return i + t->sizearray;
        }
    }

    s32 FUN_00242630(lua_State* L, Table* t, StkId key) {
        s32 i = FUN_00242570(L, t, key);
        for (i++; i < t->sizearray; i++) {
            if (!ttisnil(&t->array[i])) {
                setnvalue(key, (lua_Number)(i + 1));
                setobj2s(key + 1, &t->array[i]);
                return 1;
            }
        }
        for (i -= t->sizearray; i < sizenode(t); i++) {
            if (!ttisnil(gval(gnode(t, i)))) {
                setobj2s(key, gkey(gnode(t, i)));
                setobj2s(key + 1, gval(gnode(t, i)));
                return 1;
            }
        }
        return 0;
    }

    static void FUN_00242760(s32 nums[], s32 ntotal, s32* narray, s32* nhash) {
        s32 i;
        s32 a = nums[0];
        s32 na = a;
        s32 n = (na == 0) ? -1 : 0;
        for (i = 1; a < *narray && *narray >= twoto(i - 1); i++) {
            if (nums[i] > 0) {
                a += nums[i];
                if (a >= twoto(i - 1)) {
                    n = i;
                    na = a;
                }
            }
        }
        *nhash = ntotal - na;
        *narray = (n == -1) ? 0 : twoto(n);
    }

    static void FUN_00242808(const Table* t, s32* narray, s32* nhash) {
        s32 nums[MAXBITS + 1];
        s32 i, lg;
        s32 totaluse = 0;
        for (i = 0, lg = 0; lg <= MAXBITS; lg++) {
            s32 ttlg = twoto(lg);
            if (ttlg > t->sizearray) {
                ttlg = t->sizearray;
                if (i >= ttlg) break;
            }
            nums[lg] = 0;
            for (; i < ttlg; i++) {
                if (!ttisnil(&t->array[i])) {
                    nums[lg]++;
                    totaluse++;
                }
            }
        }
        for (; lg <= MAXBITS; lg++) nums[lg] = 0;
        *narray = totaluse;
        i = sizenode(t);
        while (i--) {
            Node* n = &t->node[i];
            if (!ttisnil(gval(n))) {
                s32 k = FUN_00242518(gkey(n));
                if (k >= 0) {
                    nums[luaO_log2(k - 1) + 1]++;
                    (*narray)++;
                }
                totaluse++;
            }
        }
        FUN_00242760(nums, totaluse, narray, nhash);
    }

    static void FUN_002429d0(lua_State* L, Table* t, s32 size) {
        s32 i;
        luaM_reallocvector(L, t->array, t->sizearray, size, TObject);
        for (i = t->sizearray; i < size; i++) {
            setnilvalue(&t->array[i]);
        }
        t->sizearray = size;
    }

    static void FUN_00242a50(lua_State* L, Table* t, s32 lsize) {
        s32 i;
        s32 size = twoto(lsize);
        if (lsize > MAXBITS) {
            luaG_runerror(L, D_004ADCD8);
        }
        if (lsize == 0) {
            t->node = G(L)->dummynode;
        } else {
            t->node = luaM_newvector(L, size, Node);
            for (i = 0; i < size; i++) {
                t->node[i].next = NULL;
                setnilvalue(gkey(gnode(t, i)));
                setnilvalue(gval(gnode(t, i)));
            }
        }
        t->lsizenode = (lu_byte)lsize;
        t->firstfree = gnode(t, size - 1);
    }

    static void FUN_00242b50(lua_State* L, Table* t, s32 nasize, s32 nhsize) {
        s32 i;
        s32 oldasize = t->sizearray;
        s32 oldhsize = t->lsizenode;
        Node* nold;
        Node temp[1];
        if (oldhsize) {
            nold = t->node;
        } else {
            temp[0] = t->node[0];
            nold = temp;
            setnilvalue(gkey(G(L)->dummynode));
            setnilvalue(gval(G(L)->dummynode));
        }
        if (nasize > oldasize) {
            FUN_002429d0(L, t, nasize);
        }
        FUN_00242a50(L, t, nhsize);
        if (nasize < oldasize) {
            t->sizearray = nasize;
            for (i = nasize; i < oldasize; i++) {
                if (!ttisnil(&t->array[i])) {
                    setobjt2t(FUN_002432c8(L, t, i + 1), &t->array[i]);
                }
            }
            luaM_reallocvector(L, t->array, oldasize, nasize, TObject);
        }
        for (i = twoto(oldhsize) - 1; i >= 0; i--) {
            Node* old = nold + i;
            if (!ttisnil(gval(old))) {
                setobjt2t(luaH_set(L, t, gkey(old)), gval(old));
            }
        }
        if (oldhsize) {
            luaM_freearray(L, nold, twoto(oldhsize), Node);
        }
    }

    static void FUN_00242d40(lua_State* L, Table* t) {
        s32 nasize, nhsize;
        FUN_00242808(t, &nasize, &nhsize);
        FUN_00242b50(L, t, nasize, luaO_log2(nhsize) + 1);
    }

    Table* FUN_00242da8(lua_State* L, s32 narray, s32 lnhash) {
        Table* t = luaM_new(L, Table);
        luaC_link(L, valtogco(t), LUA_TTABLE);
        t->metatable = hvalue(defaultmeta(L));
        t->flags = (lu_byte)~0;
        t->array = NULL;
        t->sizearray = 0;
        t->lsizenode = 0;
        t->node = NULL;
        FUN_002429d0(L, t, narray);
        FUN_00242a50(L, t, lnhash);
        return t;
    }

    void FUN_00242e58(lua_State* L, Table* t) {
        if (t->lsizenode) {
            luaM_freearray(L, t->node, sizenode(t), Node);
        }
        luaM_freearray(L, t->array, t->sizearray, TObject);
        luaM_freelem(L, t);
    }

    static TObject* FUN_00242ef0(lua_State* L, Table* t, const TObject* key) {
        TObject* val;
        Node* mp = FUN_00242420(t, key);
        if (!ttisnil(gval(mp))) {
            Node* othern = FUN_00242420(t, gkey(mp));
            Node* n = t->firstfree;
            if (othern != mp) {
                while (othern->next != mp) othern = othern->next;
                othern->next = n;
                *n = *mp;
                mp->next = NULL;
                setnilvalue(gval(mp));
            } else {
                n->next = mp->next;
                mp->next = n;
                mp = n;
            }
        }
        setobj2t(gkey(mp), key);
        for (;;) {
            if (ttisnil(gkey(t->firstfree))) {
                return gval(mp);
            } else if (t->firstfree == t->node) {
                break;
            } else {
                (t->firstfree)--;
            }
        }
        setbvalue(gval(mp), 0);
        FUN_00242d40(L, t);
        val = (TObject*)FUN_002431c0(t, key);
        setnilvalue(val);
        return val;
    }

    static const TObject* FUN_00243038(Table* t, const TObject* key) {
        if (ttisnil(key)) {
            return &D_004A7360;
        } else {
            Node* n = FUN_00242420(t, key);
            do {
                if (FUN_001a9b00(gkey(n), key)) return gval(n);
                else n = n->next;
            } while (n);
            return &D_004A7360;
        }
    }

    const TObject* FUN_002430c8(Table* t, s32 key) {
        if (1 <= key && key <= t->sizearray) {
            return &t->array[key - 1];
        } else {
            lua_Number nk = (lua_Number)key;
            Node* n = FUN_002423c8(t, nk);
            do {
                if (ttisnumber(gkey(n)) && nvalue(gkey(n)) == nk) {
                    return gval(n);
                } else {
                    n = n->next;
                }
            } while (n);
            return &D_004A7360;
        }
    }

    const TObject* FUN_00243158(Table* t, TString* key) {
        Node* n = hashstr(t, key);
        do {
            if (ttisstring(gkey(n)) && tsvalue(gkey(n)) == key) {
                return gval(n);
            } else {
                n = n->next;
            }
        } while (n);
        return &D_004A7360;
    }

    const TObject* FUN_002431c0(Table* t, const TObject* key) {
        switch (ttype(key)) {
            case LUA_TSTRING: return FUN_00243158(t, tsvalue(key));
            case LUA_TNUMBER: {
                s32 k;
                lua_number2int(k, nvalue(key));
                if ((lua_Number)k == nvalue(key)) {
                    return FUN_002430c8(t, k);
                }
            }
            default: return FUN_00243038(t, key);
        }
    }

    TObject* FUN_00243240(lua_State* L, Table* t, const TObject* key) {
        const TObject* p = FUN_002431c0(t, key);
        t->flags = 0;
        if (p != &D_004A7360) {
            return (TObject*)p;
        } else {
            if (ttisnil(key)) luaG_runerror(L, D_004ADCE8);
            else if (ttisnumber(key) && nvalue(key) != nvalue(key)) {
                luaG_runerror(L, D_004ADCE8 + 0x18);
            }
            return FUN_00242ef0(L, t, key);
        }
    }

    TObject* FUN_002432c8(lua_State* L, Table* t, s32 key) {
        const TObject* p = FUN_002430c8(t, key);
        if (p != &D_004A7360) {
            return (TObject*)p;
        } else {
            TObject k;
            setnvalue(&k, (lua_Number)key);
            return FUN_00242ef0(L, t, &k);
        }
    }
}
