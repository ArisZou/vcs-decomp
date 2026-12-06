#include "common.h"
#include "CRunningScript.h"

extern "C" {
    extern s32 D_0050DEF8[];
    extern u8 D_004B80E8[];
    extern u8 D_004B80F8[];
    extern u8 D_006EDEC0[];
    extern u8 D_006F44D0[];
    extern s32 D_006F4A40[];
    extern u32 D_0048A624;
    extern u32 D_0048A660;

    void* FUN_0019a088(void*, s32, void*);
    void FUN_0019a058(void*, void*);
    u16* FUN_0010a980(void*, s32);
    s32 FUN_0010a520(void*, s32);
    s32 FUN_00109be8(void*, s32);
    f32 FUN_00109b90(void*, s32);
    void FUN_0021a2d8(void*, void*, s32, s32);
    void FUN_0017c438(f32, f32, f32, s32);
    void FUN_0017c4e0(void);
    void FUN_00254b90(u8*, u32*, s16, s32*);
    void FUN_00254f70(u8*, u32*, s16);
    void FUN_00359450(void*, s32);
    void FUN_002285a8(void*, s32);
    void FUN_00359a00(void*, s32);

    u8* FUN_00332648(u8*, u32);
    void FUN_00332ab0(u8*);
    void FUN_00332ae0(u8*, u32);
    u8* FUN_00332b38(u8*, s32);
    u8* FUN_00333020(u8*, s32);
}

extern "C" {

u8* FUN_00332648(u8* p, u32) {
    return p;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332650);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332768);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_003327c0);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_003327f0);

u8* FUN_00332828(u8* p, u8 a) {
    p[0x60] = a;
    *(u32*)(p + 4) = 0;
    return p;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00332838);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332840);

void FUN_003328c0(u8* p) {
    *(u32*)(p + 4) = 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_003328c8);

void FUN_00332ab0(u8* p) {
    s32 i = 0x13;
    u32* q = (u32*)(p + 0x54);
    do {
        *q = 0;
        i--;
        q--;
    } while (i >= 0);
    *(u32*)(p + 0x58) = 0;
    *(u32*)(p + 0x5c) = 0;
}

void FUN_00332ae0(u8* script, u32 val) {
    u16* p = FUN_0010a980(script, 2);
    *p = val;
    FUN_0019a058(script, D_004B80E8);
    FUN_0010a520(script, -2);
}

u8* FUN_00332b38(u8* script, s32 id) {
    return (u8*)FUN_0019a088(script, id, D_004B80E8);
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332b58);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332e08);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332e68);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00332f28);

s32 FUN_00332f60(u8* script) {
    f32 v[3];
    FUN_0021a2d8(v, script, 1, 1);
    FUN_0017c438(v[0], v[1], v[2], 1);
    return 0;
}

s32 FUN_00332fa0(void) {
    FUN_0017c4e0();
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00332FC0);

void FUN_00332fc8(u8* script, u32 val) {
    u16* p = FUN_0010a980(script, 2);
    *p = val;
    FUN_0019a058(script, D_004B80F8);
    FUN_0010a520(script, -2);
}

u8* FUN_00333020(u8* script, s32 id) {
    return (u8*)FUN_0019a088(script, id, D_004B80F8);
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333040);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333188);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_003331E8);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_003331f0);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333710);

s32 FUN_00333ce8(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 6, D_0050DEF8);
    return 0;
}

s32 FUN_00333d18(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    return 0;
}

s32 FUN_00333d48(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    return 0;
}

s32 func_00333D78(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333d80);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", FUN_00333dd0);

s32 func_00333E40(void) {
    return 0;
}

s32 func_00333E48(void) {
    return 0;
}

s32 func_00333E50(void) {
    return 0;
}

s32 func_00333E58(void) {
    return 0;
}

s32 func_00333E60(void) {
    return 0;
}

s32 func_00333E68(void) {
    return 0;
}

s32 FUN_00333e70(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00333EA0);

INCLUDE_ASM("asm/nonmatchings/misc_00332648", func_00333F10);

s32 FUN_00333fa0(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    D_0048A624 = (D_0050DEF8[0] != 0);
    return 0;
}

s32 func_00333FE8(void) {
    return 0;
}

s32 FUN_00333ff0(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 10, D_0050DEF8);
    return 0;
}

s32 FUN_00334020(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 6, D_0050DEF8);
    return 0;
}

s32 FUN_00334050(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    return 0;
}

s32 FUN_00334080(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    return 0;
}

s32 FUN_003340b0(u8* script) {
    FUN_00254b90(script, (u32*)(script + 0x10), 1, D_0050DEF8);
    return 0;
}

s32 func_003340E0(void) {
    D_0048A660 = 1;
    return 0;
}

} // extern "C"
