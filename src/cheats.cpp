#include "common.h"

extern "C" {
    extern u64 D_00514510[];
    extern s32 D_00514750[];
    extern s32 D_00481910;
    extern s32 D_00514500;
    extern s32 D_00514504;
    extern s32 D_00514508;
    extern u8 D_00487A40;
    extern u8 D_00487A41;

    void FUN_004277b8(void);
    void FUN_00427820(void);
    void FUN_00428470(void);
    u8* FUN_002852a8(s32);
    void FUN_00281d90(s32);

    void FUN_0027f1b0(void);
    void FUN_0027f1e8(u8*);
    u8 FUN_0027f320(void);
    void FUN_0027ff60(u8*);
    void FUN_0027ffb8(s32, s32);
    void FUN_0027fff8(void);
    void FUN_00280138(u8*, s32);
    void FUN_002801b8(void);
    void FUN_002801d8(void);
    void FUN_00280450(u8*);
    s32 FUN_00280478(void);
    s32 FUN_002804b0(u8*, s32);
    void FUN_002805d0(u8*);
    void FUN_00282150(void);
    void FUN_00282170(void);
}

INCLUDE_ASM("asm/nonmatchings/cheats", func_0027F150);

void FUN_0027f1b0(void) {
    u16 i = 0;
    do {
        D_00514510[(u32)i * 2] = 0;
        i++;
    } while (i < 0x24);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void FUN_0027f1e8(u8* p) {
    u8* q = p + 0x6e0c;
    q[0xf2] = 0;
    q[0xf0] = 0;
    q[0xf1] = 0;
    for (u16 i = 0; i < 10; i++) {
        *(s32*)(p + i * 0x30 + 0x6f00) = 0;
    }
    D_00487A40 = 0;
    for (u16 i = 0; i < 0x14; i++) {
        D_00514750[i] = *(s32*)(p + 0x7908);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f1e8);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f260);

u8 FUN_0027f320(void) {
    return D_00487A41;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f330);

INCLUDE_ASM("asm/nonmatchings/cheats", func_0027F3D0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027f990);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027fae8);

#ifdef NON_MATCHING
void FUN_0027ff60(u8* p) {
    u16 i = 0;
    do {
        u8* q = p + (u32)i * 0x30;
        i++;
        if (*(s32*)(q + 0x6f00) != 0) {
            u16 v = *(u16*)(q + 0x6f20) + 1;
            *(u16*)(q + 0x6f20) = v;
            if (v > 900) {
                *(s32*)(q + 0x6f00) = 0;
            }
        }
    } while (i < 10);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027ff60);
#endif

#ifdef NON_MATCHING
void FUN_0027ffb8(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        s32 v = D_00481910 + 0x1752;
        D_00514508 = v;
        D_00514500 = v;
        D_00514504 = v;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_0027ffb8);
#endif

void FUN_0027fff8(void) {
    FUN_0027ffb8(1, 0xffff);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/cheats", func_00280018);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280028);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002800c0);

#ifdef NON_MATCHING
void FUN_00280138(u8* p, s32 v) {
    *(s32*)(p + 0x50) = v;
    *(s32*)(p + 0x34) = 0;
    *(s32*)(p + 0x1c) = 0;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x20) = 0;
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x2c) = 0;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0xac) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280138);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280160);

void FUN_002801b8(void) {
    FUN_004277b8();
}
__asm__(".balign 8\n");

void FUN_002801d8(void) {
    FUN_00427820();
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002801f8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280308);

void FUN_00280450(u8* p) {
    if (*(s32*)(p + 0x34) != 0) {
        FUN_00428470();
    }
}
__asm__(".balign 8\n");

s32 FUN_00280478(void) {
    u8* pad = FUN_002852a8(0);
    bool b = false;
    if (*(s16*)(pad + 0x2a) != 0) {
        b = *(s16*)(pad + 0x5a) == 0;
    }
    return b;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 FUN_002804b0(u8* p, s32 i) {
    return *(s32*)(*(s32*)(p + 0xbc) + i * 4 + 0x1ef0);
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002804b0);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002804c8);

INCLUDE_ASM("asm/nonmatchings/cheats", func_002805C8);

#ifdef NON_MATCHING
void FUN_002805d0(u8* p) {
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x8) = -1;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0x1c) = 0;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0xc) = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002805d0);
#endif

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002805f0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002809a8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280b08);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280c80);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280e68);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00280f98);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281100);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281180);

INCLUDE_ASM("asm/nonmatchings/cheats", func_00281200);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281208);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281288);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281300);

INCLUDE_ASM("asm/nonmatchings/cheats", func_00281350);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281358);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002813f0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281680);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002818f0);

INCLUDE_ASM("asm/nonmatchings/cheats", func_00281B60);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281b70);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281c20);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00281d90);

INCLUDE_ASM("asm/nonmatchings/cheats", func_00282148);

void FUN_00282150(void) {
    FUN_00281d90(0xf6);
}
__asm__(".balign 8\n");

void FUN_00282170(void) {
    FUN_00281d90(0xf1);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282190);

INCLUDE_ASM("asm/nonmatchings/cheats", func_002822B0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002822b8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002823d0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002824b0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282560);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282628);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002826f8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002827c8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282888);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282958);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282a10);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282ab8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282b60);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282c08);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282cb0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282d58);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282e08);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282eb8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00282f68);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283018);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002830c8);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283178);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283248);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002832f0);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283398);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283448);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_00283608);

INCLUDE_ASM("asm/nonmatchings/cheats", FUN_002836b0);
