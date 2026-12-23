#include "common.h"
#include "CRect.h"

struct CRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct RwIm2DVertex {
    u16 u;
    u16 v;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    s16 y;
    u32 z;
};

struct CSprite2d {
    void* m_pTexture;
};

extern f32 D_0048A0D8;
extern f32 D_0048A0DC;
extern void* Scene_camera __asm__("D_0051E490");
extern s32 D_004CD624;
extern s32 D_004CD628;
extern f32 D_004CD62C;
extern u32 D_004CD630;
extern RwIm2DVertex TempBufferRenderVertices[] __asm__("D_00709650");
extern s16 TempBufferRenderIndexList[] __asm__("D_0070C650");
extern RwIm2DVertex D_0072A510[];

extern "C" {
void RwRenderStateSet(s32 state, s32 value) __asm__("FUN_00175198");
f32 RwCameraGetNearClipPlane(void* camera) __asm__("FUN_0018f448");
void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void CRect_Init(f32 x1, f32 y1, f32 x2, f32 y2, CRect* out) __asm__("FUN_002bf1d8");
void FUN_002fbe08(s32 primType, RwIm2DVertex* verts, s32 numVerts);
void FUN_002fbe68(s32 primType, RwIm2DVertex* verts, s32 numVerts, s16* indices, s32 numIndices);
void* RwTextureRead(const char* name, const char* mask) __asm__("FUN_00346c80");

CSprite2d* CSprite2d_ctor(CSprite2d* self) __asm__("FUN_003dfb58");
void CSprite2d_dtor(CSprite2d* self, u32 __in_chrg) __asm__("FUN_003dfb68");
void FUN_003dfbb0(CSprite2d* self);
void CSprite2d_SetTexture(CSprite2d* self, const char* name) __asm__("FUN_003dfbc8");
void FUN_003dfc10(CSprite2d* self, const char* name, const char* mask);
void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
void FUN_003dfce8(CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2);
s32 FUN_003dfda0(void);
void FUN_003dfdd8(void);
void FUN_003dfe40(CSprite2d* self, f32 x, f32 y, f32 w, f32 h, CRGBA* col);
void CSprite2d_Draw(CSprite2d* self, CRect* rect, CRGBA* col) __asm__("FUN_003dff20");
void FUN_003dff80(CSprite2d* self, CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2);
void FUN_003dffd0(CSprite2d* self, CRect* rect, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3);
void FUN_003e0028(CSprite2d* self, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col);
void FUN_003e00a8(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col);
void FUN_003e0198(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, s32 bScale);
void FUN_003e0368(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3);
void FUN_003e04d0(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2);
void FUN_003e0720(s32 n, f32* positions, f32* uvs, CRGBA* col);
void FUN_003e0820(s32 n, f32* positions);
void FUN_003e0888(RwIm2DVertex* verts, CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2);
void FUN_003e0ad0(CSprite2d* self);
void CSprite2d_DrawRect(CRect* r, CRGBA* col, s32 bScale) __asm__("FUN_003e0b10");
void FUN_003e0bd8(CRect* r, CRGBA* col);
void FUN_003e0c18(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3);
void FUN_003e0c90(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3);
}

extern "C" CSprite2d* FUN_003dfb58(CSprite2d* self) {
    self->m_pTexture = NULL;
    return self;
}

extern "C" void FUN_003dfb68(CSprite2d* self, u32 __in_chrg) {
    FUN_003dfbb0(self);
    if (__in_chrg & 1) {
        FreeMemory(self);
    }
}

void FUN_003dfbb0(CSprite2d* self) {
    if (self->m_pTexture != NULL) {
        self->m_pTexture = NULL;
    }
}

extern "C" void FUN_003dfbc8(CSprite2d* self, const char* name) {
    FUN_003dfbb0(self);
    if (name != NULL) {
        self->m_pTexture = RwTextureRead(name, NULL);
    }
}

void FUN_003dfc10(CSprite2d* self, const char* name, const char* mask) {
    if (name != NULL && mask != NULL) {
        self->m_pTexture = RwTextureRead(name, mask);
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_003dfc50(void) {
    D_004CD624 = 0;
    D_004CD628 = 0;
    f32 f = RwCameraGetNearClipPlane(Scene_camera);
    D_004CD630 = 0xFFFFFE;
    D_0048A0D8 = 640.0f / 480.0f;
    D_0048A0DC = 448.0f / 272.0f;
    D_004CD62C = 1.0f / f;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003dfc50);
#endif

INCLUDE_ASM("asm/nonmatchings/sprite2d", func_003DFCE0);

void FUN_003dfce8(CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    FUN_003e0888(&TempBufferRenderVertices[D_004CD624], rect, col, col, col, col, u0, v0, u1, v1, u3, v3, u2, v2);
    s16* pIndexList = &TempBufferRenderIndexList[D_004CD628];
    pIndexList[0] = D_004CD624;
    pIndexList[1] = D_004CD624 + 1;
    pIndexList[2] = D_004CD624 + 2;
    pIndexList[3] = D_004CD624 + 3;
    pIndexList[4] = D_004CD624;
    pIndexList[5] = D_004CD624 + 2;
    D_004CD628 += 6;
    D_004CD624 += 4;
    if (FUN_003dfda0()) {
        FUN_003dfdd8();
    }
}

s32 FUN_003dfda0(void) {
    return (D_004CD624 > 0x17C || D_004CD628 > 0x3FA);
}

void FUN_003dfdd8(void) {
    if (D_004CD624 > 0) {
        RwRenderStateSet(7, 2);
        FUN_002fbe68(3, TempBufferRenderVertices, D_004CD624, TempBufferRenderIndexList, D_004CD628);
        D_004CD624 = 0;
        D_004CD628 = 0;
    }
}

void FUN_003dfe40(CSprite2d* self, f32 x, f32 y, f32 w, f32 h, CRGBA* col) {
    CRect r;
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    CRect_Init(x, y, x + w, y + h, &r);
    FUN_003e0198(&r, col, col, col, col, 1);
    FUN_003e0ad0(self);
    FUN_002fbe08(5, D_0072A510, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
}

extern "C" void FUN_003dff20(CSprite2d* self, CRect* rect, CRGBA* col) {
    FUN_003e0198(rect, col, col, col, col, 1);
    FUN_003e0ad0(self);
    FUN_002fbe08(5, D_0072A510, 4);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/sprite2d", func_003DFF78);

void FUN_003dff80(CSprite2d* self, CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    FUN_003e04d0(rect, col, col, col, col, u0, v0, u1, v1, u3, v3, u2, v2);
    FUN_003e0ad0(self);
    FUN_002fbe08(5, D_0072A510, 4);
}

void FUN_003dffd0(CSprite2d* self, CRect* rect, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    FUN_003e0198(rect, c0, c1, c2, c3, 1);
    FUN_003e0ad0(self);
    FUN_002fbe08(5, D_0072A510, 4);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e0028(CSprite2d* self, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col) {
    f32 sy = D_0048A0DC;
    f32 sx = D_0048A0D8;
    FUN_003e0368(x1 * sx, y1 * sy,
                 x2 * sx, y2 * sy,
                 x3 * sx, y3 * sy,
                 x4 * sx, y4 * sy,
                 col, col, col, col);
    FUN_003e0ad0(self);
    FUN_002fbe08(5, D_0072A510, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0028);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e00a8(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col) {
    f32 sy = D_0048A0DC;
    f32 sx = D_0048A0D8;
    FUN_003e0368(x1 * sx, y1 * sy,
                 x2 * sx, y2 * sy,
                 x3 * sx, y3 * sy,
                 x4 * sx, y4 * sy,
                 col, col, col, col);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(5, 1);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    if (col->a == 255) {
        RwRenderStateSet(10, 0);
    } else {
        RwRenderStateSet(10, 1);
    }
    FUN_002fbe08(5, D_0072A510, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e00a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e0198(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, s32 bScale) {
    CRect rect = *r;
    if (bScale) {
        rect.left *= D_0048A0D8;
        rect.top *= D_0048A0DC;
        rect.right *= D_0048A0D8;
        rect.bottom *= D_0048A0DC;
    }

    D_0072A510[0].x = (s16)(s32)rect.left;
    D_0072A510[0].y = (s16)(s32)rect.bottom;
    D_0072A510[0].z = D_004CD630;
    D_0072A510[0].u = 0;
    D_0072A510[0].v = 0;
    D_0072A510[0].r = c2->r;
    D_0072A510[0].g = c2->g;
    D_0072A510[0].b = c2->b;
    D_0072A510[0].a = c2->a;

    D_0072A510[1].x = (s16)(s32)rect.right;
    D_0072A510[1].y = (s16)(s32)rect.bottom;
    D_0072A510[1].z = D_004CD630;
    D_0072A510[1].u = 0x8000;
    D_0072A510[1].v = 0;
    D_0072A510[1].r = c3->r;
    D_0072A510[1].g = c3->g;
    D_0072A510[1].b = c3->b;
    D_0072A510[1].a = c3->a;

    D_0072A510[2].x = (s16)(s32)rect.right;
    D_0072A510[2].y = (s16)(s32)rect.top;
    D_0072A510[2].z = D_004CD630;
    D_0072A510[2].u = 0x8000;
    D_0072A510[2].v = 0x8000;
    D_0072A510[2].r = c1->r;
    D_0072A510[2].g = c1->g;
    D_0072A510[2].b = c1->b;
    D_0072A510[2].a = c1->a;

    D_0072A510[3].x = (s16)(s32)rect.left;
    D_0072A510[3].y = (s16)(s32)rect.top;
    D_0072A510[3].z = D_004CD630;
    D_0072A510[3].u = 0;
    D_0072A510[3].v = 0x8000;
    D_0072A510[3].r = c0->r;
    D_0072A510[3].g = c0->g;
    D_0072A510[3].b = c0->b;
    D_0072A510[3].a = c0->a;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0198);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e0368(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    D_0072A510[0].x = (s16)(s32)x3;
    D_0072A510[0].y = (s16)(s32)y3;
    D_0072A510[0].z = D_004CD630;
    D_0072A510[0].u = 0;
    D_0072A510[0].v = 0;
    D_0072A510[0].r = c2->r;
    D_0072A510[0].g = c2->g;
    D_0072A510[0].b = c2->b;
    D_0072A510[0].a = c2->a;

    D_0072A510[1].x = (s16)(s32)x4;
    D_0072A510[1].y = (s16)(s32)y4;
    D_0072A510[1].z = D_004CD630;
    D_0072A510[1].u = 0x8000;
    D_0072A510[1].v = 0;
    D_0072A510[1].r = c3->r;
    D_0072A510[1].g = c3->g;
    D_0072A510[1].b = c3->b;
    D_0072A510[1].a = c3->a;

    D_0072A510[2].x = (s16)(s32)x2;
    D_0072A510[2].y = (s16)(s32)y2;
    D_0072A510[2].z = D_004CD630;
    D_0072A510[2].u = 0x8000;
    D_0072A510[2].v = 0x8000;
    D_0072A510[2].r = c1->r;
    D_0072A510[2].g = c1->g;
    D_0072A510[2].b = c1->b;
    D_0072A510[2].a = c1->a;

    D_0072A510[3].x = (s16)(s32)x1;
    D_0072A510[3].y = (s16)(s32)y1;
    D_0072A510[3].z = D_004CD630;
    D_0072A510[3].u = 0;
    D_0072A510[3].v = 0x8000;
    D_0072A510[3].r = c0->r;
    D_0072A510[3].g = c0->g;
    D_0072A510[3].b = c0->b;
    D_0072A510[3].a = c0->a;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0368);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e04d0(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    D_0072A510[0].x = (s16)(s32)(r->left * D_0048A0D8);
    D_0072A510[0].y = (s16)(s32)(r->bottom * D_0048A0DC);
    D_0072A510[0].z = D_004CD630;
    D_0072A510[0].u = (s16)(s32)(u0 * 32768.0f + 0.5f);
    D_0072A510[0].v = (s16)(s32)(v0 * 32768.0f + 0.5f);
    D_0072A510[0].r = c2->r;
    D_0072A510[0].g = c2->g;
    D_0072A510[0].b = c2->b;
    D_0072A510[0].a = c2->a;

    D_0072A510[1].x = (s16)(s32)(r->right * D_0048A0D8);
    D_0072A510[1].y = (s16)(s32)(r->bottom * D_0048A0DC);
    D_0072A510[1].z = D_004CD630;
    D_0072A510[1].u = (s16)(s32)(u1 * 32768.0f + 0.5f);
    D_0072A510[1].v = (s16)(s32)(v1 * 32768.0f + 0.5f);
    D_0072A510[1].r = c3->r;
    D_0072A510[1].g = c3->g;
    D_0072A510[1].b = c3->b;
    D_0072A510[1].a = c3->a;

    D_0072A510[2].x = (s16)(s32)(r->right * D_0048A0D8);
    D_0072A510[2].y = (s16)(s32)(r->top * D_0048A0DC);
    D_0072A510[2].z = D_004CD630;
    D_0072A510[2].u = (s16)(s32)(u2 * 32768.0f + 0.5f);
    D_0072A510[2].v = (s16)(s32)(v2 * 32768.0f + 0.5f);
    D_0072A510[2].r = c1->r;
    D_0072A510[2].g = c1->g;
    D_0072A510[2].b = c1->b;
    D_0072A510[2].a = c1->a;

    D_0072A510[3].x = (s16)(s32)(r->left * D_0048A0D8);
    D_0072A510[3].y = (s16)(s32)(r->top * D_0048A0DC);
    D_0072A510[3].z = D_004CD630;
    D_0072A510[3].u = (s16)(s32)(u3 * 32768.0f + 0.5f);
    D_0072A510[3].v = (s16)(s32)(v3 * 32768.0f + 0.5f);
    D_0072A510[3].r = c0->r;
    D_0072A510[3].g = c0->g;
    D_0072A510[3].b = c0->b;
    D_0072A510[3].a = c0->a;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e04d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e0720(s32 n, f32* positions, f32* uvs, CRGBA* col) {
    for (s32 i = 0; i < n; i++) {
        D_0072A510[i].x = (s16)(s32)positions[i * 2 + 0];
        D_0072A510[i].y = (s16)(s32)positions[i * 2 + 1];
        D_0072A510[i].z = (s32)((f32)D_004CD630 - 1.0f);
        D_0072A510[i].u = (s16)(s32)(uvs[i * 2 + 0] * 32768.0f + 0.5f);
        D_0072A510[i].v = (s16)(s32)(uvs[i * 2 + 1] * 32768.0f + 0.5f);
        D_0072A510[i].r = col->r;
        D_0072A510[i].g = col->g;
        D_0072A510[i].b = col->b;
        D_0072A510[i].a = col->a;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0720);
#endif

void FUN_003e0820(s32 n, f32* positions) {
    u32 z = D_004CD630;
    for (s32 i = 0; i < n; i++) {
        f32 x = positions[i * 2 + 0];
        f32 y = positions[i * 2 + 1];
        D_0072A510[i].z = z;
        D_0072A510[i].r = 255;
        D_0072A510[i].g = 255;
        D_0072A510[i].x = (s16)(s32)x;
        D_0072A510[i].y = (s16)(s32)y;
        D_0072A510[i].b = 255;
        D_0072A510[i].a = 255;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003e0888(RwIm2DVertex* verts, CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    verts[0].x = (s16)(s32)(r->left * D_0048A0D8);
    verts[0].y = (s16)(s32)(r->bottom * D_0048A0DC);
    verts[0].z = D_004CD630;
    verts[0].u = (s16)(s32)(u0 * 32768.0f + 0.5f);
    verts[0].v = (s16)(s32)(v0 * 32768.0f + 0.5f);
    verts[0].r = c2->r;
    verts[0].g = c2->g;
    verts[0].b = c2->b;
    verts[0].a = c2->a;

    verts[1].x = (s16)(s32)(r->right * D_0048A0D8);
    verts[1].y = (s16)(s32)(r->bottom * D_0048A0DC);
    verts[1].z = D_004CD630;
    verts[1].u = (s16)(s32)(u1 * 32768.0f + 0.5f);
    verts[1].v = (s16)(s32)(v1 * 32768.0f + 0.5f);
    verts[1].r = c3->r;
    verts[1].g = c3->g;
    verts[1].b = c3->b;
    verts[1].a = c3->a;

    verts[2].x = (s16)(s32)(r->right * D_0048A0D8);
    verts[2].y = (s16)(s32)(r->top * D_0048A0DC);
    verts[2].z = D_004CD630;
    verts[2].u = (s16)(s32)(u2 * 32768.0f + 0.5f);
    verts[2].v = (s16)(s32)(v2 * 32768.0f + 0.5f);
    verts[2].r = c1->r;
    verts[2].g = c1->g;
    verts[2].b = c1->b;
    verts[2].a = c1->a;

    verts[3].x = (s16)(s32)(r->left * D_0048A0D8);
    verts[3].y = (s16)(s32)(r->top * D_0048A0DC);
    verts[3].z = D_004CD630;
    verts[3].u = (s16)(s32)(u3 * 32768.0f + 0.5f);
    verts[3].v = (s16)(s32)(v3 * 32768.0f + 0.5f);
    verts[3].r = c0->r;
    verts[3].g = c0->g;
    verts[3].b = c0->b;
    verts[3].a = c0->a;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0888);
#endif

void FUN_003e0ad0(CSprite2d* self) {
    if (self->m_pTexture == NULL) {
        RwRenderStateSet(1, 0);
    } else {
        RwRenderStateSet(1, *(s32*)self->m_pTexture);
    }
}

extern "C" void FUN_003e0b10(CRect* r, CRGBA* col, s32 bScale) {
    FUN_003e0198(r, col, col, col, col, bScale);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(5, 1);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    if (col->a == 255) {
        RwRenderStateSet(10, 0);
    } else {
        RwRenderStateSet(10, 1);
    }
    FUN_002fbe08(5, D_0072A510, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
}

void FUN_003e0bd8(CRect* r, CRGBA* col) {
    FUN_003e0198(r, col, col, col, col, 1);
    FUN_002fbe08(5, D_0072A510, 4);
}

void FUN_003e0c18(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    FUN_003e0198(r, c0, c1, c2, c3, 1);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 0);
    FUN_002fbe08(5, D_0072A510, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
}

void FUN_003e0c90(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    FUN_003e0368(x1, y1, x2, y2, x3, y3, x4, y4, c0, c1, c2, c3);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(5, 2);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    if (c0->a == 255 && c1->a == 255 && c2->a == 255 && c3->a == 255) {
        RwRenderStateSet(10, 0);
    } else {
        RwRenderStateSet(10, 1);
    }
    FUN_002fbe08(5, D_0072A510, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
}

__asm__(".balign 16\n");
