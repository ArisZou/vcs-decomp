#include "common.h"

extern "C" {
    extern u8 D_006EDD30[];
    extern u32 D_00486B08;
    extern s32 D_004883D8;
    extern s32 D_006F4D14;

    void FUN_00318cd0(void*);
    void FUN_003199a8(void);
    void FUN_00318f80(void);
    void FUN_00319058(void);

    void FUN_0031a148(int, int);

    s32 FUN_00273a98(void*);
    s32 FUN_00273b90(void*);
    s32 FUN_00274228(void*);
    s32 FUN_00274280(void*);
    s32 FUN_00273de8(void*);
    s32 FUN_00273ef8(void*);
    s32 FUN_00273be8(void*);
    s32 FUN_00274598(void*, void*);
    s32 FUN_00274488(void*, void*);
    s32 FUN_004570c8(void);
    s32 FUN_0040dc30(void);
    s32 FUN_00452e78(void*);
    s32 FUN_00452f68(void*);
    void FUN_00452320(void);
    s32 FUN_00452f80(void*, s32, void*, s32);
    void FUN_002738c0(void*, void*, void*, void*, void*, void*);
    s32 FUN_0031a500(void*);
    s32 func_0031A980(void);
    void FUN_0031a988(void);
    s32 func_0031A9C0(void);
    s32 func_0031A9F0(void);
    s32 FUN_0031aa20(void*, char*);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00318ce0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_00318DE0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00318de8);

extern "C" void FUN_00318f20(void) {
    *(u32*)(D_006EDD30) = 0;
    *(u32*)(D_006EDD30 + 0x30) = 0;
}

extern "C" void FUN_00318f38(void) {
    if (D_004883D8 != 0) {
        FUN_003199a8();
    }
    if (D_006F4D14 == 0) {
        FUN_00318f80();
        FUN_00319058();
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00318f80);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00319058);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_00319658);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00319678);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_00319878);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_003199a8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a148);

extern "C" void FUN_0031a1a0(void) {
    FUN_0031a148(1, 0xFFFF);
}

struct CVec3 { f32 x, y, z; };

extern "C" void FUN_0031a1c0(CVec3* dst, CVec3* src, f32 f) {
    *(f32*)((char*)dst + 0xC) = f;
    *dst = *src;
}

struct CVec3b { f32 x, y, z; };

extern "C" void FUN_0031a1e0(CVec3b* dst, CVec3b* src, f32 f, u8 a, u8 b) {
    *(f32*)((char*)dst + 0xC) = f;
    *dst = *src;
    *(u8*)((char*)dst + 0x10) = a;
    *(u8*)((char*)dst + 0x11) = b;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a208);

extern "C" s32 FUN_0031a398(void* p, void* u1, void* u2, void* a4, void* a5, void* a6, void* a7, void* a8) {
    FUN_00452320();
    FUN_00452f80(p, 0, (void*)func_0031A980, 0);
    FUN_00452f80(p, 1, (void*)FUN_0031a988, 0);
    FUN_00452f80(p, 2, (void*)func_0031A9C0, 0);
    FUN_00452f80(p, 3, (void*)func_0031A9F0, 0);
    FUN_00452f80(p, 5, (void*)FUN_0031aa20, 0);
    FUN_0031a500(p);
    FUN_002738c0((char*)p + 0x48, a4, a5, a6, a7, a8);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_0031A498);

extern "C" s32 FUN_0031a4a0(void) {
    FUN_004570c8();
    return 1;
}

extern "C" s32 FUN_0031a4c0(void* p) {
    return FUN_00273a98((char*)p + 0x48);
}

extern "C" s32 FUN_0031a4e0(void* p) {
    return FUN_00273b90((char*)p + 0x48);
}

extern "C" s32 FUN_0031a500(void* p) {
    *(s32*)((char*)p + 0xA8) = 0;
}

extern "C" s32 FUN_0031a508(void* p) {
    FUN_00274228((char*)p + 0x48);
    FUN_00452e78(p);
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_0031A540);

extern "C" s32 FUN_0031a548(void* p) {
    return *(s32*)((char*)p + 0xA8);
}

extern "C" s32 FUN_0031a550(void* p, s32 v) {
    s32 old = *(s32*)((char*)p + 0xA8);
    *(s32*)((char*)p + 0xA8) = v;
    return old;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a560);

extern "C" s32 FUN_0031a5a8(void* p) {
    return FUN_00274280((char*)p + 0x48);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", func_0031A5C8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a5d0);

extern "C" bool FUN_0031a6a8(void* p) {
    bool result = false;
    if (FUN_0031a5a8(p) == 0) {
        result = FUN_00452f68(p) != 0;
    }
    return result;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a6f0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a780);

extern "C" s32 func_0031A980(void) {
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031a988);

extern "C" s32 func_0031A9C0(void) {
    FUN_00273de8((void*)(D_00486B08 + 0x672FC8));
    return 1;
}

extern "C" s32 func_0031A9F0(void) {
    FUN_00273ef8((void*)(D_00486B08 + 0x672FC8));
    return 1;
}

extern "C" s32 FUN_0031aa20(void* ignored, char* out) {
    u64 tmp[4];
    FUN_00274598((void*)(D_00486B08 + 0x672FC8), tmp);
    *(u64*)(out + 8) = tmp[0];
    *(u64*)(out + 0x10) = tmp[1];
    return 1;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00318ce0", FUN_0031aa70);
