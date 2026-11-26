#ifndef CENTITY_H
#define CENTITY_H

#include "common.h"

class CEntity {
public:
    u8 m_pad0[0x50];          // 0x00..0x4F
    void* m_pRwObject;        // 0x50
    u8 m_pad54[2];            // 0x54..0x55
    s16 m_nModelIndex;        // 0x56
    u64 m_nPad58 : 16;        // 0x58..0x59
    u8 m_nType : 3;           // 0x5A bits 0..2 (bits 16..18 of 0x58)
    u8 m_nStatus : 5;         // 0x5A bits 3..7 (bits 19..23 of 0x58)
    u8 m_nPad5B;              // 0x5B
    void* m_vtable;           // 0x5C

    void SetModelIndexNoCreate(s32 modelIndex) __asm__("FUN_003c2888");
    void AttachToRwObject(void* rwObj) __asm__("FUN_003c2b88");
    void DetachFromRwObject() __asm__("FUN_003c2ca8");
};

class CDummy : public CEntity {
public:
    CDummy() __asm__("FUN_003a62f8");
};

#endif /* CENTITY_H */
