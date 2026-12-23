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

extern f32 gSprite2dScaleX __asm__("D_0048A0D8");
extern f32 gSprite2dScaleY __asm__("D_0048A0DC");
extern void* Scene_camera __asm__("D_0051E490");
extern s32 TempBufferRenderVertexCount __asm__("D_004CD624");
extern s32 TempBufferRenderIndexCount __asm__("D_004CD628");
extern f32 gSprite2dRecipNearClip __asm__("D_004CD62C");
extern u32 gSprite2dNearScreenZ __asm__("D_004CD630");
extern RwIm2DVertex TempBufferRenderVertices[] __asm__("D_00709650");
extern s16 TempBufferRenderIndexList[] __asm__("D_0070C650");
extern RwIm2DVertex gSprite2dVertices[] __asm__("D_0072A510");

extern "C" {
void RwRenderStateSet(s32 state, s32 value) __asm__("FUN_00175198");
f32 RwCameraGetNearClipPlane(void* camera) __asm__("FUN_0018f448");
void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void CRect_Init(f32 x1, f32 y1, f32 x2, f32 y2, CRect* out) __asm__("FUN_002bf1d8");
void RwIm2DRenderPrimitive(s32 primType, RwIm2DVertex* verts, s32 numVerts) __asm__("FUN_002fbe08");
void RwIm2DRenderIndexedPrimitive(s32 primType, RwIm2DVertex* verts, s32 numVerts, s16* indices, s32 numIndices) __asm__("FUN_002fbe68");
void* RwTextureRead(const char* name, const char* mask) __asm__("FUN_00346c80");

CSprite2d* CSprite2d_ctor(CSprite2d* self) __asm__("FUN_003dfb58");
void CSprite2d_dtor(CSprite2d* self, u32 __in_chrg) __asm__("FUN_003dfb68");
void CSprite2d_Delete(CSprite2d* self) __asm__("FUN_003dfbb0");
void CSprite2d_SetTexture(CSprite2d* self, const char* name) __asm__("FUN_003dfbc8");
void CSprite2d_SetTextureMask(CSprite2d* self, const char* name, const char* mask) __asm__("FUN_003dfc10");
void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
void CSprite2d_AddToBuffer(CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) __asm__("FUN_003dfce8");
s32 CSprite2d_IsBufferFull(void) __asm__("FUN_003dfda0");
void CSprite2d_DrawBuffer(void) __asm__("FUN_003dfdd8");
void CSprite2d_DrawXYWH(CSprite2d* self, f32 x, f32 y, f32 w, f32 h, CRGBA* col) __asm__("FUN_003dfe40");
void CSprite2d_Draw(CSprite2d* self, CRect* rect, CRGBA* col) __asm__("FUN_003dff20");
void CSprite2d_DrawUV(CSprite2d* self, CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) __asm__("FUN_003dff80");
void CSprite2d_DrawColored(CSprite2d* self, CRect* rect, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) __asm__("FUN_003dffd0");
void CSprite2d_DrawQuad(CSprite2d* self, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col) __asm__("FUN_003e0028");
void CSprite2d_003e00a8(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col) __asm__("FUN_003e00a8");
void CSprite2d_003e0198(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, s32 bScale) __asm__("FUN_003e0198");
void CSprite2d_003e0368(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) __asm__("FUN_003e0368");
void CSprite2d_003e04d0(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) __asm__("FUN_003e04d0");
void CSprite2d_003e0720(s32 n, f32* positions, f32* uvs, CRGBA* col) __asm__("FUN_003e0720");
void CSprite2d_003e0820(s32 n, f32* positions) __asm__("FUN_003e0820");
void CSprite2d_003e0888(RwIm2DVertex* verts, CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) __asm__("FUN_003e0888");
void CSprite2d_SetRenderState(CSprite2d* self) __asm__("FUN_003e0ad0");
void CSprite2d_DrawRect(CRect* r, CRGBA* col, s32 bScale) __asm__("FUN_003e0b10");
void CSprite2d_003e0bd8(CRect* r, CRGBA* col) __asm__("FUN_003e0bd8");
void CSprite2d_003e0c18(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) __asm__("FUN_003e0c18");
void CSprite2d_003e0c90(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) __asm__("FUN_003e0c90");
}

extern "C" CSprite2d* CSprite2d_ctor(CSprite2d* self) {
    self->m_pTexture = NULL;
    return self;
}

extern "C" void CSprite2d_dtor(CSprite2d* self, u32 __in_chrg) {
    CSprite2d_Delete(self);
    if (__in_chrg & 1) {
        FreeMemory(self);
    }
}

void CSprite2d_Delete(CSprite2d* self) {
    if (self->m_pTexture != NULL) {
        self->m_pTexture = NULL;
    }
}

extern "C" void CSprite2d_SetTexture(CSprite2d* self, const char* name) {
    CSprite2d_Delete(self);
    if (name != NULL) {
        self->m_pTexture = RwTextureRead(name, NULL);
    }
}

void CSprite2d_SetTextureMask(CSprite2d* self, const char* name, const char* mask) {
    if (name != NULL && mask != NULL) {
        self->m_pTexture = RwTextureRead(name, mask);
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void CSprite2d_InitPerFrame(void) {
    TempBufferRenderVertexCount = 0;
    TempBufferRenderIndexCount = 0;
    f32 f = RwCameraGetNearClipPlane(Scene_camera);
    gSprite2dNearScreenZ = 0xFFFFFE;
    gSprite2dScaleX = 640.0f / 480.0f;
    gSprite2dScaleY = 448.0f / 272.0f;
    gSprite2dRecipNearClip = 1.0f / f;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003dfc50);
#endif

INCLUDE_ASM("asm/nonmatchings/sprite2d", func_003DFCE0);

void CSprite2d_AddToBuffer(CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    CSprite2d_003e0888(&TempBufferRenderVertices[TempBufferRenderVertexCount], rect, col, col, col, col, u0, v0, u1, v1, u3, v3, u2, v2);
    s16* pIndexList = &TempBufferRenderIndexList[TempBufferRenderIndexCount];
    pIndexList[0] = TempBufferRenderVertexCount;
    pIndexList[1] = TempBufferRenderVertexCount + 1;
    pIndexList[2] = TempBufferRenderVertexCount + 2;
    pIndexList[3] = TempBufferRenderVertexCount + 3;
    pIndexList[4] = TempBufferRenderVertexCount;
    pIndexList[5] = TempBufferRenderVertexCount + 2;
    TempBufferRenderIndexCount += 6;
    TempBufferRenderVertexCount += 4;
    if (CSprite2d_IsBufferFull()) {
        CSprite2d_DrawBuffer();
    }
}

s32 CSprite2d_IsBufferFull(void) {
    return (TempBufferRenderVertexCount > 0x17C || TempBufferRenderIndexCount > 0x3FA);
}

void CSprite2d_DrawBuffer(void) {
    if (TempBufferRenderVertexCount > 0) {
        RwRenderStateSet(7, 2);
        RwIm2DRenderIndexedPrimitive(3, TempBufferRenderVertices, TempBufferRenderVertexCount, TempBufferRenderIndexList, TempBufferRenderIndexCount);
        TempBufferRenderVertexCount = 0;
        TempBufferRenderIndexCount = 0;
    }
}

void CSprite2d_DrawXYWH(CSprite2d* self, f32 x, f32 y, f32 w, f32 h, CRGBA* col) {
    CRect r;
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    CRect_Init(x, y, x + w, y + h, &r);
    CSprite2d_003e0198(&r, col, col, col, col, 1);
    CSprite2d_SetRenderState(self);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
}

extern "C" void CSprite2d_Draw(CSprite2d* self, CRect* rect, CRGBA* col) {
    CSprite2d_003e0198(rect, col, col, col, col, 1);
    CSprite2d_SetRenderState(self);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/sprite2d", func_003DFF78);

void CSprite2d_DrawUV(CSprite2d* self, CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    CSprite2d_003e04d0(rect, col, col, col, col, u0, v0, u1, v1, u3, v3, u2, v2);
    CSprite2d_SetRenderState(self);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
}

void CSprite2d_DrawColored(CSprite2d* self, CRect* rect, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    CSprite2d_003e0198(rect, c0, c1, c2, c3, 1);
    CSprite2d_SetRenderState(self);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_DrawQuad(CSprite2d* self, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col) {
    f32 sy = gSprite2dScaleY;
    f32 sx = gSprite2dScaleX;
    CSprite2d_003e0368(x1 * sx, y1 * sy,
                 x2 * sx, y2 * sy,
                 x3 * sx, y3 * sy,
                 x4 * sx, y4 * sy,
                 col, col, col, col);
    CSprite2d_SetRenderState(self);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0028);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_003e00a8(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* col) {
    f32 sy = gSprite2dScaleY;
    f32 sx = gSprite2dScaleX;
    CSprite2d_003e0368(x1 * sx, y1 * sy,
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
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e00a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_003e0198(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, s32 bScale) {
    CRect rect = *r;
    if (bScale) {
        rect.left *= gSprite2dScaleX;
        rect.top *= gSprite2dScaleY;
        rect.right *= gSprite2dScaleX;
        rect.bottom *= gSprite2dScaleY;
    }

    gSprite2dVertices[0].x = (s16)(s32)rect.left;
    gSprite2dVertices[0].y = (s16)(s32)rect.bottom;
    gSprite2dVertices[0].z = gSprite2dNearScreenZ;
    gSprite2dVertices[0].u = 0;
    gSprite2dVertices[0].v = 0;
    gSprite2dVertices[0].r = c2->r;
    gSprite2dVertices[0].g = c2->g;
    gSprite2dVertices[0].b = c2->b;
    gSprite2dVertices[0].a = c2->a;

    gSprite2dVertices[1].x = (s16)(s32)rect.right;
    gSprite2dVertices[1].y = (s16)(s32)rect.bottom;
    gSprite2dVertices[1].z = gSprite2dNearScreenZ;
    gSprite2dVertices[1].u = 0x8000;
    gSprite2dVertices[1].v = 0;
    gSprite2dVertices[1].r = c3->r;
    gSprite2dVertices[1].g = c3->g;
    gSprite2dVertices[1].b = c3->b;
    gSprite2dVertices[1].a = c3->a;

    gSprite2dVertices[2].x = (s16)(s32)rect.right;
    gSprite2dVertices[2].y = (s16)(s32)rect.top;
    gSprite2dVertices[2].z = gSprite2dNearScreenZ;
    gSprite2dVertices[2].u = 0x8000;
    gSprite2dVertices[2].v = 0x8000;
    gSprite2dVertices[2].r = c1->r;
    gSprite2dVertices[2].g = c1->g;
    gSprite2dVertices[2].b = c1->b;
    gSprite2dVertices[2].a = c1->a;

    gSprite2dVertices[3].x = (s16)(s32)rect.left;
    gSprite2dVertices[3].y = (s16)(s32)rect.top;
    gSprite2dVertices[3].z = gSprite2dNearScreenZ;
    gSprite2dVertices[3].u = 0;
    gSprite2dVertices[3].v = 0x8000;
    gSprite2dVertices[3].r = c0->r;
    gSprite2dVertices[3].g = c0->g;
    gSprite2dVertices[3].b = c0->b;
    gSprite2dVertices[3].a = c0->a;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0198);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_003e0368(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    gSprite2dVertices[0].x = (s16)(s32)x3;
    gSprite2dVertices[0].y = (s16)(s32)y3;
    gSprite2dVertices[0].z = gSprite2dNearScreenZ;
    gSprite2dVertices[0].u = 0;
    gSprite2dVertices[0].v = 0;
    gSprite2dVertices[0].r = c2->r;
    gSprite2dVertices[0].g = c2->g;
    gSprite2dVertices[0].b = c2->b;
    gSprite2dVertices[0].a = c2->a;

    gSprite2dVertices[1].x = (s16)(s32)x4;
    gSprite2dVertices[1].y = (s16)(s32)y4;
    gSprite2dVertices[1].z = gSprite2dNearScreenZ;
    gSprite2dVertices[1].u = 0x8000;
    gSprite2dVertices[1].v = 0;
    gSprite2dVertices[1].r = c3->r;
    gSprite2dVertices[1].g = c3->g;
    gSprite2dVertices[1].b = c3->b;
    gSprite2dVertices[1].a = c3->a;

    gSprite2dVertices[2].x = (s16)(s32)x2;
    gSprite2dVertices[2].y = (s16)(s32)y2;
    gSprite2dVertices[2].z = gSprite2dNearScreenZ;
    gSprite2dVertices[2].u = 0x8000;
    gSprite2dVertices[2].v = 0x8000;
    gSprite2dVertices[2].r = c1->r;
    gSprite2dVertices[2].g = c1->g;
    gSprite2dVertices[2].b = c1->b;
    gSprite2dVertices[2].a = c1->a;

    gSprite2dVertices[3].x = (s16)(s32)x1;
    gSprite2dVertices[3].y = (s16)(s32)y1;
    gSprite2dVertices[3].z = gSprite2dNearScreenZ;
    gSprite2dVertices[3].u = 0;
    gSprite2dVertices[3].v = 0x8000;
    gSprite2dVertices[3].r = c0->r;
    gSprite2dVertices[3].g = c0->g;
    gSprite2dVertices[3].b = c0->b;
    gSprite2dVertices[3].a = c0->a;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0368);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_003e04d0(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    gSprite2dVertices[0].x = (s16)(s32)(r->left * gSprite2dScaleX);
    gSprite2dVertices[0].y = (s16)(s32)(r->bottom * gSprite2dScaleY);
    gSprite2dVertices[0].z = gSprite2dNearScreenZ;
    gSprite2dVertices[0].u = (s16)(s32)(u0 * 32768.0f + 0.5f);
    gSprite2dVertices[0].v = (s16)(s32)(v0 * 32768.0f + 0.5f);
    gSprite2dVertices[0].r = c2->r;
    gSprite2dVertices[0].g = c2->g;
    gSprite2dVertices[0].b = c2->b;
    gSprite2dVertices[0].a = c2->a;

    gSprite2dVertices[1].x = (s16)(s32)(r->right * gSprite2dScaleX);
    gSprite2dVertices[1].y = (s16)(s32)(r->bottom * gSprite2dScaleY);
    gSprite2dVertices[1].z = gSprite2dNearScreenZ;
    gSprite2dVertices[1].u = (s16)(s32)(u1 * 32768.0f + 0.5f);
    gSprite2dVertices[1].v = (s16)(s32)(v1 * 32768.0f + 0.5f);
    gSprite2dVertices[1].r = c3->r;
    gSprite2dVertices[1].g = c3->g;
    gSprite2dVertices[1].b = c3->b;
    gSprite2dVertices[1].a = c3->a;

    gSprite2dVertices[2].x = (s16)(s32)(r->right * gSprite2dScaleX);
    gSprite2dVertices[2].y = (s16)(s32)(r->top * gSprite2dScaleY);
    gSprite2dVertices[2].z = gSprite2dNearScreenZ;
    gSprite2dVertices[2].u = (s16)(s32)(u2 * 32768.0f + 0.5f);
    gSprite2dVertices[2].v = (s16)(s32)(v2 * 32768.0f + 0.5f);
    gSprite2dVertices[2].r = c1->r;
    gSprite2dVertices[2].g = c1->g;
    gSprite2dVertices[2].b = c1->b;
    gSprite2dVertices[2].a = c1->a;

    gSprite2dVertices[3].x = (s16)(s32)(r->left * gSprite2dScaleX);
    gSprite2dVertices[3].y = (s16)(s32)(r->top * gSprite2dScaleY);
    gSprite2dVertices[3].z = gSprite2dNearScreenZ;
    gSprite2dVertices[3].u = (s16)(s32)(u3 * 32768.0f + 0.5f);
    gSprite2dVertices[3].v = (s16)(s32)(v3 * 32768.0f + 0.5f);
    gSprite2dVertices[3].r = c0->r;
    gSprite2dVertices[3].g = c0->g;
    gSprite2dVertices[3].b = c0->b;
    gSprite2dVertices[3].a = c0->a;
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e04d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_003e0720(s32 n, f32* positions, f32* uvs, CRGBA* col) {
    for (s32 i = 0; i < n; i++) {
        gSprite2dVertices[i].x = (s16)(s32)positions[i * 2 + 0];
        gSprite2dVertices[i].y = (s16)(s32)positions[i * 2 + 1];
        gSprite2dVertices[i].z = (s32)((f32)gSprite2dNearScreenZ - 1.0f);
        gSprite2dVertices[i].u = (s16)(s32)(uvs[i * 2 + 0] * 32768.0f + 0.5f);
        gSprite2dVertices[i].v = (s16)(s32)(uvs[i * 2 + 1] * 32768.0f + 0.5f);
        gSprite2dVertices[i].r = col->r;
        gSprite2dVertices[i].g = col->g;
        gSprite2dVertices[i].b = col->b;
        gSprite2dVertices[i].a = col->a;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/sprite2d", FUN_003e0720);
#endif

void CSprite2d_003e0820(s32 n, f32* positions) {
    u32 z = gSprite2dNearScreenZ;
    for (s32 i = 0; i < n; i++) {
        f32 x = positions[i * 2 + 0];
        f32 y = positions[i * 2 + 1];
        gSprite2dVertices[i].z = z;
        gSprite2dVertices[i].r = 255;
        gSprite2dVertices[i].g = 255;
        gSprite2dVertices[i].x = (s16)(s32)x;
        gSprite2dVertices[i].y = (s16)(s32)y;
        gSprite2dVertices[i].b = 255;
        gSprite2dVertices[i].a = 255;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CSprite2d_003e0888(RwIm2DVertex* verts, CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) {
    verts[0].x = (s16)(s32)(r->left * gSprite2dScaleX);
    verts[0].y = (s16)(s32)(r->bottom * gSprite2dScaleY);
    verts[0].z = gSprite2dNearScreenZ;
    verts[0].u = (s16)(s32)(u0 * 32768.0f + 0.5f);
    verts[0].v = (s16)(s32)(v0 * 32768.0f + 0.5f);
    verts[0].r = c2->r;
    verts[0].g = c2->g;
    verts[0].b = c2->b;
    verts[0].a = c2->a;

    verts[1].x = (s16)(s32)(r->right * gSprite2dScaleX);
    verts[1].y = (s16)(s32)(r->bottom * gSprite2dScaleY);
    verts[1].z = gSprite2dNearScreenZ;
    verts[1].u = (s16)(s32)(u1 * 32768.0f + 0.5f);
    verts[1].v = (s16)(s32)(v1 * 32768.0f + 0.5f);
    verts[1].r = c3->r;
    verts[1].g = c3->g;
    verts[1].b = c3->b;
    verts[1].a = c3->a;

    verts[2].x = (s16)(s32)(r->right * gSprite2dScaleX);
    verts[2].y = (s16)(s32)(r->top * gSprite2dScaleY);
    verts[2].z = gSprite2dNearScreenZ;
    verts[2].u = (s16)(s32)(u2 * 32768.0f + 0.5f);
    verts[2].v = (s16)(s32)(v2 * 32768.0f + 0.5f);
    verts[2].r = c1->r;
    verts[2].g = c1->g;
    verts[2].b = c1->b;
    verts[2].a = c1->a;

    verts[3].x = (s16)(s32)(r->left * gSprite2dScaleX);
    verts[3].y = (s16)(s32)(r->top * gSprite2dScaleY);
    verts[3].z = gSprite2dNearScreenZ;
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

void CSprite2d_SetRenderState(CSprite2d* self) {
    if (self->m_pTexture == NULL) {
        RwRenderStateSet(1, 0);
    } else {
        RwRenderStateSet(1, *(s32*)self->m_pTexture);
    }
}

extern "C" void CSprite2d_DrawRect(CRect* r, CRGBA* col, s32 bScale) {
    CSprite2d_003e0198(r, col, col, col, col, bScale);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(5, 1);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    if (col->a == 255) {
        RwRenderStateSet(10, 0);
    } else {
        RwRenderStateSet(10, 1);
    }
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
}

void CSprite2d_003e0bd8(CRect* r, CRGBA* col) {
    CSprite2d_003e0198(r, col, col, col, col, 1);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
}

void CSprite2d_003e0c18(CRect* r, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    CSprite2d_003e0198(r, c0, c1, c2, c3, 1);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 0);
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
}

void CSprite2d_003e0c90(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4, CRGBA* c0, CRGBA* c1, CRGBA* c2, CRGBA* c3) {
    CSprite2d_003e0368(x1, y1, x2, y2, x3, y3, x4, y4, c0, c1, c2, c3);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(5, 2);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    if (c0->a == 255 && c1->a == 255 && c2->a == 255 && c3->a == 255) {
        RwRenderStateSet(10, 0);
    } else {
        RwRenderStateSet(10, 1);
    }
    RwIm2DRenderPrimitive(5, gSprite2dVertices, 4);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(5, 2);
}

__asm__(".balign 16\n");
