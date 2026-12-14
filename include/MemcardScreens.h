#ifndef MEMCARDSCREENS_H
#define MEMCARDSCREENS_H

#include "common.h"
#include "CVector.h"

struct MemcardCharPair {
    s8 a;
    s8 b;
};

struct MemcardSaveSlot {
    CVector4 v0;          // 0x00
    u8 pad10[0x10];       // 0x10
    CVector4 v20;         // 0x20
    MemcardCharPair p30;  // 0x30
    MemcardCharPair p32;  // 0x32
};

struct MemcardListIter {
    u32* node;
    MemcardListIter(u32* n) : node(n) {}
    MemcardListIter(const MemcardListIter& o) : node(o.node) {}
    bool operator!=(const MemcardListIter& o) const { return node != o.node; }
    MemcardListIter& operator++() { node = (u32*)node[0]; return *this; }
    u32* operator*() const { return (u32*)node[2]; }
};

struct MemcardList {
    u32 pad00;
    u32* head;
    MemcardListIter begin() { return MemcardListIter((u32*)head[0]); }
    MemcardListIter end() { return MemcardListIter(head); }
};

struct MemcardVehicleSlot {
    u8 pad00[0x354];
    s32 type;
    u8 pad358[0x8C0 - 0x358];
};

#endif /* MEMCARDSCREENS_H */
