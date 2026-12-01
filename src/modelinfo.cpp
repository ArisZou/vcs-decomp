#include "common.h"
#include "CModelInfo.h"

extern "C" {
    extern CBaseModelInfo** D_00486518;
    extern s32 D_004CD10C;
    extern u32 D_004E5C90[3];
    extern void* D_004E5CA8;

    u32 FUN_00366480(const char* str);
    void FUN_00394a90(void* vehicleModelInfo);
    void FUN_003dfb58(void* obj);
}

static inline CBaseModelInfo* GetModelInfoById(s32 id) {
    return (id < D_004CD10C) ? D_00486518[id] : NULL;
}

extern "C" {
void FUN_001a7bd0(s32 init, s32 priority) {
    if (priority == 0xFFFF && init != 0) {
        s32 i = 2;
        u32* p = D_004E5C90;
        do {
            i--;
            FUN_003dfb58(p);
            p++;
        } while (i != -1);
    }
}

void FUN_001a7c30(void) {
    FUN_001a7bd0(1, 0xFFFF);
}
}

CBaseModelInfo* CModelInfo::GetModelInfo(const char* name, s32* id) {
    u32 key = FUN_00366480(name);
    for (s32 i = 0; i < D_004CD10C; i++) {
        CBaseModelInfo* mi = D_00486518[i];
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
    for (s32 i = 0; i < D_004CD10C; i++) {
        CBaseModelInfo* mi = D_00486518[i];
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

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
u8 CModelInfo::IsBoatModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type == 6) {
        CVehicleModelInfo* vmi = (CVehicleModelInfo*)GetModelInfoById(id);
        if (vmi->m_vehicleType == 1 || vmi->m_vehicleType == 2) {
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
    if (mi->m_type != 6) {
        return 0;
    }
    return ((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 0;
}

u8 CModelInfo::IsTrainModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type != 6) {
        return 0;
    }
    return ((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 4;
}

u8 CModelInfo::IsBikeModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type != 6) {
        return 0;
    }
    return ((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 5;
}

u8 CModelInfo::IsBmxModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type != 6) {
        return 0;
    }
    return ((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 8;
}

u8 CModelInfo::IsHeliModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type != 6) {
        return 0;
    }
    return ((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 9;
}

u8 CModelInfo::IsPlaneModel(s32 id) {
    CBaseModelInfo* mi = GetModelInfoById(id);
    if (mi == NULL) {
        return 0;
    }
    if (mi->m_type != 6) {
        return 0;
    }
    return ((CVehicleModelInfo*)GetModelInfoById(id))->m_vehicleType == 6;
}
#else
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a7d68);
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a7e08);
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a7ea0);
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a7f38);
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a7fd0);
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a8068);
INCLUDE_ASM("asm/nonmatchings/modelinfo", FUN_001a8100);
#endif

typedef void* (*GetRwObjectFn)(CBaseModelInfo* self);

void CModelInfo::Load(u32 numModelInfos, CBaseModelInfo** modelInfos) {
    D_004CD10C = numModelInfos;
    D_00486518 = modelInfos;
    for (u32 i = 0; i < (u32)D_004CD10C; i++) {
        CBaseModelInfo* mi = D_00486518[i];
        if (mi != NULL && mi->m_type == 6) {
            GetRwObjectFn getRwObj = (GetRwObjectFn)mi->vtable[7];
            if (getRwObj(mi) != NULL) {
                FUN_00394a90(D_00486518[i]);
            }
        }
    }
}
