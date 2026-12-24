#include "CSkidmarks.h"

extern "C" {
    extern CSkidmark D_00712780[NUMSKIDMARKS];
    extern u16 D_00715B80[];
    extern u8 TempBufferRenderVertices[] __asm__("D_00709650");
    extern void** D_0048A5B0;
    extern u8* gTimeCycle __asm__("D_00486838");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern const char D_004C37C8[];
    extern const char D_004C37D8[];

    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(s32 slot) __asm__("FUN_003a5ad8");
    void** RwTextureRead(const char* name, s32 arg) __asm__("FUN_00346c80");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    void RwRenderStateSet(s32 state, s32 val) __asm__("FUN_00175198");
    void SetRGBA(u32* out, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    s32 RwIm3DTransform(void* verts, s32 numVerts, s32 a, s32 b) __asm__("FUN_002fbfa8");
    void RwIm3DRenderIndexedPrimitive(s32 prim, u16* indices, s32 numIndices) __asm__("FUN_002fc2e8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");

    void FUN_00407478(void);
    void FUN_00407590(void);
    void FUN_004076b0(void);
    void CWorld_AddSkidMark(f32 dirX, f32 dirY, s32 id, const CVectorPad* pos, s32 type, u32* pStop) __asm__("FUN_00407b68");
    void FUN_00407fb0(s32 initialize_p, s32 priority);
}

static inline f32 SqrtF(f32 x) {
    f32 r;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 AbsF(f32 x) {
    f32 r;
    __asm__("abs.s\t%0,%1" : "=f"(r) : "f"(x));
    return r;
}

void FUN_00407478(void) {
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(D_004C37C8));
    D_0048A5B0 = RwTextureRead(D_004C37D8, 0);
    CTxdStore_PopCurrentTxd();

    for (s32 i = 0; i < NUMSKIDMARKS; i++) {
        D_00712780[i].m_state = 0;
        D_00712780[i].m_bActive = 0;
    }

    u16* idx = D_00715B80;
    for (s32 i = 0; i < 16; i++, idx += 6) {
        idx[0] = i * 2;
        idx[1] = i * 2 + 2;
        idx[2] = i * 2 + 1;
        idx[3] = i * 2 + 1;
        idx[4] = i * 2 + 2;
        idx[5] = i * 2 + 3;
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/skidmarks", func_00407580);

// Byte-matched against ee-gcc2.95.3
void FUN_00407590(void) {
    u32 now = m_snTimeInMilliseconds;
    u32 t1 = now + 2500;
    u32 t2 = now + 5000;
    u32 t3 = now + 10000;
    u32 t4 = now + 20000;
    for (s32 i = 0; i < NUMSKIDMARKS; i++) {
        CSkidmark* s = &D_00712780[i];
        switch (s->m_state) {
        case 1: {
            u8 active = s->m_bActive;
            if (active == 0) {
                s->m_state = 2;
                if ((s16)s->m_numParts < 4) {
                    s->m_fadeStart = t1;
                    s->m_fadeEnd = t2;
                } else if ((s16)s->m_numParts < 9) {
                    s->m_fadeStart = t2;
                    s->m_fadeEnd = t3;
                } else {
                    s->m_fadeStart = t3;
                    s->m_fadeEnd = t4;
                }
            }
            break;
        }
        case 2:
            if (now > s->m_fadeEnd) {
                s->m_state = 0;
            }
            break;
        }
        s->m_bActive = 0;
    }
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_004076b0(void) {
    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(1, (s32)*D_0048A5B0);

    for (s32 i = 0; i < NUMSKIDMARKS; i++) {
        CSkidmark* s = &D_00712780[i];
        if (s->m_state != 0 && (s16)s->m_numParts > 0) {
            u32 col = 0xFF000000;
            switch ((s32)s->m_type) {
            case 0:
                SetRGBA(&col, 0, 0, 0, 0xFF);
                break;
            case 1:
                SetRGBA(&col, 0x32, 0x1E, 9, 0xFF);
                break;
            case 2:
                SetRGBA(&col, 0x2D, 0x2D, 0x1E, 0xFF);
                break;
            case 3:
                SetRGBA(&col, 0x3C, 0x0F, 4, 0xFF);
                break;
            }
            u8 r = (u8)((f32)(col & 0xFF) * (*(f32*)(gTimeCycle + 0x328C) + *(f32*)(gTimeCycle + 0x32B0) * 0.5f));
            u8 g = (u8)((f32)((col >> 8) & 0xFF) * (*(f32*)(gTimeCycle + 0x3290) + *(f32*)(gTimeCycle + 0x32B4) * 0.5f));
            u8 b = (u8)((f32)((col >> 16) & 0xFF) * (*(f32*)(gTimeCycle + 0x3294) + *(f32*)(gTimeCycle + 0x32B8) * 0.5f));

            s32 alphaScale;
            if (s->m_state == 1 || m_snTimeInMilliseconds < s->m_fadeStart) {
                alphaScale = 190;
            } else {
                alphaScale = (s16)(((s32)(s->m_fadeEnd - m_snTimeInMilliseconds) * 190) / (s32)(s->m_fadeEnd - s->m_fadeStart));
            }

            s32 numParts = (s16)s->m_numParts;
            for (s32 j = 0; j <= numParts; j++) {
                u8 a;
                if (j == 0 || (j == (s16)s->m_numParts && s->m_state == 2)) {
                    a = 0;
                } else {
                    a = (u8)((alphaScale * 70) >> 8);
                }

                u8* v = TempBufferRenderVertices + j * 0x30;
                f32 vCoord = (f32)j * 5.01f;
                *(f32*)(v + 0x00) = s->m_pos[j].x + s->m_sideX[j];
                *(f32*)(v + 0x04) = s->m_pos[j].y + s->m_sideY[j];
                *(f32*)(v + 0x08) = s->m_pos[j].z + 0.1f;
                *(f32*)(v + 0x0C) = 0.0f;
                *(f32*)(v + 0x10) = vCoord;
                v[0x14] = r;
                v[0x15] = g;
                v[0x16] = b;
                v[0x17] = a;

                *(f32*)(v + 0x18) = s->m_pos[j].x - s->m_sideX[j];
                *(f32*)(v + 0x1C) = s->m_pos[j].y - s->m_sideY[j];
                *(f32*)(v + 0x20) = s->m_pos[j].z + 0.1f;
                *(f32*)(v + 0x24) = 1.0f;
                *(f32*)(v + 0x28) = vCoord;
                v[0x2C] = r;
                v[0x2D] = g;
                v[0x2E] = b;
                v[0x2F] = a;
            }

            if (RwIm3DTransform(TempBufferRenderVertices, ((s16)s->m_numParts + 1) * 2, 0, 1)) {
                RwIm3DRenderIndexedPrimitive(3, D_00715B80, (s16)s->m_numParts * 6);
                RwIm3DEnd();
            }
        }
    }

    RwRenderStateSet(10, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/skidmarks", FUN_004076b0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/skidmarks", func_00407B60);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00407b68(f32 dirX, f32 dirY, s32 id, const CVectorPad* pos, s32 type, u32* pStop) {
    u32 now = m_snTimeInMilliseconds;
    for (s32 i = 0; i < NUMSKIDMARKS; i++) {
        CSkidmark* s = &D_00712780[i];
        if (s->m_state == 1 && s->m_id == id) {
            if (((s32)s->m_type == 3) != (s32)*pStop) {
                s->m_state = 2;
                s->m_fadeStart = now + 10000;
                s->m_fadeEnd = now + 20000;
                return;
            }
            s->m_bActive = 1;
            if (now - s->m_lastUpdate <= 100) {
                s->m_pos[(s16)s->m_numParts] = *pos;
                return;
            }
            s->m_lastUpdate = now;
            if ((s16)s->m_numParts >= 15) {
                s->m_state = 2;
                s->m_fadeStart = now + 10000;
                s->m_fadeEnd = now + 20000;
                *pStop = 0;
                return;
            }
            s->m_numParts = (s16)s->m_numParts + 1;
            s->m_pos[(s16)s->m_numParts] = *pos;
            s16 n = (s16)s->m_numParts;
            f32 sideX = s->m_pos[n - 1].x - s->m_pos[n].x;
            f32 sideY = s->m_pos[n].y - s->m_pos[n - 1].y;
            f32 len = SqrtF(sideY * sideY + sideX * sideX);
            if (len > 0.0f) {
                sideX /= len;
                sideY /= len;
            } else {
                sideY = 1.0f;
            }
            f32 dLen = SqrtF(dirX * dirX + dirY * dirY);
            if (dLen > 0.0f) {
                dirX /= dLen;
                dirY /= dLen;
            } else {
                dirX = 1.0f;
            }
            f32 width = (AbsF(sideY * dirX + sideX * dirY) + 1.0f) * 0.125f;
            s->m_sideX[(s16)s->m_numParts] = sideY * width;
            s->m_sideY[(s16)s->m_numParts] = sideX * width;
            if ((s16)s->m_numParts == 1) {
                s->m_sideX[0] = s->m_sideX[1];
                s->m_sideY[0] = s->m_sideY[1];
            }
            if ((s16)s->m_numParts >= 9) {
                *pStop = 0;
            }
            return;
        }
    }

    s32 i;
    for (i = 0; i < NUMSKIDMARKS; i++) {
        if (D_00712780[i].m_state == 0) {
            break;
        }
    }
    if (i < NUMSKIDMARKS) {
        CSkidmark* s = &D_00712780[i];
        s->m_id = id;
        s->m_state = 1;
        s->m_pos[0] = *pos;
        s->m_bActive = 1;
        s->m_lastUpdate = now - 1000;
        s->m_sideX[0] = 0.0f;
        s->m_sideY[0] = 0.0f;
        s->m_numParts = 0;
        s->m_type = (*pStop != 0) ? 3 : type;
        return;
    }
    *pStop = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/skidmarks", FUN_00407b68);
#endif

void FUN_00407fb0(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 32; i-- != 0; ) {
            for (s32 j = 16; j-- != 0; ) {
            }
        }
    }
}
