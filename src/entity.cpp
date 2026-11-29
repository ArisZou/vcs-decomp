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
    extern SpecialModels* D_0048A040;
    extern CBaseModelInfo** D_00486518;
    extern s32 D_004CD10C;
    extern s32 D_00489FF0;

    void* FUN_0011b680(void);
    void FUN_0011b5a8(void* a0, CEntity* entity);
    void FUN_0036d548(CEntity* entity);
    void FUN_002c04c8(CMatrix* mat);
    void FUN_002bd1a8(void* ptr);
    s32 FUN_00408058(void);
    s32 FUN_003c3290(CEntity* entity);
    void FUN_001ceb00(CBaseModelInfo* modelInfo);
    void FUN_001ceb28(CBaseModelInfo* modelInfo);
    void FUN_002e5710(RwObject* obj, void* unk);
    void FUN_0039fae8(RwObject* obj);
    void FUN_001b4a10(u8* frame);
    void FUN_002e5768(RwObject* obj);
    s32 FUN_0019b320(RwObject* obj);
    void FUN_002c01f8(RwObject* obj, void* cb, void* data);
    void FUN_002c0178(RwObject* obj);
    s32 FUN_0024e650(void* geom);
    RpClumpAtomicExt* FUN_0024ebb0(RpAtomic* atomic);
    void FUN_0024eb68(void* unk08);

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
    m_nRandomSeed = FUN_00408058();
    m_pEntry = NULL;
}

extern "C" {

void FUN_003c26a0(CEntity* self, s32 inChrg) {
    self->m_vtable = &D_00491680;
    FUN_0011b5a8(FUN_0011b680(), self);
    self->DeleteRwObject();
    FUN_0036d548(self);
    if (self->m_bOwnsMatrix && self->m_pMatrix != NULL) {
        FUN_002c04c8(self->m_pMatrix);
    }
    if (inChrg & 1) {
        FUN_002bd1a8(self);
    }
}

static inline s32 IsSpecialModel(s16 id) {
    SpecialModels* sm = D_0048A040;
    return (id == sm->m0 || id == sm->m1 || id == sm->m2 || id == sm->m3 ||
            id == sm->m4 || id == sm->m5 || id == sm->m6 || id == sm->m7 ||
            id == sm->m8 || id == sm->m9 || id == sm->m10 || id == sm->m11) ? 1 : 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003c2730(CEntity* self, s32 modelIndex) {
    self->m_nModelIndex = modelIndex;
    self->m_n58 = modelIndex;
    self->m_bFlag47 = IsSpecialModel(self->m_nModelIndex);
    if (self->m_bFlag47) {
        self->m_bFlag36 = 1;
    }
    self->m_bFlag46 = FUN_003c3290(self);
    ((EntityVoidFn*)self->m_vtable)[0x24 / 4](self);
}

void FUN_003c2888(CEntity* self, s32 modelIndex) {
    self->m_nModelIndex = modelIndex;
    self->m_n58 = modelIndex;
    self->m_bFlag47 = IsSpecialModel(self->m_nModelIndex);
    if (self->m_bFlag47) {
        self->m_bFlag36 = 1;
    }
    self->m_bFlag46 = FUN_003c3290(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c2730);
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c2888);
#endif

s16 FUN_003c29d0(CEntity* self) {
    return self->m_n58;
}

#ifdef NON_MATCHING
s32 FUN_003c29d8(s32 a0, CBaseModelInfo* mi) {
    return (*(volatile s16*)&mi->unk1E & 0) + 1;
}

void FUN_003c29e8(CEntity* self) {
    CBaseModelInfo* mi = (self->m_nModelIndex < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
    self->m_pRwObject = ((CreateRwObjectFn*)mi->vtable)[0x14 / 4](mi);
    if (self->m_pRwObject == NULL) {
        return;
    }
    if (self->IsBuilding()) {
        D_00489FF0++;
    }
    u8 type = self->m_pRwObject->type;
    if (type != 1) {
        if (type != 2) {
            goto done_mat;
        }
    }
    {
        CMatrix* mat = (CMatrix*)(self->m_pRwObject->parent + 0x10);
        if (self->m_pMatrix != NULL) {
            if (self->m_bOwnsMatrix) {
                FUN_002c04c8(self->m_pMatrix);
            }
        }
        self->m_pMatrix = mat;
        self->m_bOwnsMatrix = 0;
        if (mat != NULL) {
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
done_mat:
    FUN_003c29d8(self->m_nModelIndex, mi);
    FUN_001ceb00(mi);
}
#else
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c29d8);
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c29e8);
#endif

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
                    FUN_002c04c8(self->m_pMatrix);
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
        CBaseModelInfo* mi = (self->m_nModelIndex < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
        FUN_001ceb00(mi);
    }
}

void FUN_003c2ca8(CEntity* self) {
    if (self->m_pRwObject != NULL) {
        CBaseModelInfo* mi = (self->m_nModelIndex < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
        FUN_001ceb28(mi);
    }
    self->m_pRwObject = NULL;
    if (self->m_pMatrix != NULL) {
        if (self->m_bOwnsMatrix) {
            FUN_002c04c8(self->m_pMatrix);
        }
    }
    self->m_pMatrix = NULL;
}

void* FUN_003c2d30(RpAtomic* atomic, void* data) {
    if (FUN_0024e650(atomic->geometry)) {
        RpClumpAtomicExt* ext = FUN_0024ebb0(atomic);
        if (ext != NULL) {
            if (ext->unk08 != NULL) {
                FUN_0024eb68(ext->unk08);
            }
            ext->unk08 = NULL;
        }
    }
    return atomic;
}

#ifdef NON_MATCHING
void FUN_003c2d98(CEntity* self) {
    if (self->m_pMatrix != NULL && self->m_bOwnsMatrix) {
        FUN_002c04c8(self->m_pMatrix);
    }
    self->m_pMatrix = NULL;
    RwObject* obj = self->m_pRwObject;
    if (obj == NULL) {
        return;
    }
    if (obj->type == 1) {
        u8* frame = obj->parent;
        FUN_002e5710(obj, NULL);
        FUN_0039fae8(obj);
        FUN_001b4a10(frame);
        self->m_pRwObject = NULL;
    } else if (obj->type == 2) {
        FUN_002e5768(obj);
        if (FUN_0019b320(obj)) {
            FUN_002c01f8(obj, (void*)FUN_003c2d30, NULL);
        }
        FUN_002c0178(obj);
        self->m_pRwObject = NULL;
    } else {
        self->m_pRwObject = NULL;
    }
    CBaseModelInfo* mi = (self->m_nModelIndex < D_004CD10C) ? D_00486518[self->m_nModelIndex] : NULL;
    FUN_001ceb28(mi);
    if (self->IsBuilding()) {
        D_00489FF0--;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/entity", FUN_003c2d98);
#endif

}
