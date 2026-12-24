#include "CPool.h"

extern "C" {
    extern void* ms_pPedPool __asm__("D_00487A94");
    extern void* ms_pVehiclePool __asm__("D_00487A98");
    extern void* ms_pObjectPool __asm__("D_00487AA4");
    extern void* ms_pEmpirePool __asm__("D_00487AA8");
    extern void* ms_pAudioScriptObjectPool __asm__("D_00487AB0");

    extern const char gPoolName_Ped[] __asm__("D_004B0C80");
    extern const char gPoolName_Vehicle[] __asm__("D_004B0C88");
    extern const char gPoolName_Object[] __asm__("D_004B0C98");
    extern const char gPoolName_Empire[] __asm__("D_004B0CA0");
    extern const char gPoolName_AudioScriptObject[] __asm__("D_004B0CA8");

    void* AllocMemory(u32 size) __asm__("FUN_002bd148");
    CPool* CPool_InitPedPool(CPool* pool, s32 size, const char* name) __asm__("FUN_00478f28");
    CPool* CPool_InitVehiclePool(CPool* pool, s32 size, const char* name) __asm__("FUN_00478fc0");
    CPool* CPool_InitObjectPool(CPool* pool, s32 size, const char* name) __asm__("FUN_00479058");
    CPool* CPool_InitEmpirePool(CPool* pool, s32 size, const char* name) __asm__("FUN_004790f0");
    CPool* CPool_InitAudioScriptObjectPool(CPool* pool, s32 size, const char* name) __asm__("FUN_00479188");

    s32 CPool_CheckPedPoolEmpty(CPool* pool) __asm__("FUN_00477278");
    s32 CPool_CheckVehiclePoolEmpty(CPool* pool) __asm__("FUN_004772b8");

    s32 CPool_GetPedRef(CPool* pool, void* item) __asm__("FUN_004701b8");
    void* CPedPool_GetAt(CPool* pool, s32 handle) __asm__("FUN_00471788");
    s32 CPool_GetVehicleRef(CPool* pool, void* item) __asm__("FUN_00478928");
    void* CPool_GetVehicle(CPool* pool, s32 handle) __asm__("FUN_004717d0");
    s32 CPool_GetObjectRef(CPool* pool, void* item) __asm__("FUN_00472e20");
    void* CPool_GetObject(CPool* pool, s32 handle) __asm__("FUN_00471818");

    void CWorld_Remove(void* entity, s32 flag) __asm__("FUN_0018fa50");
    s32 CObject_IsSpecial(void* entity, s32 flag) __asm__("FUN_00181be0");
    void* CObject_Alloc(u32 size) __asm__("FUN_00131380");
    void* CObject_Construct(void* obj, s16 modelIndex, s32 flag) __asm__("FUN_00130f40");
    void MemCpy(void* dst, const void* src, u32 size) __asm__("FUN_0045ce10");
    void CWorld_Add(void* entity) __asm__("FUN_0018f8f8");

#ifndef NON_MATCHING
    void CPools_Initialise(void) __asm__("FUN_00288100");
    void CPools_CheckPoolsEmpty(void) __asm__("FUN_002881f0");
    s32 CPools_GetPedRef(void* ped) __asm__("FUN_00288220");
    void* CPools_GetPed(s32 handle) __asm__("FUN_00288248");
    s32 CPools_GetVehicleRef(void* vehicle) __asm__("FUN_00288270");
    void* CPools_GetVehicle(s32 handle) __asm__("FUN_00288298");
    s32 CPools_GetObjectRef(void* object) __asm__("FUN_002882c0");
    void* CPools_GetObject(s32 handle) __asm__("FUN_002882e8");
    void CPools_MakeSureSlotInObjectPoolIsEmpty(s32 slot) __asm__("FUN_00288320");
#endif
}

#ifdef NON_MATCHING
void CPools::Initialise() {
    CPools::ms_pPedPool = CPool_InitPedPool((CPool*)AllocMemory(0x10), 70, gPoolName_Ped);
    CPools::ms_pVehiclePool = CPool_InitVehiclePool((CPool*)AllocMemory(0x10), 40, gPoolName_Vehicle);
    CPools::ms_pObjectPool = CPool_InitObjectPool((CPool*)AllocMemory(0x10), 475, gPoolName_Object);
    ms_pEmpirePool = CPool_InitEmpirePool((CPool*)AllocMemory(0x10), 20, gPoolName_Empire);
    ms_pAudioScriptObjectPool = CPool_InitAudioScriptObjectPool((CPool*)AllocMemory(0x10), 192, gPoolName_AudioScriptObject);
}
#else
void CPools_Initialise(void) {
    ms_pPedPool = CPool_InitPedPool((CPool*)AllocMemory(0x10), 0x46, gPoolName_Ped);
    ms_pVehiclePool = CPool_InitVehiclePool((CPool*)AllocMemory(0x10), 0x28, gPoolName_Vehicle);
    ms_pObjectPool = CPool_InitObjectPool((CPool*)AllocMemory(0x10), 0x1DB, gPoolName_Object);
    ms_pEmpirePool = CPool_InitEmpirePool((CPool*)AllocMemory(0x10), 0x14, gPoolName_Empire);
    ms_pAudioScriptObjectPool = CPool_InitAudioScriptObjectPool((CPool*)AllocMemory(0x10), 0xC0, gPoolName_AudioScriptObject);
}
#endif

INCLUDE_ASM("asm/nonmatchings/pools", func_002881E8);

#ifdef NON_MATCHING
void CPools::CheckPoolsEmpty() {
    CPool_CheckPedPoolEmpty(CPools::ms_pPedPool);
    CPool_CheckVehiclePoolEmpty(CPools::ms_pVehiclePool);
}
#else
void CPools_CheckPoolsEmpty(void) {
    CPool_CheckPedPoolEmpty((CPool*)ms_pPedPool);
    CPool_CheckVehiclePoolEmpty((CPool*)ms_pVehiclePool);
}
#endif

#ifdef NON_MATCHING
s32 CPools::GetPedRef(void* ped) {
    return CPool_GetPedRef(CPools::ms_pPedPool, ped);
}
#else
s32 CPools_GetPedRef(void* ped) {
    return CPool_GetPedRef((CPool*)ms_pPedPool, ped);
}
#endif

#ifdef NON_MATCHING
void* CPools::GetPed(s32 handle) {
    return CPedPool_GetAt(CPools::ms_pPedPool, handle);
}
#else
void* CPools_GetPed(s32 handle) {
    return CPedPool_GetAt((CPool*)ms_pPedPool, handle);
}
#endif

#ifdef NON_MATCHING
s32 CPools::GetVehicleRef(void* vehicle) {
    return CPool_GetVehicleRef(CPools::ms_pVehiclePool, vehicle);
}
#else
s32 CPools_GetVehicleRef(void* vehicle) {
    return CPool_GetVehicleRef((CPool*)ms_pVehiclePool, vehicle);
}
#endif

#ifdef NON_MATCHING
void* CPools::GetVehicle(s32 handle) {
    return CPool_GetVehicle(CPools::ms_pVehiclePool, handle);
}
#else
void* CPools_GetVehicle(s32 handle) {
    return CPool_GetVehicle((CPool*)ms_pVehiclePool, handle);
}
#endif

#ifdef NON_MATCHING
s32 CPools::GetObjectRef(void* object) {
    return CPool_GetObjectRef(CPools::ms_pObjectPool, object);
}
#else
s32 CPools_GetObjectRef(void* object) {
    return CPool_GetObjectRef((CPool*)ms_pObjectPool, object);
}
#endif

#ifdef NON_MATCHING
void* CPools::GetObject(s32 handle) {
    return CPool_GetObject(CPools::ms_pObjectPool, handle);
}
#else
void* CPools_GetObject(s32 handle) {
    return CPool_GetObject((CPool*)ms_pObjectPool, handle);
}
#endif

INCLUDE_ASM("asm/nonmatchings/pools", func_00288310);

#ifdef NON_MATCHING
struct CObjectSlot {
    u8 pad00[0x44];
    u32 field_44;       // 0x44
    u8 pad48[0x08];
    u32 m_pRwObject;    // 0x50
    u8 pad54[0x02];
    s16 m_nModelIndex;  // 0x56
    u8 pad58[0x04];
    void (**m_vtable)(void*, s32); // 0x5C
    u8 pad60[0x17C];
    u8 m_nObjectType;   // 0x1DC
};

void CPools::MakeSureSlotInObjectPoolIsEmpty(s32 slot) {
    CPool* pool = CPools::ms_pObjectPool;
    if (pool->m_byteMap[slot] >> 7) {
        return;
    }

    CObjectSlot* obj = (CObjectSlot*)pool->GetSlotRaw(slot, 0x220);
    if (obj->m_nObjectType == 3) {
        CWorld_Remove(obj, 1);
        if (obj != NULL) {
            obj->m_vtable[4](obj, 3);
        }
    } else if (CObject_IsSpecial(obj, 0) == 0) {
        CObjectSlot* newObj = (CObjectSlot*)CObject_Construct(CObject_Alloc(0x1F0), obj->m_nModelIndex, 0);
        CWorld_Remove(obj, 2);
        MemCpy(newObj, obj, 0x220);
        CWorld_Add(newObj);
        obj->m_pRwObject = 0;
        if (obj != NULL) {
            obj->m_vtable[4](obj, 3);
        }
        newObj->field_44 = 0;
    }
}
#else
void CPools_MakeSureSlotInObjectPoolIsEmpty(s32 slot) {
    CPool* pool = (CPool*)ms_pObjectPool;
    if (pool->m_byteMap[slot] >> 7) {
        return;
    }
    u8* obj;
    if (slot < 0 || slot >= pool->m_nSize) {
        obj = NULL;
    } else if (pool->m_byteMap[slot] & 0x80) {
        obj = NULL;
    } else {
        obj = (u8*)pool->m_pSlots + slot * 0x220;
    }
    if (obj[0x1DC] == 3) {
        CWorld_Remove(obj, 1);
        if (obj != NULL) {
            typedef void (*DtorFn)(void*, s32);
            (*(DtorFn*)(*(u32*)(obj + 0x5C) + 0x10))(obj, 3);
        }
    } else if (CObject_IsSpecial(obj, 0) == 0) {
        u8* newObj = (u8*)CObject_Construct(CObject_Alloc(0x1F0), *(s16*)(obj + 0x56), 0);
        CWorld_Remove(obj, 2);
        MemCpy(newObj, obj, 0x220);
        CWorld_Add(newObj);
        *(u32*)(obj + 0x50) = 0;
        if (obj != NULL) {
            typedef void (*DtorFn)(void*, s32);
            (*(DtorFn*)(*(u32*)(obj + 0x5C) + 0x10))(obj, 3);
        }
        *(u32*)(newObj + 0x44) = 0;
    }
}
#endif
