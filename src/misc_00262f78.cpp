#include "common.h"

extern "C" {
    extern f32 D_00487484;
    extern u8 D_005102C0[];
    extern u8 D_004AEC70[];
    extern u8 D_004AF470[];

    void* FUN_004109a0(void);
    s32 FUN_00410ab0(void);
    void FUN_00263100(void*);
    void FUN_00263220(void*);
    void FUN_00265768(void*, u32);
    void FUN_00263680(void*, u32, void*, s32);
    void FUN_00265918(s32, s32);
    void FUN_002bd178(s32);
    void FUN_0030c984(f32);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00262f78);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00262fe8);

void FUN_00263038(void* self) {
    if (FUN_004109a0() != 0) {
        FUN_00263100(self);
    }
}

void FUN_00263070(void* self) {
    if (FUN_004109a0() != 0) {
        FUN_00263100(self);
    }
}

void FUN_002630a8(void* self) {
    if (FUN_004109a0() != 0) {
        FUN_00263220(self);
    }
}

s32 FUN_002630e0(void) {
    return FUN_00410ab0() != 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263100);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263220);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263618);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263680);

void FUN_00263798(void* a, void* b, s32 c) {
    FUN_00263680(a, 0xf, b, c);
}

__asm__(".balign 8\n");

#ifdef NON_MATCHING
void FUN_002637c0(u8* p) {
    *(u8**)(p + 0x58) = D_004AEC70;
    *(s32*)(p + 0x64) = 5;
    *(s32*)(p + 0x60) = 9;
    *(u8**)(p + 0x5c) = D_004AF470;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002637c0);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002637f0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00263948);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_002651D4);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265208);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_00265278);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_002653A0);

void FUN_002653e0(f32 value) {
    D_00487484 = value;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002653f0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002654a0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265768);

void FUN_00265858(void) {
    FUN_00265768(D_005102C0, 2);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265880);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_002658D8);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265918);

void FUN_00265ad0(void) {
    FUN_00265918(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_00265AF0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265b70);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265bb0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265c28);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265ca0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265d48);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265df0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00265f20);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266080);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002660e0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266188);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002661f8);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266268);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002662d8);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266350);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002663b0);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266458);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266588);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", func_00266600);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266608);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266738);

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002667b0);

void FUN_00266838(u64 a, u64 b, u64 c, u64 d, u8* p) {
    *(u64*)(p + 0x30) = ((d & 0xff) << 24) | ((c & 0xff) << 16) | ((b & 0xff) << 8) | (a & 0xff);
}

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_00266868);

void FUN_002668d0(s32 x) {
    FUN_002bd178(x << 4);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00262f78", FUN_002668f0);

void FUN_00266b48(f32 x) {
    FUN_0030c984(x * 16.0f);
}

}
