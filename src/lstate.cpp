#include "lua_core.h"

#define BASIC_STACK_SIZE (2 * LUA_MINSTACK)
#define BASIC_CI_SIZE 8
#define resethookcount(L) ((L)->hookcount = (L)->basehookcount)
#define luaM_malloc(L, t) luaM_realloc_(L, NULL, 0, (t))
#define luaM_free(L, b, s) luaM_realloc_(L, (b), (s), 0)

extern "C" {
    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    void luaC_link(lua_State* L, GCObject* o, lu_byte tt) __asm__("FUN_0043ebf0");
    void FUN_003a6a00(lua_State* L, StkId level);

    lua_State* FUN_00262ce8(lua_State* L) {
        lu_byte* block = (lu_byte*)luaM_malloc(L, sizeof(lua_State));
        return (lua_State*)block;
    }

    void FUN_00262d10(lua_State* L, lua_State* L1) {
        luaM_free(L, (lu_byte*)L1, sizeof(lua_State));
    }

    void FUN_00262d30(lua_State* L1, lua_State* L) {
        L1->stack = luaM_newvector(L, BASIC_STACK_SIZE + EXTRA_STACK, TObject);
        L1->stacksize = BASIC_STACK_SIZE + EXTRA_STACK;
        L1->top = L1->stack;
        L1->stack_last = L1->stack + (L1->stacksize - EXTRA_STACK) - 1;
        L1->base_ci = luaM_newvector(L, BASIC_CI_SIZE, CallInfo);
        L1->ci = L1->base_ci;
        L1->ci->state = CI_C;
        setnilvalue(L1->top++);
        L1->base = L1->ci->base = L1->top;
        L1->ci->top = L1->top + LUA_MINSTACK;
        L1->size_ci = BASIC_CI_SIZE;
        L1->end_ci = L1->base_ci + L1->size_ci;
    }

    void FUN_00262df0(lua_State* L, lua_State* L1) {
        luaM_freearray(L, L1->base_ci, L1->size_ci, CallInfo);
        luaM_freearray(L, L1->stack, L1->stacksize, TObject);
    }

    INCLUDE_ASM("asm/nonmatchings/lstate", func_00262E50);

    void FUN_00262e58(lua_State* L) {
        L->stack = NULL;
        L->stacksize = 0;
        L->errorJmp = NULL;
        L->hook = NULL;
        L->hookmask = L->hookinit = 0;
        L->basehookcount = 0;
        L->allowhook = 1;
        resethookcount(L);
        L->openupval = NULL;
        L->size_ci = 0;
        L->nCcalls = 0;
        L->base_ci = L->ci = NULL;
        L->errfunc = 0;
        setnilvalue(gt(L));
    }

    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lstate", func_00262EA0);

    lua_State* FUN_00262ea8(lua_State* L) {
        lua_State* L1 = FUN_00262ce8(L);
        luaC_link(L, valtogco(L1), LUA_TTHREAD);
        FUN_00262e58(L1);
        L1->l_G = L->l_G;
        FUN_00262d30(L1, L);
        setobj2n(gt(L1), gt(L));
        return L1;
    }

    void FUN_00262f18(lua_State* L, lua_State* L1) {
        FUN_003a6a00(L1, L1->stack);
        FUN_00262df0(L, L1);
        FUN_00262d10(L, L1);
    }

    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lstate", func_00262F68);
}
