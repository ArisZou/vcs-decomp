#include "common.h"

extern "C" {
    extern u32 D_004907C8;
    extern u32 D_00490760;
    extern u32 D_004906E8;
    extern u32 D_007094E8;

    void FUN_003a30c0();
    void FUN_003a3738();
    void FUN_003a4208();

    void FUN_003a3330(void*);
    void FUN_00108d58(void*, void*);
    void FUN_003a36b0(void*);
    void* FUN_002bd148(s32);
    void* FUN_002b64b0(void*, void*);
    void FUN_002b5f30(void*);
    void* FUN_002bc730(void*, s32);
    void* FUN_002b5dc0(void*, void*);
    void FUN_0038f5c0(void*, void*, void*);
    void FUN_003a3c68(void*, void*);
    void FUN_003a3e98(void*, void*, void*, void*);
    void FUN_003a4088(void*, void*, void*, void*, void*);
    void FUN_003a3d28(void*, void*, void*, void*, void*);
    void FUN_003a4250(void*);
    void FUN_003a4288(void*);
    void FUN_003a4398(void);
    void FUN_0045cfb8(void*, s32, s32);
    void FUN_002b6360(void*, void*, void*, void*, u32*);
    void FUN_002b6398(void*, u16*, void*, u32*);

    void FUN_002b5d60(s32, s32);

void FUN_002b5d60(s32, s32) {
}

void FUN_002b5d68(void) {
    FUN_002b5d60(1, 0xFFFF);
}

void* FUN_002b5d88(void* param_1) {
    FUN_003a30c0();
    *(u32*)((u8*)param_1 + 4) = (u32)&D_004907C8;
    return param_1;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b5dc0(void* param_1, void* param_2) {
    FUN_003a3330(param_1);
    *(u32*)((u8*)param_1 + 4) = (u32)&D_004907C8;
    u8* src = (u8*)param_2 + 0x570;
    u8* dst = (u8*)param_1 + 0x130;
    s32 i = 4;
    while (i > 0) {
        FUN_00108d58(dst, src);
        src += 0x40;
        i--;
        dst += 0x40;
    }
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5dc0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b5e40(void* param_1) {
    FUN_003a36b0(param_1);
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00490760;
    void* p = FUN_002bd148(0x180);
    u32 r = (u32)FUN_002b64b0(p, param_1);
    *(u32*)((u8*)param_1 + 0x88) = r;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5e40);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b5e90(void* param_1, void* param_2) {
    FUN_003a36b0(param_1);
    *(u32*)((u8*)param_1 + 0x84) = (u32)&D_00490760;
    void* p = FUN_002bd148(0x180);
    u32 r = (u32)FUN_002b64b0(p, param_1);
    *(u32*)((u8*)param_1 + 0x88) = r;
    FUN_002b5f30(param_1);
    u32 tmp = *(u32*)((u8*)param_1 + 0xA);
    void* m = FUN_002bc730(&D_007094E8, 0x370);
    m = FUN_002b5dc0(m, param_2);
    FUN_0038f5c0(param_1, &tmp, m);
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5e90);
#endif

void FUN_002b5f30(void* param_1) {
    FUN_003a3738();
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b5f50(void* param_1, void* param_2) {
    u32 tmp = *(u32*)param_2;
    FUN_003a3c68(param_1, &tmp);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5f50);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b5f80);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b60c0(void* param_1, void* param_2) {
    if (*(s32*)((u8*)param_1 + 0x80) == 0) {
        if (param_1 != 0) {
            void (*fn)(void*, s32) = *(void(**)(void*, s32))((*(u32*)((u8*)param_1 + 0x84)) + 0x10);
            fn(param_1, 3);
        }
    } else {
        u32 tmp = *(u32*)param_2;
        void* m = FUN_002bc730(&D_007094E8, 0x370);
        m = FUN_002b5dc0(m, *(void**)((u8*)param_1 + 0x80));
        FUN_0038f5c0(param_1, &tmp, m);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b60c0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6148);

s32 FUN_002b62d0(void* param_1, void* param_2, void* param_3, void* param_4, void* param_5) {
    u8 buf[0x24];
    FUN_0045cfb8(buf, 0, 0x24);
    FUN_002b6360(param_1, param_3, param_4, param_5, (u32*)buf);
    FUN_002b6398(param_1, (u16*)param_2, param_3, (u32*)buf);
    return 1;
}

void FUN_002b6360(void* param_1, void* param_2, void* param_3, void* param_4, u32* param_5) {
    FUN_003a3d28(param_1, param_2, param_3, param_4, param_5 + 1);
    *param_5 |= 1;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b6398(void* param_1, u16* param_2, void* param_3, u32* param_4) {
    u32 v = *param_4;
    u16 n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)v;
    n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)(v >> 8);
    n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)(v >> 16);
    n = *param_2;
    *param_2 = n + 1;
    ((u8*)param_2)[n] = (u8)(v >> 24);
    if (v & 1) {
        FUN_003a3e98(param_1, param_2, param_3, param_4 + 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6398);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002b6450(void* param_1, void* param_2, void* param_3) {
    u8* p = *(u8**)((u8*)param_2 + 4);
    u8 f = *p;
    *(u8**)((u8*)param_2 + 4) = p + 4;
    if (f & 1) {
        FUN_003a4088(param_1, param_2, param_3, param_2, param_1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6450);
#endif

void FUN_002b6490(void* param_1) {
    FUN_003a4208();
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_002b64b0(void* param_1, void* param_2) {
    FUN_003a4250(param_1);
    *(s32*)((u8*)param_1 + 0x17C) = 9;
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_004906E8;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b64b0);
#endif

void FUN_002b64f0(void* param_1) {
    *(u32*)((u8*)param_1 + 0x5C) = (u32)&D_004906E8;
    FUN_003a4288(param_1);
}

void FUN_002b6518(void) {
    FUN_003a4398();
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_002b5d60", FUN_002b6538);

}
