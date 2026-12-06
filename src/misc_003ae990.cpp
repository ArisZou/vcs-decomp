#include "common.h"
#include "CRunningScript.h"

static inline f32 AbsF(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
    extern s32 D_0048741C;
    extern s32 D_004CD3D4;
    extern s32 D_0050DEF8[];
    extern u8 D_0050C970[];

    void* FUN_00255168(CRunningScript* script, u32* pIp, s16 type);
    void FUN_00254b90(CRunningScript* script, u32* pIp, s16 count, s32* params);
    void* FUN_00255950(u32 ip);
    void FUN_00256180(void* script);
    void FUN_00253f98(void* self, void* param2, s32 param3);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003ae990);

u16 FUN_003aea40(u16* p) {
    u16 len = 0;
    while (*p != 0) {
        p++;
        len++;
    }
    return len;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aea70);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aeb18);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aebf8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aee80);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003AF018);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af028);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003AF158);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af160);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af240);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af3d0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af468);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af4a0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af508);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af608);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af768);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af980);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003af9b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003afbe0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003AFD70);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003afd78);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003aff20);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003B0128);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0130);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b02b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b03d0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b05b0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0700);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b08b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0990);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0c80);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b0fe8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1070);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b10c8);

int func_003B1170(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1178);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b11d8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1248);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b12c0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1338);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b13b0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1428);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b14a0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1518);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b15a0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1620);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b16f0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b17b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1898);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1978);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1a48);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1ad0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1b58);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1bc0);

s64 FUN_003b1c28(CRunningScript* script) {
    s32* p = (s32*)FUN_00255168(script, &script->m_nIp, 0);
    *p = (*p < 0) ? -*p : *p;
    return 0;
}

s64 FUN_003b1c60(CRunningScript* script) {
    f32* p = (f32*)FUN_00255168(script, &script->m_nIp, 0);
    *p = AbsF(*p);
    return 0;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1c98);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1d00);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1d68);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1dc0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1e30);

s64 FUN_003b1eb0(CRunningScript* script) {
    FUN_00256180(script);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1ed0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1f58);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b1fe0);

s64 FUN_003b2048(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    CRunningScript* s = (CRunningScript*)FUN_00255950(D_0050DEF8[0]);
    s->m_bIsMissionScript = 1;
    return 0;
}

s64 FUN_003b2090(CRunningScript* script) {
    if (script->m_bIsMissionScript) {
        FUN_00253f98(D_0050C970, script, 0);
    }
    return 0;
}

s64 FUN_003b20c8(CRunningScript* script) {
    s32* p = (s32*)FUN_00255168(script, &script->m_nIp, 0);
    s32 diff = (s32)p - D_0048741C;
    D_004CD3D4 = diff;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2100);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2168);

int func_003B2200(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2208);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2358);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b24b0);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2538);

int func_003B26A0(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b26a8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b26d8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b2748);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", FUN_003b27b8);

INCLUDE_ASM("asm/nonmatchings/misc_003ae990", func_003B2848);

}
