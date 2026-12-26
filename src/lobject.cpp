#include "lua_core.h"

#define incr_top(L) \
    { if ((char*)(L)->stack_last - (char*)(L)->top <= (s32)sizeof(TObject)) luaD_growstack(L, 1); (L)->top++; }

typedef char* va_list;
typedef f32 l_uacNumber;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last) - ((7 - __builtin_args_info(0)) * 8))
#define va_arg(ap, type) (*(type*)(((ap) += 8) - 8))
#define va_end(ap) ((void)0)

extern "C" {
    extern const u8 D_004A7368[];
    extern const char D_004A7468[];
    extern const char D_004A7470[];
    extern const char D_004A7478[];
    extern const char D_004A7480[];
    extern const char D_004A7488[];
    extern const char D_004A7498[];
    extern const u8 gCharTypeTable[] __asm__("D_004CB271");

    TString* luaS_newlstr(lua_State* L, const char* str, u32 l) __asm__("FUN_002bf408");
    void luaD_growstack(lua_State* L, s32 n) __asm__("FUN_00334488");
    void FUN_001b2f28(lua_State* L, s32 total, s32 last);
    f64 FUN_00461860(const char* s, char** endptr);
    u32 StrLen(const char* s) __asm__("FUN_0045d680");
    char* strchr(const char* s, s32 c) __asm__("FUN_0045d27c");
    char* strncpy(char* dst, const char* src) __asm__("FUN_0045db48");
    char* strcat(char* dst, const char* src) __asm__("FUN_0045d14c");
    u32 FUN_00461ba0(const char* s, const char* reject);
    char* strncat(char* dst, const char* src, u32 n) __asm__("FUN_0045d7c8");
    void* memcpy(void* dst, const void* src, u32 n);

    s32 FUN_001a9a20(u32 x) {
        s32 m = 0;
        while (x >= (1 << 3)) {
            x = (x + 1) >> 1;
            m++;
        }
        return (m << 3) | (s32)x;
    }

    s32 FUN_001a9a58(u32 x) {
        if (x >= 0x00010000) {
            if (x >= 0x01000000) return D_004A7368[((x >> 24) & 0xff) - 1] + 24;
            else return D_004A7368[((x >> 16) & 0xff) - 1] + 16;
        } else {
            if (x >= 0x00000100) return D_004A7368[((x >> 8) & 0xff) - 1] + 8;
            else if (x) return D_004A7368[(x & 0xff) - 1];
            return -1;
        }
    }

    s32 FUN_001a9b00(const TObject* t1, const TObject* t2) {
        if (ttype(t1) != ttype(t2)) return 0;
        else switch (ttype(t1)) {
            case LUA_TNIL:
                return 1;
            case LUA_TNUMBER:
                return nvalue(t1) == nvalue(t2);
            case LUA_TBOOLEAN:
                return bvalue(t1) == bvalue(t2);
            case LUA_TLIGHTUSERDATA:
                return pvalue(t1) == pvalue(t2);
            default:
                return gcvalue(t1) == gcvalue(t2);
        }
    }

    s32 FUN_001a9ba8(const char* s, lua_Number* result) {
        char* endptr;
        lua_Number res = (lua_Number)FUN_00461860(s, &endptr);
        if (endptr == s) return 0;
        while (gCharTypeTable[(u8)(*endptr)] & 8) endptr++;
        if (*endptr != '\0') return 0;
        *result = res;
        return 1;
    }

    static void FUN_001a9c58(lua_State* L, const char* str) {
        setsvalue2s(L->top, luaS_newlstr(L, str, StrLen(str)));
        incr_top(L);
    }

    const char* FUN_001a9ce0(lua_State* L, const char* fmt, va_list argp) {
        s32 n = 1;
        FUN_001a9c58(L, D_004A7468);
        for (;;) {
            const char* e = strchr(fmt, '%');
            if (e == NULL) break;
            setsvalue2s(L->top, luaS_newlstr(L, fmt, (u32)(e - fmt)));
            incr_top(L);
            switch (*(e + 1)) {
                case 's':
                    FUN_001a9c58(L, va_arg(argp, char*));
                    break;
                case 'c': {
                    char buff[2];
                    buff[0] = (char)va_arg(argp, s32);
                    buff[1] = '\0';
                    FUN_001a9c58(L, buff);
                    break;
                }
                case 'd':
                    setnvalue(L->top, (lua_Number)va_arg(argp, s32));
                    incr_top(L);
                    break;
                case 'f':
                    setnvalue(L->top, (lua_Number)va_arg(argp, l_uacNumber));
                    incr_top(L);
                    break;
                case '%':
                    FUN_001a9c58(L, D_004A7470);
                    break;
                default:
                    break;
            }
            n += 2;
            fmt = e + 2;
        }
        FUN_001a9c58(L, fmt);
        FUN_001b2f28(L, n + 1, (s32)(L->top - L->base) - 1);
        L->top -= n;
        return (const char*)(((TString*)(L->top - 1)->value.gc) + 1);
    }

    const char* FUN_001a9ef0(lua_State* L, const char* fmt, ...) {
        const char* msg;
        va_list argp;
        va_start(argp, fmt);
        msg = FUN_001a9ce0(L, fmt, argp);
        va_end(argp);
        return msg;
    }

    void FUN_001a9f38(char* out, const char* source, s32 bufflen) {
        if (*source == '=') {
            strncpy(out, source + 1);
            out[bufflen - 1] = '\0';
        } else if (*source == '@') {
            s32 l;
            source++;
            bufflen -= 8;
            l = (s32)StrLen(source);
            *out = D_004A7468[0];
            if (l > bufflen) {
                source += (l - bufflen);
                strcat(out, D_004A7478);
            }
            strcat(out, source);
        } else {
            s32 len = (s32)FUN_00461ba0(source, D_004A7480);
            bufflen -= 17;
            if (len > bufflen) len = bufflen;
            memcpy(out, D_004A7488, 10);
            if (source[len] != '\0') {
                strncat(out, source, len);
                strcat(out, D_004A7478);
            } else {
                strcat(out, source);
            }
            strcat(out, D_004A7498);
        }
    }

    __asm__(".balign 8\n");
    INCLUDE_ASM("asm/nonmatchings/lobject", func_001AA080);
}
