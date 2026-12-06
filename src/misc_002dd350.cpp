#include "common.h"

extern "C" {

extern const char D_004B35F8[];
extern const char D_004B3608[];
extern const char D_004B3620[];
extern s32 D_006EE030;
extern u8* D_006EDF34;

void* FUN_0019a088(void*, s32, const char*);
void FUN_00199ca0(void*, s32, const char*);
void FUN_00109f28(void*, const char*);
void FUN_0010a190(void*, s32);
void FUN_00109e80(f32, void*);
void FUN_0010a620(void*, s32, s32);
f32 FUN_00109b90(void*, s32);
s32 FUN_00109970(void*, s32);
void FUN_0010a148(void*, s32);
void FUN_0019a318(void*, s32);
s32 FUN_00109770(void*);
void FUN_0042bcb8(void);
void FUN_0022fe88(s32);
void* FUN_0024a430(void);
void FUN_0023adb8(void*);
void FUN_0023adb0(void*);
void FUN_0023a320(void*, s32);
void FUN_002dfc10(s32, s32);
u32 FUN_0024a2d0(void);
void FUN_0042baa8(void*, s32);
void FUN_002dd6d8(void*, u64);
s32 FUN_002dd7d0(s32);

s32 FUN_002dd350(void* param_1, s32 param_2) {
    return FUN_0019a088(param_1, param_2, D_004B35F8) != 0;
}

s32 FUN_002dd378(void* param_1, s32 param_2) {
    u8* r = (u8*)FUN_0019a088(param_1, param_2, D_004B35F8);
    return r ? *(s32*)r : -1;
}

void FUN_002dd3a8(void* param_1, s32 param_2) {
    if (FUN_002dd378(param_1, param_2) < 0) {
        FUN_00199ca0(param_1, param_2, D_004B3608);
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd3f8);

s32 FUN_002dd4c0(void* param_1) {
    FUN_00109f28(param_1, D_004B3620);
    FUN_0010a190(param_1, -10001);
    s32 r = FUN_002dd378(param_1, 1);
    FUN_00109e80((f32)r, param_1);
    FUN_0010a620(param_1, 1, 1);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd530);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd578);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd5c0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd608);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd650);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd6d8);

void FUN_002dd7b0(void* param_1) {
    FUN_002dd6d8(param_1, 0);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd7d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd850);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd8d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd8f0);

void FUN_002dd910(void) {
    FUN_0042bcb8();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd930);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dd9e8);

s32 FUN_002ddaa0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddae0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddb30);

s32 FUN_002ddb90(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddbd0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddc10);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddc88);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddce8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddd48);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dddd0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dde40);

s32 FUN_002ddea8(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    FUN_00109f28(param_1, 0);
    return 1;
}

s32 FUN_002ddef0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    FUN_00109e80(0, param_1);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddf38);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ddfb0);

s32 FUN_002de098(void* param_1) {
    FUN_002dd3a8(param_1, 1);
    FUN_0010a148(param_1, 0);
    return 1;
}

s32 FUN_002de0d0(void* param_1) {
    FUN_0019a318(param_1, 1);
    FUN_0019a318(param_1, 2);
    if (FUN_00109770(param_1) > 2) {
        FUN_0019a318(param_1, 3);
    }
    return 0;
}

s32 FUN_002de128(void* param_1) {
    FUN_0010a148(param_1, D_006EE030);
    return 0;
}

s32 FUN_002de150(void* param_1) {
    u8* a = (u8*)FUN_0024a430();
    s32 v = *(s32*)(a + 0x8c4);
    if (v == 0x3b || v == 0x3d) {
        FUN_0010a148(param_1, 1);
    } else {
        FUN_0010a148(param_1, 0);
    }
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de1b0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
s32 FUN_002de200(void* param_1) {
    u32 v = *(u16*)(D_006EDF34 + 0x3c);
    FUN_00109e80((f32)v, param_1);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de200);
#endif

s32 FUN_002de260(void) {
    FUN_0022fe88(0);
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de280);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de2e8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de350);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de3a0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de3e8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de4b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de570);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de638);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de6d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de738);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de7d0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de868);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de900);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002de998);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dea00);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dea68);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dead0);

s32 FUN_002deb18(void* param_1) {
    FUN_002dd378(param_1, 1);
    FUN_0023adb8(FUN_0024a430());
    return 0;
}

s32 FUN_002deb48(void* param_1) {
    FUN_002dd378(param_1, 1);
    FUN_0023adb0(FUN_0024a430());
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002deb78);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002debb0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002debf8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dec58);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002decd8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002ded18);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dedb0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dee20);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002deea8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002def58);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002defe0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df440);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df5f0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df640);

s32 FUN_002df730(void* param_1) {
    FUN_0010a148(param_1, FUN_002dd7d0(0));
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df768);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df7e8);

s32 FUN_002df818(void) {
    u8* a = (u8*)FUN_0024a430();
    *(u8*)(a + 0x154) |= 8;
    return 0;
}

s32 FUN_002df848(void) {
    u8* a = (u8*)FUN_0024a430();
    *(u8*)(a + 0x154) &= 0xf7;
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df878);

s32 FUN_002df8c0(void* param_1) {
    if (FUN_002dd350(param_1, 1)) {
        FUN_002dd378(param_1, 1);
    }
    FUN_00109e80(0, param_1);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002df908);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfa00);

s32 FUN_002dfae0(void) {
    FUN_0023a320(FUN_0024a430(), 0);
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfb10);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfb58);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfba0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfc10);

void FUN_002dfc78(void) {
    FUN_002dfc10(1, 0xffff);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfc98);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfd90);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfdd8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfe10);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dfec8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dff28);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002dffb8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", func_002E0000);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0010);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e01b0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0270);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0420);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0638);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e07d8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0860);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e08c0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0928);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0988);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e09b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e09d8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", func_002E0A70);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0a78);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0b30);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0c10);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0d70);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0ea8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0f28);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e0fc8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e1098);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e10b8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e10d8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e10f8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", FUN_002e1118);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002dd350", func_002E1138);

}
