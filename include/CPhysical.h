#ifndef CPHYSICAL_H
#define CPHYSICAL_H

#include "CEntity.h"
#include "CPtrList.h"

enum {
    PHYSICAL_MAX_COLLISIONRECORDS = 6
};

struct CColPoint;

class CPhysical : public CEntity {
public:
    s32 m_audioEntityId;                        // 0x60
    f32 m_phys_unused1;                         // 0x64
    u32 m_nLastTimeCollided;                    // 0x68
    u32 m_nPad6C;                               // 0x6C
    CVectorPad m_vecMoveSpeed;                  // 0x70
    CVectorPad m_vecTurnSpeed;                  // 0x80
    CVectorPad m_vecMoveFriction;               // 0x90
    CVectorPad m_vecTurnFriction;               // 0xA0
    CVectorPad m_vecMoveSpeedAvg;               // 0xB0
    CVectorPad m_vecTurnSpeedAvg;               // 0xC0 (CentreOfMass in VCS vehicles)
    f32 m_fMass;                                // 0xD0
    f32 m_fTurnMass;                            // 0xD4
    f32 m_fForceMultiplier;                     // 0xD8
    f32 m_fAirResistance;                       // 0xDC
    f32 m_fElasticity;                          // 0xE0
    CEntryInfoNode* m_pEntryInfoList;           // 0xE4
    union {
        CPtrNodeDoubleLink* m_pMovingListNode;  // 0xE8 (low 32 bits)
        u64 m_nPhysicalFlags;                   // 0xE8 (64-bit flags, low 32 bits hold moving list node)
        struct {
            u64 m_nPhysicalFlagsPad0_31 : 32;
            u64 m_bIsHeavy : 1;                 // 0xE8 bit 32
            u64 m_bAffectedByGravity : 1;       // 0xE8 bit 33
            u64 m_bInfiniteMass : 1;            // 0xE8 bit 34
            u64 m_phy_flagA08 : 1;              // 0xE8 bit 35
            u64 m_nPhysicalFlagsPad36_39 : 4;
            u64 m_bIsInWater : 1;               // 0xE8 bit 40
            u64 m_nPhysicalFlagsPad41_43 : 3;
            u64 bSkipLineCol : 1;               // 0xE8 bit 44
            u64 m_nPhysicalFlagsPad45 : 1;
            u64 m_bIsVehicleBeingShifted : 1;   // 0xE8 bit 46
            u64 m_bJustCheckCollision : 1;      // 0xE8 bit 47
            u64 m_nPhysicalFlagsPad48_57 : 10;
            u64 m_bTouchingWater : 1;           // 0xE8 bit 58 (used by cBuoyancy::ProcessBuoyancy)
            u64 m_nPhysicalFlagsPad59_63 : 5;
        };
    };
    CEntity* m_aCollisionRecords[PHYSICAL_MAX_COLLISIONRECORDS]; // 0xF0..0x107
    f32 m_fDistanceTravelled;                   // 0x108
    f32 m_fDamageImpulse;                       // 0x10C
    f32 m_fBuoyancy;                            // 0x110 (init -1.0f in ctor!)
    u8 m_pad114[0x0C];                          // 0x114..0x11F
    CVectorPad m_vecCentreOfMass;               // 0x120 (damage normal on VCS vehicles)
    inline CVectorPad& DamageNormal() { return m_vecCentreOfMass; }
    inline const CVectorPad& DamageNormal() const { return m_vecCentreOfMass; }
    union {
        u64 m_nPhysicalFlags2;                  // 0x130?
        struct {
            u16 m_nPhysicalFlags130;            // 0x130..0x131
            s16 m_nDamagePieceType;             // 0x132..0x133
            u8 m_phys_unused2;                  // 0x134
            u8 m_nStaticFrames;                 // 0x135
            u8 m_nCollisionRecords;             // 0x136
            u8 m_nSurfaceTouched;               // 0x137
        };
    };
    s8 m_nZoneLevel;                            // 0x138
    u8 m_nPad139[0x07];                         // 0x139..0x13F
    CVectorPad m_vecFrictionMoveSpeed;          // 0x140..0x14F (linear move speed in VCS)
    union {
        u8 m_nPad150[0x10];                     // 0x150..0x15F
        struct {
            CEntity* m_pDamageEntity;           // 0x150..0x153
            u8 m_nUnk154;                       // 0x154
            u8 m_pad155[3];                     // 0x155..0x157
            f32 m_fPercentSubmerged;            // 0x158..0x15B
            u8 m_pad15C[4];                     // 0x15C..0x15F
        };
    };

    inline CVectorPad& CentreOfMass() { return m_vecTurnSpeedAvg; }
    inline CVectorPad GetSpeed(const CVectorPad& point) const {
        return CrossProduct(m_vecMoveSpeed + m_vecMoveFriction, point) + m_vecFrictionMoveSpeed + m_vecTurnSpeed;
    }

    inline void ApplyMoveSpeed() {
        typedef void (*ApplyFn)(CPhysical*);
        ((ApplyFn)((void**)m_vtable)[0x64 / 4])(this);
    }
    inline void ApplyTurnSpeed() {
        typedef void (*ApplyFn)(CPhysical*);
        ((ApplyFn)((void**)m_vtable)[0x68 / 4])(this);
    }

    CPhysical() __asm__("FUN_00346d08");
    void Destroy(s32 inChrg) __asm__("FUN_003470f0");
    CRect GetBoundRect() __asm__("FUN_003471d8");
    void Add() __asm__("FUN_00347348");
    void Remove() __asm__("FUN_00347660");
    void RemoveAndAdd() __asm__("FUN_00347740");
    void AddToMovingList() __asm__("FUN_00347c28");
    void RemoveFromMovingList() __asm__("FUN_00347ca0");
    s32 CheckCollision() __asm__("FUN_0034a220");
    s32 CheckCollision_SimpleCar() __asm__("FUN_0034a2b8");
    s32 ProcessCollisionSectorList_SimpleCar(CSector* sector) __asm__("FUN_00354dd8");
    s32 ProcessEntityCollision(CEntity* ent, CColPoint* colPoints) __asm__("FUN_00355d28");
    static void PlacePhysicalRelativeToOtherPhysical(CPhysical* other, CPhysical* phys, const CVector* localPos) __asm__("FUN_00355f10");
    void SetFrictionMoveSpeed(f32 x, f32 y, f32 z) __asm__("FUN_00356288");
    void SetFrictionMoveSpeed(const CVectorPad& speed) __asm__("FUN_003562c0");
    void RemoveRefsToEntity(CEntity* entity) __asm__("FUN_00355e68");
    void CPhysical_ApplyMoveForce(f32 jx, f32 jy, f32 jz) __asm__("FUN_00347d20");
    void CPhysical_ApplyTurnForce(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz) __asm__("FUN_00347e78");
    void ApplyMoveSpeedBase() __asm__("FUN_00348098");
    void ApplyTurnSpeedBase() __asm__("func_0034AAB0");
    void ApplyGravity() __asm__("FUN_00348128");
    void ApplyFriction() __asm__("FUN_00348538");
    void ApplyAirResistance() __asm__("FUN_00348628");
    void ApplyFrictionMoveForce(f32 jx, f32 jy, f32 jz) __asm__("FUN_00348790");
    void ApplyFrictionTurnForce(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz) __asm__("FUN_00348808");
    void ProcessControl() __asm__("FUN_00348988");
    void ProcessCollision() __asm__("FUN_0034a350");
    void ProcessShift() __asm__("FUN_00348d40");
    s32 ProcessBuoyancy() __asm__("FUN_003563d0");
    void AddCollisionRecord(CEntity* ent) __asm__("FUN_0034a930");
    bool GetHasCollidedWith(CEntity* ent) __asm__("FUN_0034aa58");
    bool ApplyCollision(CColPoint& colPoint, f32& impulse) __asm__("FUN_0034ac70");
    bool ApplyCollision(CPhysical* other, CColPoint& colPoint, f32& impulseA, f32& impulseB) __asm__("FUN_0034b128");
    bool ApplyCollisionAlt(CEntity* other, CColPoint& colPoint, f32& impulse, CVectorPad& moveSpeed, CVectorPad& turnSpeed) __asm__("FUN_0034d670");
    bool ApplyFriction(f32 adhesiveLimit, CColPoint& colPoint) __asm__("FUN_0034e770");
    bool ApplyFriction(CPhysical* other, f32 adhesiveLimit, CColPoint& colPoint) __asm__("FUN_0034ec18");
    void ProcessSpecialCarCollision(f32 mult, CPhysical* other, CColPoint* colPoint) __asm__("FUN_0034fbb8");
    bool ApplySpringCollision(f32 springConst, f32 springRatio, f32 bias, CVectorPad& springDir, CVectorPad& point, f32& impulse) __asm__("FUN_0034e0e8");
    bool ApplySpringCollisionAlt(f32 springConst, f32 springRatio, f32 bias, CVectorPad& springDir, CVectorPad& point, CVectorPad& forceDir, f32& impulse) __asm__("FUN_0034e1d8");
    bool ApplySpringDampening(f32 damping, f32 dampingLimit, CVectorPad& springDir, CVectorPad& point, CVectorPad& speed) __asm__("FUN_0034e348");
    s32 ProcessCollisionSectorList(CPtrListDoubleLink* sectorLists) __asm__("FUN_0034fd60");
    s32 ProcessShiftSectorList(CPtrListDoubleLink* sectorLists) __asm__("FUN_003537e0");
};

#endif /* CPHYSICAL_H */
