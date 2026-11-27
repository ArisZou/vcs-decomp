#include "CPhysical.h"
#include "CRect.h"

extern "C" {
    extern void* D_00490FF8;
    extern u8* D_006EDF3C;
    extern CPtrNodeDoubleLink* D_004E4AA0;
    extern f32 D_004CD110;
    extern f32 D_004CD104;
    extern u16 D_00486468;
    extern u8** D_00486518;
    extern s32 D_004CD10C;
    extern s32 D_00487A6C;
    extern u8 D_004CD2D5;
    extern f32 D_004887BC;
    extern f32 D_004887C0;
    extern f32 D_004887C4;

    extern s32 D_006F2B50;
    extern f32 D_006F2B40;
    extern f32 D_006F2B44;
    extern f32 D_006F2B48;
    extern u32 D_006F2B4C;
    extern s32 D_006F2B70;
    extern f32 D_006F2B60;
    extern f32 D_006F2B64;
    extern f32 D_006F2B68;
    extern u32 D_006F2B6C;

    void FUN_00272ba8(void* list);
    void FUN_003c22e0(void* self);
    void FUN_003c26a0(void* self, s32 inChrg);
    void FUN_00356288(CPhysical* self, f32 x, f32 y, f32 z);
    void FUN_003562c0(CPhysical* self, CVectorPad* v);
    void FUN_001943b8(void);
    void FUN_002bf1a8(CRect* r);
    s32 FUN_0034fd60(CPhysical* self, CEntity* other);
    s32 FUN_00354dd8(CPhysical* self, CEntity* other);
    s32 FUN_003537e0(CPhysical* self, CEntity* other);
    CPhysical* FUN_0024a2d0(void);
    s32 FUN_001908c0(void* start, void* end, void* colPoint, void* colEnt, s32 b, s32 v, s32 p, s32 o);
    f32 FUN_0044aa28(f32 base, f32 exp);
    f32 FUN_0044a008(f32 x);
    s32 FUN_0020c310(CPhysical* self);
    s32 FUN_003e6938(CPhysical* self);
    s32 FUN_0034a220(CPhysical* self);
    s32 FUN_0034a2b8(CPhysical* self);
    void FUN_0043b558(CPhysical* self);
    void FUN_002c04c8(CMatrix* mat);
}

static inline u64 PhysEntFlags(CEntity* e) {
    return *(u64*)((u8*)e + 0x48);
}

static inline u64 PhysFlags64(CPhysical* p) {
    return *(u64*)((u8*)p + 0xE8);
}

#ifdef NON_MATCHING
static inline f32 PhysSqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 PhysFabs(f32 x) {
    return (x < 0.0f) ? -x : x;
}

static inline void PhysGetSectorBounds(CPhysical* self, s32* xstart, s32* xend, s32* xmid, s32* ystart, s32* yend, s32* ymid) {
    typedef void (*GetBoundRectFn)(CRect* out, CPhysical* self);
    CRect bounds;
    ((GetBoundRectFn)((void**)self->m_vtable)[0x2C / 4])(&bounds, self);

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

static inline CPtrListDoubleLink* PhysGetSectorList(u8* s, u32 type, bool isMid) {
    if (isMid) {
        switch (type) {
        case 2: return (CPtrListDoubleLink*)(s + 0x1C);
        case 3: return (CPtrListDoubleLink*)(s + 0x24);
        case 4: return (CPtrListDoubleLink*)(s + 0x0C);
        case 5: return (CPtrListDoubleLink*)(s + 0x14);
        case 7: return (CPtrListDoubleLink*)(s + 0x08);
        default: return NULL;
        }
    } else {
        switch (type) {
        case 2: return (CPtrListDoubleLink*)(s + 0x20);
        case 3: return (CPtrListDoubleLink*)(s + 0x28);
        case 4: return (CPtrListDoubleLink*)(s + 0x10);
        case 5: return (CPtrListDoubleLink*)(s + 0x18);
        case 7: return (CPtrListDoubleLink*)(s + 0x08);
        default: return NULL;
        }
    }
}

static inline void OrthonormalizeMatrix(CMatrix* mat) {
    f32 ux = mat->up.x, uy = mat->up.y, uz = mat->up.z;
    f32 rx = mat->right.x, ry = mat->right.y, rz = mat->right.z;

    f32 ax = ry * uz - rz * uy;
    f32 ay = -rx * uz + rz * ux;
    f32 az = rx * uy - ry * ux;
    f32 invA = 1.0f / PhysSqrt(ax * ax + ay * ay + az * az);
    ax *= invA; ay *= invA; az *= invA;
    mat->at.x = ax; mat->at.y = ay; mat->at.z = az;

    f32 nrx = -ay * uz + az * uy;
    f32 nry = ax * uz - az * ux;
    f32 nrz = -ax * uy + ay * ux;
    f32 invR = 1.0f / PhysSqrt(nrx * nrx + nry * nry + nrz * nrz);
    nrx *= invR; nry *= invR; nrz *= invR;
    mat->right.x = nrx; mat->right.y = nry; mat->right.z = nrz;

    mat->up.x = ay * nrz - az * nry;
    mat->up.y = -ax * nrz + az * nrx;
    mat->up.z = ax * nry - ay * nrx;
}

static inline void SyncRwMatrix(CPhysical* self) {
    if (self->m_pMatrix != NULL) {
        CMatrix* dst = self->m_pMatrix;
        dst->right.x = self->m_matrix.right.x;
        dst->right.y = self->m_matrix.right.y;
        dst->right.z = self->m_matrix.right.z;
        dst->up.x = self->m_matrix.up.x;
        dst->up.y = self->m_matrix.up.y;
        dst->up.z = self->m_matrix.up.z;
        dst->at.x = self->m_matrix.at.x;
        dst->at.y = self->m_matrix.at.y;
        dst->at.z = self->m_matrix.at.z;
        dst->pos.x = self->m_matrix.pos.x;
        dst->pos.y = self->m_matrix.pos.y;
        dst->pos.z = self->m_matrix.pos.z;
    }
}
#endif

extern "C" {

#ifdef NON_MATCHING
// CPhysical::CPhysical
CPhysical* FUN_00346d08(CPhysical* self) {
    FUN_003c22e0(self);
    self->m_pEntryInfoList = NULL;
    self->m_vtable = &D_00490FF8;
    self->m_fTurnMass = 0.1f;
    self->m_fForceMultiplier = 1.0f;
    self->m_fMass = 0.1f;
    self->m_fBuoyancy = -1.0f;
    FUN_00356288(self, 0.0f, 0.0f, 0.0f);

    self->m_vecMoveSpeed.x = 0.0f;
    self->m_vecMoveSpeed.y = 0.0f;
    self->m_vecMoveSpeed.z = 0.0f;
    self->m_vecTurnSpeed.x = 0.0f;
    self->m_vecTurnSpeed.y = 0.0f;
    self->m_vecTurnSpeed.z = 0.0f;
    self->m_vecMoveFriction.x = 0.0f;
    self->m_vecMoveFriction.y = 0.0f;
    self->m_vecMoveFriction.z = 0.0f;
    self->m_vecTurnFriction.x = 0.0f;
    self->m_vecTurnFriction.y = 0.0f;
    self->m_vecTurnFriction.z = 0.0f;
    self->m_vecMoveSpeedAvg.x = 0.0f;
    self->m_vecMoveSpeedAvg.y = 0.0f;
    self->m_vecMoveSpeedAvg.z = 0.0f;

    *(u32*)((u8*)self + 0xE8) = 0;
    *((u8*)self + 0x135) = 0;
    *((u8*)self + 0x136) = 0;
    for (u32 i = 0; i < PHYSICAL_MAX_COLLISIONRECORDS; i++) {
        self->m_aCollisionRecords[i] = NULL;
    }

    self->m_fDamageImpulse = 0.0f;
    *(u64*)((u8*)self + 0xE8) &= 0xFF7F3FFFFFFFFFFFULL;
    *(u16*)((u8*)self + 0x132) = 0;
    self->m_vecCentreOfMass.x = 0.0f;
    *(u32*)((u8*)self + 0x150) = 0;
    self->m_vecCentreOfMass.y = 0.0f;
    self->m_vecCentreOfMass.z = 0.0f;
    self->m_audioEntityId = -5;
    self->m_phys_unused1 = 100.0f;
    *(u64*)((u8*)self + 0x130) |= 1ULL;
    *(u64*)((u8*)self + 0x48) = (*(u64*)((u8*)self + 0x48) & ~0x200ULL) | 0x200ULL;

    self->m_vecTurnSpeedAvg.x = 0.0f;
    self->m_vecTurnSpeedAvg.y = 0.0f;
    self->m_vecTurnSpeedAvg.z = 0.0f;
    self->m_fDistanceTravelled = 0.0f;
    *((u8*)self + 0x134) = 0;
    *((u8*)self + 0x138) = 0;
    *((u8*)self + 0x154) = 0;
    *(u64*)((u8*)self + 0x130) &= ~2ULL;
    *(u64*)((u8*)self + 0xE8) = (*(u64*)((u8*)self + 0xE8) & 0x3BF7C2F2FFFFFFFFULL) | 0x200000000ULL;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00346d08);
#endif

#ifdef NON_MATCHING
// CPhysical::~CPhysical
void FUN_003470f0(CPhysical* self, s32 inChrg) {
    self->m_vtable = &D_00490FF8;
    u8* root = D_006EDF3C;
    u8* node = *(u8**)(root + 4);
    u8* best = root;
    u32 key = (u32)self;
    if (node != NULL) {
        u32 nodeKey = *(u32*)(node + 0x10);
        while (true) {
            u8* next;
            if (nodeKey < key) {
                next = *(u8**)(node + 0x0C);
            } else {
                next = *(u8**)(node + 0x08);
                best = node;
            }
            if (next == NULL) {
                break;
            }
            nodeKey = *(u32*)(next + 0x10);
            node = next;
        }
    }
    u8* found = root;
    if (best != root && *(u32*)(best + 0x10) <= key) {
        found = best;
    }
    u8* obj = (found == root) ? NULL : *(u8**)(found + 0x14);
    if (obj != NULL) {
        *(u32*)(obj + 0x80) = 0;
        typedef void (*AudioFn)(void*, s32);
        ((AudioFn)((void**)*(void**)(obj + 0x84))[0x10 / 4])(obj, 3);
    }
    FUN_00272ba8(&self->m_pEntryInfoList);
    FUN_003c26a0(self, inChrg);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_003470f0);
#endif

#ifdef NON_MATCHING
// CPhysical::GetBoundRect
CRect* FUN_003471d8(CRect* out, CPhysical* self) {
    f32* c = *(f32**)(D_00486518[self->m_nModelIndex] + 0x14);
    f32 cx = c[0], cy = c[1], cz = c[2];
    f32* m = (f32*)self;
    f32 x = m[0] * cx + m[4] * cy + m[8] * cz + m[12];
    f32 y = m[1] * cx + m[5] * cy + m[9] * cz + m[13];
    f32 r = c[3];
    CRect dummy;
    FUN_002bf1a8(&dummy);
    out->left = x - r;
    out->top = y + r;
    out->right = x + r;
    out->bottom = y - r;
    return out;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_003471d8);
#endif

#ifdef NON_MATCHING
// CPhysical::Add
void FUN_00347348(CPhysical* self) {
    s32 xstart, xend, xmid, ystart, yend, ymid;
    PhysGetSectorBounds(self, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            u8* s = (u8*)FUN_00472698(x, y);
            CPtrListDoubleLink* list = PhysGetSectorList(s, self->m_nFlags1_3, (x == xmid && y == ymid));
            CPtrNodeDoubleLink* node = FUN_0010b548(sizeof(CPtrNodeDoubleLink));
            node->pItem = self;
            node->pNext = NULL;
            node->pPrev = list->m_pNode;
            if (list->m_pNode != NULL) {
                list->m_pNode->pNext = node;
            }
            list->m_pNode = node;

            CEntryInfoNode* entry = FUN_00272b58(sizeof(CEntryInfoNode));
            entry->m_pList = list;
            entry->m_pNode = node;
            entry->m_pSector = (CSector*)s;
            entry->m_pPrevious = NULL;
            entry->m_pNext = self->m_pEntryInfoList;
            if (self->m_pEntryInfoList != NULL) {
                self->m_pEntryInfoList->m_pPrevious = entry;
            }
            self->m_pEntryInfoList = entry;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347348);
#endif

// CPhysical::Remove
void FUN_00347660(CPhysical* self) {
    CEntryInfoNode* entry = self->m_pEntryInfoList;
    while (entry != NULL) {
        CPtrListDoubleLink* list = entry->m_pList;
        CPtrNodeDoubleLink* node = entry->m_pNode;
        if (list->m_pNode == node) {
            list->m_pNode = node->pPrev;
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

        CEntryInfoNode* cur = entry;
        entry = entry->m_pNext;
        if (self->m_pEntryInfoList == cur) {
            self->m_pEntryInfoList = cur->m_pNext;
        }
        if (cur->m_pPrevious != NULL) {
            cur->m_pPrevious->m_pNext = cur->m_pNext;
        }
        if (cur->m_pNext != NULL) {
            cur->m_pNext->m_pPrevious = cur->m_pPrevious;
        }
        FUN_00272b80(cur);
    }
}

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// CPhysical::RemoveAndAdd
void FUN_00347740(CPhysical* self) {
    CEntryInfoNode* entry = self->m_pEntryInfoList;
    s32 xstart, xend, xmid, ystart, yend, ymid;
    PhysGetSectorBounds(self, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            u8* s = (u8*)FUN_00472698(x, y);
            CPtrListDoubleLink* list = PhysGetSectorList(s, self->m_nFlags1_3, (x == xmid && y == ymid));
            if (entry == NULL) {
                CPtrNodeDoubleLink* node = FUN_0010b548(sizeof(CPtrNodeDoubleLink));
                node->pItem = self;
                node->pNext = NULL;
                node->pPrev = list->m_pNode;
                if (list->m_pNode != NULL) {
                    list->m_pNode->pNext = node;
                }
                list->m_pNode = node;

                CEntryInfoNode* newEntry = FUN_00272b58(sizeof(CEntryInfoNode));
                newEntry->m_pList = list;
                newEntry->m_pNode = node;
                newEntry->m_pSector = (CSector*)s;
                newEntry->m_pPrevious = NULL;
                newEntry->m_pNext = self->m_pEntryInfoList;
                if (self->m_pEntryInfoList != NULL) {
                    self->m_pEntryInfoList->m_pPrevious = newEntry;
                }
                self->m_pEntryInfoList = newEntry;
            } else {
                CPtrNodeDoubleLink* node = entry->m_pNode;
                if (entry->m_pList->m_pNode == node) {
                    entry->m_pList->m_pNode = node->pPrev;
                }
                if (node->pNext != NULL) {
                    node->pNext->pPrev = node->pPrev;
                }
                if (node->pPrev != NULL) {
                    node->pPrev->pNext = node->pNext;
                }
                node->pNext = NULL;
                node->pPrev = list->m_pNode;
                if (list->m_pNode != NULL) {
                    list->m_pNode->pNext = node;
                }
                list->m_pNode = node;
                entry->m_pSector = (CSector*)s;
                entry->m_pList = list;
                entry = entry->m_pNext;
            }
        }
    }

    while (entry != NULL) {
        CPtrListDoubleLink* list = entry->m_pList;
        CPtrNodeDoubleLink* node = entry->m_pNode;
        if (list->m_pNode == node) {
            list->m_pNode = node->pPrev;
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
        CEntryInfoNode* cur = entry;
        entry = entry->m_pNext;
        if (self->m_pEntryInfoList == cur) {
            self->m_pEntryInfoList = cur->m_pNext;
        }
        if (cur->m_pPrevious != NULL) {
            cur->m_pPrevious->m_pNext = cur->m_pNext;
        }
        if (cur->m_pNext != NULL) {
            cur->m_pNext->m_pPrevious = cur->m_pPrevious;
        }
        FUN_00272b80(cur);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347740);
#endif

#ifdef NON_MATCHING
// CPhysical::AddToMovingList
void FUN_00347c28(CPhysical* self) {
    if (*(CPtrNodeDoubleLink**)((u8*)self + 0xE8) == NULL &&
        (PhysEntFlags(self) & 0x80000000000ULL) == 0) {
        CPtrNodeDoubleLink* node = FUN_0010b548(sizeof(CPtrNodeDoubleLink));
        node->pItem = self;
        *(CPtrNodeDoubleLink**)((u8*)self + 0xE8) = node;
        node->pNext = NULL;
        node->pPrev = D_004E4AA0;
        if (D_004E4AA0 != NULL) {
            D_004E4AA0->pNext = node;
        }
        D_004E4AA0 = node;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347c28);
#endif

#ifdef NON_MATCHING
// CPhysical::RemoveFromMovingList
void FUN_00347ca0(CPhysical* self) {
    CPtrNodeDoubleLink* node = *(CPtrNodeDoubleLink**)((u8*)self + 0xE8);
    if (node != NULL) {
        if (D_004E4AA0 == node) {
            D_004E4AA0 = node->pPrev;
        }
        if (node->pNext != NULL) {
            node->pNext->pPrev = node->pPrev;
        }
        if (node->pPrev != NULL) {
            node->pPrev->pNext = node->pNext;
        }
        FUN_0010b570(*(CPtrNodeDoubleLink**)((u8*)self + 0xE8));
        *(CPtrNodeDoubleLink**)((u8*)self + 0xE8) = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347ca0);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyMoveForce
void FUN_00347d20(f32 jx, f32 jy, f32 jz, CPhysical* self) {
    f32 invMass = 1.0f / self->m_fMass;
    f32* vel = (f32*)((u8*)self + 0x140);
    CVectorPad v;
    v.x = vel[0] + invMass * jx;
    v.y = vel[1] + invMass * jy;
    v.z = vel[2] + invMass * jz;
    FUN_003562c0(self, &v);

    f32 vx = vel[0];
    f32 vy = vel[1];
    f32 vz = vel[2];
    v.pad = vel[3];
    v.x = (vx < -4.0f) ? -4.0f : ((vx >= 4.0f) ? 4.0f : vx);
    v.y = (vy < -4.0f) ? -4.0f : ((vy >= 4.0f) ? 4.0f : vy);
    v.z = (vz < -4.0f) ? -4.0f : ((vz >= 4.0f) ? 4.0f : vz);
    FUN_003562c0(self, &v);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347d20);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyTurnForce
void FUN_00347e78(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, CPhysical* self) {
    f32* m = (f32*)self;
    f32 cx = self->m_vecCentreOfMass.x;
    f32 cy = self->m_vecCentreOfMass.y;
    f32 cz = self->m_vecCentreOfMass.z;
    px -= m[0] * cx + m[4] * cy + m[8] * cz;
    py -= m[1] * cx + m[5] * cy + m[9] * cz;
    pz -= m[2] * cx + m[6] * cy + m[10] * cz;

    f32 invTurnMass = 1.0f / self->m_fTurnMass;
    self->m_vecMoveSpeed.x += invTurnMass * (py * jz - pz * jy);
    self->m_vecMoveSpeed.y += invTurnMass * (-px * jz + pz * jx);
    self->m_vecMoveSpeed.z += invTurnMass * (px * jy - py * jx);

    f32 tx = self->m_vecMoveSpeed.x;
    f32 ty = self->m_vecMoveSpeed.y;
    f32 tz = self->m_vecMoveSpeed.z;
    self->m_vecMoveSpeed.x = (tx < -4.0f) ? -4.0f : ((tx >= 4.0f) ? 4.0f : tx);
    self->m_vecMoveSpeed.y = (ty < -4.0f) ? -4.0f : ((ty >= 4.0f) ? 4.0f : ty);
    self->m_vecMoveSpeed.z = (tz < -4.0f) ? -4.0f : ((tz >= 4.0f) ? 4.0f : tz);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347e78);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyMoveSpeed
void FUN_00348098(CPhysical* self) {
    if ((PhysFlags64(self) & 0xC000000000000000ULL) != 0) {
        FUN_00356288(self, 0.0f, 0.0f, 0.0f);
    } else {
        f32* vel = (f32*)((u8*)self + 0x140);
        f32 dt = D_004CD110;
        self->m_matrix.pos.x += vel[0] * dt;
        self->m_matrix.pos.y += vel[1] * dt;
        self->m_matrix.pos.z += vel[2] * dt;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348098);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyGravity
void FUN_00348128(CPhysical* self) {
    if ((PhysFlags64(self) & 0x200000000ULL) == 0) {
        return;
    }
    if (D_00487A6C == 0 || FUN_0024a2d0() != self) {
        f32* vel = (f32*)((u8*)self + 0x140);
        CVectorPad v;
        v.x = vel[0];
        v.y = vel[1];
        v.z = vel[2] - D_004CD110 * 0.008f;
        FUN_003562c0(self, &v);
        return;
    }

    if (D_006F2B50 == 0) {
        D_006F2B50 = 1;
        D_006F2B48 = 1.0f;
        D_006F2B44 = 0.0f;
        D_006F2B40 = 0.0f;
    }
    if (D_006F2B70 == 0) {
        D_006F2B70 = 1;
        D_006F2B68 = 1.0f;
        D_006F2B64 = 0.0f;
        D_006F2B60 = 0.0f;
    }

    CVectorPad end;
    end.x = self->m_matrix.pos.x - (self->m_matrix.at.x + self->m_matrix.at.x);
    end.y = self->m_matrix.pos.y - (self->m_matrix.at.y + self->m_matrix.at.y);
    end.z = self->m_matrix.pos.z - (self->m_matrix.at.z + self->m_matrix.at.z);

    struct {
        u8 pad00[0x20];
        CVectorPad normal;
    } colPoint;
    u8 colEnt[16];
    if (FUN_001908c0(&self->m_matrix.pos, &end, &colPoint, colEnt, 1, 0, 0, 0) == 0) {
        D_006F2B60 = 0.0f;
        D_006F2B64 = 0.0f;
        D_006F2B68 = 1.0f;
    } else {
        D_006F2B60 = colPoint.normal.x;
        D_006F2B64 = colPoint.normal.y;
        D_006F2B68 = colPoint.normal.z;
        D_006F2B6C = *(u32*)&colPoint.normal.pad;
    }

    f32 t = D_004CD110 * 0.5f;
    if (t < 0.05f) t = 0.05f;
    else if (t >= 0.8f) t = 0.8f;

    f32 invT = 1.0f - t;
    D_006F2B44 = invT * D_006F2B44 + t * D_006F2B64;
    D_006F2B48 = invT * D_006F2B48 + t * D_006F2B68;
    f32 nx = invT * D_006F2B40 + t * D_006F2B60;
    f32 lenSq = nx * nx + D_006F2B44 * D_006F2B44 + D_006F2B48 * D_006F2B48;
    if (lenSq < 0.1f) {
        D_006F2B40 = 0.0f;
        D_006F2B44 = 0.0f;
        D_006F2B48 = 1.0f;
    } else if (lenSq <= 0.0f) {
        D_006F2B40 = 1.0f;
    } else {
        f32 invLen = 1.0f / PhysSqrt(lenSq);
        D_006F2B48 *= invLen;
        D_006F2B40 = nx * invLen;
        D_006F2B44 *= invLen;
    }

    f32* vel = (f32*)((u8*)self + 0x140);
    CVectorPad newVel;
    newVel.x = vel[0] - D_004CD110 * (D_006F2B40 * 0.008f);
    newVel.y = vel[1] - D_004CD110 * (D_006F2B44 * 0.008f);
    newVel.z = vel[2] - D_004CD110 * (D_006F2B48 * 0.008f);
    FUN_003562c0(self, &newVel);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348128);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyFriction
void FUN_00348538(CPhysical* self) {
    f32* vel = (f32*)((u8*)self + 0x140);
    CVectorPad v;
    v.x = vel[0] + self->m_vecTurnSpeed.x;
    v.y = vel[1] + self->m_vecTurnSpeed.y;
    v.z = vel[2] + self->m_vecTurnSpeed.z;
    FUN_003562c0(self, &v);
    self->m_vecMoveSpeed.x += self->m_vecMoveFriction.x;
    self->m_vecMoveSpeed.y += self->m_vecMoveFriction.y;
    self->m_vecMoveSpeed.z += self->m_vecMoveFriction.z;
    self->m_vecTurnSpeed.x = 0.0f;
    self->m_vecTurnSpeed.y = 0.0f;
    self->m_vecTurnSpeed.z = 0.0f;
    self->m_vecTurnSpeed.pad = v.pad;
    self->m_vecMoveFriction.x = 0.0f;
    self->m_vecMoveFriction.y = 0.0f;
    self->m_vecMoveFriction.z = 0.0f;
    self->m_vecMoveFriction.pad = v.pad;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348538);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyAirResistance
void FUN_00348628(CPhysical* self) {
    f32 airRes = self->m_fAirResistance;
    f32* vel = (f32*)((u8*)self + 0x140);
    CVectorPad v;
    if (airRes > 0.1f) {
        f32 f = FUN_0044aa28(airRes, D_004CD110);
        v.x = f * vel[0];
        v.y = f * vel[1];
        v.z = f * vel[2];
        FUN_003562c0(self, &v);
        self->m_vecMoveSpeed.x *= f;
        self->m_vecMoveSpeed.y *= f;
        self->m_vecMoveSpeed.z *= f;
    } else {
        f32 speed = PhysSqrt(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        f32 f = FUN_0044aa28(1.0f - airRes * speed, D_004CD110);
        v.x = f * vel[0];
        v.y = f * vel[1];
        v.z = f * vel[2];
        FUN_003562c0(self, &v);
        self->m_vecMoveSpeed.x *= 0.99f;
        self->m_vecMoveSpeed.y *= 0.99f;
        self->m_vecMoveSpeed.z *= 0.99f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348628);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyFrictionMoveForce
void FUN_00348790(f32 jx, f32 jy, f32 jz, CPhysical* self) {
    f32 invMass = 1.0f / self->m_fMass;
    CVectorPad v;
    v.x = invMass * jx;
    v.y = invMass * jy;
    v.z = invMass * jz;
    self->m_vecTurnSpeed.x += v.x;
    self->m_vecTurnSpeed.y += v.y;
    self->m_vecTurnSpeed.z += v.z;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348790);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyFrictionTurnForce
void FUN_00348808(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, CPhysical* self) {
    f32* m = (f32*)self;
    f32 cx = self->m_vecCentreOfMass.x;
    f32 cy = self->m_vecCentreOfMass.y;
    f32 cz = self->m_vecCentreOfMass.z;
    px -= m[0] * cx + m[4] * cy + m[8] * cz;
    py -= m[1] * cx + m[5] * cy + m[9] * cz;
    pz -= m[2] * cx + m[6] * cy + m[10] * cz;

    f32 invTurnMass = 1.0f / self->m_fTurnMass;
    self->m_vecMoveFriction.x += invTurnMass * (py * jz - pz * jy);
    self->m_vecMoveFriction.y += invTurnMass * (-px * jz + pz * jx);
    self->m_vecMoveFriction.z += invTurnMass * (px * jy - py * jx);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348808);
#endif

#ifdef NON_MATCHING
// CPhysical::ProcessControl
void FUN_00348988(CPhysical* self) {
    u64 f = PhysEntFlags(self);
    if ((f & 0xE) != 6) {
        *(u64*)((u8*)self + 0xE8) &= ~0x10000000000ULL;
    }
    f &= 0xFFFFFFFDFFFD6FFFULL;
    *(u64*)((u8*)self + 0x48) = f;
    if (((((s64)(f << 28)) >> 32) & 0x1F) == 2) {
        return;
    }
    *((u8*)self + 0x136) = 0;
    *(u16*)((u8*)self + 0x132) = 0;
    *(u64*)((u8*)self + 0x48) = f & 0xFFFFFFFDFFED6FFFULL;
    self->m_fDamageImpulse = 0.0f;
    *(u32*)((u8*)self + 0x150) = 0;

    bool b = true;
    if (((f >> 52) & 1) == 0) {
        u64 pf2 = *(u64*)((u8*)self + 0x130);
        *(u64*)((u8*)self + 0x130) = pf2 & ~2ULL;
        if (((((s64)(pf2 << 31)) >> 32) & 1) != 0) {
            b = false;
        }
    } else {
        *(u64*)((u8*)self + 0x130) |= 2ULL;
    }

    u64 f2 = PhysEntFlags(self);
    if (((((s64)(f2 << 18)) >> 32) & 1) == 0 && b &&
        ((f2 & 0xE) == 8 || ((f2 & 0xE) == 6 && (((((s64)(f2 << 19)) >> 32) & 1) == 0)))) {
        f32* vel = (f32*)((u8*)self + 0x140);
        self->m_vecTurnFriction.x = (self->m_vecTurnFriction.x + vel[0]) * 0.5f;
        self->m_vecTurnFriction.y = (self->m_vecTurnFriction.y + vel[1]) * 0.5f;
        self->m_vecTurnFriction.z = (self->m_vecTurnFriction.z + vel[2]) * 0.5f;

        f32 avgTx = (self->m_vecMoveSpeedAvg.x + self->m_vecMoveSpeed.x) * 0.5f;
        f32 avgTy = (self->m_vecMoveSpeedAvg.y + self->m_vecMoveSpeed.y) * 0.5f;
        f32 avgTz = (self->m_vecMoveSpeedAvg.z + self->m_vecMoveSpeed.z) * 0.5f;
        self->m_vecMoveSpeedAvg.x = avgTx;
        self->m_vecMoveSpeedAvg.y = avgTy;
        self->m_vecMoveSpeedAvg.z = avgTz;

        if (((f2 >> 52) & 1) == 0) {
            f32 thresh = D_004CD110 * 0.003f * D_004CD110 * 0.003f;
            f32 mSq = self->m_vecTurnFriction.x * self->m_vecTurnFriction.x +
                      self->m_vecTurnFriction.y * self->m_vecTurnFriction.y +
                      self->m_vecTurnFriction.z * self->m_vecTurnFriction.z;
            if (mSq < thresh && (avgTx * avgTx + avgTy * avgTy + avgTz * avgTz) < thresh) {
                u8 cnt = *((u8*)self + 0x135) + 1;
                *((u8*)self + 0x135) = cnt;
                if (cnt > 10) {
                    *((u8*)self + 0x135) = 10;
                    *(u64*)((u8*)self + 0x48) |= 0x800ULL;
                    FUN_00356288(self, 0.0f, 0.0f, 0.0f);
                    self->m_vecTurnSpeed.x = 0.0f;
                    self->m_vecTurnSpeed.y = 0.0f;
                    self->m_vecTurnSpeed.z = 0.0f;
                    self->m_vecMoveSpeed.x = 0.0f;
                    self->m_vecMoveSpeed.y = 0.0f;
                    self->m_vecMoveSpeed.z = 0.0f;
                    self->m_vecMoveFriction.x = 0.0f;
                    self->m_vecMoveFriction.y = 0.0f;
                    self->m_vecMoveFriction.z = 0.0f;
                    return;
                }
            } else {
                *((u8*)self + 0x135) = 0;
            }
        } else {
            *((u8*)self + 0x135) = 0;
        }
    }

    FUN_00348128(self);
    FUN_00348538(self);
    FUN_00348628(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348988);
#endif

#ifdef NON_MATCHING
// CPhysical::ProcessShift
void FUN_00348d40(CPhysical* self) {
    typedef s32 (*VBoolFn)(CPhysical*);
    typedef void (*VVoidFn)(CPhysical*);

    self->m_fDistanceTravelled = 0.0f;
    *(u64*)((u8*)self + 0xE8) &= 0xFFFFAFFFFFFFFFFFULL;

    if (((((s64)(PhysEntFlags(self) << 23)) >> 32) & 1) == 0) {
        if (((VBoolFn)((void**)self->m_vtable)[0x60 / 4])(self) != 0) {
            *(f32*)((u8*)self + 0x148) = 0.0f;
            ((VVoidFn)((void**)self->m_vtable)[0x64 / 4])(self);
        }
        if (((((s64)(PhysEntFlags(self) << 23)) >> 32) & 1) == 0) {
            *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0xC000ULL) | 0x8000ULL;
            FUN_00347740(self);
            return;
        }
    }

    f32 savedDt = D_004CD110;
    u64 f = PhysEntFlags(self);
    if ((f & 0xE) == 0xE) {
        *(u64*)((u8*)self + 0x48) = (f & ~0xC000ULL) | 0x8000ULL;
        FUN_00347740(self);
        return;
    }

    if (((((s64)(f << 28)) >> 32) & 0x1F) == 2) {
        if (FUN_0034a2b8(self) != 0) {
            u64 f2 = PhysEntFlags(self);
            if (((((s64)(f2 << 28)) >> 32) & 0x1F) == 2) {
                *(u64*)((u8*)self + 0x48) = (f2 & ~0x1F0ULL) | 0x30ULL;
                if ((f2 & 0xE) == 4) {
                    FUN_0043b558(self);
                }
            }
        }
        *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0xC000ULL) | 0x8000ULL;
        FUN_00347740(self);
        return;
    }

    CMatrix savedMat = self->m_matrix;
    f32* vel = (f32*)((u8*)self + 0x140);
    CVectorPad savedVel;
    savedVel.x = vel[0];
    savedVel.y = vel[1];
    savedVel.z = vel[2];
    savedVel.pad = vel[3];

    bool doSubStep = false;
    u32 steps = 1;
    f32 savedElasticity = self->m_fElasticity;
    f32 stepDt = 0.0f;

    if ((f & 0xE) == 6) {
        f32 distSq = (savedVel.x * savedVel.x + savedVel.y * savedVel.y + savedVel.z * savedVel.z) * savedDt * savedDt;
        s32 pedFlag = FUN_0020c310(self);
        if (distSq >= 0.09f || pedFlag != 0) {
            f32 dist = PhysSqrt(distSq);
            if (pedFlag != 0 && *(u32*)((u8*)self + 0x514) != 0) {
                f32 s = FUN_0044a008((dist + dist) * 3.3333333f);
                steps = (u32)(s32)((s > 4.0f) ? s : 4.0f) & 0xFF;
            } else {
                f32 s = FUN_0044a008(dist * 3.3333333f);
                steps = (u32)(s32)((s > 2.0f) ? s : 2.0f) & 0xFF;
            }
            if (pedFlag != 0 && ((PhysEntFlags(self) >> 33) & 1) != 0) {
                steps = (steps & 0x7F) << 1;
            }
            stepDt = savedDt / (f32)steps;
            if (pedFlag == 0) {
                self->m_fElasticity *= D_004887BC;
            }
        }
    } else if ((f & 0xE) == 4) {
        f32 denom = ((f & 0x1F0) == 0) ? 0.3f : 0.4f;
        f32 speed = PhysSqrt(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
        steps = (u32)(s32)FUN_0044a008((speed * savedDt) / denom) & 0xFF;
        if (steps == 0) steps = 1;
        stepDt = savedDt / (f32)steps;
        if (steps > 2) {
            u8* colModel = *(u8**)(D_00486518[self->m_nModelIndex] + 0x14);
            f32* bmin = (f32*)(colModel + 0x10);
            f32* bmax = (f32*)(colModel + 0x20);
            f32 dy = (PhysFabs(vel[0] * self->m_matrix.up.x + vel[1] * self->m_matrix.up.y + vel[2] * self->m_matrix.up.z) * savedDt) / (bmax[1] - bmin[1]);
            f32 dx = (PhysFabs(vel[0] * self->m_matrix.right.x + vel[1] * self->m_matrix.right.y + vel[2] * self->m_matrix.right.z) * savedDt) / (bmax[0] - bmin[0]);
            f32 dz = (PhysFabs(vel[0] * self->m_matrix.at.x + vel[1] * self->m_matrix.at.y + vel[2] * self->m_matrix.at.z) * savedDt) / (bmax[2] - bmin[2]);
            f32 m = (dy < dx) ? dx : dy;
            if (m < dz) m = dz;
            if (FUN_003e6938(self) == 2) {
                m *= 1.5f;
            }
            if (m < 1.0f) {
                doSubStep = true;
            }
        }
    } else if ((f & 0xE) == 8 && *((s8*)self + 0x1DC) != 3) {
        s8 type8 = *((s8*)self + 0x1DA);
        f32 speedSq = 0.0f;
        f32 scale = 3.3333333f;
        f32 minDistSq = 0.09f;
        bool useScale = true;
        if (type8 == 1) {
            u8* colModel = *(u8**)(D_00486518[self->m_nModelIndex] + 0x14);
            f32 zMax = *(f32*)(colModel + 0x28);
            f32 zMin = *(f32*)(colModel + 0x18);
            f32 tx = self->m_vecMoveSpeed.x + self->m_vecMoveSpeedAvg.x;
            f32 ty = self->m_vecMoveSpeed.y + self->m_vecMoveSpeedAvg.y;
            f32 tz = self->m_vecMoveSpeed.z + self->m_vecMoveSpeedAvg.z;

            f32 azx = self->m_matrix.at.x * zMax, azy = self->m_matrix.at.y * zMax, azz = self->m_matrix.at.z * zMax;
            f32 v1x = (ty * azz - tz * azy) + vel[0] + self->m_vecTurnSpeed.x;
            f32 v1y = (-tx * azz + tz * azx) + vel[1] + self->m_vecTurnSpeed.y;
            f32 v1z = (tx * azy - ty * azx) + vel[2] + self->m_vecTurnSpeed.z;
            f32 d1 = v1x * v1x + v1y * v1y + v1z * v1z;

            f32 bzx = self->m_matrix.at.x * zMin, bzy = self->m_matrix.at.y * zMin, bzz = self->m_matrix.at.z * zMin;
            f32 v2x = (ty * bzz - tz * bzy) + vel[0] + self->m_vecTurnSpeed.x;
            f32 v2y = (-tx * bzz + tz * bzx) + vel[1] + self->m_vecTurnSpeed.y;
            f32 v2z = (tx * bzy - ty * bzx) + vel[2] + self->m_vecTurnSpeed.z;
            f32 d2 = v2x * v2x + v2y * v2y + v2z * v2z;
            speedSq = (d1 < d2) ? d2 : d1;
        } else if (type8 == 5) {
            speedSq = vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2];
            minDistSq = 0.009000001f;
            scale = 11.111111f;
        } else if (type8 == 2 || type8 == 4) {
            speedSq = vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2];
            minDistSq = 0.0225f;
            scale = 6.6666665f;
        } else {
            speedSq = vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2];
        }
        (void)useScale;
        f32 distSq = speedSq * savedDt * savedDt;
        if (distSq >= minDistSq) {
            steps = (u32)(s32)FUN_0044a008(PhysSqrt(distSq) * scale) & 0xFF;
            stepDt = savedDt / (f32)steps;
        }
    }

    if (doSubStep) {
        ((VVoidFn)((void**)self->m_vtable)[0x64 / 4])(self);
        ((VVoidFn)((void**)self->m_vtable)[0x68 / 4])(self);
        u64 cf = PhysEntFlags(self);
        *(u64*)((u8*)self + 0x48) = cf & ~0x200ULL;
        *(u64*)((u8*)self + 0xE8) = (*(u64*)((u8*)self + 0xE8) & 0xFFFFAFFFFFFFFFFFULL) | 0x800000000000ULL;
        u64 savedFlag9 = (cf >> 9) & 1;
        OrthonormalizeMatrix(&self->m_matrix);
        if (FUN_0034a220(self) != 0) {
            *(u64*)((u8*)self + 0x48) = (*(u64*)((u8*)self + 0x48) & ~0x200ULL) | (savedFlag9 << 9);
            *(u64*)((u8*)self + 0xE8) &= ~0x800000000000ULL;
            self->m_matrix = savedMat;
            SyncRwMatrix(self);
            FUN_003562c0(self, &savedVel);
            if ((PhysEntFlags(self) & 0xE) == 4 && (*(u64*)((u8*)self + 0x260) & 0x10000000000ULL) != 0) {
                self->m_fElasticity *= D_004887C0;
            }
            goto L_substep_loop;
        }
        u64 cf2 = PhysEntFlags(self);
        *(u64*)((u8*)self + 0xE8) &= ~0x800000000000ULL;
        *(u64*)((u8*)self + 0x48) = (cf2 & ~0x200ULL) | (savedFlag9 << 9);
        if ((cf2 & 0xE) == 4) {
            *(u64*)((u8*)self + 0x268) |= 0x10ULL;
        }
        goto L_done_success;
    }

L_substep_loop:
    if (steps >= 2) {
        for (u32 step = 1; step < steps; step++) {
            D_004CD110 = (f32)step * stepDt;
            ((VVoidFn)((void**)self->m_vtable)[0x64 / 4])(self);
            ((VVoidFn)((void**)self->m_vtable)[0x68 / 4])(self);
            s32 hit = FUN_0034a220(self);
            D_004CD110 = savedDt;
            if (hit != 0) {
                if ((PhysEntFlags(self) & 0xE) == 6 && vel[2] == 0.0f &&
                    (((*(s64*)((u8*)self + 0x1C8) << 31) >> 32) & 1) == 0 &&
                    (*(u32*)((u8*)self + 0x1C8) & 1) != 0) {
                    savedMat.pos.z = self->m_matrix.pos.z;
                }
                self->m_matrix = savedMat;
                SyncRwMatrix(self);
                self->m_fElasticity = savedElasticity;
                return;
            }
            if ((PhysEntFlags(self) & 0xE) == 6 && vel[2] == 0.0f &&
                (((*(s64*)((u8*)self + 0x1C8) << 31) >> 32) & 1) == 0 &&
                (*(u32*)((u8*)self + 0x1C8) & 1) != 0) {
                savedMat.pos.z = self->m_matrix.pos.z;
            }
            self->m_matrix = savedMat;
            SyncRwMatrix(self);
            if ((PhysEntFlags(self) & 0xE) == 4) {
                f32* p = (f32*)self;
                f32 v354 = p[0xD5];
                if (v354 == 0.0f || *(u32*)&p[0xD5] == 9) {
                    for (u32 i = 0; i < 4; i++) p[0x19C + i] = 1.0f;
                } else if (*(u32*)&p[0xD5] == 6 || *(u32*)&p[0xD5] == 8) {
                    for (u32 i = 0; i < 4; i++) p[0x150 + i] = 1.0f;
                }
            }
        }
    }

    ((VVoidFn)((void**)self->m_vtable)[0x64 / 4])(self);
    ((VVoidFn)((void**)self->m_vtable)[0x68 / 4])(self);
    *(u64*)((u8*)self + 0xE8) &= 0xFFFFAFFFFFFFFFFFULL;
    OrthonormalizeMatrix(&self->m_matrix);

    {
        bool checkCol = true;
        if (vel[0] == 0.0f && vel[1] == 0.0f && vel[2] == 0.0f &&
            self->m_vecMoveSpeed.x == 0.0f && self->m_vecMoveSpeed.y == 0.0f && self->m_vecMoveSpeed.z == 0.0f) {
            u64 curF = PhysEntFlags(self);
            if (((((s64)(curF << 28)) >> 32) & 0x1F) != 0) {
                if ((curF & 0xE) == 4 && (*(u64*)((u8*)self + 0x268) & 0x2000ULL) != 0) {
                    checkCol = true;
                } else if ((curF & 0xE) != 6 || FUN_0020c310(self) == 0) {
                    checkCol = false;
                }
            }
        }
        if (checkCol) {
            if ((PhysEntFlags(self) & 0xE) == 4) {
                *(u64*)((u8*)self + 0x268) |= 0x10ULL;
            }
            if (FUN_0034a220(self) != 0) {
                self->m_matrix = savedMat;
                SyncRwMatrix(self);
                self->m_fElasticity = savedElasticity;
                return;
            }
        }
    }

L_done_success:
    *(u64*)((u8*)self + 0xE8) &= 0xFFFFE7FFFFFFFFFFULL;
    *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0xC000ULL) | 0x8000ULL;
    self->m_fElasticity = savedElasticity;
    {
        f32 dx = self->m_matrix.pos.x - savedMat.pos.x;
        f32 dy = self->m_matrix.pos.y - savedMat.pos.y;
        f32 dz = self->m_matrix.pos.z - savedMat.pos.z;
        self->m_fDistanceTravelled = PhysSqrt(dx * dx + dy * dy + dz * dz);
    }
    FUN_00347740(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348d40);
#endif

#ifdef NON_MATCHING
// CPhysical::ProcessCollision
s32 FUN_0034a220(CPhysical* self) {
    *(u64*)((u8*)self + 0x48) &= ~0x400ULL;
    u16 next = D_00486468 + 1;
    if (D_00486468 > 0xFFFE) {
        FUN_001943b8();
        next = 1;
    }
    D_00486468 = next;
    CEntryInfoNode* entry = self->m_pEntryInfoList;
    if (entry == NULL) {
        return 0;
    }
    while (true) {
        if (FUN_0034fd60(self, (CEntity*)entry->m_pSector) != 0) {
            return 1;
        }
        entry = entry->m_pNext;
        if (entry == NULL) {
            return 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_0034a220);
#endif

#ifdef NON_MATCHING
// CPhysical::ProcessShift / CheckCollisionAlt
s32 FUN_0034a2b8(CPhysical* self) {
    *(u64*)((u8*)self + 0x48) &= ~0x400ULL;
    u16 next = D_00486468 + 1;
    if (D_00486468 > 0xFFFE) {
        FUN_001943b8();
        next = 1;
    }
    D_00486468 = next;
    CEntryInfoNode* entry = self->m_pEntryInfoList;
    if (entry == NULL) {
        return 0;
    }
    while (true) {
        if (FUN_00354dd8(self, (CEntity*)entry->m_pSector) != 0) {
            return 1;
        }
        entry = entry->m_pNext;
        if (entry == NULL) {
            return 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_0034a2b8);
#endif

#ifdef NON_MATCHING
// CPhysical::ProcessCollision
void FUN_0034a350(CPhysical* self) {
    typedef void (*VVoidFn)(CPhysical*);
    self->m_fDistanceTravelled = 0.0f;
    u64 f = PhysEntFlags(self);
    if (((((s64)(f << 28)) >> 32) & 0x1F) == 2) {
        *(u64*)((u8*)self + 0x48) = (f & ~0xC000ULL) | 0x8000ULL;
        FUN_00347740(self);
        return;
    }

    f32* vel = (f32*)((u8*)self + 0x140);
    if (((f >> 33) & 1) != 0 &&
        (((f & 0xE) == 6 && (*(u32*)((u8*)self + 0x514) == 0 || (*(u64*)(*(u32*)((u8*)self + 0x514) + 0xE8) & 0xC00000000ULL) != 0x400000000ULL)) ||
         D_004CD2D5 != 0)) {
        f32 damp = FUN_0044aa28(D_004887C4, D_004CD110);
        CVectorPad v;
        v.x = damp * vel[0];
        v.y = damp * vel[1];
        v.z = damp * vel[2];
        FUN_003562c0(self, &v);
        f32 damp2 = FUN_0044aa28(D_004887C4, D_004CD110);
        self->m_vecMoveSpeed.x *= damp2;
        self->m_vecMoveSpeed.y *= damp2;
        self->m_vecMoveSpeed.z *= damp2;
    }

    CMatrix savedMat = self->m_matrix;
    ((VVoidFn)((void**)self->m_vtable)[0x64 / 4])(self);
    ((VVoidFn)((void**)self->m_vtable)[0x68 / 4])(self);
    OrthonormalizeMatrix(&self->m_matrix);

    if (D_00486468 < 0xFFFF) {
        D_00486468++;
    } else {
        FUN_001943b8();
        D_00486468 = 1;
    }

    bool anyHit = false;
    if ((PhysEntFlags(self) & 0xE) == 4) {
        *(u64*)((u8*)self + 0xE8) |= 0x400000000000ULL;
    }
    for (CEntryInfoNode* entry = self->m_pEntryInfoList; entry != NULL; entry = entry->m_pNext) {
        if (FUN_003537e0(self, (CEntity*)entry->m_pSector) != 0) {
            anyHit = true;
        }
    }
    *(u64*)((u8*)self + 0xE8) &= ~0x400000000000ULL;

    if (anyHit) {
        u16 next = D_00486468 + 1;
        if (D_00486468 == 0xFFFF) {
            FUN_001943b8();
            next = 1;
        }
        D_00486468 = next;
        bool colHit = false;
        for (CEntryInfoNode* entry = self->m_pEntryInfoList; entry != NULL; entry = entry->m_pNext) {
            if (FUN_0034fd60(self, (CEntity*)entry->m_pSector) != 0) {
                colHit = true;
                if (D_004CD2D5 == 0) {
                    break;
                }
            }
        }
        if (colHit) {
            self->m_matrix = savedMat;
            SyncRwMatrix(self);
            return;
        }
    }

    *(u64*)((u8*)self + 0x48) = (PhysEntFlags(self) & ~0xC000ULL) | 0x8000ULL;
    {
        f32 dx = self->m_matrix.pos.x - savedMat.pos.x;
        f32 dy = self->m_matrix.pos.y - savedMat.pos.y;
        f32 dz = self->m_matrix.pos.z - savedMat.pos.z;
        self->m_fDistanceTravelled = PhysSqrt(dx * dx + dy * dy + dz * dz);
    }
    FUN_00347740(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_0034a350);
#endif

// CPhysical::AddCollisionRecord_Treadable
void FUN_0034a8e8(CPhysical* self, CEntity* ent) {
    if (ent->IsBuilding()) {
        typedef void (*VFn)(CEntity*);
        ((VFn)((void**)ent->m_vtable)[0x60 / 4])(ent);
    }
}

#ifdef NON_MATCHING
// CPhysical::AddCollisionRecord
void FUN_0034a930(CPhysical* self, CEntity* ent) {
    FUN_0034a8e8(self, ent);
    *(u64*)((u8*)self + 0x48) |= 0x100000ULL;
    *(u64*)((u8*)ent + 0x48) |= 0x100000ULL;
    *(f32*)((u8*)self + 0x68) = D_004CD104;

    if ((PhysEntFlags(self) & 0xE) == 4 && (PhysEntFlags(ent) & 0xE) == 4) {
        if (*(s16*)((u8*)self + 0x22E) == -1) {
            *(s16*)((u8*)self + 0x22E) = 15000;
        }
        if (*(s16*)((u8*)ent + 0x22E) == -1) {
            *(s16*)((u8*)ent + 0x22E) = 15000;
        }
    }

    if (self->m_bFlag16) {
        u8 count = *((u8*)self + 0x136);
        for (s32 i = 0; i < (s32)count; i++) {
            if (self->m_aCollisionRecords[i] == ent) {
                return;
            }
        }
        if (count < PHYSICAL_MAX_COLLISIONRECORDS) {
            self->m_aCollisionRecords[count] = ent;
            *((u8*)self + 0x136) = count + 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_0034a930);
#endif

#ifdef NON_MATCHING
// CPhysical::GetHasCollidedWith
s32 FUN_0034aa58(CPhysical* self, CEntity* ent) {
    if (!self->m_bFlag16) {
        return 0;
    }
    u8 count = *((u8*)self + 0x136);
    for (s32 i = 0; i < (s32)count; i++) {
        if (self->m_aCollisionRecords[i] == ent) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_0034aa58);
#endif

#ifdef NON_MATCHING
// CPhysical::ApplyTurnSpeed
void func_0034AAB0(CPhysical* self) {
    if ((PhysFlags64(self) & 0xC000000000000000ULL) != 0) {
        self->m_vecMoveSpeed.x = 0.0f;
        self->m_vecMoveSpeed.y = 0.0f;
        self->m_vecMoveSpeed.z = 0.0f;
        return;
    }
    if (self->m_vecMoveSpeed.x == 0.0f &&
        self->m_vecMoveSpeed.y == 0.0f &&
        self->m_vecMoveSpeed.z == 0.0f) {
        return;
    }
    f32 dt = D_004CD110;
    CVectorPad d;
    d.x = dt * self->m_vecMoveSpeed.x;
    d.y = dt * self->m_vecMoveSpeed.y;
    d.z = dt * self->m_vecMoveSpeed.z;

    f32 rx = self->m_matrix.right.x;
    f32 ry = self->m_matrix.right.y;
    f32 rz = self->m_matrix.right.z;
    self->m_matrix.right.x = rx + (d.y * rz - d.z * ry);
    self->m_matrix.right.y = ry + (-d.x * rz + d.z * rx);
    self->m_matrix.right.z = rz + (d.x * ry - d.y * rx);

    f32 ux = self->m_matrix.up.x;
    f32 uy = self->m_matrix.up.y;
    f32 uz = self->m_matrix.up.z;
    self->m_matrix.up.x = ux + (d.y * uz - d.z * uy);
    self->m_matrix.up.y = uy + (-d.x * uz + d.z * ux);
    self->m_matrix.up.z = uz + (d.x * uy - d.y * ux);

    f32 ax = self->m_matrix.at.x;
    f32 ay = self->m_matrix.at.y;
    f32 az = self->m_matrix.at.z;
    self->m_matrix.at.x = ax + (d.y * az - d.z * ay);
    self->m_matrix.at.y = ay + (-d.x * az + d.z * ax);
    self->m_matrix.at.z = az + (d.x * ay - d.y * ax);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", func_0034AAB0);
#endif

}
