#include "common.h"
#include "CVector.h"
#include "CMatrix.h"
#include "CEntity.h"

static inline f32 sqrtf_ps2(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 fabsf_ps2(f32 x) {
    return x < 0.0f ? -x : x;
}

struct RwRGBAReal {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
};

struct RwIm3DVertex {
    f32 x, y, z;
    f32 u, v;
    u32 color;
};

extern "C" {
    /* External data */
    extern u32 D_004CD104;
    extern s32 D_004CD10C;
    extern f32 D_004CD110;
    extern s32 D_004CD124;
    extern u8 D_004CD138;
    extern f32 D_004CD2A4;
    extern s32 D_004CD2E0;

    extern u32 D_004819E8;
    extern f32 D_00486478;
    extern f32 D_0048647C;
    extern f32 D_00486480;
    extern f32 D_00486484;
    extern f32 D_00486488;
    extern f32 D_0048648C;
    extern f32 D_00486490;
    extern f32 D_00486494;
    extern f32 D_00486498;
    extern f32 D_0048649C;
    extern f32 D_004864A0;
    extern f32 D_004864A4;
    extern f32 D_004864A8;
    extern f32 D_004864AC;
    extern f32 D_004864B0;
    extern f32 D_004864B4;
    extern f32 D_004864B8;
    extern f32 D_004864BC;
    extern f32 D_004864C0;
    extern s32 D_004864CC;
    extern u8* D_004864D0;
    extern u8* D_004864D4;
    extern u8* D_004864D8[];
    extern s32 D_004864E4;
    extern RwRGBAReal D_004864E8;
    extern f32 D_004864F8;
    extern u32* D_00486518;
    extern s32 D_0048653C;
    extern u8* D_00486838;
    extern u32 D_004874C8;
    extern f32 D_004878A0;
    extern s32 D_0048A154;
    extern s32 D_0048A170;
    extern s32 D_0048F048;
    extern s32 D_0048F3D0;
    extern RwRGBAReal D_004A6EE0;
    extern u16 D_004E5B40[];
    extern RwIm3DVertex D_004E5B50[];
    extern RwRGBAReal D_004E5BB8;
    extern RwRGBAReal D_004E5BC8;
    extern RwRGBAReal D_004E5BD8;
    extern RwRGBAReal D_004E5BE8;
    extern RwRGBAReal D_004E5BF8;
    extern s32 D_004E5C08;
    extern s32 D_004E5C10[];
    extern u8 D_00520D60[];
    extern f32 D_006F3F20;
    extern u32 D_006F44D0;
    extern f32 D_006F4500;
    extern f32 D_006F4504;
    extern u16 D_006F4520;
    extern u8 D_006F4540[];
    extern f32 D_006F4CA0;
    extern s32 D_006F4D10;
    extern void* PTR_LAB_004a6d10[];

    /* External functions */
    void* FUN_00130dc8(void*);
    void* FUN_00131380(s32);
    void FUN_00133258(void*, s16);
    void FUN_001337c8(void);
    void FUN_00174a90(void*, s32);
    void FUN_00175198(s32, s32);
    void FUN_00177c98(f32);
    void FUN_0018ece8(void*, s32, void*);
    void FUN_0018f8f8(void*);
    void FUN_0018fa50(void*, s32);
    s32 FUN_0018fc88(void*, void*, s32, s32, s32, s32, s32, s32);
    s32 FUN_001921a0(f32, void*, void*, void*, s32, s32, s32, s32, s32);
    s32 FUN_00197908(f32, void*, void*, s32, s32, s32, s32, s32, s32);
    void FUN_0019b298(void*);
    void FUN_0019c1e8(void);
    void FUN_001b4688(void*);
    void* FUN_001b46b0(void);
    void FUN_001b47a0(void*, void*, void*);
    void FUN_001b48d8(void*, void*, s32);
    void FUN_001b4918(f32, void*, void*, s32);
    void* FUN_001b50b0(void*);
    u32 FUN_001ce738(f32, f32, void*, s32, s32);
    void FUN_001cece8(u32, u32, u32, u32, s32, s32);
    void FUN_001ced88(u32, u8, u8, u8);
    void FUN_001d7940(f32, void*, void*, s32, s32, s32, s32);
    void FUN_001e9040(f32, s32, void*, void*, s32, void*, s32, s32, s32);
    void FUN_001e9078(f32, s32, void*, void*, s32, void*, s32, s32, s32);
    void FUN_001f3060(void);
    s64 FUN_001fbbf0(void*, void*);
    s32 FUN_0020c320(void*);
    void FUN_00219418(void*, u32);
    void* FUN_00219438(void*);
    u32 FUN_00224fd0(s32, u32, u32, u32);
    u32 FUN_00225148(f32, s32, u32, u32, s32);
    void FUN_00228f38(f32, s32, void*, void*, s32, void*, s32);
    u8* FUN_0022c010(void*, s32);
    void FUN_0022c068(f32, void*);
    void FUN_002379e0(void*, s32);
    void FUN_00237c30(void*);
    void* FUN_0024a2d0(void);
    void* FUN_0024a430(void);
    void* FUN_0024a4d0(void);
    void* FUN_00265880(void);
    s32 FUN_0026ee50(f32, f32, f32, f32*, s32);
    void FUN_00283908(void*, s16, u32);
    void FUN_002839d0(f32, f32, f32, void*, s32, s32);
    void* FUN_002852a8(s32);
    s32 FUN_002852c0(void*);
    s32 FUN_00285460(void*);
    s32 FUN_00285f20(void*);
    s32 FUN_00285f40(void*);
    s32 FUN_00285fa0(void*);
    s32 FUN_00286030(void*);
    s32 FUN_002861d0(void*);
    f32 FUN_0028b270(void);
    void FUN_002aa058(void*);
    u32 FUN_002af108(s32);
    void* FUN_002bd148(s32);
    void FUN_002c0ce8(void*, s32, s32);
    void FUN_002c3e48(void*, void*, void*, s32, s32, s32);
    void FUN_002c5ab0(f32, void*, void*, void*);
    void FUN_002cf4a8(void*);
    void FUN_002cf868(void*);
    void FUN_002cfdf8(void*);
    void FUN_002e1140(void*, void*, s32, void*, s32, s32, s32, s32);
    void FUN_002e56d8(s32, s32);
    void FUN_002f40b0(void*, void*);
    void FUN_002fa458(f32, f32, void*, u32, s32);
    s32 FUN_002fbfa8(void*, s32, u32, s32);
    void FUN_002fc1f0(void);
    void FUN_002fc2e8(s32, void*, s32);
    void FUN_00300818(void*, void*, s16, s32);
    void FUN_003021c0(void*);
    void FUN_00303800(void*, void*, s32, s32);
    void FUN_00307550(void*, void*);
    s32 FUN_0030c984(f32);
    u32 FUN_00346898(void*, s32);
    void FUN_00347d20(f32, f32, f32, void*);
    void FUN_00347e78(f32, f32, f32, f32, f32, f32, void*);
    void FUN_00348988(void*);
    void FUN_00356288(f32, f32, f32, void*);
    void FUN_003562c0(void*, void*);
    void FUN_0035aeb8(f32, void*);
    void FUN_00369178(f32);
    s32 FUN_0036a090(f32, void*, void*, void*, void*, u32);
    void FUN_0036ebd8(s32, s32);
    f32 FUN_0036f130(void*);
    void FUN_00376a28(f32, u32, u32, u32, void*);
    void FUN_0038a118(void*, s32);
    void FUN_00395190(u32, void*, void*);
    s32 FUN_0039e3f8(s32, s32);
    void FUN_0039ec18(void);
    void FUN_0039fb38(s32, void*);
    void FUN_003a60c8(f32, void*);
    void FUN_003c2b88(void*, s32);
    void FUN_003c3e58(void*);
    s32 FUN_003c42c0(void*);
    s32 FUN_003e6938(void*);
    void FUN_003e86d0(void*);
    void FUN_003e9568(void*, void*);
    void FUN_003e9e38(void*);
    void FUN_003ea0e0(void*, s32);
    void FUN_003ea6c8(f32, f32, f32, f32, void*, s32);
    void FUN_003eee30(void*, s32, s32);
    void FUN_003eee68(void*);
    void FUN_003ef900(void);
    void FUN_003f0a58(void*, s32, u32, void*, s32);
    void FUN_003f2380(f32, s32, s32, s32);
    void FUN_003f29d8(f32, void*, void*, void*);
    void FUN_003f3718(void*, s32);
    void* FUN_003f3968(void*, s32);
    u32 FUN_00408058(void);
    f32 FUN_004080b8(void);
    s32 FUN_0040d478(void);
    void FUN_0040f428(u32, u8, void*);
    void FUN_0040f4b8(u32, u8, u32, u32, u32);
    void FUN_0040f530(u32, u32, u32, u32);
    void FUN_0040f5a0(u32, u32, u32, u32);
    void FUN_00428c48(void*);
    void FUN_004380e0(void*);
    s64 FUN_00443bc8(u32, s32);
    f32 FUN_0044a0e0(f32);
    f32 FUN_0044a2d0(f32);
    f32 FUN_0044a648(void);
    f32 FUN_0044a8e8(f32, f32);
    f32 FUN_0044aa28(f32, f32);
    void FUN_0045cfb8(void*, s32, s32);
    void FUN_0046fe00(void);
    void FUN_0046ffa8(void);
    void FUN_00470fa8(void);
    void FUN_00472688(f32, f32, f32, void*);

    /* Forward declarations for functions in this unit */
    void FUN_0019c690(void* boat);
    void FUN_0019ecc8(void* boat);
    void FUN_0019ed50(void* boat);
    void FUN_0019f728(void* boat, u8 padNum);
    void FUN_0019fda0(void* boat);
    void FUN_001a3150(void* boat, s32 flag);
    void FUN_001a3498(void* boat, f32* pos);
    void FUN_001a3650(void* boat);
    void FUN_001a3ac8(void* boat, void* attacker);
    void FUN_001a4548(void* boat, void* ped, s32 door);
    void FUN_001a4b20(void* boat);
    void FUN_001a4c50(void* boat);
    s32 FUN_001a5068(void* boat, s32 door, f32* offset);
    void FUN_001a5648(f32 damage, void* boat);
    void FUN_001a6258(f32* col);
    void FUN_001a6310(void);
    void FUN_001a6920(void);
    void FUN_001a6b30(f32 val);
    void FUN_001a6b80(f32 r, f32 g, f32 b, f32* dir);
    void FUN_001a6ce0(void);
    void FUN_001a6d28(f32 mult);
    void FUN_001a6df0(void);
    void FUN_001a6ed0(void);
    void FUN_001a6f50(void);
    void FUN_001a6f60(void);
    void FUN_001a6f78(void);
    void FUN_001a6fb0(void);
    void FUN_001a7000(void);
    void FUN_001a7038(void);
    void FUN_001a70b0(u8* light);
    void FUN_001a7260(u8* light, u8 idx);
    void FUN_001a73e0(u8* atomic);
    void FUN_001a7660(const char* src, u16* dst);
    s16* FUN_001a7690(s16* dst, s16* src);
    u16* FUN_001a76f8(u16* dst, u16* src);
    u16* FUN_001a7728(u16* dst, u16* src);
}

/* Stock Lua 5.0 lauxlib (non-Rockstar library — kept as INCLUDE_ASM per AGENTS.md) */
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199ca0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199d68);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199de8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199e30);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199ea8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199f38);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_00199fa8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a058);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a088);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a128);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a178);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a1c8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a218);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a290);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a318);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a390);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a3e8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a468);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a4f8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a658);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a6c8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a788);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a890);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019a9a0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aa08);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aad0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ab08);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019AB98);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aba0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019abd8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019aca8);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019ACC0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ad28);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ada8);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019AF00);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019af28);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019af58);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b018);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b070);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b0a0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b0f0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b118);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B248);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b258);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B288);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b298);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B2C8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b2e8);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019B318);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b320);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b358);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b448);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b478);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b4a8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b500);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b550);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b5b0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b5e8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b718);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019b920);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019bd10);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C178);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c180);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c1c8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c1d0);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C1E8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c200);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c548);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c5b0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c5e0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c628);
INCLUDE_ASM("asm/nonmatchings/world2", func_0019C688);

/* CBoat & Lights & Unicode */
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019c690);

void FUN_0019ecc8(void* boat) {
    u8* p = (u8*)boat;
    s16 modelIdx = *(s16*)(p + 0x56);
    u32 mi = (modelIdx < D_004CD10C) ? D_00486518[modelIdx] : 0;
    FUN_00395190(mi, p + 0x224, p + 0x228);
    *(s32*)(p + 0x288) = (s32)D_004CD104 + 3000;
    if (D_0048A154 == 0) {
        FUN_003c3e58(boat);
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019ed50);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019f728);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_0019fda0);

#ifdef NON_MATCHING
void FUN_001a3150(void* boat, s32 flag) {
    u8* p = (u8*)boat;
    if (*(s32*)(p + 0x354) != 2) {
        return;
    }
    f32 v = *(f32*)(p + 0x450);
    if (v < 0.0f) {
        *(f32*)(p + 0xc4) = *(f32*)(*(u8**)(p + 0x160) + 0xa4) + v * (*(f32**)(p + 0x420))[0];
        if (flag != 0) {
            FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, boat);
        }
    } else {
        *(f32*)(p + 0xc4) = *(f32*)(*(u8**)(p + 0x160) + 0xa4) + v * (*(f32**)(p + 0x420))[1];
        if (flag != 0) {
            FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, boat);
        }
    }
    f32* pHandling = *(f32**)(p + 0x420);
    *(f32*)(p + 0xc0) = -(*(f32*)(*(u8**)(p + 0x160) + 0xa0) + *(f32*)(p + 0x454) * pHandling[2]);
    if (flag != 0) {
        FUN_00347e78(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, boat);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3150);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3498);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3650);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a3ac8);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4548);

#ifdef NON_MATCHING
void FUN_001a4b20(void* boat) {
    u8* p = (u8*)boat;
    u8* driver = *(u8**)(p + 900);
    if (driver != NULL && *(s32*)(driver + 0x8c4) == 0x37) {
        f32 dir[4];
        dir[0] = -*(f32*)(p + 0x140);
        dir[1] = -*(f32*)(p + 0x144);
        dir[2] = -*(f32*)(p + 0x148);
        u64 piece = FUN_001fbbf0(driver, dir);
        driver = *(u8**)(p + 900);
        if (driver != NULL && *(s32*)(driver + 0x8c4) == 0x37) {
            FUN_003f0a58(boat, 0x2a, (u32)piece & 0xff, driver, 0);
        }
        void* pass = FUN_003f3968(boat, 0);
        if (pass != NULL) {
            if (piece == (u64)-10) {
                pass = FUN_003f3968(boat, 0);
                piece = FUN_001fbbf0(pass, dir);
            }
            u8* pass2 = (u8*)FUN_003f3968(boat, 0);
            if (pass2 != NULL && *(s32*)(pass2 + 0x8c4) == 0x37) {
                void* pass3 = FUN_003f3968(boat, 0);
                FUN_003f0a58(boat, 0x2a, (u32)piece & 0xff, pass3, 0);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4b20);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a4c50);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a5068);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a5648);
INCLUDE_ASM("asm/nonmatchings/world2", func_001A5FDC);
INCLUDE_ASM("asm/nonmatchings/world2", func_001A6250);

#ifdef NON_MATCHING
void FUN_001a6258(f32* col) {
    s32 r = FUN_0030c984(col[0] * D_004864F8 * 255.0f);
    s32 g = FUN_0030c984(col[1] * D_004864F8 * 255.0f);
    s32 b = FUN_0030c984(col[2] * D_004864F8 * 255.0f);
    D_004E5C08 = r * 0x10000 + g * 0x100 + b;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6258);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", func_001A6300);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6310);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6920);

#ifdef NON_MATCHING
void FUN_001a6b30(f32 val) {
    RwRGBAReal* col = (RwRGBAReal*)(D_004864D0 + 0x18);
    col->red = val;
    col->green = val;
    col->blue = val;
    D_004864D4[2] = 0;
}

void FUN_001a6b80(f32 r, f32 g, f32 b, f32* dir) {
    f32 maxc = (r < g) ? g : r;
    s32 strength = (s32)((maxc < b) ? b : maxc);
    s32 idx = -1;
    if (D_004864E4 < 3) {
        idx = D_004864E4;
    } else {
        s32 minStrength = strength;
        for (s32 i = 0; i < 3; i++) {
            if (D_004E5C10[i] < minStrength) {
                idx = i;
                minStrength = D_004E5C10[i];
            }
        }
    }
    if (idx >= 0) {
        u8* light = D_004864D8[idx];
        RwRGBAReal* col = (RwRGBAReal*)(light + 0x18);
        col->red = r;
        col->green = g;
        col->blue = b;
        u8* frame = *(u8**)(D_004864D8[idx] + 4);
        *(f32*)(frame + 0x30) = -dir[0];
        *(f32*)(frame + 0x34) = -dir[1];
        *(f32*)(frame + 0x38) = -dir[2];
        FUN_001b4688(frame);
        D_004864D8[idx][2] = 1;
        D_004E5C10[idx] = strength;
        D_004864E4++;
        if (D_004864E4 > 2) {
            D_004864E4 = 3;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6b30);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6b80);
#endif

void FUN_001a6ce0(void) {
    for (s32 i = 0; i < D_004864E4; i++) {
        D_004864D8[i][2] = 0;
    }
    D_004864E4 = 0;
}

#ifdef NON_MATCHING
void FUN_001a6d28(f32 mult) {
    D_004E5BE8.red = D_004E5BB8.red * mult;
    D_004E5BE8.green = D_004E5BB8.green * mult;
    D_004E5BE8.blue = D_004E5BB8.blue * mult;
    D_004E5BF8.red = D_004E5BD8.red * mult;
    D_004E5BF8.green = D_004E5BD8.green * mult;
    D_004E5BF8.blue = D_004E5BD8.blue * mult;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BE8;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BF8;
}

void FUN_001a6df0(void) {
    D_004E5BE8.red = 0.6f;
    D_004E5BE8.green = 0.6f;
    D_004E5BE8.blue = 0.6f;
    D_004E5BF8.red = D_004E5BD8.red + (1.0f - D_004E5BD8.red) * 0.4f;
    D_004E5BF8.green = D_004E5BD8.green + (1.0f - D_004E5BD8.green) * 0.4f;
    D_004E5BF8.blue = D_004E5BD8.blue + (1.0f - D_004E5BD8.blue) * 0.4f;
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BE8;
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BF8;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6d28);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6df0);
#endif

void FUN_001a6ed0(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    FUN_001a6258(&D_004E5BB8.red);
    *(RwRGBAReal*)(D_004864D4 + 0x18) = D_004E5BD8;
}

void FUN_001a6f50(void) {
    D_004864D4[2] = 0;
}

void FUN_001a6f60(void) {
    D_004864D4[2] = 1;
}

#ifdef NON_MATCHING
void FUN_001a6f78(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004864E8;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a6f78);
#endif

void FUN_001a6fb0(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BB8;
    FUN_001a6258(&D_004E5BB8.red);
}

#ifdef NON_MATCHING
void FUN_001a7000(void) {
    *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004E5BC8;
}

void FUN_001a7038(void) {
    u8* mgr = (u8*)FUN_00265880();
    u32 pipe = *(u32*)(mgr + 0x10);
    FUN_0040f530(pipe, 0, 0, 0);
    for (s32 i = 0; i < 4; i++) {
        FUN_0040f4b8(pipe, (u8)i, 0, 0, 0);
    }
}

void FUN_001a70b0(u8* light) {
    if (light != NULL) {
        u32 b = (u32)FUN_0030c984(*(f32*)(light + 0x20) * 255.0f);
        u32 g = (u32)FUN_0030c984(*(f32*)(light + 0x1c) * 255.0f);
        u32 r = (u32)FUN_0030c984(*(f32*)(light + 0x18) * 255.0f);
        u8* mgr = (u8*)FUN_00265880();
        u32 pipe = *(u32*)(mgr + 0x10);
        r = (u32)FUN_0030c984((f32)r * 1.6f);
        g = (u32)FUN_0030c984((f32)g * 1.6f);
        b = (u32)FUN_0030c984((f32)b * 1.6f);
        if (b > 0xff) b = 0xff;
        if (g > 0xff) g = 0xff;
        if (r > 0xff) r = 0xff;
        FUN_0040f530(pipe, r & 0xff, g & 0xff, b & 0xff);
        FUN_0040f5a0(pipe, 0xff, 0xff, 0xff);
    }
}

void FUN_001a7260(u8* light, u8 idx) {
    u8* frame = (u8*)FUN_001b50b0(*(void**)(light + 4));
    u32 b = (u32)FUN_0030c984(*(f32*)(light + 0x20) * 255.0f);
    u32 g = (u32)FUN_0030c984(*(f32*)(light + 0x1c) * 255.0f);
    u32 r = (u32)FUN_0030c984(*(f32*)(light + 0x18) * 255.0f);
    if (b > 0xff) b = 0xff;
    if (r > 0xff) r = 0xff;
    if (g > 0xff) g = 0xff;
    u8* mgr = (u8*)FUN_00265880();
    u32 pipe = *(u32*)(mgr + 0x10);
    f32 dir[4];
    dir[0] = *(f32*)(frame + 0x20);
    dir[1] = *(f32*)(frame + 0x24);
    dir[2] = *(f32*)(frame + 0x28);
    dir[3] = 1.0f;
    FUN_0040f428(pipe, idx, dir);
    FUN_0040f4b8(pipe, idx, r & 0xff, g & 0xff, b & 0xff);
}

void FUN_001a73e0(u8* atomic) {
    u32 flags = *(u32*)(*(u8**)(atomic + 0x14) + 0x34);
    if ((flags & 2) == 0) {
        if ((flags & 8) == 0) {
            FUN_001a7038();
        } else {
            *(RwRGBAReal*)(D_004864D0 + 0x18) = D_004A6EE0;
            FUN_001a70b0(D_004864D0);
            if (D_004864CC != 0) {
                s32 r = (s32)(*(f32*)(D_00486838 + 0x3280) * 255.0f);
                if (r < 0) r = 0;
                else if (r > 0xff) r = 0xff;
                s32 g = (s32)(*(f32*)(D_00486838 + 0x3284) * 255.0f);
                if (g < 0) g = 0;
                else if (g > 0xff) g = 0xff;
                s32 b = (s32)(*(f32*)(D_00486838 + 0x3288) * 255.0f);
                if (b < 0) b = 0;
                else if (b > 0xff) b = 0xff;
                u8* mgr = (u8*)FUN_00265880();
                FUN_001cece8(*(u32*)(mgr + 8), r & 0xff, g & 0xff, b & 0xff, 1, 1);
            }
            u8 r2 = (u8)FUN_0030c984(D_004E5BB8.red * 255.0f);
            u8 g2 = (u8)FUN_0030c984(D_004E5BB8.green * 255.0f);
            u8 b2 = (u8)FUN_0030c984(D_004E5BB8.blue * 255.0f);
            u8* mgr = (u8*)FUN_00265880();
            FUN_001ced88(*(u32*)(mgr + 8), r2, g2, b2);
        }
    } else if ((D_004864D4[2] & 1) == 0) {
        FUN_001a70b0(D_004864D0);
    } else {
        FUN_001a70b0(D_004864D0);
        FUN_001a7260(D_004864D4, 0);
        for (s32 i = 0; i < D_004864E4; i++) {
            FUN_001a7260(D_004864D8[i], (u8)(i + 1));
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7000);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7038);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a70b0);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7260);
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a73e0);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", func_001A7650);

void FUN_001a7660(const char* src, u16* dst) {
    while (*src != '\0') {
        *dst++ = (u16)(u8)*src++;
    }
    *dst = 0;
}

#ifdef NON_MATCHING
s16* FUN_001a7690(s16* dst, s16* src) {
    s16* p = dst;
    while (*p != 0) {
        p++;
    }
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7690);
#endif

u16* FUN_001a76f8(u16* dst, u16* src) {
    u16* p = dst;
    while (*src != 0) {
        *p++ = *src++;
    }
    *p = 0;
    return dst;
}

#ifdef NON_MATCHING
u16* FUN_001a7728(u16* dst, u16* src) {
    u16* p = dst;
    while (*src != 0) {
        u16 c = *src;
        if (c >= 'a' && c <= 'z') {
            *p = c - 0x20;
        } else {
            *p = c;
        }
        src++;
        p++;
    }
    *p = 0;
    return dst;
}
#else
INCLUDE_ASM("asm/nonmatchings/world2", FUN_001a7728);
#endif

INCLUDE_ASM("asm/nonmatchings/world2", func_001A7778);
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7930);
INCLUDE_ASM("asm/nonmatchings/world2", func_001A7B28);
