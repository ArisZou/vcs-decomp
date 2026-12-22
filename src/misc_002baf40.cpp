#include "common.h"
#include "CSimpleAllocator.h"

extern "C" {
    extern CRopeTrail D_0051CFF0[8];
    extern CSimpleAllocator D_0051D6A0;
    extern u32 D_0051D7CC;
    extern u32 D_00488018;
    extern u8 D_74DF54[];
    extern u8 D_1FE0000[];
    extern s32 D_004CD554;
    extern MoveRecord D_00741EA0[];

    void FUN_002bb5b8(u32, u32);
    void* FUN_002bb740(CSimpleAllocator*);
    void* FUN_002bb6a0(void*);
    void FUN_002bb6f8(void*, u32);
    void FUN_002bb768(void*, void*, u32, u32);
    HeapNode* FUN_002bbad0(HeapNode*);
    void FUN_002bbc98(void*);
    void FUN_002bc048(HeapNode*, HeapNode**);
    void* FUN_002bc558(CSimpleAllocator*, u32, SmallBlockPool*);
    void* FUN_002bc638(CSimpleAllocator*, u32);
    void FUN_002bc6a0(CSimpleAllocator*);
    void* FUN_002bc730(CSimpleAllocator*, u32);
    void* FUN_002bc7e8(CSimpleAllocator*, u32);
    void* FUN_002bc890(void*, u32, u32);
    void HeapFree(CSimpleAllocator*, void*) __asm__("FUN_002bc9f8");
    u32 FUN_002bcd50(CSimpleAllocator*, HeapNode*, u32);
    void* FUN_0039cc20(SmallBlockPool*, CSimpleAllocator*);
    void FUN_0039cd08(SmallBlockPool*, void*, u32);
    void ZeroMemory(void*, s32, u32) __asm__("FUN_0045cfb8");
}

extern "C" void FUN_002baf40(void) {
    for (s16 i = 0; i < 8; i++) {
        D_0051CFF0[i].m_active = 0;
        D_0051CFF0[i].m_unk4 = 0;
    }
}

extern "C" void FUN_002baf78(void) {
    for (s16 i = 0; i < 8; i++) {
        if (D_0051CFF0[i].m_active == 1 && D_0051CFF0[i].m_unk4 == 0) {
            D_0051CFF0[i].m_active = 0;
        }
        D_0051CFF0[i].m_unk4 = 0;
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bafd0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb178);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb390);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb5b8);

extern "C" void FUN_002bb638(void) {
    FUN_002bb5b8(1, 0xFFFF);
}

extern "C" void* FUN_002bb658(void) {
    if (D_0051D7CC == 0) {
        FUN_002bb6a0(&D_0051D6A0);
        D_0051D7CC = 1;
    }
    return &D_0051D6A0;
}

extern "C" void* FUN_002bb6a0(void* self) {
    FUN_002bb740((CSimpleAllocator*)self);
    if (D_00488018 == 0) {
        D_00488018 = 1;
        FUN_002bb6f8(D_74DF54, D_1FE0000 - D_74DF54);
    }
    return self;
}

extern "C" void FUN_002bb6f8(void* start, u32 size) {
    FUN_002bb768(FUN_002bb658(), start, size, 0x80000);
}

extern "C" void* FUN_002bb740(CSimpleAllocator* self) {
    self->m_freeTreeRoot = NULL;
    self->m_oomCallback = (void*)FUN_002bc6a0;
    self->m_heapStart = NULL;
    self->m_heapEnd = NULL;
    self->m_smemStart = 0;
    self->m_free1kPages = NULL;
    return self;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb768);

extern "C" void FUN_002bb8d8(CSimpleAllocator* self) {
    self->m_freeTreeRoot = NULL;
    self->m_heapStart = NULL;
    self->m_heapEnd = NULL;
    self->m_smemStart = 0;
    self->m_free1kPages = NULL;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only)
extern "C" u32 FUN_002bb8f0(CSimpleAllocator* self, void* ptr) {
    u32 res;
    if ((u32)ptr < (u32)self->m_heapEnd) {
        HeapNode* node = (HeapNode*)((u8*)ptr - 8);
        FUN_002bbc98(node);
        res = node->m_size;
    } else {
        u32 idx = (self->m_smemStart - (u32)ptr - 1) >> 10;
        res = self->m_smemPageMap[idx]->m_blockSize;
    }
    return res;
}

// Logic-verified against ee-gcc2.95.3 (register diff only)
extern "C" u32 FUN_002bb950(CSimpleAllocator* self, void* ptr) {
    u32 res;
    if ((u32)ptr < (u32)self->m_heapEnd) {
        HeapNode* node = (HeapNode*)((u8*)ptr - 8);
        FUN_002bbc98(node);
        res = node->m_size - 8;
    } else {
        u32 idx = (self->m_smemStart - (u32)ptr - 1) >> 10;
        res = self->m_smemPageMap[idx]->m_blockSize;
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb8f0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb950);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bb9b8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bba48);

extern "C" HeapNode* FUN_002bbad0(HeapNode* node) {
    while (node->m_right != NULL) {
        node = node->m_right;
    }
    return node;
}

extern "C" s32 FUN_002bbb00(CSimpleAllocator* self) {
    if (self->m_freeTreeRoot != NULL) {
        return FUN_002bbad0(self->m_freeTreeRoot)->m_size - 8;
    }
    return 0;
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbb30);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbba0);

extern "C" void FUN_002bbc98(void*) {
}

extern "C" void FUN_002bbca0(void) {
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbca8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbd90);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbe48);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bbf98);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc048);

extern "C" s32 FUN_002bc1a8(CSimpleAllocator* self) {
    return ((u32)self->m_heapEnd - (u32)self->m_heapStart) - self->m_memUsed;
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BC1C0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" s32 FUN_002bc1c8(CSimpleAllocator* self) {
    HeapNode* node = self->m_heapStart;
    s32 count = 0;
    if (node == NULL) {
        return -1;
    }
    while (node != self->m_heapEnd) {
        s32 flags = node->m_flags;
        if (flags >= 0 && ((flags >> 28) & 1) == 0) {
            count++;
        }
        node = (HeapNode*)((u8*)node + node->m_size);
    }
    return count;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_002bc220(CSimpleAllocator* self) {
    HeapNode* node = self->m_heapStart;
    if (node != NULL) {
        while (node != self->m_heapEnd) {
            (void)*(volatile u32*)&node->m_flags;
            node = (HeapNode*)((u8*)node + node->m_size);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc1c8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc220);
#endif

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BC260);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc268);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BC4F0);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc558);

extern "C" void* FUN_002bc638(CSimpleAllocator* self, u32 size) {
    HeapNode* end = self->m_heapEnd;
    HeapNode* prev = (HeapNode*)((u8*)end - (end->m_flags & 0xFFFFFFF));
    u32 blockSize = prev->m_size;
    if (blockSize < size + 0x14) {
        return NULL;
    }
    u32 newSize = blockSize - size;
    prev->m_size = newSize;
    HeapNode* newEnd = (HeapNode*)((u8*)prev + newSize);
    self->m_heapEnd = newEnd;
    newEnd->m_size = 0;
    self->m_heapEnd->m_flags = prev->m_size | 0x20000000;
    return (u8*)self->m_heapEnd + 8;
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc6a0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void* FUN_002bc730(CSimpleAllocator* self, u32 size) {
    void* res = NULL;
    if (size != 0) {
        if (size <= 0x100) {
            SmallBlockPool* pool = self->m_smallPools[((size + 3) >> 2) - 1];
            res = pool->m_freeList;
            if (res != NULL) {
                pool->m_freeList = *(void**)res;
            } else {
                res = FUN_0039cc20(pool, self);
            }
            if (self->m_zeroInit != 0) {
                ZeroMemory(res, 0, pool->m_blockSize);
            }
        } else {
            res = FUN_002bc7e8(self, size);
        }
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc730);
#endif

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc7e8);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc890);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bc918);

extern "C" void FUN_002bc9f8(CSimpleAllocator* self, void* ptr) {
    if (ptr != NULL) {
        if ((u32)ptr >= (u32)self->m_heapEnd) {
            u32 idx = (self->m_smemStart - (u32)ptr - 1) >> 10;
            SmallBlockPool* pool = self->m_smemPageMap[idx];
            *(void**)ptr = pool->m_freeList;
            pool->m_freeList = ptr;
        } else {
            HeapNode* node = (HeapNode*)((u8*)ptr - 8);
            self->m_memUsed -= node->m_size;
            FUN_002bc048(node, &self->m_freeTreeRoot);
        }
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bca70);

extern "C" void FUN_002bcc50(CSimpleAllocator* self, void* cb) {
    if (cb != NULL) {
        self->m_oomCallback = cb;
    } else {
        self->m_oomCallback = (void*)FUN_002bc6a0;
    }
}

__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcc70);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcd50);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_002bcf88(CSimpleAllocator* self, void* ptr, s32 lock) {
    HeapNode* node = (HeapNode*)((u8*)ptr - 8);
    if (lock == 0) {
        node->m_flags &= ~0x10000000;
    } else {
        node->m_flags |= 0x10000000;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcf88);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_002bcfc0(CSimpleAllocator* self) {
    D_004CD554 = 0;
    HeapNode* node = self->m_heapStart;
    if (node != self->m_heapEnd) {
        do {
            if ((s32)node->m_flags < 0) {
                FUN_002bcd50(self, node, 0x7FFFFFFF);
            }
            node = (HeapNode*)((u8*)node + node->m_size);
        } while (node != self->m_heapEnd);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bcfc0);
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register diff only)
extern "C" s32 FUN_002bd038(CSimpleAllocator* self, u32* ptr) {
    u32 addr = *ptr;
    if (addr < (u32)self->m_heapStart || addr > (u32)self->m_heapEnd) {
        return 0;
    }
    MoveRecord* end = &D_00741EA0[D_004CD554];
    for (MoveRecord* rec = D_00741EA0; rec != end; rec++) {
        u32 offset = addr - rec->m_oldAddr;
        if (offset <= rec->m_size) {
            *ptr = rec->m_newAddr + offset;
            return 1;
        }
    }
    return 0;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
extern "C" void FUN_002bd0c8(CSimpleAllocator* self, u32 blockSize, u32 targetBytes) {
    SmallBlockPool* pool = self->m_smallPools[((blockSize + 3) >> 2) - 1];
    u32 allocSize = ((targetBytes - pool->m_numPages) + 0x3FF) & 0xFFFFFC00;
    if (allocSize != 0) {
        void* mem = FUN_002bc558(self, allocSize, pool);
        FUN_0039cd08(pool, mem, allocSize);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bd038);

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", FUN_002bd0c8);
#endif

__asm__(".balign 8\n");

extern "C" void* FUN_002bd148(u32 size) {
    return FUN_002bc730((CSimpleAllocator*)FUN_002bb658(), size);
}

extern "C" void* FUN_002bd178(u32 size) {
    return FUN_002bc730((CSimpleAllocator*)FUN_002bb658(), size);
}

extern "C" void FUN_002bd1a8(void* ptr) {
    HeapFree((CSimpleAllocator*)FUN_002bb658(), ptr);
}

extern "C" void FUN_002bd1d8(void* ptr) {
    HeapFree((CSimpleAllocator*)FUN_002bb658(), ptr);
}

extern "C" void* FUN_002bd208(u32 size) {
    return FUN_002bc730((CSimpleAllocator*)FUN_002bb658(), size);
}

INCLUDE_ASM("asm/nonmatchings/misc_002baf40", func_002BD238);

extern "C" void* FUN_002bd240(u32 a, u32 b) {
    return FUN_002bc890(FUN_002bb658(), b, a);
}

extern "C" void* FUN_002bd280(s32 num, s32 size) {
    s32 total = num * size;
    void* p = FUN_002bd208(total);
    if (p) {
        ZeroMemory(p, 0, total);
    }
    return p;
}

extern "C" void FUN_002bd2d0(void* unused, s32 size) {
    FUN_002bd208(size);
}

extern "C" void FUN_002bd2f0(void* unused, s32 a, s32 b) {
    FUN_002bd280(a, b);
}

extern "C" void FUN_002bd310(void* ptr) {
    HeapFree((CSimpleAllocator*)FUN_002bb658(), ptr);
}
