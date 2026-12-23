#include "CShadows.h"

static inline f32 my_sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 my_fabsf(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 my_divf_nop(f32 a, f32 b) {
    f32 res;
    __asm__("nop\n\tdiv.s\t%0,%1,%2" : "=f"(res) : "f"(a), "f"(b));
    return res;
}

extern "C" {
    extern CShadowPolyVert* gShadows_006FE990 __asm__("D_006FE990");
    extern CShadowPolyVert* gShadows_006FE994 __asm__("D_006FE994");
    extern CShadowPolyVert gShadows_006FE998[] __asm__("D_006FE998");
    extern f32 gShadows_007089A0[4] __asm__("D_007089A0");
    extern CVectorPad gShadows_006FE980 __asm__("D_006FE980");
    extern f32 gShadows_006F5610[16] __asm__("D_006F5610");
    extern u8 gShadows_006F5650[] __asm__("D_006F5650");
    extern u8 GsState[] __asm__("D_006EDCA0");
    extern u8 gShadows_006FB650[] __asm__("D_006FB650");
    extern s32 gShadows_006FB680 __asm__("D_006FB680");

    extern void* gpShadowCarTex __asm__("D_00489168");
    extern void* gpShadowPedTex __asm__("D_0048916C");
    extern void* gpShadowHeliTex __asm__("D_00489170");
    extern void* gpShadowBikeTex __asm__("D_00489174");
    extern void* gpShadowBaronTex __asm__("D_00489178");
    extern void* gpShadowExplosionTex __asm__("D_0048917C");
    extern void* pHeadlightShadowTexture __asm__("D_00489180");
    extern void* gpOutline1Tex __asm__("D_00489184");
    extern void* gpOutline2Tex __asm__("D_00489188");
    extern void* gpOutline3Tex __asm__("D_0048918C");
    extern void* gpBloodPoolTex __asm__("D_00489190");
    extern void* gpFootprintTex __asm__("D_00489194");
    extern void* gpWalkDontTex __asm__("D_0048919C");
    extern void* gpPostShadowTex __asm__("D_004891A0");
    extern void* gpFightRingTex __asm__("D_004891A4");

    extern const char gShadows_004B9570[] __asm__("D_004B9570");
    extern const char gShadows_004B9580[] __asm__("D_004B9580");
    extern const char gShadows_004B9590[] __asm__("D_004B9590");
    extern const char gShadows_004B95A0[] __asm__("D_004B95A0");
    extern const char gShadows_004B95B0[] __asm__("D_004B95B0");
    extern const char gShadows_004B95C0[] __asm__("D_004B95C0");
    extern const char gShadows_004B95D0[] __asm__("D_004B95D0");
    extern const char gShadows_004B95E0[] __asm__("D_004B95E0");
    extern const char gShadows_004B95F8[] __asm__("D_004B95F8");
    extern const char gShadows_004B9608[] __asm__("D_004B9608");
    extern const char gShadows_004B9618[] __asm__("D_004B9618");
    extern const char gShadows_004B9628[] __asm__("D_004B9628");
    extern const char gShadows_004B9638[] __asm__("D_004B9638");
    extern const char gShadows_004B9648[] __asm__("D_004B9648");
    extern const char gShadows_004B9658[] __asm__("D_004B9658");
    extern const char gShadows_004B9668[] __asm__("D_004B9668");
    extern u8 gShadows_004B96D0[] __asm__("D_004B96D0");

    extern CStoredShadow gShadows_006FB980[MAX_STOREDSHADOWS] __asm__("D_006FB980");
    extern CStaticShadow gShadows_006FC580[MAX_STATICSHADOWS] __asm__("D_006FC580");
    extern CPermanentShadow gShadows_006FDD80[MAX_PERMANENTSHADOWS] __asm__("D_006FDD80");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u16 gShadows_004CD5F2 __asm__("D_004CD5F2");
    extern u16 ms_nCurrentScanCode __asm__("D_00486468");

    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void OperatorDeleteArray(void* ptr) __asm__("FUN_002bd1d8");
    void MemCpy(void* dst, const void* src, s32 size) __asm__("FUN_0045ce10");
    void RwRenderStateSet(s32 state, s32 value) __asm__("FUN_00175198");
    void ShadowsFn_00403820(void* p, s32 n) __asm__("FUN_00403820");
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    void* CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(void* txd) __asm__("FUN_003a5ad8");
    void* RwTextureRead(const char* name, s32 flags) __asm__("FUN_00346c80");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    void ShadowsFn_0016eb38(f32 a, f32 b, CVector* pos, s32 n, CVectorPad* p, u8 r, u8 g, u8 b2, u8 a2, s32 flags, s32 unk) __asm__("FUN_0016eb38");
    void ShadowsFn_00389128(CStaticShadow* shadow) __asm__("FUN_00389128");
    void ShadowsFn_00389338(f32 a, f32 b, CVector* pos, CShadowPolyVert* verts, s32 numVerts, u32 color, CVectorPad* off, s32 c, s32 d) __asm__("FUN_00389338");
    void ShadowsFn_0038e0a0(s32 a, s32 b) __asm__("FUN_0038e0a0");
    void ShadowsFn_0038da30(CStaticShadow* shadow) __asm__("FUN_0038da30");
    s32 CShadows_StoreStaticShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist, f32 unk8, u32 id, u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 r, u8 g, u8 b, s32 temp, f32 upDist, f32 unk19) __asm__("FUN_003899b0");
    void ShadowsFn_0038ae30(f32 dispX, f32 dispY, f32 frontX, f32 frontY, f32 sideX, f32 sideY, void* ped) __asm__("FUN_0038ae30");
    void ShadowsFn_0038b170(u8 type) __asm__("FUN_0038b170");
    void ShadowsFn_0038a000(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist,
                      u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 red, u8 green, u8 blue,
                      u64 drawOnWater, s32 drawOnBuildings, u8 pad37);

    void ShadowsFn_00317d48(f32 a, f32 b, void* p) __asm__("FUN_00317d48");
    void ShadowsFn_00317ce8(void* p) __asm__("FUN_00317ce8");
    void GsState_SetFlags(void* p, s32 a, s32 b) __asm__("FUN_00317e20");
    void RwIm3DTransform(void* verts, s32 count, void* mat, s32 flags) __asm__("FUN_002fbfa8");
    void ShadowsFn_002fc838(s32 mode) __asm__("FUN_002fc838");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void CMatrix_ResetOrientation(void* p) __asm__("FUN_004037e8");
    void ShadowsFn_00460530(void (*fn)(void)) __asm__("FUN_00460530");
    void ShadowsFn_00403848(f32 a, f32 b, f32 c, s32 d, void* p) __asm__("FUN_00403848");
    void Timer2_SetTextureMatrix(void* p) __asm__("FUN_002f7090");
    s32 IsPedInVehicle(void) __asm__("FUN_00219d50");

    extern u8* gTimeCycle __asm__("D_00486838");
    extern s32 gShadows_004864C8 __asm__("D_004864C8");
    extern u8* gGameState __asm__("D_0048F820");
    extern u8* ms_modelInfoPtrs __asm__("D_00486518");
    extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
    extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
    extern f32 TheCamera_m_matrix_pos_w __asm__("D_006F450C");
    extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
    extern f32 gShadows_006F4534 __asm__("D_006F4534");
    extern f32 gShadows_006F4538 __asm__("D_006F4538");
    extern u16 TheCamera_Cams[] __asm__("D_006F4540");
    extern f32 TheCamera_LODDistMultiplier __asm__("D_006F4CAC");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8 gShadows_006F4F70[] __asm__("D_006F4F70");
    extern s32 gShadows_004CD340 __asm__("D_004CD340");
    extern u8 gShadows_007169F0[] __asm__("D_007169F0");

    void ShadowsFn_0038b9c8(s16 idx) __asm__("FUN_0038b9c8");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    void* FindPlayerPed(void) __asm__("FUN_0024a430");
    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    s32 CCamera_IsSphereVisible(f32 r, void* a, void* b, void* c) __asm__("FUN_003816f8");
    u32 GetAnimHierarchyFromSkinClump(u32 a) __asm__("FUN_0019b478");
    s32 RpHAnimIDGetIndex(u32 a, s32 b) __asm__("FUN_0024e880");
    u8* RpHAnimHierarchyGetMatrixArray(u32 a) __asm__("FUN_0024e878");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
    f32 ShadowsFn_0038bcb8(f32 x1, f32 y1, f32 x2, f32 y2, f32 fx, f32 fy, f32 sx, f32 sy, void* list, CVectorPad* pos) __asm__("FUN_0038bcb8");
    f32 ShadowsFn_0038bef0(f32 x1, f32 y1, f32 x2, f32 y2, f32 fx, f32 fy, f32 sx, f32 sy, void* list, CVectorPad* pos) __asm__("FUN_0038bef0");
    f32 ShadowsFn_0038c0e8(f32 x1, f32 y1, f32 x2, f32 y2, f32 fx, f32 fy, f32 sx, f32 sy, u8* entity, CVectorPad* pos) __asm__("FUN_0038c0e8");
    s32 GetVehicleAppearance(void* veh) __asm__("FUN_003e6938");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
    f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
    void ShadowsFn_00128db0(s32 colModel) __asm__("FUN_00128db0");

    extern s32 gShadows_006FB7D0 __asm__("D_006FB7D0");
    extern s32 gShadows_006FB920 __asm__("D_006FB920");
    extern s32 gShadows_006FB970 __asm__("D_006FB970");
    extern CVectorPad gShadows_006FB690[10] __asm__("D_006FB690");
    extern CVectorPad gShadows_006FB730[10] __asm__("D_006FB730");
    extern CVectorPad gShadows_006FB7E0[10] __asm__("D_006FB7E0");
    extern CVectorPad gShadows_006FB880[10] __asm__("D_006FB880");
    extern CVectorPad gShadows_006FB930[4] __asm__("D_006FB930");
}

extern "C" {

extern "C" {
    void ShadowsFn_00388ff0(CVector* pos) __asm__("FUN_00388ff0");
    void ShadowsFn_00389270(void) __asm__("FUN_00389270");
    void ShadowsFn_003892b8(void) __asm__("FUN_003892b8");
    void ShadowsFn_00389300(void) __asm__("FUN_00389300");
    void ShadowsFn_00389308(void) __asm__("FUN_00389308");
    void ShadowsFn_00389310(void) __asm__("FUN_00389310");
    void ShadowsFn_003896f8(void) __asm__("FUN_003896f8");
    void ShadowsFn_0038b170(u8 type) __asm__("FUN_0038b170");
    void ShadowsFn_0038d710(void) __asm__("FUN_0038d710");
    void ShadowsFn_0038da30(CStaticShadow* shadow) __asm__("FUN_0038da30");
    void ShadowsFn_0038da70(CVector* lightDir, f32* frontX, f32* frontY, f32* sideX, f32* sideY, f32* dispX, f32* dispY) __asm__("FUN_0038da70");
    void ShadowsFn_0038dfe0(void) __asm__("FUN_0038dfe0");
    void ShadowsFn_0038e0a0(s32 a, s32 b) __asm__("FUN_0038e0a0");
    void ShadowsFn_0038e148(void) __asm__("FUN_0038e148");
    s32 ShadowsFn_0038e168(s32* list, f32* pt) __asm__("FUN_0038e168");
}

void ShadowsFn_00388ff0(CVector* pos) {
    gShadows_006FE990 = gShadows_006FE998;
    gShadows_006FE994 = gShadows_006FE998;
    *(CVector*)gShadows_007089A0 = *pos;
    gShadows_007089A0[3] = 0.0f;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_00389038(f32* uv, CVector* pos) {
    CVector diff;
    diff.x = pos->x - gShadows_007089A0[0];
    diff.y = pos->y - gShadows_007089A0[1];
    diff.z = pos->z - gShadows_007089A0[2];
    f32 distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    if (distSq > gShadows_007089A0[3]) {
        gShadows_007089A0[3] = distSq;
    }
    gShadows_006FE994->u = uv[0];
    gShadows_006FE994->v = uv[1];
    gShadows_006FE994->pos.x = pos->x + gShadows_006FE980.x;
    gShadows_006FE994->pos.y = pos->y + gShadows_006FE980.y;
    gShadows_006FE994->pos.z = pos->z + gShadows_006FE980.z + 0.05f;
    gShadows_006FE994++;
}
#else
__asm__(".balign 8");
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_00389038);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_00389128(CStaticShadow* shadow) {
    if (gShadows_006FE994 != gShadows_006FE990) {
        f32 radius = my_sqrtf(gShadows_007089A0[3]);
        gShadows_007089A0[3] = radius;
        *(CVectorPad*)&shadow->m_vecCenter = *(CVectorPad*)gShadows_007089A0;
        s32 count = gShadows_006FE994 - gShadows_006FE990;
        shadow->m_nNumVerts = count;
        shadow->m_pPolyData = OperatorNewArray(count * sizeof(CShadowPolyVert));
        *(CVectorPad*)shadow->m_vecOffset = gShadows_006FE980;
        MemCpy(shadow->m_pPolyData, gShadows_006FE990, (u8*)gShadows_006FE994 - (u8*)gShadows_006FE990);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_00389128);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_00389200(f32 a, f32 b, u32 color, s32 d) {
    if (gShadows_006FE994 != gShadows_006FE990) {
        gShadows_007089A0[3] = my_sqrtf(gShadows_007089A0[3]);
        ShadowsFn_00389338(a, b, (CVector*)gShadows_007089A0, gShadows_006FE990, gShadows_006FE994 - gShadows_006FE990, color, NULL, 0, d);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_00389200);
#endif

void ShadowsFn_00389270(void) {
    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(2, 1);
}

void ShadowsFn_003892b8(void) {
    RwRenderStateSet(10, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(2, 0);
}

void ShadowsFn_00389300(void) {
}

void ShadowsFn_00389308(void) {
}

void ShadowsFn_00389310(void) {
    ShadowsFn_00403820(gShadows_006FB650, 2);
}

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
struct CShadowMeshVert {
    CVector pos;
    f32 u;
    f32 v;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

void ShadowsFn_00389338(f32 a, f32 b, CVector* pos, CShadowPolyVert* verts, s32 numVerts, u32 color, CVectorPad* off, s32 c, s32 d) {
    if (numVerts != 0) {
        gShadows_006F5610[12] = 0.0f;
        gShadows_006F5610[0] = 1.0f;
        gShadows_006F5610[10] = 1.0f;
        gShadows_006F5610[5] = 1.0f;
        gShadows_006F5610[4] = 0.0f;
        gShadows_006F5610[2] = 0.0f;
        gShadows_006F5610[1] = 0.0f;
        gShadows_006F5610[9] = 0.0f;
        gShadows_006F5610[8] = 0.0f;
        gShadows_006F5610[6] = 0.0f;
        gShadows_006F5610[14] = 0.0f;
        gShadows_006F5610[13] = 0.0f;
        RwRenderStateSet(0xB, 0);
        if ((u32)numVerts < 0x400) {
            CShadowMeshVert* dst = (CShadowMeshVert*)gShadows_006F5650;
            u8 r = (color & 0xFF) >> 2;
            u8 g = ((color >> 8) & 0xFF) >> 2;
            u8 bl = ((color >> 16) & 0xFF) >> 2;
            u8 al = ((color >> 24) & 0xFF) >> 2;
            for (s32 i = 0; i < numVerts; i++) {
                dst[i].pos = verts[i].pos;
                dst[i].u = verts[i].u;
                dst[i].v = verts[i].v;
                dst[i].r = r;
                dst[i].g = g;
                dst[i].b = bl;
                dst[i].a = al;
            }
            if (off != NULL) {
                gShadows_006F5610[12] = gShadows_006FE980.x - off->x;
                gShadows_006F5610[13] = gShadows_006FE980.y - off->y;
                gShadows_006F5610[14] = gShadows_006FE980.z - off->z;
            }
            gShadows_006F5610[12] -= gShadows_006FE980.x;
            gShadows_006F5610[13] -= gShadows_006FE980.y;
            gShadows_006F5610[14] -= gShadows_006FE980.z;
            if (b == 0.0f) {
                ShadowsFn_00317d48(a, a, GsState);
                RwIm3DTransform(gShadows_006F5650, numVerts, gShadows_006F5610, 0);
                ShadowsFn_002fc838(4);
                RwIm3DEnd();
                ShadowsFn_00317ce8(GsState);
            } else {
                RwIm3DTransform(gShadows_006F5650, numVerts, gShadows_006F5610, 0);
                GsState_SetFlags(GsState, 1, 1);
                if (gShadows_006FB680 == 0) {
                    CMatrix_ResetOrientation(gShadows_006FB650);
                    gShadows_006FB680 = 1;
                    ShadowsFn_00460530(ShadowsFn_00389310);
                }
                if (b == 9.9f) {
                    ShadowsFn_00403848(a, 0.0f, 1.0f, 0, gShadows_006FB650);
                } else {
                    ShadowsFn_00403848(a, b, 1.0f, 0, gShadows_006FB650);
                }
                Timer2_SetTextureMatrix(gShadows_006FB650);
                ShadowsFn_002fc838(4);
                RwIm3DEnd();
                ShadowsFn_00403848(1.0f, 0.0f, 1.0f, 0, gShadows_006FB650);
                if (d != 0) {
                    RwIm3DTransform(gShadows_006F5650, numVerts, gShadows_006F5610, 0);
                    ShadowsFn_00403848(a, 0.0f, 1.0f, 0, gShadows_006FB650);
                    Timer2_SetTextureMatrix(gShadows_006FB650);
                    ShadowsFn_002fc838(4);
                    RwIm3DEnd();
                }
                ShadowsFn_00317ce8(GsState);
                GsState_SetFlags(GsState, 0, 0);
                ShadowsFn_00317d48(1.0f, 1.0f, GsState);
            }
        }
    }
}
#else
__asm__(".balign 8");
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_00389338);
#endif

extern "C" {

void ShadowsFn_003896f8(void) {
    CTxdStore_PushCurrentTxd();
    void* txd = CTxdStore_FindTxdSlot(gShadows_004B9570);
    CTxdStore_SetCurrentTxd(txd);
    gpShadowCarTex = RwTextureRead(gShadows_004B9580, 0);
    gpShadowPedTex = RwTextureRead(gShadows_004B9590, 0);
    gpShadowHeliTex = RwTextureRead(gShadows_004B95A0, 0);
    gpShadowBikeTex = RwTextureRead(gShadows_004B95B0, 0);
    gpShadowBaronTex = RwTextureRead(gShadows_004B95C0, 0);
    gpShadowExplosionTex = RwTextureRead(gShadows_004B95D0, 0);
    pHeadlightShadowTexture = RwTextureRead(gShadows_004B95E0, 0);
    gpOutline1Tex = RwTextureRead(gShadows_004B95F8, 0);
    gpOutline2Tex = RwTextureRead(gShadows_004B9608, 0);
    gpOutline3Tex = RwTextureRead(gShadows_004B9618, 0);
    gpBloodPoolTex = RwTextureRead(gShadows_004B9628, 0);
    gpFootprintTex = RwTextureRead(gShadows_004B9638, 0);
    gpWalkDontTex = RwTextureRead(gShadows_004B9648, 0);
    gpPostShadowTex = RwTextureRead(gShadows_004B9658, 0);
    gpFightRingTex = RwTextureRead(gShadows_004B9668, 0);
    CTxdStore_PopCurrentTxd();

    for (s32 i = 0; i < MAX_STATICSHADOWS; i++) {
        gShadows_006FC580[i].m_nId = 0;
        gShadows_006FC580[i].m_pPolyData = NULL;
    }
    for (s32 i = MAX_PERMANENTSHADOWS - 1; i >= 0; i--) {
        gShadows_006FDD80[i].m_nType = 0;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_003898e8(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist,
                  u8 type, void* texture, CVectorPad* pos, s16 intensity,
                  u8 red, u8 green, u8 blue, u32 lifeTime, f32 scale) {
    s32 i;
    for (i = 0; i < MAX_PERMANENTSHADOWS; i++) {
        if (gShadows_006FDD80[i].m_nType == 0) {
            break;
        }
    }
    if (i < MAX_PERMANENTSHADOWS) {
        CPermanentShadow* s = &gShadows_006FDD80[i];
        s->m_nType = type;
        s->m_pTexture = texture;
        s->m_vecPos.x = pos->x;
        s->m_vecPos.y = pos->y;
        s->m_vecPos.z = pos->z;
        s->m_vecPos.pad = pos->pad;
        s->m_nTimeCreated = m_snTimeInMilliseconds;
        s->m_fFrontX = frontX;
        s->m_fFrontY = frontY;
        s->m_fSideX = sideX;
        s->m_fSideY = sideY;
        s->m_nIntensity = intensity;
        s->m_nRed = red;
        s->m_nGreen = green;
        s->m_nBlue = blue;
        s->m_fZDistance = zDist;
        s->m_nLifeTime = lifeTime;
    }
}
#else
__asm__(".balign 8");
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_003898e8);
#endif

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CShadows_StoreStaticShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist, f32 unk8,
                 u32 id, u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 red, u8 green, u8 blue,
                 s32 temp, f32 upDist, f32 unk19) {
    u32 time = m_snTimeInMilliseconds;
    f32 dx = pos->x - TheCamera_m_matrix_pos_x;
    f32 dy = pos->y - TheCamera_m_matrix_pos_y;
    f32 distSq = dx * dx + dy * dy;
    if (drawDist * drawDist <= distSq && drawDist != 0.0f) {
        return 1;
    }
    if (drawDist != 0.0f) {
        f32 dist = my_sqrtf(distSq);
        if (drawDist * 0.75f <= dist) {
            f32 f = 1.0f - (dist - drawDist * 0.75f) * (4.0f / drawDist);
            intensity = (s16)((f32)intensity * f);
            red = (u8)((f32)red * f);
            green = (u8)((f32)green * f);
            blue = (u8)((f32)blue * f);
        }
    }

    s32 i;
    for (i = 0; i < MAX_STATICSHADOWS; i++) {
        if (gShadows_006FC580[i].m_nId == id && gShadows_006FC580[i].m_pPolyData != NULL) {
            break;
        }
    }

    if (i < MAX_STATICSHADOWS) {
        CStaticShadow* s = &gShadows_006FC580[i];
        if ((my_fabsf(pos->x - s->m_vecPosn.x) < unk8 && my_fabsf(pos->y - s->m_vecPosn.y) < unk8) ||
            (my_fabsf(pos->x - s->m_vecPosn.x) < 0.05f && my_fabsf(pos->y - s->m_vecPosn.y) < 0.05f &&
             my_fabsf(pos->z - s->m_vecPosn.z) < 2.0f &&
             frontX == s->m_fFrontX && frontY == s->m_fFrontY && sideX == s->m_fSideX && sideY == s->m_fSideY)) {
            s->m_fSomething = unk19;
            s->m_bJustCreated = 1;
            s->m_nType = type;
            s->m_nIntensity = intensity;
            s->m_pTexture = texture;
            s->m_nRed = red;
            s->m_nGreen = green;
            s->m_nBlue = blue;
            s->m_fZDistance = zDist;
            s->m_fScale = scale;
            s->m_nTimeCreated = time;
            s->m_bTemp = temp;
            s->m_fUpDistance = upDist;
            return 1;
        }
        ShadowsFn_0038da30(s);
    } else {
        for (i = 0; i < MAX_STATICSHADOWS; i++) {
            if (gShadows_006FC580[i].m_pPolyData == NULL) {
                break;
            }
        }
        if (i == MAX_STATICSHADOWS) {
            return 1;
        }
    }

    CStaticShadow* s = &gShadows_006FC580[i];
    s->m_nId = id;
    s->m_nType = type;
    s->m_nIntensity = intensity;
    s->m_pTexture = texture;
    s->m_nRed = red;
    s->m_nGreen = green;
    s->m_nBlue = blue;
    s->m_fZDistance = zDist;
    s->m_fScale = scale;
    s->m_vecPosn = *pos;
    s->m_fFrontX = frontX;
    s->m_fFrontY = frontY;
    s->m_fSideX = sideX;
    s->m_fSideY = sideY;
    s->m_bJustCreated = 1;
    s->m_nTimeCreated = m_snTimeInMilliseconds;
    s->m_bTemp = temp;
    s->m_fSomething = unk19;
    s->m_fUpDistance = upDist;
    ShadowsFn_0038b9c8((s16)i);
    if (s->m_pPolyData == NULL) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_003899b0);
#endif

#ifdef NON_MATCHING
extern "C" void ShadowsFn_00389E88(u8 type, CVectorPad* pos, f32 frontX, f32 frontY, f32 sideX, f32 sideY,
                              s16 intensity, u8 red, u8 green, u8 blue) {
    u8 shadowType;
    void* tex;
    switch (type) {
    case 1:
        shadowType = 1;
        tex = gpShadowCarTex;
        break;
    case 2:
        shadowType = 1;
        tex = gpShadowPedTex;
        break;
    case 3:
        shadowType = 2;
        tex = gpShadowExplosionTex;
        break;
    case 4:
        shadowType = 1;
        tex = gpShadowHeliTex;
        break;
    case 5:
        shadowType = 2;
        tex = pHeadlightShadowTexture;
        break;
    case 6:
        shadowType = 1;
        tex = gpBloodPoolTex;
        break;
    default:
        return;
    }
    ShadowsFn_0038a000(frontX, frontY, sideX, sideY, 15.0f, 1.0f, 0.0f,
                 shadowType, tex, pos, intensity, red, green, blue, 0, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", func_00389E88);
#endif

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038a000(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist,
                  u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 red, u8 green, u8 blue,
                  u64 drawOnWater, s32 drawOnBuildings, u8 pad37) {
    if (gShadows_004CD5F2 < MAX_STOREDSHADOWS) {
        CStoredShadow* s = &gShadows_006FB980[gShadows_004CD5F2];
        s->m_ShadowType = type;
        s->m_pTexture = texture;
        s->m_vecPos.x = pos->x;
        s->m_vecPos.y = pos->y;
        s->m_vecPos.z = pos->z;
        s->m_vecPos.pad = pos->pad;
        s->m_nIntensity = intensity;
        s->m_nRed = red;
        s->m_nGreen = green;
        s->m_nBlue = blue;
        s->m_fDrawDistance = drawDist;
        s->m_fFrontX = frontX;
        s->m_fFrontY = frontY;
        s->m_fSideX = sideX;
        s->m_fSideY = sideY;
        s->m_fZDistance = zDist;
        s->m_fScale = scale;
        u64* flags64 = (u64*)&s->m_nIntensity;
        *flags64 = (*flags64 & ~(1ULL << 48)) | ((drawOnWater & 1) << 48);
        *flags64 = (*flags64 & ~(1ULL << 50)) | (((u64)drawOnBuildings & 1) << 50);
        gShadows_004CD5F2++;
        s->m_nPad37 = pad37;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038a000);
#endif

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038a118(f32* veh, s32 type) {
    void* tex = gpShadowCarTex;
    if (*(s16*)(gTimeCycle + 0x3304) == 0) {
        return;
    }
    CVectorPad pos = *(CVectorPad*)(veh + 12);
    f32 dx = pos.x - TheCamera_m_matrix_pos_x;
    f32 dy = pos.y - TheCamera_m_matrix_pos_y;
    f32 distSq = dx * dx + dy * dy;
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)(gGameState + 0x1C) != 0) {
        distSq /= (TheCamera_LODDistMultiplier * TheCamera_LODDistMultiplier * 4.0f);
    }
    f32 zDist = 4.5f;
    f32 maxDist;
    if (type == 2 || (type > 1 && type < 5)) {
        if (distSq >= 20736.0f) return;
        maxDist = 144.0f;
        zDist = 9.0f;
    } else {
        if (distSq >= 324.0f) return;
        maxDist = 18.0f;
    }
    f32 dist = my_sqrtf(distSq);
    s16 intensity;
    if (dist < maxDist * 0.75f) {
        intensity = *(s16*)(gTimeCycle + 0x3304);
    } else {
        intensity = (s16)((f32)*(s16*)(gTimeCycle + 0x3304) * (1.0f - (dist - maxDist * 0.75f) / (maxDist * 0.25f)));
    }
    u16 modelId = *(u16*)((u8*)veh + 0x56);
    f32 yOffFactor = 1.0f;
    s32 colModel = *(s32*)(*(s32*)((s16)modelId * 4 + ms_modelInfoPtrs) + 0x14);
    f32 sizeZ = *(f32*)(colModel + 0x28) - *(f32*)(colModel + 0x18);
    f32 sizeY = *(f32*)(colModel + 0x24) - *(f32*)(colModel + 0x14);
    f32 sizeX = *(f32*)(colModel + 0x20) - *(f32*)(colModel + 0x10);
    if (modelId < 0xFC1E) {
        if (modelId > 0xFC1B) {
            sizeX *= 3.0f;
            sizeY *= 1.4f;
            yOffFactor = 0.5f;
        } else if (modelId > 0xE8) {
            if (modelId == 0x105 || modelId == 0x113) {
                sizeX *= 3.0f;
                sizeY *= 1.4f;
                yOffFactor = 0.5f;
            }
        } else if (modelId < 0xE7) {
            if (modelId == 0xD4 || modelId == 0xE5) {
                yOffFactor = 0.05f;
                sizeY *= 1.2f;
            } else if (modelId == 0xCD) {
                yOffFactor = 0.03f;
                sizeY *= 1.5f;
            }
        } else {
            yOffFactor = 0.03f;
            sizeY *= 1.5f;
        }
    } else if (modelId < 0xFC39) {
        if (modelId > 0xFC36) {
            yOffFactor = 0.05f;
            sizeY *= 1.2f;
        } else if (modelId == 0xFC33 || modelId == 0xFC3C) {
            sizeX *= 3.0f;
            sizeY *= 1.4f;
            yOffFactor = 0.5f;
        } else if (modelId >= 0xFC33 && modelId <= 0xFC35) {
            yOffFactor = 0.2f;
            sizeX += sizeX;
            sizeY *= 1.5f;
        }
    } else if (modelId == 0xFC3C) {
        sizeX *= 3.0f;
        sizeY *= 1.4f;
        yOffFactor = 0.5f;
    } else if (modelId == 0xFC4A) {
        sizeY *= 0.9f;
        sizeX *= 0.4f;
    }

    f32 yOff = (sizeY * 0.5f - *(f32*)(colModel + 0x24)) * yOffFactor;
    pos.y -= veh[5] * yOff;
    pos.x -= veh[4] * yOff;
    switch (type) {
    case 0:
        tex = gpShadowCarTex;
        break;
    case 1: {
        typedef f32* (*GetSteerFn)(f32*);
        f32* p = ((GetSteerFn)(*(u8**)(veh + 0x17) + 0xDC))(veh);
        f32 lean = my_fabsf(p[2]) * 5.092958f + 1.0f;
        if (((*(u64*)(veh + 0x12) >> 4) & 0x1F) == 4 && my_fabsf(veh[2]) > 0.6f) {
            lean += my_fabsf(veh[2]) * 4.0f;
        }
        sizeX *= lean;
        tex = gpShadowBikeTex;
        break;
    }
    case 2:
        tex = gpShadowHeliTex;
        break;
    case 3:
        intensity = *(s16*)(gTimeCycle + 0x3304);
        tex = gpShadowBaronTex;
        break;
    case 4:
        sizeY *= 1.5f;
        sizeX *= 2.2f;
        tex = gpShadowBaronTex;
        break;
    }

    f32 frontX = veh[4];
    f32 frontY = veh[5];
    f32 sideX = veh[0];
    f32 sideY = veh[1];
    if (type == 1) {
        if (my_fabsf(veh[2]) > 0.6f) {
            sideX = veh[8];
            sideY = veh[9];
        }
    } else if (type == 2) {
        if (my_fabsf(veh[2]) > 0.57f) {
            sideX = veh[8];
            sideY = veh[9];
        }
        if (my_fabsf(veh[6]) > 0.57f) {
            frontX = veh[8];
            frontY = veh[9];
        }
    } else {
        f32 angle = (-veh[4] == 0.0f && veh[5] == 0.0f) ? 0.0f : CVectorAtan2(-veh[4], veh[5]);
        f32 s = -GameSin(angle);
        f32 c = GameCos(angle);
        f32 ratio = sizeZ / sizeY;
        if (my_sqrtf(frontX * frontX + frontY * frontY) < ratio) {
            frontX = s * ratio;
            frontY = c * ratio;
        }
        if (my_sqrtf(sideX * sideX + sideY * sideY) < 0.5f) {
            sideX = c * (sizeZ / sizeX);
            sideY = -s * (sizeZ / sizeX);
        }
    }
    if (modelId >= 0xFC36 || (modelId <= 0xFC33 && modelId != 0xFC28)) {
        if (modelId != 0xFC51) {
            FindPlayerVehicle();
        }
    }
    u8 col = (u8)intensity;
    if (veh[10] > 0.0f) {
        ShadowsFn_0038a000(frontX * 0.5f * sizeY, frontY * 0.5f * sizeY, sideX * 0.5f * sizeX, sideY * 0.5f * sizeX, zDist, 1.0f, 1.0f, 1, tex, &pos, intensity, col, col, col, 0, 0, 0);
    } else {
        ShadowsFn_0038a000(frontX * 0.5f * sizeY, frontY * 0.5f * sizeY, -sideX * 0.5f * sizeX, -sideY * 0.5f * sizeX, zDist, 1.0f, 1.0f, 1, tex, &pos, intensity, col, col, col, 0, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038a118);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038aa58(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 maxViewAngle,
                  f32 drawDist, f32 scale, void* veh, void* unused9, void* texture,
                  CVectorPad* pos, u8 red, u8 green, u8 blue) {
    u8 r = red;
    u8 g = green;
    u8 b = blue;
    f32 dx = pos->x - TheCamera_m_matrix_pos_x;
    f32 dy = pos->y - TheCamera_m_matrix_pos_y;
    f32 distSq = dx * dx + dy * dy;
    bool bAlwaysDraw = true;
    u16 camMode = TheCamera_Cams[(u32)TheCamera_ActiveCam * 0x138];
    if (camMode != 1 && camMode != 0x25) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)(gGameState + 0x1C) == 0) {
            bAlwaysDraw = (veh == FindPlayerVehicle());
        }
    }
    if ((distSq < 729.0f || bAlwaysDraw) &&
        (bAlwaysDraw || ((pos->x - TheCamera_m_matrix_pos_x) * gShadows_006F4534 + (pos->y - TheCamera_m_matrix_pos_y) * gShadows_006F4538 > -maxViewAngle))) {
        f32 dist = my_sqrtf(distSq);
        if (dist >= 20.25f && !bAlwaysDraw) {
            f32 factor = 1.0f - (dist - 18.0f) * (1.0f / 9.0f);
            r = (u8)((f32)r * factor);
            b = (u8)((f32)b * factor);
            g = (u8)((f32)g * factor);
        }
        FindPlayerVehicle();
        ShadowsFn_0038a000(frontX, frontY, sideX, sideY, 6.0f, scale, drawDist, 2, texture, pos, 0x80, r, g, b, 0, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038aa58);
#endif

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038ad60(f32 dispX, f32 dispY, f32 frontX, f32 frontY, f32 sideX, f32 sideY, u8* ped) {
    if ((*(u64*)(ped + 0x48) & 0x80000) != 0) {
        s32 pedType = IsPedInVehicle();
        if (pedType == 0 || *(s32*)(ped + 0x8C4) == 0x3C || *(s32*)(ped + 0x8C4) == 0x3F) {
            if (*(s16*)(gTimeCycle + 0x3304) != 0) {
                ShadowsFn_0038ae30(dispX, dispY, frontX, frontY, sideX, sideY, ped);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038ad60);
#endif

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038ae30(f32 dispX, f32 dispY, f32 frontX, f32 frontY, f32 sideX, f32 sideY, u8* ped) {
    CVectorPad pos = *(CVectorPad*)(ped + 0x30);
    f32 dx = pos.x - TheCamera_m_matrix_pos_x;
    f32 dy = pos.y - TheCamera_m_matrix_pos_y;
    f32 distSq = dx * dx + dy * dy;
    if (distSq < 169.0f) {
        if (ped == (u8*)FindPlayerPed() || CCamera_IsSphereVisible(2.0f, TheCamera, ped + 0x30, gShadows_006F4F70) != 0) {
            f32 dist = my_sqrtf(distSq);
            s16 intensity;
            if (dist < 6.5f) {
                intensity = *(s16*)(gTimeCycle + 0x3304);
            } else {
                intensity = (s16)((f32)*(s16*)(gTimeCycle + 0x3304) * (1.0f - (dist - 6.5f) * (1.0f / 6.5f)));
            }
            pos.x += dispX;
            pos.y += dispY;
            s32 state = *(s32*)(ped + 0x8C4);
            if (state == 0x3D || state == 0x3F || state == 0x34 || state == 0x35 || state == 0x2D) {
                u32 anim = GetAnimHierarchyFromSkinClump(*(u32*)(ped + 0x50));
                s32 boneIdx = RpHAnimIDGetIndex(anim, *(s32*)(*(s32*)(ped + 0x2C0) + 0x14));
                u8* bones = RpHAnimHierarchyGetMatrixArray(anim);
                f32* mat = (f32*)(bones + boneIdx * 0x40);
                pos.x += mat[12] - *(f32*)(ped + 0x30);
                pos.y += mat[13] - *(f32*)(ped + 0x34);
            }
            u8 c = (u8)intensity;
            ShadowsFn_0038a000(frontX, frontY, sideX, sideY, 4.0f, 1.0f, 0.0f, 1, gpShadowPedTex, &pos, intensity, c, c, c, 0, 0, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038ae30);
#endif

INCLUDE_ASM("asm/nonmatchings/shadows", func_0038B168);

extern "C" {

void ShadowsFn_0038b170(u8 type) {
    gShadows_004864C8 = 0;
    switch (type) {
    case 1:
        RwRenderStateSet(0xB, 1);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        break;
    case 2:
        RwRenderStateSet(0xB, 0);
        RwRenderStateSet(8, 2);
        RwRenderStateSet(9, 2);
        break;
    case 3:
        RwRenderStateSet(0xB, 0);
        RwRenderStateSet(8, 1);
        RwRenderStateSet(9, 4);
        break;
    }
}

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038b248(void) {
    ShadowsFn_00389270();
    ShadowsFn_00389300();
    for (s32 i = 0; i < (s32)gShadows_004CD5F2; i++) {
        u64* flags64 = (u64*)&gShadows_006FB980[i].m_nIntensity;
        *flags64 &= ~0x2000000000000ULL;
    }
    for (s32 i = 0; i < (s32)gShadows_004CD5F2; i++) {
        CStoredShadow* s = &gShadows_006FB980[i];
        u64* flags64 = (u64*)&s->m_nIntensity;
        if (((*flags64 >> 49) & 1) == 0) {
            ShadowsFn_0038b170(s->m_ShadowType);
            RwRenderStateSet(1, *(s32*)s->m_pTexture);
            for (s32 j = i; j < (s32)gShadows_004CD5F2; j++) {
                CStoredShadow* s2 = &gShadows_006FB980[j];
                if (s2->m_ShadowType == s->m_ShadowType && s2->m_pTexture == s->m_pTexture) {
                    CVectorPad pos = s2->m_vecPos;
                    f32 startX = pos.x - (my_fabsf(s2->m_fFrontX) + my_fabsf(s2->m_fSideX));
                    f32 endX = pos.x + my_fabsf(s2->m_fFrontX) + my_fabsf(s2->m_fSideX);
                    f32 startY = pos.y - (my_fabsf(s2->m_fFrontY) + my_fabsf(s2->m_fSideY));
                    f32 endY = pos.y + my_fabsf(s2->m_fFrontY) + my_fabsf(s2->m_fSideY);

                    s32 minSecX = (s32)(startX * 0.0125f + 30.0f);
                    s32 maxSecX = (s32)(endX * 0.0125f + 30.0f);
                    s32 minSecY = (s32)(startY * 0.0125f + 25.0f);
                    s32 maxSecY = (s32)(endY * 0.0125f + 25.0f);

                    if (minSecX > 49) minSecX = 49;
                    if (maxSecX > 49) maxSecX = 49;
                    if (minSecY > 49) minSecY = 49;
                    if (maxSecY > 49) maxSecY = 49;
                    if (minSecX < 0) minSecX = 0;
                    if (maxSecX < 0) maxSecX = 0;
                    if (minSecY < 0) minSecY = 0;
                    if (maxSecY < 0) maxSecY = 0;

                    if (ms_nCurrentScanCode < 0xFFFF) {
                        ms_nCurrentScanCode++;
                    } else {
                        CWorld_ClearScanCodes();
                        ms_nCurrentScanCode = 1;
                    }

                    ShadowsFn_00388ff0((CVector*)&pos);
                    f32 minDist = 9999.0f;
                    for (s32 y = minSecY; y <= maxSecY; y++) {
                        for (s32 x = minSecX; x <= maxSecX; x++) {
                            u8* sector = (u8*)CWorld_GetSector(x, y);
                            f32 d1, d2;
                            if ((*(u64*)&s2->m_nIntensity & 0x4000000000000ULL) == 0) {
                                d1 = ShadowsFn_0038bcb8(startX, startY, endX, endY, s2->m_fFrontX, s2->m_fFrontY, s2->m_fSideX, s2->m_fSideY, sector, &pos);
                                if (d1 != 0.0f && d1 < minDist) minDist = d1;
                                d2 = ShadowsFn_0038bcb8(startX, startY, endX, endY, s2->m_fFrontX, s2->m_fFrontY, s2->m_fSideX, s2->m_fSideY, sector + 4, &pos);
                            } else {
                                d1 = ShadowsFn_0038bef0(startX, startY, endX, endY, s2->m_fFrontX, s2->m_fFrontY, s2->m_fSideX, s2->m_fSideY, sector, &pos);
                                if (d1 != 0.0f && d1 < minDist) minDist = d1;
                                d2 = ShadowsFn_0038bef0(startX, startY, endX, endY, s2->m_fFrontX, s2->m_fFrontY, s2->m_fSideX, s2->m_fSideY, sector + 4, &pos);
                            }
                            if (d2 != 0.0f && d2 < minDist) minDist = d2;
                        }
                    }
                    *(u64*)&s2->m_nIntensity |= 0x2000000000000ULL;
                    f32 zDist = s2->m_fZDistance;
                    if (zDist * 0.75f < minDist && minDist < zDist) {
                        f32 fade = 1.0f - (minDist - zDist * 0.75f) / (zDist * 0.23f);
                        if (fade < 0.0f) fade = 0.0f;
                        if (fade > 1.0f) fade = 1.0f;
                        s2->m_nIntensity = (s16)((f32)s2->m_nIntensity * fade);
                    }
                    u32 color = ((s32)s2->m_nIntensity << 24) | ((u32)s2->m_nBlue << 16) | ((u32)s2->m_nGreen << 8) | (u32)s2->m_nRed;
                    ShadowsFn_00389200(s2->m_fScale, s2->m_fDrawDistance, color, s2->m_nPad37 != 0);
                }
            }
        }
    }
    ShadowsFn_003892b8();
    gShadows_004CD5F2 = 0;
}
#else
__asm__(".balign 8");
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038b248);
#endif

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038b850(void) {
    ShadowsFn_00389270();
    for (s32 i = MAX_STATICSHADOWS - 1; i >= 0; i--) {
        gShadows_006FC580[i].m_bRendered = 0;
    }
    for (CStaticShadow* s = gShadows_006FC580; s != &gShadows_006FC580[MAX_STATICSHADOWS]; s++) {
        if (s->m_pPolyData != NULL && s->m_bRendered == 0) {
            ShadowsFn_0038b170(s->m_nType);
            RwRenderStateSet(1, *(s32*)s->m_pTexture);
            for (CStaticShadow* s2 = s; s2 != &gShadows_006FC580[MAX_STATICSHADOWS]; s2++) {
                if (s2->m_pPolyData != NULL && s2->m_nType == s->m_nType && s2->m_pTexture == s->m_pTexture) {
                    ShadowsFn_00389308();
                    u32 color = ((s32)s2->m_nIntensity << 24) | ((u32)s2->m_nBlue << 16) | ((u32)s2->m_nGreen << 8) | (u32)s2->m_nRed;
                    ShadowsFn_00389338(s2->m_fScale, s2->m_fSomething, &s2->m_vecCenter, (CShadowPolyVert*)s2->m_pPolyData, s2->m_nNumVerts, color, (CVectorPad*)s2->m_vecOffset, 1, *(s32*)&s2->m_fUpDistance);
                    s2->m_bRendered = 1;
                }
            }
        }
    }
    ShadowsFn_003892b8();
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038b850);
#endif

} // extern "C"

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038b9c8(s16 idx) {
    CStaticShadow* s = &gShadows_006FC580[idx];
    CVectorPad pos = s->m_vecPosn;
    f32 startX = pos.x - (my_fabsf(s->m_fFrontX) + my_fabsf(s->m_fSideX));
    f32 endX = pos.x + my_fabsf(s->m_fFrontX) + my_fabsf(s->m_fSideX);
    f32 startY = pos.y - (my_fabsf(s->m_fFrontY) + my_fabsf(s->m_fSideY));
    f32 endY = pos.y + my_fabsf(s->m_fFrontY) + my_fabsf(s->m_fSideY);

    s32 minSecX = (s32)(startX * 0.0125f + 30.0f);
    s32 maxSecX = (s32)(endX * 0.0125f + 30.0f);
    s32 minSecY = (s32)(startY * 0.0125f + 25.0f);
    s32 maxSecY = (s32)(endY * 0.0125f + 25.0f);

    if (minSecX > 49) minSecX = 49;
    if (maxSecX > 49) maxSecX = 49;
    if (minSecY > 49) minSecY = 49;
    if (maxSecY > 49) maxSecY = 49;
    if (minSecX < 0) minSecX = 0;
    if (maxSecX < 0) maxSecX = 0;
    if (minSecY < 0) minSecY = 0;
    if (maxSecY < 0) maxSecY = 0;

    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }

    ShadowsFn_00388ff0((CVector*)&pos);
    for (s32 y = minSecY; y <= maxSecY; y++) {
        for (s32 x = minSecX; x <= maxSecX; x++) {
            u8* sector = (u8*)CWorld_GetSector(x, y);
            ShadowsFn_0038bcb8(startX, startY, endX, endY, s->m_fFrontX, s->m_fFrontY, s->m_fSideX, s->m_fSideY, sector, &pos);
            ShadowsFn_0038bcb8(startX, startY, endX, endY, s->m_fFrontX, s->m_fFrontY, s->m_fSideX, s->m_fSideY, sector + 4, &pos);
        }
    }
    ShadowsFn_00389128(s);
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038b9c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
f32 ShadowsFn_0038bcb8(f32 startX, f32 startY, f32 endX, f32 endY, f32 frontX, f32 frontY, f32 sideX, f32 sideY, void* list, CVectorPad* pos) {
    f32 minDist = 9999.0f;
    u32* node = *(u32**)list;
    while (node != NULL) {
        u8* entity = (u8*)node[0];
        node = (u32*)node[2];
        if (*(u16*)(entity + 0x54) != ms_nCurrentScanCode) {
            *(u16*)(entity + 0x54) = ms_nCurrentScanCode;
            u64 flags = *(u64*)(entity + 0x48);
            if (((flags >> 9) & 1) && ((flags & 0x20000000000ULL) == 0) && *(f32*)(entity + 0x28) > 0.97f) {
                f32 rect[4];
                typedef void (*GetBoundRectFn)(f32*, u8*);
                GetBoundRectFn fn = *(GetBoundRectFn*)(*(u8**)(entity + 0x5C) + 0x2C);
                fn(rect, entity);
                if (startX < rect[2] && rect[0] < endX && startY < rect[3] && rect[1] < endY) {
                    s32 colModel = *(s32*)(*(s32*)(*(s16*)(entity + 0x56) * 4 + ms_modelInfoPtrs) + 0x14);
                    f32 z = pos->z;
                    if (z - 1.0f < *(f32*)(entity + 0x38) + *(f32*)(colModel + 0x28) &&
                        *(f32*)(entity + 0x38) + *(f32*)(colModel + 0x18) < z) {
                        f32 d = ShadowsFn_0038c0e8(startX, startY, endX, endY, frontX, frontY, sideX, sideY, entity, pos);
                        if (d != -9999.99f) {
                            d = my_fabsf(d);
                            if (d < minDist) {
                                minDist = d;
                            }
                        }
                    }
                }
            }
        }
    }
    return minDist;
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038bcb8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
f32 ShadowsFn_0038bef0(f32 startX, f32 startY, f32 endX, f32 endY, f32 frontX, f32 frontY, f32 sideX, f32 sideY, void* list, CVectorPad* pos) {
    f32 minDist = 9999.0f;
    u32* node = *(u32**)list;
    while (node != NULL) {
        u8* entity = (u8*)node[0];
        node = (u32*)node[2];
        if (*(u16*)(entity + 0x54) != ms_nCurrentScanCode) {
            *(u16*)(entity + 0x54) = ms_nCurrentScanCode;
            u64 flags = *(u64*)(entity + 0x48);
            if (((flags >> 9) & 1) && *(f32*)(entity + 0x28) > 0.97f) {
                f32 rect[4];
                typedef void (*GetBoundRectFn)(f32*, u8*);
                GetBoundRectFn fn = *(GetBoundRectFn*)(*(u8**)(entity + 0x5C) + 0x2C);
                fn(rect, entity);
                if (startX < rect[2] && rect[0] < endX && startY < rect[3] && rect[1] < endY) {
                    s32 colModel = *(s32*)(*(s32*)(*(s16*)(entity + 0x56) * 4 + ms_modelInfoPtrs) + 0x14);
                    f32 z = pos->z;
                    if (z - 1.0f < *(f32*)(entity + 0x38) + *(f32*)(colModel + 0x28) &&
                        *(f32*)(entity + 0x38) + *(f32*)(colModel + 0x18) < z) {
                        f32 d = my_fabsf(ShadowsFn_0038c0e8(startX, startY, endX, endY, frontX, frontY, sideX, sideY, entity, pos));
                        if (d < minDist) {
                            minDist = d;
                        }
                    }
                }
            }
        }
    }
    return minDist;
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038bef0);
#endif

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
f32 ShadowsFn_0038c0e8(f32 startX, f32 startY, f32 endX, f32 endY, f32 frontX, f32 frontY, f32 sideX, f32 sideY, u8* entity, CVectorPad* pos) {
    if (gShadows_006FB7D0 == 0) gShadows_006FB7D0 = 1;
    if (gShadows_006FB920 == 0) gShadows_006FB920 = 1;
    if (gShadows_006FB970 == 0) gShadows_006FB970 = 1;

    s16 modelId = *(s16*)(entity + 0x56);
    s32 colModel = *(s32*)(*(s32*)(modelId * 4 + ms_modelInfoPtrs) + 0x14);
    ShadowsFn_00128db0(colModel);

    f32* mat = (f32*)entity;
    f32 dx = pos->x - mat[12];
    f32 dy = pos->y - mat[13];
    f32 localX = dx * mat[0] + dy * mat[1];
    f32 localY = dx * mat[4] + dy * mat[5];
    f32 fx = frontX * mat[0] + frontY * mat[1];
    f32 fy = frontX * mat[4] + frontY * mat[5];
    f32 sx = sideX * mat[0] + sideY * mat[1];
    f32 sy = sideX * mat[4] + sideY * mat[5];

    gShadows_006FB930[0].x = localX + fx - sx;
    gShadows_006FB930[0].y = localY + fy - sy;
    gShadows_006FB930[1].x = localX + fx + sx;
    gShadows_006FB930[1].y = localY + fy + sy;
    gShadows_006FB930[2].x = localX - fx + sx;
    gShadows_006FB930[2].y = localY - fy + sy;
    gShadows_006FB930[3].x = localX - fx - sx;
    gShadows_006FB930[3].y = localY - fy - sy;

    f32 minX = gShadows_006FB930[0].x;
    f32 maxX = minX;
    f32 minY = gShadows_006FB930[0].y;
    f32 maxY = minY;
    for (s32 i = 1; i < 4; i++) {
        if (gShadows_006FB930[i].x < minX) minX = gShadows_006FB930[i].x;
        if (gShadows_006FB930[i].x > maxX) maxX = gShadows_006FB930[i].x;
        if (gShadows_006FB930[i].y < minY) minY = gShadows_006FB930[i].y;
        if (gShadows_006FB930[i].y > maxY) maxY = gShadows_006FB930[i].y;
    }

    f32 localZ = pos->z - mat[14];
    s32 hitCount = 0;
    f32 zAccum = 0.0f;

    if (*(s16*)(colModel + 0x32) != 0) {
        u8 numBoxes = *(u8*)(colModel + 0x36);
        for (s32 b = 0; b < (s32)numBoxes; b++) {
            f32* box = (f32*)(*(s32*)(colModel + 0x44) + b * 0x30);
            if (minX <= box[4] && minY <= box[5] && box[0] <= maxX && box[1] <= maxY) {
                s16 startTri = *(s16*)(box + 8);
                s16 endTri = *(s16*)((u8*)box + 0x22);
                for (s32 t = startTri; t <= endTri; t++) {
                    s16* plane = (s16*)(t * 10 + *(s32*)(colModel + 0x50));
                    if (my_fabsf((f32)plane[2] * (1.0f / 4096.0f)) > 0.1f) {
                        s32 vertsBase = *(s32*)(colModel + 0x48);
                        u16* tri = (u16*)(*(s32*)(colModel + 0x4C) + t * 8);
                        s16* v0s = (s16*)(vertsBase + tri[0]);
                        s16* v1s = (s16*)(vertsBase + tri[1]);
                        s16* v2s = (s16*)(vertsBase + tri[2]);
                        f32 v0x = v0s[0] * (1.0f / 128.0f), v0y = v0s[1] * (1.0f / 128.0f), v0z = v0s[2] * (1.0f / 128.0f);
                        f32 v1x = v1s[0] * (1.0f / 128.0f), v1y = v1s[1] * (1.0f / 128.0f), v1z = v1s[2] * (1.0f / 128.0f);
                        f32 v2x = v2s[0] * (1.0f / 128.0f), v2y = v2s[1] * (1.0f / 128.0f), v2z = v2s[2] * (1.0f / 128.0f);

                        if ((minX < v0x || minX < v1x || minX < v2x) &&
                            (v0x < maxX || v1x < maxX || v2x < maxX) &&
                            (minY < v0y || minY < v1y || minY < v2y) &&
                            (v0y < maxY || v1y < maxY || v2y < maxY) &&
                            (v0z < localZ || v1z < localZ || v2z < localZ) &&
                            (localZ - 1.0f < v0z || localZ - 1.0f < v1z || localZ - 1.0f < v2z)) {
                            hitCount++;
                            zAccum += pos->z - ((v0z + v1z + v2z) * (1.0f / 3.0f) + mat[14]);
                            for (s32 k = 0; k < 4; k++) {
                                gShadows_006FB690[k] = gShadows_006FB930[k];
                            }
                            gShadows_006FB7E0[0].x = 0.0f; gShadows_006FB7E0[0].y = 0.0f;
                            gShadows_006FB7E0[1].x = 1.0f; gShadows_006FB7E0[1].y = 0.0f;
                            gShadows_006FB7E0[2].x = 1.0f; gShadows_006FB7E0[2].y = 1.0f;
                            gShadows_006FB7E0[3].x = 0.0f; gShadows_006FB7E0[3].y = 1.0f;

                            f32 edgeX[3] = { v1x - v0x, v2x - v1x, v0x - v2x };
                            f32 edgeY[3] = { v1y - v0y, v2y - v1y, v0y - v2y };
                            f32 baseX[3] = { v0x, v1x, v2x };
                            f32 baseY[3] = { v0y, v1y, v2y };

                            CVectorPad* inPts = gShadows_006FB690;
                            CVectorPad* inUVs = gShadows_006FB7E0;
                            CVectorPad* outPts = gShadows_006FB730;
                            CVectorPad* outUVs = gShadows_006FB880;
                            s32 count = 4;

                            for (s32 e = 0; e < 3; e++) {
                                s32 outCount = 0;
                                for (s32 i = 0; i < count; i++) {
                                    s32 next = (i + 1) % count;
                                    f32 d0 = (inPts[i].x - baseX[e]) * edgeY[e] - (inPts[i].y - baseY[e]) * edgeX[e];
                                    f32 d1 = (inPts[next].x - baseX[e]) * edgeY[e] - (inPts[next].y - baseY[e]) * edgeX[e];
                                    if (d0 > 0.0f) {
                                        outPts[outCount].x = inPts[i].x;
                                        outPts[outCount].y = inPts[i].y;
                                        outUVs[outCount].x = inUVs[i].x;
                                        outUVs[outCount].y = inUVs[i].y;
                                        outCount++;
                                    }
                                    if ((d0 > 0.0f && d1 <= 0.0f) || (d0 <= 0.0f && d1 > 0.0f)) {
                                        f32 a0 = my_fabsf(d0);
                                        f32 f = a0 / (a0 + my_fabsf(d1));
                                        outPts[outCount].x = inPts[i].x * (1.0f - f) + inPts[next].x * f;
                                        outPts[outCount].y = inPts[i].y * (1.0f - f) + inPts[next].y * f;
                                        outUVs[outCount].x = inUVs[i].x * (1.0f - f) + inUVs[next].x * f;
                                        outUVs[outCount].y = inUVs[i].y * (1.0f - f) + inUVs[next].y * f;
                                        outCount++;
                                    }
                                }
                                count = outCount;
                                CVectorPad* tmpP = inPts; inPts = outPts; outPts = tmpP;
                                CVectorPad* tmpU = inUVs; inUVs = outUVs; outUVs = tmpU;
                            }

                            if (count > 2) {
                                f32 nx = (f32)plane[0] * (1.0f / 4096.0f);
                                f32 ny = (f32)plane[1] * (1.0f / 4096.0f);
                                f32 nz = (f32)plane[2] * (1.0f / 4096.0f);
                                f32 dPlane = nx * v0x + ny * v0y + nz * v0z;
                                for (s32 i = 0; i < count; i++) {
                                    inPts[i].z = (dPlane - (inPts[i].x * nx + inPts[i].y * ny)) / nz;
                                    f32 wx = inPts[i].x * mat[0] + inPts[i].y * mat[4] + mat[12];
                                    f32 wy = inPts[i].x * mat[1] + inPts[i].y * mat[5] + mat[13];
                                    f32 wz = inPts[i].z + mat[14];
                                    inPts[i].x = wx;
                                    inPts[i].y = wy;
                                    inPts[i].z = wz;
                                }
                                for (s32 i = 1; i < count - 1; i++) {
                                    ShadowsFn_00389038((f32*)&inUVs[0], (CVector*)&inPts[0]);
                                    ShadowsFn_00389038((f32*)&inUVs[i], (CVector*)&inPts[i]);
                                    ShadowsFn_00389038((f32*)&inUVs[i + 1], (CVector*)&inPts[i + 1]);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (hitCount > 1) {
        zAccum /= (f32)hitCount;
    }
    return (hitCount != 0) ? zAccum : -9999.99f;
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038c0e8);
#endif

extern "C" {

void ShadowsFn_0038d710(void) {
    for (s32 i = 0; i < MAX_STATICSHADOWS; i++) {
        CStaticShadow* s = &gShadows_006FC580[i];
        if (s->m_pPolyData == NULL) {
            s->m_bJustCreated = 0;
        } else if (s->m_bJustCreated == 0) {
            if (s->m_bTemp == 0 || s->m_nTimeCreated + 5000 < m_snTimeInMilliseconds) {
                ShadowsFn_0038da30(s);
            }
            s->m_bJustCreated = 0;
        } else {
            s->m_bJustCreated = 0;
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038d7a0(void) {
    CPermanentShadow* s = gShadows_006FDD80;
    for (s32 i = MAX_PERMANENTSHADOWS - 1; i >= 0; i--) {
        if (s->m_nType != 0) {
            u32 elapsed = m_snTimeInMilliseconds - s->m_nTimeCreated;
            if (elapsed < s->m_nLifeTime) {
                if (elapsed < (s->m_nLifeTime * 3) >> 2) {
                    if (CShadows_StoreStaticShadow(s->m_fFrontX, s->m_fFrontY, s->m_fSideX, s->m_fSideY, s->m_fZDistance, 1.0f, 40.0f, 0.0f, (u32)s, s->m_nType, s->m_pTexture, &s->m_vecPos, s->m_nIntensity, s->m_nRed, s->m_nGreen, s->m_nBlue, 0, 0.0f, 0.0f) == 0) {
                        s->m_nType = 0;
                    }
                } else {
                    f32 factor = 1.0f - ((f32)elapsed - (f32)s->m_nLifeTime * 0.75f) / ((f32)s->m_nLifeTime * 0.25f);
                    s16 intensity = (s16)((f32)s->m_nIntensity * factor);
                    u8 r = (u8)((f32)s->m_nRed * factor);
                    u8 g = (u8)((f32)s->m_nGreen * factor);
                    u8 b = (u8)((f32)s->m_nBlue * factor);
                    if (CShadows_StoreStaticShadow(s->m_fFrontX, s->m_fFrontY, s->m_fSideX, s->m_fSideY, s->m_fZDistance, 1.0f, 40.0f, 0.0f, (u32)s, s->m_nType, s->m_pTexture, &s->m_vecPos, intensity, r, g, b, 0, 0.0f, 0.0f) == 0) {
                        s->m_nType = 0;
                    }
                }
            } else {
                s->m_nType = 0;
            }
        }
        s++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038d7a0);
#endif

} // extern "C"

extern "C" {

void ShadowsFn_0038da30(CStaticShadow* shadow) {
    if (shadow->m_pPolyData != NULL) {
        OperatorDeleteArray(shadow->m_pPolyData);
    }
    shadow->m_pPolyData = NULL;
    shadow->m_nId = 0;
}

void ShadowsFn_0038da70(CVector* lightDir, f32* frontX, f32* frontY, f32* sideX, f32* sideY, f32* dispX, f32* dispY) {
    *frontX = -lightDir->x;
    *frontY = -lightDir->y;
    f32 len = my_sqrtf((*frontX) * (*frontX) + (*frontY) * (*frontY));
    f32 scale = my_divf_nop(len + 1.0f, len);
    *frontX *= scale;
    *frontY *= scale;
    *sideX = -lightDir->y / len;
    *sideY = my_divf_nop(lightDir->x, len);
    *dispX = -lightDir->x;
    *dispY = -lightDir->y;
    *frontX *= 0.5f;
    *frontY *= 0.5f;
    *sideX *= 0.5f;
    *sideY *= 0.5f;
    *dispX *= 0.5f;
    *dispY *= 0.5f;
}

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ShadowsFn_0038db58(void) {
    if (*(s16*)(gTimeCycle + 0x3306) != 0) {
        f32* veh = (f32*)FindPlayerVehicle();
        if (veh != NULL && *(s16*)((u8*)veh + 0x56) != -0x3AF && GetVehicleAppearance(veh) != 2) {
            u32 state = *(u32*)(veh + 0xD5);
            if (state != 6 && state != 5 && state != 1 && state != 2 &&
                (state != 4 || *(s32*)((u8*)FindPlayerPed() + 0x8C4) != 0x3A) &&
                gShadows_004CD340 > 0) {
                f32* light = (f32*)gShadows_007169F0;
                for (s32 i = 0; i < gShadows_004CD340; i++) {
                    if (*(u8*)(light + 0xC) == 0 && light[0xD] != 0.0f &&
                        (light[9] != 0.0f || light[10] != 0.0f || light[11] != 0.0f)) {
                        CVectorPad playerPos;
                        FindPlayerCoors(&playerPos);
                        f32 dx = light[0] - playerPos.x;
                        f32 dy = light[1] - playerPos.y;
                        f32 dz = light[2] - playerPos.z;
                        f32 range = light[8];
                        f32 dist = my_sqrtf(dx * dx + dy * dy + dz * dz);
                        if (dist < range) {
                            s16 intensity;
                            s32 base = *(s16*)(gTimeCycle + 0x3306) * 5 / 8;
                            if (dist < range * 0.5f) {
                                intensity = (s16)base;
                            } else {
                                intensity = (s16)((1.0f - (dist * 2.0f - range) / range) * (f32)base);
                            }
                            u8* pVeh = (u8*)FindPlayerVehicle();
                            CVectorPad pos = *(CVectorPad*)(pVeh + 0x30);
                            s32 colModel = *(s32*)(*(s32*)(*(s16*)((u8*)veh + 0x56) * 4 + ms_modelInfoPtrs) + 0x14);
                            f32 sizeY = *(f32*)(colModel + 0x24) - *(f32*)(colModel + 0x14);
                            f32 sizeX = *(f32*)(colModel + 0x20) - *(f32*)(colModel + 0x10);
                            f32 yOff = sizeY * 0.5f - *(f32*)(colModel + 0x24);
                            pos.x = (pos.x - dx * (1.0f / dist) * 1.2f) - veh[4] * yOff;
                            pos.y = (pos.y - dy * (1.0f / dist) * 1.2f) - veh[5] * yOff;
                            if (veh[10] > 0.0f) {
                                ShadowsFn_0038a000(veh[4] * 0.5f * sizeY, veh[5] * 0.5f * sizeY, veh[0] * 0.5f * sizeX, veh[1] * 0.5f * sizeX, 4.5f, 1.0f, 1.0f, 1, gpShadowCarTex, &pos, intensity, 0, 0, 0, 0, 0, 0);
                            } else {
                                ShadowsFn_0038a000(veh[4] * 0.5f * sizeY, veh[5] * 0.5f * sizeY, -veh[0] * 0.5f * sizeX, -veh[1] * 0.5f * sizeX, 4.5f, 1.0f, 1.0f, 1, gpShadowCarTex, &pos, intensity, 0, 0, 0, 0, 0, 0);
                            }
                        }
                    }
                    light += 0x10;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038db58);
#endif

extern "C" {

void ShadowsFn_0038dfe0(void) {
    for (s32 i = MAX_PERMANENTSHADOWS - 1; i >= 0; i--) {
        gShadows_006FDD80[i].m_nType = 0;
    }
}

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/shadows", func_0038E010);

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (max.s/scheduling diff only)
void ShadowsFn_0038e020(f32 a, f32 b, f32 c, f32 d, CVector* pos, void* unused1, void* unused2, CVectorPad* p) {
    f32 negD = -d;
    f32 maxVal = (a < negD) ? negD : a;
    CVectorPad local = *p;
    ShadowsFn_0016eb38(maxVal, 0.2f, pos, 6, &local, gShadows_004B96D0[0], gShadows_004B96D0[1], gShadows_004B96D0[2], 0xFF, 0x800, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/shadows", FUN_0038e020);
#endif

void ShadowsFn_0038e0a0(s32 a, s32 b) {
    if ((b == 0xFFFF) && (a != 0)) {
        s32 i = 47;
        do {
        } while (--i != -1);
        i = 47;
        do {
        } while (--i != -1);
        i = 47;
        do {
        } while (--i != -1);
        f32 zero = 0.0f;
        gShadows_006FE980.x = zero;
        gShadows_006FE980.y = zero;
        gShadows_006FE980.z = zero;
    }
}

void ShadowsFn_0038e148(void) {
    ShadowsFn_0038e0a0(1, 0xFFFF);
}

s32 ShadowsFn_0038e168(s32* list, f32* pt) {
    f32* boxes = (f32*)list[0];
    for (s32 i = 0; i < list[1]; i++) {
        if (boxes[0] <= pt[0] && pt[0] <= boxes[1] &&
            pt[1] >= boxes[2] && pt[1] <= boxes[3]) {
            return 1;
        }
        boxes += 4;
    }
    return 0;
}

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/shadows", func_0038E1F0);
