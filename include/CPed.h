#ifndef CPED_H
#define CPED_H

#include "CPhysical.h"
#include "CCollision.h"
#include "CWeapon.h"
#include "CWanted.h"
#include "CPlayerInfo.h"

class CVehicle;
class CFire;
class CPed;
class CObject;
struct CPedAttractor;
struct C2dEffect;
struct CSpecialCarEntity;

enum eCopType {
    COP_STREET = 0,
    COP_FBI = 1,
    COP_SWAT = 2,
    COP_HELI_SWAT = 3,
    COP_ARMY = 4,
};

enum eStingerState {
    STINGERSTATE_NONE = 0,
    STINGERSTATE_DEPLOYING = 1,
    STINGERSTATE_DEPLOYED = 2,
    STINGERSTATE_UNDEPLOYING = 3,
};

struct CStinger {
    s32 m_bIsDeployed;         // 0x00
    u8 m_pad04[0x238];         // 0x04..0x23B
    u8 m_nSpikeState;          // 0x23C

    void Process() __asm__("FUN_0039d340");
};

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

enum ePedType {
    PEDTYPE_PLAYER1 = 0,
    PEDTYPE_PLAYER2,
    PEDTYPE_PLAYER3,
    PEDTYPE_PLAYER4,
    PEDTYPE_CIVMALE,
    PEDTYPE_CIVFEMALE,
    PEDTYPE_COP,
    PEDTYPE_GANG1,
    PEDTYPE_GANG2,
    PEDTYPE_GANG3,
    PEDTYPE_GANG4,
    PEDTYPE_GANG5,
    PEDTYPE_GANG6,
    PEDTYPE_GANG7,
    PEDTYPE_GANG8,
    PEDTYPE_GANG9,
    PEDTYPE_EMERGENCY,
    PEDTYPE_FIREMAN,
    PEDTYPE_CRIMINAL,
    PEDTYPE_UNUSED1,
    PEDTYPE_PROSTITUTE,
    PEDTYPE_SPECIAL,
    PEDTYPE_UNUSED2,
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

    inline void ComputeAttractPos(s32 qid, CVectorPad& pos) {
        ((void (*)(CPedAttractor*, s32, CVectorPad*))m_vtable[7])(this, qid, &pos);
    }

    inline void ComputeAttractHeading(s32 qid, f32& heading) {
        ((void (*)(CPedAttractor*, s32, f32*))m_vtable[8])(this, qid, &heading);
    }

    inline s32 BroadcastDeparture(CPed* pPed) {
        return ((s32 (*)(CPedAttractor*, CPed*))m_vtable[9])(this, pPed);
    }
    inline void UpdatePedStateOnDeparture(CPed* pPed) {
        ((void (*)(CPedAttractor*, CPed*))m_vtable[5])(this, pPed);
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

    inline void SetPed(CPed* self) {
        ((void (*)(CPedHostInfo*, CPed*))m_vtable[7])(this, self);
    }

    inline s32 GetAnimGroupId() {
        return ((s32 (*)(CPedHostInfo*))m_vtable[2])(this);
    }

    inline s32 GetAnimId(CPed* self) {
        return ((s32 (*)(CPedHostInfo*, CPed*))m_vtable[4])(this, self);
    }
};

struct CAnimBlendSequence;

struct CAnimBlendHierarchy {
    CAnimBlendSequence* m_pSequences; // 0x00..0x03
    char m_szName[0x1C];        // 0x04..0x1F
    f32 m_fTotalTime;           // 0x20..0x23
    void* m_pLink;              // 0x24..0x27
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

enum eAnimBlendFrameDataFlags {
    ANIM_FRAME_IGNORE_ROTATION = 2,
    ANIM_FRAME_IGNORE_TRANSLATION = 4,
    ANIM_FRAME_VELOCITY_EXTRACTION = 8,
    ANIM_FRAME_VELOCITY_EXTRACTION_3D = 0x10,
    ANIM_FRAME_UPDATE_KEYFRAMES = 0x20,
    ANIM_FRAME_COMPRESSED = 0x40,
};

struct CAnimBlendAssociation {
    CAnimBlendAssociation* m_pNext; // 0x00..0x03
    CAnimBlendAssociation* m_pPrev; // 0x04..0x07
    u32 m_nFlags;               // 0x08..0x0B
    f32 m_fTimeStep;            // 0x0C..0x0F
    f32 m_fBlendAmount;         // 0x10..0x13
    u8 m_pad14[0x0C];           // 0x14..0x1F
    CAnimBlendHierarchy* m_pHierarchy; // 0x20..0x23
    f32 m_fBlendDelta;          // 0x24..0x27
    f32 m_fCurrentTime;         // 0x28..0x2B
    f32 m_fSpeed;               // 0x2C..0x2F
    s16 m_nAnimId;              // 0x30..0x31
    s16 m_nGroupId;             // 0x32..0x33
    s32 m_nCallbackType;        // 0x34..0x37
    void (*m_pCallback)(CAnimBlendAssociation*, void*); // 0x38..0x3B
    void* m_pCallbackArg;       // 0x3C..0x3F
    u32 m_nUnk40;               // 0x40..0x43

    void Start(f32 time) __asm__("FUN_0018ec98");
    void SyncAnimation(CAnimBlendAssociation* other) __asm__("FUN_0018ec48");

    enum {
        CB_NONE = 0,
        CB_FINISH = 1,
        CB_DELETE = 2
    };

    inline f32 GetProgress() const {
        return m_fCurrentTime / m_pHierarchy->m_fTotalTime;
    }
};

struct CVector2D;
struct CAnimBlendAssociation;

struct CAnimBlendClumpEffectEntry {
    u8 m_nFlags;                    // 0x00
    u8 m_pad01[3];                  // 0x01..0x03
    CVector m_vecOffset;            // 0x04..0x0F
    void* m_pData;                  // 0x10
    u8 m_pad14[4];                  // 0x14..0x17
}; // 0x18 bytes

struct CAnimBlendClumpData {
    CAnimBlendAssociation* m_pNext; // 0x00..0x03 (CAnimBlendLink::next)
    CAnimBlendAssociation* m_pPrev; // 0x04..0x07 (CAnimBlendLink::prev)
    s32 m_nNumFrames;               // 0x08..0x0B
    union {
        CVector2D* m_pVelocity2d;   // 0x0C..0x0F (velocity2d)
        CVectorPad* m_pVelocity3d;  // 0x0C..0x0F (velocity3d)
    };
    CAnimBlendClumpEffectEntry* m_pEntries; // 0x10
};

struct LimbOrientation {
    f32 yaw;
    f32 pitch;
};

struct LimbMovementInfo {
    f32 maxYaw;
    f32 minYaw;
    f32 yawD;
    f32 maxPitch;
    f32 minPitch;
    f32 pitchD;
};

enum LimbMoveStatus {
    ANGLES_SET_TO_MAX = 0,
    ONE_ANGLE_COULDNT_BE_SET_EXACTLY = 1,
    ANGLES_SET_EXACTLY = 2
};

struct CPedAnimFrameData;

struct CPedIK {
    enum {
        GUN_POINTED_SUCCESSFULLY = 1,
        LOOKAROUND_HEAD_ONLY = 2,
        AIMS_WITH_ARM = 4,
    };

    CPed* m_ped;                      // 0x00
    LimbOrientation m_headOrient;     // 0x04
    LimbOrientation m_torsoOrient;    // 0x0C
    LimbOrientation m_upperArmOrient; // 0x14
    LimbOrientation m_lowerArmOrient; // 0x1C
    f32 m_fUnk24;                     // 0x24
    f32 m_fUnk28;                     // 0x28
    u32 m_nFlags;                     // 0x2C

    void GetComponentPosition(CVectorPad& outPos, s32 bone) __asm__("FUN_002edcd8");
    void ExtractYawAndPitchWorld(CMatrix* matrix, f32* yaw, f32* pitch) __asm__("FUN_002edda0");
    void ExtractAnimFrameYawAndPitch(CPedAnimFrameData* frame, f32* yaw, f32* pitch) __asm__("FUN_002eefe8");
    LimbMoveStatus MoveLimb(LimbOrientation& limb, f32 targetYaw, f32 targetPitch,
                            const LimbMovementInfo& moveInfo) __asm__("FUN_002edf98");
    bool LookAtPosition(const CVector& position) __asm__("FUN_002ee0c8");
    bool LookInDirection(f32 targetYaw, f32 targetPitch) __asm__("FUN_002ee188");
    bool RestoreLookAt(void) __asm__("FUN_002ee4c0");
    bool PointGunAtPosition(const CVector& position) __asm__("FUN_002ee5c8");
    bool PointGunInDirection(f32 targetYaw, f32 targetPitch) __asm__("FUN_002ee6f0");
    bool PointGunInDirectionUsingArm(f32 targetYaw, f32 targetPitch) __asm__("FUN_002eea28");
    void RotateTorso(CPedAnimFrameData* node, LimbOrientation* limb, s32 changeRoll) __asm__("FUN_002eef40");
};

struct CPedNearObjectState {
    u8 m_pad00[0x40];            // 0x00..0x3F
    f32 m_fPosX;                 // 0x40
    f32 m_fPosY;                 // 0x44
    f32 m_fPosZ;                 // 0x48
    u8 m_pad4C[0xB4 - 0x4C];     // 0x4C..0xB3
    u8 m_nType;                  // 0xB4
    u8 m_nPadB5;                 // 0xB5
    u8 m_nPedType;               // 0xB6
    u8 m_nPadB7;                 // 0xB7
    union {
        void* m_pUnkB8;          // 0xB8..0xBB
        f32 m_fHeadingB8;        // 0xB8..0xBB (rotation heading for GetLocalDirection)
    };
};

struct CPedNearObject {
    u8 m_pad00[4];               // 0x00..0x03
    u8 m_nUnk04;                 // 0x04
    u8 m_pad05[3];               // 0x05..0x07
    u16 m_nUnk08;                // 0x08..0x09
    u8 m_nId[4];                 // 0x0A..0x0D (unaligned)
    u8 m_pad0E[0x78 - 0x0E];     // 0x0E..0x77
    CPedNearObjectState* m_pState; // 0x78..0x7B
    u8 m_pad7C[0x0C];            // 0x7C..0x87
    CEntity* m_pEntity;          // 0x88..0x8B
};

struct CPedBoneNodeInfo {
    u8 m_pad00[0x14];           // 0x00..0x13
    s32 m_nBoneId;              // 0x14..0x17
};

struct CPedStats {
    s32 m_ePedStatType;         // 0x00..0x03
    u8 m_pad04[0x04];           // 0x04..0x07
    f32 m_fHeadingChangeRate;   // 0x08..0x0B
    u8 m_pad0C[0x08];           // 0x0C..0x13
    u16 m_nPedStatsFlags;       // 0x14..0x15
    s8 m_fear;                  // 0x16
    s8 m_temper;                // 0x17
    s8 m_lawfulness;            // 0x18
    s8 m_sexiness;              // 0x19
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
    s32 m_nField00;                     // 0x0000..0x0003
    u8 m_aSub04[0x98];                  // 0x0004..0x009B
    u8 m_aTask[0x14];                   // 0x009C..0x00AF
    u8 m_aSubB0[0x16C4];                // 0x00B0..0x1773
    void* m_pListHead;                  // 0x1774..0x1777
    u8 m_pad1778[0x58];                 // 0x1778..0x17CF
    CPlayerPedDataSlot m_aSlots[6];     // 0x17D0..0x188F
    CPed* m_apMeleeList[6];             // 0x1890..0x18A7
    u8 m_pad18A8[8];                    // 0x18A8..0x18AF
};

struct CPathNode;

struct CVector2D {
    f32 x;
    f32 y;
};

struct CPedPathNode {
    s16 x;
    s16 y;
    s8 z;
    u8 m_width;
    s16 m_firstLink;
    u16 m_flags;
};

struct CPedPathFindData {
    u8 m_data[0x18];            // 0x00..0x17
    u8 m_nUnk18;                // 0x18 (CPed + 0x378)
    u8 m_nUnk19;                // 0x19 (CPed + 0x379)
    u8 m_pad1A[0x0A];           // 0x1A..0x23
    u32 m_nFlags;               // 0x24..0x27
};

// Per-anim-group metadata table pointed to by D_00481960 + 8.
struct CPedAnimGroupInfo {
    u8 m_pad00[0x28];
    u64 m_nFlags;               // 0x28..0x2F
    u8 m_pad30[0x10];
};

struct CPedSubobject7E0 {
    u8 m_data[0x18];
};

struct CPedSubobject8EC {
    u8 m_data[0x04];             // 0x00..0x03
    s8 m_nVariation1;            // 0x04 (CPed + 0x8F0)
    s8 m_nVariation2;            // 0x05 (CPed + 0x8F1)
};

// Payphone slot entry in the D_0051F720 array (0x40 bytes each).
struct CPhoneSlot {
    CVectorPad m_vecPos;         // 0x00..0x0F
    u8 m_pad10[0x20];            // 0x10..0x2F
    u32 m_nState;                // 0x30..0x33
    u8 m_pad34[0x0C];            // 0x34..0x3F
};

enum ePedNode {
    PED_TORSO = 0,
    PED_MID,
    PED_HEAD,
    PED_UPPERARML,
    PED_UPPERARMR,
    PED_HANDL,
    PED_HANDR,
    PED_UPPERLEGL,
    PED_UPPERLEGR,
    PED_FOOTL,
    PED_FOOTR,
    PED_LOWERLEGR,
    PED_LOWERLEGL,
    PED_FOREARML,
    PED_FOREARMR,
    PED_CLAVICLEL,
    PED_CLAVICLER,
    PED_NECK,
    PED_NODE_MAX
};

struct CPedAnimFrameData {
    u8 m_nFlags;                       // 0x00
    u8 m_pad01[0x0F];                  // 0x01..0x0F
    RpHAnimStdKeyFrame* m_pHanimFrame; // 0x10..0x13
    s32 m_nBoneId;                     // 0x14..0x17
};

// Obstacle description filled by CPed::FindClimbObstacle (FUN_002159e8).
struct CPedClimbData {
    s32 m_bFound;          // 0x00
    f32 m_fDistance;       // 0x04
    CEntity* m_pEntity;    // 0x08
    u32 m_nPad0C;          // 0x0C
    CVectorPad m_vecPos;   // 0x10..0x1F
};

class CPed : public CPhysical {
public:
    enum ePedCreatedBy {
        RANDOM_CHAR = 1,
        MISSION_CHAR,
        UNK_CHAR,
    };

    enum ePedState {
        PED_NONE = 0x00,
        PED_IDLE = 0x01,
        PED_LOOK_ENTITY = 0x02,
        PED_LOOK_HEADING = 0x03,
        PED_WANDER_RANGE = 0x04,
        PED_WANDER_PATH = 0x05,
        PED_SEEK_POS = 0x06,
        PED_SEEK_ENTITY = 0x07,
        PED_FLEE_POS = 0x08,
        PED_FLEE_ENTITY = 0x09,
        PED_FOLLOW_PATH = 0x0B,
        PED_FIGHT = 0x11,
        PED_CHAT = 0x14,
        PED_SOLICIT = 0x1C,
        PED_BUY_ICECREAM = 0x1D,
        PED_ON_FIRE = 0x20,
        PED_ANSWER_MOBILE = 0x24,
        PED_JUMP = 0x2B,
        PED_CLIMB = 0x2C,
        PED_FALL = 0x2D,
        PED_GETUP = 0x2E,
        PED_ARREST_PLAYER = 0x36,
        PED_DRIVING = 0x37,
        PED_DIE = 0x39,
        PED_DEAD = 0x3A,
    };

    enum eClimbPhase {
        CLIMB_PHASE_DETECT = 0,
        CLIMB_PHASE_STARTED = 1,
        CLIMB_PHASE_MOUNT = 2,
        CLIMB_PHASE_OVER = 3,
        CLIMB_PHASE_DISMOUNT = 4,
        CLIMB_PHASE_DONE = 5,
    };

    enum eMoveState {
        PEDMOVE_NONE = 0,
        PEDMOVE_STILL,
        PEDMOVE_WALK,
        PEDMOVE_JOG,
        PEDMOVE_RUN,
        PEDMOVE_SPRINT,
        PEDMOVE_THROWN,
    };
    u8 m_pad160[0x30];          // 0x160..0x18F (CStoredCollPoly)
    u32 m_nField190;            // 0x190..0x193 (CStoredCollPoly::valid)
    u8 m_pad194[0x0C];          // 0x194..0x19F
    union {
        f32 m_fCollisionSpeed;  // 0x1A0..0x1A3
        u32 m_nField1A0;        // legacy alias
    };
    u32 m_nField1A4;            // 0x1A4..0x1A7
    inline CStoredCollPoly& GetCollPoly() {
        return *reinterpret_cast<CStoredCollPoly*>(m_pad160);
    }
    u8 m_pad1A8[0x18];          // 0x1A8..0x1BF
    CEntity* m_pTrackedEntity;  // 0x1C0..0x1C3
    f32 m_fFallDistance;        // 0x1C4..0x1C7 (accumulated while in the air)
    union {
        u64 m_nPedFlags0;       // 0x1C8..0x1CF
        struct {
            u64 bIsStanding : 1;        // 0x1C8 bit 0
            u64 bWasStanding : 1;
            u64 bIsAttacking : 1;       // 0x1C8 bit 2
            u64 bIsPointingGunAt : 1;   // 0x1C8 bit 3 (0x8)
            u64 bIsLooking : 1;         // 0x1C8 bit 4 (0x10)
            u64 m_nPedFlags0Pad5_6 : 2;
            u64 bIsRestoringLook : 1;   // 0x1C8 bit 7 (0x80)
            u64 bIsAimingGun : 1;       // 0x1C8 bit 8 (0x100)
            u64 m_nPedFlags0Pad9_11 : 3;
            u64 bIsInTheAir : 1;        // 0x1C8 bit 12 (0x1000)
            u64 bIsLanding : 1;         // 0x1C8 bit 13 (0x2000)
            u64 bIsRunning : 1;         // 0x1C8 bit 14 (0x4000)
            u64 bHitSomethingLastFrame : 1; // 0x1C8 bit 15 (0x8000)
            u64 bVehEnterDoorIsBlocked : 1; // 0x1C8 bit 16
            u64 bCanPedEnterSeekedCar : 1;  // 0x1C8 bit 17
            u64 bRespondsToThreats : 1;    // 0x1C8 bit 18 (0x40000)
            u64 bRenderPedInCar : 1;       // 0x1C8 bit 19 (0x80000)
            u64 bChangedSeat : 1;       // 0x1C8 bit 20
            u64 bUpdateAnimHeading : 1;   // 0x1C8 bit 21 (0x200000)
            u64 m_nPedFlags0Pad22_25 : 4; // 0x1C8 bits 22..25
            u64 bGonnaInvestigateEvent : 1; // 0x1C8 bit 26
            u64 m_nPedFlags0Pad27 : 1;  // 0x1C8 bit 27
            u64 bStopAndShoot : 1;      // 0x1C8 bit 28 (0x10000000)
            u64 bIsPedDieAnimPlaying : 1; // 0x1C8 bit 29 (0x20000000)
            u64 bUsePedNodeSeek : 1;    // 0x1C8 bit 30 (0x40000000)
            u64 bAvoidanceUpdateEnabled : 1; // 0x1C8 bit 31 (0x80000000)
            u64 bPathAvoidanceEnabled : 1;   // 0x1C8 bit 32 (0x100000000)
            u64 bAvoidanceVisionEnabled : 1; // 0x1C8 bit 33 (0x200000000)
            u64 m_nAvoidanceHeading : 3;     // 0x1C8 bits 34..36
            u64 bAvoidancePathActive : 1; // 0x1C8 bit 37 (0x2000000000)
            u64 m_nPedFlags0Pad38_39 : 2;
            u64 bScriptObjectiveCompleted : 1; // 0x1C8 bit 40 (0x10000000000)
            u64 bKindaStayInSamePlace : 1; // 0x1C8 bit 41 (0x20000000000)
            u64 bBeingChasedByPolice : 1; // 0x1C8 bit 42 (0x40000000000)
            u64 bNotAllowedToDuck : 1;  // 0x1C8 bit 43 (0x80000000000)
            u64 bCrouchWhenShooting : 1; // 0x1C8 bit 44
            u64 bIsDucking : 1;         // 0x1C8 bit 45 (0x200000000000)
            u64 bGetUpAnimStarted : 1;  // 0x1C8 bit 46 (0x400000000000)
            u64 bFleeAfterExitingCar : 1; // 0x1C8 bit 47
            u64 bWanderPathAfterExitingCar : 1; // 0x1C8 bit 48
            u64 bIsLeader : 1;          // 0x1C8 bit 49 (0x2000000000000)
            u64 bDontDragMeOutCar : 1;  // 0x1C8 bit 50 (0x4000000000000)
            u64 m_nPedFlags0Pad51_53 : 3;
            u64 bObstacleShowedUpDuringKillObjective : 1; // 0x1C8 bit 54 (0x40000000000000)
            u64 bDuckAndCover : 1;      // 0x1C8 bit 55 (0x80000000000000)
            u64 bStillOnValidPoly : 1;  // 0x1C8 bit 56 (0x100000000000000)
            u64 m_nPedFlags0Pad57 : 1;
            u64 bResetWalkAnims : 1;    // 0x1C8 bit 58 (0x400000000000000)
            u64 bStartWanderPathOnFoot : 1; // 0x1C8 bit 59 (0x800000000000000)
            u64 bOnBoat : 1;            // 0x1C8 bit 60 (0x1000000000000000)
            u64 bBusJacked : 1;         // 0x1C8 bit 61
            u64 bGonnaKillTheCarJacker : 1; // 0x1C8 bit 62
            u64 bFadeOut : 1;            // 0x1C8 bit 63 (0x8000000000000000)
        };
    };
    union {
        u64 m_nPedFlags;        // 0x1D0..0x1D7
        struct {
            u64 bKnockedUpIntoAir : 1;            // 0x1D0 bit 0
            u64 bHitSteepSlope : 1;               // 0x1D0 bit 1 (0x2)
            u64 bCullExtraFarAway : 1;            // 0x1D0 bit 2 (0x4)
            u64 m_nPedFlagsPad3 : 1;
            u64 bTryingToReachDryLand : 1;       // 0x1D0 bit 4 (0x10)
            u64 bCollidedWithMyVehicle : 1;       // 0x1D0 bit 5
            u64 bRichFromMugging : 1;             // 0x1D0 bit 6
            u64 bChrisCriminal : 1;              // 0x1D0 bit 7 (0x80)
            u64 bShakeFist : 1;                  // 0x1D0 bit 8 (0x100)
            u64 m_nPedFlagsPad9 : 1;
            u64 bVehExitWillBeInstant : 1;       // 0x1D0 bit 10 (0x400)
            u64 m_nPedFlagsPad11_15 : 5;
            u64 bHasAlreadyUsedAttractor : 1;    // 0x1D0 bit 16
            u64 m_nPedFlagsPad17_18 : 2;
            u64 bFleeWhenStanding : 1;            // 0x1D0 bit 19 (0x80000)
            u64 bGotUpOfMyOwnAccord : 1;          // 0x1D0 bit 20 (0x100000)
            u64 m_nPedFlagsPad21 : 1;              // 0x1D0 bit 21
            u64 bMoneyHasBeenSet : 1;             // 0x1D0 bit 22 (0x400000)
            u64 bHasBeenPhotographed : 1;         // 0x1D0 bit 23 (0x800000)
            u64 bDrownsInWater : 1;               // 0x1D0 bit 24 (0x1000000)
            u64 m_nPedFlagsPad25 : 1;
            u64 bHeldHostageInCar : 1;             // 0x1D0 bit 26 (0x04000000)
            u64 m_nPedFlagsPad27_28 : 2;
            u64 bHeadStuckInCollision : 1; // 0x1D0 bit 29
            u64 bDeadPedInFrontOfCar : 1;         // 0x1D0 bit 30 (0x40000000)
            u64 bStayInCarOnJack : 1;             // 0x1D0 bit 31 (0x80000000)
            u64 bDontFight : 1;                   // 0x1D0 bit 32 (0x100000000)
            u64 bDoomAim : 1;                     // 0x1D0 bit 33 (0x200000000)
            u64 bCanBeShotInVehicle : 1;          // 0x1D0 bit 34 (0x400000000)
            u64 m_nPedFlagsPad35 : 1;
            u64 bMakeFleeScream : 1;              // 0x1D0 bit 36 (0x1000000000)
            u64 bPushedAlongByCar : 1;            // 0x1D0 bit 37 (0x2000000000)
            u64 m_nPedFlagsPad38 : 1;             // 0x1D0 bit 38
            u64 bIgnoreThreatsBehindObjects : 1;  // 0x1D0 bit 39 (0x8000000000)
            u64 bNeverEverTargetThisPed : 1;      // 0x1D0 bit 40 (0x10000000000)
            u64 bCrouchWhenScared : 1;           // 0x1D0 bit 41 (0x20000000000)
            u64 bKnockedOffBike : 1;              // 0x1D0 bit 42
            u64 m_nPedFlagsPad43_45 : 3;
            u64 bDonePositionOutOfCollision : 1; // 0x1D0 bit 46
            u64 bCanAttackPlayerWithCops : 1;    // 0x1D0 bit 47 (0x800000000000)
            u64 bOnlyAllowedToSitBehind : 1;     // 0x1D0 bit 48
            u64 bOnlyAllowedToSitInFront : 1;    // 0x1D0 bit 49
            u64 m_nPedFlagsPad50 : 1;
            u64 bTurnAroundAfterBus : 1;         // 0x1D0 bit 51 (0x8000000000000)
            u64 m_nPedFlagsPad52_53 : 2;
            u64 b1A4_2 : 1;                      // 0x1D0 bit 54 (car hostage flag)
            u64 m_nPedFlagsPad55_58 : 4;
            u64 m_nMoveSpeedZeroTimer : 3;       // 0x1D0 bits 59..61 (countdown)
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
            u64 m_nPedFlags2Pad6 : 1;
            u64 bWaterContact : 1;               // 0x1D8 bit 7 (0x80)
            u64 m_nClimbPhase : 3;               // 0x1D8 bits 8..10 (0x700)
            u64 bPedFlags2Bit11 : 1;             // 0x1D8 bit 11 (0x800)
            u64 m_nPedFlags2Pad12_13 : 2;
            u64 bDontCullPedInVehicle : 1;       // 0x1D8 bit 14 (0x4000)
            u64 m_nPedFlags2Pad15_23 : 9;
            u64 m_nWaterSplashMask : 4;          // 0x1D8 bits 24..27
            u64 m_nPedFlags2Pad28_30 : 3;
            u64 bInWaterVolume : 1;              // 0x1D8 bit 31 (0x80000000)
            u64 m_nPedFlags2Pad32_63 : 32;
        };
        struct {
            u8 m_pad1D8_1D9[2];          // 0x1D8..0x1D9
            u8 m_nPedFlags2Byte1DA;      // 0x1DA
            u8 m_pad1DB;                 // 0x1DB
            u16 m_nPedFlags2Word1DC;     // 0x1DC..0x1DD
            u16 m_nPedFlags2Word1DE;     // 0x1DE..0x1DF
        };
    };
    u64 m_nFlags1E0;            // 0x1E0..0x1E7
    u8 m_pad1E8[0x08];          // 0x1E8..0x1EF
    s32 m_nAnimSeatModelIndex;  // 0x1F0..0x1F3
    u8 m_pad1F4[0x0C];          // 0x1F4..0x1FF
    CMatrix m_animMatrix;       // 0x200..0x23F
    CMatrix* m_pAnimMatrix;     // 0x240..0x243
    void* m_pAnimMatrixEntry;   // 0x244..0x247
    union {
        u64 m_nAnimMatrixFlags; // 0x248..0x24F
        struct {
            u64 m_bOwnsAnimMatrix : 1;
            u64 m_nAnimMatrixFlagsPad : 63;
        };
    };
    u8 m_pad250[0x10];          // 0x250..0x25F
    CVectorPad m_vecAnimPos;    // 0x260..0x26F
    s32 m_nAnimPosMode;         // 0x270..0x273
    u8 m_pad274[4];             // 0x274..0x277
    f32 m_fAnimPosSpeed;        // 0x278..0x27B
    u8 m_pad27C[4];             // 0x27C..0x27F
    s32 m_prevObjective;        // 0x280..0x283
    u8 m_pad284[0x0C];          // 0x284..0x28F
    CVectorPad m_nextRoutePointPos; // 0x290..0x29F
    f32 m_attractorHeading;     // 0x2A0..0x2A3
    CPed* m_leader;             // 0x2A4..0x2A7
    s32 m_pedFormation;         // 0x2A8..0x2AB
    u32 m_fearFlags;            // 0x2AC..0x2AF
    CEntity* m_pEventEntity;    // 0x2B0..0x2B3
    CEntity* m_pThreatEntity;   // 0x2B4..0x2B7
    u32 m_nEventType;           // 0x2B8..0x2BB
    union {
        CPedAnimFrameData* m_pFrames[18]; // 0x2BC..0x303 (anim frame array)
        struct {
            void* m_pFrameSlots0_5[6]; // 0x2BC..0x2D3
            CPedBoneNodeInfo* m_pBoneNodeInfo; // 0x2D4..0x2D7
            u8 m_pad2D8[0x2C];  // 0x2D8..0x303
        };
    };
    union {
        u32 m_nField304;        // 0x304..0x307 (legacy alias)
        void* m_pWeaponModel;   // 0x304..0x307 (RpAtomic*)
    };
    s32 m_animGroup;            // 0x308..0x30B
    CAnimBlendAssociation* m_pVehicleAnim; // 0x30C..0x30F
    u8 m_pad310[0x08];          // 0x310..0x317
    CVector2D m_vecAnimMoveDelta; // 0x318..0x31F
    CVector m_vecOffsetSeek;    // 0x320..0x32B
    u8 m_pad32C[0x04];          // 0x32C..0x32F
    CPedIK m_pedIK;             // 0x330..0x35F
    CPedPathFindData m_pathFind; // 0x360..0x387
    s16 m_nNumPathNodes;        // 0x388..0x389
    s16 m_nCurPathNodeId;       // 0x38A..0x38B
    CPathNode* m_pPathNodesToGo[8]; // 0x38C..0x3AB
    CEntity* m_pFollowPathWalkAroundEnt; // 0x3AC..0x3AF
    CPedPathNode m_pathNodeObjPool[8]; // 0x3B0..0x3FF
    CPathNode* m_pCurPathNode;  // 0x400..0x403
    CPathNode* m_pLastPathNode; // 0x404..0x407
    CPathNode* m_pNextPathNode; // 0x408..0x40B
    u8 m_pad40C[0x04];          // 0x40C..0x40F
    CVectorPad m_followPathDestPos; // 0x410..0x41F
    CVectorPad m_vecSeekPosOffset; // 0x420..0x42F
    u8 m_pad430[0x10];          // 0x430..0x43F
    CVectorPad m_vecSeekPos;    // 0x440..0x44F
    f32 m_followPathAbortDist;  // 0x450..0x453
    CVector2D m_fleeFromPos;    // 0x454..0x45B
    union {
        CEntity* m_fleeFrom;        // 0x45C..0x45F
        s32 m_followPathMoveState;  // legacy alias
    };
    u8 m_pad460[0x08];          // 0x460..0x467
    CEntity* m_pFollowPathTargetEnt; // 0x468..0x46B (legacy alias)
    u8 m_pad46C[0x04];          // 0x46C..0x46F
    union {
        CEntity* m_pTargetEntity;      // 0x470..0x473 (legacy alias)
        CEntity* m_pFollowPathTarget;  // 0x470..0x473
    };
    s16 m_routeLastPoint;       // 0x474..0x475
    u16 m_routeStartPoint;      // 0x476..0x477
    s16 m_routePointsPassed;    // 0x478..0x479
    s16 m_routeType;            // 0x47A..0x47B
    s16 m_routePointsBeingPassed; // 0x47C..0x47D
    s16 m_walkAroundType;       // 0x47E..0x47F
    CVehicle* m_pMyVehicle;     // 0x480..0x483
    union {
        CVehicle* m_pLastVehicle;   // 0x484
        CVehicle* m_carInObjective; // 0x484
    };
    u8 m_pad488[0x48];          // 0x488..0x4CF
    CMatrix* m_pMatrix4D0;      // 0x4D0..0x4D3
    void* m_pMatrixEntry4D4;    // 0x4D4..0x4D7
    union {
        u64 m_nMatrixFlags4D8;  // 0x4D8..0x4DF
        struct {
            u64 m_bOwnsMatrix4D8 : 1;
            u64 m_nMatrixFlags4D8Pad : 63;
        };
    };
    union {
        s32 m_nWaitMoveState;       // 0x4E0..0x4E3 (legacy alias)
        s32 m_followPathMoveStateActual; // 0x4E0..0x4E3
    };
    f32 m_fHealth;              // 0x4E4..0x4E7
    f32 m_fArmour;              // 0x4E8..0x4EB
    u32 m_nTimer4EC;            // 0x4EC..0x4EF
    u32 m_nTimerMin4F0;         // 0x4F0..0x4F3
    u32 m_nTimerMax4F4;         // 0x4F4..0x4F7
    f32 m_fSprintEnergy;        // 0x4F8..0x4FB
    u32 m_aPedColors[6];        // 0x4FC..0x513
    CEntity* m_pCurrentPhysSurface; // 0x514..0x517
    u8 m_pad518[0x08];          // 0x518..0x51F
    CVector m_vecOffsetFromPhysSurface; // 0x520..0x52B
    u8 m_pad52C[0x04];          // 0x52C..0x52F
    CEntity* m_pCurSurface;     // 0x530..0x533
    f32 m_acceptableHeadingOffset; // 0x534..0x537
    CEntity* m_pCulprit;        // 0x538..0x53B
    CPedAttractor* m_attractor; // 0x53C..0x53F
    s32 m_positionInQueue;      // 0x540..0x543
    s32 m_nCrimeToReportOnPhone; // 0x544..0x547
    u32 m_nTimer548;            // 0x548..0x54B
    u32 m_nTimer54C;            // 0x54C..0x54F
    s32 m_nPedType;             // 0x550..0x553
    CPedStats* m_pedStats;      // 0x554..0x557
    u32 m_fleeTimer;            // 0x558..0x55B
    CEntity* m_pThreatEx;       // 0x55C..0x55F
    union {
        CEntity* m_pLookEntity; // 0x560..0x563
        CEntity* m_collidingEntityWhileFleeing;
    };
    union {
        u32 m_nLookTimer;       // 0x564..0x567
        u32 m_collidingThingTimer;
    };
    s32 m_nField568;            // 0x568..0x56B
    u32 m_nField56C;            // 0x56C..0x56F
    u32 m_nField570;            // 0x570..0x573
    CWeapon m_Weapons[10];      // 0x574..0x68B
    s32 m_nStoredWeapon;        // 0x68C..0x68F
    s32 m_nDelayedWeapon;       // 0x690..0x693
    u32 m_nDelayedWeaponAmmo;   // 0x694..0x697
    u8 m_pad698[0x08];          // 0x698..0x69F
    CVectorPad m_vecLastSafePosition; // 0x6A0..0x6AF
    CFire* m_pFire;             // 0x6B0..0x6B3
    union {
        CEntity* m_pSeekTarget; // 0x6B4..0x6B7
        CEntity* m_pLookTarget; // 0x6B4..0x6B7
    };
    f32 m_fLookDirection;       // 0x6B8..0x6BB
    s32 m_nField6BC;            // 0x6BC..0x6BF
    u32 m_leaveCarTimer;        // 0x6C0..0x6C3
    u32 m_nField6C4;            // 0x6C4..0x6C7
    u32 m_lookTimer;            // 0x6C8..0x6CB
    union {
        u32 m_nField6CC;        // 0x6CC..0x6CF
        u32 m_chatTimer;        // 0x6CC..0x6CF
    };
    u32 m_attackTimer;          // 0x6D0..0x6D3
    u32 m_nShootTimer;          // 0x6D4..0x6D7
    u32 m_carJackTimer;         // 0x6D8..0x6DB
    u32 m_objectiveTimer;       // 0x6DC..0x6DF
    u32 m_duckTimer;            // 0x6E0..0x6E3
    u32 m_duckAndCoverTimer;    // 0x6E4..0x6E7
    union {
        u32 m_nDeathTime;           // 0x6E8..0x6EB
        u32 m_bloodyFootprintCountOrDeathTime;
    };
    union {
        u32 m_nField6EC;        // 0x6EC..0x6EF
        u32 m_shotTime;         // 0x6EC..0x6EF
    };
    union {
        u64 m_nFlags6F0;            // 0x6F0..0x6F7
        struct {
            u32 m_ceaseAttackTimer; // 0x6F0..0x6F3
            u32 m_nField6F4;        // 0x6F4..0x6F7
        };
    };
    CPed* m_apNearPeds[10];     // 0x6F8..0x71F
    CPedNearObject* m_apNearObjects[10]; // 0x720..0x747
    union {
        u32 m_nField748;            // 0x748..0x74B
        CEntity* m_pLastDamageEntity;
    };
    u8 m_pad74C[0x04];          // 0x74C..0x74F
    CVectorPad m_vecAttachOffset; // 0x750..0x75F
    f32 m_attachRotStep;        // 0x760..0x763
    s32 m_nField764;            // 0x764..0x767
    s32 m_nField768;            // 0x768..0x76B
    u32 m_nThreatFlags;         // 0x76C..0x76F
    u32 m_nThreatCheckTimer;    // 0x770..0x773
    s32 m_nThreatCheckInterval; // 0x774..0x777
    u16 m_nNumNearObjects;      // 0x778..0x779
    u16 m_nNumNearPeds;         // 0x77A..0x77B
    u16 m_nField77C;            // 0x77C..0x77D
    u16 m_nPedMoney;            // 0x77E..0x77F
    u16 m_attachType;           // 0x780..0x781
    u16 m_nField782;            // 0x782..0x783
    union {
        s16 m_nField784;        // 0x784..0x785
        s16 m_nPhoneId;         // 0x784..0x785
    };
    s8 m_nField786;             // 0x786
    u8 m_pad787;                // 0x787
    s8 m_nPrevWeaponSlot;       // 0x788
    s8 m_nActiveWeaponSlot;     // 0x789
    s8 m_nPathDir;              // 0x78A
    u8 m_nField78B;             // 0x78B
    s16 m_nWeaponSkill;         // 0x78C..0x78D
    u8 m_nWeaponAccuracy;       // 0x78E
    s8 m_nField78F;             // 0x78F
    u8 m_nField790;             // 0x790
    u8 m_pad791;                // 0x791
    u8 m_nPanicCounter;         // 0x792
    u8 m_nField793;             // 0x793
    f32 m_fTargetMoveSpeedX;    // 0x794..0x797
    f32 m_fTargetMoveSpeedY;    // 0x798..0x79B
    u16 m_nField79C;            // 0x79C..0x79D
    u8 m_pad79E[2];             // 0x79E..0x79F
    s32 m_nDelayedSoundId;      // 0x7A0..0x7A3
    u32 m_nDelayedSoundTimer;   // 0x7A4..0x7A7
    u32 m_lastSoundStart;       // 0x7A8..0x7AB
    u32 m_soundStart;           // 0x7AC..0x7AF
    u16 m_lastQueuedSound;      // 0x7B0..0x7B1
    u16 m_queuedSound;          // 0x7B2..0x7B3
    u8 m_canTalk;               // 0x7B4
    u8 m_pad7B5[0x0B];          // 0x7B5..0x7BF
    u32 m_nField7C0;            // 0x7C0..0x7C3
    u32 m_nField7C4;            // 0x7C4..0x7C7
    u32 m_nField7C8;            // 0x7C8..0x7CB
    u32 m_nField7CC;            // 0x7CC..0x7CF
    u32 m_nField7D0;            // 0x7D0..0x7D3
    u32 m_nField7D4;            // 0x7D4..0x7D7
    u32 m_nField7D8;            // 0x7D8..0x7DB
    u32 m_nField7DC;            // 0x7DC..0x7DF
    CPedSubobject7E0 m_sub7E0;  // 0x7E0..0x7F7
    u8* m_pArrayBegin;          // 0x7F8..0x7FB
    u8* m_pArrayEnd;            // 0x7FC..0x7FF
    u8* m_pArrayUnk8;           // 0x800..0x803
    u8* m_pArrayCap;            // 0x804..0x807
    u8 m_pad808[0x04];          // 0x808..0x80B
    u8 m_nWidgetAnimIndex;      // 0x80C (FrontendWidgetAnimState::m_nAnimIndex)
    u8 m_pad80D[0x03];          // 0x80D..0x80F
    f32 m_distanceToCountSeekDone; // 0x810..0x813
    union {
        struct {
            f32 m_actionX;      // 0x814..0x817
            f32 m_actionY;      // 0x818..0x81B
        };
        struct {
            f32 m_fField814;
            f32 m_fField818;
        };
    };
    u32 m_nPedStateTimer;       // 0x81C..0x81F
    CEntity* m_pPointGunAt;     // 0x820..0x823
    CEntity* m_pAttackEntity;   // 0x824..0x827
    f32 m_fField828;            // 0x828..0x82B
    u32 m_nField82C;            // 0x82C..0x82F
    f32 m_fSprintStamina;       // 0x830..0x833
    u8 m_pad834[0x0C];          // 0x834..0x83F
    CVectorPad m_vecSpotToGuard; // 0x840..0x84F
    f32 m_radiusToGuard;        // 0x850..0x853
    CEntity* m_pCollidingEntity; // 0x854..0x857
    CEntity* m_attachedTo;      // 0x858..0x85B
    u8 m_pad85C[0x14];          // 0x85C..0x86F
    CEntity* m_pEntity870;      // 0x870..0x873
    u8 m_pad874[0x2C];          // 0x874..0x89F
    CPed* m_pedInObjective;     // 0x8A0..0x8A3
    s32 m_objective;            // 0x8A4..0x8A7
    u32 m_nField8A8;            // 0x8A8..0x8AB
    u32 m_nField8AC;            // 0x8AC..0x8AF
    s32 m_nField8B0;            // 0x8B0..0x8B3
    f32 m_fAreaMinX;            // 0x8B4
    f32 m_fAreaMinY;            // 0x8B8
    f32 m_fAreaMaxX;            // 0x8BC
    f32 m_fAreaMaxY;            // 0x8C0
    s32 m_nPedState;            // 0x8C4..0x8C7
    s32 m_nLastPedState;        // 0x8C8..0x8CB
    s32 m_nWaitState;           // 0x8CC..0x8CF
    u32 m_nWaitTimer;           // 0x8D0..0x8D3
    s32 m_nMoveState;           // 0x8D4..0x8D7
    s32 m_nStoredMoveState;     // 0x8D8..0x8DB
    s32 m_nPrevMoveState;       // 0x8DC..0x8DF
    f32 m_fRotationCur;         // 0x8E0..0x8E3
    f32 m_fRotationDest;        // 0x8E4..0x8E7
    f32 m_headingRate;          // 0x8E8..0x8EB
    CPedSubobject8EC m_sub8EC;  // 0x8EC..0x8F1
    u16 m_vehDoor;              // 0x8F2..0x8F3
    s32 CharCreatedBy;          // 0x8F4..0x8F7
    s32 m_nField8F8;            // 0x8F8..0x8FB
    f32 m_fField8FC;            // 0x8FC..0x8FF
    union {
        s32 m_nUnk900;              // 0x900..0x903
        CPhysical* m_pRoadblockVeh; // 0x900..0x903 (CCopPed)
    };
    union {
        f32 m_fUnk904;              // 0x904..0x907
        f32 m_fDistanceToTarget;    // 0x904..0x907 (CCopPed)
    };
    union {
        s32 m_nUnk908;          // 0x908..0x90B
        s32 m_bIsInPursuit;     // 0x908 (CCopPed pursuit flag)
    };
    union {
        s32 m_nUnk90C;          // 0x90C..0x90F
        s32 m_bIsDisabledCop;   // 0x90C (CCopPed)
    };
    s32 m_nUnk910;              // 0x910..0x913
    union {
        s32 m_nUnk914;          // 0x914..0x917
        s32 m_bBeatingSuspect;  // 0x914 (CCopPed)
    };
    union {
        u64 m_nPedFlags3;       // 0x918..0x91F
        struct {
            union {
                struct {
                    u8 m_nCurrentCops;  // 0x918
                    u8 m_nMaxCops;      // 0x919
                    u8 m_nMaxLawEnforcerVehicles; // 0x91A
                    union {
                        s8 m_nUnk91B;           // 0x91B
                        s8 m_nCopsBeatingSuspect; // 0x91B
                    };
                };
                u32 m_nCopsState;       // 0x918..0x91B
                u32 m_bStopAndShootDisabledZone; // 0x918..0x91B (CCopPed)
            };
            union {
                s32 m_nUnk91C;          // 0x91C..0x91F
                u32 m_nWantedFlags;     // 0x91C..0x91F
            };
        };
    };
    union {
        s32 m_nWantedLevel;     // 0x920..0x923
        s32 m_bZoneDisabled;    // 0x920..0x923 (CCopPed)
    };
    union {
        s32 m_nMinWantedLevel;  // 0x924..0x927 (legacy name in multiplayer)
        f32 m_fUnk924;          // 0x924..0x927
    };
    union {
        s32 m_nUnk928;          // 0x928..0x92B
        s32 m_nCopType;         // 0x928..0x92B (CCopPed)
    };
    union {
        s32 m_nUnk92C;          // 0x92C..0x92F
        s32 m_bThrowsSpikeTrap; // 0x92C..0x92F (CCopPed)
    };
    s32 m_nUnk930;              // 0x930..0x933
    s32 m_nUnk934;              // 0x934..0x937
    union {
        s32 m_nUnk938;          // 0x938..0x93B
        u32 m_nHassleTimer;     // 0x938..0x93B (CCopPed)
    };
    union {
        u32 m_nUnk93C;          // 0x93C..0x93F
        u32 m_nStopAndShootTimer; // 0x93C..0x93F (CCopPed)
    };
    union {
        s32 m_nUnk940;          // 0x940..0x943
        CStinger* m_pStinger;   // 0x940..0x943 (CCopPed)
    };
    union {
        s32 m_nUnk944;          // 0x944..0x947
        s32 m_nStuckCounter;    // 0x944..0x947 (CCopPed)
    };
    u8 m_nUnk948;               // 0x948
    u8 m_pad949[0x2E7];         // 0x949..0xC2F
    union {
        CPed* m_apUnkC30[13];       // 0xC30..0xC63
        CPed* m_apCops[13];         // 0xC30..0xC63
        struct {
            CPed* m_apUnkC30Items[12]; // 0xC30..0xC5F
            CPed* m_pArrestingCop;     // 0xC60..0xC63
        };
    };
    f32 m_fMoveSpeed;           // 0xC64..0xC67
    f32 m_fMaxBreath;           // 0xC68
    u32 m_nHitAnimDelayTimer;   // 0xC6C..0xC6F (CPlayerPed)
    f32 m_fAttackButtonCounter; // 0xC70..0xC73 (CPlayerPed)
    union {
        u32 m_nPlayerFlagsC74;  // 0xC74..0xC77
        CEntity* m_pEvadingFrom; // 0xC74..0xC77 (CPlayerPed)
        struct {
            u8 m_bHaveTargetSelected : 1;
            u8 m_bHasLockOnTarget : 1;
            u8 m_bNoPosForMeleeAttack : 1;
            u8 m_nPlayerFlagsC74Pad : 5;
            u8 m_padC75[3];
        };
    };
    s32 m_anTargettableObjects[4]; // 0xC78..0xC87
    u32 m_nAdrenalineTime;      // 0xC88..0xC8B
    u8 m_padC8C[4];             // 0xC8C..0xC8F
    CVectorPad m_vecAimPos;     // 0xC90..0xC9F
    u8 m_padCA0[8];             // 0xCA0..0xCA7
    f32 m_fWalkAngle;           // 0xCA8..0xCAB
    f32 m_fFPSMoveHeading;      // 0xCAC..0xCAF
    f32 m_fMaxVerticalCamAngle; // 0xCB0
    f32 m_fMinVerticalCamAngle; // 0xCB4
    void* m_pMinigunTopAtomic;  // 0xCB8..0xCBB
    f32 m_fGunSpinSpeed;        // 0xCBC..0xCBF
    f32 m_fGunSpinAngle;        // 0xCC0..0xCC3
    u32 m_nPadDownPressedInMilliseconds; // 0xCC4..0xCC7 (CPlayerPed)
    union {
        u64 m_nPlayerFlagsCC8;  // 0xCC8..0xCCF
        struct {
            s8 m_nChosenWeapon; // 0xCC8
            u8 m_bPadCC9;       // 0xCC9
            u8 m_nDrunkenness;  // 0xCCA
            u8 m_nFadeDrunkenness; // 0xCCB
            union {
                u32 m_nPlayerFlagsHigh; // 0xCCC..0xCCF
                struct {
                    u8 m_nLockOnTimer;  // 0xCCC
                    u8 m_padCCD[3];     // 0xCCD..0xCCF
                };
            };
        };
        struct {
            u64 m_nPadCC8_0_40 : 41;
            u64 m_bAttackButtonHeld : 1; // 0xCC8 bit 41
            u64 m_nPadCC8_42 : 1;
            u64 m_bAdrenalineActive : 1; // 0xCC8 bit 43
            u64 m_bCanBeDamaged : 1; // 0xCC8 bit 44
            u64 m_bNoAttackPointAvailable : 1; // 0xCC8 bit 45
            u64 m_nPadCC8_46_47 : 2;
            u64 m_bHasWeaponLockOn : 1; // 0xCC8 bit 48
            u64 m_bDisableSprintEnergy : 1; // 0xCC8 bit 49
            u64 m_nPadCC8_50 : 1;
            u64 m_bFreeAimActive : 1; // 0xCC8 bit 51
            u64 m_nPadCC8_52 : 1;
            u64 m_bForceFreeAim : 1; // 0xCC8 bit 53
            u64 m_bAttackPointsUpdated : 1; // 0xCC8 bit 54
            u64 m_nPadCC8_55_63 : 9;
        };
        u8 m_aPlayerFlagBytes[8];
    };
    f32 m_fBreath;              // 0xCD0
    f32 m_fStaminaProgress;     // 0xCD4..0xCD7
    u32 m_nSpeedTimer;          // 0xCD8..0xCDB
    u8 m_padCDC[4];             // 0xCDC..0xCDF
    union {
        s32 m_nFieldCE0;            // 0xCE0..0xCE3
        s32 m_nLastBusFareCollected; // 0xCE0..0xCE3
    };
    u8 m_padCE4[8];             // 0xCE4..0xCEB
    union {
        s32 m_nUnkCEC;          // 0xCEC..0xCEF
        CPlayerPedData* m_pPlayerData; // 0xCEC..0xCEF (CPlayerPed)
    };
    u32 m_nFieldCF0;            // 0xCF0..0xCF3
    u32 m_nFieldCF4;            // 0xCF4..0xCF7
    CObject* m_pAimDummy;       // 0xCF8..0xCFB
    u8 m_padCFC[4];             // 0xCFC..0xCFF
    CVectorPad m_vecAimCarPos;  // 0xD00..0xD0F
    s16 m_nAttackDirToCheck;    // 0xD10..0xD11
    u8 m_nPlayerFlagsD12;       // 0xD12
    u8 m_padD13;                // 0xD13
    CEntity* m_pSecondaryTarget; // 0xD14..0xD17
    s32 m_nPlayerMarkerEnabled; // 0xD18..0xD1B
    u32 m_nFieldD1C;            // 0xD1C..0xD1F

    static CVector2D ms_vec2DFleePosition __asm__("D_004FE998");

    inline CWeapon* GetWeapon() {
        return &m_Weapons[m_nActiveWeaponSlot];
    }

    inline CWanted* GetWanted() {
        return reinterpret_cast<CWanted*>(&m_nUnk900);
    }

    inline bool DyingOrDead() const {
        return m_nPedState == 0x39 || m_nPedState == 0x3A;
    }

    inline s32 GetPedState() const {
        return m_nPedState;
    }

    inline CPedHostInfo* GetPedHostInfo() {
        return ((CPedHostInfo* (*)(CPed*))((void**)m_vtable)[28])(this);
    }

    void FlagToDestroyWhenNextProcessed() __asm__("FUN_00210780");

    inline void SetWeaponLockOnTarget(CEntity* target) {
        ((void (*)(CPed*, CEntity*))((void**)m_vtable)[31])(this, target);
    }

    inline void SetMoveAnim(s32 arg = 0) {
        ((void (*)(CPed*, s32))((void**)m_vtable)[32])(this, arg);
    }

    void SetDirectionToWalkAroundObject(CEntity* obj) __asm__("FUN_001fbcb0");
    bool IsPedInControl() __asm__("FUN_001fd9e0");
    bool IsPedHeadAbovePos(f32 zOffset) __asm__("FUN_001d8d78");
    void SetCharCreatedBy(s32 createdBy) __asm__("FUN_00219590");
    bool CanUsePartialAnim(CAnimBlendAssociation* assoc) __asm__("FUN_001fda30");
    bool IsPedShootable() __asm__("FUN_001fda78");
    bool CanPedReturnToState() __asm__("FUN_001fda88");
    bool CanSetPedState() __asm__("FUN_001fdae0");
    bool CanStrafeOrMouseControl() __asm__("FUN_001fdb28");
    static void PedLandCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_001fddb0");
    void RemoveWeaponModel(s32 modelId) __asm__("FUN_001ffc90");
    void ProcessDelayedWeapon() __asm__("FUN_001ffd88");

    void Construct(s32 pedType) __asm__("FUN_001ed840");
    void RemoveFromVehicle() __asm__("FUN_001ee730");
    void DestroyPed(s32 in_chrg) __asm__("FUN_001ee918");
    s32 IsPedInVehicle() __asm__("FUN_00219d50");
    s32 IsInVehicle() { return IsPedInVehicle(); }
    void SetInVehicle(s32 inVehicle) __asm__("FUN_00219cb8");
    void QuitEnteringCar() __asm__("FUN_003021c0");
    s32 IsPedPlayer() __asm__("FUN_0020c310");
    s32 IsPlayer() __asm__("FUN_0020c310");
    bool IsGangMember() const __asm__("FUN_0020c320");
    bool IsPointerValid() __asm__("FUN_0020c400");
    CPed* CheckForDeadPeds() __asm__("FUN_0020c258");
    void SetPedPositionInCar() __asm__("FUN_0020c468");
    void LookForSexyPeds() __asm__("FUN_0020d7f0");
    void LookForSexyCars() __asm__("FUN_0020d9b8");
    bool LookForInterestingNodes() __asm__("FUN_0020db30");
    bool InflictDamage(CEntity* attacker, s32 weaponType, f32 damage, s32 piece,
                       s32 localDir, s32 arg6) __asm__("FUN_001d7940");
    bool CheckIfInTheAir() __asm__("FUN_00202ad0");
    void SetInTheAir() __asm__("FUN_00202c68");
    s32 HasInTheAirAnim() __asm__("FUN_00202d28");
    void SetLookTimer(s32 time) __asm__("FUN_00203a70");
    void SetNewAttraction(CPedAttractor* pAttractor, const CVectorPad& pos, s32 qid,
                          f32 heading, f32 time) __asm__("FUN_00213658");
    void* AttachPedToEntity(CEntity* ent, const CVectorPad& offset, s16 type,
                            s32 weapon, f32 rot) __asm__("FUN_00213738");
    void DettachPedFromEntity() __asm__("FUN_00213d98");
    void PositionAttachedPed() __asm__("FUN_00213fb8");
    void Undress(const char* name) __asm__("FUN_00214900");
    void AdjustPedPositionInCar(CVectorPad& pos) __asm__("FUN_00214ad0");
    void KnockPedUpBySpecialCar(CSpecialCarEntity* car) __asm__("FUN_00214bc0");
    void MoveToNearestPathNode() __asm__("FUN_00215190");
    void FadeOutSwimIncompatibleAnims(void* clump) __asm__("FUN_002153d0");
    void ConvertAnimToSwim(void* clump, s32* group, s32* animId) __asm__("FUN_00215560");
    void ConvertAnimFromSwim(void* clump, s32* group, s32* animId) __asm__("FUN_002155f0");
    void TranslateAnim(void* clump, s32* group, s32* animId) __asm__("FUN_002156c0");
    static s32 IsExitPosClear(CPhysical* phys, CVehicle* veh, const CVectorPad* vehPos, const CVectorPad* testPos);
    bool PositionPedOutOfCollision();
    bool PositionPedOutOfCollisionFallback();
    bool PositionAnyPedOutOfCollision();
    bool WarpPedToNearLeaderOffScreen();
    bool WarpPedToNearEntityOffScreen(CEntity* warpTo) __asm__("FUN_0027bca8");
    void SetStoredObjective() __asm__("FUN_003bb408");
    void ForceStoredObjective(s32 objective) __asm__("FUN_003bb450");
    void RestorePreviousObjective() __asm__("FUN_003bc8f8");
    void SetPedObjective(s32 newObj);
    void SetPedObjective(s32 newObj, void* entity);
    void SetPedObjective(s32 newObj, const CVectorPad& dest, f32 safeDist);
    void SetPedObjective(s32 newObj, const CVectorPad& dest);
    void ClearObjective() __asm__("FUN_003bc778");
    u16 GetField77C() const __asm__("FUN_00214ac0");
    void SetField78B() __asm__("FUN_00215150");
    void RestorePreviousState() __asm__("FUN_00392f10");
    void SetFlee(const CVector2D& from, s32 time) __asm__("FUN_00205a68");
    void SetFlee(CEntity* fleeFrom, s32 time) __asm__("FUN_00205c20");
    inline void SetFindPathAndFlee(CEntity* fleeFrom, s32 time) {
        SetFlee(fleeFrom, time);
    }
    void ClearFlee() __asm__("FUN_00205db8");
    void Flee() __asm__("FUN_00205df8");
    bool SetWanderPath(s8 pathStateDest) __asm__("FUN_00206568");
    void WanderPath() __asm__("FUN_00206878");
    void Avoid() __asm__("FUN_00206ce8");
    CVectorPad* SeekFollowingPath() __asm__("FUN_00206fd0");
    bool SetFollowPath(const CVectorPad& dest, f32 radius, s32 state,
                       CEntity* walkAroundEnt, CEntity* targetEnt, s32 time) __asm__("FUN_002071a0");
    bool SetFollowPathStatic() __asm__("FUN_002076a8");
    bool SetFollowPathDynamic() __asm__("FUN_00207bc8");
    void FollowPath() __asm__("FUN_002097e8");
    void SetEvasiveStep(CPhysical* reason, u8 animType) __asm__("FUN_00209908");
    void SetEvasiveDive(CPhysical* reason, s8 onlyRandomJump) __asm__("FUN_00209cd0");
    static void PedEvadeCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_0020a260");
    CAnimBlendAssociation* SetDie(f32 blend, f32 speed, s32 animId, s32 group) __asm__("FUN_0020a3b8");
    void SetDead() __asm__("FUN_0020a818");
    void Chat() __asm__("FUN_0020ab58");
    void ClearChat() __asm__("FUN_0020ada8");
    bool FacePhone() __asm__("FUN_0020ae78");
    bool MakePhonecall() __asm__("FUN_0020afe0");
    void SetAnswerMobile() __asm__("FUN_0020b0e0");
    void ClearAnswerMobile() __asm__("FUN_0020b1c0");
    void AnswerMobile() __asm__("FUN_0020b280");
    void SetSeekCar(CVehicle* car, s16 doorNode) __asm__("FUN_0020b460");
    void SeekCar() __asm__("FUN_0020b558");
    bool CheckForExplosions(CVector2D& area) __asm__("FUN_0020bfa0");
    CPed* CheckForGunShots() __asm__("FUN_0020c198");
    void ResetPathNodes() __asm__("FUN_002097b8");
    void SetWaitState(s32 waitState, s32* timePtr, s32 flag, s32 force) __asm__("FUN_0020ed50");
    void ClearWaitState() __asm__("FUN_0020eb78");
    void Wait() __asm__("FUN_0020f638");
    void RestoreHeadingRate() __asm__("FUN_00210720");
    static void DeleteSunbatheIdleAnimCB(CAnimBlendAssociation* assoc, void* arg) __asm__("FUN_00210630");
    void SetSolicit(s32 time) __asm__("FUN_002108b0");
    void Solicit() __asm__("FUN_00210a78");
    void BuyIceCream() __asm__("FUN_00210d58");
    s32 FindClearDoorPosition(CVectorPad& pos, CVehicle* veh) __asm__("FUN_00210e48");
    bool CheckJumpCollision(CEntity* ent, const f32* normal) __asm__("FUN_002118b0");
    static void ClimbMountCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_00211c70");
    static void ClimbStartCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_00211d28");
    void StartClimb(CPedClimbData* data) __asm__("FUN_00211e50");
    void FinishClimb() __asm__("FUN_00211f70");
    void FindClimbObstacle(CPedClimbData* data) __asm__("FUN_002159e8");
    void SetJump() __asm__("FUN_00212290");
    static void FinishLaunchCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_00212510");
    static void FinishLandCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("func_00212D20");
    static void FinishHitHeadCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_00212d50");
    s32 CanStartCarExit() __asm__("FUN_00212dd0");
    void SetRadioStation() __asm__("FUN_00212e80");
    void WarpPedIntoCar(CVehicle* car) __asm__("FUN_00212fd0");
    void WarpPedIntoCarAsPassenger(CVehicle* car, s32 position) __asm__("FUN_00213308");
    void ProcessClimb() __asm__("FUN_00212030");
    void SetChat(CEntity* chatWith, u32 time) __asm__("FUN_0020aab0");
    void SetObjective(s32 objective);
    void SetObjective(s32 objective, void* target);
    void SetObjective(s32 objective, const CVectorPad& dest, f32 safeDist);
    void SetObjective(s32 objective, const CVectorPad& dest);
    void CPed_SetObjectiveTimer(s32 time) __asm__("FUN_003bb3d8");
    void SetCarInObjective(CVehicle* car) __asm__("FUN_00219688");
    void SetLeader(CEntity* leader) __asm__("FUN_00211868");
    void ClearLeader(void) __asm__("FUN_00181ed8");
    void SetVehicleAnim(CAnimBlendAssociation* assoc) __asm__("FUN_00219418");
    void SetCurrentWeapon(s32 weaponType) __asm__("FUN_00200238");
    void ClearWeapons() __asm__("FUN_00200440");
    s32 GiveWeapon(s32 weaponType, s32 ammo, s32 unused) __asm__("FUN_001ffe90");
    void GrantAmmo(s32 weaponType, s32 ammo) __asm__("FUN_00200268");
    void SetAmmo(s32 weaponType, s32 ammo) __asm__("FUN_00200358");
    void RemoveWeaponWhenEnteringVehicle() __asm__("FUN_002004b8");
    void ReplaceWeaponWhenExitingVehicle() __asm__("FUN_002005c8");
    void PreRender() __asm__("FUN_00200660");
    void Render() __asm__("FUN_00201300");
    void ResetToIdle() __asm__("FUN_00201dc0");
    void ResetPedState() __asm__("FUN_00201ef0");
    void Idle() __asm__("FUN_00201fd0");
    void Pause() __asm__("FUN_002021b8");
    void SetDrowning() __asm__("FUN_00202208");
    void ProcessDrowning() __asm__("FUN_002026f0");
    void Fall() __asm__("FUN_00202808");
    void InTheAir() __asm__("FUN_00202d78");
    void SetLanding() __asm__("FUN_00202f98");
    void SetGetUp() __asm__("FUN_00203240");
    void Mug() __asm__("FUN_002038b0");
    void SetAttackTimer(u32 time) __asm__("FUN_00203a98");
    void SetShootTimer(u32 time) __asm__("FUN_00203ba0");
    bool TurnBodyToPos(f32 rate, const CVectorPad* pos, s32 force) __asm__("FUN_00203d18");
    void SetSeek(const CVectorPad& pos, f32 distanceToCountDone) __asm__("FUN_00203e90");
    void SetSeek(CEntity* seeking, f32 distanceToCountDone) __asm__("FUN_00204038");
    bool IsSeekPositionClear(CEntity* target) __asm__("FUN_002041a0");
    void SetSeekEntityAndMove(CEntity* seeking, f32 distanceToCountDone) __asm__("FUN_002043b8");
    s32 ProcessSeekEntity() __asm__("FUN_002044e0");
    void ClearSeek() __asm__("FUN_002045f0");
    s32 GetNodeHeadingFromPositions(const CVectorPad* from, const CVectorPad* to) __asm__("FUN_002046d0");
    void SetAvoidanceHeading(const CVectorPad* pos) __asm__("FUN_002047d0");
    s32 IsPathAvoidanceEnabled() __asm__("FUN_00204830");
    bool IsAvoidanceVisionEnabled() __asm__("FUN_002048f0");
    s32 IsAvoidanceUpdateEnabled() __asm__("FUN_00204970");
    void UpdateAvoidancePath() __asm__("FUN_00204a10");
    bool Seek() __asm__("FUN_00204c40");
    void ProcessControl() __asm__("FUN_001f4bf0");
    void ProcessObjective() __asm__("FUN_003bc9a8");
    void SetPedState(s32 state) __asm__("FUN_00219340");
    void SetMoveState(s32 state) __asm__("FUN_001ef918");
    void SetStoredMoveState(s32 state) __asm__("FUN_001ef928");
    void SetPrevMoveState(s32 state) __asm__("FUN_001ef920");
    void SetModelIndex(u32 modelIndex) __asm__("FUN_001eeca0");
    static void* AllocFromPool(void) __asm__("FUN_001eec40");
    static void FreeToPool(void* ptr) __asm__("FUN_001eec70");
    void SetPedStats(s32 pedStatType) __asm__("FUN_001eedf0");
    void UpdateEntityState() __asm__("FUN_001eee98");
    void BuildPedLists() __asm__("FUN_001eeeb8");
    bool OurPedCanSeeThisOne(CEntity* target, s32 checkBuildingsOnly) __asm__("FUN_001ef4c0");
    bool IsLineOfSightClearTo(CEntity* target, s32 checkBuildingsOnly) __asm__("FUN_001ef590");
    void SortPeds(CPed** list, s32 min, s32 max) __asm__("FUN_001ef6c0");
    CAnimBlendAssociation* BlendMoveIdleAnim(f32 blendDelta, CAnimBlendAssociation* animAssoc, s32 groupId) __asm__("FUN_001ef930");
    void ProcessMoveAnim(CAnimBlendAssociation* excludeAssoc) __asm__("FUN_001efa58");
    bool HasActiveNonPartialAnim(CAnimBlendAssociation* excludeAssoc) __asm__("FUN_001f4998");
    CAnimBlendAssociation* GetMoveAnim() __asm__("FUN_001efe90");
    void StopNonPartialAnims() __asm__("FUN_001eff08");
    void RestartNonPartialAnims() __asm__("FUN_001eff60");
    u32 ScanForThreats() __asm__("FUN_001effb0");
    void CheckForThreats() __asm__("FUN_001f0b28");
    void SetLookFlag(CEntity* target, u64 keepTryingToLook, s32 cancelPrevious, s32 forceDead) __asm__("FUN_001f0d68");
    void ClearLookFlag() __asm__("FUN_001f0e48");
    void StopLooking() __asm__("FUN_00203ce8");
    bool Look() __asm__("FUN_00203e30");
    void StopSeeking() __asm__("FUN_002045b0");
    void RestoreHeadPosition() __asm__("FUN_001f1258");
    void SetAimFlag(f32 heading) __asm__("FUN_001f1298");
    void SetAimFlag(CEntity* target) __asm__("FUN_001f1358");
    void ClearAimFlag() __asm__("FUN_001f13d0");
    void SetStoredState() __asm__("FUN_00392e68");
    void MoveHeadToLook() __asm__("FUN_001f0f08");
    void AimGun() __asm__("FUN_001f1438");
    void RestoreGunPosition() __asm__("FUN_001f1610");
    void ScanForInterestingStuff() __asm__("FUN_001f16d0");
    void CalculateNewVelocity() __asm__("FUN_001f1d38");
    void CalculateNewOrientation() __asm__("FUN_001f2df0");
    void UpdatePosition() __asm__("FUN_001f25f0");
    void ClearAll() __asm__("FUN_001f2f40");
    void SetFall(s32 extraTime, s32 animId, u8 flags) __asm__("FUN_002022f0");
    CAnimBlendAssociation* GetAnimAssociation(void* clump, s32 animId) __asm__("FUN_002159a8");
    CAnimBlendAssociation* BlendAnimation(f32 blendDelta, void* clump, s32 groupId, s32 animId) __asm__("FUN_00215868");
    CAnimBlendAssociation* AddAnimation(void* clump, s32 groupId, s32 animId) __asm__("FUN_00215928");
    void Say(s32 soundId) __asm__("FUN_00174a90");
    void SetMyVehicle(CVehicle* veh) __asm__("FUN_002195d8");
    static void PedSetOutCarCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_001fde18");
    static void PedSetDraggedOutCarCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_001fea30");
    static void PedSetInCarCB(CAnimBlendAssociation* assoc, CPed* ped) __asm__("FUN_001fedc8");
    CAnimBlendAssociation* CPed_GetVehicleAnim() __asm__("FUN_00219438");
    bool CanBeDeleted(void) __asm__("FUN_001ffa80");
    bool CanBeDeletedEvenInVehicle(void) __asm__("FUN_001ffad8");
    void AddWeaponModel(s32 modelId) __asm__("FUN_001ffb20");
    void DeadPedMakesTyresBloody(void);
    void MakeTyresMuddySectorList(CPtrListDoubleLink& list) __asm__("FUN_0014f610");
    void UpdateStamina() __asm__("FUN_001f3060");
    void UpdateSwimmingAnims() __asm__("FUN_001f31a0");
    void ProcessBuoyancy() __asm__("FUN_001f3390");
    s32 ProcessEntityCollision(CEntity* collidingEnt, CColPoint* collidingPoints) __asm__("FUN_001f93b0");
    CPed* FindFightTarget() __asm__("FUN_001f4a60");
    void AlertNearbyPeds() __asm__("FUN_001f4a70");
    void TransformToNode(CVectorPad& pos, s32 node) __asm__("FUN_001fa740");
    s32 IsFreeAimBlocked() __asm__("FUN_001fa830");
    void PlayFootSteps() __asm__("FUN_001fa930");
    static u32 GetLocalDirection(f32 heading, const CVector2D& posOffset) __asm__("FUN_001fbaf8");
    void ClearInvalidThreat() __asm__("FUN_001f0bb0");
    s32 CanUseTorsoForLook() __asm__("FUN_001f0c48");
    void SetLookHeading(f32 heading, u64 run, s32 force, s32 forceDead) __asm__("FUN_001f0cb0");
    u8 IsCurrentWeaponFlagBit7Set() __asm__("FUN_001f1698");
    s32 CanWeChat(CPed* other) __asm__("FUN_001f1c50");
    f32 WorkOutHeadingForMovingFirstPerson(f32 heading) __asm__("FUN_001f24f0");
    bool HasAttractor() const __asm__("FUN_00213648");
    void ResetModelAndState() __asm__("FUN_00214a08");
    void SetDelayedSound(u16 soundId, s32 delay) __asm__("FUN_00214a90");
};
struct CPad;

class CPlayerPed : public CPed {
public:
    CPlayerPed* Construct(s32 modelIndex) __asm__("FUN_0022f708");
    void SetInitialState(void) __asm__("FUN_0022ff20");
    void ProcessControl(void) __asm__("FUN_00230640");
    static void SetupPlayerPed(s32 playerIndex, s32 modelIndex) __asm__("FUN_0022fc98");
    void UpdatePartnerPed(void) __asm__("FUN_00230348");
    void SetWantedLevel(s32 level) __asm__("FUN_002379c0");
    void ResetWantedLevel(void) __asm__("FUN_002379e0");
    void ReApplyMoveAnims(void) __asm__("FUN_00231a80");
    void SetRealMoveAnim(void) __asm__("FUN_00231c20");
    void UseSprintEnergy(void) __asm__("FUN_00232a40");
    void RestoreSprintEnergy(f32 restoreSpeed) __asm__("FUN_00232b28");
    f32 DoWeaponSmoothSpray(void) __asm__("FUN_00232b90");
    void PlayerControlZelda(CPad* pad) __asm__("FUN_00232de8");
    void ProcessJumpOrEvade(CPad* pad) __asm__("FUN_00233278");
    void PlayIdleAnimations(CPad* pad) __asm__("FUN_002333c0");
    void PlayerControlFighter(CPad* pad) __asm__("FUN_00233728");
    void CheckPlayerJump(CPad* pad) __asm__("FUN_00233920");
    void PlayerControl1stPersonRunAround(CPad* pad) __asm__("FUN_002339d0");
    void PlayerControlSniper(CPad* pad) __asm__("FUN_00233c80");
    void PlayerControlM16(CPad* pad) __asm__("FUN_00233ff0");
    void UpdateFreeAimDummy(CPad* pad) __asm__("FUN_002343e0");
    bool DoesPlayerWantNewWeapon(s32 weaponType, bool onlyIfSlotIsEmpty) __asm__("FUN_00235760");
    void UpdatePlayerTaskState(CPad* pad) __asm__("FUN_002357f8");
    void ProcessPlayerWeapon(CPad* pad) __asm__("FUN_00235d30");
    s32 SetWeaponCameraMode() __asm__("FUN_00235c70");
    void SetRotationToPointGunAt() __asm__("FUN_00236f80");
    void ProcessWeaponSwitch(CPad* pad) __asm__("FUN_00237048");
    void SetNewPlayerWeaponMode() __asm__("FUN_002375d0");
    void MakeChangesForNewWeaponSlot(s32 slot) __asm__("FUN_002376a8");
    void MakeChangesForNewWeapon(s32 weaponType) __asm__("FUN_002376e0");
    void ProcessAnimGroups() __asm__("FUN_00237818");
    void DrawNearbyPedMarkers() __asm__("FUN_00237a00");
    void RunningLand(CPad* pad) __asm__("FUN_00237ab8");
    void KeepAreaAroundPlayerClear() __asm__("FUN_00237c30");
    CPlayerInfo* CPlayerPed_GetPlayerInfoForThisPlayerPed() __asm__("FUN_00237fb0");
    void ProcessPedStateC() __asm__("FUN_00237fc8");
    void IncrementPedTemper(s64 allowCycle) __asm__("FUN_00237ff8");
    void ClearAdrenaline() __asm__("FUN_00238038");
    void FindNewAttackPoints() __asm__("FUN_00238078");
    void UpdateMeleeAttackers() __asm__("FUN_00238bb0");
    void GetMeleeAttackCoords(CVectorPad& coords, s8 dir, f32 dist) __asm__("FUN_00238eb8");
    void RemovePedFromMeleeList(CPed* ped) __asm__("FUN_00238ff0");
    void SetNearbyPedsToInteractWithPlayer() __asm__("FUN_00239040");
    u8* GetPlayerFlagsD12() __asm__("FUN_002393a0");
    s32 IsPowerupActive() __asm__("FUN_002393a8");
    void ClearPowerupEffects() __asm__("FUN_00239450");
    void StartFreeAim() __asm__("FUN_002394d8");
    CVectorPad* CalculateFreeAimTarget(CVectorPad* out) __asm__("FUN_00239888");
    void ClearWeaponTarget(s32 keepTarget) __asm__("FUN_0023a320");
    void RotatePlayerToTrackTarget(void) __asm__("FUN_0023a420");
    bool MovementDisabledBecauseOfTargeting(void) __asm__("FUN_0023a538");
    bool CanIKReachThisTarget(const CVector& target, CWeapon* weapon, bool zRotImportant) __asm__("FUN_0023a5a8");
    void AddTargettableObject(s32 objectHandle) __asm__("FUN_0023a6d0");
    bool DoesTargetHaveToBeBroken(const CVector& target, CWeapon* weaponUsed) __asm__("FUN_0023a768");
    void* GetActiveSubDataA(void) __asm__("func_0023A810");
    void* GetActiveSubDataB(void) __asm__("func_0023A838");
    s32 UpdateSprintBreath(f32 amount, s32 restore) __asm__("FUN_0023a870");
    f32 ProcessSprintEnergy(s32 type) __asm__("FUN_0023a948");
    f32 GetSprintSpeedMultiplier(s32 type) __asm__("FUN_0023ab80");
    void ProcessAimTarget(void) __asm__("FUN_0023ac10");
    s32 IsFighterMode(void) __asm__("FUN_0023ad18");
    CObject* GetAimDummy(void) __asm__("FUN_0023ac08");
    void ClearFreeAim(void) __asm__("FUN_0023adc0");
    void* GetPlayerDataSubB0(void) __asm__("FUN_0023adf0");
    s32 HasActiveNonPartialSpecialAnim(void) __asm__("FUN_0023ae08");
};

bool IsPedPointerValid(CPed* pPed) __asm__("FUN_0020c348");

#endif /* CPED_H */
