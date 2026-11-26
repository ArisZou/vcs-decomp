#include "lua_core.h"

#define MINSIZEARRAY 4
#define MAX_SIZET ((lu_mem)(~(u32)0 - 2))

extern "C" {
    extern const char D_004B97F8[];
    void* FUN_001789b0(void* block, s32 osize, s32 size);
    void FUN_001789f8(void* block, s32 osize);
    void FUN_002dd2e8(lua_State* L, const char* fmt, ...);
    void FUN_003341c0(lua_State* L, s32 errcode);

    void* FUN_003906e0(lua_State* L, void* block, lu_mem oldsize, lu_mem size);

    void* FUN_003905f0(lua_State* L, void* block, s32* size, s32 size_elems,
                       s32 limit, const char* errormsg) {
        void* newblock;
        s32 newsize = (*size) * 2;
        if (newsize < MINSIZEARRAY) {
            newsize = MINSIZEARRAY;
        } else if (*size >= limit / 2) {
            if (*size < limit - MINSIZEARRAY) {
                newsize = limit;
            } else {
                FUN_002dd2e8(L, errormsg);
            }
        }
        newblock = FUN_003906e0(L, block,
                                (lu_mem)*size * (lu_mem)size_elems,
                                (lu_mem)newsize * (lu_mem)size_elems);
        *size = newsize;
        return newblock;
    }

    void* FUN_003906e0(lua_State* L, void* block, lu_mem oldsize, lu_mem size) {
        if (size == 0) {
            if (block != NULL) {
                FUN_001789f8(block, (s32)oldsize);
                block = NULL;
            } else {
                return NULL;
            }
        } else if (size >= MAX_SIZET) {
            FUN_002dd2e8(L, D_004B97F8);
        } else {
            block = FUN_001789b0(block, (s32)oldsize, (s32)size);
            if (block == NULL) {
                if (L) {
                    FUN_003341c0(L, LUA_ERRMEM);
                } else {
                    return NULL;
                }
            }
        }
        if (L) {
            G(L)->nblocks -= oldsize;
            G(L)->nblocks += size;
        }
        return block;
    }
}
