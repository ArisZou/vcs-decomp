#include "common.h"

extern "C" {

void FUN_002bd178(u32 size);
u32 FUN_0030c984(float value);
void FUN_0040c370(long param_1, long param_2);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408380);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_004083b0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408830);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408840);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_004089c0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_004089d8);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_004089e8);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408A00);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408a08);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408A68);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408a70);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408aa0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408c30);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408ca0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408de0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408e28);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408e70);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408eb8);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408ee8);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408F08);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408f10);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", func_00408F18);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408f20);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408f30);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00408f90);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00409038);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00409090);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_00409208);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a028);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a2b8);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a358);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a418);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040a9e0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040ada0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040b348);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c340);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c370);

void FUN_0040c3b0(void) {
    FUN_0040c370(1, 0xffff);
}

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c3d0);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c400);

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c430);

void FUN_0040c498(int param_1) {
    FUN_002bd178(param_1 << 4);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040c4b8);

void FUN_0040cc70(float param_1) {
    FUN_0030c984(param_1 * 16.0f);
}

float FUN_0040cc98(float param_1) {
    u32 bits = *(u32*)&param_1;
    if (param_1 < 1.0f) {
        return 0.0f;
    }
    bits = bits & ~(0x7fffff >> ((bits >> 23) + 1));
    return *(float*)&bits;
}

INCLUDE_ASM("asm/nonmatchings/misc_00408380", FUN_0040cce8);

void FUN_0040cdc0(float* a, float* b, float* out) {
    out[0] = b[2] / a[2];
    out[1] = b[0] - (a[0] * b[2]) / a[2];
}

}
