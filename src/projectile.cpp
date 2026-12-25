#include "common.h"
#include "CObject.h"
#include "CVector.h"
#include "CCamera.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CPool.h"
#include "CProjectileInfo.h"
#ifndef NON_MATCHING
extern CProjectileInfo D_004E3460[32];
extern CObject* D_0072D358[32];
#endif

extern u16* gpModelIndices __asm__("D_0048A040");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u8 CWorld_bIncludeDeadPeds __asm__("D_004CD180");
extern CEntity* CWorld_pIgnoreEntity __asm__("D_004CD184");
extern f32 D_004A5FDC;
extern const char D_004A5F38[];

extern "C" {
    void* CObject_Alloc(u32 size) __asm__("FUN_00131380");
    CObject* CProjectile(void* mem, s32 modelIndex, s32 unk) __asm__("FUN_00261498");
    void CEntity_RegisterReference(CEntity* entity, CEntity** ref) __asm__("FUN_0036d480");
    void SetFrictionMoveSpeed(CPhysical* phys, const CVector* vel) __asm__("FUN_003562c0");
    void CWorld_Add(CEntity* entity) __asm__("FUN_0018f8f8");
    void CWorld_Remove(CEntity* entity, s32 flag) __asm__("FUN_0018fa50");
    void CExplosion_AddExplosion(CEntity* victim, CEntity* creator, s32 type, const CVectorPad* pos, u32 time, u8 makeSound, u32 unk7, u32 unk8) __asm__("FUN_002e1140");
    void DPRINT(const char* msg) __asm__("FUN_00473dc8");
    s32 IsPointerValid(CEntity* ped) __asm__("FUN_0020c400");
    CEntity* IsPedPlayer(CEntity* ped) __asm__("FUN_0020c310");
    CEntity* CPed_GetSeekTarget(CEntity* ped) __asm__("FUN_00218990");
    s32 CPed_GetWeaponSlot(CEntity* ped, s32 weaponType) __asm__("FUN_00200148");
    void CParticle_AddParticle(s32 a, s32 type, const CVectorPad* pos, const CVector* vel, s32 e, f32 f, s32 g, s32 h, s32 i) __asm__("FUN_001e9040");
    void FUN_001e8e70(f32 a, s32 b, s32 type, const CVectorPad* p1, const CVectorPad* p2, const CVector* vel, s32 g, s32 h, s32 i, s32 j);
    void CWorld_SetPedsChoking(f32 x, f32 y, f32 z, f32 radius, CEntity* source) __asm__("FUN_00196cf0");
    s32 CWorld_GetIsLineOfSightClear(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) __asm__("FUN_0018fc88");
    s32 CheckProjectileHitEmpireAircraft(const CVectorPad* pos, const CVectorPad* vel) __asm__("FUN_002eb1b8");
    s32 TestRocketCollision(const CVectorPad* pos) __asm__("FUN_0022f4b8");
    s32 FUN_003c5ea0(f32 x, f32 y, f32 z, f32 r, void* entity);
    f32 CVectorAtan2(f32 x, f32 y) __asm__("FUN_0044a648");
    f32 sqrtf(f32 x);
    f32 fabsf(f32 x);
    void ProjectileInfoInitialise(void) __asm__("FUN_0017efa8");
    CProjectileInfo* GetProjectileInfo(s32 id) __asm__("FUN_0017eff0");
    u8 AddProjectile(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, u32 extraArg) __asm__("FUN_0017f008");
    u8 AddProjectileTowardTarget(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, const CVector* target, u32 extraArg) __asm__("FUN_00180568");
    u8 CreateProjectile(f32 elasticity, s32 weapon, CEntity* source, const CMatrix* mat, const CVector* velocity, s32 gravity, u32 explosionTime, u8 specialCollisionResponseCase, u32 explosionFlags, s32 projectileParam, s32 owner) __asm__("FUN_001809a0");
    void RemoveDetonatorProjectiles(s32 owner) __asm__("FUN_00180ec0");
    void FUN_00180f70(s32 id, s32 bExplode);
    void RemoveProjectile(CProjectileInfo* info, CObject* projectile, s32 bExplode) __asm__("FUN_00180fc8");
    void RemoveNotAdd(CEntity* entity, s32 weaponType, const CVectorPad* pos) __asm__("FUN_00181170");
    void UpdateProjectiles(void) __asm__("FUN_00181208");
    void RemoveAllProjectiles(void) __asm__("FUN_00181b78");
    s32 RemoveIfThisIsAProjectile(CObject* object, s32 bExplode) __asm__("FUN_00181be0");
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ProjectileInfoInitialise(void) {
    CProjectileInfo* info = gaProjectileInfo;
    CObject** proj = CProjectileInfo::ms_apProjectile;
    for (s32 i = 31; i >= 0; i--) {
        *proj = NULL;
        info->m_eWeaponType = 12;
        proj++;
        info->m_pSource = NULL;
        info->m_nExplosionTime = 0;
        info->m_bInUse = 0;
        info++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_0017efa8);
#endif

#ifdef NON_MATCHING
CProjectileInfo* GetProjectileInfo(s32 id) {
    return &gaProjectileInfo[id];
}
#else
extern "C" CProjectileInfo* FUN_0017eff0(s32 id) {
    return &D_004E3460[id];
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 AddProjectile(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, u32 extraArg) {
    s32 gravity = 1;
    u32 explosionTime = 0;
    u8 specialCollisionResponse = 0;
    f32 angle = 0.0f;
    f32 elasticity = 0.75f;
    CObjectPlaceable placeable;
    CVector velocity;

    switch (weapon) {
    case 12:
    case 13: {
        explosionTime = m_snTimeInMilliseconds + 0x834;
        f32 scale = (speed == 0.0f) ? 0.0f : (speed * 0.22f + 0.15f);
        if (entity != NULL && (entity->IsPed() || entity->m_nFlags1_3 == 7) &&
            (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = CVectorAtan2(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        velocity.x = scale * -GameSin(angle);
        velocity.y = scale * GameCos(angle);
        velocity.z = (speed * 0.4f + 0.4f) * scale;
        if (entity != NULL && entity->IsPed()) {
            CPhysical* phys = static_cast<CPhysical*>(entity);
            velocity.x += phys->m_vecFrictionMoveSpeed.x;
            velocity.y += phys->m_vecFrictionMoveSpeed.y;
            velocity.z += phys->m_vecFrictionMoveSpeed.z;
        }
        specialCollisionResponse = 5;
        elasticity = 0.5f;
        break;
    }
    case 14:
    case 15: {
        explosionTime = 0;
        if (entity != NULL && (entity->IsPed() || entity->m_nFlags1_3 == 7 || entity->IsVehicle()) &&
            (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = CVectorAtan2(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        if (weapon == 15) {
            velocity.x = speed * GameSin(angle);
            velocity.y = speed * -GameCos(angle);
            velocity.z = speed;
        } else {
            velocity.x = speed * -GameSin(angle);
            velocity.y = speed * GameCos(angle);
            velocity.z = (speed * 0.4f + 0.4f) * speed;
        }
        specialCollisionResponse = 5;
        elasticity = 0.0f;
        break;
    }
    case 16: {
        explosionTime = m_snTimeInMilliseconds + 20000;
        f32 scale = (speed == 0.0f) ? 0.0f : (speed * 0.22f + 0.15f);
        if (entity != NULL && (entity->IsPed() || entity->m_nFlags1_3 == 7) &&
            (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = CVectorAtan2(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        velocity.x = scale * -GameSin(angle);
        velocity.y = scale * GameCos(angle);
        velocity.z = (speed * 0.4f + 0.4f) * scale;
        specialCollisionResponse = 5;
        elasticity = 0.5f;
        break;
    }
    case 17: {
        f32 scale = speed * 0.22f + 0.15f;
        explosionTime = m_snTimeInMilliseconds + 2000;
        if (scale < 0.23f) {
            scale = 0.23f;
        }
        if (entity != NULL && (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = CVectorAtan2(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        velocity.x = scale * -GameSin(angle);
        velocity.y = scale * GameCos(angle);
        velocity.z = (speed * 0.2f + 0.4f) * scale;
        if (entity != NULL && entity->IsPed()) {
            CPhysical* phys = static_cast<CPhysical*>(entity);
            velocity.x += phys->m_vecFrictionMoveSpeed.x;
            velocity.y += phys->m_vecFrictionMoveSpeed.y;
            velocity.z += phys->m_vecFrictionMoveSpeed.z;
        }
        break;
    }
    case 18: {
        f32 spd = 0.35f;
        explosionTime = m_snTimeInMilliseconds + 2000;
        if (entity == NULL) {
            placeable.m_matrix.SetRotateZ(0.0f);
            placeable.m_matrix.pos.x += pos->x;
            placeable.m_matrix.pos.y += pos->y;
            placeable.m_matrix.pos.z += pos->z;
        } else if (entity->m_nModelIndex == 0x113) {
            placeable.m_matrix = entity->m_matrix;
            placeable.m_matrix.pos = *pos;
            CPhysical* phys = static_cast<CPhysical*>(entity);
            f32 dotFwd = DotProduct(phys->m_vecFrictionMoveSpeed, phys->m_matrix.up);
            f32 dotUp = DotProduct(phys->m_vecFrictionMoveSpeed, phys->m_matrix.at);
            spd = (dotFwd > 0.0f ? dotFwd : 0.0f) + 0.35f + (dotUp > 0.0f ? dotUp : 0.0f);
        } else if (entity->IsPed() && IsPedPlayer(entity)) {
            const CCam& cam = TheCamera.Cams[TheCamera.ActiveCam];
            placeable.m_matrix.up.x = cam.Front.x;
            placeable.m_matrix.up.y = cam.Front.y;
            placeable.m_matrix.up.z = cam.Front.z;
            placeable.m_matrix.at.x = cam.Up.x;
            placeable.m_matrix.at.y = cam.Up.y;
            placeable.m_matrix.at.z = cam.Up.z;
            placeable.m_matrix.right.x = cam.Up.y * cam.Front.z - cam.Up.z * cam.Front.y;
            placeable.m_matrix.right.y = -cam.Up.x * cam.Front.z + cam.Up.z * cam.Front.x;
            placeable.m_matrix.right.z = cam.Up.x * cam.Front.y - cam.Up.y * cam.Front.x;
            placeable.m_matrix.pos = *pos;
        } else if (entity->IsPed() && CPed_GetSeekTarget(entity)) {
            CEntity* target = CPed_GetSeekTarget(entity);
            f32 ry = CVectorAtan2(0.0f, target->m_matrix.pos.z - pos->z);
            spd = speed * spd + 0.15f;
            f32 rz = 0.0f;
            if (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f) {
                rz = CVectorAtan2(-entity->m_matrix.up.x, entity->m_matrix.up.y);
            }
            placeable.m_matrix.SetRotate(0.0f, ry, rz);
            placeable.m_matrix.pos.x = pos->x + 1.0f;
            placeable.m_matrix.pos.y = pos->y + 1.0f;
            placeable.m_matrix.pos.z = pos->z;
        } else {
            placeable.m_matrix = entity->m_matrix;
        }
        gravity = 0;
        velocity.x = placeable.m_matrix.up.x * spd;
        velocity.y = placeable.m_matrix.up.y * spd;
        velocity.z = placeable.m_matrix.up.z * spd;
        placeable.m_matrix.up.x = -placeable.m_matrix.up.x;
        placeable.m_matrix.up.y = -placeable.m_matrix.up.y;
        placeable.m_matrix.up.z = -placeable.m_matrix.up.z;
        break;
    }
    default:
        DPRINT(D_004A5F38);
        break;
    }

    return CreateProjectile(elasticity, weapon, entity, &placeable.m_matrix, &velocity, gravity, explosionTime, specialCollisionResponse, extraArg, 0, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_0017f008);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 AddProjectileTowardTarget(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, const CVector* target, u32 extraArg) {
    s32 gravity = 1;
    u32 explosionTime = 0;
    CObjectPlaceable placeable;
    CVector velocity;

    CVectorPad fwd;
    fwd.x = target->x - pos->x;
    fwd.y = target->y - pos->y;
    fwd.z = target->z - pos->z;
    fwd.Normalise();

    placeable.m_matrix.right.x = fwd.y * 1.0f - fwd.z * 0.0f;
    placeable.m_matrix.right.y = -fwd.x * 1.0f + fwd.z * 0.0f;
    placeable.m_matrix.right.z = fwd.x * 0.0f - fwd.y * 0.0f;

    placeable.m_matrix.at.x = placeable.m_matrix.right.y * fwd.z - placeable.m_matrix.right.z * fwd.y;
    placeable.m_matrix.at.y = -placeable.m_matrix.right.x * fwd.z + placeable.m_matrix.right.z * fwd.x;
    placeable.m_matrix.at.z = placeable.m_matrix.right.x * fwd.y - placeable.m_matrix.right.y * fwd.x;

    placeable.m_matrix.pos = *pos;

    if (weapon == 18) {
        f32 spd = 0.35f;
        explosionTime = m_snTimeInMilliseconds + 2000;
        if (entity != NULL) {
            if (entity->m_nModelIndex == 0x113) {
                CPhysical* phys = static_cast<CPhysical*>(entity);
                f32 dotFwd = DotProduct(phys->m_vecFrictionMoveSpeed, phys->m_matrix.up);
                f32 dotUp = DotProduct(phys->m_vecFrictionMoveSpeed, phys->m_matrix.at);
                spd = (dotFwd > 0.0f ? dotFwd : 0.0f) + 0.35f + (dotUp > 0.0f ? dotUp : 0.0f);
            } else if (entity->IsPed()) {
                spd = speed * 0.35f + 0.15f;
            }
        }
        gravity = 0;
        velocity.x = fwd.x * spd;
        velocity.y = fwd.y * spd;
        velocity.z = fwd.z * spd;
        placeable.m_matrix.up.x = -fwd.x;
        placeable.m_matrix.up.y = -fwd.y;
        placeable.m_matrix.up.z = -fwd.z;
    } else {
        DPRINT(D_004A5F38);
    }

    return CreateProjectile(0.75f, weapon, entity, &placeable.m_matrix, &velocity, gravity, explosionTime, 0, extraArg, 0, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180568);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 CreateProjectile(f32 elasticity, s32 weapon, CEntity* source, const CMatrix* mat, const CVector* velocity, s32 gravity, u32 explosionTime, u8 specialCollisionResponseCase, u32 explosionFlags, s32 projectileParam, s32 owner) {
    s32 i = 0;
    while (gaProjectileInfo[i].m_bInUse && i < 32) {
        i++;
    }
    if (i == 32) {
        return 0;
    }

    switch (weapon) {
    case 12:
    case 13:
        CProjectileInfo::ms_apProjectile[i] = CProjectile(CObject_Alloc(0x200), 0x156, 0);
        CProjectileInfo::ms_apProjectile[i]->m_fTurnMass = 10000.0f;
        break;
    case 14:
        CProjectileInfo::ms_apProjectile[i] = CProjectile(CObject_Alloc(0x200), gpModelIndices[0x52 / 2], 0);
        CProjectileInfo::ms_apProjectile[i]->m_fTurnMass = 10000.0f;
        CProjectileInfo::ms_apProjectile[i]->m_bFlag16 = 1;
        CProjectileInfo::ms_apProjectile[i]->m_bFlag18 = 0;
        CProjectileInfo::ms_apProjectile[i]->m_bObjFlag26 = 1;
        break;
    case 15:
        CProjectileInfo::ms_apProjectile[i] = CProjectile(CObject_Alloc(0x200), gpModelIndices[0x82 / 2], 0);
        CProjectileInfo::ms_apProjectile[i]->m_fPercentSubmerged = CProjectileInfo::ms_apProjectile[i]->m_fMass * 0.016f;
        CProjectileInfo::ms_apProjectile[i]->m_fTurnMass = 10000.0f;
        CProjectileInfo::ms_apProjectile[i]->m_bFlag16 = 1;
        CProjectileInfo::ms_apProjectile[i]->m_bFlag18 = 0;
        CProjectileInfo::ms_apProjectile[i]->m_bObjFlag26 = 1;
        break;
    case 16:
        CProjectileInfo::ms_apProjectile[i] = CProjectile(CObject_Alloc(0x200), 0x157, 0);
        break;
    case 17:
        CProjectileInfo::ms_apProjectile[i] = CProjectile(CObject_Alloc(0x200), 0x158, 0);
        break;
    case 18:
        CProjectileInfo::ms_apProjectile[i] = CProjectile(CObject_Alloc(0x200), 0x159, projectileParam);
        break;
    }

    if (CProjectileInfo::ms_apProjectile[i] == NULL) {
        return 0xFF;
    }

    CObject* projectile = CProjectileInfo::ms_apProjectile[i];
    gaProjectileInfo[i].m_eWeaponType = weapon;
    gaProjectileInfo[i].m_pSource = source;
    if (source != NULL) {
        CEntity_RegisterReference(source, &gaProjectileInfo[i].m_pSource);
    }

    projectile->m_matrix = *mat;
    projectile->UpdateRW();

    SetFrictionMoveSpeed(projectile, velocity);
    projectile->m_nPhysicalFlags = (projectile->m_nPhysicalFlags & ~0x200000000ULL) | ((u64)(gravity & 1) << 33);
    gaProjectileInfo[i].m_nExplosionTime = explosionTime;
    projectile->m_fElasticity = elasticity;
    projectile->m_nSpecialCollisionResponseCases = specialCollisionResponseCase;
    gaProjectileInfo[i].m_bInUse = 1;
    gaProjectileInfo[i].m_nUnk24 = owner;
    gaProjectileInfo[i].m_nUnk20 = explosionFlags;
    projectile->m_nObjectFlags &= ~0x400000ULL;
    CWorld_Add(projectile);
    gaProjectileInfo[i].m_vecPos = projectile->m_matrix.pos;
    if (source != NULL && source->IsPed()) {
        CPed* ped = static_cast<CPed*>(source);
        if (ped->m_pCollidingEntity == NULL) {
            ped->m_pCollidingEntity = projectile;
        }
    }
    return (u8)i;
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_001809a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void RemoveDetonatorProjectiles(s32 owner) {
    CProjectileInfo* info = gaProjectileInfo;
    CObject** proj = CProjectileInfo::ms_apProjectile;
    for (s32 i = 31; i >= 0; i--) {
        if (info->m_bInUse && info->m_eWeaponType == 13 && (owner == -1 || info->m_nUnk24 == owner)) {
            RemoveProjectile(info, *proj, 1);
        }
        proj++;
        info++;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180ec0);
#endif

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00180f70(s32 id, s32 bExplode) {
    RemoveProjectile(&gaProjectileInfo[id], CProjectileInfo::ms_apProjectile[id], bExplode);
    CProjectileInfo::ms_apProjectile[id] = NULL;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void RemoveProjectile(CProjectileInfo* info, CObject* projectile, s32 bExplode) {
    if (projectile == NULL || info == NULL || !info->m_bInUse) {
        return;
    }

    info->m_bInUse = 0;
    if (bExplode) {
        if ((projectile->m_nObjectFlags & 0x400000ULL) == 0) {
            projectile->m_nObjectFlags = (projectile->m_nObjectFlags & ~0x400000ULL) | 0x400000ULL;
            switch (info->m_eWeaponType) {
            case 12:
            case 13:
                CExplosion_AddExplosion(NULL, info->m_pSource, 0, &projectile->m_matrix.pos, 0, 1, 0, info->m_nUnk20);
                break;
            case 14:
            case 15:
                CExplosion_AddExplosion(NULL, info->m_pSource, 8, &projectile->m_matrix.pos, 0, 1, 0, info->m_nUnk20);
                break;
            case 17:
                CExplosion_AddExplosion(NULL, info->m_pSource, 1, &projectile->m_matrix.pos, 0, 1, 0, 0);
                break;
            case 18:
                if (info->m_pSource != NULL && info->m_pSource->IsVehicle()) {
                    if (projectile->m_nProjectileParam == 0) {
                        CEntity* driver = static_cast<CEntity*>(static_cast<CVehicle*>(info->m_pSource)->m_pDriver);
                        CExplosion_AddExplosion(NULL, driver, 2, &projectile->m_matrix.pos, 0, 1, 1, 0);
                    }
                } else {
                    if (projectile->m_nProjectileParam == 0) {
                        CExplosion_AddExplosion(NULL, info->m_pSource, 2, &projectile->m_matrix.pos, 0, 1, 1, 0);
                    }
                }
                break;
            }
        }
    }

    CWorld_Remove(projectile, 1);
    if (projectile != NULL) {
        typedef void (*DtorFn)(CObject*, s32);
        ((DtorFn)static_cast<void**>(projectile->m_vtable)[4])(projectile, 3);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180fc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void RemoveNotAdd(CEntity* entity, s32 weaponType, const CVectorPad* pos) {
    if (weaponType == 12) {
        CExplosion_AddExplosion(NULL, entity, 0, pos, 0, 1, 0, 0);
    } else if (weaponType == 17) {
        CExplosion_AddExplosion(NULL, entity, 1, pos, 0, 1, 0, 0);
    } else if (weaponType == 18) {
        CExplosion_AddExplosion(NULL, entity, 2, pos, 0, 1, 0, 0);
    }
}
#else
extern "C" void FUN_00181170(CEntity* entity, s32 weaponType, const CVectorPad* pos) {
    if (weaponType == 12) {
        CExplosion_AddExplosion(NULL, entity, 0, pos, 0, 1, 0, 0);
    } else if (weaponType == 17) {
        CExplosion_AddExplosion(NULL, entity, 1, pos, 0, 1, 0, 0);
    } else if (weaponType == 18) {
        CExplosion_AddExplosion(NULL, entity, 2, pos, 0, 1, 0, 0);
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void UpdateProjectiles(void) {
    f32 tearGasOffset = D_004A5FDC;
    for (s32 i = 0; i < 32; i++) {
        CProjectileInfo* info = &gaProjectileInfo[i];
        CObject* proj = CProjectileInfo::ms_apProjectile[i];
        if (!info->m_bInUse) {
            continue;
        }
        if (info->m_pSource != NULL && info->m_pSource->m_nFlags1_3 == 3 && !IsPointerValid(info->m_pSource)) {
            info->m_pSource = NULL;
        }
        if (proj == NULL) {
            info->m_bInUse = 0;
            continue;
        }

        s32 weapon = info->m_eWeaponType;
        if ((weapon == 12 || weapon == 13 || weapon == 16) && proj->m_fElasticity > 0.1f) {
            if (fabsf(proj->m_vecFrictionMoveSpeed.x) < 0.05f &&
                fabsf(proj->m_vecFrictionMoveSpeed.y) < 0.05f &&
                fabsf(proj->m_vecFrictionMoveSpeed.z) < 0.05f) {
                proj->m_fElasticity = 0.03f;
            }
        }

        f32 nextX = proj->m_matrix.pos.x + ms_fTimeStep * proj->m_vecFrictionMoveSpeed.x;
        f32 nextY = proj->m_matrix.pos.y + ms_fTimeStep * proj->m_vecFrictionMoveSpeed.y;
        if (nextX <= -2390.0f || nextX >= 1590.0f || nextY <= -1990.0f || nextY >= 1990.0f) {
            RemoveProjectile(info, proj, 0);
            continue;
        }

        if (info->m_eWeaponType == 16 && info->m_nExplosionTime - 19500 < m_snTimeInMilliseconds) {
            CVector vel;
            vel.x = 0.2f; vel.y = tearGasOffset; vel.z = 0.0f;
            CParticle_AddParticle(0, 0x17, &proj->m_matrix.pos, &vel, 0, 0.0f, 0, 0, 0);
            vel.x = -0.2f; vel.y = tearGasOffset; vel.z = 0.0f;
            CParticle_AddParticle(0, 0x17, &proj->m_matrix.pos, &vel, 0, 0.0f, 0, 0, 0);
            vel.x = tearGasOffset; vel.y = tearGasOffset; vel.z = 0.0f;
            CParticle_AddParticle(0, 0x17, &proj->m_matrix.pos, &vel, 0, 0.0f, 0, 0, 0);
            if (m_snTimeInMilliseconds & 0x200) {
                CWorld_SetPedsChoking(proj->m_matrix.pos.x, proj->m_matrix.pos.y, proj->m_matrix.pos.z, 6.0f, info->m_pSource);
            }
        }

        if (info->m_eWeaponType == 18) {
            CVector zero;
            zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
            FUN_001e8e70(0.7f, 0, 0x49, &info->m_vecPos, &proj->m_matrix.pos, &zero, 0, 0, 0, 0);
        }

        if (info->m_nExplosionTime < m_snTimeInMilliseconds && info->m_nExplosionTime != 0) {
            if (info->m_eWeaponType != 13) {
                RemoveProjectile(info, proj, 1);
            } else if (info->m_pSource != NULL && (info->m_pSource->m_nFlags1_3 == 3) && IsPedPlayer(info->m_pSource)) {
                CPed* ped = static_cast<CPed*>(info->m_pSource);
                s32 slot = CPed_GetWeaponSlot(ped, 0x24);
                if (ped->m_Weapons[slot].m_eWeaponType != 0x24 ||
                    ped->m_Weapons[CPed_GetWeaponSlot(ped, 0x24)].m_nAmmoTotal == 0) {
                    info->m_nExplosionTime = 0;
                }
            }
        } else {
            s32 w = info->m_eWeaponType;
            if (w == 18) {
                CVectorPad pos = proj->m_matrix.pos;
                u8 oldIgnore = CWorld_bIncludeDeadPeds;
                CWorld_bIncludeDeadPeds = 0;
                CWorld_pIgnoreEntity = proj;
                if (proj->m_bFlag20 ||
                    !CWorld_GetIsLineOfSightClear(&info->m_vecPos, &pos, 1, 1, 1, 1, 0, 0) ||
                    CheckProjectileHitEmpireAircraft(&pos, &proj->m_vecFrictionMoveSpeed) ||
                    TestRocketCollision(&pos)) {
                    RemoveProjectile(info, proj, 1);
                }
                CWorld_pIgnoreEntity = NULL;
                CWorld_bIncludeDeadPeds = oldIgnore;
                CVector newVel;
                newVel.x = proj->m_vecFrictionMoveSpeed.x * 1.07f;
                newVel.y = proj->m_vecFrictionMoveSpeed.y * 1.07f;
                newVel.z = proj->m_vecFrictionMoveSpeed.z * 1.07f;
                SetFrictionMoveSpeed(proj, &newVel);
            } else if (w == 17) {
                CVectorPad pos = proj->m_matrix.pos;
                CEntity* src = info->m_pSource;
                bool check = false;
                if (src == NULL) {
                    check = true;
                } else {
                    f32 dx = info->m_vecPos.x - src->m_matrix.pos.x;
                    f32 dy = info->m_vecPos.y - src->m_matrix.pos.y;
                    f32 dz = info->m_vecPos.z - src->m_matrix.pos.z;
                    if (dx * dx + dy * dy + dz * dz >= 2.0f) {
                        check = true;
                    }
                }
                CWorld_pIgnoreEntity = proj;
                if (check) {
                    if (proj->m_bFlag20 || !CWorld_GetIsLineOfSightClear(&info->m_vecPos, &pos, 1, 1, 1, 1, 0, 0)) {
                        RemoveProjectile(info, proj, 1);
                    }
                }
                CWorld_pIgnoreEntity = NULL;
            } else if (w == 14 || w == 15) {
                if (proj->m_nLastWeaponDamaged != -1) {
                    RemoveProjectile(info, proj, 1);
                } else if ((w == 14 &&
                            (proj->m_vecFrictionMoveSpeed.x * proj->m_vecFrictionMoveSpeed.x +
                             proj->m_vecFrictionMoveSpeed.y * proj->m_vecFrictionMoveSpeed.y +
                             proj->m_vecFrictionMoveSpeed.z * proj->m_vecFrictionMoveSpeed.z) == 0.0f) ||
                           (w == 15 && proj->m_bIsInWater)) {
                    if (proj->m_nCollisionRecords == 0) {
                        CPool* vehiclePool = CPools::GetVehiclePool();
                        for (s32 idx = vehiclePool->GetSize() - 1; idx != -1; idx--) {
                            CVehicle* veh = vehiclePool->GetSlot<CVehicle>(idx, 0x8C0);
                            if (veh != NULL && FUN_003c5ea0(proj->m_matrix.pos.x, proj->m_matrix.pos.y, proj->m_matrix.pos.z, 1.0f, veh)) {
                                RemoveProjectile(info, proj, 1);
                            }
                        }
                        CPool* pedPool = CPools::GetPedPool();
                        for (s32 idx = pedPool->GetSize() - 1; idx != -1; idx--) {
                            CPed* ped = pedPool->GetSlot<CPed>(idx, 0xD20);
                            if (ped != NULL && FUN_003c5ea0(proj->m_matrix.pos.x, proj->m_matrix.pos.y, proj->m_matrix.pos.z, 1.0f, ped)) {
                                RemoveProjectile(info, proj, 1);
                            }
                        }
                    } else {
                        for (s32 c = 0; c < proj->m_nCollisionRecords; c++) {
                            CEntity* colEnt = proj->m_aCollisionRecords[c];
                            if (colEnt != NULL && colEnt->m_nFlags1_3 != 1 && colEnt->m_nFlags1_3 != 4) {
                                RemoveProjectile(info, proj, 1);
                            }
                        }
                    }
                }
            }
        }

        info->m_vecPos = proj->m_matrix.pos;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00181208);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void RemoveAllProjectiles(void) {
    CProjectileInfo* info = gaProjectileInfo;
    CObject** proj = CProjectileInfo::ms_apProjectile;
    for (s32 i = 31; i >= 0; i--) {
        if (info->m_bInUse) {
            RemoveProjectile(info, *proj, 0);
        }
        info++;
        proj++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00181b78);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 RemoveIfThisIsAProjectile(CObject* object, s32 bExplode) {
    CProjectileInfo* info = gaProjectileInfo;
    CObject** proj = CProjectileInfo::ms_apProjectile;
    for (s32 i = 0; i < 32; i++) {
        if (*proj == object) {
            RemoveProjectile(info, *proj, bExplode);
            *proj = NULL;
            return 1;
        }
        info++;
        proj++;
    }
    return 0;
}
#else
extern "C" s32 FUN_00181be0(CObject* object, s32 bExplode) {
    CProjectileInfo* info = D_004E3460;
    CObject** proj = D_0072D358;
    for (s32 i = 0; i < 32; i++) {
        if (*proj == object) {
            RemoveProjectile(info, *proj, bExplode);
            *proj = NULL;
            return 1;
        }
        info++;
        proj++;
    }
    return 0;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", func_00181C50);
