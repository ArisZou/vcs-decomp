#ifndef CPED_H
#define CPED_H

#include "CPhysical.h"
#include "CWeapon.h"
#include "CWanted.h"

class CVehicle;
class CFire;
class CPed;
struct CPedAttractor;
struct C2dEffect;

enum ePedAttractorType {
    ATTRACTOR_ATM = 0,
    ATTRACTOR_SEAT,
    ATTRACTOR_STOP,
    ATTRACTOR_PIZZA,
    ATTRACTOR_SHELTER,
    ATTRACTOR_ICECREAM
};

struct CPedAttractorQueue {
    CPed** m_begin;             // 0x00
    CPed** m_end;               // 0x04
    u32 m_pad08;                // 0x08
    CPed** m_capacity;          // 0x0C
};

struct CPedAttractorVector {
    CPedAttractor** m_begin;    // 0x00
    CPedAttractor** m_end;      // 0x04
    u32 m_pad08;                // 0x08
    CPedAttractor** m_capacity; // 0x0C
};

struct CPedAttractorManager {
    CPedAttractorVector m_seatAttractors;     // 0x00
    CPedAttractorVector m_atmAttractors;      // 0x10
    CPedAttractorVector m_stopAttractors;     // 0x20
    CPedAttractorVector m_pizzaAttractors;    // 0x30
    CPedAttractorVector m_shelterAttractors;  // 0x40
    CPedAttractorVector m_iceCreamAttractors; // 0x50
};

struct CPedAttractor {
    C2dEffect* m_pEffect;                   // 0x00
    CPedAttractorQueue m_approachingQueue;  // 0x04
    CPedAttractorQueue m_waitingQueue;      // 0x14
    s32 m_nMaxPedsInAttractor;              // 0x24
    f32 m_fQueueDistance;                   // 0x28
    f32 m_fTimeInWaitQueue;                 // 0x2C
    f32 m_fTimeInApproachingQueue;          // 0x30
    f32 m_fDistanceToCountSeekDone;         // 0x34
    f32 m_fAcceptableHeading;               // 0x38
    f32 m_fMaxPositionDisplacement;         // 0x3C
    f32 m_fMaxHeadingDisplacement;          // 0x40
    u8 m_pad44[0x0C];                       // 0x44..0x4F
    CVectorPad m_vecEffectPos;              // 0x50..0x5F
    CVectorPad m_vecQueueDir;               // 0x60..0x6F
    CVectorPad m_vecUseDir;                 // 0x70..0x7F
    void** m_vtable;                        // 0x80

    inline f32 GetHeadOfQueueWaitTime() {
        return ((f32 (*)(CPedAttractor*))m_vtable[2])(this);
    }

    inline s32 IsAtHeadOfQueue(CPed* pPed) {
        return ((s32 (*)(CPedAttractor*, CPed*))m_vtable[6])(this, pPed);
    }
};

struct CPedType {
    u32 m_nFlag;    // 0x00
    u32 m_nThreats; // 0x04
    u32 m_nAvoid;   // 0x08
};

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

struct CAnimBlendSequence;

struct CAnimBlendHierarchy {
    CAnimBlendSequence* m_pSequences; // 0x00..0x03
    u8 m_pad04[0x1C];           // 0x04..0x1F
    f32 m_fTotalTime;           // 0x20..0x23
};

enum eAnimBlendAssociationFlags {
    ASSOC_RUNNING = 1,
    ASSOC_REPEAT = 2,
    ASSOC_DELETEFADEDOUT = 4,
    ASSOC_FADEOUTWHENDONE = 8,
    ASSOC_PARTIAL = 0x10,
    ASSOC_MOVEMENT = 0x20,
    ASSOC_HAS_TRANSLATION = 0x40,
    ASSOC_HAS_X_TRANSLATION = 0x80,
    ASSOC_WALK = 0x100,
    ASSOC_IDLE = 0x200,
    ASSOC_NOWALK = 0x400,
    ASSOC_BLOCK = 0x800,
    ASSOC_FRONTAL = 0x1000,
    ASSOC_DRIVING = 0x2000,
};

struct CAnimBlendAssociation {
    u8 m_pad00[0x08];           // 0x00..0x07
    u32 m_nFlags;               // 0x08..0x0B
    u8 m_pad0C[0x04];           // 0x0C..0x0F
    f32 m_fBlendAmount;         // 0x10..0x13
    u8 m_pad14[0x0C];           // 0x14..0x1F
    CAnimBlendHierarchy* m_pHierarchy; // 0x20..0x23
    f32 m_fBlendDelta;          // 0x24..0x27
    f32 m_fCurrentTime;         // 0x28..0x2B
    f32 m_fSpeed;               // 0x2C..0x2F
    s16 m_nAnimId;              // 0x30..0x31
    s16 m_nAnimFlags;           // 0x32..0x33

    inline f32 GetProgress() const {
        return m_fCurrentTime / m_pHierarchy->m_fTotalTime;
    }
};

struct CPedIK {
    u8 m_pad00[0x14];            // 0x00..0x13

    void GetComponentPosition(CVectorPad& outPos, s32 bone) __asm__("FUN_002edcd8");
};

struct CPedNearObjectState {
    u8 m_pad00[0x40];            // 0x00..0x3F
    f32 m_fPosX;                 // 0x40
    f32 m_fPosY;                 // 0x44
    f32 m_fPosZ;                 // 0x48
    u8 m_pad4C[0xB4 - 0x4C];     // 0x4C..0xB3
    u8 m_nType;                  // 0xB4
};

struct CPedNearObject {
    u8 m_pad00[4];               // 0x00..0x03
    u8 m_nUnk04;                 // 0x04
    u8 m_pad05[0x0A - 0x05];     // 0x05..0x09
    u8 m_nId[4];                 // 0x0A..0x0D (unaligned)
    u8 m_pad0E[0x78 - 0x0E];     // 0x0E..0x77
    CPedNearObjectState* m_pState; // 0x78
};

struct CPedBoneNodeInfo {
    u8 m_pad00[0x14];           // 0x00..0x13
    s32 m_nBoneId;              // 0x14..0x17
};

struct CPedStats {
    u8 m_pad00[0x16];           // 0x00..0x15
    s8 m_fear;                  // 0x16
    s8 m_temper;                // 0x17
};

// Per-player squad/slot entry stored in a CPlayerPed's data block.
struct CPlayerPedDataSlot {
    CVectorPad m_vecPos;        // 0x00..0x0F (data 0x17D0 + i * 0x20)
    CEntity* m_pEntity;         // 0x10..0x13
    u32 m_nFlags;               // 0x14..0x17 (data 0x17E4)
    u8 m_pad18[8];              // 0x18..0x1F
};

// Extra data block allocated for each CPlayerPed (at CPed::m_nUnkCEC).
struct CPlayerPedData {
    u8 m_pad00[0x17D0];                 // 0x0000..0x17CF
    CPlayerPedDataSlot m_aSlots[6];     // 0x17D0..0x188F
};

class CPed : public CPhysical {
public:
    u8 m_pad160[0x68];          // 0x160..0x1C7
    union {
        u64 m_nPedFlags0;       // 0x1C8..0x1CF
        struct {
            u64 bIsStanding : 1;        // 0x1C8 bit 0
            u64 m_nPedFlags0Pad1_29 : 29;
            u64 bDrawLast : 1;          // 0x1C8 bit 30
            u64 m_nPedFlags0Pad31_41 : 11;
            u64 bBeingChasedByPolice : 1; // 0x1C8 bit 42 (0x40000000000)
            u64 m_nPedFlags0Pad43_44 : 2;
            u64 bIsDucking : 1;         // 0x1C8 bit 45 (0x200000000000)
            u64 m_nPedFlags0Pad46_49 : 4;
            u64 bDontDragMeOutCar : 1;  // 0x1C8 bit 50 (0x4000000000000)
            u64 m_nPedFlags0Pad51_59 : 9;
            u64 bOnBoat : 1;            // 0x1C8 bit 60 (0x1000000000000000)
            u64 m_nPedFlags0Pad61_63 : 3;
        };
    };
    union {
        u64 m_nPedFlags;        // 0x1D0..0x1D7
        struct {
            u64 bKnockedUpIntoAir : 1;            // 0x1D0 bit 0
            u64 m_nPedFlagsPad1_3 : 3;
            u64 bTryingToReachDryLand : 1;       // 0x1D0 bit 4 (0x10)
            u64 m_nPedFlagsPad5_6 : 2;
            u64 bChrisCriminal : 1;              // 0x1D0 bit 7 (0x80)
            u64 m_nPedFlagsPad8_9 : 2;
            u64 bVehExitWillBeInstant : 1;       // 0x1D0 bit 10 (0x400)
            u64 m_nPedFlagsPad11_15 : 5;
            u64 bHasAlreadyUsedAttractor : 1;    // 0x1D0 bit 16
            u64 m_nPedFlagsPad17_41 : 25;
            u64 bKnockedOffBike : 1;              // 0x1D0 bit 42
            u64 m_nPedFlagsPad43_45 : 3;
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
    u8 m_pad1E0[0x10];          // 0x1E0..0x1EF
    s32 m_nAnimSeatModelIndex;  // 0x1F0..0x1F3
    u8 m_pad1F4[0x0C];          // 0x1F4..0x1FF
    CMatrix m_animMatrix;       // 0x200..0x23F
    u8 m_pad240[0x20];          // 0x240..0x25F
    CVectorPad m_vecAnimPos;    // 0x260..0x26F
    s32 m_nAnimPosMode;         // 0x270..0x273
    u8 m_pad274[4];             // 0x274..0x277
    f32 m_fAnimPosSpeed;        // 0x278..0x27B
    u8 m_pad27C[4];             // 0x27C..0x27F
    s32 m_prevObjective;        // 0x280..0x283
    u8 m_pad284[0x0C];          // 0x284..0x28F
    CVectorPad m_nextRoutePointPos; // 0x290..0x29F
    f32 m_attractorHeading;     // 0x2A0..0x2A3
    CPed* m_leader;             // 0x2A4
    s32 m_pedFormation;         // 0x2A8..0x2AB
    u32 m_fearFlags;            // 0x2AC..0x2AF
    u8 m_pad2B0[0x24];          // 0x2B0..0x2D3
    CPedBoneNodeInfo* m_pBoneNodeInfo; // 0x2D4..0x2D7
    u8 m_pad2D8[0x30];          // 0x2D8..0x307
    s32 m_animGroup;            // 0x308..0x30B
    CAnimBlendAssociation* m_pVehicleAnim; // 0x30C..0x30F
    u8 m_pad310[0x08];          // 0x310..0x317
    CVectorPad m_vecAnimMoveDelta; // 0x318..0x327
    u8 m_pad328[0x08];          // 0x328..0x32F
    CPedIK m_pedIK;             // 0x330..0x343
    u8 m_pad344[0x480 - 0x344]; // 0x344..0x47F
    CVehicle* m_pMyVehicle;     // 0x480
    union {
        CVehicle* m_pLastVehicle;   // 0x484
        CVehicle* m_carInObjective; // 0x484
    };
    u8 m_pad488[0x5C];          // 0x488..0x4E3
    f32 m_fHealth;              // 0x4E4
    f32 m_fArmour;              // 0x4E8
    u8 m_pad4EC[0x0C];          // 0x4EC..0x4F7
    f32 m_fSprintEnergy;        // 0x4F8..0x4FB
    u8 m_pad4FC[0x18];          // 0x4FC..0x513
    CEntity* m_pCurrentPhysSurface; // 0x514..0x517
    u8 m_pad518[0x18];          // 0x518..0x52F
    CEntity* m_pCurSurface;     // 0x530..0x533
    f32 m_acceptableHeadingOffset; // 0x534..0x537
    u8 m_pad538[4];             // 0x538..0x53B
    CPedAttractor* m_attractor; // 0x53C..0x53F
    s32 m_positionInQueue;      // 0x540..0x543
    u8 m_pad544[0x0C];          // 0x544..0x54F
    s32 m_nPedType;             // 0x550..0x553
    void* m_pedStats;           // 0x554..0x557
    u32 m_fleeTimer;            // 0x558..0x55B
    u8 m_pad55C[0x18];          // 0x55C..0x573
    CWeapon m_Weapons[10];      // 0x574..0x68B
    u8 m_pad68C[0x24];          // 0x68C..0x6AF
    CFire* m_pFire;             // 0x6B0..0x6B3
    CEntity* m_pSeekTarget;     // 0x6B4..0x6B7
    u8 m_pad6B8[0x08];          // 0x6B8..0x6BF
    u32 m_leaveCarTimer;        // 0x6C0
    u8 m_pad6C4[0x04];          // 0x6C4..0x6C7
    u32 m_lookTimer;            // 0x6C8..0x6CB
    u8 m_pad6CC[0x04];          // 0x6CC..0x6CF
    u32 m_attackTimer;          // 0x6D0..0x6D3
    u32 m_nShootTimer;          // 0x6D4..0x6D7
    u32 m_carJackTimer;         // 0x6D8..0x6DB
    u32 m_objectiveTimer;       // 0x6DC..0x6DF
    u32 m_duckTimer;            // 0x6E0..0x6E3
    u32 m_duckAndCoverTimer;    // 0x6E4..0x6E7
    u32 m_nDeathTime;           // 0x6E8..0x6EB
    u8 m_pad6EC[0x6F8 - 0x6EC]; // 0x6EC..0x6F7
    CPed* m_apNearPeds[10];     // 0x6F8..0x71F
    CPedNearObject* m_apNearObjects[10]; // 0x720..0x747
    u8 m_pad748[0x760 - 0x748]; // 0x748..0x75F
    f32 m_attachRotStep;        // 0x760..0x763
    u8 m_pad764[0x778 - 0x764]; // 0x764..0x777
    u16 m_nNumNearObjects;      // 0x778..0x779
    u16 m_nNumNearPeds;         // 0x77A..0x77B
    u8 m_pad77C[0x780 - 0x77C]; // 0x77C..0x77F
    u16 m_attachType;           // 0x780..0x781
    u8 m_pad782[0x788 - 0x782]; // 0x782..0x787
    s8 m_nPrevWeaponSlot;       // 0x788
    s8 m_nActiveWeaponSlot;     // 0x789
    u8 m_nPathDir;              // 0x78A
    u8 m_pad78B;                // 0x78B
    s16 m_nWeaponSkill;         // 0x78C..0x78D
    u8 m_nWeaponAccuracy;       // 0x78E
    u8 m_pad78F[0x794 - 0x78F]; // 0x78F..0x793
    f32 m_fTargetMoveSpeedX;    // 0x794..0x797
    f32 m_fTargetMoveSpeedY;    // 0x798..0x79B
    u8 m_pad79C[0x810 - 0x79C]; // 0x79C..0x80F
    f32 m_distanceToCountSeekDone; // 0x810..0x813
    u8 m_pad814[0x08];          // 0x814..0x81B
    u32 m_nPedStateTimer;       // 0x81C..0x81F
    CEntity* m_pPointGunAt;     // 0x820..0x823
    u8 m_pad824[0x0C];          // 0x824..0x82F
    f32 m_fSprintStamina;       // 0x830
    u8 m_pad834[0x0C];          // 0x834..0x83F
    CVectorPad m_vecSpotToGuard; // 0x840..0x84F
    f32 m_radiusToGuard;        // 0x850..0x853
    CEntity* m_pCollidingEntity; // 0x854..0x857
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
    s32 m_nLastPedState;        // 0x8C8..0x8CB
    s32 m_nWaitState;           // 0x8CC..0x8CF
    u32 m_nWaitTimer;           // 0x8D0..0x8D3
    s32 m_nMoveState;           // 0x8D4..0x8D7
    u8 m_pad8D8[0x08];          // 0x8D8..0x8DF
    f32 m_fRotationCur;         // 0x8E0..0x8E3
    f32 m_fRotationDest;        // 0x8E4..0x8E7
    f32 m_headingRate;          // 0x8E8..0x8EB
    u8 m_pad8EC[0x06];          // 0x8EC..0x8F1
    u16 m_vehDoor;              // 0x8F2..0x8F3
    s32 CharCreatedBy;          // 0x8F4..0x8F7
    u8 m_pad8F8[8];             // 0x8F8..0x8FF
    s32 m_nUnk900;              // 0x900..0x903
    f32 m_fUnk904;              // 0x904..0x907
    union {
        s32 m_nUnk908;          // 0x908..0x90B
        s32 m_bIsInPursuit;     // 0x908 (CCopPed pursuit flag)
    };
    s32 m_nUnk90C;              // 0x90C..0x90F
    s32 m_nUnk910;              // 0x910..0x913
    s32 m_nUnk914;              // 0x914..0x917
    union {
        struct {
            u8 m_nCurrentCops;  // 0x918
            u8 m_nMaxCops;      // 0x919
            u8 m_pad91A;        // 0x91A
            s8 m_nUnk91B;       // 0x91B
        };
        u32 m_nCopsState;       // 0x918..0x91B
    };
    s32 m_nUnk91C;              // 0x91C..0x91F
    s32 m_nWantedLevel;         // 0x920..0x923
    union {
        s32 m_nMinWantedLevel;  // 0x924..0x927 (legacy name in multiplayer)
        f32 m_fUnk924;          // 0x924..0x927
    };
    s32 m_nUnk928;              // 0x928..0x92B
    s32 m_nUnk92C;              // 0x92C..0x92F
    s32 m_nUnk930;              // 0x930..0x933
    s32 m_nUnk934;              // 0x934..0x937
    s32 m_nUnk938;              // 0x938..0x93B
    u32 m_nUnk93C;              // 0x93C..0x93F
    s32 m_nUnk940;              // 0x940..0x943
    s32 m_nUnk944;              // 0x944..0x947
    u8 m_nUnk948;               // 0x948
    u8 m_pad949[0x2E7];         // 0x949..0xC2F
    union {
        CPed* m_apUnkC30[13];       // 0xC30..0xC63
        struct {
            CPed* m_apUnkC30Items[12]; // 0xC30..0xC5F
            CPed* m_pArrestingCop;     // 0xC60..0xC63
        };
    };
    f32 m_fMoveSpeed;           // 0xC64..0xC67
    f32 m_fMaxBreath;           // 0xC68
    u8 m_padC6C[0x44];          // 0xC6C..0xCAF
    f32 m_fMaxVerticalCamAngle; // 0xCB0
    f32 m_fMinVerticalCamAngle; // 0xCB4
    u8 m_padCB8[0x10];          // 0xCB8..0xCC7
    union {
        u64 m_nPlayerFlagsCC8;  // 0xCC8..0xCCF
        struct {
            s8 m_nChosenWeapon; // 0xCC8
            u8 m_bPadCC9;       // 0xCC9
            u8 m_nDrunkenness;  // 0xCCA
            u8 m_nFadeDrunkenness; // 0xCCB
            u32 m_nPlayerFlagsHigh; // 0xCCC..0xCCF
        };
        struct {
            u64 m_nPadCC8_43 : 44;
            u64 m_bCanBeDamaged : 1; // 0xCC8 bit 44
            u64 m_nPadCC8_45_63 : 19;
        };
    };
    f32 m_fBreath;              // 0xCD0
    u8 m_padCD4[0x18];          // 0xCD4..0xCEB
    union {
        s32 m_nUnkCEC;          // 0xCEC..0xCEF
        CPlayerPedData* m_pPlayerData; // 0xCEC..0xCEF (CPlayerPed)
    };
    u8 m_padCF0[0x22];          // 0xCF0..0xD11
    u8 m_nPlayerFlagsD12;       // 0xD12
    u8 m_padD13[0x0D];          // 0xD13..0xD1F

    inline CWeapon* GetWeapon() {
        return &m_Weapons[m_nActiveWeaponSlot];
    }

    inline CWanted* GetWanted() {
        return reinterpret_cast<CWanted*>(&m_nUnk900);
    }

    inline bool DyingOrDead() const {
        return m_nPedState == 0x39 || m_nPedState == 0x3A;
    }

    inline CPedHostInfo* GetPedHostInfo() {
        return ((CPedHostInfo* (*)(CPed*))((void**)m_vtable)[28])(this);
    }

    inline void SetWeaponLockOnTarget(CEntity* target) {
        ((void (*)(CPed*, CEntity*))((void**)m_vtable)[31])(this, target);
    }

    inline void SetMoveAnim(s32 arg = 0) {
        ((void (*)(CPed*, s32))((void**)m_vtable)[32])(this, arg);
    }

    s32 IsPlayer() __asm__("FUN_0020c310");
    bool InflictDamage(CEntity* attacker, s32 weaponType, f32 damage, s32 piece,
                       s32 localDir, s32 arg6) __asm__("FUN_001d7940");
    bool CheckIfInTheAir() __asm__("FUN_00202ad0");
    void PositionAttachedPed() __asm__("FUN_00213fb8");
    static s32 IsExitPosClear(CPhysical* phys, CVehicle* veh, const CVectorPad* vehPos, const CVectorPad* testPos);
    bool PositionPedOutOfCollision();
    bool PositionPedOutOfCollisionFallback();
    bool PositionAnyPedOutOfCollision();
    bool WarpPedToNearLeaderOffScreen();
    bool WarpPedToNearEntityOffScreen(CEntity* warpTo);
    void SetStoredObjective() __asm__("FUN_003bb408");
    void ForceStoredObjective(s32 objective) __asm__("FUN_003bb450");
    void RestorePreviousObjective() __asm__("FUN_003bc8f8");
    void SetObjective(s32 newObj);
    void SetObjective(s32 newObj, void* entity);
    void SetObjective(s32 newObj, const CVectorPad& dest, f32 safeDist);
    void SetObjective(s32 newObj, const CVectorPad& dest);
    void ClearObjective() __asm__("FUN_003bc778");
    void ProcessObjective() __asm__("FUN_003bc9a8");
    void SetPedState(s32 state) __asm__("FUN_00219340");
    void SetMoveState(s32 state) __asm__("FUN_001ef918");
    void SetFall(s32 extraTime, s32 animId, u8 flags) __asm__("FUN_002022f0");
    void SetMyVehicle(CVehicle* veh) __asm__("FUN_002195d8");
    static void PedSetOutCarCB(void* assoc, CPed* ped) __asm__("FUN_001fde18");
    void DeadPedMakesTyresBloody(void);
    void MakeTyresMuddySectorList(CPtrListDoubleLink& list) __asm__("FUN_0014f610");
};

class CPlayerPed : public CPed {
public:
};

#endif /* CPED_H */
