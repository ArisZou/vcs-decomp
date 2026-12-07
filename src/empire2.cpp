#include "common.h"
#include "CVector.h"
#include "FrontendXtra.h"

extern "C" {
    extern u8 D_00490968[];
    extern u8 D_00490A58[];
    extern u8 D_0051F710[];
    extern void* D_00742AA0[];

    void FUN_001344d0(void* self, s32 flags);
    void FUN_0018fa50(void* obj, s32 arg);
    void FUN_002abd80(void* obj, s8 r, s8 g, s8 b);
    void FUN_002abde8(void* obj, f32 b, f32 a, f32 c, f32 d);
    void FUN_002abea0(void* obj, f32 a, f32 b);
    void* FUN_002bb740(void* self);
    void FUN_002bb768(void* self, void* buf, s32 size, s32 unk);
    void* FUN_002bd178(s32 size);
    void FUN_002bd1a8(void* ptr);
    void FUN_002c01f8(void* obj, void* callback, void* data);
    void FUN_002ea050(void* obj);
    void FUN_002f0b20(void* self);
    void FUN_002f0f68(void* self);
    void FUN_002f38d0(void* obj);
    void FUN_002f73d8(void);
    void FUN_002f5560(void* a);
    void FUN_002e5e88(int* a, s32 b, s64 c);
    void FUN_002e5f50(int a, s32 b);
    void FUN_002e6220(s64 a, s64 b);
    void FUN_002eba08(s64 a, s64 b);
    void FUN_002ef430(void* obj);
    void FUN_003e6910(void* ptr);
    void FUN_003f46a8(void* ptr);
    u32 FUN_003f4818(void* ptr);
    void FUN_00408f20(void* value);
    void FUN_00410380(void* self);
    void FUN_00410608(void* self);
    void FUN_004109d8(void* self, u8 idx);
    void FUN_00411d88(void* self);
    void FUN_0045cfb8(void* dst, s32 val, s32 size);

    u8* FUN_002e56d8(u8* self);
    u8* FUN_002e5710(u8* self);
    void FUN_002e6050(u8* self);
    void FUN_002e6110(u8* self);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e3568);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4278);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e43c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4428);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e45a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4a60);

extern "C" s32 FUN_002e4ac8(u8* self, s32 index) {
    return *(s32*)(self + 0x10) + index * 0x50;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4ae0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction ordering diff only)
extern "C" u8* FUN_002e4b88(u8* self) {
    *(s32*)(self + 0x08) = 1;
    *(s32*)(self + 0x14) = -1;
    *(s32*)(self + 0x00) = -1;
    *(s32*)(self + 0x04) = 0;
    *(s32*)(self + 0x0C) = -1;
    *(s32*)(self + 0x10) = -1;
    *(s32*)(self + 0x1C) = 0;
    *(s32*)(self + 0x20) = 0;
    *(u32*)(self + 0x30) = 0;
    *(u32*)(self + 0x38) = 0;
    *(u32*)(self + 0x34) = 0;
    *(s32*)(self + 0x44) = 0;
    *(s32*)(self + 0x48) = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4b88);
#endif

extern "C" void FUN_002e5250(u8* self);
extern "C" void FUN_002e55d0(u8* self);

extern "C" void FUN_002e4bd0(u8* self, s32 flags) {
    FUN_002e5250(self);
    FUN_002e55d0(self);
    if (flags & 1) {
        FUN_002bd1a8(self);
    }
}
__asm__(".balign 8\n");

extern "C" f32 FUN_002e4c20(u8* self) {
    switch (*(s32*)(self + 0x08)) {
        case 1:
            return (f32)*(s32*)(self + 0x0C) * 0.5f;
        case 2:
            return (f32)*(s32*)(self + 0x0C) * (1.0f / 3.0f);
        case 3:
            return (f32)*(s32*)(self + 0x0C) * 0.25f;
    }
    return 0.0f;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4cb8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4d38);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e4ef0);

extern "C" void FUN_002e5250(u8* self) {
    u8* p = *(u8**)(self + 0x44);
    if (p != NULL) {
        FUN_0018fa50(p, 1);
        p = *(u8**)(self + 0x44);
        if (p != NULL) {
            typedef void (*VtblFn)(void*, s32);
            ((VtblFn)(*(void***)(p + 0x5C))[4])(p, 3);
        }
        *(u32*)(self + 0x44) = 0;
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e52a8);

extern "C" void FUN_002e55d0(u8* self) {
    u8* p = *(u8**)(self + 0x48);
    if (p != NULL) {
        FUN_0018fa50(p, 1);
        p = *(u8**)(self + 0x48);
        if (p != NULL) {
            typedef void (*VtblFn)(void*, s32);
            ((VtblFn)(*(void***)(p + 0x5C))[4])(p, 3);
        }
        *(u32*)(self + 0x48) = 0;
    }
}
__asm__(".balign 8\n");

extern "C" void* FUN_002e5628(u8* self) {
    void* p = *(void**)(self + 0x44);
    if (p != NULL && *(s32*)(self + 0x14) != *(s16*)((u8*)p + 0x56)) {
        return NULL;
    }
    return *(void**)(self + 0x44);
}
__asm__(".balign 8\n");

extern "C" u8* FUN_002e5658(u8* self) {
    FUN_002bb740(self);
    *(u32*)(self + 0x12C) = 0;
    *(u32*)(self + 0x130) = 0;
    return self;
}

extern "C" void FUN_002e5688(u8* self) {
    void* buf = FUN_002bd178(0x567000);
    *(void**)(self + 0x130) = buf;
    FUN_002bb768(self, buf, 0x567000, 0);
    *(s32*)(self + 0x12C) = 1;
}

extern "C" u8* FUN_002e56d8(u8* self) {
    FUN_002e5e88((int*)(self + 0x14), 2, 1);
    return self;
}

extern "C" u8* FUN_002e5710(u8* self) {
    FUN_002e5f50((int)(self + 0x14), 2);
    return self;
}

extern "C" void FUN_002e5740(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e56d8, NULL);
}

extern "C" void FUN_002e5768(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e5710, NULL);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5790);

extern "C" u8* FUN_002e58b8(u8* self) {
    s32** p = (s32**)self;
    if (**p != 0) {
        FUN_00408f20((void*)**p);
        **p = 0;
    }
    return self;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5900);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5e88);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e5f50);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6050);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6110);

extern "C" void FUN_002e61c8(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e6050, NULL);
}

extern "C" void FUN_002e61f0(u8* self) {
    FUN_002c01f8(self, (void*)FUN_002e6110, NULL);
}

extern "C" void FUN_002e6218(void) {
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e6220);

extern "C" void FUN_002e62c8(void) {
    FUN_002e6220(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e62e8);

extern "C" void FUN_002e6460(u8* self, s32 flags) {
    *(void**)(self + 0x5C) = D_00490968;
    FUN_001344d0(self, 0);
    if (flags & 1) {
        FUN_003e6910(self);
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e64b8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e7068);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e7600);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e8368);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e8aa0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9970);

extern "C" void FUN_002e9bd0(u8* self) {
    FUN_003f46a8(self + 0x3B0);
    *(u64*)(self + 0x260) &= ~0x0200000000000000ULL;
}

INCLUDE_ASM("asm/nonmatchings/empire2", func_002E9C20);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9c50);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9d00);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002e9fb0);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EA048);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea050);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea060);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea400);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EA6A0);

extern "C" void FUN_002ea6a8(void) {
    for (s32 i = 0; i < 4; i++) {
        if (D_00742AA0[i] != NULL) {
            FUN_002ea050(D_00742AA0[i]);
        }
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ea700);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eaaf8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eabb8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb058);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EB1B0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb1b8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eb720);

extern "C" bool FUN_002eb9b0(u8* self) {
    return (u8)FUN_003f4818(self + 0x3B0) == 3;
}

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EB9D8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eba08);

extern "C" void FUN_002eba70(void) {
    FUN_002eba08(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eba90);

extern "C" void FUN_002ebeb8(void) {
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebec0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebf58);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ebfb8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop hoisting / store scheduling diff only)
extern "C" void FUN_002ec018(u8* self, f32 x, f32 y) {
    u8** bufs = (u8**)(self + 0x0C);
    for (u32 i = 0; i < *(u32*)(self + 0x1C); i++) {
        u8* buf = bufs[*(s32*)(self + 0x74)];
        s32 idx = *(s32*)(self + 0x20 + i * 4);
        f32* dst = (f32*)(buf + (idx << 4));
        dst[1] = y;
        dst[0] = x;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec018);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec070);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec0e0);

extern "C" void FUN_002ec1a8(u8* self, CVectorPad* a, CVectorPad* b) {
    __asm__("lq $2, 0(%0)\n\tsq $2, 0x40(%1)" : : "r"(a), "r"(self) : "$2", "memory");
    __asm__("lq $3, 0(%0)\n\tsq $3, 0x50(%1)" : : "r"(b), "r"(self) : "$3", "memory");
}

extern "C" void FUN_002ec1c0(void) {
    FUN_002f73d8();
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec1e0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec360);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EC520);

extern "C" void FUN_002ec528(u8* self) {
    *(u32*)(self + 0x74) ^= 1;
}

extern "C" void FUN_002ec538(u8* self, u32 value) {
    *(u32*)(self + 0x80) = value;
}

extern "C" void FUN_002ec540(u8* self, u8 value) {
    *(u8*)(self + 0x84) = value;
}

extern "C" void FUN_002ec548(u8* self, s32 color) {
    void* obj = *(void**)(self + 0x3C);
    if (obj != NULL) {
        FUN_002abd80(obj, (s8)color, (s8)(color >> 8), (s8)(color >> 16));
    }
}
__asm__(".balign 8\n");

extern "C" void FUN_002ec588(u8* self, f32 a, f32 b, f32 c) {
    void* obj = *(void**)(self + 0x3C);
    if (obj != NULL) {
        FUN_002abde8(obj, b, a, c, 0.0f);
        FUN_002abea0(*(void**)(self + 0x3C), 0.0f, a);
    }
}

extern "C" void FUN_002ec5e8(u8* self) {
    void* obj = *(void**)(self + 0x38);
    if (obj != NULL) {
        FUN_002f38d0(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EC610);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop counter diff only)
extern "C" u8* FUN_002ec618(u8* self) {
    for (s32 i = 1; i >= 0; i--) {
        for (s32 j = 29; j >= 0; j--) {
        }
    }
    *(s32*)(self + 0x16B0) = 0;
    FUN_0045cfb8(self, 0, 0x16B0);
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec618);
#endif

extern "C" void FUN_002ec690(u8* self, u32 value) {
    *(u32*)(self + 0x16B0) = value;
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec698);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec848);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec8b0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ec8f8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed838);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed8e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ed948);

extern "C" u8* FUN_002edca8(u8* self, s32 arg1) {
    *(s32*)(self + 0x00) = arg1;
    *(s32*)(self + 0x2C) = 0;
    *(s32*)(self + 0x04) = 0;
    *(s32*)(self + 0x08) = 0;
    *(s32*)(self + 0x0C) = 0;
    *(s32*)(self + 0x10) = 0;
    *(s32*)(self + 0x14) = 0;
    *(s32*)(self + 0x18) = 0;
    *(s32*)(self + 0x1C) = 0;
    *(s32*)(self + 0x20) = 0;
    return self;
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edcd8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edda0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002edf98);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee0c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee188);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee4c0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee5c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ee6f0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eea28);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eeed0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eef40);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002eefe8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef1e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef390);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef430);

extern "C" void* FUN_002ef490(void* self) {
    return self;
}

extern "C" void FUN_002ef498(void* self, u32 flags) {
    if (flags & 1) {
        FUN_002bd1a8(self);
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef4c0);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002EF5E0);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef5e8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002ef6a8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002efeb0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
extern "C" void FUN_002f0128(u8* self, s32 idx, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    if (a != 0) {
        u8* p = self + idx * 0x40;
        *(s32*)(p + 0x40) = 4;
        *(s32*)(p + 0x20) = a;
        *(s32*)(p + 0x24) = b;
        *(s32*)(p + 0x28) = c;
        *(s32*)(p + 0x2C) = d;
        *(s32*)(p + 0x30) = e;
        *(s32*)(p + 0x34) = f;
    } else {
        *(s32*)(self + idx * 0x40 + 0x40) = 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0128);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", func_002F0168);

extern "C" void FUN_002f0178(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        FUN_002ef430(D_0051F710);
    }
}

extern "C" void FUN_002f01a8(void) {
    FUN_002f0178(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f01c8);

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0360);

INCLUDE_ASM("asm/nonmatchings/empire2", func_002F0760);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (stack frame size diff only)
extern "C" CFrontendXtraWidget* FUN_002f0768(CFrontendXtraWidget* self) {
    FUN_00410380(self);
    self->m_pItemsBegin = NULL;
    *(void**)((u8*)self + 0x28) = D_00490A58;
    self->m_pItemsEnd = NULL;
    self->m_pItemsCap = NULL;
    self->m_nItemCount = 0;
    self->m_nSelected = 0;
    self->m_nPrevSelected = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0768);
#endif

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f07b8);

extern "C" void FUN_002f0918(void* self) {
    FUN_00410608(self);
    FUN_00411d88(self);
    FUN_002f0b20(self);
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0950);

extern "C" void FUN_002f09b0(CFrontendXtraWidget* self) {
    self->m_nPrevSelected = self->m_nSelected;
    if (self->m_nSelected < self->m_nItemCount - 1) {
        self->m_nSelected++;
    } else {
        self->m_nSelected = 0;
    }
    FUN_002f0f68(self);
    FUN_004109d8(self, self->m_nSelected);
}

extern "C" void FUN_002f0a10(CFrontendXtraWidget* self) {
    self->m_nPrevSelected = self->m_nSelected;
    if (self->m_nSelected != 0) {
        self->m_nSelected--;
    } else {
        self->m_nSelected = self->m_nItemCount - 1;
    }
    FUN_002f0f68(self);
    FUN_004109d8(self, self->m_nSelected);
}

INCLUDE_ASM("asm/nonmatchings/empire2", FUN_002f0a68);
