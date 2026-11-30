#include "common.h"

extern "C" {
    extern s32 D_004CD468[];
    extern s32 D_007419F8[];
    extern s32 D_00741A20[];
    extern s32 D_00741A48[];
    extern s32 D_00741A70[];
    extern s32 D_00741AA0[];
    extern s32 D_00741AD0[];
    extern s32 D_00741AF0[];
    extern s32 D_00741B10[];
    extern s32 D_00741B20[];
    extern s32 D_004CD4B8;
    extern s32 D_004CD4BC;
    extern s32 D_00741B30[];
    extern s32 D_00741B50[];
    extern f32 D_00741B70[9];
    extern s32 D_004CD484;
    extern s32 D_004CD488;
    extern s32 D_004CD498;
    extern s32 D_004CD490;
    extern s32 D_004CD494;
    extern s32 D_004CD48C;
    extern s32 D_004CD4A0;
    extern s32 D_004CD4A4;
    extern s32 D_004CD4A8;
    extern f32 D_004CD4B0;
    extern u16 D_004CD4C8;
    extern s32 D_004CD4C0;
    extern s32 D_004CD4C4;
    extern s32 D_004CD398;
    extern s32 D_004CD394;
    extern s32 D_004CD464;
    extern u8 D_004E49CC[];
    extern u8 D_004CD128;
    extern s32 D_00487A54;
    extern s32 D_004CD43C;
    extern s32 D_004CD460;
    extern s32 D_004CD474;
    extern f32 D_004CD18C;
    extern f32 D_004CD190;

    extern char D_004B0F88[];
    extern char D_004B0F90[];
    extern char D_004B0F98[];
    extern char D_004B0FA0[];
    extern char D_004B0FA8[];
    extern char D_004B0FB0[];
    extern char D_004B0FB8[];
    extern char D_004B0FC0[];
    extern char D_004B0FC8[];
    extern char D_004B0FD0[];
    extern char D_004B0FD8[];
    extern char D_004B0FE0[];
    extern char D_004B0FE8[];
    extern char D_004B0FF0[];
    extern char D_004B0FF8[];
    extern char D_004B1000[];
    extern char D_004B1008[];
    extern char D_004B1010[];
    extern char D_004B1018[];
    extern char D_004B1020[];
    extern char D_004B1028[];
    extern u8 D_00520D60[];

    f32* FUN_002facb0(void* audio);

    void FUN_00289c20(void);
    void FUN_0028a270(s32 idx, s32 val);
    void FUN_0028a298(s32 idx, s32 val);
    void FUN_0028a2c0(s32 idx, s32 val);
    void FUN_0028a2f0(s32 idx, s32 val);
    void FUN_0028a320(s32 idx, s32 val);
    void FUN_0028a350(s32 idx, s32 val);
    void FUN_0028a380(s32 idx, s32 val);
    void FUN_0028a3b0(s32 idx, s32 val);
    void FUN_0028a3e0(s32 idx, s32 val);
    void FUN_0028a410(s32 idx, s32 val);
    void FUN_0028a440(s32 val);
    void FUN_0028a468(s32 val);
    void FUN_0028a490(s32 idx, s32 val);
    void FUN_0028a4c0(s32 idx, s32 val);
    s32 FUN_0028a4f0(void);
    f32 FUN_0028a560(s32 idx);
    s32 FUN_0028a578(void);
    s32 FUN_0028a5c8(void);
    void FUN_0028a618(void);
    void FUN_0028a630(void);
    void FUN_0028a648(void);
    void FUN_0028a660(s32 val);
    void FUN_0028a678(s32 val);
    void FUN_0028a690(s32 val);
    void FUN_0028a6b0(void);
    char* FUN_0028ace0(f32 val);
    void FUN_0028afc0(void);
    void FUN_0028afd8(s32 val);
    void FUN_0028afe8(void);
    void FUN_0028b000(s32 val);
    void FUN_0028b020(u8 bit);
    void FUN_0028b060(u8 bit);
    void FUN_0028b0a0(void);
    void FUN_0028b0c0(void);
    s32 FUN_0028b0d0(void);
    f32 FUN_0028b270(void);
}

INCLUDE_ASM("asm/nonmatchings/stats", FUN_00289c20);

void FUN_0028a270(s32 idx, s32 val) {
    s32 cur = D_004CD468[idx];
    if (cur <= val) {
        cur = val;
    }
    D_004CD468[idx] = cur;
}

void FUN_0028a298(s32 idx, s32 val) {
    s32 cur = D_007419F8[idx];
    if (val <= cur) {
        cur = val;
    }
    D_007419F8[idx] = cur;
}

static inline void UpdateMinPosArray(s32* arr, s32 idx, s32 val) {
    s32* p = &arr[idx];
    s32 cur = *p;
    if (cur == 0) {
        *p = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    *p = cur;
}

void FUN_0028a2c0(s32 idx, s32 val) { UpdateMinPosArray(D_00741A20, idx, val); }
void FUN_0028a2f0(s32 idx, s32 val) { UpdateMinPosArray(D_00741A48, idx, val); }
void FUN_0028a320(s32 idx, s32 val) { UpdateMinPosArray(D_00741A70, idx, val); }
void FUN_0028a350(s32 idx, s32 val) { UpdateMinPosArray(D_00741AA0, idx, val); }
void FUN_0028a380(s32 idx, s32 val) { UpdateMinPosArray(D_00741AD0, idx, val); }
void FUN_0028a3b0(s32 idx, s32 val) { UpdateMinPosArray(D_00741AF0, idx, val); }
void FUN_0028a3e0(s32 idx, s32 val) { UpdateMinPosArray(D_00741B10, idx, val); }
void FUN_0028a410(s32 idx, s32 val) { UpdateMinPosArray(D_00741B20, idx, val); }

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void FUN_0028a440(s32 val) {
    if (D_004CD4B8 == 0) {
        D_004CD4B8 = val;
        return;
    }
    s32 cur = D_004CD4B8;
    if (val <= cur) {
        cur = val;
    }
    D_004CD4B8 = cur;
}

// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void FUN_0028a468(s32 val) {
    if (D_004CD4BC == 0) {
        D_004CD4BC = val;
        return;
    }
    s32 cur = D_004CD4BC;
    if (val <= cur) {
        cur = val;
    }
    D_004CD4BC = cur;
}
#else
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028a440);
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028a468);
#endif

void FUN_0028a490(s32 idx, s32 val) { UpdateMinPosArray(D_00741B30, idx, val); }
void FUN_0028a4c0(s32 idx, s32 val) { UpdateMinPosArray(D_00741B50, idx, val); }

s32 FUN_0028a4f0(void) {
    s32 allZero = 1;
    f32* prefs = FUN_002facb0(D_00520D60);
    for (s32 i = 0; i < 9; i++) {
        f32 v = prefs[i];
        D_00741B70[i] = v;
        if (v != 0.0f) {
            allZero = 0;
        }
    }
    return allZero;
}

f32 FUN_0028a560(s32 idx) {
    return D_00741B70[idx];
}

s32 FUN_0028a578(void) {
    s32 bestIdx = 0;
    f32 bestVal = D_00741B70[0];
    for (s32 i = 1; i < 9; i++) {
        if (D_00741B70[i] > bestVal) {
            bestVal = D_00741B70[i];
            bestIdx = i;
        }
    }
    return bestIdx;
}

s32 FUN_0028a5c8(void) {
    s32 bestIdx = 0;
    f32 bestVal = D_00741B70[0];
    for (s32 i = 1; i < 9; i++) {
        if (D_00741B70[i] < bestVal) {
            bestVal = D_00741B70[i];
            bestIdx = i;
        }
    }
    return bestIdx;
}

void FUN_0028a618(void) {
    D_004CD484++;
}

void FUN_0028a630(void) {
    D_004CD488++;
}

void FUN_0028a648(void) {
    D_004CD498++;
}

void FUN_0028a660(s32 val) {
    s32 cur = D_004CD490;
    if (cur <= val) {
        cur = val;
    }
    D_004CD490 = cur;
}

void FUN_0028a678(s32 val) {
    s32 cur = D_004CD494;
    if (cur <= val) {
        cur = val;
    }
    D_004CD494 = cur;
}

void FUN_0028a690(s32 val) {
    s32 cur = D_004CD48C;
    if (cur <= val) {
        cur = val;
    }
    D_004CD48C = cur;
}

INCLUDE_ASM("asm/nonmatchings/stats", func_0028A6A8);
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028a6b0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (mtc1 hazard nop diff only)
char* FUN_0028ace0(f32 val) {
    if (val < 20.0f) return D_004B0F88;
    if (val < 50.0f) return D_004B0F90;
    if (val < 75.0f) return D_004B0F98;
    if (val < 100.0f) return D_004B0FA0;
    if (val < 150.0f) return D_004B0FA8;
    if (val < 200.0f) return D_004B0FB0;
    if (val < 250.0f) return D_004B0FB8;
    if (val < 300.0f) return D_004B0FC0;
    if (val < 350.0f) return D_004B0FC8;
    if (val < 400.0f) return D_004B0FD0;
    if (val < 500.0f) return D_004B0FD8;
    if (val < 600.0f) return D_004B0FE0;
    if (val < 700.0f) return D_004B0FE8;
    if (val < 800.0f) return D_004B0FF0;
    if (val < 900.0f) return D_004B0FF8;
    if (val < 1000.0f) return D_004B1000;
    if (val < 1200.0f) return D_004B1008;
    if (val < 1400.0f) return D_004B1010;
    if (val < 1600.0f) return D_004B1018;
    if (val < 1800.0f) return D_004B1020;
    return D_004B1028;
}
#else
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028ace0);
#endif

void FUN_0028afc0(void) {
    D_004CD4A0++;
}

void FUN_0028afd8(s32 val) {
    D_004CD4A4 = val;
}

void FUN_0028afe8(void) {
    D_004CD4A8++;
}

void FUN_0028b000(s32 val) {
    D_004CD4B0 += (f32)val;
}

void FUN_0028b020(u8 bit) {
    if (bit < 16) {
        if (!(D_004CD4C8 & (1 << bit))) {
            D_004CD4C8 |= (u16)(1 << bit);
        }
    }
}

void FUN_0028b060(u8 bit) {
    if (bit < 16) {
        if (D_004CD4C8 & (1 << bit)) {
            D_004CD4C8 &= ~(u16)(1 << bit);
        }
    }
}

void FUN_0028b0a0(void) {
    D_004CD4C0 += D_004CD4C4;
    D_004CD4C4 = 0;
}

void FUN_0028b0c0(void) {
    D_004CD4C4 = 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_0028b0d0(void) {
    s32 rating = D_004CD4C0 + D_004CD398 * -3 + D_004CD394 * -3 + D_004CD464 * 30 +
                 D_004CD484 + D_004CD488 + D_004CD494 * 10 + D_004CD48C * 10 + D_004CD498 +
                 *(s32*)(D_004E49CC + (u32)D_004CD128 * 400) / 5000;
    if (D_00487A54 == 0 && D_004CD43C < 1) {
        if (rating < 1) {
            rating = 0;
        }
    } else {
        rating -= D_004CD43C;
        if (rating < -9999) {
            rating = -10000;
        }
    }
    if (D_004CD460 > 100) {
        rating = (s32)((f32)rating + ((f32)D_004CD474 / (f32)D_004CD460) * 500.0f);
    }
    if (D_004CD190 != 0.0f) {
        rating = (s32)((f32)rating + (D_004CD18C / D_004CD190) * 1000.0f);
    }
    return rating;
}

// Logic-verified against ee-gcc2.95.3 (min.s vs c.olt.s diff only)
f32 FUN_0028b270(void) {
    f32 pct = 0.0f;
    if (D_004CD190 != 0.0f) {
        pct = (D_004CD18C * 100.0f) / D_004CD190;
    }
    return (pct < 100.0f) ? pct : 100.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028b0d0);
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028b270);
#endif
