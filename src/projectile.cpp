#include "common.h"
#include "CObject.h"
#include "CVector.h"

struct CProjectileInfo {
    s32 m_eWeaponType;     // 0x00
    CEntity* m_pSource;    // 0x04
    u32 m_nExplosionTime;  // 0x08
    u32 m_bInUse;          // 0x0C
    CVectorPad m_vecPos;   // 0x10..0x1F
    u32 m_nUnk20;          // 0x20
    s32 m_nUnk24;          // 0x24
    u8 m_nPad28[8];        // 0x28..0x2F
};

extern CProjectileInfo D_004E3460[32];
extern CObject* D_0072D358[32];
extern u8* D_0048A040;
extern u32 D_004CD104;
extern f32 D_004CD110;
extern u8 D_004CD180;
extern CEntity* D_004CD184;
extern f32 D_004A5FDC;
extern u8* D_00487A98;
extern u8* D_00487A94;
extern u8 D_006F44D0[];
extern u8 D_006F4520;

extern "C" {
    void* FUN_00131380(u32 size);
    CObject* FUN_00261498(void* mem, s32 modelIndex, s32 unk);
    void FUN_0036d480(CEntity* entity, CEntity** ref);
    void FUN_003562c0(CPhysical* phys, const CVector* vel);
    void FUN_0018f8f8(CEntity* entity);
    void FUN_0018fa50(CEntity* entity, s32 flag);
    void FUN_002e1140(CEntity* victim, CEntity* creator, s32 type, const CVectorPad* pos, u32 time, u8 makeSound, u32 unk7, u32 unk8);
    void FUN_00473dc8(const char* msg);
    s32 FUN_0020c400(CEntity* ped);
    CEntity* FUN_0020c310(CEntity* ped);
    CEntity* FUN_00218990(CEntity* ped);
    s32 FUN_00200148(CEntity* ped, s32 weaponType);
    void FUN_001e9040(s32 a, s32 type, const CVectorPad* pos, const CVector* vel, s32 e, f32 f, s32 g, s32 h, s32 i);
    void FUN_001e8e70(f32 a, s32 b, s32 type, const CVectorPad* p1, const CVectorPad* p2, const CVector* vel, s32 g, s32 h, s32 i, s32 j);
    void FUN_00196cf0(f32 x, f32 y, f32 z, f32 radius, CEntity* source);
    s32 FUN_0018fc88(const CVectorPad* p1, const CVectorPad* p2, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
    s32 FUN_002eb1b8(const CVectorPad* pos, const CVectorPad* vel);
    s32 FUN_0022f4b8(const CVectorPad* pos);
    s32 FUN_003c5ea0(f32 x, f32 y, f32 z, f32 r, void* entity);
    f32 FUN_0044a648(f32 x, f32 y);
    f32 sqrtf(f32 x);
    f32 fabsf(f32 x);
    void FUN_0017efa8(void);
    CProjectileInfo* FUN_0017eff0(s32 id);
    u8 FUN_0017f008(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, u32 unk5);
    u8 FUN_00180568(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, const CVector* target, u32 unk6);
    u8 FUN_001809a0(f32 elasticity, s32 weapon, CEntity* entity, const CMatrix* mat, const CVector* velocity, s32 gravity, u32 explosionTime, u8 unk8, u32 unk9, s32 unk10, s32 unk11);
    void FUN_00180ec0(s32 param_1);
    void FUN_00180f70(s32 id, s32 bExplode);
    void FUN_00180fc8(CProjectileInfo* info, CObject* projectile, s32 bExplode);
    void FUN_00181170(CEntity* entity, s32 weaponType, const CVectorPad* pos);
    void FUN_00181208(void);
    void FUN_00181b78(void);
    s32 FUN_00181be0(CObject* object, s32 bExplode);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_0017efa8(void) {
    CProjectileInfo* info = D_004E3460;
    CObject** proj = D_0072D358;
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

CProjectileInfo* FUN_0017eff0(s32 id) {
    return &D_004E3460[id];
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 FUN_0017f008(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, u32 unk5) {
    s32 gravity = 1;
    u32 expTime = 0;
    u8 unk8 = 0;
    f32 angle = 0.0f;
    f32 elasticity = 0.75f;
    CObjectPlaceable placeable;
    CVector velocity;

    switch (weapon) {
    case 12:
    case 13: {
        expTime = D_004CD104 + 0x834;
        f32 scale = (speed == 0.0f) ? 0.0f : (speed * 0.22f + 0.15f);
        if (entity != NULL && (entity->m_nFlags1_3 == 3 || entity->m_nFlags1_3 == 7) &&
            (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = FUN_0044a648(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        velocity.x = scale * -FUN_0044a2d0(angle);
        velocity.y = scale * FUN_0044a0e0(angle);
        velocity.z = (speed * 0.4f + 0.4f) * scale;
        if (entity != NULL && entity->m_nFlags1_3 == 3) {
            CPhysical* phys = (CPhysical*)entity;
            velocity.x += phys->m_vecFrictionMoveSpeed.x;
            velocity.y += phys->m_vecFrictionMoveSpeed.y;
            velocity.z += phys->m_vecFrictionMoveSpeed.z;
        }
        unk8 = 5;
        elasticity = 0.5f;
        break;
    }
    case 14:
    case 15: {
        expTime = 0;
        if (entity != NULL && (entity->m_nFlags1_3 == 3 || entity->m_nFlags1_3 == 7 || entity->m_nFlags1_3 == 2) &&
            (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = FUN_0044a648(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        if (weapon == 15) {
            velocity.x = speed * FUN_0044a2d0(angle);
            velocity.y = speed * -FUN_0044a0e0(angle);
            velocity.z = speed;
        } else {
            velocity.x = speed * -FUN_0044a2d0(angle);
            velocity.y = speed * FUN_0044a0e0(angle);
            velocity.z = (speed * 0.4f + 0.4f) * speed;
        }
        unk8 = 5;
        elasticity = 0.0f;
        break;
    }
    case 16: {
        expTime = D_004CD104 + 20000;
        f32 scale = (speed == 0.0f) ? 0.0f : (speed * 0.22f + 0.15f);
        if (entity != NULL && (entity->m_nFlags1_3 == 3 || entity->m_nFlags1_3 == 7) &&
            (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = FUN_0044a648(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        velocity.x = scale * -FUN_0044a2d0(angle);
        velocity.y = scale * FUN_0044a0e0(angle);
        velocity.z = (speed * 0.4f + 0.4f) * scale;
        unk8 = 5;
        elasticity = 0.5f;
        break;
    }
    case 17: {
        f32 scale = speed * 0.22f + 0.15f;
        expTime = D_004CD104 + 2000;
        if (scale < 0.23f) {
            scale = 0.23f;
        }
        if (entity != NULL && (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f)) {
            angle = FUN_0044a648(-entity->m_matrix.up.x, entity->m_matrix.up.y);
        }
        placeable.m_matrix.SetRotateZ(angle);
        placeable.m_matrix.pos.x += pos->x;
        placeable.m_matrix.pos.y += pos->y;
        placeable.m_matrix.pos.z += pos->z;
        velocity.x = scale * -FUN_0044a2d0(angle);
        velocity.y = scale * FUN_0044a0e0(angle);
        velocity.z = (speed * 0.2f + 0.4f) * scale;
        if (entity != NULL && entity->m_nFlags1_3 == 3) {
            CPhysical* phys = (CPhysical*)entity;
            velocity.x += phys->m_vecFrictionMoveSpeed.x;
            velocity.y += phys->m_vecFrictionMoveSpeed.y;
            velocity.z += phys->m_vecFrictionMoveSpeed.z;
        }
        break;
    }
    case 18: {
        f32 spd = 0.35f;
        expTime = D_004CD104 + 2000;
        if (entity == NULL) {
            placeable.m_matrix.SetRotateZ(0.0f);
            placeable.m_matrix.pos.x += pos->x;
            placeable.m_matrix.pos.y += pos->y;
            placeable.m_matrix.pos.z += pos->z;
        } else if (entity->m_nModelIndex == 0x113) {
            placeable.m_matrix = entity->m_matrix;
            placeable.m_matrix.pos = *pos;
            CPhysical* phys = (CPhysical*)entity;
            f32 dotFwd = phys->m_vecFrictionMoveSpeed.x * phys->m_matrix.up.x +
                         phys->m_vecFrictionMoveSpeed.y * phys->m_matrix.up.y +
                         phys->m_vecFrictionMoveSpeed.z * phys->m_matrix.up.z;
            f32 dotUp = phys->m_vecFrictionMoveSpeed.x * phys->m_matrix.at.x +
                        phys->m_vecFrictionMoveSpeed.y * phys->m_matrix.at.y +
                        phys->m_vecFrictionMoveSpeed.z * phys->m_matrix.at.z;
            spd = (dotFwd > 0.0f ? dotFwd : 0.0f) + 0.35f + (dotUp > 0.0f ? dotUp : 0.0f);
        } else if (entity->m_nFlags1_3 == 3 && FUN_0020c310(entity)) {
            s32 camOff = (s32)D_006F4520 * 0x270;
            CVector* camFwd = (CVector*)(D_006F44D0 + camOff + 0x80);
            CVector* camUp = (CVector*)(D_006F44D0 + camOff + 0xD0);
            placeable.m_matrix.up.x = camFwd->x;
            placeable.m_matrix.up.y = camFwd->y;
            placeable.m_matrix.up.z = camFwd->z;
            placeable.m_matrix.at.x = camUp->x;
            placeable.m_matrix.at.y = camUp->y;
            placeable.m_matrix.at.z = camUp->z;
            placeable.m_matrix.right.x = camUp->y * camFwd->z - camUp->z * camFwd->y;
            placeable.m_matrix.right.y = -camUp->x * camFwd->z + camUp->z * camFwd->x;
            placeable.m_matrix.right.z = camUp->x * camFwd->y - camUp->y * camFwd->x;
            placeable.m_matrix.pos = *pos;
        } else if (entity->m_nFlags1_3 == 3 && FUN_00218990(entity)) {
            CEntity* target = FUN_00218990(entity);
            f32 ry = FUN_0044a648(0.0f, target->m_matrix.pos.z - pos->z);
            spd = speed * spd + 0.15f;
            f32 rz = 0.0f;
            if (-entity->m_matrix.up.x != 0.0f || entity->m_matrix.up.y != 0.0f) {
                rz = FUN_0044a648(-entity->m_matrix.up.x, entity->m_matrix.up.y);
            }
            f32 cy = FUN_0044a0e0(ry);
            f32 sy = FUN_0044a2d0(ry);
            f32 cz = FUN_0044a0e0(rz);
            f32 sz = FUN_0044a2d0(rz);
            placeable.m_matrix.right.x = cy * cz;
            placeable.m_matrix.right.y = cy * sz;
            placeable.m_matrix.right.z = -sy;
            placeable.m_matrix.up.x = -sz;
            placeable.m_matrix.up.y = cz;
            placeable.m_matrix.up.z = 0.0f;
            placeable.m_matrix.at.x = sy * cz;
            placeable.m_matrix.at.y = sy * sz;
            placeable.m_matrix.at.z = cy;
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
        FUN_00473dc8("Undefined projectile type, AddProjectile, ProjectileInfo.cpp");
        break;
    }

    return FUN_001809a0(elasticity, weapon, entity, &placeable.m_matrix, &velocity, gravity, expTime, unk8, unk5, 0, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_0017f008);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 FUN_00180568(f32 speed, CEntity* entity, s32 weapon, const CVectorPad* pos, const CVector* target, u32 unk6) {
    s32 gravity = 1;
    u32 expTime = 0;
    CObjectPlaceable placeable;
    CVector velocity;

    CVector fwd;
    fwd.x = target->x - pos->x;
    fwd.y = target->y - pos->y;
    fwd.z = target->z - pos->z;

    f32 lenSq = fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z;
    if (lenSq <= 0.0f) {
        fwd.x = 1.0f;
    } else {
        f32 invLen = 1.0f / sqrtf(lenSq);
        fwd.x *= invLen;
        fwd.y *= invLen;
        fwd.z *= invLen;
    }

    placeable.m_matrix.right.x = fwd.y * 1.0f - fwd.z * 0.0f;
    placeable.m_matrix.right.y = -fwd.x * 1.0f + fwd.z * 0.0f;
    placeable.m_matrix.right.z = fwd.x * 0.0f - fwd.y * 0.0f;

    placeable.m_matrix.at.x = placeable.m_matrix.right.y * fwd.z - placeable.m_matrix.right.z * fwd.y;
    placeable.m_matrix.at.y = -placeable.m_matrix.right.x * fwd.z + placeable.m_matrix.right.z * fwd.x;
    placeable.m_matrix.at.z = placeable.m_matrix.right.x * fwd.y - placeable.m_matrix.right.y * fwd.x;

    placeable.m_matrix.pos = *pos;

    if (weapon == 18) {
        f32 spd = 0.35f;
        expTime = D_004CD104 + 2000;
        if (entity != NULL) {
            if (entity->m_nModelIndex == 0x113) {
                CPhysical* phys = (CPhysical*)entity;
                f32 dotFwd = phys->m_vecFrictionMoveSpeed.x * phys->m_matrix.up.x +
                             phys->m_vecFrictionMoveSpeed.y * phys->m_matrix.up.y +
                             phys->m_vecFrictionMoveSpeed.z * phys->m_matrix.up.z;
                f32 dotUp = phys->m_vecFrictionMoveSpeed.x * phys->m_matrix.at.x +
                            phys->m_vecFrictionMoveSpeed.y * phys->m_matrix.at.y +
                            phys->m_vecFrictionMoveSpeed.z * phys->m_matrix.at.z;
                spd = (dotFwd > 0.0f ? dotFwd : 0.0f) + 0.35f + (dotUp > 0.0f ? dotUp : 0.0f);
            } else if (entity->m_nFlags1_3 == 3) {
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
        FUN_00473dc8("Undefined projectile type, AddProjectile, ProjectileInfo.cpp");
    }

    return FUN_001809a0(0.75f, weapon, entity, &placeable.m_matrix, &velocity, gravity, expTime, 0, unk6, 0, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180568);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 FUN_001809a0(f32 elasticity, s32 weapon, CEntity* entity, const CMatrix* mat, const CVector* velocity, s32 gravity, u32 explosionTime, u8 unk8, u32 unk9, s32 unk10, s32 unk11) {
    s32 i = 0;
    while (D_004E3460[i].m_bInUse && i < 32) {
        i++;
    }
    if (i == 32) {
        return 0;
    }

    switch (weapon) {
    case 12:
    case 13:
        D_0072D358[i] = FUN_00261498(FUN_00131380(0x200), 0x156, 0);
        D_0072D358[i]->m_fTurnMass = 10000.0f;
        break;
    case 14:
        D_0072D358[i] = FUN_00261498(FUN_00131380(0x200), *(u16*)(D_0048A040 + 0x52), 0);
        D_0072D358[i]->m_fTurnMass = 10000.0f;
        D_0072D358[i]->m_bFlag16 = 1;
        D_0072D358[i]->m_bFlag18 = 0;
        D_0072D358[i]->m_bObjFlag26 = 1;
        break;
    case 15:
        D_0072D358[i] = FUN_00261498(FUN_00131380(0x200), *(u16*)(D_0048A040 + 0x82), 0);
        *(f32*)((u8*)D_0072D358[i] + 0x158) = D_0072D358[i]->m_fMass * 0.016f;
        D_0072D358[i]->m_fTurnMass = 10000.0f;
        D_0072D358[i]->m_bFlag16 = 1;
        D_0072D358[i]->m_bFlag18 = 0;
        D_0072D358[i]->m_bObjFlag26 = 1;
        break;
    case 16:
        D_0072D358[i] = FUN_00261498(FUN_00131380(0x200), 0x157, 0);
        break;
    case 17:
        D_0072D358[i] = FUN_00261498(FUN_00131380(0x200), 0x158, 0);
        break;
    case 18:
        D_0072D358[i] = FUN_00261498(FUN_00131380(0x200), 0x159, unk10);
        break;
    }

    if (D_0072D358[i] == NULL) {
        return 0xFF;
    }

    CObject* proj = D_0072D358[i];
    D_004E3460[i].m_eWeaponType = weapon;
    D_004E3460[i].m_pSource = entity;
    if (entity != NULL) {
        FUN_0036d480(entity, &D_004E3460[i].m_pSource);
    }

    proj->m_matrix = *mat;
    if (proj->m_pMatrix != NULL) {
        proj->m_pMatrix->right.x = proj->m_matrix.right.x;
        proj->m_pMatrix->right.y = proj->m_matrix.right.y;
        proj->m_pMatrix->right.z = proj->m_matrix.right.z;
        proj->m_pMatrix->up.x = proj->m_matrix.up.x;
        proj->m_pMatrix->up.y = proj->m_matrix.up.y;
        proj->m_pMatrix->up.z = proj->m_matrix.up.z;
        proj->m_pMatrix->at.x = proj->m_matrix.at.x;
        proj->m_pMatrix->at.y = proj->m_matrix.at.y;
        proj->m_pMatrix->at.z = proj->m_matrix.at.z;
        proj->m_pMatrix->pos.x = proj->m_matrix.pos.x;
        proj->m_pMatrix->pos.y = proj->m_matrix.pos.y;
        proj->m_pMatrix->pos.z = proj->m_matrix.pos.z;
    }

    FUN_003562c0(proj, velocity);
    proj->m_nPhysicalFlags = (proj->m_nPhysicalFlags & ~0x200000000ULL) | ((u64)(gravity & 1) << 33);
    D_004E3460[i].m_nExplosionTime = explosionTime;
    proj->m_fElasticity = elasticity;
    proj->m_nSpecialCollisionResponseCases = unk8;
    D_004E3460[i].m_bInUse = 1;
    D_004E3460[i].m_nUnk24 = unk11;
    D_004E3460[i].m_nUnk20 = unk9;
    proj->m_nObjectFlags &= ~0x400000ULL;
    FUN_0018f8f8(proj);
    D_004E3460[i].m_vecPos = proj->m_matrix.pos;
    if (entity != NULL && entity->m_nFlags1_3 == 3 && *(CObject**)((u8*)entity + 0x854) == NULL) {
        *(CObject**)((u8*)entity + 0x854) = proj;
    }
    return (u8)i;
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_001809a0);
#endif

void FUN_00180fc8(CProjectileInfo* info, CObject* projectile, s32 bExplode);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void FUN_00180ec0(s32 param_1) {
    CProjectileInfo* info = D_004E3460;
    CObject** proj = D_0072D358;
    for (s32 i = 31; i >= 0; i--) {
        if (info->m_bInUse && info->m_eWeaponType == 13 && (param_1 == -1 || info->m_nUnk24 == param_1)) {
            FUN_00180fc8(info, *proj, 1);
        }
        proj++;
        info++;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180ec0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00180f70(s32 id, s32 bExplode) {
    FUN_00180fc8(&D_004E3460[id], D_0072D358[id], bExplode);
    D_0072D358[id] = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180f70);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void FUN_00180fc8(CProjectileInfo* info, CObject* projectile, s32 bExplode) {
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
                FUN_002e1140(NULL, info->m_pSource, 0, &projectile->m_matrix.pos, 0, 1, 0, info->m_nUnk20);
                break;
            case 14:
            case 15:
                FUN_002e1140(NULL, info->m_pSource, 8, &projectile->m_matrix.pos, 0, 1, 0, info->m_nUnk20);
                break;
            case 17:
                FUN_002e1140(NULL, info->m_pSource, 1, &projectile->m_matrix.pos, 0, 1, 0, 0);
                break;
            case 18:
                if (info->m_pSource != NULL && info->m_pSource->m_nFlags1_3 == 2) {
                    if (*(s32*)((u8*)projectile + 0x1F0) == 0) {
                        FUN_002e1140(NULL, *(CEntity**)((u8*)info->m_pSource + 0x384), 2, &projectile->m_matrix.pos, 0, 1, 1, 0);
                    }
                } else {
                    if (*(s32*)((u8*)projectile + 0x1F0) == 0) {
                        FUN_002e1140(NULL, info->m_pSource, 2, &projectile->m_matrix.pos, 0, 1, 1, 0);
                    }
                }
                break;
            }
        }
    }

    FUN_0018fa50(projectile, 1);
    if (projectile != NULL) {
        typedef void (*DtorFn)(void*, s32);
        ((DtorFn*)projectile->m_vtable)[4](projectile, 3);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00180fc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00181170(CEntity* entity, s32 weaponType, const CVectorPad* pos) {
    if (weaponType == 12) {
        FUN_002e1140(NULL, entity, 0, pos, 0, 1, 0, 0);
    } else if (weaponType == 17) {
        FUN_002e1140(NULL, entity, 1, pos, 0, 1, 0, 0);
    } else if (weaponType == 18) {
        FUN_002e1140(NULL, entity, 2, pos, 0, 1, 0, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00181170);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00181208(void) {
    f32 tearGasOffset = D_004A5FDC;
    for (s32 i = 0; i < 32; i++) {
        CProjectileInfo* info = &D_004E3460[i];
        CObject* proj = D_0072D358[i];
        if (!info->m_bInUse) {
            continue;
        }
        if (info->m_pSource != NULL && info->m_pSource->m_nFlags1_3 == 3 && !FUN_0020c400(info->m_pSource)) {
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

        f32 nextX = proj->m_matrix.pos.x + D_004CD110 * proj->m_vecFrictionMoveSpeed.x;
        f32 nextY = proj->m_matrix.pos.y + D_004CD110 * proj->m_vecFrictionMoveSpeed.y;
        if (nextX <= -2390.0f || nextX >= 1590.0f || nextY <= -1990.0f || nextY >= 1990.0f) {
            FUN_00180fc8(info, proj, 0);
            continue;
        }

        if (info->m_eWeaponType == 16 && info->m_nExplosionTime - 19500 < D_004CD104) {
            CVector vel;
            vel.x = 0.2f; vel.y = tearGasOffset; vel.z = 0.0f;
            FUN_001e9040(0, 0x17, &proj->m_matrix.pos, &vel, 0, 0.0f, 0, 0, 0);
            vel.x = -0.2f; vel.y = tearGasOffset; vel.z = 0.0f;
            FUN_001e9040(0, 0x17, &proj->m_matrix.pos, &vel, 0, 0.0f, 0, 0, 0);
            vel.x = tearGasOffset; vel.y = tearGasOffset; vel.z = 0.0f;
            FUN_001e9040(0, 0x17, &proj->m_matrix.pos, &vel, 0, 0.0f, 0, 0, 0);
            if (D_004CD104 & 0x200) {
                FUN_00196cf0(proj->m_matrix.pos.x, proj->m_matrix.pos.y, proj->m_matrix.pos.z, 6.0f, info->m_pSource);
            }
        }

        if (info->m_eWeaponType == 18) {
            CVector zero;
            zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
            FUN_001e8e70(0.7f, 0, 0x49, &info->m_vecPos, &proj->m_matrix.pos, &zero, 0, 0, 0, 0);
        }

        if (info->m_nExplosionTime < D_004CD104 && info->m_nExplosionTime != 0) {
            if (info->m_eWeaponType != 13) {
                FUN_00180fc8(info, proj, 1);
            } else if (info->m_pSource != NULL && (info->m_pSource->m_nFlags1_3 == 3) && FUN_0020c310(info->m_pSource)) {
                CEntity* ped = info->m_pSource;
                s32 slot = FUN_00200148(ped, 0x24);
                if (*(s32*)((u8*)ped + slot * 0x1C + 0x578) != 0x24 ||
                    *(s32*)((u8*)ped + FUN_00200148(ped, 0x24) * 0x1C + 0x584) == 0) {
                    info->m_nExplosionTime = 0;
                }
            }
        } else {
            s32 w = info->m_eWeaponType;
            if (w == 18) {
                CVectorPad pos = proj->m_matrix.pos;
                u8 oldIgnore = D_004CD180;
                D_004CD180 = 0;
                D_004CD184 = proj;
                if (proj->m_bFlag20 ||
                    !FUN_0018fc88(&info->m_vecPos, &pos, 1, 1, 1, 1, 0, 0) ||
                    FUN_002eb1b8(&pos, &proj->m_vecFrictionMoveSpeed) ||
                    FUN_0022f4b8(&pos)) {
                    FUN_00180fc8(info, proj, 1);
                }
                D_004CD184 = NULL;
                D_004CD180 = oldIgnore;
                CVector newVel;
                newVel.x = proj->m_vecFrictionMoveSpeed.x * 1.07f;
                newVel.y = proj->m_vecFrictionMoveSpeed.y * 1.07f;
                newVel.z = proj->m_vecFrictionMoveSpeed.z * 1.07f;
                FUN_003562c0(proj, &newVel);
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
                if (check) {
                    D_004CD184 = proj;
                    if (proj->m_bFlag20 || !FUN_0018fc88(&info->m_vecPos, &pos, 1, 1, 1, 1, 0, 0)) {
                        FUN_00180fc8(info, proj, 1);
                    }
                }
                D_004CD184 = NULL;
            } else if (w == 14 || w == 15) {
                if ((s8)proj->m_nPad5B != -1) {
                    FUN_00180fc8(info, proj, 1);
                } else if ((w == 14 &&
                           (proj->m_vecFrictionMoveSpeed.x * proj->m_vecFrictionMoveSpeed.x +
                            proj->m_vecFrictionMoveSpeed.y * proj->m_vecFrictionMoveSpeed.y +
                            proj->m_vecFrictionMoveSpeed.z * proj->m_vecFrictionMoveSpeed.z) == 0.0f) ||
                           (w == 15 && (proj->m_nPhysicalFlags & 0x10000000000ULL) != 0)) {
                    u8 numCols = *(u8*)((u8*)proj + 0x136);
                    if (numCols == 0) {
                        u8* pedPool = D_00487A98;
                        s32 idx = *(s32*)(pedPool + 8) - 1;
                        while (idx != -1) {
                            void* ped = NULL;
                            if (idx >= 0 && idx < *(s32*)(pedPool + 8) && (*(u8*)(*(u32*)(pedPool + 4) + idx) & 0x80) == 0) {
                                ped = (void*)(*(u32*)pedPool + idx * 0x8C0);
                            }
                            idx--;
                            if (ped != NULL && FUN_003c5ea0(proj->m_matrix.pos.x, proj->m_matrix.pos.y, proj->m_matrix.pos.z, 1.0f, ped)) {
                                FUN_00180fc8(info, proj, 1);
                            }
                        }
                        u8* vehPool = D_00487A94;
                        idx = *(s32*)(vehPool + 8) - 1;
                        while (idx != -1) {
                            void* veh = NULL;
                            if (idx >= 0 && idx < *(s32*)(vehPool + 8) && (*(u8*)(*(u32*)(vehPool + 4) + idx) & 0x80) == 0) {
                                veh = (void*)(*(u32*)vehPool + idx * 0xD20);
                            }
                            idx--;
                            if (veh != NULL && FUN_003c5ea0(proj->m_matrix.pos.x, proj->m_matrix.pos.y, proj->m_matrix.pos.z, 1.0f, veh)) {
                                FUN_00180fc8(info, proj, 1);
                            }
                        }
                    } else {
                        for (s32 c = 0; c < *(u8*)((u8*)proj + 0x136); c++) {
                            CEntity* colEnt = proj->m_aCollisionRecords[c];
                            if (colEnt != NULL && colEnt->m_nFlags1_3 != 1 && colEnt->m_nFlags1_3 != 4) {
                                FUN_00180fc8(info, proj, 1);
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
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00181208);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00181b78(void) {
    CProjectileInfo* info = D_004E3460;
    CObject** proj = D_0072D358;
    for (s32 i = 31; i >= 0; i--) {
        if (info->m_bInUse) {
            FUN_00180fc8(info, *proj, 0);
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
s32 FUN_00181be0(CObject* object, s32 bExplode) {
    CObject** proj = D_0072D358;
    CProjectileInfo* info = D_004E3460;
    for (s32 i = 0; i < 32; i++) {
        if (*proj == object) {
            FUN_00180fc8(info, *proj, bExplode);
            *proj = NULL;
            return 1;
        }
        info++;
        proj++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/projectile", FUN_00181be0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/projectile", func_00181C50);
