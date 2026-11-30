#include "common.h"

extern "C" {

extern u32 D_004CD104;
extern u8 D_004CD128;
extern s32 D_004CD338;
extern s32 D_004CD33C;
extern u32 D_00481CD8;
extern s32 D_00487A58;
extern s32 D_00487A5C;
extern u32 D_00487A60;
extern s16 D_00487A78;
extern u8 D_00487A7A;
extern u32 D_00487A7C;
extern s16 D_00487A80;
extern s16 D_00487A82;
extern s16 D_00487A84;
extern s16 D_00487A86;
extern u32 D_00487A94;
extern u32 D_00487A98;
extern u32 D_00488280;
extern s32 D_00489F7C;
extern s32 D_00489F90;
extern s32 D_0048A9A4;
extern u8* D_0048F3D0;
extern u8* D_0048F820;
extern u8 D_004E4910[];
extern s32 D_0050DEF8;
extern s32 D_0050DEFC;
extern s32 D_0050DF00;
extern s32 D_0050DF04;
extern s32 D_0050DF08;
extern s32 D_0050DF0C;
extern u8 D_005147A8[];
extern u8 D_00514950[];
extern u8 D_006F44D0[];
extern f32 D_006F44E0;
extern f32 D_006F44E4;
extern f32 D_006F44E8;
extern f32 D_006F4500;
extern f32 D_006F4504;
extern f32 D_006F4508;
extern u8 D_006F4520;
extern u8 D_006F4540[];
extern f32 D_006F4C98;
extern f32 D_006F4CBC;
extern s16 D_006F4CC0;
extern s32 D_006F4D14;

f32 FUN_00196778(f32, f32);
void* FUN_0024a2d0(void);
void* FUN_0024a430(void);
void FUN_00254b90(void*, void*, s32, void*);
void FUN_00254f70(void*, void*, s32);
s32 FUN_002af440(void*);
void FUN_00376988(f32, void*);
void FUN_00376d90(f32, void*, s16);
void FUN_0037bf30(void*);
void FUN_0037c0e8(void*);
void FUN_0037c2c8(void*);
void FUN_0037c338(void*);
void FUN_0037c3a8(void*, void*, void*);
void FUN_0037c3f8(void*, u8, u8, u8);
void FUN_0037c478(s32, void*);
void FUN_0037c5b0(f32, f32, void*, s32);
void FUN_0037c898(void*, s16);
void FUN_0037c8e8(void*, s16);
void FUN_0037dda0(void*, void*, s16, s16, s32);
void FUN_0037dea8(void*, void*, s16, s32);
s32 FUN_00377400(void*);
s32 FUN_003e6938(void*);
void FUN_004499a8(s16, s32, void*);
void FUN_00470fa8(void);
void FUN_00472cf8(void);
void* FUN_00471788(u32, s32);
void* FUN_004717d0(u32, s32);

void FUN_002837f0(u8*, s32);
void FUN_00283c60(u8*, u8);
void FUN_00284390(void);
u8* FUN_002852a8(s32);
void FUN_00285258(u8*, s16);
s32 FUN_00285700(u8*);
s32 FUN_00285858(u8*);
s32 FUN_00285dd0(u8*);
s32 FUN_00285f20(u8*);
s16 FUN_00286148(u8*);
s32 FUN_00286220(u8*);
s32 FUN_00286290(u8*);
s32 FUN_002872a8(void);
s32 FUN_00287300(void);
s32 FUN_00287358(void);
s32 FUN_002873b0(void);
s16 FUN_00287410(u8*);
s16 FUN_00287430(u8*);
s16 FUN_00287450(u8*);
s16 FUN_00287470(u8*);
s32 FUN_00287490(u8*);
s32 FUN_002874e0(u8*);
s32 FUN_00287530(u8*);
s32 FUN_00287580(u8*);
s16 FUN_00287640(u8*);
s16 FUN_00287678(u8*);

#ifdef NON_MATCHING
void FUN_00283788(s16* s) {
    s[0xC] = 0;
    s[3] = 0;
    s[2] = 0;
    s[1] = 0;
    s[0] = 0;
    s[7] = 0;
    s[6] = 0;
    s[5] = 0;
    s[4] = 0;
    s[0xB] = 0;
    s[0xA] = 0;
    s[9] = 0;
    s[8] = 0;
    s[0x11] = 0;
    s[0x10] = 0;
    s[0x15] = 0;
    s[0x14] = 0;
    s[0x13] = 0;
    s[0x12] = 0;
    s[0x17] = 0;
    s[0x16] = 0;
    s[0xF] = 0;
    s[0xE] = 0;
    s[0xD] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283788);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", FUN_002837f0);

s32 FUN_002838e8(u8* pad) {
    return D_004CD104 - *(u32*)(pad + 0xB4);
}

void FUN_00283900(u8* pad, s32 mode) {
    *(s32*)(pad + 0x8C) = mode;
}

INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283908);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002839d0);
INCLUDE_ASM("asm/nonmatchings/pad", func_00283B18);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283b20);
INCLUDE_ASM("asm/nonmatchings/pad", func_00283B6C);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283c60);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002842e8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00284370);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00284390);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002843d8);

void FUN_00285070(void) {
    FUN_00284390();
    if (D_004CD33C != 0) {
        *(u16*)(FUN_002852a8(0) + 0x90) = 0;
        D_004CD33C = 0;
    }
}

void FUN_002850d8(u8* pad, s32);

void FUN_002850b0(void) {
    FUN_002850d8(FUN_002852a8(0), 0);
}

static inline s32 justDown(s16 cur, s16 old) {
    return cur != 0 && old == 0;
}

#ifdef NON_MATCHING
void FUN_002850d8(u8* pad, s32) {
    if (justDown(*(s16*)(pad + 0x28), *(s16*)(pad + 0x58))) {
        FUN_00283c60(pad, 'T');
    }
    if (justDown(*(s16*)(pad + 0x2C), *(s16*)(pad + 0x5C))) {
        FUN_00283c60(pad, 'C');
    }
    if (justDown(*(s16*)(pad + 0x2A), *(s16*)(pad + 0x5A))) {
        FUN_00283c60(pad, 'X');
    }
    if (justDown(*(s16*)(pad + 0x26), *(s16*)(pad + 0x56))) {
        FUN_00283c60(pad, 'S');
    }
    if (FUN_00287490(pad) != 0) {
        FUN_00283c60(pad, 'U');
    }
    if (FUN_002874e0(pad) != 0) {
        FUN_00283c60(pad, 'D');
    }
    if (FUN_00287530(pad) != 0) {
        FUN_00283c60(pad, 'L');
    }
    if (FUN_00287580(pad) != 0) {
        FUN_00283c60(pad, 'R');
    }
    if (justDown(*(s16*)(pad + 0x0A), *(s16*)(pad + 0x3A))) {
        FUN_00283c60(pad, '1');
    }
    if (justDown(*(s16*)(pad + 0x0E), *(s16*)(pad + 0x3E))) {
        FUN_00283c60(pad, '2');
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002850d8);
#endif

void FUN_00285230(void) {
    FUN_00285258(FUN_002852a8(0), 0);
}

void FUN_00285258(u8* pad, s16 port) {
    *(s16*)(pad + 0x94) = 0;
    *(u8*)(pad + 0x99) = 0;
    if (*(u16*)(pad + 0x90) == 99) {
        D_00514950[0] = 0;
        D_00514950[1] = 0;
        FUN_004499a8(port, 0, D_00514950);
    }
}

u8* FUN_002852a8(s32 idx) {
    return D_005147A8 + idx * 0xD4;
}

INCLUDE_ASM("asm/nonmatchings/pad", FUN_002852c0);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285460);

#ifdef NON_MATCHING
s32 FUN_00285518(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (FUN_00285f20(pad) == 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return FUN_00287678(pad);
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285518);
#endif

#ifdef NON_MATCHING
s32 FUN_00285580(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    u8* veh = (u8*)FUN_0024a2d0();
    if (veh != NULL && *(s16*)(veh + 0x56) != 0xFB) {
        return 0;
    }
    return (s16)((FUN_00287430(pad) - FUN_00287410(pad)) / 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285580);
#endif

#ifdef NON_MATCHING
s32 FUN_00285600(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 6);
        case 3:
            return (s16)((FUN_00287470(pad) - FUN_00287450(pad)) / 2);
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285600);
#endif

#ifdef NON_MATCHING
s16 FUN_00285690(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0 || *(s16*)pad >= 7) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            *(s16*)(pad + 0x62) = (s16)FUN_00285700(pad);
            return ((s16*)(pad + 0x62))[*(s32*)(pad + 0x8C)];
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285690);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285700);

#ifdef NON_MATCHING
s16 FUN_002857e8(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0 || *(s16*)pad >= 7) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            *(s16*)(pad + 0x76) = (s16)FUN_00285858(pad);
            return ((s16*)(pad + 0x76))[*(s32*)(pad + 0x8C)];
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002857e8);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285858);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285940);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285ab0);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285c20);

#ifdef NON_MATCHING
s32 FUN_00285dd0(u8* pad) {
    if (D_00489F7C != 0) {
        return 0;
    }
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x30) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285dd0);
#endif

#ifdef NON_MATCHING
s32 FUN_00285e08(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 3:
            return *(s16*)(pad + 0x2E) != 0;
        case 1:
            return *(s16*)(pad + 0x0A) != 0;
        case 2:
            return *(s16*)(pad + 0x0E) != 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285e08);
#endif

#ifdef NON_MATCHING
s32 FUN_00285e80(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 3:
            return *(s16*)(pad + 0x2E) != 0 && *(s16*)(pad + 0x5E) == 0;
        case 1:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        case 2:
            return *(s16*)(pad + 0x0E) != 0 && *(s16*)(pad + 0x3E) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285e80);
#endif

s32 FUN_00285f20(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2C) != 0;
}

s32 FUN_00285f40(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
}

s32 FUN_00285f70(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2C) == 0 && *(s16*)(pad + 0x5C) != 0;
}

s32 FUN_00285fa0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            return *(s16*)(pad + 0x0E);
        case 2:
        case 3: {
            u8* veh = (u8*)FUN_0024a2d0();
            if (veh != NULL && *(s16*)(veh + 0x56) == 0x113) {
                return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x26) != 0;
            }
            return *(s16*)(pad + 0x0E);
        }
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s16 FUN_00286030(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x26);
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286030);
#endif

#ifdef NON_MATCHING
s32 FUN_00286050(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x26) != 0 && *(s16*)(pad + 0x56) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286050);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_002860A0);

#ifdef NON_MATCHING
s32 FUN_002860b0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (*(u8*)(pad + 0x98) == 0) {
        if (*(u8*)(pad + 0xA3) != 0) {
            return 0;
        }
        return *(s16*)(pad + 0x28) != 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002860b0);
#endif

s32 FUN_002860f0(u8* pad) {
    return *(s16*)(pad + 0x28) != 0;
}

s32 FUN_00286100(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0 || *(u8*)(pad + 0xA3) != 0 || *(u8*)(pad + 0x98) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x28) != 0 && *(s16*)(pad + 0x58) == 0;
}

s16 FUN_00286148(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x2C);
        default:
            return 0;
    }
}

s32 FUN_00286180(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
        default:
            return 0;
    }
}

s16 FUN_002861d0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2A);
}

s32 FUN_002861f0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0;
}

s32 FUN_00286220(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 2:
        case 3:
            return *(s16*)(pad + 0x24) != 0 && *(s16*)(pad + 0x54) == 0;
        case 1:
            return FUN_00287490(pad);
        default:
            return 0;
    }
}

s32 FUN_00286290(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 2:
        case 3:
            return 0;
        case 1:
            return FUN_002874e0(pad);
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s32 FUN_002862d8(u8* pad) {
    s32 res = 0;
    if (FUN_00286220(pad) != 0) {
        res = 1;
    } else if (FUN_00286290(pad) != 0) {
        res = 1;
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002862d8);
#endif

#ifdef NON_MATCHING
s32 FUN_00286328(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        case 1:
            return *(s16*)(pad + 0x24) != 0 && *(s16*)(pad + 0x54) == 0;
        case 2:
            return *(s16*)(pad + 0x2E) != 0 && *(s16*)(pad + 0x5E) == 0;
        case 3:
            return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286328);
#endif

#ifdef NON_MATCHING
s32 FUN_002863e0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002863e0);
#endif

#ifdef NON_MATCHING
s32 FUN_00286408(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x0C) != 0 && *(s16*)(pad + 0x3C) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286408);
#endif

#ifdef NON_MATCHING
s32 FUN_00286458(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x10) != 0 && *(s16*)(pad + 0x40) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286458);
#endif

#ifdef NON_MATCHING
s32 FUN_002864a8(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 0x0E) != 0;
        case 3:
            return *(s16*)(pad + 0x0A) != 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002864a8);
#endif

#ifdef NON_MATCHING
s32 FUN_00286500(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 0x0E) != 0 && *(s16*)(pad + 0x3E) == 0;
        case 3:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286500);
#endif

s32 FUN_00286578(void) {
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_00286580(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (*(s16*)(pad + 0x2A) != 0) {
                s32 x = (s16)FUN_00285690(pad);
                if (x < 0) x = (s16)-x;
                s32 y = (s16)FUN_002857e8(pad);
                if (y < 0) y = (s16)-y;
                if (x + y >= 0x41) {
                    return 1;
                }
            }
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286580);
#endif

s32 FUN_00286630(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (FUN_00285dd0(pad) != 0) {
        u8* p = (u8*)FUN_0024a430();
        if (*(s32*)(p + 0x8C4) == 0x10 || *(s32*)((u8*)FUN_0024a430() + 0x8C4) == 0x11) {
            return 0;
        }
    }
    return *(s16*)(pad + 0x0A) != 0;
}

INCLUDE_ASM("asm/nonmatchings/pad", FUN_002866a8);

s32 FUN_00286768(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x26) != 0;
        default:
            return 0;
    }
}

s32 FUN_002867a8(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 3:
            return *(s16*)(pad + 0x2A) != 0;
        case 2:
            return *(s16*)(pad + 0x26) != 0;
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s32 FUN_00286808(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (*(s16*)(pad + 0x0E) != 0) {
        if (justDown(*(s16*)(pad + 0x0C), *(s16*)(pad + 0x3C))) {
            return 1;
        }
    }
    return 0;
}

s32 FUN_00286850(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (*(s16*)(pad + 0x0E) != 0) {
        if (justDown(*(s16*)(pad + 0x10), *(s16*)(pad + 0x40))) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286808);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286850);
#endif

#ifdef NON_MATCHING
s32 FUN_00286898(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        case 2:
            return *(s16*)(pad + 0x28) != 0 && *(s16*)(pad + 0x58) == 0;
        case 3:
            return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286898);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286928);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286a20);

#ifdef NON_MATCHING
s16 FUN_00286af0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(FUN_002852a8(0) + 6);
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286af0);
#endif

#ifdef NON_MATCHING
s16 FUN_00286b20(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (D_00487A58 != 0) {
        return -*(s16*)(FUN_002852a8(0) + 8);
    }
    return *(s16*)(FUN_002852a8(0) + 8);
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286b20);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286b78);

s32 FUN_00286c08(u8* pad) {
    if (FUN_00287358() != 0 || FUN_00287530(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 FUN_00286c48(u8* pad) {
    if (FUN_002873b0() != 0 || FUN_00287580(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 FUN_00286c88(u8* pad) {
    if (FUN_002872a8() != 0 || FUN_00287490(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 FUN_00286cc8(u8* pad) {
    if (FUN_00287300() != 0 || FUN_002874e0(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 FUN_00286d08(u8* pad) {
    return *(s16*)(pad + 0x2A) != 0;
}

s32 FUN_00286d18(u8* pad) {
    return *(s16*)(pad + 0x28) != 0;
}

s32 FUN_00286d28(u8* pad) {
    if ((*(u16*)(FUN_002852a8(0) + 0x96) & 0x200) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0;
}

s32 FUN_00286d78(u8* pad) {
    if ((*(u16*)(FUN_002852a8(0) + 0x96) & 0x200) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x28) == 0 && *(s16*)(pad + 0x58) != 0;
}

#ifdef NON_MATCHING
s32 FUN_00286dc8(u8* pad) {
    return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286dc8);
#endif

#ifdef NON_MATCHING
s32 FUN_00286de8(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 0x30) != 0;
        case 3:
            return *(s16*)(pad + 0x26) != 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286de8);
#endif

#ifdef NON_MATCHING
s32 FUN_00286e30(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x2E) != 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286e30);
#endif

void FUN_00286e58(u8* pad) {
    *(s32*)(pad + 0xB8) = FUN_00286148(pad);
    *(s32*)(pad + 0xBC) = 1;
}

INCLUDE_ASM("asm/nonmatchings/pad", func_00286E88);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286e90);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287198);

#ifdef NON_MATCHING
s32 FUN_002872a8(void) {
    s32 y = FUN_00287678(FUN_002852a8(0));
    if (y < -15 && D_00487A80 > -6) {
        D_00487A80 = y;
        return 1;
    }
    D_00487A80 = y;
    return 0;
}

s32 FUN_00287300(void) {
    s32 y = FUN_00287678(FUN_002852a8(0));
    if (y > 15 && D_00487A82 < 6) {
        D_00487A82 = y;
        return 1;
    }
    D_00487A82 = y;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002872a8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287300);
#endif

#ifdef NON_MATCHING
s32 FUN_00287358(void) {
    s32 x = FUN_00287640(FUN_002852a8(0));
    if (x < -15 && D_00487A84 > -6) {
        D_00487A84 = x;
        return 1;
    }
    D_00487A84 = x;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287358);
#endif

#ifdef NON_MATCHING
s32 FUN_002873b0(void) {
    s32 x = FUN_00287640(FUN_002852a8(0));
    if (x > 25 && D_00487A86 < 21) {
        D_00487A86 = x;
        return 1;
    }
    D_00487A86 = x;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002873b0);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_00287408);

s16 FUN_00287410(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x1A);
    }
    return *(s16*)(pad + 0x12);
}

s16 FUN_00287430(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x1C);
    }
    return *(s16*)(pad + 0x14);
}

s16 FUN_00287450(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x1E);
    }
    return *(s16*)(pad + 0x16);
}

s16 FUN_00287470(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x20);
    }
    return *(s16*)(pad + 0x18);
}

#ifdef NON_MATCHING
s32 FUN_00287490(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x1A) != 0 && *(s16*)(pad + 0x4A) == 0;
    }
    return *(s16*)(pad + 0x12) != 0 && *(s16*)(pad + 0x42) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287490);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_002874D8);

#ifdef NON_MATCHING
s32 FUN_002874e0(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x1C) != 0 && *(s16*)(pad + 0x4C) == 0;
    }
    return *(s16*)(pad + 0x14) != 0 && *(s16*)(pad + 0x44) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002874e0);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_00287528);

#ifdef NON_MATCHING
s32 FUN_00287530(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x1E) != 0 && *(s16*)(pad + 0x4E) == 0;
    }
    return *(s16*)(pad + 0x16) != 0 && *(s16*)(pad + 0x46) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287530);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_00287578);

#ifdef NON_MATCHING
s32 FUN_00287580(u8* pad) {
    if (D_00487A5C != 0) {
        return *(s16*)(pad + 0x20) != 0 && *(s16*)(pad + 0x50) == 0;
    }
    return *(s16*)(pad + 0x18) != 0 && *(s16*)(pad + 0x48) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287580);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_002875C8);

s16 FUN_002875d0(u8* pad) {
    if (D_00487A5C != 0) {
        return (s16)((*(s16*)(pad + 0x48) - *(s16*)(pad + 0x46)) / 2);
    }
    return *(s16*)(pad + 0x32);
}

s16 FUN_00287608(u8* pad) {
    if (D_00487A5C != 0) {
        return (s16)((*(s16*)(pad + 0x44) - *(s16*)(pad + 0x42)) / 2);
    }
    return *(s16*)(pad + 0x34);
}

s16 FUN_00287640(u8* pad) {
    if (D_00487A5C != 0) {
        return (s16)((*(s16*)(pad + 0x18) - *(s16*)(pad + 0x16)) / 2);
    }
    return *(s16*)(pad + 2);
}

s16 FUN_00287678(u8* pad) {
    if (D_00487A5C != 0) {
        return (s16)((*(s16*)(pad + 0x14) - *(s16*)(pad + 0x12)) / 2);
    }
    return *(s16*)(pad + 4);
}

void FUN_002876b0(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        u8* pad = D_005147A8;
        for (s32 i = 1; i != -1; i--) {
            FUN_002837f0(pad, 1);
            pad += 0xD4;
        }
    }
}

void FUN_00287710(void) {
    FUN_002876b0(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287730);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287788);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002877e0);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287850);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002878c0);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002878e8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287970);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287a48);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287aa0);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287b30);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287bd8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287c00);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287c88);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287cb0);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287cd8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287d30);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287d78);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287dd8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287e50);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287eb8);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287f30);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287f78);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287fd8);

} // extern "C"
