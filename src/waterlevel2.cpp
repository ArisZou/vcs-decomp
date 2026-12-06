#include "common.h"

extern "C" {
    extern u8* D_00488E88;
    extern s32 D_00488EA0;
    extern u8 D_006F4030[];
    extern u8 D_006F4078[];
    extern u8 D_006F40D0[];
    extern u8 D_006F4118[];
    extern volatile s32 D_006F4268;

    void FUN_0047c140(void*);
    void FUN_0047c1f8(void*);
    void FUN_0036efa8(void*);
    void FUN_0036f188(s32, s32);
    void FUN_00371780(s32, s32);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c4f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c558);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c5b8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c650);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c698);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c748);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c7f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c8a8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036c958);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036caf0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cc28);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cc98);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036cdf0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ce98);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d008);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d140);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d2f0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d428);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d480);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d4f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d548);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d5e8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d640);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d698);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d838);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036d9d0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036da30);

extern "C" void FUN_0036da78(u8* self, u32 flags) {
    *(u16*)(self + 0x2A) |= flags;
}

extern "C" void FUN_0036da88(u8* self, u32 flags) {
    *(u16*)(self + 0x2A) &= ~flags;
}

extern "C" s16 FUN_0036daa0(u8* self) {
    return *(s16*)(self + 0x2A);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036daa8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DB70);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036db80);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DBF0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036dbf8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DC78);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036dcc8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036de58);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036DF88);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e100);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e1f8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036e2e8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E418);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E580);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E5C8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E6C8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E7B8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036E8F0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EA40);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EA90);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EAD8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EB28);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036eb70);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ebd8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ebf8);

extern "C" s32 FUN_0036ed38(u8* rwObj) {
    return *(s32*)(rwObj + 0xAC);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036ED40);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036ED48);

extern "C" void FUN_0036ed60(u8* rwObj, s32 alpha) {
    *(s32*)(rwObj + 0x14) = alpha;
}

extern "C" s32 FUN_0036ed68(u8* rwObj) {
    return *(s32*)(rwObj + 0x14);
}

extern "C" void FUN_0036ed70(void) {
    FUN_0047c140(D_006F4030);
}

extern "C" void FUN_0036ed90(void) {
    FUN_0047c1f8(D_006F4078);
}

extern "C" void FUN_0036edb0(void) {
    FUN_0047c140(D_006F40D0);
    FUN_0047c140(D_006F4118);
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EDE0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036edf0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ee70);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036eed0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_0036EF28);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036ef38);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036efa8);

extern "C" void FUN_0036f0a0(void) {
    FUN_0036efa8(D_006F40D0);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f0c0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f130);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f188);

extern "C" void FUN_0036f1c0(void) {
    FUN_0036f188(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f1e0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f598);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f688);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f6e0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036f900);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_0036fba0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370058);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370160);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370300);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703a8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703b8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_003703E8);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003703f0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370478);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370480);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370668);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_003706c8);

extern "C" void FUN_00370af0(u32 param) {
    *(s32*)(D_00488E88 + 0x74) = param;
    *(s32*)(D_00488E88 + 0x48) = 2;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370B10);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370b18);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370b38);

extern "C" s16 FUN_00370b60(void) {
    return *(s16*)(D_00488E88 + 0x4C);
}

extern "C" s16 FUN_00370b70(void) {
    return *(s16*)(D_00488E88 + 0x5A);
}

extern "C" s16 FUN_00370b80(void) {
    return *(s16*)(D_00488E88 + 0x5C);
}

extern "C" s16 FUN_00370b90(void) {
    return *(s16*)(D_00488E88 + 0x58);
}

extern "C" s16 FUN_00370ba0(void) {
    return *(s16*)(D_00488E88 + 0x5E);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370bb0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370c38);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C70);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C80);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370C90);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00370CA0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370db0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370ef0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370f50);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00370fb0);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371370);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371730);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", func_00371770);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371780);

extern "C" void FUN_003717e8(void) {
    FUN_00371780(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371808);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371938);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371a68);

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00371a98);

extern "C" bool FUN_00372440(u32 param) {
    return param == 0xAD;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/waterlevel2", FUN_00372450);
