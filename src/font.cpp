#include "common.h"
#include "CRect.h"

struct CRGBA {
    u8 r, g, b, a;
};

extern "C" {

extern void** gFontSlots __asm__("D_0048A1D8");
extern s32 gFontStyle __asm__("D_0048A1DC");
extern s32 gFontAlign __asm__("D_0048A1E0");
extern f32 gFontScale __asm__("D_0048A1E4");
extern s32 gFontProp __asm__("D_0048A1E8");
extern s32 gFontJustify __asm__("D_0048A1EC");
extern s32 gFontState1F0 __asm__("D_0048A1F0");
extern s32 gFontState1F4 __asm__("D_0048A1F4");
extern s32 gFontEdgeState __asm__("D_0048A1F8");
extern s32 gFontShadowState __asm__("D_0048A1FC");
extern s32 gFontOutlineSize __asm__("D_0048A200");
extern s32 gFontDrawEnabled __asm__("D_0051C790");
extern CRGBA gFontColor __asm__("D_00711F30");
extern CRect gFontRect __asm__("D_00711F38");
extern CRGBA gFontEdgeColor __asm__("D_00711F48");
extern CRGBA gFontShadowColor __asm__("D_00711F50");

void Rect_Set(f32, f32, f32, f32, CRect*) __asm__("FUN_0017a818");
void FontGlyph_SetWidth(void*, s32) __asm__("FUN_0017c328");
void* FontSlot_GetGlyphSet(void*) __asm__("FUN_002615d0");
void FontObj_DrawString(void*, s32, s32, s32, void*, void*, s32, s32) __asm__("FUN_00261be8");
void FontObj_SetScale(f32, void*) __asm__("FUN_00262570");
void FontObj_SetProp(void*, s32) __asm__("FUN_002625d0");
void FontObj_SetJustify(void*, s32) __asm__("FUN_002625e0");
s32 FontObj_GetStringWidth(void*, s32, s32, s32, void*, s32) __asm__("FUN_00262818");
void FontObj_DrawStringLine(void*, s32, s32, s32, void*) __asm__("FUN_00262ac0");
void FontObj_SetEdge(void*, s32, CRGBA*) __asm__("FUN_00262c78");
void FontObj_SetShadow(void*, s32, CRGBA*) __asm__("FUN_00262ca8");
void FontObj_SetOutlineSize(void*, s32) __asm__("FUN_00262cd8");
void* AllocMemory(s32) __asm__("FUN_002bd148");
void Font_InitSubSystem(void) __asm__("FUN_003b95b0");
s32 GlyphSet_GetHeight(void*) __asm__("FUN_003e5d90");
void* GlyphSet_GetGlyphByCode(void*, s32) __asm__("FUN_003e5d98");
void* GlyphSet_GetAltGlyphByCode(void*, s32) __asm__("FUN_003e5e58");
void GlyphSet_SetIndex(void*, s8) __asm__("FUN_003e5f58");
f32 FloorF(f32) __asm__("FUN_0044a1e8");
void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
void RGBA_Make(CRGBA*, u8, u8, u8, u8) __asm__("FUN_00470e40");

void Font_Init(void**) __asm__("FUN_003f3a80");
void Font_Shutdown(void) __asm__("FUN_003f3c20");
void Font_ResetDefaults(void) __asm__("FUN_003f3c30");
void Font_PrintString(s32, s32, s32) __asm__("FUN_003f3d10");
void Font_PrintStringInternal(s32, s32, s32, CRGBA*, CRect*, s32) __asm__("FUN_003f3d88");
s32 Font_GetNumSlots(void) __asm__("FUN_003f3ff0");
void Font_SetStyle(s32) __asm__("FUN_003f4000");
s32 Font_GetStyle(void) __asm__("FUN_003f4010");
void Font_SetColor(CRGBA*) __asm__("FUN_003f4020");
CRGBA* Font_GetColor(void) __asm__("FUN_003f4040");
void Font_DrawRect(CRect*) __asm__("FUN_003f4050");
CRect* Font_GetRect(void) __asm__("FUN_003f4080");
void Font_SetAlign(s32) __asm__("FUN_003f4090");
s32 Font_GetAlign(void) __asm__("FUN_003f40a0");
void Font_SetScale(f32) __asm__("FUN_003f40b0");
f32 Font_GetScale(void) __asm__("FUN_003f4100");
s32 Font_GetRawHeight(void) __asm__("FUN_003f4110");
f32 Font_GetScaledHeight(void) __asm__("FUN_003f4138");
void Font_SetProp(s32) __asm__("FUN_003f4180");
s32 Font_GetProp(void) __asm__("FUN_003f41d0");
void Font_SetJustify(s32) __asm__("FUN_003f41e0");
s32 Font_GetJustify(void) __asm__("FUN_003f4230");
void Font_SetState1F0(s32) __asm__("FUN_003f4240");
s32 Font_GetState1F0(void) __asm__("FUN_003f4250");
void Font_SetState1F4(s32) __asm__("FUN_003f4260");
s32 Font_GetState1F4(void) __asm__("FUN_003f4270");
s32 Font_GetStringWidth(s32, s32, s32, void*, s32) __asm__("FUN_003f4280");
void Font_DrawStringLine(s32, s32, s32, void*) __asm__("FUN_003f4308");
void* Font_GetCurrentGlyphSet(void) __asm__("FUN_003f4380");
void Font_SetEdge(s32, CRGBA*) __asm__("FUN_003f43b8");
s32 Font_GetEdgeState(void) __asm__("FUN_003f4430");
CRGBA* Font_GetEdgeColor(void) __asm__("FUN_003f4440");
void Font_SetShadow(s32, CRGBA*) __asm__("FUN_003f4450");
s32 Font_GetShadowState(void) __asm__("FUN_003f44c8");
CRGBA* Font_GetShadowColor(void) __asm__("FUN_003f44d8");
void Font_SetOutlineSize(s32) __asm__("FUN_003f44e8");
s32 Font_GetOutlineSize(void) __asm__("FUN_003f4538");
void Font_StaticInit(s32, s32) __asm__("FUN_003f4548");
void Font_StaticInitThunk(void) __asm__("FUN_003f45e0");

void Font_Init(void** slots) {
    if (gFontSlots == NULL) {
        if (slots == NULL) {
            void* p = AllocMemory(0x14);
            gFontSlots = (void**)p;
            ZeroMemory(p, 0, 0x14);
        } else {
            gFontSlots = slots;
        }
        Font_InitSubSystem();
        for (s32 i = 0; i < Font_GetNumSlots(); i++) {
            void** p = gFontSlots;
            p += i;
            GlyphSet_SetIndex(FontSlot_GetGlyphSet(*p), (s8)i);
        }
        FontGlyph_SetWidth(GlyphSet_GetGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[0]), 0x6f), 8);
        FontGlyph_SetWidth(GlyphSet_GetGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[1]), 0xae), 9);
        FontGlyph_SetWidth(GlyphSet_GetGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[1]), 0x2f), 6);
        FontGlyph_SetWidth(GlyphSet_GetAltGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[1]), 0x4f), 0x1d);
        FontGlyph_SetWidth(GlyphSet_GetAltGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[1]), 0x58), 0x1d);
        FontGlyph_SetWidth(GlyphSet_GetAltGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[1]), 0x54), 0x1d);
        FontGlyph_SetWidth(GlyphSet_GetAltGlyphByCode(FontSlot_GetGlyphSet(gFontSlots[1]), 0x53), 0x1d);
    }
}

void Font_Shutdown(void) {
    gFontSlots = NULL;
}

void Font_ResetDefaults(void) {
    CRGBA color;
    CRect rect;
    RGBA_Make(&color, 0xff, 0xff, 0xff, 0xff);
    Font_SetColor(&color);
    Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &rect);
    Font_DrawRect(&rect);
    Font_SetAlign(1);
    Font_SetScale(1.0f);
    Font_SetProp(1);
    Font_SetJustify(0);
    RGBA_Make(&color, 0xff, 0, 0, 0xff);
    Font_SetEdge(0, &color);
    RGBA_Make(&color, 0, 0, 0, 0x80);
    Font_SetShadow(0, &color);
    Font_SetOutlineSize(2);
}

void Font_PrintString(s32 x, s32 y, s32 text) {
    CRGBA* c = Font_GetColor();
    CRect* r = Font_GetRect();
    s32 align = Font_GetAlign();
    Font_PrintStringInternal(x, y, text, c, r, align);
}

#ifdef NON_MATCHING
void Font_PrintStringInternal(s32 x, s32 y, s32 text, CRGBA* color, CRect* rect, s32 align) {
    if (gFontDrawEnabled == 0) {
        return;
    }
    void** fonts = gFontSlots;
    fonts += Font_GetStyle();
    void* font = *fonts;
    FontObj_SetScale(Font_GetScale(), font);
    FontObj_SetProp(font, Font_GetProp());
    FontObj_SetJustify(font, Font_GetJustify());
    FontObj_SetEdge(font, Font_GetEdgeState(), Font_GetEdgeColor());
    FontObj_SetShadow(font, Font_GetShadowState(), Font_GetShadowColor());
    FontObj_SetOutlineSize(font, Font_GetOutlineSize());

    CRGBA tmpColor;
    CRect tmpRect;
    s32 style = Font_GetStyle();
    if (style == 0 || Font_GetStyle() == 2) {
        RGBA_Make(&tmpColor, 0, 0, 0, color->a);
        s32 off = (Font_GetStyle() == 0) ? (s32)(Font_GetScale() * 2.0f) : (s32)(Font_GetScale() * 3.0f);
        Rect_Set(rect->left + off, rect->bottom + off, rect->right + off, rect->top + off, &tmpRect);
        FontObj_DrawString(font, x, y + off, text + off, &tmpColor, &tmpRect, align, 1);
    }
    FontObj_DrawString(font, x, y, text, color, rect, align, 0);
    RGBA_Make(&tmpColor, 0xff, 0, 0, 0xff);
    Font_SetEdge(0, &tmpColor);
    RGBA_Make(&tmpColor, 0, 0, 0, 0x80);
    Font_SetShadow(0, &tmpColor);
}
#else
INCLUDE_ASM("asm/nonmatchings/font", FUN_003f3d88);
#endif

s32 Font_GetNumSlots(void) {
    return (s32)gFontSlots[4];
}

void Font_SetStyle(s32 style) {
    gFontStyle = style;
}

s32 Font_GetStyle(void) {
    return gFontStyle;
}

void Font_SetColor(CRGBA* color) {
    gFontColor = *color;
    __asm__ volatile(".set noreorder\n");
}

CRGBA* Font_GetColor(void) {
    return &gFontColor;
}

void Font_DrawRect(CRect* rect) {
    gFontRect = *rect;
    __asm__ volatile(".set noreorder\n");
}

CRect* Font_GetRect(void) {
    return &gFontRect;
}

void Font_SetAlign(s32 align) {
    gFontAlign = align;
}

s32 Font_GetAlign(void) {
    return gFontAlign;
}

void Font_SetScale(f32 scale) {
    void** fonts = gFontSlots;
    gFontScale = scale;
    fonts += Font_GetStyle();
    FontObj_SetScale(gFontScale, *fonts);
}

f32 Font_GetScale(void) {
    return gFontScale;
}

s32 Font_GetRawHeight(void) {
    return GlyphSet_GetHeight(Font_GetCurrentGlyphSet());
}

f32 Font_GetScaledHeight(void) {
    s32 h = Font_GetRawHeight();
    f32 s = Font_GetScale();
    return -FloorF(-((f32)h * s));
}

void Font_SetProp(s32 prop) {
    void** fonts = gFontSlots;
    gFontProp = prop;
    fonts += Font_GetStyle();
    FontObj_SetProp(*fonts, gFontProp);
}

s32 Font_GetProp(void) {
    return gFontProp;
}

void Font_SetJustify(s32 justify) {
    void** fonts = gFontSlots;
    gFontJustify = justify;
    fonts += Font_GetStyle();
    FontObj_SetJustify(*fonts, gFontJustify);
}

s32 Font_GetJustify(void) {
    return gFontJustify;
}

void Font_SetState1F0(s32 value) {
    gFontState1F0 = value;
}

s32 Font_GetState1F0(void) {
    return gFontState1F0;
}

void Font_SetState1F4(s32 value) {
    gFontState1F4 = value;
}

s32 Font_GetState1F4(void) {
    return gFontState1F4;
}

s32 Font_GetStringWidth(s32 a0, s32 a1, s32 a2, void* a3, s32 a4) {
    void** fonts = gFontSlots;
    fonts += Font_GetStyle();
    return FontObj_GetStringWidth(*fonts, a0, a1, a2, a3, a4);
}

#ifdef NON_MATCHING
void Font_DrawStringLine(s32 a0, s32 a1, s32 a2, void* a3) {
    void** fonts = gFontSlots;
    fonts += Font_GetStyle();
    FontObj_DrawStringLine(*fonts, a0, a1, a2, a3);
}
#else
INCLUDE_ASM("asm/nonmatchings/font", FUN_003f4308);
#endif

void* Font_GetCurrentGlyphSet(void) {
    void** fonts = gFontSlots;
    fonts += Font_GetStyle();
    return FontSlot_GetGlyphSet(*fonts);
}

void Font_SetEdge(s32 state, CRGBA* color) {
    void** fonts = gFontSlots;
    gFontEdgeState = state;
    gFontEdgeColor = *color;
    fonts += Font_GetStyle();
    FontObj_SetEdge(*fonts, gFontEdgeState, &gFontEdgeColor);
}

s32 Font_GetEdgeState(void) {
    return gFontEdgeState;
}

CRGBA* Font_GetEdgeColor(void) {
    return &gFontEdgeColor;
}

void Font_SetShadow(s32 state, CRGBA* color) {
    void** fonts = gFontSlots;
    gFontShadowState = state;
    gFontShadowColor = *color;
    fonts += Font_GetStyle();
    FontObj_SetShadow(*fonts, gFontShadowState, &gFontShadowColor);
}

s32 Font_GetShadowState(void) {
    return gFontShadowState;
}

CRGBA* Font_GetShadowColor(void) {
    return &gFontShadowColor;
}

void Font_SetOutlineSize(s32 size) {
    void** fonts = gFontSlots;
    gFontOutlineSize = size;
    fonts += Font_GetStyle();
    FontObj_SetOutlineSize(*fonts, gFontOutlineSize);
}

s32 Font_GetOutlineSize(void) {
    return gFontOutlineSize;
}

void Font_StaticInit(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        RGBA_Make(&gFontColor, 0xff, 0xff, 0xff, 0xff);
        Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, &gFontRect);
        RGBA_Make(&gFontEdgeColor, 0xff, 0, 0, 0xff);
        RGBA_Make(&gFontShadowColor, 0, 0, 0, 0x80);
    }
}

void Font_StaticInitThunk(void) {
    Font_StaticInit(1, 0xFFFF);
}

}
