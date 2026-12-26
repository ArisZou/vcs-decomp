#include "common.h"
#include "CEntity.h"
#include "CModelInfo.h"
#include "CPool.h"
#include "CPtrList.h"
#include "CRenderer.h"

extern "C" {
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern CPool* ms_pBuildingPool __asm__("D_00487A9C");
    extern s32 D_004887F4;
    extern CEntity** D_004887F0;
    extern u8 D_006F3C10[];
    extern s32 D_004CD598;
    extern s32 D_004CD59C;
    extern s32 D_004CD5A0;
    extern s32 D_004CD5A4;
    extern CEntity* D_004CD5A8;
    extern s32 D_004CD5AC;
    extern CEntity* D_00742B80[];
    extern CEntity* D_00744AC0[];
    extern CEntity* D_00746A00[];
    extern CEntity* D_00746C80[];
    extern CVectorPad TheCamera_m_matrix_pos_x __asm__("D_006F4500");
    extern u16 D_006F3C54;
    extern u16 D_006F3C56;
    extern u8 D_006F40D0[];
    extern void* pWorldLevel __asm__("D_0048F4F8");
    extern void* gDisplayManager __asm__("D_0048F4FC");
    extern void* gpEmpireMgr __asm__("D_0048F050");
    extern u16 ms_nCurrentScanCode __asm__("D_00486468");
    extern s32 D_004864C8;
    extern s32 D_004864CC;
    extern u8 D_00489EA8;
    extern s32 D_00489EB8;
    extern u32 D_004E4880;
    extern f32 TheCamera_m_matrix_up_x __asm__("D_006F44E0");
    extern f32 TheCamera_m_matrix_up_y __asm__("D_006F44E4");
    extern f32 D_004887FC;
    extern f32 D_00488800;
    extern f32 D_00488804;
    extern f32 D_00488808;
    extern f32 D_0048880C;
    extern f32 D_00488810;
    extern void** gpCoronaTexture __asm__("D_00487758");
    extern u8 GsState[] __asm__("D_006EDCA0");
    extern u8 GsBuffer[] __asm__("D_00520F90");
    extern s32 GsRegQueueCount __asm__("D_00488308");
    extern u64 D_00729510Regs[] __asm__("D_00729510");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
    extern u8 TheCamera_Cams[] __asm__("D_006F4540");
    extern CEntity* D_006F3C28;
    extern s32 D_00489EB0;
    extern u32 D_00470C20;
    extern void* D_006F4CC4;
    extern CVectorPad D_006F3BC0;
    extern u8 D_006F3BD0;
    extern CVectorPad D_006F3BE0;
    extern u8 D_006F3BF0;
    extern u8 D_006F3C58;
    extern u32 D_006F3C50;
    extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
    extern f32 D_006F44EC;
    extern u8 D_006F45B4[];
    extern u8 D_006F4CA4;
    extern u32 D_004E4914[];
    extern u32 PlayerInFocus __asm__("D_004CD128");
    extern u8 D_004B8900[];

    s32 IsPedInVehicle(void* ent) __asm__("FUN_00219d50");
    void FUN_0047b848(void* list, s32 size);
    void FUN_0047b938(void* list);
    void FUN_0047b990(void* list, void* item);
    void* OperatorNewArray(s32 size) __asm__("FUN_002bd178");
    void COcclusion_ProcessBeforeRendering(void) __asm__("FUN_003fbac0");
    CEntity* FindPlayerPed(void) __asm__("FUN_0024a430");
    void ProcessLightsForEntity(CEntity* ent) __asm__("FUN_0032e750");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void InitDisplayManager(void) __asm__("FUN_004714a0");
    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
    void WorldSectors_UpdateBuildings(void* arg) __asm__("FUN_002422a8");
    void UpdateAllEmpireAircraft(void) __asm__("FUN_002ea6a8");
    void FUN_0038db58(void);
    void RwRenderStateSet(s32 state, s32 val) __asm__("FUN_00175198");
    void DeActivateDirectional(void) __asm__("FUN_001a6f50");
    void SetAmbientColours(void) __asm__("FUN_001a6fb0");
    void FUN_0036f0a0(void);
    s32 CVisibilityPlugins_GetClumpAlpha(RwObject* obj) __asm__("FUN_0036ed68");
    s32 WaterLevel_IsEntityInRenderList(f32 dist, CEntity* ent) __asm__("FUN_0036ee70");
    void FUN_002fb9d0(s32 a, s32 b, s32 c, s32 d, void* verts, s32 e, s32 f);
    s32 WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
    u32 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
    s32 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
    u32 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
    s32 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
    u32 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
    void* GetRenderManager(void) __asm__("FUN_00265880");
    void FUN_002f39d8(u32 a, s32 b, u32 c, u32 d, s32 e, s32 f, u32 g, u32 h, s32 i, s32 j, s32 k);
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    void FUN_00317fb8(void* a, void* b, s32 c, s32 d);
    void FUN_00317c90(void* a, s32 b, u64 c);
    void Timer2_SetFrameBuffer(s32 a, s32 b, u32 c, s32 d, u32 e, s32 f) __asm__("FUN_002f71a0");
    void Timer2_SetZBuffer(s32 a, s32 b, u32 c, s32 d) __asm__("FUN_002f72c8");
    void FUN_00318128(void* a);
    void FUN_0023e470(void);
    void WaterLevel_ClearEntityRenderLists(void) __asm__("FUN_0036edb0");
    void WaterLevel_ClearAlphaNodeRenderList(void) __asm__("FUN_0036ed90");
    s32 CCamera_GetLookDirection(void* cam) __asm__("FUN_003774a8");
    void RenderPlanes(void) __asm__("FUN_0022cff0");
    void FUN_00108f30(void* a);
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    void FUN_00120c40(void* atomic, void* cb, s32 data);
    void FUN_0039e160(void* obj, void* frame, s32 flags);
    void* func_0035D0B8(void* p);
    s32 FUN_00476770(void* a);
    s32 HasSpecialModelIndex(CEntity* ent) __asm__("FUN_003c34d0");
    void WaterLevel_UpdateNodeCameraDistance(RwObject* obj) __asm__("FUN_0036daa8");
    void WaterLevel_ClearNodeRenderList(void) __asm__("FUN_0036ed70");
    CEntity* CVehicle_GetPassenger(CEntity* ent, s32 idx) __asm__("FUN_003f3968");
    void FUN_0023e498(void);
    void WaterLevel_RenderNodeList(void) __asm__("FUN_0036eed0");
    void SetLightsWithTimeOfDayColour(void) __asm__("FUN_001a6310");
    void FUN_001cedf8(void* a, u8 alpha);
    void ActivateDirectional(void) __asm__("FUN_001a6f60");
    void FUN_001a7000(void);
    void FUN_001a6f78(void);
    void SetAmbientLightOnly(f32 a) __asm__("FUN_001a6b30");
    void CPointLights_Process(void) __asm__("FUN_0040e5e0");
    void RestoreWorldLights(void) __asm__("FUN_001a6ed0");
    f32 CPointLights_GenerateLightsAffectingObject(void* a) __asm__("FUN_0040e380");
    void SetAmbientAndDirectionalColours(void) __asm__("FUN_001a6d28");
    void FUN_0035c378(void);
    void FUN_0035c9e0(void);
    f32 FUN_0035de80(f32* p1, f32* p2);
    f32 ceilf(f32 x) __asm__("FUN_0044a008");
    f32* FUN_0018f4c0(void* cam);
    f32 RwCameraGetFarClipPlane(void* cam) __asm__("FUN_0018f3f8");
    u8* RwCameraGetFrame(void* cam) __asm__("FUN_0018f440");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void TransformPoints4f(void* dst, void* src, s32 n, void* mat) __asm__("FUN_00175338");
    void RwV3dTransformPoints(void* dst, void* src, s32 n, void* mat) __asm__("FUN_00175280");
    void CRect_Ctor(void* rect) __asm__("FUN_002bf1a8");
    CEntity* FindPlayerTrain(void) __asm__("FUN_0024a3e0");
    s32 CEntity_IsVisible(CEntity* ent) __asm__("FUN_003c42c0");
    s32 CEntity_GetIsOnScreen(CEntity* ent) __asm__("FUN_003c4318");
    s32 WorldSectors_ReturnZero(void* a, s16 modelId, u16 flags) __asm__("FUN_00241a80");
    void WorldSectors_AddOverlayEntry(void* a, s32 b, CEntity* ent) __asm__("FUN_00241d28");
    s32 GetIsTimeInRange(u8 h1, u8 h2) __asm__("FUN_002287e8");
    f32 FUN_003a5380(CBaseModelInfo* mi);
    void* FUN_003a52f8(f32 dist, CBaseModelInfo* mi);
    void* FUN_003a53e0(f32 dist, CBaseModelInfo* mi);
    s32 CEntity_IsEntityOccluded(CEntity* ent) __asm__("FUN_003fd028");
    s32 CStreaming_Call3c6778(void) __asm__("FUN_003cc008");
    void CStreaming_RequestModelDefault(s16 modelId, void* arg) __asm__("FUN_003cb938");
    void CStreaming_RequestModel(s16 modelId, s32 flags, void* arg) __asm__("FUN_003cb900");
    s32 CStreaming_HasModelLoaded(s16 modelId, s32 arg) __asm__("FUN_003cba78");
    void ZeroMemory(void* dst, s32 val, s32 size) __asm__("FUN_0045cfb8");
}

static inline CBaseModelInfo* GetModelInfoById(s16 id) {
    return ((s64)id < (s64)ms_numModelInfos) ? ms_modelInfoPtrs[id] : NULL;
}

extern "C" {

s32 FUN_0035c058(CEntity* entity) {
    u8* ent = (u8*)entity;
    if ((*(u64*)(ent + 0x1d8) & 0x80000000ULL) != 0) {
        return 1;
    }
    if (IsPedInVehicle(ent) != 0) {
        u8* sub = *(u8**)(ent + 0x480);
        if (sub != NULL && (*(u64*)(sub + 0x268) & 0x20000000ULL) != 0) {
            return 1;
        }
    }
    return 0;
}

void FUN_0035c0f8(void);

void FUN_0035c0c8(void) {
    FUN_0047b848(D_006F3C10, 0x28);
    FUN_0035c0f8();
}

#ifdef NON_MATCHING
void FUN_0035c0f8(void) {
    D_004887F4 = 0;
    CPool* pool = ms_pBuildingPool;
    s32 i = pool->m_nSize;
    while (--i != -1) {
        CEntity* ent = (i >= 0 && i < pool->m_nSize && (pool->m_byteMap[i] & 0x80) == 0)
            ? (CEntity*)((u8*)pool->m_pSlots + i * 0x60)
            : NULL;
        if (ent != NULL) {
            CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
            if (mi->m_num2dEffects != 0) {
                D_004887F4++;
            }
        }
    }

    i = pool->m_nSize;
    s32 idx = 0;
    D_004887F0 = (CEntity**)OperatorNewArray(D_004887F4 * 4);
    while (--i != -1) {
        CEntity* ent = (i >= 0 && i < pool->m_nSize && (pool->m_byteMap[i] & 0x80) == 0)
            ? (CEntity*)((u8*)pool->m_pSlots + i * 0x60)
            : NULL;
        if (ent != NULL) {
            CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
            if (mi->m_num2dEffects != 0) {
                D_004887F0[idx++] = ent;
            }
        }
    }
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035c0f8);
extern "C" {
#endif

void FUN_0035c2c8(void) {
    D_004CD598 = 0;
    D_004CD59C = 0;
    D_004CD5A0 = 0;
    D_004CD5A4 = 0;
    FUN_0047b938(D_006F3C10);
}

} // extern "C"

INCLUDE_ASM("asm/nonmatchings/renderer", func_0035C308);

extern "C" {

void FUN_0035e620(void);

#ifdef NON_MATCHING
void FUN_0035c310(void) {
    COcclusion_ProcessBeforeRendering();
    CVectorPad* pos = (CVectorPad*)(TheCamera + 0x30);
    CRenderer::ms_vecCameraPosition.x = pos->x;
    CRenderer::ms_vecCameraPosition.pad = pos->pad;
    CRenderer::ms_vecCameraPosition.y = pos->y;
    CRenderer::ms_vecCameraPosition.z = pos->z;
    D_006F3C56 = 0;
    D_006F3C54 = 0;
    FUN_0035e620();
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035c310);
extern "C" {
#endif

#ifdef NON_MATCHING
void FUN_0035c378(void) {
    bool bAbove = true;
    CEntity* player = FindPlayerPed();
    if (player != NULL && FindPlayerPed()->m_matrix.pos.z <= -50.0f) {
        bAbove = false;
    }
    s32 i = 0;
    while (i < D_004887F4) {
        CEntity* ent = D_004887F0[i];
        if (ent->m_bUsesCollision) {
            f32 z = ent->m_matrix.pos.z;
            if (bAbove) {
                if (z >= -50.0f) {
                    ProcessLightsForEntity(ent);
                }
            } else if (z <= -50.0f) {
                ProcessLightsForEntity(ent);
            }
        }
        i++;
    }
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    WorldSectors_UpdateBuildings(pWorldLevel);
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035c378);
extern "C" {
#endif

void FUN_0035c4b8(void) {
    for (s32 i = 0; i < D_004CD598; i++) {
        CEntity* ent = D_00742B80[i];
        void (*fn)(CEntity*) = *(void (**)(CEntity*))((u8*)ent->m_vtable + 0x40);
        fn(ent);
    }
    for (s32 i = 0; i < D_004CD59C; i++) {
        CEntity* ent = D_00744AC0[i];
        void (*fn)(CEntity*) = *(void (**)(CEntity*))((u8*)ent->m_vtable + 0x40);
        fn(ent);
    }
    for (s32 i = 0; i < D_004CD5A4; i++) {
        CEntity* ent = D_00746A00[i];
        void (*fn)(CEntity*) = *(void (**)(CEntity*))((u8*)ent->m_vtable + 0x40);
        fn(ent);
    }
    u8* list = D_006F40D0;
    CPtrNodeDoubleLink* node = *(CPtrNodeDoubleLink**)(list + 0x0C);
    while (node != (CPtrNodeDoubleLink*)(list + 0x10)) {
        CEntity* ent = (CEntity*)node->pItem;
        void (*fn)(CEntity*) = *(void (**)(CEntity*))((u8*)ent->m_vtable + 0x40);
        fn(ent);
        node = *(CPtrNodeDoubleLink**)((u8*)node + 0x0C);
    }
    FUN_0035c378();
    UpdateAllEmpireAircraft();
    FUN_0038db58();
}

void FUN_0035d5e8(CEntity* ent);

void FUN_0035c618(void) {
    RwRenderStateSet(0xB, 1);
    DeActivateDirectional();
    SetAmbientColours();
    for (s32 i = 0; i < D_004CD598; i++) {
        CEntity* ent = D_00742B80[i];
        if (ent->IsBuilding()) {
            CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
            if ((*(u16*)((u8*)mi + 0x3A) & 4) != 0) {
                FUN_0035d5e8(ent);
            }
        }
    }
}

void FUN_0035c710(void) {
    RwRenderStateSet(0xB, 1);
    DeActivateDirectional();
    SetAmbientColours();
    FUN_0036f0a0();
}

void FUN_0035d610(CEntity* ent, s32 arg);

static inline bool IsPedEntity(CEntity* ent) {
    return ent->m_nFlags1_3 == 3;
}

static inline bool IsObjectEntity(CEntity* ent) {
    return ent->m_nFlags1_3 == 4;
}

static inline bool IsDummyEntity(CEntity* ent) {
    return ent->m_nFlags1_3 == 5;
}

static inline f32 SqrtF(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

#ifdef NON_MATCHING
void FUN_0035c748(void) {
    for (s32 i = 0; i < D_004CD598; i++) {
        CEntity* ent = D_00742B80[i];
        if (ent->IsBuilding()) {
            CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
            if ((*(u16*)((u8*)mi + 0x3A) & 4) != 0) {
                continue;
            }
        }
        if ((IsPedEntity(ent) || ent->m_bFlag49) && CVisibilityPlugins_GetClumpAlpha(ent->m_pRwObject) != 0xFF) {
            CVector diff;
            diff.x = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
            diff.y = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
            diff.z = CRenderer::ms_vecCameraPosition.z - ent->m_matrix.pos.z;
            f32 dist = SqrtF(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
            if (!WaterLevel_IsEntityInRenderList(dist, ent)) {
                FUN_0035d610(ent, 0);
            }
        } else {
            FUN_0035d610(ent, 0);
        }
    }
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035c748);
extern "C" {
#endif

struct WaterVert {
    s16 u, v;
    u8 r, g, b, a;
    s16 x, y;
    u32 z;
};

#ifdef NON_MATCHING
void FUN_0035c8f0(s16 x1, s16 y1, s32 u1, s32 v1, s16 x2, s16 y2, s32 u2, s32 v2) {
    WaterVert verts[4];
    s32 sx1 = x1 + 0x800;
    s32 sy1 = y1 + 0x800;
    s32 sx2 = x2 + 0x800;
    s32 sy2 = y2 + 0x800;
    verts[0].x = sx1;
    verts[0].y = sy1;
    verts[1].x = sx2;
    verts[1].y = sy1;
    verts[2].x = sx1;
    verts[2].y = sy2;
    verts[3].x = sx2;
    verts[3].y = sy2;
    verts[0].u = 0;
    verts[0].v = 0;
    verts[1].u = (s16)0x8000;
    verts[1].v = 0;
    verts[2].u = 0;
    verts[2].v = (s16)0x8000;
    verts[3].u = (s16)0x8000;
    verts[3].v = (s16)0x8000;
    for (s32 i = 0; i != 4; i++) {
        verts[i].r = 0xFF;
        verts[i].g = 0xFF;
        verts[i].b = 0xFF;
        verts[i].a = 0xFF;
        verts[i].z = 0;
    }
    FUN_002fb9d0(4, 0, 4, 0, verts, 1, 1);
}

void FUN_0035c9e0(void) {
    s32 a = WaterLevel_GetCurrentDisplayXOffset();
    u32 b = WaterLevel_GetDisplayWidth();
    s32 c = WaterLevel_GetDisplayHeight();
    u32 d = WaterLevel_GetDisplayField58();
    s32 e = WaterLevel_GetDisplayXOffset();
    u32 f = WaterLevel_GetDisplayFlags();
    u8* p = (u8*)GetRenderManager();
    FUN_002f39d8(*(u32*)(p + 0x1C), a << 11, d, b, c, e, f, D_004E4880, 7, 7, 2);

    f32 angle = 0.0f;
    if (-TheCamera_m_matrix_up_x != 0.0f || TheCamera_m_matrix_up_y != 0.0f) {
        angle = CVectorAtan2(-TheCamera_m_matrix_up_x, TheCamera_m_matrix_up_y);
    }

    f32 xOff1 = D_004887FC * 128.0f;
    u8* tex = (u8*)*gpCoronaTexture;
    s32 base = (s32)((angle * 0.15915494f + 0.5f) * 128.0f);
    s32 y1 = (s32)(D_00488800 * 128.0f);
    s32 w1 = (s32)(D_00488804 * 128.0f);
    FUN_00317fb8(GsState, tex, 1, 0);
    FUN_00317c90(GsBuffer, 0x43, 0xFF00000068ULL);

    s32 w = 1 << (*(u32*)(tex + 0xC) & 0x1F);
    s32 h = 1 << ((*(u32*)(tex + 0xC) >> 6) & 0x1F);
    s32 x = base + (s32)xOff1;
    FUN_0035c8f0(x, y1, 0, 0, x + w1, y1 + w1, w, h);
    x = base - 0x80 + (s32)xOff1;
    FUN_0035c8f0(x, y1, 0, 0, x + w1, y1 + w1, w, h);

    f32 xOff2 = D_00488808 * 128.0f;
    s32 y2 = (s32)(D_0048880C * 128.0f);
    s32 w2 = (s32)(D_00488810 * 128.0f);
    x = base + (s32)xOff2;
    FUN_0035c8f0(x, y2, 0, 0, x + w2, y2 + w2, w, h);
    x = base - 0x80 + (s32)xOff2;
    FUN_0035c8f0(x, y2, 0, 0, x + w2, y2 + w2, w, h);

    Timer2_SetFrameBuffer(1, a << 11, b, c, d, 0);
    Timer2_SetZBuffer(1, e << 11, f, 0);

    s32 idx = GsRegQueueCount;
    D_00729510Regs[idx * 2 + 1] = 0x19;
    D_00729510Regs[idx * 2] = ((u64)(0x800 - (c >> 1)) * 0x10 << 32) | (u32)((0x800 - ((s32)b >> 1)) * 0x10);
    D_00729510Regs[(idx + 1) * 2 + 1] = 0x48;
    GsRegQueueCount += 2;
    D_00729510Regs[(idx + 1) * 2] = 0x50002ULL;
    FUN_00318128(GsState);
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035c8f0);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035c9e0);
extern "C" {
#endif

void FUN_0035cd78(void) {
    FUN_0035c9e0();
}

#ifdef NON_MATCHING
void FUN_0035cd98(void) {
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    FUN_0023e470();
    D_004864C8 = 1;
    RwRenderStateSet(0xB, 1);
    WaterLevel_ClearEntityRenderLists();
    WaterLevel_ClearAlphaNodeRenderList();
    for (s32 i = 0; i < D_004CD59C; i++) {
        CEntity* ent = D_00744AC0[i];
        bool bSkip = false;
        bool bHeli = false;
        if (ent->m_bFlag49 && *(s32*)((u8*)ent + 0x8C4) == 0x37) {
            bHeli = (CCamera_GetLookDirection(TheCamera) == 3);
        }
        if (IsPedEntity(ent) || ent->m_bFlag49) {
            if (*(s32*)((u8*)ent + 0x8C4) != 0x37 && !bHeli) {
                s32 vis = ent->m_bFlag49 ? (s32)((*(u64*)((u8*)ent + 0xE8) >> 0x28) & 1) : FUN_0035c058(ent);
                if (vis == 0) {
                    FUN_0035d610(ent, 0);
                }
            }
            continue;
        }
        if (ent->m_nFlags1_3 == 2) {
            s32 state = *(s32*)((u8*)ent + 0x354);
            if (state == 1 || state == 2) {
                s16 mode = *(s16*)(TheCamera_Cams + (u32)TheCamera_ActiveCam * 0x270);
                if (mode != 0xE) {
                    if (mode == 0x10) {
                        s32 zoom = CCamera_GetLookDirection(TheCamera);
                        if (zoom != 3 && CCamera_GetLookDirection(TheCamera) != 0) {
                            goto check_render;
                        }
                    }
                    bSkip = (CVisibilityPlugins_GetClumpAlpha(ent->m_pRwObject) == 0xFF);
                }
            } else {
                bSkip = ((*(u64*)((u8*)ent + 0xE8) & 0x400000000000000ULL) != 0);
            }
        }
    check_render:
        if (!bSkip) {
            f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
            f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
            f32 dz = CRenderer::ms_vecCameraPosition.z - ent->m_matrix.pos.z;
            f32 dist = SqrtF(dx * dx + dy * dy + dz * dz);
            if (WaterLevel_IsEntityInRenderList(dist, ent) != 1) {
                FUN_0035d610(ent, 0);
            }
        }
    }
    FUN_0036f0a0();
    RenderPlanes();
    D_00489EA8 = 0;
    if (gDisplayManager == NULL) {
        InitDisplayManager();
    }
    FUN_00108f30(gDisplayManager);
    RwRenderStateSet(0xB, 0);
    D_004864C8 = 0;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035cd98);
extern "C" {
#endif

} // extern "C"

void* func_0035D0B8(void* p) {
    void* node = p;
    void* q = *(void**)((u8*)node + 0xC);
    if (q != NULL) {
        *(void**)((u8*)q + 0xC) = NULL;
    }
    return node;
}

extern "C" {

#ifdef NON_MATCHING
void FUN_0035d0d0(void) {
    RwRenderStateSet(0xB, 1);
    D_004864C8 = 1;
    D_004864CC = 1;
    Init2DRenderState();
    for (s32 i = 0; i < D_004CD5A0; i++) {
        CEntity* ent = D_00746C80[i];
        if (IsDummyEntity(ent)) {
            FUN_0035d610(ent, 0);
            CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
            if (mi != NULL && (s32)*(u8*)((u8*)mi + 0x38) > 1) {
                RwObject* rw = ent->m_pRwObject;
                u8** frames = *(u8***)((u8*)mi + 0x28);
                u8* frame1 = (frames != NULL) ? frames[1] : NULL;
                if (frame1 != NULL && rw != NULL) {
                    FUN_00120c40(*(void**)((u8*)rw + 0x14), (void*)func_0035D0B8, 0);
                    FUN_00120c40(*(void**)(frame1 + 0x14), (void*)func_0035D0B8, 0);
                    D_00489EB8 = 1;
                    FUN_0039e160(rw, *(void**)(frame1 + 0x14), 4);
                    FUN_0035d610(ent, 0);
                    u8** frames0 = *(u8***)((u8*)mi + 0x28);
                    u8* frame0 = (frames0 != NULL) ? frames0[0] : NULL;
                    FUN_0039e160(rw, *(void**)(frame0 + 0x14), 4);
                    D_00489EB8 = 0;
                }
            }
        }
    }
    D_004864CC = 0;
    for (s32 i = 0; i < D_004CD5A0; i++) {
        CEntity* ent = D_00746C80[i];
        FUN_00120c40(*(void**)((u8*)ent->m_pRwObject + 0x14), (void*)func_0035D0B8, 0);
        if (IsObjectEntity(ent)) {
            FUN_0035d610(ent, 0);
        }
    }
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035d0d0);
extern "C" {
#endif

struct EntitySortInfo {
    CEntity* ent;
    f32 distSq;
};

#ifdef NON_MATCHING
void FUN_0035d308(void) {
    D_004864C8 = 1;
    RwRenderStateSet(0xB, 1);
    UpdateAllEmpireAircraft();
    WaterLevel_ClearAlphaNodeRenderList();
    FUN_0047b938(D_006F3C10);
    for (s32 i = 0; i < D_004CD59C; i++) {
        CEntity* ent = D_00744AC0[i];
        u32 type = ent->m_nFlags1_3;
        bool bAdd = false;
        if (type == 2) {
            s32 state = *(s32*)((u8*)ent + 0x354);
            if (state == 1 || state == 2) {
                s16 mode = *(s16*)(TheCamera_Cams + (u32)TheCamera_ActiveCam * 0x270);
                if (mode != 0xE) {
                    if (mode == 0x10) {
                        s32 zoom = CCamera_GetLookDirection(TheCamera);
                        if (zoom != 3 && CCamera_GetLookDirection(TheCamera) != 0) {
                            goto check_add;
                        }
                    }
                    bAdd = (CVisibilityPlugins_GetClumpAlpha(ent->m_pRwObject) == 0xFF);
                }
            } else {
                bAdd = ((*(u64*)((u8*)ent + 0xE8) & 0x400000000000000ULL) != 0);
            }
        } else if (type == 3) {
            if (FUN_0035c058(ent) != 0) {
                bAdd = true;
            }
        }
    check_add:
        if (bAdd) {
            EntitySortInfo info;
            f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
            f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
            f32 dz = CRenderer::ms_vecCameraPosition.z - ent->m_matrix.pos.z;
            info.distSq = dx * dx + dy * dy + dz * dz;
            info.ent = ent;
            FUN_0047b990(D_006F3C10, &info);
        }
    }
    CEntity** node = (CEntity**)D_006F3C28;
    while (node != (CEntity**)D_006F3C10) {
        FUN_0035d610(*node, 0);
        node = (CEntity**)node[2];
    }
    RwRenderStateSet(0xB, 0);
    D_004864C8 = 0;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035d308);
extern "C" {
#endif

void FUN_0035d560(void) {
    if (D_004CD5A8 != NULL) {
        RwRenderStateSet(0xB, 1);
        RwRenderStateSet(6, 1);
        RwRenderStateSet(4, 1);
        RwRenderStateSet(10, 1);
        RwRenderStateSet(8, 5);
        RwRenderStateSet(9, 6);
        FUN_0035d610(D_004CD5A8, 0);
        RwRenderStateSet(0xB, 0);
    }
}

void FUN_0035d5e8(CEntity* ent) {
    void (*fn)(CEntity*) = *(void (**)(CEntity*))((u8*)ent->m_vtable + 0x44);
    fn(ent);
}

} // extern "C"

extern "C" {

#ifdef NON_MATCHING
void FUN_0035d610(CEntity* ent, s32 bAddToList) {
    s32 space = FUN_00476770(GsBuffer);
    if ((u32)(0xE6670 - space) < 0x12C00) {
        return;
    }
    if (bAddToList != 0) {
        bool bDefer = false;
        if (IsDummyEntity(ent)) {
            if (gpEmpireMgr == NULL) {
                CEmpireMgr_Alloc();
            }
            if ((s64)ent->m_nModelIndex != (s64)*(s32*)((u8*)gpEmpireMgr + 0x11C)) {
                bDefer = true;
            }
        }
        if (!bDefer && ent->m_nFlags1_3 == 4 && ((*(s64*)((u8*)ent + 0x1E0) << 4) >> 32 & 1) != 0) {
            bDefer = true;
        }
        if (bDefer) {
            D_00746C80[D_004CD5A0++] = ent;
            return;
        }
    }
    if ((ent->m_nFlags1_3 == 3 || ent->m_bFlag49) && *(s32*)((u8*)ent + 0x8C4) == 0x37) {
        return;
    }
    s32 res = (*(s32 (**)(CEntity*))((u8*)ent->m_vtable + 0x4C))(ent);
    if (HasSpecialModelIndex(ent) != 0 && ent->m_matrix.pos.z < -150.0f) {
        *(u32*)((u8*)ent->m_pRwObject + 0x30) = 1;
    }
    u32 bIsPed;
    if (ent->m_nFlags1_3 == 7) {
        u8* p = *(u8**)((u8*)ent + 0x160);
        bIsPed = (*(u32 (**)(u8*, void*))(*(u8**)(p + 0x84) + 0xC))(p, &D_00470C20);
    } else {
        bIsPed = (ent->m_nFlags1_3 == 2);
    }
    if (bIsPed != 0) {
        WaterLevel_UpdateNodeCameraDistance(ent->m_pRwObject);
        WaterLevel_ClearNodeRenderList();
    }
    if (ent->m_nFlags1_3 == 2) {
        CEntity* driver = *(CEntity**)((u8*)ent + 900);
        if (driver != NULL && *(s32*)((u8*)driver + 0x8C4) == 0x37) {
            (*(void (**)(CEntity*))((u8*)driver->m_vtable + 0x44))(driver);
        }
        for (s32 i = 0; i < *(u8*)((u8*)ent + 0x235); i++) {
            CEntity* pass = CVehicle_GetPassenger(ent, i);
            if (pass != NULL && *(s32*)((u8*)pass + 0x8C4) == 0x37) {
                (*(void (**)(CEntity*))((u8*)pass->m_vtable + 0x44))(pass);
            }
        }
    }
    if (bIsPed != 0) {
        FUN_0023e470();
    }
    (*(void (**)(CEntity*))((u8*)ent->m_vtable + 0x44))(ent);
    if (bIsPed != 0) {
        FUN_0023e470();
        WaterLevel_RenderNodeList();
        FUN_0023e498();
    }
    (*(void (**)(CEntity*, s32))((u8*)ent->m_vtable + 0x50))(ent, res);
}

s32 FUN_0035d930(CEntity* ent) {
    if (HasSpecialModelIndex(ent) == 0) {
        return 0;
    }
    u32 alpha = 0xFF;
    SetLightsWithTimeOfDayColour();
    CVector diff;
    diff.x = ent->m_matrix.pos.x - TheCamera_m_matrix_pos_x.x;
    diff.y = ent->m_matrix.pos.y - TheCamera_m_matrix_pos_x.y;
    diff.z = ent->m_matrix.pos.z - TheCamera_m_matrix_pos_x.z;
    f32 dist = SqrtF(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    if (!(dist <= 90.0f)) {
        alpha = (s32)((1.0f - (dist - 90.0f) * 0.004784689f) * 255.0f);
        if ((s32)alpha < 0) {
            alpha = 0;
        }
    }
    u8* p = (u8*)GetRenderManager();
    FUN_001cedf8(*(void**)(p + 8), alpha & 0xFF);
    return 1;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035d610);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035d930);
extern "C" {
#endif

void FUN_0035da40(CEntity* ent, s32 bRestore) {
    if (bRestore != 0) {
        SetAmbientColours();
        u8* p = (u8*)GetRenderManager();
        FUN_001cedf8(*(void**)(p + 8), 0xFF);
    }
}

#ifdef NON_MATCHING
s32 FUN_0035da78(CEntity* ent) {
    D_00489EB0 = 0;
    if (ent->m_bFlag21) {
        SetAmbientLightOnly(0.1f);
        D_00489EB0 = 1;
        return 1;
    }
    if (((*(s64*)((u8*)ent + 0x1E0) << 16) >> 32) & 1) {
        FUN_001a6f78();
        return 1;
    }
    if ((*(u64*)((u8*)ent + 0x1E0) & 0x1000000ULL) != 0) {
        ActivateDirectional();
        FUN_001a7000();
        return 1;
    }
    return 0;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035da78);
extern "C" {
#endif

void FUN_0035db18(CEntity* ent, s32 bRestore) {
    if (bRestore != 0) {
        SetAmbientColours();
        DeActivateDirectional();
    }
    D_00489EB0 = 0;
}

void FUN_0035db48(CEntity* ent, s32 bRestore) {
    if (!ent->m_bFlag21) {
        CPointLights_Process();
        if (bRestore != 0) {
            RestoreWorldLights();
        }
    }
    D_00489EB0 = 0;
}

#ifdef NON_MATCHING
s32 FUN_0035db98(CEntity* ent) {
    ActivateDirectional();
    FUN_001a7000();
    D_00489EB0 = 0;
    if (!ent->m_bFlag21) {
        CVectorPad pos = ent->m_matrix.pos;
        f32 res = CPointLights_GenerateLightsAffectingObject(&pos);
        if (res != 1.0f) {
            SetAmbientAndDirectionalColours();
            return 1;
        }
        return 0;
    }
    SetAmbientLightOnly(0.1f);
    D_00489EB0 = 1;
    return 0;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035db98);
extern "C" {
#endif

void FUN_0035dc60(CEntity* ent, s32 bRestore) {
    FUN_0035db48(ent, bRestore);
    SetAmbientColours();
    DeActivateDirectional();
}

#ifdef NON_MATCHING
s32 FUN_0035dc90(CEntity* ent) {
    ActivateDirectional();
    FUN_001a7000();
    D_00489EB0 = 0;
    if (!ent->m_bFlag21) {
        CVectorPad pos = ent->m_matrix.pos;
        f32 res = CPointLights_GenerateLightsAffectingObject(&pos);
        if (res != 1.0f) {
            SetAmbientAndDirectionalColours();
            return 1;
        }
        return 0;
    }
    SetAmbientLightOnly(0.1f);
    D_00489EB0 = 1;
    return 0;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035dc90);
extern "C" {
#endif

void FUN_0035dd58(CEntity* ent, s32 bRestore) {
    FUN_0035db48(ent, bRestore);
    SetAmbientColours();
    DeActivateDirectional();
}

#ifdef NON_MATCHING
s32 FUN_0035dd88(CEntity* ent) {
    ActivateDirectional();
    FUN_001a7000();
    D_00489EB0 = 0;
    if (!ent->m_bFlag21) {
        CVectorPad pos = ent->m_matrix.pos;
        f32 res = CPointLights_GenerateLightsAffectingObject(&pos);
        if (res != 1.0f) {
            SetAmbientAndDirectionalColours();
            return 1;
        }
        return 0;
    }
    SetAmbientLightOnly(0.1f);
    D_00489EB0 = 1;
    return 0;
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035dd88);
extern "C" {
#endif

void FUN_0035de50(CEntity* ent, s32 bRestore) {
    FUN_0035db48(ent, bRestore);
    SetAmbientColours();
    DeActivateDirectional();
}

#ifdef NON_MATCHING
f32 FUN_0035de80(f32* p1, f32* p2) {
    return (*p2 - *p1) / (p2[1] - p1[1]);
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035de80);
extern "C" {
#endif

} // extern "C"

extern "C" {

struct RwV2d {
    f32 x, y;
};

#ifdef NON_MATCHING
void FUN_0035dea8(RwV2d* poly, s32 numVerts, void (*scanFunc)(CSector*)) {
    s32 topIdx = 0;
    s32 minX = 9999;
    s32 maxX = -9999;
    f32 minY = poly[0].y;
    f32 maxY = minY;
    for (s32 i = 1; i < numVerts; i++) {
        f32 y = poly[i].y;
        if (y < minY) {
            minY = y;
            topIdx = i;
        } else if (y > maxY) {
            maxY = y;
        }
    }
    s32 curY = (s32)minY;
    s32 endY = (s32)maxY;
    s32 count = 0;
    s32 lastVert = numVerts - 1;
    s32 leftNext = topIdx;
    s32 leftCur;
    do {
        leftCur = leftNext;
        f32 x = poly[leftCur].x;
        count++;
        leftNext = leftCur - 1;
        if (leftNext < 0) {
            leftNext = lastVert;
        }
        if (x < (f32)minX) {
            minX = (s32)x;
        }
    } while ((s32)poly[leftCur].y == (s32)poly[leftNext].y && count < numVerts);

    count = 0;
    s32 rightNext = topIdx;
    s32 rightCur;
    do {
        rightCur = rightNext;
        rightNext = rightCur + 1;
        f32 x = poly[rightCur].x;
        count++;
        if (rightNext == numVerts) {
            rightNext = 0;
        }
        if ((f32)maxX < x) {
            maxX = (s32)x;
        }
    } while ((s32)poly[rightCur].y == (s32)poly[rightNext].y && count < numVerts);

    RwV2d* pLeft = &poly[leftCur];
    RwV2d* pRight = &poly[rightCur];
    f32 rCeil = ceilf(pRight->y);
    f32 rSlope = FUN_0035de80((f32*)pRight, (f32*)&poly[rightNext]);
    f32 rx = pRight->x + rSlope * (rCeil - pRight->y);
    f32 lCeil = ceilf(pLeft->y);
    f32 lSlope = FUN_0035de80((f32*)pLeft, (f32*)&poly[leftNext]);
    f32 lx = pLeft->x + lSlope * (lCeil - pLeft->y);

    if (curY != endY) {
        if (lSlope < 0.0f && (s32)lx < minX) {
            minX = (s32)lx;
        }
        if (rSlope >= 0.0f && maxX < (s32)rx) {
            maxX = (s32)rx;
        }
    }

    if (curY <= endY) {
        do {
            if (curY > 0x31) {
                return;
            }
            f32 nextRx = rx + rSlope;
            f32 nextLx = lx + lSlope;
            if (curY >= 0 && minX < 0x32) {
                s32 startX = (minX < 0) ? 0 : minX;
                CSector* sec = CWorld_GetSector(startX, curY);
                if (minX <= maxX && minX != 0x32) {
                    do {
                        if (minX >= 0) {
                            scanFunc(sec);
                            sec = (CSector*)((u8*)sec + 0x38);
                        }
                        minX++;
                        if (minX > maxX) {
                            break;
                        }
                    } while (minX != 0x32);
                }
            }
            curY++;
            rx = nextRx;
            bool bDone;
            if (curY == (s32)poly[leftNext].y) {
                if (curY != endY) {
                    if (lSlope < 0.0f) {
                        nextLx = poly[leftNext].x;
                    } else {
                        nextLx -= lSlope;
                    }
                    minX = (s32)nextLx;
                    RwV2d* pL;
                    do {
                        pL = &poly[leftNext];
                        leftNext--;
                        if (leftNext < 0) {
                            leftNext = lastVert;
                        }
                        if ((s32)pL->x < minX) {
                            minX = (s32)pL->x;
                        }
                    } while (curY == (s32)poly[leftNext].y);
                    lSlope = FUN_0035de80((f32*)pL, (f32*)&poly[leftNext]);
                    nextLx = pL->x + lSlope * (ceilf(pL->y) - pL->y);
                    if (lSlope < 0.0f && (s32)nextLx < minX) {
                        minX = (s32)nextLx;
                    }
                    bDone = (endY < curY);
                } else {
                    bDone = false;
                    if (lSlope < 0.0f) {
                        do {
                            s32 prev = leftNext;
                            leftNext--;
                            if (leftNext < 0) {
                                leftNext = lastVert;
                            }
                            minX = (s32)poly[prev].x;
                        } while ((s32)poly[leftNext].x < minX);
                    } else {
                        minX = (s32)(nextLx - lSlope);
                    }
                }
            } else {
                minX = (s32)((lSlope < 0.0f) ? nextLx : (nextLx - lSlope));
                bDone = (endY < curY);
            }

            if (curY == (s32)poly[rightNext].y) {
                if (curY == endY) {
                    if (rSlope < 0.0f) {
                        maxX = (s32)(rx - rSlope);
                    } else {
                        do {
                            s32 prev = rightNext;
                            rightNext++;
                            if (rightNext == numVerts) {
                                rightNext = 0;
                            }
                            maxX = (s32)poly[prev].x;
                        } while (maxX < (s32)poly[rightNext].x);
                    }
                } else {
                    maxX = (s32)((rSlope >= 0.0f) ? poly[rightNext].x : (rx - rSlope));
                    RwV2d* pR;
                    do {
                        pR = &poly[rightNext];
                        rightNext++;
                        if (rightNext == numVerts) {
                            rightNext = 0;
                        }
                        if (maxX < (s32)pR->x) {
                            maxX = (s32)pR->x;
                        }
                    } while (curY == (s32)poly[rightNext].y);
                    rSlope = FUN_0035de80((f32*)pR, (f32*)&poly[rightNext]);
                    nextRx = pR->x + rSlope * (ceilf(pR->y) - pR->y);
                    if (rSlope >= 0.0f && maxX < (s32)nextRx) {
                        maxX = (s32)nextRx;
                    }
                }
            } else {
                maxX = (s32)((rSlope < 0.0f) ? (rx - rSlope) : nextRx);
            }
            lx = nextLx;
            rx = nextRx;
            if (bDone) {
                break;
            }
        } while (true);
    }
}

void FUN_0035e590(f32 z, CVectorPad* v, CVectorPad* cam) {
    f32 cz = cam->z;
    f32 cx = cam->x;
    f32 cy = cam->y;
    f32 t = (z - cz) / (v->z - cz);
    v->z = cz + t * (v->z - cz);
    v->x = cx + t * (v->x - cx);
    v->y = cy + t * (v->y - cy);
}

void FUN_0035fae8(CSector* sector);
void FUN_0035fed0(CSector* sector);
void FUN_003602f8(CSector* sector);

void FUN_0035e620(void) {
    if (D_006F3BD0 == 0) {
        D_006F3BD0 = 1;
    }
    if (D_006F3BF0 == 0) {
        D_006F3BF0 = 1;
    }
    f32* viewWin = FUN_0018f4c0(D_006F4CC4);
    f32 farClip = RwCameraGetFarClipPlane(D_006F4CC4);
    CVectorPad pts[5];
    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = 0.0f;
    pts[1].x = -viewWin[0] * farClip;
    pts[1].y = viewWin[1] * farClip;
    pts[1].z = farClip;
    pts[2].x = viewWin[0] * farClip;
    pts[2].y = viewWin[1] * farClip;
    pts[2].z = farClip;
    pts[3].x = viewWin[0] * farClip;
    pts[3].y = -viewWin[1] * farClip;
    pts[3].z = farClip;
    pts[4].x = -viewWin[0] * farClip;
    pts[4].y = -viewWin[1] * farClip;
    pts[4].z = farClip;

    u8* frame = RwCameraGetFrame(D_006F4CC4);
    D_004CD5A8 = NULL;
    WaterLevel_ClearEntityRenderLists();
    s16 scanCode = ms_nCurrentScanCode + 1;
    if (ms_nCurrentScanCode == (u16)-1) {
        CWorld_ClearScanCodes();
        scanCode = 1;
    }
    ms_nCurrentScanCode = scanCode;

    f32 dx = TheCamera_m_matrix_pos_x.x - D_006F3BC0.x;
    f32 dy = TheCamera_m_matrix_pos_x.y - D_006F3BC0.y;
    f32 dz = TheCamera_m_matrix_pos_x.z - D_006F3BC0.z;
    f32 dot = TheCamera_m_matrix_up_x * D_006F3BE0.x + TheCamera_m_matrix_up_y * D_006F3BE0.y + TheCamera_m_matrix_up_z * D_006F3BE0.z;
    D_006F3C58 = (dx * dx + dy * dy + dz * dz < 16.0f && dot > 0.98f) ? 1 : 0;

    D_006F3BC0 = TheCamera_m_matrix_pos_x;
    D_006F3BE0.x = TheCamera_m_matrix_up_x;
    D_006F3BE0.y = TheCamera_m_matrix_up_y;
    D_006F3BE0.z = TheCamera_m_matrix_up_z;
    D_006F3BE0.pad = *(s32*)&D_006F44EC;

    CVector v1, v2;
    if (*(f32*)(frame + 0x38) <= 0.0f) {
        v1.x = pts[1].x; v1.y = pts[1].y; v1.z = pts[1].z;
        v2.x = pts[2].x; v2.y = pts[2].y; v2.z = pts[2].z;
    } else {
        v1.x = pts[4].x; v1.y = pts[4].y; v1.z = pts[4].z;
        v2.x = pts[3].x; v2.y = pts[3].y; v2.z = pts[3].z;
    }
    v2.x *= 300.0f;
    f32 invFar = 1.0f / farClip;
    v2.y *= 300.0f;
    v2.z *= 300.0f;
    CVectorPad p1, p2, p3, p4, p5, p6;
    p2.x = invFar * v2.x;
    p2.y = invFar * v2.y;
    p2.z = invFar * v2.z;
    p1.x = invFar * v1.x * 300.0f;
    p1.y = invFar * v1.y * 300.0f;
    p1.z = invFar * v1.z * 300.0f;
    p3.x = p1.x * 0.2f;
    p3.y = p1.y * 0.2f;
    p3.z = p1.z;
    p4.x = p2.x * 0.2f;
    p4.y = p2.y * 0.2f;
    p4.z = p2.z;
    p6.x = p2.x;
    p6.y = p2.y;
    p6.z = p2.z;

    TransformPoints4f(pts, pts, 9, frame + 0x10);
    D_004CD5AC = 0;

    s16 mode = *(s16*)(TheCamera_Cams + (u32)TheCamera_ActiveCam * 0x270);
    if (mode == 1 || mode == 0x25) {
        f32 rect[4];
        CRect_Ctor(rect);
        for (s32 i = 1; i <= 4; i++) {
            FUN_0035e590(-100.0f, &pts[i], &pts[0]);
            if (pts[i].x < rect[0]) rect[0] = pts[i].x;
            if (pts[i].x > rect[2]) rect[2] = pts[i].x;
            if (pts[i].y < rect[1]) rect[1] = pts[i].y;
            if (pts[i].y > rect[3]) rect[3] = pts[i].y;
        }
        s32 x1 = (s32)(rect[0] * 0.0125f + 30.0f);
        s32 x2 = (s32)(rect[2] * 0.0125f + 30.0f);
        s32 y1 = (s32)(rect[1] * 0.0125f + 25.0f);
        s32 y2 = (s32)(rect[3] * 0.0125f + 25.0f);
        if (x1 > 0x31) x1 = 0x31;
        if (x2 > 0x31) x2 = 0x31;
        if (y1 > 0x31) y1 = 0x31;
        if (y2 > 0x31) y2 = 0x31;
        if (x1 < 0) x1 = 0;
        if (x2 < 0) x2 = 0;
        if (y1 < 0) y1 = 0;
        if (y2 < 0) y2 = 0;
        for (s32 x = x1; x <= x2; x++) {
            for (s32 y = y1; y <= y2; y++) {
                FUN_0035fae8(CWorld_GetSector(x, y));
            }
        }
    } else {
        CEntity* player = FindPlayerTrain();
        RwV2d tri[3];
        void (*scanFn)(CSector*);
        f32 ax, ay, bx, by;
        if (player == NULL || player->m_matrix.pos.z >= 0.0f) {
            if (farClip > 300.0f) {
                tri[0].x = pts[0].x * 0.0125f + 30.0f;
                tri[0].y = pts[0].y * 0.0125f + 25.0f;
                tri[1].x = p3.x * 0.0125f + 30.0f;
                tri[1].y = p3.y * 0.0125f + 25.0f;
                tri[2].x = p4.x * 0.0125f + 30.0f;
                tri[2].y = p4.y * 0.0125f + 25.0f;
                FUN_0035dea8(tri, 3, FUN_0035fed0);
                tri[0].x = pts[0].x * 0.0125f + 30.0f;
                tri[0].y = pts[0].y * 0.0125f + 25.0f;
                tri[1].x = p1.x * 0.0125f + 30.0f;
                tri[1].y = p1.y * 0.0125f + 25.0f;
                tri[2].x = p2.x * 0.0125f + 30.0f;
                tri[2].y = p2.y * 0.0125f + 25.0f;
                FUN_0035dea8(tri, 3, FUN_0035fae8);
                return;
            }
            scanFn = FUN_0035fae8;
            ax = pts[1].x; ay = pts[1].y;
            bx = pts[2].x; by = pts[2].y;
        } else {
            scanFn = FUN_003602f8;
            ax = p1.x; ay = p1.y;
            bx = p2.x; by = p2.y;
        }
        tri[0].x = pts[0].x * 0.0125f + 30.0f;
        tri[0].y = pts[0].y * 0.0125f + 25.0f;
        tri[1].x = ax * 0.0125f + 30.0f;
        tri[1].y = ay * 0.0125f + 25.0f;
        tri[2].x = bx * 0.0125f + 30.0f;
        tri[2].y = by * 0.0125f + 25.0f;
        FUN_0035dea8(tri, 3, scanFn);
    }
}

} // extern "C"

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", func_0035EFD0);

extern "C" {

s32 FUN_0035efd8(CEntity* ent) {
    CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
    if (ent->m_nModelIndex == 0x1D1E || ent->m_nModelIndex == 0x18F5) {
        *(f32*)((u8*)mi + 0x2C) = 300.0f;
    }
    u32 type = ent->m_nFlags1_3;
    if (type == 5) {
        if (CEntity_IsVisible(ent) == 0) {
            return 2;
        }
        return 1;
    }
    if (mi->m_type == 1 && (type == 6 || type == 4)) {
        u16 flags = 0;
        if (type == 4 && (*(u64*)((u8*)ent + 0x48) & 0x2000000ULL) != 0) {
            CBaseModelInfo* mi2 = GetModelInfoById(ent->m_nModelIndex);
            flags = *(u16*)((u8*)mi2 + 0x3A) & 3;
        }
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        s32 res = WorldSectors_ReturnZero(pWorldLevel, ent->m_nModelIndex, flags);
        if (res != 0) {
            if (((*(s64*)((u8*)ent + 0x48) << 13) >> 32 & 1) == 0) {
                return 0;
            }
            if (CEntity_GetIsOnScreen(ent) == 0) {
                return 2;
            }
            if (pWorldLevel == NULL) {
                CWorldLevel_Alloc();
            }
            WorldSectors_AddOverlayEntry(pWorldLevel, res, ent);
            return 1;
        }
    }

    bool bCanRender = true;
    if (mi->m_type == 3) {
        s32 otherId = *(s32*)((u8*)mi + 0x48);
        if (GetIsTimeInRange(*(u8*)((u8*)mi + 0x40), *(u8*)((u8*)mi + 0x44)) == 0) {
            if (otherId == -1) {
                (*(void (**)(CEntity*))((u8*)ent->m_vtable + 0x28))(ent);
                return 0;
            }
            CBaseModelInfo* otherMi = (otherId < ms_numModelInfos) ? ms_modelInfoPtrs[otherId] : NULL;
            bCanRender = false;
            if ((*(s32 (**)(CBaseModelInfo*))((u8*)otherMi->vtable + 0x1C))(otherMi) != 0) {
                (*(void (**)(CEntity*))((u8*)ent->m_vtable + 0x28))(ent);
                return 0;
            }
        } else if (otherId != -1) {
            CBaseModelInfo* otherMi = (otherId < ms_numModelInfos) ? ms_modelInfoPtrs[otherId] : NULL;
            if ((*(s32 (**)(CBaseModelInfo*))((u8*)otherMi->vtable + 0x1C))(otherMi) != 0) {
                *((u8*)mi + 0x39) = 0xFF;
            }
        }
    } else if (mi->m_type == 1 || mi->m_type == 4) {
        if ((*(u64*)((u8*)ent + 0x48) & 0x100000000000ULL) != 0) {
            if (ent->m_pRwObject == NULL) {
                return 0;
            }
            if (!ent->m_bUsesCollision) {
                return 0;
            }
            if (CEntity_GetIsOnScreen(ent) == 0 || CEntity_IsEntityOccluded(ent) != 0) {
                return 2;
            }
            if ((*(u64*)((u8*)ent + 0x48) & 0x1000000000ULL) == 0) {
                return 1;
            }
            f32 dx = ent->m_matrix.pos.x - CRenderer::ms_vecCameraPosition.x;
            f32 dy = ent->m_matrix.pos.y - CRenderer::ms_vecCameraPosition.y;
            f32 dz = ent->m_matrix.pos.z - CRenderer::ms_vecCameraPosition.z;
            f32 dist = SqrtF(dx * dx + dy * dy + dz * dz);
            WaterLevel_IsEntityInRenderList(dist, ent);
            *(u64*)((u8*)ent + 0x48) &= ~0x8000000000ULL;
            return 0;
        }
    } else {
        if (ent != FindPlayerPed() ||
            *(s16*)(TheCamera_Cams + (u32)TheCamera_ActiveCam * 0x270) != 0x10 ||
            D_004E4914[PlayerInFocus * 100] != 0) {
            if (ent->m_pRwObject == NULL) {
                return 0;
            }
            if (!ent->m_bUsesCollision) {
                return 0;
            }
            if (CEntity_GetIsOnScreen(ent) == 0 || CEntity_IsEntityOccluded(ent) != 0) {
                return 2;
            }
            if ((*(u64*)((u8*)ent + 0x48) & 0x1000000000ULL) == 0) {
                return 1;
            }
            f32 dx = ent->m_matrix.pos.x - CRenderer::ms_vecCameraPosition.x;
            f32 dy = ent->m_matrix.pos.y - CRenderer::ms_vecCameraPosition.y;
            f32 dz = ent->m_matrix.pos.z - CRenderer::ms_vecCameraPosition.z;
            f32 dist = SqrtF(dx * dx + dy * dy + dz * dz);
            WaterLevel_IsEntityInRenderList(dist, ent);
            *(u64*)((u8*)ent + 0x48) &= ~0x8000000000ULL;
            return 0;
        }
        s32 dir = *(s32*)(D_006F45B4 + (u32)TheCamera_ActiveCam * 0x270);
        CEntity* ped = FindPlayerPed();
        if (*(s32*)((u8*)ped + 0x354) == 6 && (*(u64*)((u8*)FindPlayerPed() + 0x588) & 0x1000000000ULL) != 0) {
            if (ent->m_pRwObject == NULL) {
                return 0;
            }
            if (!ent->m_bUsesCollision) {
                return 0;
            }
            if (CEntity_GetIsOnScreen(ent) == 0 || CEntity_IsEntityOccluded(ent) != 0) {
                return 2;
            }
            if ((*(u64*)((u8*)ent + 0x48) & 0x1000000000ULL) == 0) {
                return 1;
            }
            f32 dx = ent->m_matrix.pos.x - CRenderer::ms_vecCameraPosition.x;
            f32 dy = ent->m_matrix.pos.y - CRenderer::ms_vecCameraPosition.y;
            f32 dz = ent->m_matrix.pos.z - CRenderer::ms_vecCameraPosition.z;
            f32 dist = SqrtF(dx * dx + dy * dy + dz * dz);
            WaterLevel_IsEntityInRenderList(dist, ent);
            *(u64*)((u8*)ent + 0x48) &= ~0x8000000000ULL;
            return 0;
        }
        s16 id = ent->m_nModelIndex;
        if (dir == 3 || id == 0xF6 || id == 0xED || id == -0x3C6 || D_006F4CA4 != 0 ||
            (dir == 0 && (*(u32*)(*(u8**)((u8*)ent + 0x160) + 0xD0) & 0x40000000) != 0)) {
            *(u64*)((u8*)ent + 0x48) |= 0x2000000000ULL;
            return 2;
        }
        if (dir == 0 && *(s32*)((u8*)ent + 0x354) == 1 &&
            id != 0xD6 && id != 0xFA && id != 0xDB && id != 0x116) {
            if (ent->m_pRwObject == NULL) {
                return 0;
            }
            if (!ent->m_bUsesCollision) {
                return 0;
            }
            if (CEntity_GetIsOnScreen(ent) == 0 || CEntity_IsEntityOccluded(ent) != 0) {
                return 2;
            }
            if ((*(u64*)((u8*)ent + 0x48) & 0x1000000000ULL) == 0) {
                return 1;
            }
            f32 dx = ent->m_matrix.pos.x - CRenderer::ms_vecCameraPosition.x;
            f32 dy = ent->m_matrix.pos.y - CRenderer::ms_vecCameraPosition.y;
            f32 dz = ent->m_matrix.pos.z - CRenderer::ms_vecCameraPosition.z;
            f32 dist = SqrtF(dx * dx + dy * dy + dz * dz);
            WaterLevel_IsEntityInRenderList(dist, ent);
            *(u64*)((u8*)ent + 0x48) &= ~0x8000000000ULL;
            return 0;
        }
        *(u64*)((u8*)ent + 0x48) &= ~0x2000000000ULL;
        D_004CD5A8 = ent;
        return 2;
    }

    f32 dx = ent->m_matrix.pos.x - CRenderer::ms_vecCameraPosition.x;
    f32 dy = ent->m_matrix.pos.y - CRenderer::ms_vecCameraPosition.y;
    f32 dz = ent->m_matrix.pos.z - CRenderer::ms_vecCameraPosition.z;
    f32 dist = SqrtF(dx * dx + dy * dy + dz * dz);
    if (dist > 330.0f && dist < FUN_003a5380(mi)) {
        dist = FUN_003a5380(mi);
    }
    if (ent->m_nFlags1_3 == 4 && (*(u64*)((u8*)ent + 0x48) & 0x2000000ULL) != 0) {
        *(u16*)((u8*)mi + 0x3A) |= 8;
    }
    u8* obj = (u8*)FUN_003a52f8(dist, mi);
    if (obj != NULL) {
        *(u16*)((u8*)mi + 0x3A) &= ~8;
        if (ent->m_pRwObject == NULL) {
            (*(void (**)(CEntity*))((u8*)ent->m_vtable + 0x24))(ent);
        }
        RwObject* rw = ent->m_pRwObject;
        if (*(void**)(obj + 0x14) != rw->parent) {
            FUN_0039e160(rw, *(void**)(obj + 0x14), 4);
        }
        u8 alpha = *((u8*)mi + 0x39);
        *((u8*)mi + 0x39) = (alpha > 0xEE) ? 0xFF : (alpha + 0x10);
        if (ent->m_pRwObject == NULL) {
            return 0;
        }
        if (!ent->m_bUsesCollision) {
            return 0;
        }
        if (CEntity_GetIsOnScreen(ent) == 0 || CEntity_IsEntityOccluded(ent) != 0) {
            *((u8*)mi + 0x39) = 0xFF;
            return 2;
        }
        if (*((u8*)mi + 0x39) != 0xFF) {
            WaterLevel_IsEntityInRenderList(dist, ent);
            *(u64*)((u8*)ent + 0x48) |= 0x8000000000ULL;
            return 0;
        }
        if ((*(u16*)((u8*)mi + 0x3A) & 0x40) == 0 && (*(u64*)((u8*)ent + 0x48) & 0x1000000000ULL) == 0) {
            return 1;
        }
        WaterLevel_IsEntityInRenderList(dist, ent);
        *(u64*)((u8*)ent + 0x48) &= ~0x8000000000ULL;
        return 0;
    }

    if ((*(u16*)((u8*)mi + 0x3A) & 0x20) == 0) {
        u8* lodObj = (u8*)FUN_003a53e0(dist - 20.0f, mi);
        *(u16*)((u8*)mi + 0x3A) &= ~8;
        if (lodObj != NULL) {
            if (ent->m_pRwObject == NULL) {
                (*(void (**)(CEntity*))((u8*)ent->m_vtable + 0x24))(ent);
            }
            RwObject* rw = ent->m_pRwObject;
            if (*(void**)(lodObj + 0x14) != rw->parent) {
                FUN_0039e160(rw, *(void**)(lodObj + 0x14), 4);
            }
            u8 alpha = *((u8*)mi + 0x39);
            *((u8*)mi + 0x39) = (alpha > 0xEE) ? 0xFF : (alpha + 0x10);
            if (ent->m_pRwObject == NULL) {
                return 0;
            }
            if (!ent->m_bUsesCollision) {
                return 0;
            }
            if (CEntity_GetIsOnScreen(ent) == 0 || CEntity_IsEntityOccluded(ent) != 0) {
                *((u8*)mi + 0x39) = 0xFF;
            } else {
                WaterLevel_IsEntityInRenderList(dist, ent);
                *(u64*)((u8*)ent + 0x48) |= 0x8000000000ULL;
            }
            return 2;
        }
        if (FUN_003a5380(mi) <= dist - 50.0f) {
            return 0;
        }
    } else {
        *(u16*)((u8*)mi + 0x3A) &= ~8;
        if (FUN_003a5380(mi) <= dist - 30.0f) {
            return 0;
        }
    }
    return bCanRender ? 3 : 0;
}

static inline bool IsType6Entity(CEntity* ent) {
    return ent->m_nFlags1_3 == 6;
}

s32 FUN_0035f910(CEntity* ent, CVector* camPos) {
    CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
    if (mi->m_type == 1 && (IsType6Entity(ent) || IsObjectEntity(ent))) {
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        if (WorldSectors_ReturnZero(pWorldLevel, ent->m_nModelIndex, 0) != 0) {
            return 0;
        }
    }
    if (mi->m_type == 3 && GetIsTimeInRange(*(u8*)((u8*)mi + 0x40), *(u8*)((u8*)mi + 0x44)) == 0) {
        return 0;
    }
    CVectorPad* pos = &ent->m_matrix.pos;
    CVectorPad diff;
    diff.x = pos->x - camPos->x;
    diff.y = pos->y - camPos->y;
    diff.z = pos->z - camPos->z;
    diff.pad = pos->pad;
    f32 dist = SqrtF(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    if ((*(u16*)((u8*)mi + 0x3A) & 0x20) != 0) {
        if (FUN_003a5380(mi) > dist - 30.0f) {
            return 1;
        }
    } else {
        if (FUN_003a5380(mi) > dist - 50.0f) {
            return 1;
        }
    }
    return 0;
}

void FUN_0035fae8(CSector* sector) {
    CPtrNodeDoubleLink** lists = (CPtrNodeDoubleLink**)((u8*)sector + 8);
    s32 i = 0xB;
    do {
        CPtrNodeDoubleLink* node = *lists;
        lists++;
        while (node != NULL) {
            CEntity* ent = (CEntity*)node->pItem;
            node = node->pPrev;
            if ((u16)ent->m_n54 != ms_nCurrentScanCode) {
                ent->m_n54 = ms_nCurrentScanCode;
                *(u64*)((u8*)ent + 0x48) &= ~0x40000000000ULL;
                s32 vis = FUN_0035efd8(ent);
                if (ent->m_bFlag50) {
                    *(u64*)((u8*)ent + 0x48) = (*(u64*)((u8*)ent + 0x48) & ~0x4000000000000ULL) | 0x80000ULL;
                }
                if (vis == 1) {
                    u32 type = ent->m_nFlags1_3;
                    if (type == 2 || ent->m_bFlag48 || type == 3 || ent->m_bFlag49) {
                        D_00744AC0[D_004CD59C++] = ent;
                    } else {
                        bool bAlpha = false;
                        if (type == 5) {
                            if (gpEmpireMgr == NULL) {
                                CEmpireMgr_Alloc();
                            }
                            if ((s64)ent->m_nModelIndex != (s64)*(s32*)((u8*)gpEmpireMgr + 0x11C)) {
                                bAlpha = true;
                            }
                        }
                        if (!bAlpha && type == 4 && ((*(s64*)((u8*)ent + 0x1E0) << 4) >> 32 & 1) != 0) {
                            bAlpha = true;
                        }
                        if (bAlpha) {
                            D_00746C80[D_004CD5A0++] = ent;
                        } else {
                            D_00742B80[D_004CD598++] = ent;
                        }
                    }
                } else if (vis == 0) {
                    CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
                    bool bInvis = false;
                    if (mi->m_type == 1 || mi->m_type == 3) {
                        u16 flags = *(u16*)((u8*)mi + 0x3A);
                        if ((flags & 0x2000) != 0 || (flags & 0x4000) != 0) {
                            bInvis = true;
                        }
                    }
                    if (bInvis) {
                        *(u64*)((u8*)ent + 0x48) |= 0x40000000000ULL;
                        f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
                        f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
                        if (dx > -30.0f && dx < 30.0f && dy > -30.0f && dy < 30.0f && D_004CD5A4 < 0x95) {
                            D_00746A00[D_004CD5A4++] = ent;
                        }
                    }
                } else if (vis == 2) {
                    *(u64*)((u8*)ent + 0x48) |= 0x40000000000ULL;
                    f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
                    f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
                    if (dx > -30.0f && dx < 30.0f && dy > -30.0f && dy < 30.0f && D_004CD5A4 < 0x95) {
                        D_00746A00[D_004CD5A4++] = ent;
                    }
                } else if (vis == 3 && CStreaming_Call3c6778() == 0 && D_004CD5AC == 0) {
                    CStreaming_RequestModelDefault(ent->m_nModelIndex, D_004B8900);
                }
            }
        }
        i--;
    } while (i != -1);
}

void FUN_0035fed0(CSector* sector) {
    CPtrNodeDoubleLink** lists = (CPtrNodeDoubleLink**)((u8*)sector + 8);
    s32 i = 0xB;
    do {
        CPtrNodeDoubleLink* node = *lists;
        lists++;
        while (node != NULL) {
            CEntity* ent = (CEntity*)node->pItem;
            node = node->pPrev;
            if ((u16)ent->m_n54 != ms_nCurrentScanCode) {
                ent->m_n54 = ms_nCurrentScanCode;
                *(u64*)((u8*)ent + 0x48) &= ~0x40000000000ULL;
                s32 vis = FUN_0035efd8(ent);
                if (ent->m_bFlag50) {
                    *(u64*)((u8*)ent + 0x48) = (*(u64*)((u8*)ent + 0x48) & ~0x4000000000000ULL) | 0x80000ULL;
                }
                if (vis == 1) {
                    u32 type = ent->m_nFlags1_3;
                    if (type == 2 || ent->m_bFlag48 || type == 3 || ent->m_bFlag49) {
                        D_00744AC0[D_004CD59C++] = ent;
                    } else {
                        bool bAlpha = false;
                        if (type == 5) {
                            if (gpEmpireMgr == NULL) {
                                CEmpireMgr_Alloc();
                            }
                            if ((s64)ent->m_nModelIndex != (s64)*(s32*)((u8*)gpEmpireMgr + 0x11C)) {
                                bAlpha = true;
                            }
                        }
                        if (!bAlpha && type == 4 && ((*(s64*)((u8*)ent + 0x1E0) << 4) >> 32 & 1) != 0) {
                            bAlpha = true;
                        }
                        if (bAlpha) {
                            D_00746C80[D_004CD5A0++] = ent;
                        } else {
                            D_00742B80[D_004CD598++] = ent;
                        }
                    }
                } else if (vis == 0) {
                    CBaseModelInfo* mi = GetModelInfoById(ent->m_nModelIndex);
                    bool bInvis = false;
                    if (mi->m_type == 1 || mi->m_type == 3) {
                        u16 flags = *(u16*)((u8*)mi + 0x3A);
                        if ((flags & 0x2000) != 0 || (flags & 0x4000) != 0) {
                            bInvis = true;
                        }
                    }
                    if (bInvis) {
                        *(u64*)((u8*)ent + 0x48) |= 0x40000000000ULL;
                        f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
                        f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
                        if (dx > -30.0f && dx < 30.0f && dy > -30.0f && dy < 30.0f && D_004CD5A4 < 0x95) {
                            D_00746A00[D_004CD5A4++] = ent;
                        }
                    }
                } else if (vis == 2) {
                    *(u64*)((u8*)ent + 0x48) |= 0x40000000000ULL;
                    f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
                    f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
                    if (dx > -30.0f && dx < 30.0f && dy > -30.0f && dy < 30.0f && D_004CD5A4 < 0x95) {
                        D_00746A00[D_004CD5A4++] = ent;
                    }
                } else if (vis == 3 && CStreaming_Call3c6778() == 0) {
                    s32 flags = 0;
                    if (ent->m_nFlags1_3 == 4 && CStreaming_HasModelLoaded(ent->m_nModelIndex, 0) == 0) {
                        flags = 0x20;
                    }
                    CStreaming_RequestModel(ent->m_nModelIndex, flags, D_004B8900);
                    if (CStreaming_HasModelLoaded(ent->m_nModelIndex, 0) == 0) {
                        D_004CD5AC = 1;
                    }
                }
            }
        }
        i--;
    } while (i != -1);
}

void FUN_003602f8(CSector* sector) {
    CPtrNodeDoubleLink** lists = (CPtrNodeDoubleLink**)((u8*)sector + 8);
    s32 i = 0xB;
    do {
        CPtrNodeDoubleLink* node = *lists;
        lists++;
        while (node != NULL) {
            CEntity* ent = (CEntity*)node->pItem;
            node = node->pPrev;
            if ((u16)ent->m_n54 != ms_nCurrentScanCode) {
                ent->m_n54 = ms_nCurrentScanCode;
                u32 type = ent->m_nFlags1_3;
                if (ent->m_bFlag35 || type == 2 || type == 3 || ent->m_bFlag49) {
                    s32 vis = FUN_0035efd8(ent);
                    if (vis == 1) {
                        if (type == 2 || ent->m_bFlag48 || type == 3 || ent->m_bFlag49) {
                            D_00744AC0[D_004CD59C++] = ent;
                        } else {
                            bool bAlpha = false;
                            if (type == 5) {
                                if (gpEmpireMgr == NULL) {
                                    CEmpireMgr_Alloc();
                                }
                                if ((s64)ent->m_nModelIndex != (s64)*(s32*)((u8*)gpEmpireMgr + 0x11C)) {
                                    bAlpha = true;
                                }
                            }
                            if (!bAlpha && type == 4 && ((*(s64*)((u8*)ent + 0x1E0) << 4) >> 32 & 1) != 0) {
                                bAlpha = true;
                            }
                            if (bAlpha) {
                                D_00746C80[D_004CD5A0++] = ent;
                            } else {
                                D_00742B80[D_004CD598++] = ent;
                            }
                        }
                    } else if (vis == 2) {
                        f32 dx = CRenderer::ms_vecCameraPosition.x - ent->m_matrix.pos.x;
                        f32 dy = CRenderer::ms_vecCameraPosition.y - ent->m_matrix.pos.y;
                        if (dx > -65.0f && dx < 65.0f && dy > -65.0f && dy < 65.0f && D_004CD5A4 < 0x95) {
                            D_00746A00[D_004CD5A4++] = ent;
                        }
                    }
                }
            }
        }
        i--;
    } while (i != -1);
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035dea8);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035e590);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035e620);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", func_0035EFD0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035efd8);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035f910);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035fae8);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_0035fed0);
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_003602f8);
extern "C" {
#endif

s32 FUN_0035f910(CEntity* ent, CVector* camPos);

void FUN_00360600(CSector* sector) {
    CPtrNodeDoubleLink** lists = (CPtrNodeDoubleLink**)((u8*)sector + 8);
    s32 i = 0xB;
    do {
        CPtrNodeDoubleLink* node = *lists;
        lists++;
        while (node != NULL) {
            CEntity* ent = (CEntity*)node->pItem;
            node = node->pPrev;
            if ((u16)ent->m_n54 != ms_nCurrentScanCode) {
                ent->m_n54 = ms_nCurrentScanCode;
                if (FUN_0035f910(ent, (CVector*)&CRenderer::ms_vecCameraPosition) != 0) {
                    CStreaming_RequestModelDefault(ent->m_nModelIndex, D_004B8900);
                }
            }
        }
        i--;
    } while (i != -1);
}

#ifdef NON_MATCHING
void FUN_003606c8(void) {
    f32* viewWin = FUN_0018f4c0(D_006F4CC4);
    f32 farClip = RwCameraGetFarClipPlane(D_006F4CC4);
    CVector pts[9];
    ZeroMemory(&pts[1], 0, 0x6C);
    pts[1].x = -viewWin[0] * farClip;
    pts[1].y = viewWin[1] * farClip;
    pts[1].z = farClip;
    pts[2].x = viewWin[0] * farClip;
    pts[2].y = viewWin[1] * farClip;
    pts[2].z = farClip;
    pts[3].x = viewWin[0] * farClip;
    pts[3].y = -viewWin[1] * farClip;
    pts[3].z = farClip;
    pts[4].x = -viewWin[0] * farClip;
    pts[4].y = -viewWin[1] * farClip;
    pts[4].z = farClip;

    CVector tpts[5];
    tpts[0].x = 0.0f;
    tpts[0].y = 0.0f;
    tpts[0].z = 0.0f;
    for (s32 i = 1; i <= 4; i++) {
        tpts[i] = pts[i];
    }

    u8* frame = RwCameraGetFrame(D_006F4CC4);
    s16 scanCode = ms_nCurrentScanCode + 1;
    if (ms_nCurrentScanCode == (u16)-1) {
        CWorld_ClearScanCodes();
        scanCode = 1;
    }
    ms_nCurrentScanCode = scanCode;
    CRenderer::ms_vecCameraPosition = TheCamera_m_matrix_pos_x;

    CVector v1, v2;
    if (*(f32*)(frame + 0x38) <= 0.0f) {
        v1 = tpts[1];
        v2 = tpts[2];
    } else {
        v1 = tpts[4];
        v2 = tpts[3];
    }
    f32 invFar = 1.0f / farClip;
    v1.x = invFar * v1.x * 300.0f;
    v1.y = invFar * v1.y * 300.0f;
    v1.z = invFar * v1.z * 300.0f;
    v2.x = invFar * v2.x * 300.0f;
    v2.y = invFar * v2.y * 300.0f;
    v2.z = invFar * v2.z * 300.0f;

    tpts[0].x = 0.0f;
    CVectorPad xpts[9];
    xpts[0].x = 0.0f; xpts[0].y = 0.0f; xpts[0].z = 0.0f;
    for (s32 i = 1; i <= 4; i++) {
        xpts[i].x = tpts[i].x;
        xpts[i].y = tpts[i].y;
        xpts[i].z = tpts[i].z;
    }
    xpts[5].x = v1.x; xpts[5].y = v1.y; xpts[5].z = v1.z;
    xpts[6].x = v2.x; xpts[6].y = v2.y; xpts[6].z = v2.z;
    xpts[7].x = v1.x; xpts[7].y = v1.y; xpts[7].z = v1.z;
    xpts[8].x = v2.x; xpts[8].y = v2.y; xpts[8].z = v2.z;

    RwV3dTransformPoints(xpts, xpts, 9, frame + 0x10);

    s16 mode = *(s16*)(TheCamera_Cams + (u32)TheCamera_ActiveCam * 0x270);
    if (mode == 1 || mode == 0x25) {
        f32 rect[4];
        CRect_Ctor(rect);
        for (s32 i = 1; i <= 4; i++) {
            FUN_0035e590(-100.0f, &xpts[i], &xpts[0]);
            if (xpts[i].x < rect[0]) rect[0] = xpts[i].x;
            if (xpts[i].x > rect[2]) rect[2] = xpts[i].x;
            if (xpts[i].y < rect[1]) rect[1] = xpts[i].y;
            if (xpts[i].y > rect[3]) rect[3] = xpts[i].y;
        }
        s32 x1 = (s32)(rect[0] * 0.0125f + 30.0f);
        s32 x2 = (s32)(rect[2] * 0.0125f + 30.0f);
        s32 y1 = (s32)(rect[1] * 0.0125f + 25.0f);
        s32 y2 = (s32)(rect[3] * 0.0125f + 25.0f);
        if (x1 > 0x31) x1 = 0x31;
        if (x2 > 0x31) x2 = 0x31;
        if (y1 > 0x31) y1 = 0x31;
        if (y2 > 0x31) y2 = 0x31;
        if (x1 < 0) x1 = 0;
        if (x2 < 0) x2 = 0;
        if (y1 < 0) y1 = 0;
        if (y2 < 0) y2 = 0;
        for (s32 x = x1; x <= x2; x++) {
            for (s32 y = y1; y <= y2; y++) {
                FUN_00360600(CWorld_GetSector(x, y));
            }
        }
    } else {
        RwV2d tri[3];
        tri[0].x = xpts[0].x * 0.0125f + 30.0f;
        tri[0].y = xpts[0].y * 0.0125f + 25.0f;
        tri[1].x = xpts[5].x * 0.0125f + 30.0f;
        tri[1].y = xpts[5].y * 0.0125f + 25.0f;
        tri[2].x = xpts[6].x * 0.0125f + 30.0f;
        tri[2].y = xpts[6].y * 0.0125f + 25.0f;
        FUN_0035dea8(tri, 3, FUN_00360600);
    }
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/renderer", FUN_003606c8);
extern "C" {
#endif

void FUN_00360e58(s32 bInit, s32 priority) {
    if (priority == 0xFFFF && bInit != 0) {
        D_006F3C50 = 0;
    }
}

void FUN_00360e78(void) {
    FUN_00360e58(1, 0xFFFF);
}

} // extern "C"
