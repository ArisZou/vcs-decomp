#include "common.h"

typedef char* va_list;
#define va_start(ap, last) ((ap) = (va_list)__builtin_next_arg(last) - ((8 - __builtin_args_info(0)) * 8))
#define va_end(ap) ((void)0)

extern "C" {
    extern u8 D_00710CF0[];

    void FUN_004603a8(void* buf, const char* fmt, va_list ap);
    void FUN_0045f180(const char* msg);

    void FUN_003aba38(const char* format, ...) {
        va_list ap;
        va_start(ap, format);
        FUN_004603a8(D_00710CF0, format, ap);
        va_end(ap);
        FUN_0045f180((const char*)D_00710CF0);
    }
}

INCLUDE_ASM("asm/nonmatchings/misc_003aba38", func_003ABAA0);

INCLUDE_ASM("asm/nonmatchings/misc_003aba38", func_003ABAB0);

INCLUDE_ASM("asm/nonmatchings/misc_003aba38", func_003ABAB8);
