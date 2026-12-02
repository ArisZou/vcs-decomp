#include "common.h"

extern "C" {
    extern u16 D_004CD4CA;
    extern u32 D_004CD4CC;
    extern s32 D_004CD4D0;
    extern s32 D_004CD4D4;
    extern s32 D_004CD4D8;
    extern s32 D_004CD4DC;
    extern s32 D_004CD4E0;
    extern u16* D_004CD4E4;
    extern s32 D_004CD4E8;
    extern s32 D_004CD4EC;
    extern s32 D_004CD4F0;
    extern s32 D_004CD4F4;
    extern s32 D_004CD4F8;
    extern s32 D_004CD4FC;
    extern s32 D_004CD500;
    extern s32 D_004CD504;
    extern s32 D_004CD508;
    extern u32 D_004CD104;
    extern u32 D_004CD124;
    extern s32 D_004CD314;
    extern s32 D_004CD324;
    extern s32 D_004CD450;
    extern s32 D_004CD454;
    extern s32 D_004CD458;
    extern s32 D_004CD45C;
    extern s32 D_004CD464;
    extern s32 D_004CD4C4;
    extern s32 D_004CD2FC;
    extern s32 D_004CD10C;
    extern s32 D_00487FFC;
    extern void* D_0048A2A0;
    extern u8** D_00486518;
    extern u8 D_00520D60[];
    extern u8 D_006F44D0[];
    extern s32 D_00741998[];
    extern s32 D_007419E0;
    extern s16 D_00741B98[];
    extern char D_004FF1C8[];
    extern u16 D_004FF3C8[];
    extern const char D_004B1BD8[];
    extern const char D_004B1BE0[];
    extern const char D_004B1BE8[];
    extern const char D_004B1BF0[];
    extern const char D_004B1BF8[];
    extern const char D_004B1C18[];
    extern s32 D_0048F374;

    void FUN_002fa808(void* audio, s32 sound, s32 arg);
    void FUN_0028afc0(void);
    u8* FUN_0024a430(void);
    u8* FUN_0024a2d0(void);
    void FUN_002379c0(u8* ped, s32 arg);
    void* FUN_002bd148(s32 size);
    void* FUN_003fb340(void* mem);
    u16* FUN_003fb1a8(void* text, const char* key);
    void FUN_00470e40(u8* color, u8 r, u8 g, u8 b, u8 a);
    void FUN_003f4000(s32 arg);
    void FUN_003f41e0(s32 style);
    void FUN_003f4020(u8* color);
    void FUN_003f4050(void* rect);
    void FUN_003f4180(s32 align);
    f32 FUN_003f4138(void);
    s32 FUN_003f4280(u16* str, s32 a, s32 b, f32* rect, s32 c);
    void FUN_003f3d10(void* str, s32 x, s32 y);
    void FUN_003287d8(u8* color, u8 r, u8 g, u8 b, u8 a);
    void FUN_0045f378(char* buf, const char* fmt, ...);
    void FUN_00470cf8(void);
    void FUN_0031f368(s32 font);
    u8 FUN_0031f3e0(s32 font);
    void FUN_001a7660(const char* src, u16* dst);
    void FUN_0017a818(f32 x1, f32 y1, f32 x2, f32 y2, void* rect);
    s32 FUN_003e6938(void* veh);
    u8* FUN_00407120(s32 weaponType);
    void FUN_001ceb00(u8* model);
    void FUN_001ceb28(u8* model);
    void FUN_001dd560(f32 a, u8* ped, s32 b);
    void FUN_001ffc90(u8* ped, s32 a);
    void FUN_001ffe90(u8* ped, s32 a, s32 b, s32 c);
    void FUN_00200238(u8* ped, s32 a);
    void FUN_00200168(u8* ped, u8 a);
    void FUN_00200358(u8* ped, s32 a, s32 b);
    void FUN_002376e0(u8* ped, s32 a);
    void FUN_0023a320(u8* ped, s32 a);
    void FUN_00376b98(u8* cam);
    void FUN_00318f20(void);
    void FUN_001d0820(u8* ped);
    void FUN_00201ef0(u8* ped);
    void FUN_0030ad28(u8* ped);

    void FUN_002a9568(void);
    void FUN_002a9578(void);
    void FUN_002a9708(void);
    void FUN_002a9bb0(u32 time, u8* color);
    u16 FUN_002a9df8(void);
    bool FUN_002a9e08(void);
    void FUN_002a9e20(void);
    void FUN_002a9e70(u8* ped, s32 weaponType, s32 headshot);
    void FUN_002aa040(void);
    void FUN_002aa058(u8* veh);
    void FUN_002aa180(s32 weaponType, s32 timeLimit);
    void FUN_002aa4a0(s32 weaponType, s32 timeLimit, u16 killsNeeded, s32 model1, u16* text, s32 model2, s32 model3, s32 model4, s32 showMsg, s32 headshotOnly);
    void FUN_002aa820(void);
    s16 FUN_002aa850(s32 modelIndex);
    u8 FUN_002aa868(u32 t, u32 start, u32 end);
    void FUN_002aa8f0(void);
}

void FUN_002a9568(void) {
    D_004CD4CA = 0;
}

void FUN_002a9578(void) {
    if (D_004CD4CA == 1) {
        s32 timeLeft = D_004CD4D0 - (s32)(D_004CD104 - D_004CD4CC);
        if (timeLeft <= 0 && D_004CD4D0 >= 0) {
            D_004CD4CA = 3;
            D_00487FFC = -1;
            D_004CD4CC = D_004CD104;
            if (D_004CD4D4 != 0) {
                FUN_002fa808(D_00520D60, 0x60, 0);
            }
            FUN_002aa8f0();
        } else {
            s32 secs = timeLeft / 1000;
            if (secs != D_004CD4DC) {
                if (D_004CD4DC < 12) {
                    FUN_002fa808(D_00520D60, 0xA8, secs);
                }
                D_004CD4DC = secs;
            }
        }
        if (D_004CD4D8 <= 0) {
            D_004CD4CA = 2;
            D_00487FFC = -1;
            if (D_004CD4E0 != 0 && D_004CD314 != 0) {
                FUN_0028afc0();
            }
            D_004CD4CC = D_004CD104;
            FUN_002379c0(FUN_0024a430(), 0);
            FUN_002aa8f0();
            if (D_004CD4D4 != 0) {
                FUN_002fa808(D_00520D60, 0x5F, 0);
            }
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002a9708(void) {
    switch (D_004CD4CA) {
    case 0:
        break;
    case 1: {
        FUN_003f41e0(18);
        u32 elapsed = D_004CD104 - D_004CD4CC;
        if (D_004CD4D4 != 0) {
            if (elapsed >= 3000 && elapsed < 11000) {
                FUN_003f4000(0);
                u8 color[16];
                FUN_00470e40(color, 0xFF, 0xFF, 0x80, FUN_002aa868(elapsed, 3000, 11000));
                FUN_003f4020(color);
                if (D_004CD4E4 != NULL) {
                    FUN_003f3d10(D_004CD4E4, 0, 0);
                }
            }
        } else {
            if (elapsed < 8000) {
                FUN_003f4000(0);
                u8 color[16];
                FUN_00470e40(color, 0xFF, 0xFF, 0x80, FUN_002aa868(elapsed, 0, 8000));
                FUN_003f4020(color);
                if (D_004CD4E4 != NULL) {
                    FUN_003f3d10(D_004CD4E4, 0, 0);
                }
            }
        }

        if (D_004CD4D0 >= 0) {
            u32 timeLeft = D_004CD4D0 - (D_004CD104 - D_004CD4CC);
            if (timeLeft > 4000 || (D_004CD124 & 1) != 0) {
                u8 color[16];
                FUN_003287d8(color, 0xED, 0x82, 0xB4, 0xFF);
                FUN_002a9bb0(timeLeft, color);
            }
        }

        if (D_004CD4D8 != -1) {
            s32 done = D_004CD4E8 - D_004CD4D8;
            s32 total = D_004CD4E8;
            if (total < 0) {
                total = 0;
            }
            if (done < 0) {
                done = 0;
            }
            FUN_0045f378(D_004FF1C8, D_004B1BD8, done, total);
            if (D_0048F374 == 0) {
                FUN_00470cf8();
            }
            FUN_0031f368(D_0048F374);
            FUN_001a7660(D_004FF1C8, D_004FF3C8);
            if (D_0048F374 == 0) {
                FUN_00470cf8();
            }
            u8 color[16];
            FUN_00470e40(color, 200, 200, 200, FUN_0031f3e0(D_0048F374));
            FUN_003f4020(color);
            FUN_003f4180(0);
            f32 rect[4];
            FUN_0017a818(0.0f, 0.0f, 478.0f, 270.0f, rect);
            s32 w = FUN_003f4280(D_004FF3C8, 0, 0, rect, 1);
            f32 y = 120.0f;
            f32 x = 456.0f;
            f32 h1 = FUN_003f4138();
            f32 x2 = x - (f32)(w + 4);
            FUN_0017a818(0.0f, y, x, h1 + y, color);
            FUN_003f4050(color);
            FUN_003f3d10(D_004FF3C8, 0, 0);
            FUN_003f4180(1);
            f32 h2 = FUN_003f4138();
            FUN_0017a818(0.0f, y, x2, h2 + y, color);
            FUN_003f4050(color);
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            u16* str = FUN_003fb1a8(D_0048A2A0, D_004B1BE0);
            FUN_003f3d10(str, 0, 0);
        }
        break;
    }
    case 2: {
        u32 elapsed = D_004CD104 - D_004CD4CC;
        if (D_004CD4D4 != 0 && elapsed < 5000) {
            if (D_0048A2A0 == NULL) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            u16* str = FUN_003fb1a8(D_0048A2A0, D_004B1BE8);
            FUN_003f4000(0);
            FUN_003f41e0(2);
            u8 color[16];
            FUN_00470e40(color, 0x80, 0xFF, 0x80, FUN_002aa868(elapsed, 0, 5000));
            FUN_003f4020(color);
            FUN_003f3d10(str, 0, (s32)(161.0f - (f32)elapsed * 0.01f));
        }
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002a9708);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002a9bb0(u32 time, u8* color) {
    FUN_0045f378(D_004FF1C8, D_004B1BF0, time / 60000, (time % 60000) / 1000);
    if (D_0048F374 == 0) {
        FUN_00470cf8();
    }
    FUN_0031f368(D_0048F374);
    u8 col[16];
    FUN_00470e40(col, color[0], color[1], color[2], color[3]);
    if (D_0048F374 == 0) {
        FUN_00470cf8();
    }
    col[3] = FUN_0031f3e0(D_0048F374);
    FUN_003f4020(col);
    FUN_001a7660(D_004FF1C8, D_004FF3C8);
    if (D_0048F374 == 0) {
        FUN_00470cf8();
    }
    FUN_0031f368(D_0048F374);
    FUN_003f4180(0);
    f32 rect[4];
    FUN_0017a818(0.0f, 0.0f, 478.0f, 270.0f, rect);
    s32 w = FUN_003f4280(D_004FF3C8, 0, 0, rect, 1);
    FUN_003f4180(1);
    f32 h1 = FUN_003f4138();
    f32 x = 456.0f;
    f32 y = 100.0f;
    FUN_0017a818(0.0f, y, x - (f32)(w + 4), h1 + y, rect);
    FUN_003f4050(rect);
    if (D_0048A2A0 == NULL) {
        D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
    }
    u16* str = FUN_003fb1a8(D_0048A2A0, D_004B1BF8);
    FUN_003f3d10(str, 0, 0);
    FUN_003f4020(col);
    FUN_003f4180(0);
    f32 h2 = FUN_003f4138();
    FUN_0017a818(0.0f, y, x, h2 + y, rect);
    FUN_003f4050(rect);
    FUN_003f3d10(D_004FF3C8, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002a9bb0);
#endif

u16 FUN_002a9df8(void) {
    return D_004CD4CA;
}

bool FUN_002a9e08(void) {
    return D_004CD4CA == 1;
}

void FUN_002a9e20(void) {
    if (D_004CD4CA == 1) {
        D_004CD4CA = 3;
        D_00487FFC = -1;
        D_004CD4CC = D_004CD104;
        FUN_002aa8f0();
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002a9e70(u8* ped, s32 weaponType, s32 headshot) {
    if (D_004CD4CA == 1) {
        if (weaponType == D_004CD324 ||
            (weaponType == 0x2D && D_004CD324 == 0x19) ||
            (weaponType == 0x2A && D_004CD324 == 0x2B) ||
            (weaponType == 0x2B && D_004CD324 == 0x2A) ||
            (weaponType == 0x12 && D_004CD324 == 0x20) ||
            (weaponType == 0x21 && D_004CD324 == 0x11) ||
            (weaponType == 0x0C && D_004CD324 == 0x0D)) {
            s32 model = *(s16*)(ped + 0x56);
            if (D_004CD4EC == -1 || model == D_004CD4EC || model == D_004CD4F4 ||
                model == D_004CD4F8 || model == D_004CD4FC) {
                if (D_004CD4F0 == 0 || headshot != 0) {
                    D_004CD4D8--;
                    FUN_002fa808(D_00520D60, 0x61, 0);
                }
            }
        }
    }
    D_004CD458++;
    D_00741B98[*(s16*)(ped + 0x56)]++;
    if ((*(u64*)(ped + 0x1D0) & 0x80) == 0) {
        D_00741998[*(s32*)(ped + 0x550)]++;
    } else {
        D_007419E0++;
    }
    if (headshot != 0) {
        D_004CD2FC++;
    }
    D_004CD4C4++;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002a9e70);
#endif

void FUN_002aa040(void) {
    D_004CD454++;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (uses jtbl_004B1C00)
void FUN_002aa058(u8* veh) {
    if (D_004CD4CA == 1) {
        s32 model = *(s16*)(veh + 0x56);
        if (D_004CD4EC == -2 || model == D_004CD4EC || model == D_004CD4F4 ||
            model == D_004CD4F8 || model == D_004CD4FC) {
            D_004CD4D8--;
            FUN_002fa808(D_00520D60, 0x62, 0);
        }
    }
    D_00741B98[*(s16*)(veh + 0x56)]++;
    switch (FUN_003e6938(veh)) {
    case 1:
    case 2:
        D_004CD450++;
        break;
    case 3:
    case 5:
        D_004CD464++;
        break;
    case 4:
        D_004CD45C++;
        break;
    }
}
#else
/* Uses jtbl_004B1C00 in asm/data/rodata.rodata.s */
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa058);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002aa180(s32 weaponType, s32 timeLimit) {
    D_004CD4CA = 1;
    D_004CD4D8 = -1;
    D_004CD4EC = 0;
    D_004CD4F4 = 0;
    D_004CD4F8 = 0;
    D_004CD4FC = 0;
    D_004CD4E4 = NULL;
    D_004CD324 = weaponType;
    if (D_0048A2A0 == NULL) {
        D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
    }
    u16* cmp = FUN_003fb1a8(D_0048A2A0, D_004B1C18);
    if (D_004CD4E4 == cmp) {
        D_004CD4E0 = 1;
        D_004CD4E4 = NULL;
    } else {
        D_004CD4E0 = 0;
    }
    D_004CD4DC = timeLimit / 1000;
    D_004CD4D4 = 1;
    D_004CD4CC = D_004CD104;
    D_004CD4F0 = 0;
    D_004CD314 = 0;
    D_004CD4D0 = timeLimit;
    if (D_004CD324 < 40) {
        u8* wInfo = FUN_00407120(D_004CD324);
        u8 slot = wInfo[0x68];
        D_004CD500 = *(s32*)(FUN_0024a430() + slot * 0x1C + 0x578);
        D_004CD504 = *(s32*)(FUN_0024a430() + slot * 0x1C + 0x584);
        u8* player = FUN_0024a430();
        D_004CD508 = *(s32*)(player + *(s8*)(player + 0x789) * 0x1C + 0x578);
        if (D_004CD500 != 0) {
            u8* oldInfo = FUN_00407120(D_004CD500);
            s32 mi = *(s32*)(oldInfo + 0x60);
            u8* model = (mi < D_004CD10C) ? D_00486518[mi] : NULL;
            FUN_001ceb00(model);
        }
        FUN_0024a430()[0xD12] |= 8;
        FUN_001dd560(-1000.0f, FUN_0024a430(), D_004CD500);
        FUN_001ffe90(FUN_0024a430(), D_004CD324, 30000, 1);
        FUN_00200238(FUN_0024a430(), D_004CD324);
        FUN_002376e0(FUN_0024a430(), D_004CD324);
        if (FUN_0024a2d0() != NULL) {
            FUN_00200168(FUN_0024a430(), (s8)FUN_0024a430()[0xCC8]);
            u8* p1 = FUN_0024a430();
            u8* p2 = FUN_0024a430();
            s32 curWep = *(s32*)(p2 + *(s8*)(p2 + 0x789) * 0x1C + 0x578);
            u8* p3 = FUN_0024a430();
            s32 ammo = *(s32*)(p3 + *(s8*)(p3 + 0x789) * 0x1C + 0x584);
            u8* p4 = FUN_0024a430();
            u8* curInfo = FUN_00407120(*(s32*)(p4 + *(s8*)(p4 + 0x789) * 0x1C + 0x578));
            s32 clip = *(s32*)(curInfo + 0x14);
            if (ammo < clip) {
                clip = ammo;
            }
            FUN_00200358(p1, curWep, clip);
            FUN_0023a320(FUN_0024a430(), 0);
        }
    }
    if (D_004CD4D4 != 0) {
        FUN_002fa808(D_00520D60, 0x5E, 0);
    }
}

void FUN_002aa4a0(s32 weaponType, s32 timeLimit, u16 killsNeeded, s32 model1, u16* text, s32 model2, s32 model3, s32 model4, s32 showMsg, s32 headshotOnly) {
    s32 wep = weaponType;
    if (wep == 0x2D) {
        wep = 0x19;
    } else if (wep == 0x2A || wep == 0x2B) {
        wep = 0;
    }
    D_004CD4CA = 1;
    D_004CD4E8 = killsNeeded;
    D_004CD4EC = model1;
    D_004CD4F4 = model2;
    D_004CD4F8 = model3;
    D_004CD4FC = model4;
    D_004CD324 = weaponType;
    D_004CD4D8 = killsNeeded;
    D_004CD4E4 = text;
    if (D_0048A2A0 == NULL) {
        D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
    }
    u16* cmp = FUN_003fb1a8(D_0048A2A0, D_004B1C18);
    if (D_004CD4E4 == cmp) {
        D_004CD4E0 = 1;
        D_004CD4E4 = NULL;
    } else {
        D_004CD4E0 = 0;
    }
    D_004CD4DC = timeLimit / 1000;
    D_004CD4F0 = headshotOnly;
    D_004CD4D4 = showMsg;
    D_004CD4CC = D_004CD104;
    D_004CD4D0 = timeLimit;
    if (wep < 40) {
        s32 w2 = weaponType;
        u8* wInfo;
        if (w2 == 0x2D) {
            wInfo = FUN_00407120(0x19);
        } else if (w2 == 0x2A || w2 == 0x2B) {
            wInfo = FUN_00407120(0);
        } else {
            wInfo = FUN_00407120(w2);
        }
        u8 slot = wInfo[0x68];
        D_004CD500 = *(s32*)(FUN_0024a430() + slot * 0x1C + 0x578);
        D_004CD504 = *(s32*)(FUN_0024a430() + slot * 0x1C + 0x584);
        u8* player = FUN_0024a430();
        D_004CD508 = *(s32*)(player + *(s8*)(player + 0x789) * 0x1C + 0x578);
        if (D_004CD500 != 0) {
            u8* oldInfo = FUN_00407120(D_004CD500);
            s32 mi = *(s32*)(oldInfo + 0x60);
            u8* model = (mi < D_004CD10C) ? D_00486518[mi] : NULL;
            FUN_001ceb00(model);
        }
        FUN_001dd560(-1000.0f, FUN_0024a430(), D_004CD500);
        FUN_001ffe90(FUN_0024a430(), wep, 30000, 1);
        FUN_00200238(FUN_0024a430(), wep);
        FUN_002376e0(FUN_0024a430(), wep);
        if (FUN_0024a2d0() != NULL) {
            FUN_00200168(FUN_0024a430(), (s8)FUN_0024a430()[0xCC8]);
            u8* p1 = FUN_0024a430();
            u8* p2 = FUN_0024a430();
            s32 curWep = *(s32*)(p2 + *(s8*)(p2 + 0x789) * 0x1C + 0x578);
            u8* p3 = FUN_0024a430();
            s32 ammo = *(s32*)(p3 + *(s8*)(p3 + 0x789) * 0x1C + 0x584);
            u8* p4 = FUN_0024a430();
            u8* curInfo = FUN_00407120(*(s32*)(p4 + *(s8*)(p4 + 0x789) * 0x1C + 0x578));
            s32 clip = *(s32*)(curInfo + 0x14);
            if (ammo < clip) {
                clip = ammo;
            }
            FUN_00200358(p1, curWep, clip);
            FUN_0023a320(FUN_0024a430(), 0);
        }
    }
    if (D_004CD4D4 != 0) {
        FUN_002fa808(D_00520D60, 0x5E, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa180);
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa4a0);
#endif

void FUN_002aa820(void) {
    for (s32 i = 309; i >= 0; i--) {
        D_00741B98[i] = 0;
    }
}

s16 FUN_002aa850(s32 modelIndex) {
    return D_00741B98[modelIndex];
}

u8 FUN_002aa868(u32 t, u32 start, u32 end) {
    if (t < start || t > end) {
        return 0;
    }
    if (t < start + 500) {
        return ((t - start) * 255) / 500;
    }
    if (t > end - 500) {
        return ((end - t) * 255) / 500;
    }
    return 255;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_002aa8f0(void) {
    s32 wep = D_004CD324;
    if (wep == 0x2D) {
        wep = 0x19;
    } else if (wep == 0x2A || wep == 0x2B) {
        wep = 0;
    }
    if (wep < 40 && D_004CD500 != 0) {
        u8* oldInfo = FUN_00407120(D_004CD500);
        s32 mi = *(s32*)(oldInfo + 0x60);
        u8* model = (mi < D_004CD10C) ? D_00486518[mi] : NULL;
        FUN_001ceb28(model);
    }
    if (wep < 40) {
        u8 slot = FUN_00407120(wep)[0x68];
        u8* p1 = FUN_0024a430();
        u8* p2 = FUN_0024a430();
        FUN_001ffc90(p1, *(s32*)(FUN_00407120(*(s32*)(p2 + slot * 0x1C + 0x578)) + 0x60));
        *(s32*)(FUN_0024a430() + slot * 0x1C + 0x578) = 0;
        *(s32*)(FUN_0024a430() + slot * 0x1C + 0x584) = 0;
        *(s32*)(FUN_0024a430() + slot * 0x1C + 0x580) = 0;
        *(s32*)(FUN_0024a430() + slot * 0x1C + 0x57C) = 0;
        FUN_001dd560(-1000.0f, FUN_0024a430(), wep);
        u8* p3 = FUN_0024a430();
        p3[0xCC8] = (u8)*(s32*)(FUN_00407120(D_004CD500) + 0x68);
        FUN_001ffe90(FUN_0024a430(), D_004CD500, D_004CD504, 1);
        FUN_00200238(FUN_0024a430(), D_004CD508);
    }
    if (FUN_0024a2d0() == NULL) {
        FUN_00376b98(D_006F44D0);
        FUN_00318f20();
        FUN_001d0820(FUN_0024a430());
        *(s32*)(FUN_0024a430() + 0x820) = 0;
        FUN_0024a430()[0x788] = 0xFF;
        if (*(s32*)(FUN_0024a430() + 0x8C4) == 0xC) {
            FUN_00201ef0(FUN_0024a430());
        }
    } else {
        u8* p1 = FUN_0024a430();
        u8* p2 = FUN_0024a430();
        s32 curWep = *(s32*)(p2 + *(s8*)(p2 + 0x789) * 0x1C + 0x578);
        FUN_001ffc90(p1, *(s32*)(FUN_00407120(curWep) + 0x60));
        if (*(s32*)(FUN_0024a430() + 0x604) == 0) {
            FUN_0024a430()[0xCC8] = 0;
            u8* p3 = FUN_0024a430();
            FUN_00200168(p3, (s8)FUN_0024a430()[0xCC8]);
        } else {
            FUN_0024a430()[0xCC8] = 5;
            u8* p3 = FUN_0024a430();
            FUN_00200168(p3, (s8)FUN_0024a430()[0xCC8]);
        }
        u8* p4 = FUN_0024a430();
        u8* p5 = FUN_0024a430();
        FUN_002376e0(p4, *(s32*)(p5 + *(s8*)(p5 + 0x789) * 0x1C + 0x578));
        FUN_0030ad28(FUN_0024a430());
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/darkel", FUN_002aa8f0);
#endif
