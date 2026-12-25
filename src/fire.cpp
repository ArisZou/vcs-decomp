#include "common.h"
#include "CFire.h"
#include "CRect.h"
#include "CEntity.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CObject.h"
#include "CModelInfo.h"

extern "C" {
    extern volatile u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern void* ms_modelInfoPtrs __asm__("D_00486518");
    extern void* gpShadowExplosionTex __asm__("D_0048917C");
    extern CFireManager gFireManager __asm__("D_0051D7D0");
    extern const char* gScriptCommandNames __asm__("D_0072A590");
    extern char D_004B25D0[];
    extern u8 D_0051E1E0;

    s32 IsPedInControl(CEntity* ped) __asm__("FUN_001fd9e0");
    u32 FUN_003f4848(void* handling);
    void FUN_003f4828(void* handling, s32 val);
    void* FUN_0038e9f8(void* modelInfo, void* a1, void* a2);
    CEntity* FindPlayerPed() __asm__("FUN_0024a430");
    CEntity* FindPlayerVehicle() __asm__("FUN_0024a2d0");
    void CPed_SetFleePos(CEntity* ped, void* pos, s32 time) __asm__("FUN_00205a68");
    void CPed_SetFlee(CEntity* ped, CEntity* target, s32 time) __asm__("FUN_00205c20");
    void SetPedFleeEntity(CEntity* ped, s32 a1) __asm__("FUN_002185d0");
    void SetPedObjective(CEntity* ped, s32 a1) __asm__("FUN_003bb4e0");
    void CPed_SetTaskTargetEntity(CEntity* ped, s32 a1) __asm__("FUN_00218478");
    void SetMoveState(CEntity* ped, s32 a1) __asm__("FUN_001ef918");
    void SetPedState(CEntity* ped, s32 a1) __asm__("FUN_00219340");
    void CEventList_RegisterEvent(s32 type, s32 entityType, CEntity* victim, CEntity* criminal, s32 time) __asm__("FUN_002792c0");
    void CEventList_RegisterEventAtPos(s32 type, CVectorPad* pos, s32 time) __asm__("FUN_002794d8");
    s32 IsPlaneModel(s16 modelIndex) __asm__("FUN_001a8100");
    s32 IsCarModel(s16 modelIndex) __asm__("FUN_001a7e08");
    void FUN_0042aea8(CEntity* veh);
    s32 IsPedPlayer(CEntity* ped) __asm__("FUN_0020c310");
    u32 GetRandomNumber() __asm__("FUN_00408058");
    f32 RandFloat01() __asm__("FUN_004080b8");
    s64 Mul64(u64 a, s32 b) __asm__("FUN_00443bc8");
    void CEntity_RegisterReference(CEntity* entity, CEntity** ref) __asm__("FUN_0036d480");
    void CParticle_AddParticle(f32 size, s32 type, CVectorPad* pos, CVectorPad* dir, s32 a4, void* a5, s32 a6, s32 a7, s32 a8) __asm__("FUN_001e9040");
    void CParticle_AddParticleColor(f32 size, s32 type, CVectorPad* pos, CVectorPad* dir, s32 a4, void* rgba, s32 a6, s32 a7, s32 a8) __asm__("FUN_001e9078");
    s32 IsPedInVehicle(CEntity* ped) __asm__("FUN_00219d50");
    s32 CPed_InflictDamage(f32 dmg, CEntity* ped, CEntity* attacker, s32 weaponType, s32 bodyPart, s32 a5, s32 a6) __asm__("FUN_001d7940");
    void FUN_003e80a0(f32 dmg, CEntity* veh, CEntity* attacker, s32 weaponType, CVectorPad* pos);
    void SpecialObjectDamage(f32 dmg, CEntity* obj, s32 a2) __asm__("FUN_00132f30");
    void ProcessPedStateC(CEntity* ped) __asm__("FUN_00237fc8");
    void CShadows_StoreStaticShadow(f32 x1, f32 y1, f32 x2, f32 y2, f32 dist, f32 intensity, f32 scale, s32 a7, void* id, s32 type, void* tex, CVectorPad* pos, s32 alpha, u8 r, u8 g, u8 b) __asm__("FUN_003899b0");
    void CPointLights_AddLight(f32 range, f32 r, f32 g, f32 b, s32 fogType, CVectorPad* pos, CVectorPad* dir, s32 a7, s32 a8) __asm__("FUN_0040e1d0");
    s32 CanSetPedState(CEntity* ped) __asm__("FUN_001fdae0");
    void CPed_ResetPedState(CEntity* ped) __asm__("FUN_00201ef0");
    void CPed_SetLastPedState(CEntity* ped, s32 a1) __asm__("FUN_002190c0");
    void CPed_SetWanderPath(CEntity* ped, s32 a1) __asm__("FUN_00206568");
    void CPed_SetWaitState(CEntity* ped, s32 a1, s32 a2, s32 a3, s32 a4) __asm__("FUN_0020ed50");

#ifdef NON_MATCHING
    CFire* CFire_Ctor(CFire* self) __asm__("FUN_002bd340");
    CFireManager* CFireManager_Ctor(CFireManager* self) __asm__("FUN_002bd3d0");
    s32 CFireManager_GetNextFreeFireIndex(CFireManager* self) __asm__("FUN_002bd438");
#endif
    CFire* FUN_002bd340(CFire* self);
    CFireManager* FUN_002bd3d0(CFireManager* self);
    s32 FUN_002bd438(CFireManager* self);
    void CFireManager_Update(CFireManager* self) __asm__("FUN_002bd478");
#ifdef NON_MATCHING
    s32 CFireManager_IsAnyFireActive(CFireManager* self) __asm__("FUN_002bd4d8");
#else
    s32 FUN_002bd4d8(CFireManager* self);
#endif
    CFire* CFireManager_FindNearestFire(CFireManager* self, const CVector& vecPos, f32* pDistance, s32 bOnlyWithEntity) __asm__("FUN_002bd520");
    CFire* CFireManager_FindFurthestFire_NeverMindFireMen(CFireManager* self, const CVector& coords, f32 minRange, f32 maxRange) __asm__("FUN_002bd608");
    void CFireManager_StartFire(CFireManager* self, const CVectorPad& pos, f32 size, u8 propagation) __asm__("FUN_002bd6f0");
    CFire* CFireManager_StartFireOnEntity(CFireManager* self, CEntity* entityOnFire, CEntity* fleeFrom, f32 strength, u8 propagation) __asm__("FUN_002bd7c8");
    void FUN_002bdd68(CFire* self);
    void CFire_ProcessFire(CFire* self) __asm__("FUN_002bddc8");
    void CFire_Extinguish(CFire* self) __asm__("FUN_002be8d0");
    void CFireManager_ExtinguishPoint(CFireManager* self, const CVector& point, f32 range) __asm__("FUN_002be9f8");
    s32 CFireManager_ExtinguishPointWithWater(CFireManager* self, const CVector& point, f32 range) __asm__("FUN_002beab8");
    s32 CFireManager_StartScriptFire(CFireManager* self, const CVectorPad& pos, CEntity* target, f32 strength, u8 propagation) __asm__("FUN_002bee00");
    bool FUN_002bf020(CFireManager* self, s16 index);
    void FUN_002bf038(CFireManager* self, s16 index);
#ifdef NON_MATCHING
    void CFireManager_RemoveAllScriptFires(CFireManager* self) __asm__("FUN_002bf080");
    void CFireManager_ExtinguishAllFires(CFireManager* self) __asm__("FUN_002bf0e0");
    void CFireManager_Init(s32 bInit, s32 nFlags) __asm__("FUN_002bf140");
    void CFireManager_Reset() __asm__("FUN_002bf188");
    CRect* CRect_Ctor(CRect* rect) __asm__("FUN_002bf1a8");
    CRect* CRect_Init(CRect* rect, f32 left, f32 bottom, f32 right, f32 top) __asm__("FUN_002bf1d8");
#else
    void FUN_002bf080(CFireManager* self);
    void FUN_002bf0e0(CFireManager* self);
    void FUN_002bf140(s32 a0, s32 a1);
    void FUN_002bf188();
    CRect* FUN_002bf1a8(CRect* r);
    CRect* FUN_002bf1d8(CRect* r, f32 left, f32 bottom, f32 right, f32 top);
#endif
}

static inline f32 sqrtf(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline void CopyVecPad(CVectorPad& dst, const CVectorPad& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.pad = src.pad;
}

static inline u32 GetEntityType(CEntity* ent) {
    return ent->m_nFlags & 0xE;
}

static inline u32 GetEntityTypeShifted(CEntity* ent) {
    return ((s64)(ent->m_nFlags << 31) >> 32) & 7;
}

// Attachment carried by the VCS special entity type (0xE).
struct CFireAttachment {
    u8 m_pad00[0x04];               // 0x00..0x03
    u8 m_nUnk04;                    // 0x04
    u8 m_pad05[0x05];               // 0x05..0x09
    u8 m_aKey0A[4];                 // 0x0A..0x0D
    u8 m_pad0E[0x6A];               // 0x0E..0x77
    struct CFireAttachmentData* m_pData; // 0x78
    u8 m_pad7C[0x08];               // 0x7C..0x83
    void** m_vtable;                // 0x84
};

struct CFireAttachmentData {
    u8 m_pad00[0xC2];               // 0x00..0xC1
    s8 m_nTypeC2;                   // 0xC2
    u8 m_padC3[0x185];              // 0xC3..0x247
    f32 m_fUnk248;                  // 0x248
};

struct CSpecialEntity : public CEntity {
    u8 m_pad060[0x100];             // 0x060..0x15F
    CFireAttachment* m_pAttached;   // 0x160
    u8 m_pad164[0x0C];              // 0x164..0x16F
    CFire* m_pFire170;              // 0x170
    u8 m_pad174[0x04];              // 0x174..0x177
    CFire* m_pFire178;              // 0x178
};

static inline CFireAttachmentData* LoadAttachmentData(CFireAttachment* attachment, u8* result) {
    if (attachment->m_pData == NULL) {
        u32 key;
        __builtin_memcpy(&key, attachment->m_aKey0A, sizeof(key));
        attachment->m_pData = (CFireAttachmentData*)FUN_0038e9f8(attachment, &key, result);
        attachment->m_nUnk04 = result[0];
    }
    return attachment->m_pData;
}

// 0x002bd340: CFire::CFire()
#ifdef NON_MATCHING
CFire* CFire_Ctor(CFire* self) {
    self->m_bIsOngoing = 0;
    self->m_bIsScriptFire = 0;
    self->m_bPropagationFlag = 1;
    self->m_bAudioSet = 1;
    CVectorPad zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    CopyVecPad(self->m_vecPos, zero);
    self->m_nExtinguishTime = 0;
    self->m_nStartTime = 0;
    self->m_pEntity = NULL;
    self->m_pSource = NULL;
    self->m_fStrength = 0.8f;
    self->m_fWaterExtinguishCountdown = 1.0f;
    self->m_bExtinguishedWithWater = 0;
    self->m_bUnk04 = 0;
    return self;
}
#else
extern "C" CFire* FUN_002bd340(CFire* self) {
    self->m_bIsOngoing = 0;
    self->m_bIsScriptFire = 0;
    self->m_bPropagationFlag = 1;
    self->m_bAudioSet = 1;
    CVectorPad zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    CopyVecPad(self->m_vecPos, zero);
    self->m_nExtinguishTime = 0;
    self->m_nStartTime = 0;
    self->m_pEntity = NULL;
    self->m_pSource = NULL;
    self->m_fStrength = 0.8f;
    self->m_fWaterExtinguishCountdown = 1.0f;
    self->m_bExtinguishedWithWater = 0;
    self->m_bUnk04 = 0;
    return self;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/fire", func_002BD3C8);

// 0x002bd3d0: CFireManager::CFireManager()
#ifdef NON_MATCHING
CFireManager* CFireManager_Ctor(CFireManager* self) {
    CFire* fire = self->m_aFires;
    for (s32 i = 39; i != -1; i--) {
        CFire_Ctor(fire);
        fire++;
    }
    self->m_nTotalFires = 0;
    return self;
}
#else
extern "C" CFireManager* FUN_002bd3d0(CFireManager* self) {
    CFire* fire = self->m_aFires;
    for (s32 i = 39; i != -1; i--) {
        FUN_002bd340(fire);
        fire++;
    }
    self->m_nTotalFires = 0;
    return self;
}
#endif

// 0x002bd438: CFireManager::GetNextFreeFireIndex()
#ifdef NON_MATCHING
s32 CFireManager_GetNextFreeFireIndex(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (!self->m_aFires[i].m_bIsOngoing && !self->m_aFires[i].m_bIsScriptFire) {
            return i;
        }
    }
    return -1;
}
#else
extern "C" s32 FUN_002bd438(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (!self->m_aFires[i].m_bIsOngoing && !self->m_aFires[i].m_bIsScriptFire) {
            return i;
        }
    }
    return -1;
}
#endif

// 0x002bd478: CFireManager::Update()
#ifdef NON_MATCHING
void CFireManager_Update(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing) {
            CFire_ProcessFire(&self->m_aFires[i]);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bd478);
#endif

// 0x002bd4d8: CFireManager::IsAnyFireActive()
#ifdef NON_MATCHING
s32 CFireManager_IsAnyFireActive(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing && !self->m_aFires[i].m_bIsScriptFire && self->m_aFires[i].m_pEntity != NULL) {
            return 1;
        }
    }
    return 0;
}
#else
extern "C" s32 FUN_002bd4d8(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing && !self->m_aFires[i].m_bIsScriptFire && self->m_aFires[i].m_pEntity != NULL) {
            return 1;
        }
    }
    return 0;
}
#endif

// 0x002bd520: CFireManager::FindNearestFire()
#ifdef NON_MATCHING
CFire* CFireManager_FindNearestFire(CFireManager* self, const CVector& vecPos, f32* pDistance, s32 bOnlyWithEntity) {
    f32 minDist = 999999.0f;
    s32 minIdx = -1;
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing && !self->m_aFires[i].m_bIsScriptFire) {
            if (!bOnlyWithEntity || self->m_aFires[i].m_pEntity != NULL) {
                f32 dx = self->m_aFires[i].m_vecPos.x - vecPos.x;
                f32 dy = self->m_aFires[i].m_vecPos.y - vecPos.y;
                f32 dist = sqrtf(dx * dx + dy * dy);
                if (dist < minDist) {
                    minDist = dist;
                    minIdx = i;
                }
            }
        }
    }
    *pDistance = minDist;
    if (minIdx == -1) {
        return NULL;
    }
    return &self->m_aFires[minIdx];
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bd520);
#endif

// 0x002bd608: CFireManager::FindFurthestFire_NeverMindFireMen()
#ifdef NON_MATCHING
CFire* CFireManager_FindFurthestFire_NeverMindFireMen(CFireManager* self, const CVector& coords, f32 minRange, f32 maxRange) {
    f32 maxDist = 0.0f;
    s32 maxIdx = -1;
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing && !self->m_aFires[i].m_bIsScriptFire) {
            f32 dx = self->m_aFires[i].m_vecPos.x - coords.x;
            f32 dy = self->m_aFires[i].m_vecPos.y - coords.y;
            f32 dist = sqrtf(dx * dx + dy * dy);
            if (dist > minRange && dist < maxRange && dist > maxDist) {
                maxDist = dist;
                maxIdx = i;
            }
        }
    }
    if (maxIdx == -1) {
        return NULL;
    }
    return &self->m_aFires[maxIdx];
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bd608);
#endif

// 0x002bd6f0: CFireManager::StartFire(CVectorPad, f32, u8)
#ifdef NON_MATCHING
void CFireManager_StartFire(CFireManager* self, const CVectorPad& pos, f32 size, u8 propagation) {
    s32 idx = FUN_002bd438(self);
    if (idx != -1) {
        CFire* fire = &self->m_aFires[idx];
        fire->m_bPropagationFlag = propagation;
        fire->m_bAudioSet = 1;
        fire->m_bIsOngoing = 1;
        fire->m_bIsScriptFire = 0;
        fire->m_vecPos = pos;
        fire->m_nExtinguishTime = m_snTimeInMilliseconds + 10000;
        fire->m_pEntity = NULL;
        fire->m_pSource = NULL;
        fire->m_nNextTimeToAddFlames = 0;
        fire->m_nStartTime = m_snTimeInMilliseconds + 400;
        FUN_002bdd68(fire);
        fire->m_fStrength = size;
        fire->m_bExtinguishedWithWater = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bd6f0);
#endif

// 0x002bd7c8: CFireManager::StartFire(CEntity*, CEntity*, f32, u8)
#ifdef NON_MATCHING
CFire* CFireManager_StartFireOnEntity(CFireManager* self, CEntity* entityOnFire, CEntity* fleeFrom, f32 strength, u8 propagation) {
    u32 type = GetEntityType(entityOnFire);
    if (type == 6) {
        CPed* ped = (CPed*)entityOnFire;
        if (ped->m_pFire != NULL) {
            return NULL;
        }
        if (!IsPedInControl(entityOnFire)) {
            return NULL;
        }
    } else if (type == 8) {
        CObject* object = (CObject*)entityOnFire;
        if (object->m_nHealth < 1) {
            return NULL;
        }
        if (object->m_pFire != NULL) {
            return NULL;
        }
    } else if (type == 4) {
        CVehicle* vehicle = (CVehicle*)entityOnFire;
        if (vehicle->m_pCarFire != NULL) {
            return NULL;
        }
        if (vehicle->m_vehType == 0 && ((CAutomobile*)entityOnFire)->m_damageManager.GetEngineStatus() > 0xE0) {
            return NULL;
        }
    } else if (type == 0xE) {
        CSpecialEntity* special = (CSpecialEntity*)entityOnFire;
        CFireAttachment* attachment = special->m_pAttached;
        typedef s32 (*GetAttachmentTypeFn)(CFireAttachment*);
        s32 subType = (*(GetAttachmentTypeFn*)((void**)attachment->m_vtable)[0x24 / 4])(attachment);
        switch (subType) {
        case 0:
        case 1:
            if (special->m_pFire178 != NULL) {
                return NULL;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 8:
        case 9:
        case 10:
        case 11: {
            if (special->m_pFire170 != NULL) {
                return NULL;
            }
            u8 tmp[4];
            CFireAttachmentData* data = LoadAttachmentData(special->m_pAttached, tmp);
            if (data->m_fUnk248 < 250.0f) {
                u8 tmp2[12];
                CFireAttachmentData* data2 = LoadAttachmentData(special->m_pAttached, tmp2);
                if (data2->m_nTypeC2 != 5) {
                    return NULL;
                }
            }
            break;
        }
        }
    }

    s32 idx = FUN_002bd438(self);
    if (idx == -1) {
        return NULL;
    }

    CFire* fire = &self->m_aFires[idx];
    type = GetEntityType(entityOnFire);
    if (type == 6) {
        CPed* ped = (CPed*)entityOnFire;
        ped->m_pFire = fire;
        if (entityOnFire != FindPlayerPed()) {
            if (fleeFrom == NULL) {
                f32 pos2d[2];
                pos2d[0] = ped->m_matrix.pos.x;
                pos2d[1] = ped->m_matrix.pos.y;
                CPed_SetFleePos(entityOnFire, pos2d, 10000);
                SetPedFleeEntity(entityOnFire, 0);
            } else {
                CPed_SetFlee(entityOnFire, fleeFrom, 10000);
            }
            SetPedObjective(entityOnFire, 0);
            CPed_SetTaskTargetEntity(entityOnFire, 0);
            ped->m_fleeTimer = m_snTimeInMilliseconds + 10000;
            ped->m_nPedFlags0 &= ~(1ULL << 30);
            ped->SetMoveState(5);
            ped->SetMoveAnim(0);
            ped->SetPedState(0x20);
        }
        if (fleeFrom != NULL) {
            s32 evType = (ped->m_nPedType == 6) ? 15 : 14;
            CEventList_RegisterEvent(evType, 1, entityOnFire, fleeFrom, 10000);
        }
    } else if (type == 8) {
        ((CObject*)entityOnFire)->m_pFire = fire;
    } else if (type == 4) {
        CVehicle* vehicle = (CVehicle*)entityOnFire;
        vehicle->m_pCarFire = fire;
        s16 modelIdx = entityOnFire->m_nModelIndex;
        if (IsPlaneModel(modelIdx) || IsCarModel(modelIdx)) {
            FUN_0042aea8(entityOnFire);
        }
        if (fleeFrom != NULL) {
            CEventList_RegisterEvent(16, 2, entityOnFire, fleeFrom, 10000);
        }
    } else if (type == 0xE) {
        CSpecialEntity* special = (CSpecialEntity*)entityOnFire;
        CFireAttachment* attachment = special->m_pAttached;
        typedef s32 (*GetAttachmentTypeFn)(CFireAttachment*);
        s32 subType = (*(GetAttachmentTypeFn*)((void**)attachment->m_vtable)[0x24 / 4])(attachment);
        if (subType >= 0) {
            if (subType < 2) {
                special->m_pFire178 = fire;
            } else if (subType < 4) {
                special->m_pFire170 = fire;
            }
        }
    }

    fire->m_bIsOngoing = 1;
    fire->m_bExtinguishedWithWater = 0;
    fire->m_bIsScriptFire = 0;
    fire->m_vecPos = entityOnFire->GetPosition();

    if (entityOnFire != NULL && GetEntityType(entityOnFire) == 6 && ((CPed*)entityOnFire)->IsPlayer()) {
        fire->m_nExtinguishTime = m_snTimeInMilliseconds + 0xD05;
    } else if (GetEntityTypeShifted(entityOnFire) == 2) {
        u32 r = (u32)((Mul64(GetRandomNumber(), 1000) << 1) >> 32);
        fire->m_nExtinguishTime = m_snTimeInMilliseconds + r + 4000;
    } else {
        u32 r = (u32)((Mul64(GetRandomNumber(), 1000) << 1) >> 32);
        fire->m_nExtinguishTime = m_snTimeInMilliseconds + r + 10000;
    }

    fire->m_pEntity = entityOnFire;
    fire->m_nStartTime = m_snTimeInMilliseconds + 400;
    CEntity_RegisterReference(entityOnFire, &fire->m_pEntity);
    fire->m_pSource = fleeFrom;
    if (fleeFrom != NULL) {
        CEntity_RegisterReference(fleeFrom, &fire->m_pSource);
    }
    FUN_002bdd68(fire);
    fire->m_fStrength = strength;
    fire->m_bPropagationFlag = propagation;
    fire->m_bAudioSet = 1;
    fire->m_nNextTimeToAddFlames = 0;
    return fire;
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bd7c8);
#endif

// 0x002bdd68: CFire::ReportThisFire()
extern "C" void FUN_002bdd68(CFire* self) {
    gFireManager.m_nTotalFires++;
    CVectorPad pos = self->m_vecPos;
    CEventList_RegisterEventAtPos(7, &pos, 1000);
}

// 0x002bddc8: CFire::ProcessFire()
#ifdef NON_MATCHING
void CFire_ProcessFire(CFire* self) {
    self->m_fWaterExtinguishCountdown += ms_fTimeStep * 0.002f;
    if (self->m_fWaterExtinguishCountdown > 1.0f) {
        self->m_fWaterExtinguishCountdown = 1.0f;
    }

    if (self->m_pEntity != NULL) {
        self->m_vecPos = self->m_pEntity->GetPosition();
        u32 type = GetEntityType(self->m_pEntity);
        u32 shifted = GetEntityTypeShifted(self->m_pEntity);
        if (shifted == 3) {
            CPed* ped = (CPed*)self->m_pEntity;
            if (ped->m_bIsInWater) {
                CVectorPad pos = self->m_vecPos;
                CFire_Extinguish(self);
                pos.x += (f32)(s32)((GetRandomNumber() & 0xFF) - 0x80) * 0.015f;
                pos.y += (f32)(s32)((GetRandomNumber() & 0xFF) - 0x80) * 0.015f;
                pos.z += (f32)(u8)GetRandomNumber() * 0.005f;
                CVectorPad dir;
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.2f;
                CParticle_AddParticle(0.5f, 0x1F, &pos, &dir, 0, NULL, 0, 0, 0);
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.1f;
                CParticle_AddParticle(0.8f, 0x1F, &pos, &dir, 0, NULL, 0, 0, 0);
                return;
            }
            if (ped->m_pFire != self) {
                CFire_Extinguish(self);
                return;
            }
            if (ped->m_nMoveState != 4) {
                self->m_vecPos.z -= 1.0f;
            }
            CVehicle* vehicle;
            if (IsPedInVehicle(self->m_pEntity) && (vehicle = ped->m_pMyVehicle) != NULL) {
                if (vehicle->m_vehType == 0) {
                    vehicle->m_fHealth = 75.0f;
                }
            } else {
                if (self->m_pEntity == FindPlayerPed()) {
                    CPed_InflictDamage(ms_fTimeStep * 1.2f, self->m_pEntity, self->m_pSource, 0x21, 0, 0, 0);
                } else {
                    if (CPed_InflictDamage(ms_fTimeStep * 1.2f, self->m_pEntity, self->m_pSource, 0x21, 0, 0, 0)) {
                        ped->m_bFlag21 = 1;
                    }
                }
            }
        } else if (shifted == 2) {
            CVehicle* vehicle = (CVehicle*)self->m_pEntity;
            if (vehicle->m_pCarFire != self) {
                CFire_Extinguish(self);
                return;
            }
            if (!self->m_bIsScriptFire) {
                CVectorPad zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                FUN_003e80a0(ms_fTimeStep * 1.2f, self->m_pEntity, self->m_pSource, 0x21, &zero);
            }
        } else if (type == 8) {
            CObject* object = (CObject*)self->m_pEntity;
            if (object->m_pFire != self) {
                CFire_Extinguish(self);
                return;
            }
            if (!self->m_bIsScriptFire && !object->m_bFireProof) {
                SpecialObjectDamage(ms_fTimeStep + ms_fTimeStep, self->m_pEntity, 1);
            }
        }
    }

    if (FindPlayerVehicle() == NULL) {
        if (((CPed*)FindPlayerPed())->m_pFire == NULL &&
            !((CEntity*)FindPlayerPed())->m_bFireProof) {
            CEntity* player = FindPlayerPed();
            CVectorPad diff;
            diff.x = player->m_matrix.pos.x - self->m_vecPos.x;
            diff.y = player->m_matrix.pos.y - self->m_vecPos.y;
            diff.z = player->m_matrix.pos.z - self->m_vecPos.z;
            if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < 2.0f) {
                ProcessPedStateC(FindPlayerPed());
                CFireManager_StartFireOnEntity(&gFireManager, FindPlayerPed(), self->m_pSource, 0.8f, 1);
            }
        }
    }

    if (m_snTimeInMilliseconds > self->m_nNextTimeToAddFlames) {
        u32 delay = 400;
        if (self->m_fWaterExtinguishCountdown >= 0.3f) {
            delay = (self->m_fWaterExtinguishCountdown >= 0.7f) ? 80 : 200;
        }
        self->m_nNextTimeToAddFlames = m_snTimeInMilliseconds + delay;

        CVectorPad firePos = self->m_vecPos;
        f32 strength = self->m_fStrength;
        CEntity* entPtr = self->m_pEntity;
        if (entPtr != NULL && GetEntityType(entPtr) == 4) {
            CVehicle* vehicle = (CVehicle*)entPtr;
            const CMatrix& mat = vehicle->m_matrix;
            s16 modelIdx = vehicle->m_nModelIndex;
            if (modelIdx == 0xC6) {
                CVectorPad off;
                off.x = 0.0f;
                off.y = -1.0f;
                off.z = 0.0f;
                firePos.x = mat.right.x * off.x + mat.up.x * off.y + mat.pos.x;
                firePos.y = mat.right.y * off.x + mat.up.y * off.y + mat.pos.y;
                firePos.z = mat.right.z * off.x + mat.up.z * off.y + mat.pos.z + 0.15f;
            } else if (modelIdx == 0xDE) {
                CVectorPad off;
                off.x = 0.0f;
                off.y = 2.7f;
                off.z = 1.0f;
                firePos.x = mat.right.x * off.x + mat.up.x * off.y + mat.at.x * off.z + mat.pos.x;
                firePos.y = mat.right.y * off.x + mat.up.y * off.y + mat.at.y * off.z + mat.pos.y;
                firePos.z = mat.right.z * off.x + mat.up.z * off.y + mat.at.z * off.z + mat.pos.z + 0.15f;
            } else if (vehicle->m_vehType != 0) {
                if (vehicle->m_vehType == 4) {
                    CVectorPad off;
                    off.x = 0.0f;
                    off.y = -0.5f;
                    off.z = 1.0f;
                    firePos.x = mat.right.x * off.x + mat.up.x * off.y + mat.at.x * off.z + mat.pos.x;
                    firePos.y = mat.right.y * off.x + mat.up.y * off.y + mat.at.y * off.z + mat.pos.y;
                    firePos.z = mat.right.z * off.x + mat.up.z * off.y + mat.at.z * off.z + mat.pos.z + 0.15f;
                }
            } else {
                CVehicleModelInfo* mi = (CVehicleModelInfo*)CModelInfo::GetModelInfo(modelIdx);
                const CVectorPad& headlights = mi->m_positions[0];
                firePos.x = mat.right.x * headlights.x + mat.up.x * headlights.y + mat.at.x * headlights.z + mat.pos.x;
                firePos.y = mat.right.y * headlights.x + mat.up.y * headlights.y + mat.at.y * headlights.z + mat.pos.y;
                firePos.z = mat.right.z * headlights.x + mat.up.z * headlights.y + mat.at.z * headlights.z + mat.pos.z + 0.15f;
            }
        }

        f32 minZ = strength * 0.0125f;
        f32 maxZ = strength * 0.1f;
        CVectorPad dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = minZ + (maxZ - minZ) * RandFloat01();
        CParticle_AddParticle(strength, 0x1B, &firePos, &dir, 0, NULL, 0, 0, 0);

        f32 maxOff = strength * 0.625f;
        f32 minOff = -strength * 0.625f;
        f32 span = maxOff - minOff;
        CVectorPad smokePos = firePos;
        smokePos.x += minOff + span * RandFloat01();
        smokePos.y += minOff + span * RandFloat01();
        smokePos.z += maxOff + (strength * 2.5f - maxOff) * RandFloat01();
        CVectorPad smokeDir;
        smokeDir.x = 0.0f;
        smokeDir.y = 0.0f;
        smokeDir.z = 0.0f;
        CParticle_AddParticle(0.3f, 0x39, &firePos, &smokeDir, 0, NULL, 0, 0, 0);
    }

    if (m_snTimeInMilliseconds < self->m_nExtinguishTime || self->m_bIsScriptFire) {
        if (m_snTimeInMilliseconds > self->m_nStartTime) {
            self->m_nStartTime = m_snTimeInMilliseconds + 400;
        }
        s16 randNum = (s16)(GetRandomNumber() & 0x7F);
        CVectorPad lightPos = self->m_vecPos;
        lightPos.z += 5.0f;
        if (self->m_pEntity == NULL && !self->m_bUnk04) {
            u8 c = (u8)(randNum >> 1);
            CShadows_StoreStaticShadow(7.0f, 0.0f, 0.0f, -7.0f, 10.0f, 1.0f, 40.0f, 0, self, 2, gpShadowExplosionTex, &lightPos, 0, c, c, 0);
        }
        f32 col = (f32)randNum * 0.0078125f;
        CVectorPad pos = self->m_vecPos;
        CVectorPad dir;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        CPointLights_AddLight(12.0f, col, col, 0.0f, 0, &pos, &dir, 0, 0);
    } else {
        CFire_Extinguish(self);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bddc8);
#endif

// 0x002be8d0: CFire::Extinguish()
#ifdef NON_MATCHING
void CFire_Extinguish(CFire* self) {
    if (!self->m_bIsOngoing) {
        return;
    }
    if (!self->m_bIsScriptFire) {
        gFireManager.m_nTotalFires--;
    }
    self->m_nExtinguishTime = 0;
    self->m_bIsOngoing = 0;
    self->m_bExtinguishedWithWater = 0;
    if (self->m_pEntity == NULL) {
        return;
    }
    u32 shifted = GetEntityTypeShifted(self->m_pEntity);
    if (shifted == 3) {
        CPed* ped = (CPed*)self->m_pEntity;
        if (CanSetPedState(self->m_pEntity) && ped->m_nPedState != 0x37) {
            if (ped->m_nPedState == 0x2D) {
                ped->m_pFire = NULL;
            } else if (IsPedPlayer(self->m_pEntity)) {
                CPed_ResetPedState(self->m_pEntity);
                ped->m_pFire = NULL;
            } else {
                CPed_SetLastPedState(self->m_pEntity, 0);
                CPed_SetWanderPath(self->m_pEntity, 0);
                CPed_SetWaitState(self->m_pEntity, 0x14, 0, 0, 0);
                ped->m_pFire = NULL;
            }
        } else {
            ped->m_pFire = NULL;
        }
    } else if (shifted == 2) {
        ((CVehicle*)self->m_pEntity)->m_pCarFire = NULL;
    } else if (GetEntityType(self->m_pEntity) == 8) {
        ((CObject*)self->m_pEntity)->m_pFire = NULL;
    }
    self->m_pEntity = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002be8d0);
#endif

// 0x002be9f8: CFireManager::ExtinguishPoint()
#ifdef NON_MATCHING
void CFireManager_ExtinguishPoint(CFireManager* self, const CVector& point, f32 range) {
    f32 rangeSq = range * range;
    for (s32 i = 0; i < 40; i++) {
        CFire& fire = self->m_aFires[i];
        if (fire.m_bIsOngoing) {
            f32 dx = point.x - fire.m_vecPos.x;
            f32 dy = point.y - fire.m_vecPos.y;
            f32 dz = point.z - fire.m_vecPos.z;
            if (dx * dx + dy * dy + dz * dz < rangeSq) {
                CFire_Extinguish(&fire);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002be9f8);
#endif

// 0x002beab8: CFireManager::ExtinguishPointWithWater()
#ifdef NON_MATCHING
s32 CFireManager_ExtinguishPointWithWater(CFireManager* self, const CVector& point, f32 range) {
    f32 rangeSq = range * range;
    for (s32 i = 0; i < 40; i++) {
        CFire* fire = &self->m_aFires[i];
        if (fire->m_bIsOngoing) {
            CVectorPad pos = fire->m_vecPos;
            f32 dx = point.x - pos.x;
            f32 dy = point.y - pos.y;
            f32 dz = point.z - pos.z;
            if (dx * dx + dy * dy + dz * dz < rangeSq) {
                u32 rgba = 0x5AF0D2D2;
                fire->m_fWaterExtinguishCountdown -= ms_fTimeStep * 0.012f;
                pos.x += (f32)(s32)((GetRandomNumber() & 0xFF) - 0x80) * 0.015f;
                pos.y += (f32)(s32)((GetRandomNumber() & 0xFF) - 0x80) * 0.015f;
                pos.z += (f32)(u8)GetRandomNumber() * 0.005f;
                CVectorPad dir;
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.1f;
                CParticle_AddParticleColor(1.2f, 0x1C, &pos, &dir, 0, &rgba, 0, 0, 0);
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.05f;
                CParticle_AddParticleColor(1.4f, 0x1C, &pos, &dir, 0, &rgba, 0, 0, 0);
                pos.x += (f32)(s32)((GetRandomNumber() & 0xFF) - 0x80) * 0.015f;
                pos.y += (f32)(s32)((GetRandomNumber() & 0xFF) - 0x80) * 0.015f;
                pos.z += (f32)(u8)GetRandomNumber() * 0.005f;
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.15f;
                CParticle_AddParticleColor(1.0f, 0x1C, &pos, &dir, 0, &rgba, 0, 0, 0);
                fire->m_bExtinguishedWithWater = 1;
                if (fire->m_fWaterExtinguishCountdown < 0.0f) {
                    CFire_Extinguish(fire);
                }
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002beab8);
#endif

// 0x002bee00: CFireManager::StartScriptFire()
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CFireManager_StartScriptFire(CFireManager* self, const CVectorPad& pos, CEntity* target, f32 strength, u8 propagation) {
    if (target != NULL) {
        if (GetEntityType(target) == 6) {
            CPed* ped = (CPed*)target;
            if (ped->m_pFire != NULL) {
                CFire_Extinguish(ped->m_pFire);
            }
        } else if (GetEntityType(target) == 4) {
            CVehicle* vehicle = (CVehicle*)target;
            if (vehicle->m_pCarFire != NULL) {
                CFire_Extinguish(vehicle->m_pCarFire);
            }
            if (vehicle->m_vehType == 0 && ((CAutomobile*)vehicle)->m_damageManager.GetEngineStatus() > 0xE0) {
                ((CAutomobile*)vehicle)->m_damageManager.SetEngineStatus(0xD7);
            }
        }
    }

    s32 idx = FUN_002bd438(self);
    CFire* fire = &self->m_aFires[idx];
    fire->m_bPropagationFlag = propagation;
    fire->m_bIsOngoing = 1;
    fire->m_bIsScriptFire = 1;
    fire->m_bAudioSet = 1;
    fire->m_vecPos = pos;
    fire->m_pEntity = target;
    fire->m_bExtinguishedWithWater = 0;
    fire->m_nStartTime = m_snTimeInMilliseconds + 400;
    if (target != NULL) {
        CEntity_RegisterReference(target, &fire->m_pEntity);
    }
    fire->m_fStrength = strength;
    fire->m_fWaterExtinguishCountdown = 1.0f;
    fire->m_pSource = NULL;
    fire->m_nNextTimeToAddFlames = 0;

    if (target != NULL) {
        if (GetEntityType(target) == 6) {
            CPed* ped = (CPed*)target;
            ped->m_pFire = fire;
            if (target != FindPlayerPed()) {
                f32 pos2d[2];
                pos2d[0] = ped->m_matrix.pos.x;
                pos2d[1] = ped->m_matrix.pos.y;
                CPed_SetFleePos(target, pos2d, 10000);
                ped->SetMoveAnim(0);
                ped->SetPedState(0x20);
                fire->m_bUnk04 = 1;
            }
        } else if (GetEntityType(target) == 4) {
            ((CVehicle*)target)->m_pCarFire = fire;
        }
    }
    return idx;
}
#else
INCLUDE_ASM("asm/nonmatchings/fire", FUN_002bee00);
#endif

// 0x002bf020: CFireManager::IsScriptFireExtinguish()
extern "C" bool FUN_002bf020(CFireManager* self, s16 index) {
    return !self->m_aFires[index].m_bIsOngoing;
}

// 0x002bf038: CFireManager::RemoveScriptFire()
extern "C" void FUN_002bf038(CFireManager* self, s16 index) {
    CFire_Extinguish(&self->m_aFires[index]);
    self->m_aFires[index].m_bIsScriptFire = 0;
}

// 0x002bf080: CFireManager::RemoveAllScriptFires()
#ifdef NON_MATCHING
void CFireManager_RemoveAllScriptFires(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsScriptFire) {
            CFire_Extinguish(&self->m_aFires[i]);
            self->m_aFires[i].m_bIsScriptFire = 0;
        }
    }
}
#else
extern "C" void FUN_002bf080(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsScriptFire) {
            CFire_Extinguish(&self->m_aFires[i]);
            self->m_aFires[i].m_bIsScriptFire = 0;
        }
    }
}
#endif

// 0x002bf0e0: CFireManager::ExtinguishAllFires()
#ifdef NON_MATCHING
void CFireManager_ExtinguishAllFires(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing) {
            CFire_Extinguish(&self->m_aFires[i]);
        }
    }
}
#else
extern "C" void FUN_002bf0e0(CFireManager* self) {
    for (s32 i = 0; i < 40; i++) {
        if (self->m_aFires[i].m_bIsOngoing) {
            CFire_Extinguish(&self->m_aFires[i]);
        }
    }
}
#endif

// 0x002bf140
#ifdef NON_MATCHING
extern "C" void CFireManager_Init(s32 bInit, s32 nFlags) {
    if (nFlags == 0xFFFF && bInit != 0) {
        CFireManager_Ctor(&gFireManager);
        D_0051E1E0 = 0;
        gScriptCommandNames = D_004B25D0;
    }
}
#else
extern "C" void FUN_002bf140(s32 a0, s32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        FUN_002bd3d0(&gFireManager);
        D_0051E1E0 = 0;
        gScriptCommandNames = D_004B25D0;
    }
}
#endif

// 0x002bf188
#ifdef NON_MATCHING
extern "C" void CFireManager_Reset() {
    CFireManager_Init(1, 0xFFFF);
}
#else
extern "C" void FUN_002bf188() {
    FUN_002bf140(1, 0xFFFF);
}
#endif

// 0x002bf1a8
#ifdef NON_MATCHING
extern "C" CRect* CRect_Ctor(CRect* rect) {
    rect->left = 1000000.0f;
    rect->right = -1000000.0f;
    rect->bottom = 1000000.0f;
    rect->top = -1000000.0f;
    return rect;
}
#else
extern "C" CRect* FUN_002bf1a8(CRect* r) {
    r->left = 1000000.0f;
    r->right = -1000000.0f;
    r->bottom = 1000000.0f;
    r->top = -1000000.0f;
    return r;
}
#endif

// 0x002bf1d8: CRect::CRect(f32 left, f32 bottom, f32 right, f32 top)
#ifdef NON_MATCHING
extern "C" CRect* CRect_Init(CRect* rect, f32 left, f32 bottom, f32 right, f32 top) {
    rect->left = left;
    rect->bottom = bottom;
    rect->right = right;
    rect->top = top;
    return rect;
}
#else
extern "C" CRect* FUN_002bf1d8(CRect* r, f32 left, f32 bottom, f32 right, f32 top) {
    r->left = left;
    r->bottom = bottom;
    r->right = right;
    r->top = top;
    return r;
}
#endif

INCLUDE_ASM("asm/nonmatchings/fire", func_002BF1F0);
