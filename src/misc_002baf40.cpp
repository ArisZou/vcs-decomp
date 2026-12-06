#include "common.h"

extern "C" {
    extern u8 D_0051D6A0[];
    extern u32 D_0051D7CC;
    extern u32 D_00488018;
    extern u8 D_74DF54[];
    extern u8 D_1FE0000[];

    void FUN_002bb5b8(u32, u32);
    void FUN_002bb740(void*);
    void* FUN_002bb6a0(void*);
    void FUN_002bb6f8(void*, u32);
    void FUN_002bb768(void*, void*, u32, u32);
    void* FUN_002bc730(void*, s32);
    void FUN_002bc9f8(void*, void*);
    void* FUN_002bc890(void*, u32, u32);
    void FUN_0045cfb8(void*, s32, s32);
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002baf40);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002baf78);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bafd0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb178);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb390);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb5b8);

extern "C" void FUN_002bb638(void) {
    FUN_002bb5b8(1, 0xFFFF);
}

extern "C" void* FUN_002bb658(void) {
    if (D_0051D7CC == 0) {
        FUN_002bb6a0(&D_0051D6A0);
        D_0051D7CC = 1;
    }
    return &D_0051D6A0;
}

extern "C" void* FUN_002bb6a0(void* self) {
    FUN_002bb740(self);
    if (D_00488018 == 0) {
        D_00488018 = 1;
        FUN_002bb6f8(D_74DF54, D_1FE0000 - D_74DF54);
    }
    return self;
}

extern "C" void FUN_002bb6f8(void* start, u32 size) {
    FUN_002bb768(FUN_002bb658(), start, size, 0x80000);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb740);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb768);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb8d8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb8f0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb950);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb9b8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bba48);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbad0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbb00);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbb30);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbba0);

extern "C" void FUN_002bbc98(void) {
}

extern "C" void FUN_002bbca0(void) {
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbca8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbd90);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbe48);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbf98);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc048);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc1a8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BC1C0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc1c8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc220);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BC260);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc268);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BC4F0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc558);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc638);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc6a0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc730);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc7e8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc890);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc918);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc9f8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bca70);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcc50);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcc70);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcd50);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcf88);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcfc0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bd038);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bd0c8);

extern "C" void* FUN_002bd148(s32 size) {
    return FUN_002bc730(FUN_002bb658(), size);
}

extern "C" void* FUN_002bd178(s32 size) {
    return FUN_002bc730(FUN_002bb658(), size);
}

extern "C" void FUN_002bd1a8(void* ptr) {
    FUN_002bc9f8(FUN_002bb658(), ptr);
}

extern "C" void FUN_002bd1d8(void* ptr) {
    FUN_002bc9f8(FUN_002bb658(), ptr);
}

extern "C" void* FUN_002bd208(s32 size) {
    return FUN_002bc730(FUN_002bb658(), size);
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BD238);

extern "C" void* FUN_002bd240(u32 a, u32 b) {
    return FUN_002bc890(FUN_002bb658(), b, a);
}

extern "C" void* FUN_002bd280(s32 num, s32 size) {
    s32 total = num * size;
    void* p = FUN_002bd208(total);
    if (p) {
        FUN_0045cfb8(p, 0, total);
    }
    return p;
}

extern "C" void FUN_002bd2d0(void* unused, s32 size) {
    FUN_002bd208(size);
}

extern "C" void FUN_002bd2f0(void* unused, s32 a, s32 b) {
    FUN_002bd280(a, b);
}

extern "C" void FUN_002bd310(void* ptr) {
    FUN_002bc9f8(FUN_002bb658(), ptr);
}
