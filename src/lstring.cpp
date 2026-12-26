#include "lua_core.h"

#define gcotots(o) ((TString*)(o))
#define gco_next(o) (((GCheader*)(o))->next)
#define getstr(ts) ((const char*)((ts) + 1))
#define sizestring(l) ((lu_mem)(l) + (sizeof(TString) + 1))
#define sizeudata(l) ((lu_mem)(l) + sizeof(Udata))
#define luaM_malloc(L, t) luaM_realloc_(L, NULL, 0, (t))
#define MAX_INT (0x7FFFFFFF - 2)

extern "C" {
    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    void* MemCpy(void* dst, const void* src, u32 n) __asm__("FUN_0045ce10");
    s32 MemCmp(const void* s1, const void* s2, u32 n) __asm__("FUN_0045cd7c");

    void FUN_002bf1f8(lua_State* L, s32 newsize) {
        GCObject** newhash = luaM_newvector(L, newsize, GCObject*);
        stringtable* tb = &G(L)->strt;
        s32 i;
        for (i = 0; i < newsize; i++) newhash[i] = NULL;
        for (i = 0; i < tb->size; i++) {
            GCObject* p = tb->hash[i];
            while (p) {
                GCObject* next = gco_next(p);
                lu_hash h = gcotots(p)->hash;
                s32 h1 = lmod(h, newsize);
                gco_next(p) = newhash[h1];
                newhash[h1] = p;
                p = next;
            }
        }
        luaM_freearray(L, tb->hash, tb->size, TString*);
        tb->size = newsize;
        tb->hash = newhash;
    }

    static TString* FUN_002bf300(lua_State* L, const char* str, u32 l, lu_hash h) {
        TString* ts = (TString*)luaM_malloc(L, sizestring(l));
        stringtable* tb;
        ts->len = l;
        ts->hash = h;
        ts->marked = 0;
        ts->tt = LUA_TSTRING;
        ts->reserved = 0;
        MemCpy(ts + 1, str, l * sizeof(char));
        ((char*)(ts + 1))[l] = '\0';
        tb = &G(L)->strt;
        h = lmod(h, tb->size);
        ts->next = tb->hash[h];
        tb->hash[h] = valtogco(ts);
        tb->nuse++;
        if (tb->nuse > (ls_nstr)tb->size && tb->size <= MAX_INT / 2) {
            FUN_002bf1f8(L, tb->size * 2);
        }
        return ts;
    }

    TString* FUN_002bf408(lua_State* L, const char* str, u32 l) {
        GCObject* o;
        lu_hash h = (lu_hash)l;
        u32 step = (l >> 5) + 1;
        u32 l1;
        for (l1 = l; l1 >= step; l1 -= step) {
            h = h ^ ((h << 5) + (h >> 2) + (u8)(str[l1 - 1]));
        }
        for (o = G(L)->strt.hash[lmod(h, G(L)->strt.size)];
             o != NULL;
             o = gco_next(o)) {
            TString* ts = gcotots(o);
            if (ts->len == l && (MemCmp(str, getstr(ts), l) == 0)) {
                return ts;
            }
        }
        return FUN_002bf300(L, str, l, h);
    }

    Udata* FUN_002bf508(lua_State* L, u32 s) {
        Udata* u;
        u = (Udata*)luaM_malloc(L, sizeudata(s));
        u->marked = (1 << 1);
        u->tt = LUA_TUSERDATA;
        u->len = s;
        u->metatable = hvalue(defaultmeta(L));
        u->next = G(L)->rootudata;
        G(L)->rootudata = valtogco(u);
        return u;
    }
}
