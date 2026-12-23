#include "CObject.h"
#include "CDummyObject.h"
#include "CFire.h"
#include "CModelInfo.h"
#include "CPool.h"
#include "CPed.h"

extern "C" {
    extern u8 D_0048F848[];
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern s32 gRadar __asm__("D_0048F548");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void** ms_modelInfoPtrs __asm__("D_00486518");
    extern u16 CObject_nNoTempObjects __asm__("D_004819E8");
    extern u16 gpModelIndices[] __asm__("D_0048A040");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern u8 mod_Buoyancy[] __asm__("D_006F3F20");
    extern char gString[] __asm__("D_004FF1C8");
    extern const char D_0049B098[];

    void FUN_00346d08(void* self);
    void FUN_003470f0(void* self, s32 inChrg);
    void CFire_Extinguish(void* ptr) __asm__("FUN_002be8d0");
    void CRadar_Alloc() __asm__("FUN_00471a48");
    s32 CPool_GetObjectIndex(CPool* pool, void* ptr) __asm__("FUN_00472e20");
    void CRadar_ClearBlipForEntity(s32 audioMgr, s32 type, s32 idx) __asm__("FUN_001152e8");
    void CBaseModelInfo_AddRef(void* modelInfo) __asm__("FUN_001ceb00");
    void CBaseModelInfo_RemoveRef(void* modelInfo) __asm__("FUN_001ceb28");
    void DestroyRwMatrix(void* rwMatrix) __asm__("FUN_002c04c8");
    void* FUN_00472e68(CPool* pool);
    void* FUN_00472f80(CPool* pool, s32 handle);
    void FUN_00472fb8(CPool* pool, void* ptr);
    s32 FUN_00473000(CPool* pool, void* ptr);
    void ApplyVehicleModelHandling(s32 modelIndex, void* obj) __asm__("FUN_002d8448");
    s32 FUN_001921a0(f32 z, const CVectorPad& pos, void* outColPoint, void* outEntity,
                     s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies);

    void CPhysical_ProcessControl(CPhysical* self) __asm__("FUN_00348988");
    s32 cBuoyancy_ProcessBuoyancy(f32 unk, void* waterData, CEntity* ent, CVector* outBuoyancyForce, CVector* outBuoyancyPoint) __asm__("FUN_00369450");
    void CPhysical_ApplyMoveForce(f32 fx, f32 fy, f32 fz, CPhysical* self) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self) __asm__("FUN_00347e78");
    f32 PowF(f32 base, f32 exp) __asm__("FUN_0044aa28");
    void SetFrictionMoveSpeed(CPhysical* self, CVectorPad* force) __asm__("FUN_003562c0");
    u32 GetRandomNumber() __asm__("FUN_00408058");
    void FUN_00356288(f32 x, f32 y, f32 z, CPhysical* self);
    s32 FindPlayerVehicle() __asm__("FUN_0024a2d0");
    void FindPlayerCoors(CVector* outPos) __asm__("FUN_0024a150");
    CVectorPad* FindPlayerSpeed() __asm__("FUN_0024a238");
    void PlayOneShotScriptObject(s32 soundId, const CVectorPad& pos, s32 unk) __asm__("FUN_00154c38");
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    void FUN_0016b888(f32 x, f32 y, CVectorPad* pos, char* msg, s32 a4, s32 a5, s32 a6);
    void CStats_UpdateMaxArrayStat(s32 statId, s32 val) __asm__("FUN_0028a270");
    void SetVehicleColour(void* modelInfo, u8* col1, u8* col2) __asm__("FUN_00395190");
    void RwRenderStateSet(s32 a0, s32 a1) __asm__("FUN_00175198");
    void CEntity_Render(CEntity* self) __asm__("FUN_003c3e58");
    void CEntity_RegisterReference(CEntity* target, CEntity** ref) __asm__("FUN_0036d480");
    void CPhysical_AddToMovingList(CPhysical* self) __asm__("FUN_00347c28");
    CMatrix* GetPedBoneMatrix(CEntity* ped, u8 bone) __asm__("FUN_001fa7d0");
    void CWorld_Remove(CEntity* ent, s32 unk) __asm__("FUN_0018fa50");
    void CWorld_Add(CEntity* ent) __asm__("FUN_0018f8f8");
    void CWorld_RemoveReferencesToDeletedObject(CEntity* ent) __asm__("FUN_00196940");
    void FUN_00347ca0(CPhysical* self);
    void CPlaceable_SetPosn(f32 x, f32 y, f32 z, CPlaceable* self) __asm__("FUN_00472688");
    void UpdateRwFrame(CEntity* self) __asm__("FUN_003c3208");
    s32 CWorld_ProcessVerticalLine(f32 z, const CVectorPad* pos, void* outColPoint, void* outEntity, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5) __asm__("FUN_001921a0");

    void SpawnObjectDamageEffect1(CVectorPad* pos, CObject* obj) __asm__("FUN_00291250");
    void SpawnObjectDamageEffect2(CVectorPad* pos, CObject* obj) __asm__("FUN_002912b8");
    void SpawnObjectDamageEffect3(CVectorPad* pos, CObject* obj) __asm__("FUN_00291548");
    void SpawnObjectDamageEffect4(CVectorPad* pos, CObject* obj) __asm__("FUN_00291a88");
    void SpawnObjectDamageEffect5(CVectorPad* pos, CObject* obj) __asm__("FUN_002917d8");
    void SpawnObjectDamageEffect7(CVectorPad* pos, CObject* obj) __asm__("FUN_00291c78");
    void SpawnObjectDamageEffect8(CVectorPad* pos) __asm__("FUN_00291ed0");
    void SpawnObjectDamageEffect9(CVectorPad* pos, CObject* obj) __asm__("FUN_00290c98");
    void SpawnObjectDamageEffect10(CVectorPad* pos, CObject* obj) __asm__("FUN_00290e88");
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CObject::CObject() {
    m_vtable = D_0048F848;
    CObjectPlaceable* op = &m_objectPlaceable;
    op->m_pMatrix = NULL;
    op->m_bOwnsMatrix = 0;
    m_nStatus = 13;
    m_nFlags1_3 = 4;
    m_bObjFlag27 = 0;
    m_bIsLightObject = 0;
    m_bIsPickup = 0;
    m_bIsPickupInShopOutOfStock = 0;
    m_bGlassCracked = 0;
    m_bGlassBroken = 0;
    m_bHasBeenDamaged = 0;
    m_bUseVehicleColours = 0;
    m_bObjFlag25 = 0;
    m_nPad5B = 0xFF;
    m_nRefModelIndex = -1;
    m_fUprootLimit = 0.0f;
    m_nCollisionDamageEffect = 0;
    m_nSpecialCollisionResponseCases = 0;
    ObjectCreatedBy = 0;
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
    m_pCurSurface = NULL;
    m_pCollidingEntity = NULL;
    m_pAttachedTo = NULL;
    m_nBeachballBounces = 0;
    m_nHealth = 0;
    m_nDamageEffect0 = 0;
    m_nDamageEffect1 = 0;
    m_pFire = NULL;
    m_bObjFlag28 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00130dc8);
#endif

CObject::CObject(s32 modelIndex, bool createRW) {
    m_vtable = D_0048F848;
    CObjectPlaceable* op = &m_objectPlaceable;
    op->m_pMatrix = NULL;
    op->m_bOwnsMatrix = 0;
    if (createRW) {
        SetModelIndex(modelIndex);
    } else {
        SetModelIndexNoCreate(modelIndex);
    }
    Init();
    m_bObjFlag28 = 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CObject::CObject(CDummyObject* dummy) {
    m_vtable = D_0048F848;
    CObjectPlaceable* op = &m_objectPlaceable;
    op->m_pMatrix = NULL;
    op->m_bOwnsMatrix = 0;
    SetModelIndexNoCreate(dummy->m_nModelIndex);
    if (dummy->m_pRwObject != NULL) {
        AttachToRwObject(dummy->m_pRwObject);
    } else {
        m_matrix = dummy->m_matrix;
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
    }
    m_objectPlaceable.m_matrix = dummy->m_matrix;
    if (m_objectPlaceable.m_pMatrix != NULL) {
        m_objectPlaceable.m_pMatrix->right.x = m_objectPlaceable.m_matrix.right.x;
        m_objectPlaceable.m_pMatrix->right.y = m_objectPlaceable.m_matrix.right.y;
        m_objectPlaceable.m_pMatrix->right.z = m_objectPlaceable.m_matrix.right.z;
        m_objectPlaceable.m_pMatrix->up.x = m_objectPlaceable.m_matrix.up.x;
        m_objectPlaceable.m_pMatrix->up.y = m_objectPlaceable.m_matrix.up.y;
        m_objectPlaceable.m_pMatrix->up.z = m_objectPlaceable.m_matrix.up.z;
        m_objectPlaceable.m_pMatrix->at.x = m_objectPlaceable.m_matrix.at.x;
        m_objectPlaceable.m_pMatrix->at.y = m_objectPlaceable.m_matrix.at.y;
        m_objectPlaceable.m_pMatrix->at.z = m_objectPlaceable.m_matrix.at.z;
        m_objectPlaceable.m_pMatrix->pos.x = m_objectPlaceable.m_matrix.pos.x;
        m_objectPlaceable.m_pMatrix->pos.y = m_objectPlaceable.m_matrix.pos.y;
        m_objectPlaceable.m_pMatrix->pos.z = m_objectPlaceable.m_matrix.pos.z;
    }
    dummy->DetachFromRwObject();
    Init();
    m_bObjFlag28 = 0;
    m_nType = dummy->m_nType;
    m_nStatus = dummy->m_nStatus;
}
#else
__asm__(".section .text\n\t.balign 8\n");
INCLUDE_ASM("asm/nonmatchings/object", FUN_00130fe8);
#endif

#ifdef NON_MATCHING
// CObject::~CObject (register/scheduling diff only)
CObject::~CObject() {
    m_vtable = D_0048F848;
    if (m_pFire != NULL) {
        m_pFire->Extinguish();
    }
    if (gRadar == 0) {
        CRadar_Alloc();
    }
    CRadar_ClearBlipForEntity(gRadar, 3, CPool_GetObjectIndex(ms_pObjectPool, this));
    if (m_nRefModelIndex != -1) {
        CBaseModelInfo* modelInfo = (m_nRefModelIndex < CModelInfo::ms_numModelInfos)
            ? CModelInfo::ms_modelInfoPtrs[m_nRefModelIndex]
            : NULL;
        modelInfo->RemoveRef();
    }
    if (ObjectCreatedBy == TEMP_OBJECT && nNoTempObjects != 0) {
        nNoTempObjects--;
    }
    FUN_003470f0(this, 0);
}

extern "C" void FUN_00131248(CObject* pObject, s32 inChrg) {
    if (inChrg & 1) {
        delete pObject;
    } else {
        pObject->~CObject();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/object", FUN_00131248);
#endif

void* CObject::operator new(u32 sz) {
    return FUN_00472e68(ms_pObjectPool);
}

void* CObject::operator new(u32 sz, s32 handle) {
    return FUN_00472f80(ms_pObjectPool, handle);
}

void CObject::operator delete(void* ptr) {
    FUN_00472fb8(ms_pObjectPool, ptr);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::Init() {
    m_nDamageEffect0 = 0;
    m_nDamageEffect1 = 0;
    m_nFlags1_3 = 4;
    ApplyVehicleModelHandling(m_nModelIndex, this);
    m_bFlag11 = 1;
    m_nRefModelIndex = -1;
    ObjectCreatedBy = 1;
    m_bIsPickup = 0;
    m_bIsPickupInShopOutOfStock = 0;
    m_bGlassCracked = 0;
    m_bGlassBroken = 0;
    m_bHasBeenDamaged = 0;
    m_bUseVehicleColours = 0;
    m_bIsLightObject = 0;
    m_bIsStreetLight = 0;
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
    if (CWorld_ProcessVerticalLine(m_matrix.pos.z - 10.0f, &m_matrix.pos, colPoint, &groundEnt, 1, 0, 0, 0, 0) == 0) {
        m_pCurSurface = NULL;
    } else {
        m_pCurSurface = groundEnt;
    }

    u16 mi = (u16)m_nModelIndex;
    if (mi == gpModelIndices[0xC2 / 2] || mi == gpModelIndices[0xC4 / 2] ||
        mi == gpModelIndices[0xC6 / 2] || mi == gpModelIndices[0xC8 / 2] ||
        mi == gpModelIndices[0xCA / 2] || mi == gpModelIndices[0xCC / 2]) {
        m_nPhysicalFlags |= 0x400000000000000ULL;
    }

    u8* modelInfo = (m_nModelIndex < ms_numModelInfos) ? (u8*)ms_modelInfoPtrs[m_nModelIndex] : NULL;
    if (modelInfo[0x10] == 4) {
        m_bIsStreetLight = 1;
    }

    if (mi == gpModelIndices[6 / 2] || mi == gpModelIndices[0xE2 / 2] ||
        mi == gpModelIndices[10 / 2] || mi == gpModelIndices[0xC / 2] ||
        mi == gpModelIndices[0xE / 2] || mi == gpModelIndices[0x10 / 2] ||
        mi == gpModelIndices[8 / 2] || mi == gpModelIndices[2 / 2] ||
        mi == gpModelIndices[0xBA / 2] || mi == gpModelIndices[0xBC / 2]) {
        m_bObjFlag25 = 1;
    } else {
        m_bObjFlag25 = 0;
    }

    m_pFire = NULL;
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
    CPhysical_ProcessControl(this);

    CVector buoyancyForce;
    CVector buoyancyPoint;
    if (cBuoyancy_ProcessBuoyancy(m_fBuoyancy, mod_Buoyancy, this, &buoyancyForce, &buoyancyPoint) != 0) {
        m_bFlag11 = 0;
        m_nPhysicalFlags |= 0x400010000000000ULL;
        CPhysical_ApplyMoveForce(buoyancyPoint.x, buoyancyPoint.y, buoyancyPoint.z, this);
        CPhysical_ApplyTurnForce(buoyancyPoint.x, buoyancyPoint.y, buoyancyPoint.z,
                     buoyancyForce.x, buoyancyForce.y, buoyancyForce.z, this);
        f32 damp = PowF(0.97f, ms_fTimeStep);
        CVectorPad friction;
        friction.x = m_vecFrictionMoveSpeed.x * damp;
        friction.y = m_vecFrictionMoveSpeed.y * damp;
        friction.z = m_vecFrictionMoveSpeed.z * damp;
        ::SetFrictionMoveSpeed(this, &friction);
        m_vecMoveSpeed.x *= damp;
        m_vecMoveSpeed.y *= damp;
        m_vecMoveSpeed.z *= damp;
    }

    u16 mi = (u16)m_nModelIndex;
    if ((mi == gpModelIndices[0x8A / 2] || mi == gpModelIndices[0xBE / 2] || mi == gpModelIndices[0xC0 / 2]) &&
        m_bCollisionDamaged && m_bUsesCollision && (GetRandomNumber() & 0x1F) == 10) {
        m_bFlag9 = 0;
        m_bUsesCollision = 0;
        m_bFlag18 = 1;
        FUN_00356288(0.0f, 0.0f, 0.0f, this);
        m_nPhysicalFlags &= ~0x200000000ULL;
    }

    if (mi == gpModelIndices[0xF2 / 2]) {
        f32 scale = m_fTurnMass * -0.05f;
        CVector torque;
        torque.x = scale * m_vecFrictionMoveSpeed.x;
        torque.y = scale * m_vecFrictionMoveSpeed.y;
        torque.z = scale * m_vecFrictionMoveSpeed.z;
        CVector upNeg;
        upNeg.x = -m_matrix.up.x;
        upNeg.y = -m_matrix.up.y;
        upNeg.z = -m_matrix.up.z;
        CPhysical_ApplyTurnForce(torque.x, torque.y, torque.z, upNeg.x, upNeg.y, upNeg.z, this);

        f32 speedSq = m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                      m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y +
                      m_vecFrictionMoveSpeed.z * m_vecFrictionMoveSpeed.z;
        f32 damp = PowF(1.0f - speedSq * 0.2f, ms_fTimeStep);
        CVectorPad friction;
        friction.x = m_vecFrictionMoveSpeed.x * damp;
        friction.y = m_vecFrictionMoveSpeed.y * damp;
        friction.z = m_vecFrictionMoveSpeed.z * damp;
        ::SetFrictionMoveSpeed(this, &friction);
    }

    if (mi == gpModelIndices[0xF4 / 2]) {
        typedef s32 (*IsVisibleFn)(CObject*);
        IsVisibleFn* vtable = (IsVisibleFn*)m_vtable;
        if (vtable[0x14 / sizeof(IsVisibleFn)](this) == 0) {
            f32 xySpeed = sqrtf_inline(m_vecFrictionMoveSpeed.x * m_vecFrictionMoveSpeed.x +
                                       m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y);
            f32 damp = PowF(0.95f, ms_fTimeStep);
            CVectorPad friction;
            friction.x = m_vecFrictionMoveSpeed.x * damp;
            friction.y = m_vecFrictionMoveSpeed.y * damp;
            friction.pad = m_vecFrictionMoveSpeed.pad;
            friction.z = m_vecFrictionMoveSpeed.z + (xySpeed - sqrtf_inline(friction.x * friction.x + friction.y * friction.y));
            ::SetFrictionMoveSpeed(this, &friction);

            if (FindPlayerVehicle() == 0) {
                CVector playerPos;
                FindPlayerCoors(&playerPos);
                f32 dx = playerPos.x - m_matrix.pos.x;
                FindPlayerCoors(&playerPos);
                f32 dy = playerPos.y - m_matrix.pos.y;
                FindPlayerCoors(&playerPos);
                f32 dz = playerPos.z - m_matrix.pos.z;

                if (dz > 0.0f && dz < 1.5f && sqrtf_inline(dx * dx + dy * dy) < 1.0f) {
                    CVectorPad* pSpeed = FindPlayerSpeed();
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
                            ::SetFrictionMoveSpeed(this, &kick);
                            PlayOneShotScriptObject(0x55, m_matrix.pos, 0);
                            f32 r1 = (f32)(s32)((GetRandomNumber() & 0xF) - 7) * 0.1f;
                            f32 r2 = (f32)(s32)((GetRandomNumber() & 0xF) - 7) * 0.1f;
                            m_vecMoveSpeed.x += r1;
                            m_vecMoveSpeed.y += r2;
                            m_vecMoveSpeed.z += 0.0f;
                            if (m_nBeachballBounces != 0) {
                                m_nBeachballBounces++;
                            }
                            if (m_nBeachballBounces != 0) {
                                FormatString(gString, D_0049B098, m_nBeachballBounces);
                                CVectorPad msgPos = m_matrix.pos;
                                FUN_0016b888(0.6f, 0.5f, &msgPos, gString, 0xFF, 0x32, 0);
                                CStats_UpdateMaxArrayStat(0, m_nBeachballBounces);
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
                    bounce.x += (f32)(s32)((GetRandomNumber() & 7) - 3) * 0.01f;
                    bounce.y += (f32)(s32)((GetRandomNumber() & 7) - 3) * 0.01f;
                    ::SetFrictionMoveSpeed(this, &bounce);
                    PlayOneShotScriptObject(0x55, m_matrix.pos, 0);
                    f32 r1 = (f32)(s32)((GetRandomNumber() & 0xF) - 7) * 0.1f;
                    f32 r2 = (f32)(s32)((GetRandomNumber() & 0xF) - 7) * 0.1f;
                    m_vecMoveSpeed.x += r1;
                    m_vecMoveSpeed.y += r2;
                    m_vecMoveSpeed.z += 0.0f;
                    u32 bounces = m_nBeachballBounces + 1;
                    if (bounces > 0xFA) {
                        bounces = 0xFA;
                    }
                    m_nBeachballBounces = (u8)bounces;
                    FormatString(gString, D_0049B098, bounces & 0xFF);
                    CVectorPad msgPos = m_matrix.pos;
                    FUN_0016b888(0.6f, 0.5f, &msgPos, gString, 0xFF, 0x32, 0);
                    CStats_UpdateMaxArrayStat(0, m_nBeachballBounces);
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

void CObject::Render() {
    if (m_bFlag38) {
        return;
    }
    if (m_nRefModelIndex != -1 && ObjectCreatedBy == 3) {
        bool isLight = m_bIsLightObject;
        if (isLight) {
            void* mi = (m_nRefModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[m_nRefModelIndex] : NULL;
            SetVehicleColour(mi, m_aColIndices1, m_aColIndices2);
        }
    }
    if (ObjectCreatedBy == 4) {
        RwRenderStateSet(0xB, 0);
    }
    CEntity_Render(this);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CEntity* CObject::AttachToEntity(CEntity* entity, CVector* offset, u8 bone) {
    if (entity == NULL) {
        return NULL;
    }
    m_pAttachedTo = entity;
    m_nAttachBone = bone;
    CEntity_RegisterReference(entity, &m_pAttachedTo);
    m_objectPlaceable.m_matrix = m_matrix;
    if (m_objectPlaceable.m_pMatrix != NULL) {
        m_objectPlaceable.m_pMatrix->right.x = m_objectPlaceable.m_matrix.right.x;
        m_objectPlaceable.m_pMatrix->right.y = m_objectPlaceable.m_matrix.right.y;
        m_objectPlaceable.m_pMatrix->right.z = m_objectPlaceable.m_matrix.right.z;
        m_objectPlaceable.m_pMatrix->up.x = m_objectPlaceable.m_matrix.up.x;
        m_objectPlaceable.m_pMatrix->up.y = m_objectPlaceable.m_matrix.up.y;
        m_objectPlaceable.m_pMatrix->up.z = m_objectPlaceable.m_matrix.up.z;
        m_objectPlaceable.m_pMatrix->at.x = m_objectPlaceable.m_matrix.at.x;
        m_objectPlaceable.m_pMatrix->at.y = m_objectPlaceable.m_matrix.at.y;
        m_objectPlaceable.m_pMatrix->at.z = m_objectPlaceable.m_matrix.at.z;
        m_objectPlaceable.m_pMatrix->pos.x = m_objectPlaceable.m_matrix.pos.x;
        m_objectPlaceable.m_pMatrix->pos.y = m_objectPlaceable.m_matrix.pos.y;
        m_objectPlaceable.m_pMatrix->pos.z = m_objectPlaceable.m_matrix.pos.z;
    }
    m_objectPlaceable.m_matrix.pos = *(CVectorPad*)offset;
    if (entity->m_nFlags1_3 == 2) {
        m_pCollidingEntity = entity;
    }
    if (m_bFlag11) {
        m_bFlag11 = 0;
        CPhysical_AddToMovingList(this);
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
        CMatrix* boneMat = GetPedBoneMatrix(target, m_nAttachBone);
        mat.right.x = boneMat->right.x;
        mat.right.y = boneMat->right.y;
        mat.right.z = boneMat->right.z;
        mat.up.x = boneMat->up.x;
        mat.up.y = boneMat->up.y;
        mat.up.z = boneMat->up.z;
        mat.at.x = boneMat->at.x;
        mat.at.y = boneMat->at.y;
        mat.at.z = boneMat->at.z;
        worldPos.x = mat.right.x * m_objectPlaceable.m_matrix.pos.x + mat.up.x * m_objectPlaceable.m_matrix.pos.y + mat.at.x * m_objectPlaceable.m_matrix.pos.z + boneMat->pos.x;
        worldPos.y = mat.right.y * m_objectPlaceable.m_matrix.pos.x + mat.up.y * m_objectPlaceable.m_matrix.pos.y + mat.at.y * m_objectPlaceable.m_matrix.pos.z + boneMat->pos.y;
        worldPos.z = mat.right.z * m_objectPlaceable.m_matrix.pos.x + mat.up.z * m_objectPlaceable.m_matrix.pos.y + mat.at.z * m_objectPlaceable.m_matrix.pos.z + boneMat->pos.z;
        CPhysical* pAttachedTo = (CPhysical*)((CPed*)target)->m_attachedTo;
        if (pAttachedTo != NULL && pAttachedTo->m_nFlags1_3 == 2) {
            worldPos.z += ms_fTimeStep * pAttachedTo->m_vecFrictionMoveSpeed.z;
            worldPos.x += ms_fTimeStep * pAttachedTo->m_vecFrictionMoveSpeed.x;
            worldPos.y += ms_fTimeStep * pAttachedTo->m_vecFrictionMoveSpeed.y;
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
        worldPos.x = mat.right.x * m_objectPlaceable.m_matrix.pos.x + mat.up.x * m_objectPlaceable.m_matrix.pos.y + mat.at.x * m_objectPlaceable.m_matrix.pos.z + target->m_matrix.pos.x;
        worldPos.y = mat.right.y * m_objectPlaceable.m_matrix.pos.x + mat.up.y * m_objectPlaceable.m_matrix.pos.y + mat.at.y * m_objectPlaceable.m_matrix.pos.z + target->m_matrix.pos.y;
        worldPos.z = mat.right.z * m_objectPlaceable.m_matrix.pos.x + mat.up.z * m_objectPlaceable.m_matrix.pos.y + mat.at.z * m_objectPlaceable.m_matrix.pos.z + target->m_matrix.pos.z;
    }

    CWorld_Remove(this, 2);
    m_matrix.right.x = mat.right.x * m_objectPlaceable.m_matrix.right.x + mat.up.x * m_objectPlaceable.m_matrix.right.y + mat.at.x * m_objectPlaceable.m_matrix.right.z;
    m_matrix.right.y = mat.right.y * m_objectPlaceable.m_matrix.right.x + mat.up.y * m_objectPlaceable.m_matrix.right.y + mat.at.y * m_objectPlaceable.m_matrix.right.z;
    m_matrix.right.z = mat.right.z * m_objectPlaceable.m_matrix.right.x + mat.up.z * m_objectPlaceable.m_matrix.right.y + mat.at.z * m_objectPlaceable.m_matrix.right.z;
    m_matrix.up.x = mat.right.x * m_objectPlaceable.m_matrix.up.x + mat.up.x * m_objectPlaceable.m_matrix.up.y + mat.at.x * m_objectPlaceable.m_matrix.up.z;
    m_matrix.up.y = mat.right.y * m_objectPlaceable.m_matrix.up.x + mat.up.y * m_objectPlaceable.m_matrix.up.y + mat.at.y * m_objectPlaceable.m_matrix.up.z;
    m_matrix.up.z = mat.right.z * m_objectPlaceable.m_matrix.up.x + mat.up.z * m_objectPlaceable.m_matrix.up.y + mat.at.z * m_objectPlaceable.m_matrix.up.z;
    m_matrix.at.x = mat.right.x * m_objectPlaceable.m_matrix.at.x + mat.up.x * m_objectPlaceable.m_matrix.at.y + mat.at.x * m_objectPlaceable.m_matrix.at.z;
    m_matrix.at.y = mat.right.y * m_objectPlaceable.m_matrix.at.x + mat.up.y * m_objectPlaceable.m_matrix.at.y + mat.at.y * m_objectPlaceable.m_matrix.at.z;
    m_matrix.at.z = mat.right.z * m_objectPlaceable.m_matrix.at.x + mat.up.z * m_objectPlaceable.m_matrix.at.y + mat.at.z * m_objectPlaceable.m_matrix.at.z;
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
    CWorld_Add(this);
    u32 targetType = m_pAttachedTo->m_nFlags1_3;
    if (targetType == 2 || targetType == 4 || targetType == 3) {
        CPhysical* phys = (CPhysical*)m_pAttachedTo;
        ::SetFrictionMoveSpeed(this, &phys->m_vecFrictionMoveSpeed);
        CPhysical* phys2 = (CPhysical*)m_pAttachedTo;
        m_vecMoveSpeed = phys2->m_vecMoveSpeed;
    }
}
#else
__asm__(".section .text\n\t.balign 8\n");
INCLUDE_ASM("asm/nonmatchings/object", FUN_00132328);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void CObject::DoDamageEffect(CVector* pos, s32 secondary) {
    u8 effect = secondary ? m_nDamageEffect1 : m_nDamageEffect0;
    CVectorPad p;
    switch (effect) {
    case 1:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect1(&p, this);
        break;
    case 2:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect2(&p, this);
        break;
    case 3:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect3(&p, this);
        break;
    case 4:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect4(&p, this);
        break;
    case 5:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect5(&p, this);
        break;
    case 7:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect7(&p, this);
        break;
    case 8:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect8(&p);
        break;
    case 9:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect9(&p, this);
        break;
    case 10:
        p = *(CVectorPad*)pos;
        SpawnObjectDamageEffect10(&p, this);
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
    if (m_pFire != NULL) {
        CFire_Extinguish(m_pFire);
    }
    m_bFlag9 = 0;
    m_bUsesCollision = 0;
    if (!m_bFlag43 && !m_bFlag11) {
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
        CWorld_Remove(this, 1);
        CWorld_RemoveReferencesToDeletedObject(this);
        typedef void (*DtorFn)(CObject*, s32);
        DtorFn dtor = ((DtorFn*)m_vtable)[4];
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
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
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

void CObject::RefModelInfo(s32 modelId) {
    s32* maxModel = &ms_numModelInfos;
    m_nRefModelIndex = (s16)modelId;
    __asm__ volatile("" : : : "memory");
    void* mi = (modelId < *maxModel) ? ms_modelInfoPtrs[modelId] : NULL;
    CBaseModelInfo_AddRef(mi);
}

void CObject::Teleport(const CVector& vecPos) {
    CWorld_Remove(this, 2);
    CPlaceable_SetPosn(vecPos.x, vecPos.y, vecPos.z, this);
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
    UpdateRwFrame();
    CWorld_Add(this);
}

static inline CObject* GetObjectSlot(CPool* pool, s32 i) {
    if (i < 0 || i >= pool->m_nSize || (pool->m_byteMap[i] & 0x80)) {
        return NULL;
    }
    return (CObject*)((u8*)pool->m_pSlots + i * sizeof(CObject));
}

void CObject::DeleteAllTempObjects() {
    CPool* pool = ms_pObjectPool;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CObject* obj = GetObjectSlot(pool, i);
        if (obj != NULL && obj->ObjectCreatedBy == 3) {
            CWorld_Remove(obj, 1);
            typedef void (*DtorFn)(CObject*, s32);
            DtorFn dtor = *(DtorFn*)((u8*)obj->m_vtable + 0x10);
            dtor(obj, 3);
        }
    }
}

void CObject::DeleteAllMissionObjects() {
    CPool* pool = ms_pObjectPool;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CObject* obj = GetObjectSlot(pool, i);
        if (obj != NULL && obj->ObjectCreatedBy == 2) {
            CWorld_Remove(obj, 1);
            typedef void (*DtorFn)(CObject*, s32);
            DtorFn dtor = *(DtorFn*)((u8*)obj->m_vtable + 0x10);
            dtor(obj, 3);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CObject::DeleteAllTempObjectsInArea(const CVector& point, f32 fRadius) {
    CPool* pool = ms_pObjectPool;
    s32 size = pool->m_nSize;
    for (s32 i = 0; i < size; i++) {
        CObject* obj = GetObjectSlot(pool, i);
        if (obj != NULL && obj->ObjectCreatedBy == 3) {
            const CVectorPad& pos = obj->m_matrix.pos;
            f32 dx = point.x - pos.x;
            f32 dy = point.y - pos.y;
            f32 dz = point.z - pos.z;
            if (dx * dx + dy * dy + dz * dz < fRadius * fRadius) {
                CWorld_Remove(obj, 1);
                typedef void (*DtorFn)(CObject*, s32);
                DtorFn dtor = *(DtorFn*)((u8*)obj->m_vtable + 0x10);
                dtor(obj, 3);
            }
        }
    }
}
#else
__asm__(".section .text\n\t.balign 8\n");
INCLUDE_ASM("asm/nonmatchings/object", FUN_00133568);
#endif

bool IsObjectPointerValid(CObject* pObject) {
    if (!IsObjectInPool(pObject)) {
        return false;
    }
    if (!pObject->m_bIsBIGBuilding) {
        return pObject->m_pEntryInfoList != NULL;
    }
    return true;
}

bool IsObjectInPool(CObject* pObject) {
    bool isValid;
    if (pObject == NULL) {
        isValid = false;
    } else {
        s32 index = FUN_00473000(ms_pObjectPool, pObject);
        isValid = false;
        if (index >= 0) {
            isValid = index <= ms_pObjectPool->m_nSize;
        }
    }
    return isValid;
}
