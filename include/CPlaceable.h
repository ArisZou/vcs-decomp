#ifndef CPLACEABLE_H
#define CPLACEABLE_H

#include "CMatrix.h"

class CPlaceable {
public:
    CMatrix m_matrix;       // 0x00..0x3F
    CMatrix* m_pMatrix;     // 0x40
    void* m_pEntry;         // 0x44
    union {
        struct {
            u64 m_bOwnsMatrix : 1;  // 0x48 bit 0
            u64 m_nFlags1_3 : 3;    // 0x48 bits 1..3 (entity type)
            u64 m_nEntityStatus : 5; // 0x48 bits 4..8
            u64 m_bFlag9 : 1;       // 0x48 bit 9
            u64 m_bFlag10 : 1;      // 0x48 bit 10
            u64 m_bFlag11 : 1;      // 0x48 bit 11
            u64 m_bFlag12 : 1;      // 0x48 bit 12
            u64 m_bFlag13 : 1;      // 0x48 bit 13
            u64 m_bFlag14 : 1;      // 0x48 bit 14
            u64 m_bFlag15 : 1;      // 0x48 bit 15
            u64 m_bFlag16 : 1;      // 0x48 bit 16
            u64 m_bFlag17 : 1;      // 0x48 bit 17
            u64 m_bFlag18 : 1;      // 0x48 bit 18
            u64 m_bUsesCollision : 1; // 0x48 bit 19
            u64 m_bFlag20 : 1;      // 0x48 bit 20
            u64 m_bFlag21 : 1;      // 0x48 bit 21
            u64 m_bFlag22 : 1;      // 0x48 bit 22
            u64 m_bFlag23 : 1;      // 0x48 bit 23
            u64 m_bFlag24 : 1;      // 0x48 bit 24
            u64 m_bFlag25 : 1;      // 0x48 bit 25
            u64 m_bFlag26 : 1;      // 0x48 bit 26
            u64 m_bFlag27 : 1;      // 0x48 bit 27
            u64 m_bFlag28 : 1;      // 0x48 bit 28
            u64 m_bFlag29 : 1;      // 0x48 bit 29
            u64 m_bFlag30 : 1;      // 0x48 bit 30
            u64 m_bFlag31 : 1;      // 0x48 bit 31
            u64 m_bFlag32 : 1;      // 0x48 bit 32
            u64 m_bFlag33 : 1;      // 0x48 bit 33
            u64 m_bFlag34 : 1;      // 0x48 bit 34
            u64 m_bFlag35 : 1;      // 0x48 bit 35
            u64 m_bFlag36 : 1;      // 0x48 bit 36
            u64 m_bFlag37 : 1;      // 0x48 bit 37
            u64 m_bFlag38 : 1;      // 0x48 bit 38
            u64 m_bFlag39 : 1;      // 0x48 bit 39
            u64 m_bFlag40 : 1;      // 0x48 bit 40
            u64 m_bFlag41 : 1;      // 0x48 bit 41
            u64 m_bFlag42 : 1;      // 0x48 bit 42
            u64 m_bFlag43 : 1;      // 0x48 bit 43
            u64 m_bFlag44 : 1;      // 0x48 bit 44
            u64 m_bFlag45 : 1;      // 0x48 bit 45
            u64 m_bFlag46 : 1;      // 0x48 bit 46
            u64 m_bFlag47 : 1;      // 0x48 bit 47
            u64 m_bFlag48 : 1;      // 0x48 bit 48
            u64 m_bFlag49 : 1;      // 0x48 bit 49
            u64 m_bFlag50 : 1;      // 0x48 bit 50
            u64 m_bFlag51 : 1;      // 0x48 bit 51
            u64 m_bFlag52 : 1;      // 0x48 bit 52
            u64 m_bFlag53 : 1;      // 0x48 bit 53
            u64 m_nRandomSeed : 8;  // 0x48 bits 54..61
            u64 m_nFlags62 : 2;     // 0x48 bits 62..63
        };
        struct {
            u64 m_bFlag0 : 1;       // 0x48 bit 0
            u64 m_bFlag1 : 1;       // 0x48 bit 1
            u64 m_bFlag2 : 1;       // 0x48 bit 2
            u64 m_bFlag3 : 1;       // 0x48 bit 3
            u64 m_nRest4 : 60;
        };
        struct {
            u64 m_nPad0_9 : 10;
            u64 bCollisionProcessed : 1;   // 0x48 bit 10
            u64 m_nPad11_63 : 53;
        };
        struct {
            u64 m_nPad0_11 : 12;
            u64 m_bHasContacted : 1;       // 0x48 bit 12
            u64 m_bPedPhysics : 1;         // 0x48 bit 13
            u64 m_bIsStuck : 1;            // 0x48 bit 14
            u64 m_bIsInSafePosition : 1;   // 0x48 bit 15
            u64 m_nPad16_63 : 48;
        };
        struct {
            u64 m_nPad0_22 : 23;
            u64 m_bIsBIGBuilding : 1; // 0x48 bit 23
            u64 m_nPad24_63 : 40;
        };
        struct {
            u64 m_nPad0_16 : 17;
            u64 bWasPostponed : 1; // 0x48 bit 17 (alias of m_bFlag17)
            u64 m_bExplosionProof : 1; // 0x48 bit 18
            u64 m_nPad19_25 : 7;
            u64 m_bBulletProof : 1;    // 0x48 bit 26
            u64 m_bFireProof : 1;      // 0x48 bit 27
            u64 m_bCollisionProof : 1; // 0x48 bit 28
            u64 m_bMeleeProof : 1;     // 0x48 bit 29
            u64 m_bOnlyDamagedByPlayer : 1; // 0x48 bit 30
            u64 m_nPad31_63 : 33;
        };
        struct {
            u64 m_nPad0_18 : 19;
            u64 m_bIsVisible : 1;     // 0x48 bit 19 (alias of m_bUsesCollision)
            u64 m_nPad20_24 : 5;
            u64 m_bRenderDamaged : 1; // 0x48 bit 25 (alias of m_bFlag25)
            u64 m_nPad26_32 : 7;
            u64 m_bHasHitWall : 1;    // 0x48 bit 33 (alias of m_bFlag33)
            u64 m_nPad34 : 1;
            u64 m_bIsSubway : 1;      // 0x48 bit 35 (alias of m_bFlag35)
            u64 m_nPad36_37 : 2;
            u64 m_bDoNotRender : 1;   // 0x48 bit 38 (alias of m_bFlag38)
            u64 m_nPad39_63 : 25;
        };
        struct {
            u64 m_nPad0_30 : 31;
            u64 bStreamingDontDelete : 1; // 0x48 bit 31
            u64 m_nPad32_33 : 2;
            u64 bImBeingRendered : 1;     // 0x48 bit 34
            u64 m_nPad35_41 : 7;
            u64 bOffscreen : 1;           // 0x48 bit 42
            u64 m_nPad43_63 : 21;
        };
        struct {
            u64 m_nPad0_31 : 32;
            u64 bRemoveFromWorld : 1; // 0x48 bit 32
            u64 m_nPad33_63 : 31;
        };
        u64 m_nFlags;            // 0x48 raw entity flags
    };

    CPlaceable() __asm__("FUN_003a6070");
    inline bool UsesCollision() const { return m_bFlag9 != 0; }
    inline const CMatrix& GetMatrix() const { return m_matrix; }
    inline const CVectorPad& GetPosition() const { return m_matrix.pos; }
    inline const CVectorPad& GetForward() const { return m_matrix.up; }
    inline const CVectorPad& GetRight() const { return m_matrix.right; }
    inline const CVectorPad& GetUp() const { return m_matrix.at; }
    inline void UpdateRW() {
        if (m_pMatrix != NULL) {
            m_pMatrix->right.x = m_matrix.right.x;
            m_pMatrix->right.y = m_matrix.right.y;
            m_pMatrix->right.z = m_matrix.right.z;
            m_pMatrix->up.x = m_matrix.up.x;
            m_pMatrix->up.y = m_matrix.up.y;
            m_pMatrix->up.z = m_matrix.up.z;
            m_pMatrix->at.x = m_matrix.at.x;
            m_pMatrix->at.y = m_matrix.at.y;
            m_pMatrix->at.z = m_matrix.at.z;
            m_pMatrix->pos.x = m_matrix.pos.x;
            m_pMatrix->pos.y = m_matrix.pos.y;
            m_pMatrix->pos.z = m_matrix.pos.z;
        }
    }
    void SetHeading(f32 heading) __asm__("FUN_003a60c8");
    void SetPosn(f32 x, f32 y, f32 z) __asm__("FUN_00472688");
    bool IsWithinArea(f32 x1, f32 y1, f32 x2, f32 y2) __asm__("FUN_003a61b0");
    bool IsWithinArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) __asm__("FUN_003a6238");
};

#endif /* CPLACEABLE_H */
