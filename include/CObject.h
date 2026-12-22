#ifndef COBJECT_H
#define COBJECT_H

#include "CPhysical.h"

extern "C" {
    void DestroyRwMatrix(void* rwMatrix) __asm__("FUN_002c04c8");
}

class CDummyObject;
class CFire;

enum {
    UNKNOWN_OBJECT = 0,
    GAME_OBJECT = 1,
    MISSION_OBJECT = 2,
    TEMP_OBJECT = 3,
    CUTSCENE_OBJECT = 4,
    CONTROLLED_SUB_OBJECT = 5,
};

struct CObjectPlaceable {
    CMatrix m_matrix;       // 0x00..0x3F
    CMatrix* m_pMatrix;     // 0x40
    void* m_pEntry;         // 0x44
    union {
        struct {
            u64 m_bOwnsMatrix : 1; // 0x48 bit 0
        };
        u64 m_nFlags;       // 0x48..0x4F
    };

    inline ~CObjectPlaceable() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }
};

class CObject : public CPhysical {
public:
    CObjectPlaceable m_objectPlaceable;      // 0x160..0x1AF
    u8 m_aColIndices1[4];                    // 0x1B0..0x1B3
    u8 m_aColIndices2[4];                    // 0x1B4..0x1B7
    CEntity* m_pCurSurface;                  // 0x1B8
    CEntity* m_pCollidingEntity;             // 0x1BC
    CEntity* m_pAttachedTo;                  // 0x1C0
    CFire* m_pFire;                          // 0x1C4
    f32 m_fUprootLimit;                      // 0x1C8
    f32 m_fCollisionDamageMultiplier;        // 0x1CC
    u32 m_nEndOfLifeTime;                    // 0x1D0
    u16 m_nCostValue;                        // 0x1D4
    s16 m_nRefModelIndex;                    // 0x1D6
    s8 m_nBonusValue;                        // 0x1D8
    u8 m_nCollisionDamageEffect;             // 0x1D9
    u8 m_nSpecialCollisionResponseCases;     // 0x1DA
    u8 m_nBeachballBounces;                  // 0x1DB
    u8 ObjectCreatedBy;                      // 0x1DC
    u8 m_nLastWeaponToDamage;                // 0x1DD
    s8 m_nHealth;                            // 0x1DE
    u8 m_nAttachBone;                        // 0x1DF
    union {
        struct {
            u8 m_nDamageEffect0;             // 0x1E0
            u8 m_nDamageEffect1;             // 0x1E1
            u8 m_nPad1E2[6];                 // 0x1E2..0x1E7
        };
        struct {
            u64 m_nPad1E0_16 : 16;
            u64 m_bIsPickup : 1;             // bit 16
            u64 m_bIsPickupInShop : 1;       // bit 17
            u64 m_bIsPickupInShopOutOfStock : 1; // bit 18
            u64 m_bGlassCracked : 1;         // bit 19
            u64 m_bGlassBroken : 1;          // bit 20
            u64 m_bHasBeenDamaged : 1;       // bit 21
            u64 m_bUseVehicleColours : 1;    // bit 22
            u64 m_bIsLightObject : 1;        // bit 23
            u64 m_bIsStreetLight : 1;        // bit 24
            u64 m_bObjFlag25 : 1;            // bit 25
            u64 m_bObjFlag26 : 1;            // bit 26
            u64 m_bObjFlag27 : 1;            // bit 27
            u64 m_bObjFlag28 : 1;            // bit 28
        };
        struct {
            u64 m_nPad1E0_22 : 22;
            u64 m_bCollisionDamaged : 1;     // bit 22 (VCS object damaged flag)
            u64 m_nPad1E0_23_24 : 2;
            u64 m_bCollisionStreetLight : 1; // bit 25 (VCS street-light flag)
            u64 m_nPad1E0_26_63 : 38;
        };
        struct {
            u64 m_nPickupPad16 : 16;
            u64 m_bAmmoCollected : 1;        // bit 17
            u64 m_bPickupObjWithMessage : 1; // bit 18
            u64 m_bOutOfStock : 1;           // bit 19
            u64 m_nPickupPad20_63 : 44;
        };
        u64 m_nObjectFlags;                  // 0x1E0..0x1E7
    };
    u8 m_nPad1E8[8];                         // 0x1E8..0x1EF
    union {
        s32 m_nProjectileParam;              // 0x1F0..0x1F3
        void* m_pAttachTo;                   // 0x1F0..0x1F3 (CCutsceneObject)
    };
    CObject* m_pAttachmentObject;            // 0x1F4..0x1F7 (CCutsceneObject)
    u8 m_nPad1F8[8];                         // 0x1F8..0x1FF
    CVectorPad m_vecCutscenePos;             // 0x200..0x20F (CCutsceneObject)
    CVectorPad m_vecCutsceneAnimMove;        // 0x210..0x21F (CCutsceneObject, sizeof = 0x220)

    static u16 nNoTempObjects __asm__("D_004819E8");
    static f32 fDistToNearestTree __asm__("D_004819EC");

    static void* operator new(u32 sz) __asm__("FUN_00131380");
    static void* operator new(u32 sz, s32 handle) __asm__("FUN_001313a8");
    static void operator delete(void* ptr) __asm__("FUN_001313d0");

    CObject() __asm__("FUN_00130dc8");
    CObject(s32 modelIndex, bool createRW) __asm__("FUN_00130f40");
    CObject(CDummyObject* dummy) __asm__("FUN_00130fe8");
    ~CObject();

    void Init() __asm__("FUN_001313f8");
    bool CanBeDeleted() __asm__("FUN_00131708");
    void ProcessControl() __asm__("FUN_00131748");
    void Render() __asm__("FUN_001320d8");
    CEntity* AttachToEntity(CEntity* entity, CVector* offset, u8 bone) __asm__("FUN_00132198");
    void DetachFromEntity() __asm__("FUN_00132318");
    void UpdateAttach() __asm__("FUN_00132328");
    void DoDamageEffect(CVector* pos, s32 secondary) __asm__("FUN_00132c50");
    void BreakObject() __asm__("FUN_00132e68");
    bool SpecialObjectDamage(f32 amount, bool bFromExplosion) __asm__("FUN_00132f30");
    void ObjectDamage(f32 amount) __asm__("FUN_001330d0");
    void RefModelInfo(s32 modelId) __asm__("FUN_00133258");
    void Teleport(const CVector& vecPos) __asm__("FUN_001332a8");

    static void DeleteAllTempObjects() __asm__("FUN_00133398");
    static void DeleteAllMissionObjects() __asm__("FUN_00133480");
    static void DeleteAllTempObjectsInArea(const CVector& point, f32 fRadius) __asm__("FUN_00133568");
};

class CProjectile : public CObject {
public:
    CProjectile(s32 modelIndex, s32 projectileParam) __asm__("FUN_00261498");
    void Destroy(u32 flags) __asm__("FUN_00261558");
};

bool IsObjectPointerValid(CObject* pObject) __asm__("FUN_001336b0");
bool IsObjectInPool(CObject* pObject) __asm__("FUN_00133700");

#endif /* COBJECT_H */
