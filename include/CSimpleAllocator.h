#ifndef CSIMPLEALLOCATOR_H
#define CSIMPLEALLOCATOR_H

#include "common.h"

struct CRopeTrail {
    u8 m_active;
    u8 m_pad[3];
    u32 m_unk4;
    s32 m_id;
    f32 m_segLen;
    u8 m_data[0xC0];
};

struct HeapNode {
    u32 m_size;
    u32 m_flags;
    HeapNode* m_left;
    HeapNode* m_right;
    HeapNode** m_parentPtr;
};

struct SmallBlockPool {
    u32 m_blockSize;
    void* m_freeList;
    u32 m_numPages;
};

struct MoveRecord {
    u32 m_oldAddr;
    u32 m_newAddr;
    u32 m_size;
};

struct CSimpleAllocator {
    u32 m_totalSize;
    void* m_oomCallback;
    HeapNode* m_freeTreeRoot;
    HeapNode* m_heapStart;
    HeapNode* m_heapEnd;
    u32 m_memUsed;
    s32 m_zeroInit;
    u32 m_smemStart;
    void* m_free1kPages;
    SmallBlockPool* m_smallPools[64];
    u32 m_smemMaxSize;
    SmallBlockPool** m_smemPageMap;
    s32 m_bInitialised; // 0x12C
    void* m_pBuffer;    // 0x130
};

#endif
