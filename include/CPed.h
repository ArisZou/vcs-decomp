#ifndef CPED_H
#define CPED_H

#include "CPhysical.h"
#include "CWeapon.h"

class CVehicle;

struct CPedAttractor {
    u8 m_pad00[0x34];           // 0x00..0x33
    f32 m_fDistanceToCountSeekDone; // 0x34
    f32 m_fAcceptableHeading;   // 0x38
};

class CPed;

struct CPedHostInfo {
    u8 m_pad00[0x08];           // 0x00..0x07
    u32 m_nFlags;               // 0x08..0x0B
    CEntity* m_pTarget;         // 0x0C..0x0F
    u8 m_pad10[0x18];           // 0x10..0x27
    void** m_vtable;            // 0x28

    inline void SetPartner(CPed* self, CPed* partner, s32 arg) {
        ((void (*)(CPedHostInfo*, CPed*, CPed*, s32))m_vtable[6])(this, self, partner, arg);
    }
};

struct CAnimBlendAssociation {
    u8 m_pad00[0x08];           // 0x00..0x07
    u32 m_nFlags;               // 0x08..0x0B
    u8 m_pad0C[0x04];           // 0x0C..0x0F
    f32 m_fBlendAmount;         // 0x10..0x13
    u8 m_pad14[0x10];           // 0x14..0x23
    f32 m_fBlendDelta;          // 0x24..0x27
};

class CPed : public CPhysical {
public:
    u8 m_pad160[0x68];          // 0x160..0x1C7
    u64 m_nPedFlags0;           // 0x1C8..0x1CF
    union {
        u64 m_nPedFlags;        // 0x1D0..0x1D7
        struct {
            u64 m_nPedFlagsPad0_45 : 46;
            u64 bDonePositionOutOfCollision : 1; // 0x1D0 bit 46
            u64 m_nPedFlagsPad47_61 : 15;
            u64 bStayInArea : 1;                 // 0x1D0 bit 62 (0x4000000000000000)
            u64 m_nPedFlagsPad63 : 1;
        };
    };
    union {
        u64 m_nPedFlags2;       // 0x1D8..0x1DF
        struct {
            u64 m_nPedFlags2Pad0_3 : 4;
            u64 bMoveAreaFlag : 1;               // 0x1D8 bit 4 (0x10)
            u64 bHitMoveArea : 1;                // 0x1D8 bit 5 (0x20)
            u64 m_nPedFlags2Pad6_63 : 58;
        };
    };
    u8 m_pad1E0[0xA0];          // 0x1E0..0x27F
    s32 m_prevObjective;        // 0x280..0x283
    u8 m_pad284[0x0C];          // 0x284..0x28F
    CVectorPad m_nextRoutePointPos; // 0x290..0x29F
    f32 m_attractorHeading;     // 0x2A0..0x2A3
    CPed* m_leader;             // 0x2A4
    s32 m_pedFormation;         // 0x2A8..0x2AB
    u8 m_pad2AC[0x1D4];         // 0x2AC..0x47F
    CVehicle* m_pMyVehicle;     // 0x480
    union {
        CVehicle* m_pLastVehicle;   // 0x484
        CVehicle* m_carInObjective; // 0x484
    };
    u8 m_pad488[0x5C];          // 0x488..0x4E3
    f32 m_fHealth;              // 0x4E4
    f32 m_fArmour;              // 0x4E8
    u8 m_pad4EC[0x28];          // 0x4EC..0x513
    CEntity* m_pCurrentPhysSurface; // 0x514..0x517
    u8 m_pad518[0x1C];          // 0x518..0x533
    f32 m_acceptableHeadingOffset; // 0x534..0x537
    u8 m_pad538[4];             // 0x538..0x53B
    CPedAttractor* m_attractor; // 0x53C..0x53F
    u8 m_pad540[0x10];          // 0x540..0x54F
    s32 m_nPedType;             // 0x550..0x553
    u8 m_pad554[0x20];          // 0x554..0x573
    CWeapon m_Weapons[10];      // 0x574..0x68B
    u8 m_pad68C[0x28];          // 0x68C..0x6B3
    CEntity* m_pSeekTarget;     // 0x6B4..0x6B7
    u8 m_pad6B8[0x08];          // 0x6B8..0x6BF
    u32 m_leaveCarTimer;        // 0x6C0
    u8 m_pad6C4[0x10];          // 0x6C4..0x6D3
    u32 m_nShootTimer;          // 0x6D4..0x6D7
    u8 m_pad6D8[4];             // 0x6D8..0x6DB
    u32 m_objectiveTimer;       // 0x6DC..0x6DF
    u8 m_pad6E0[0xA9];          // 0x6E0..0x788
    s8 m_nActiveWeaponSlot;     // 0x789
    u8 m_pad78A[0x86];          // 0x78A..0x80F
    f32 m_distanceToCountSeekDone; // 0x810..0x813
    u8 m_pad814[0x0C];          // 0x814..0x81F
    CEntity* m_pPointGunAt;     // 0x820..0x823
    u8 m_pad824[0x0C];          // 0x824..0x82F
    f32 m_fSprintStamina;       // 0x830
    u8 m_pad834[0x0C];          // 0x834..0x83F
    CVectorPad m_vecSpotToGuard; // 0x840..0x84F
    f32 m_radiusToGuard;        // 0x850..0x853
    u8 m_pad854[4];             // 0x854..0x857
    CEntity* m_attachedTo;      // 0x858..0x85B
    u8 m_pad85C[0x44];          // 0x85C..0x89F
    CPed* m_pedInObjective;     // 0x8A0..0x8A3
    s32 m_objective;            // 0x8A4..0x8A7
    u8 m_pad8A8[0x0C];          // 0x8A8..0x8B3
    f32 m_fAreaMinX;            // 0x8B4
    f32 m_fAreaMinY;            // 0x8B8
    f32 m_fAreaMaxX;            // 0x8BC
    f32 m_fAreaMaxY;            // 0x8C0
    s32 m_nPedState;            // 0x8C4..0x8C7
    u8 m_pad8C8[0x08];          // 0x8C8..0x8CF
    s32 m_nWaitTimer;           // 0x8D0..0x8D3
    s32 m_nMoveState;           // 0x8D4..0x8D7
    u8 m_pad8D8[0x08];          // 0x8D8..0x8DF
    f32 m_fRotationCur;         // 0x8E0..0x8E3
    u8 m_pad8E4[0x0E];          // 0x8E4..0x8F1
    u16 m_vehDoor;              // 0x8F2..0x8F3
    s32 CharCreatedBy;          // 0x8F4..0x8F7
    u8 m_pad8F8[0x370];         // 0x8F8..0xC67
    f32 m_fMaxBreath;           // 0xC68
    u8 m_padC6C[0x64];          // 0xC6C..0xCCF
    f32 m_fBreath;              // 0xCD0

    inline CWeapon* GetWeapon() {
        return &m_Weapons[m_nActiveWeaponSlot];
    }

    inline CPedHostInfo* GetPedHostInfo() {
        return ((CPedHostInfo* (*)(CPed*))((void**)m_vtable)[28])(this);
    }

    inline void SetWeaponLockOnTarget(CEntity* target) {
        ((void (*)(CPed*, CEntity*))((void**)m_vtable)[31])(this, target);
    }

    bool PositionPedOutOfCollision();
    bool PositionPedOutOfCollisionFallback();
    bool PositionAnyPedOutOfCollision();
    bool WarpPedToNearLeaderOffScreen();
    bool WarpPedToNearEntityOffScreen(CEntity* warpTo);
    void SetObjective(s32 newObj);
    void SetObjective(s32 newObj, void* entity);
    void SetObjective(s32 newObj, const CVectorPad& dest, f32 safeDist);
    void SetObjective(s32 newObj, const CVectorPad& dest);
    void ClearObjective();
};

class CPlayerPed : public CPed {
public:
};

#endif /* CPED_H */
