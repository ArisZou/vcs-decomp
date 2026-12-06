#include "common.h"

extern "C" {
    extern u32 D_004CD104;
    extern s32 D_0048A638;
    extern u32 D_0070F320[];

    void FUN_003bb3d8(void* ped, s32 time);
    s32 FUN_003bb4a0(void* ped, s32 state);
    s32 FUN_003c1168(void* ped, s32 arg1, s32 arg2);
    void FUN_003c11b0(void);
}

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bad28);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003baf50);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb0b8);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb198);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb280);

void FUN_003bb3d8(void* ped, s32 time) {
    if (time != 0) {
        if (*(u32*)((u8*)ped + 0x6DC) < D_004CD104) {
            *(u32*)((u8*)ped + 0x6DC) = D_004CD104 + time;
            return;
        }
    } else {
        *(u32*)((u8*)ped + 0x6DC) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb408);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb450);

s32 FUN_003bb4a0(void* ped, s32 state) {
    if (state == 0x10 || state == 0x1D || state == 0x12 || state == 0x11 || state == 0x26) {
        return 1;
    }
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb4e0);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb670);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bbd68);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc028);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc148);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc6c8);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc778);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc8f8);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc9a8);

s32 FUN_003c1168(void* ped, s32 arg1, s32 arg2) {
    s16 a = (s16)arg1;
    s16 b = (s16)arg2;
    if (D_0048A638 != 0) {
        return 0;
    }
    if (*(s16*)((u8*)ped + 0x474) == a && *(s16*)((u8*)ped + 0x47A) == b) {
        return 1;
    }
    return 0;
}

void FUN_003c11b0(void) {
    u32* p = D_0070F320;
    u32 type = 0x13;
    s32 i = 99;
    do {
        p[3] = 0;
        i--;
        p[0] = type;
        p[2] = 0;
        p[1] = 0;
        p += 0x10;
    } while (i >= 0);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c11e8);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c1348);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c20f8);
