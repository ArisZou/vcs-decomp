#include "common.h"
#include "CRect.h"

struct CRGBA {
    u8 r, g, b, a;
};

extern "C" {

extern void** D_0048A1D8;
extern s32 D_0048A1DC;
extern s32 D_0048A1E0;
extern f32 D_0048A1E4;
extern s32 D_0048A1E8;
extern s32 D_0048A1EC;
extern s32 D_0048A1F0;
extern s32 D_0048A1F4;
extern s32 D_0048A1F8;
extern s32 D_0048A1FC;
extern s32 D_0048A200;
extern s32 D_0051C790;
extern CRGBA D_00711F30;
extern CRect D_00711F38;
extern CRGBA D_00711F48;
extern CRGBA D_00711F50;

void Rect_Set(f32, f32, f32, f32, CRect*) __asm__("FUN_0017a818");
void FUN_0017c328(void*, s32);
void* FUN_002615d0(void*);
void FUN_00261be8(void*, s32, s32, s32, void*, void*, s32, s32);
void FUN_00262570(f32, void*);
void FUN_002625d0(void*, s32);
void FUN_002625e0(void*, s32);
s32 FUN_00262818(void*, s32, s32, s32, void*, s32);
void FUN_00262ac0(void*, s32, s32, s32, void*);
void FUN_00262c78(void*, s32, CRGBA*);
void FUN_00262ca8(void*, s32, CRGBA*);
void FUN_00262cd8(void*, s32);
void* AllocMemory(s32) __asm__("FUN_002bd148");
void FUN_003b95b0(void);
s32 FUN_003e5d90(void*);
void* FUN_003e5d98(void*, s32);
void* FUN_003e5e58(void*, s32);
void FUN_003e5f58(void*, s8);
f32 FloorF(f32) __asm__("FUN_0044a1e8");
void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
void RGBA_Make(CRGBA*, u8, u8, u8, u8) __asm__("FUN_00470e40");

s32 FUN_003f3ff0(void);
void Font_SetStyle(s32) __asm__("FUN_003f4000");
s32 FUN_003f4010(void);
void Font_SetColor(CRGBA*) __asm__("FUN_003f4020");
CRGBA* Font_GetColor(void) __asm__("FUN_003f4040");
void Font_DrawRect(CRect*) __asm__("FUN_003f4050");
CRect* FUN_003f4080(void);
void FUN_003f4090(s32);
s32 FUN_003f40a0(void);
void Font_SetScale(f32) __asm__("FUN_003f40b0");
f32 FUN_003f4100(void);
s32 FUN_003f4110(void);
void FUN_003f4180(s32);
s32 FUN_003f41d0(void);
void Font_SetJustify(s32) __asm__("FUN_003f41e0");
s32 FUN_003f4230(void);
void* FUN_003f4380(void);
void FUN_003f43b8(s32, CRGBA*);
s32 FUN_003f4430(void);
CRGBA* FUN_003f4440(void);
void FUN_003f4450(s32, CRGBA*);
s32 FUN_003f44c8(void);
CRGBA* FUN_003f44d8(void);
void FUN_003f44e8(s32);
s32 FUN_003f4538(void);
void Font_PrintStringInternal(s32, s32, s32, CRGBA*, CRect*, s32) __asm__("FUN_003f3d88");

void FUN_003f3a80(void** param_1) {
    if (D_0048A1D8 == NULL) {
        if (param_1 == NULL) {
            void* p = AllocMemory(0x14);
            D_0048A1D8 = (void**)p;
            ZeroMemory(p, 0, 0x14);
        } else {
            D_0048A1D8 = param_1;
        }
        FUN_003b95b0();
        for (s32 i = 0; i < FUN_003f3ff0(); i++) {
            void** p = D_0048A1D8;
            p += i;
            FUN_003e5f58(FUN_002615d0(*p), (s8)i);
        }
        FUN_0017c328(FUN_003e5d98(FUN_002615d0(D_0048A1D8[0]), 0x6f), 8);
        FUN_0017c328(FUN_003e5d98(FUN_002615d0(D_0048A1D8[1]), 0xae), 9);
        FUN_0017c328(FUN_003e5d98(FUN_002615d0(D_0048A1D8[1]), 0x2f), 6);
        FUN_0017c328(FUN_003e5e58(FUN_002615d0(D_0048A1D8[1]), 0x4f), 0x1d);
        FUN_0017c328(FUN_003e5e58(FUN_002615d0(D_0048A1D8[1]), 0x58), 0x1d);
        FUN_0017c328(FUN_003e5e58(FUN_002615d0(D_0048A1D8[1]), 0x54), 0x1d);
        FUN_0017c328(FUN_003e5e58(FUN_002615d0(D_0048A1D8[1]), 0x53), 0x1d);
    }
}


void FUN_003f3c20(void) {
    D_0048A1D8 = NULL;
}

void FUN_003f3c30(void) {
    CRGBA color;
    CRect rect;
    RGBA_Make(&color, 0xff, 0xff, 0xff, 0xff);
    Font_SetColor(&color);
    Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &rect);
    Font_DrawRect(&rect);
    FUN_003f4090(1);
    Font_SetScale(1.0f);
    FUN_003f4180(1);
    Font_SetJustify(0);
    RGBA_Make(&color, 0xff, 0, 0, 0xff);
    FUN_003f43b8(0, &color);
    RGBA_Make(&color, 0, 0, 0, 0x80);
    FUN_003f4450(0, &color);
    FUN_003f44e8(2);
}

void FUN_003f3d10(s32 param_1, s32 param_2, s32 param_3) {
    CRGBA* c = Font_GetColor();
    CRect* r = FUN_003f4080();
    s32 a = FUN_003f40a0();
    Font_PrintStringInternal(param_1, param_2, param_3, c, r, a);
}

#ifdef NON_MATCHING
void FUN_003f3d88(s32 param_1, s32 param_2, s32 param_3, CRGBA* param_4, CRect* param_5, s32 param_6) {
    if (D_0051C790 == 0) {
        return;
    }
    void** fonts = D_0048A1D8;
    fonts += FUN_003f4010();
    void* font = *fonts;
    FUN_00262570(FUN_003f4100(), font);
    FUN_002625d0(font, FUN_003f41d0());
    FUN_002625e0(font, FUN_003f4230());
    FUN_00262c78(font, FUN_003f4430(), FUN_003f4440());
    FUN_00262ca8(font, FUN_003f44c8(), FUN_003f44d8());
    FUN_00262cd8(font, FUN_003f4538());

    CRGBA tmpColor;
    CRect tmpRect;
    s32 style = FUN_003f4010();
    if (style == 0 || FUN_003f4010() == 2) {
        RGBA_Make(&tmpColor, 0, 0, 0, param_4->a);
        s32 off = (FUN_003f4010() == 0) ? (s32)(FUN_003f4100() * 2.0f) : (s32)(FUN_003f4100() * 3.0f);
        Rect_Set(param_5->left + off, param_5->bottom + off, param_5->right + off, param_5->top + off, &tmpRect);
        FUN_00261be8(font, param_1, param_2 + off, param_3 + off, &tmpColor, &tmpRect, param_6, 1);
    }
    FUN_00261be8(font, param_1, param_2, param_3, param_4, param_5, param_6, 0);
    RGBA_Make(&tmpColor, 0xff, 0, 0, 0xff);
    FUN_003f43b8(0, &tmpColor);
    RGBA_Make(&tmpColor, 0, 0, 0, 0x80);
    FUN_003f4450(0, &tmpColor);
}
#else
INCLUDE_ASM("asm/nonmatchings/font", FUN_003f3d88);
#endif

s32 FUN_003f3ff0(void) {
    return (s32)D_0048A1D8[4];
}

void FUN_003f4000(s32 param_1) {
    D_0048A1DC = param_1;
}

s32 FUN_003f4010(void) {
    return D_0048A1DC;
}

void FUN_003f4020(CRGBA* param_1) {
    D_00711F30 = *param_1;
    __asm__ volatile(".set noreorder\n");
}

CRGBA* FUN_003f4040(void) {
    return &D_00711F30;
}

void FUN_003f4050(CRect* param_1) {
    D_00711F38 = *param_1;
    __asm__ volatile(".set noreorder\n");
}

CRect* FUN_003f4080(void) {
    return &D_00711F38;
}

void FUN_003f4090(s32 param_1) {
    D_0048A1E0 = param_1;
}

s32 FUN_003f40a0(void) {
    return D_0048A1E0;
}

void FUN_003f40b0(f32 param_1) {
    void** fonts = D_0048A1D8;
    D_0048A1E4 = param_1;
    fonts += FUN_003f4010();
    FUN_00262570(D_0048A1E4, *fonts);
}

f32 FUN_003f4100(void) {
    return D_0048A1E4;
}

s32 FUN_003f4110(void) {
    return FUN_003e5d90(FUN_003f4380());
}

f32 FUN_003f4138(void) {
    s32 h = FUN_003f4110();
    f32 s = FUN_003f4100();
    return -FloorF(-((f32)h * s));
}

void FUN_003f4180(s32 param_1) {
    void** fonts = D_0048A1D8;
    D_0048A1E8 = param_1;
    fonts += FUN_003f4010();
    FUN_002625d0(*fonts, D_0048A1E8);
}

s32 FUN_003f41d0(void) {
    return D_0048A1E8;
}

void FUN_003f41e0(s32 param_1) {
    void** fonts = D_0048A1D8;
    D_0048A1EC = param_1;
    fonts += FUN_003f4010();
    FUN_002625e0(*fonts, D_0048A1EC);
}

s32 FUN_003f4230(void) {
    return D_0048A1EC;
}

void FUN_003f4240(s32 param_1) {
    D_0048A1F0 = param_1;
}

s32 FUN_003f4250(void) {
    return D_0048A1F0;
}

void FUN_003f4260(s32 param_1) {
    D_0048A1F4 = param_1;
}

s32 FUN_003f4270(void) {
    return D_0048A1F4;
}

s32 FUN_003f4280(s32 param_1, s32 param_2, s32 param_3, void* param_4, s32 param_5) {
    void** fonts = D_0048A1D8;
    fonts += FUN_003f4010();
    return FUN_00262818(*fonts, param_1, param_2, param_3, param_4, param_5);
}

#ifdef NON_MATCHING
void FUN_003f4308(s32 param_1, s32 param_2, s32 param_3, void* param_4) {
    void** fonts = D_0048A1D8;
    fonts += FUN_003f4010();
    FUN_00262ac0(*fonts, param_1, param_2, param_3, param_4);
}
#else
INCLUDE_ASM("asm/nonmatchings/font", FUN_003f4308);
#endif

void* FUN_003f4380(void) {
    void** fonts = D_0048A1D8;
    fonts += FUN_003f4010();
    return FUN_002615d0(*fonts);
}

void FUN_003f43b8(s32 param_1, CRGBA* param_2) {
    void** fonts = D_0048A1D8;
    D_0048A1F8 = param_1;
    D_00711F48 = *param_2;
    fonts += FUN_003f4010();
    FUN_00262c78(*fonts, D_0048A1F8, &D_00711F48);
}

s32 FUN_003f4430(void) {
    return D_0048A1F8;
}

CRGBA* FUN_003f4440(void) {
    return &D_00711F48;
}

void FUN_003f4450(s32 param_1, CRGBA* param_2) {
    void** fonts = D_0048A1D8;
    D_0048A1FC = param_1;
    D_00711F50 = *param_2;
    fonts += FUN_003f4010();
    FUN_00262ca8(*fonts, D_0048A1FC, &D_00711F50);
}

s32 FUN_003f44c8(void) {
    return D_0048A1FC;
}

CRGBA* FUN_003f44d8(void) {
    return &D_00711F50;
}

void FUN_003f44e8(s32 param_1) {
    void** fonts = D_0048A1D8;
    D_0048A200 = param_1;
    fonts += FUN_003f4010();
    FUN_00262cd8(*fonts, D_0048A200);
}

s32 FUN_003f4538(void) {
    return D_0048A200;
}

void FUN_003f4548(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        RGBA_Make(&D_00711F30, 0xff, 0xff, 0xff, 0xff);
        Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &D_00711F38);
        RGBA_Make(&D_00711F48, 0xff, 0, 0, 0xff);
        RGBA_Make(&D_00711F50, 0, 0, 0, 0x80);
    }
}

void FUN_003f45e0(void) {
    FUN_003f4548(1, 0xFFFF);
}

}
