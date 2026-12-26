#include "CPhysical.h"
#include "CCollision.h"
#include "CWorld.h"
#include "CRect.h"
#include "CObject.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CModelInfo.h"
#include "CPlayerInfo.h"
#include "CStats.h"
#include "CSpecialCarEntity.h"
#include "misc_0038e1f8.h"

struct CollisionAudioTreeNode {
    u8 m_pad00[0x08];
    CollisionAudioTreeNode* m_pLeft;   // 0x08
    CollisionAudioTreeNode* m_pRight;  // 0x0C
    u32 m_nKey;                        // 0x10
    void* m_pValue;                    // 0x14
};

struct CollisionAudioTree {
    u8 m_pad00[0x04];
    CollisionAudioTreeNode* m_pRoot;   // 0x04
};

struct CollisionAudioEntity {
    u8 m_pad00[0x08];
    u16 m_nId;                         // 0x08
};

struct SpecialCarCollisionEvent {
    u16 m_nType;                       // 0x00
    u8 m_nSurface;                     // 0x02
    u8 m_pad03;
    u16 m_nAttachmentId;               // 0x04
    u16 m_pad06;
    u16 m_nEntityId;                   // 0x08
    u16 m_pad0A;
    CVector m_vecPosition;             // 0x0C
    CVector m_vecNormal;               // 0x18
    u8 m_nPiece;                       // 0x24
    u8 m_pad25[0x0B];                  // 0x25..0x2F
    CVector m_vecNormal2;              // 0x30
};

struct SpecialModels {
    u8 m_pad00[0x02];
    u16 m_nLightEffectModels[8];    // 0x02..0x11
    u8 m_pad12[0x18];               // 0x12..0x29
    u16 m_nParkingMeterModel1;      // 0x2A
    u16 m_nParkingMeterModel2;      // 0x2C
    u8 m_pad2E[0x1E];
    u16 m_nFireHydrantModel;        // 0x4C
    u8 m_pad4E[0x3C];
    u16 m_nExplosiveThingModel1;    // 0x8A
    u8 m_pad8C[0x32];
    u16 m_nExplosiveThingModel2;    // 0xBE
    u16 m_nExplosiveThingModel3;    // 0xC0
    u8 m_padC2[0x32];               // 0xC2..0xF3
    u16 m_nBeachballModel;          // 0xF4
};

extern "C" {
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern f32 D_004887C8;
    extern f32 D_004887CC;
    extern CPhysical* D_004CD2D8;
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8 D_004CD2D1;
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u8 D_006EE290;
    extern u8 gScriptNetContext[] __asm__("D_006EDEC0");
    extern s32 D_006F3B90;
    extern s32 D_006F3380;
    extern u16 ms_nCurrentScanCode __asm__("D_00486468");
    extern u8 D_006F3390[];
    extern u8 D_006F2B80[];
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 D_004CD2D5;
    extern s32 IsEntityInCurrentZone(CPhysical* self) __asm__("FUN_0010d438");
    extern s32 FUN_003c51c0(CPhysical* self);
    extern s32 IsPedPlayer(CPhysical* self) __asm__("FUN_0020c310");
    extern u32 GetRandomNumber(void) __asm__("FUN_00408058");
    extern void FUN_001330d0(CPhysical* other, void* colPoint);
    extern void CGlass_WindowRespondsToCollision(f32 impulse, CPhysical* other, CVectorPad* vel, void* colPoint, s32) __asm__("FUN_0012ec90");
    extern void CParticleObject_AddObject(s32, CVectorPad*, s32) __asm__("FUN_00228e88");
    extern void CPickups_CreateSomeMoney(CVectorPad*, u32) __asm__("FUN_001e17f0");
    extern void CGlass_WindowRespondsToSoftCollision(f32 impulse, CPhysical* other) __asm__("FUN_0012f248");
    extern void CPhysical_AddToMovingList(CPhysical* other) __asm__("FUN_00347c28");
    extern s32 FUN_003c4170(f32 radius, CEntity* other, CVector* center);
    extern void CEntity_RegisterReference(CEntity* other, void* out) __asm__("FUN_0036d480");
    extern void Audio_ReportCollision(f32 imp, f32 maxVelSq, void* pos, CPhysical* self, CPhysical* other, u8, u8) __asm__("FUN_002fa7e0");
    extern f32 CSurfaceTable_GetAdhesiveLimit(void* colPoint) __asm__("FUN_0036c4f8");
    extern void CCarCtrl_SwitchVehicleToRealPhysics(CPhysical* other) __asm__("FUN_0043b558");
    extern void CPhysical_ApplyMoveForce(f32 jx, f32 jy, f32 jz, CPhysical* self) __asm__("FUN_00347d20");
    extern void CPhysical_ApplyTurnForce(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, CPhysical* self) __asm__("FUN_00347e78");
    extern void FUN_00348808(f32 jx, f32 jy, f32 jz, f32 px, f32 py, f32 pz, CPhysical* self);
    extern s32 CSurfaceTable_GetAdhesionGroup(u8 surfaceType) __asm__("FUN_0036c558");
    extern void CParticle_AddParticle(s32 type, CVectorPad* pos, CVectorPad* dir, CEntity* entity, f32 size, s32 rotSpeed, s32 rotation, s32 frame, s32 lifespan) __asm__("FUN_001e9040");
    extern s32 FUN_003c3f58(CPhysical* self, CEntity* other);
    extern s32 CCollision_ProcessColModels(const CMatrix* matA, CColModel* modelA, const CMatrix* matB, CColModel* modelB, CColPoint* colPoints, CColPoint* linePoints, f32* lineDists) __asm__("FUN_002b8ed0");
    extern void CWorld_Remove(CPhysical* self, s32) __asm__("FUN_0018fa50");
    extern void CPlaceable_SetPosn(f32 x, f32 y, f32 z, CPhysical* self) __asm__("FUN_00472688");
    extern void UpdateRwFrame(CPhysical* self) __asm__("FUN_003c3208");
    extern void CWorld_Add(CPhysical* self) __asm__("FUN_0018f8f8");
    extern u8 func_00470C20[];
    void SetFrictionMoveSpeed(CPhysical* self, const CVectorPad* v) __asm__("FUN_003562c0");
}

extern "C" {
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
}

static inline f32 PhysSqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 PhysFabs(f32 x) {
    return (x < 0.0f) ? -x : x;
}


static inline u64 PhysEntFlags(CEntity* entity) {
    return entity->m_nFlags;
}

static inline u64 PhysFlags64(CPhysical* physical) {
    return physical->m_nPhysicalFlags;
}

static inline SpecialModels* GetSpecialModels() {
    return (SpecialModels*)gpModelIndices;
}

static inline bool IsLightWithoutShift(s16 modelIndex) {
    SpecialModels* models = GetSpecialModels();
    return modelIndex == models->m_nLightEffectModels[0] ||
           modelIndex == models->m_nLightEffectModels[4] ||
           modelIndex == models->m_nLightEffectModels[5] ||
           modelIndex == models->m_nLightEffectModels[6] ||
           modelIndex == models->m_nLightEffectModels[7];
}

static inline bool IsBodyPart(s16 modelIndex) {
    return modelIndex == 0x13C || modelIndex == 0x13D;
}

static inline CBaseModelInfo* GetModelInfoByIndex(s16 modelIndex) {
    return ((s32)modelIndex < ms_numModelInfos) ? ms_modelInfoPtrs[modelIndex] : NULL;
}

static inline bool IsGlassModel(s16 modelIndex) {
    CBaseModelInfo* modelInfo = GetModelInfoByIndex(modelIndex);
    return modelInfo != NULL &&
           (modelInfo->m_type == MITYPE_SIMPLE || modelInfo->m_type == MITYPE_MLO) &&
           ((CSimpleModelInfo*)modelInfo)->IsGlass();
}

static inline s32 CallObjectCollisionCheck(CPhysical* object) {
    typedef s32 (*CheckFn)(CPhysical*);
    return ((CheckFn)((void**)object->m_vtable)[0x14 / 4])(object);
}

extern "C" {

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplyCollision(CColPoint& colPoint, f32& impulse) {
    const CVectorPad& normal = colPoint.m_vecNormal;

    if (m_bPedPhysics) {
        f32 speed = DotProduct(m_vecFrictionMoveSpeed, normal);
        if (speed >= 0.0f) {
            return false;
        }
        impulse = -speed * m_fMass;
        f32 invMass = 1.0f / m_fMass;
        CVectorPad newSpeed;
        newSpeed.x = m_vecFrictionMoveSpeed.x + invMass * impulse * normal.x;
        newSpeed.y = m_vecFrictionMoveSpeed.y + invMass * impulse * normal.y;
        newSpeed.z = m_vecFrictionMoveSpeed.z + invMass * impulse * normal.z;
        ::SetFrictionMoveSpeed(this, &newSpeed);
        return true;
    }

    CVectorPad pointPos = colPoint.m_vecPosition - GetPosition();
    f32 normalSpeed = DotProduct(GetSpeed(pointPos), normal);
    if (normalSpeed >= 0.0f) {
        return false;
    }

    CVectorPad centreOfMass = Multiply3x3(m_matrix, CentreOfMass());
    CVectorPad offset = pointPos - centreOfMass;
    CVectorPad angular = CrossProduct(offset, normal);

    f32 denom = 1.0f / m_fMass + angular.MagnitudeSqr() / m_fTurnMass;
    impulse = -(m_fElasticity + 1.0f) * normalSpeed * (1.0f / denom);

    CVectorPad j = normal * impulse;
    if (IsVehicle() && normal.z < 0.7f) {
        j.z *= 0.3f;
    }

    if (m_bInfiniteMass) {
        return true;
    }

    CPhysical_ApplyMoveForce(j.x, j.y, j.z, this);
    if (IsVehicle() && CWorld::NoMoreCollisionTorque()) {
        return true;
    }
    CPhysical_ApplyTurnForce(j.x, j.y, j.z, pointPos.x, pointPos.y, pointPos.z, this);
    return true;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034ac70);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplyCollision(CPhysical* other, CColPoint& colPoint, f32& impulseA, f32& impulseB) {
    CPed* otherPed = other->IsPed() ? (CPed*)other : NULL;
    CPed* selfPed = IsPed() ? (CPed*)this : NULL;
    bool samePed = false;

    if (this == D_004CD2D8 || other == D_004CD2D8) {
        return false;
    }

    f32 scale1;
    if (!other->m_bPedPhysics) {
        scale1 = m_bIsHeavy ? 2.0f : 1.0f;
    } else {
        scale1 = 10.0f;
        if (otherPed != NULL) {
            samePed = (otherPed->m_pCurrentPhysSurface == selfPed);
        }
    }

    f32 scale2;
    bool bSamePed2 = false;
    if (!m_bPedPhysics) {
        scale2 = other->m_bIsHeavy ? 2.0f : 1.0f;
    } else {
        if (selfPed != NULL && selfPed->IsPlayer() != 0 && other->IsVehicle() &&
            (other->m_nEntityStatus == STATUS_ABANDONED || other->m_nEntityStatus == STATUS_WRECKED || m_bHasHitWall)) {
            f32 diff = other->m_fMass - 2000.0f;
            if (diff < 0.0f) diff = 0.0f;
            scale2 = 1.0f / (diff * 0.0002f + 1.0f);
        } else {
            scale2 = 10.0f;
        }
        if (IsPed()) {
            bSamePed2 = (selfPed->m_pCurrentPhysSurface == other);
        }
    }

    bool bFlag = (other->m_bInfiniteMass && !other->m_bAffectedByGravity);
    if (bFlag) {
        bSamePed2 = false;
    }

    CVectorPad com1 = Multiply3x3(m_matrix, m_vecCentreOfMass);
    CVectorPad com2 = Multiply3x3(other->m_matrix, other->m_vecCentreOfMass);

    if ((IsVehicle() && other->IsObject() && ((CObject*)other)->m_bCollisionStreetLight) ||
        (other->IsVehicle() && IsObject() && ((CObject*)this)->m_bCollisionStreetLight)) {
        colPoint.m_vecNormal.z = 0.0f;
    }

    if (other->GetIsStatic() && !bFlag) {
        if (!m_bPedPhysics) {
            CVectorPad r1 = colPoint.m_vecPosition - m_matrix.pos;
            CVectorPad w1 = m_vecTurnSpeed + m_vecTurnFriction;
            CVectorPad v1 = CrossProduct(w1, r1) + m_vecFrictionMoveSpeed + m_vecMoveFriction;
            const CVectorPad& normal = colPoint.m_vecNormal;
            f32 relVel = DotProduct(v1, normal);
            if (relVel < 0.0f) {
                if (!other->IsObject()) {
                    if (!other->m_bInfiniteMass) {
                        other->SetIsStatic(false);
                        ((CPlayerInfo*)gPlayers)[PlayerInFocus].m_nHavocLevel += 2;
                        CStats::PropertyDamage += 0x1E + (GetRandomNumber() & 0xFFFF) % 0x1E;
                        goto CheckFreeze;
                    }
                } else {
                    CObject* otherObj = (CObject*)other;
                    CVectorPad offset = r1 - com1;
                    CVectorPad angular = CrossProduct(offset, normal);
                    f32 m1 = 1.0f / (1.0f / m_fMass + angular.MagnitudeSqr() / m_fTurnMass);
                    f32 imp = !m_bHasHitWall ? -(m_fElasticity + 1.0f) * relVel * m1 : relVel * -m1;
                    impulseA = imp;
                    impulseB = imp;
                    if (otherObj->m_nCollisionDamageEffect != 0 && imp > 20.0f) {
                        otherObj->ObjectDamage(imp);
                        if (!other->m_bFlag9) {
                            if (!m_bInfiniteMass) {
                                f32 jx = imp * (normal.x * 0.2f);
                                f32 jy = imp * (normal.y * 0.2f);
                                f32 jz = imp * (normal.z * 0.2f);
                                CPhysical_ApplyMoveForce(jx, jy, jz, this);
                                CPhysical_ApplyTurnForce(jx, jy, jz, r1.x, r1.y, r1.z, this);
                            }
                            return false;
                        }
                    }
                    f32 dmgThresh = otherObj->m_fUprootLimit;
                    bool doSmash = false;
                    if (dmgThresh > 0.0f) {
                        if (impulseA > dmgThresh) {
                            doSmash = true;
                        }
                    } else if (m_bIsStuck) {
                        doSmash = true;
                    }
                    if (doSmash && !other->m_bInfiniteMass) {
                        if (IsGlassModel(other->m_nModelIndex)) {
                            CGlass_WindowRespondsToCollision(impulseA, other, &m_vecFrictionMoveSpeed, &colPoint, 0);
                        } else {
                            other->SetIsStatic(false);
                        }
                        SpecialModels* specialModels = GetSpecialModels();
                        if ((s32)other->m_nModelIndex == (s32)specialModels->m_nFireHydrantModel &&
                            !otherObj->m_bCollisionDamaged) {
                            CVectorPad pos = other->m_matrix.pos;
                            pos.z -= 0.5f;
                            CParticleObject_AddObject(5, &pos, 1);
                            CParticleObject_AddObject(6, &pos, 1);
                            otherObj->m_bCollisionDamaged = true;
                            goto CheckFreeze;
                        }
                        if (((s32)other->m_nModelIndex == (s32)specialModels->m_nParkingMeterModel1 ||
                             (s32)other->m_nModelIndex == (s32)specialModels->m_nParkingMeterModel2) &&
                            !otherObj->m_bCollisionDamaged) {
                            CVectorPad pos = other->m_matrix.pos;
                            CPickups_CreateSomeMoney(&pos, (GetRandomNumber() & 0xFFFF) % 100);
                            otherObj->m_bCollisionDamaged = true;
                            goto CheckFreeze;
                        }
                        if (other->IsObject()) {
                            if (CallObjectCollisionCheck(other) == 0) {
                                u16 mid = (u16)other->m_nModelIndex;
                                if (mid != specialModels->m_nExplosiveThingModel1 &&
                                    mid != specialModels->m_nExplosiveThingModel2 &&
                                    mid != specialModels->m_nExplosiveThingModel3) {
                                    otherObj->m_bCollisionDamaged = true;
                                    goto CheckFreeze;
                                }
                            }
                        }
                        goto CheckFreeze;
                    }
                    if (IsGlassModel(other->m_nModelIndex)) {
                        CGlass_WindowRespondsToSoftCollision(impulseA, other);
                    }
                    f32 j = impulseA;
                    f32 jx = j * normal.x;
                    f32 jy = j * normal.y;
                    f32 jz = j * normal.z;
                    if (IsVehicle() && normal.z < 0.7f) {
                        jz *= 0.3f;
                    }
                    if (m_bInfiniteMass) {
                        return true;
                    }
                    CPhysical_ApplyMoveForce(jx, jy, jz, this);
                    if (IsVehicle() && CWorld::NoMoreCollisionTorque()) {
                        return true;
                    }
                    CPhysical_ApplyTurnForce(jx, jy, jz, r1.x, r1.y, r1.z, this);
                    return true;
                }
            }
        } else {
            const CVectorPad& normal = colPoint.m_vecNormal;
            f32 relVel = DotProduct(m_vecFrictionMoveSpeed, normal);
            if (relVel < 0.0f) {
                if (other->IsObject()) {
                    CObject* otherObj = (CObject*)other;
                    impulseA = -relVel * m_fMass;
                    impulseB = impulseA;
                    f32 dmgThresh = otherObj->m_fUprootLimit;
                    if (dmgThresh <= 0.0f || impulseA <= dmgThresh) {
                        if (IsGlassModel(other->m_nModelIndex)) {
                            CGlass_WindowRespondsToSoftCollision(impulseA, other);
                        }
                        if (!m_bInfiniteMass) {
                            f32 invMass = 1.0f / m_fMass;
                            f32 k = m_fElasticity + 1.0f;
                            CVectorPad newVel;
                            newVel.x = m_vecFrictionMoveSpeed.x + invMass * impulseA * (k * normal.x);
                            newVel.y = m_vecFrictionMoveSpeed.y + invMass * impulseA * (k * normal.y);
                            newVel.z = m_vecFrictionMoveSpeed.z + invMass * impulseA * (k * normal.z);
                            ::SetFrictionMoveSpeed(this, &newVel);
                        }
                        return true;
                    }
                    if (IsGlassModel(other->m_nModelIndex)) {
                        CGlass_WindowRespondsToCollision(impulseA, other, &m_vecFrictionMoveSpeed, &colPoint, 0);
                    } else if (!other->m_bInfiniteMass) {
                        other->SetIsStatic(false);
                        ((CPlayerInfo*)gPlayers)[PlayerInFocus].m_nHavocLevel += 2;
                        CStats::PropertyDamage += 0x1E + (GetRandomNumber() & 0xFFFF) % 0x1E;
                    }
                } else if (!other->m_bInfiniteMass) {
                    other->SetIsStatic(false);
                }
                if (other->m_bInfiniteMass) {
                    impulseA = -relVel * m_fMass;
                    impulseB = 0.0f;
                    if (!m_bInfiniteMass) {
                        f32 invMass = 1.0f / m_fMass;
                        f32 k = m_fElasticity + 1.0f;
                        CVectorPad newVel;
                        newVel.x = m_vecFrictionMoveSpeed.x + invMass * impulseA * (k * normal.x);
                        newVel.y = m_vecFrictionMoveSpeed.y + invMass * impulseA * (k * normal.y);
                        newVel.z = m_vecFrictionMoveSpeed.z + invMass * impulseA * (k * normal.z);
                        ::SetFrictionMoveSpeed(this, &newVel);
                    }
                    return true;
                }
            }
        }
    CheckFreeze:
        if (other->GetIsStatic()) {
            return false;
        }
        if (!other->m_bInfiniteMass) {
            CPhysical_AddToMovingList(other);
        }
    }

    if (!m_bPedPhysics) {
        if (other->m_bPedPhysics) {
            CVectorPad r1 = colPoint.m_vecPosition - m_matrix.pos;
            CVectorPad w1 = m_vecTurnSpeed + m_vecTurnFriction;
            CVectorPad d1 = r1 - com1;
            const CVectorPad& normal = colPoint.m_vecNormal;
            CVectorPad angular = CrossProduct(d1, normal);
            f32 m2 = other->m_fMass * scale2;
            CVectorPad v1Pre = CrossProduct(w1, r1) + m_vecFrictionMoveSpeed + m_vecMoveFriction;
            f32 v1 = DotProduct(v1Pre, normal);
            f32 v2 = DotProduct(other->m_vecFrictionMoveSpeed, normal);
            f32 m1 = 1.0f / (1.0f / (m_fMass * scale1) + angular.MagnitudeSqr() / (m_fTurnMass * scale1));
            f32 vAvg = (m1 * v1 + m2 * v2) / (m1 + m2);
            if (v1 - vAvg >= 0.0f) {
                return false;
            }
            f32 elast = (m_fElasticity + other->m_fElasticity) * 0.5f;
            f32 tv1 = !m_bHasHitWall ? -(v1 - vAvg) * elast + vAvg : vAvg;
            f32 tv2 = !other->m_bHasHitWall ? (vAvg - v2) * elast + vAvg : vAvg;
            f32 imp2 = (v2 - tv2) * m2;
            impulseA = (tv1 - v1) * m1;
            impulseB = imp2;
            f32 s2 = -imp2 / scale2;
            f32 s1 = impulseA / scale1;
            f32 j1x = s1 * normal.x, j1y = s1 * normal.y, j1z = s1 * normal.z;
            f32 j2x = s2 * normal.x, j2y = s2 * normal.y, j2z = s2 * normal.z;
            if (!m_bInfiniteMass && !samePed) {
                if (j1z < 0.0f) j1z = 0.0f;
                CPhysical_ApplyMoveForce(j1x, j1y, j1z, this);
                CPhysical_ApplyTurnForce(j1x, j1y, j1z, r1.x, r1.y, r1.z, this);
            }
            if (other->m_bInfiniteMass) {
                return true;
            }
            if (j2z < 0.0f) {
                j2z = 0.0f;
                if (PhysFabs(v1) < 0.01f) {
                    j2x *= 0.5f;
                    j2y *= 0.5f;
                }
            }
            if (samePed) {
                j2x += j2x;
                j2y += j2y;
            }
            CPhysical_ApplyMoveForce(j2x, j2y, j2z, other);
            return true;
        }

        CVectorPad r2 = colPoint.m_vecPosition - other->m_matrix.pos;
        CVectorPad r1 = colPoint.m_vecPosition - m_matrix.pos;
        CVectorPad w2 = other->m_vecTurnSpeed + other->m_vecTurnFriction;
        CVectorPad d2 = r2 - com2;
        CVectorPad d1 = r1 - com1;
        const CVectorPad& normal = colPoint.m_vecNormal;
        CVectorPad c2 = CrossProduct(d2, normal);
        CVectorPad c1 = CrossProduct(d1, normal);
        f32 m2 = 1.0f / (1.0f / (other->m_fMass * scale2) + c2.MagnitudeSqr() / (other->m_fTurnMass * scale2));
        f32 m1 = 1.0f / (1.0f / (m_fMass * scale1) + c1.MagnitudeSqr() / (m_fTurnMass * scale1));
        CVectorPad w1 = m_vecTurnSpeed + m_vecTurnFriction;
        CVectorPad v1Pre = CrossProduct(w1, r1) + m_vecFrictionMoveSpeed + m_vecMoveFriction;
        f32 v1 = DotProduct(v1Pre, normal);
        CVectorPad v2Pre = CrossProduct(w2, r2) + other->m_vecFrictionMoveSpeed + other->m_vecMoveFriction;
        f32 v2 = DotProduct(v2Pre, normal);
        f32 vAvg = (m1 * v1 + m2 * v2) / (m1 + m2);
        if (v1 - vAvg >= 0.0f) {
            return false;
        }
        f32 elast = (m_fElasticity + other->m_fElasticity) * 0.5f;
        f32 tv1 = !m_bHasHitWall ? -(v1 - vAvg) * elast + vAvg : vAvg;
        f32 tv2 = !other->m_bHasHitWall ? (vAvg - v2) * elast + vAvg : vAvg;
        f32 imp2 = (v2 - tv2) * m2;
        impulseA = (tv1 - v1) * m1;
        impulseB = imp2;
        f32 s2 = -imp2 / scale2;
        f32 s1 = impulseA / scale1;
        f32 j1x = s1 * normal.x, j1y = s1 * normal.y, j1z = s1 * normal.z;
        f32 j2x = s2 * normal.x, j2y = s2 * normal.y, j2z = s2 * normal.z;

        if (IsVehicle() && !m_bHasHitWall) {
            if (normal.z < 0.7f) j1z *= 0.3f;
            if (m_nEntityStatus == STATUS_PLAYER) {
                r1.x *= 0.8f; r1.y *= 0.8f; r1.z *= 0.8f;
            }
            if (CWorld::NoMoreCollisionTorque()) {
                (this)->ApplyFrictionMoveForce(j1x * -0.3f, j1y * -0.3f, j1z * -0.3f);
                FUN_00348808(j1x * -0.3f, j1y * -0.3f, j1z * -0.3f, r1.x, r1.y, r1.z, this);
            }
        }
        if (other->IsVehicle() && !other->m_bHasHitWall) {
            if (-normal.z < 0.7f) j2z *= 0.3f;
            if (other->m_nEntityStatus == STATUS_PLAYER) {
                r2.x *= 0.8f; r2.y *= 0.8f; r2.z *= 0.8f;
            }
            if (CWorld::NoMoreCollisionTorque()) {
                (this)->ApplyFrictionMoveForce(j2x * -0.3f, j2y * -0.3f, j2z * -0.3f);
                FUN_00348808(j2x * -0.3f, j2y * -0.3f, j2z * -0.3f, r2.x, r2.y, r2.z, this);
            }
        }
        if (!m_bInfiniteMass) {
            CPhysical_ApplyMoveForce(j1x, j1y, j1z, this);
            CPhysical_ApplyTurnForce(j1x, j1y, j1z, r1.x, r1.y, r1.z, this);
        }
        if (other->m_bInfiniteMass) {
            return true;
        }
        if (other->m_bIsInSafePosition) {
            CVectorPad negVel;
            negVel.x = -other->m_vecFrictionMoveSpeed.x;
            negVel.y = -other->m_vecFrictionMoveSpeed.y;
            negVel.z = -other->m_vecFrictionMoveSpeed.z;
            ::SetFrictionMoveSpeed(other, &negVel);
            other->m_vecTurnSpeed.x = -other->m_vecTurnSpeed.x;
            other->m_vecTurnSpeed.y = -other->m_vecTurnSpeed.y;
            other->m_vecTurnSpeed.z = -other->m_vecTurnSpeed.z;
            other->ApplyTurnSpeed();
            other->ApplyMoveSpeed();
            negVel.x = -other->m_vecFrictionMoveSpeed.x;
            negVel.y = -other->m_vecFrictionMoveSpeed.y;
            negVel.z = -other->m_vecFrictionMoveSpeed.z;
            ::SetFrictionMoveSpeed(other, &negVel);
            other->m_vecTurnSpeed.x = -other->m_vecTurnSpeed.x;
            other->m_vecTurnSpeed.y = -other->m_vecTurnSpeed.y;
            other->m_vecTurnSpeed.z = -other->m_vecTurnSpeed.z;
            other->m_bIsInSafePosition = false;
        }
        CPhysical_ApplyMoveForce(j2x, j2y, j2z, other);
        CPhysical_ApplyTurnForce(j2x, j2y, j2z, r2.x, r2.y, r2.z, other);
        return true;
    } else if (other->m_bPedPhysics) {
        f32 m1 = m_fMass;
        f32 m2 = other->m_fMass;
        const CVectorPad& normal = colPoint.m_vecNormal;
        f32 v2 = DotProduct(other->m_vecFrictionMoveSpeed, normal);
        f32 v1 = DotProduct(m_vecFrictionMoveSpeed, normal);
        bool bothPeds = false;
        f32 vAvg;
        if (IsPed() && selfPed->m_nPedState == 0xB) { // PED_FOLLOW_PATH
            bothPeds = true;
            vAvg = ((m1 + m1) * v1 + m2 * v2) / (m1 + m1 + m2);
        } else {
            vAvg = (v2 < 0.0f) ? v2 : 0.0f;
        }
        if (v1 - vAvg >= 0.0f) {
            return false;
        }
        f32 elast = (m_fElasticity + other->m_fElasticity) * 0.5f;
        f32 tv1 = !m_bHasHitWall ? -(v1 - vAvg) * elast + vAvg : vAvg;
        f32 imp1 = (tv1 - v1) * m1;
        impulseA = imp1;
        if (!m_bInfiniteMass) {
            CPhysical_ApplyMoveForce(imp1 * normal.x, imp1 * normal.y, imp1 * normal.z, this);
        }
        if (!bothPeds || v2 - vAvg >= 0.0f) {
            return true;
        }
        f32 tv2 = !other->m_bHasHitWall ? -(v2 - vAvg) * elast + vAvg : vAvg;
        f32 imp2 = (v2 - tv2) * m2;
        impulseB = imp2;
        if (!other->m_bInfiniteMass) {
            CPhysical_ApplyMoveForce(-imp2 * normal.x, -imp2 * normal.y, -imp2 * normal.z, other);
        }
        return true;
    } else {
        CVectorPad r2 = colPoint.m_vecPosition - other->m_matrix.pos;
        CVectorPad w2 = other->m_vecTurnSpeed + other->m_vecTurnFriction;
        CVectorPad d2 = r2 - com2;
        const CVectorPad& normal = colPoint.m_vecNormal;
        CVectorPad c2 = CrossProduct(d2, normal);
        f32 m1 = m_fMass * scale1;
        f32 v1 = DotProduct(m_vecFrictionMoveSpeed, normal);
        f32 m2 = 1.0f / (1.0f / (other->m_fMass * scale2) + c2.MagnitudeSqr() / (other->m_fTurnMass * scale2));
        CVectorPad v2Pre = CrossProduct(w2, r2) + other->m_vecFrictionMoveSpeed + other->m_vecMoveFriction;
        f32 v2 = DotProduct(v2Pre, normal);
        f32 vAvg = bFlag ? v2 : (m1 * v1 + m2 * v2) / (m1 + m2);
        if (v1 - vAvg >= 0.0f) {
            return false;
        }
        f32 elast = (m_fElasticity + other->m_fElasticity) * 0.5f;
        f32 tv1 = !m_bHasHitWall ? -(v1 - vAvg) * elast + vAvg : vAvg;
        f32 tv2 = !other->m_bHasHitWall ? (vAvg - v2) * elast + vAvg : vAvg;
        f32 imp2 = (v2 - tv2) * m2;
        impulseA = (tv1 - v1) * m1;
        impulseB = imp2;
        f32 s1 = impulseA / scale1;
        f32 s2 = -(imp2 / scale2);
        f32 j1x = s1 * normal.x, j1y = s1 * normal.y, j1z = s1 * normal.z;
        f32 j2x = s2 * normal.x, j2y = s2 * normal.y, j2z = s2 * normal.z;
        if (!m_bInfiniteMass) {
            if (j1z < 0.0f) j1z = 0.0f;
            if (bSamePed2) {
                j1x += j1x;
                j1y += j1y;
            }
            CPhysical_ApplyMoveForce(j1x, j1y, j1z, this);
        }
        if (other->m_bInfiniteMass || bSamePed2) {
            return true;
        }
        CPhysical_ApplyMoveForce(j2x, j2y, j2z, other);
        CPhysical_ApplyTurnForce(j2x, j2y, j2z, r2.x, r2.y, r2.z, other);
        return true;
    }
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034b128);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplyCollisionAlt(CEntity* other, CColPoint& colPoint, f32& impulse, CVectorPad& moveSpeed, CVectorPad& turnSpeed) {
    if (this == D_004CD2D8 || other == D_004CD2D8) {
        return false;
    }
    if ((s32)m_nModelIndex == (s32)GetSpecialModels()->m_nBeachballModel) {
        if (other != FindPlayerPed()) {
            static_cast<CObject*>(this)->m_nBeachballBounces = 0;
        }
    }

    const CVectorPad& normal = colPoint.m_vecNormal;
    if (m_bPedPhysics) {
        f32 normalSpeed = DotProduct(m_vecFrictionMoveSpeed, normal);
        if (normalSpeed >= 0.0f) {
            return false;
        }
        impulse = -normalSpeed * m_fMass;
        f32 invMass = 1.0f / m_fMass;
        CVectorPad newSpeed;
        newSpeed.x = m_vecFrictionMoveSpeed.x + invMass * impulse * normal.x;
        newSpeed.y = m_vecFrictionMoveSpeed.y + invMass * impulse * normal.y;
        newSpeed.z = m_vecFrictionMoveSpeed.z + invMass * impulse * normal.z;
        ::SetFrictionMoveSpeed(this, &newSpeed);
        return true;
    }

    CVectorPad pointPos = colPoint.m_vecPosition - m_matrix.pos;
    CVectorPad speed = GetSpeed(pointPos);
    f32 normalSpeed = DotProduct(speed, normal);
    if (normalSpeed >= 0.0f) {
        return false;
    }

    CVectorPad offset = pointPos - Multiply3x3(m_matrix, CentreOfMass());
    CVectorPad angular = CrossProduct(offset, normal);
    f32 effMass = 1.0f / (1.0f / m_fMass + angular.MagnitudeSqr() / m_fTurnMass);

    s32 elasticityType = 0;
    f32 minSpeed = ms_fTimeStep * 0.008f;
    if (IsObject()) {
        elasticityType = 1;
    } else if (IsVehicle() && !m_bIsInWater) {
        s32 vehicleType = static_cast<CVehicle*>(this)->m_vehType;
        if ((vehicleType == 6 || vehicleType == 8) &&
            (m_nEntityStatus == STATUS_ABANDONED || m_nEntityStatus == STATUS_WRECKED)) {
            minSpeed *= 1.3f;
            elasticityType = 3;
        } else if (vehicleType == 1 || vehicleType == 2) {
            minSpeed *= 1.2f;
            elasticityType = 4;
        } else if (m_matrix.at.z < -0.3f) {
            minSpeed *= 1.1f;
            elasticityType = 2;
        }
    }

    if (elasticityType == 1 && !m_bHasContacted &&
        PhysFabs(m_vecFrictionMoveSpeed.x) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.y) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.z) < minSpeed + minSpeed) {
        impulse = normalSpeed * effMass * -0.98f;
    }

    f32 appliedImpulse;
    if (elasticityType == 3 &&
        PhysFabs(m_vecFrictionMoveSpeed.x) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.y) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.z) < minSpeed + minSpeed) {
        appliedImpulse = normalSpeed * effMass * -0.8f;
    } else if (elasticityType == 2 &&
        PhysFabs(m_vecFrictionMoveSpeed.x) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.y) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.z) < minSpeed + minSpeed) {
        appliedImpulse = normalSpeed * effMass * -0.92f;
    } else if (elasticityType == 4 &&
        PhysFabs(m_vecFrictionMoveSpeed.x) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.y) < minSpeed &&
        PhysFabs(m_vecFrictionMoveSpeed.z) < minSpeed + minSpeed) {
        appliedImpulse = normalSpeed * effMass * -0.8f;
    } else {
        f32 elasticity = m_fElasticity;
        if (IsVehicle()) {
            s32 vehicleType = static_cast<CVehicle*>(this)->m_vehType;
            if ((vehicleType == 1 || vehicleType == 2) &&
                (colPoint.m_nSurfaceTypeB == SURFACE_WOOD_SOLID || normal.z < 0.5f)) {
                elasticity += elasticity;
            }
        }
        appliedImpulse = -(elasticity + 1.0f) * normalSpeed * effMass;
    }

    impulse = appliedImpulse;
    f32 jx = appliedImpulse * normal.x;
    f32 jy = appliedImpulse * normal.y;
    f32 jz = appliedImpulse * normal.z;
    f32 invMass = 1.0f / m_fMass;
    f32 dvx = invMass * jx;
    f32 dvy = invMass * jy;
    f32 dvz = invMass * jz;

    if (!IsVehicle()) {
        moveSpeed.x += dvx;
        moveSpeed.y += dvy;
        moveSpeed.z += dvz;
    } else {
        if (!m_bHasHitWall ||
            (m_vecFrictionMoveSpeed.MagnitudeSqr() <= 0.1f &&
             (other->IsBuilding() || static_cast<CPhysical*>(other)->m_bInfiniteMass))) {
            moveSpeed.x += dvx * 1.2f;
            moveSpeed.y += dvy * 1.2f;
            moveSpeed.z += dvz * 1.2f;
        } else {
            moveSpeed.x += dvx;
            moveSpeed.y += dvy;
            moveSpeed.z += dvz;
        }
        jx *= 0.8f;
        jy *= 0.8f;
        jz *= 0.8f;
    }

    f32 invTurnMass = 1.0f / m_fTurnMass;
    turnSpeed.x += invTurnMass * (offset.y * jz - offset.z * jy);
    turnSpeed.y += invTurnMass * (-offset.x * jz + offset.z * jx);
    turnSpeed.z += invTurnMass * (offset.x * jy - offset.y * jx);
    return true;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034d670);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplySpringCollision(f32 springConst, f32 springRatio, f32 bias, CVectorPad& springDir, CVectorPad& point, f32& impulse) {
    f32 compression = 1.0f - springRatio;
    if (compression <= 0.0f) {
        return true;
    }
    f32 step = ms_fTimeStep;
    if (3.0f < step) {
        step = 3.0f;
    }
    f32 impulseMag = (m_fMass * 0.008f) * 2.0f * springConst * compression * step * bias;
    impulse = impulseMag;
    f32 negMag = -impulseMag;
    CVectorPad force;
    force.x = negMag * springDir.x;
    force.y = negMag * springDir.y;
    force.z = negMag * springDir.z;
    CPhysical_ApplyMoveForce(force.x, force.y, force.z, this);
    CPhysical_ApplyTurnForce(force.x, force.y, force.z, point.x, point.y, point.z, this);
    return true;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e0e8);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplySpringCollisionAlt(f32 springConst, f32 springRatio, f32 bias, CVectorPad& springDir, CVectorPad& point, CVectorPad& forceDir, f32& impulse) {
    f32 compression = 1.0f - springRatio;
    if (compression > 0.0f) {
        if (DotProduct(springDir, forceDir) > 0.0f) {
            forceDir.x = -forceDir.x;
            forceDir.y = -forceDir.y;
            forceDir.z = -forceDir.z;
        }
        f32 step = ms_fTimeStep;
        if (3.0f < step) {
            step = 3.0f;
        }
        f32 mag = (m_fMass * 0.008f + m_fMass * 0.008f) * springConst * compression * step * bias;
        impulse = mag;
        if (m_bIsHeavy) {
            impulse = mag * 0.75f;
        }
        f32 j = impulse;
        CPhysical_ApplyMoveForce(j * forceDir.x, j * forceDir.y, j * forceDir.z, this);
        CPhysical_ApplyTurnForce(j * forceDir.x, j * forceDir.y, j * forceDir.z, point.x, point.y, point.z, this);
    }
    return true;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e1d8);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplySpringDampening(f32 damping, f32 dampingLimit, CVectorPad& springDir, CVectorPad& point, CVectorPad& speed) {
    f32 step = ms_fTimeStep;
    if (3.0f < step) {
        step = 3.0f;
    }
    damping *= step;

    f32 speedA = DotProduct(speed, springDir);
    f32 speedB = DotProduct(GetSpeed(point), springDir);

    if (m_bIsHeavy) {
        damping += damping;
    }

    f32 clamped = D_004887C8;
    if (damping <= D_004887C8) {
        clamped = damping;
        if (damping < -D_004887C8) {
            clamped = -D_004887C8;
        }
    }

    f32 fSpeed = clamped * -speedA;
    if (fSpeed > 0.0f && speedB + fSpeed > 0.0f) {
        fSpeed = (speedB < 0.0f) ? -speedB : 0.0f;
    } else if (fSpeed < 0.0f && speedB + fSpeed < 0.0f) {
        fSpeed = (speedB > 0.0f) ? -speedB : 0.0f;
    }

    CVectorPad offset = point - Multiply3x3(m_matrix, CentreOfMass());
    CVectorPad angular = CrossProduct(offset, springDir);
    f32 effMass = 1.0f / (1.0f / m_fMass + angular.MagnitudeSqr() / m_fTurnMass);
    f32 j = fSpeed * effMass;
    f32 maxJ = D_004887CC * PhysFabs(dampingLimit);
    if (maxJ < j) {
        j = maxJ;
    }
    CPhysical_ApplyMoveForce(j * springDir.x, j * springDir.y, j * springDir.z, this);
    CPhysical_ApplyTurnForce(j * springDir.x, j * springDir.y, j * springDir.z, point.x, point.y, point.z, this);
    return true;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e348);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplyFriction(f32 adhesiveLimit, CColPoint& colPoint) {
    const CVectorPad& normal = colPoint.m_vecNormal;

    if (m_bPedPhysics) {
        f32 normalSpeed = DotProduct(m_vecFrictionMoveSpeed, normal);
        CVectorPad tangentSpeed = m_vecFrictionMoveSpeed - normal * normalSpeed;
        f32 speed = PhysSqrt(tangentSpeed.MagnitudeSqr());
        if (speed > 0.0f) {
            f32 impulse = -speed;
            f32 impulseLimit = -(adhesiveLimit * (ms_fTimeStep / m_fMass));
            if (impulse < impulseLimit) {
                impulse = impulseLimit;
            }
            f32 invSpeed = 1.0f / speed;
            m_vecTurnSpeed.x += impulse * (invSpeed * tangentSpeed.x);
            m_vecTurnSpeed.y += impulse * (invSpeed * tangentSpeed.y);
            m_vecTurnSpeed.z += 0.0f;
            return true;
        }
    } else {
        CVectorPad pointPos = colPoint.m_vecPosition - GetPosition();
        CVectorPad speed = GetSpeed(pointPos);
        f32 normalSpeed = DotProduct(speed, normal);
        CVectorPad tangentSpeed = speed - normal * normalSpeed;
        f32 tangentSpeedLen = PhysSqrt(tangentSpeed.MagnitudeSqr());
        if (tangentSpeedLen > 0.0f) {
            f32 invSpeed = 1.0f / tangentSpeedLen;
            f32 impulse = -tangentSpeedLen * m_fMass;
            f32 impulseLimit = -(adhesiveLimit * 1.5f * ms_fTimeStep);
            if (impulse < impulseLimit) {
                impulse = impulseLimit;
            }
            CVectorPad frictionDir = tangentSpeed * invSpeed;
            f32 jx = impulse * frictionDir.x;
            f32 jy = impulse * frictionDir.y;
            f32 jz = impulse * frictionDir.z;
            (this)->ApplyFrictionMoveForce(jx, jy, jz);
            FUN_00348808(jx, jy, jz, pointPos.x, pointPos.y, pointPos.z, this);
            if (tangentSpeedLen > 0.1f &&
                colPoint.m_nSurfaceTypeB != SURFACE_GRASS &&
                colPoint.m_nSurfaceTypeB != SURFACE_MUD_DRY) {
                if (CSurfaceTable_GetAdhesionGroup(colPoint.m_nSurfaceTypeA) == 1) {
                    CVectorPad sparkVel;
                    sparkVel.x = tangentSpeedLen * (frictionDir.x * 0.25f);
                    sparkVel.y = tangentSpeedLen * (frictionDir.y * 0.25f);
                    sparkVel.z = tangentSpeedLen * (frictionDir.z * 0.25f);
                    for (s32 i = 0; i < 4; i++) {
                        CParticle_AddParticle(1, &colPoint.m_vecPosition, &sparkVel, NULL, 0.0f, 0, 0, 0, 0);
                    }
                }
            }
            return true;
        }
    }
    return false;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034e770);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPhysical::ApplyFriction(CPhysical* other, f32 adhesiveLimit, CColPoint& colPoint) {
    const CVectorPad& normal = colPoint.m_vecNormal;

    if (!m_bPedPhysics) {
        if (!other->m_bPedPhysics) {
            CVectorPad pointSelf = colPoint.m_vecPosition - m_matrix.pos;
            CVectorPad pointOther = colPoint.m_vecPosition - other->m_matrix.pos;

            CVectorPad speedSelf = GetSpeed(pointSelf);
            CVectorPad speedOther = other->GetSpeed(pointOther);
            CVectorPad tangentSelf = speedSelf - normal * DotProduct(speedSelf, normal);
            CVectorPad tangentOther = speedOther - normal * DotProduct(speedOther, normal);
            f32 tangentSelfLen = PhysSqrt(tangentSelf.MagnitudeSqr());
            f32 tangentOtherLen = PhysSqrt(tangentOther.MagnitudeSqr());
            if (tangentSelfLen != 0.0f) {
                tangentSelf = tangentSelf * (1.0f / tangentSelfLen);
            }

            CVectorPad torqueOther = CrossProduct(pointOther, tangentSelf);
            CVectorPad torqueSelf = CrossProduct(pointSelf, tangentSelf);
            f32 massOther = 1.0f / (1.0f / other->m_fMass + torqueOther.MagnitudeSqr() / other->m_fTurnMass);
            f32 massSelf = 1.0f / (1.0f / m_fMass + torqueSelf.MagnitudeSqr() / m_fTurnMass);
            f32 speedSum = (massSelf * tangentSelfLen + massOther * tangentOtherLen) / (massSelf + massOther);
            if (tangentSelfLen - speedSum > 0.0f) {
                f32 maxImpulse = adhesiveLimit * ms_fTimeStep;
                f32 impulseOther = (speedSum - tangentOtherLen) * massOther;
                f32 impulseSelf = (speedSum - tangentSelfLen) * massSelf;
                if (impulseSelf < -maxImpulse) impulseSelf = -maxImpulse;
                if (impulseOther > maxImpulse) impulseOther = maxImpulse;

                CVectorPad impulseVecSelf = tangentSelf * impulseSelf;
                (this)->ApplyFrictionMoveForce(impulseVecSelf.x, impulseVecSelf.y, impulseVecSelf.z);
                FUN_00348808(impulseVecSelf.x, impulseVecSelf.y, impulseVecSelf.z, pointSelf.x, pointSelf.y, pointSelf.z, this);
                CVectorPad impulseVecOther = tangentSelf * impulseOther;
                (other)->ApplyFrictionMoveForce(impulseVecOther.x, impulseVecOther.y, impulseVecOther.z);
                FUN_00348808(impulseVecOther.x, impulseVecOther.y, impulseVecOther.z, pointOther.x, pointOther.y, pointOther.z, other);
                return true;
            }
        } else {
            if (IsVehicle()) {
                return false;
            }

            CVectorPad pointSelf = colPoint.m_vecPosition - m_matrix.pos;
            CVectorPad speedSelf = GetSpeed(pointSelf);
            CVectorPad tangentSelf = speedSelf - normal * DotProduct(speedSelf, normal);
            CVectorPad tangentOther = other->m_vecFrictionMoveSpeed -
                                      normal * DotProduct(other->m_vecFrictionMoveSpeed, normal);
            f32 tangentSelfLen = PhysSqrt(tangentSelf.MagnitudeSqr());
            f32 tangentOtherLen = PhysSqrt(tangentOther.MagnitudeSqr());
            if (tangentSelfLen != 0.0f) {
                tangentSelf = tangentSelf * (1.0f / tangentSelfLen);
            }

            CVectorPad torqueSelf = CrossProduct(pointSelf, tangentSelf);
            f32 massSelf = 1.0f / (1.0f / m_fMass + torqueSelf.MagnitudeSqr() / m_fTurnMass);
            f32 massOther = other->m_fMass;
            f32 speedSum = (massSelf * tangentSelfLen + massOther * tangentOtherLen) / (massSelf + massOther);
            if (tangentSelfLen - speedSum > 0.0f) {
                f32 maxImpulse = adhesiveLimit * ms_fTimeStep;
                f32 impulseOther = (speedSum - tangentOtherLen) * massOther;
                f32 impulseSelf = (speedSum - tangentSelfLen) * massSelf;
                if (impulseSelf < -maxImpulse) impulseSelf = -maxImpulse;
                if (impulseOther > maxImpulse) impulseOther = maxImpulse;

                CVectorPad impulseVecSelf = tangentSelf * impulseSelf;
                (this)->ApplyFrictionMoveForce(impulseVecSelf.x, impulseVecSelf.y, impulseVecSelf.z);
                FUN_00348808(impulseVecSelf.x, impulseVecSelf.y, impulseVecSelf.z, pointSelf.x, pointSelf.y, pointSelf.z, this);
                CVectorPad impulseVecOther = tangentSelf * impulseOther;
                (other)->ApplyFrictionMoveForce(impulseVecOther.x, impulseVecOther.y, impulseVecOther.z);
                return true;
            }
        }
    } else if (!other->m_bPedPhysics) {
        u64 otherType = other->m_nFlags & 0xE;
        if (otherType == 4) {
            return false;
        }
        if (otherType == 0xE) {
            CSpecialCarEntity* specialCar = static_cast<CSpecialCarEntity*>(static_cast<CEntity*>(other));
            CSpecialCarAttachment* attachment = specialCar->m_pAttachedEntity;
            typedef s32 (*AttachmentFn)(CSpecialCarAttachment*, void*);
            if (((AttachmentFn)attachment->m_vtable[0x0C / 4])(attachment, func_00470C20) != 0) {
                return false;
            }
        }

        CVectorPad pointOther = colPoint.m_vecPosition - other->m_matrix.pos;
        CVectorPad speedSelf = m_vecFrictionMoveSpeed;
        CVectorPad speedOther = other->GetSpeed(pointOther);
        CVectorPad tangentSelf = speedSelf - normal * DotProduct(speedSelf, normal);
        CVectorPad tangentOther = speedOther - normal * DotProduct(speedOther, normal);
        f32 tangentSelfLen = PhysSqrt(tangentSelf.MagnitudeSqr());
        f32 tangentOtherLen = PhysSqrt(tangentOther.MagnitudeSqr());
        if (tangentSelfLen != 0.0f) {
            tangentSelf = tangentSelf * (1.0f / tangentSelfLen);
        }

        CVectorPad torqueOther = CrossProduct(pointOther, tangentSelf);
        f32 massSelf = m_fMass;
        f32 massOther = 1.0f / (1.0f / other->m_fMass + torqueOther.MagnitudeSqr() / other->m_fTurnMass);
        f32 speedSum = (massSelf * tangentSelfLen + massOther * tangentOtherLen) / (massSelf + massOther);
        if (tangentSelfLen - speedSum > 0.0f) {
            f32 maxImpulse = adhesiveLimit * ms_fTimeStep;
            f32 impulseOther = (speedSum - tangentOtherLen) * massOther;
            f32 impulseSelf = (speedSum - tangentSelfLen) * massSelf;
            if (impulseSelf < -maxImpulse) impulseSelf = -maxImpulse;
            if (impulseOther > maxImpulse) impulseOther = maxImpulse;

            CVectorPad impulseVecSelf = tangentSelf * impulseSelf;
            (this)->ApplyFrictionMoveForce(impulseVecSelf.x, impulseVecSelf.y, impulseVecSelf.z);
            CVectorPad impulseVecOther = tangentSelf * impulseOther;
            (other)->ApplyFrictionMoveForce(impulseVecOther.x, impulseVecOther.y, impulseVecOther.z);
            FUN_00348808(impulseVecOther.x, impulseVecOther.y, impulseVecOther.z, pointOther.x, pointOther.y, pointOther.z, other);
            return true;
        }
    } else {
        CVectorPad speedSelf = m_vecFrictionMoveSpeed;
        CVectorPad speedOther = other->m_vecFrictionMoveSpeed;
        CVectorPad tangentSelf = speedSelf - normal * DotProduct(speedSelf, normal);
        CVectorPad tangentOther = speedOther - normal * DotProduct(speedOther, normal);
        f32 tangentSelfLen = PhysSqrt(tangentSelf.MagnitudeSqr());
        f32 tangentOtherLen = PhysSqrt(tangentOther.MagnitudeSqr());
        if (tangentSelfLen != 0.0f) {
            tangentSelf = tangentSelf * (1.0f / tangentSelfLen);
        }

        f32 massSelf = m_fMass;
        f32 massOther = other->m_fMass;
        f32 speedSum = (massSelf * tangentSelfLen + massOther * tangentOtherLen) / (massSelf + massOther);
        if (tangentSelfLen - speedSum > 0.0f) {
            f32 maxImpulse = adhesiveLimit * ms_fTimeStep;
            f32 impulseSelf = (speedSum - tangentSelfLen) * massSelf;
            f32 impulseOther = (speedSum - tangentOtherLen) * massOther;
            if (impulseSelf < -maxImpulse) impulseSelf = -maxImpulse;
            if (impulseOther > maxImpulse) impulseOther = maxImpulse;

            CVectorPad impulseVecSelf = tangentSelf * impulseSelf;
            (this)->ApplyFrictionMoveForce(impulseVecSelf.x, impulseVecSelf.y, impulseVecSelf.z);
            CVectorPad impulseVecOther = tangentSelf * impulseOther;
            (other)->ApplyFrictionMoveForce(impulseVecOther.x, impulseVecOther.y, impulseVecOther.z);
            return true;
        }
    }
    return false;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034ec18);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPhysical::ProcessSpecialCarCollision(f32 mult, CPhysical* other, CColPoint* colPoint) {
    if ((other->m_nFlags & 0xE) != 0xE) {
        return;
    }

    CSpecialCarEntity* specialCar = static_cast<CSpecialCarEntity*>(static_cast<CEntity*>(other));
    CSpecialCarAttachment* attachment = specialCar->m_pAttachedEntity;
    if (attachment->m_nFlags & 1) {
        return;
    }
    attachment->m_nFlags |= 1;

    typedef s32 (*AttachmentTypeFn)(CSpecialCarAttachment*);
    s32 attachmentType = ((AttachmentTypeFn)attachment->m_vtable[0x24 / 4])(attachment);
    if (attachmentType != 2 && ((AttachmentTypeFn)attachment->m_vtable[0x24 / 4])(attachment) != 3) {
        return;
    }

    SpecialCarCollisionEvent event;
    event.m_nType = 0x26;
    event.m_nSurface = D_006EE290;
    event.m_nAttachmentId = attachment->m_nUnk08;

    CollisionAudioTree* tree = *reinterpret_cast<CollisionAudioTree**>(gScriptNetContext + 0x7C);
    CollisionAudioTreeNode* treeSentinel = reinterpret_cast<CollisionAudioTreeNode*>(tree);
    CollisionAudioTreeNode* node = tree->m_pRoot;
    CollisionAudioTreeNode* best = treeSentinel;
    u32 key = (u32)this;
    while (node != NULL) {
        u32 nodeKey = node->m_nKey;
        if (nodeKey < key) {
            node = node->m_pRight;
        } else {
            best = node;
            node = node->m_pLeft;
        }
    }
    CollisionAudioTreeNode* found = treeSentinel;
    if (best != treeSentinel && best->m_nKey <= key) {
        found = best;
    }
    CollisionAudioEntity* audio = (found == treeSentinel)
                                      ? NULL
                                      : static_cast<CollisionAudioEntity*>(found->m_pValue);
    if (audio == NULL) {
        return;
    }

    event.m_nEntityId = audio->m_nId;
    event.m_vecPosition.x = colPoint->m_vecPosition.x;
    event.m_vecPosition.y = colPoint->m_vecPosition.y;
    event.m_vecPosition.z = colPoint->m_vecPosition.z;
    event.m_vecNormal.x = colPoint->m_vecNormal.x * mult;
    event.m_vecNormal.y = colPoint->m_vecNormal.y * mult;
    event.m_vecNormal.z = colPoint->m_vecNormal.z * mult;
    event.m_nPiece = colPoint->m_nPieceTypeB;
    event.m_vecNormal2 = event.m_vecNormal;
    (void)event;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034fbb8);
#endif

#ifdef NON_MATCHING
}

extern "C" {
    extern void KnockPedUpBySpecialCar(f32, CPhysical*, CPhysical*) __asm__("FUN_00214bc0");
    extern void FUN_001da320(f32, CPhysical*, CPhysical*);
    extern u8 DMAudio[] __asm__("D_00520D60");
}

struct CMatrixOwned : public CMatrix {
    void* m_pMatrix;            // 0x40
    void* m_pEntry;             // 0x44
    union {
        u64 m_nFlags;           // 0x48
        struct {
            u64 m_bOwnsMatrix : 1;
            u64 m_nFlagsRest : 63;
        };
    };

    inline ~CMatrixOwned() {
        if (m_bOwnsMatrix && m_pMatrix != NULL) {
            DestroyRwMatrix(m_pMatrix);
        }
    }
};

static inline void InvertMatrixTo(CMatrixOwned& invMat, const CMatrix* mat) {
    invMat.m_pMatrix = NULL;
    invMat.m_bOwnsMatrix = 0;

    invMat.right.x = mat->right.x;
    invMat.right.y = mat->up.x;
    invMat.right.z = mat->at.x;
    invMat.right.pad = 0.0f;

    invMat.up.x = mat->right.y;
    invMat.up.y = mat->up.y;
    invMat.up.z = mat->at.y;
    invMat.up.pad = 0.0f;

    invMat.at.x = mat->right.z;
    invMat.at.y = mat->up.z;
    invMat.at.z = mat->at.z;
    invMat.at.pad = 0.0f;

    f32 px = mat->pos.x;
    f32 py = mat->pos.y;
    f32 pz = mat->pos.z;
    invMat.pos.x = -(invMat.right.x * px + invMat.up.x * py + invMat.at.x * pz);
    invMat.pos.y = -(invMat.right.y * px + invMat.up.y * py + invMat.at.y * pz);
    invMat.pos.z = -(invMat.right.z * px + invMat.up.z * py + invMat.at.z * pz);
    invMat.pos.pad = 1.0f;
}

typedef s32 (*SpecialCarAttachmentTypeFn)(CSpecialCarAttachment*);
typedef s32 (*SpecialCarAttachmentCheckFn)(CSpecialCarAttachment*, void*);

static inline CSpecialCarAttachment* GetSpecialCarAttachment(CPhysical* entity) {
    CSpecialCarEntity* specialCar = static_cast<CSpecialCarEntity*>(static_cast<CEntity*>(entity));
    return specialCar->m_pAttachedEntity;
}

static inline void RecordBestCollision(CPhysical* self, CPhysical* other, f32 impulse,
                                       CColPoint* colPoint, u8 piece) {
    if (self->m_fDamageImpulse < impulse) {
        self->m_pDamageEntity = other;
        self->m_nDamagePieceType = (s16)piece;
        self->m_fDamageImpulse = impulse;
        CEntity_RegisterReference(other, &self->m_pDamageEntity);
        self->DamageNormal() = colPoint->m_vecNormal;
    }
}

static inline void RecordBestCollision(CPhysical* self, CPhysical* other, f32 impulse,
                                       CColPoint& colPoint, u8 piece) {
    RecordBestCollision(self, other, impulse, &colPoint, piece);
}

static inline s32 CallProcessEntityCollision(CPhysical* self, CPhysical* other, CColPoint* colPoints) {
    typedef s32 (*ColFn)(CPhysical*, CPhysical*, CColPoint*);
    return ((ColFn)((void**)self->m_vtable)[0x6C / 4])(self, other, colPoints);
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPhysical::ProcessCollisionSectorList(CPtrListDoubleLink* sectorLists) {
    if (D_006F3380 == 0) {
        D_006F3380 = 1;
    }

    s32 listIdx = 11;
    s32 ret = 0;
    CColPoint* colPoints = reinterpret_cast<CColPoint*>(D_006F2B80);
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    f32 cx = colModel->m_boundSphere.m_vecCenter.x;
    f32 cy = colModel->m_boundSphere.m_vecCenter.y;
    f32 cz = colModel->m_boundSphere.m_vecCenter.z;
    CVector center;
    center.x = m_matrix.right.x * cx + m_matrix.up.x * cy + m_matrix.at.x * cz + m_matrix.pos.x;
    center.y = m_matrix.right.y * cx + m_matrix.up.y * cy + m_matrix.at.y * cz + m_matrix.pos.y;
    center.z = m_matrix.right.z * cx + m_matrix.up.z * cy + m_matrix.at.z * cz + m_matrix.pos.z;
    f32 radius = colModel->m_boundSphere.m_fRadius + 1.0f;

    CPtrListDoubleLink* curList = sectorLists;
    if (IsSpecialEntity()) {
        listIdx = 10;
        curList = sectorLists + 1;
    }

    while (--listIdx != -1) {
        CPtrNodeDoubleLink* node = curList->m_pNode;
        curList++;
        while (node != NULL) {
            CPhysical* other = static_cast<CPhysical*>(node->pItem);
            node = node->pPrev;

            if (this == D_004CD2D8 || other == D_004CD2D8 ||
                !other->UsesCollision() ||
                other->m_n54 == (s16)ms_nCurrentScanCode || other == this) {
                continue;
            }

            if (FUN_003c4170(radius, other, &center) == 0) {
                CObject* selfObj = IsObject() ? static_cast<CObject*>(this) : NULL;
                CObject* otherObj = other->IsObject() ? static_cast<CObject*>(other) : NULL;
                CPed* selfPed = IsPed() ? static_cast<CPed*>(this) : NULL;
                CPed* otherPed = other->IsPed() ? static_cast<CPed*>(other) : NULL;
                bool cleared = false;
                if (selfObj != NULL && selfObj->m_pCollidingEntity == other) {
                    selfObj->m_pCollidingEntity = NULL;
                    cleared = true;
                } else if (otherObj != NULL && otherObj->m_pCollidingEntity == this &&
                           otherObj->m_pAttachedTo != this) {
                    otherObj->m_pCollidingEntity = NULL;
                    cleared = true;
                }
                if (!cleared) {
                    if (selfPed != NULL && selfPed->m_pCollidingEntity == other) {
                        selfPed->m_pCollidingEntity = NULL;
                    } else if (otherPed != NULL && otherPed->m_pCollidingEntity == this) {
                        otherPed->m_pCollidingEntity = NULL;
                    }
                }
                continue;
            }

            bSkipLineCol = false;
            bool skipCollision = false;
            bool altCollision = false;

            s32 otherType = other->GetEntityTypeMask();
            s32 selfType = GetEntityTypeMask();

            if (otherType != 2) {
                CObject* selfObj = IsObject() ? static_cast<CObject*>(this) : NULL;
                CObject* otherObj = other->IsObject() ? static_cast<CObject*>(other) : NULL;

                if (selfType == 8 && selfObj->m_bCollisionStreetLight &&
                    (otherType == 4 || otherType == 6) && m_matrix.at.z < 0.66f) {
                    skipCollision = true;
                    selfObj->m_pCollidingEntity = other;
                    bSkipLineCol = true;
                    goto skip_common;
                }
                if (otherType == 8 && otherObj->m_bCollisionStreetLight &&
                    (selfType == 4 || selfType == 6) && other->m_matrix.at.z < 0.66f) {
                    skipCollision = true;
                    bSkipLineCol = true;
                    otherObj->m_pCollidingEntity = this;
                    goto skip_common;
                }

                if (selfType == 8) {
                    if (selfObj->m_nSpecialCollisionResponseCases == 4 && otherType == 8 &&
                        otherObj->m_nSpecialCollisionResponseCases == 4) {
                        skipCollision = true;
                        bSkipLineCol = true;
                        goto skip_common;
                    }
                    if (otherType == 4) {
                        if (m_nModelIndex == 0x137) {
                            skipCollision = true;
                            goto skip_common;
                        }
                        if (selfObj->ObjectCreatedBy != 3 &&
                            !selfObj->m_bCollisionDamaged && GetIsStatic()) {
                            goto skip_common;
                        }
                        if (selfObj->m_pCollidingEntity == other) {
                            skipCollision = true;
                            goto skip_common;
                        }
                        if (selfObj->m_nCollisionDamageEffect < 3) {
                            CBaseModelInfo* miA = CModelInfo::GetModelInfo(m_nModelIndex);
                            CColModel* colA = miA != NULL ? miA->GetColModel() : NULL;
                            CBaseModelInfo* miB = CModelInfo::GetModelInfo(m_nModelIndex);
                            CColModel* colB = miB != NULL ? miB->GetColModel() : NULL;
                            CVectorPad size;
                            size.x = colA->m_boundBox.m_vecMax.x - colB->m_boundBox.m_vecMin.x;
                            size.y = colA->m_boundBox.m_vecMax.y - colB->m_boundBox.m_vecMin.y;
                            size.z = colA->m_boundBox.m_vecMax.z - colB->m_boundBox.m_vecMin.z;
                            size.pad = 0.0f;
                            CVectorPad transformed = m_matrix * size;
                            if (transformed.z < other->m_matrix.pos.z) {
                                skipCollision = true;
                                selfObj->m_pCollidingEntity = other;
                            } else {
                                CMatrixOwned inv;
                                InvertMatrixTo(inv, &other->m_matrix);
                                CVectorPad local = inv * size;
                                if (local.z < 0.0f) {
                                    skipCollision = true;
                                    selfObj->m_pCollidingEntity = other;
                                }
                            }
                        }
                        goto skip_common;
                    }
                }

                if (selfType == 4 && otherType == 8) {
                    if (other->m_nModelIndex == 0x137) {
                        skipCollision = true;
                        goto skip_common;
                    }
                    if (otherObj->ObjectCreatedBy != 3 &&
                        !otherObj->m_bCollisionDamaged && other->GetIsStatic()) {
                        goto skip_common;
                    }
                    if (otherObj->m_pCollidingEntity == this) {
                        skipCollision = true;
                        goto skip_common;
                    }
                    if (otherObj->m_nCollisionDamageEffect < 3) {
                        CBaseModelInfo* miA = CModelInfo::GetModelInfo(other->m_nModelIndex);
                        CColModel* colA = miA != NULL ? miA->GetColModel() : NULL;
                        CBaseModelInfo* miB = CModelInfo::GetModelInfo(other->m_nModelIndex);
                        CColModel* colB = miB != NULL ? miB->GetColModel() : NULL;
                        CVectorPad size;
                        size.x = colA->m_boundBox.m_vecMax.x - colB->m_boundBox.m_vecMin.x;
                        size.y = colA->m_boundBox.m_vecMax.y - colB->m_boundBox.m_vecMin.y;
                        size.z = colA->m_boundBox.m_vecMax.z - colB->m_boundBox.m_vecMin.z;
                        size.pad = 0.0f;
                        CVectorPad transformed = other->m_matrix * size;
                        if (transformed.z < m_matrix.pos.z) {
                            skipCollision = true;
                        } else {
                            CMatrixOwned inv;
                            InvertMatrixTo(inv, &m_matrix);
                            CVectorPad local = inv * size;
                            if (local.z < 0.0f) {
                                skipCollision = true;
                            }
                        }
                    }
                    goto skip_common;
                }

                if (m_nModelIndex == 0x156 && otherType == 6 &&
                    m_matrix.pos.z < other->m_matrix.pos.z) {
                    skipCollision = true;
                    goto skip_common;
                }
                if (other->m_nModelIndex == 0x156 && selfType == 6 &&
                    other->m_matrix.pos.z < m_matrix.pos.z) {
                    skipCollision = true;
                    goto skip_common;
                }
                if (m_nModelIndex == 0x159 && otherType == 6 &&
                    static_cast<CPed*>(other)->m_nPedState == 0x3A) {
                    skipCollision = true;
                    goto skip_common;
                }
                if (other->m_nModelIndex == 0x159 && selfType == 6 &&
                    static_cast<CPed*>(this)->m_nPedState == 0x3A) {
                    skipCollision = true;
                    bSkipLineCol = true;
                    goto skip_common;
                }

                if (selfType == 6) {
                    CPed* ped = static_cast<CPed*>(this);
                    if (ped->m_pCollidingEntity == other || (m_nPhysicalFlags2 & 1ULL) == 0) {
                        skipCollision = true;
                        if (!(ped->bKnockedUpIntoAir && !ped->bKnockedOffBike)) {
                            bSkipLineCol = true;
                        }
                        goto skip_common;
                    }
                }
                if (selfType == 4 && otherType == 0xE) {
                    CSpecialCarAttachment* attachment = GetSpecialCarAttachment(other);
                    if (attachment != NULL) {
                        SpecialCarAttachmentTypeFn typeFn =
                            (SpecialCarAttachmentTypeFn)attachment->m_vtable[0x24 / 4];
                        if (typeFn(attachment) == 1) {
                            if (attachment->m_pData == NULL) {
                                union {
                                    u8 bytes[4];
                                    f32 value;
                                } key;
                                key.bytes[0] = attachment->m_aKey0A[0];
                                key.bytes[1] = attachment->m_aKey0A[1];
                                key.bytes[2] = attachment->m_aKey0A[2];
                                key.bytes[3] = attachment->m_aKey0A[3];
                                u8 outByte = 0;
                                attachment->m_pData = ResolveScriptHandleState(attachment, &key.value, &outByte);
                                attachment->m_nUnk04 = outByte;
                            }
                            CSpecialCarAttachmentData* data =
                                static_cast<CSpecialCarAttachmentData*>(attachment->m_pData);
                            bool specialSkip = false;
                            if (data->m_nUnk154 == 0) {
                                specialSkip = true;
                            } else if (static_cast<CVehicle*>(this)->m_nUnk2BE ==
                                       attachment->m_aFlagBytes[3]) {
                                specialSkip = true;
                            } else {
                                CVectorPad dir1;
                                dir1.x = other->m_matrix.pos.x - m_matrix.pos.x;
                                dir1.y = other->m_matrix.pos.y - m_matrix.pos.y;
                                dir1.z = other->m_matrix.pos.z - m_matrix.pos.z;
                                dir1.pad = 0.0f;
                                f32 lenSq = dir1.MagnitudeSqr();
                                if (lenSq <= 0.0f) {
                                    dir1.x = 1.0f;
                                    dir1.y = 0.0f;
                                    dir1.z = 0.0f;
                                } else {
                                    dir1 = dir1 * (1.0f / PhysSqrt(lenSq));
                                }

                                CVectorPad dir2 = m_vecFrictionMoveSpeed;
                                lenSq = dir2.MagnitudeSqr();
                                if (lenSq <= 0.0f) {
                                    dir2.x = 1.0f;
                                    dir2.y = 0.0f;
                                    dir2.z = 0.0f;
                                } else {
                                    dir2 = dir2 * (1.0f / PhysSqrt(lenSq));
                                }

                                CVectorPad dir3 = m_matrix.up;
                                lenSq = dir3.MagnitudeSqr();
                                if (lenSq <= 0.0f) {
                                    dir3.x = 1.0f;
                                    dir3.y = 0.0f;
                                    dir3.z = 0.0f;
                                } else {
                                    dir3 = dir3 * (1.0f / PhysSqrt(lenSq));
                                }

                                f32 dot = dir1.x * dir3.x + dir1.y * dir3.y + dir1.z * dir3.z;
                                f32 ySq = m_vecFrictionMoveSpeed.y * m_vecFrictionMoveSpeed.y;
                                f32 energy = static_cast<CVehicle*>(this)->m_fEngineEnergy;
                                if (dot > 0.5f || dot < -0.8f) {
                                    if (0.3f < ySq || 0.04f < energy) {
                                        specialSkip = true;
                                    }
                                } else if (0.5f < ySq) {
                                    specialSkip = true;
                                }
                                if (specialSkip) {
                                    static_cast<CVehicle*>(this)->m_nUnk2BF = 0x14;
                                    static_cast<CVehicle*>(this)->m_nUnk2BE =
                                        attachment->m_aFlagBytes[3];
                                }
                            }
                            if (specialSkip) {
                                skipCollision = true;
                                bSkipLineCol = true;
                            }
                        }
                    }
                    goto skip_common;
                }
                if (selfType == 0xE) {
                    CSpecialCarAttachment* attachment = GetSpecialCarAttachment(this);
                    if (attachment != NULL) {
                        SpecialCarAttachmentTypeFn typeFn =
                            (SpecialCarAttachmentTypeFn)attachment->m_vtable[0x24 / 4];
                        if (typeFn(attachment) == 1) {
                            if (attachment->m_pData == NULL) {
                                union {
                                    u8 bytes[4];
                                    f32 value;
                                } key;
                                key.bytes[0] = attachment->m_aKey0A[0];
                                key.bytes[1] = attachment->m_aKey0A[1];
                                key.bytes[2] = attachment->m_aKey0A[2];
                                key.bytes[3] = attachment->m_aKey0A[3];
                                u8 outByte = 0;
                                attachment->m_pData = ResolveScriptHandleState(attachment, &key.value, &outByte);
                                attachment->m_nUnk04 = outByte;
                            }
                            CSpecialCarAttachmentData* data =
                                static_cast<CSpecialCarAttachmentData*>(attachment->m_pData);
                            skipCollision = (data->m_nUnk154 == 0);
                        }
                    }
                    goto skip_common;
                }
                if (otherType == 6) {
                    CPed* otherPed = static_cast<CPed*>(other);
                    if (otherPed->m_pCollidingEntity == this ||
                        (other->m_nPhysicalFlags2 & 1ULL) == 0) {
                        skipCollision = true;
                        bSkipLineCol = true;
                    }
                } else if (selfType == 6 && otherType == 8) {
                    if (static_cast<CObject*>(other)->m_fUprootLimit > 0.0f) {
                        altCollision = true;
                    }
                }
            }

skip_common:
            if (selfType == 8 && otherType != 2) {
                if ((m_nPhysicalFlags2 & 1ULL) == 0) {
                    static_cast<CObject*>(this)->m_pCollidingEntity = this;
                    bSkipLineCol = true;
                    skipCollision = true;
                }
            } else if (otherType == 8) {
                if (selfType != 2 && (other->m_nPhysicalFlags2 & 1ULL) == 0) {
                    bSkipLineCol = true;
                    static_cast<CObject*>(other)->m_pCollidingEntity = this;
                    skipCollision = true;
                }
            }

            if (!UsesCollision() || skipCollision) {
                other->m_n54 = (s16)ms_nCurrentScanCode;
                s32 numCols = CallProcessEntityCollision(this, other, colPoints);
                if (m_bJustCheckCollision && numCols > 0) {
                    return 1;
                }
                if (this == FindPlayerPed()) {
                    if (numCols == 0) {
                        if (static_cast<CPed*>(this)->m_pCollidingEntity == other) {
                            static_cast<CPed*>(this)->m_pCollidingEntity = NULL;
                        }
                    } else if (!m_bIsInWater) {
                        continue;
                    } else if (static_cast<CPed*>(this)->m_pCollidingEntity == other) {
                        static_cast<CPed*>(this)->m_pCollidingEntity = NULL;
                    }
                }
                continue;
            }

            if (otherType == 2 || other->m_bIsStuck || other->m_phy_flagA08 || altCollision) {
                other->m_n54 = (s16)ms_nCurrentScanCode;
                s32 numCols = CallProcessEntityCollision(this, other, colPoints);
                if (numCols <= 0) {
                    continue;
                }

                if (IsPed() && otherType == 0xE) {
                    CSpecialCarAttachment* attachment = GetSpecialCarAttachment(other);
                    bool validAttachment = false;
                    if (attachment != NULL) {
                        SpecialCarAttachmentCheckFn checkFn =
                            (SpecialCarAttachmentCheckFn)attachment->m_vtable[0x0C / 4];
                        validAttachment = checkFn(attachment, func_00470C20) != 0;
                    }
                    if (validAttachment && attachment->m_pUnk98 == this) {
                        KnockPedUpBySpecialCar(0.0f, this, other);
                        return 1;
                    }
                }

                CVectorPad moveSpeed(0.0f, 0.0f, 0.0f);
                CVectorPad turnSpeed(0.0f, 0.0f, 0.0f);
                f32 maxImpulseA = 0.0f;
                u8 numResponses = 0;

                if (!m_bHasContacted) {
                    for (s32 i = 0; i < numCols; i++) {
                        CColPoint* cp = &colPoints[i];
                        f32 impulseA = -1.0f;
                        if (!ApplyCollisionAlt(other, *cp, impulseA, moveSpeed, turnSpeed)) {
                            continue;
                        }
                        numResponses = (u8)(numResponses + 1);
                        if (maxImpulseA < impulseA) {
                            maxImpulseA = impulseA;
                        }
                        f32 adhesion = CSurfaceTable_GetAdhesiveLimit(cp) / (f32)numCols;
                        if (IsVehicle()) {
                            if (otherType == 0xE) {
                                ProcessSpecialCarCollision(impulseA, other, cp);
                            }
                            RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                            if (CSurfaceTable_GetAdhesionGroup(cp->m_nSurfaceTypeB) == 4) {
                                cp->m_nSurfaceTypeA = 0x12;
                            }
                            f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                            f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                            if (m_matrix.at.z < -0.6f &&
                                PhysFabs(m_vecFrictionMoveSpeed.x) < 0.05f &&
                                PhysFabs(m_vecFrictionMoveSpeed.y) < 0.05f) {
                                Audio_ReportCollision(impulseA * 0.1f, (moveSq < turnSq) ? turnSq : moveSq,
                                             DMAudio, this, other,
                                             cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                            } else {
                                Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                             DMAudio, this, other,
                                             cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                            }

                            CVehicle* veh = static_cast<CVehicle*>(this);
                            if (m_nModelIndex == -0x3AF) {
                                adhesion *= 0.2f;
                            } else if (veh->m_vehType == 1 || veh->m_vehType == 2) {
                                m_bPedPhysics = true;
                                if (cp->m_vecNormal.z > 0.6f && cp->m_nSurfaceTypeB != 0x16) {
                                    if (CSurfaceTable_GetAdhesionGroup(cp->m_nSurfaceTypeB) == 3 ||
                                        CSurfaceTable_GetAdhesionGroup(cp->m_nSurfaceTypeB) == 4) {
                                        adhesion *= 3.0f;
                                    }
                                } else {
                                    adhesion = 0.0f;
                                }
                            } else if (m_nEntityStatus == STATUS_WRECKED) {
                                adhesion *= 3.0f;
                            } else if (m_matrix.at.z > 0.3f) {
                                adhesion = 0.0f;
                            } else {
                                f32 scale = impulseA * 0.03f + 1.0f;
                                if (scale > 5.0f) {
                                    scale = 5.0f;
                                }
                                adhesion *= scale;
                            }
                            if (ApplyFriction(adhesion, *cp)) {
                                m_bHasContacted = true;
                            }
                            if (veh->m_vehType == 1 || veh->m_vehType == 2) {
                                m_bPedPhysics = false;
                            }
                        } else {
                            RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                            f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                            f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                            Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                         DMAudio, this, other,
                                         cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                            if (ApplyFriction(adhesion, *cp)) {
                                m_bHasContacted = true;
                            }
                        }
                    }
                } else {
                    for (s32 i = 0; i < numCols; i++) {
                        CColPoint* cp = &colPoints[i];
                        f32 impulseA = -1.0f;
                        if (!ApplyCollisionAlt(other, *cp, impulseA, moveSpeed, turnSpeed)) {
                            continue;
                        }
                        numResponses = (u8)(numResponses + 1);
                        if (maxImpulseA < impulseA) {
                            maxImpulseA = impulseA;
                        }
                        if (IsVehicle()) {
                            if (otherType == 0xE) {
                                ProcessSpecialCarCollision(impulseA, other, cp);
                            }
                            CVehicle* veh = static_cast<CVehicle*>(this);
                            if (veh->m_vehType != 1 || cp->m_nSurfaceTypeB != 0x16) {
                                RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                            }
                            if (veh->m_vehType == 2 && cp->m_nSurfaceTypeB != 0x16) {
                                RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                            }
                            if (CSurfaceTable_GetAdhesionGroup(cp->m_nSurfaceTypeB) == 4) {
                                cp->m_nSurfaceTypeA = 0x12;
                            }
                            f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                            f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                            if (m_matrix.at.z < -0.6f &&
                                PhysFabs(m_vecFrictionMoveSpeed.x) < 0.05f &&
                                PhysFabs(m_vecFrictionMoveSpeed.y) < 0.05f) {
                                volatile f32 weakImpulse = impulseA * 0.1f;
                                Audio_ReportCollision(weakImpulse, (moveSq < turnSq) ? turnSq : moveSq,
                                             DMAudio, this, other,
                                             cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                                volatile s32 weakReportDone = 1;
                                (void)weakReportDone;
                            } else {
                                Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                             DMAudio, this, other,
                                             cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                            }
                        } else {
                            RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                            f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                            f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                            Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                         DMAudio, this, other,
                                         cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                        }
                    }
                }

                if (numResponses != 0) {
                    f32 invResponses = 1.0f / (f32)numResponses;
                    CVectorPad newMoveSpeed;
                    newMoveSpeed.x = m_vecFrictionMoveSpeed.x + moveSpeed.x * invResponses;
                    newMoveSpeed.y = m_vecFrictionMoveSpeed.y + moveSpeed.y * invResponses;
                    newMoveSpeed.z = m_vecFrictionMoveSpeed.z + moveSpeed.z * invResponses;
                    ::SetFrictionMoveSpeed(this, &newMoveSpeed);
                    m_vecMoveSpeed.x += turnSpeed.x * invResponses;
                    m_vecMoveSpeed.y += turnSpeed.y * invResponses;
                    m_vecMoveSpeed.z += turnSpeed.z * invResponses;

                    if (!CWorld::NoMoreCollisionTorque() &&
                        m_nEntityStatus == STATUS_PLAYER && IsVehicle() &&
                        PhysFabs(m_vecFrictionMoveSpeed.x) > 0.2f &&
                        PhysFabs(m_vecFrictionMoveSpeed.y) > 0.2f && !m_bIsInWater) {
                        f32 invCollisions = 1.0f / (f32)numCols;
                        m_vecTurnSpeed.x += moveSpeed.x * -0.3f * invCollisions;
                        m_vecTurnSpeed.y += moveSpeed.y * -0.3f * invCollisions;
                        m_vecMoveFriction.x += turnSpeed.x * -0.3f * invCollisions;
                        m_vecMoveFriction.y += turnSpeed.y * -0.3f * invCollisions;
                        m_vecMoveFriction.z += turnSpeed.z * -0.3f * invCollisions;
                    }

                    if (other->IsObject() &&
                        static_cast<CObject*>(other)->m_nCollisionDamageEffect != 0 &&
                        maxImpulseA > 20.0f) {
                        static_cast<CObject*>(other)->ObjectDamage(maxImpulseA);
                    }
                    if (D_004CD2D5 == 0) {
                        return 1;
                    }
                    ret = 1;
                }
                continue;
            }

            other->m_n54 = (s16)ms_nCurrentScanCode;
            s32 numCols = CallProcessEntityCollision(this, other, colPoints);
            if (numCols <= 0) {
                continue;
            }

            f32 maxImpulseA = 0.0f;
            f32 maxImpulseB = 0.0f;
            if (!m_bHasContacted) {
                if (!other->m_bHasContacted) {
                    for (s32 i = 0; i < numCols; i++) {
                        CColPoint* cp = reinterpret_cast<CColPoint*>(D_006F2B80) + i;
                        f32 impulseA = -1.0f;
                        f32 impulseB = -1.0f;
                        if (!ApplyCollision(other, *cp, impulseA, impulseB)) {
                            continue;
                        }
                        if (maxImpulseA < impulseA) maxImpulseA = impulseA;
                        if (maxImpulseB < impulseB) maxImpulseB = impulseB;
                        RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                        RecordBestCollision(other, this, impulseB, cp, cp->m_nPieceTypeB);
                        f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                        f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                        Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                     DMAudio, this, other,
                                     cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                        f32 fric = CSurfaceTable_GetAdhesiveLimit(cp);
                        if (ApplyFriction(other, fric / (f32)numCols, *cp)) {
                            m_bHasContacted = true;
                            other->m_bHasContacted = true;
                        }
                    }
                } else {
                    CVectorPad savedMove = other->m_vecMoveFriction;
                    CVectorPad savedTurn = other->m_vecTurnSpeed;
                    other->m_bHasContacted = false;
                    other->m_vecTurnSpeed.x = other->m_vecTurnSpeed.y = other->m_vecTurnSpeed.z = 0.0f;
                    other->m_vecMoveFriction.x = other->m_vecMoveFriction.y = other->m_vecMoveFriction.z = 0.0f;
                    for (s32 i = 0; i < numCols; i++) {
                        CColPoint* cp = reinterpret_cast<CColPoint*>(D_006F2B80) + i;
                        f32 impulseA = -1.0f;
                        f32 impulseB = -1.0f;
                        if (!ApplyCollision(other, *cp, impulseA, impulseB)) {
                            continue;
                        }
                        if (maxImpulseA < impulseA) maxImpulseA = impulseA;
                        if (maxImpulseB < impulseB) maxImpulseB = impulseB;
                        RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                        RecordBestCollision(other, this, impulseB, cp, cp->m_nPieceTypeB);
                        f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                        f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                        Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                     DMAudio, this, other,
                                     cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                        f32 fric = CSurfaceTable_GetAdhesiveLimit(cp);
                        if (ApplyFriction(other, fric / (f32)numCols, *cp)) {
                            m_bHasContacted = true;
                            other->m_bHasContacted = true;
                        }
                    }
                    if (!other->m_bHasContacted) {
                        other->m_bHasContacted = true;
                        other->m_vecMoveFriction = savedMove;
                        other->m_vecTurnSpeed = savedTurn;
                    }
                }
            } else {
                if (!other->m_bHasContacted) {
                    CVectorPad savedMove = m_vecMoveFriction;
                    CVectorPad savedTurn = m_vecTurnSpeed;
                    m_bHasContacted = false;
                    m_vecTurnSpeed.x = m_vecTurnSpeed.y = m_vecTurnSpeed.z = 0.0f;
                    m_vecMoveFriction.x = m_vecMoveFriction.y = m_vecMoveFriction.z = 0.0f;
                    for (s32 i = 0; i < numCols; i++) {
                        CColPoint* cp = reinterpret_cast<CColPoint*>(D_006F2B80) + i;
                        f32 impulseA = -1.0f;
                        f32 impulseB = -1.0f;
                        if (!ApplyCollision(other, *cp, impulseA, impulseB)) {
                            continue;
                        }
                        if (maxImpulseA < impulseA) maxImpulseA = impulseA;
                        if (maxImpulseB < impulseB) maxImpulseB = impulseB;
                        RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                        RecordBestCollision(other, this, impulseB, cp, cp->m_nPieceTypeB);
                        f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                        f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                        Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                     DMAudio, this, other,
                                     cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                        f32 fric = CSurfaceTable_GetAdhesiveLimit(cp);
                        if (ApplyFriction(other, fric / (f32)numCols, *cp)) {
                            m_bHasContacted = true;
                            other->m_bHasContacted = true;
                        }
                    }
                    if (!m_bHasContacted) {
                        m_bHasContacted = true;
                        m_vecMoveFriction = savedMove;
                        m_vecTurnSpeed = savedTurn;
                    }
                } else {
                    for (s32 i = 0; i < numCols; i++) {
                        CColPoint* cp = reinterpret_cast<CColPoint*>(D_006F2B80) + i;
                        f32 impulseA = -1.0f;
                        f32 impulseB = -1.0f;
                        if (!ApplyCollision(other, *cp, impulseA, impulseB)) {
                            continue;
                        }
                        if (maxImpulseA < impulseA) maxImpulseA = impulseA;
                        if (maxImpulseB < impulseB) maxImpulseB = impulseB;
                        RecordBestCollision(this, other, impulseA, cp, cp->m_nPieceTypeA);
                        RecordBestCollision(other, this, impulseB, cp, cp->m_nPieceTypeB);
                        f32 moveSq = m_vecFrictionMoveSpeed.MagnitudeSqr();
                        f32 turnSq = m_vecMoveSpeed.MagnitudeSqr();
                        Audio_ReportCollision(impulseA, (moveSq < turnSq) ? turnSq : moveSq,
                                     DMAudio, this, other,
                                     cp->m_nSurfaceTypeA, cp->m_nSurfaceTypeB);
                    }
                }
            }

            bool pedKilledByCar = false;
            if (other->IsPed() && IsVehicle()) {
                CPed* otherPed = static_cast<CPed*>(other);
                if (!otherPed->IsPlayer() ||
                    (other->m_bHasHitWall && m_vecFrictionMoveSpeed.MagnitudeSqr() > 0.0025000002f)) {
                    FUN_001da320(maxImpulseB, other, this);
                    pedKilledByCar = true;
                }
            }
            if (!pedKilledByCar) {
                if (other->m_nModelIndex == -0x3AB && IsPed() &&
                    (!static_cast<CPed*>(this)->IsPlayer() || m_bHasHitWall)) {
                    FUN_001da320(maxImpulseA + maxImpulseA, this, other);
                } else {
                    CObject* damageObj = NULL;
                    if (other->IsObject() && other->UsesCollision() && IsVehicle()) {
                        CObject* otherObj = static_cast<CObject*>(other);
                        if (otherObj->m_nCollisionDamageEffect != 0 && maxImpulseB > 20.0f) {
                            damageObj = otherObj;
                        } else if (otherObj->m_nCollisionDamageEffect >= 3) {
                            CBaseModelInfo* miA = CModelInfo::GetModelInfo(other->m_nModelIndex);
                            CColModel* colA = miA != NULL ? miA->GetColModel() : NULL;
                            CBaseModelInfo* miB = CModelInfo::GetModelInfo(other->m_nModelIndex);
                            CColModel* colB = miB != NULL ? miB->GetColModel() : NULL;
                            CVectorPad size;
                            size.x = colA->m_boundBox.m_vecMax.x - colB->m_boundBox.m_vecMin.x;
                            size.y = colA->m_boundBox.m_vecMax.y - colB->m_boundBox.m_vecMin.y;
                            size.z = colA->m_boundBox.m_vecMax.z - colB->m_boundBox.m_vecMin.z;
                            size.pad = 0.0f;
                            CVectorPad transformed = other->m_matrix * size;
                            if (transformed.z < m_matrix.pos.z) {
                                otherObj->ObjectDamage(50.0f);
                            } else {
                                CMatrixOwned inv;
                                InvertMatrixTo(inv, &m_matrix);
                                CVectorPad local = inv * size;
                                if (local.z < 0.0f) {
                                    otherObj->ObjectDamage(50.0f);
                                }
                            }
                        }
                    } else if (IsObject() && UsesCollision() && other->IsVehicle()) {
                        CObject* selfObj = static_cast<CObject*>(this);
                        if (selfObj->m_nCollisionDamageEffect != 0 && maxImpulseB > 20.0f) {
                            damageObj = selfObj;
                        } else if (static_cast<CObject*>(other)->m_nCollisionDamageEffect >= 3) {
                            CBaseModelInfo* miA = CModelInfo::GetModelInfo(m_nModelIndex);
                            CColModel* colA = miA != NULL ? miA->GetColModel() : NULL;
                            CBaseModelInfo* miB = CModelInfo::GetModelInfo(m_nModelIndex);
                            CColModel* colB = miB != NULL ? miB->GetColModel() : NULL;
                            CVectorPad size;
                            size.x = colA->m_boundBox.m_vecMax.x - colB->m_boundBox.m_vecMin.x;
                            size.y = colA->m_boundBox.m_vecMax.y - colB->m_boundBox.m_vecMin.y;
                            size.z = colA->m_boundBox.m_vecMax.z - colB->m_boundBox.m_vecMin.z;
                            size.pad = 0.0f;
                            CVectorPad transformed = m_matrix * size;
                            if (transformed.z < other->m_matrix.pos.z) {
                                selfObj->ObjectDamage(50.0f);
                            } else {
                                CMatrixOwned inv;
                                InvertMatrixTo(inv, &other->m_matrix);
                                CVectorPad local = inv * size;
                                if (local.z < 0.0f) {
                                    selfObj->ObjectDamage(50.0f);
                                }
                            }
                        }
                    }
                    if (damageObj != NULL) {
                        damageObj->ObjectDamage(maxImpulseB);
                    }
                }
            }

            if (other->m_nEntityStatus == STATUS_SIMPLE) {
                other->m_nEntityStatus = STATUS_PHYSICS;
                if (other->IsVehicle()) {
                    CCarCtrl_SwitchVehicleToRealPhysics(other);
                }
            }

            if (D_004CD2D5 == 0) {
                return 1;
            }
            ret = 1;
        }
    }
    return ret;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_0034fd60);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPhysical::ProcessShiftSectorList(CPtrListDoubleLink* sectorLists) {
    CVector totalOffset;
    totalOffset.x = totalOffset.y = totalOffset.z = 0.0f;
    CPhysical* boat = NULL;
    s32 doShift = 0;

    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    f32 cx = colModel->m_boundSphere.m_vecCenter.x;
    f32 cy = colModel->m_boundSphere.m_vecCenter.y;
    f32 cz = colModel->m_boundSphere.m_vecCenter.z;
    CVectorPad center;
    center.x = m_matrix.right.x * cx + m_matrix.up.x * cy + m_matrix.at.x * cz + m_matrix.pos.x;
    center.y = m_matrix.right.y * cx + m_matrix.up.y * cy + m_matrix.at.y * cz + m_matrix.pos.y;
    center.z = m_matrix.right.z * cx + m_matrix.up.z * cy + m_matrix.at.z * cz + m_matrix.pos.z;
    f32 radius = colModel->m_boundSphere.m_fRadius;

    if (IsSpecialEntity()) {
        return 0;
    }

    CColPoint colPoints[32];
    s32 listIdx = 10;
    CPtrListDoubleLink* curList = sectorLists;
    while (--listIdx != -1) {
        CPtrNodeDoubleLink* node = curList->m_pNode;
        curList++;
        while (node != NULL) {
            CPhysical* other = static_cast<CPhysical*>(node->pItem);
            node = node->pPrev;

            s32 otherType = other->GetEntityTypeMask();
            bool canShift = other->IsSpecialEntity() || otherType == 2 ||
                            (other->IsObject() && other->m_bInfiniteMass) ||
                            (IsPed() && other->IsObject() && other->GetIsStatic() &&
                             !static_cast<CObject*>(other)->m_bCollisionDamaged);
            if (other == this ||
                other->m_nScanCode == CWorld::GetCurrentScanCode() ||
                !other->UsesCollision() ||
                (m_bHasHitWall && !canShift) ||
                !other->GetIsTouching(center, radius)) {
                continue;
            }

            s32 selfType = GetEntityTypeMask();
            bool skip = false;
            if (otherType != 2) {
                if (IsLightWithoutShift(m_nModelIndex) &&
                    (otherType == 4 || otherType == 6) &&
                    m_matrix.at.z < 0.66f) {
                    skip = true;
                } else if ((selfType == 4 || selfType == 6) &&
                           other->m_matrix.at.z < 0.66f &&
                           IsLightWithoutShift(other->m_nModelIndex)) {
                    skip = true;
                } else if (selfType == 8 && otherType == 4) {
                    CObject* selfObj = static_cast<CObject*>(this);
                    if (selfObj->ObjectCreatedBy != TEMP_OBJECT &&
                        !selfObj->m_bCollisionDamaged && GetIsStatic()) {
                        if (selfObj->m_pCollidingEntity == other) {
                            selfObj->m_pCollidingEntity = NULL;
                        }
                    } else if (selfObj->m_pCollidingEntity == other) {
                        skip = true;
                    } else {
                        CColModel* maxModel = CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel();
                        CColModel* minModel = CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel();
                        CVectorPad size;
                        size.x = maxModel->m_boundBox.m_vecMax.x - minModel->m_boundBox.m_vecMin.x;
                        size.y = maxModel->m_boundBox.m_vecMax.y - minModel->m_boundBox.m_vecMin.y;
                        size.z = maxModel->m_boundBox.m_vecMax.z - minModel->m_boundBox.m_vecMin.z;
                        size.pad = 0.0f;
                        CVectorPad transformed = m_matrix * size;
                        if (transformed.z < other->m_matrix.pos.z) {
                            selfObj->m_pCollidingEntity = other;
                            skip = true;
                        } else {
                            CMatrixOwned inv;
                            InvertMatrixTo(inv, &other->m_matrix);
                            CVectorPad local = inv * transformed;
                            if (local.z < 0.0f) {
                                selfObj->m_pCollidingEntity = other;
                                skip = true;
                            }
                        }
                    }
                } else if (selfType == 4 && otherType == 8) {
                    CObject* otherObj = static_cast<CObject*>(other);
                    if (otherObj->ObjectCreatedBy != TEMP_OBJECT &&
                        !otherObj->m_bCollisionDamaged && other->GetIsStatic()) {
                        if (otherObj->m_pCollidingEntity == this) {
                            otherObj->m_pCollidingEntity = NULL;
                        }
                    } else if (otherObj->m_pCollidingEntity == this) {
                        skip = true;
                    } else {
                        CColModel* maxModel = CModelInfo::GetModelInfo(other->m_nModelIndex)->GetColModel();
                        CColModel* minModel = CModelInfo::GetModelInfo(other->m_nModelIndex)->GetColModel();
                        CVectorPad size;
                        size.x = maxModel->m_boundBox.m_vecMax.x - minModel->m_boundBox.m_vecMin.x;
                        size.y = maxModel->m_boundBox.m_vecMax.y - minModel->m_boundBox.m_vecMin.y;
                        size.z = maxModel->m_boundBox.m_vecMax.z - minModel->m_boundBox.m_vecMin.z;
                        size.pad = 0.0f;
                        CVectorPad transformed = other->m_matrix * size;
                        if (transformed.z < m_matrix.pos.z) {
                            skip = true;
                        } else {
                            CMatrixOwned inv;
                            InvertMatrixTo(inv, &m_matrix);
                            CVectorPad local = inv * transformed;
                            if (local.z < 0.0f) {
                                skip = true;
                            }
                        }
                    }
                } else if (IsBodyPart(m_nModelIndex) && otherType == 6) {
                    skip = true;
                } else if (selfType == 6) {
                    if (IsBodyPart(other->m_nModelIndex) ||
                        static_cast<CPed*>(this)->m_pCollidingEntity == other) {
                        skip = true;
                    } else if (otherType == 6 &&
                               static_cast<CPed*>(other)->m_pCollidingEntity == this) {
                        skip = true;
                    }
                } else if (otherType == 6 &&
                           static_cast<CPed*>(other)->m_pCollidingEntity == this) {
                    skip = true;
                }
            }

            if (skip) {
                continue;
            }

            other->m_nScanCode = CWorld::GetCurrentScanCode();
            s32 numCols = CallProcessEntityCollision(this, other, colPoints);
            if (numCols <= 0) {
                continue;
            }

            s32 bestIdx = 0;
            for (s32 i = 1; i < numCols; i++) {
                if (colPoints[i].m_fDepth > colPoints[bestIdx].m_fDepth) {
                    bestIdx = i;
                }
            }

            f32 scale = (D_004CD2D5 == 0) ? 1.2f : 1.5f;
            f32 invNumCols = 1.0f / (f32)numCols;
            for (s32 i = 0; i < numCols; i++) {
                f32 depth = colPoints[i].m_fDepth;
                const CVectorPad& normal = colPoints[i].m_vecNormal;
                totalOffset.x += invNumCols * (depth * normal.x * scale);
                totalOffset.y += invNumCols * (depth * normal.y * scale);
                totalOffset.z += invNumCols * (depth * normal.z * scale);
            }

            selfType = GetEntityTypeMask();
            otherType = other->GetEntityTypeMask();
            const CColPoint& bestCol = colPoints[bestIdx];
            f32 bestDepth = bestCol.m_fDepth;
            const CVectorPad& bestNormal = bestCol.m_vecNormal;
            if (selfType == 4 && otherType == 4) {
                CVectorPad dir;
                dir.x = m_matrix.pos.x - other->m_matrix.pos.x;
                dir.y = m_matrix.pos.y - other->m_matrix.pos.y;
                dir.z = m_matrix.pos.z - other->m_matrix.pos.z;
                dir.Normalise();
                if (dir.z < 0.0f && dir.z < m_matrix.up.z && dir.z < m_matrix.right.z) {
                    f32 minZ = (m_matrix.up.z < m_matrix.right.z) ? m_matrix.up.z : m_matrix.right.z;
                    dir.z = (minZ < 0.0f) ? minZ : 0.0f;
                }
                totalOffset.x += bestDepth * dir.x * 0.5f;
                totalOffset.y += bestDepth * dir.y * 0.5f;
                totalOffset.z += bestDepth * dir.z * 0.5f;
            } else if (selfType == 6 && otherType == 4 &&
                       (static_cast<CVehicle*>(other)->m_vehType == 1 ||
                        static_cast<CVehicle*>(other)->m_vehType == 2)) {
                CVectorPad dir;
                dir.x = bestNormal.x;
                dir.y = bestNormal.y;
                dir.z = 0.0f;
                f32 nzAbs = PhysFabs(bestNormal.z);
                if (nzAbs > 0.9f) nzAbs = 0.9f;
                dir.Normalise();
                f32 mult = 1.0f / (1.0f - nzAbs);
                totalOffset.x += mult * (bestDepth * dir.x);
                totalOffset.y += mult * (bestDepth * dir.y);
                boat = other;
            } else if (otherType == 6 && selfType == 4 &&
                       (static_cast<CVehicle*>(this)->m_vehType == 1 ||
                        static_cast<CVehicle*>(this)->m_vehType == 2)) {
                CVectorPad dir;
                dir.x = -bestNormal.x;
                dir.y = -bestNormal.y;
                dir.z = 0.0f;
                f32 nzAbs = PhysFabs(bestNormal.z);
                if (nzAbs > 0.9f) nzAbs = 0.9f;
                dir.Normalise();
                f32 mult = 1.0f / (1.0f - nzAbs);
                other->SetPosn(other->m_matrix.pos.x + mult * (bestDepth * dir.x),
                               other->m_matrix.pos.y + mult * (bestDepth * dir.y),
                               other->m_matrix.pos.z);
                if (other->IsVehicle()) {
                    CallProcessEntityCollision(other, this, colPoints);
                }
            } else {
                f32 mult = (D_004CD2D5 == 0) ? 0.2f : 0.4f;
                totalOffset.x += bestDepth * bestNormal.x * mult;
                totalOffset.y += bestDepth * bestNormal.y * mult;
                totalOffset.z += bestDepth * bestNormal.z * mult;
            }
            doShift = 1;
        }
    }

    if (doShift != 0) {
        SetPosn(m_matrix.pos.x + totalOffset.x,
                m_matrix.pos.y + totalOffset.y,
                m_matrix.pos.z + totalOffset.z);
        if (boat != NULL) {
            CallProcessEntityCollision(this, boat, colPoints);
        }
        return 1;
    }
    return 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_003537e0);
#endif

static inline void ProcessShiftPair(CPhysical* self, CPhysical* other, s32 numCols, bool applyFriction) {
    CColPoint* colPoints = reinterpret_cast<CColPoint*>(D_006F3390);
    f32 impulseA = -1.0f;
    f32 impulseB = -1.0f;
    for (s32 i = 0; i < numCols; i++) {
        CColPoint& colPoint = colPoints[i];
        if (self->ApplyCollision(other, colPoint, impulseA, impulseB)) {
            if (self->m_fDamageImpulse < impulseA) {
                self->m_pDamageEntity = other;
                self->m_nDamagePieceType = colPoint.m_nPieceTypeA;
                self->m_fDamageImpulse = impulseA;
                CEntity_RegisterReference(other, &self->m_pDamageEntity);
                self->DamageNormal() = colPoint.m_vecNormal;
            }
            if (other->m_fDamageImpulse < impulseB) {
                other->m_pDamageEntity = self;
                other->m_nDamagePieceType = colPoint.m_nPieceTypeB;
                other->m_fDamageImpulse = impulseB;
                CEntity_RegisterReference(self, &other->m_pDamageEntity);
                other->DamageNormal() = colPoint.m_vecNormal;
            }
            CVectorPad dragMoveDelta = other->m_vecFrictionMoveSpeed - self->m_vecFrictionMoveSpeed;
            CVectorPad moveDelta = other->m_vecMoveSpeed - self->m_vecMoveSpeed;
            f32 dragMoveSq = dragMoveDelta.MagnitudeSqr();
            f32 moveSq = moveDelta.MagnitudeSqr();
            f32 maxSq = (dragMoveSq < moveSq) ? moveSq : dragMoveSq;
            Audio_ReportCollision(impulseA, maxSq, DMAudio, self, other,
                         colPoint.m_nSurfaceTypeA, colPoint.m_nSurfaceTypeB);
            if (applyFriction) {
                f32 adhesion = CSurfaceTable_GetAdhesiveLimit(&colPoint);
                if (self->ApplyFriction(other, adhesion / (f32)numCols, colPoint)) {
                    self->m_bHasContacted = true;
                    other->m_bHasContacted = true;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPhysical::ProcessCollisionSectorList_SimpleCar(CSector* sector) {
    if (D_006F3B90 == 0) {
        D_006F3B90 = 1;
    }
    if (!UsesCollision()) {
        return 0;
    }

    CColModel* colModel = ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    f32 cx = colModel->m_boundSphere.m_vecCenter.x;
    f32 cy = colModel->m_boundSphere.m_vecCenter.y;
    f32 cz = colModel->m_boundSphere.m_vecCenter.z;
    CVectorPad center;
    center.x = m_matrix.right.x * cx + m_matrix.up.x * cy + m_matrix.at.x * cz + m_matrix.pos.x;
    center.y = m_matrix.right.y * cx + m_matrix.up.y * cy + m_matrix.at.y * cz + m_matrix.pos.y;
    center.z = m_matrix.right.z * cx + m_matrix.up.z * cy + m_matrix.at.z * cz + m_matrix.pos.z;
    center.pad = 0.0f;
    f32 radius = colModel->m_boundSphere.m_fRadius;

    CPtrListDoubleLink* lists[4] = {
        &sector->m_vehicles,
        &sector->m_vehiclesOverlap,
        &sector->m_objects,
        &sector->m_objectsOverlap
    };
    for (s32 listIdx = 3; listIdx >= 0; listIdx--) {
        CPtrNodeDoubleLink* node = lists[listIdx]->m_pNode;
        while (node != NULL) {
            CPhysical* other = static_cast<CPhysical*>(node->pItem);
            node = node->pPrev;
            bool skip = other->IsObject() &&
                        static_cast<CObject*>(other)->m_bCollisionStreetLight &&
                        other->m_matrix.at.z < 0.66f;
            if (other != this && !skip &&
                other->m_nScanCode != static_cast<s16>(CWorld::GetCurrentScanCode()) &&
                other->UsesCollision() &&
                other->GetIsTouching(center, radius)) {
                other->m_nScanCode = static_cast<s16>(CWorld::GetCurrentScanCode());
                CColPoint* colPoints = reinterpret_cast<CColPoint*>(D_006F3390);
                CallProcessEntityCollision(this, other, colPoints);
                s32 numCols = CallProcessEntityCollision(this, other, colPoints);
                if (numCols > 0) {
                    bool selfHasContacted = m_bHasContacted;
                    bool otherHasContacted = other->m_bHasContacted;
                    if (!selfHasContacted && !otherHasContacted) {
                        ProcessShiftPair(this, other, numCols, true);
                    } else if (!selfHasContacted && otherHasContacted) {
                        CVectorPad savedTurnSpeed = other->m_vecTurnSpeed;
                        CVectorPad savedMoveFriction = other->m_vecMoveFriction;
                        other->m_bHasContacted = false;
                        other->m_vecTurnSpeed.x = other->m_vecTurnSpeed.y = other->m_vecTurnSpeed.z = 0.0f;
                        other->m_vecMoveFriction.x = other->m_vecMoveFriction.y = other->m_vecMoveFriction.z = 0.0f;
                        ProcessShiftPair(this, other, numCols, true);
                        if (!other->m_bHasContacted) {
                            other->m_bHasContacted = true;
                            other->m_vecTurnSpeed = savedTurnSpeed;
                            other->m_vecMoveFriction = savedMoveFriction;
                        }
                    } else if (selfHasContacted && !otherHasContacted) {
                        CVectorPad savedTurnSpeed = m_vecTurnSpeed;
                        CVectorPad savedMoveFriction = m_vecMoveFriction;
                        m_bHasContacted = false;
                        m_vecTurnSpeed.x = m_vecTurnSpeed.y = m_vecTurnSpeed.z = 0.0f;
                        m_vecMoveFriction.x = m_vecMoveFriction.y = m_vecMoveFriction.z = 0.0f;
                        ProcessShiftPair(this, other, numCols, true);
                        if (!m_bHasContacted) {
                            m_bHasContacted = true;
                            m_vecTurnSpeed = savedTurnSpeed;
                            m_vecMoveFriction = savedMoveFriction;
                        }
                    } else {
                        ProcessShiftPair(this, other, numCols, false);
                    }
                    if (other->m_nEntityStatus == STATUS_SIMPLE) {
                        other->m_nEntityStatus = STATUS_PHYSICS;
                        if (other->IsVehicle()) {
                            CCarCtrl_SwitchVehicleToRealPhysics(other);
                        }
                        return 1;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00354dd8);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPhysical::ProcessEntityCollision(CEntity* ent, CColPoint* colPoints) {
    if (!GetIsTouching(ent)) {
        return 0;
    }
    CColModel* selfColModel = ms_modelInfoPtrs[m_nModelIndex]->GetColModel();
    CColModel* entColModel = ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
    s32 numSpheres = CCollision_ProcessColModels(&m_matrix, selfColModel, &ent->m_matrix, entColModel, colPoints, NULL, NULL);
    if (numSpheres > 0) {
        AddCollisionRecord(ent);
        if (!ent->IsBuilding()) {
            static_cast<CPhysical*>(ent)->AddCollisionRecord(this);
        }
        if (ent->IsBuilding() || ent->GetIsStatic()) {
            m_bHasHitWall = true;
        }
    }
    return numSpheres;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00355d28);
#endif

#ifdef NON_MATCHING
}
void CPhysical::RemoveRefsToEntity(CEntity* entity) {
    s16 i = 0;
    while (i < m_nCollisionRecords) {
        if (m_aCollisionRecords[i] == entity) {
            for (s16 j = i; j < m_nCollisionRecords - 1; j++) {
                m_aCollisionRecords[j] = m_aCollisionRecords[j + 1];
            }
            m_nCollisionRecords--;
        } else {
            i++;
        }
    }
}
extern "C" {
#else
void FUN_00355e68(CPhysical* self, CEntity* ent) {
    s16 i = 0;
    while (i < (s32)*((u8*)self + 0x136)) {
        if (self->m_aCollisionRecords[i] == ent) {
            for (s16 j = i; j < (s32)*((u8*)self + 0x136) - 1; j++) {
                self->m_aCollisionRecords[j] = self->m_aCollisionRecords[j + 1];
            }
            (*((u8*)self + 0x136))--;
        } else {
            i++;
        }
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPhysical::PlacePhysicalRelativeToOtherPhysical(CPhysical* other, CPhysical* phys, const CVector* localPos) {
    f32 ox = localPos->x;
    f32 oy = localPos->y;
    f32 oz = localPos->z;
    f32 dt = ms_fTimeStep * 0.9f;
    f32 px = other->m_matrix.right.x * ox + other->m_matrix.up.x * oy + other->m_matrix.at.x * oz + other->m_matrix.pos.x + dt * other->m_vecFrictionMoveSpeed.x;
    f32 py = other->m_matrix.right.y * ox + other->m_matrix.up.y * oy + other->m_matrix.at.y * oz + other->m_matrix.pos.y + dt * other->m_vecFrictionMoveSpeed.y;
    f32 pz = other->m_matrix.right.z * ox + other->m_matrix.up.z * oy + other->m_matrix.at.z * oz + other->m_matrix.pos.z + dt * other->m_vecFrictionMoveSpeed.z;

    CWorld_Remove(phys, 2);
    phys->m_matrix = other->m_matrix;
    phys->UpdateRW();
    phys->SetPosn(px, py, pz);
    phys->SetFrictionMoveSpeed(other->m_vecFrictionMoveSpeed);
    phys->UpdateRW();
    phys->UpdateRwFrame();
    CWorld_Add(phys);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00355f10);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90
static s32 SelectVectorQuadrant(const CVectorPad* vectors, const CVector* dir) __asm__("FUN_003561c0");
static s32 SelectVectorQuadrant(const CVectorPad* vectors, const CVector* dir) {
    const CVectorPad& v0 = vectors[0];
    const CVectorPad& v1 = vectors[1];
    CVector sum;
    sum.x = v1.x + v0.x;
    sum.y = v1.y + v0.y;
    sum.z = v1.z + v0.z;

    CVector diff;
    diff.x = v1.x - v0.x;
    diff.y = v1.y - v0.y;
    diff.z = v1.z - v0.z;

    f32 dotDiff = dir->x * diff.x + dir->y * diff.y + dir->z * diff.z;
    f32 dotSum = dir->x * sum.x + dir->y * sum.y + dir->z * sum.z;
    if (dotSum > 0.0f) {
        return (dotDiff > 0.0f) ? 0 : 3;
    }
    return (dotDiff > 0.0f) ? 1 : 2;
}
extern "C" {
#else
s32 FUN_003561c0(const CVectorPad* vectors, const CVector* dir) {
    const CVectorPad* v0 = &vectors[0];
    const CVectorPad* v1 = &vectors[1];
    CVector sum;
    sum.x = v1->x + v0->x;
    sum.y = v1->y + v0->y;
    sum.z = v1->z + v0->z;

    CVector diff;
    diff.x = v1->x - v0->x;
    diff.y = v1->y - v0->y;
    diff.z = v1->z - v0->z;

    f32 dotDiff = dir->x * diff.x + dir->y * diff.y + dir->z * diff.z;
    s32 res;
    if (0.0f < dir->x * sum.x + dir->y * sum.y + dir->z * sum.z) {
        res = 3;
        if (0.0f < dotDiff) {
            res = 0;
        }
    } else {
        res = 2;
        if (0.0f < dotDiff) {
            res = 1;
        }
    }
    return res;
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPhysical::SetFrictionMoveSpeed(f32 x, f32 y, f32 z) {
    m_vecFrictionMoveSpeed.x = x;
    m_vecFrictionMoveSpeed.y = y;
    m_vecFrictionMoveSpeed.z = z;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_00356288);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90
void CPhysical::SetFrictionMoveSpeed(const CVectorPad& speed) {
    m_vecFrictionMoveSpeed = speed;
}
extern "C" {
#else
void FUN_003562c0(CPhysical* self, const CVectorPad* v) {
    f32* dst = (f32*)((u8*)self + 0x140);
    dst[0] = v->x;
    dst[1] = v->y;
    dst[2] = v->z;
    dst[3] = v->pad;
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90
void UpdateWaterSubmergedFlag(CPhysical* self) __asm__("FUN_003562e8");
void UpdateWaterSubmergedFlag(CPhysical* self) {
    if (IsEntityInCurrentZone(self) == 0) {
        if ((self->m_nFlags & 0x0010000000000000ULL) == 0) {
            self->m_nFlags |= 0x0010000000000000ULL;
            self->m_nPhysicalFlags |= 0x4000000000000000ULL;
        }
    } else {
        if ((self->m_nFlags & 0x0010000000000000ULL) != 0) {
            self->m_nFlags &= ~0x0010000000000000ULL;
            self->m_nPhysicalFlags &= ~0x4000000000000000ULL;
        }
    }
}
extern "C" {
#else
void FUN_003562e8(CPhysical* self) {
    if (IsEntityInCurrentZone(self) == 0) {
        if (((*(u64*)((u8*)self + 0x48) >> 52) & 1) == 0) {
            *(u64*)((u8*)self + 0x48) = (*(u64*)((u8*)self + 0x48) & ~0x0010000000000000ULL) | 0x0010000000000000ULL;
            *(u64*)((u8*)self + 0xE8) |= 0x4000000000000000ULL;
        }
    } else {
        if (((*(u64*)((u8*)self + 0x48) >> 52) & 1) == 0) {
        } else {
            *(u64*)((u8*)self + 0x48) &= ~0x0010000000000000ULL;
            *(u64*)((u8*)self + 0xE8) &= ~0x4000000000000000ULL;
        }
    }
}
#endif

__asm__(".balign 8\n");

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CPhysical::ProcessBuoyancy() {
    if ((m_nUnk154 & 4) != 0) {
        UpdateWaterSubmergedFlag(this);
        return 0;
    }
    if (m_bIsInWater) {
        return 0;
    }
    if ((m_nPhysicalFlags & 0xC080000000000000ULL) != 0) {
        return 0;
    }
    return FUN_003c51c0(this);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/physical2", FUN_003563d0);
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (stub returning 0)
extern "C" s32 CPhysical_ReturnZeroStub(void) __asm__("func_00356440");
extern "C" s32 CPhysical_ReturnZeroStub(void) {
    return 0;
}
extern "C" {
#else
s32 func_00356440(void) {
    return 0;
}
#endif

}
