#include "common.h"
#include "CMatrix.h"

extern "C" {
    extern void* D_0048F048;
    extern u8 D_0048F4B0[];
    extern u8 D_00499410[];
    extern u8 D_001071C0[];
    extern u8 D_00510480[];
    extern u8 D_00729480[];
    extern u8 D_00728A80[];
    extern u8 D_004CD770[];
    extern u8 D_004CD7A0[];
    extern u8 D_0048F398[];
    extern u8 D_00499418[];
    extern s32 D_004818B4;
    extern s32 D_004818A8;

    void FUN_0024ebb8(void);
    void FUN_0024eba0(void* a, void* b);
    s32 FUN_00461b00(const char* a, const char* b);
    u32 FUN_0045d680(const char* s);
    void* FUN_002bd178(s32 size);
    void FUN_002bd1d8(void* ptr);
    void FUN_0045d568(char* dst, const char* src);
    void FUN_0046fe00(void);
    s32 FUN_00224e48(void* mgr, s32 idx);
    s32 FUN_0036ed38(void);
    void FUN_001b4618(void* a, void* fn, void* b);
    void FUN_003327f0(void* a);
    void FUN_002e5e88(void* a, s32 b, s32 c);
    void FUN_002e61c8(void* a);
    void FUN_00107338(s32 a, u32 b);
    void FUN_003b4958(void* a, s32 b);
    void FUN_00410380(void* self);
    void FUN_00410448(void* self);
    s32 FUN_00276bf0(void* obj, s32 idx);
    void* FUN_002c03f8(void* a, s32 b);
    s32 FUN_0019b320(void* a);
    void* FUN_0019b500(void* a);
    void FUN_002c01f8(void* a, void* fn, void* b);
    void* FUN_0019b358(void* a);

    void* FUN_00106fa8(void);
    void* FUN_00107048(s32 self);
    void* FUN_00107228(void* a, void* b);

    void FUN_0021cd20(u8 p1, u8 p2, u8 p3, u8 p4, u8 p5, u8 p6, s16 p7);
    void FUN_003dfc50(void);
    void FUN_0019b118(void);
    void FUN_003f4000(s32 a);
    void FUN_003f3c30(void);
    void FUN_003f40b0(f32 a);
    void FUN_001a7660(const char* src, u16* dst);
    void FUN_003f3d10(void* s, s32 a, s32 b);

    void FUN_00284390(void);
    void* FUN_002852a8(s32 pad);
    void FUN_0021c258(void);
    void FUN_0045cfb8(void* dst, s32 val, s32 size);
    void FUN_0045ce10(void* dst, const char* src, s32 size);

    void FUN_001ce8e0(void* self, s32 type);
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
    void FUN_002e5740(u8* self);
}

INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00106918);

INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106C64);

INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106CC8);

extern "C" void FUN_00106ce0(u8 a, u8 b, u8 c, const char* d) {
    FUN_0021cd20(a, b, c, a, b, c, 0xff);
    FUN_003dfc50();
    FUN_0019b118();
    FUN_003f4000(1);
    FUN_003f3c30();
    FUN_003f40b0(0.75f);
    u16 buf[512];
    FUN_001a7660(d, buf);
    FUN_003f3d10(buf, 8, 8);
}

extern "C" void FUN_00106d70(const char* d, s32 x, s32 y) {
    u16 buf[512];
    FUN_001a7660(d, buf);
    FUN_003f3d10(buf, x, y);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106DB8);

extern "C" s32 FUN_00106dc0(const char* name) {
    while (1) {
        FUN_00284390();
        u8* pad = (u8*)FUN_002852a8(0);
        s32 b1 = 0;
        if (*(s16*)(pad + 0x22) == 0 && *(s16*)(pad + 0x52) != 0)
            b1 = 1;
        if (b1)
            return 1;
        if (name != 0) {
            u8* pad2 = (u8*)FUN_002852a8(0);
            s32 b2 = 0;
            if (*(s16*)(pad2 + 0x24) == 0 && *(s16*)(pad2 + 0x54) != 0)
                b2 = 1;
            if (b2 && D_004818A8 < 0x14) {
                FUN_0045cfb8(D_00728A80 + D_004818A8 * 0x80, 0, 0x80);
                s32 len = FUN_0045d680(name);
                FUN_0045ce10(D_00728A80 + D_004818A8 * 0x80, name,
                             len < 0x81 ? len : 0x80);
                D_004818A8 = D_004818A8 + 1;
                return 1;
            }
        }
        FUN_0021c258();
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/memmgr", func_00106EE8);

INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00106ef0);

extern "C" void* FUN_00106fa8(void) {
    FUN_0024ebb8();
    return 0;
}

extern "C" u8* FUN_00106fc8(s32 self, CMatrix* mat) {
    struct CMatrix16 { CMatrix m; } __attribute__((aligned(16)));
    if (*(s32*)(self + 0x28) == 0)
        return 0;
    typedef u8* (*CreateFn)(s32);
    CreateFn create = *(CreateFn*)(*(s32*)(self + 0x24) + 0x14);
    u8* r = create(self);
    CMatrix16* dst = (CMatrix16*)(*(u32*)(r + 4) + 0x10);
    *dst = *(CMatrix16*)mat;
    FUN_002e5740(r);
    return r;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff)
extern "C" void* FUN_00107048(s32 self) {
    if (*(s32*)(self + 0x28) == 0)
        return 0;
    void* result = FUN_002c03f8(*(void**)(self + 0x28), 0);
    if (FUN_0019b320(result) != 0) {
        void* obj = FUN_0019b500(result);
        FUN_002c01f8(result, (void*)FUN_00106fa8, obj);
        void* v = FUN_0019b358(obj);
        FUN_0024eba0(obj, v);
        u32 flags = 0x3000;
        *(u32*)obj = flags;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00107048);
#endif

extern "C" void FUN_001070d8(s32 self, const char* str) {
    if (FUN_00461b00(str, (const char*)D_00499410) != 0) {
        s32 len = FUN_0045d680(str);
        char* p = (char*)FUN_002bd178(len + 1);
        *(void**)(self + 0x2c) = p;
        FUN_0045d568(p, str);
    }
}

extern "C" void FUN_00107140(s32 self) {
    if (*(s32*)(self + 0x2c) != -1) {
        if (D_0048F048 == 0)
            FUN_0046fe00();
        s32 result = FUN_00224e48(D_0048F048, *(s32*)(self + 0x2c));
        if (*(s32*)(self + 0x2c) != 0)
            FUN_002bd1d8(*(void**)(self + 0x2c));
        *(s32*)(self + 0x2c) = result;
    }
}

INCLUDE_ASM("asm/nonmatchings/memmgr", func_001071B0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction-scheduling diff only)
extern "C" void* FUN_00107228(void* a, void* b) {
    s32 n = FUN_0036ed38();
    if (n > 0)
        ((void**)b)[n] = a;
    FUN_001b4618(a, (void*)FUN_00107228, b);
    return a;
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00107228);
#endif

extern "C" u32 FUN_00107280(s32 self, u32 key) {
    u32 buf[2];
    buf[0] = key;
    buf[1] = 0;
    FUN_001b4618(*(void**)(self + 4), (void*)D_001071C0, buf);
    return buf[1];
}

extern "C" void FUN_001072b8(s32 self, void* param) {
    FUN_001b4618(*(void**)(self + 4), (void*)FUN_00107228, param);
}

extern "C" void FUN_001072e0(s32 self, void* param, u32 value) {
    *(u32*)(self + 0xc) = value;
    *(void**)(self + 0x28) = param;
    FUN_003327f0(param);
    FUN_002e5e88((void*)(self + 0xc), 2, 1);
    FUN_002e61c8(*(void**)(self + 0x28));
    FUN_002e5e88((void*)(self + 0x28), 2, 1);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff)
extern "C" void FUN_00107338(s32 a, u32 b) {
    if (b == 0xffff && a != 0) {
        FUN_001ce8e0((void*)D_004CD770, 5);
        *(void**)(D_004CD770 + 0x24) = (void*)D_0048F398;
        *(s32*)(D_004CD770 + 0x2c) = -1;
        FUN_00324950((void*)D_004CD7A0, (const char*)D_00499418,
                     (void*)D_004CD770, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_00107338);
#endif

extern "C" void FUN_001073a8(void) {
    FUN_00107338(1, 0xffff);
}
__asm__(".word 0\n.word 0\n");

extern "C" void FUN_001073d0(void) {
    FUN_003b4958((void*)D_00729480, 2);
}
__asm__(".word 0\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff)
extern "C" void* FUN_001073f8(void* self) {
    FUN_00410380(self);
    *(u8*)((char*)self + 0xdc) = 0xff;
    *(void**)((char*)self + 0x28) = (void*)D_0048F4B0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/memmgr", FUN_001073f8);
#endif

extern "C" void* FUN_00107438(void* self, u32 value) {
    FUN_00410380(self);
    *(u8*)((char*)self + 0xdc) = value;
    *(void**)((char*)self + 0x28) = (void*)D_0048F4B0;
    return self;
}

extern "C" void FUN_00107480(void* self) {
    *(void**)((char*)self + 0x28) = (void*)D_0048F4B0;
    FUN_00410448(self);
}

extern "C" void FUN_001074a8(void) {
    s32 r = FUN_00276bf0((void*)D_00510480, 0);
    s32 v;
    switch (r) {
    case 0:
        v = 2;
        break;
    case 1:
        v = 1;
        break;
    default:
        v = 0;
        break;
    }
    D_004818B4 = v;
}
