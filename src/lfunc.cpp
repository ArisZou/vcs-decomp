#include "lua_func.h"

extern "C" {

void FUN_003a6858(void) {
}

void FUN_003a6860(void) {
}

s32 FUN_003a6868(void) {
    return 0;
}

CClosure* FUN_003a6870(lua_State* L, s32 nelems) {
    CClosure* c = (CClosure*)luaM_realloc_(L, NULL, 0, nelems * 8 + 0x10);
    FUN_0043ebf0(L, c, 6);
    c->isC = 1;
    c->nupvalues = nelems;
    return c;
}

LClosure* FUN_003a68e0(lua_State* L, s32 nelems, TObject* e) {
    LClosure* c = (LClosure*)luaM_realloc_(L, NULL, 0, nelems * 4 + 0x18);
    FUN_0043ebf0(L, c, 6);
    c->isC = 0;
    c->g = *e;
    c->nupvalues = nelems;
    return c;
}

UpVal* FUN_003a6968(lua_State* L, TObject* level) {
    UpVal** pp = &L->openupval;
    UpVal* p;
    UpVal* uv;
    while ((p = *pp) != NULL && p->v >= level) {
        if (p->v == level) {
            return p;
        }
        pp = (UpVal**)&p->next;
    }
    uv = (UpVal*)luaM_realloc_(L, NULL, 0, 0x14);
    uv->tt = 10;
    uv->marked = 1;
    uv->v = level;
    uv->next = (GCObject*)*pp;
    *pp = uv;
    return uv;
}

void FUN_003a6a00(lua_State* L, TObject* level) {
    UpVal* uv;
    while ((uv = L->openupval) != NULL && uv->v >= level) {
        TObject* v = uv->v;
        TObject* val = &uv->value;
        val->tt = v->tt;
        val->value = v->value;
        uv->v = val;
        L->openupval = (UpVal*)uv->next;
        FUN_0043ebf0(L, uv, 10);
    }
}

Proto* FUN_003a6a80(lua_State* L) {
    Proto* f = (Proto*)luaM_realloc_(L, NULL, 0, 0x48);
    FUN_0043ebf0(L, f, 9);
    f->k = NULL;
    f->sizek = 0;
    f->p = NULL;
    f->sizep = 0;
    f->code = NULL;
    f->sizecode = 0;
    f->sizelineinfo = 0;
    f->sizeupvalues = 0;
    f->nups = 0;
    f->upvalues = NULL;
    f->numparams = 0;
    f->is_vararg = 0;
    f->maxstacksize = 0;
    f->lineinfo = NULL;
    f->sizelocvars = 0;
    f->locvars = NULL;
    f->lineDefined = 0;
    f->source = NULL;
    return f;
}

void FUN_003a6b18(lua_State* L, Proto* f) {
    luaM_realloc_(L, f->code, (s64)f->sizecode * sizeof(u64), 0);
    luaM_realloc_(L, f->p, (s64)f->sizep * sizeof(Proto*), 0);
    luaM_realloc_(L, f->k, (s64)f->sizek * sizeof(TObject), 0);
    luaM_realloc_(L, f->lineinfo, (s64)f->sizelineinfo * sizeof(s32), 0);
    luaM_realloc_(L, f->locvars, (s64)f->sizelocvars * sizeof(LocVar), 0);
    luaM_realloc_(L, f->upvalues, (s64)f->sizeupvalues * sizeof(void*), 0);
    luaM_realloc_(L, f, 0x48, 0);
}

void FUN_003a6c00(lua_State* L, CClosure* c) {
    s32 size;
    if (c->isC) {
        size = c->nupvalues * 8 + 0x10;
    } else {
        size = c->nupvalues * 4 + 0x18;
    }
    luaM_realloc_(L, c, size, 0);
}

const char* FUN_003a6c40(const Proto* f, s32 local_number, s32 pc) {
    s32 i;
    for (i = 0; i < f->sizelocvars && f->locvars[i].startpc <= pc; i++) {
        if (pc < f->locvars[i].endpc) {
            local_number--;
            if (local_number == 0) {
                return (const char*)f->locvars[i].varname + 0x10;
            }
        }
    }
    return NULL;
}

}
