#ifndef CPTRLIST_H
#define CPTRLIST_H

#include "common.h"

struct CPtrNodeDoubleLink {
    void* pItem;                  // 0x00
    CPtrNodeDoubleLink* pNext;    // 0x04
    CPtrNodeDoubleLink* pPrev;    // 0x08

    static void* operator new(u32 size) __asm__("FUN_0010b548");
    static void operator delete(void* node) __asm__("FUN_0010b570");
};

class CPtrList {
public:
    CPtrNodeDoubleLink* m_pNode;  // 0x00
};

struct CPtrListDoubleLink {
    CPtrNodeDoubleLink* m_pNode;  // 0x00
};

struct CSector;

struct CEntryInfoNode {
    CPtrListDoubleLink* m_pList;  // 0x00
    CPtrNodeDoubleLink* m_pNode;  // 0x04
    CSector* m_pSector;           // 0x08
    CEntryInfoNode* m_pPrevious;  // 0x0C
    CEntryInfoNode* m_pNext;      // 0x10

    static void* operator new(u32 size) __asm__("FUN_00272b58");
    static void operator delete(void* node) __asm__("FUN_00272b80");
};

struct CSector {
    CPtrListDoubleLink m_buildings;       // 0x00
    CPtrListDoubleLink m_buildingsOverlap;// 0x04
    CPtrListDoubleLink m_unk08;           // 0x08
    CPtrListDoubleLink m_objects;         // 0x0C
    CPtrListDoubleLink m_objectsOverlap;  // 0x10
    CPtrListDoubleLink m_unk14;           // 0x14
    CPtrListDoubleLink m_unk18;           // 0x18
    CPtrListDoubleLink m_vehicles;        // 0x1C
    CPtrListDoubleLink m_vehiclesOverlap; // 0x20
    CPtrListDoubleLink m_peds;            // 0x24
    CPtrListDoubleLink m_pedsOverlap;     // 0x28
    CPtrListDoubleLink m_unk2C;           // 0x2C
    CPtrListDoubleLink m_dummies;         // 0x30
    CPtrListDoubleLink m_dummiesOverlap;  // 0x34
};

extern "C" {
#ifndef NON_MATCHING
    CPtrNodeDoubleLink* FUN_0010b548(u32 size);
    void FUN_0010b570(CPtrNodeDoubleLink* node);
    CEntryInfoNode* FUN_00272b58(u32 size);
    void FUN_00272b80(CEntryInfoNode* node);
#endif
    CSector* CWorld_GetSector(s32 x, s32 y) __asm__("FUN_00472698");
}

#endif /* CPTRLIST_H */
