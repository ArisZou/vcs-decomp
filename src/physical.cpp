#include "CPhysical.h"
#include "CAutomobile.h"
#include "CBike.h"
#include "CCollision.h"
#include "CModelInfo.h"
#include "CObject.h"
#include "CPed.h"
#include "CRect.h"
#include "CWorld.h"

extern "C" {
#ifndef NON_MATCHING
    extern CPtrNodeDoubleLink* D_004E4AA0;
#endif
    extern void* D_00490FF8;
    extern u8 gScriptNetContext[] __asm__("D_006EDEC0");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u16 ms_nCurrentScanCode __asm__("D_00486468");
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern s32 D_00487A6C;
    extern u8 D_004CD2D5;
    extern f32 D_004887BC;
    extern f32 D_004887C0;
    extern f32 D_004887C4;

    extern s32 D_006F2B50;
    extern CVectorPad D_006F2B40;
    extern s32 D_006F2B70;
    extern CVectorPad D_006F2B60;

    void ClearPoolList(void* list) __asm__("FUN_00272ba8");
    void FUN_003c22e0(void* self);
    void CEntity_Destroy(void* self, s32 inChrg) __asm__("FUN_003c26a0");
    void SetFrictionMoveSpeed(CPhysical* self, CVectorPad* v) __asm__("FUN_003562c0");
    void CWorld_ClearScanCodes(void) __asm__("FUN_001943b8");
    void CRect_Ctor(CRect* r) __asm__("FUN_002bf1a8");
    s32 FUN_0034fd60(CPhysical* self, CEntity* other);
    s32 FUN_00354dd8(CPhysical* self, CEntity* other);
    s32 FUN_003537e0(CPhysical* self, CEntity* other);
    s32 CWorld_ProcessLineOfSight(void* start, void* end, void* colPoint, void* colEnt, s32 b, s32 v, s32 p, s32 o) __asm__("FUN_001908c0");
    f32 PowF(f32 base, f32 exp) __asm__("FUN_0044aa28");
    f32 ceilf(f32 x) __asm__("FUN_0044a008");
    s32 IsPedPlayer(CPhysical* self) __asm__("FUN_0020c310");
    s32 GetVehicleAppearance(CPhysical* self) __asm__("FUN_003e6938");
    s32 FUN_0034a220(CPhysical* self);
    s32 FUN_0034a2b8(CPhysical* self);
    void CCarCtrl_SwitchVehicleToRealPhysics(CPhysical* self) __asm__("FUN_0043b558");
}

static inline u64 PhysEntFlags(CEntity* entity) {
    return entity->m_nFlags;
}

static inline u64 PhysFlags64(CPhysical* physical) {
    return physical->m_nPhysicalFlags;
}

#ifdef NON_MATCHING
struct CollisionAudioTreeNode {
    u8 m_pad00[0x08];
    CollisionAudioTreeNode* m_pLeft;   // 0x08
    CollisionAudioTreeNode* m_pRight;  // 0x0C
    u32 m_nKey;                        // 0x10
    void* m_pValue;                    // 0x14
};

struct CollisionAudioTree {
    u8 m_pad00[0x04];
    CollisionAudioTreeNode* m_pRoot;   // 0x04
};

struct PhysicalAudioEntity {
    u8 m_pad00[0x80];
    u32 m_nStatus;                     // 0x80
    void** m_vtable;                   // 0x84
};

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

static inline CPtrListDoubleLink* PhysGetSectorList(CSector* sector, u32 type, bool isMid,
                                                    bool separateOverlapDummyList) {
    if (isMid) {
        switch (type) {
        case 2: return &sector->m_vehicles;
        case 3: return &sector->m_peds;
        case 4: return &sector->m_objects;
        case 5: return &sector->m_unk14;
        case 7: return &sector->m_unk08;
        default: return NULL;
        }
    } else {
        switch (type) {
        case 2: return &sector->m_vehiclesOverlap;
        case 3: return &sector->m_pedsOverlap;
        case 4: return &sector->m_objectsOverlap;
        case 5: return separateOverlapDummyList ? &sector->m_unk18 : &sector->m_unk14;
        case 7: return &sector->m_unk08;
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
} // extern "C"
CPhysical::CPhysical() {
    m_pEntryInfoList = NULL;
    m_vtable = &D_00490FF8;
    m_fTurnMass = 0.1f;
    m_fForceMultiplier = 1.0f;
    m_fMass = 0.1f;
    m_fBuoyancy = -1.0f;
    SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);

    m_vecMoveSpeed.x = 0.0f;
    m_vecMoveSpeed.y = 0.0f;
    m_vecMoveSpeed.z = 0.0f;
    m_vecTurnSpeed.x = 0.0f;
    m_vecTurnSpeed.y = 0.0f;
    m_vecTurnSpeed.z = 0.0f;
    m_vecMoveFriction.x = 0.0f;
    m_vecMoveFriction.y = 0.0f;
    m_vecMoveFriction.z = 0.0f;
    m_vecTurnFriction.x = 0.0f;
    m_vecTurnFriction.y = 0.0f;
    m_vecTurnFriction.z = 0.0f;
    m_vecMoveSpeedAvg.x = 0.0f;
    m_vecMoveSpeedAvg.y = 0.0f;
    m_vecMoveSpeedAvg.z = 0.0f;

    m_pMovingListNode = NULL;
    m_nStaticFrames = 0;
    m_nCollisionRecords = 0;
    for (u32 i = 0; i < PHYSICAL_MAX_COLLISIONRECORDS; i++) {
        m_aCollisionRecords[i] = NULL;
    }

    m_fDamageImpulse = 0.0f;
    m_nPhysicalFlags &= 0xFF7F3FFFFFFFFFFFULL;
    m_nDamagePieceType = 0;
    m_vecCentreOfMass.x = 0.0f;
    m_pDamageEntity = NULL;
    m_vecCentreOfMass.y = 0.0f;
    m_vecCentreOfMass.z = 0.0f;
    m_audioEntityId = -5;
    m_phys_unused1 = 100.0f;
    m_nPhysicalFlags2 |= 1ULL;
    m_bFlag9 = true;

    m_vecTurnSpeedAvg.x = 0.0f;
    m_vecTurnSpeedAvg.y = 0.0f;
    m_vecTurnSpeedAvg.z = 0.0f;
    m_fDistanceTravelled = 0.0f;
    m_phys_unused2 = 0;
    m_nZoneLevel = 0;
    m_nUnk154 = 0;
    m_nPhysicalFlags2 &= ~2ULL;
    m_nPhysicalFlags = (m_nPhysicalFlags & 0x3BF7C2F2FFFFFFFFULL) | 0x200000000ULL;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00346d08);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::Destroy(s32 inChrg) {
    m_vtable = &D_00490FF8;

    CollisionAudioTree* tree = *reinterpret_cast<CollisionAudioTree**>(gScriptNetContext + 0x7C);
    CollisionAudioTreeNode* treeSentinel = reinterpret_cast<CollisionAudioTreeNode*>(tree);
    CollisionAudioTreeNode* node = tree->m_pRoot;
    CollisionAudioTreeNode* best = treeSentinel;
    u32 key = reinterpret_cast<u32>(this);
    if (node != NULL) {
        u32 nodeKey = node->m_nKey;
        while (true) {
            CollisionAudioTreeNode* next;
            if (nodeKey < key) {
                next = node->m_pRight;
            } else {
                next = node->m_pLeft;
                best = node;
            }
            if (next == NULL) {
                break;
            }
            nodeKey = next->m_nKey;
            node = next;
        }
    }
    CollisionAudioTreeNode* found = treeSentinel;
    if (best != treeSentinel && best->m_nKey <= key) {
        found = best;
    }
    PhysicalAudioEntity* audio = (found == treeSentinel)
                                     ? NULL
                                     : static_cast<PhysicalAudioEntity*>(found->m_pValue);
    if (audio != NULL) {
        audio->m_nStatus = 0;
        typedef void (*AudioFn)(PhysicalAudioEntity*, s32);
        ((AudioFn)audio->m_vtable[0x10 / 4])(audio, 3);
    }
    ClearPoolList(&m_pEntryInfoList);
    CEntity_Destroy(this, inChrg);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_003470f0);
#endif

#ifdef NON_MATCHING
} // extern "C"
CRect CPhysical::GetBoundRect() {
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    const CVector& center = colModel->m_boundSphere.m_vecCenter;
    f32 x = m_matrix.right.x * center.x + m_matrix.up.x * center.y +
            m_matrix.at.x * center.z + m_matrix.pos.x;
    f32 y = m_matrix.right.y * center.x + m_matrix.up.y * center.y +
            m_matrix.at.y * center.z + m_matrix.pos.y;
    f32 radius = colModel->m_boundSphere.m_fRadius;

    CRect result;
    CRect_Ctor(&result);
    result.left = x - radius;
    result.top = y + radius;
    result.right = x + radius;
    result.bottom = y - radius;
    return result;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_003471d8);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::Add() {
    s32 xstart, xend, xmid, ystart, yend, ymid;
    PhysGetSectorBounds(this, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CPtrListDoubleLink* list = PhysGetSectorList(sector, m_nFlags1_3,
                                                         x == xmid && y == ymid, false);
            CPtrNodeDoubleLink* node = static_cast<CPtrNodeDoubleLink*>(CPtrNodeDoubleLink::operator new(sizeof(CPtrNodeDoubleLink)));
            node->pItem = this;
            node->pNext = NULL;
            node->pPrev = list->m_pNode;
            if (list->m_pNode != NULL) {
                list->m_pNode->pNext = node;
            }
            list->m_pNode = node;

            CEntryInfoNode* entry = static_cast<CEntryInfoNode*>(CEntryInfoNode::operator new(sizeof(CEntryInfoNode)));
            entry->m_pList = list;
            entry->m_pNode = node;
            entry->m_pSector = sector;
            entry->m_pPrevious = NULL;
            entry->m_pNext = m_pEntryInfoList;
            if (m_pEntryInfoList != NULL) {
                m_pEntryInfoList->m_pPrevious = entry;
            }
            m_pEntryInfoList = entry;
        }
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347348);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::Remove() {
    CEntryInfoNode* entry = m_pEntryInfoList;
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
            CPtrNodeDoubleLink::operator delete(node);
        }

        CEntryInfoNode* cur = entry;
        entry = entry->m_pNext;
        if (m_pEntryInfoList == cur) {
            m_pEntryInfoList = cur->m_pNext;
        }
        if (cur->m_pPrevious != NULL) {
            cur->m_pPrevious->m_pNext = cur->m_pNext;
        }
        if (cur->m_pNext != NULL) {
            cur->m_pNext->m_pPrevious = cur->m_pPrevious;
        }
        CEntryInfoNode::operator delete(cur);
    }
}
extern "C" {
#else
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
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
} // extern "C"
void CPhysical::RemoveAndAdd() {
    CEntryInfoNode* entry = m_pEntryInfoList;
    s32 xstart, xend, xmid, ystart, yend, ymid;
    PhysGetSectorBounds(this, &xstart, &xend, &xmid, &ystart, &yend, &ymid);

    for (s32 y = ystart; y <= yend; y++) {
        for (s32 x = xstart; x <= xend; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CPtrListDoubleLink* list = PhysGetSectorList(sector, m_nFlags1_3,
                                                         x == xmid && y == ymid, true);
            if (entry == NULL) {
                CPtrNodeDoubleLink* node = static_cast<CPtrNodeDoubleLink*>(CPtrNodeDoubleLink::operator new(sizeof(CPtrNodeDoubleLink)));
                node->pItem = this;
                node->pNext = NULL;
                node->pPrev = list->m_pNode;
                if (list->m_pNode != NULL) {
                    list->m_pNode->pNext = node;
                }
                list->m_pNode = node;

                CEntryInfoNode* newEntry = static_cast<CEntryInfoNode*>(CEntryInfoNode::operator new(sizeof(CEntryInfoNode)));
                newEntry->m_pList = list;
                newEntry->m_pNode = node;
                newEntry->m_pSector = sector;
                newEntry->m_pPrevious = NULL;
                newEntry->m_pNext = m_pEntryInfoList;
                if (m_pEntryInfoList != NULL) {
                    m_pEntryInfoList->m_pPrevious = newEntry;
                }
                m_pEntryInfoList = newEntry;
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
                entry->m_pSector = sector;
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
            CPtrNodeDoubleLink::operator delete(node);
        }
        CEntryInfoNode* cur = entry;
        entry = entry->m_pNext;
        if (m_pEntryInfoList == cur) {
            m_pEntryInfoList = cur->m_pNext;
        }
        if (cur->m_pPrevious != NULL) {
            cur->m_pPrevious->m_pNext = cur->m_pNext;
        }
        if (cur->m_pNext != NULL) {
            cur->m_pNext->m_pPrevious = cur->m_pPrevious;
        }
        CEntryInfoNode::operator delete(cur);
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347740);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::AddToMovingList() {
    if (m_pMovingListNode == NULL && (m_nFlags & 0x80000000000ULL) == 0) {
        CPtrNodeDoubleLink* node = static_cast<CPtrNodeDoubleLink*>(CPtrNodeDoubleLink::operator new(sizeof(CPtrNodeDoubleLink)));
        node->pItem = this;
        m_pMovingListNode = node;
        node->pNext = NULL;
        CPtrNodeDoubleLink*& list = CWorld::ms_listMovingEntityPtrs;
        node->pPrev = list;
        if (list != NULL) {
            list->pNext = node;
        }
        list = node;
    }
}
extern "C" {
#else
// CPhysical::AddToMovingList
void FUN_00347c28(CPhysical* self) {
    if (*(CPtrNodeDoubleLink**)((u8*)self + 0xE8) == NULL &&
        (PhysEntFlags(self) & 0x80000000000ULL) == 0) {
        CPtrNodeDoubleLink* node = FUN_0010b548(sizeof(CPtrNodeDoubleLink));
        node->pItem = self;
        *(CPtrNodeDoubleLink**)((u8*)self + 0xE8) = node;
        node->pNext = NULL;
        CPtrNodeDoubleLink*& list = D_004E4AA0;
        node->pPrev = list;
        if (list != NULL) {
            list->pNext = node;
        }
        list = node;
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::RemoveFromMovingList() {
    CPtrNodeDoubleLink* node = m_pMovingListNode;
    if (node != NULL) {
        if (CWorld::ms_listMovingEntityPtrs == node) {
            CWorld::ms_listMovingEntityPtrs = node->pPrev;
        }
        if (node->pNext != NULL) {
            node->pNext->pPrev = node->pPrev;
        }
        if (node->pPrev != NULL) {
            node->pPrev->pNext = node->pNext;
        }
        CPtrNodeDoubleLink::operator delete(m_pMovingListNode);
        m_pMovingListNode = NULL;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347ca0);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::ApplyMoveForce(f32 jx, f32 jy, f32 jz) {
    f32 invMass = 1.0f / m_fMass;
    CVectorPad v;
    v.x = m_vecFrictionMoveSpeed.x + invMass * jx;
    v.y = m_vecFrictionMoveSpeed.y + invMass * jy;
    v.z = m_vecFrictionMoveSpeed.z + invMass * jz;
    SetFrictionMoveSpeed(v);

    f32 vx = m_vecFrictionMoveSpeed.x;
    f32 vy = m_vecFrictionMoveSpeed.y;
    f32 vz = m_vecFrictionMoveSpeed.z;
    v.pad = m_vecFrictionMoveSpeed.pad;
    v.x = (vx < -4.0f) ? -4.0f : ((vx >= 4.0f) ? 4.0f : vx);
    v.y = (vy < -4.0f) ? -4.0f : ((vy >= 4.0f) ? 4.0f : vy);
    v.z = (vz < -4.0f) ? -4.0f : ((vz >= 4.0f) ? 4.0f : vz);
    SetFrictionMoveSpeed(v);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347d20);
#endif

#ifdef NON_MATCHING
void CPhysical::ApplyTurnForce(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz) {
    const CVectorPad& com = CentreOfMass();
    f32 comX = m_matrix.right.x * com.x + m_matrix.up.x * com.y + m_matrix.at.x * com.z;
    f32 comY = m_matrix.right.y * com.x + m_matrix.up.y * com.y + m_matrix.at.y * com.z;
    f32 comZ = m_matrix.right.z * com.x + m_matrix.up.z * com.y + m_matrix.at.z * com.z;

    px -= comX;
    py -= comY;
    pz -= comZ;

    f32 invTurnMass = 1.0f / m_fTurnMass;
    m_vecMoveSpeed.x += invTurnMass * (py * jz - pz * jy);
    m_vecMoveSpeed.y += invTurnMass * (-px * jz + pz * jx);
    m_vecMoveSpeed.z += invTurnMass * (px * jy - py * jx);

    f32 tx = m_vecMoveSpeed.x;
    f32 ty = m_vecMoveSpeed.y;
    f32 tz = m_vecMoveSpeed.z;
    m_vecMoveSpeed.x = (tx < -4.0f) ? -4.0f : ((tx >= 4.0f) ? 4.0f : tx);
    m_vecMoveSpeed.y = (ty < -4.0f) ? -4.0f : ((ty >= 4.0f) ? 4.0f : ty);
    m_vecMoveSpeed.z = (tz < -4.0f) ? -4.0f : ((tz >= 4.0f) ? 4.0f : tz);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00347e78);
#endif

#ifdef NON_MATCHING
void CPhysical::ApplyMoveSpeedBase() {
    if ((PhysFlags64(this) & 0xC000000000000000ULL) != 0) {
        SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
    } else {
        f32 dt = ms_fTimeStep;
        m_matrix.pos.x += m_vecFrictionMoveSpeed.x * dt;
        m_matrix.pos.y += m_vecFrictionMoveSpeed.y * dt;
        m_matrix.pos.z += m_vecFrictionMoveSpeed.z * dt;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348098);
#endif

#ifdef NON_MATCHING
void CPhysical::ApplyGravity() {
    if (!m_bAffectedByGravity) {
        return;
    }

    if (D_00487A6C == 0 || FindPlayerVehicle() != this) {
        CVectorPad v;
        v.x = m_vecFrictionMoveSpeed.x;
        v.y = m_vecFrictionMoveSpeed.y;
        v.z = m_vecFrictionMoveSpeed.z - ms_fTimeStep * 0.008f;
        SetFrictionMoveSpeed(v);
        return;
    }

    if (D_006F2B50 == 0) {
        D_006F2B50 = 1;
        D_006F2B40.x = 0.0f;
        D_006F2B40.y = 0.0f;
        D_006F2B40.z = 1.0f;
    }
    if (D_006F2B70 == 0) {
        D_006F2B70 = 1;
        D_006F2B60.x = 0.0f;
        D_006F2B60.y = 0.0f;
        D_006F2B60.z = 1.0f;
    }

    CVectorPad end;
    end.x = m_matrix.pos.x - (m_matrix.at.x + m_matrix.at.x);
    end.y = m_matrix.pos.y - (m_matrix.at.y + m_matrix.at.y);
    end.z = m_matrix.pos.z - (m_matrix.at.z + m_matrix.at.z);

    CColPoint colPoint;
    CEntity* colEntity = NULL;
    if (CWorld::ProcessLineOfSight(&m_matrix.pos, &end, &colPoint, &colEntity,
                                   1, 0, 0, 0, 0, 0, 0, 0, 0) == 0) {
        D_006F2B60.x = 0.0f;
        D_006F2B60.y = 0.0f;
        D_006F2B60.z = 1.0f;
    } else {
        D_006F2B60.x = colPoint.m_vecNormal.x;
        D_006F2B60.y = colPoint.m_vecNormal.y;
        D_006F2B60.z = colPoint.m_vecNormal.z;
        D_006F2B60.pad = colPoint.m_vecNormal.pad;
    }

    f32 t = ms_fTimeStep * 0.5f;
    if (t < 0.05f) {
        t = 0.05f;
    } else if (t >= 0.8f) {
        t = 0.8f;
    }

    f32 invT = 1.0f - t;
    D_006F2B40.y = invT * D_006F2B40.y + t * D_006F2B60.y;
    D_006F2B40.z = invT * D_006F2B40.z + t * D_006F2B60.z;
    f32 nx = invT * D_006F2B40.x + t * D_006F2B60.x;
    f32 lenSq = nx * nx + D_006F2B40.y * D_006F2B40.y + D_006F2B40.z * D_006F2B40.z;
    if (lenSq < 0.1f) {
        D_006F2B40.x = 0.0f;
        D_006F2B40.y = 0.0f;
        D_006F2B40.z = 1.0f;
    } else if (lenSq <= 0.0f) {
        D_006F2B40.x = 1.0f;
    } else {
        f32 invLen = 1.0f / PhysSqrt(lenSq);
        D_006F2B40.z *= invLen;
        D_006F2B40.x = nx * invLen;
        D_006F2B40.y *= invLen;
    }

    CVectorPad newVel;
    newVel.x = m_vecFrictionMoveSpeed.x - ms_fTimeStep * (D_006F2B40.x * 0.008f);
    newVel.y = m_vecFrictionMoveSpeed.y - ms_fTimeStep * (D_006F2B40.y * 0.008f);
    newVel.z = m_vecFrictionMoveSpeed.z - ms_fTimeStep * (D_006F2B40.z * 0.008f);
    SetFrictionMoveSpeed(newVel);
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348128);
#endif

#ifdef NON_MATCHING
void CPhysical::ApplyFriction() {
    CVectorPad v;
    v.x = m_vecFrictionMoveSpeed.x + m_vecTurnSpeed.x;
    v.y = m_vecFrictionMoveSpeed.y + m_vecTurnSpeed.y;
    v.z = m_vecFrictionMoveSpeed.z + m_vecTurnSpeed.z;
    SetFrictionMoveSpeed(v);
    m_vecMoveSpeed.x += m_vecMoveFriction.x;
    m_vecMoveSpeed.y += m_vecMoveFriction.y;
    m_vecMoveSpeed.z += m_vecMoveFriction.z;
    m_vecTurnSpeed.x = 0.0f;
    m_vecTurnSpeed.y = 0.0f;
    m_vecTurnSpeed.z = 0.0f;
    m_vecTurnSpeed.pad = v.pad;
    m_vecMoveFriction.x = 0.0f;
    m_vecMoveFriction.y = 0.0f;
    m_vecMoveFriction.z = 0.0f;
    m_vecMoveFriction.pad = v.pad;
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348538);
#endif

#ifdef NON_MATCHING
void CPhysical::ApplyAirResistance() {
    f32 airRes = m_fAirResistance;
    CVectorPad v;
    if (airRes > 0.1f) {
        f32 f = PowF(airRes, ms_fTimeStep);
        v.x = f * m_vecFrictionMoveSpeed.x;
        v.y = f * m_vecFrictionMoveSpeed.y;
        v.z = f * m_vecFrictionMoveSpeed.z;
        SetFrictionMoveSpeed(v);
        m_vecMoveSpeed.x *= f;
        m_vecMoveSpeed.y *= f;
        m_vecMoveSpeed.z *= f;
    } else {
        f32 speed = PhysSqrt(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                             m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                             m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z);
        f32 f = PowF(1.0f - airRes * speed, ms_fTimeStep);
        v.x = f * m_vecFrictionMoveSpeed.x;
        v.y = f * m_vecFrictionMoveSpeed.y;
        v.z = f * m_vecFrictionMoveSpeed.z;
        SetFrictionMoveSpeed(v);
        m_vecMoveSpeed.x *= 0.99f;
        m_vecMoveSpeed.y *= 0.99f;
        m_vecMoveSpeed.z *= 0.99f;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348628);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::ApplyFrictionMoveForce(f32 jx, f32 jy, f32 jz) {
    f32 invMass = 1.0f / m_fMass;
    m_vecTurnSpeed.x += invMass * jx;
    m_vecTurnSpeed.y += invMass * jy;
    m_vecTurnSpeed.z += invMass * jz;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348790);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::ApplyFrictionTurnForce(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz) {
    const CVectorPad& com = CentreOfMass();
    f32 comX = m_matrix.right.x * com.x + m_matrix.up.x * com.y + m_matrix.at.x * com.z;
    f32 comY = m_matrix.right.y * com.x + m_matrix.up.y * com.y + m_matrix.at.y * com.z;
    f32 comZ = m_matrix.right.z * com.x + m_matrix.up.z * com.y + m_matrix.at.z * com.z;

    px -= comX;
    py -= comY;
    pz -= comZ;

    f32 invTurnMass = 1.0f / m_fTurnMass;
    m_vecMoveFriction.x += invTurnMass * (py * jz - pz * jy);
    m_vecMoveFriction.y += invTurnMass * (-px * jz + pz * jx);
    m_vecMoveFriction.z += invTurnMass * (px * jy - py * jx);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348808);
#endif

#ifdef NON_MATCHING
} // extern "C"
void CPhysical::ProcessControl() {
    if (!IsPed()) {
        m_bIsInWater = false;
    }
    m_bHasContacted = false;
    m_bIsInSafePosition = false;
    m_bFlag17 = false;
    m_bHasHitWall = false;

    if (m_nEntityStatus == STATUS_SIMPLE) {
        return;
    }

    m_nCollisionRecords = 0;
    m_nDamagePieceType = 0;
    m_bFlag20 = false;
    m_fDamageImpulse = 0.0f;
    m_pDamageEntity = NULL;

    bool bProcess = true;
    if (!m_bFlag52) {
        u64 physicalFlags = m_nPhysicalFlags2;
        m_nPhysicalFlags2 = physicalFlags & ~2ULL;
        if ((physicalFlags & 2ULL) != 0) {
            bProcess = false;
        }
    } else {
        m_nPhysicalFlags2 |= 2ULL;
    }

    if (!m_bIsStuck && bProcess &&
        (IsObject() || (IsPed() && !m_bPedPhysics))) {
        m_vecTurnFriction.x = (m_vecTurnFriction.x + m_vecFrictionMoveSpeed.x) * 0.5f;
        m_vecTurnFriction.y = (m_vecTurnFriction.y + m_vecFrictionMoveSpeed.y) * 0.5f;
        m_vecTurnFriction.z = (m_vecTurnFriction.z + m_vecFrictionMoveSpeed.z) * 0.5f;

        m_vecMoveSpeedAvg.x = (m_vecMoveSpeedAvg.x + m_vecMoveSpeed.x) * 0.5f;
        m_vecMoveSpeedAvg.y = (m_vecMoveSpeedAvg.y + m_vecMoveSpeed.y) * 0.5f;
        m_vecMoveSpeedAvg.z = (m_vecMoveSpeedAvg.z + m_vecMoveSpeed.z) * 0.5f;

        if (!m_bFlag52) {
            f32 step = ms_fTimeStep * 0.003f;
            f32 threshold = step * step;
            if (m_vecTurnFriction.MagnitudeSqr() < threshold &&
                m_vecMoveSpeedAvg.MagnitudeSqr() < threshold) {
                u8 staticFrames = m_nStaticFrames + 1;
                m_nStaticFrames = staticFrames;
                if (staticFrames > 10) {
                    m_nStaticFrames = 10;
                    m_nFlags |= 0x800ULL;
                    SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
                    m_vecTurnSpeed.x = 0.0f;
                    m_vecTurnSpeed.y = 0.0f;
                    m_vecTurnSpeed.z = 0.0f;
                    m_vecMoveSpeed.x = 0.0f;
                    m_vecMoveSpeed.y = 0.0f;
                    m_vecMoveSpeed.z = 0.0f;
                    m_vecMoveFriction = m_vecMoveSpeed;
                    return;
                }
            } else {
                m_nStaticFrames = 0;
            }
        } else {
            m_nStaticFrames = 0;
        }
    }

    ApplyGravity();
    ApplyFriction();
    ApplyAirResistance();
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348988);
#endif

#ifdef NON_MATCHING
} // extern "C"
// CPhysical::ProcessShift
void CPhysical::ProcessShift() {
    m_fDistanceTravelled = 0.0f;
    m_nPhysicalFlags &= ~((1ULL << 44) | (1ULL << 46));

    if (!m_bFlag9) {
        typedef s32 (*VBoolFn)(CPhysical*);
        if (((VBoolFn)((void**)m_vtable)[0x60 / 4])(this) != 0) {
            m_vecFrictionMoveSpeed.z = 0.0f;
            ApplyMoveSpeed();
        }
        if (!m_bFlag9) {
            m_nFlags = (m_nFlags & ~0xC000ULL) | 0x8000ULL;
            RemoveAndAdd();
            return;
        }
    }

    const f32 savedDt = ms_fTimeStep;
    if (IsSpecialEntity()) {
        m_nFlags = (m_nFlags & ~0xC000ULL) | 0x8000ULL;
        RemoveAndAdd();
        return;
    }

    if (m_nEntityStatus == STATUS_SIMPLE) {
        if (FUN_0034a2b8(this) != 0) {
            if (m_nEntityStatus == STATUS_SIMPLE) {
                m_nEntityStatus = STATUS_PHYSICS;
                if (IsVehicle()) {
                    CCarCtrl_SwitchVehicleToRealPhysics(this);
                }
            }
        }
        m_nFlags = (m_nFlags & ~0xC000ULL) | 0x8000ULL;
        RemoveAndAdd();
        return;
    }

    CMatrix savedMat = m_matrix;
    CVectorPad& vel = m_vecFrictionMoveSpeed;
    CVectorPad savedVel = m_vecFrictionMoveSpeed;

    bool doSubStep = false;
    u32 steps = 1;
    f32 savedElasticity = m_fElasticity;
    f32 stepDt = 0.0f;

    if (IsPed()) {
        f32 distSq = savedVel.MagnitudeSqr() * savedDt * savedDt;
        if (distSq >= 0.09f || IsPedPlayer(this) != 0) {
            s32 pedFlag = IsPedPlayer(this);
            f32 dist = PhysSqrt(distSq);
            if (pedFlag != 0 && static_cast<CPed*>(this)->m_pCurrentPhysSurface != NULL) {
                f32 s = ceilf((dist + dist) * 3.3333333f);
                steps = (u32)(s32)((s > 4.0f) ? s : 4.0f) & 0xFF;
            } else {
                f32 s = ceilf(dist * 3.3333333f);
                steps = (u32)(s32)((s > 2.0f) ? s : 2.0f) & 0xFF;
            }
            if (pedFlag != 0 && m_bHasHitWall) {
                steps = (steps & 0x7F) << 1;
            }
            stepDt = savedDt / (f32)steps;
            if (pedFlag == 0) {
                m_fElasticity *= D_004887BC;
            }
        }
    } else if (IsVehicle()) {
        f32 denom = (m_nEntityStatus == STATUS_PLAYER) ? 0.3f : 0.4f;
        f32 speed = PhysSqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
        steps = (u32)(s32)ceilf((speed * ms_fTimeStep) / denom) & 0xFF;
        if (steps == 0) steps = 1;
        stepDt = savedDt / (f32)steps;
        if (steps > 2) {
            CColModel* colModel = ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
            f32 dy = (PhysFabs(vel.x * m_matrix.up.x + vel.y * m_matrix.up.y + vel.z * m_matrix.up.z) * ms_fTimeStep) /
                     (colModel->m_boundBox.m_vecMax.y - colModel->m_boundBox.m_vecMin.y);
            f32 dx = (PhysFabs(vel.x * m_matrix.right.x + vel.y * m_matrix.right.y + vel.z * m_matrix.right.z) * ms_fTimeStep) /
                     (colModel->m_boundBox.m_vecMax.x - colModel->m_boundBox.m_vecMin.x);
            f32 dz = (PhysFabs(vel.x * m_matrix.at.x + vel.y * m_matrix.at.y + vel.z * m_matrix.at.z) * ms_fTimeStep) /
                     (colModel->m_boundBox.m_vecMax.z - colModel->m_boundBox.m_vecMin.z);
            f32 m = (dy < dx) ? dx : dy;
            if (m < dz) m = dz;
            if (static_cast<CVehicle*>(this)->GetVehicleAppearance() == 2) {
                m *= 1.5f;
            }
            if (m < 1.0f) {
                doSubStep = true;
            }
        }
    } else if (IsObject() && static_cast<CObject*>(this)->ObjectCreatedBy != 3) {
        u8 type8 = static_cast<CObject*>(this)->m_nSpecialCollisionResponseCases;
        f32 speedSq = 0.0f;
        f32 scale = 3.3333333f;
        f32 minDistSq = 0.09f;
        if (type8 == 1) {
            CColModel* colModel = ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
            f32 zMax = colModel->m_boundBox.m_vecMax.z;
            f32 zMin = colModel->m_boundBox.m_vecMin.z;
            f32 tx = m_vecMoveSpeed.x + m_vecMoveSpeedAvg.x;
            f32 ty = m_vecMoveSpeed.y + m_vecMoveSpeedAvg.y;
            f32 tz = m_vecMoveSpeed.z + m_vecMoveSpeedAvg.z;

            f32 azx = m_matrix.at.x * zMax, azy = m_matrix.at.y * zMax, azz = m_matrix.at.z * zMax;
            f32 v1x = (ty * azz - tz * azy) + vel.x + m_vecTurnSpeed.x;
            f32 v1y = (-tx * azz + tz * azx) + vel.y + m_vecTurnSpeed.y;
            f32 v1z = (tx * azy - ty * azx) + vel.z + m_vecTurnSpeed.z;
            f32 d1 = v1x * v1x + v1y * v1y + v1z * v1z;

            f32 bzx = m_matrix.at.x * zMin, bzy = m_matrix.at.y * zMin, bzz = m_matrix.at.z * zMin;
            f32 v2x = (ty * bzz - tz * bzy) + vel.x + m_vecTurnSpeed.x;
            f32 v2y = (-tx * bzz + tz * bzx) + vel.y + m_vecTurnSpeed.y;
            f32 v2z = (tx * bzy - ty * bzx) + vel.z + m_vecTurnSpeed.z;
            f32 d2 = v2x * v2x + v2y * v2y + v2z * v2z;
            speedSq = (d1 < d2) ? d2 : d1;
        } else if (type8 == 5) {
            speedSq = vel.MagnitudeSqr();
            minDistSq = 0.009000001f;
            scale = 11.111111f;
        } else if (type8 == 2 || type8 == 4) {
            speedSq = vel.MagnitudeSqr();
            minDistSq = 0.0225f;
            scale = 6.6666665f;
        } else {
            speedSq = vel.MagnitudeSqr();
        }
        f32 distSq = speedSq * ms_fTimeStep * ms_fTimeStep;
        if (distSq >= minDistSq) {
            steps = (u32)(s32)ceilf(PhysSqrt(distSq) * scale) & 0xFF;
            stepDt = savedDt / (f32)steps;
        }
    }

    if (doSubStep) {
        ApplyMoveSpeed();
        ApplyTurnSpeed();
        u64 cf = m_nFlags;
        m_nFlags = cf & ~0x200ULL;
        m_nPhysicalFlags = (m_nPhysicalFlags & ~((1ULL << 44) | (1ULL << 46))) | (1ULL << 47);
        u64 savedFlag9 = (cf >> 9) & 1;
        OrthonormalizeMatrix(&m_matrix);
        if (FUN_0034a220(this) != 0) {
            m_nFlags = (m_nFlags & ~0x200ULL) | (savedFlag9 << 9);
            m_nPhysicalFlags &= ~(1ULL << 47);
            m_matrix = savedMat;
            SyncRwMatrix(this);
            SetFrictionMoveSpeed(savedVel);
            if (IsVehicle() && (static_cast<CVehicle*>(this)->m_nFlags260 & (1ULL << 40)) != 0) {
                m_fElasticity *= D_004887C0;
            }
            goto L_substep_loop;
        }
        u64 cf2 = m_nFlags;
        m_nPhysicalFlags &= ~(1ULL << 47);
        m_nFlags = (cf2 & ~0x200ULL) | (savedFlag9 << 9);
        if (IsVehicle()) {
            static_cast<CVehicle*>(this)->m_bVehicleColProcessed = true;
        }
        goto L_done_success;
    }

L_substep_loop:
    if (steps >= 2) {
        for (u32 step = 1; step < steps; step++) {
            ms_fTimeStep = (f32)step * stepDt;
            ApplyMoveSpeed();
            ApplyTurnSpeed();
            s32 hit = FUN_0034a220(this);
            ms_fTimeStep = savedDt;
            if (hit != 0) {
                if (IsPed() && vel.z == 0.0f &&
                    (static_cast<CPed*>(this)->m_nPedFlags0 & 2ULL) == 0 &&
                    (static_cast<CPed*>(this)->m_nPedFlags0 & 1ULL) != 0) {
                    savedMat.pos.z = m_matrix.pos.z;
                }
                m_matrix = savedMat;
                SyncRwMatrix(this);
                m_fElasticity = savedElasticity;
                return;
            }
            if (IsPed() && vel.z == 0.0f &&
                (static_cast<CPed*>(this)->m_nPedFlags0 & 2ULL) == 0 &&
                (static_cast<CPed*>(this)->m_nPedFlags0 & 1ULL) != 0) {
                savedMat.pos.z = m_matrix.pos.z;
            }
            m_matrix = savedMat;
            SyncRwMatrix(this);
            if (IsVehicle()) {
                s32 vehType = static_cast<CVehicle*>(this)->m_vehType;
                if (vehType == 0 || vehType == 9) {
                    CAutomobile* automobile = static_cast<CAutomobile*>(this);
                    for (u32 i = 0; i < 4; i++) {
                        automobile->m_aWheelSuspHeights[i] = 1.0f;
                    }
                } else if (vehType == 6 || vehType == 8) {
                    CBike* bike = static_cast<CBike*>(this);
                    for (u32 i = 0; i < 4; i++) {
                        bike->m_afWheelSuspHeights[i] = 1.0f;
                    }
                }
            }
        }
    }

    ApplyMoveSpeed();
    ApplyTurnSpeed();
    m_nPhysicalFlags &= ~((1ULL << 44) | (1ULL << 46));
    OrthonormalizeMatrix(&m_matrix);

    {
        bool checkCol = true;
        if (vel.x == 0.0f && vel.y == 0.0f && vel.z == 0.0f &&
            m_vecMoveSpeed.x == 0.0f && m_vecMoveSpeed.y == 0.0f && m_vecMoveSpeed.z == 0.0f) {
            if (m_nEntityStatus != STATUS_PLAYER) {
                if (IsVehicle() && static_cast<CVehicle*>(this)->m_bRestingOnPhysical) {
                    checkCol = true;
                } else if (!IsPed() || IsPedPlayer(this) == 0) {
                    checkCol = false;
                }
            }
        }
        if (checkCol) {
            if (IsVehicle()) {
                static_cast<CVehicle*>(this)->m_bVehicleColProcessed = true;
            }
            if (FUN_0034a220(this) != 0) {
                m_matrix = savedMat;
                SyncRwMatrix(this);
                m_fElasticity = savedElasticity;
                return;
            }
        }
    }

L_done_success:
    m_nPhysicalFlags &= ~((1ULL << 43) | (1ULL << 44));
    m_nFlags = (m_nFlags & ~0xC000ULL) | 0x8000ULL;
    m_fElasticity = savedElasticity;
    {
        f32 dx = m_matrix.pos.x - savedMat.pos.x;
        f32 dy = m_matrix.pos.y - savedMat.pos.y;
        f32 dz = m_matrix.pos.z - savedMat.pos.z;
        m_fDistanceTravelled = PhysSqrt(dx * dx + dy * dy + dz * dz);
    }
    RemoveAndAdd();
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_00348d40);
#endif

#ifdef NON_MATCHING
} // extern "C"
s32 CPhysical::CheckCollision() {
    m_nFlags &= ~0x400ULL;
    if (ms_nCurrentScanCode > 0xFFFE) {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    } else {
        ms_nCurrentScanCode++;
    }
    CEntryInfoNode* entry = m_pEntryInfoList;
    while (entry != NULL) {
        if (ProcessCollisionSectorList(reinterpret_cast<CPtrListDoubleLink*>(entry->m_pSector)) != 0) {
            return 1;
        }
        entry = entry->m_pNext;
    }
    return 0;
}

s32 CPhysical::CheckCollision_SimpleCar() {
    m_nFlags &= ~0x400ULL;
    if (ms_nCurrentScanCode > 0xFFFE) {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    } else {
        ms_nCurrentScanCode++;
    }
    CEntryInfoNode* entry = m_pEntryInfoList;
    while (entry != NULL) {
        if (ProcessCollisionSectorList_SimpleCar(entry->m_pSector) != 0) {
            return 1;
        }
        entry = entry->m_pNext;
    }
    return 0;
}
extern "C" {
#else
// CPhysical::ProcessCollision
s32 FUN_0034a220(CPhysical* self) {
    *(u64*)((u8*)self + 0x48) &= ~0x400ULL;
    if (ms_nCurrentScanCode > 0xFFFE) {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    } else {
        ms_nCurrentScanCode++;
    }
    CEntryInfoNode* entry = self->m_pEntryInfoList;
    while (entry != NULL) {
        if (FUN_0034fd60(self, (CEntity*)entry->m_pSector) != 0) {
            return 1;
        }
        entry = entry->m_pNext;
    }
    return 0;
}

// CPhysical::ProcessShift / CheckCollisionAlt
s32 FUN_0034a2b8(CPhysical* self) {
    *(u64*)((u8*)self + 0x48) &= ~0x400ULL;
    if (ms_nCurrentScanCode > 0xFFFE) {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    } else {
        ms_nCurrentScanCode++;
    }
    CEntryInfoNode* entry = self->m_pEntryInfoList;
    while (entry != NULL) {
        if (FUN_00354dd8(self, (CEntity*)entry->m_pSector) != 0) {
            return 1;
        }
        entry = entry->m_pNext;
    }
    return 0;
}
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
} // extern "C"
void CPhysical::ProcessCollision() {
    m_fDistanceTravelled = 0.0f;
    u64 flags = m_nFlags;
    if (m_nEntityStatus == STATUS_SIMPLE) {
        m_nFlags = (flags & ~0xC000ULL) | 0x8000ULL;
        RemoveAndAdd();
        return;
    }

    if (m_bHasHitWall &&
        ((IsPed() &&
          (static_cast<CPed*>(this)->m_pCurrentPhysSurface == NULL ||
           (static_cast<CPhysical*>(static_cast<CPed*>(this)->m_pCurrentPhysSurface)->m_nPhysicalFlags &
            0xC00000000ULL) != 0x400000000ULL)) ||
         D_004CD2D5 != 0)) {
        f32 damp = PowF(D_004887C4, ms_fTimeStep);
        CVectorPad dampedSpeed;
        dampedSpeed.x = damp * m_vecFrictionMoveSpeed.x;
        dampedSpeed.y = damp * m_vecFrictionMoveSpeed.y;
        dampedSpeed.z = damp * m_vecFrictionMoveSpeed.z;
        SetFrictionMoveSpeed(dampedSpeed);
        f32 damp2 = PowF(D_004887C4, ms_fTimeStep);
        m_vecMoveSpeed.x *= damp2;
        m_vecMoveSpeed.y *= damp2;
        m_vecMoveSpeed.z *= damp2;
    }

    CMatrix savedMat = m_matrix;
    ApplyMoveSpeed();
    ApplyTurnSpeed();
    OrthonormalizeMatrix(&m_matrix);

    if (ms_nCurrentScanCode < 0xFFFF) {
        ms_nCurrentScanCode++;
    } else {
        CWorld_ClearScanCodes();
        ms_nCurrentScanCode = 1;
    }

    bool anyHit = false;
    if (IsVehicle()) {
        m_bIsVehicleBeingShifted = true;
    }
    for (CEntryInfoNode* entry = m_pEntryInfoList; entry != NULL; entry = entry->m_pNext) {
        if (ProcessShiftSectorList(&entry->m_pSector->m_buildings) != 0) {
            anyHit = true;
        }
    }
    m_bIsVehicleBeingShifted = false;

    if (anyHit) {
        u16 next = ms_nCurrentScanCode + 1;
        if (ms_nCurrentScanCode == 0xFFFF) {
            CWorld_ClearScanCodes();
            next = 1;
        }
        ms_nCurrentScanCode = next;
        bool colHit = false;
        for (CEntryInfoNode* entry = m_pEntryInfoList; entry != NULL; entry = entry->m_pNext) {
            if (ProcessCollisionSectorList(&entry->m_pSector->m_buildings) != 0) {
                colHit = true;
                if (D_004CD2D5 == 0) {
                    break;
                }
            }
        }
        if (colHit) {
            m_matrix = savedMat;
            SyncRwMatrix(this);
            return;
        }
    }

    m_nFlags = (m_nFlags & ~0xC000ULL) | 0x8000ULL;
    {
        f32 dx = m_matrix.pos.x - savedMat.pos.x;
        f32 dy = m_matrix.pos.y - savedMat.pos.y;
        f32 dz = m_matrix.pos.z - savedMat.pos.z;
        m_fDistanceTravelled = PhysSqrt(dx * dx + dy * dy + dz * dz);
    }
    RemoveAndAdd();
}
extern "C" {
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
} // extern "C"
void CPhysical::AddCollisionRecord(CEntity* ent) {
    FUN_0034a8e8(this, ent);
    m_bFlag20 = true;
    ent->m_bFlag20 = true;
    m_nLastTimeCollided = m_snTimeInMilliseconds;

    if (IsVehicle() && ent->IsVehicle()) {
        CVehicle* selfVehicle = static_cast<CVehicle*>(this);
        CVehicle* otherVehicle = static_cast<CVehicle*>(ent);
        if (selfVehicle->m_nAlarmState == 0xFFFF) {
            selfVehicle->m_nAlarmState = 15000;
        }
        if (otherVehicle->m_nAlarmState == 0xFFFF) {
            otherVehicle->m_nAlarmState = 15000;
        }
    }

    if (m_bFlag16) {
        for (s32 i = 0; i < (s32)m_nCollisionRecords; i++) {
            if (m_aCollisionRecords[i] == ent) {
                return;
            }
        }
        if (m_nCollisionRecords < PHYSICAL_MAX_COLLISIONRECORDS) {
            m_aCollisionRecords[m_nCollisionRecords] = ent;
            m_nCollisionRecords++;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/physical", FUN_0034a930);
#endif

#ifdef NON_MATCHING
bool CPhysical::GetHasCollidedWith(CEntity* ent) {
    if ((m_nFlags & (1ULL << 16)) == 0) {
        return false;
    }
    for (s32 i = 0; i < m_nCollisionRecords; i++) {
        if (m_aCollisionRecords[i] == ent) {
            return true;
        }
    }
    return false;
}
#else
extern "C" {
// CPhysical::GetHasCollidedWith
s32 FUN_0034aa58(CPhysical* self, CEntity* ent) {
    u64 f = PhysEntFlags(self);
    if ((((s32)(f >> 16)) & 1) == 0) {
        return 0;
    }
    for (s32 i = 0; i < *((u8*)self + 0x136); i++) {
        if (self->m_aCollisionRecords[i] == ent) {
            return 1;
        }
    }
    return 0;
}
} // extern "C"
#endif

#ifdef NON_MATCHING
void CPhysical::ApplyTurnSpeedBase() {
    if ((m_nPhysicalFlags & 0xC000000000000000ULL) != 0) {
        m_vecMoveSpeed.x = 0.0f;
        m_vecMoveSpeed.y = 0.0f;
        m_vecMoveSpeed.z = 0.0f;
        return;
    }
    if (m_vecMoveSpeed.x == 0.0f &&
        m_vecMoveSpeed.y == 0.0f &&
        m_vecMoveSpeed.z == 0.0f) {
        return;
    }

    CVectorPad turnVec = m_vecMoveSpeed * ms_fTimeStep;
    m_matrix.right += CrossProduct(turnVec, m_matrix.right);
    m_matrix.up += CrossProduct(turnVec, m_matrix.up);
    m_matrix.at += CrossProduct(turnVec, m_matrix.at);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical", func_0034AAB0);
#endif

}
