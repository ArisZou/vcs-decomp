#ifndef CPOOL_H
#define CPOOL_H

#include "common.h"

struct CPool {
    void* m_pSlots;     // 0x00
    u8* m_byteMap;      // 0x04
    s32 m_nSize;        // 0x08
    s32 m_nFirstFree;   // 0x0C

    template <class T> T* GetSlot(s32 i) {
        if (i < 0 || i >= m_nSize || (m_byteMap[i] & 0x80))
            return NULL;
        return (T*)((u8*)m_pSlots + i * sizeof(T));
    }
};

extern "C" {
    void* FUN_0047e858(CPool* pool);
    void FUN_0047e8f0(CPool* pool, void* item);
    s32 FUN_0047e938(CPool* pool, void* item);
}

#endif /* CPOOL_H */
