#include "CEntity.h"
#include "CPtrList.h"
#include "CRect.h"

extern "C" {
    extern u8* D_0048A040;
    extern u8** D_00486518;
    void FUN_001b4688(u8* frame);
    int FUN_0019b320(RwObject* obj);
    void* FUN_0019b478(RwObject* obj);
    void FUN_0024e8d0(void* p);
    int FUN_003c4318_ret(CEntity* e) __asm__("FUN_003c4318");
    int FUN_003c34d0(CEntity* e);
    extern u8* D_0048F820;
    extern s32 D_004CD10C;
    extern u8 D_006F44D0[];
    void FUN_003c3208(CEntity* e);
    void FUN_002bf1a8(CRect* r);
    void FUN_00175280(CVectorPad* out, CVectorPad* in, int count, CEntity* e);
    void FUN_003816f8(float r, void* a, void* pos, void* b);
    void FUN_00472cf8(void);
    extern float D_004819EC;
    extern s32 D_0048917C;
    extern s32 D_0048916C;
    extern s32 D_00487758;
    extern u8* D_00486838;
    void FUN_0027e430(CEntity* e);
    void FUN_003c4b30(CEntity* e);
    void FUN_001e0b38(CEntity* e);
    void FUN_001e0e08(CEntity* e);
    void FUN_001df618(CEntity* e);
    void FUN_003c4f58(CEntity* e);
    void FUN_00313480(CEntity* e);
    u32 FUN_00408058(void);
    void FUN_0038a000(float, float, float, float, float, float, float, int, int, void*, int, int, int, int, int, int, int);
    void FUN_0040e1d0(float, float, float, float, int, void*, void*, int, int);
    void FUN_0027dd80(float, float, float, float, int, int, int, int, int, void*, int, int, int, int, int, int, int);
    void FUN_00169e48(CEntity* e, int, int, int, int, void*, void*);
    void FUN_0039ec18(void);
    void FUN_002c0270(void);
}

static inline float Sqrt2(float x) {
    float res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline u64 EntFlags(CEntity* e) {
    return *(u64*)((u8*)e + 0x48);
}

// CEntity::GetBoundCentre (inline helper; returns centre in world space)
static inline CVectorPad BoundCentreV(CEntity* e) {
    float* c = *(float**)(D_00486518[e->m_nModelIndex] + 0x14);
    CVectorPad ctr;
    ctr.x = c[0]; ctr.y = c[1]; ctr.z = c[2]; ctr.pad = c[3];
    float* m = (float*)e;
    CVectorPad v;
    v.x = m[0] * ctr.x + m[4] * ctr.y + m[8] * ctr.z + m[12];
    v.y = m[1] * ctr.x + m[5] * ctr.y + m[9] * ctr.z + m[13];
    v.z = m[2] * ctr.x + m[6] * ctr.y + m[10] * ctr.z + m[14];
    v.pad = ctr.pad;
    return v;
}

extern "C" {

#ifdef NON_MATCHING
// CEntity::GetBoundRect
CRect* FUN_003c2ed0(CRect* out, CEntity* e) {
    CRect r;
    FUN_002bf1a8(&r);
    s32 idx = e->m_nModelIndex;
    u8* mi = (idx < D_004CD10C) ? D_00486518[idx] : NULL;
    if (*(u8**)(mi + 0x14) != NULL) {
        u8** pp = &D_00486518[e->m_nModelIndex];
        CVectorPad bmin = *(CVectorPad*)(*(u8**)(*pp + 0x14) + 0x10);
        CVectorPad bmax = *(CVectorPad*)(*(u8**)(*pp + 0x14) + 0x20);
        CVectorPad v = bmin;
        FUN_00175280(&v, &v, 1, e);
        if (v.x < r.left) r.left = v.x;
        if (r.right < v.x) r.right = v.x;
        if (v.y < r.bottom) r.bottom = v.y;
        if (r.top < v.y) r.top = v.y;
        v.x = bmax.x; v.y = bmax.y; v.z = bmax.z; v.pad = bmax.pad;
        FUN_00175280(&v, &v, 1, e);
        if (v.x < r.left) r.left = v.x;
        if (r.right < v.x) r.right = v.x;
        if (v.y < r.bottom) r.bottom = v.y;
        if (r.top < v.y) r.top = v.y;
        v.x = bmax.x; v.y = bmin.y; v.z = bmin.z; v.pad = bmin.pad;
        FUN_00175280(&v, &v, 1, e);
        if (v.x < r.left) r.left = v.x;
        if (r.right < v.x) r.right = v.x;
        if (v.y < r.bottom) r.bottom = v.y;
        if (r.top < v.y) r.top = v.y;
        v.x = bmin.x; v.y = bmax.y; v.z = bmax.z; v.pad = bmax.pad;
        FUN_00175280(&v, &v, 1, e);
        if (v.x < r.left) r.left = v.x;
        if (r.right < v.x) r.right = v.x;
        if (v.y < r.bottom) r.bottom = v.y;
        if (r.top < v.y) r.top = v.y;
    }
    *out = r;
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c2ed0);
#endif

// Logic-verified helper: CEntity::UpdateRwFrame
void FUN_003c3208(CEntity* self) {
    RwObject* obj = self->m_pRwObject;
    if (obj != NULL) {
        if (obj->type == 1) {
            FUN_001b4688(obj->parent);
        } else {
            FUN_001b4688(obj->parent);
        }
    }
}

// CEntity::UpdateRpHAnim
void FUN_003c3250(CEntity* self) {
    if (FUN_0019b320(self->m_pRwObject)) {
        FUN_0024e8d0(FUN_0019b478(self->m_pRwObject));
    }
}

static inline bool EntIsPedType(CEntity* e) {
    return (EntFlags(e) & 0xE) == 8;
}

static inline bool EntInSpecialTable(u16* t, u32 id) {
    return id == t[0x16 / 2] || id == t[0x18 / 2] || id == t[0x1A / 2] || id == t[0x1C / 2] ||
           id == t[0xD2 / 2] || id == t[0xD4 / 2] || id == t[0xD6 / 2] || id == t[0xD8 / 2] ||
           id == t[0xDA / 2] || id == t[0xDC / 2] || id == t[0xDE / 2] || id == t[0xE0 / 2];
}

#ifdef NON_MATCHING
int FUN_003c3290(CEntity* self) {
    u16* t = (u16*)D_0048A040;
    bool special = EntInSpecialTable(t, self->m_nModelIndex);
    if (!special) {
        s64 id = self->m_nModelIndex;
        if (id != t[0x4E / 2] && id != t[0x50 / 2] && id != t[0x52 / 2] && id != t[0x82 / 2] &&
            id != t[0x84 / 2] && id != 0x159 && id != 0x156 && id != 0x158 && id != t[0x130 / 2] &&
            id != t[0xF4 / 2]) {
            u8* mi = (id < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
            bool b = false;
            if ((mi[0x10] == 1 || mi[0x10] == 3) &&
                ((*(u16*)(mi + 0x3A) & 0x2000) != 0 || (*(u16*)(mi + 0x3A) & 0x4000) != 0)) {
                b = true;
            }
            if (!b && (!EntIsPedType(self) || ((((s64)(*(s64*)((u8*)self + 0x1E0) << 16)) >> 32) & 1) == 0)) {
                u32 id2 = self->m_nModelIndex;
                if (id2 != t[2 / 2] && id2 != t[4 / 2] && id2 != t[6 / 2] && id2 != t[8 / 2] &&
                    id2 != t[10 / 2] && id2 != t[0xC / 2] && id2 != t[0xE / 2] && id2 != t[0x10 / 2]) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3290);
#endif

// CEntity::IsSpecialModel-style check (building/entity model-id table lookup)
int FUN_003c34d0(CEntity* self) {
    if ((EntFlags(self) & 0x80000000000EULL) == 0x800000000002ULL) {
        return 1;
    }
    u32 id = self->m_nModelIndex;
    u16* t = (u16*)D_0048A040;
    if (id == t[0x16 / 2] || id == t[0x18 / 2] || id == t[0x1A / 2] || id == t[0x1C / 2] ||
        id == t[0xD2 / 2] || id == t[0xD4 / 2] || id == t[0xD6 / 2] || id == t[0xD8 / 2] ||
        id == t[0xDA / 2] || id == t[0xDC / 2] || id == t[0xDE / 2] || id == t[0xE0 / 2]) {
        return 1;
    }
    return 0;
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CEntity::PreRender (logic-verified from asm: effects/particles per entity type)
void FUN_003c35a8(CEntity* e) {
    u16* t = (u16*)D_0048A040;
    u64 f;
    u32 type;
    s64 id;
    u8* mi;
    CVectorPad v1, v2, pos;
    float* dd = (float*)D_006F44D0;
    if (((EntFlags(e) >> 52) & 1) != 0) {
        return;
    }
    {
        s32 idx = e->m_nModelIndex;
        mi = (idx < D_004CD10C) ? D_00486518[idx] : NULL;
    }
    if (mi[0x11] != 0) {
        FUN_0027e430(e);
    }
    f = EntFlags(e);
    if ((f & 0x400000000000ULL) == 0) {
        return;
    }
    type = (u32)((((s64)(f << 31)) >> 32) & 7);
    if (type != 4) {
        if (type < 5) {
            if (type != 1) {
                return;
            }
            if ((f & 0x800000000000ULL) == 0) {
                return;
            }
            {
                float dx = dd[12] - e->m_matrix.pos.x;
                float dy = dd[13] - e->m_matrix.pos.y;
                float dist = Sqrt2(dx * dx + dy * dy);
                D_004819EC = (dist < D_004819EC) ? dist : D_004819EC;
            }
            FUN_003c4b30(e);
            return;
        }
        if (type != 6) {
            return;
        }
        goto L_tail;
    }
    id = e->m_nModelIndex;
    if (id == t[0x4E / 2]) {
        FUN_001e0b38(e);
        goto L_matrix;
    }
    if (id == t[0x50 / 2]) {
        FUN_001e0e08(e);
        goto L_matrix;
    }
    if (id == t[0x52 / 2] || id == t[0x82 / 2] || id == t[0x84 / 2]) {
        if (((((s64)(*(s64*)((u8*)e + 0x1E0) << 16)) >> 32) & 1) == 0) {
            goto L_tail;
        }
        goto L_matrix;
    }
    if (id == 0x159) {
        pos = e->m_matrix.pos;
        {
            u32 r = FUN_00408058();
            float k = (float)(s32)(r & 0xF) * 0.0625f;
            FUN_0038a000(8.0f, 0.0f, 0.0f, -8.0f, 20.0f, 1.0f, 0.0f, 2, D_0048917C, &pos, 0xFF,
                         (int)(k * 200.0f) & 0xFF, (int)(k * 160.0f) & 0xFF, (int)(k * 120.0f) & 0xFF, 0, 0, 0);
            v1 = pos;
            v2.x = 0.0f; v2.y = 0.0f; v2.z = 0.0f;
            FUN_0040e1d0(8.0f, k, k * 0.8f, k * 0.6f, 0, &v1, &v2, 0, 1);
            FUN_0027dd80(k * 6.0f, 80.0f, 0.0f, 1.5f, (int)e, (int)(k * 255.0f) & 0xFF,
                         (int)(k * 220.0f) & 0xFF, (int)(k * 190.0f) & 0xFF, 0xFF, &pos, D_00487758, 0, 1, 0,
                         0, 0, 0);
        }
        goto L_tail;
    }
    {
        u8* mi2 = (id < D_004CD10C) ? D_00486518[e->m_nModelIndex] : NULL;
        bool b = false;
        if ((mi2[0x10] == 1 || mi2[0x10] == 3) &&
            ((*(u16*)(mi2 + 0x3A) & 0x2000) != 0 || (*(u16*)(mi2 + 0x3A) & 0x4000) != 0)) {
            b = true;
        }
        if (b) {
            FUN_003c4f58(e);
            goto L_tail;
        }
    }
    if (((((s64)(*(s64*)((u8*)e + 0x1E0) << 16)) >> 32) & 1) == 0) {
        s32 ca, cb;
        id = e->m_nModelIndex;
        if (id == 0x156 || id == t[0x130 / 2]) {
            ca = 100; cb = 100;
        } else if (id == 0x158) {
            ca = 0; cb = 0;
        } else {
            if (id == t[0xF4 / 2]) {
                float dx = dd[12] - e->m_matrix.pos.x;
                float dy = dd[13] - e->m_matrix.pos.y;
                float dz = dd[14] - e->m_matrix.pos.z;
                if (Sqrt2(dx * dx + dy * dy + dz * dz) < 50.0f) {
                    pos = e->m_matrix.pos;
                    u8 c = D_00486838[0x3304];
                    FUN_0038a000(0.4f, 0.0f, 0.0f, 0.4f, 20.0f, 1.0f, 0.0f, 1, D_0048916C, &pos,
                                 *(s16*)(D_00486838 + 0x3304), c, c, c, 0, 0, 0);
                }
            }
            goto L_tail;
        }
        v1.x = e->m_matrix.pos.x - dd[0] * 0.07f;
        v1.y = e->m_matrix.pos.y - dd[1] * 0.07f;
        v1.z = e->m_matrix.pos.z - dd[2] * 0.07f;
        v2.x = e->m_matrix.pos.x + dd[0] * 0.07f;
        v2.y = e->m_matrix.pos.y + dd[1] * 0.07f;
        v2.z = e->m_matrix.pos.z + dd[2] * 0.07f;
        FUN_00169e48(e, ca, 100, cb, 0xFF, &v1, &v2);
        goto L_tail;
    }
    FUN_001df618(e);
L_matrix:
    if (e->m_pMatrix != NULL) {
        float* src = (float*)e;
        float* dst = (float*)e->m_pMatrix;
        dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];
        dst[4] = src[4]; dst[5] = src[5]; dst[6] = src[6];
        dst[8] = src[8]; dst[9] = src[9]; dst[10] = src[10];
        dst[12] = src[12]; dst[13] = src[13]; dst[14] = src[14];
    }
    FUN_003c3208(e);
L_tail:
    {
        u32 mid = e->m_nModelIndex;
        if (mid == t[2 / 2] || mid == t[4 / 2] || mid == t[6 / 2]) {
            FUN_00313480(e);
        } else if (mid == t[8 / 2]) {
            FUN_00313480(e);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c35a8);
#endif
#ifdef NON_MATCHING
void FUN_003c3e58(CEntity* self) {
    if (self->m_pRwObject != NULL) {
        u64 f;
        if (EntIsPedType(self)) {
            if (((((s64)(*(s64*)((u8*)self + 0x1E0) << 16)) >> 32) & 1) != 0) {
                if (D_0048F820 == NULL) {
                    FUN_00472cf8();
                }
                if (*(s32*)(D_0048F820 + 0x1C) != 0) {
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
                    FUN_0039ec18();
                }
            } else {
                FUN_002c0270();
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3e58);
#endif
#ifdef NON_MATCHING
bool FUN_003c3f58(CEntity* a, CEntity* b) {
    CVectorPad pa = BoundCentreV(a);
    CVectorPad pb = BoundCentreV(b);
    float dx = pa.x - pb.x;
    float dy = pa.y - pb.y;
    float dz = pa.z - pb.z;
    float r = *(float*)(*(u8**)(D_00486518[a->m_nModelIndex] + 0x14) + 0xC) +
              *(float*)(*(u8**)(D_00486518[b->m_nModelIndex] + 0x14) + 0xC);
    return dx * dx + dy * dy + dz * dz < r * r;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c3f58);
#endif
#ifdef NON_MATCHING
bool FUN_003c4170(float radius, CEntity* e, float* p) {
    CVectorPad c = BoundCentreV(e);
    float dy = c.y - p[1];
    float dx = c.x - p[0];
    float dz = c.z - p[2];
    radius = radius + *(float*)(*(u8**)(D_00486518[e->m_nModelIndex] + 0x14) + 0xC);
    return dx * dx + dy * dy + dz * dz < radius * radius;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c4170);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
int FUN_003c42c0(CEntity* self) {
    if (self->m_pRwObject != NULL && (EntFlags(self) & 0x80000) != 0 && ((EntFlags(self) >> 52) & 1) == 0) {
        return FUN_003c4318_ret(self);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c42c0);
#endif

#ifdef NON_MATCHING
void FUN_003c4318(CEntity* e) {
    CVectorPad pos = BoundCentreV(e);
    if (FUN_003c34d0(e) != 0 && pos.z < -150.0f) {
        if (pos.x > 0.0f) {
            pos.z = -190.0f;
        }
    }
    FUN_003816f8(*(float*)(*(u8**)(D_00486518[e->m_nModelIndex] + 0x14) + 0xC), D_006F44D0, &pos, D_006F44D0 + 0xAA0);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c4318);
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C44A0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling-only diff: beqzl vs beqz/nop)
bool FUN_003c44a8(CEntity* self) {
    if ((EntFlags(self) & 0xE) == 0xE) {
        return *(u16*)(*(u8**)((u8*)self + 0x160) + 8) == 1;
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/entity2", FUN_003c44a8);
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

static inline CPtrListDoubleLink* GetSectorList(u8* s, u32 type, bool isMid) {
    static const u8 kMidOffsets[7] = { 0x00, 0x00, 0x1C, 0x24, 0x0C, 0x14, 0x30 };
    static const u8 kOverlapOffsets[7] = { 0x00, 0x04, 0x20, 0x28, 0x10, 0x18, 0x34 };
    if (type < 1 || type > 6) {
        return NULL;
    }
    return (CPtrListDoubleLink*)(s + (isMid ? kMidOffsets[type] : kOverlapOffsets[type]));
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CEntity::Add (logic-verified against func_003C44E8)
void FUN_003c44e8(CEntity* self) {
    s32 xstart, xend, xmid, ystart, yend, ymid;
    GetSectorBounds(self, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            u8* s = (u8*)FUN_00472698(x, y);
            CPtrListDoubleLink* list = GetSectorList(s, self->m_nFlags1_3, (x == xmid && y == ymid));
            CPtrNodeDoubleLink* node = FUN_0010b548(sizeof(CPtrNodeDoubleLink));
            node->pItem = self;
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
// CEntity::Remove (logic-verified against FUN_003c47d8)
void FUN_003c47d8(CEntity* self) {
    s32 xstart, xend, xmid, ystart, yend, ymid;
    GetSectorBounds(self, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            u8* s = (u8*)FUN_00472698(x, y);
            CPtrListDoubleLink* list = GetSectorList(s, self->m_nFlags1_3, (x == xmid && y == ymid));
            CPtrNodeDoubleLink* node = list->m_pNode;
            while (node != NULL) {
                if (node->pItem == self) {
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
                        FUN_0010b570(node);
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
INCLUDE_ASM("asm/nonmatchings/entity2", func_003C4B00);

// CEntity::GetDistanceFromCentreOfMassToBaseOfModel
float FUN_003c4b08(CEntity* self) {
    u8* mi = D_00486518[self->m_nModelIndex];
    return -*(float*)(*(u8**)(mi + 0x14) + 0x18);
}

}
