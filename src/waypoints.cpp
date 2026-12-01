#include "common.h"

extern "C" {

// External functions
void* FUN_0038e9f8(void*, void*, void*);
s32 FUN_001b56c0(void*, void*);
void FUN_001b5740(void*, void*);
s32 FUN_0030c984(f32);
s8 FUN_002a7120(f32, f32, void*, u32);
s32 FUN_002a7560(void*, s32);
void FUN_002a7658(void*, s32);
u32 FUN_0010df48(void*, s32);
void* FUN_0046fc98(u32);
void FUN_0046fcf0(void*, u32);
void FUN_0046fd90(void*, void*);
void FUN_0047b5a8(void*, void*, void*, void*);
void* FUN_004766a8(void*);
void* FUN_00476eb8(void*, void*, void*, void*);
void* FUN_002bd148(u32);
void FUN_002bd1a8(void*);
void* FUN_0045cebc(void*, const void*, s32);
void FUN_0045cfb8(void*, s32, u32);
f32 FUN_00196778(f32, f32);
void FUN_0017c438(f32, f32, f32);
void FUN_0017c4e0(s32);
f32 FUN_0044a2d0(f32);
f32 FUN_0044a0e0(f32);
f32 FUN_0044a648(f32, f32);
f32 FUN_0044a1e8(f32);
f32 FUN_00369178(f32);
f32 FUN_0011b088(f32, f32, f32);
void FUN_00175198(s32, s32);
void FUN_002719f8(s32);
void FUN_00254b90(void*, void*, s16, void*);
s32 FUN_00254dc8(void*, u32);
void FUN_00254f70(void*, void*, s16);
void FUN_00471a48(void);
s32 FUN_00110e78(void*, s32);
void FUN_00111128(s32, void*);
s32 FUN_00114f00(void*, s32, void*, s32, s32);
s32 FUN_00115150(void*, s32, void*, s32, s32);
s32 FUN_001151e0(void*, s32, s32, s32, s32);
void FUN_001153b0(void*, s32);
void FUN_00115430(void*);
void FUN_001154c8(void*, s32, s32);
void FUN_00115518(void*, s32, s32);
void FUN_00115590(void*, s32, s32);
void FUN_001155e8(void*, s32, s32);
void FUN_00115650(void*, s32, s32);
void FUN_004717d0(void*, s32);
void FUN_00471788(void*, s32);
void FUN_00471818(void*, s32);
s32 FUN_001e2ce0(s32);
s32 FUN_00472e20(void*, s32);

// External data
extern u8 D_0047B310[];
extern u8* D_00486518;
extern u8 D_004865C8[];
extern u8* D_00486838;
extern s32 D_004874E0;
extern f32 D_00487504;
extern void* D_00487A94;
extern s32* D_00487A98;
extern void* D_00487AA4;
extern f32 D_004887D0[];
extern f32 D_004887E0;
extern f32 D_004887E4;
extern f32 D_004887E8;
extern f32 D_004887EC;
extern s32 D_00489F7C;
extern void* D_0048F548;
extern u32 D_004B86A0[];
extern const char D_004B8798[];
extern const char D_004B87A8[];
extern const char D_004B87B8[];
extern s32 D_004CD10C;
extern f32 D_004CD110;
extern s32 D_004CD11C;
extern s32 D_004CD2AC;
extern f32 D_004CD42C;
extern u8 D_004CDA08[];
extern u8 D_004EA740[];
extern s32 D_0050DEF8[];
extern u8 D_00514A90[];
extern u8* D_006EDF34;
extern s32 D_006EDFB8;
extern u8 D_006F3BA0;
extern u8 D_006F3BA8;
extern u8 D_006F3BB0;
extern f32 D_006F44D0[];
extern f32 D_00709650[];
extern f32 D_00709668[];
extern f32 D_00709680[];
extern f32 D_00709698[];
extern s16 D_0070C650[];
extern s32 D_0070CE50;
extern s32 D_0070CE54;
extern const char* D_0072A590[];
extern s32 D_00742B60[];

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 Fabs(f32 x) {
    return x < 0.0f ? -x : x;
}

static inline f32 MinF(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 MaxF(f32 a, f32 b) {
    return a > b ? a : b;
}

// Forward declarations for internal functions
void FUN_00356808(void* param_1, u8* param_2, s32 param_3);
s32 FUN_003568c8(void* param_1, s32* param_2);
s32 FUN_003573e8(void* param_1, s32* param_2);
f32 FUN_00357658(f32 param_1, f32 param_2, void* param_3, u8* param_4, s32 param_5, u8* param_6);
f32 FUN_00357818(f32 param_1, void* param_2, u8* param_3, s32 param_4, u8* param_5);
s32 FUN_003578e0(void* param_1, s32* param_2);
s32 FUN_00357d90(void* param_1, s32* param_2);
s32 FUN_00358110(void* param_1, s32* param_2);
s32 FUN_00358358(void* param_1, s32* param_2);
s32 FUN_00358628(void* param_1, s32* param_2);
s32 FUN_003589b0(void* param_1, s32* param_2);
s32 FUN_00358d18(void* param_1, s32* param_2);
s32 FUN_00358fe8(void* param_1, s32* param_2);
void FUN_00359380(u8* param_1, s32 param_2);
void FUN_003596e0(u8* param_1, u32 param_2, u32 param_3);
void FUN_003597d0(u8* param_1, u8* param_2, u16 param_3, void* param_4, s32 param_5);
void* FUN_00359a08(u32, u32, void*, u16, u16, void*, void*, void*, u32, u32, u32);
void FUN_00359b38(s32 param_1, s32 param_2);
void FUN_0035a358(f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32*, f32*);
void FUN_0035abd8(void);
void FUN_0035ae48(u16* param_1);

#ifdef NON_MATCHING
void FUN_00356448(void* param_1, u8* param_2) {
    u8* p160 = *(u8**)(param_2 + 0x160);
    if (*(s8*)(p160 + 3) == (s32)*(u16*)(D_006EDF34 + 0x3c)) {
        return;
    }

    s32 state[7];
    state[0] = -1;
    state[2] = 0;
    state[3] = 0;
    state[4] = 0;
    state[5] = 0;
    *(f32*)&state[6] = 0.0f;

    switch (D_00489F7C) {
    case 0:
    case 2:
    case 4:
    case 13:
    case 14:
    case 15:
    case 16:
        break;
    default:
        return;
    }

    s16 modelId = *(s16*)(param_2 + 0x56);
    u8* modelInfo = NULL;
    if ((s32)modelId < D_004CD10C) {
        modelInfo = *(u8**)(D_00486518 + modelId * 4);
    }
    u8* handling = *(u8**)(modelInfo + 0x38);
    u8* pAudio = (u8*)param_1;
    *(u32*)(pAudio + 0x60) = *(u32*)(param_2 + 0x30);
    *(u32*)(pAudio + 0x64) = *(u32*)(param_2 + 0x34);
    *(u32*)(pAudio + 0x68) = *(u32*)(param_2 + 0x38);
    *(u32*)(pAudio + 0x6c) = *(u32*)(param_2 + 0x3c);

    *((u8*)&state[1]) = 0;
    state[2] = FUN_001b56c0(param_1, pAudio + 0x60);
    state[4] = 0;
    if (handling != NULL) {
        state[4] = (s32)handling;
    }
    state[5] = modelId - 0xaa;
    u8* p78 = *(u8**)(p160 + 0x78);
    state[3] = (s32)param_2;
    if (p78 == NULL) {
        u32 tmp1[4];
        u8 tmp2[16];
        tmp1[0] = *(u32*)(p160 + 10);
        p78 = (u8*)FUN_0038e9f8(p160, tmp1, tmp2);
        *(u8**)(p160 + 0x78) = p78;
        p160[4] = tmp2[0];
    }
    f32 vx = *(f32*)(p78 + 0x60);
    f32 vy = *(f32*)(p78 + 0x64);
    f32 vz = *(f32*)(p78 + 0x68);
    *(f32*)&state[6] = Sqrt(vx * vx + vy * vy + vz * vz);

    typedef s32 (*VFunc)(void*, const void*);
    u8* obj = *(u8**)(state[3] + 0x160);
    VFunc fn = *(VFunc*)(*(u8**)(obj + 0x84) + 0xc);
    if (fn(obj, D_0047B310)) {
        state[0] = 0;
    } else if (fn(obj, (const void*)0x0047b320)) {
        state[0] = 6;
    } else if (fn(obj, (const void*)0x00473b58)) {
        state[0] = 1;
    } else if (fn(obj, (const void*)0x0047b330)) {
        state[0] = 4;
    } else if (fn(obj, (const void*)0x00472510)) {
        state[0] = 5;
    } else if (fn(obj, (const void*)0x00470ca0)) {
        state[0] = 8;
    } else if (fn(obj, (const void*)0x00479810)) {
        state[0] = 9;
    }

    if (state[0] == 0) {
        FUN_00356808(param_1, (u8*)state[3], 0);
        if (FUN_00357d90(param_1, state) != 0) {
            FUN_003573e8(param_1, state);
            FUN_003578e0(param_1, state);
            FUN_00358628(param_1, state);
            FUN_003589b0(param_1, state);
            FUN_00358d18(param_1, state);
            FUN_003568c8(param_1, state);
            FUN_00358110(param_1, state);
            FUN_00358358(param_1, state);
        }
    } else {
        if (state[0] != 6) {
            return;
        }
        FUN_00356808(param_1, (u8*)state[3], 6);
        if (FUN_00357d90(param_1, state) != 0) {
            FUN_003578e0(param_1, state);
            FUN_003589b0(param_1, state);
            FUN_00358d18(param_1, state);
            FUN_00358110(param_1, state);
            FUN_003568c8(param_1, state);
            FUN_00358628(param_1, state);
        }
    }
    *(f32*)(param_2 + 0x174) = *(f32*)&state[6];
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00356448);
#endif

#ifdef NON_MATCHING
void FUN_00356808(void* param_1, u8* param_2, s32 param_3) {
    u8* p160 = *(u8**)(param_2 + 0x160);
    u8* p78 = *(u8**)(p160 + 0x78);
    if (p78 == NULL) {
        u32 tmp1[4];
        u8 tmp2[16];
        tmp1[0] = *(u32*)(p160 + 10);
        p78 = (u8*)FUN_0038e9f8(p160, tmp1, tmp2);
        *(u8**)(p160 + 0x78) = p78;
        p160[4] = tmp2[0];
    }
    f32 cur = *(f32*)(param_2 + 0x178);
    f32 target = Fabs(*(f32*)(p78 + 0xb8));
    if (cur < target) {
        cur += 0.09f;
        cur = MinF(cur, target);
    } else {
        cur -= 0.07f;
        cur = MaxF(cur, target);
    }
    *(f32*)(param_2 + 0x178) = cur;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00356808);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003568c8);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003573e8);

#ifdef NON_MATCHING
f32 FUN_00357658(f32 param_1, f32 param_2, void* param_3, u8* param_4, s32 param_5, u8* param_6) {
    f32 fVar5 = 0.0f;
    if (param_5 == 2) {
        fVar5 = Fabs(param_2) / *(f32*)(param_6 + 0x50);
        param_1 = MinF(fVar5, 1.0f);
        fVar5 = param_1;
    } else if (param_5 < 3) {
        if (param_5 == 1 && param_1 > 0.4f) {
            param_1 = (param_1 - 0.4f) * 1.6666666f * 0.75f;
            fVar5 = param_1;
        }
    } else if (param_5 == 3) {
        if (param_1 > 0.4f) {
            param_1 = (param_1 - 0.4f) * 1.6666666f;
        }
        if (Fabs(param_2) > 0.04f) {
            fVar5 = Fabs(param_2) / *(f32*)(param_6 + 0x50);
            fVar5 = MinF(fVar5, 1.0f);
        }
        if (param_1 > fVar5) {
            fVar5 = param_1;
        }
    }

    u8* p160 = *(u8**)(param_4 + 0x160);
    u8* p78 = *(u8**)(p160 + 0x78);
    if (p78 == NULL) {
        u32 tmp1[4];
        u8 tmp2[16];
        tmp1[0] = *(u32*)(p160 + 10);
        p78 = (u8*)FUN_0038e9f8(p160, tmp1, tmp2);
        *(u8**)(p160 + 0x78) = p78;
        p160[4] = tmp2[0];
    }
    f32 fVar4 = Fabs(*(f32*)(p78 + 0x78)) * 20.0f;
    fVar4 = MinF(fVar4, 1.0f);
    return MaxF(fVar5, fVar4);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357658);
#endif

#ifdef NON_MATCHING
f32 FUN_00357818(f32 param_1, void* param_2, u8* param_3, s32 param_4, u8* param_5) {
    f32 fVar5 = 0.0f;
    if (param_4 == 2) {
        fVar5 = Fabs(param_1) / *(f32*)(param_5 + 0x50);
        fVar5 = MinF(fVar5, 1.0f);
    }
    u8* p160 = *(u8**)(param_3 + 0x160);
    u8* p78 = *(u8**)(p160 + 0x78);
    if (p78 == NULL) {
        u32 tmp1[4];
        u8 tmp2[16];
        tmp1[0] = *(u32*)(p160 + 10);
        p78 = (u8*)FUN_0038e9f8(p160, tmp1, tmp2);
        *(u8**)(p160 + 0x78) = p78;
        p160[4] = tmp2[0];
    }
    f32 fVar4 = Fabs(*(f32*)(p78 + 0x78)) * 20.0f;
    fVar4 = MinF(fVar4, 1.0f);
    return MaxF(fVar5, fVar4);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357818);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003578e0);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00357d90);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358110);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358358);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358628);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003589b0);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358d18);

#ifdef NON_MATCHING
s32 FUN_00358fe8(void* param_1, s32* param_2) {
    s16 model = *(s16*)(*(u8**)&param_2[3] + 0x56);
    if (model < 0xc3) {
        if (model < 0xc1) {
            if (model < -0x3a5) {
                if (model < -0x3a7 && model != -0x3e0) {
                    return 0;
                }
            } else if (model != 0xbf) {
                return 0;
            }
        }
    } else if (model != 0xdb) {
        if (model < 0xdc) {
            if (model != 0xcc && model != 0xcf) {
                return 0;
            }
        } else if (model != 0xea) {
            if (model < 0xeb) {
                if (model != 0xe3) {
                    return 0;
                }
            } else if (model != 0xf4) {
                return 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00358fe8);
#endif

#ifdef NON_MATCHING
void* FUN_003590a8(void* param_1) {
    u16* p = (u16*)param_1;
    p[0] = 0;
    *(u32*)(p + 4) = 0;
    u32* node = (u32*)FUN_0046fc98(0x1c);
    *(u32*)(p + 6) = 0;
    *(u32**)(p + 4) = node;
    *(u8*)(p + 8) = 0;
    node[0] = 0;
    node[1] = 0;
    node[2] = (u32)node;
    node[3] = (u32)node;
    *(u32*)(p + 0x12) = 1;
    *(u32*)(p + 10) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 0;
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003590a8);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359128);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359380);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359450);
INCLUDE_ASM("asm/nonmatchings/waypoints", func_003596D8);

#ifdef NON_MATCHING
void FUN_003596e0(u8* param_1, u32 param_2, u32 param_3) {
    u32* begin = *(u32**)(param_1 + 0x14);
    u32* end = *(u32**)(param_1 + 0x18);
    while (begin != end) {
        u16* item = (u16*)*begin;
        if (item[0] == param_2 && item[1] == param_3) {
            FUN_002bd1a8(item);
            u32* curEnd = *(u32**)(param_1 + 0x18);
            u32* next = begin + 1;
            if (next != curEnd) {
                FUN_0045cebc(begin, next, (u8*)curEnd - (u8*)next);
            }
            *(u8**)(param_1 + 0x18) = (u8*)curEnd - 4;
            return;
        }
        begin++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003596e0);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", func_00359780);

#ifdef NON_MATCHING
void FUN_003597a8(u8* param_1, u8* param_2, u32 param_3) {
    FUN_003596e0(param_1, param_3, *(u16*)(param_2 + 4));
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003597a8);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_003597d0);

void FUN_00359a00(u8* param_1, u32 param_2) {
    *(u32*)(param_1 + 0x24) = param_2;
}

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359a08);
INCLUDE_ASM("asm/nonmatchings/waypoints", func_00359B30);

#ifdef NON_MATCHING
void FUN_00359b38(s32 param_1, s32 param_2) {
    if (param_2 == 0xffff && param_1 != 0) {
        D_006F3BA0 = 0x34;
        D_006F3BA8 = 0x35;
        D_006F3BB0 = 0x36;
        D_0072A590[0x34] = D_004B8798;
        D_0072A590[0x36] = D_004B87B8;
        D_0072A590[0x35] = D_004B87A8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359b38);
#endif

void FUN_00359ba0(void) {
    FUN_00359b38(1, 0xffff);
}

#ifdef NON_MATCHING
void FUN_00359bc0(f32 param_1, f32 param_2) {
    if (D_004CD2AC == 0 && D_004CD11C == 0) {
        D_004887E0 -= param_1 + FUN_0044a2d0(param_2) * 0.0003f;
        D_004887E4 += param_1 + FUN_0044a0e0(param_2 * 0.7f) * 0.0003f;
    }
    if (D_004887E0 <= 0.0f) {
        D_004887E0 = 1.0f;
    }
    if (D_004887E4 >= 1.0f) {
        D_004887E4 = 0.0f;
    }
    for (s32 i = 0; i < 4 && D_00742B60[i] != 0; i++) {
        FUN_0035ae48(*(u16**)(D_00742B60[i] + 0x2cc));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359bc0);
#endif

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_00359d08);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035a358);
INCLUDE_ASM("asm/nonmatchings/waypoints", func_0035ABD0);

INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035abd8);

#ifdef NON_MATCHING
void FUN_0035ae48(u16* param_1) {
    u32 i = 0;
    do {
        f32* pf = (f32*)((u8*)param_1 + i * 4 + 0x104);
        f32 val = *pf;
        if (val <= 0.0f) {
            *param_1 = (u16)i;
            return;
        }
        if (val <= D_004CD110) {
            *pf = 0.0f;
            *param_1 = (u16)i;
            return;
        }
        *pf = val - D_004CD110;
        i = (i + 1) & 0xffff;
    } while (i <= 0x1f);
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035ae48);
#endif

#ifdef NON_MATCHING
void FUN_0035aeb8(u16* param_1, u8* param_2) {
    f32 distSq = D_004887E8 * D_004887E8;
    if (*(s16*)(param_2 + 0x56) == 0xaa) {
        distSq *= 0.125f;
    }
    if (*(f32*)(param_1 + 0x82) > 0.0f) {
        f32 dx = *(f32*)(param_2 + 0x30) - *(f32*)(param_1 + 2);
        f32 dy = *(f32*)(param_2 + 0x34) - *(f32*)(param_1 + 4);
        if (dx * dx + dy * dy > distSq) {
            u32 maxPts;
            if ((((*(s64*)(param_2 + 0x48) << 0x1c) >> 0x20) & 0x1fU) == 0) {
                maxPts = 0x1f;
            } else if (*(s8*)(param_2 + 0x264) == 2) {
                maxPts = 0x14;
            } else {
                maxPts = 0xf;
            }
            u32 count = *param_1;
            if (count < maxPts) {
                maxPts = count;
            }
            for (u32 i = maxPts; i != 0; ) {
                u32 prev = i - 1;
                u16* dst = param_1 + i * 4;
                *(u32*)(dst + 2) = *(u32*)(dst - 2);
                *(u32*)(dst + 4) = *(u32*)dst;
                *(u32*)(param_1 + i * 2 + 0x82) = *(u32*)(param_1 + prev * 2 + 0x82);
                i = prev & 0xffff;
            }
            *(u32*)(param_1 + 2) = *(u32*)(param_2 + 0x30);
            *(u32*)(param_1 + 4) = *(u32*)(param_2 + 0x34);
            *(f32*)(param_1 + 0x82) = D_004887EC;
            if (*param_1 < 0x20) {
                *param_1 = *param_1 + 1;
            }
        }
        return;
    }
    *(u32*)(param_1 + 2) = *(u32*)(param_2 + 0x30);
    *(u32*)(param_1 + 4) = *(u32*)(param_2 + 0x34);
    *param_1 = 1;
    *(f32*)(param_1 + 0x82) = D_004887EC;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035aeb8);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b038(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_001153b0(D_0048F548, D_0050DEF8[0]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b038);
#endif

s32 FUN_0035b098(void) {
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115430(D_0048F548);
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_0035b0d8(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_001154c8(D_0048F548, D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b0d8);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b148(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115518(D_0048F548, D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b148);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b1b8(u8* param_1) {
    f32 pos[3];
    FUN_00254b90(param_1, param_1 + 0x10, 5, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    D_0050DEF8[0] = FUN_00114f00(D_0048F548, 4, pos, D_0050DEF8[3], D_0050DEF8[4]);
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b1b8);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b310(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115590(D_0048F548, D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b310);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b380(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    FUN_004717d0(D_00487A98, D_0050DEF8[0]);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1) {
        if (D_0048F548 == NULL) {
            FUN_00471a48();
        }
    } else if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_001151e0(D_0048F548, 1, D_0050DEF8[0], 0, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115590(D_0048F548, blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b380);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b498(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    FUN_00471788(D_00487A94, D_0050DEF8[0]);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1) {
        if (D_0048F548 == NULL) {
            FUN_00471a48();
        }
    } else if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_001151e0(D_0048F548, 2, D_0050DEF8[0], 0, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115590(D_0048F548, blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b498);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b5b0(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    FUN_00471818(D_00487AA4, D_0050DEF8[0]);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1) {
        if (D_0048F548 == NULL) {
            FUN_00471a48();
        }
    } else if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_001151e0(D_0048F548, 3, D_0050DEF8[0], 1, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115590(D_0048F548, blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b5b0);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b6c8(u8* param_1) {
    f32 pos[3];
    FUN_00254b90(param_1, param_1 + 0x10, 3, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_00114f00(D_0048F548, 4, pos, 5, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115590(D_0048F548, blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b6c8);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b840(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 2, D_0050DEF8);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_001155e8(D_0048F548, D_0050DEF8[0], D_0050DEF8[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b840);
#endif

#ifdef NON_MATCHING
s32 FUN_0035b8b0(u8* param_1) {
    f32 pos[3];
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_00114f00(D_0048F548, 5, pos, 2, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115650(D_0048F548, blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035b8b0);
#endif

#ifdef NON_MATCHING
s32 FUN_0035ba30(u8* param_1) {
    f32 pos[3];
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_00114f00(D_0048F548, 4, pos, 5, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115650(D_0048F548, blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035ba30);
#endif

#ifdef NON_MATCHING
s32 FUN_0035bbb0(u8* param_1) {
    f32 pos[3];
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_00115150(D_0048F548, 4, pos, 5, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115650(D_0048F548, blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bbb0);
#endif

#ifdef NON_MATCHING
s32 FUN_0035bd30(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    s32 idx = FUN_001e2ce0(D_0050DEF8[0]);
    s32 handle = *(s32*)(D_004EA740 + 0x20 + idx * 0x40);
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 obj = FUN_00472e20(D_00487AA4, handle);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_001151e0(D_0048F548, 3, obj, 1, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115590(D_0048F548, blip, 3);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bd30);
#endif

#ifdef NON_MATCHING
s32 FUN_0035be70(u8* param_1) {
    f32 pos[3];
    FUN_00254b90(param_1, param_1 + 0x10, 4, D_0050DEF8);
    f32 x = *(f32*)&D_0050DEF8[0];
    f32 y = *(f32*)&D_0050DEF8[1];
    f32 z = *(f32*)&D_0050DEF8[2];
    if (z == -100.0f || z <= -250.0f) {
        z = FUN_00196778(x, y);
    }
    s32 thread = FUN_00254dc8(param_1, *(u32*)(param_1 + 0x10));
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    if (FUN_00110e78(D_0048F548, thread) != -1 && D_0048F548 == NULL) {
        FUN_00471a48();
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    s32 blip = FUN_00115150(D_0048F548, 5, pos, 2, 3);
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00115650(D_0048F548, blip, D_0050DEF8[3]);
    D_0050DEF8[0] = blip;
    FUN_00254f70(param_1, param_1 + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035be70);
#endif

#ifdef NON_MATCHING
s32 FUN_0035bff0(u8* param_1) {
    FUN_00254b90(param_1, param_1 + 0x10, 1, D_0050DEF8);
    s32 blip = D_0050DEF8[0];
    if (D_0048F548 == NULL) {
        FUN_00471a48();
    }
    FUN_00111128(blip, D_0048F548);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/waypoints", FUN_0035bff0);
#endif

} // extern "C"
