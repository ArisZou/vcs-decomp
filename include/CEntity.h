#ifndef CENTITY_H
#define CENTITY_H

#include "CPlaceable.h"
#include "CQuaternion.h"

struct CRect;

struct RwObject {
    u8 type;       // 0x00
    u8 subType;    // 0x01
    u8 flags;      // 0x02
    u8 privateFlags; // 0x03
    u8* parent;    // 0x04 (RwFrame*)
};

struct RwFrame {
    RwObject object;    // 0x00..0x07
    u8 pad08[8];        // 0x08..0x0F (inDirtyListLink)
    CMatrix modelling;  // 0x10..0x4F
    CMatrix ltm;        // 0x50..0x8F
};

struct RwSphere {
    f32 x;              // 0x00
    f32 y;              // 0x04
    f32 z;              // 0x08
    f32 radius;         // 0x0C
};

struct RpHAnimNodeInfo {
    s16 nodeID;         // 0x00
    u8 flags;           // 0x02
    u8 pad03;           // 0x03
    RwFrame* pFrame;    // 0x04
};

struct RpHAnimStdKeyFrame {
    RpHAnimStdKeyFrame* prevFrame; // 0x00
    f32 time;                      // 0x04
    CQuaternion q;                 // 0x08..0x17
    CVector t;                     // 0x18..0x23
};

struct RpHAnimAnimation {
    u32 type;                      // 0x00
    s32 numFrames;                 // 0x04
    s32 flags;                     // 0x08
    f32 duration;                  // 0x0C
    RpHAnimStdKeyFrame* pFrames;   // 0x10
}; // size = 0x14

struct RpHAnimHierarchy {
    s32 flags;                  // 0x00
    s32 numNodes;               // 0x04
    u8 pad08[0x20];             // 0x08..0x27
    CMatrix* pMatrixArray;      // 0x28
    void* pMatrixArrayUnaligned; // 0x2C
    RpHAnimNodeInfo* pNodeInfo; // 0x30
    RwFrame* parentFrame;       // 0x34
    RpHAnimStdKeyFrame currentAnim[1]; // 0x38
};

enum eEntityStatus {
    STATUS_PLAYER = 0,
    STATUS_PLAYER_PLAYBACKFROMBUFFER,
    STATUS_SIMPLE,
    STATUS_PHYSICS,
    STATUS_ABANDONED,
    STATUS_WRECKED,
    STATUS_TRAIN_MOVING,
    STATUS_TRAIN_NOT_MOVING,
    STATUS_FERRY_MOVING,
    STATUS_FERRY_NOT_MOVING,
    STATUS_HELI,
    STATUS_PLANE,
    STATUS_PLAYER_REMOTE,
    STATUS_PLAYER_DISABLED,
    STATUS_GHOST,
};

class CEntity : public CPlaceable {
public:
    RwObject* m_pRwObject;    // 0x50
    union {
        s16 m_n54;            // 0x54
        s16 m_nScanCode;      // 0x54
    };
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
    inline bool IsObject() const { return (m_nFlags & 0xE) == 8; }
    inline bool IsDummy() const { return (m_nFlags & 0xE) == 10; }
    inline bool IsSpecialEntity() const { return (m_nFlags & 0xE) == 0xE; }
    inline s32 GetEntityTypeMask() const { return (s32)(m_nFlags & 0xE); }
    inline bool GetIsStatic() const { return m_bFlag11 || m_bFlag43; }
    inline void SetIsStatic(bool state) { m_bFlag11 = state; }

    CEntity() __asm__("FUN_003c22e0");
    void SetModelIndex(u32 modelIndex) __asm__("FUN_003c2730");
    void SetModelIndexNoCreate(s32 modelIndex) __asm__("FUN_003c2888");
    void CreateRwObject() __asm__("FUN_003c29e8");
    void AttachToRwObject(RwObject* rwObj) __asm__("FUN_003c2b88");
    void DetachFromRwObject() __asm__("FUN_003c2ca8");
    void DeleteRwObject() __asm__("FUN_003c2d98");
    inline void DestroyEntity(s32 flags) {
        typedef void (*DestroyEntityFn)(CEntity*, s32);
        ((DestroyEntityFn)((void**)m_vtable)[0x10 / 4])(this, flags);
    }
    CRect GetBoundRect() __asm__("FUN_003c2ed0");
    void Add() __asm__("FUN_003c44e8");
    void Remove() __asm__("FUN_003c47d8");
    void CleanUpOldReference(CEntity** ref) __asm__("FUN_0036d4f8");
    void CEntity_RegisterReference(CEntity** ref) __asm__("FUN_0036d480");
    void ResolveReferences() __asm__("FUN_0036d548");
    void UpdateRwFrame() __asm__("FUN_003c3208");
    void UpdateRpHAnim() __asm__("FUN_003c3250");
    bool HasPreRenderEffects() __asm__("FUN_003c3290");
    void PreRender() __asm__("FUN_003c35a8");
    bool GetIsTouching(CEntity* other) __asm__("FUN_003c3f58");
    bool GetIsTouching(const CVectorPad& center, f32 radius) __asm__("FUN_003c4170");
    bool HasSpecialModelIndex() __asm__("FUN_003c34d0");
    bool IsVisible() __asm__("FUN_003c42c0");
    bool GetIsOnScreen() __asm__("FUN_003c4318");
    inline bool GetIsATreadable() {
        typedef s32 (*GetIsATreadableFn)(CEntity*);
        return ((GetIsATreadableFn)((void**)m_vtable)[0x60 / 4])(this) != 0;
    }
    f32 GetDistanceFromCentreOfMassToBaseOfModel() __asm__("FUN_003c4b08");
    void Render() __asm__("FUN_003c3e58");
    void ProcessLightsForEntity(void) __asm__("FUN_0032e750");

    inline void Teleport(const CVectorPad& pos) {
        void** vtbl = (void**)m_vtable;
        ((void (*)(CEntity*, const CVectorPad*))vtbl[15])(this, &pos);
    }
    inline void FlagToDestroyWhenNextProcessed() {
        ((void (*)(CEntity*))((void**)m_vtable)[0x54 / 4])(this);
    }
};

extern "C" {
    void FUN_003a63c8(void* ptr);
}

class CDummy : public CEntity {
public:
    CDummy() __asm__("FUN_003a62f8");
    static void* operator new(u32 size) __asm__("FUN_003a63a0");
    static inline void* operator new(u32, void* p) { return p; }
    static void operator delete(void* ptr) __asm__("FUN_003a63c8");
    void Add() __asm__("FUN_003a63f0");
    void Remove() __asm__("FUN_003a6668");
};

#endif /* CENTITY_H */
