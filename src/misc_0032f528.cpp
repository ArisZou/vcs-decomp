#include "common.h"
#include "CRunningScript.h"
#include "CDollarParticles.h"
#include "C3dMarkers.h"
#include "misc_0038e1f8.h"

extern "C" {
    extern void* gRadar __asm__("D_0048F548");
    extern u8 D_006F2760;
    extern u8 D_006F2768;
    extern CScriptCommandDef gScriptCommandNames __asm__("D_0072A590");
    extern const char D_004B7F20[];
    extern const char D_004B7F30[];

    extern CDollarParticles* D_00488784;
    extern const char D_004B7E50[];
    extern const char D_004B7E58[];

    extern u8 D_00490F00[];
    extern u8 D_00490E40[];
    extern u8 D_00490EA0[];
    extern u8 D_007094E8[];

    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void CRadar_ReturnZero(void*, u32, u32) __asm__("FUN_00117e28");
    void CRadar_RemoveMapEntity(void*, u32, u32) __asm__("FUN_00117e38");
    void FUN_00331660(s32, s32);

    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void DestroyRwMatrix(void*) __asm__("FUN_002c04c8");
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    s32 CTxdStore_FindTxdSlot(const char*) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(s32) __asm__("FUN_003a5ad8");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    void* RwTextureRead(const char*, s32) __asm__("FUN_00346c80");

    void ZeroMemory(void*, s32, u32) __asm__("FUN_0045cfb8");
    void FUN_0038e1f8(void*);
    void FUN_0038e350(void*);
    void FUN_0038e368(void*, s32);
    void FUN_0038e778(void*);
    s32 CRadar_GetActualBlipArrayIndex(void*, void*) __asm__("FUN_00110e78");
    void* HeapAlloc(void*, s32) __asm__("FUN_002bc730");
    void FUN_0038f5c0(void*, CNetMarkerId, void*);
    CNet3dMarkerState* FUN_0038e928(void*, CNetMarkerId);
    void FUN_00330d80(void*);
    void FUN_00331160(void*, void*, CNet3dMarkerState*, u32);

    CDollarParticles* FUN_0032f5a0(CDollarParticles*, const char*);
    void FUN_0032f6a0(CDollarParticles*, s32);
    CNet3dMarkerState* FUN_00330898(CNet3dMarkerState*, C3dMarkerData*);
    s32 FUN_003310b0(void*, void*, CNet3dMarkerState*, CNet3dMarkerState*);

    s32 FUN_00332168(s32 type);
    void FUN_00447670(s32, s32, s32, s32);
    void sceGsResetPath(void) __asm__("FUN_00447548");
    void FUN_00408840(void*, s32, u32, u32, u32, u32, s32, u32, u32, s32, u64, s32);
    s32 FUN_004089c0(void*);
    s32 FUN_004089d8(void*);
    s32 FUN_002667b0(u32, u32, s32, s32, s32, s32, s32, s32);
    s32 FUN_0040c400(void*, void*, s32, s32, s32, s32);
}

static inline C3dMarkerData* GetMarkers() {
    if (gRadar == 0) {
        CRadar_Alloc();
    }
    return (C3dMarkerData*)((u8*)gRadar + 0x280);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-allocation/scheduling diff only)
extern "C" void FUN_0032f528(void) {
    D_00488784 = FUN_0032f5a0((CDollarParticles*)AllocMemory(sizeof(CDollarParticles)), D_004B7E50);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f528);
#endif

extern "C" void FUN_0032f568(void) {
    if (D_00488784 != 0) {
        FUN_0032f6a0(D_00488784, 3);
    }
    D_00488784 = 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
extern "C" CDollarParticles* FUN_0032f5a0(CDollarParticles* p, const char* texName) {
    s32 i = 49;
    CPlaceable* it = &p->m_aParticles[0].m_placeable;
    do {
        i--;
        it->m_pMatrix = 0;
        it->m_bOwnsMatrix = 0;
        it = (CPlaceable*)((u8*)it + sizeof(CDollarParticle));
    } while (i != -1);

    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(CTxdStore_FindTxdSlot(D_004B7E58));
    void* tex = RwTextureRead(texName, 0);
    p->m_pTexture = tex;
    p->m_pRaster = *(u32*)tex;
    CTxdStore_PopCurrentTxd();

    p->m_nNextIndex = 0;
    p->m_nMaxLife = 4000;

    for (u8 j = 0; j < 50; j++) {
        p->m_aParticles[j].m_placeable.m_pMatrix = 0;
        p->m_aParticles[j].m_bActive = 0;
        p->m_aParticles[j].m_bInAir = 1;
        p->m_aParticles[j].m_nLife = 0;
    }

    p->m_aIndices[4] = 3;
    p->m_aIndices[3] = 1;
    p->m_aIndices[5] = 2;
    p->m_aIndices[0] = 0;
    p->m_aIndices[1] = 1;
    p->m_aIndices[2] = 2;
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f5a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (addressing diff only)
extern "C" void FUN_0032f6a0(CDollarParticles* p, s32 flags) {
    if (p != 0) {
        CDollarParticle* end = &p->m_aParticles[50];
        if (p->m_aParticles != end) {
            CPlaceable* it = (CPlaceable*)((u8*)&end->m_placeable - sizeof(CDollarParticle));
            do {
                end--;
                if (it->m_bOwnsMatrix && it->m_pMatrix != 0) {
                    DestroyRwMatrix(it->m_pMatrix);
                }
                it = (CPlaceable*)((u8*)it - sizeof(CDollarParticle));
            } while (p->m_aParticles != end);
        }
    }
    if (flags & 1) {
        FreeMemory(p);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f6a0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032f738);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_0032fd78);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330188);

extern "C" CNet3dMarkerState* FUN_00330848(CNet3dMarkerState* state) {
    state->m_bUnk00 = 0;
    state->m_pVtbl = D_00490F00;
    ZeroMemory(&state->m_data, 0, 0x30);
    state->m_data.m_nUnk2C = 0xFF;
    return state;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
extern "C" CNet3dMarkerState* FUN_00330898(CNet3dMarkerState* state, C3dMarkerData* data) {
    state->m_bUnk00 = 0;
    state->m_pVtbl = D_00490F00;
    state->m_data.m_nIdentifier = data->m_nIdentifier;
    state->m_data.m_nType = data->m_nType;
    state->m_data.m_nUnk08 = data->m_nUnk08;
    state->m_data.m_vecPos.x = data->m_vecPos.x;
    state->m_data.m_vecPos.y = data->m_vecPos.y;
    state->m_data.m_vecPos.z = data->m_vecPos.z;
    state->m_data.m_vecPos.pad = data->m_vecPos.pad;
    state->m_data.m_nFlagsByte = data->m_nFlagsByte;
    state->m_data.m_fSize = data->m_fSize;
    state->m_data.m_nUnk28 = data->m_nUnk28;
    state->m_data.m_nUnk29 = data->m_nUnk29;
    state->m_data.m_nUnk2A = data->m_nUnk2A;
    state->m_data.m_nUnk2C = data->m_nUnk2C;
    state->m_data.m_bIsUsed = 0;
    return state;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330898);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling/branch diff only)
extern "C" s32 FUN_00330938(CNet3dMarkerState* a, CNet3dMarkerState* b) {
    s32 result = 0;
    if (*(s64*)&a->m_data.m_nIdentifier == *(s64*)&b->m_data.m_nIdentifier &&
        a->m_data.m_nUnk08 == b->m_data.m_nUnk08) {
        bool posSame = false;
        if (a->m_data.m_vecPos.x == b->m_data.m_vecPos.x &&
            a->m_data.m_vecPos.y == b->m_data.m_vecPos.y &&
            a->m_data.m_vecPos.z == b->m_data.m_vecPos.z) {
            posSame = true;
        }
        if (posSame && a->m_data.m_nUnk2A == b->m_data.m_nUnk2A &&
            a->m_data.m_nBits1_4 == b->m_data.m_nBits1_4 &&
            a->m_data.m_fSize == b->m_data.m_fSize &&
            a->m_data.m_nUnk28 == b->m_data.m_nUnk28 &&
            a->m_data.m_nBits5_7 == b->m_data.m_nBits5_7) {
            result = 1;
            if (a->m_data.m_nByte29 != b->m_data.m_nByte29 ||
                a->m_data.m_nByte2C != b->m_data.m_nByte2C) {
                result = 0;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330938);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C" void* FUN_00330a38(void* self, void* arg) {
    FUN_0038e1f8(self);
    *(void**)((u8*)self + 0x84) = D_00490E40;
    if (gRadar == 0) {
        CRadar_Alloc();
    }
    *(s32*)((u8*)self + 0x88) = CRadar_GetActualBlipArrayIndex(gRadar, arg);
    FUN_0038e350(self);
    CNetMarkerId id = *(CNetMarkerId*)((u8*)self + 0xA);
    CNet3dMarkerState* state = (CNet3dMarkerState*)HeapAlloc(D_007094E8, 0x40);
    FUN_0038f5c0(self, id, FUN_00330898(state, &GetMarkers()[*(s32*)((u8*)self + 0x88)]));
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330a38);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
extern "C" void* FUN_00330b18(void* self) {
    FUN_0038e1f8(self);
    *(s32*)((u8*)self + 0x88) = -1;
    *(void**)((u8*)self + 0x84) = D_00490E40;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330b18);
#endif

extern "C" void FUN_00330b58(void* self, s32 in_chrg) {
    *(void**)((u8*)self + 0x84) = D_00490E40;
    FUN_00330d80(self);
    *(void**)((u8*)self + 0x84) = D_00490EA0;
    FUN_0038e778(self);
    FUN_0038e368(self, in_chrg);
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330bb8);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", func_00330D7C);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C" void FUN_00330d80(void* self) {
    if (*(s32*)((u8*)self + 0x88) != -1) {
        GetMarkers()[*(s32*)((u8*)self + 0x88)].m_bBit2 = 0;
        GetMarkers()[*(s32*)((u8*)self + 0x88)].m_nType = 0;
        GetMarkers()[*(s32*)((u8*)self + 0x88)].m_nBits5_7 = 0;
        GetMarkers()[*(s32*)((u8*)self + 0x88)].m_bBit4 = 0;
        GetMarkers()[*(s32*)((u8*)self + 0x88)].m_nUnk2C = 0xFF;
        GetMarkers()[*(s32*)((u8*)self + 0x88)].m_nUnk29 = 0;
        *(s32*)((u8*)self + 0x88) = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330d80);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C" void FUN_00330ee8(void* self, CNetMarkerId* idPtr) {
    CNetMarkerId id = *idPtr;
    CNet3dMarkerState* state = (CNet3dMarkerState*)HeapAlloc(D_007094E8, 0x40);
    FUN_0038f5c0(self, id, FUN_00330898(state, &GetMarkers()[*(s32*)((u8*)self + 0x88)]));
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330ee8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C" s32 FUN_00330f88(void* self, void* buf, CNetMarkerId* idA, CNetMarkerId* idB) {
    CNetMarkerId* curId = *(CNetMarkerId**)((u8*)self + 0x18);
    if ((s16)(idB->m_nSeq - (*curId).m_nSeq) < 0) {
        CNet3dMarkerState* d = static_cast<CNet3dMarkerState*>(ResolveScriptHandleState(self, idA, 0));
        FUN_00331160(self, buf, d, 0xFF);
        return 1;
    }
    CNet3dMarkerState* dA = static_cast<CNet3dMarkerState*>(ResolveScriptHandleState(self, idA, 0));
    CNet3dMarkerState* dB = FUN_0038e928(self, *idB);
    return FUN_003310b0(self, buf, dA, dB);
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00330f88);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
extern "C" s32 FUN_003310b0(void* self, void* buf, CNet3dMarkerState* dA, CNet3dMarkerState* dB) {
    u32 flags = 0;
    if (dB->m_data.m_vecPos.x == dA->m_data.m_vecPos.x &&
        dB->m_data.m_vecPos.y == dA->m_data.m_vecPos.y &&
        dB->m_data.m_vecPos.z == dA->m_data.m_vecPos.z) {
        flags = 1;
    }
    flags ^= 1;
    if (dB->m_data.m_fSize != dA->m_data.m_fSize) {
        flags |= 2;
    }
    if (dB->m_data.m_nUnk2C != dA->m_data.m_nUnk2C) {
        flags |= 4;
    }
    if (flags != 0) {
        FUN_00331160(self, buf, dA, flags);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_003310b0);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00331160);

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_003313c8);

extern "C" void FUN_00331590(CScriptCommandParam* p) {
    u32 d = p->m_nParam0;
    u32 e = p->m_nParam1;
    if (gRadar == 0)
        CRadar_Alloc();
    CRadar_ReturnZero(gRadar, d, e);
}

extern "C" void FUN_003315f8(CScriptCommandParam* p) {
    u32 d = p->m_nParam0;
    u32 e = p->m_nParam1;
    if (gRadar == 0)
        CRadar_Alloc();
    CRadar_RemoveMapEntity(gRadar, d, e);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-allocation diff only)
extern "C" void FUN_00331660(s32 a, s32 b) {
    if (b != 0xFFFF)
        return;
    if (a == 0)
        return;
    D_006F2760 = 0x2C;
    D_006F2768 = 0x2D;
    gScriptCommandNames.m_pNameA = D_004B7F20;
    gScriptCommandNames.m_pNameB = D_004B7F30;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", FUN_00331660);
#endif

extern "C" void FUN_003316b0(void) {
    FUN_00331660(1, 0xFFFF);
}

#ifdef NON_MATCHING
static u32 EncodeFmtMode(u32 v) {
    if (v == 0) return 0;
    if (v == 1) return 1;
    return 0xA;
}

extern "C" void func_003316D0(u8* self, u32* info, s32 flag) {
    for (s32 i = 0; i < 7; i++) {
        *(u32*)(self + 0x1BF0 + i * 4) = info[i];
    }

    u32 h2, h3;
    if (info[0] == 0) {
        *(u32*)(self + 0x1C28) = 0x200;
        h2 = 0x290;
        h3 = 0x48;
    } else {
        *(u32*)(self + 0x1C28) = 0x1C0;
        h2 = 0x27C;
        h3 = 0x32;
    }

    if (flag != 0) {
        if (info[0] == 0) {
            FUN_00447670(0, 1, 3, 0);
        } else {
            FUN_00447670(0, 1, 2, 0);
        }
        sceGsResetPath();
    }

    switch (info[2]) {
    case 1: *(u32*)(self + 0x1C24) = 0x100; break;
    case 2: *(u32*)(self + 0x1C24) = 0x11C; break;
    case 3: *(u32*)(self + 0x1C24) = 0x140; break;
    case 4: *(u32*)(self + 0x1C24) = 0x180; break;
    case 5: *(u32*)(self + 0x1C24) = 0x1AA; break;
    case 6: *(u32*)(self + 0x1C24) = 0x200; break;
    case 7: *(u32*)(self + 0x1C24) = 0x280; break;
    case 8: *(u32*)(self + 0x1C24) = 0x355; break;
    case 9: *(u32*)(self + 0x1C24) = 0x500; break;
    default: break;
    }

    u32 w = *(u32*)(self + 0x1BFC);
    u32 tw = 0;
    if (w > 1) {
        tw = 1;
        while ((1U << tw) < w) {
            tw++;
        }
    }
    *(u32*)(self + 0x1C0C) = tw;

    u32 h = *(u32*)(self + 0x1C00);
    u32 th = 0;
    while ((1U << th) < h) {
        th++;
    }
    *(u32*)(self + 0x1C10) = th;

    *(u32*)(self + 0x1C14) = 0;
    u32 sz0 = (((*(u32*)(self + 0x1C28) * *(u32*)(self + 0x1C24) * FUN_00332168(info[1])) >> 2) + 0x7FF) & ~0x7FFU;
    *(u32*)(self + 0x1C18) = sz0 >> 11;

    u32 sz1 = ((sz0 + ((h * w * FUN_00332168(info[5])) >> 2)) + 0x7FF) & ~0x7FFU;
    *(u32*)(self + 0x1C1C) = sz1 >> 11;

    u32 sz2 = sz1 + ((h * w * FUN_00332168(info[6])) >> 2);
    *(u32*)(self + 0x1C20) = sz2;

    *(u32*)(self + 0x1C2C) = EncodeFmtMode(info[1]);
    *(u32*)(self + 0x1C30) = EncodeFmtMode(info[5]);
    *(u32*)(self + 0x1C34) = EncodeFmtMode(info[6]);

    u64 q0 = *(u64*)(self + 0x00);
    q0 = (q0 & ~0xDCULL) | 0x27ULL;
    *(u64*)(self + 0x00) = q0;
    self[1] = 0x80;

    u64 q8 = *(u64*)(self + 0x08);
    q8 = (q8 & ~0xEULL) | 1ULL;
    *(u64*)(self + 0x08) = q8;

    u32 dw = *(u32*)(self + 0x1C24);
    u32 dh = *(u32*)(self + 0x1C28);
    u32 db = *(u32*)(self + 0x1C14);
    u32 dc = *(u32*)(self + 0x1C2C);
    u64 magh = ((u64)((dw >> 6) & 0x3F)) << 9;
    u64 magv = ((u64)(info[2] & 0xF)) << 23;
    u64 fbh = ((u64)(dc & 0x1F)) << 15;
    u64 dh1 = ((u64)((dh - 1) & 0x7FF)) << 44;
    u64 dh2 = ((u64)((dh - 2) & 0x7FF)) << 44;

    static const u32 dispOffs[4] = { 0x28, 0x30, 0x48, 0x50 };
    static const u32 disp2Offs[4] = { 0x18, 0x20, 0x38, 0x40 };
    u64 hi0 = 0x9FF0ULL << 28;
    u64 hi1 = 0x8000ULL << 28;
    for (s32 i = 0; i < 4; i++) {
        u64 d = *(u64*)(self + dispOffs[i]);
        d = ((d & ~0xFFFULL) | h2) & 0xFFFFFFFFFF800FFFULL;
        d = (d | ((u64)h3 << 12)) & 0xFFFFFFFFE7FFFFFFULL;
        d = (d & 0xFFFFFFFFF87FFFFFULL) | magv;
        d &= 0xFF80FFFFFFFFFFFFULL;
        if (i < 2) {
            d = (d & 0xFFFF800FFFFFFFFFULL) | dh1;
            d &= 0xFFFFFFFFFFFF1FFFULL;
            d |= hi0;
        } else {
            d = (d & 0xFFFF800FFFFFFFFFULL) | dh2;
            d &= 0xFFFFFFFFFFFF1FFFULL;
            d |= hi1;
        }
        *(u64*)(self + dispOffs[i]) = d;

        u64 d2 = *(u64*)(self + disp2Offs[i]);
        d2 = (d2 & ~0x1FFULL) | (db & 0x1FF);
        d2 = (d2 & ~0x7E00ULL) | magh;
        d2 = (d2 & 0xFFFFFFFFFFF07FFFULL) | fbh;
        d2 &= 0xFFFFFFFFFFFF8FFFULL;
        *(u64*)(self + disp2Offs[i]) = d2;
    }

    *(u32*)(self + 0x1C4C) = 3;
    *(u64*)(self + 0x60) = 0x10000002ULL;
    *(u32*)(self + 0x68) = 0;
    *(u32*)(self + 0x6C) = 0x50000002;
    *(u64*)(self + 0x70) = (0x8000ULL << 45) | 0x8001ULL;
    *(u64*)(self + 0x78) = 0xEULL;
    *(u64*)(self + 0x80) = 1ULL;
    *(u64*)(self + 0x88) = 0x1AULL;

    FUN_00408840(self + 0x90, 0,
                 *(u32*)(self + 0x1C18) << 11, *(u32*)(self + 0x1C30),
                 *(u32*)(self + 0x1BFC), *(u32*)(self + 0x1C00), 0,
                 *(u32*)(self + 0x1C1C) << 11, *(u32*)(self + 0x1C34),
                 1, 0x30002ULL, 0);
    s32 r16 = FUN_004089c0(self + 0x90);
    s32 r2 = FUN_004089d8(self + 0x90);
    s32 cnt = FUN_002667b0(*(u32*)(self + 0x1BFC), *(u32*)(self + 0x1C00), 0, 0, 0, 0, r16, r2);
    *(u32*)(self + 0x1C54) = cnt;
    *(u64*)(self + 0x100) = ((u64)(u32)cnt << 32) | 0x50000000ULL;
    *(u32*)(self + 0x108) = 0;
    *(u32*)(self + 0x10C) = 0;

    for (s32 i = 0; i < 2; i++) {
        FUN_00408840(self + 0x110 + i * 0x70, i,
                     *(u32*)(self + 0x1C18) << 11, *(u32*)(self + 0x1C30),
                     *(u32*)(self + 0x1BFC), *(u32*)(self + 0x1C00), 0,
                     *(u32*)(self + 0x1C1C) << 11, *(u32*)(self + 0x1C34),
                     1, 0x50002ULL, 0);
    }

    *(u64*)(self + 0x1F0) = 0x30000000ULL;
    *(u32*)(self + 0x1F8) = 0;
    *(u32*)(self + 0x1FC) = 0;
    *(u64*)(self + 0x200) = 0x30000000ULL;
    *(u32*)(self + 0x208) = 0x13000000;
    *(u32*)(self + 0x20C) = 0x0700EEEE;

    FUN_00408840(self + 0x210, 0,
                 *(u32*)(self + 0x1C14) << 11, *(u32*)(self + 0x1C2C),
                 *(u32*)(self + 0x1C24), *(u32*)(self + 0x1C28), 0,
                 *(u32*)(self + 0x1C1C) << 11, *(u32*)(self + 0x1C34),
                 0, 0x30002ULL, 0);

    f32 rect[8];
    rect[0] = 0.0f;
    rect[1] = 0.0f;
    rect[2] = (f32)*(u32*)(self + 0x1BFC);
    rect[3] = (f32)*(u32*)(self + 0x1C00);
    rect[4] = 0.0f;
    rect[5] = 0.0f;
    rect[6] = (f32)*(u32*)(self + 0x1C24);
    rect[7] = (f32)*(u32*)(self + 0x1C28);

    s32 r16b = FUN_004089c0(self + 0x210);
    s32 r2b = FUN_004089d8(self + 0x210);
    u8 col[4];
    col[0] = 0xFF;
    col[1] = 0xFF;
    col[2] = 0xFF;
    col[3] = 0xFF;
    s32 cnt2 = FUN_0040c400(rect, col, r16b, r2b, 0x11C, col[0]);
    *(u32*)(self + 0x1C50) = cnt2;
    *(u64*)(self + 0x280) = ((u64)(u32)cnt2 << 32) | 0x50000005ULL;
    *(u32*)(self + 0x288) = 0x80000000;
    *(u32*)(self + 0x28C) = 0x50000005;
    *(u64*)(self + 0x290) = (0x8000ULL << 45) | 0x8004ULL;
    *(u64*)(self + 0x298) = 0xEULL;

    u64 tex0 = ((u64)*(u32*)(self + 0x1C10) << 30) |
               (0x8000ULL << 20) |
               ((u64)*(u32*)(self + 0x1C0C) << 26) |
               ((u64)*(u32*)(self + 0x1C30) << 20) |
               ((u64)(*(u32*)(self + 0x1BFC) >> 6) << 14) |
               ((u64)((*(u32*)(self + 0x1C18) << 11) >> 6));
    *(u64*)(self + 0x2A0) = tex0;
    *(u64*)(self + 0x2A8) = 6ULL;
    *(u64*)(self + 0x2B0) = 0x60ULL;
    *(u64*)(self + 0x2B8) = 0x14ULL;
    *(u64*)(self + 0x2C0) = 0ULL;
    *(u64*)(self + 0x2C8) = 8ULL;
    *(u64*)(self + 0x2D0) = 0x42ULL;
    *(u64*)(self + 0x2D8) = 0x3FULL;

    for (u32 i = 0; i < 0x190; i++) {
        u8* entry = self + 0x2E0 + i * 16;
        *(u64*)(entry + 0x0) = 0x30000000ULL;
        *(u32*)(entry + 0x8) = 0x07000000 | i;
        *(u32*)(entry + 0xC) = 0;
    }

    *(u64*)(self + 0x1BE0) = 0x70000000ULL;
    *(u32*)(self + 0x1BE8) = 0;
    *(u32*)(self + 0x1BEC) = 0;
    *(u32*)(self + 0x1C38) = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_0032f528", func_003316D0);
#endif

extern "C" s32 FUN_00332168(s32 type) {
    s32 result = 0;
    switch (type) {
    case 0:
        result = 4;
        break;
    case 1:
        result = 4;
        break;
    case 2:
        result = 2;
        break;
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/misc_0032f528", func_003321B8);
