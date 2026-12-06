#include "common.h"

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e1f8);

extern "C" void FUN_0038e350(void) {
}

extern "C" void FUN_0038e358(int p, u8 a, u16 b) {
    *(u8*)(p + 3) = a;
    *(u16*)(p + 8) = b;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e368);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e668);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e778);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", func_0038E924);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e928);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038e9f8);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f5c0);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f6d8);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f738);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f808);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f958);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038f9b0);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038faf0);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_0038fea0);

extern "C" void func_00390270(void) {
}

extern "C" void FUN_00390278(int p) {
    (*(void (**)(int))(*(int*)(p + 0x84) + 0x3c))(p);
}
__asm__(".balign 8\n");

extern "C" void func_003902A0(void) {
}

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_003902a8);

INCLUDE_ASM("asm/nonmatchings/misc_0038e1f8", FUN_00390328);

extern "C" s32 func_003905D8(void) {
    return 1;
}

extern "C" void func_003905E0(u8* p) {
    p[1] = 1;
}
__asm__(".balign 8\n");
