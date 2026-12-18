#include "common.h"
#include "CCollision.h"
#include "CEntity.h"
#include "CModelInfo.h"
#include "CPlayerInfo.h"
#include "CPed.h"

struct Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16)));

struct ClipFlags {
    u32 m_nFlags[3];
};

struct StreamBuffer {
    s32 m_nStreamIndex;
    s32 m_nHandle;
    u32 m_nPos;
    u32 m_nEnd;
    s32 m_bRefill;
    u8 m_Buffer[0x200];
};

struct Im3DVertex {
    u8 m_pad00[0xC];
    f32 m_fX;
    f32 m_fY;
    f32 m_fZ;
};

struct CColNodeInfo {
    void* m_pName;       // 0x00
    s32 m_nPedNode;      // 0x04
    s32 m_nPieceType;    // 0x08
    f32 m_fX;            // 0x0C
    f32 m_fZ;            // 0x10
    f32 m_fRadius;       // 0x14
};

extern "C" {

// Globals
extern CColNodeInfo D_00488670[10];
extern f32 D_00488680[];
extern u32 D_00488768;
extern u8 D_004CB271[];
extern const char D_004B7D40[];
extern const char D_004B7D48[];
extern const char D_004B7D50[];
extern const char D_004B7D58[];
extern const char D_004B7D60[];
extern u32 D_004CD104;
extern f32 D_004CD110;
extern u8 D_004CD121;
extern u8 D_004CD124;
extern u8 D_004CD128;
extern u32 D_004CD440;
extern f32 D_004CD390;
extern s32 D_004CD588;
extern s32 D_004CD58C;

extern s32 D_004E4910[];
extern f32 D_004E4A68[];

extern s32 D_00481960;
extern s32 D_00487480;
extern s32 D_00487A94;
extern s32 D_00488308;
extern s16 D_004883E0;
extern s32 D_00488654;
extern s32 D_00488660;
extern s32 D_00488664;
extern u8 D_00488678;
extern s32 D_00488760;
extern s32 D_0048876C;
extern s32 D_0048A038;
extern s32 D_0048A2A0;
extern s32 D_0048F04C;
extern s32 D_0048F3D0;
extern s32 D_0048F548;
extern s32 D_0048F820;
extern u32 D_00490CA8;
extern u32 D_00490CE0;
extern u32 D_00490D70;
extern u32 D_00490DA8;

extern const char D_004B74A8[];
extern const char D_004B74B8[];
extern const char D_004B74C0[];
extern const char D_004B7690[];
extern const char D_004B77A0[];
extern const char D_004B7948[];
extern const char D_004B7958[];
extern const char D_004B7968[];
extern const char D_004B7978[];
extern const char D_004B7988[];
extern const char D_004B79A0[];
extern const char D_004B79C0[];
extern const char D_004B79D8[];
extern const char D_004B79E8[];
extern const char D_004B79F8[];
extern const char D_004B7A08[];
extern const char D_004B7A18[];
extern const char D_004B7A28[];
extern const char D_004B7A38[];
extern const char D_004B7A50[];
extern const char D_004B7A60[];
extern const char D_004B7A70[];
extern const char D_004B7A90[];
extern const char D_004B7AA8[];
extern const char D_004B7AC0[];
extern const char D_004B7AD0[];
extern const char D_004B7AE8[];
extern const char D_004B7B00[];
extern const char D_004B7C58[];
extern const char D_004B7C88[];

extern u8 D_004FF1C8[];
extern u8 D_004FF3C8[];
extern s32 D_0050DEF8[];
extern u64* D_00520FA8;
extern u8 D_00520F90[];

extern s32 D_006EDE20;
extern f32 D_006EDE30;
extern f32 D_006EDE70;
extern u16 D_006EDF2A;
extern u32* D_006EDF3C;
extern u32 D_006EDF40;
extern u32 D_006EDF44;
extern u8 D_006EDF48[];
extern u32* D_006EDF88;
extern u32 D_006EDF8C;
extern u32 D_006EDF90;
extern u8 D_006EDF94[];
extern u8 D_006EDFBC[];
extern s32* D_006EDFF4;
extern u8 D_006EE040;
extern u32* D_006EE048[];
extern u32 D_006EE04C;
extern u32 D_006EE0C8[];
extern u8 D_006EE1C8[];
extern void* D_006EE1EC;
extern u32 D_006EE1F4;
extern u8 D_006EE208[];
extern u8 D_006EE218;
extern u8 D_006EE220;
extern u8 D_006EE228;
extern u8 D_006EE230;
extern u8 D_006EE238;
extern u8 D_006EE240;
extern u8 D_006EE248;
extern u8 D_006EE250;
extern u8 D_006EE258;
extern u8 D_006EE260;
extern u8 D_006EE268;
extern u8 D_006EE270;
extern u8 D_006EE278;
extern u8 D_006EE280;
extern u8 D_006EE288;
extern u8 D_006EE290;
extern u8 D_006EE298;
extern u8 D_006EE2A0;
extern u8 D_006EE2A8;
extern u8 D_006EE2B0;
extern u8 D_006EE2B8;
extern u8 D_006EE2C0;
extern u8 D_006EE2C8;
extern u8 D_006EE2E0[];
extern void* D_006EE304;
extern u32 D_006EE30C;
extern u32 D_006EE320;
extern u8 D_006EE3E0[];
extern u8 D_006EE3F0[];
extern void* D_006EE450;
extern u32 D_006EE458;
extern u32 D_006EE45C;
extern s32 D_006EE460;
extern s32 D_006EE468[];

extern const char* D_0072A5A0;
extern const char* D_0072A5A8;
extern const char* D_0072A5AC;
extern const char* D_0072A5B0;
extern const char* D_0072A5B4;
extern const char* D_0072A5B8;
extern const char* D_0072A5BC;
extern const char* D_0072A5C0;
extern const char* D_0072A5C4;
extern const char* D_0072A5CC;
extern const char* D_0072A5DC;
extern const char* D_0072A5E0;
extern const char* D_0072A5F8;
extern const char* D_0072A66C;
extern const char* D_0072A670;
extern const char* D_0072A674;
extern const char* D_0072A678;
extern const char* D_0072A680;
extern const char* D_0072A684;
extern const char* D_0072A688;
extern const char* D_0072A68C;
extern const char* D_0072A690;
extern const char* D_0072A694;

// External functions
s32 FUN_00109970(void*, s32);
s32 FUN_00109a20(void*, s32);
s32 FUN_00109a78(void*, s32);
f32 FUN_00109b90(void*, s32);
s32 FUN_00109be8(void*, s32);
void* FUN_00109c38(void*, s32);
void FUN_00109e80(f32, void*);
void FUN_0010a520(void*, s32);
void* FUN_0010a980(void*, s32);
void FUN_00120dc8(void);
void* FUN_00120d50(s32, void*);
void FUN_00121688(void*, void*, s32, s32, s32, s32);
void FUN_001222c0(void*, void*);
void FUN_00122cc0(void*, void*, s32);
void FUN_00122f08(void*, void*);
void FUN_00123250(void);
void FUN_00123600(f32, void*);
s32 FUN_00123d88(void*, void*, void*, void*);
void* FUN_001244a0(s32, s32);
s32 FUN_001244f8(s32);
void FUN_00125568(void*);
s32 FUN_00125f78(void*);
void FUN_00175338(void*, void*, s32, void*);
void FUN_0017a818(f32, f32, f32, f32, void*);
void FUN_0019a058(void*, const char*);
void* FUN_0019a088(void*, s32, const char*);
void* FUN_0019b478(void*);
s32 FUN_001fd9e0(void*);
u8* FUN_0024e878(void*);
s32 FUN_0024e880(void*, s32);
void FUN_002c0988(void*, void*, s32);
void FUN_002c0bd8(void*, void*);
s32 FUN_003a8270(s32);
void FUN_003bb3d8(void*, s32);
void FUN_003bb670(void*, s32, ...);
void FUN_003bc778(void*);
void FUN_001a7660(u8*, u8*);
void FUN_001a7728(u8*);
void FUN_001aa8a0(s32, void*, void*);
void FUN_001ce8e0(void*, s32);
void FUN_001ee918(void*, s32);
void FUN_001eec70(void*);
void FUN_00200238(void*, s32);
s32 FUN_0020c310(void*);
s32 FUN_0021a520(void*, s32);
void FUN_002283a8(void*);
void FUN_002379e0(s32, s32);
s32 FUN_0023ad18(void*);
s32 FUN_0024a2d0(void);
s32 FUN_0024a430(void);
void FUN_00254b90(void*, s32, s32, void*);
s32 FUN_00255da8(void);
void* FUN_00288440(void*);
const char* FUN_0028ace0(f32);
s32 FUN_002af138(s32);
s32 FUN_002af658(s32);
void FUN_002f7908(void);
void* FUN_002bb658(void);
void FUN_002bca70(void*, void*, u32, s32);
void* FUN_002bd148(s32);
void* FUN_002bd178(s32);
s32 FUN_002e07d8(void*, void*);
void* FUN_002e0860(void*);
s64 FUN_0030c984(f32);
void FUN_0031a1c0(f32, void*, void*);
void FUN_0031c328(void*, s32, s32);
void FUN_0031ca18(void*, s32, s32);
void FUN_0031db20(void*, s16);
void FUN_0031ef00(void*);
void FUN_0031ef08(f32, f32, void*, void*, s32);
void FUN_003590a8(void*);
void FUN_0039cf48(s32, s32);
void FUN_0039d2c8(s32);
u32 FUN_003a3038(const char*);
s32 FUN_003b5130(void*);
s32 FUN_003b6b18(void*);
void FUN_003f3c30(void);
void FUN_003f3d10(void*, s32, s32);
void FUN_003f3d88(void*, s32, s32, void*, void*, s32);
void FUN_003f4000(s32);
void FUN_003f4020(void*);
void FUN_003f40b0(f32);
void FUN_003f41e0(s32);
void* FUN_003fa808(void*);
s32 FUN_003fb1a8(s32, const char*);
s32 FUN_003fb340(void*);
void* FUN_00406740(f32, f32, f32, f32, void*, s32);
void FUN_00406ac8(void*, u32);
s32 FUN_00406b30(void*);
void FUN_00406b90(f32, void*);
f32 FUN_00406bf8(void*);
f32 FUN_0044a1e8(f32);
void FUN_00406c58(void*, s32);
u64 FUN_00406cc0(void*);
void FUN_00406d20(void*, u32);
void FUN_00406d88(void*, void*);
void FUN_0045cfb8(void*, s32, s32);
void FUN_0045ce10(void*, const void*, u32);
void FUN_0045d14c(char*, const char*);
const char* FUN_0045d27c(const char*, s32);
char* FUN_0045d568(char*, const char*);
void FUN_0045f378(u8*, const char*, ...);
const char* FUN_00462178(const char*, const char*);
void FUN_0046a530(s32);
void FUN_0046bcf8(void);
s32 FUN_0046bd30(const char*, s32);
void FUN_0046bfc0(u32);
s32 FUN_0046c138(s32, s32, s32);
s32 FUN_0046c378(s32, void*, u32);
void FUN_0046cea0(void);
void* FUN_0046fc98(s32);
void FUN_0046ff70(void);
void FUN_00470e40(void*, s32, s32, s32, s32);
void FUN_00470fa8(void);
void* FUN_00471400(void);
void* FUN_00471788(s32, u32);
u32 FUN_00478628(void*);
void FUN_0047ae48(void*);

// Forward declarations for local functions
void FUN_00324840(s32, s32);
void* FUN_00324950(void*, const char*, void*, s32);
void FUN_00324aa0(void*, s32);
void FUN_00324ac0(void*, s32, s32);
void FUN_00324c00(void*, void*);
void FUN_00324c38(s32, s32);
void FUN_00324c78(s32, s32);
void FUN_003271e8(void*);
void* FUN_00328278(void*, s32);
void FUN_003282a8(void*, void*);
void* FUN_003287d8(void*, u8, u8, u8, u8);
void FUN_00328a48(s32, s32);
u32 FUN_00329668(s32, s32, s32);
u32 FUN_00329708(s32, s32, s32);
void FUN_003297b0(s32, s32);
void FUN_00329c00(s32, s32);
void FUN_0032a040(void*, s32);
void FUN_0032af08(void*, void*, void*);
void FUN_0032b0c8(s32, u32, u32);
u32 FUN_0032b120(s32, u32);
u32 FUN_0032b160(void*, s8*, u32);
s32 FUN_0032b220(s32, u32, s32);
void FUN_0032b2b8(void*, u32);
void FUN_0032c130(void*, void*);
s32* FUN_0032c7c8(s32);
void FUN_0032cd60(u32);

#ifdef NON_MATCHING
void FUN_0031fce8(void* param_1) {
    if ((*(s16*)((u8*)param_1 + 0x2438) != 4 || (D_004CD124 & 8) != 0) &&
        ((9 < (s16)(s32)*(f32*)(D_004E4910[D_004CD128 * 100] + 0x4E4)) || (D_004CD124 & 8) != 0)) {
        if (D_0048F3D0 == 0) {
            FUN_00470fa8();
        }
        if (FUN_002af138(D_0048F3D0) != 0) {
            FUN_0031db20(param_1, (s16)(s32)*(f32*)(D_004E4910[D_004CD128 * 100] + 0x4E4));
            FUN_0031ef00(param_1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0031fce8);
#endif

#ifdef NON_MATCHING
void FUN_0031fdf0(void* param_1) {
    s32 iVar5 = (s32)param_1;
    s32 iVar1 = *(s32*)(D_004E4910[D_004CD128 * 100] + 0x920);
    s32 iVar2 = *(s32*)(D_004E4910[D_004CD128 * 100] + 0x924);
    if (*(s32*)(iVar5 + 0x2AC0) == iVar1) {
        FUN_0031c328(param_1, 0, 0);
    } else {
        FUN_0031c328(param_1, 0, 1);
        *(s32*)(iVar5 + 0x2AC0) = iVar1;
    }
    if (*(s32*)(iVar5 + 0x2ACC) != 0) {
        u8 uStack_80[2];
        uStack_80[0] = 0x16;
        uStack_80[1] = 0;
        s32 iVar6 = 0;
        f32 fVar7 = 441.0f;
        do {
            if (D_0048F3D0 == 0) {
                FUN_00470fa8();
            }
            if (FUN_002af138(D_0048F3D0) != 0 && *(s32*)(iVar5 + 0x2450) != 0) {
                if (iVar6 < iVar1 &&
                    (*(u32*)(D_004E4910[D_004CD128 * 100] + 0x90C) + 2000U < D_004CD104 ||
                     (D_004CD124 & 4) != 0)) {
                    FUN_0031ef08(fVar7, 63.0f, param_1, uStack_80, 0);
                } else if (iVar6 < iVar2 && (D_004CD124 & 4) != 0) {
                    FUN_0031ef08(fVar7, 63.0f, param_1, uStack_80, 1);
                }
            }
            if (D_0048F3D0 == 0) {
                FUN_00470fa8();
            }
            f32 fVar3 = 13.5f;
            iVar6++;
            if (FUN_002af658(D_0048F3D0) != 0) {
                fVar3 = 11.0f;
            }
            fVar7 -= fVar3;
        } while (iVar6 < 6);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0031fdf0);
#endif

#ifdef NON_MATCHING
void FUN_0031fff0(void) {
    u8 auStack_60[16];
    if (D_004CD440 != 0) {
        f32 val = D_004E4A68[D_004CD128 * 100];
        if (val <= D_004CD390 * 0.7f || val <= 40.0f || FUN_00255da8() != 0) {
            D_00488654 = 0;
        } else {
            if ((s32)val == (s32)D_004CD390) {
                if (D_0048A2A0 == 0) {
                    D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
                }
                void* uVar3 = FUN_003fa808((void*)FUN_003fb1a8(D_0048A2A0, D_004B74B8));
                FUN_0045f378(D_004FF1C8, D_004B74C0, uVar3, (s32)D_004E4A68[D_004CD128 * 100]);
            } else {
                if (D_0048A2A0 == 0) {
                    D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
                }
                void* uVar3 = FUN_003fa808((void*)FUN_003fb1a8(D_0048A2A0, D_004B74B8));
                FUN_0045f378(D_004FF1C8, D_004B74A8, uVar3, (s32)D_004E4A68[D_004CD128 * 100], (s32)D_004CD390);
            }
            FUN_001a7660(D_004FF1C8, D_004FF3C8);
            FUN_003f4000(2);
            FUN_003f3c30();
            FUN_003f41e0(4);
            if ((D_004CD104 & 0x200) == 0) {
                FUN_00470e40(auStack_60, 0xB2, 0, 0xA2, 0xB4);
            } else {
                FUN_00470e40(auStack_60, 0xCC, 0, 0xB9, 0xB4);
            }
            FUN_003f4020(auStack_60);
            FUN_003f3d10(D_004FF3C8, 0x1CD, 0x69);
            if (D_0048A2A0 == 0) {
                D_0048A2A0 = FUN_003fb340(FUN_002bd148(5000));
            }
            s32 iVar1 = FUN_003fb1a8(D_0048A2A0, FUN_0028ace0(D_004E4A68[D_004CD128 * 100]));
            if (iVar1 != D_006EDE20) {
                D_00488654 = 100;
                D_006EDE20 = iVar1;
            }
            if (D_00488654 != 0) {
                D_00488654--;
                FUN_001a7728(D_004FF3C8);
                FUN_003f3d10(D_004FF3C8, 0x1CD, 0x80);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0031fff0);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320338);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320710);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003209d0);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320c08);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00320f28);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00321500);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00321758);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003219e0);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00321cf8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003221a0);

#ifdef NON_MATCHING
void FUN_00322668(s32 param_1) {
    u8 auStack_60[16];
    u8 auStack_50[16];
    if (*(s16*)(param_1 + 0x101E) != 0) {
        f32 fVar2 = 175.0f;
        u8 uVar1 = *(u8*)(param_1 + 0x2C0C);
        if (*(s16*)(param_1 + 0x61E) == 0) {
            fVar2 = 150.0f;
        }
        D_00487480 = 1;
        FUN_003f4000(1);
        FUN_003f3c30();
        FUN_003f41e0(2);
        FUN_00470e40(auStack_60, 0xED, 0x82, 0xB4, uVar1);
        FUN_0017a818(24.0f, 0.0f, 456.0f, 272.0f, auStack_50);
        FUN_003f3d88((void*)(param_1 + 0x101E), 0, (s32)fVar2, auStack_60, auStack_50, 1);
        D_00487480 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322668);
#endif

#ifdef NON_MATCHING
void FUN_00322760(void* param_1) {
    s32 iVar3 = (s32)param_1;
    if (*(s16*)(iVar3 + 0x61E) == 0) {
        D_006EDE30 = 0.0f;
    } else {
        FUN_0031ca18(param_1, 2, 0);
        if (D_006EDE30 == 0.0f) {
            D_006EDE70 = 0.0f;
            D_006EDE30 = 1.0f;
            if (*(s32*)(iVar3 + 0x2A98) != 0) {
                *(s32*)(iVar3 + 0x2A98) = 0;
            }
            if (*(s32*)(iVar3 + 0x2428) != 0) {
                *(s32*)(iVar3 + 0x2428) = 0;
            }
        } else {
            s32 uVar1 = (s32)FUN_0030c984(D_004CD110 * 20.0f);
            D_006EDE70 += (f32)uVar1 * 0.4f;
            if (255.0f < D_006EDE70) {
                D_006EDE70 = 255.0f;
            }
            u32 uVar2 = (s32)D_006EDE70 & 0xFF;
            if (*(u8*)(iVar3 + 0x2C0C) < uVar2) {
                uVar2 = *(u8*)(iVar3 + 0x2C0C);
            }
            u8 auStack_30[16];
            FUN_003f4000(2);
            FUN_003f3c30();
            FUN_003f41e0(2);
            FUN_00470e40(auStack_30, 0, 0xDC, 0x87, uVar2);
            FUN_003f4020(auStack_30);
            FUN_003f3d10((void*)(iVar3 + 0x61E), 0, 0x4C);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322760);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322900);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00322c08);

s32 FUN_00323008(void) {
    return 0 < D_004883E0;
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00323018);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00323fe8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00324380);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324388);

#ifdef NON_MATCHING
void FUN_00324840(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_006EDF2A = 0;
        D_006EDF3C = 0;
        D_006EDF3C = (u32*)FUN_0046fc98(0x18);
        D_006EDF40 = 0;
        D_006EDF44 = 0;
        D_006EDF3C[0] = 0;
        D_006EDF3C[1] = 0;
        D_006EDF3C[2] = (u32)D_006EDF3C;
        D_006EDF3C[3] = (u32)D_006EDF3C;
        FUN_0047ae48(D_006EDF48);
        D_006EDF88 = 0;
        D_006EDF88 = (u32*)FUN_0046fc98(0x18);
        D_006EDF8C = 0;
        D_006EDF90 = 0;
        D_006EDF88[0] = 0;
        D_006EDF88[1] = 0;
        D_006EDF88[2] = (u32)D_006EDF88;
        D_006EDF88[3] = (u32)D_006EDF88;
        FUN_003590a8(D_006EDF94);
        FUN_002283a8(D_006EDFBC);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324840);
#endif

void FUN_00324910(void) {
    FUN_00324840(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00324930);

#ifdef NON_MATCHING
void* FUN_00324950(void* param_1, const char* param_2, void* param_3, s32 param_4) {
    u32 uVar2 = FUN_003a3038(param_2);
    u32* puVar6 = (u32*)param_1;
    puVar6[1] = (u32)param_3;
    puVar6[2] = (u32)param_4;
    puVar6[0] = uVar2;
    D_006EE048[D_00488660++] = puVar6;
    puVar6[1] = puVar6[1] + puVar6[2] - 4;
    u32 uVar5 = 0;
    while (*(s32*)puVar6[1] == 0) {
        uVar5++;
        puVar6[2] -= 4;
        puVar6[1] -= 4;
        if (2 < uVar5) {
            break;
        }
    }
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324950);
#endif

void FUN_00324a18(u32 param_1) {
    D_006EE0C8[D_00488664++] = param_1;
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00324A40);

s32 FUN_00324a50(void* param_1, s32 param_2, s32 param_3) {
    FUN_00324aa0(param_1, param_2);
    if (param_3 != 0) {
        FUN_00324c00(param_1, (void*)param_2);
    }
    return param_2 + 0x20;
}

void FUN_00324aa0(void* param_1, s32 param_2) {
    FUN_00324ac0(param_1, param_2, param_2 + 0x20);
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_00324ac0(void* param_1, s32 param_2, s32 param_3) {
    param_3 -= 0x20;
    s32* piVar3 = (s32*)(param_3 + *(s32*)(param_2 + 0x10));
    s32* end3 = piVar3 + *(s32*)(param_2 + 0x14);
    for (; piVar3 != end3; piVar3++) {
        s32 off = *piVar3;
        *(s32*)(param_3 + off) = param_3 + *(s32*)(param_3 + off);
    }

    u32* puVar2 = (u32*)(param_3 + *(s32*)(param_2 + 0x18));
    u32* end2 = puVar2 + *(u16*)(param_2 + 0x1C);
    for (; puVar2 != end2; puVar2++) {
        s32* piVar = (s32*)*puVar2;
        u32** p = (u32**)D_006EE048;
        while ((s32)**p != *piVar) {
            p++;
        }
        *piVar = *(s32*)(*p)[1];
    }

    u32* puVar3 = end2;
    u32* end4 = puVar3 + *(u16*)(param_2 + 0x1E);
    for (; puVar3 != end4; puVar3++) {
        s32* piVar = (s32*)*puVar3;
        *piVar = D_006EE0C8[*piVar];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324ac0);
#endif

void FUN_00324c00(void* param_1, void* param_2) {
    void* uVar1 = FUN_002bb658();
    FUN_002bca70(uVar1, param_2, *(u32*)((u8*)param_2 + 0xC), 0);
}

void FUN_00324c38(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_006EE040 = 0;
    }
}

void FUN_00324c58(void) {
    FUN_00324c38(1, 0xFFFF);
}

#ifdef NON_MATCHING
void FUN_00324c78(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        u8* p = D_006EE1C8;
        FUN_001ce8e0(p, 2);
        *(s32*)(p + 0x2C) = -1;
        *(void**)(p + 0x24) = &D_00490CA8;
        FUN_00324950(D_006EE208, D_004B7690, p, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324c78);
#endif

void FUN_00324ce8(void) {
    FUN_00324c78(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324d08);

void FUN_00324f50(void* param_1, u32 param_2) {
    s32 iVar1 = (s32)param_1;
    *(void**)(iVar1 + 0x5C) = &D_00490CE0;
    FUN_003271e8(param_1);
    FUN_0039d2c8(*(s32*)(iVar1 + 0x940));
    if (*(s32*)(iVar1 + 0x940) != 0) {
        FUN_0039cf48(*(s32*)(iVar1 + 0x940), 3);
    }
    FUN_001ee918(param_1, 0);
    if ((param_2 & 1) != 0) {
        FUN_001eec70(param_1);
    }
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00324fc8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00325CD4);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00325cd8);

#ifdef NON_MATCHING
void FUN_00326e18(s32 param_1) {
    s32 iVar2;
    if (FUN_0024a2d0() == 0) {
        iVar2 = *(s32*)(param_1 + 0x908);
    } else {
        s32 p = FUN_0024a2d0();
        if (*(s32*)(p + 0x354) == 0) {
            s32 p2 = FUN_0024a2d0();
            bool bVar1 = false;
            if (*(s16*)(p2 + 0x22E) != 0 && *(s16*)(p2 + 0x22E) != -1) {
                bVar1 = ((*(s64*)(p2 + 0x48) << 0x1C) >> 0x20 & 0x1F) != 5;
            }
            if (bVar1) {
                s32 p3 = FUN_0024a2d0();
                f32 fVar6 = *(f32*)(p3 + 0x30) - *(f32*)(param_1 + 0x30);
                f32 fVar5 = *(f32*)(p3 + 0x34) - *(f32*)(param_1 + 0x34);
                f32 fVar4 = *(f32*)(p3 + 0x38) - *(f32*)(param_1 + 0x38);
                if (fVar6 * fVar6 + fVar5 * fVar5 + fVar4 * fVar4 < 400.0f) {
                    FUN_002379e0(D_004E4910[D_004CD128 * 100], 1);
                }
            }
        }
        iVar2 = *(s32*)(param_1 + 0x908);
    }
    if (iVar2 == 0 &&
        ((*(s32*)(param_1 + 0x8A4) == 0x12 || *(s32*)(param_1 + 0x8A4) == 0x11) &&
         *(s32*)(FUN_0024a430() + 0x920) == 0) &&
        *(s32*)(FUN_0024a430() + 0x480) != 0 &&
        (*(u64*)(*(s32*)(FUN_0024a430() + 0x480) + 0x260) & 0x10000000000ULL) != 0) {
        FUN_002379e0(D_004E4910[D_004CD128 * 100], 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00326e18);
#endif

#ifdef NON_MATCHING
void FUN_00326fd8(void* pedArg, s32 force) {
    CPed* ped = (CPed*)pedArg;
    CPlayerInfo* player = &((CPlayerInfo*)D_004E4910)[D_004CD128];
    CPed* playerPed = (CPed*)player->m_pPed;

    if (ped->m_nUnk93C > D_004CD104) {
        return;
    }
    if (ped->m_nUnk908 != 0) {
        return;
    }
    if (FUN_001fd9e0(ped) == 0) {
        return;
    }
    if (playerPed->m_nCurrentCops >= playerPed->m_nMaxCops && force == 0) {
        return;
    }

    CPedHostInfo* info = ped->GetPedHostInfo();
    s32 infoIdx = ((s32 (*)(CPedHostInfo*))info->m_vtable[2])(info);
    if (((*(u64*)(*(s32*)(D_00481960 + 8) + infoIdx * 0x40 + 0x28) >> 0x22) & 1) != 0) {
        return;
    }

    if (playerPed->m_nMaxCops != 0) {
        if (playerPed->m_apUnkC30[0] == 0) {
            ped->m_nUnk908 = 1;
            playerPed->m_nCurrentCops++;
            playerPed->m_apUnkC30[0] = ped;
        } else {
            for (s32 i = 1; i < (s32)playerPed->m_nMaxCops; i++) {
                if (playerPed->m_apUnkC30[i] == 0) {
                    ped->m_nUnk908 = 1;
                    playerPed->m_nCurrentCops++;
                    playerPed->m_apUnkC30[i] = ped;
                    break;
                }
            }
        }
    }

    if (ped->m_nUnk908 != 0) {
        CPedHostInfo* info2 = ped->GetPedHostInfo();
        info2->SetPartner(ped, 0, 1);
        FUN_003bc778(ped);
        ped->m_prevObjective = 0;
        FUN_003bb670(ped, 8, player->m_pPed);
        FUN_003bb3d8(ped, 0);
        ped->m_nCopsState = 0;
        ped->m_nPedFlags0 |= 0x80000004000ULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00326fd8);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003271e8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00327478);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00327740);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003279c8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00327d98);

#ifdef NON_MATCHING
void FUN_00328200(void* param_1) {
    switch (*(s32*)((u8*)param_1 + 0x928)) {
        case 0:
        case 6:
            FUN_00200238(param_1, 0x13);
            break;
        case 2:
        case 3:
        case 5:
            FUN_00200238(param_1, 0x19);
            break;
        case 1:
        case 4:
            FUN_00200238(param_1, 0x1B);
            break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328200);
#endif

#ifdef NON_MATCHING
void* FUN_00328278(void* param_1, s32 param_2) {
    FUN_0019a088(param_1, param_2, D_004B77A0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328278);
#endif

void FUN_003282a8(void* param_1, void* param_2) {
    u32* puVar1 = (u32*)FUN_0010a980(param_1, 4);
    *puVar1 = *(u16*)((u8*)param_2 + 8);
    FUN_0019a058(param_1, D_004B77A0);
    FUN_0010a520(param_1, -2);
}

#ifdef NON_MATCHING
s32 FUN_00328300(void* param_1) {
    s32 iVar2 = (s32)FUN_00109b90(param_1, 1);
    f32 uVar3 = FUN_00109b90(param_1, 2);
    f32 uVar4 = FUN_00109b90(param_1, 3);
    f32 uVar5 = FUN_00109b90(param_1, 4);
    f32 uVar6 = FUN_00109b90(param_1, 5);
    void* uVar1 = FUN_002bd148(0x8C);
    uVar1 = FUN_00406740(uVar3, uVar4, uVar5, uVar6, uVar1, iVar2);
    FUN_003282a8(param_1, uVar1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328300);
#endif

#ifdef NON_MATCHING
s32 FUN_003283d0(void* param_1) {
    void* lVar1 = FUN_00328278(param_1, 1);
    if (lVar1 == 0) {
        return 0;
    }
    if (FUN_00109a20(param_1, 2) == 0) {
        FUN_00109e80(FUN_00406bf8(lVar1), param_1);
        return 1;
    }
    f32 f = FUN_00109b90(param_1, 2);
    if (f > 1.0f) {
        f = 1.0f;
    }
    if (f < 0.0f) {
        f = 0.0f;
    }
    FUN_00406b90(f, lVar1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003283d0);
#endif

s32 FUN_003284b0(void* param_1) {
    void* lVar2 = FUN_00328278(param_1, 1);
    if (lVar2 != 0) {
        if (FUN_00109a20(param_1, 2) == 0) {
            FUN_00109e80((f32)FUN_00406b30(lVar2), param_1);
            return 1;
        }
        f32 fVar4 = FUN_00109b90(param_1, 2);
        FUN_00406ac8(lVar2, (s32)fVar4 & 0xFF);
    }
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_00328540(void* param_1) {
    void* lVar2 = FUN_00328278(param_1, 1);
    if (lVar2 != 0) {
        if (FUN_00109970(param_1, 2) == 1) {
            s32 lVar3 = FUN_00109be8(param_1, 2);
            FUN_00406c58(lVar2, lVar3 != 0);
            return 0;
        }
        u32 uVar4 = (u32)FUN_00406cc0(lVar2);
        FUN_00109e80((f32)uVar4, param_1);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328540);
#endif

#ifdef NON_MATCHING
s32 FUN_00328600(void* param_1) {
    void* lVar4 = FUN_00328278(param_1, 1);
    if (lVar4 == 0) {
        return 0;
    }
    if (FUN_00109a20(param_1, 2) == 0) {
        u8* pbVar2 = (u8*)FUN_002e0860(lVar4);
        FUN_00109e80((f32)(pbVar2[0] * 0x10000 + pbVar2[1] * 0x100 + pbVar2[2]), param_1);
        return 1;
    }
    s32 iVar1 = FUN_0021a520(param_1, 2) * 0x100 + 0xFF;
    u8 uStack_30[4];
    uStack_30[0] = (u8)((u32)iVar1 >> 24);
    uStack_30[1] = (u8)((u32)iVar1 >> 16);
    uStack_30[2] = (u8)((u32)iVar1 >> 8);
    uStack_30[3] = (u8)iVar1;
    FUN_002e07d8(lVar4, uStack_30);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328600);
#endif

s32 FUN_003286f8(void* param_1) {
    void* lVar1 = FUN_00328278(param_1, 1);
    if (lVar1 != 0) {
        if (FUN_00109a20(param_1, 2) == 0) {
            return 0;
        }
        f32 fVar3 = FUN_00109b90(param_1, 2);
        FUN_00406d20(lVar1, (s32)fVar3 & 0xFF);
    }
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_00328768(void* param_1) {
    void* lVar1 = FUN_00328278(param_1, 1);
    if (lVar1 != 0) {
        if (FUN_00109a78(param_1, 2) != 0) {
            FUN_00406d88(lVar1, FUN_00109c38(param_1, 2));
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328768);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003287D0);

void* FUN_003287d8(void* param_1, u8 param_2, u8 param_3, u8 param_4, u8 param_5) {
    u8* puVar1 = (u8*)param_1;
    puVar1[0] = param_2;
    puVar1[1] = param_3;
    puVar1[2] = param_4;
    puVar1[3] = param_5;
    return param_1;
}

#ifdef NON_MATCHING
void func_003287F0(f32* out1, f32* out2, f32* out3, f32 a, f32 b, f32 c) {
    if (b == 0.0f) {
        *out3 = c;
        *out2 = c;
        *out1 = c;
        return;
    }

    f32 t = a * (1.0f / 60.0f);
    s32 idx = (s32)FUN_0044a1e8(t);
    f32 frac = t - (f32)idx;
    f32 cOneMinusB = c * (1.0f - b);
    f32 cOneMinusFrac = c * (1.0f - b * frac);
    f32 cOneMinusInvFrac = c * (1.0f - b * (1.0f - frac));

    if ((u32)idx >= 5) {
        *out1 = c;
        *out2 = cOneMinusB;
        *out3 = cOneMinusFrac;
    } else if (idx == 0) {
        *out1 = c;
        *out2 = cOneMinusInvFrac;
        *out3 = cOneMinusB;
    } else if (idx == 1) {
        *out1 = cOneMinusFrac;
        *out2 = c;
        *out3 = cOneMinusB;
    } else if (idx == 2) {
        *out1 = cOneMinusB;
        *out2 = c;
        *out3 = cOneMinusInvFrac;
    } else if (idx == 3) {
        *out1 = cOneMinusB;
        *out2 = cOneMinusFrac;
        *out3 = c;
    } else {
        *out1 = cOneMinusInvFrac;
        *out2 = cOneMinusB;
        *out3 = c;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003287F0);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328970);

#ifdef NON_MATCHING
    struct UnalignedS32 { u8 pad[4]; s32 val; } __attribute__((packed));
    void FUN_00328978(void* param_1) {
        s32* piVar1 = D_006EDFF4;
        u32 uVar2 = (u32)D_006EDFF4[1] + 1;
        if (uVar2 < (u32)D_006EDFF4[2]) {
            *(s32*)(D_006EDFF4[1] * 4 + D_006EDFF4[0]) = ((UnalignedS32*)param_1)->val;
            piVar1[1] = (s32)uVar2;
        }
    }
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328978);
#endif

void FUN_003289b8(void) {}
void FUN_003289c0(void) {}
void FUN_003289c8(void) {}
void FUN_003289d0(void) {}
void FUN_003289d8(void) {}
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003289E0);
void FUN_003289f0(void) {}
#ifdef NON_MATCHING
void FUN_003289f8(Im3DVertex* v) {
    CVector pos;
    pos.x = v->m_fX;
    pos.y = v->m_fY;
    pos.z = v->m_fZ;
    (void)pos;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003289f8);
#endif
void FUN_00328a20(void) {}
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328A28);

#ifdef NON_MATCHING
void FUN_00328a48(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        D_006EE250 = 0xB;
        D_006EE218 = 0x3D;
        D_006EE248 = 10;
        D_006EE258 = 0xD;
        D_006EE260 = 0xC;
        D_006EE268 = 0x13;
        D_006EE270 = 0x14;
        D_006EE278 = 4;
        D_006EE280 = 0x3C;
        D_006EE288 = 0x3E;
        D_006EE290 = 0x3A;
        D_006EE298 = 0x39;
        D_006EE220 = 0xF;
        D_006EE228 = 6;
        D_006EE230 = 7;
        D_006EE238 = 8;
        D_006EE240 = 9;
        D_0072A5CC = D_004B7958;
        D_0072A5AC = D_004B7978;
        D_0072A5B0 = D_004B7988;
        D_0072A5B8 = D_004B79C0;
        D_0072A684 = D_004B7948;
        D_0072A5BC = D_004B79D8;
        D_0072A5C0 = D_004B79F8;
        D_0072A5A8 = D_004B7968;
        D_0072A5DC = D_004B7A08;
        D_0072A5E0 = D_004B7A18;
        D_0072A5B4 = D_004B79A0;
        D_0072A5A0 = D_004B7A28;
        D_0072A680 = D_004B7A38;
        D_0072A5C4 = D_004B79E8;
        D_0072A688 = D_004B7A50;
        D_0072A678 = D_004B7A60;
        D_0072A674 = D_004B7A70;
        D_006EE2A0 = 0x3F;
        D_006EE2A8 = 0x38;
        D_006EE2B0 = 0x37;
        D_006EE2B8 = 0x1A;
        D_006EE2C0 = 0x40;
        D_006EE2C8 = 0x41;
        D_0072A694 = D_004B7B00;
        D_0072A68C = D_004B7A90;
        D_0072A670 = D_004B7AA8;
        D_0072A66C = D_004B7AC0;
        D_0072A5F8 = D_004B7AD0;
        D_0072A690 = D_004B7AE8;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328a48);
#endif

void FUN_00328cd8(void) {
    FUN_00328a48(1, 0xFFFF);
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328CF8);
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00328D88);

#ifdef NON_MATCHING
s32 FUN_00328e68(s32 param_1, void* param_2) {
    FUN_0019b478(param_2);
    void* uVar3 = FUN_00288440(FUN_002bd148(0x60));
    u8* puVar2 = (u8*)FUN_002bd178(0x140);
    u8* puVar5 = &D_00488678;
    u8* puVar4 = puVar2;
    for (s32 i = 9; i >= 0; i--) {
        u32 uVar7 = *(u32*)(puVar5 + 0xC);
        u8 uVar1 = *puVar5;
        *(u32*)(puVar4 + 0) = 0;
        *(u32*)(puVar4 + 4) = 0;
        *(u32*)(puVar4 + 8) = 0;
        puVar5 += 0x18;
        *(u32*)(puVar4 + 0xC) = uVar7;
        puVar4[0x11] = uVar1;
        puVar4[0x10] = 0x11;
        puVar4 += 0x20;
    }
    s32 iVar6 = (s32)uVar3;
    *(u8**)(iVar6 + 0x38) = puVar2;
    *(u8*)(iVar6 + 0x34) = 10;
    f32 pos[3];
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    FUN_0031a1c0(2.0f, uVar3, pos);
    f32 bmin[3];
    bmin[0] = -0.5f;
    bmin[1] = -0.5f;
    bmin[2] = -1.2f;
    f32 bmax[3];
    bmax[0] = 0.5f;
    bmax[1] = 0.5f;
    bmax[2] = 1.2f;
    FUN_001aa8a0(iVar6 + 0x10, bmin, bmax);
    *(u8*)(iVar6 + 0x37) = 0;
    *(s32*)(param_1 + 0x40) = iVar6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328e68);
#endif

#ifdef NON_MATCHING
void* FUN_00328fe8(CPedModelInfo* mi, void* clump) {
    if (mi->m_hitColModel == 0) {
        FUN_00328e68((s32)mi, clump);
        return mi->m_hitColModel;
    }

    RwObject* rwObj = (RwObject*)clump;
    RpHAnimHierarchy* hier = (RpHAnimHierarchy*)FUN_0019b478(clump);
    CMatrix invMat;
    FUN_002c0bd8(&invMat, &((RwFrame*)rwObj->parent)->modelling);
    CColSphere* spheres = mi->m_hitColModel->m_pSpheres;
    CColNodeInfo* nodeInfo = D_00488670;

    for (s32 i = 0; i < 10; i++) {
        CMatrix mat = invMat;
        s32 boneId = FUN_003a8270(nodeInfo[i].m_nPedNode);
        s32 idx = FUN_0024e880(hier, boneId);
        u8* mats = FUN_0024e878(hier);
        FUN_002c0988(&mat, mats + idx * 0x40, 1);

        CVector pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        FUN_00175338(&pos, &pos, 1, &mat);

        CVector center;
        center.x = pos.x + nodeInfo[i].m_fX;
        center.y = pos.y;
        center.z = pos.z + D_00488680[i * 6];
        spheres[i].m_vecCenter = center;
    }
    return mi->m_hitColModel;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00328fe8);
#endif

#ifdef NON_MATCHING
void* FUN_003291b8(CPedModelInfo* mi, void* clump) {
    if (mi->m_hitColModel == 0) {
        FUN_00328e68((s32)mi, clump);
    }

    RpHAnimHierarchy* hier = (RpHAnimHierarchy*)FUN_0019b478(clump);
    CColSphere* spheres = mi->m_hitColModel->m_pSpheres;

    for (s32 i = 0; i < 10; i++) {
        CVector pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        s32 boneId = FUN_003a8270(D_00488670[i].m_nPedNode);
        s32 idx = FUN_0024e880(hier, boneId);
        u8* mats = FUN_0024e878(hier);
        FUN_00175338(&pos, &pos, 1, mats + idx * 0x40);

        CVector center;
        center.x = pos.x + D_00488670[i].m_fX;
        center.y = pos.y;
        center.z = pos.z + D_00488670[i].m_fZ;
        spheres[i].m_vecCenter = center;
    }
    return mi->m_hitColModel;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003291b8);
#endif

#ifdef NON_MATCHING
u8 FUN_00329330(s32 param_1, u8* param_2) {
    u8 bVar1 = *(u8*)(param_1 + 0x46) + 1;
    *(u8*)(param_1 + 0x46) = bVar1;
    if (bVar1 >= *(u8*)(param_1 + 0x47) ||
        (FUN_003b5130(FUN_00471400()) != 0 && FUN_003b6b18(FUN_00471400()) != 0)) {
        *(u8*)(param_1 + 0x46) = 0;
    }
    for (s32 i = 0; i < 6; i++) {
        u32 col;
        if (*(u8*)(param_1 + 0x47) == 0) {
            FUN_003287d8(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            col = FUN_00329668(param_1, *(u8*)(param_1 + 0x46), i);
        }
        *(u32*)param_2 = col;
        param_2 += 4;
    }
    return *(u8*)(param_1 + 0x46);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329330);
#endif

#ifdef NON_MATCHING
void FUN_00329458(s32 param_1, s32 param_2, u8* param_3) {
    for (s32 i = 0; i < 6; i++) {
        u32 col;
        if (*(u8*)(param_1 + 0x47) == 0) {
            FUN_003287d8(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            col = FUN_00329668(param_1, param_2, i);
        }
        *(u32*)param_3 = col;
        param_3 += 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329458);
#endif

#ifdef NON_MATCHING
void FUN_00329540(s32 param_1, s32 param_2, u8* param_3) {
    for (s32 i = 0; i < 6; i++) {
        u32 col;
        if (*(u8*)(param_1 + 0x47) == 0) {
            FUN_003287d8(&col, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            col = FUN_00329708(param_1, param_2, i);
        }
        *(u32*)param_3 = col;
        param_3 += 4;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329540);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_00329628);

void FUN_00329630(s32 param_1, s32 param_2) {
    u8* pbVar1 = (u8*)(param_1 + 0xB8);
    for (s32 i = 5; i >= 0; i--) {
        if (*(s32*)(pbVar1 - 4) != 0) {
            *(u32*)(*(s32*)(pbVar1 - 4) + 4) = *(u32*)(*pbVar1 * 4 + param_2);
        }
        pbVar1 += 8;
    }
}

#ifdef NON_MATCHING
u32 FUN_00329668(s32 param_1, s32 param_2, s32 param_3) {
    u8 bVar1 = *(u8*)(param_1 + param_3 + param_2 * 4 + 0x49);
    u8* puVar2;
    if (bVar1 < 0xF0) {
        if (D_0048F04C == 0) {
            FUN_0046ff70();
        }
        puVar2 = (u8*)(*(s32*)(D_0048F04C + 0xC) + (u32)bVar1 * 3);
    } else {
        puVar2 = (u8*)(param_1 + (u32)bVar1 * 3 - 0x237);
    }
    return (0xFFU << 24) | (puVar2[2] << 16) | (puVar2[1] << 8) | puVar2[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329668);
#endif

#ifdef NON_MATCHING
u32 FUN_00329708(s32 param_1, s32 param_2, s32 param_3) {
    u8 bVar1 = *(u8*)(param_1 + param_3 + param_2 * 4 + 0x89);
    u8* puVar2;
    if (bVar1 < 0xF0) {
        if (D_0048F04C == 0) {
            FUN_0046ff70();
        }
        puVar2 = (u8*)(*(s32*)(D_0048F04C + 0xC) + (u32)bVar1 * 3);
    } else {
        puVar2 = (u8*)(param_1 + (u32)bVar1 * 3 - 0x237);
    }
    return (0xFFU << 24) | (puVar2[2] << 16) | (puVar2[1] << 8) | puVar2[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329708);
#endif

void FUN_003297a8(s32 param_1, u32 param_2) {
    *(u32*)(param_1 + 0xC) = param_2;
}

#ifdef NON_MATCHING
void FUN_003297b0(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        u8* p = D_006EE2E0;
        FUN_001ce8e0(p, 7);
        *(s32*)(p + 0x2C) = -1;
        *(void**)(p + 0x24) = &D_00490D70;
        *(u32*)(p + 0x40) = 0;
        FUN_00324950(D_006EE3E0, D_004B7C58, p, 0x28);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003297b0);
#endif

void FUN_00329820(void) {
    FUN_003297b0(1, 0xFFFF);
}

#ifdef NON_MATCHING
void FUN_00329840(s32 param_1, void* param_2) {
    D_006EE450 = param_2;
    s32* piVar1 = (s32*)FUN_002bd178(param_1 * 0x70 + 0x10);
    *piVar1 = param_1;
    s32* piVar2 = piVar1 + 4;
    for (s32 i = param_1 - 1; i != -1; i--) {
        piVar2[0x1A] = 0;
        piVar2[0x1B] = 0;
        piVar2 += 0x1C;
    }
    D_00488760 = (s32)(piVar1 + 4);
    D_004CD588 = param_1;
    D_004CD58C = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329840);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_003298D0);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_003298d8);

void FUN_00329c00(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        u8* p = D_006EE3F0;
        *(u32*)(p + 0x68) = 0;
        *(u32*)(p + 0x6C) = 0;
    }
}

void FUN_00329c28(void) {
    FUN_00329c00(1, 0xFFFF);
}

#ifdef NON_MATCHING
const char* FUN_00329c48(s32 param_1) {
    const char* s = *(const char**)(param_1 + 0xA8);
    return s ? s : D_004B7C88;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329c48);
#endif

#ifdef NON_MATCHING
void* FUN_00329c68(void* param_1) {
    FUN_00120dc8();
    u8* p = (u8*)param_1;
    p[0x95] = 0;
    p[0x96] = 0;
    *(void**)(p + 0x28) = &D_00490DA8;
    FUN_0032a040(param_1, 0);
    return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329c68);
#endif

u8 FUN_00329cb0(s32 param_1) {
    return *(u8*)(param_1 + 8);
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_00329cb8);

#ifdef NON_MATCHING
void FUN_0032a040(void* param_1, s32 param_2) {
    FUN_00123250();
    s32 iVar5 = (s32)param_1;
    *(u8*)(iVar5 + 0x94) = 0xFF;
    *(u32*)(iVar5 + 0x5C) = 0;
    *(u32*)(iVar5 + 0x60) = 0;
    *(u32*)(iVar5 + 8) &= ~0x8000;
    FUN_0045cfb8((void*)(iVar5 + 0x2C), 0, 0x30);
    if (param_2 == 0) {
        FUN_0045cfb8((void*)(iVar5 + 100), 0xFF, 0x30);
    }
    FUN_00125568(param_1);
    s32 iVar1 = *(s32*)(iVar5 + 0xC);
    if (iVar1 != 0 && (*(u64*)(iVar1 + 0x48) & 0xE) == 6) {
        typedef void* (*Fn70)(void*);
        void* uVar3 = (*(Fn70)(*(s32*)(*(s32*)(iVar1 + 0x5C) + 0x70)))((void*)iVar1);
        if (FUN_00125f78(uVar3) == 1) {
            *(u32*)(iVar5 + 8) &= ~0x100;
            return;
        }
    }
    *(u32*)(iVar5 + 8) &= ~0x1000;
    *(u32*)(iVar5 + 8) &= ~0x100;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032a040);
#endif

#ifdef NON_MATCHING
static inline void UpdateClipPair(u32* flags, s32 first, s32 second, u32 negBitIndex, u32 posBitIndex) {
    bool firstNeg = first < -27;
    bool firstPos = first >= 28;
    bool secondNeg = second < -27;
    bool secondPos = second >= 28;

    if (firstNeg) {
        u32 bit = 1u << negBitIndex;
        flags[2] |= bit;
        if (!secondNeg) {
            flags[1] |= bit;
        }
    } else if (firstPos) {
        u32 bit = 1u << posBitIndex;
        flags[2] |= bit;
        if (!secondPos) {
            flags[1] |= bit;
        }
    }
    if (secondNeg && !firstNeg) {
        flags[0] |= 1u << negBitIndex;
    }
    if (secondPos && !firstPos) {
        flags[0] |= 1u << posBitIndex;
    }
}

void FUN_0032a130(void* unused, u32* flags, s32 a, s32 b, s32 c, s32 d,
                  u32 negBitA, u32 posBitA, u32 negBitB, u32 posBitB) {
    UpdateClipPair(flags, a, c, negBitA, posBitA);
    UpdateClipPair(flags, b, d, negBitB, posBitB);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032a130);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032a288);

#ifdef NON_MATCHING
void FUN_0032aa78(void* param_1, void* param_2) {
    u32* puVar1 = (u32*)param_1;
    puVar1[0] = 0x437F0000;
    *(u8*)(puVar1 + 2) = *(u8*)(D_00481960 + 0x1C);
    FUN_0032a040(param_1, 0);
    FUN_00122cc0(param_1, param_2,
                 (*(u64*)(*(s32*)(D_00481960 + 8) + *(u8*)(puVar1 + 2) * 0x40 + 0x28) >> 0x15) & 0x1F);
    FUN_00121688(param_1, param_2, 0, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032aa78);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032ab20);

#ifdef NON_MATCHING
void FUN_0032af08(void* param_1, void* param_2, void* param_3) {
    u32 uVar5 = 1;
    FUN_00122f08(param_1, param_3);
    s32 iVar6 = (s32)param_1;
    s32 iVar4 = *(s32*)(D_00481960 + 8) + *(u8*)(iVar6 + 8) * 0x40;
    s32 iVar1 = FUN_001244f8(iVar4);
    u8 unaff_s3 = 0;
    while (true) {
        if (iVar1 <= (s32)uVar5) {
            u32 uVar2 = FUN_001244f8(iVar4);
            if (uVar5 == uVar2) {
                s32 tmp = (s32)FUN_001244a0(iVar4, 0);
                uVar5 = 0;
                unaff_s3 = *(u8*)(tmp + 0xC);
            }
            *(void**)(iVar6 + 0x14) = FUN_001244a0(iVar4, uVar5);
            *(void**)(iVar6 + 0x14) = FUN_001244a0(iVar4, uVar5);
            FUN_0032c130(param_1, param_3);
            typedef void (*FnC)(void*, u32, void*, s32, s32, s32, s32);
            (*(FnC)(*(s32*)(*(s32*)(iVar6 + 0x28) + 0xC)))(param_1, unaff_s3, param_3, 4, 1, 0, 0);
            return;
        }
        if ((*(u32*)(iVar6 + 0x5C) & (1 << (uVar5 & 0x1F))) != 0) {
            s32 tmp = (s32)FUN_001244a0(iVar4, uVar5);
            unaff_s3 = *(u8*)(tmp + 0xC);
            *(void**)(iVar6 + 0x14) = FUN_001244a0(iVar4, uVar5);
            *(void**)(iVar6 + 0x14) = FUN_001244a0(iVar4, uVar5);
            FUN_0032c130(param_1, param_3);
            typedef void (*FnC)(void*, u32, void*, s32, s32, s32, s32);
            (*(FnC)(*(s32*)(*(s32*)(iVar6 + 0x28) + 0xC)))(param_1, unaff_s3, param_3, 4, 1, 0, 0);
            return;
        }
        uVar5++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032af08);
#endif

#ifdef NON_MATCHING
s32 FUN_0032b020(s32 param_1, u8 param_2, s32 param_3, s32 param_4, s8* param_5) {
    u8 bVar2 = *(u8*)(param_4 + param_1 + 99);
    u32 uVar4 = bVar2;
    if (bVar2 == 0xFF) {
        uVar4 = 0;
    }
    u32 uVar1 = (*(u8*)(param_3 + 3) + uVar4) % 0xFF;
    u32 uVar3 = param_2;
    uVar4 = (*(u8*)(param_3 + 2) + uVar4) % 0xFF;
    if (uVar1 < uVar4) {
        if (uVar3 < uVar1) {
            *param_5 = (s8)(param_2 - (s8)uVar4 - 1);
            return 1;
        }
        if (uVar3 < uVar4) {
            return 0;
        }
    } else {
        if (uVar3 < uVar4) {
            return 0;
        }
        if (uVar1 <= uVar3) {
            return 0;
        }
    }
    *param_5 = (s8)(param_2 - (s8)uVar4);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b020);
#endif

#ifdef NON_MATCHING
void FUN_0032b0c8(s32 param_1, u32 param_2, u32 param_3) {
    u16* puVar2 = (u16*)(param_1 + 0x2C) + param_2 / 5;
    u32 uVar1 = (param_2 % 5) * 3;
    u32 mask = (u16)(7 << uVar1);
    *puVar2 = (*puVar2 & ~mask) | ((param_3 & 0xFFFF) << uVar1);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b0c8);
#endif

u32 FUN_0032b120(s32 param_1, u32 param_2) {
    u16* puVar2 = (u16*)((u8*)param_1 + (param_2 / 5) * 2);
    return (*(u16*)((u8*)puVar2 + 0x2C) >> ((param_2 % 5) * 3)) & 7;
}

#ifdef NON_MATCHING
u32 FUN_0032b160(void* param_1, s8* param_2, u32 param_3) {
    param_3 &= 0xFFFF;
    if (*param_2 == 0x14) {
        return 1;
    }
    u32 uVar1;
    switch (param_2[1]) {
        case 0:
            return param_3 == 1;
        case 1:
            return param_3 == 3;
        case 2:
            return param_3 == 5;
        case 3:
            return param_3 == 7;
        case 4:
            uVar1 = 1;
            break;
        case 5:
            return param_3 == 0;
        case 6:
            return ((param_3 >> 2) ^ 1) & 1;
        case 7:
            uVar1 = 7;
            break;
        default:
            return 0;
    }
    return (param_3 == uVar1 || param_3 == 5) ? 1 : 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b160);
#endif

#ifdef NON_MATCHING
s32 FUN_0032b220(s32 param_1, u32 param_2, s32 param_3) {
    u32 uVar4 = 1;
    s32 iVar5 = 0;
    u8 bVar1 = *(u8*)(param_1 + 8);
    s32 iVar2 = *(s32*)(D_00481960 + 8);
    if (1 < param_2) {
        do {
            s32 iVar3 = (s32)FUN_001244a0(iVar2 + bVar1 * 0x40, uVar4);
            uVar4++;
            iVar5 += *(u8*)(iVar3 + 0xD);
        } while (uVar4 < param_2);
    }
    return iVar5 + param_3;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b220);
#endif

#ifdef NON_MATCHING
void FUN_0032b2b8(void* param_1, u32 param_2) {
    s32 iVar2 = FUN_0032b220((s32)param_1, param_2, 0);
    s32 iVar3 = (s32)FUN_001244a0(*(s32*)(D_00481960 + 8) + *(u8*)((s32)param_1 + 8) * 0x40, param_2);
    u8 bVar1 = *(u8*)(iVar3 + 0xD);
    if (bVar1 != 0) {
        for (s32 i = 0; i < (s32)bVar1; i++) {
            FUN_0032b0c8((s32)param_1, iVar2 + i, 0);
        }
    }
    *(u8*)((s32)param_2 + (s32)param_1 + 99) = 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b2b8);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032b368);

#ifdef NON_MATCHING
u32 FUN_0032bb80(s32 param_1, void* param_2) {
    s32 iVar1 = *(s32*)(param_1 + 0xC);
    s32 iVar5 = *(s32*)(D_00481960 + 8) + *(u8*)(param_1 + 8) * 0x40;
    if (iVar1 == 0) {
        return 5;
    }
    bool bVar2 = true;
    if ((*(u64*)(iVar1 + 0x48) & 0xE) == 6) {
        if (*(s32*)(iVar1 + 0x8C4) == 0x3A || *(s32*)(iVar1 + 0x8C4) == 0x39) {
            bVar2 = false;
        }
    }
    u64 uVar3 = *(u64*)(iVar5 + 0x28);
    u32 bits = (u32)(uVar3 >> 0x10) & 7;
    if (bits == 4) {
        if (FUN_0023ad18(param_2) == 0) {
            return 2;
        }
        bVar2 = false;
    } else if (bits == 5) {
        bVar2 = false;
    }
    return bVar2 ? bits : 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032bb80);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032bc90);
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032C128);

void FUN_0032c130(void* param_1, void* param_2) {
    typedef s32 (*Fn8)(void*);
    s32 iVar1 = (*(Fn8)(*(s32*)(*(s32*)((s32)param_1 + 0x28) + 8)))(param_1);
    struct AnimEntry32 { u64 d[4]; };
    AnimEntry32 entry = *(AnimEntry32*)FUN_00120d50(*(s32*)(D_00481960 + 8) + iVar1 * 0x40, param_2);
    FUN_00123600(*(f32*)((u8*)&entry + 4), param_1);
}

s32 FUN_0032c1b0(void* param_1, s32 param_2, s32 param_3, void* param_4) {
    s32 iVar2 = (s32)FUN_001244a0(param_2, param_3);
    u8 cVar1 = *(u8*)(iVar2 + 0xC);
    if ((cVar1 == *(u8*)(D_00481960 + 0x23) || cVar1 == *(u8*)(D_00481960 + 0x22) ||
         cVar1 == *(u8*)(D_00481960 + 0x24) || cVar1 == *(u8*)(D_00481960 + 0x25)) &&
        FUN_0020c310(param_4) != 0 && FUN_0023ad18(param_4) == 0) {
        return 0xC;
    }
    return FUN_00123d88(param_1, (void*)param_2, (void*)param_3, param_4);
}

void FUN_0032c278(void* param_1) {
    FUN_0032a040(param_1, 0);
}

void FUN_0032c298(s32 param_1) {
    s32 iVar1 = *(s32*)(param_1 + 4);
    if (iVar1 != 0) {
        *(u32*)(iVar1 + 8) |= 2;
        *(u32*)(*(s32*)(param_1 + 4) + 8) |= 8;
        *(u32*)(*(s32*)(param_1 + 4) + 8) |= 4;
    }
}

#ifdef NON_MATCHING
s32 FUN_0032c2d8(void* param_1) {
    FUN_00254b90(param_1, (s32)param_1 + 0x10, 2, D_0050DEF8);
    s32 iVar1 = (s32)FUN_00471788(D_00487A94, D_0050DEF8[0]);
    if (D_0050DEF8[1] != 0) {
        *(u64*)(iVar1 + 0x1D8) |= 0x40ULL;
    } else {
        *(u64*)(iVar1 + 0x1D8) &= ~0x40ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c2d8);
#endif

#ifdef NON_MATCHING
s32 FUN_0032c358(void* param_1) {
    FUN_00254b90(param_1, (s32)param_1 + 0x10, 2, D_0050DEF8);
    void* uVar1 = FUN_00471788(D_00487A94, D_0050DEF8[0]);
    typedef void* (*Fn70)(void*);
    typedef void (*Fn18)(void*, void*, void*, s32);
    void* uVar4 = (*(f32*)&D_0050DEF8[1] == -1.0f) ? 0 : FUN_00471788(D_00487A94, D_0050DEF8[1]);
    void* uVar2 = (*(Fn70)(*(s32*)(*(s32*)((s32)uVar1 + 0x5C) + 0x70)))(uVar1);
    (*(Fn18)(*(s32*)(*(s32*)((s32)uVar2 + 0x28) + 0x18)))(uVar2, uVar1, uVar4, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c358);
#endif

#ifdef NON_MATCHING
s32 FUN_0032c438(void* param_1) {
    s32 iVar5 = (s32)param_1;
    FUN_00254b90(param_1, iVar5 + 0x10, 1, D_0050DEF8);
    void* lVar4 = FUN_00471788(D_00487A94, D_0050DEF8[0]);
    bool bVar2 = false;
    if (lVar4 != 0) {
        bVar2 = *(s32*)((s32)lVar4 + 0x8C4) == 0x11;
    }
    if (*(s8*)(iVar5 + 0x20C) != 0) {
        bVar2 = !bVar2;
    }
    u16 uVar1 = *(u16*)(iVar5 + 0x206);
    if (uVar1 == 0) {
        *(u8*)(iVar5 + 0x209) = bVar2;
    } else {
        *(u16*)(iVar5 + 0x206) = uVar1 - 1;
        if (uVar1 < 9) {
            *(u8*)(iVar5 + 0x209) = (*(s8*)(iVar5 + 0x209) != 0) && bVar2;
        } else {
            *(u8*)(iVar5 + 0x209) = (*(s8*)(iVar5 + 0x209) != 0) || bVar2;
            if (*(u16*)(iVar5 + 0x206) < 0x15) {
                *(u16*)(iVar5 + 0x206) = 0;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c438);
#endif

#ifdef NON_MATCHING
s32 FUN_0032c518(void* param_1) {
    s32 iVar8 = (s32)param_1;
    FUN_00254b90(param_1, iVar8 + 0x10, 1, D_0050DEF8);
    void* lVar6 = FUN_00471788(D_00487A94, D_0050DEF8[0]);
    bool bVar2 = false;
    if (lVar6 != 0) {
        typedef s32 (*Fn70)(void*);
        s32 iVar5 = (*(Fn70)(*(s32*)(*(s32*)((s32)lVar6 + 0x5C) + 0x70)))(lVar6);
        if ((*(u32*)(iVar5 + 8) >> 9 & 1) != 0) {
            iVar5 = (*(Fn70)(*(s32*)(*(s32*)((s32)lVar6 + 0x5C) + 0x70)))(lVar6);
            if (*(s32*)(iVar5 + 0xC) != 0) {
                iVar5 = (*(Fn70)(*(s32*)(*(s32*)((s32)lVar6 + 0x5C) + 0x70)))(lVar6);
                if ((*(u64*)(*(s32*)(iVar5 + 0xC) + 0x48) & 0xE) == 6) {
                    bVar2 = true;
                }
            }
        }
    }
    if (*(s8*)(iVar8 + 0x20C) != 0) {
        bVar2 = !bVar2;
    }
    u16 uVar1 = *(u16*)(iVar8 + 0x206);
    if (uVar1 == 0) {
        *(u8*)(iVar8 + 0x209) = bVar2;
    } else {
        *(u16*)(iVar8 + 0x206) = uVar1 - 1;
        if (uVar1 < 9) {
            *(u8*)(iVar8 + 0x209) = (*(s8*)(iVar8 + 0x209) != 0) && bVar2;
        } else {
            *(u8*)(iVar8 + 0x209) = (*(s8*)(iVar8 + 0x209) != 0) || bVar2;
            if (*(u16*)(iVar8 + 0x206) < 0x15) {
                *(u16*)(iVar8 + 0x206) = 0;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c518);
#endif

#ifdef NON_MATCHING
s32 FUN_0032c670(void* param_1) {
    s32 iVar8 = (s32)param_1;
    FUN_00254b90(param_1, iVar8 + 0x10, 1, D_0050DEF8);
    void* lVar6 = FUN_00471788(D_00487A94, D_0050DEF8[0]);
    bool bVar2 = false;
    if (lVar6 != 0) {
        typedef s32 (*Fn70)(void*);
        s32 iVar5 = (*(Fn70)(*(s32*)(*(s32*)((s32)lVar6 + 0x5C) + 0x70)))(lVar6);
        if ((*(u32*)(iVar5 + 8) >> 10 & 1) != 0) {
            iVar5 = (*(Fn70)(*(s32*)(*(s32*)((s32)lVar6 + 0x5C) + 0x70)))(lVar6);
            if (*(s32*)(iVar5 + 0xC) != 0) {
                iVar5 = (*(Fn70)(*(s32*)(*(s32*)((s32)lVar6 + 0x5C) + 0x70)))(lVar6);
                if ((*(u64*)(*(s32*)(iVar5 + 0xC) + 0x48) & 0xE) == 6) {
                    bVar2 = true;
                }
            }
        }
    }
    if (*(s8*)(iVar8 + 0x20C) != 0) {
        bVar2 = !bVar2;
    }
    u16 uVar1 = *(u16*)(iVar8 + 0x206);
    if (uVar1 == 0) {
        *(u8*)(iVar8 + 0x209) = bVar2;
    } else {
        *(u16*)(iVar8 + 0x206) = uVar1 - 1;
        if (uVar1 < 9) {
            *(u8*)(iVar8 + 0x209) = (*(s8*)(iVar8 + 0x209) != 0) && bVar2;
        } else {
            *(u8*)(iVar8 + 0x209) = (*(s8*)(iVar8 + 0x209) != 0) || bVar2;
            if (*(u16*)(iVar8 + 0x206) < 0x15) {
                *(u16*)(iVar8 + 0x206) = 0;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c670);
#endif

#ifdef NON_MATCHING
s32* FUN_0032c7c8(s32 param_1) {
    s32* piVar1 = D_006EE468;
    s32 i = 0;
    do {
        if (*piVar1 == param_1) {
            return piVar1;
        }
        i++;
        piVar1 += 0x85;
    } while (i != 0x20);
    return D_006EE468;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c7c8);
#endif

void FUN_0032c800(s32 param_1) {
    s32* piVar2 = D_006EE468;
    for (s32 i = 0; i != 0x20; i++) {
        if (*piVar2 == 0) {
            *piVar2 = param_1;
            piVar2[1] = param_1 - 1;
            piVar2[2] = 0;
            piVar2[3] = FUN_0046c138(param_1 - 1, 0, 2);
            FUN_0046c138(piVar2[1], 0, 0);
            piVar2[4] = 1;
            return;
        }
        piVar2 += 0x85;
    }
}

#ifdef NON_MATCHING
s32 FUN_0032c890(const char* pathIn, const char* mode) {
    if (D_00488768 == 0) {
        FUN_0046a530(0);
        FUN_0046cea0();
        FUN_0046bcf8();
        D_00488768 = 1;
    }
    if (FUN_00462178(mode, D_004B7D48) != 0) {
        __asm__("break 0");
    }

    u32 flags = 0;
    if (FUN_0045d27c(mode, 'w') != 0) {
        flags = 0x602;
    }
    if (FUN_0045d27c(mode, 'r') != 0) {
        flags = 1;
    }

    char path[1024];
    const char* openPath = pathIn;
    if (FUN_00462178(pathIn, D_004B7D50) != 0) {
        const char* runData = FUN_00462178(pathIn, D_004B7D58);
        if (runData == 0) {
            FUN_0045d568(path, pathIn);
        } else {
            FUN_0045f378((u8*)path, D_004B7D60, runData + 7);
        }
        FUN_0045d14c(path, D_004B7D40);
        for (char* p = path + 7; *p != '\0'; p++) {
            char c = *p;
            if ((D_004CB271[(s32)c] & 2) != 0) {
                c -= 0x20;
            }
            if (c == '/') {
                c = '\\';
            }
            *p = c;
        }
        openPath = path;
    }

    s32 fd = FUN_0046bd30(openPath, flags);
    if (fd < 0) {
        return 0;
    }
    s32 streamId = fd + 1;
    D_006EE460++;
    FUN_0032c800(streamId);
    return streamId;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032c890);
#endif

#ifdef NON_MATCHING
s32 FUN_0032ca40(s32 param_1) {
    s32* uVar1 = FUN_0032c7c8(param_1);
    D_006EE460--;
    FUN_0046bfc0(uVar1[1]);
    FUN_0045cfb8(uVar1, 0, 0x214);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032ca40);
#endif

#ifdef NON_MATCHING
u32 FUN_0032ca98(void* dstBase, s32 count, s32 elemSize, s32 streamId) {
    StreamBuffer* stream = (StreamBuffer*)FUN_0032c7c8(streamId);
    u32 startPos = stream->m_nPos;
    u32 endPos = startPos + (u32)(count * elemSize);
    if (endPos > stream->m_nEnd) {
        endPos = stream->m_nEnd;
    }
    u32 remaining = endPos - startPos;
    u8* dst = (u8*)dstBase;

    if (stream->m_bRefill != 0) {
        stream->m_bRefill = 0;
        FUN_0046c378(stream->m_nHandle, stream->m_Buffer, 0x200);
    }

    if ((startPos >> 9) != (endPos >> 9)) {
        u32 offsetInBlock = startPos & 0x1FF;
        u32 chunk = 0x200 - offsetInBlock;
        if (remaining < chunk) {
            chunk = remaining;
        }
        remaining -= chunk;
        FUN_0045ce10(dst, stream->m_Buffer + offsetInBlock, chunk);
        dst += chunk;
        stream->m_nPos += chunk;

        u32 fullBlocks = remaining >> 9;
        if (fullBlocks != 0) {
            u32 fullSize = fullBlocks * 0x200;
            FUN_0046c378(stream->m_nHandle, dst, fullSize);
            dst += fullSize;
            remaining -= fullSize;
            stream->m_nPos += fullSize;
        }
        if (remaining != 0) {
            FUN_0046c378(stream->m_nHandle, stream->m_Buffer, 0x200);
        }
    }

    FUN_0045ce10(dst, stream->m_Buffer + (stream->m_nPos & 0x1FF), remaining);
    stream->m_nPos += remaining;
    if ((stream->m_nPos & 0x1FF) == 0) {
        stream->m_bRefill = 1;
    }
    return stream->m_nPos - startPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032ca98);
#endif

#ifdef NON_MATCHING
u32 FUN_0032cc08(s32 param_1, u32 param_2, s32 param_3) {
    s32* iVar1 = FUN_0032c7c8(param_1);
    if (param_3 == 1) {
        param_2 += iVar1[2];
    } else if (param_3 == 2) {
        __asm__("break 0");
    } else if (param_3 != 0) {
        __asm__("break 0");
    }
    iVar1[2] = param_2 & 0xFFFFFE00;
    FUN_0046c138(iVar1[1], param_2 & 0xFFFFFE00, 0);
    iVar1[2] = param_2;
    iVar1[4] = 1;
    return param_2;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032cc08);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032CCC8);

s32 FUN_0032ccd8(s32 param_1) {
    s32* iVar1 = FUN_0032c7c8(param_1);
    return iVar1[2] == iVar1[3];
}

__asm__(".balign 8\n");
s32 FUN_0032cd08(void) {
    __asm__("break 0");
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032CD18);

void FUN_0032cd20(void) {
    u32 auStack_20[4];
    if (D_0048876C != 0) {
        FUN_003287d8(auStack_20, 0xFF, 0xFF, 0xFF, 0xFF);
        FUN_0032cd60(auStack_20[0]);
    }
}

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032cd60);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d258);
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d480);

#ifdef NON_MATCHING
void FUN_0032d7c8(void) {
    u64** pPtr = (u64**)(D_00520F90 + 0x18);
    (*pPtr)[0] = 0x10000002ULL;
    (*pPtr)[1] = 0x5100000200000000ULL;
    u64* puVar3 = *pPtr + 2;
    *pPtr = puVar3;
    u64 uVar1 = FUN_00478628(D_00520F90);
    u64* puVar2 = 0;
    if (0x1F < uVar1) {
        *pPtr = *pPtr + 4;
        puVar2 = puVar3;
    }
    puVar2[0] = 0x1000000000008001ULL;
    puVar2[1] = 0xE;
    puVar2[2] = 0x42;
    puVar2[3] = 0x3F;
    FUN_002f7908();
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d7c8);
#endif

INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032d880);
#ifdef NON_MATCHING
void FUN_0032e388(Vec4f* out, const Vec4f* a, const Vec4f* b) {
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;
    f32 w = a->w + b->w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e388);
#endif
INCLUDE_ASM("asm/nonmatchings/multiplayer", func_0032E3AC);
__asm__(
    ".globl FUN_0032e3d0\n"
    "FUN_0032e3d0:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0x4B000103\n"
    ".word 0xD8810000\n"
    ".word 0xD8A20000\n"
    ".word 0x4BE110EA\n"
    ".word 0x4B0321BC\n"
    ".word 0x4B0320BD\n"
    ".word 0x4B0320BE\n"
    ".word 0x4B03208B\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x48221000\n"
    ".word 0x00000000\n"
    ".word 0x44820000\n"
    ".word 0x03E00008\n"
    ".word 0x00000000\n"
    ".set pop\n"
);
__asm__(
    ".globl func_0032E410\n"
    "func_0032E410:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0xD8A10000\n"
    ".word 0xD8C20000\n"
    ".word 0x4BC20AFE\n"
    ".word 0x4BC110EE\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0x00000000\n"
    ".word 0xF8830000\n"
    ".word 0x03E00008\n"
    ".word 0xAC80000C\n"
    ".word 0x00000000\n"
    ".set pop\n"
);
__asm__(
    ".globl FUN_0032e440\n"
    "FUN_0032e440:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0xD8810000\n"
    ".word 0x4BC108AA\n"
    ".word 0x4A2201BC\n"
    ".word 0x4A2200BD\n"
    ".word 0x4A22008A\n"
    ".word 0x4BE203BE\n"
    ".word 0x4A0003BF\n"
    ".word 0x4BE0085C\n"
    ".word 0xF8810000\n"
    ".word 0x03E00008\n"
    ".word 0xAC80000C\n"
    ".set pop\n"
);
__asm__(
    ".globl func_0032E46C\n"
    "func_0032E46C:\n"
    ".set push\n.set noat\n.set noreorder\n"
    ".word 0xD8810000\n"
    ".word 0x4BC108AA\n"
    ".word 0x4A2201BC\n"
    ".word 0x4A2200BD\n"
    ".word 0x4A22008A\n"
    ".word 0x4BE203BE\n"
    ".word 0x4A0003BF\n"
    ".word 0x4BE008DC\n"
    ".word 0x4B8203BD\n"
    ".word 0x4A0003BF\n"
    ".word 0x4B0000A0\n"
    ".word 0x00000000\n"
    ".word 0x48221000\n"
    ".word 0x00000000\n"
    ".word 0x44820000\n"
    ".word 0xF8830000\n"
    ".word 0x03E00008\n"
    ".word 0xAC80000C\n"
    ".set pop\n"
);
#ifdef NON_MATCHING
void FUN_0032e4b4(Vec4f* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    s32* out = (s32*)v;
    out[0] = (s32)x;
    out[1] = (s32)y;
    out[2] = (s32)z;
    out[3] = (s32)w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e4b4);
#endif

#ifdef NON_MATCHING
void FUN_0032e4d0(Vec4f* v) {
    s32* in = (s32*)v;
    f32 x = (f32)in[0];
    f32 y = (f32)in[1];
    f32 z = (f32)in[2];
    f32 w = (f32)in[3];
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e4d0);
#endif

#ifdef NON_MATCHING
void FUN_0032e4ec(Vec4f* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 w = v->w;
    s32* out = (s32*)v;
    out[0] = (s32)(x * 16.0f);
    out[1] = (s32)(y * 16.0f);
    out[2] = (s32)(z * 16.0f);
    out[3] = (s32)(w * 16.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e4ec);
#endif

#ifdef NON_MATCHING
u32 FUN_0032e508(const Vec4f* v) {
    u32 flags;
    __asm__ volatile(
        "ctc2.ni $0, $vi18\n"
        "lqc2 $vf1, 0(%1)\n"
        ".word 0x4BC109FF\n"
        ".word 0x4A0002FF\n"
        ".word 0x4A0002FF\n"
        ".word 0x4A0002FF\n"
        ".word 0x4A0002FF\n"
        "cfc2.ni %0, $vi18\n"
        : "=r"(flags) : "r"(v));
    return flags;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e508);
#endif

#ifdef NON_MATCHING
void FUN_0032e530(f32 scale, Vec4f* out, const Vec4f* in) {
    f32 x = in->x * scale;
    f32 y = in->y * scale;
    f32 z = in->z * scale;
    f32 w = in->w * scale;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e530);
#endif

#ifdef NON_MATCHING
void FUN_0032e54c(Vec4f* out, const Vec4f* a, const Vec4f* b) {
    f32 x = (a->x < b->x) ? a->x : b->x;
    f32 y = (a->y < b->y) ? a->y : b->y;
    f32 z = (a->z < b->z) ? a->z : b->z;
    f32 w = (a->w < b->w) ? a->w : b->w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e54c);
#endif

#ifdef NON_MATCHING
void FUN_0032e560(Vec4f* out, const Vec4f* a, const Vec4f* b) {
    f32 x = (a->x > b->x) ? a->x : b->x;
    f32 y = (a->y > b->y) ? a->y : b->y;
    f32 z = (a->z > b->z) ? a->z : b->z;
    f32 w = (a->w > b->w) ? a->w : b->w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/multiplayer", FUN_0032e560);
#endif

} // extern "C"
