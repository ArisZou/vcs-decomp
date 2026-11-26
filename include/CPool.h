#ifndef CPOOL_H
#define CPOOL_H

#include "common.h"

struct CPool {
    void* m_pSlots;     // 0x00
    u8* m_byteMap;      // 0x04
    s32 m_nSize;        // 0x08
    s32 m_nFirstFree;   // 0x0C
};

extern "C" {
    void* FUN_0047e858(CPool* pool);
    void FUN_0047e8f0(CPool* pool, void* item);
    s32 FUN_0047e938(CPool* pool, void* item);
}

#endif /* CPOOL_H */
