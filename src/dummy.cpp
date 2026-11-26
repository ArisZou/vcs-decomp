#include "CEntity.h"
#include "CPool.h"
#include "CPtrList.h"
#include "CRect.h"

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* D_004915E8;
    extern CPool* D_00487AAC;
    extern u8 D_0070CF10[];
    extern u8 D_0070CF70[];
    extern const char D_004BB410[];

    void FUN_003c26a0(void* self, s32 inChrg);
    void FUN_00324950(void* dst, const char* name, void* obj, s32 size);
    bool FUN_003a6780(CDummy* self);
}

typedef void (*GetBoundRectFn)(CRect* ret, CEntity* self);

CDummy::CDummy() {
    m_vtable = &D_004915E8;
    m_nFlags1_3 = 6;
}

extern "C" void FUN_003a6348(CEntity* self, s32 inChrg) {
    self->m_vtable = &D_004915E8;
    FUN_003c26a0(self, 0);
    if (inChrg & 1) {
        FUN_003a63c8(self);
    }
}

extern "C" void* FUN_003a63a0(u32 size) {
    return FUN_0047e858(D_00487AAC);
}

extern "C" void FUN_003a63c8(void* ptr) {
    FUN_0047e8f0(D_00487AAC, ptr);
}

INCLUDE_ASM("asm/nonmatchings/dummy", FUN_003a63f0);

extern "C" void FUN_003a6668(CDummy* self) {
    CEntryInfoNode* entry = (CEntryInfoNode*)self->m_pEntry;
    while (entry != NULL) {
        CPtrListDoubleLink* list = entry->m_pList;
        CPtrNodeDoubleLink* node = entry->m_pNode;
        if (list->m_pNode == node) {
            list->m_pNode = node->pPrev;
        }
        if (node->pNext != NULL) {
            node->pNext->pPrev = node->pPrev;
        }
        if (node->pPrev != NULL) {
            node->pPrev->pNext = node->pNext;
        }
        if (node != NULL) {
            FUN_0010b570(node);
        }

        CEntryInfoNode* cur = entry;
        entry = entry->m_pNext;
        if (self->m_pEntry == cur) {
            self->m_pEntry = cur->m_pNext;
        }
        if (cur->m_pPrevious != NULL) {
            cur->m_pPrevious->m_pNext = cur->m_pNext;
        }
        if (cur->m_pNext != NULL) {
            cur->m_pNext->m_pPrevious = cur->m_pPrevious;
        }
        FUN_00272b80(cur);
    }
}

extern "C" bool FUN_003a6748(CDummy* self) {
    if (!FUN_003a6780(self)) {
        return false;
    }
    return self->m_pEntry != NULL;
}

extern "C" bool FUN_003a6780(CDummy* self) {
    if (self == NULL) {
        return false;
    }
    s32 idx = FUN_0047e938(D_00487AAC, self);
    return (idx >= 0 && idx <= D_00487AAC->m_nSize);
}

extern "C" void FUN_003a67d8(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (D_0070CF10) CDummy();
        FUN_00324950(D_0070CF70, D_004BB410, D_0070CF10, 0x60);
    }
}

extern "C" void FUN_003a6830(void) {
    FUN_003a67d8(1, 0xFFFF);
}
