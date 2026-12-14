#include "common.h"
#include "CRunningScript.h"
#include "CVector.h"
#include "ScriptParam.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CWeapon.h"
#include "CBulletInfo.h"

extern "C" {
    extern u32 D_004CD104;
    extern s32 D_0048A638;
    extern u32 D_0070F320[];
    extern void* D_00487A94;
    extern ScriptParam D_0050DEF8[];

    void FUN_00254b90(CRunningScript* script, u32* pIp, s16 count, ScriptParam* params);
    void* FUN_00471788(void* pool, s32 handle);
    CWeaponInfo* FUN_00407120(s32 weaponType);

    void FUN_003bb3d8(void* ped, s32 time);
    s32 FUN_003bb4a0(void* ped, s32 state);
    s32 FUN_003c1168(void* ped, s32 arg1, s32 arg2);
    void FUN_003c11b0(void);

    void FUN_003bc028(void* ped, s32 state, s16 a, s16 b);
    void FUN_003bc148(void* ped, s32 state, CVectorPad* v);
    void FUN_003bc6c8(f32 val, void* ped, s32 state, CVectorPad* v);
    void FUN_003bc8f8(void* ped);

    void FUN_001d0820(void* ped);
    s32 FUN_001d8d78(f32 val, void* ped);
    void FUN_001ef918(void* ped, s32 moveState);
    s32 FUN_001fd9e0(void* ped);
    void FUN_00201ef0(void* ped);
    s32 FUN_0020c310(void* ped);
    void FUN_00219078(void* ped, s32 arg);
    void FUN_002190c0(void* ped, s32 arg);
    void FUN_00219688(void* ped, s32 arg);
    void FUN_003bb408(void* ped);
    void FUN_003bb670(void* ped, s32 arg, void* entity = NULL);
    void FUN_00392c18(void* ped, s16 a, s16 b);
}

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bad28);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_003baf50(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, D_0050DEF8);
    CPed* ped = (CPed*)FUN_00471788(D_00487A94, D_0050DEF8[0].i);
    f32 xMin = D_0050DEF8[1].f;
    f32 yMin = D_0050DEF8[2].f;
    f32 xMax = D_0050DEF8[3].f;
    f32 yMax = D_0050DEF8[4].f;
    if (xMax < xMin) {
        f32 tmp = xMin;
        xMin = xMax;
        xMax = tmp;
    }
    if (yMax < yMin) {
        f32 tmp = yMin;
        yMin = yMax;
        yMax = tmp;
    }
    if (D_0050DEF8[5].i != 0) {
        ped->m_nPedFlags2 |= 0x10ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x10ULL;
    }
    if (xMin == 0.0f && yMin == 0.0f && xMax == 0.0f && yMax == 0.0f) {
        ped->m_nPedFlags &= ~0x4000000000000000ULL;
    } else {
        ped->m_nPedFlags |= 0x4000000000000000ULL;
        ped->m_fAreaMinX = xMin;
        ped->m_fAreaMinY = yMin;
        ped->m_fAreaMaxX = xMax;
        ped->m_fAreaMaxY = yMax;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003baf50);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (movn vs beqz/xori diff in UpdateCompareFlag only)
extern "C" s32 FUN_003bb0b8(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    u8* ped = (u8*)FUN_00471788(D_00487A94, D_0050DEF8[0].i);
    script->UpdateCompareFlag(ped != NULL && ((*(u64*)(ped + 0x1D8) >> 5) & 1));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb0b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (beql/movn vs beqz/xori diff in UpdateCompareFlag only)
extern "C" s32 FUN_003bb198(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    u8* ped = (u8*)FUN_00471788(D_00487A94, D_0050DEF8[0].i);
    bool flag = false;
    if (ped != NULL && (*(u64*)(ped + 0x1D0) & 0x4000000000000000ULL) != 0) {
        flag = true;
    }
    script->UpdateCompareFlag(flag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb198);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_003bb280(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    CPed* ped = (CPed*)FUN_00471788(D_00487A94, D_0050DEF8[0].i);
    bool flag = false;
    if (ped != NULL && (ped->m_nPedFlags & 0x4000000000000000ULL) != 0) {
        if (ped->m_fAreaMaxX < ped->m_matrix.pos.x ||
            ped->m_matrix.pos.x < ped->m_fAreaMinX ||
            ped->m_fAreaMaxY < ped->m_matrix.pos.y ||
            ped->m_matrix.pos.y < ped->m_fAreaMinY) {
            flag = true;
        }
    }
    script->UpdateCompareFlag(flag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb280);
#endif

void FUN_003bb3d8(void* ped, s32 time) {
    if (time != 0) {
        if (*(u32*)((u8*)ped + 0x6DC) < D_004CD104) {
            *(u32*)((u8*)ped + 0x6DC) = D_004CD104 + time;
            return;
        }
    } else {
        *(u32*)((u8*)ped + 0x6DC) = 0;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void FUN_003bb408(void* ped) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x280) != *(s32*)(p + 0x8A4)) {
        switch (*(s32*)(p + 0x8A4)) {
        case 3:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 24:
        case 25:
        case 39:
        case 40:
        case 43:
        case 44:
        case 45:
        case 49:
        case 53:
            break;
        default:
            *(s32*)(p + 0x280) = *(s32*)(p + 0x8A4);
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb408);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
extern "C" void FUN_003bb450(void* ped, s32 arg) {
    u8* p = (u8*)ped;
    if ((u32)(arg - 0x11) < 2) {
        switch (*(s32*)(p + 0x8A4)) {
        case 3:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 17:
        case 18:
        case 24:
        case 25:
        case 39:
        case 40:
        case 43:
        case 44:
        case 45:
        case 49:
        case 53:
            return;
        }
    }
    *(s32*)(p + 0x280) = *(s32*)(p + 0x8A4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb450);
#endif

s32 FUN_003bb4a0(void* ped, s32 state) {
    if (state == 0x10 || state == 0x1D || state == 0x12 || state == 0x11 || state == 0x26) {
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj) {
    if (m_pLastVehicle != NULL) {
        m_pLastVehicle->m_nFlags268 &= ~2ULL;
    }
    if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
        return;
    }
    if (m_attachedTo != NULL) {
        return;
    }

    if (newObj == 0) {
        if ((m_objective == 0x10 || m_objective == 0x11 || m_objective == 0x12 || m_objective == 0x26) &&
            FUN_001fd9e0(this) == 0 && FUN_0020c310(this) == 0) {
            m_nPedFlags0 |= 0x800000000000000ULL;
            return;
        }
        m_objective = 0;
        m_prevObjective = 0;
    } else {
        if (m_prevObjective == newObj && newObj != 0) {
            return;
        }
        FUN_003bb3d8(this, 0);
        if (m_objective == newObj) {
            return;
        }
        if (FUN_003bb4a0(this, m_objective) != 0) {
            m_prevObjective = newObj;
        } else {
            if (m_objective != newObj) {
                FUN_003bb408(this);
            }
            m_objective = newObj;
        }
        m_nPedFlags0 &= ~0x8000000000ULL;
        switch (newObj) {
        case 0:
            m_prevObjective = 0;
            break;
        case 0x20:
            m_nWaitTimer = 0;
            FUN_00201ef0(this);
            FUN_001ef918(this, 1);
            break;
        default:
            break;
        }
    }
}

extern "C" void FUN_003bb4e0(CPed* ped, s32 newObj) {
    ped->SetObjective(newObj);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb4e0);
#endif

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb670);

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bbd68);

void FUN_003bc028(void* ped, s32 state, s16 a, s16 b) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x8C4) == 0x39) {
        return;
    }
    if (*(s32*)(p + 0x8C4) == 0x3A) {
        return;
    }
    {
        if (*(s32*)(p + 0x280) == state) {
            if (state != 0) {
                return;
            }
        }
        s32 cur = *(s32*)(p + 0x8A4);
        if (cur != state || state != 0x1E || FUN_003c1168(ped, a, b) == 0) {
            FUN_001d0820(ped);
            FUN_003bb3d8(ped, 0);
            *(u64*)(p + 0x1C8) &= 0xFFFFFF7FFFFFFFFFULL;
            if (FUN_003bb4a0(ped, *(s32*)(p + 0x8A4)) != 0) {
                *(s32*)(p + 0x280) = state;
            } else {
                if (*(s32*)(p + 0x8A4) == state) {
                    *(s32*)(p + 0x8A4) = state;
                } else {
                    FUN_003bb408(ped);
                    *(s32*)(p + 0x8A4) = state;
                }
            }
            if (state == 0x1E) {
                FUN_00392c18(ped, a, b);
            }
        }
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc148);

void FUN_003bc6c8(f32 val, void* ped, s32 state, CVectorPad* v) {
    if (state == 0x27 || state == 0x28 || state == 0x2B || state == 0x2C || state == 0x2D || state == 0x35) {
        FUN_001d0820(ped);
        CVectorPad tmp = *v;
        FUN_003bc148(ped, state, &tmp);
        *(f32*)((u8*)ped + 0x2A0) = val;
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::ClearObjective() {
    if (FUN_001fd9e0(this) != 0) {
        m_objective = 0;
    } else {
        if (m_nPedState != 0x37) {
            m_nPedFlags |= 8ULL;
            return;
        }
        m_objective = 0;
    }

    FUN_00219078(this, 0);
    FUN_00219688(this, 0);
    if (m_nPedState != 0x37 || m_pMyVehicle == NULL) {
        FUN_00201ef0(this);
        FUN_001ef918(this, 1);
        return;
    }

    if (m_pMyVehicle->m_pDriver != this) {
        if ((m_fHealth < 1.0f && FUN_001d8d78(-0.3f, this) == 0) ||
            (m_nPedFlags0 & 0x400000ULL) != 0) {
            FUN_003bb670(this, 0x26, m_pMyVehicle);
            if (FUN_0020c310(this) == 0) {
                m_nPedFlags0 &= ~0x1000000000000ULL;
            }
        } else {
            FUN_003bb670(this, 0x10, m_pMyVehicle);
            if (FUN_0020c310(this) == 0) {
                m_nPedFlags0 |= 0x1000000000000ULL;
            }
        }
    }
    FUN_002190c0(this, 0);
}

extern "C" void FUN_003bc778(CPed* ped) {
    ped->ClearObjective();
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc778);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (v0 vs a2 register diff at 0x480 load only)
void FUN_003bc8f8(void* ped) {
    u8* p = (u8*)ped;
    if (*(s32*)(p + 0x8A4) == 0) {
        return;
    }
    if (*(s32*)(p + 0x8A4) != 0x10 && *(s32*)(p + 0x8A4) != 0x12 &&
        *(s32*)(p + 0x8A4) != 0x11 && *(s32*)(p + 0x8C4) != 0x3B) {
        FUN_00219078(ped, 0);
    }
    if (*(s32*)(p + 0x8A4) == 7) {
        *(s32*)(p + 0x8A4) = 0;
        if (*(s32*)(p + 0x480) != 0) {
            FUN_003bb670(ped, 0x10);
        }
    } else {
        *(s32*)(p + 0x8A4) = *(s32*)(p + 0x280);
        *(s32*)(p + 0x280) = 0;
    }
    *(u64*)(p + 0x1C8) &= 0xFFFFFF7FFFFFFFFFULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc8f8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc9a8);

s32 FUN_003c1168(void* ped, s32 arg1, s32 arg2) {
    s16 a = (s16)arg1;
    s16 b = (s16)arg2;
    if (D_0048A638 != 0) {
        return 0;
    }
    if (*(s16*)((u8*)ped + 0x474) == a && *(s16*)((u8*)ped + 0x47A) == b) {
        return 1;
    }
    return 0;
}

void FUN_003c11b0(void) {
    u32* p = D_0070F320;
    u32 type = 0x13;
    s32 i = 99;
    do {
        p[3] = 0;
        i--;
        p[0] = type;
        p[2] = 0;
        p[1] = 0;
        p += 0x10;
    } while (i >= 0);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CBulletInfo::AddBullet(CEntity* pSource, s32 type, const CVectorPad& vecPosition, const CVectorPad& vecSpeed, s32 bQuadDamage) {
    s32 i = 0;
    for (; i < NUM_BULLETS; i++) {
        if (!gaBulletInfo[i].m_bInUse) {
            break;
        }
    }
    if (i == NUM_BULLETS) {
        return 0;
    }
    gaBulletInfo[i].m_pSource = pSource;
    gaBulletInfo[i].m_eWeaponType = type;
    s32 damage = FUN_00407120(type)->m_nDamage;
    if (bQuadDamage != 0) {
        damage <<= 2;
        if (damage > 255) {
            damage = 255;
        }
    }
    gaBulletInfo[i].m_nDamage = (s16)damage;
    gaBulletInfo[i].m_vecPosition = vecPosition;
    gaBulletInfo[i].m_vecSpeed = vecSpeed;
    gaBulletInfo[i].m_fTimer = (f32)(s32)(D_004CD104 + BULLET_LIFETIME);
    gaBulletInfo[i].m_bInUse = 1;
    return 1;
}

extern "C" s32 FUN_003c11e8(CEntity* pSource, s32 type, const CVectorPad* vecPosition, const CVectorPad* vecSpeed, s32 bQuadDamage) {
    return CBulletInfo::AddBullet(pSource, type, *vecPosition, *vecSpeed, bQuadDamage);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c11e8);
#endif

INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c1348);

static inline f32 MinF(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 MaxF(f32 a, f32 b) { return a > b ? a : b; }

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CBulletInfo::TestForSniperBullet(f32 x1, f32 x2, f32 y1, f32 y2, f32 z1, f32 z2) {
    if (!bPlayerSniperBullet) {
        return false;
    }
    f32 minP = 0.0f;
    f32 maxP = 1.0f;

    f32 minX = MinF(PlayerSniperBulletEnd.x, PlayerSniperBulletStart.x);
    f32 maxX = MaxF(PlayerSniperBulletEnd.x, PlayerSniperBulletStart.x);
    if (minX < x2 || maxX > x1) {
        if (minX < x1) {
            minP = MaxF((x1 - minX) / (maxX - minX), minP);
        }
        if (maxX > x2) {
            maxP = MinF((maxX - x2) / (maxX - minX), maxP);
        }
    } else {
        return false;
    }

    f32 minY = MinF(PlayerSniperBulletEnd.y, PlayerSniperBulletStart.y);
    f32 maxY = MaxF(PlayerSniperBulletEnd.y, PlayerSniperBulletStart.y);
    if (minY < y2 || maxY > y1) {
        if (minY < y1) {
            minP = MaxF((y1 - minY) / (maxY - minY), minP);
        }
        if (maxY > y2) {
            maxP = MinF((maxY - y2) / (maxY - minY), maxP);
        }
    }

    f32 minZ = MinF(PlayerSniperBulletEnd.z, PlayerSniperBulletStart.z);
    f32 maxZ = MaxF(PlayerSniperBulletEnd.z, PlayerSniperBulletStart.z);
    if (minZ < z2 || maxZ > z1) {
        if (minZ < z1) {
            minP = MaxF((z1 - minZ) / (maxZ - minZ), minP);
        }
        if (maxZ > z2) {
            maxP = MinF((maxZ - z2) / (maxZ - minZ), maxP);
        }
    } else {
        return false;
    }

    return minP <= maxP;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c20f8);
#endif
