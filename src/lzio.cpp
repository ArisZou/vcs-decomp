#include "lua_core.h"

extern "C" {
    void* luaM_realloc_(lua_State* L, void* block, lu_mem oldsize, lu_mem size) __asm__("FUN_003906e0");
    void* MemCpy(void* dst, const void* src, u32 n) __asm__("FUN_0045ce10");

    s32 FUN_00387278(ZIO* z) {
        u32 size;
        const char* buff = z->reader(NULL, z->data, &size);
        if (buff == NULL || size == 0) return EOZ;
        z->n = size - 1;
        z->p = buff;
        return char2int(*(z->p++));
    }

    s32 FUN_003872e0(ZIO* z) {
        if (z->n == 0) {
            s32 c = FUN_00387278(z);
            if (c == EOZ) return c;
            z->n++;
            z->p--;
        }
        return char2int(*z->p);
    }

    void FUN_00387348(ZIO* z, lua_Chunkreader reader, void* data, const char* name) {
        z->reader = reader;
        z->data = data;
        z->name = name;
        z->n = 0;
        z->p = NULL;
    }

    u32 FUN_00387360(ZIO* z, void* b, u32 n) {
        while (n) {
            u32 m;
            if (z->n == 0) {
                if (FUN_00387278(z) == EOZ)
                    return n;
                else {
                    ++z->n;
                    --z->p;
                }
            }
            m = (n <= z->n) ? n : z->n;
            MemCpy(b, z->p, m);
            z->n -= m;
            z->p += m;
            b = (char*)b + m;
            n -= m;
        }
        return 0;
    }

    char* FUN_00387430(lua_State* L, Mbuffer* buff, u32 n) {
        if (n > buff->buffsize) {
            if (n < LUA_MINBUFFER) n = LUA_MINBUFFER;
            luaM_reallocvector(L, buff->buffer, buff->buffsize, n, char);
            buff->buffsize = n;
        }
        return buff->buffer;
    }
}
