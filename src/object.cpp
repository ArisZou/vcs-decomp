#include "CObject.h"
#include "CDummyObject.h"
#include "CPool.h"

extern "C" {
    extern u8 D_0048F848[];
    extern CPool* D_00487AA4;
    extern s32 D_0048F548;
    extern s32 D_004CD10C;
    extern void** D_00486518;
    extern s16 D_004819E8;
    extern u16 D_0048A040[];
    extern f32 D_004CD110;
    extern u8 D_006F3F20[];
    extern char D_004FF1C8[];
    extern const char D_0049B098[];

    void FUN_00346d08(void* self);
    void FUN_003470f0(void* self, s32 inChrg);
    void FUN_002be8d0(void* ptr);
    void FUN_00471a48();
    s32 FUN_00472e20(CPool* pool, void* ptr);
    void FUN_001152e8(s32 audioMgr, s32 type, s32 idx);
    void FUN_001ceb00(void* modelInfo);
    void FUN_001ceb28(void* modelInfo);
    void FUN_002c04c8(void* rwMatrix);
    void* FUN_00472e68(CPool* pool);
    void* FUN_00472f80(CPool* pool, s32 handle);
    void FUN_00472fb8(CPool* pool, void* ptr);
    s32 FUN_00473000(CPool* pool, void* ptr);
    void FUN_002d8448(s32 modelIndex, void* obj);
    s32 FUN_001921a0(f32 z, const CVectorPad& pos, void* outColPoint, void* outEntity,
                     s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies);

    void FUN_00348988(CPhysical* self);
    s32 FUN_00369450(f32 unk, void* waterData, CEntity* ent, CVector* outBuoyancyForce, CVector* outBuoyancyPoint);
    void FUN_00347d20(f32 fx, f32 fy, f32 fz, CPhysical* self);
    void FUN_00347e78(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self);
    f32 FUN_0044aa28(f32 base, f32 exp);
    void FUN_003562c0(CPhysical* self, CVectorPad* force);
    u32 FUN_00408058();
    void FUN_00356288(f32 x, f32 y, f32 z, CPhysical* self);
    s32 FUN_0024a2d0();
    void FUN_0024a150(CVector* outPos);
    CVectorPad* FUN_0024a238();
    void FUN_00154c38(s32 soundId, const CVectorPad& pos, s32 unk);
    void FUN_0045f378(char* dst, const char* fmt, ...);
    void FUN_0016b888(f32 x, f32 y, CVectorPad* pos, char* msg, s32 a4, s32 a5, s32 a6);
    void FUN_0028a270(s32 statId, s32 val);
    void FUN_00395190(void* modelInfo, u8* col1, u8* col2);
    void FUN_00175198(s32 a0, s32 a1);
    void FUN_003c3e58(CEntity* self);
    void FUN_0036d480(CEntity* target, CEntity** ref);
    void FUN_00347c28(CPhysical* self);
    CMatrix* FUN_001fa7d0(CEntity* ped, u8 bone);
    void FUN_0018fa50(CEntity* ent, s32 unk);
    void FUN_0018f8f8(CEntity* ent);
    void FUN_00196940(CEntity* ent);
    void FUN_00347ca0(CPhysical* self);
    void FUN_00472688(f32 x, f32 y, f32 z, CPlaceable* self);
    void FUN_003c3208(CEntity* self);

    void FUN_00291250(CVectorPad* pos, CObject* obj);
    void FUN_002912b8(CVectorPad* pos, CObject* obj);
    void FUN_00291548(CVectorPad* pos, CObject* obj);
    void FUN_00291a88(CVectorPad* pos, CObject* obj);
    void FUN_002917d8(CVectorPad* pos, CObject* obj);
    void FUN_00291c78(CVectorPad* pos, CObject* obj);
    void FUN_00291ed0(CVectorPad* pos);
    void FUN_00290c98(CVectorPad* pos, CObject* obj);
    void FUN_00290e88(CVectorPad* pos, CObject* obj);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" CObject* FUN_00130dc8(CObject* self) {
    FUN_00346d08(self);
    self->m_vtable = D_0048F848;
    self->m_pObjectMatrix = NULL;
    self->m_bOwnsObjectMatrix = 0;
    self->m_nStatus = 13;
    self->m_nFlags1_3 = 4;
    self->m_nObjectFlags &= 0xFFFFFFFFF502FFFFULL;
    self->m_nPad5B = 0xFF;
    self->m_nRefModelIndex = -1;
    self->m_fUprootLimit = 0.0f;
    self->m_nCollisionDamageEffect = 0;
    self->m_nSpecialCollisionResponseCases = 0;
    self->ObjectCreatedBy = 0;
    self->m_nEndOfLifeTime = 0;
    self->m_aColIndices1[3] = 0;
    self->m_aColIndices1[2] = 0;
    self->m_aColIndices1[1] = 0;
    self->m_aColIndices1[0] = 0;
    self->m_aColIndices2[3] = 0;
    self->m_aColIndices2[2] = 0;
    self->m_aColIndices2[1] = 0;
    self->m_aColIndices2[0] = 0;
    self->m_nBonusValue = 0;
    self->m_nCostValue = 0;
    self->m_pCurSurface = NULL;
    self->m_pCollidingEntity = NULL;
    self->m_pAttachedTo = NULL;
    self->m_nBeachballBounces = 0;
    self->m_nHealth = 0;
    self->m_nDamageEffect0 = 0;
    self->m_nDamageEffect1 = 0;
    self->m_pUnk1C4 = NULL;
    self->m_nObjectFlags &= ~0x10000000ULL;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00130dc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" CObject* FUN_00130f40(CObject* self, s32 modelIndex, bool createRW) {
    FUN_00346d08(self);
    self->m_vtable = D_0048F848;
    self->m_pObjectMatrix = NULL;
    self->m_bOwnsObjectMatrix = 0;
    if (createRW) {
        self->SetModelIndex(modelIndex);
    } else {
        self->SetModelIndexNoCreate(modelIndex);
    }
    self->Init();
    self->m_nObjectFlags &= ~0x10000000ULL;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00130f40);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" CObject* FUN_00130fe8(CObject* self, CDummyObject* dummy) {
    FUN_00346d08(self);
    self->m_vtable = D_0048F848;
    self->m_pObjectMatrix = NULL;
    self->m_bOwnsObjectMatrix = 0;
    self->SetModelIndexNoCreate(dummy->m_nModelIndex);
    if (dummy->m_pRwObject != NULL) {
        self->AttachToRwObject(dummy->m_pRwObject);
    } else {
        self->m_matrix = dummy->m_matrix;
        if (self->m_pMatrix != NULL) {
            self->m_pMatrix->right.x = self->m_matrix.right.x;
            self->m_pMatrix->right.y = self->m_matrix.right.y;
            self->m_pMatrix->right.z = self->m_matrix.right.z;
            self->m_pMatrix->up.x = self->m_matrix.up.x;
            self->m_pMatrix->up.y = self->m_matrix.up.y;
            self->m_pMatrix->up.z = self->m_matrix.up.z;
            self->m_pMatrix->at.x = self->m_matrix.at.x;
            self->m_pMatrix->at.y = self->m_matrix.at.y;
            self->m_pMatrix->at.z = self->m_matrix.at.z;
            self->m_pMatrix->pos.x = self->m_matrix.pos.x;
            self->m_pMatrix->pos.y = self->m_matrix.pos.y;
            self->m_pMatrix->pos.z = self->m_matrix.pos.z;
        }
    }
    self->m_objectMatrix = dummy->m_matrix;
    if (self->m_pObjectMatrix != NULL) {
        self->m_pObjectMatrix->right.x = self->m_objectMatrix.right.x;
        self->m_pObjectMatrix->right.y = self->m_objectMatrix.right.y;
        self->m_pObjectMatrix->right.z = self->m_objectMatrix.right.z;
        self->m_pObjectMatrix->up.x = self->m_objectMatrix.up.x;
        self->m_pObjectMatrix->up.y = self->m_objectMatrix.up.y;
        self->m_pObjectMatrix->up.z = self->m_objectMatrix.up.z;
        self->m_pObjectMatrix->at.x = self->m_objectMatrix.at.x;
        self->m_pObjectMatrix->at.y = self->m_objectMatrix.at.y;
        self->m_pObjectMatrix->at.z = self->m_objectMatrix.at.z;
        self->m_pObjectMatrix->pos.x = self->m_objectMatrix.pos.x;
        self->m_pObjectMatrix->pos.y = self->m_objectMatrix.pos.y;
        self->m_pObjectMatrix->pos.z = self->m_objectMatrix.pos.z;
    }
    dummy->DetachFromRwObject();
    self->Init();
    self->m_nObjectFlags &= ~0x10000000ULL;
    self->m_nType = dummy->m_nType;
    self->m_nStatus = dummy->m_nStatus;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00130fe8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_00131248(CObject* self, s32 inChrg) {
    self->m_vtable = D_0048F848;
    if (self->m_pUnk1C4 != NULL) {
        FUN_002be8d0(self->m_pUnk1C4);
    }
    if (D_0048F548 == 0) {
        FUN_00471a48();
    }
    FUN_001152e8(D_0048F548, 3, FUN_00472e20(D_00487AA4, self));
    s16 refIdx = self->m_nRefModelIndex;
    if (refIdx != -1) {
        void* mi = (refIdx < D_004CD10C) ? D_00486518[refIdx] : NULL;
        FUN_001ceb28(mi);
    }
    if (self->ObjectCreatedBy == 3 && D_004819E8 != 0) {
        D_004819E8--;
    }
    if (self->m_bOwnsObjectMatrix && self->m_pObjectMatrix != NULL) {
        FUN_002c04c8(self->m_pObjectMatrix);
    }
    FUN_003470f0(self, 0);
    if (inChrg & 1) {
        CObject::operator delete(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00131248);
#endif

void* CObject::operator new(u32 sz) {
    return FUN_00472e68(D_00487AA4);
}

void* CObject::operator new(u32 sz, s32 handle) {
    return FUN_00472f80(D_00487AA4, handle);
}

void CObject::operator delete(void* ptr) {
    FUN_00472fb8(D_00487AA4, ptr);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::Init() {
    m_nDamageEffect0 = 0;
    m_nDamageEffect1 = 0;
    m_nFlags1_3 = 4;
    FUN_002d8448(m_nModelIndex, this);
    m_bFlag11 = 1;
    m_nRefModelIndex = -1;
    ObjectCreatedBy = 1;
    m_nObjectFlags &= 0xFFFFFFFFFE02FFFFULL;
    m_nEndOfLifeTime = 0;
    m_aColIndices1[3] = 0;
    m_aColIndices1[2] = 0;
    m_aColIndices1[1] = 0;
    m_aColIndices1[0] = 0;
    m_aColIndices2[3] = 0;
    m_aColIndices2[2] = 0;
    m_aColIndices2[1] = 0;
    m_aColIndices2[0] = 0;
    m_nBonusValue = 0;
    m_nCostValue = 0;
    m_pCollidingEntity = NULL;
    m_pAttachedTo = NULL;

    u8 colPoint[64];
    CEntity* groundEnt;
    if (FUN_001921a0(m_matrix.pos.z - 10.0f, m_matrix.pos, colPoint, &groundEnt, 1, 0, 0, 0, 0) == 0) {
        m_pCurSurface = NULL;
    } else {
        m_pCurSurface = groundEnt;
    }

    u16 mi = (u16)m_nModelIndex;
    if (mi == D_0048A040[0xC2 / 2] || mi == D_0048A040[0xC4 / 2] ||
        mi == D_0048A040[0xC6 / 2] || mi == D_0048A040[0xC8 / 2] ||
        mi == D_0048A040[0xCA / 2] || mi == D_0048A040[0xCC / 2]) {
        m_nPhysicalFlags |= 0x400000000000000ULL;
    }

    u8* modelInfo = (m_nModelIndex < D_004CD10C) ? (u8*)D_00486518[m_nModelIndex] : NULL;
    if (modelInfo[0x10] == 4) {
        m_nObjectFlags |= 0x1000000ULL;
    }

    if (mi == D_0048A040[6 / 2] || mi == D_0048A040[0xE2 / 2] ||
        mi == D_0048A040[10 / 2] || mi == D_0048A040[0xC / 2] ||
        mi == D_0048A040[0xE / 2] || mi == D_0048A040[0x10 / 2] ||
        mi == D_0048A040[8 / 2] || mi == D_0048A040[2 / 2] ||
        mi == D_0048A040[0xBA / 2] || mi == D_0048A040[0xBC / 2]) {
        m_nObjectFlags = (m_nObjectFlags & ~0x2000000ULL) | 0x2000000ULL;
    } else {
        m_nObjectFlags &= ~0x2000000ULL;
    }

    m_pUnk1C4 = NULL;
    m_nHealth = 0;
    m_nStatus = 13;
    m_nPad5B = 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_001313f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
bool CObject::CanBeDeleted() {
    switch (ObjectCreatedBy) {
    case 1:
    case 3:
        return true;
    case 2:
    case 4:
    case 5:
        return false;
    default:
        return true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00131708);
#endif

static inline f32 sqrtf_inline(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::ProcessControl() {
    m_nLastWeaponToDamage = 0xFF;
    if (m_pAttachedTo != NULL) {
        return;
    }
    if (m_nCollisionDamageEffect != 0) {
        ObjectDamage(m_fDamageImpulse);
    }
    FUN_00348988(this);

    CVector buoyancyForce;
    CVector buoyancyPoint;
    if (FUN_00369450(m_fBuoyancy, D_006F3F20, this, &buoyancyForce, &buoyancyPoint) != 0) {
        m_bFlag11 = 0;
        m_nPhysicalFlags |= 0x400010000000000ULL;
        FUN_00347d20(buoyancyPoint.x, buoyancyPoint.y, buoyancyPoint.z, this);
        FUN_00347e78(buoyancyPoint.x, buoyancyPoint.y, buoyancyPoint.z,
                     buoyancyForce.x, buoyancyForce.y, buoyancyForce.z, this);
        f32 damp = FUN_0044aa28(0.97f, D_004CD110);
        CVectorPad friction;
        friction.x = m_vecFrictionMoveSpeed.x * damp;
        friction.y = m_vecFrictionMoveSpeed.y * damp;
        friction.z = m_vecFrictionMoveSpeed.z * damp;
        FUN_003562c0(this, &friction);
        m_vecMoveSpeed.x *= damp;
        m_vecMoveSpeed.y *= damp;
        m_vecMoveSpeed.z *= damp;
    }

    u16 mi = (u16)m_nModelIndex;
    if ((mi == D_0048A040[0x8A / 2] || mi == D_0048A040[0xBE / 2] || mi == D_0048A040[0xC0 / 2]) &&
        ((m_nObjectFlags >> 22) & 1) && m_bUsesCollision && (FUN_00408058() & 0x1F) == 10) {
        m_nFlags1_3 = m_nFlags1_3; // keep flags
        m_bFlag9 = 0;
        m_bUsesCollision = 0;
        m_bFlag18 = 1;
        FUN_00356288(0.0f, 0.0f, 0.0f, this);
        m_nPhysicalFlags &= ~0x200000000ULL;
    }

    if (mi == D_0048A040[0xF2 / 2]) {
        f32 scale = m_fTurnMass * -0.05f;
        CVector torque;
        torque.x = scale * m_vecFrictionMoveSpeed.x;
        torque.y = scale * m_vecFrictionMoveSpeed.y;
        torque.z = scale * m_vecFrictionMoveSpeed.z;
        CVector upNeg;
        upNeg.x = -m_matrix.up.x;
        upNeg.y = -m_matrix.up.y;
        upNeg.z = -m_matrix.up.z;
        FUN_00347e78(torque.x, torque.y, torque.z, upNeg.x, upNeg.y, upNeg.z, this);

        f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                      m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                      m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
        f32 damp = FUN_0044aa28(1.0f - speedSq * 0.2f, D_004CD110);
        CVectorPad friction;
        friction.x = m_vecFrictionMoveSpeed.x * damp;
        friction.y = m_vecFrictionMoveSpeed.y * damp;
        friction.z = m_vecFrictionMoveSpeed.z * damp;
        FUN_003562c0(this, &friction);
    }

    if (mi == D_0048A040[0xF4 / 2]) {
        typedef s32 (*IsVisibleFn)(CObject*);
        IsVisibleFn fn = *(IsVisibleFn*)((u8*)m_vtable + 0x14);
        if (fn(this) == 0) {
            f32 xySpeed = sqrtf_inline(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                       m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
            f32 damp = FUN_0044aa28(0.95f, D_004CD110);
            CVectorPad friction;
            friction.x = m_vecFrictionMoveSpeed.x * damp;
            friction.y = m_vecFrictionMoveSpeed.y * damp;
            friction.pad = m_vecFrictionMoveSpeed.pad;
            friction.z = m_vecFrictionMoveSpeed.z + (xySpeed - sqrtf_inline(friction.x * friction.x + friction.y * friction.y));
            FUN_003562c0(this, &friction);

            if (FUN_0024a2d0() == 0) {
                CVector playerPos;
                FUN_0024a150(&playerPos);
                f32 dx = playerPos.x - m_matrix.pos.x;
                FUN_0024a150(&playerPos);
                f32 dy = playerPos.y - m_matrix.pos.y;
                FUN_0024a150(&playerPos);
                f32 dz = playerPos.z - m_matrix.pos.z;

                if (dz > 0.0f && dz < 1.5f && sqrtf_inline(dx * dx + dy * dy) < 1.0f) {
                    CVectorPad* pSpeed = FUN_0024a238();
                    f32 sx = pSpeed->x;
                    f32 sy = pSpeed->y;
                    if (xySpeed < 0.05f) {
                        f32 xySq = sx * sx + sy * sy;
                        if (sqrtf_inline(xySq + pSpeed->z * pSpeed->z) > 0.1f) {
                            if (xySq <= 0.0f) {
                                sx = 1.0f;
                            } else {
                                f32 inv = 1.0f / sqrtf_inline(xySq);
                                sy *= inv;
                                sx *= inv;
                            }
                            CVectorPad kick;
                            kick.x = sx * 0.4f;
                            kick.y = sy * 0.4f;
                            kick.z = 0.12f;
                            FUN_003562c0(this, &kick);
                            FUN_00154c38(0x55, m_matrix.pos, 0);
                            f32 r1 = (f32)(s32)((FUN_00408058() & 0xF) - 7) * 0.1f;
                            f32 r2 = (f32)(s32)((FUN_00408058() & 0xF) - 7) * 0.1f;
                            m_vecMoveSpeed.x += r1;
                            m_vecMoveSpeed.y += r2;
                            m_vecMoveSpeed.z += 0.0f;
                            if (m_nBeachballBounces != 0) {
                                m_nBeachballBounces++;
                            }
                            if (m_nBeachballBounces != 0) {
                                FUN_0045f378(D_004FF1C8, D_0049B098, m_nBeachballBounces);
                                CVectorPad msgPos = m_matrix.pos;
                                FUN_0016b888(0.6f, 0.5f, &msgPos, D_004FF1C8, 0xFF, 0x32, 0);
                                FUN_0028a270(0, m_nBeachballBounces);
                            }
                        }
                    }
                }

                if (sqrtf_inline(dx * dx + dy * dy) < 0.9f && dz < -0.6f && dz > -1.05f &&
                    m_vecFrictionMoveSpeed.z < 0.0f) {
                    f32 newZ = m_vecFrictionMoveSpeed.z + 0.3f;
                    CVectorPad bounce;
                    bounce.pad = m_vecFrictionMoveSpeed.pad;
                    bounce.y = m_vecFrictionMoveSpeed.y;
                    bounce.x = m_vecFrictionMoveSpeed.x;
                    bounce.z = (newZ > 0.2f) ? newZ : 0.2f;
                    bounce.x += (f32)(s32)((FUN_00408058() & 7) - 3) * 0.01f;
                    bounce.y += (f32)(s32)((FUN_00408058() & 7) - 3) * 0.01f;
                    FUN_003562c0(this, &bounce);
                    FUN_00154c38(0x55, m_matrix.pos, 0);
                    f32 r1 = (f32)(s32)((FUN_00408058() & 0xF) - 7) * 0.1f;
                    f32 r2 = (f32)(s32)((FUN_00408058() & 0xF) - 7) * 0.1f;
                    m_vecMoveSpeed.x += r1;
                    m_vecMoveSpeed.y += r2;
                    m_vecMoveSpeed.z += 0.0f;
                    u32 bounces = m_nBeachballBounces + 1;
                    if (bounces > 0xFA) {
                        bounces = 0xFA;
                    }
                    m_nBeachballBounces = (u8)bounces;
                    FUN_0045f378(D_004FF1C8, D_0049B098, bounces & 0xFF);
                    CVectorPad msgPos = m_matrix.pos;
                    FUN_0016b888(0.6f, 0.5f, &msgPos, D_004FF1C8, 0xFF, 0x32, 0);
                    FUN_0028a270(0, m_nBeachballBounces);
                }
            }
        }
    }

    if (m_bFlag23) {
        m_bFlag15 = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00131748);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::Render() {
    if (m_bFlag38) {
        return;
    }
    if (m_nRefModelIndex != -1 && ObjectCreatedBy == 3 && ((m_nObjectFlags >> 23) & 1)) {
        void* mi = (m_nRefModelIndex < D_004CD10C) ? D_00486518[m_nRefModelIndex] : NULL;
        FUN_00395190(mi, m_aColIndices1, m_aColIndices2);
    }
    if (ObjectCreatedBy == 4) {
        FUN_00175198(0xB, 0);
    }
    FUN_003c3e58(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_001320d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CEntity* CObject::AttachToEntity(CEntity* entity, CVector* offset, u8 bone) {
    if (entity == NULL) {
        return NULL;
    }
    m_pAttachedTo = entity;
    m_nAttachBone = bone;
    FUN_0036d480(entity, &m_pAttachedTo);
    m_objectMatrix = m_matrix;
    if (m_pObjectMatrix != NULL) {
        m_pObjectMatrix->right.x = m_objectMatrix.right.x;
        m_pObjectMatrix->right.y = m_objectMatrix.right.y;
        m_pObjectMatrix->right.z = m_objectMatrix.right.z;
        m_pObjectMatrix->up.x = m_objectMatrix.up.x;
        m_pObjectMatrix->up.y = m_objectMatrix.up.y;
        m_pObjectMatrix->up.z = m_objectMatrix.up.z;
        m_pObjectMatrix->at.x = m_objectMatrix.at.x;
        m_pObjectMatrix->at.y = m_objectMatrix.at.y;
        m_pObjectMatrix->at.z = m_objectMatrix.at.z;
        m_pObjectMatrix->pos.x = m_objectMatrix.pos.x;
        m_pObjectMatrix->pos.y = m_objectMatrix.pos.y;
        m_pObjectMatrix->pos.z = m_objectMatrix.pos.z;
    }
    m_objectMatrix.pos = *(CVectorPad*)offset;
    if (entity->m_nFlags1_3 == 2) {
        m_pCollidingEntity = entity;
    }
    if (m_bFlag11) {
        m_bFlag11 = 0;
        FUN_00347c28(this);
    }
    UpdateAttach();
    return entity;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00132198);
#endif

void CObject::DetachFromEntity() {
    m_pAttachedTo = NULL;
    m_pCollidingEntity = NULL;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::UpdateAttach() {
    CEntity* target = m_pAttachedTo;
    if (target == NULL) {
        return;
    }
    CMatrix mat;
    CVector worldPos;
    if (target->m_nFlags1_3 == 3) {
        CMatrix* boneMat = FUN_001fa7d0(target, m_nAttachBone);
        mat.right.x = boneMat->right.x;
        mat.right.y = boneMat->right.y;
        mat.right.z = boneMat->right.z;
        mat.up.x = boneMat->up.x;
        mat.up.y = boneMat->up.y;
        mat.up.z = boneMat->up.z;
        mat.at.x = boneMat->at.x;
        mat.at.y = boneMat->at.y;
        mat.at.z = boneMat->at.z;
        worldPos.x = mat.right.x * m_objectMatrix.pos.x + mat.up.x * m_objectMatrix.pos.y + mat.at.x * m_objectMatrix.pos.z + boneMat->pos.x;
        worldPos.y = mat.right.y * m_objectMatrix.pos.x + mat.up.y * m_objectMatrix.pos.y + mat.at.y * m_objectMatrix.pos.z + boneMat->pos.y;
        worldPos.z = mat.right.z * m_objectMatrix.pos.x + mat.up.z * m_objectMatrix.pos.y + mat.at.z * m_objectMatrix.pos.z + boneMat->pos.z;
        CPhysical* pUnk = *(CPhysical**)((u8*)target + 0x858);
        if (pUnk != NULL && pUnk->m_nFlags1_3 == 2) {
            worldPos.z += D_004CD110 * pUnk->m_vecFrictionMoveSpeed.z;
            worldPos.x += D_004CD110 * pUnk->m_vecFrictionMoveSpeed.x;
            worldPos.y += D_004CD110 * pUnk->m_vecFrictionMoveSpeed.y;
        }
    } else {
        mat.right.x = target->m_matrix.right.x;
        mat.right.y = target->m_matrix.right.y;
        mat.right.z = target->m_matrix.right.z;
        mat.up.x = target->m_matrix.up.x;
        mat.up.y = target->m_matrix.up.y;
        mat.up.z = target->m_matrix.up.z;
        mat.at.x = target->m_matrix.at.x;
        mat.at.y = target->m_matrix.at.y;
        mat.at.z = target->m_matrix.at.z;
        worldPos.x = mat.right.x * m_objectMatrix.pos.x + mat.up.x * m_objectMatrix.pos.y + mat.at.x * m_objectMatrix.pos.z + target->m_matrix.pos.x;
        worldPos.y = mat.right.y * m_objectMatrix.pos.x + mat.up.y * m_objectMatrix.pos.y + mat.at.y * m_objectMatrix.pos.z + target->m_matrix.pos.y;
        worldPos.z = mat.right.z * m_objectMatrix.pos.x + mat.up.z * m_objectMatrix.pos.y + mat.at.z * m_objectMatrix.pos.z + target->m_matrix.pos.z;
    }

    FUN_0018fa50(this, 2);
    m_matrix.right.x = mat.right.x * m_objectMatrix.right.x + mat.up.x * m_objectMatrix.right.y + mat.at.x * m_objectMatrix.right.z;
    m_matrix.right.y = mat.right.y * m_objectMatrix.right.x + mat.up.y * m_objectMatrix.right.y + mat.at.y * m_objectMatrix.right.z;
    m_matrix.right.z = mat.right.z * m_objectMatrix.right.x + mat.up.z * m_objectMatrix.right.y + mat.at.z * m_objectMatrix.right.z;
    m_matrix.up.x = mat.right.x * m_objectMatrix.up.x + mat.up.x * m_objectMatrix.up.y + mat.at.x * m_objectMatrix.up.z;
    m_matrix.up.y = mat.right.y * m_objectMatrix.up.x + mat.up.y * m_objectMatrix.up.y + mat.at.y * m_objectMatrix.up.z;
    m_matrix.up.z = mat.right.z * m_objectMatrix.up.x + mat.up.z * m_objectMatrix.up.y + mat.at.z * m_objectMatrix.up.z;
    m_matrix.at.x = mat.right.x * m_objectMatrix.at.x + mat.up.x * m_objectMatrix.at.y + mat.at.x * m_objectMatrix.at.z;
    m_matrix.at.y = mat.right.y * m_objectMatrix.at.x + mat.up.y * m_objectMatrix.at.y + mat.at.y * m_objectMatrix.at.z;
    m_matrix.at.z = mat.right.z * m_objectMatrix.at.x + mat.up.z * m_objectMatrix.at.y + mat.at.z * m_objectMatrix.at.z;
    m_matrix.pos.x = worldPos.x;
    m_matrix.pos.y = worldPos.y;
    m_matrix.pos.z = worldPos.z;
    if (m_pMatrix != NULL) {
        m_pMatrix->right.x = m_matrix.right.x;
        m_pMatrix->right.y = m_matrix.right.y;
        m_pMatrix->right.z = m_matrix.right.z;
        m_pMatrix->up.x = m_matrix.up.x;
        m_pMatrix->up.y = m_matrix.up.y;
        m_pMatrix->up.z = m_matrix.up.z;
        m_pMatrix->at.x = m_matrix.at.x;
        m_pMatrix->at.y = m_matrix.at.y;
        m_pMatrix->at.z = m_matrix.at.z;
        m_pMatrix->pos.x = m_matrix.pos.x;
        m_pMatrix->pos.y = m_matrix.pos.y;
        m_pMatrix->pos.z = m_matrix.pos.z;
    }
    FUN_0018f8f8(this);
    u32 targetType = m_pAttachedTo->m_nFlags1_3;
    if (targetType == 2 || targetType == 4 || targetType == 3) {
        CPhysical* phys = (CPhysical*)m_pAttachedTo;
        FUN_003562c0(this, &phys->m_vecFrictionMoveSpeed);
        CPhysical* phys2 = (CPhysical*)m_pAttachedTo;
        m_vecMoveSpeed = phys2->m_vecMoveSpeed;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/object", FUN_00132328);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::DoDamageEffect(CVector* pos, s32 secondary) {
    u8 effect = secondary ? m_nDamageEffect1 : m_nDamageEffect0;
    CVectorPad p;
    switch (effect) {
    case 1:
        p = *(CVectorPad*)pos;
        FUN_00291250(&p, this);
        break;
    case 2:
        p = *(CVectorPad*)pos;
        FUN_002912b8(&p, this);
        break;
    case 3:
        p = *(CVectorPad*)pos;
        FUN_00291548(&p, this);
        break;
    case 4:
        p = *(CVectorPad*)pos;
        FUN_00291a88(&p, this);
        break;
    case 5:
        p = *(CVectorPad*)pos;
        FUN_002917d8(&p, this);
        break;
    case 7:
        p = *(CVectorPad*)pos;
        FUN_00291c78(&p, this);
        break;
    case 8:
        p = *(CVectorPad*)pos;
        FUN_00291ed0(&p);
        break;
    case 9:
        p = *(CVectorPad*)pos;
        FUN_00290c98(&p, this);
        break;
    case 10:
        p = *(CVectorPad*)pos;
        FUN_00290e88(&p, this);
        break;
    default:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00132c50);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::BreakObject() {
    if (m_pUnk1C4 != NULL) {
        FUN_002be8d0(m_pUnk1C4);
    }
    m_bFlag9 = 0;
    m_bUsesCollision = 0;
    if (!m_bFlag11 && !m_bFlag43) {
        FUN_00347ca0(this);
    }
    m_bFlag11 = 1;
    m_bFlag18 = 1;
    FUN_00356288(0.0f, 0.0f, 0.0f, this);
    m_vecMoveSpeed.z = 0.0f;
    m_vecMoveSpeed.x = 0.0f;
    m_vecMoveSpeed.y = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00132e68);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool CObject::SpecialObjectDamage(f32 amount, bool bFromExplosion) {
    if (m_nHealth < 1) {
        return false;
    }
    amount *= m_fCollisionDamageMultiplier;
    if (amount > 127.0f) {
        amount = 127.0f;
    }
    s32 hp = (s32)m_nHealth - (s32)(s8)(s32)amount;
    m_nHealth = (s8)hp;
    if (hp <= 0) {
        if (m_nCollisionDamageEffect == 1 || m_nCollisionDamageEffect == 4) {
            m_bFlag25 = 1;
        }
        if (m_bFlag25) {
            m_nHealth = 0;
            m_bFlag9 = 0;
            CVectorPad pos = m_matrix.pos;
            DoDamageEffect((CVector*)&pos, 0);
            return true;
        }
        CVectorPad pos = m_matrix.pos;
        DoDamageEffect((CVector*)&pos, 1);
        BreakObject();
        FUN_0018fa50(this, 1);
        FUN_00196940(this);
        typedef void (*DtorFn)(CObject*, s32);
        DtorFn dtor = *(DtorFn*)((u8*)m_vtable + 0x10);
        dtor(this, 3);
    } else if (!bFromExplosion) {
        CVectorPad pos = m_matrix.pos;
        DoDamageEffect((CVector*)&pos, 0);
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00132f30);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::ObjectDamage(f32 amount) {
    if (SpecialObjectDamage(amount, false)) {
        return;
    }
    if (m_nCollisionDamageEffect == 0 || !m_bFlag23) {
        return;
    }
    if (amount * m_fCollisionDamageMultiplier > 150.0f) {
        switch (m_nCollisionDamageEffect) {
        case 1: {
            m_bFlag25 = 1;
            CVectorPad pos = m_matrix.pos;
            DoDamageEffect((CVector*)&pos, 0);
            break;
        }
        case 3: {
            CVectorPad pos = m_matrix.pos;
            DoDamageEffect((CVector*)&pos, 1);
            BreakObject();
            break;
        }
        case 4: {
            if (m_bFlag25) {
                CVectorPad pos = m_matrix.pos;
                DoDamageEffect((CVector*)&pos, 1);
                BreakObject();
            } else {
                m_bFlag25 = 1;
                CVectorPad pos = m_matrix.pos;
                DoDamageEffect((CVector*)&pos, 0);
            }
            break;
        }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_001330d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::RefModelInfo(s32 modelId) {
    m_nRefModelIndex = (s16)modelId;
    void* mi = (modelId < D_004CD10C) ? D_00486518[modelId] : NULL;
    FUN_001ceb00(mi);
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00133258);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::Teleport(CVector vecPos) {
    FUN_0018fa50(this, 2);
    FUN_00472688(vecPos.x, vecPos.y, vecPos.z, this);
    if (m_pMatrix != NULL) {
        m_pMatrix->right.x = m_matrix.right.x;
        m_pMatrix->right.y = m_matrix.right.y;
        m_pMatrix->right.z = m_matrix.right.z;
        m_pMatrix->up.x = m_matrix.up.x;
        m_pMatrix->up.y = m_matrix.up.y;
        m_pMatrix->up.z = m_matrix.up.z;
        m_pMatrix->at.x = m_matrix.at.x;
        m_pMatrix->at.y = m_matrix.at.y;
        m_pMatrix->at.z = m_matrix.at.z;
        m_pMatrix->pos.x = m_matrix.pos.x;
        m_pMatrix->pos.y = m_matrix.pos.y;
        m_pMatrix->pos.z = m_matrix.pos.z;
    }
    FUN_003c3208(this);
    FUN_0018f8f8(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_001332a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::DeleteAllTempObjects() {
    CPool* pool = D_00487AA4;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CObject* obj = NULL;
        if (i >= 0 && i < pool->m_nSize && !(pool->m_byteMap[i] & 0x80)) {
            obj = (CObject*)((u8*)pool->m_pSlots + i * sizeof(CObject));
        }
        if (obj != NULL && obj->ObjectCreatedBy == 3) {
            FUN_0018fa50(obj, 1);
            typedef void (*DtorFn)(CObject*, s32);
            DtorFn dtor = *(DtorFn*)((u8*)obj->m_vtable + 0x10);
            dtor(obj, 3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00133398);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::DeleteAllMissionObjects() {
    CPool* pool = D_00487AA4;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CObject* obj = NULL;
        if (i >= 0 && i < pool->m_nSize && !(pool->m_byteMap[i] & 0x80)) {
            obj = (CObject*)((u8*)pool->m_pSlots + i * sizeof(CObject));
        }
        if (obj != NULL && obj->ObjectCreatedBy == 2) {
            FUN_0018fa50(obj, 1);
            typedef void (*DtorFn)(CObject*, s32);
            DtorFn dtor = *(DtorFn*)((u8*)obj->m_vtable + 0x10);
            dtor(obj, 3);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00133480);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::DeleteAllTempObjectsInArea(CVector point, f32 fRadius) {
    CPool* pool = D_00487AA4;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CObject* obj = NULL;
        if (i >= 0 && i < pool->m_nSize && !(pool->m_byteMap[i] & 0x80)) {
            obj = (CObject*)((u8*)pool->m_pSlots + i * sizeof(CObject));
        }
        if (obj != NULL && obj->ObjectCreatedBy == 3) {
            f32 dx = point.x - obj->m_matrix.pos.x;
            f32 dy = point.y - obj->m_matrix.pos.y;
            f32 dz = point.z - obj->m_matrix.pos.z;
            if (dx * dx + dy * dy + dz * dz < fRadius * fRadius) {
                FUN_0018fa50(obj, 1);
                typedef void (*DtorFn)(CObject*, s32);
                DtorFn dtor = *(DtorFn*)((u8*)obj->m_vtable + 0x10);
                dtor(obj, 3);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00133568);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" bool FUN_001336b0(CObject* pObject) {
    extern bool FUN_00133700(CObject* pObject);
    if (!FUN_00133700(pObject)) {
        return false;
    }
    bool ret = true;
    if (!pObject->m_bFlag23) {
        ret = pObject->m_pEntryInfoList != NULL;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_001336b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" bool FUN_00133700(CObject* pObject) {
    if (pObject == NULL) {
        return false;
    }
    s32 idx = FUN_00473000(D_00487AA4, pObject);
    if (idx < 0) {
        return false;
    }
    return !(D_00487AA4->m_nSize < idx);
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00133700);
#endif
