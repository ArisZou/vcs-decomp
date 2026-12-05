#include "common.h"

extern "C" {
    extern u8 D_004CDA08;
    extern u8 D_00514A90[];

    void FUN_0010e2b8(void*, u8);
    void FUN_0010e2c0(void*, u8);
    void FUN_0010e2c8(void*, u8);
    void FUN_0010e2d0(void*, u8);
    void FUN_002a5ea0(u32, u32);
    void FUN_002a5f78(void*);
    void FUN_002a90c8(u32, u32);
    u64 FUN_002a92c0(u64, void*);
    void FUN_002bd1a8(void*);
}

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002994e8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_00299610);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_00299998);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029a8f0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029be08);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029c280);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029dab0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029f960);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_0029faf0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a1de0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2868);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2e30);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a2ed0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a39b0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a40e0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4538);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4740);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4b50);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4d38);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4d90);

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A4EC4);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a4ec8);

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A5588);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5590);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5620);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5b40);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5ea0);

extern "C" void FUN_002a5f50(void) {
    FUN_002a5ea0(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A5F70);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a5f78);

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A6328);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6330);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6458);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6538);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a65f8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a66d0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6740);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a67e8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6838);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a68c0);

extern "C" void FUN_002a69a8(u8* param_1, s32 param_2, u8 param_3) {
    if (param_1[0] != '\0' && param_2 >= 0 && param_2 < 0xfa &&
        param_1[param_2 * 0x38 + 0x2a98] != '\0') {
        param_1[param_2 * 0x38 + 0x2a99] = param_3;
    }
}

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a69e0);

extern "C" void FUN_002a6c10(void*, u8 param_2) {
    FUN_0010e2b8(&D_004CDA08, param_2);
}

extern "C" void FUN_002a6c38(void*, u8 param_2) {
    FUN_0010e2c0(&D_004CDA08, param_2);
}

extern "C" void FUN_002a6c60(void*, u8 param_2) {
    FUN_0010e2c8(&D_004CDA08, param_2);
}

extern "C" void FUN_002a6c88(void*, u8 param_2) {
    FUN_0010e2d0(&D_004CDA08, param_2);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6cb0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6e18);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a6ed0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7120);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a71c0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a72c8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7370);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7410);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7560);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a75d8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7658);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a78b0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7998);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a7cc8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8218);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a84c0);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8e70);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8ec8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8f90);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a8fd8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9030);

extern "C" void FUN_002a90c8(u32 param_1, u32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        FUN_002a5f78(D_00514A90);
    }
}

extern "C" void FUN_002a90f8(void) {
    FUN_002a90c8(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9118);

extern "C" void FUN_002a9180(void* param_1, u32 param_2) {
    if (param_2 & 1) {
        FUN_002bd1a8(param_1);
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a91a8);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9228);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a9268);

INCLUDE_ASM("asm/nonmatchings/game_init", FUN_002a92c0);

extern "C" u64 FUN_002a9538(u64 param_1, u8* param_2) {
    if (*(s32*)(param_2 + 0x18) != 0) {
        return FUN_002a92c0(param_1, param_2);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game_init", func_002A9560);
