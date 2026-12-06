#include "common.h"
#include "CRunningScript.h"

extern "C" {
    extern void* D_0048F548;
    extern u8 D_006F2760;
    extern u8 D_006F2768;
    extern CScriptCommandDef D_0072A590;
    extern const char D_004B7F20[];
    extern const char D_004B7F30[];

    void FUN_00471a48(void);
    void FUN_00117e28(void*, u32, u32);
    void FUN_00117e38(void*, u32, u32);
    void FUN_00331660(s32, s32);
}

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f528);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f568);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f5a0);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f6a0);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f738);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032fd78);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330188);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330848);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330898);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330938);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330a38);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330b18);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330b58);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330bb8);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", func_00330D7C);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330d80);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330ee8);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330f88);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_003310b0);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00331160);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_003313c8);

extern "C" void FUN_00331590(CScriptCommandParam* p) {
    u32 d = p->m_nParam0;
    u32 e = p->m_nParam1;
    if (D_0048F548 == 0)
        FUN_00471a48();
    FUN_00117e28(D_0048F548, d, e);
}

extern "C" void FUN_003315f8(CScriptCommandParam* p) {
    u32 d = p->m_nParam0;
    u32 e = p->m_nParam1;
    if (D_0048F548 == 0)
        FUN_00471a48();
    FUN_00117e38(D_0048F548, d, e);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-allocation diff only)
extern "C" void FUN_00331660(s32 a, s32 b) {
    if (b != 0xFFFF)
        return;
    if (a == 0)
        return;
    D_006F2760 = 0x2C;
    D_006F2768 = 0x2D;
    D_0072A590.m_pNameA = D_004B7F20;
    D_0072A590.m_pNameB = D_004B7F30;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00331660);
#endif

extern "C" void FUN_003316b0(void) {
    FUN_00331660(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", func_003316D0);

extern "C" s32 FUN_00332168(s32 type) {
    s32 result = 0;
    switch (type) {
    case 0:
        result = 4;
        break;
    case 1:
        result = 4;
        break;
    case 2:
        result = 2;
        break;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", func_003321B8);
