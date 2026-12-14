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

#endif /* MEMCARDSCREENS_H */
