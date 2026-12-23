#include "CEntity.h"
#include "CPool.h"
#include "CPtrList.h"
#include "CRect.h"

inline void* operator new(u32, void* p) { return p; }

extern "C" {
    extern void* gDummy_004915E8 __asm__("D_004915E8");
    extern CPool* gDummyPool __asm__("D_00487AAC");
    extern u8 gDummy_0070CF10[] __asm__("D_0070CF10");
    extern u8 gDummy_0070CF70[] __asm__("D_0070CF70");
    extern const char gDummy_004BB410[] __asm__("D_004BB410");

    void DummyFn_003c26a0(void* self, s32 inChrg) __asm__("FUN_003c26a0");
    void DummyFn_00324950(void* dst, const char* name, void* obj, s32 size) __asm__("FUN_00324950");
    bool DummyFn_003a6780(CDummy* self) __asm__("FUN_003a6780");
}

typedef void (*GetBoundRectFn)(CRect* ret, CEntity* self);

CDummy::CDummy() {
    m_vtable = &gDummy_004915E8;
    m_nFlags1_3 = 6;
}

extern "C" {
    void DummyFn_003a6348(CEntity* self, s32 inChrg) __asm__("FUN_003a6348");
    void* DummyFn_003a63a0(u32 size) __asm__("FUN_003a63a0");
    void DummyFn_003a63c8(void* ptr) __asm__("FUN_003a63c8");
    void DummyFn_003a6668(CDummy* self) __asm__("FUN_003a6668");
    bool DummyFn_003a6748(CDummy* self) __asm__("FUN_003a6748");
    bool DummyFn_003a6780(CDummy* self) __asm__("FUN_003a6780");
    void DummyFn_003a67d8(s32 a0, u32 a1) __asm__("FUN_003a67d8");
    void InitDummyTypeInfo(void) __asm__("FUN_003a6830");
}

extern "C" void DummyFn_003a6348(CEntity* self, s32 inChrg) {
    self->m_vtable = &gDummy_004915E8;
    DummyFn_003c26a0(self, 0);
    if (inChrg & 1) {
        DummyFn_003a63c8(self);
    }
}

#ifdef NON_MATCHING
void* CDummy::operator new(u32 size) {
    (void)size;
    return FUN_0047e858(gDummyPool);
}

void CDummy::operator delete(void* ptr) {
    FUN_0047e8f0(gDummyPool, ptr);
}
#else
extern "C" void* DummyFn_003a63a0(u32 size) {
    return FUN_0047e858(gDummyPool);
}

extern "C" void DummyFn_003a63c8(void* ptr) {
    FUN_0047e8f0(gDummyPool, ptr);
}
#endif

#ifdef NON_MATCHING
// Adds the dummy to the sector lists covered by its bounding rectangle.
// Logic-verified against SLUS_215.90 (register/scheduling diff only in sector clamping).
void CDummy::Add(void) {
    CRect bounds;
    reinterpret_cast<GetBoundRectFn*>(m_vtable)[0x2C / 4](&bounds, this);

    s32 ys = (s32)(bounds.bottom * 0.0125f + 25.0f);
    s32 ye = (s32)(bounds.top * 0.0125f + 25.0f);
    s32 xs = (s32)(bounds.left * 0.0125f + 30.0f);
    s32 xe = (s32)(bounds.right * 0.0125f + 30.0f);
    s32 xm = (s32)((bounds.left + bounds.right) * 0.00625f + 30.0f);
    s32 ym = (s32)((bounds.bottom + bounds.top) * 0.00625f + 25.0f);

    if (ys > 49) ys = 49;
    if (ye > 49) ye = 49;
    if (xs > 49) xs = 49;
    if (xe > 49) xe = 49;
    if (xm > 49) xm = 49;
    if (ym > 49) ym = 49;

    if (ys < 0) ys = 0;
    if (ye < 0) ye = 0;
    if (xs < 0) xs = 0;
    if (xe < 0) xe = 0;
    if (xm < 0) xm = 0;
    if (ym < 0) ym = 0;

    for (s32 y = ys; y <= ye; y++) {
        for (s32 x = xs; x <= xe; x++) {
            CSector* sector = CWorld_GetSector(x, y);
            CPtrListDoubleLink* list = (x == xm && y == ym) ? &sector->m_dummies : &sector->m_dummiesOverlap;
            CPtrNodeDoubleLink* node = DummyFn_0010b548(sizeof(CPtrNodeDoubleLink));
            node->pItem = this;
            node->pNext = NULL;
            node->pPrev = list->m_pNode;
            if (list->m_pNode != NULL) {
                list->m_pNode->pNext = node;
            }
            list->m_pNode = node;

            CEntryInfoNode* entry = DummyFn_00272b58(sizeof(CEntryInfoNode));
            entry->m_pList = list;
            entry->m_pNode = node;
            entry->m_pSector = sector;
            entry->m_pPrevious = NULL;
            entry->m_pNext = static_cast<CEntryInfoNode*>(m_pEntry);
            if (m_pEntry != NULL) {
                static_cast<CEntryInfoNode*>(m_pEntry)->m_pPrevious = entry;
            }
            m_pEntry = entry;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/dummy", FUN_003a63f0);
#endif

#ifdef NON_MATCHING
void CDummy::Remove(void) {
    CEntryInfoNode* entry = static_cast<CEntryInfoNode*>(m_pEntry);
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
        if (m_pEntry == cur) {
            m_pEntry = cur->m_pNext;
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
#else
extern "C" void DummyFn_003a6668(CDummy* self) {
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
#endif

extern "C" bool DummyFn_003a6748(CDummy* self) {
    if (!DummyFn_003a6780(self)) {
        return false;
    }
    return self->m_pEntry != NULL;
}

extern "C" bool DummyFn_003a6780(CDummy* self) {
    if (self == NULL) {
        return false;
    }
    s32 idx = FUN_0047e938(gDummyPool, self);
    return (idx >= 0 && idx <= gDummyPool->m_nSize);
}

extern "C" void DummyFn_003a67d8(s32 a0, u32 a1) {
    if (a1 == 0xFFFF && a0 != 0) {
        new (gDummy_0070CF10) CDummy();
        DummyFn_00324950(gDummy_0070CF70, gDummy_004BB410, gDummy_0070CF10, 0x60);
    }
}

#ifdef NON_MATCHING
void InitDummyTypeInfo(void) __asm__("FUN_003a6830");
void InitDummyTypeInfo(void) {
    DummyFn_003a67d8(1, 0xFFFF);
}
#else
extern "C" void InitDummyTypeInfo(void) {
    DummyFn_003a67d8(1, 0xFFFF);
}
#endif
