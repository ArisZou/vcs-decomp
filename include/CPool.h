#ifndef CPOOL_H
#define CPOOL_H

#include "common.h"

struct CPool {
    void* m_pSlots;     // 0x00
    u8* m_byteMap;      // 0x04
    s32 m_nSize;        // 0x08
    s32 m_nFirstFree;   // 0x0C

    inline s32 GetSize() const { return m_nSize; }

    template <class T> T* GetSlot(s32 i) {
        if (i < 0 || i >= m_nSize || (m_byteMap[i] & 0x80))
            return NULL;
        return (T*)((u8*)m_pSlots + i * sizeof(T));
    }

    template <class T> T* GetSlot(s32 i, s32 stride) {
        if (i < 0 || i >= m_nSize || (m_byteMap[i] & 0x80))
            return NULL;
        return (T*)((u8*)m_pSlots + i * stride);
    }

    inline void* GetSlotRaw(s32 i, s32 stride) const {
        if (i < 0 || i >= m_nSize || (m_byteMap[i] & 0x80))
            return NULL;
        return (u8*)m_pSlots + i * stride;
    }

    void* GetPedAt(s32 handle) __asm__("FUN_00471788");
};

class CPools {
public:
    static CPool* ms_pPedPool __asm__("D_00487A94");
    static CPool* ms_pVehiclePool __asm__("D_00487A98");
    static CPool* ms_pBuildingPool __asm__("D_00487A9C");
    static CPool* ms_pTreadablePool __asm__("D_00487AA0");
    static CPool* ms_pObjectPool __asm__("D_00487AA4");

    static inline CPool* GetPedPool() { return ms_pPedPool; }
    static inline CPool* GetVehiclePool() { return ms_pVehiclePool; }
    static inline CPool* GetObjectPool() { return ms_pObjectPool; }
    static inline CPool* GetBuildingPool() { return ms_pBuildingPool; }
    static inline CPool* GetTreadablePool() { return ms_pTreadablePool; }

    static void Initialise() __asm__("FUN_00288100");
    static void CheckPoolsEmpty() __asm__("FUN_002881f0");
    static s32 GetPedRef(void* ped) __asm__("FUN_00288220");
    static void* GetPed(s32 handle) __asm__("FUN_00288248");
    static s32 GetVehicleRef(void* vehicle) __asm__("FUN_00288270");
    static void* GetVehicle(s32 handle) __asm__("FUN_00288298");
    static s32 GetObjectRef(void* object) __asm__("FUN_002882c0");
    static void* GetObject(s32 handle) __asm__("FUN_002882e8");
    static void MakeSureSlotInObjectPoolIsEmpty(s32 slot) __asm__("FUN_00288320");
};

extern "C" {
    void* FUN_0047e858(CPool* pool);
    void FUN_0047e8f0(CPool* pool, void* item);
    s32 FUN_0047e938(CPool* pool, void* item);
    void DeleteBuildingPoolSlot(CPool* pool, void* ptr) __asm__("FUN_0047aff8");
    s32 GetBuildingPoolIndex(CPool* pool, void* ptr) __asm__("FUN_00477828");
    s32 GetTreadablePoolIndex(CPool* pool, void* ptr) __asm__("FUN_0047b040");
}

#endif /* CPOOL_H */
