#include "common.h"

extern "C" {
void FUN_00364318(void);
void FUN_00365758(s32, s32);
void FUN_00365b50(s32, s32);
void FUN_003663b0(s32, s32);
void FUN_003e4260(void);
void FUN_003e5a80(void);
void FUN_003e5ad0(void);
void FUN_002289f0(void);
void FUN_00228a30(void);
extern s32 D_006F3CA8[];
extern s32 D_00488838[];
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00360e98);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003614c8);

extern "C" {
void FUN_00361770(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00361778);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361860);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361968);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361a28);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361a50);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361a98);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361b40);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361bc0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361d30);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361de8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00361e50);

extern "C" {
void func_003621F0(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003621f8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003638d8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00363f90);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364318);

extern "C" {
void FUN_00364360(void) {
    FUN_00364318();
}
}
__asm__("nop\n");

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364380);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364450);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003644d8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364660);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364700);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003647e0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364958);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364a78);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364b30);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00364e28);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365068);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365560);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365758);

extern "C" {
void FUN_003657c0(void) {
    FUN_00365758(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_003657E0);

extern "C" {
void FUN_00365800(s32 type, s32 will) {
    if ((u32)(type - 7) < 9)
        D_00488838[type - 7] = will;
}
}

extern "C" {
s32 FUN_00365828(s32 type) {
    if ((u32)(type - 7) >= 9)
        return 0;
    return D_00488838[type - 7];
}
}
__asm__("nop\n");

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365858);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365890);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365898);

extern "C" {
void FUN_003659a8(s16 i, s32 v) {
    D_006F3CA8[i * 7] = v;
}
}
__asm__("nop\n");

extern "C" {
void FUN_003659d0(s16 i, s32 a, s32 b) {
    s32* g = D_006F3CA8 + i * 7;
    g[1] = a;
    g[2] = b;
}
}

extern "C" {
void FUN_003659f8(s16 i, s32 a, s32 b) {
    s32* g = D_006F3CA8 + i * 7;
    g[4] = a;
    g[5] = b;
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365a20);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365a60);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365A98);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365aa0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365b18);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365B48);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365b50);

extern "C" {
void FUN_00365bb0(void) {
    FUN_00365b50(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365bd0);

extern "C" {
void FUN_00365be8(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365bf0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365c20);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365c68);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365cb0);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365CD8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365d20);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365d70);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365de8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365e28);

extern "C" {
u32 FUN_00365e68(void) {
    FUN_003e4260();
    return 0;
}
}

extern "C" {
u32 FUN_00365e88(void) {
    FUN_003e5a80();
    return 0;
}
}

extern "C" {
u32 FUN_00365ea8(void) {
    FUN_003e5ad0();
    return 0;
}
}

extern "C" {
u32 FUN_00365ec8(void) {
    FUN_002289f0();
    return 0;
}
}

extern "C" {
u32 FUN_00365ee8(void) {
    FUN_00228a30();
    return 0;
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365f08);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00365f40);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00365FA8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366008);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366058);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_003660B0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003660b8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366178);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366240);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00366320);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366328);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003663b0);

extern "C" {
void FUN_00366400(void) {
    FUN_003663b0(1, 0xFFFF);
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", func_00366420);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366428);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366480);

INCLUDE_ASM("asm/nonmatchings/renderer2", func_003664F8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366678);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366748);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003667b0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366820);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366878);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366908);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003669e0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366ab0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366b08);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366bd0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366c30);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366ca0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366ce8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366d40);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366d88);

extern "C" {
u32 func_00366DC8(void) {
    return 0;
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366dd0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366e20);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366ee8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366f30);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366f78);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00366fc0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00367030);

extern "C" {
u32 func_00367098(void) {
    return 0;
}
}

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003670a0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003670e8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00367130);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003671a0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003671f8);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00367288);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003672d0);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_00367340);

INCLUDE_ASM("asm/nonmatchings/renderer2", FUN_003673f8);
