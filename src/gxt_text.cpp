#include "common.h"

extern "C" {
    extern u32 D_004CD668;
    extern u32 D_004CD66C;
    extern s16 D_0048A4A8;
    extern s16 D_0048A4AA;
    extern s16 D_0048A4AC;
    extern s16 D_0048A4AE;

    void FUN_002bd1d8(void* p);
    void FUN_003fb580(s32 a, s32 b);
    void FUN_003fd978(s32 a, s32 b);
    void FUN_003fda10(s32 a, s32 b);
    void FUN_003fde50(void* dst, void* src);
    void FUN_00401980(s32 a, s32 b);
    f32 FUN_004080b8(void);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa1e8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa298);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa2d8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa310);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa3b8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa4b8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa558);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa598);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FA6D8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa798);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa808);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa868);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FA8D8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa8e0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fa960);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FAD80);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fad88);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fadb0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb130);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb1a8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb218);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FB288);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb290);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb340);

s32 FUN_003fb3d8(s32 p) { return p + 0x992; }

s32 FUN_003fb3e0(s32 p) { return p + 0xB90; }

s32 FUN_003fb3e8(s32 p) { return p + 0xD8E; }

s32 FUN_003fb3f0(s32 p) { return p + 0xF8C; }

s32 FUN_003fb3f8(s32 p) { return p + 0x118A; }

u8 FUN_003fb400(u32 p) { return *(u8*)(p + 0x991); }

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb408);

u32 FUN_003fb4a0(u32 p) { return *(u32*)(p + 0x3c); }

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb4a8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb510);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb580);

void FUN_003fb5f0(void) { FUN_003fb580(1, 0xFFFF); }

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb610);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb778);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb898);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fb8e8);

void FUN_003fba58(u32 a, u32 b) {
    D_004CD668 = a;
    D_004CD66C = b;
    D_0048A4A8 = -1;
    D_0048A4AA = -1;
    D_0048A4AC = -1;
    D_0048A4AE = -1;
}

s32 FUN_003fba90(f32 p1, f32 p2, f32 p3, f32 p4, f32 p5, f32 p6, f32 p7) {
    f32 r = (p5 - p1) * p4 - (p6 - p2) * p3;
    if (r < p7)
        return 0;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fbac0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fbec0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fbfc8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fc978);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fce88);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fcf80);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd028);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd528);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd650);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fd978);

void FUN_003fd9e0(void) { FUN_003fd978(1, 0xFFFF); }

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FDA00);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fda10);

void FUN_003fdb08(void) { FUN_003fda10(1, 0xFFFF); }

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fdb28);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fdd70);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fddc8);

void* FUN_003fde28(void* dst, void* src) {
    FUN_003fde50(dst, src);
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fde50);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fdf00);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe038);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe2f0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe378);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe4d8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe5c0);

u32 func_003FE678(u32 p, u32 key) {
    u32 ptr = *(u32*)(p + 0x14);
    return ((*(u32*)ptr ^ key) < 1);
}

u32 func_003FE690(void) { return 1; }

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe698);

s32 FUN_003fe6d8(u32 p) {
    return ((*(s32*)(p + 0x18) - *(s32*)(p + 0x14)) >> 2) +
           ((*(s32*)(p + 8) - *(s32*)(p + 4)) >> 2);
}

s32 FUN_003fe700(u32 p) {
    return (*(s32*)(p + 0x18) - *(s32*)(p + 0x14)) >> 2;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe718);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe7a8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe898);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fe928);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fed40);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003fede0);

void FUN_003fee20(u32 p, s32 a1, s32 flag, f32* out) {
    *out = (flag != 0) ? *(f32*)(p + 0x30) : *(f32*)(p + 0x2c);
}

f32 FUN_003fee40(u32 p) {
    f32 v = *(f32*)(p + 0x3c);
    f32 r = FUN_004080b8();
    f32 f = -v;
    return f + (v - f) * r;
}

f32 FUN_003fee78(u32 p) {
    f32 v = *(f32*)(p + 0x40);
    f32 r = FUN_004080b8();
    f32 f = -v;
    return f + (v - f) * r;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003feeb0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ff148);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ff348);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ff608);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FF9F8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffa00);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_003FFD38);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffd40);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffdb0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffee8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_003ffff8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400120);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400248);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400370);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400498);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400538);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004005c8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00400f38);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401058);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_004010E4);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004010e8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_0040120C);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401210);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_004012A4);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004012a8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", func_00401334);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401338);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401408);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401458);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004016a8);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401778);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401830);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004018e8);

extern "C" void func_00401940(void) {
}

extern "C" void func_00401948(void) {
}

extern "C" void func_00401950(void) {
}

extern "C" void func_00401958(void) {
}

void func_00401960(u32 a, u8* b) {
    if (*(u16*)(b + 0x77E) >= 0xB) {
        *(u16*)(b + 0x77E) = *(u16*)(b + 0x77E) - 0xA;
    } else {
        *(u16*)(b + 0x77E) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401980);

void FUN_004019b0(void) { FUN_00401980(1, 0xFFFF); }

void* FUN_004019d0(void* p) {
    u32* w = (u32*)p;
    w[3] = 0;
    w[4] = 0;
    w[2] = 0;
    w[0] = 0;
    w[1] = 0;
    return p;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_004019f0);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401a78);

INCLUDE_ASM("asm/nonmatchings/gxt_text", FUN_00401ad8);
}
