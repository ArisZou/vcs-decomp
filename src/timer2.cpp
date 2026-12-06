#include "common.h"
#include "timer2.h"

extern "C" {
    extern u32 D_004882A0;
    extern s32 D_004882AC;
    extern s32 D_004882B0;
    extern s32 D_004882B4;
    extern s32 D_00488300[2];
    extern s32 D_0048830C;
    extern u64 D_004882E0[];
    extern s32 D_004882D4;
    extern s32 D_004882D8;
    extern s32 D_004CD57C;
    extern s32 D_004CD580;
    extern u64 D_00742B50[2];
    extern s32 D_00742B30;
    extern u8 D_002AC820[];
    extern u8 D_002AC878[];
    extern u8 func_002AC130[];
    extern Timer2CtrlBlock D_00742AE0;
    extern Timer2RegBlock D_00742B10;

    void FUN_002f4ef8(u32 *node, u32 *link);
    void FUN_002f5d40(s32 v);
    void FUN_002f5d68(s32 v);
    void FUN_002f5d90(s32 v);
    void FUN_002f5e00(f32 v);
    void FUN_002f5e30(s32 v);
    void FUN_002f5ea0(u32 v);
    bool FUN_002f6190(void);
    u64 FUN_002f6dc8(s32 i);
    void FUN_002f7348(void);
    void FUN_002f7370(void);
    void FUN_002f7388(u32 v);
    void FUN_002f73c0(u32 mask);
    void FUN_002f73d8(void);
    s32 FUN_002f7420(void);
    void FUN_002f8028(void);
    void FUN_002f8048(void);
    void FUN_002f8070(s32 v);
    void FUN_002fa118(s32 v);
    s32 FUN_002fa128(void);

    extern s32 D_00520840;
    extern u8 D_00520690[];
    extern u8 D_00520D10[];
    void FUN_002f4e70(void* p);
    void FUN_002f55b0(void* p);
    void FUN_002fa138(s32 a, s32 b);
    u8* FUN_002f4ea8(void);
    void FUN_002f5608(void);
    void FUN_002fa2a0(void);

    void FUN_002f8710(void);
    void FUN_0022f6b8(s32 a);
    void FUN_0022f6e8(s32 a);
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f4e70);

u8* FUN_002f4ea8(void) {
    if (D_00520840 == 0) {
        FUN_002f4e70(D_00520690);
        D_00520840 = 1;
    }
    return D_00520690;
}

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4EF0);

void FUN_002f4ef8(u32 *node, u32 *link) {
    *link = node[0x1A0 / 4];
    node[0x1A0 / 4] = (u32)link;
}
__asm__("nop\nnop\n");

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F10);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F20);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F30);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F40);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F4F50);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f4fa0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f53d8);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5520);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5560);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f55b0);

void FUN_002f5608(void) {
    FUN_002f55b0(D_00520D10);
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5628);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F5798);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f57a0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5a18);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5c38);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5c80);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5cd8);

void FUN_002f5d40(s32 v) {
    if (v != D_004882AC) {
        D_004882AC = v;
        D_004882A0 |= 4;
    }
}

void FUN_002f5d68(s32 v) {
    if (v != D_004CD57C) {
        D_004CD57C = v;
        D_004882A0 |= 0x2000;
    }
}

void FUN_002f5d90(s32 v) {
    if (v != 0) {
        if (!(D_00742AE0.f34 & 1)) {
            D_00742AE0.f34 |= 1;
            D_004882A0 |= 8;
        }
    } else {
        if (D_00742AE0.f34 & 1) {
            D_00742AE0.f34 &= ~1;
            D_004882A0 |= 8;
        }
    }
}

void FUN_002f5e00(f32 v) {
    if (D_00742AE0.f3c != v)
        D_004882A0 |= 8;
    D_00742AE0.f3c = v;
}

void FUN_002f5e30(s32 v) {
    if ((s32)FUN_002f6190() != v) {
        if (v != 0) {
            D_00742B10.f00 = ((u32)D_002AC878 - (u32)func_002AC130) >> 3;
        } else {
            D_00742B10.f00 = ((u32)D_002AC820 - (u32)func_002AC130) >> 3;
        }
        D_004882A0 |= 8;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (instruction scheduling diff only)
void FUN_002f5ea0(u32 v) {
    if (D_004882B4 != v) {
        D_00742AE0.f2c = v >> 24;
        D_004882B4 = v;
        D_004882A0 |= 8;
        D_00742AE0.f20 = v & 0xFF;
        D_00742AE0.f24 = (v >> 8) & 0xFF;
        D_00742AE0.f28 = (v >> 16) & 0xFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5ea0);
#endif

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F5F00);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5f10);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f5fb8);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6008);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6088);

bool FUN_002f6190(void) {
    return (D_00742B10.f00 ^ (((u32)D_002AC878 - (u32)func_002AC130) >> 3)) == 0;
}
__asm__("nop\n");

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f61c0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6268);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f62b8);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6968);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6a78);

u64 FUN_002f6dc8(s32 i) {
    return D_004882E0[i];
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6de0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6e68);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6ee0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f6f58);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F7000);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7008);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7090);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f71a0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f72c8);

void FUN_002f7348(void) {
    D_00742B50[0] = 0;
    D_00742B50[1] = 0;
    D_00488300[0] = 0;
    D_00488300[1] = 0;
}
__asm__("nop\n");

void FUN_002f7370(void) {
    D_004882A0 |= 0x10;
}
__asm__("nop\n");

void FUN_002f7388(u32 v) {
    FUN_002f73c0(v);
    FUN_002f8710();
    D_004882A0 = v;
}
__asm__("nop\n");

void FUN_002f73c0(u32 mask) {
    D_004882A0 &= ~mask;
}

void FUN_002f73d8(void) {
    FUN_0022f6b8(D_004882D8);
    FUN_0022f6e8(D_004882D8);
    D_004882D4 = 7;
}
__asm__("nop\n");

extern "C" {
void FUN_002f7418(void) {
}
}

s32 FUN_002f7420(void) {
    return D_004CD580;
}
__asm__("nop\n");

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7430);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7528);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7620);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7908);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7b30);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7d58);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f7eb0);

void FUN_002f8028(void) {
    D_004882B0 = 1;
    D_004882A0 |= 4;
}

void FUN_002f8048(void) {
    D_004882B0 = 0;
    D_0048830C = 0;
    D_004882A0 |= 4;
}
__asm__("nop\n");

void FUN_002f8070(s32 v) {
    if (D_0048830C != v) {
        D_004882A0 |= 0x80000000;
        D_0048830C = v;
    }
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f80a0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f8250);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f8710);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F9380);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9388);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f95e0);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F97E0);

extern "C" {
void FUN_002f97e8(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f97f0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9aa0);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002F9CE0);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9ce8);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9d20);

extern "C" {
void FUN_002f9e68(void) {
}
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9e70);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9f58);

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002f9fa0);

INCLUDE_ASM("asm/nonmatchings/timer2", func_002FA0F8);

void FUN_002fa118(s32 v) {
    D_00742B30 = v;
}
__asm__("nop\n");

s32 FUN_002fa128(void) {
    return D_00742B30;
}
__asm__("nop\n");

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002fa138);

void FUN_002fa2a0(void) {
    FUN_002fa138(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/timer2", FUN_002fa2c0);
