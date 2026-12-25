#include "CEntity.h"
#include "CObject.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CCamera.h"
#include "CTimeCycle.h"
#include "CCoronas.h"
#include "CPointLights.h"
#include "CPtrList.h"
#include "CRect.h"

struct CEntityModelIndices {
    u8 pad00[0x02];                 // 0x00..0x01
    u16 m_nLightEffectModels[8];    // 0x02..0x11
    u8 pad12[0x04];                 // 0x12..0x15
    u16 m_nSpecialModels[4];        // 0x16..0x1D
    u8 pad1E[0x30];                 // 0x1E..0x4D
    u16 m_nCollectable1;            // 0x4E
    u16 m_nMoney;                   // 0x50
    u16 m_nMineModel0;              // 0x52
    u8 pad54[0x2E];                 // 0x54..0x81
    u16 m_nMineModel1;              // 0x82
    u16 m_nMineModel2;              // 0x84
    u8 pad86[0x4C];                 // 0x86..0xD1
    u16 m_nSpecialModels2[8];       // 0xD2..0xE1
    u8 padE2[0x12];                 // 0xE2..0xF3
    u16 m_nBeachball;               // 0xF4
    u8 padF6[0x3A];                 // 0xF6..0x12F
    u16 m_nGrenadeLikeModel;        // 0x130
};

extern "C" {
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    void RwFrameUpdateObjects(u8* frame) __asm__("FUN_001b4688");
    int IsClumpSkinned(RwObject* obj) __asm__("FUN_0019b320");
    void* GetAnimHierarchyFromSkinClump(RwObject* obj) __asm__("FUN_0019b478");
    void FUN_0024e8d0(void* p);
    int CEntity_GetIsOnScreen(CEntity* e) __asm__("FUN_003c4318");
    int FUN_003c34d0(CEntity* e);
    extern u8* gGameState __asm__("D_0048F820");
    extern void* gpShadowExplosionTex __asm__("D_0048917C");
    extern void* gpShadowPedTex __asm__("D_0048916C");
    extern void* gpCoronaTexture[] __asm__("D_00487758");
    void UpdateRwFrame(CEntity* e) __asm__("FUN_003c3208");
    void CRect_Ctor(CRect* r) __asm__("FUN_002bf1a8");
    void RwV3dTransformPoints(CVectorPad* out, const CVectorPad* in, s32 count, const CMatrix* mat) __asm__("FUN_00175280");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void FUN_0027e430(CEntity* e);
    void FUN_003c4b30(CEntity* e);
    void CPickups_DoCollectableEffects(CEntity* e) __asm__("FUN_001e0b38");
    void CPickups_DoMoneyEffects(CEntity* e) __asm__("FUN_001e0e08");
    void CPickups_DoPickUpEffects(CEntity* e) __asm__("FUN_001df618");
    void FUN_003c4f58(CEntity* e);
    void DisplayActualLight(CEntity* e) __asm__("FUN_00313480");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    void FUN_0038a000(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist, f32 scale, f32 drawDist,
                      u8 type, void* texture, CVectorPad* pos, s16 intensity, u8 red, u8 green, u8 blue,
                      u64 drawOnWater, s32 drawOnBuildings, u8 pad37);
    void FUN_00169e48(u32 id, u8 r, u8 g, u8 b, u8 a, CVectorPad* p1, CVectorPad* p2);
    void AtomicDefaultRenderCallBack(void) __asm__("FUN_0039ec18");
    void FUN_002c0270(void);
}

static inline float Sqrt2(float x) {
    float res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline u64 EntFlags(CEntity* e) {
    return e->m_nFlags;
}

static inline CColModel* GetEntityColModel(CEntity* e) {
    CBaseModelInfo* mi = CModelInfo::ms_modelInfoPtrs[e->m_nModelIndex];
    return mi != NULL ? mi->GetColModel() : NULL;
}

static inline f32 GetEntityBoundRadius(CEntity* e) {
    return GetEntityColModel(e)->m_boundSphere.m_fRadius;
}

// CEntity::GetBoundCentre (inline helper; returns centre in world space)
static inline CVectorPad BoundCentreV(CEntity* e) {
    CColModel* col = GetEntityColModel(e);
    const CVector& center = col->m_boundSphere.m_vecCenter;
    const CMatrix& m = e->m_matrix;
    CVectorPad v;
    v.x = m.right.x * center.x + m.up.x * center.y + m.at.x * center.z + m.pos.x;
    v.y = m.right.y * center.x + m.up.y * center.y + m.at.y * center.z + m.pos.y;
    v.z = m.right.z * center.x + m.up.z * center.y + m.at.z * center.z + m.pos.z;
    v.pad = col->m_boundSphere.m_fRadius;
    return v;
}

static inline bool IsGlassModel(const CBaseModelInfo* mi) {
    if (mi == NULL) {
        return false;
    }
    if (mi->m_type != MITYPE_SIMPLE && mi->m_type != MITYPE_MLO) {
        return false;
    }
    return static_cast<const CSimpleModelInfo*>(mi)->IsGlass();
}

static inline void RectContainPoint(CRect& r, const CVectorPad& v) {
    if (v.x < r.left) r.left = v.x;
    if (r.right < v.x) r.right = v.x;
    if (v.y < r.bottom) r.bottom = v.y;
    if (r.top < v.y) r.top = v.y;
}

#ifdef NON_MATCHING
// CEntity::GetBoundRect
CRect CEntity::GetBoundRect() {
    CRect rect;
    CRect_Ctor(&rect);
    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(m_nModelIndex);
    CColModel* col = modelInfo != NULL ? modelInfo->GetColModel() : NULL;
    if (col != NULL) {
        CVectorPad v = col->m_boundBox.m_vecMin;
        RwV3dTransformPoints(&v, &v, 1, &m_matrix);
        RectContainPoint(rect, v);

        v = col->m_boundBox.m_vecMax;
        RwV3dTransformPoints(&v, &v, 1, &m_matrix);
        RectContainPoint(rect, v);

        v = col->m_boundBox.m_vecMin;
        v.x = col->m_boundBox.m_vecMax.x;
        RwV3dTransformPoints(&v, &v, 1, &m_matrix);
        RectContainPoint(rect, v);

        v = col->m_boundBox.m_vecMax;
        v.x = col->m_boundBox.m_vecMin.x;
        RwV3dTransformPoints(&v, &v, 1, &m_matrix);
        RectContainPoint(rect, v);
    }
    return rect;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c2ed0);
#endif

extern "C" {

// Logic-verified helper: CEntity::UpdateRwFrame
void FUN_003c3208(CEntity* self) {
    RwObject* obj = self->m_pRwObject;
    if (obj != NULL) {
        if (obj->type == 1) {
            RwFrameUpdateObjects(obj->parent);
        } else {
            RwFrameUpdateObjects(obj->parent);
        }
    }
}

// CEntity::UpdateRpHAnim
void FUN_003c3250(CEntity* self) {
    if (IsClumpSkinned(self->m_pRwObject)) {
        FUN_0024e8d0(GetAnimHierarchyFromSkinClump(self->m_pRwObject));
    }
}

} // extern "C"

static inline bool EntIsPedType(CEntity* e) {
    return (EntFlags(e) & 0xE) == 8;
}

static inline bool EntInSpecialTable(const CEntityModelIndices* ids, u32 id) {
    for (s32 i = 0; i < 4; i++) {
        if (id == ids->m_nSpecialModels[i]) {
            return true;
        }
    }
    for (s32 i = 0; i < 8; i++) {
        if (id == ids->m_nSpecialModels2[i]) {
            return true;
        }
    }
    return false;
}

#ifdef NON_MATCHING
// CEntity::HasPreRenderEffects
bool CEntity::HasPreRenderEffects() {
    CEntityModelIndices* ids = (CEntityModelIndices*)gpModelIndices;
    u32 model = (u32)(s32)m_nModelIndex;
    if (EntInSpecialTable(ids, model)) {
        return true;
    }
    if (model == ids->m_nCollectable1 || model == ids->m_nMoney ||
        model == ids->m_nMineModel0 || model == ids->m_nMineModel1 ||
        model == ids->m_nMineModel2 || model == 0x159 || model == 0x156 ||
        model == 0x158 || model == ids->m_nGrenadeLikeModel ||
        model == ids->m_nBeachball) {
        return true;
    }
    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(m_nModelIndex);
    if (IsGlassModel(modelInfo)) {
        return true;
    }
    if (!IsObject() || !static_cast<CObject*>(this)->m_bIsPickup) {
        for (s32 i = 0; i < 8; i++) {
            if (model == ids->m_nLightEffectModels[i]) {
                return true;
            }
        }
        return false;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3290);
#endif

// CEntity::IsSpecialModel-style check (building/entity model-id table lookup)
#ifdef NON_MATCHING
// CEntity::HasSpecialModelIndex
bool CEntity::HasSpecialModelIndex() {
    if (m_bFlag47 && m_nFlags1_3 == 1) {
        return true;
    }
    const CEntityModelIndices* ids = (CEntityModelIndices*)gpModelIndices;
    u32 model = m_nModelIndex;
    for (s32 i = 0; i < 4; i++) {
        if (model == ids->m_nSpecialModels[i]) {
            return true;
        }
    }
    for (s32 i = 0; i < 8; i++) {
        if (model == ids->m_nSpecialModels2[i]) {
            return true;
        }
    }
    return false;
}
#else
extern "C" {

int FUN_003c34d0(CEntity* self) {
    if ((EntFlags(self) & 0x80000000000EULL) == 0x800000000002ULL) {
        return 1;
    }
    u32 id = self->m_nModelIndex;
    u16* t = (u16*)gpModelIndices;
    if (id == t[0x16 / 2] || id == t[0x18 / 2] || id == t[0x1A / 2] || id == t[0x1C / 2] ||
        id == t[0xD2 / 2] || id == t[0xD4 / 2] || id == t[0xD6 / 2] || id == t[0xD8 / 2] ||
        id == t[0xDA / 2] || id == t[0xDC / 2] || id == t[0xDE / 2] || id == t[0xE0 / 2]) {
        return 1;
    }
    return 0;
}

} // extern "C"
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CEntity::PreRender
void CEntity::PreRender() {
    if (m_bFlag52) {
        return;
    }

    CBaseModelInfo* modelInfo = CModelInfo::GetModelInfo(m_nModelIndex);
    if (modelInfo != NULL && modelInfo->GetNum2dEffects() != 0) {
        FUN_0027e430(this);
    }

    if (!m_bFlag46) {
        return;
    }

    u32 type = m_nFlags1_3;
    CVectorPad v1, v2, pos;

    if (type != 4) {
        if (type < 5) {
            if (type != 1) {
                return;
            }
            if (!m_bFlag47) {
                return;
            }
            f32 dx = TheCamera.GetPosition().x - m_matrix.pos.x;
            f32 dy = TheCamera.GetPosition().y - m_matrix.pos.y;
            f32 dist = Sqrt2(dx * dx + dy * dy);
            if (dist < CObject::fDistToNearestTree) {
                CObject::fDistToNearestTree = dist;
            }
            FUN_003c4b30(this);
            return;
        }
        if (type != 6) {
            return;
        }
        goto traffic_lights;
    }

    {
        CEntityModelIndices* ids = (CEntityModelIndices*)gpModelIndices;
        s32 model = m_nModelIndex;
        if (model == ids->m_nCollectable1) {
            CPickups_DoCollectableEffects(this);
            goto update_matrix;
        }
        if (model == ids->m_nMoney) {
            CPickups_DoMoneyEffects(this);
            goto update_matrix;
        }
        if (model == ids->m_nMineModel0 || model == ids->m_nMineModel1 ||
            model == ids->m_nMineModel2) {
            if (!static_cast<CObject*>(this)->m_bIsPickup) {
                goto traffic_lights;
            }
            goto update_matrix;
        }
        if (model == 0x159) {
            pos = m_matrix.pos;
            u32 rnd = GetRandomNumber();
            f32 flicker = (f32)(s32)(rnd & 0xF) * 0.0625f;
            FUN_0038a000(8.0f, 0.0f, 0.0f, -8.0f, 20.0f, 1.0f, 0.0f, 2,
                         gpShadowExplosionTex, &pos, 0xFF,
                         (u8)((s32)(flicker * 200.0f) & 0xFF),
                         (u8)((s32)(flicker * 160.0f) & 0xFF),
                         (u8)((s32)(flicker * 120.0f) & 0xFF),
                         0, 0, 0);
            v1 = pos;
            v2 = CVectorPad(0.0f, 0.0f, 0.0f);
            CPointLights::AddLight(CPointLights::LIGHT_POINT, v1, v2, 8.0f,
                                   flicker, flicker * 0.8f, flicker * 0.6f,
                                   CPointLights::FOG_NONE, true);
            CCoronas::RegisterCorona(reinterpret_cast<u32>(this),
                (u8)((s32)(flicker * 255.0f) & 0xFF),
                (u8)((s32)(flicker * 220.0f) & 0xFF),
                (u8)((s32)(flicker * 190.0f) & 0xFF),
                0xFF, pos, flicker * 6.0f, 80.0f, gpCoronaTexture[0],
                CCoronas::FLARE_NONE, CCoronas::REFLECTION_ON,
                CCoronas::LOSCHECK_OFF, CCoronas::STREAK_OFF,
                0.0f, 0, 1.5f, NULL);
            goto traffic_lights;
        }
    }

    {
        CBaseModelInfo* mi = CModelInfo::GetModelInfo(m_nModelIndex);
        if (IsGlassModel(mi)) {
            FUN_003c4f58(this);
            goto traffic_lights;
        }
    }

    if (!static_cast<CObject*>(this)->m_bIsPickup) {
        s32 model = m_nModelIndex;
        CEntityModelIndices* ids = (CEntityModelIndices*)gpModelIndices;
        s32 ca;
        s32 cb;
        if (model == 0x156 || model == ids->m_nGrenadeLikeModel) {
            ca = 100;
            cb = 100;
        } else if (model == 0x158) {
            ca = 0;
            cb = 0;
        } else {
            if (model == ids->m_nBeachball) {
                f32 dx = TheCamera.GetPosition().x - m_matrix.pos.x;
                f32 dy = TheCamera.GetPosition().y - m_matrix.pos.y;
                f32 dz = TheCamera.GetPosition().z - m_matrix.pos.z;
                if (Sqrt2(dx * dx + dy * dy + dz * dz) < 50.0f) {
                    pos = m_matrix.pos;
                    s16 strength = gTimeCycle->m_nCurrentShadowStrength;
                    u8 c = (u8)strength;
                    FUN_0038a000(0.4f, 0.0f, 0.0f, 0.4f, 20.0f, 1.0f, 0.0f,
                                 1, gpShadowPedTex, &pos, strength, c, c, c, 0, 0, 0);
                }
            }
            goto traffic_lights;
        }
        const CVectorPad& camRight = TheCamera.m_matrix.right;
        v1.x = m_matrix.pos.x - camRight.x * 0.07f;
        v1.y = m_matrix.pos.y - camRight.y * 0.07f;
        v1.z = m_matrix.pos.z - camRight.z * 0.07f;
        v2.x = m_matrix.pos.x + camRight.x * 0.07f;
        v2.y = m_matrix.pos.y + camRight.y * 0.07f;
        v2.z = m_matrix.pos.z + camRight.z * 0.07f;
        FUN_00169e48(reinterpret_cast<u32>(this), (u8)ca, 100, (u8)cb, 0xFF, &v1, &v2);
        goto traffic_lights;
    }
    CPickups_DoPickUpEffects(this);

update_matrix:
    UpdateRW();
    UpdateRwFrame();

traffic_lights:
    {
        CEntityModelIndices* ids = (CEntityModelIndices*)gpModelIndices;
        s32 model = m_nModelIndex;
        if (model == ids->m_nLightEffectModels[0] ||
            model == ids->m_nLightEffectModels[1] ||
            model == ids->m_nLightEffectModels[2]) {
            DisplayActualLight(this);
        } else if (model == ids->m_nLightEffectModels[3]) {
            DisplayActualLight(this);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c35a8);
#endif

#ifdef NON_MATCHING
struct CRenderGlobals {
    u8 pad00[0x1C];
    s32 m_nSuppressPickups; // 0x1C
};

typedef void (*RwObjectRenderFn)(RwObject*);
struct RwObjectRenderable : RwObject {
    u8 pad08[0x1C];
    RwObjectRenderFn m_renderCB; // 0x24
};

// CEntity::Render
void CEntity::Render() {
    if (m_pRwObject == NULL) {
        return;
    }
    if (IsObject() && static_cast<CObject*>(this)->m_bIsPickup) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (reinterpret_cast<CRenderGlobals*>(gGameState)->m_nSuppressPickups != 0) {
            return;
        }
    }
    if (m_bFlag52) {
        return;
    }
    if (m_pRwObject->type == 1) {
        RwObjectRenderFn cb = static_cast<RwObjectRenderable*>(m_pRwObject)->m_renderCB;
        if (cb != NULL && (u32)cb != 0xAAAAAAAA) {
            cb(m_pRwObject);
        } else {
            AtomicDefaultRenderCallBack();
        }
    } else {
        FUN_002c0270();
    }
}
#else
extern "C" {

void FUN_003c3e58(CEntity* self) {
    if (self->m_pRwObject != NULL) {
        u64 f;
        if (EntIsPedType(self)) {
            if (((int)(*(u64*)((u8*)self + 0x1E0) >> 16) & 1) != 0) {
                if (gGameState == NULL) {
                    CGameState_Alloc();
                }
                if (*(s32*)(gGameState + 0x1C) != 0) {
                    return;
                }
            }
        }
        f = EntFlags(self);
        if (((f >> 52) & 1) == 0) {
            RwObject* o = self->m_pRwObject;
            if (o->type == 1) {
                void (*fn)(RwObject*) = *(void (**)(RwObject*))((u8*)o + 0x24);
                if (fn != NULL && (u32)fn != 0xAAAAAAAA) {
                    fn(o);
                } else {
                    AtomicDefaultRenderCallBack();
                }
            } else {
                FUN_002c0270();
            }
        }
    }
}

} // extern "C"
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CEntity::GetIsTouching(CEntity*)
bool CEntity::GetIsTouching(CEntity* other) {
    CVectorPad center = BoundCentreV(this);
    CVectorPad otherCenter = BoundCentreV(other);
    f32 dx = center.x - otherCenter.x;
    f32 dy = center.y - otherCenter.y;
    f32 dz = center.z - otherCenter.z;
    f32 r = GetEntityBoundRadius(this) + GetEntityBoundRadius(other);
    return dx * dx + dy * dy + dz * dz < r * r;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3f58);
#endif
#ifdef NON_MATCHING
// CEntity::GetIsTouching(const CVectorPad&, f32)
bool CEntity::GetIsTouching(const CVectorPad& center, f32 radius) {
    CVectorPad boundCenter = BoundCentreV(this);
    f32 dx = boundCenter.x - center.x;
    f32 dy = boundCenter.y - center.y;
    f32 dz = boundCenter.z - center.z;
    radius += GetEntityBoundRadius(this);
    return dx * dx + dy * dy + dz * dz < radius * radius;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c4170);
#endif

// CEntity::? (logic-verified against FUN_003c42c0)
#ifdef NON_MATCHING
// CEntity::IsVisible
bool CEntity::IsVisible() {
    if (m_pRwObject == NULL) {
        return false;
    }
    if (!m_bUsesCollision) {
        return false;
    }
    if (m_bFlag52) {
        return false;
    }
    return GetIsOnScreen();
}
#else
extern "C" {

int FUN_003c42c0(CEntity* self) {
    if (self->m_pRwObject == NULL) {
        return 0;
    }
    if ((EntFlags(self) & 0x80000) == 0) {
        return 0;
    }
    if (((u32)(EntFlags(self) >> 52) & 1) != 0) {
        return 0;
    }
    return CEntity_GetIsOnScreen(self);
}

} // extern "C"
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CEntity::GetIsOnScreen
bool CEntity::GetIsOnScreen() {
    CVectorPad pos = BoundCentreV(this);
    if (HasSpecialModelIndex() && pos.z < -150.0f) {
        if (pos.x > 0.0f) {
            pos.z = -190.0f;
        }
    }
    return TheCamera.IsSphereVisible(GetEntityBoundRadius(this), &pos, &TheCamera.m_cameraMatrix);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c4318);
#endif

extern "C" {

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C44A0);

#ifdef NON_MATCHING
struct CEntityExtraData { u8 pad00[8]; u16 m_nType; };
struct CEntitySpecial : CEntity { u8 pad5C[0x160 - sizeof(CEntity)]; CEntityExtraData* m_pExtra; };
bool IsSpecialEntityOfTypeOne(CEntity* entity) __asm__("FUN_003c44a8");
bool IsSpecialEntityOfTypeOne(CEntity* entity) {
    if (!entity->IsSpecialEntity()) return false;
    return ((CEntitySpecial*)entity)->m_pExtra->m_nType == 1;
}
#else
bool FUN_003c44a8(CEntity* self) {
    bool b = ((EntFlags(self) & 0xE) == 0xE);
    if (!b) return false;
    return *(u16*)(*(u8**)((u8*)self + 0x160) + 8) == 1;
}
#endif

#ifdef NON_MATCHING
static inline void GetSectorBounds(CEntity* self, s32* xstart, s32* xend, s32* xmid, s32* ystart, s32* yend, s32* ymid) {
    typedef void (*GetBoundRectFn)(CRect* out, CEntity* self);
    CRect bounds;
    ((GetBoundRectFn)(*(void***)self->m_vtable)[0x2C / 4])(&bounds, self);

    s32 xs = (s32)(bounds.left * 0.0125f + 30.0f);
    s32 xe = (s32)(bounds.right * 0.0125f + 30.0f);
    s32 xm = (s32)((bounds.left + bounds.right) * 0.00625f + 30.0f);
    s32 ys = (s32)(bounds.bottom * 0.0125f + 25.0f);
    s32 ye = (s32)(bounds.top * 0.0125f + 25.0f);
    s32 ym = (s32)((bounds.bottom + bounds.top) * 0.00625f + 25.0f);

    if (xs > 49) xs = 49;
    if (xe > 49) xe = 49;
    if (xm > 49) xm = 49;
    if (ys > 49) ys = 49;
    if (ye > 49) ye = 49;
    if (ym > 49) ym = 49;

    if (xs < 0) xs = 0;
    if (xe < 0) xe = 0;
    if (xm < 0) xm = 0;
    if (ys < 0) ys = 0;
    if (ye < 0) ye = 0;
    if (ym < 0) ym = 0;

    *xstart = xs;
    *xend = xe;
    *xmid = xm;
    *ystart = ys;
    *yend = ye;
    *ymid = ym;
}

static inline CPtrListDoubleLink* GetSectorList(CSector* sector, u32 type, bool isMid) {
    static const u8 kMidOffsets[7] = { 0x00, 0x00, 0x1C, 0x24, 0x0C, 0x14, 0x30 };
    static const u8 kOverlapOffsets[7] = { 0x00, 0x04, 0x20, 0x28, 0x10, 0x18, 0x34 };
    if (type < 1 || type > 6) {
        return NULL;
    }
    return reinterpret_cast<CPtrListDoubleLink*>(
        reinterpret_cast<u8*>(sector) + (isMid ? kMidOffsets[type] : kOverlapOffsets[type]));
}
#endif

} // extern "C"

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CEntity::Add
void CEntity::Add() {
    s32 xstart, xend, xmid, ystart, yend, ymid;
    GetSectorBounds(this, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CPtrListDoubleLink* list = GetSectorList(sector, m_nFlags1_3, (x == xmid && y == ymid));
            CPtrNodeDoubleLink* node = static_cast<CPtrNodeDoubleLink*>(CPtrNodeDoubleLink::operator new(sizeof(CPtrNodeDoubleLink)));
            node->pItem = this;
            node->pNext = NULL;
            node->pPrev = list->m_pNode;
            if (list->m_pNode != NULL) {
                list->m_pNode->pNext = node;
            }
            list->m_pNode = node;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C44E8);
#endif

#ifdef NON_MATCHING
// CEntity::Remove
void CEntity::Remove() {
    s32 xstart, xend, xmid, ystart, yend, ymid;
    GetSectorBounds(this, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CPtrListDoubleLink* list = GetSectorList(sector, m_nFlags1_3, (x == xmid && y == ymid));
            CPtrNodeDoubleLink* node = list->m_pNode;
            while (node != NULL) {
                if (node->pItem == this) {
                    CPtrNodeDoubleLink* prev = node->pPrev;
                    if (list->m_pNode == node) {
                        list->m_pNode = prev;
                    }
                    if (node->pNext != NULL) {
                        node->pNext->pPrev = node->pPrev;
                    }
                    if (node->pPrev != NULL) {
                        node->pPrev->pNext = node->pNext;
                    }
                    if (node != NULL) {
                        CPtrNodeDoubleLink::operator delete(node);
                    }
                    node = prev;
                } else {
                    node = node->pPrev;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c47d8);
#endif

extern "C" {
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C4B00);

// CEntity::GetDistanceFromCentreOfMassToBaseOfModel
#ifdef NON_MATCHING
}
f32 CEntity::GetDistanceFromCentreOfMassToBaseOfModel() {
    CBaseModelInfo* modelInfo = ((CBaseModelInfo**)ms_modelInfoPtrs)[m_nModelIndex];
    return -modelInfo->GetColModel()->m_boundBox.m_vecMin.z;
}
extern "C" {
#else
float FUN_003c4b08(CEntity* self) {
    u8* mi = ms_modelInfoPtrs[self->m_nModelIndex];
    return -*(float*)(*(u8**)(mi + 0x14) + 0x18);
}
#endif

}
