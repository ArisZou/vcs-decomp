#include "common.h"

extern "C" {
    extern u8 D_004CDA08[];
    extern u8 D_004CD2A8;
    extern u32 D_0048FCB0;

    void FUN_00188890(u32, u32);
    u32 FUN_0018cb18(void);
    void FUN_0018cb40(u32);
    void FUN_0018cb60(u32);
    void FUN_0018cc58(u32, u32);

    void FUN_0010e6b8(void*);
    void FUN_0010e648(void*);
    u32 FUN_0010e8d0(void*);
    void FUN_00473e30(void);
}

extern "C" {

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001879d0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188890);

void FUN_00188910(void) {
    FUN_00188890(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_00188930);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188940);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188a20);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188cc0);

void FUN_00188ed0(u8* param_1) {
    u32 lVar1;
    if (*param_1 != 0) {
        lVar1 = FUN_0018cb18();
        if (lVar1 == 0) {
            *param_1 = 0;
        } else {
            FUN_0018cb40(0);
            *param_1 = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188f18);

void FUN_00188f80(u8* param_1, s32 param_2, u32 param_3) {
    *(u32*)(param_2 * 0xc + param_1 + 0x1c) = param_3;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00188f98);

u32 FUN_00189078(u8* param_1, u8 param_2) {
    if (FUN_0018cb18()) {
        if (param_1[0x576] == param_2) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001890c0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00189150);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00189198);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001891a0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_00189308);

void FUN_00189310(u8* param_1, s32 param_2) {
    *(s32*)(param_1 + 0x568) = param_2;
    param_1[0x564] = 1;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_00189320);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00189328);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001893e8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_001896a0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_00189ad0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a240);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a248);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a4b8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a538);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018a8c0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018aad8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b350);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b358);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b450);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b4b8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b530);

void FUN_0018b610(u8* param_1) {
    if ((param_1[0x577] == 0) || (param_1[0x578] == 0)) {
        param_1[0x575] = 0x71;
    }
}

void FUN_0018b638(u8* param_1, u8 param_2) {
    if (((param_1[0] != 0) && (param_1[2] == 0)) && (param_1[9] == 0)) {
        param_1[8] = param_2;
    }
}

void FUN_0018b668(u8* param_1) {
    u32 uVar2;
    s32* piVar1;
    u8* base;
    uVar2 = 0;
    base = param_1 + 0x20;
    do {
        piVar1 = (s32*)(uVar2 * 0xc + base);
        uVar2 = uVar2 + 1 & 0xff;
        *piVar1 = *piVar1 + 1;
    } while (uVar2 < 0x35);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b6a8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b738);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b820);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018b8d8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018ba10);

u32 FUN_0018bab8(u8* param_1, u8* param_2) {
    u32 v;
    v = *(s16*)(param_2 + 0x56);
    if (v == 0xFFFFFC57u) {
        return D_004CD2A8 != 0;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018bae0);

void FUN_0018bb30(void) {
}

u8* FUN_0018bb38(u8* param_1) {
    return param_1 + 0x588;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_0018BB40);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018bb50);

u32 FUN_0018bb98(u8* param_1, s32 param_2, s32 param_3) {
    if (D_0048FCB0 == 0) {
        FUN_00473e30();
    }
    return param_2 == param_3;
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018bbe0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c3d0);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c430);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c5b8);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018c760);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018ca28);

u32 FUN_0018cb18(void) {
    return FUN_0010e8d0(D_004CDA08) != 0;
}

void FUN_0018cb40(u32 param_1) {
    FUN_0010e6b8(D_004CDA08);
}

void FUN_0018cb60(u32 param_1) {
    FUN_0010e6b8(D_004CDA08);
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018cb80);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018cbe8);

void FUN_0018cc28(void) {
    FUN_0010e648(D_004CDA08);
}

void FUN_0018cc48(void) {
}

INCLUDE_ASM("asm/nonmatchings/frontend_audio", func_0018CC50);

INCLUDE_ASM("asm/nonmatchings/frontend_audio", FUN_0018cc58);

void FUN_0018ccb8(void) {
    FUN_0018cc58(1, 0xffff);
}
}
