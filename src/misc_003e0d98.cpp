#include "common.h"

extern "C" {
    extern u8 D_007114F0[];
    extern s32 D_0048A0E0;
    extern s32 D_00486B08;

    void FUN_003e0d98(void);
    void FUN_003e1098(int*);
    s32 FUN_00447dd8(s32);
}

struct Unk003e0d98Entry {
    u32 m_a[4];
    u32 m_b[4];
};

#define UNK003E0D98_TABLE ((Unk003e0d98Entry*)D_007114F0)

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e0d98);

extern "C" {

void FUN_003e0f48(u32 index, u32 value) {
    u32* data = (u32*)&UNK003E0D98_TABLE[index];
    for (s32 i = 7; i >= 0; i--) {
        data[i] = value;
    }
}

void FUN_003e0f80(u32 index, u32 first, u32 second) {
    for (s32 i = 3; i >= 0; i--) {
        UNK003E0D98_TABLE[index].m_a[i] = first;
    }
    for (s32 i = 4; i < 8; i++) {
        ((u32*)&UNK003E0D98_TABLE[index])[i] = second;
    }
}

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e0fe8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1008);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1028);

void* FUN_003e1048(void* self, u32 second, u32 first, u32 third) {
    u32* p = (u32*)self;
    p[0] = first;
    p[1] = second;
    p[2] = third;
    if (D_0048A0E0 == 0) {
        FUN_003e0d98();
    }
    FUN_003e1098((int*)self);
    return self;
}

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1098);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1158);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e11f8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e12a0);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1358);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E15B8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e15e0);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1798);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1870);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e1e88);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e20a0);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2530);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e26d8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E2778);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2780);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2890);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e29f8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E2CB8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2ce8);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e2f98);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e3318);

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", FUN_003e3518);

void FUN_003e3570(s32 value) {
    while (FUN_00447dd8(0) == value) {
    }
    *(u32*)(D_00486B08 + 0x6730A8) = 0;
    *(u32*)(D_00486B08 + 0x800) = 1;
    *(u32*)(D_00486B08 + 0x804) = 0;
}

void FUN_003e35d8(void) {
    *(u32*)(D_00486B08 + 0x800) = 0;
    *(u32*)(D_00486B08 + 0x6730A8) = 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003e0d98", func_003E35F8);

}
