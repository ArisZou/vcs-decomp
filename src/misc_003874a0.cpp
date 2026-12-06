#include "common.h"

extern "C" {
    extern u8 D_004B9330[];
    extern u8 D_004B9440[];
    extern u8 D_004B9450[];

    void FUN_002e0d70(void*, const char*);
    void FUN_002bd1d8(void*);
    void FUN_002bd1a8(void*);
    void FUN_003879c8(void*, void*);
    void FUN_003874a0(void*, void*);
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003874a0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003874f8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003877f8);

extern "C" void FUN_00387868(void* self, u32 flags) {
    if (*(void**)self != 0) {
        FUN_002bd1d8(*(void**)self);
    }
    if (flags & 1) {
        FUN_002bd1a8(self);
    }
}

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003878b8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387930);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003879c8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387a20);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387a88);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387AB8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387ad0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387B48);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387b50);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387bc8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387C30);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387c38);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387CAC);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387cb0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387d08);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387D68);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387dc8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387e40);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00387E80);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387eb0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00387fd8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388140);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388210);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388288);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388308);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_003883A0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003883a8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388420);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388428);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_003885E8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003885f0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388680);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003886d8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388738);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388780);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388868);

extern "C" void FUN_003888f0(void* a0, void* a1) {
    FUN_003879c8(a0, a1);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388910);

extern "C" void FUN_00388978(void* a0, void* a1) {
    FUN_003874a0((char*)a0 + 0x20, a1);
}

extern "C" void FUN_00388998(void* a0, void* a1) {
    FUN_003879c8(a0, a1);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_003889b8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388A40);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388b68);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388bc0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388c58);

extern "C" void FUN_00388cc8(void* a0, void* a1) {
    FUN_003879c8(a0, a1);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388ce8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388d50);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388dc0);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388e58);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388ed8);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", FUN_00388f48);

INCLUDE_ASM("asm/nonmatchings/misc_003874a0", func_00388FD0);
