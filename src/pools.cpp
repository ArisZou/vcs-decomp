#include "CPool.h"

extern "C" {
    extern void* ms_pPedPool __asm__("D_00487A94"); // ms_pPedPool
    extern void* ms_pVehiclePool __asm__("D_00487A98"); // ms_pVehiclePool
    extern void* ms_pObjectPool __asm__("D_00487AA4"); // ms_pObjectPool
    extern void* D_00487AA8; // ms_pEmpirePool
    extern void* D_00487AB0; // ms_pAudioScriptObjectPool

    extern const char D_004B0C80[];
    extern const char D_004B0C88[];
    extern const char D_004B0C98[];
    extern const char D_004B0CA0[];
    extern const char D_004B0CA8[];

    void* AllocMemory(u32 size) __asm__("FUN_002bd148");
    CPool* FUN_00478f28(CPool* pool, s32 size, const char* name);
    CPool* FUN_00478fc0(CPool* pool, s32 size, const char* name);
    CPool* FUN_00479058(CPool* pool, s32 size, const char* name);
    CPool* FUN_004790f0(CPool* pool, s32 size, const char* name);
    CPool* FUN_00479188(CPool* pool, s32 size, const char* name);

    s32 FUN_00477278(CPool* pool);
    s32 FUN_004772b8(CPool* pool);

    s32 FUN_004701b8(CPool* pool, void* item);
    void* FUN_00471788(CPool* pool, s32 handle);
    s32 FUN_00478928(CPool* pool, void* item);
    void* FUN_004717d0(CPool* pool, s32 handle);
    s32 FUN_00472e20(CPool* pool, void* item);
    void* FUN_00471818(CPool* pool, s32 handle);

    void CWorld_Remove(void* entity, s32 flag) __asm__("FUN_0018fa50");
    s32 FUN_00181be0(void* entity, s32 flag);
    void* FUN_00131380(u32 size);
    void* CObject_Construct(void* obj, s16 modelIndex, s32 flag) __asm__("FUN_00130f40");
    void MemCpy(void* dst, const void* src, u32 size) __asm__("FUN_0045ce10");
    void CWorld_Add(void* entity) __asm__("FUN_0018f8f8");

#ifndef NON_MATCHING
    void FUN_00288100(void);
    void FUN_002881f0(void);
    s32 FUN_00288220(void* ped);
    void* FUN_00288248(s32 handle);
    s32 FUN_00288270(void* vehicle);
    void* FUN_00288298(s32 handle);
    s32 FUN_002882c0(void* object);
    void* FUN_002882e8(s32 handle);
    void FUN_00288320(s32 slot);
#endif
}

#ifdef NON_MATCHING
void CPools::Initialise() {
    CPools::ms_pPedPool = FUN_00478f28((CPool*)AllocMemory(0x10), 70, D_004B0C80);
    CPools::ms_pVehiclePool = FUN_00478fc0((CPool*)AllocMemory(0x10), 40, D_004B0C88);
    CPools::ms_pObjectPool = FUN_00479058((CPool*)AllocMemory(0x10), 475, D_004B0C98);
    D_00487AA8 = FUN_004790f0((CPool*)AllocMemory(0x10), 20, D_004B0CA0);
    D_00487AB0 = FUN_00479188((CPool*)AllocMemory(0x10), 192, D_004B0CA8);
}
#else
void FUN_00288100(void) {
    ms_pPedPool = FUN_00478f28((CPool*)AllocMemory(0x10), 0x46, D_004B0C80);
    ms_pVehiclePool = FUN_00478fc0((CPool*)AllocMemory(0x10), 0x28, D_004B0C88);
    ms_pObjectPool = FUN_00479058((CPool*)AllocMemory(0x10), 0x1DB, D_004B0C98);
    D_00487AA8 = FUN_004790f0((CPool*)AllocMemory(0x10), 0x14, D_004B0CA0);
    D_00487AB0 = FUN_00479188((CPool*)AllocMemory(0x10), 0xC0, D_004B0CA8);
}
#endif

INCLUDE_ASM("asm/nonmatchings/pools", func_002881E8);

#ifdef NON_MATCHING
void CPools::CheckPoolsEmpty() {
    FUN_00477278(CPools::ms_pPedPool);
    FUN_004772b8(CPools::ms_pVehiclePool);
}
#else
void FUN_002881f0(void) {
    FUN_00477278((CPool*)ms_pPedPool);
    FUN_004772b8((CPool*)ms_pVehiclePool);
}
#endif

#ifdef NON_MATCHING
s32 CPools::GetPedRef(void* ped) {
    return FUN_004701b8(CPools::ms_pPedPool, ped);
}
#else
s32 FUN_00288220(void* ped) {
    return FUN_004701b8((CPool*)ms_pPedPool, ped);
}
#endif

#ifdef NON_MATCHING
void* CPools::GetPed(s32 handle) {
    return FUN_00471788(CPools::ms_pPedPool, handle);
}
#else
void* FUN_00288248(s32 handle) {
    return FUN_00471788((CPool*)ms_pPedPool, handle);
}
#endif

#ifdef NON_MATCHING
s32 CPools::GetVehicleRef(void* vehicle) {
    return FUN_00478928(CPools::ms_pVehiclePool, vehicle);
}
#else
s32 FUN_00288270(void* vehicle) {
    return FUN_00478928((CPool*)ms_pVehiclePool, vehicle);
}
#endif

#ifdef NON_MATCHING
void* CPools::GetVehicle(s32 handle) {
    return FUN_004717d0(CPools::ms_pVehiclePool, handle);
}
#else
void* FUN_00288298(s32 handle) {
    return FUN_004717d0((CPool*)ms_pVehiclePool, handle);
}
#endif

#ifdef NON_MATCHING
s32 CPools::GetObjectRef(void* object) {
    return FUN_00472e20(CPools::ms_pObjectPool, object);
}
#else
s32 FUN_002882c0(void* object) {
    return FUN_00472e20((CPool*)ms_pObjectPool, object);
}
#endif

#ifdef NON_MATCHING
void* CPools::GetObject(s32 handle) {
    return FUN_00471818(CPools::ms_pObjectPool, handle);
}
#else
void* FUN_002882e8(s32 handle) {
    return FUN_00471818((CPool*)ms_pObjectPool, handle);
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
    } else if (FUN_00181be0(obj, 0) == 0) {
        CObjectSlot* newObj = (CObjectSlot*)CObject_Construct(FUN_00131380(0x1F0), obj->m_nModelIndex, 0);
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
void FUN_00288320(s32 slot) {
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
    } else if (FUN_00181be0(obj, 0) == 0) {
        u8* newObj = (u8*)CObject_Construct(FUN_00131380(0x1F0), *(s16*)(obj + 0x56), 0);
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
