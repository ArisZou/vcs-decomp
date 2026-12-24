#include "common.h"
#include "CExplosion.h"
#include "CEntity.h"
#include "CPlayerInfo.h"
#include "CCamera.h"
#include "CAutomobile.h"
#include "CEventList.h"
#include "CTimer.h"

static inline f32 Sqrtf(f32 x) {
    f32 res;
    __asm__("sqrt.s %0, %1" : "=f"(res) : "f"(x));
    return res;
}

struct CUnk72A590 {
    u8 pad[0xC8];
    const char* name;
};

extern u8 D_0051F410;
extern CUnk72A590 gScriptCommandNames __asm__("D_0072A590");
extern const char D_004B41E0[];
extern const char D_004B4148[];

extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
extern void* gpCoronaTexture[] __asm__("D_00487758");
extern void* gpShadowHeliTex __asm__("D_00489170");
extern void* gpShadowExplosionTex __asm__("D_0048917C");
extern u8 gFireManager[] __asm__("D_0051D7D0");

extern "C" {
CEntity* FindPlayerPed(void) __asm__("FUN_0024a430");
void CShadows_AddPermanentShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist,
                  u8 type, void* texture, CVectorPad* pos, s16 intensity,
                  u8 red, u8 green, u8 blue, u32 lifeTime, f32 scale) __asm__("FUN_003898e8");
s32 CShadows_StoreStaticShadow(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist,
                 f32 scale, f32 drawDist, f32 unk8, u32 id, u8 type,
                 void* texture, CVectorPad* pos, s16 intensity, u8 r, u8 g,
                 u8 b, s32 temp, f32 upDist, f32 unk19) __asm__("FUN_003899b0");
void CEntity_RegisterReference(CEntity* target, CEntity** ref) __asm__("FUN_0036d480");
f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
void CEventList_RegisterEventAtPos(s32 type, CVectorPad* pos, s32 time) __asm__("FUN_002794d8");
void CEventList_RegisterEvent(s32 type, s32 entityType, CEntity* entity, CEntity* criminal, s32 time) __asm__("FUN_002792c0");
s32 GetWaterLevelNoWaves(f32 x, f32 y, f32 z, f32* outWaterLevel) __asm__("FUN_0026f108");
void CFireManager_StartFire(void* fireMgr, const CVectorPad& pos, f32 size, u8 propagation) __asm__("FUN_002bd6f0");
void CParticle_AddParticle(f32 size, s32 type, CVectorPad* pos, CVectorPad* vel, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("FUN_001e9040");
s32 CWorld_ProcessVerticalLine(f32 z, const CVectorPad* pos, void* outColPoint, void* outEntity, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5) __asm__("FUN_001921a0");
void CParticle_AddParticleColor(f32 size, s32 type, CVectorPad* pos, CVectorPad* vel, s32 a, u32* col, s32 rot, s32 ang, s32 b) __asm__("FUN_001e9078");
void FUN_001ebd28(f32 fPower, f32 fSize, const CVectorPad& vecPos);
void CWorld_TriggerExplosion(f32 radius, f32 power, const CVectorPad* pos, CEntity* creator, s32 bProcessRemote, s32 unk, s32 soundType) __asm__("FUN_00192760");
void CamShake(f32 force, f32 x, f32 y, f32 z, CCamera* cam) __asm__("FUN_00376a28");
u8* GetPad(s32 idx) __asm__("FUN_002852a8");
void FUN_002839d0(f32 x, f32 y, f32 z, u8* pad, s16 duration, u8 strength);
void FUN_0027dd80(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
                  const CVectorPad& coors, f32 size, f32 drawDist, void* tex,
                  u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
                  s32 useNearDist, f32 nearDist, void* pAttachedTo);
void CPointLights_AddLight(f32 radius, f32 r, f32 g, f32 b, u8 fogType, CVectorPad* pos, CVectorPad* dir, u8 a, u32 b2) __asm__("FUN_0040e1d0");
void CWorld_SetPedsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00196b38");
void CWorld_SetCarsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00196ec8");
void CWorld_SetObjectsOnFire(f32 x, f32 y, f32 z, f32 radius, CEntity* reason) __asm__("FUN_00197068");
s32 FUN_001921a0(f32 z, const CVectorPad& pos, void* outColPoint, void* outEntity,
                 s32 a, s32 b, s32 c, s32 d, s32 e);
u32 GetRandomNumber(void) __asm__("FUN_00408058");
f32 RandFloat01(void) __asm__("FUN_004080b8");
u64 FUN_00443bc8(u32 a, s32 b);
f32 GameCos(f32 x) __asm__("FUN_0044a0e0");
f32 GameSin(f32 x) __asm__("FUN_0044a2d0");
void DPRINT(const char* msg) __asm__("FUN_00473dc8");

s32 FUN_002e3398(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, s32 type);
void FUN_002e3448(f32 radius, const CVectorPad* pos);
void FUN_002e34c8(s32 initialize_p, s32 priority);
void FUN_002e3528(void);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CExplosion::AddExplosion(CEntity* victim, CEntity* creator, eExplosionType type,
                             const CVectorPad* pos, s32 time, u8 makeSound,
                             u32 unused7, s32 scaleFlag) {
    u32 color = 0xFFA0A0A0;
    u32 colorGrenade = 0xFF606060;
    u32 colorMedium = 0;
    s32 bDontExplode = 0;
    (void)unused7;

    if (creator == FindPlayerPed()) {
        gPlayers[PlayerInFocus].m_nHavocLevel += 5;
        gPlayers[PlayerInFocus].m_fMediaAttention += 7.0f;
    }

    CVectorPad shadowPos = *pos;
    shadowPos.z += 5.0f;
    CShadows_AddPermanentShadow(8.0f, 0.0f, 0.0f, -8.0f, 10.0f, 1, gpShadowHeliTex, &shadowPos, 200, 0, 0, 0, 0, 1.0f);

    s32 slot = 0;
    while (gaExplosion[slot].m_nActiveCounter != 0) {
        slot++;
        if (slot >= 48) {
            break;
        }
    }
    if (slot == 48) {
        return 0;
    }

    CExplosion& explosion = gaExplosion[slot];
    explosion.m_nType = type;
    explosion.m_vecPosition = *pos;
    explosion.m_fRadius = 1.0f;
    explosion.m_fZshift = 0.0f;
    explosion.m_pCreator = creator;
    if (creator != NULL) {
        CEntity_RegisterReference(creator, &explosion.m_pCreator);
    }
    explosion.m_pVictim = victim;
    if (victim != NULL) {
        CEntity_RegisterReference(victim, &explosion.m_pVictim);
    }
    explosion.m_bCreatorOnly = makeSound;
    explosion.m_bIsExpanding = 1;
    explosion.m_nActiveCounter = 1;
    explosion.m_bIsBoat = 0;
    explosion.m_nActivationTime =
        (time != 0) ? (s32)(CTimer::GetTimeInMilliseconds() + time) : 0;

    CVectorPad posGround;
    switch (type) {
    case EXPLOSION_GRENADE: {
        explosion.m_fRadius = 9.0f;
        explosion.m_fPower = 300.0f;
        explosion.m_fExpireTime =
            (f32)(CTimer::GetTimeInMilliseconds() + time + 750);
        explosion.m_fPropagationRate = 0.5f;
        posGround = *pos;
        posGround.z = CWorld_FindGroundZFor3DCoord(posGround.x, posGround.y, posGround.z + 3.0f, NULL);
        CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &posGround, 250);
        const CVectorPad& cameraPos = TheCamera.GetPosition();
        f32 dx = cameraPos.x - explosion.m_vecPosition.x;
        f32 dy = cameraPos.y - explosion.m_vecPosition.y;
        f32 dz = cameraPos.z - explosion.m_vecPosition.z;
        if (dx * dx + dy * dy + dz * dz < 40.0f * 40.0f) {
            s32 colorDelta =
                (s32)((FUN_00443bc8(GetRandomNumber(), 0x40) << 1) >> 32) - 0x40;
            u32 green = ((u32)(colorDelta + 0x60) & 0xFF) << 8;
            u32 blue = ((u32)(colorDelta + 0xFF60) & 0xFF) << 16;
            colorGrenade = 0xFF000060 | green | blue;
            CVectorPad zeroVelocity(0.0f, 0.0f, 0.0f);
            CParticle_AddParticleColor(4.5f, 0x2B, &explosion.m_vecPosition, &zeroVelocity, 0,
                         &colorGrenade, 0, 0, 0);
        }
        break;
    }
    case EXPLOSION_MOLOTOV: {
        explosion.m_fRadius = 6.0f;
        explosion.m_fPower = 0.0f;
        explosion.m_fExpireTime =
            (f32)(CTimer::GetTimeInMilliseconds() + time + 3000);
        explosion.m_fPropagationRate = 0.5f;
        posGround = *pos;
        s32 foundGround = 0;
        f32 groundZ = CWorld_FindGroundZFor3DCoord(posGround.x, posGround.y, posGround.z + 2.0f,
                                   &foundGround);
        if (foundGround != 0) {
            posGround.z = groundZ;
        }
        f32 waterLevel = 0.0f;
        if (GetWaterLevelNoWaves(posGround.x, posGround.y, posGround.z, &waterLevel) != 0 &&
            posGround.z < waterLevel && waterLevel - 6.0f < posGround.z) {
            bDontExplode = 1;
        } else if (foundGround != 0) {
            CFireManager_StartFire(gFireManager, posGround, 0.7f, 1);
        }
        break;
    }
    case EXPLOSION_ROCKET: {
        explosion.m_fRadius = 10.0f;
        explosion.m_fPower = 300.0f;
        explosion.m_fExpireTime =
            (f32)(CTimer::GetTimeInMilliseconds() + time + 750);
        explosion.m_fPropagationRate = 0.5f;
        posGround = *pos;
        CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &posGround, 250);
        const CVectorPad& cameraPos = TheCamera.GetPosition();
        f32 dx = cameraPos.x - explosion.m_vecPosition.x;
        f32 dy = cameraPos.y - explosion.m_vecPosition.y;
        f32 dz = cameraPos.z - explosion.m_vecPosition.z;
        if (dx * dx + dy * dy + dz * dz < 200.0f * 200.0f) {
            CVectorPad zeroVelocity(0.0f, 0.0f, 0.0f);
            CParticle_AddParticleColor(5.5f, 0x2B, &explosion.m_vecPosition, &zeroVelocity, 0,
                         &color, 0, 0, 0);
        }
        break;
    }
    case EXPLOSION_CAR:
    case EXPLOSION_CAR_QUICK:
    case EXPLOSION_BOAT: {
        explosion.m_fRadius = 9.0f;
        explosion.m_fPower = 300.0f;
        explosion.m_fExpireTime =
            (f32)(CTimer::GetTimeInMilliseconds() + time + 4250);
        explosion.m_fPropagationRate = 0.5f;
        explosion.m_fCreatedTime = (f32)CTimer::GetTimeInMilliseconds();
        if (explosion.m_pVictim == NULL) {
            CVectorPad eventPos = *pos;
            CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &eventPos, 1000);
        } else {
            CVehicle* victimVehicle = static_cast<CVehicle*>(explosion.m_pVictim);
            if (explosion.m_pVictim->IsVehicle() &&
                (victimVehicle->m_vehType == 1 || victimVehicle->m_vehType == 2)) {
                explosion.m_bIsBoat = 1;
            }
            CEntity* criminal = (creator != NULL && creator->IsPed()) ? creator : NULL;
            CEventList_RegisterEvent(EVENT_EXPLOSION, EVENT_ENTITY_VEHICLE, explosion.m_pVictim,
                         criminal, 1000);
        }
        if (explosion.m_pVictim != NULL && explosion.m_bIsBoat == 0) {
            for (s32 i = (GetRandomNumber() & 1); i >= 0; i--) {
            }
            CVectorPad componentPos(0.0f, 0.0f, 0.0f);
            CVectorPad tempPos(0.0f, 0.0f, 0.0f);
            CVehicle* vehicle = static_cast<CVehicle*>(explosion.m_pVictim);
            s32 vehicleType = vehicle->m_vehType;
            if (vehicleType != 8) {
                if (vehicleType == 6) {
                    vehicle->GetComponentWorldPosition(3, componentPos);
                } else if (vehicle->IsComponentPresent(CAR_BUMP_REAR) &&
                           vehicle->IsComponentPresent(CAR_WHEEL_LB)) {
                    vehicle->GetComponentWorldPosition(CAR_BUMP_REAR, componentPos);
                    vehicle->GetComponentWorldPosition(CAR_WHEEL_LB, tempPos);
                    componentPos.x = (componentPos.x + tempPos.x) * 0.5f;
                    componentPos.y = (componentPos.y + tempPos.y) * 0.5f;
                    componentPos.z = (componentPos.z + tempPos.z) * 0.5f;
                } else if (vehicle->IsComponentPresent(CAR_BOOT)) {
                    vehicle->GetComponentWorldPosition(CAR_BOOT, componentPos);
                }
            }
            if (componentPos.x != 0.0f) {
                s32 numJets = (GetRandomNumber() & 2) + 2;
                for (s32 i = 0; i < numJets; i++) {
                    f32 jetSize = (f32)(GetRandomNumber() & 7) * 0.5f + 3.5f;
                    FUN_001ebd28(jetSize, 0.3f, componentPos);
                }
            }
        }
        break;
    }
    case EXPLOSION_HELI:
    case EXPLOSION_HELI2: {
        if (type == EXPLOSION_HELI2) {
            explosion.m_fRadius = 12.0f;
            explosion.m_fPower = 500.0f;
        } else {
            explosion.m_fRadius = 6.0f;
            explosion.m_fPower = 300.0f;
        }
        explosion.m_fExpireTime =
            (f32)(CTimer::GetTimeInMilliseconds() + time + 750);
        explosion.m_fPropagationRate = 0.5f;
        explosion.m_fCreatedTime = (f32)CTimer::GetTimeInMilliseconds();
        for (s32 i = 0; i < 10; i++) {
            CVectorPad randomPos;
            CVectorPad zeroVelocity(0.0f, 0.0f, 0.0f);
            randomPos.x =
                pos->x + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            randomPos.y =
                pos->y + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            randomPos.z =
                pos->z + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            CParticle_AddParticleColor(2.5f, 0x2A, &randomPos, &zeroVelocity, 0, &color, 0, 0, 0);

            randomPos.x =
                pos->x + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            randomPos.y =
                pos->y + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            randomPos.z =
                pos->z + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            CParticle_AddParticleColor(5.0f, 0x2B, &randomPos, &zeroVelocity, 0, &color, 0, 0, 0);

            CVectorPad jetVelocity;
            jetVelocity.x = (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            jetVelocity.y = (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            jetVelocity.z = (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.05f;
            randomPos.x = pos->x + jetVelocity.x;
            randomPos.y = pos->y + jetVelocity.y;
            randomPos.z = pos->z + jetVelocity.z;
            FUN_001ebd28(1.4f, 3.0f, randomPos);
        }
        posGround = *pos;
        CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &posGround, 1000);
        break;
    }
    case EXPLOSION_MINE:
    case EXPLOSION_TANK_GRENADE:
        explosion.m_fRadius = 10.0f;
        explosion.m_fPower = 150.0f;
        explosion.m_fExpireTime =
            (f32)(s32)(CTimer::GetTimeInMilliseconds() + time + 750);
        explosion.m_fPropagationRate = 0.5f;
        CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z + 4.0f, NULL);
        posGround = *pos;
        CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &posGround, 250);
        break;
    case EXPLOSION_BARREL:
        explosion.m_fRadius = 7.0f;
        explosion.m_fPower = 150.0f;
        explosion.m_fExpireTime =
            (f32)(CTimer::GetTimeInMilliseconds() + time + 750);
        explosion.m_fPropagationRate = 0.5f;
        for (s32 i = 0; i < 6; i++) {
            CVectorPad randomPos;
            CVectorPad zeroVelocity(0.0f, 0.0f, 0.0f);
            randomPos.x =
                pos->x + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.02f;
            randomPos.y =
                pos->y + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.02f;
            randomPos.z =
                pos->z + (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80) * 0.04f;
            CParticle_AddParticleColor(0.0f, 0x28, &randomPos, &zeroVelocity, 0, &colorMedium, 0,
                         0, 0);
        }
        CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z + 4.0f, NULL);
        posGround = *pos;
        CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &posGround, 250);
        break;
    case EXPLOSION_HELI_BOMB:
        explosion.m_fRadius = 8.0f;
        explosion.m_fPower = 50.0f;
        explosion.m_fExpireTime =
            (f32)(s32)(CTimer::GetTimeInMilliseconds() + time + 750);
        explosion.m_fPropagationRate = 0.5f;
        CWorld_FindGroundZFor3DCoord(pos->x, pos->y, pos->z + 4.0f, NULL);
        posGround = *pos;
        CEventList_RegisterEventAtPos(EVENT_EXPLOSION, &posGround, 250);
        break;
    default:
        DPRINT(D_004B4148);
        break;
    }

    if (scaleFlag != 0) {
        explosion.m_fRadius += explosion.m_fRadius;
        explosion.m_fPower += explosion.m_fPower;
    }

    if (bDontExplode != 0) {
        explosion.m_nActiveCounter = 0;
        return 0;
    }

    if (explosion.m_fPower != 0.0f && explosion.m_nActivationTime == 0) {
        s32 soundType = 0x2C;
        if (type == EXPLOSION_MOLOTOV) {
            soundType = 0x11;
        } else if (type == EXPLOSION_GRENADE) {
            soundType = 0xC;
        } else if (type == EXPLOSION_ROCKET) {
            soundType = 0x20;
        } else if (type == EXPLOSION_MINE) {
            soundType = 0xF;
        }
        s32 bProcessRemote =
            (type == EXPLOSION_ROCKET || type == EXPLOSION_CAR_QUICK ||
             type == EXPLOSION_MINE || type == EXPLOSION_BARREL ||
             type == EXPLOSION_TANK_GRENADE || type == EXPLOSION_HELI_BOMB)
                ? 1
                : 0;
        CWorld_TriggerExplosion(explosion.m_fRadius, explosion.m_fPower, pos, creator,
                     bProcessRemote, scaleFlag, soundType);
    }

    if (type == EXPLOSION_MOLOTOV) {
        CamShake(0.2f, pos->x, pos->y, pos->z, &TheCamera);
    } else {
        CamShake(0.6f, pos->x, pos->y, pos->z, &TheCamera);
        u8* pad = GetPad(0);
        FUN_002839d0(pos->x, pos->y, pos->z, pad, 300, 0x80);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/explosion", FUN_002e1140);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CExplosion::Update() {
    u32 color = 0;
    for (s32 i = 0; i < 48; i++) {
        CExplosion& explosion = gaExplosion[i];
        if (explosion.m_nActiveCounter == 0) {
            continue;
        }

        if (explosion.m_nActivationTime != 0) {
            if ((u32)explosion.m_nActivationTime < CTimer::GetTimeInMilliseconds()) {
                explosion.m_nActivationTime = 0;
                if (explosion.m_fPower != 0.0f) {
                    s32 bProcessRemote =
                        (explosion.m_nType == EXPLOSION_ROCKET ||
                         explosion.m_nType == EXPLOSION_CAR_QUICK ||
                         explosion.m_nType == EXPLOSION_MINE ||
                         explosion.m_nType == EXPLOSION_BARREL ||
                         explosion.m_nType == EXPLOSION_TANK_GRENADE ||
                         explosion.m_nType == EXPLOSION_HELI_BOMB) ? 1 : 0;
                    CWorld_TriggerExplosion(explosion.m_fRadius, explosion.m_fPower,
                                 &explosion.m_vecPosition, explosion.m_pCreator,
                                 bProcessRemote, 0, 0x2C);
                }
            }
        } else {
            explosion.m_fRadius += explosion.m_fPropagationRate * CTimer::GetTimeStep();
            CVectorPad pos = explosion.m_vecPosition;
            s32 nTimeRemaining =
                (s32)(explosion.m_fExpireTime - (f32)CTimer::GetTimeInMilliseconds());

            switch (explosion.m_nType) {
            case EXPLOSION_GRENADE:
            case EXPLOSION_ROCKET:
            case EXPLOSION_HELI:
            case EXPLOSION_HELI2:
            case EXPLOSION_MINE:
            case EXPLOSION_BARREL:
                if ((CTimer::GetFrameCounter() & 1) == 0) {
                    FUN_0027dd80(reinterpret_cast<u32>(&explosion), 0x80, 0x80,
                                 100, 0xFF, pos, 8.0f, 120.0f,
                                 gpCoronaTexture[0], 1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                } else {
                    CVectorPad dir(0.0f, 0.0f, 0.0f);
                    CPointLights_AddLight(20.0f, 1.0f, 1.0f, 0.5f, 0, &pos, &dir, 0, 1);
                    FUN_0027dd80(reinterpret_cast<u32>(&explosion), 0xFF, 0xFF,
                                 200, 0xFF, pos, 8.0f, 120.0f,
                                 gpCoronaTexture[0], 1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                }
                FUN_0027dd80(reinterpret_cast<u32>(&explosion) + 1, 0x1E, 0x1E,
                             0x19, 0xFF, pos, explosion.m_fRadius, 120.0f,
                             gpCoronaTexture[7], 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL);
                break;
            case EXPLOSION_MOLOTOV: {
                CWorld_SetPedsOnFire(pos.x, pos.y, pos.z, 6.0f, explosion.m_pCreator);
                CWorld_SetCarsOnFire(pos.x, pos.y, pos.z, 6.0f, explosion.m_pCreator);
                CWorld_SetObjectsOnFire(pos.x, pos.y, pos.z, 6.0f, explosion.m_pCreator);
                u32 fireColor = 0x1E00FFFF;
                if (explosion.m_nActiveCounter < 10) {
                    if (explosion.m_nActiveCounter == 1) {
                        CVectorPad point1 = explosion.m_vecPosition;
                        point1.z += 2.0f;
                        CColPoint colPoint;
                        CEntity* pEnt = NULL;
                        if (CWorld_ProcessVerticalLine(-1000.0f, &point1, &colPoint, &pEnt,
                                         1, 0, 0, 0, 1) != 0) {
                            explosion.m_fZshift = colPoint.m_vecPosition.z;
                        } else {
                            explosion.m_fZshift = explosion.m_vecPosition.z;
                        }
                    }
                    f32 fBurstRadius = (f32)explosion.m_nActiveCounter * 0.55f;
                    s32 nCount = (s32)fBurstRadius * 30;
                    for (s32 j = 0; j < nCount; j++) {
                        u8 nRandom = (u8)GetRandomNumber();
                        f32 angle = (f32)nRandom * (6.28f / 256.0f);
                        CVectorPad p = explosion.m_vecPosition;
                        p.x += fBurstRadius * GameSin(angle);
                        p.y += fBurstRadius * GameCos(angle);
                        p.z = explosion.m_fZshift;
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        s32 nRot =
                            (s32)((FUN_00443bc8(GetRandomNumber(), 6) << 1) >> 32) - 3;
                        s32 nAngle =
                            (s32)((FUN_00443bc8(GetRandomNumber(), 360) << 1) >> 32) - 180;
                        CParticle_AddParticleColor(0.4f, 0xD, &p, &zeroVel, 0, &fireColor,
                                     nRot, nAngle, 0);
                    }
                    CVectorPad shadowPos = explosion.m_vecPosition;
                    shadowPos.z = explosion.m_fZshift + 0.01f;
                    CShadows_StoreStaticShadow(7.0f, 0.0f, 0.0f, -7.0f, 10.0f, 1.0f, 40.0f,
                                 0.0f, reinterpret_cast<u32>(&explosion), 2,
                                 gpShadowExplosionTex, &shadowPos, 100, 0x3C, 0x3C, 0xFF,
                                 0, 0.0f, 0.0f);
                } else {
                    CVectorPad p = explosion.m_vecPosition;
                    p.z = explosion.m_fZshift + 0.01f;
                    GetRandomNumber();
                    GetRandomNumber();
                    for (s32 j = 0; j < 4; j++) {
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        CParticle_AddParticle(0.0f, 0x39, &p, &zeroVel, 0, 0, 0, 0, 0);
                    }
                }
                if (explosion.m_nActiveCounter == 7) {
                    CVectorPad p = explosion.m_vecPosition;
                    p.z = explosion.m_fZshift + 1.7f;
                    for (s32 j = 0; j < 10; j++) {
                        f32 vx = -0.03f + 0.06f * RandFloat01();
                        f32 vy = -0.03f + 0.06f * RandFloat01();
                        f32 vz = 0.03f - Sqrtf(vx * vx + vy * vy);
                        CVectorPad vel(vx, vy, vz);
                        CParticle_AddParticleColor(1.8f, 0xD, &p, &vel, 0, &fireColor, 0, 0, 0);
                    }
                    CWorld_TriggerExplosion(6.0f, 2.0f, &p, explosion.m_pCreator, 1, 0, 0x11);
                }
                if ((u8)(explosion.m_nActiveCounter - 7) < 26) {
                    CVectorPad shadowPos = explosion.m_vecPosition;
                    shadowPos.z = explosion.m_fZshift + 0.01f;
                    f32 fShadowRadius =
                        RandFloat01() * 0.6f - 0.3f +
                        (f32)explosion.m_nActiveCounter * 0.08f;
                    u8 nAlpha = (u8)(explosion.m_nActiveCounter * -8);
                    CShadows_StoreStaticShadow(fShadowRadius + 1.8f, 0.0f, 0.0f,
                                 -1.8f - fShadowRadius, 10.0f, 1.0f, 40.0f,
                                 0.0f, reinterpret_cast<u32>(&explosion) + 1, 2,
                                 gpShadowExplosionTex, &shadowPos, 0xFF, nAlpha, nAlpha,
                                 0, 0, 0.0f, 0.0f);
                }
                break;
            }
            case EXPLOSION_CAR:
            case EXPLOSION_CAR_QUICK:
            case EXPLOSION_BOAT:
                if (nTimeRemaining >= 3500) {
                    if (explosion.m_pVictim != NULL) {
                        if ((GetRandomNumber() & 0xF) == 0 && explosion.m_bIsBoat == 0) {
                            CVehicle* pVehicle =
                                static_cast<CVehicle*>(explosion.m_pVictim);
                            s32 nComponent =
                                (pVehicle->m_vehType == 6 || pVehicle->m_vehType == 8)
                                    ? 3 : 0x11;
                            if (pVehicle->IsComponentPresent(nComponent)) {
                                CVectorPad componentPos;
                                pVehicle->GetComponentWorldPosition(nComponent, componentPos);
                                FUN_001ebd28(0.5f, 0.0f, componentPos);
                            }
                        }
                        if (explosion.m_fCreatedTime <
                            (f32)CTimer::GetTimeInMilliseconds()) {
                            explosion.m_fCreatedTime =
                                (f32)(s32)(CTimer::GetTimeInMilliseconds() + 125 +
                                           (GetRandomNumber() & 0x7F));
                            CVectorPad victimPos = explosion.m_pVictim->m_matrix.pos;
                            s32 nCount = (GetRandomNumber() & 1) + 1;
                            for (s32 j = 0; j < nCount; j++) {
                                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                                CParticle_AddParticleColor(3.5f, 0x28, &victimPos, &zeroVel,
                                             0, &color, 0, 0, 0);
                            }
                        }
                    }
                    if ((CTimer::GetFrameCounter() & 1) == 0) {
                        FUN_0027dd80(reinterpret_cast<u32>(&explosion), 0x80, 0,
                                     0, 0xFF, pos, 8.0f, 80.0f, gpCoronaTexture[0],
                                     1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                    } else {
                        CVectorPad dir(0.0f, 0.0f, 0.0f);
                        CPointLights_AddLight(15.0f, 1.0f, 0.0f, 0.0f, 0, &pos, &dir, 0, 1);
                        FUN_0027dd80(reinterpret_cast<u32>(&explosion), 200, 100,
                                     0, 0xFF, pos, 6.0f, 80.0f, gpCoronaTexture[0],
                                     1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                    }
                    FUN_0027dd80(reinterpret_cast<u32>(&explosion) + 1, 0x1E, 0xF,
                                 0, 0xFF, pos, explosion.m_fRadius, 80.0f,
                                 gpCoronaTexture[7], 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL);
                } else if (explosion.m_nActiveCounter & 1) {
                    if (explosion.m_pVictim != NULL) {
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        CParticle_AddParticleColor(RandFloat01() * 0.3f + 0.5f, 0x38,
                                     &explosion.m_pVictim->m_matrix.pos,
                                     &zeroVel, 0, &color, 0, 0, 0);
                    }
                    CVectorPad smokePos = pos;
                    smokePos.z += 1.0f;
                    CVectorPad smokeVel(0.0f, 0.0f, 0.11f);
                    CParticle_AddParticleColor(RandFloat01() * 1.5f + 0.5f, 0x38,
                                 &smokePos, &smokeVel, 0, &color, 0, 0, 0);
                }
                break;
            case EXPLOSION_TANK_GRENADE:
            case EXPLOSION_HELI_BOMB:
                if (explosion.m_nActiveCounter < 5) {
                    u8 nIteration = explosion.m_nActiveCounter;
                    s32 nCount = (s32)((f32)nIteration * 0.65f) * 10;
                    for (s32 j = 0; j < nCount; j++) {
                        CVectorPad p;
                        p.x = (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80);
                        p.y = (f32)((s32)(GetRandomNumber() & 0xFF) - 0x80);
                        p.z = (f32)((GetRandomNumber() & 0x7F) + 1);
                        f32 magSq = p.x * p.x + p.y * p.y + p.z * p.z;
                        if (magSq <= 0.0f) {
                            p.x = 1.0f;
                        } else {
                            f32 inv = 1.0f / Sqrtf(magSq);
                            p.x *= inv;
                            p.y *= inv;
                            p.z *= inv;
                        }
                        f32 fScale = (f32)nIteration * 0.65f *
                                     (f32)(explosion.m_nActiveCounter + 1) * 0.2f;
                        p.x = p.x * fScale + explosion.m_vecPosition.x;
                        p.y = p.y * fScale + explosion.m_vecPosition.y;
                        p.z = p.z * fScale + explosion.m_vecPosition.z + 0.5f;
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        s32 nRot =
                            (s32)((FUN_00443bc8(GetRandomNumber(), 6) << 1) >> 32) - 3;
                        s32 nAngle =
                            (s32)((FUN_00443bc8(GetRandomNumber(), 360) << 1) >> 32) - 180;
                        CParticle_AddParticleColor(0.0f, 0x29, &p, &zeroVel, 0, &color,
                                     nRot, nAngle, 0);
                    }
                }
                break;
            default:
                break;
            }

            if (nTimeRemaining > 0) {
                explosion.m_nActiveCounter++;
            } else {
                explosion.m_nActiveCounter = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/explosion", FUN_002e23a0);
#endif

#ifdef NON_MATCHING
s32 CExplosion_TestForExplosionInArea(f32 minX, f32 maxX, f32 minY, f32 maxY, f32 minZ, f32 maxZ, s32 type) __asm__("FUN_002e3398");
void CExplosion_RemoveExplosionsInRadius(f32 radius, const CVectorPad* pos) __asm__("FUN_002e3448");
void CExplosion_Initialise(s32 initialize, s32 priority) __asm__("FUN_002e34c8");

s32 CExplosion_TestForExplosionInArea(f32 minX, f32 maxX, f32 minY, f32 maxY, f32 minZ, f32 maxZ, s32 type) {
    for (s32 i = 0; i < 48; i++) {
        const CExplosion& e = gaExplosion[i];
        if (e.m_nActiveCounter != 0 && e.m_nType == type &&
            e.m_vecPosition.x >= minX && e.m_vecPosition.x <= maxX &&
            e.m_vecPosition.y >= minY && e.m_vecPosition.y <= maxY &&
            e.m_vecPosition.z >= minZ && e.m_vecPosition.z <= maxZ) {
            return 1;
        }
    }
    return 0;
}

void CExplosion_RemoveExplosionsInRadius(f32 radius, const CVectorPad* pos) {
    for (s32 i = 0; i < 48; i++) {
        CExplosion& e = gaExplosion[i];
        if (e.m_nActiveCounter != 0) {
            f32 dx = pos->x - e.m_vecPosition.x;
            f32 dy = pos->y - e.m_vecPosition.y;
            f32 dz = pos->z - e.m_vecPosition.z;
            if (dx * dx + dy * dy + dz * dz < radius * radius) {
                e.m_nActiveCounter = 0;
            }
        }
    }
}

void CExplosion_Initialise(s32 initialize, s32 priority) {
    if (priority == 0xFFFF && initialize != 0) {
        for (s32 i = 48; i-- != 0;) {
        }
        gScriptCommandNames.name = D_004B41E0;
        D_0051F410 = 0x32;
    }
}
#else
s32 FUN_002e3398(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, s32 type) {
    CExplosion* e = &gaExplosion[0];
    do {
        if (e->m_nActiveCounter != 0 &&
            e->m_nType == type &&
            e->m_vecPosition.x >= x1 && e->m_vecPosition.x <= x2 &&
            e->m_vecPosition.y >= y1 && e->m_vecPosition.y <= y2 &&
            e->m_vecPosition.z >= z1 && e->m_vecPosition.z <= z2) {
            return 1;
        }
        e++;
    } while ((s32)e < (s32)&gaExplosion[48]);
    return 0;
}

void FUN_002e3448(f32 radius, const CVectorPad* pos) {
    CExplosion* e = &gaExplosion[0];
    do {
        if (e->m_nActiveCounter != 0) {
            f32 dx = pos->x - e->m_vecPosition.x;
            f32 dy = pos->y - e->m_vecPosition.y;
            f32 dz = pos->z - e->m_vecPosition.z;
            if (dx * dx + dy * dy + dz * dz < radius * radius) {
                e->m_nActiveCounter = 0;
            }
        }
        e++;
    } while ((s32)e < (s32)&gaExplosion[48]);
}

void FUN_002e34c8(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 48; i-- != 0;) {
        }
        const char* name = D_004B41E0;
        gScriptCommandNames.name = name;
        D_0051F410 = 0x32;
    }
}

#endif



#ifdef NON_MATCHING
void InitialiseExplosionsDefaultPriority(void) __asm__("FUN_002e3528");
void InitialiseExplosionsDefaultPriority(void) {
    FUN_002e34c8(1, 0xFFFF);
}
#else
void FUN_002e3528(void) {
    FUN_002e34c8(1, 0xFFFF);
}
#endif

__asm__(".balign 8\n");
__asm__(
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl func_002E3548\n"
    ".type func_002E3548, @function\n"
    "func_002E3548:\n"
    ".ent func_002E3548\n"
    ".word 0x0080102D\n"
    ".word 0x00000000\n"
    ".word 0x27BD0020\n"
    ".word 0x00000000\n"
    ".word 0x27BD0020\n"
    ".word 0x00000000\n"
    ".word 0x27BD0020\n"
    ".size func_002E3548, . - func_002E3548\n"
    ".end func_002E3548\n"
    ".word 0x00000000\n"
    ".set pop\n"
);
