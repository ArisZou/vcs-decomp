#include "common.h"
#include "CParticleObject.h"
#include "CCamera.h"

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 D_004901A8[];
    extern u8 D_004901B8[];
    extern u8 D_0048F098[];
    extern u32 D_004901A0;
    extern u8 D_004AD538[];
    extern u8 CPickups_aPickUps[] __asm__("D_004EA740");
    struct S_006EDEC0 {
        u8 pad[0xB0];
        u8 data[4];
    };
    extern S_006EDEC0 gScriptNetContext __asm__("D_006EDEC0");

    s32 AudioManager_CreateEntity(void*, s32, CParticleObject*) __asm__("FUN_002fa3f0");
    void Audio_DestroyEntity(void*, s32) __asm__("FUN_002fa410");
    void AudioManager_SetEntityStatus(void*, s32, s32) __asm__("FUN_002fa430");
    void FUN_003a6070(void*);
    void AddObject(u16, const CVector&, const CVector&, f32, u32, const u32*, u8) __asm__("FUN_00228f38");
    void FUN_002294a8(CParticleObject*);
    void FUN_0022bd50(CParticleObject*);
    void FUN_0022bf00(CParticleObject**, CParticleObject**, CParticleObject*);
    void FUN_0022bf60(s32, s32);
    void FUN_00474098(void*, s32);
    void RwFrameUpdateObjects(s32) __asm__("FUN_001b4688");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void* FUN_00332828(void*, s32);
    s32 FUN_00332840(void*);
    void FUN_003328c0(void*);
    void FUN_003328c8(void*);
    void** lua_newuserdata(void*, s32) __asm__("FUN_0010a980");
    void luaL_getmetatable(void*, void*) __asm__("FUN_0019a058");
    void lua_setmetatable(void*, s32) __asm__("FUN_0010a520");
    s32* luaL_checkudata(void*, s32, void*) __asm__("FUN_0019a088");
    void CPickups_RemovePickUp(void) __asm__("FUN_001de0b8");
    s32 CPickups_GetActualPickupIndex(void) __asm__("FUN_001e2ce0");
    void lua_pushboolean(void*, s32) __asm__("FUN_0010a148");
    void PushLuaVector3Ptr(void*, void*) __asm__("FUN_0021a2b0");
    void CPickups_PassTime(s32) __asm__("FUN_001e2348");
    void CPickups_ClearPowerUpPickups(void) __asm__("FUN_001de198");
    void FUN_0022c1d8(u8*);
}

extern "C" {

s32 FUN_00228a68(CParticleObject* pobj) {
    for (s32 i = 0; i < MAX_AUDIOHYDRANTS; i++) {
        if (D_0050A9C0[i].AudioEntity == AUDIO_ENTITY_NONE) {
            D_0050A9C0[i].AudioEntity = AudioManager_CreateEntity(DMAudio, 10, pobj);
            if (D_0050A9C0[i].AudioEntity < 0) {
                return 0;
            }
            AudioManager_SetEntityStatus(DMAudio, D_0050A9C0[i].AudioEntity, 1);
            D_0050A9C0[i].pParticleObject = pobj;
            return 1;
        }
    }
    return 0;
}

void FUN_00228b08(CParticleObject* pobj) {
    for (s32 i = 0; i < MAX_AUDIOHYDRANTS; i++) {
        if (D_0050A9C0[i].pParticleObject == pobj) {
            Audio_DestroyEntity(DMAudio, D_0050A9C0[i].AudioEntity);
            D_0050A9C0[i].AudioEntity = AUDIO_ENTITY_NONE;
            D_0050A9C0[i].pParticleObject = NULL;
        }
    }
}

}

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228b88);

extern "C" {

CParticleObject* FUN_00228dc0(CParticleObject* self) {
    FUN_003a6070(self);
    self->m_nFrameCounter = 0;
    self->m_nState = POBJECTSTATE_INITIALISED;
    self->m_pNext = NULL;
    self->m_pPrev = NULL;
    self->m_nRemoveTimer = 0;
    return self;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (relocation symbol D_00507D60 vs D_00507E00-0xa0)
void FUN_00228e00(void) {
    D_00486F58 = NULL;
    D_00486F5C = NULL;
    D_00486F60 = &D_00507E00[0];
    for (s32 i = 0; i < MAX_PARTICLEOBJECTS; i++) {
        if (i == 0) {
            D_00507E00[i].m_pPrev = NULL;
        } else {
            D_00507E00[i].m_pPrev = &D_00507E00[i - 1];
        }
        if (i == MAX_PARTICLEOBJECTS - 1) {
            D_00507E00[i].m_pNext = NULL;
        } else {
            D_00507E00[i].m_pNext = &D_00507E00[i + 1];
        }
        D_00507E00[i].m_nState = POBJECTSTATE_FREE;
    }
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228e00);
extern "C" {
#endif

void FUN_00228e88(u16 type, const CVector& pos, u8 remove) {
    u32 color = 0;
    CVector target;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    AddObject(type, pos, target, 0.0f, 0, &color, remove);
}

void FUN_00228ec8(u16 type, const CVector& pos, f32 size, u8 remove) {
    u32 color = 0;
    CVector target;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    AddObject(type, pos, target, size, 0, &color, remove);
}

void FUN_00228f08(u16 type, const CVector& pos, const CVector& target, f32 size, u8 remove) {
    u32 color = 0;
    AddObject(type, pos, target, size, 0, &color, remove);
}

}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00228f38);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_002293A0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
extern "C" {
void FUN_002293a8(CParticleObject* self) {
    CParticleObject** ppList;
    if (self->m_nState == POBJECTSTATE_UPDATE_FAR) {
        ppList = &D_00486F5C;
    } else if (self->m_nState == POBJECTSTATE_UPDATE_CLOSE) {
        ppList = &D_00486F58;
    } else {
        return;
    }
    FUN_0022bf00(ppList, &D_00486F60, self);
    self->m_nState = POBJECTSTATE_FREE;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_002293a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" {
void FUN_00229418(void) {
    CParticleObject* p = D_00486F58;
    if (p != NULL) {
        CParticleObject* next;
        do {
            next = p->m_pNext;
            FUN_002294a8(p);
            p = next;
        } while (next != NULL);
    }
    u32 idx = 0;
    u32 target = m_FrameCounter & 0x1F;
    CParticleObject* q = D_00486F5C;
    while (q != NULL) {
        CParticleObject* next = q->m_pNext;
        if (idx == target) {
            FUN_0022bd50(q);
            target = idx + 32;
        }
        idx++;
        q = next;
    }
}
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_00229418);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_002294a8);

extern "C" {

void FUN_0022bd50(CParticleObject* self) {
    if (self->m_nRemoveTimer != 0 && self->m_nRemoveTimer < m_snTimeInMilliseconds) {
        FUN_0022bf00(&D_00486F5C, &D_00486F60, self);
        self->m_nState = POBJECTSTATE_FREE;
        if (self->m_Type == POBJECT_FIRE_HYDRANT) {
            FUN_00228b08(self);
        }
    }
    f32 dx = self->m_matrix.pos.x - TheCamera.m_matrix.pos.x;
    f32 dy = self->m_matrix.pos.y - TheCamera.m_matrix.pos.y;
    if (dx * dx + dy * dy < 10000.0f) {
        FUN_0022bf00(&D_00486F5C, &D_00486F58, self);
        self->m_nState = POBJECTSTATE_UPDATE_CLOSE;
    }
}

}

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022BE20);

extern "C" {

void FUN_0022be28(void) {
    CParticleObject* p = D_00486F58;
    while (p != 0) {
        CParticleObject* next = p->m_pNext;
        if (p->m_nRemoveTimer != 0) {
            FUN_0022bf00(&D_00486F58, &D_00486F60, p);
            p->m_nState = POBJECTSTATE_FREE;
        }
        p = next;
    }

    CParticleObject* q = D_00486F5C;
    while (q != 0) {
        CParticleObject* next = q->m_pNext;
        if (q->m_nRemoveTimer != 0) {
            FUN_0022bf00(&D_00486F5C, &D_00486F60, q);
            q->m_nState = POBJECTSTATE_FREE;
        }
        q = next;
    }
}

}
__asm__(".word 0\n.word 0\n.word 0\n");

extern "C" {

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
void FUN_0022bf00(CParticleObject** ppFrom, CParticleObject** ppTo, CParticleObject* pObj) {
    if (pObj->m_pPrev == NULL) {
        *ppFrom = pObj->m_pNext;
        if (*ppFrom != NULL) {
            (*ppFrom)->m_pPrev = NULL;
        }
    } else if (pObj->m_pNext == NULL) {
        pObj->m_pPrev->m_pNext = NULL;
    } else {
        pObj->m_pNext->m_pPrev = pObj->m_pPrev;
        pObj->m_pPrev->m_pNext = pObj->m_pNext;
    }
    pObj->m_pPrev = NULL;
    pObj->m_pNext = *ppTo;
    *ppTo = pObj;
    if (pObj->m_pNext != NULL) {
        pObj->m_pNext->m_pPrev = pObj;
    }
}
#else
}
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022bf00);
extern "C" {
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (loop/register diff only)
void FUN_0022bf60(s32 init, s32 prio) {
    if (prio == 0xFFFF && init != 0) {
        for (s32 i = 0; i < MAX_PARTICLEOBJECTS; i++) {
            FUN_00228dc0(&D_00507E00[i]);
        }
        for (s32 i = 0; i < MAX_AUDIOHYDRANTS; i++) {
            D_0050A9C0[i].AudioEntity = AUDIO_ENTITY_NONE;
            D_0050A9C0[i].pParticleObject = NULL;
        }
    }
}
#else
}
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022bf60);
extern "C" {
#endif

void FUN_0022bff0(void) {
    FUN_0022bf60(1, 0xFFFF);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (store scheduling diff only)
void* FUN_0022c010(u8* self) {
    FUN_00474098(self, 3);
    self[2] = 3;
    *(f32*)(self + 0x18) = 1.0f;
    *(u32*)(self + 0x14) = 0;
    *(f32*)(self + 0x24) = 1.0f;
    *(f32*)(self + 0x20) = 1.0f;
    *(f32*)(self + 0x1C) = 1.0f;
    return self;
}
#else
}
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c010);
extern "C" {
#endif

}

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022C060);

extern "C" {

void FUN_0022c068(f32 val, u8* self) {
    *(f32*)(self + 0x14) = val;
    if (*(s32*)(self + 4) != 0) {
        RwFrameUpdateObjects(*(s32*)(self + 4));
    }
}

void* FUN_0022c098(u8* self) {
    *(void**)(self + 8) = D_004901A8;
    void** arr = (void**)(self + 0xC);
    for (s32 i = 0; i < 2; i++) {
        arr[i] = FUN_00332828(AllocMemory(100), i);
    }
    return self;
}

void FUN_0022c110(u8* self, u32 flags) {
    *(void**)(self + 8) = D_004901A8;
    FUN_0022c1d8(self);
    *(void**)(self + 8) = D_004901B8;
    D_004901A0 = 0;
    *(void**)(self + 8) = D_0048F098;
    if ((flags & 1) != 0) {
        FreeMemory(self);
    }
}

s32 FUN_0022c180(u8* self) {
    void** arr = (void**)(self + 0xC);
    for (s32 i = 0; i < 2; i++) {
        if (FUN_00332840(arr[i]) == 0) {
            return 0;
        }
    }
    return 1;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (nop scheduling diff only)
void FUN_0022c1d8(u8* self) {
    void** arr = (void**)(self + 0xC);
    s32 i = 1;
    void* p = *arr;
    while (true) {
        i--;
        arr++;
        FUN_003328c0(p);
        if (i < 0) {
            break;
        }
        p = *arr;
    }
}
#else
}
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c1d8);
extern "C" {
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (nop scheduling diff only)
void FUN_0022c228(u8* self) {
    void** arr = (void**)(self + 0xC);
    s32 i = 1;
    void* p = *arr;
    while (true) {
        i--;
        arr++;
        FUN_003328c8(p);
        if (i < 0) {
            break;
        }
        p = *arr;
    }
}
#else
}
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c228);
extern "C" {
#endif

}

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022C278);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (store scheduling diff only)
extern "C" {
void FUN_0022c288(void* lua, void* val) {
    *(void**)lua_newuserdata(lua, 4) = val;
    luaL_getmetatable(lua, D_004AD538);
    lua_setmetatable(lua, -2);
}
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c288);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c2e0);

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c4b0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/branch diff only)
extern "C" {
s32 FUN_0022c558(void* lua) {
    s32* ud = luaL_checkudata(lua, 1, D_004AD538);
    if (ud != NULL) {
        if (*ud != -1) {
            CPickups_RemovePickUp();
            *ud = -1;
        }
    }
    return 0;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c558);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/branch diff only)
extern "C" {
s32 FUN_0022c5b8(void* lua) {
    s32* ud = luaL_checkudata(lua, 1, D_004AD538);
    if (ud == NULL) {
        return 0;
    }
    if (*ud == -1) {
        return 0;
    }
    s32 idx = CPickups_GetActualPickupIndex();
    lua_pushboolean(lua, CPickups_aPickUps[idx * 0x40 + 0x39] == 0);
    return 1;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c5b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/branch diff only)
extern "C" {
s32 FUN_0022c630(void* lua) {
    s32* ud = luaL_checkudata(lua, 1, D_004AD538);
    if (ud == NULL) {
        return 0;
    }
    if (*ud == -1) {
        return 0;
    }
    s32 idx = CPickups_GetActualPickupIndex();
    PushLuaVector3Ptr(lua, CPickups_aPickUps + idx * 0x40);
    return 1;
}
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c630);
#endif

extern "C" {
s32 FUN_0022c6a0(void) {
    CPickups_PassTime(120000);
    return 0;
}
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (relocation folding diff only)
extern "C" {
s32 FUN_0022c6c8(void* lua) {
    PushLuaVector3Ptr(lua, gScriptNetContext.data);
    return 1;
}
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/misc_00228a68", FUN_0022c6c8);
#endif

extern "C" {
s32 FUN_0022c6f0(void) {
    CPickups_ClearPowerUpPickups();
    return 0;
}
}

INCLUDE_ASM("asm/nonmatchings/misc_00228a68", func_0022C710);
