#include "common.h"
#include "CRunningScript.h"
#include "CVector.h"
#include "ScriptParam.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CWeapon.h"
#include "CBulletInfo.h"
#include "CCamera.h"
#include "CObject.h"
#include "CCollision.h"
#include "cAudioManager.h"

extern "C" {
    extern u32 D_004CD104;
    extern f32 D_004CD110;
    extern u8 D_004CD128;
    extern s32 D_0048A638;
    extern u32 D_0070F320[];
    extern void* D_00487A94;
    extern ScriptParam D_0050DEF8[];
    extern u8 D_00520D60[];
    extern u8 D_004CD3BB;
    extern u32 D_00488EB4;
    extern s32 D_0048A654;
    extern u32 D_00741B70[];
    extern s32 D_0048A620;
    extern u32 D_004CD348;
    extern CRunningScript* D_004CD3C4;
    extern u8 D_0050C970[];
    extern void* D_0048F3D0;
    extern void* D_0048F374;
    extern u32 D_00487A54;
    extern u32 D_00481CD4;
    extern u32 D_00488284;
    extern void* D_004CD184;
    extern u8 D_004CD180;
    extern u8 D_004CD2D2;
    extern u8 D_004CD2D3;
    extern u8 D_00489F80;
    extern void* D_0048F048;
    extern u8 D_004CD2DC;
    extern u32 D_004CD474;
    extern u8 D_0051D7D0[];

    void FUN_002fa518(void* audio);
    void FUN_002fa3d0(void* audio);
    void* FUN_0024a430(void);
    void FUN_0022fc98(s32 a, s32 b);
    void* FUN_00471400(void);
    void FUN_003b6b20(void* a, s32 b);
    void FUN_003b4e00(void* a);
    void FUN_002fa628(void* audio, s32 a);
    void FUN_002fa668(void* audio, s32 a);
    s32 FUN_00255da8(void);
    void FUN_00253f98(void* cleanup, void* script, s32 flag);
    void FUN_002fa8e8(void* audio, u32 time);
    void FUN_00289c20(void);
    void FUN_00470fa8(void);
    void FUN_002af170(void* obj, s32 a);
    void FUN_00470cf8(void);
    void FUN_0031f3d0(void* obj, s32 a);
    void FUN_0031f3d8(void* obj, s32 a);
    void FUN_0031c170(void* obj, s32 a);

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
    void FUN_002097b8(void* ped);
    void FUN_00218750(void* ped);
    void FUN_00218500(void* ped, CVectorPad* pos);
    void FUN_00218400(f32 dist, void* ped);
    void FUN_00219078(void* ped, s32 arg);
    void FUN_002190c0(void* ped, s32 arg);
    void FUN_00219688(void* ped, s32 arg);
    void FUN_003bb408(void* ped);
    void FUN_003bb450(void* ped, s32 arg);
    void FUN_003bb670(void* ped, s32 arg, void* entity = NULL);
    void FUN_00392c18(void* ped, s16 a, s16 b);
    s32 FUN_002fce00(f32 angle, void* ped, void* target);
    s32 FUN_00219d50(void* ped);
    void FUN_0036d480(void* target, void* ref);
    void FUN_0036d4f8(void* target, void* ref);
    void FUN_00203a08(void* ped, void* target);
    s32 FUN_002ceb08(CWeapon* weap);
    void FUN_001009f8(void* ped, s32 arg);
    void* FUN_003f3968(void* veh, s32 idx);
    void FUN_00218478(void* ped, void* veh);
    u8* FUN_002852a8(s32 pad);
    void FUN_00211868(void* ped, void* leader);
    s32 FUN_0020c400(void* ped);
    s32 FUN_001908c0(const CVectorPad*, const CVectorPad*, CColPoint*, CEntity**, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    void FUN_002d0350(CEntity** ent, CColPoint* point, s32 weaponType, const CVectorPad* p1, const CVectorPad* p2);
    s32 FUN_002190c8(void* ped);
    void FUN_001d19e8(void* ped);
    void FUN_0046fe00(void);
    void* FUN_00225978(void* mgr, void* rwObj, s32 animId);
    CAnimBlendAssociation* FUN_00224fd0(void* mgr, void* rwObj, s32 grp, s32 animId);
    CAnimBlendAssociation* FUN_00225148(f32 blendDelta, void* mgr, void* rwObj, s32 grp, s32 animId);
    s32 FUN_001fbbf0(void* ped, const CVectorPad* dir);
    void FUN_001d7940(f32 dmg, void* ped, void* attacker, s32 weaponType, u8 pieceB, s32 localDir, s32 arg6);
    void FUN_002792c0(s32 type, s32 entityType, CEntity* ent, CEntity* criminal, s32 timeout);
    void FUN_001e9040(f32 size, s32 type, const CVectorPad* pos, const CVectorPad* dir, s32 a4, void* a5, s32 a6, s32 a7, s32 a8);
    s32 FUN_00178828(void* rwObj, s32 flags);
    void FUN_0018eb70(f32 time, CAnimBlendAssociation* anim);
    u32 FUN_00408058(void);
    s64 FUN_00443bc8(u64 a, s32 b);
    void FUN_003e80a0(f32 dmg, void* veh, void* attacker, s32 weaponType, const CVectorPad* pos);
    void* FUN_002bd7c8(void* fireMgr, void* entityOnFire, void* fleeFrom, f32 strength, s32 propagation, s32 unk);
    void FUN_00347c28(CPhysical* phys);
    void FUN_00347d20(f32 x, f32 y, f32 z, CPhysical* phys);
    void* FUN_00154bb0(s32 size);
    cAudioScriptObject* FUN_00154b40(void* ptr);
    void FUN_002fa740(void* audioMgr, cAudioScriptObject* obj);
    void FUN_002fa458(f32 vol, f32 unk, void* audioMgr, s32 audioEntity, u16 oneShot);
    void FUN_00174a90(void* ped, s32 sayId);
    void FUN_0012f2e0(CEntity* ent, const CVectorPad* pos);
    void FUN_002d00b8(CEntity* ent);
    void FUN_002ea400(const CVectorPad* start, const CVectorPad* end);
    void FUN_003c1348(void);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" void FUN_003bad28(void) {
    D_004CD3BB = 0;
    FUN_002fa518(D_00520D60);
    D_00488EB4 = 0;
    FUN_002fa3d0(D_00520D60);
    D_0048A654 = 1;
    if (FUN_0024a430() == NULL) {
        FUN_0022fc98(0, 0);
    }
    FUN_003b6b20(FUN_00471400(), 0);
    FUN_003b4e00(FUN_00471400());
    FUN_002fa628(D_00520D60, 0);
    FUN_002fa668(D_00520D60, 0);
    for (s32 i = 8; i >= 0; i--) {
        D_00741B70[i] = 0;
    }
    if (D_0048A620 != 0) {
        D_0048A620 = 0;
        D_004CD348 = D_004CD104;
    }
    if (FUN_00255da8() != 0) {
        for (CRunningScript* s = D_004CD3C4; s != NULL; s = s->m_pNext) {
            if (s->m_bIsMissionScript != 0) {
                FUN_00253f98(D_0050C970, s, 1);
            }
        }
    }
    FUN_002fa8e8(D_00520D60, D_004CD104);
    FUN_00289c20();
    D_006F44D0.m_Blur.m_imotionBlurAddAlpha = -1;
    D_00487A54 = 0;
    D_00481CD4 = 0;
    D_006F44D0.m_Blur.m_nUnk00 = -1;
    D_006F44D0.m_Blur.m_nUnk08 = -1;
    D_006F44D0.m_Blur.m_nUnk04 = -1;
    if (D_0048F3D0 == NULL) {
        FUN_00470fa8();
    }
    FUN_002af170(D_0048F3D0, 0);
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    FUN_0031f3d0(D_0048F374, 0);
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    FUN_0031f3d8(D_0048F374, 0);
    if (D_0048F374 == NULL) {
        FUN_00470cf8();
    }
    FUN_0031c170(D_0048F374, 0);
    D_00488284 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bad28);
#endif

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

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj, void* entity) {
    if (entity == NULL) {
        return;
    }
    if (m_nPedState == 0x39 || m_nPedState == 0x3A || m_nPedState == 0x20) {
        return;
    }
    if ((GetPedHostInfo()->m_nFlags >> 9) & 1) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (entity == this) {
        return;
    }
    if (m_attachedTo != NULL && newObj != 8 && newObj != 9 && newObj != 0x15 && newObj != 0x16) {
        return;
    }

    if (m_objective == newObj) {
        switch (newObj) {
        case 8:
        case 9:
        case 0x32:
            if (m_pedInObjective == entity) {
                return;
            }
            if (D_004CD104 < m_nShootTimer && m_pedInObjective != NULL &&
                FUN_002fce00(1.0471976f, this, m_pedInObjective) != 0) {
                return;
            }
            break;
        case 0x0C:
        case 0x0D:
        case 0x0E:
        case 0x0F:
        case 0x17:
        case 0x1C:
        case 0x33:
            if (m_pedInObjective == entity) {
                return;
            }
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                FUN_002097b8(this);
            }
            break;
        case 0x10:
        case 0x26:
        case 0x29:
            return;
        case 0x11:
        case 0x12:
        case 0x16:
        case 0x1F:
        case 0x22:
            if (m_carInObjective == entity) {
                return;
            }
            if (newObj == 0x22 && (m_nPedFlags & 0x200000000000ULL) != 0) {
                return;
            }
            break;
        case 0x15:
            if (m_pPointGunAt == entity) {
                return;
            }
            break;
        case 0x1D:
            if (m_leader == entity) {
                return;
            }
            break;
        case 0x2E:
            if (m_pedInObjective == entity) {
                return;
            }
            break;
        default:
            break;
        }
    } else {
        if ((newObj == 0x10 || newObj == 0x26) && FUN_00219d50(this) == 0) {
            return;
        }
    }

    m_nPedFlags0 &= ~0x8000000000ULL;
    FUN_001d0820(this);
    FUN_003bb3d8(this, 0);

    if (FUN_003bb4a0(this, m_objective) != 0 && FUN_003bb4a0(this, newObj) == 0) {
        m_prevObjective = newObj;
    } else {
        if (m_objective != newObj) {
            if (FUN_003bb4a0(this, newObj) != 0) {
                FUN_003bb450(this, newObj);
            } else {
                FUN_003bb408(this);
            }
        }
        m_objective = newObj;
    }

    switch (newObj) {
    case 2:
        FUN_00219078(this, (s32)entity);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        FUN_00201ef0(this);
        FUN_00203a08(this, m_pedInObjective);
        break;
    case 7:
        FUN_003bb3d8(this, (s32)entity);
        break;
    case 8:
    case 9:
    case 0x25:
    case 0x32: {
        FUN_00218750(this);
        m_nPedFlags0 &= ~0x40000000ULL;
        if (m_pedInObjective != NULL) {
            FUN_0036d4f8(m_pedInObjective, &m_pedInObjective);
        }
        if (m_pSeekTarget != NULL) {
            FUN_0036d4f8(m_pSeekTarget, &m_pSeekTarget);
        }
        m_pSeekTarget = (CEntity*)entity;
        FUN_00219078(this, (s32)entity);
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        m_pSeekTarget = (CEntity*)entity;
        if (entity != NULL) {
            FUN_0036d480(entity, &m_pSeekTarget);
        }
        if (FUN_0020c310(this) == 0 && GetPedHostInfo()->m_pTarget != NULL &&
            GetPedHostInfo()->m_pTarget->IsPed()) {
            s32 targetState = ((CPed*)GetPedHostInfo()->m_pTarget)->m_nPedState;
            if (targetState == 0x3A || targetState == 0x39) {
                GetPedHostInfo()->SetPartner(this, NULL, 0);
            }
        }
        if (FUN_002ceb08(GetWeapon()) != 0) {
            FUN_001009f8(this, 1);
        }
        break;
    }
    case 0x0A:
    case 0x0B:
    case 0x0C:
    case 0x0D:
    case 0x0E:
    case 0x1C: {
        if (m_pedInObjective != NULL) {
            FUN_0036d4f8(m_pedInObjective, &m_pedInObjective);
        }
        FUN_00219078(this, (s32)entity);
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        break;
    }
    case 0x0F:
        FUN_00219078(this, (s32)entity);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        m_pedFormation = 1;
        break;
    case 0x10:
    case 0x26:
    case 0x29:
        FUN_00219688(this, (s32)entity);
        if ((m_carInObjective->m_nFlags260 & 0x2000000000000ULL) != 0 && m_leaveCarTimer == 0) {
            for (s32 i = 0; i < m_carInObjective->m_nMaxPassengers; i++) {
                if (FUN_003f3968(m_carInObjective, i) == this) {
                    m_leaveCarTimer = D_004CD104 + 1200 * i;
                    break;
                }
            }
        }
        break;
    case 0x11:
    case 0x12:
        if (m_nMoveState == 1) {
            FUN_001ef918(this, 4);
        }
        if ((((CVehicle*)entity)->m_vehType == 1 || ((CVehicle*)entity)->m_vehType == 2) &&
            m_pCurrentPhysSurface != (CEntity*)entity && FUN_0020c310(this) == 0) {
            FUN_003bc8f8(this);
            break;
        }
        // fall through
    case 0x16:
    case 0x1F:
    case 0x22: {
        FUN_00219688(this, (s32)entity);
        FUN_00218478(this, m_carInObjective);
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (newObj == 0x1F) {
            m_objectiveTimer = D_004CD104 + 10000;
        } else if (m_objective == 0x11 && CharCreatedBy == 2 &&
                   (m_carInObjective->m_nEntityStatus == 13 ||
                    *(u16*)(FUN_002852a8(D_004CD128) + 0x96) != 0)) {
            FUN_003bb3d8(this, 14000);
        } else {
            m_objectiveTimer = 0;
        }
        break;
    }
    case 0x15:
        SetWeaponLockOnTarget((CEntity*)entity);
        break;
    case 0x1D:
        FUN_00211868(this, entity);
        FUN_003bc8f8(this);
        break;
    case 0x2E:
    case 0x33:
        FUN_00219078(this, (s32)entity);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        break;
    default:
        break;
    }
}

extern "C" void FUN_003bb670(void* ped, s32 newObj, void* entity) {
    ((CPed*)ped)->SetObjective(newObj, entity);
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb670);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj, const CVectorPad& dest, f32 safeDist) {
    if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (m_objective == newObj) {
        if (newObj == 0x17 || newObj == 0x18 || newObj == 0x19 || newObj == 0x31) {
            if (m_nextRoutePointPos == dest && m_distanceToCountSeekDone == safeDist) {
                return;
            }
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                FUN_002097b8(this);
            }
        } else if (newObj == 4) {
            if (m_vecSpotToGuard == dest && m_radiusToGuard == safeDist) {
                return;
            }
        }
    }
    FUN_001d0820(this);
    FUN_003bb3d8(this, 0);
    m_nPedFlags0 &= ~0x8000000000ULL;
    if (FUN_003bb4a0(this, m_objective) != 0) {
        m_prevObjective = newObj;
    } else {
        if (m_objective != newObj) {
            FUN_003bb408(this);
        }
        m_objective = newObj;
    }
    if (newObj == 4) {
        m_vecSpotToGuard = dest;
        m_radiusToGuard = safeDist;
    } else if (newObj == 0x17 || newObj == 0x18 || newObj == 0x19 || newObj == 0x31) {
        FUN_00218750(this);
        m_nextRoutePointPos = dest;
        FUN_00218500(this, &m_nextRoutePointPos);
        m_nPedFlags0 |= 0x40000000ULL;
        if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
            FUN_002097b8(this);
        }
    }
}

extern "C" void FUN_003bbd68(f32 safeDist, void* ped, s32 newObj, CVectorPad* dest) {
    ((CPed*)ped)->SetObjective(newObj, *dest, safeDist);
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bbd68);
#endif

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

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::SetObjective(s32 newObj, const CVectorPad& dest) {
    if (m_nPedState == 0x39 || m_nPedState == 0x3A) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (m_objective == newObj) {
        if (newObj == 0x17 || newObj == 0x18 || newObj == 0x19 || newObj == 0x31) {
            if (m_nextRoutePointPos == dest) {
                return;
            }
            if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
                FUN_002097b8(this);
            }
        } else if (newObj == 4) {
            if (m_vecSpotToGuard == dest) {
                return;
            }
        }
    }
    FUN_001d0820(this);
    FUN_003bb3d8(this, 0);
    m_nPedFlags0 &= ~0x8000000000ULL;
    switch (newObj) {
    case 4:
        m_vecSpotToGuard = dest;
        m_radiusToGuard = 5.0f;
        FUN_001ef918(this, 1);
        break;
    case 0x17:
    case 0x18:
    case 0x27:
    case 0x28:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x35:
        m_nPedFlags0 &= ~0x4000ULL;
        FUN_00218750(this);
        m_nextRoutePointPos = dest;
        FUN_00218500(this, &m_nextRoutePointPos);
        FUN_00218400(0.5f, this);
        if ((m_nPedFlags0 & 0x2000000000ULL) != 0) {
            FUN_002097b8(this);
        }
        if (newObj == 0x27) {
            FUN_00218400(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x28) {
            FUN_00218400(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x2B) {
            FUN_00218400(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x2C) {
            FUN_00218400(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x2D) {
            m_nPedFlags0 |= 0x4000ULL;
            FUN_00218400(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        if (newObj == 0x35) {
            m_nPedFlags0 |= 0x4000ULL;
            FUN_00218400(m_attractor->m_fDistanceToCountSeekDone, this);
            m_acceptableHeadingOffset = m_attractor->m_fAcceptableHeading;
        }
        m_nPedFlags0 &= ~0x40000000ULL;
        {
            f32 dx = m_nextRoutePointPos.x - m_matrix.pos.x;
            f32 dy = m_nextRoutePointPos.y - m_matrix.pos.y;
            if (dx * dx + dy * dy < m_distanceToCountSeekDone * m_distanceToCountSeekDone) {
                if (newObj == 0x27 || newObj == 0x28 || newObj == 0x2B || newObj == 0x2C || newObj == 0x2D || newObj == 0x35) {
                    f32 diff = m_fRotationCur - m_attractorHeading;
                    if (diff < 0.0f) {
                        diff = -diff;
                    }
                    if (diff < m_acceptableHeadingOffset) {
                        return;
                    }
                } else {
                    return;
                }
            }
        }
        break;
    case 0x19:
    case 0x31:
        m_nPedFlags0 |= 0x4000ULL;
        FUN_00218750(this);
        m_nextRoutePointPos = dest;
        FUN_00218500(this, &m_nextRoutePointPos);
        FUN_00218400(0.5f, this);
        m_nPedFlags0 |= 0x40000000ULL;
        {
            f32 dx = m_nextRoutePointPos.x - m_matrix.pos.x;
            f32 dy = m_nextRoutePointPos.y - m_matrix.pos.y;
            if (dx * dx + dy * dy < m_distanceToCountSeekDone * m_distanceToCountSeekDone) {
                return;
            }
        }
        break;
    default:
        break;
    }
    if (FUN_003bb4a0(this, m_objective) != 0) {
        m_prevObjective = newObj;
    } else {
        if (m_objective != newObj) {
            FUN_003bb408(this);
        }
        m_objective = newObj;
    }
}

extern "C" void FUN_003bc148(void* ped, s32 newObj, CVectorPad* dest) {
    ((CPed*)ped)->SetObjective(newObj, *dest);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc148);
#endif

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

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CBulletInfo::Update() {
    bPlayerSniperBullet = 0;
    for (s32 i = 0; i < NUM_BULLETS; i++) {
        CBulletInfo* pBullet = &gaBulletInfo[i];
        if (pBullet->m_pSource != NULL && pBullet->m_pSource->IsPed()) {
            if (FUN_0020c400(pBullet->m_pSource) == 0) {
                pBullet->m_pSource = NULL;
            }
        }
        if (!pBullet->m_bInUse) {
            continue;
        }
        if (pBullet->m_fTimer < (f32)D_004CD104) {
            pBullet->m_bInUse = 0;
        }

        CVectorPad vecOldPos = pBullet->m_vecPosition;
        f32 halfStep = D_004CD110 * 0.5f;
        CVectorPad vecNewPos;
        vecNewPos.x = vecOldPos.x + halfStep * pBullet->m_vecSpeed.x;
        vecNewPos.y = vecOldPos.y + halfStep * pBullet->m_vecSpeed.y;
        vecNewPos.z = vecOldPos.z + halfStep * pBullet->m_vecSpeed.z;
        vecNewPos.pad = vecOldPos.pad;

        if (vecNewPos.x <= -2400.0f || vecNewPos.x >= 1600.0f ||
            vecNewPos.y <= -2000.0f || vecNewPos.y >= 2000.0f) {
            pBullet->m_bInUse = 0;
            continue;
        }

        D_004CD184 = pBullet->m_pSource;
        D_004CD180 = 1;
        D_004CD2D2 = 1;
        D_004CD2D3 = 1;

        CColPoint point;
        CEntity* pHitEntity;
        if (FUN_001908c0(&vecOldPos, &vecNewPos, &point, &pHitEntity, 1, 1, 1, 1, 1, 0, 0, 1, 0) != 0) {
            FUN_002d0350(&pHitEntity, &point, pBullet->m_eWeaponType, &vecOldPos, &vecNewPos);

            if (pHitEntity->IsPed()) {
                CPed* pPed = (CPed*)pHitEntity;
                if (pPed->m_nPedState != 0x39 && pPed->m_nPedState != 0x3A && pPed != pBullet->m_pSource) {
                    if (FUN_001fd9e0(pPed) != 0 &&
                        (pPed->m_nPedFlags0 & 0x200000000000ULL) == 0 &&
                        FUN_002190c8(pPed) != 0) {
                        FUN_001d19e8(pPed);
                        if (D_0048F048 == NULL) {
                            FUN_0046fe00();
                        }
                        if (FUN_00225978(D_0048F048, pPed->m_pRwObject, 0x20) == NULL) {
                            if (D_0048F048 == NULL) {
                                FUN_0046fe00();
                            }
                            CAnimBlendAssociation* anim = FUN_00224fd0(D_0048F048, pPed->m_pRwObject, 0, 0x20);
                            anim->m_fBlendAmount = 0.0f;
                            anim->m_fBlendDelta = 8.0f;
                        }
                    }

                    CVectorPad dir;
                    dir.x = pPed->m_matrix.pos.x - point.m_vecPosition.x;
                    dir.y = pPed->m_matrix.pos.y - point.m_vecPosition.y;
                    dir.z = pPed->m_matrix.pos.z - point.m_vecPosition.z;
                    s32 localDir = FUN_001fbbf0(pPed, &dir);
                    FUN_001d7940((f32)pBullet->m_nDamage, pPed, pBullet->m_pSource, pBullet->m_eWeaponType, point.m_nPieceTypeB, localDir, 0);

                    if (pPed->m_nPedType == 6) {
                        FUN_002792c0(0xC, 1, pHitEntity, pBullet->m_pSource, 1000);
                    } else {
                        FUN_002792c0(0xB, 1, pHitEntity, pBullet->m_pSource, 1000);
                    }
                    pBullet->m_bInUse = 0;
                    vecNewPos = point.m_vecPosition;
                }

                if (D_00489F80 != 0) {
                    CVectorPad bloodDir;
                    bloodDir.x = (point.m_vecPosition.x - pPed->m_matrix.pos.x) * 0.01f;
                    bloodDir.y = (point.m_vecPosition.y - pPed->m_matrix.pos.y) * 0.01f;
                    bloodDir.z = 0.01f;
                    if (pPed->GetIsOnScreen()) {
                        for (u8 j = 0; j < 8; j++) {
                            CVectorPad pos = point.m_vecPosition;
                            FUN_001e9040(0.0f, 7, &pos, &bloodDir, 0, 0, 0, 0, 0);
                        }
                    }
                    if (pPed->m_nPedState == 0x3A) {
                        if (D_0048F048 == NULL) {
                            FUN_0046fe00();
                        }
                        s32 animId = (FUN_00178828(pPed->m_pRwObject, 0x1000) != 0) ? 0x2A : 0x28;
                        if (D_0048F048 == NULL) {
                            FUN_0046fe00();
                        }
                        CAnimBlendAssociation* anim = FUN_00225148(8.0f, D_0048F048, pPed->m_pRwObject, 0, animId);
                        if (anim != NULL) {
                            FUN_0018eb70(0.0f, anim);
                            anim->m_nFlags = (anim->m_nFlags & ~8U) | 1U;
                        }
                    }
                    pBullet->m_bInUse = 0;
                    vecNewPos = point.m_vecPosition;
                }
            } else if (pHitEntity->IsVehicle()) {
                CEntity* source = pBullet->m_pSource;
                if (source == NULL || !source->IsPed() || ((CPed*)source)->m_attachedTo != pHitEntity) {
                    if ((s32)((FUN_00443bc8(FUN_00408058(), 2) << 1) >> 32) == 0 &&
                        point.m_nPieceTypeB >= 0xD && point.m_nPieceTypeB <= 0x10) {
                        ((CVehicle*)pHitEntity)->BurstTyre(point.m_nPieceTypeB, 1);
                        for (u8 j = 0; j < 4; j++) {
                            CVectorPad smokeDir;
                            smokeDir.x = point.m_vecNormal.x * 0.05f;
                            smokeDir.y = point.m_vecNormal.y * 0.05f;
                            smokeDir.z = point.m_vecNormal.z * 0.05f;
                            FUN_001e9040(0.0f, 0x44, &point.m_vecPosition, &smokeDir, 0, 0, 0, 0, 0);
                        }
                    } else {
                        CVectorPad zero(0.0f, 0.0f, 0.0f);
                        FUN_003e80a0((f32)pBullet->m_nDamage, pHitEntity, pBullet->m_pSource, pBullet->m_eWeaponType, &zero);
                        if (pBullet->m_eWeaponType == 0x21) {
                            FUN_002bd7c8(D_0051D7D0, pHitEntity, pBullet->m_pSource, 0.8f, 1, 1);
                        } else {
                            for (u8 j = 0; j < 0x10; j++) {
                                CVectorPad sparkDir;
                                sparkDir.x = point.m_vecNormal.x * 0.05f;
                                sparkDir.y = point.m_vecNormal.y * 0.05f;
                                sparkDir.z = point.m_vecNormal.z * 0.05f;
                                FUN_001e9040(0.0f, 0, &point.m_vecPosition, &sparkDir, 0, 0, 0, 0, 0);
                            }
                        }
                    }
                }
            } else {
                for (s32 j = 0; j < 8; j++) {
                    CVectorPad sparkDir;
                    sparkDir.x = point.m_vecNormal.x * 0.05f;
                    sparkDir.y = point.m_vecNormal.y * 0.05f;
                    sparkDir.z = point.m_vecNormal.z * 0.05f;
                    FUN_001e9040(0.0f, 0, &point.m_vecPosition, &sparkDir, 0, 0, 0, 0, 0);
                }
                CEntity* source = pBullet->m_pSource;
                if (source == NULL || !source->IsPed() || ((CPed*)source)->m_attachedTo != pHitEntity) {
                    if ((pHitEntity->m_nFlags & 0xE) == 8) {
                        CObject* pHitObject = (CObject*)pHitEntity;
                        if ((pHitObject->m_nPhysicalFlags & 0x400000000ULL) == 0 &&
                            pHitObject->m_fCollisionDamageMultiplier < 99.9f) {
                            if ((pHitObject->m_nFlags & 0x80000000800ULL) != 0 &&
                                pHitObject->m_fUprootLimit <= 0.0f) {
                                pHitObject->m_nFlags &= ~0x800ULL;
                                FUN_00347c28(pHitObject);
                            }
                            if ((pHitObject->m_nFlags & 0x80000000800ULL) == 0) {
                                FUN_00347d20(point.m_vecNormal.x * -7.5f,
                                             point.m_vecNormal.y * -7.5f,
                                             point.m_vecNormal.z * -7.5f,
                                             pHitObject);
                            }
                            pHitObject->m_nLastWeaponDamaged = (s8)pBullet->m_eWeaponType;
                        } else if ((pHitObject->m_nCollisionDamageEffect >= 3 || pHitObject->m_nHealth != 0) &&
                                   (pHitObject->m_nFlags & 0x4000000ULL) == 0) {
                            pHitObject->ObjectDamage(50.0f);
                            pHitObject->m_nLastWeaponDamaged = (s8)pBullet->m_eWeaponType;
                        }
                    }
                }
                if (pHitEntity->IsBuilding() && D_004CD2DC != 0 &&
                    (pBullet->m_eWeaponType == 0x1E || pBullet->m_eWeaponType == 0x1F)) {
                    pBullet->m_bInUse = 0;
                }
            }

            if (pBullet->m_eWeaponType == 0x1E || pBullet->m_eWeaponType == 0x1F) {
                void* playerPed = FUN_0024a430();
                switch (pHitEntity->m_nFlags1_3) {
                case 1:
                case 5: {
                    cAudioScriptObject* pAudio = FUN_00154b40(FUN_00154bb0(0x30));
                    pAudio->Posn = pHitEntity->m_matrix.pos;
                    pAudio->AudioId = 0x48;
                    pAudio->AudioEntity = -5;
                    FUN_002fa740(D_00520D60, pAudio);
                    break;
                }
                case 2:
                    if (pBullet->m_pSource == playerPed) {
                        D_004CD474++;
                    }
                    FUN_002fa458(1.0f, 1.0f, D_00520D60, ((CPhysical*)pHitEntity)->m_audioEntityId, 0x3E);
                    break;
                case 3:
                    if (pBullet->m_pSource == playerPed) {
                        D_004CD474++;
                    }
                    FUN_002fa458(1.0f, 1.0f, D_00520D60, ((CPhysical*)pHitEntity)->m_audioEntityId, 0x3D);
                    FUN_00174a90(pHitEntity, 0x6A);
                    break;
                case 4: {
                    if (pBullet->m_pSource == playerPed) {
                        D_004CD474++;
                    }
                    cAudioScriptObject* pAudio = FUN_00154b40(FUN_00154bb0(0x30));
                    pAudio->Posn = pHitEntity->m_matrix.pos;
                    pAudio->AudioId = 0x49;
                    pAudio->AudioEntity = -5;
                    FUN_002fa740(D_00520D60, pAudio);
                    break;
                }
                case 6: {
                    cAudioScriptObject* pAudio = FUN_00154b40(FUN_00154bb0(0x30));
                    pAudio->Posn = pHitEntity->m_matrix.pos;
                    pAudio->AudioId = 0x4A;
                    pAudio->AudioEntity = -5;
                    FUN_002fa740(D_00520D60, pAudio);
                    break;
                }
                default:
                    break;
                }
            }

            CVectorPad hitPos = point.m_vecPosition;
            FUN_0012f2e0(pHitEntity, &hitPos);
            FUN_002d00b8(pHitEntity);
        }

        D_004CD180 = 0;
        D_004CD2D2 = 0;
        D_004CD2D3 = 0;
        D_004CD184 = NULL;

        if (pBullet->m_eWeaponType == 0x1E || pBullet->m_eWeaponType == 0x1F) {
            PlayerSniperBulletStart = pBullet->m_vecPosition;
            PlayerSniperBulletEnd = vecNewPos;
            bPlayerSniperBullet = 1;
            FUN_002ea400(&PlayerSniperBulletStart, &PlayerSniperBulletEnd);
        }
        pBullet->m_vecPosition = vecNewPos;
    }
}

extern "C" void FUN_003c1348(void) {
    CBulletInfo::Update();
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003c1348);
#endif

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
