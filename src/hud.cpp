#include "common.h"
#include "CHud.h"
#include "CPlayerInfo.h"

extern "C" {

extern const char D_004B7390[];
extern const char D_004B7398[];
extern const char D_004B73A0[];
extern const char D_004B73A8[];
extern const char D_004B72C0[];
extern const char D_004B7230[];
extern const char D_004B72F8[];
extern const char D_004B7318[];
extern const char D_004B7328[];
extern const char D_004B7338[];
extern const char D_004B7348[];

extern u32 D_004883E4;
extern u32 D_004883E8;
extern u32 D_004883EC;
extern u32 D_004883F0;
extern u32 D_004883F4;
extern const char* D_004883F8[];
extern s16 D_004883E0;
extern s16 D_004883E2;
extern u8 D_004CD128;
extern u8 D_004CD148;
extern u8 D_004CD149;
extern u8 D_004CD2C4;
extern u8 D_004E4910[];
extern u8 D_00520D60[];
extern void* D_0048F3D0;
extern s32 D_006F4D14;

extern f32 D_006EDE28[];
extern u32 D_006EDE88;
extern u32 D_006EDE8C;
extern u32 D_006EDE90;
extern u16 D_006EDE92;
extern u32 D_006EDE94;
extern u32 D_006EDE98;
extern u32 D_006EDEA0[];
extern u16 D_006EDEB0[];
extern u32 D_006EDEB8;

s32 FUN_002af658(void*);
void FUN_002fa808(void*, s32, s32);
u32 FUN_00346c80(const char*, const char*);
s32 FUN_003a5830(const char*);
void FUN_003a5ad8(s32);
void FUN_003a5b40(void);
void FUN_003a5b68(void);
void FUN_003aea70(void*, const void*, s32);
s32 FUN_003aeb18(const void*, const void*, s32);
void FUN_003af768(s32, s32, s32, s32, s32, s32, s32, s32);
void FUN_003aff20(void*);
void FUN_003dfc10(void*, const char*, const char*);
void FUN_003f3c30(void);
void FUN_003f4000(s32);
void FUN_003f40b0(f32);
void FUN_003f41e0(s32);
f32 FUN_0044a8e8(f32, f32);
void FUN_0045f378(char*, const char*, ...);
void FUN_00470fa8(void);
void* FUN_004769a0(void);

void FUN_0031bf18(u8* hud);
void FUN_0031c0d8(u8* hud);
void FUN_0031c168(u8* hud, s32 val);
void FUN_0031c328(void* hud, s32 idx, s32 val);
void FUN_0031c968(u8* hud);
void FUN_0031ef08(void* hud, const char* str, s32 unk, f32 x, f32 y);
s32 FUN_0031f3a8(u8* hud);

void FUN_0031bd98(u8* hud) {
    s32 slot = FUN_003a5830(D_004B7390);
    FUN_003a5b40();
    FUN_003a5ad8(slot);

    const char** table = D_004883F8;
    for (s32 i = 0; i < 0x48; i++) {
        FUN_003dfc10(hud + 0x2AE4 + i * 4, table[0], table[1]);
        table += 2;
    }

    if (D_004883E4 == 0) {
        D_004883E4 = FUN_00346c80(D_004B72C0, NULL);
    }
    if (D_004883E8 == 0) {
        D_004883E8 = FUN_00346c80(D_004B7230, NULL);
    }
    if (D_004883F0 == 0) {
        D_004883F0 = FUN_00346c80(D_004B72F8, NULL);
    }
    if (D_004883F4 == 0) {
        D_004883F4 = FUN_00346c80(D_004B7318, D_004B7328);
    }
    if (D_004883EC == 0) {
        D_004883EC = FUN_00346c80(D_004B7338, D_004B7348);
    }
    FUN_003a5b68();
    FUN_0031bf18(hud);
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void FUN_0031bf18(u8* hud) {
    u32* p = (u32*)D_006EDE28;
    for (s32 i = 7; i >= 0; i--) {
        p[i] = 0;
    }
    FUN_0031c0d8(hud);
    *(s32*)(hud + 0x242C) = 1;
    *(s32*)(hud + 0x2434) = 1;
    *(s32*)(hud + 0x2C20) = 0;
    *(s32*)(hud + 0x2C24) = 0;
    *(s32*)(hud + 0x2430) = 0;
    hud[0x21C] = 0;

    u32* p2 = D_006EDEA0;
    u16* p4 = D_006EDEB0;
    for (s32 i = 2; i >= 0; i--) {
        *p2++ = 0;
        *p4++ = 0;
    }

    D_006EDEB8 = 0;
    *(s16*)(hud + 0x2438) = -1;
    *(u16*)(hud + 0x2C0A) = 0;
    s32* arr = (s32*)(hud + 0x243C);
    for (u8 i = 0; i < 13; i++) {
        arr[i] = 1;
    }

    D_004883E0 = 0;
    *(f32*)&D_006EDE8C = 150.0f;
    *(u16*)&D_006EDE88 = 0;
    *(u16*)&D_006EDE90 = 0;
    *(u16*)(hud + 0x221E) = 0;
    D_004883E2 = 0;
    D_006EDE92 = 0;
    D_006EDE98 = 0;
    D_006EDE94 = 0;

    *(u32*)(hud + 0x2AA0) = *(u32*)(D_004E4910 + 0xF8 + (u32)D_004CD128 * 400);
    *(s32*)(hud + 0x2AAC) = 5;
    *(s32*)(hud + 0x2AA4) = 0;
    *(s32*)(hud + 0x2AA8) = 0;
    *(u32*)(hud + 0x2AB0) = *(u32*)(D_004E4910 + 0xC0 + (u32)D_004CD128 * 400);
    *(s32*)(hud + 0x2ADC) = 5;
    *(s32*)(hud + 0x2AE0) = 1;
    *(s32*)(hud + 0x2ABC) = 5;
    *(s32*)(hud + 0x2ACC) = 5;
    *(s32*)(hud + 0x2AB4) = 0;
    *(s32*)(hud + 0x2AB8) = 0;
    *(s32*)(hud + 0x2AC0) = 0;
    *(s32*)(hud + 0x2AC4) = 0;
    *(s32*)(hud + 0x2AC8) = 0;
    *(s32*)(hud + 0x2AD0) = 0;
    *(s32*)(hud + 0x2AD4) = 0;
    *(s32*)(hud + 0x2AD8) = 0;
    *(s32*)(hud + 0x2C28) = 0;
    *(s32*)(hud + 0x2C2C) = 0;
    *(s32*)(hud + 0x2C30) = 0;
    *(s32*)(hud + 0x18) = 0;
    *(s32*)(hud + 0x2C34) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031bf18);
#endif

void FUN_0031c0d8(u8* hud) {
    FUN_0031c968(hud);
    u8* base = hud + 0x21E;
    for (s32 i = 0; i < 8; i++) {
        if (D_006EDE28[i] == 0.0f) {
            u16* p = (u16*)((i << 9) + (u32)base + 0x1FE);
            for (s32 j = 0xFF; j >= 0; j--) {
                *p-- = 0;
            }
        }
    }
}

void FUN_0031c168(u8* hud, s32 val) {
    *(s32*)(hud + 0x0C) = val;
}

void FUN_0031c170(u8* hud, s32 val) {
    *(s32*)(hud + 0x18) = val;
}

s32 FUN_0031c178(u8* hud) {
    return *(s32*)(hud + 0x18);
}

#ifdef NON_MATCHING
void FUN_0031c180(u8* hud, s32 msg, s32 param_3, s32 param_4, s32 param_5) {
    if (msg == 0) {
        *(s32*)(hud + 0x2430) = 0;
    } else if (param_5 != 0) {
        FUN_003af768(msg, -1, -1, -1, -1, -1, -1, 0);
    }

    u16* b1 = (u16*)(hud + 0x2470);
    u16* b2 = (u16*)(hud + 0x2670);
    u16* b3 = (u16*)(hud + 0x2870);
    for (u16 i = 0; i < 0x100; i++) {
        b1[i] = 0;
        b2[i] = 0;
        b3[i] = 0;
    }

    FUN_003aea70(b1, (const void*)msg, 0x100);
    FUN_003aff20(b1);

    if (*(s32*)(hud + 0x2A78) == 0 || FUN_003aeb18(b1, b3, 0x100) == 0) {
        for (u16 i = 0; i < 0x100; i++) {
            b2[i] = 0;
        }
        if (msg == 0) {
            *(u16*)(hud + 0x2470) = 0;
            *(u16*)(hud + 0x2870) = 0;
            *(s32*)(hud + 0x2A78) = 0;
        }
        if (param_4 == 0) {
            *(s32*)(hud + 0x2A78) = 0;
            *(s32*)(hud + 0x2A80) = 0;
        } else {
            *(s32*)(hud + 0x2A78) = 1;
            FUN_003aea70(b3, b1, 0x100);
            FUN_003aea70(b2, b1, 0x100);
            *(s32*)(hud + 0x2A80) = param_4;
        }
        *(s32*)(hud + 0x2A7C) = param_3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031c180);
#endif

s32 FUN_0031c310(u8* hud) {
    return *(s32*)(hud + 0x2A78) != 0;
}

void FUN_0031c320(u8* hud, s32 val) {
    *(s32*)(hud + 0x2A88) = val;
}

INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031c328);
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031c628);

void FUN_0031c968(u8* hud) {
    *(s32*)(hud + 0x2420) = 0;
    FUN_0031c168(hud, 0);
    *(s32*)(hud + 0x10) = 0;
    *(s32*)(hud + 0x2428) = 0;
    *(s32*)(hud + 0x18) = 0;

    u16* p = (u16*)(hud + 0x2870);
    for (s32 i = 0; i < 0x100; i++) {
        p[i - 0x200] = 0;
        p[i - 0x100] = 0;
        p[i] = 0;
    }

    *(s32*)(hud + 0x2A70) = 0;
    *(f32*)(hud + 0x2A84) = 1.0f;
    *(s32*)(hud + 0x2A74) = 0;
    *(s32*)(hud + 0x2A78) = 0;
    *(s32*)(hud + 0x2A7C) = 0;
    *(s32*)(hud + 0x2A80) = 0;
    *(s32*)(hud + 0x2A88) = 0;
    *(s32*)(hud + 0x2A8C) = 0;
    *(s32*)(hud + 0x2A9C) = 0;
    *(s32*)(hud + 0x2A90) = 0;
    *(s32*)(hud + 0x2A94) = 0;
    *(s32*)(hud + 0x2A98) = 0;

    u16* q = (u16*)(hud + 0x21A);
    for (s32 i = 0xFF; i >= 0; i--) {
        *q-- = 0;
    }
}

void FUN_0031ca18(u8* hud, s16 a, s16 b) {
    u8* base = hud + 0x21E;
    for (s32 i = 0; i < 8; i++) {
        if (i != a && i != b) {
            u16* p = (u16*)((i << 9) + (u32)base + 0x1FE);
            for (s32 j = 0xFF; j >= 0; j--) {
                *p-- = 0;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031ca80);

void FUN_0031d8a8(u8* hud, u16* text, u8 flag) {
    u16 i = 0;
    if (*text != 0) {
        u16* dst = (u16*)(hud + 0x1C);
        do {
            u16* q = dst + i;
            *q = text[i];
            i++;
        } while (i <= 0xFF && text[i] != 0);
    }
    *(s16*)((u32)hud + (i << 1) + 0x1C) = 0;
    hud[0x21C] = flag;
}

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::SetBigMessage(u16* message, u16 style) {
    if (D_006EDE28[style] != 0.0f) {
        return;
    }
    u16 i = 0;
    if (style == 5) {
        if (*message != 0) {
            do {
                if (message[i] != m_LastBigMessage[5][i]) {
                    D_006EDE98 = 0;
                    D_004883E2 = 0;
                }
                m_BigMessage[5][i] = message[i];
                m_LastBigMessage[5][i] = message[i];
                i++;
            } while (i <= 0xFF && message[i] != 0);
        }
    } else if (message == NULL) {
        m_BigMessage[style][0] = 0;
    } else {
        if (*message != 0) {
            do {
                m_BigMessage[style][i] = message[i];
                i++;
            } while (i <= 0xFF && message[i] != 0);
        }
        *message = 0;
    }
    m_BigMessage[style][i] = 0;
    m_LastBigMessage[style][i] = 0;
}
extern "C" {
void FUN_0031d910(CHud* hud, u16* message, u16 style) {
    hud->SetBigMessage(message, style);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031d910);
#endif

u8* FUN_0031da80(u8* hud, u16 idx) {
    return hud + (idx * 0x200 + 0x21E);
}
__asm__(".balign 8\n");

void FUN_0031da98(u8* hud, u16* text) {
    u16 i = 0;
    if (*text != 0) {
        u16* dst = (u16*)(hud + 0x221E);
        do {
            u16* q = dst + i;
            *q = text[i];
            i++;
        } while (i <= 0xFF && text[i] != 0);
    }
    *(s16*)((u32)hud + (i << 1) + 0x221E) = 0;
}

void FUN_0031db00(u8* hud) {
    D_006EDE28[2] = 0.0f;
    *(s16*)(hud + 0x61E) = 0;
    D_006EDE28[0] = 0.0f;
    *(s16*)(hud + 0x21E) = 0;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031db20);
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031e168);
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031e3f8);
#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawMoneyCounter() {
    if (m_aHudItems[2] == 0) {
        return;
    }
    CPlayerInfo* players = (CPlayerInfo*)D_004E4910;
    if (m_nLastDisplayScore == players[D_004CD128].m_nVisibleMoney) {
        FUN_0031c328(this, 2, 0);
    } else {
        FUN_0031c328(this, 2, 1);
        m_nLastDisplayScore = players[D_004CD128].m_nVisibleMoney;
    }
    if (m_nDisplayScoreState == 0) {
        return;
    }
    char buf[208];
    if (*(s32*)((u8*)FUN_004769a0() + 4) == 4) {
        FUN_0045f378(buf, D_004B7398, players[D_004CD128].m_nVisibleMoney);
    } else {
        FUN_0045f378(buf, D_004B73A0, players[D_004CD128].m_nVisibleMoney);
    }
    f32 y;
    if ((D_006F4D14 != 0 || FUN_0031f3a8((u8*)this) == 0) && m_bShowTopMoney != 0) {
        y = 16.0f;
    } else {
        y = 53.0f;
    }
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    f32 x = (FUN_002af658(D_0048F3D0) != 0) ? 386.0f : 373.0f;
    FUN_0031ef08(this, buf, 1, x, y);
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawClock() {
    if (m_aHudItems[1] == 0) {
        return;
    }
    if (m_nClockTargetDuration != 0) {
        if (m_bClockTargetActive == 0) {
            u32 hours = m_nClockTargetDuration / 60;
            s32 mins = (s32)FUN_0044a8e8((f32)m_nClockTargetDuration, 60.0f);
            s32 targetMin = (s32)m_nClockTargetMinute - mins;
            if (targetMin < 0) {
                hours++;
                targetMin += 60;
            }
            s32 targetHour = (s32)m_nClockTargetHour - hours;
            if (targetHour < 0) {
                targetHour += 24;
            }
            if (D_004CD148 == targetHour && D_004CD149 == targetMin) {
                m_bClockTargetActive = 1;
            }
        }
        if (m_bClockTargetActive != 0) {
            if (D_004CD148 == m_nClockTargetHour && D_004CD149 == m_nClockTargetMinute) {
                m_bClockTargetActive = 0;
                m_nClockTargetDuration = 0;
            }
        }
    }
    if (m_bClockTargetActive == 1 && D_004CD2C4 >= 0x1F) {
        m_nClockBeepState = 1;
        return;
    }
    if (m_nClockBeepState == 1) {
        FUN_002fa808(D_00520D60, 0xA8, 0);
    }
    m_nClockBeepState = 0;
    char buf[208];
    FUN_0045f378(buf, D_004B73A8, D_004CD148, D_004CD149);
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    f32 x = (FUN_002af658(D_0048F3D0) != 0) ? 386.0f : 373.0f;
    FUN_0031ef08(this, buf, 0, x, 17.0f);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031eb18);
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031ed10);
#endif
INCLUDE_ASM("asm/nonmatchings/hud", func_0031EEF0);

void FUN_0031ef00(void) {
}

INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031ef08);

f32 FUN_0031f270(void) {
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    if (FUN_002af658(D_0048F3D0) != 0) {
        return 48.0f;
    }
    return 64.0f;
}

f32 FUN_0031f2c0(void) {
    return 48.0f;
}

f32 FUN_0031f2d0(void) {
    return 28.0f;
}

f32 FUN_0031f2e0(void) {
    return 204.0f;
}

void FUN_0031f2f0(u8* hud) {
    if (*(s32*)(hud + 0x2C18) == 0) {
        if (hud[0x2C0C] < 0xD1) {
            hud[0x2C0C] += 8;
            if (hud[0x2C0C] > 0xD1) {
                hud[0x2C0C] = 0xD1;
            }
        }
    } else {
        *(s32*)(hud + 0x2C18) -= 1;
        if (hud[0x2C0C] > 100) {
            hud[0x2C0C] -= 8;
            if (hud[0x2C0C] < 100) {
                hud[0x2C0C] = 100;
            }
        }
    }
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/hud", func_0031F360);

void FUN_0031f368(void) {
    FUN_003f4000(1);
    FUN_003f3c30();
    FUN_003f41e0(0x14);
    FUN_003f40b0(0.6f);
}

s32 FUN_0031f3a8(u8* hud) {
    return *(s32*)(hud + 0x242C);
}

void FUN_0031f3b0(u8* hud, s32 val) {
    *(s32*)(hud + 0x242C) = val;
}

s32 FUN_0031f3b8(u8* hud) {
    return *(s32*)(hud + 0x0C);
}

void FUN_0031f3c0(u8* hud, s32 val) {
    *(s32*)(hud + 0x10) = val;
}

u16 FUN_0031f3c8(u8* hud) {
    return *(u16*)(hud + 0x2C10);
}

void FUN_0031f3d0(u8* hud, s16 val) {
    *(s16*)(hud + 0x2C10) = val;
}

void FUN_0031f3d8(u8* hud, u8 val) {
    hud[0x2C12] = val;
}

u8 FUN_0031f3e0(u8* hud) {
    return hud[0x2C0C];
}

s16 FUN_0031f3e8(u8* hud) {
    return *(s16*)(hud + 0x2438);
}

void FUN_0031f3f0(u8* hud, s16 val) {
    *(s16*)(hud + 0x2438) = val;
    if (val == 10) {
        u8* p = hud + 0x2C04;
        p[1] = 4;
        p[2] = 0x28;
    } else if (val == 11) {
        u8* p = hud + 0x2C07;
        p[1] = 4;
        p[2] = 0x28;
    }
}

void FUN_0031f430(u8* hud, u8 idx, s32 val) {
    hud += idx * 4;
    *(s32*)(hud + 0x243C) = val;
}

s32 FUN_0031f448(u8* hud) {
    return *(s32*)(hud + 0x2C14);
}

void FUN_0031f450(u8* hud, s32 val) {
    *(s32*)(hud + 0x2C14) = val;
}

void FUN_0031f458(u8* hud, s32 val) {
    *(s32*)(hud + 0x2430) = val;
}

void FUN_0031f460(u8* hud, u8 val) {
    hud[0x2C0D] = val;
}

void FUN_0031f468(u8* hud, u8 val) {
    hud[0x2C0E] = val;
}

s32 FUN_0031f470(u8* hud) {
    return *(s32*)(hud + 0x2A98);
}

INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031f478);

}
