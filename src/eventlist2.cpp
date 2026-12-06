#include "common.h"

extern "C" {
    extern u8 D_00490630[];
    extern u8 D_004B0600[];

    void FUN_00471070(void*, void*, void*);
    void FUN_0046fcf0(void*, u32);
    void FUN_002bd1a8(void*, ...);

    u8* FUN_00279ab8(u8*);
    void FUN_00279b20(u8*, u32);
}

extern "C" u8* FUN_00279ab8(u8* param_1) {
    u8 tmp[16];
    *(void**)(param_1 + 0x28) = D_00490630;
    FUN_00471070(param_1, D_004B0600, tmp);
    *(u32*)(param_1 + 0x24) = 1;
    *(f32*)(param_1 + 0x20) = 1.0f;
    *(u32*)(param_1 + 0x10) = 0;
    *(u32*)(param_1 + 0x14) = 0;
    *(u32*)(param_1 + 0x18) = 0;
    *(u32*)(param_1 + 0x1C) = 0;
    return param_1;
}

extern "C" void FUN_00279b20(u8* param_1, u32 param_2) {
    *(void**)(param_1 + 0x28) = D_00490630;
    u32 begin = *(u32*)(param_1 + 0);
    u32 cap = *(u32*)(param_1 + 0xC);
    u32 size = cap - begin;
    if (begin != 0) {
        if (size >= 0x101) {
            FUN_002bd1a8((void*)begin, size);
        } else {
            FUN_0046fcf0((void*)begin, size);
        }
    }
    if (param_2 & 1) {
        FUN_002bd1a8((void*)param_1);
    }
}

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_00279ba0);

INCLUDE_ASM("asm/nonmatchings/eventlist2", func_0027A1A4);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027a1a8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027a2a8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b008);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b5d8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b958);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027bca8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027bff8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027c308);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027c418);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027cfb8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027d488);
