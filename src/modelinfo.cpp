#include "common.h"
#include "CModelInfo.h"

extern "C" {
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u32 D_004E5C90[3];
    extern void* D_004E5CA8;

    u32 CKeyGen_GetUppercaseKey(const char* str) __asm__("FUN_00366480");
    void FUN_00394a90(void* vehicleModelInfo);
    void CSprite2d_ctor(void* obj) __asm__("FUN_003dfb58");
}

static inline CBaseModelInfo* GetModelInfoById(s32 id) {
    return (id < ms_numModelInfos) ? ms_modelInfoPtrs[id] : NULL;
}

extern "C" {
void FUN_001a7bd0(s32 init, s32 priority) {
    if (priority == 0xFFFF && init != 0) {
        s32 i = 2;
        u32* p = D_004E5C90;
        do {
            i--;
            CSprite2d_ctor(p);
            p++;
        } while (i != -1);
    }
}

void FUN_001a7c30(void) {
    FUN_001a7bd0(1, 0xFFFF);
}
}

CBaseModelInfo* CModelInfo::GetModelInfo(const char* name, s32* id) {
    u32 key = CKeyGen_GetUppercaseKey(name);
    for (s32 i = 0; i < ms_numModelInfos; i++) {
        CBaseModelInfo* mi = ms_modelInfoPtrs[i];
        if (mi != NULL && mi->m_hashKey == key) {
            if (id != NULL) {
                *id = i;
            }
            return mi;
        }
    }
    return NULL;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/modelinfo", func_001A7CE0);

CBaseModelInfo* CModelInfo::GetModelInfoFromHashKey(u32 hashKey, s32* id) {
    for (s32 i = 0; i < ms_numModelInfos; i++) {
        CBaseModelInfo* mi = ms_modelInfoPtrs[i];
        if (mi != NULL && mi->m_hashKey == hashKey) {
            if (id != NULL) {
                *id = i;
            }
            return mi;
        }
    }
    return NULL;
}

void CModelInfo::Load2dEffects(u32 numEffects, void* effects) {
    D_004E5CA8 = effects;
}

void CModelInfo::ReInit2dEffects(void) {
}

u8 CModelInfo::IsBoatModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        CVehicleModelInfo* vmi = (CVehicleModelInfo*)GetModelInfoById(id);
        if (vmi->m_vehicleType == 1) {
            goto boat;
        }
        if (vmi->m_vehicleType == 2) {
        boat:
            return 1;
        }
    }
    return 0;
}

u8 CModelInfo::IsCarModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        if (((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 0) {
            return 1;
        }
    }
    return 0;
}

__asm__("nop\nnop\n");
u8 CModelInfo::IsTrainModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        if (((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 4) {
            return 1;
        }
    }
    return 0;
}

u8 CModelInfo::IsBikeModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        if (((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 5) {
            return 1;
        }
    }
    return 0;
}

u8 CModelInfo::IsBmxModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        if (((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 8) {
            return 1;
        }
    }
    return 0;
}

u8 CModelInfo::IsHeliModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        if (((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 9) {
            return 1;
        }
    }
    return 0;
}

u8 CModelInfo::IsPlaneModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        if (((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 6) {
            return 1;
        }
    }
    return 0;
}

typedef void* (*GetRwObjectFn)(CBaseModelInfo* self);

void CModelInfo::Load(u32 numModelInfos, CBaseModelInfo** modelInfos) {
    ms_numModelInfos = numModelInfos;
    ms_modelInfoPtrs = modelInfos;
    for (u32 i = 0; i < (u32)ms_numModelInfos; i++) {
        CBaseModelInfo* mi = ms_modelInfoPtrs[i];
        if (mi != NULL && mi->m_type == 6) {
            GetRwObjectFn getRwObj = (GetRwObjectFn)mi->vtable[7];
            if (getRwObj(mi) != NULL) {
                FUN_00394a90(ms_modelInfoPtrs[i]);
            }
        }
    }
}
