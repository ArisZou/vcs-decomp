#include "common.h"
#include "CExplosion.h"
#include "CEntity.h"
#include "CPlayerInfo.h"
#include "CCamera.h"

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
extern CUnk72A590 D_0072A590;
extern const char D_004B41E0[];
extern const char D_004B4148[];

extern u32 D_004CD104;
extern f32 D_004CD110;
extern u32 D_004CD124;
extern u8 D_004CD128;
extern CPlayerInfo D_004E4910[];
extern void* D_00487758[];
extern void* D_00489170;
extern void* D_0048917C;
extern u8 D_0051D7D0[];

extern "C" {
CEntity* FUN_0024a430(void);
void FUN_003898e8(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist,
                  u8 type, void* texture, CVectorPad* pos, s16 intensity,
                  u8 red, u8 green, u8 blue, u32 lifeTime, f32 scale);
s32 FUN_003899b0(f32 frontX, f32 frontY, f32 sideX, f32 sideY, f32 zDist,
                 f32 scale, f32 drawDist, f32 unk8, u32 id, u8 type,
                 void* texture, CVectorPad* pos, s16 intensity, u8 r, u8 g,
                 u8 b, s32 temp, f32 upDist, f32 unk19);
void FUN_0036d480(CEntity* target, CEntity** ref);
f32 FUN_001967f8(f32 x, f32 y, f32 z, s32* found);
void FUN_002794d8(s32 type, CVectorPad* pos, s32 time);
void FUN_002792c0(s32 type, s32 entityType, CEntity* entity, CEntity* criminal, s32 time);
s32 FUN_0026f108(f32 x, f32 y, f32 z, f32* outWaterLevel);
void FUN_002bd6f0(void* fireMgr, const CVectorPad& pos, f32 size, u8 propagation);
void FUN_001e9040(f32 size, s32 type, CVectorPad* pos, CVectorPad* vel, s32 a, s32 b, s32 c, s32 d, s32 e);
void FUN_001e9078(f32 size, s32 type, CVectorPad* pos, CVectorPad* vel, s32 a, u32* col, s32 rot, s32 ang, s32 b);
void FUN_001ebd28(f32 fPower, f32 fSize, const CVectorPad& vecPos);
void FUN_00192760(f32 radius, f32 power, const CVectorPad* pos, CEntity* creator, s32 bProcessRemote, s32 unk, s32 soundType);
void FUN_00376a28(f32 force, f32 x, f32 y, f32 z, CCamera* cam);
u8* FUN_002852a8(s32 idx);
void FUN_002839d0(f32 x, f32 y, f32 z, u8* pad, s16 duration, u8 strength);
void FUN_0027dd80(u32 id, u8 red, u8 green, u8 blue, u8 alpha,
                  const CVectorPad& coors, f32 size, f32 drawDist, void* tex,
                  u8 flareType, u8 reflection, u8 LOScheck, u8 drawStreak, f32 someAngle,
                  s32 useNearDist, f32 nearDist, void* pAttachedTo);
void FUN_0040e1d0(f32 radius, f32 r, f32 g, f32 b, u8 fogType, CVectorPad* pos, CVectorPad* dir, u8 a, u32 b2);
void FUN_00196b38(f32 x, f32 y, f32 z, f32 radius, CEntity* reason);
void FUN_00196ec8(f32 x, f32 y, f32 z, f32 radius, CEntity* reason);
void FUN_00197068(f32 x, f32 y, f32 z, f32 radius, CEntity* reason);
s32 FUN_001921a0(f32 z, const CVectorPad& pos, void* outColPoint, void* outEntity,
                 s32 a, s32 b, s32 c, s32 d, s32 e);
u32 FUN_00408058(void);
f32 FUN_004080b8(void);
u64 FUN_00443bc8(u32 a, s32 b);
f32 FUN_0044a0e0(f32 x);
f32 FUN_0044a2d0(f32 x);
void FUN_00473dc8(const char* msg);

s32 FUN_002e1140(CEntity* victim, CEntity* creator, s32 type, const CVectorPad* pos, s32 time, u8 makeSound, u32 unk7, s32 unk8);
void FUN_002e23a0(void);
s32 FUN_002e3398(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, s32 type);
void FUN_002e3448(f32 radius, const CVectorPad* pos);
void FUN_002e34c8(s32 initialize_p, s32 priority);
void FUN_002e3528(void);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 FUN_002e1140(CEntity* victim, CEntity* creator, s32 type, const CVectorPad* pos, s32 time, u8 makeSound, u32 unk7, s32 unk8) {
    u32 color = 0xFFA0A0A0;
    u32 colorGrenade = 0xFF606060;
    u32 colorMedium = 0;
    s32 bDontExplode = 0;
    (void)unk7;

    if (creator == FUN_0024a430()) {
        D_004E4910[D_004CD128].m_nHavocLevel += 5;
        D_004E4910[D_004CD128].m_fMediaAttention += 7.0f;
    }

    CVectorPad shadowPos = *pos;
    shadowPos.z += 5.0f;
    FUN_003898e8(8.0f, 0.0f, 0.0f, -8.0f, 10.0f, 1, D_00489170, &shadowPos, 200, 0, 0, 0, 0, 1.0f);

    s32 n = 0;
    while (D_0051E510[n].m_nActiveCounter != 0) {
        n++;
        if (n >= 48) {
            break;
        }
    }
    if (n == 48) {
        return 0;
    }

    CExplosion& e = D_0051E510[n];
    e.m_nType = type;
    e.m_vecPosition = *pos;
    e.m_fRadius = 1.0f;
    e.m_fZshift = 0.0f;
    e.m_pCreator = creator;
    if (creator != NULL) {
        FUN_0036d480(creator, &e.m_pCreator);
    }
    e.m_pVictim = victim;
    if (victim != NULL) {
        FUN_0036d480(victim, &e.m_pVictim);
    }
    e.m_bCreatorOnly = makeSound;
    e.m_bIsExpanding = 1;
    e.m_nActiveCounter = 1;
    e.m_bIsBoat = 0;
    e.m_nActivationTime = (time != 0) ? (s32)(D_004CD104 + time) : 0;

    CVectorPad posGround;
    switch (type) {
    case 0: {
        e.m_fRadius = 9.0f;
        e.m_fPower = 300.0f;
        e.m_fExpireTime = (f32)(D_004CD104 + time + 750);
        e.m_fPropagationRate = 0.5f;
        posGround = *pos;
        posGround.z = FUN_001967f8(posGround.x, posGround.y, posGround.z + 3.0f, NULL);
        FUN_002794d8(0xD, &posGround, 250);
        CVectorPad* camPos = (CVectorPad*)&D_006F44D0.m_matrix.pos;
        f32 dx = camPos->x - e.m_vecPosition.x;
        f32 dy = camPos->y - e.m_vecPosition.y;
        f32 dz = camPos->z - e.m_vecPosition.z;
        if (dx * dx + dy * dy + dz * dz < 40.0f * 40.0f) {
            s32 tmp = (s32)((FUN_00443bc8(FUN_00408058(), 0x40) << 1) >> 32) - 0x40;
            u32 g = ((u32)(tmp + 0x60) & 0xFF) << 8;
            u32 r = ((u32)(tmp + 0xFF60) & 0xFF) << 16;
            colorGrenade = 0xFF000060 | g | r;
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            FUN_001e9078(4.5f, 0x2B, &e.m_vecPosition, &zeroVel, 0, &colorGrenade, 0, 0, 0);
        }
        break;
    }
    case 1: {
        e.m_fRadius = 6.0f;
        e.m_fPower = 0.0f;
        e.m_fExpireTime = (f32)(D_004CD104 + time + 3000);
        e.m_fPropagationRate = 0.5f;
        posGround = *pos;
        s32 found = 0;
        f32 gz = FUN_001967f8(posGround.x, posGround.y, posGround.z + 2.0f, &found);
        if (found != 0) {
            posGround.z = gz;
        }
        f32 waterLevel = 0.0f;
        if (FUN_0026f108(posGround.x, posGround.y, posGround.z, &waterLevel) != 0 &&
            posGround.z < waterLevel && waterLevel - 6.0f < posGround.z) {
            bDontExplode = 1;
        } else if (found != 0) {
            FUN_002bd6f0(D_0051D7D0, posGround, 0.7f, 1);
        }
        break;
    }
    case 2: {
        e.m_fRadius = 10.0f;
        e.m_fPower = 300.0f;
        e.m_fExpireTime = (f32)(D_004CD104 + time + 750);
        e.m_fPropagationRate = 0.5f;
        posGround = *pos;
        FUN_002794d8(0xD, &posGround, 250);
        CVectorPad* camPos = (CVectorPad*)&D_006F44D0.m_matrix.pos;
        f32 dx = camPos->x - e.m_vecPosition.x;
        f32 dy = camPos->y - e.m_vecPosition.y;
        f32 dz = camPos->z - e.m_vecPosition.z;
        if (dx * dx + dy * dy + dz * dz < 200.0f * 200.0f) {
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            FUN_001e9078(5.5f, 0x2B, &e.m_vecPosition, &zeroVel, 0, &color, 0, 0, 0);
        }
        break;
    }
    case 3:
    case 4:
    case 5: {
        e.m_fRadius = 9.0f;
        e.m_fPower = 300.0f;
        e.m_fExpireTime = (f32)(D_004CD104 + time + 4250);
        e.m_fPropagationRate = 0.5f;
        e.m_fCreatedTime = (f32)D_004CD104;
        if (e.m_pVictim == NULL) {
            CVectorPad evPos = *pos;
            FUN_002794d8(0xD, &evPos, 1000);
        } else {
            if (e.m_pVictim->IsVehicle()) {
                s32 vehType = *(s32*)((u8*)e.m_pVictim + 0x354);
                if (vehType == 1 || vehType == 2) {
                    e.m_bIsBoat = 1;
                }
            }
            CEntity* crim = (creator != NULL && creator->IsPed()) ? creator : NULL;
            FUN_002792c0(0xD, 2, e.m_pVictim, crim, 1000);
        }
        if (e.m_pVictim != NULL && e.m_bIsBoat == 0) {
            for (s32 i = (FUN_00408058() & 1); i >= 0; i--) {
            }
            CVectorPad compPos(0.0f, 0.0f, 0.0f);
            CVectorPad tmpPos(0.0f, 0.0f, 0.0f);
            CEntity* v = e.m_pVictim;
            s32 vehType = *(s32*)((u8*)v + 0x354);
            void** vtbl = (void**)v->m_vtable;
            typedef void (*GetCompPosFn)(CEntity*, s32, CVectorPad*);
            typedef s32 (*IsCompPresFn)(CEntity*, s32);
            GetCompPosFn getCompPos = (GetCompPosFn)vtbl[0x80 / 4];
            IsCompPresFn isCompPres = (IsCompPresFn)vtbl[0x84 / 4];
            if (vehType != 8) {
                if (vehType == 6) {
                    getCompPos(v, 3, &compPos);
                } else if (isCompPres(v, 0xD) && isCompPres(v, 7)) {
                    getCompPos(v, 0xD, &compPos);
                    getCompPos(v, 7, &tmpPos);
                    compPos.x = (compPos.x + tmpPos.x) * 0.5f;
                    compPos.y = (compPos.y + tmpPos.y) * 0.5f;
                    compPos.z = (compPos.z + tmpPos.z) * 0.5f;
                } else if (isCompPres(v, 0x13)) {
                    getCompPos(v, 0x13, &compPos);
                }
            }
            if (compPos.x != 0.0f) {
                s32 rn = (FUN_00408058() & 2) + 2;
                for (s32 i = 0; i < rn; i++) {
                    f32 sz = (f32)(FUN_00408058() & 7) * 0.5f + 3.5f;
                    FUN_001ebd28(sz, 0.3f, compPos);
                }
            }
        }
        break;
    }
    case 6:
    case 7: {
        if (type == 7) {
            e.m_fRadius = 12.0f;
            e.m_fPower = 500.0f;
        } else {
            e.m_fRadius = 6.0f;
            e.m_fPower = 300.0f;
        }
        e.m_fExpireTime = (f32)(D_004CD104 + time + 750);
        e.m_fPropagationRate = 0.5f;
        e.m_fCreatedTime = (f32)D_004CD104;
        for (s32 i = 0; i < 10; i++) {
            CVectorPad randpos;
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            randpos.x = pos->x + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            randpos.y = pos->y + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            randpos.z = pos->z + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            FUN_001e9078(2.5f, 0x2A, &randpos, &zeroVel, 0, &color, 0, 0, 0);

            randpos.x = pos->x + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            randpos.y = pos->y + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            randpos.z = pos->z + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            FUN_001e9078(5.0f, 0x2B, &randpos, &zeroVel, 0, &color, 0, 0, 0);

            CVectorPad jetVel;
            jetVel.x = (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            jetVel.y = (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            jetVel.z = (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.05f;
            randpos.x = pos->x + jetVel.x;
            randpos.y = pos->y + jetVel.y;
            randpos.z = pos->z + jetVel.z;
            FUN_001ebd28(1.4f, 3.0f, randpos);
        }
        posGround = *pos;
        FUN_002794d8(0xD, &posGround, 1000);
        break;
    }
    case 8:
    case 10:
        e.m_fRadius = 10.0f;
        e.m_fPower = 150.0f;
        e.m_fExpireTime = (f32)(s32)(D_004CD104 + time + 750);
        e.m_fPropagationRate = 0.5f;
        FUN_001967f8(pos->x, pos->y, pos->z + 4.0f, NULL);
        posGround = *pos;
        FUN_002794d8(0xD, &posGround, 250);
        break;
    case 9:
        e.m_fRadius = 7.0f;
        e.m_fPower = 150.0f;
        e.m_fExpireTime = (f32)(D_004CD104 + time + 750);
        e.m_fPropagationRate = 0.5f;
        for (s32 i = 0; i < 6; i++) {
            CVectorPad randpos;
            CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
            randpos.x = pos->x + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.02f;
            randpos.y = pos->y + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.02f;
            randpos.z = pos->z + (f32)((s32)(FUN_00408058() & 0xFF) - 0x80) * 0.04f;
            FUN_001e9078(0.0f, 0x28, &randpos, &zeroVel, 0, &colorMedium, 0, 0, 0);
        }
        FUN_001967f8(pos->x, pos->y, pos->z + 4.0f, NULL);
        posGround = *pos;
        FUN_002794d8(0xD, &posGround, 250);
        break;
    case 11:
        e.m_fRadius = 8.0f;
        e.m_fPower = 50.0f;
        e.m_fExpireTime = (f32)(s32)(D_004CD104 + time + 750);
        e.m_fPropagationRate = 0.5f;
        FUN_001967f8(pos->x, pos->y, pos->z + 4.0f, NULL);
        posGround = *pos;
        FUN_002794d8(0xD, &posGround, 250);
        break;
    default:
        FUN_00473dc8(D_004B4148);
        break;
    }

    if (unk8 != 0) {
        e.m_fRadius += e.m_fRadius;
        e.m_fPower += e.m_fPower;
    }

    if (bDontExplode != 0) {
        e.m_nActiveCounter = 0;
        return 0;
    }

    if (e.m_fPower != 0.0f && e.m_nActivationTime == 0) {
        s32 soundType = 0x2C;
        if (type == 1) {
            soundType = 0x11;
        } else if (type == 0) {
            soundType = 0xC;
        } else if (type == 2) {
            soundType = 0x20;
        } else if (type == 8) {
            soundType = 0xF;
        }
        s32 bProcessRemote = (type == 2 || type == 4 || type == 8 || type == 9 || type == 10 || type == 11) ? 1 : 0;
        FUN_00192760(e.m_fRadius, e.m_fPower, pos, creator, bProcessRemote, unk8, soundType);
    }

    if (type == 1) {
        FUN_00376a28(0.2f, pos->x, pos->y, pos->z, &D_006F44D0);
    } else {
        FUN_00376a28(0.6f, pos->x, pos->y, pos->z, &D_006F44D0);
        u8* pad = FUN_002852a8(0);
        FUN_002839d0(pos->x, pos->y, pos->z, pad, 300, 0x80);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/explosion", FUN_002e1140);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void FUN_002e23a0(void) {
    u32 color = 0;
    for (s32 i = 0; i < 48; i++) {
        CExplosion& e = D_0051E510[i];
        if (e.m_nActiveCounter == 0) {
            continue;
        }

        if (e.m_nActivationTime != 0) {
            if ((u32)e.m_nActivationTime < D_004CD104) {
                e.m_nActivationTime = 0;
                if (e.m_fPower != 0.0f) {
                    s32 bProcessRemote = (e.m_nType == 2 || e.m_nType == 4 || e.m_nType == 8 || e.m_nType == 9 || e.m_nType == 10 || e.m_nType == 11) ? 1 : 0;
                    FUN_00192760(e.m_fRadius, e.m_fPower, &e.m_vecPosition, e.m_pCreator, bProcessRemote, 0, 0x2C);
                }
            }
        } else {
            e.m_fRadius += e.m_fPropagationRate * D_004CD110;
            CVectorPad pos = e.m_vecPosition;
            s32 someTime = (s32)(e.m_fExpireTime - (f32)D_004CD104);

            switch (e.m_nType) {
            case 0:
            case 2:
            case 6:
            case 7:
            case 8:
            case 9:
                if ((D_004CD124 & 1) == 0) {
                    FUN_0027dd80((u32)&e, 0x80, 0x80, 100, 0xFF, pos, 8.0f, 120.0f, D_00487758[0], 1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                } else {
                    CVectorPad dir(0.0f, 0.0f, 0.0f);
                    FUN_0040e1d0(20.0f, 1.0f, 1.0f, 0.5f, 0, &pos, &dir, 0, 1);
                    FUN_0027dd80((u32)&e, 0xFF, 0xFF, 200, 0xFF, pos, 8.0f, 120.0f, D_00487758[0], 1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                }
                FUN_0027dd80((u32)&e + 1, 0x1E, 0x1E, 0x19, 0xFF, pos, e.m_fRadius, 120.0f, D_00487758[7], 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL);
                break;
            case 1: {
                FUN_00196b38(pos.x, pos.y, pos.z, 6.0f, e.m_pCreator);
                FUN_00196ec8(pos.x, pos.y, pos.z, 6.0f, e.m_pCreator);
                FUN_00197068(pos.x, pos.y, pos.z, 6.0f, e.m_pCreator);
                u32 fireCol = 0x1E00FFFF;
                if (e.m_nActiveCounter < 10) {
                    if (e.m_nActiveCounter == 1) {
                        CVectorPad point1 = e.m_vecPosition;
                        point1.z += 2.0f;
                        u8 colPoint[0x40];
                        CEntity* pEnt = NULL;
                        if (FUN_001921a0(-1000.0f, point1, colPoint, &pEnt, 1, 0, 0, 0, 1) != 0) {
                            e.m_fZshift = *(f32*)(colPoint + 0x08);
                        } else {
                            e.m_fZshift = e.m_vecPosition.z;
                        }
                    }
                    f32 ff = (f32)e.m_nActiveCounter * 0.55f;
                    s32 count = (s32)ff * 30;
                    for (s32 j = 0; j < count; j++) {
                        u8 rnd = (u8)FUN_00408058();
                        f32 angle = (f32)rnd * (6.28f / 256.0f);
                        CVectorPad p = e.m_vecPosition;
                        p.x += ff * FUN_0044a2d0(angle);
                        p.y += ff * FUN_0044a0e0(angle);
                        p.z = e.m_fZshift;
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        s32 rot = (s32)((FUN_00443bc8(FUN_00408058(), 6) << 1) >> 32) - 3;
                        s32 ang = (s32)((FUN_00443bc8(FUN_00408058(), 360) << 1) >> 32) - 180;
                        FUN_001e9078(0.4f, 0xD, &p, &zeroVel, 0, &fireCol, rot, ang, 0);
                    }
                    CVectorPad shadowPos(e.m_vecPosition.x, e.m_vecPosition.y, e.m_fZshift + 0.01f);
                    shadowPos.pad = e.m_vecPosition.pad;
                    FUN_003899b0(7.0f, 0.0f, 0.0f, -7.0f, 10.0f, 1.0f, 40.0f, 0.0f, (u32)&e, 2, D_0048917C, &shadowPos, 100, 0x3C, 0x3C, 0xFF, 0, 0.0f, 0.0f);
                } else {
                    CVectorPad p(e.m_vecPosition.x, e.m_vecPosition.y, e.m_fZshift + 0.01f);
                    p.pad = e.m_vecPosition.pad;
                    FUN_00408058();
                    FUN_00408058();
                    for (s32 j = 0; j < 4; j++) {
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        FUN_001e9040(0.0f, 0x39, &p, &zeroVel, 0, 0, 0, 0, 0);
                    }
                }
                if (e.m_nActiveCounter == 7) {
                    CVectorPad p(e.m_vecPosition.x, e.m_vecPosition.y, e.m_fZshift + 1.7f);
                    p.pad = e.m_vecPosition.pad;
                    for (s32 j = 0; j < 10; j++) {
                        f32 vx = -0.03f + 0.06f * FUN_004080b8();
                        f32 vy = -0.03f + 0.06f * FUN_004080b8();
                        f32 vz = 0.03f - Sqrtf(vx * vx + vy * vy);
                        CVectorPad vel(vx, vy, vz);
                        FUN_001e9078(1.8f, 0xD, &p, &vel, 0, &fireCol, 0, 0, 0);
                    }
                    FUN_00192760(6.0f, 2.0f, &p, e.m_pCreator, 1, 0, 0x11);
                }
                if ((u8)(e.m_nActiveCounter - 7) < 26) {
                    CVectorPad shadowPos(e.m_vecPosition.x, e.m_vecPosition.y, e.m_fZshift + 0.01f);
                    shadowPos.pad = e.m_vecPosition.pad;
                    f32 r = FUN_004080b8() * 0.6f - 0.3f + (f32)e.m_nActiveCounter * 0.08f;
                    u8 c = (u8)(e.m_nActiveCounter * -8);
                    FUN_003899b0(r + 1.8f, 0.0f, 0.0f, -1.8f - r, 10.0f, 1.0f, 40.0f, 0.0f, (u32)&e + 1, 2, D_0048917C, &shadowPos, 0xFF, c, c, 0, 0, 0.0f, 0.0f);
                }
                break;
            }
            case 3:
            case 4:
            case 5:
                if (someTime >= 3500) {
                    if (e.m_pVictim != NULL) {
                        if ((FUN_00408058() & 0xF) == 0 && e.m_bIsBoat == 0) {
                            CEntity* v = e.m_pVictim;
                            s32 vehType = *(s32*)((u8*)v + 0x354);
                            s32 comp = (vehType == 6 || vehType == 8) ? 3 : 0x11;
                            void** vtbl = (void**)v->m_vtable;
                            typedef s32 (*IsCompPresFn)(CEntity*, s32);
                            typedef void (*GetCompPosFn)(CEntity*, s32, CVectorPad*);
                            if (((IsCompPresFn)vtbl[0x84 / 4])(v, comp)) {
                                CVectorPad compPos;
                                ((GetCompPosFn)vtbl[0x80 / 4])(v, comp, &compPos);
                                FUN_001ebd28(0.5f, 0.0f, compPos);
                            }
                        }
                        if (e.m_fCreatedTime < (f32)D_004CD104) {
                            e.m_fCreatedTime = (f32)(s32)(D_004CD104 + 125 + (FUN_00408058() & 0x7F));
                            CVectorPad vpos = e.m_pVictim->m_matrix.pos;
                            s32 count = (FUN_00408058() & 1) + 1;
                            for (s32 j = 0; j < count; j++) {
                                CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                                FUN_001e9078(3.5f, 0x28, &vpos, &zeroVel, 0, &color, 0, 0, 0);
                            }
                        }
                    }
                    if ((D_004CD124 & 1) == 0) {
                        FUN_0027dd80((u32)&e, 0x80, 0, 0, 0xFF, pos, 8.0f, 80.0f, D_00487758[0], 1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                    } else {
                        CVectorPad dir(0.0f, 0.0f, 0.0f);
                        FUN_0040e1d0(15.0f, 1.0f, 0.0f, 0.0f, 0, &pos, &dir, 0, 1);
                        FUN_0027dd80((u32)&e, 200, 100, 0, 0xFF, pos, 6.0f, 80.0f, D_00487758[0], 1, 1, 0, 0, 0.0f, 0, 1.5f, NULL);
                    }
                    FUN_0027dd80((u32)&e + 1, 0x1E, 0xF, 0, 0xFF, pos, e.m_fRadius, 80.0f, D_00487758[7], 0, 0, 0, 0, 0.0f, 0, 1.5f, NULL);
                } else if (e.m_nActiveCounter & 1) {
                    if (e.m_pVictim != NULL) {
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        FUN_001e9078(FUN_004080b8() * 0.3f + 0.5f, 0x38, &e.m_pVictim->m_matrix.pos, &zeroVel, 0, &color, 0, 0, 0);
                    }
                    CVectorPad smokePos = pos;
                    smokePos.z += 1.0f;
                    CVectorPad smokeVel(0.0f, 0.0f, 0.11f);
                    FUN_001e9078(FUN_004080b8() * 1.5f + 0.5f, 0x38, &smokePos, &smokeVel, 0, &color, 0, 0, 0);
                }
                break;
            case 10:
            case 11:
                if (e.m_nActiveCounter < 5) {
                    u8 iter = e.m_nActiveCounter;
                    s32 count = (s32)((f32)iter * 0.65f) * 10;
                    for (s32 j = 0; j < count; j++) {
                        CVectorPad p;
                        p.x = (f32)((s32)(FUN_00408058() & 0xFF) - 0x80);
                        p.y = (f32)((s32)(FUN_00408058() & 0xFF) - 0x80);
                        p.z = (f32)((FUN_00408058() & 0x7F) + 1);
                        f32 magSq = p.x * p.x + p.y * p.y + p.z * p.z;
                        if (magSq <= 0.0f) {
                            p.x = 1.0f;
                        } else {
                            f32 inv = 1.0f / Sqrtf(magSq);
                            p.x *= inv;
                            p.y *= inv;
                            p.z *= inv;
                        }
                        f32 scale = (f32)iter * 0.65f * (f32)(e.m_nActiveCounter + 1) * 0.2f;
                        p.x = p.x * scale + e.m_vecPosition.x;
                        p.y = p.y * scale + e.m_vecPosition.y;
                        p.z = p.z * scale + e.m_vecPosition.z + 0.5f;
                        CVectorPad zeroVel(0.0f, 0.0f, 0.0f);
                        s32 rot = (s32)((FUN_00443bc8(FUN_00408058(), 6) << 1) >> 32) - 3;
                        s32 ang = (s32)((FUN_00443bc8(FUN_00408058(), 360) << 1) >> 32) - 180;
                        FUN_001e9078(0.0f, 0x29, &p, &zeroVel, 0, &color, rot, ang, 0);
                    }
                }
                break;
            default:
                break;
            }

            if (someTime > 0) {
                e.m_nActiveCounter++;
            } else {
                e.m_nActiveCounter = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/explosion", FUN_002e23a0);
#endif

s32 FUN_002e3398(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2, s32 type) {
    CExplosion* e = &D_0051E510[0];
    do {
        if (e->m_nActiveCounter != 0 &&
            e->m_nType == type &&
            e->m_vecPosition.x >= x1 && e->m_vecPosition.x <= x2 &&
            e->m_vecPosition.y >= y1 && e->m_vecPosition.y <= y2 &&
            e->m_vecPosition.z >= z1 && e->m_vecPosition.z <= z2) {
            return 1;
        }
        e++;
    } while ((s32)e < (s32)&D_0051E510[48]);
    return 0;
}

void FUN_002e3448(f32 radius, const CVectorPad* pos) {
    CExplosion* e = &D_0051E510[0];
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
    } while ((s32)e < (s32)&D_0051E510[48]);
}

void FUN_002e34c8(s32 initialize_p, s32 priority) {
    if (priority == 0xFFFF && initialize_p != 0) {
        for (s32 i = 48; i-- != 0;) {
        }
        const char* name = D_004B41E0;
        D_0072A590.name = name;
        D_0051F410 = 0x32;
    }
}

void FUN_002e3528(void) {
    FUN_002e34c8(1, 0xFFFF);
}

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
