#ifndef CENTITY_H
#define CENTITY_H

#include "CPlaceable.h"

struct RwObject {
    u8 type;       // 0x00
    u8 subType;    // 0x01
    u8 flags;      // 0x02
    u8 privateFlags; // 0x03
    u8* parent;    // 0x04 (RwFrame*)
};

class CEntity : public CPlaceable {
public:
    RwObject* m_pRwObject;    // 0x50
    s16 m_n54;                // 0x54
    s16 m_nModelIndex;        // 0x56
    s16 m_n58;                // 0x58..0x59
    u8 m_nType : 3;           // 0x5A bits 0..2
    u8 m_nStatus : 5;         // 0x5A bits 3..7
    union {
        u8 m_nPad5B;              // 0x5B
        s8 m_nLastWeaponDamaged;  // 0x5B
    };
    void* m_vtable;           // 0x5C

    inline bool IsBuilding() const { return m_bFlag1 && !m_bFlag2 && !m_bFlag3; }
    inline bool IsVehicle() const { return (m_nFlags & 0xE) == 4; }
    inline bool IsPed() const { return (m_nFlags & 0xE) == 6; }
    inline bool IsDummy() const { return (m_nFlags & 0xE) == 10; }

    CEntity() __asm__("FUN_003c22e0");
    void SetModelIndex(u32 modelIndex) __asm__("FUN_003c2730");
    void SetModelIndexNoCreate(s32 modelIndex) __asm__("FUN_003c2888");
    void AttachToRwObject(RwObject* rwObj) __asm__("FUN_003c2b88");
    void DetachFromRwObject() __asm__("FUN_003c2ca8");
    void DeleteRwObject() __asm__("FUN_003c2d98");
    void UpdateRwFrame() __asm__("FUN_003c3208");
    void UpdateRpHAnim() __asm__("FUN_003c3250");
    bool GetIsOnScreen() __asm__("FUN_003c4318");
    void Render() __asm__("FUN_003c3e58");
    void ProcessLightsForEntity(void) __asm__("FUN_0032e750");

    inline void Teleport(const CVectorPad& pos) {
        void** vtbl = (void**)m_vtable;
        ((void (*)(CEntity*, const CVectorPad*))vtbl[15])(this, &pos);
    }
};

extern "C" {
    void FUN_003a63c8(void* ptr);
}

class CDummy : public CEntity {
public:
    CDummy() __asm__("FUN_003a62f8");
};

#endif /* CENTITY_H */
