#include "CEntity.h"

struct SpecialModels {
    u8 pad00[0x16];
    u16 m0; // 0x16
    u16 m1; // 0x18
    u16 m2; // 0x1A
    u16 m3; // 0x1C
    u8 pad1E[0xB4];
    u16 m4; // 0xD2
    u16 m5; // 0xD4
    u16 m6; // 0xD6
    u16 m7; // 0xD8
    u16 m8; // 0xDA
    u16 m9; // 0xDC
    u16 m10; // 0xDE
    u16 m11; // 0xE0
};

struct CBaseModelInfo {
    u8 pad00[0x1E];
    s16 unk1E; // 0x1E
    u8 pad20[0x04];
    void** vtable; // 0x24
};

struct RpAtomic {
    u8 pad00[0x14];
    void* geometry; // 0x14
};

struct RpClumpAtomicExt {
    u8 pad00[0x08];
    void* unk08;
};

typedef RwObject* (*CreateRwObjectFn)(CBaseModelInfo* modelInfo);
typedef void (*EntityVoidFn)(CEntity* self);

extern "C" {
    extern void* D_00491680;
    extern SpecialModels* gpModelIndices __asm__("D_0048A040");
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern s32 D_00489FF0;

    void* FUN_0011b680(void);
    void FUN_0011b5a8(void* a0, CEntity* entity);
    void ResolveReferences(CEntity* entity) __asm__("FUN_0036d548");
    void DestroyRwMatrix(CMatrix* mat) __asm__("FUN_002c04c8");
    void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
    s32 GetRandomNumber(void) __asm__("FUN_00408058");
    s32 FUN_003c3290(CEntity* entity);
    void CBaseModelInfo_AddRef(CBaseModelInfo* modelInfo) __asm__("FUN_001ceb00");
    void CBaseModelInfo_RemoveRef(CBaseModelInfo* modelInfo) __asm__("FUN_001ceb28");
    void FUN_002e5710(RwObject* obj, void* unk);
    void FUN_0039fae8(RwObject* obj);
    void FUN_001b4a10(void* frame);
    void UnregisterClumpStreamingPointers(RwObject* obj) __asm__("FUN_002e5768");
    s32 IsClumpSkinned(RwObject* obj) __asm__("FUN_0019b320");
    void RpClumpForAllAtomics(RwObject* obj, void* (*cb)(RpAtomic*, void*), void* data) __asm__("FUN_002c01f8");
    void RpClumpDestroy(RwObject* obj) __asm__("FUN_002c0178");
    s32 FUN_0024e650(void* geom);
    RpClumpAtomicExt* FUN_0024ebb0(RpAtomic* atomic);
    void ReleaseObjectIfNotNull(void* unk08) __asm__("FUN_0024eb68");

    void FUN_003c2280(s32 a0, u32 a1) {
        if (a1 == 0xFFFF && a0 != 0) {
            for (s32 i = 99; i != -1; i--) {
            }
        }
    }

    void FUN_003c22c0(void) {
        FUN_003c2280(1, 0xFFFF);
    }
}

CEntity::CEntity() {
    m_vtable = &D_00491680;
    m_nFlags1_3 = 0;
    m_nEntityStatus = 4;
    m_bFlag9 = 0;
    m_bFlag10 = 0;
    m_bFlag11 = 0;
    m_bFlag12 = 0;
    m_bFlag13 = 0;
    m_bFlag14 = 0;
    m_bFlag15 = 0;
    m_bFlag16 = 0;
    m_bFlag17 = 0;
    m_bFlag18 = 0;
    m_bUsesCollision = 1;
    m_bFlag20 = 0;
    m_bFlag21 = 0;
    m_bFlag22 = 0;
    m_bFlag23 = 0;
    m_bFlag24 = 0;
    m_bFlag25 = 0;
    m_bFlag26 = 0;
    m_bFlag27 = 0;
    m_bFlag28 = 0;
    m_bFlag29 = 0;
    m_bFlag30 = 0;
    m_bFlag31 = 0;
    m_bFlag32 = 0;
    m_bFlag33 = 0;
    m_bFlag35 = 0;
    m_bFlag36 = 0;
    m_bFlag37 = 0;
    m_bFlag38 = 0;
    m_bFlag34 = 0;
    m_bFlag39 = 0;
    m_bFlag40 = 0;
    m_bFlag41 = 0;
    m_bFlag42 = 0;
    m_bFlag43 = 0;
    m_bFlag44 = 0;
    m_bFlag45 = 0;
    m_bFlag46 = 0;
    m_bFlag52 = 0;
    m_bFlag47 = 0;
    m_bFlag48 = 0;
    m_bFlag49 = 0;
    m_bFlag50 = 0;
    m_bFlag51 = 0;
    m_nStatus = 0;
    m_bFlag53 = 0;
    m_n54 = 0;
    m_nModelIndex = -1;
    m_pRwObject = NULL;
    m_nRandomSeed = GetRandomNumber();
    m_pEntry = NULL;
}

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEntity_Destroy(CEntity* entity, s32 deleteFlags) __asm__("FUN_003c26a0");
void CEntity_Destroy(CEntity* entity, s32 deleteFlags) {
    entity->m_vtable = &D_00491680;
    FUN_0011b5a8(FUN_0011b680(), entity);
    entity->DeleteRwObject();
    ResolveReferences(entity);
    if (entity->m_bOwnsMatrix && entity->m_pMatrix != NULL) {
        DestroyRwMatrix(entity->m_pMatrix);
    }
    if (deleteFlags & 1) {
        FreeMemory(entity);
    }
}
#else
void FUN_003c26a0(CEntity* self, s32 inChrg) {
    self->m_vtable = &D_00491680;
    FUN_0011b5a8(FUN_0011b680(), self);
    self->DeleteRwObject();
    ResolveReferences(self);
    if (self->m_bOwnsMatrix && self->m_pMatrix != NULL) {
        DestroyRwMatrix(self->m_pMatrix);
    }
    if (inChrg & 1) {
        FreeMemory(self);
    }
}

#endif

static inline s32 IsSpecialModel(s16 id) {
    SpecialModels* sm = gpModelIndices;
    return (id == sm->m0 || id == sm->m1 || id == sm->m2 || id == sm->m3 ||
            id == sm->m4 || id == sm->m5 || id == sm->m6 || id == sm->m7 ||
            id == sm->m8 || id == sm->m9 || id == sm->m10 || id == sm->m11) ? 1 : 0;
}

} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CEntity::SetModelIndex(u32 modelIndex) {
    m_nModelIndex = modelIndex;
    m_n58 = modelIndex;
    m_bFlag47 = IsSpecialModel(m_nModelIndex);
    if (m_bFlag47) {
        m_bFlag36 = 1;
    }
    m_bFlag46 = FUN_003c3290(this);
    reinterpret_cast<EntityVoidFn*>(m_vtable)[0x24 / 4](this);
}

void CEntity::SetModelIndexNoCreate(s32 modelIndex) {
    m_nModelIndex = modelIndex;
    m_n58 = modelIndex;
    m_bFlag47 = IsSpecialModel(m_nModelIndex);
    if (m_bFlag47) {
        m_bFlag36 = 1;
    }
    m_bFlag46 = FUN_003c3290(this);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c2730);
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c2888);
#endif

extern "C" {

s16 FUN_003c29d0(CEntity* self) {
    return self->m_n58;
}

#ifdef NON_MATCHING
s32 FUN_003c29d8(s32 a0, CBaseModelInfo* mi) {
    return (*(volatile s16*)&mi->unk1E & 0) + 1;
}
#endif
} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CEntity::CreateRwObject() {
    CBaseModelInfo* mi = (m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[m_nModelIndex] : NULL;
    m_pRwObject = reinterpret_cast<CreateRwObjectFn*>(mi->vtable)[0x14 / 4](mi);
    if (m_pRwObject == NULL) {
        return;
    }
    if (IsBuilding()) {
        D_00489FF0++;
    }

    u8 type = m_pRwObject->type;
    if (type == 1 || type == 2) {
        CMatrix* mat = &reinterpret_cast<RwFrame*>(m_pRwObject->parent)->modelling;
        if (m_pMatrix != NULL) {
            if (m_bOwnsMatrix) {
                DestroyRwMatrix(m_pMatrix);
            }
        }
        m_pMatrix = mat;
        m_bOwnsMatrix = 0;
        if (mat != NULL) {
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

    FUN_003c29d8(m_nModelIndex, mi);
    CBaseModelInfo_AddRef(mi);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c29d8);
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c29e8);
#endif

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CEntity_SetRwObject(CEntity* entity, RwObject* rwObject) __asm__("FUN_003c2b88");
void CEntity_SetRwObject(CEntity* entity, RwObject* rwObject) {
    entity->m_pRwObject = rwObject;
    if (rwObject != NULL) {
        u8 type = rwObject->type;
        if (type == 1 || type == 2) {
            CMatrix* frameMatrix = reinterpret_cast<CMatrix*>(rwObject->parent + 0x10);
            if (entity->m_pMatrix != NULL && entity->m_bOwnsMatrix) {
                DestroyRwMatrix(entity->m_pMatrix);
            }
            entity->m_pMatrix = frameMatrix;
            entity->m_bOwnsMatrix = 0;
            entity->m_matrix.right.x = frameMatrix->right.x;
            entity->m_matrix.right.y = frameMatrix->right.y;
            entity->m_matrix.right.z = frameMatrix->right.z;
            entity->m_matrix.up.x = frameMatrix->up.x;
            entity->m_matrix.up.y = frameMatrix->up.y;
            entity->m_matrix.up.z = frameMatrix->up.z;
            entity->m_matrix.at.x = frameMatrix->at.x;
            entity->m_matrix.at.y = frameMatrix->at.y;
            entity->m_matrix.at.z = frameMatrix->at.z;
            entity->m_matrix.pos.x = frameMatrix->pos.x;
            entity->m_matrix.pos.y = frameMatrix->pos.y;
            entity->m_matrix.pos.z = frameMatrix->pos.z;
        }
        CBaseModelInfo* modelInfo = (entity->m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[entity->m_nModelIndex] : NULL;
        CBaseModelInfo_AddRef(modelInfo);
    }
}

void CEntity_ReleaseRwObject(CEntity* entity) __asm__("FUN_003c2ca8");
void CEntity_ReleaseRwObject(CEntity* entity) {
    if (entity->m_pRwObject != NULL) {
        CBaseModelInfo* modelInfo = (entity->m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[entity->m_nModelIndex] : NULL;
        CBaseModelInfo_RemoveRef(modelInfo);
    }
    entity->m_pRwObject = NULL;
    if (entity->m_pMatrix != NULL && entity->m_bOwnsMatrix) {
        DestroyRwMatrix(entity->m_pMatrix);
    }
    entity->m_pMatrix = NULL;
}
#else
void FUN_003c2b88(CEntity* self, RwObject* rwObj) {
    self->m_pRwObject = rwObj;
    if (rwObj != NULL) {
        u8 type = rwObj->type;
        if (type != 1) {
            if (type != 2) {
                goto done_mat2;
            }
        }
        {
            CMatrix* mat = (CMatrix*)(rwObj->parent + 0x10);
            if (self->m_pMatrix != NULL) {
                if (self->m_bOwnsMatrix) {
                    DestroyRwMatrix(self->m_pMatrix);
                }
            }
            self->m_pMatrix = mat;
            self->m_bOwnsMatrix = 0;
            self->m_matrix.right.x = mat->right.x;
            self->m_matrix.right.y = mat->right.y;
            self->m_matrix.right.z = mat->right.z;
            self->m_matrix.up.x = mat->up.x;
            self->m_matrix.up.y = mat->up.y;
            self->m_matrix.up.z = mat->up.z;
            self->m_matrix.at.x = mat->at.x;
            self->m_matrix.at.y = mat->at.y;
            self->m_matrix.at.z = mat->at.z;
            self->m_matrix.pos.x = mat->pos.x;
            self->m_matrix.pos.y = mat->pos.y;
            self->m_matrix.pos.z = mat->pos.z;
        }
    done_mat2:
        CBaseModelInfo* mi = (self->m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[self->m_nModelIndex] : NULL;
        CBaseModelInfo_AddRef(mi);
    }
}

void FUN_003c2ca8(CEntity* self) {
    if (self->m_pRwObject != NULL) {
        CBaseModelInfo* mi = (self->m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[self->m_nModelIndex] : NULL;
        CBaseModelInfo_RemoveRef(mi);
    }
    self->m_pRwObject = NULL;
    if (self->m_pMatrix != NULL) {
        if (self->m_bOwnsMatrix) {
            DestroyRwMatrix(self->m_pMatrix);
        }
    }
    self->m_pMatrix = NULL;
}

#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
// Per-atomic callback: frees the cached extension data on skinned/hierarchy geometry.
void* ClearAtomicExtData(RpAtomic* atomic, void* data) __asm__("FUN_003c2d30");
void* ClearAtomicExtData(RpAtomic* atomic, void* data) {
    if (FUN_0024e650(atomic->geometry)) {
        RpClumpAtomicExt* ext = FUN_0024ebb0(atomic);
        if (ext != NULL) {
            if (ext->unk08 != NULL) {
                ReleaseObjectIfNotNull(ext->unk08);
            }
            ext->unk08 = NULL;
        }
    }
    return atomic;
}
#else
void* FUN_003c2d30(RpAtomic* atomic, void* data) {
    if (FUN_0024e650(atomic->geometry)) {
        RpClumpAtomicExt* ext = FUN_0024ebb0(atomic);
        if (ext != NULL) {
            if (ext->unk08 != NULL) {
                ReleaseObjectIfNotNull(ext->unk08);
            }
            ext->unk08 = NULL;
        }
    }
    return atomic;
}

#endif
} // extern "C"

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CEntity::DeleteRwObject() {
    if (m_pMatrix != NULL && m_bOwnsMatrix) {
        DestroyRwMatrix(m_pMatrix);
    }
    m_pMatrix = NULL;

    RwObject* obj = m_pRwObject;
    if (obj == NULL) {
        return;
    }

    if (obj->type == 1) {
        RwFrame* frame = reinterpret_cast<RwFrame*>(obj->parent);
        FUN_002e5710(obj, NULL);
        FUN_0039fae8(obj);
        FUN_001b4a10(frame);
        m_pRwObject = NULL;
    } else if (obj->type == 2) {
        UnregisterClumpStreamingPointers(obj);
        if (IsClumpSkinned(obj)) {
            RpClumpForAllAtomics(obj, ClearAtomicExtData, NULL);
        }
        RpClumpDestroy(obj);
        m_pRwObject = NULL;
    } else {
        m_pRwObject = NULL;
    }

    CBaseModelInfo* mi = (m_nModelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[m_nModelIndex] : NULL;
    CBaseModelInfo_RemoveRef(mi);
    if (IsBuilding()) {
        D_00489FF0--;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c2d98);
#endif
