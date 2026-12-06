#include "common.h"

extern "C" {
    extern u32 D_004907C8;

    void FUN_003a30c0();
    void FUN_003a3738();
    void FUN_003a4208();

    void FUN_002b5d60(s32, s32);

void FUN_002b5d60(s32, s32) {
}

void FUN_002b5d68(void) {
    FUN_002b5d60(1, 0xFFFF);
}

void* FUN_002b5d88(void* param_1) {
    FUN_003a30c0();
    *(u32*)((u8*)param_1 + 4) = (u32)&D_004907C8;
    return param_1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5dc0);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5e40);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5e90);

void FUN_002b5f30(void* param_1) {
    FUN_003a3738();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5f50);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5f80);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b60c0);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6148);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b62d0);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6360);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6398);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6450);

void FUN_002b6490(void* param_1) {
    FUN_003a4208();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b64b0);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b64f0);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6518);

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6538);

}
