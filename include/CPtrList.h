#ifndef CPTRLIST_H
#define CPTRLIST_H

#include "common.h"

struct CPtrNodeDoubleLink {
    void* pItem;                  // 0x00
    CPtrNodeDoubleLink* pNext;    // 0x04
    CPtrNodeDoubleLink* pPrev;    // 0x08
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
};

struct CSector {
    u8 m_pad0[0x1C];
    CPtrListDoubleLink m_vehicles;        // 0x1C
    CPtrListDoubleLink m_vehiclesOverlap; // 0x20
    u8 m_pad24[0x0C];
    CPtrListDoubleLink m_dummies;         // 0x30
    CPtrListDoubleLink m_dummiesOverlap;  // 0x34
};

extern "C" {
    CPtrNodeDoubleLink* FUN_0010b548(u32 size);
    void FUN_0010b570(CPtrNodeDoubleLink* node);
    CEntryInfoNode* FUN_00272b58(u32 size);
    void FUN_00272b80(CEntryInfoNode* node);
    CSector* FUN_00472698(s32 x, s32 y);
}

#endif /* CPTRLIST_H */
