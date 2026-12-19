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
#include "CPathFind.h"
#include "CPlayerInfo.h"

struct CScriptPathVec {
    f32 x, y, z, pad;
};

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
    void ResetGameForRestart(void) __asm__("FUN_003bad28");
    s32 ScriptSetPedStayInArea(CRunningScript* script) __asm__("FUN_003baf50");
    s32 ScriptHasPedHitMoveArea(CRunningScript* script) __asm__("FUN_003bb0b8");
    s32 ScriptIsPedInStayArea(CRunningScript* script) __asm__("FUN_003bb198");
    s32 ScriptIsPedOutsideStayArea(CRunningScript* script) __asm__("FUN_003bb280");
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
    extern s16 D_004883AC;
    extern void* D_00488C60;
    extern u8* D_00481960;
    extern f32 D_004CD144;
    extern void** D_004CD320;
    extern CPlayerInfo D_004E4910[];
    s32 FUN_00100ba0(void*, const CVectorPad*, const CVectorPad*, const CVectorPad*);
    s32 FUN_00101d30(void*, const CVectorPad*, const CVectorPad*, const CVectorPad*);
    void* FUN_001337f0(void*, s32, s32, s32);
    void FUN_00181f90(void*);
    void FUN_0018f8f8(void*);
    s32 FUN_00194858(f32, const CVectorPad*, s32, s16*, s32, void**, s32, s32, s32, s32, s32, s32);
    s32 FUN_00195380(f32, const CVectorPad*, s32, s16*, s32, void*, s32, s32, s32, s32, s32);
    s32 FUN_001a8100(s32);
    void FUN_001d0198(void*, void*, s32);
    void FUN_001d0970(void*, void*);
    void FUN_001eedf0(void*, s32);
    void FUN_001effb0(void*);
    void FUN_001f0d68(void*, void*, s32, s32, s32);
    void FUN_001f0e48(void*);
    void FUN_001f13d0(void*);
    s32 FUN_001fda78(void*);
    void FUN_00200238(void*, s32);
    void FUN_00202208(void*);
    void FUN_00203a70(void*, s32);
    void FUN_00203a98(void*, s32);
    void FUN_00203ba0(void*, s32);
    void FUN_00203e30(void*);
    void FUN_00203e90(f32, void*, const CVectorPad*);
    void FUN_00204038(f32, void*, void*);
    void FUN_00205a68(void*, const void*, s32);
    void FUN_00205c20(void*, void*, s32);
    void FUN_00206568(void*, s32);
    void FUN_0020b460(void*, void*, s32);
    void FUN_0020ed50(void*, s32, s32*, s32, s32);
    void FUN_00210720(void*);
    CAnimBlendAssociation* FUN_00215868(f32, void*, s32, s32, s32);
    CAnimBlendAssociation* FUN_002159a8(void*, s32, s32);
    s32 FUN_00218758(void*);
    void FUN_002189e0(CVectorPad*, void*);
    CPed* FUN_00218a48(void*);
    CEntity* FUN_00218b38(void*);
    void FUN_00218bc8(CVectorPad*, void*);
    void FUN_00219018(f32, void*);
    void FUN_00219340(void*, s32);
    void FUN_002195d8(void*, void*);
    s32 FUN_00219cb8(void*, s32);
    void FUN_002201a0(void*, void*);
    CVehicle* FUN_0024a2d0(void);
    s32 FUN_00268880(f32, CPathFind*, const CVectorPad*, s32, s32, s32, s32, s32, s32);
    void FUN_0027bca8(void*, void*);
    s32 FUN_002861d0(void*);
    s32 FUN_002cea70(CWeapon*);
    void FUN_00300818(void*, void*, s32, s32);
    void FUN_003017e0(void*, void*, s32, s32);
    void FUN_003021c0(void*);
    void FUN_00302430(void*, void*);
    void FUN_003028b8(void*, void*, s32);
    void FUN_00303800(CVectorPad*, void*, s32, void*);
    s32 FUN_00307900(void*, CVectorPad*, CVectorPad*);
    void FUN_0030a700(void*);
    s32 FUN_0030c984(f32);
    void FUN_00327478(void*, void*, void*);
    void* FUN_00335298(void*, s32, s32);
    void FUN_00368260(void*, CVectorPad*, CVectorPad*);
    s8 FUN_00369258(f32, f32);
    s32 FUN_00392cb0(void*);
    s32 FUN_00392da0(f32, void*);
    void FUN_00392f10(void*);
    CScriptPathVec FUN_003ab978(s16);
    void FUN_003bb4e0(CPed*, s32);
    s32 FUN_003c4318(void*);
    void* FUN_003e68e0(s32);
    s32 FUN_003e9418(void*, void*);
    s32 FUN_003e9520(void*, void*);
    s32 FUN_003e9878(void*);
    s32 FUN_003e9930(void*, void*);
    s32 FUN_003e9ad8(void*, s32);
    s32 FUN_003f39f0(void*);
    CVehicle* FUN_003fe2f0(void*, void*);
    void* FUN_003fe718(void);
    void FUN_003ffee8(void*, void*, void*, s32);
    void FUN_003ffff8(void*, void*, void*);
    void FUN_00400120(void*, void*, void*);
    s32 FUN_00400248(void*, void*, void*);
    void FUN_0040f810(f32, CVectorPad*, void*);
    void FUN_0042a9d8(void*, CVectorPad*);
    s32 FUN_0042b050(void*);
    s32 FUN_00432888(CVectorPad*, s32*);
    void FUN_0043b370(void*);
    void FUN_0043b558(void*);
    f32 FUN_0044a0e0(f32);
    f32 FUN_0044a2d0(f32);
    f32 FUN_0044a448(f32);
    f32 FUN_0044a548(f32);
    f32 FUN_0044a648(f32, f32);
    void FUN_00472688(f32, f32, f32, void*);
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void ResetGameForRestart(void) {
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
s32 ScriptSetPedStayInArea(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 6, D_0050DEF8);
    CPed* ped = static_cast<CPed*>(FUN_00471788(D_00487A94, D_0050DEF8[0].i));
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
    ped->bMoveAreaFlag = (D_0050DEF8[5].i != 0);
    if (xMin == 0.0f && yMin == 0.0f && xMax == 0.0f && yMax == 0.0f) {
        ped->bStayInArea = false;
    } else {
        ped->bStayInArea = true;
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
s32 ScriptHasPedHitMoveArea(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    CPed* ped = static_cast<CPed*>(FUN_00471788(D_00487A94, D_0050DEF8[0].i));
    script->UpdateCompareFlag(ped != NULL && ped->bHitMoveArea != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb0b8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (beql/movn vs beqz/xori diff in UpdateCompareFlag only)
s32 ScriptIsPedInStayArea(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    CPed* ped = static_cast<CPed*>(FUN_00471788(D_00487A94, D_0050DEF8[0].i));
    script->UpdateCompareFlag(ped != NULL && ped->bStayInArea != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb198);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 ScriptIsPedOutsideStayArea(CRunningScript* script) {
    FUN_00254b90(script, &script->m_nIp, 1, D_0050DEF8);
    CPed* ped = static_cast<CPed*>(FUN_00471788(D_00487A94, D_0050DEF8[0].i));
    bool outsideArea = false;
    if (ped != NULL && ped->bStayInArea != 0) {
        if (ped->m_fAreaMaxX < ped->m_matrix.pos.x ||
            ped->m_matrix.pos.x < ped->m_fAreaMinX ||
            ped->m_fAreaMaxY < ped->m_matrix.pos.y ||
            ped->m_matrix.pos.y < ped->m_fAreaMinY) {
            outsideArea = true;
        }
    }
    script->UpdateCompareFlag(outsideArea);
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
void CPed::SetStoredObjective() {
    if (m_prevObjective != m_objective) {
        switch (m_objective) {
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
            m_prevObjective = m_objective;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bb408);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (jump table in rodata.rodata.s)
void CPed::ForceStoredObjective(s32 objective) {
    if (objective == 0x11 || objective == 0x12) {
        switch (m_objective) {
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
    m_prevObjective = m_objective;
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
                this->SetStoredObjective();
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
    CEntity* pEntity = static_cast<CEntity*>(entity);
    CPed* pPed = static_cast<CPed*>(entity);
    CVehicle* pVehicle = static_cast<CVehicle*>(entity);

    if (m_nPedState == 0x39 || m_nPedState == 0x3A || m_nPedState == 0x20) {
        return;
    }
    if ((GetPedHostInfo()->m_nFlags >> 9) & 1) {
        return;
    }
    if (m_prevObjective == newObj && newObj != 0) {
        return;
    }
    if (pPed == this) {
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
            if (m_pedInObjective == pEntity) {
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
            if (m_pedInObjective == pEntity) {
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
            if (m_carInObjective == pVehicle) {
                return;
            }
            if (newObj == 0x22 && (m_nPedFlags & 0x200000000000ULL) != 0) {
                return;
            }
            break;
        case 0x15:
            if (m_pPointGunAt == pEntity) {
                return;
            }
            break;
        case 0x1D:
            if (m_leader == pPed) {
                return;
            }
            break;
        case 0x2E:
            if (m_pedInObjective == pEntity) {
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
                ForceStoredObjective(newObj);
            } else {
                SetStoredObjective();
            }
        }
        m_objective = newObj;
    }

    switch (newObj) {
    case 2:
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        FUN_00201ef0(this);
        FUN_00203a08(this, m_pedInObjective);
        break;
    case 7:
        FUN_003bb3d8(this, reinterpret_cast<s32>(entity));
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
        m_pSeekTarget = pEntity;
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        m_pSeekTarget = pEntity;
        if (entity != NULL) {
            FUN_0036d480(pEntity, &m_pSeekTarget);
        }
        if (FUN_0020c310(this) == 0 && GetPedHostInfo()->m_pTarget != NULL &&
            GetPedHostInfo()->m_pTarget->IsPed()) {
            CPed* pTargetPed = static_cast<CPed*>(GetPedHostInfo()->m_pTarget);
            if (pTargetPed->m_nPedState == 0x3A || pTargetPed->m_nPedState == 0x39) {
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
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        break;
    }
    case 0x0F:
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        m_pedFormation = 1;
        break;
    case 0x10:
    case 0x26:
    case 0x29:
        FUN_00219688(this, reinterpret_cast<s32>(entity));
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
        if ((pVehicle->m_vehType == 1 || pVehicle->m_vehType == 2) &&
            m_pCurrentPhysSurface != pVehicle && FUN_0020c310(this) == 0) {
            RestorePreviousObjective();
            break;
        }
        // fall through
    case 0x16:
    case 0x1F:
    case 0x22: {
        FUN_00219688(this, reinterpret_cast<s32>(entity));
        FUN_00218478(this, m_carInObjective);
        CVectorPad zero(0.0f, 0.0f, 0.0f);
        FUN_00218500(this, &zero);
        if (newObj == 0x1F) {
            m_objectiveTimer = D_004CD104 + 10000;
        } else if (m_objective == 0x11 && CharCreatedBy == 2 &&
                   (m_carInObjective->m_nEntityStatus == 13 ||
                    *reinterpret_cast<u16*>(FUN_002852a8(D_004CD128) + 0x96) != 0)) {
            FUN_003bb3d8(this, 14000);
        } else {
            m_objectiveTimer = 0;
        }
        break;
    }
    case 0x15:
        SetWeaponLockOnTarget(pEntity);
        break;
    case 0x1D:
        FUN_00211868(this, entity);
        RestorePreviousObjective();
        break;
    case 0x2E:
    case 0x33:
        FUN_00219078(this, reinterpret_cast<s32>(entity));
        if (m_pedInObjective != NULL) {
            FUN_0036d480(m_pedInObjective, &m_pedInObjective);
        }
        break;
    default:
        break;
    }
}

extern "C" void FUN_003bb670(void* ped, s32 newObj, void* entity) {
    static_cast<CPed*>(ped)->SetObjective(newObj, entity);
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
            this->SetStoredObjective();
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
                    static_cast<CPed*>(ped)->SetStoredObjective();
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
            this->SetStoredObjective();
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
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc778);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (v0 vs a2 register diff at 0x480 load only)
void CPed::RestorePreviousObjective() {
    if (m_objective == 0) {
        return;
    }
    if (m_objective != 0x10 && m_objective != 0x12 &&
        m_objective != 0x11 && m_nPedState != 0x3B) {
        FUN_00219078(this, 0);
    }
    if (m_objective == 7) {
        m_objective = 0;
        if (m_pMyVehicle != NULL) {
            FUN_003bb670(this, 0x10);
        }
    } else {
        m_objective = m_prevObjective;
        m_prevObjective = 0;
    }
    m_nPedFlags0 &= ~0x8000000000ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc8f8);
#endif

static inline f32 AbsF(f32 x) {
    return x < 0.0f ? -x : x;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CPed::ProcessObjective() {
    if ((m_nPedFlags & 0x8ULL) != 0) {
        if (FUN_001fd9e0(this) || m_nPedState == 0x37) {
            ClearObjective();
            m_nPedFlags &= ~0x8ULL;
        }
    }

    FUN_00181f90(this);

    if (m_objective == 0 && (m_nPedState != 0x25 || m_leader != NULL)) {
        return;
    }

    if (!FUN_001fd9e0(this) &&
        m_nPedState != 0x37 && m_nPedState != 0x33 && m_nPedState != 0x32) {
        return;
    }

    CVectorPad curPos;
    if (FUN_00219d50(this)) {
        if (m_pMyVehicle != NULL) {
            curPos = m_pMyVehicle->GetPosition();
        } else {
            if (m_objective == 0x11 || m_objective == 0x12) {
                FUN_003021c0(this);
            }
            FUN_00219cb8(this, 0);
            return;
        }
    } else {
        curPos = GetPosition();
    }

    CVectorPad diffToTarget;
    if (m_pedInObjective != NULL) {
        CVectorPad targetPos;
        if (FUN_00219d50(this) && m_pedInObjective->m_nPedState != 0x3C &&
            m_pedInObjective->m_pMyVehicle != NULL) {
            targetPos = m_pedInObjective->m_pMyVehicle->GetPosition();
        } else {
            targetPos = m_pedInObjective->GetPosition();
        }
        diffToTarget = targetPos - curPos;
    } else if (m_carInObjective != NULL) {
        CVectorPad carPos = m_carInObjective->GetPosition();
        diffToTarget = carPos - curPos;
    }

    switch (m_objective) {
    case 1:
        if (m_nPedState != 0x37) {
            m_objective = 0;
            break;
        }
        FUN_00201ef0(this);
        if (m_attractor == NULL) {
            m_objective = 0;
            SetMoveState(1);
            break;
        }
        if (m_objectiveTimer != 0 && m_objectiveTimer < D_004CD104) {
            FUN_00400120(FUN_003fe718(), this, m_attractor);
            m_objectiveTimer = 0;
        }
        break;

    case 2:
        if (m_pedInObjective == NULL) {
            m_objective = 0;
            u32 r = FUN_00408058();
            s32 dir = static_cast<s8>(static_cast<s32>(FUN_00443bc8(static_cast<u64>(r), 8)));
            FUN_00206568(this, dir);
        } else if (m_pedInObjective->m_nPedType == 6 && m_pedInObjective->m_nPedState == 0x3A) {
            m_objective = 0;
            u32 r = FUN_00408058();
            s32 dir = static_cast<s8>(static_cast<s32>(FUN_00443bc8(static_cast<u64>(r), 8)));
            FUN_00206568(this, dir);
            FUN_00219078(this, 0);
        }
        break;

    case 3:
        if (m_leaveCarTimer < D_004CD104) {
            if (FUN_00219d50(this)) {
                if (m_pMyVehicle != NULL) {
                    FUN_003bb670(this, 0x10, m_pMyVehicle);
                    m_nPedFlags0 |= 0x8000000000ULL;
                    break;
                }
            }
            if (m_nPedState != 8) {
                CVectorPad pos = GetPosition();
                FUN_00205a68(this, &pos, 10000);
                m_nPedFlags0 |= 0x40000000ULL;
                FUN_00218750(this);
            }
        }
        break;

    case 4: {
        CVectorPad guardDiff = m_vecSpotToGuard - GetPosition();
        if (m_pedInObjective != NULL) {
            FUN_001f0d68(this, m_pedInObjective, 1, 0, 0);
            if (m_pedInObjective != NULL) {
                m_pSeekTarget = m_pedInObjective;
                FUN_0036d480(m_pedInObjective, &m_pSeekTarget);
            } else {
                m_pSeekTarget = NULL;
            }
            FUN_00203e30(this);
        }
        if (2.0f * m_radiusToGuard < guardDiff.MagnitudeSqr()) {
            FUN_00203e90(m_radiusToGuard, this, &m_vecSpotToGuard);
        } else if (m_pedInObjective == NULL || m_pedInObjective->m_nPedState == 0x3A) {
            if (m_lookTimer < D_004CD104) {
                FUN_001effb0(this);
                u32 rnd = FUN_00408058();
                s32 delta = static_cast<s32>(FUN_00443bc8(static_cast<u64>(rnd), 1000));
                FUN_00203a70(this, delta + 500);
                if (rnd == 0x100000 ||
                    (rnd == 0x800000 && FUN_00218b38(this) != NULL) ||
                    FUN_00218b38(this) != NULL) {
                    if (FUN_00218b38(this)->IsPed()) {
                        FUN_003bb670(this, 8, FUN_00218b38(this));
                    }
                }
            }
        } else if (m_radiusToGuard < guardDiff.MagnitudeSqr()) {
            FUN_00203e90(m_radiusToGuard, this, &m_vecSpotToGuard);
        } else {
            FUN_00201ef0(this);
        }
        break;
    }

    case 6:
        if (!FUN_00219d50(this)) {
            m_objective = 0;
            break;
        }
        // fall through
    case 7:
        SetPedState(0x37);
        break;

    case 9:
        if (m_pedInObjective == NULL) {
            FUN_001f0e48(this);
            m_nPedFlags0 |= 0x8000000000ULL;
            break;
        }
        if (m_pedInObjective->IsPlayer() && CharCreatedBy != 2 && m_nPedType != 6) {
            CPed* player = static_cast<CPed*>(FUN_0024a430());
            if (player->m_nCurrentCops != 0 && (m_nPedFlags0 & 0x20000000000ULL) == 0) {
                FUN_003bb4e0(this, 3);
                break;
            }
        }
        if (FUN_00219d50(this) && m_pMyVehicle != NULL) {
            if (diffToTarget.MagnitudeSqr() < 20.0f) {
                if (m_pMyVehicle->m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.0004f) {
                    if (FUN_00219d50(m_pedInObjective)) {
                        if (!FUN_00219d50(m_pedInObjective)) {
                            break;
                        }
                        if (!FUN_003e9ad8(m_pedInObjective->m_pMyVehicle, 0)) {
                            break;
                        }
                    }
                    m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                    m_pMyVehicle->AutoPilot.m_nCarMission = 0;
                    FUN_003bb670(this, 0x10, m_pMyVehicle);
                    break;
                }
            }
            if (m_pMyVehicle->m_pDriver != this ? m_pMyVehicle->AutoPilot.m_nCarMission == 1 :
                (m_pMyVehicle->AutoPilot.m_nCarMission == 0 || m_pMyVehicle->AutoPilot.m_nCarMission == 1)) {
                if (m_pMyVehicle->m_nGettingInDoorFlags == 0) {
                    m_pMyVehicle->m_nEntityStatus = 3;
                    if (m_nPedType == 6) {
                        tHandlingData* hd = static_cast<tHandlingData*>(m_pMyVehicle->m_pHandlingData);
                        s32 wanted = D_004E4910[D_004CD128].m_pPed->m_nWantedLevel;
                        m_pMyVehicle->AutoPilot.m_nCruiseSpeed =
                            static_cast<u8>(static_cast<s32>(hd->m_fMaxCruiseVelocity * ((wanted * 0.1f + 0.6f) * 60.0f)));
                        m_pMyVehicle->AutoPilot.m_nCarMission = static_cast<u8>(FUN_0042b050(m_pMyVehicle));
                    } else {
                        tHandlingData* hd = static_cast<tHandlingData*>(m_pMyVehicle->m_pHandlingData);
                        m_pMyVehicle->AutoPilot.m_nCruiseSpeed =
                            static_cast<u8>(static_cast<s32>(hd->m_fMaxCruiseVelocity * 48.0f));
                        m_pMyVehicle->AutoPilot.m_nCarMission = 2;
                    }
                    m_pMyVehicle->AutoPilot.m_nDrivingStyle = 2;
                }
            }
            break;
        }
        if (diffToTarget.MagnitudeSqr() > 50.0f &&
            (m_nPedFlags0 & 0x20000000000ULL) == 0 && m_attachedTo == NULL) {
            if (m_pMyVehicle != NULL) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                FUN_003bb670(this, 0x12, m_pMyVehicle);
                m_nPedFlags0 |= 0x4000ULL;
            } else {
                CVectorPad myPos = GetPosition();
                void* objects[6];
                s16 numObjects = 0;
                FUN_00194858(15.0f, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
                f32 bestDist = 3600.0f;
                CVehicle* bestCar = NULL;
                for (s32 i = 0; i < numObjects; i++) {
                    CVehicle* car = static_cast<CVehicle*>(objects[i]);
                    CVectorPad d = car->GetPosition() - myPos;
                    f32 distSqr = d.MagnitudeSqr();
                    if (distSqr < bestDist && car != m_pedInObjective->m_pMyVehicle &&
                        FUN_003e9930(car, this) && car->m_fHealth > 250.0f &&
                        car->m_nEntityStatus != 5) {
                        bestCar = car;
                        bestDist = distSqr;
                    }
                }
                SetMyVehicle(bestCar);
                if (m_pMyVehicle != NULL) {
                    m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                    FUN_003bb670(this, 0x12, m_pMyVehicle);
                    m_nPedFlags0 |= 0x4000ULL;
                } else if (!GetIsOnScreen()) {
                    CVectorPad checkPos = myPos;
                    s32 nodeIdx = FUN_00268880(20.0f, D_00487490, &checkPos, 0, 0, 0, 0, 0, 0);
                    if (nodeIdx >= 0) {
                        CPathNode& node = D_00487490->m_pathNodes[nodeIdx];
                        CVectorPad nodePos = node.GetPos();
                        s16 hitCount = 0;
                        FUN_00195380(10.0f, &nodePos, 1, &hitCount, 2, NULL, 0, 0, 1, 1, 0);
                        if (hitCount == 0) {
                            CVectorPad zonePos = myPos;
                            CVectorPad dummyZone;
                            FUN_00368260(D_00488C60, &zonePos, &dummyZone);
                            s32 randVal;
                            s32 modelId = FUN_00432888(&dummyZone, &randVal);
                            CVehicle* spawnedVeh = NULL;
                            if (modelId != -1) {
                                if (FUN_001a8100(modelId)) {
                                    void* mem = FUN_003e68e0(0x6C0);
                                    spawnedVeh = static_cast<CVehicle*>(FUN_00335298(mem, modelId, 1));
                                } else {
                                    void* mem = FUN_003e68e0(0x820);
                                    spawnedVeh = static_cast<CVehicle*>(FUN_001337f0(mem, modelId, 1, 1));
                                }
                            }
                            if (spawnedVeh != NULL) {
                                CVectorPad spawnPos = node.GetPos();
                                CVectorPad offset(0.0f, 0.0f, 4.0f);
                                CVectorPad finalPos = spawnPos + offset;
                                spawnedVeh->SetPosn(finalPos.x, finalPos.y, finalPos.z);
                                spawnedVeh->m_matrix.SetRotate(0.0f, 0.0f, 3.4906588f);
                                spawnedVeh->m_matrix.pos = finalPos;
                                spawnedVeh->m_nEntityStatus = 4;
                                spawnedVeh->m_nCreatedBy = 1;
                                FUN_0018f8f8(spawnedVeh);
                                SetMyVehicle(spawnedVeh);
                                if (m_pMyVehicle != NULL) {
                                    m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                                    FUN_003bb670(this, 0x12, m_pMyVehicle);
                                    m_nPedFlags0 |= 0x4000ULL;
                                }
                            }
                        }
                    }
                }
            }
            if (m_pMyVehicle != NULL) {
                break;
            }
        }
        // fall through
    case 8: {
        if (m_objective == 8 && FUN_00219d50(this) && m_pMyVehicle != NULL) {
            FUN_003bb670(this, 0x10, m_pMyVehicle);
            break;
        }
        if (m_pedInObjective == NULL || m_pedInObjective->m_nPedState == 0x3A ||
            m_pedInObjective->m_nPedState == 0x39) {
            m_nPedFlags0 |= 0x8000000000ULL;
            FUN_001f0e48(this);
        } else {
            s32 attackStatus;
            if (FUN_002cea70(GetWeapon())) {
                attackStatus = FUN_00101d30(this, &curPos, &GetPosition(), &diffToTarget);
            } else {
                attackStatus = FUN_00100ba0(this, &curPos, &GetPosition(), &diffToTarget);
            }
            if (attackStatus == 2) {
                SetMoveAnim(0);
                return;
            }
        }
        SetMoveAnim(0);
        return;
    }

    case 10:
    case 11:
        if (FUN_00219d50(this)) {
            if (m_pMyVehicle != NULL) {
                if (m_nPedState != 0x37) {
                    break;
                }
                FUN_003bb670(this, 0x10, m_pMyVehicle);
                break;
            }
        }
        if (m_nPedState != 9) {
            CPedHostInfo* hostInfo = GetPedHostInfo();
            s32 idx = ((s32 (*)(CPedHostInfo*))hostInfo->m_vtable[2])(hostInfo);
            u64 flags = *(u64*)(*(u8**)(D_00481960 + 8) + idx * 0x40 + 0x28);
            if (((flags >> 34) & 1) == 0) {
                if (m_objective == 11) {
                    FUN_00205c20(this, m_pedInObjective, 0);
                } else {
                    FUN_00205c20(this, m_pedInObjective, 6000);
                }
                m_nPedFlags0 |= 0x40000000ULL;
                FUN_00218750(this);
                if (m_pedStats == D_004CD320[0xA4 / 4]) {
                    m_nPedFlags |= 0x1000000000ULL;
                }
            }
        }
        break;

    case 12:
    case 13:
    case 14: {
        if (m_pedInObjective == NULL) {
            FUN_003bb4e0(this, 0);
            break;
        }
        f32 dist = diffToTarget.Magnitude();
        f32 stopDist = FUN_00219d50(this) ? 3.0f : 2.0f;
        if (m_objective == 14) {
            stopDist = 1.0f;
        }
        if (m_nPedStateTimer < D_004CD104) {
            if (stopDist < dist) {
                FUN_00204038(stopDist, this, m_pedInObjective);
                if (dist < 5.0f) {
                    if (m_leader != NULL && m_leader->m_nMoveState != 1 &&
                        m_leader->m_nMoveState != 0) {
                        if (m_leader->IsPlayer()) {
                            if (dist < 3.0f || (static_cast<CPed*>(FUN_0024a430()))->m_fMoveSpeed < 1.3f) {
                                SetMoveState(2);
                            } else {
                                SetMoveState(4);
                            }
                        } else {
                            SetMoveState(m_leader->m_nMoveState);
                        }
                    } else if (dist > 3.0f) {
                        SetMoveState(4);
                    } else {
                        SetMoveState(2);
                    }
                } else if (m_leader != NULL && m_leader->m_nMoveState == 5) {
                    SetMoveState(5);
                } else {
                    SetMoveState(4);
                }
            } else {
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
                if (m_nPedState != 0x10) {
                    CPedHostInfo* host = GetPedHostInfo();
                    if (host->m_pTarget == NULL) {
                        FUN_00201ef0(this);
                        if (m_pSeekTarget != NULL) {
                            FUN_0036d4f8(m_pSeekTarget, &m_pSeekTarget);
                        }
                        m_pSeekTarget = m_pedInObjective;
                        if (m_pedInObjective != NULL) {
                            FUN_0036d480(m_pedInObjective, &m_pSeekTarget);
                        }
                        FUN_00203e30(this);
                    }
                }
                if (dist <= 2.0f) {
                    SetMoveState(1);
                } else {
                    SetMoveState(m_pedInObjective->m_nMoveState);
                }
                if (m_objective == 14) {
                    FUN_00174a90(this, 0x85);
                    FUN_00174a90(m_pedInObjective, 0x7D);
                    m_leaveCarTimer = D_004CD104 + 3000;
                    m_pedInObjective->m_leaveCarTimer = D_004CD104 + 3000;
                    FUN_003bb4e0(this, 0x2F);
                    FUN_003bb4e0(m_pedInObjective, 0x2F);
                    f32 dx = GetPosition().x - m_pedInObjective->GetPosition().x;
                    f32 dy = GetPosition().y - m_pedInObjective->GetPosition().y;
                    m_nPathDir = static_cast<u8>(FUN_00369258(dx, dy));
                    m_pedInObjective->m_nPathDir = static_cast<u8>(FUN_00369258(-dx, -dy));
                }
            }
            if (m_objective == 13 && m_nMoveState >= 2) {
                SetMoveState(2);
            }
        }
        break;
    }

    case 15: {
        if (m_pedInObjective == NULL) {
            FUN_003bb4e0(this, 0);
            break;
        }
        CVectorPad formPos;
        FUN_0040f810(1.0f, &formPos, this);
        CVectorPad formDiff = formPos - curPos;
        FUN_00203e90(1.0f, this, &formPos);
        if (formDiff.MagnitudeSqr() > 3.0f) {
            FUN_00203e90(1.0f, this, &formPos);
            SetMoveState(4);
        } else {
            FUN_00203e90(1.0f, this, &formPos);
            if (m_pedInObjective != NULL && m_pedInObjective->m_nMoveState != 1) {
                SetMoveState(m_pedInObjective->m_nMoveState);
            }
        }
        break;
    }

    case 41:
        if (!FUN_00219d50(this)) {
            if (m_nPedState != 9 && m_carInObjective != NULL) {
                RestorePreviousObjective();
                FUN_00205c20(this, m_carInObjective, 6000);
            }
            break;
        }
        // fall through
    case 16: {
        if (m_leaveCarTimer < D_004CD104) {
            bool bLeave = false;
            bool bClear = false;
            if (FUN_0024a430() == this) {
                if (!FUN_00219d50(this) || m_pMyVehicle == NULL) {
                    bClear = true;
                } else if (!FUN_002861d0(FUN_002852a8(0))) {
                    bLeave = true;
                } else if (m_pMyVehicle->m_pDriver == this) {
                    bClear = true;
                } else {
                    bLeave = !FUN_003e9418(m_pMyVehicle, this);
                    bClear = !bLeave;
                }
            } else if (!FUN_00219d50(this)) {
                bClear = true;
            } else if (m_pMyVehicle == NULL) {
                bClear = true;
            } else if (m_nPedType != 6) {
                bLeave = true;
            } else if (m_pMyVehicle->m_vehType == 1) {
                bLeave = true;
            } else if (m_pMyVehicle->m_vecFrictionMoveSpeed.MagnitudeSqr2D() < 0.000025f) {
                bLeave = true;
            } else {
                bClear = true;
            }

            if (bLeave) {
                if (m_nPedState != 0x3F && m_nPedState != 0x3C && m_nPedState != 0x35) {
                    if (m_pMyVehicle->m_vehType == 1) {
                        FUN_00302430(this, m_pMyVehicle);
                    } else {
                        FUN_003028b8(this, m_pMyVehicle, 0);
                    }
                }
            } else if (bClear) {
                RestorePreviousObjective();
            }
        }
        if (FUN_00255da8() != 0 && FUN_0024a2d0() != NULL &&
            FUN_003e9418(FUN_0024a2d0(), this) != 0 && m_leaveCarTimer != 0) {
            m_leaveCarTimer = 0;
        }
        break;
    }

    case 17:
        if (m_nPedState == 0x11) {
            break;
        }
        if (m_carInObjective == NULL) {
            if (FUN_00219d50(this)) {
                if (m_pMyVehicle != m_carInObjective) {
                    FUN_003028b8(this, m_pMyVehicle, 0);
                }
            } else if (m_nPedState != 0x11) {
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            }
            break;
        }
        if (!FUN_00219d50(this)) {
            if (FUN_003f39f0(m_carInObjective) >= m_carInObjective->m_nMaxPassengers) {
                RestorePreviousObjective();
                FUN_00392f10(this);
                if (FUN_001fd9e0(this)) {
                    SetMyVehicle(NULL);
                }
                break;
            }
        }
        if (m_prevObjective == 0x20) {
            if (((static_cast<CAutomobile*>(m_carInObjective))->m_nAutomobileFlags & 0x80000000000ULL) == 0) {
                RestorePreviousObjective();
                ClearObjective();
                FUN_00206568(this, FUN_00408058() & 7);
                m_nPedFlags0 &= ~0x4000ULL;
                break;
            }
        }
        if (m_objectiveTimer != 0 && D_004CD104 < m_objectiveTimer) {
            goto enter_car_as_driver;
        }
        if (m_nPedState == 0x3D) {
            m_objectiveTimer = 0;
            goto enter_car_as_driver;
        }
        if (m_nPedState == 0x3B) {
            m_objectiveTimer = 0;
            goto enter_car_as_driver;
        }
        {
            bool bFoundDoor = false;
            if ((m_nPedFlags & 0x1000000000000ULL) == 0 &&
                FUN_003f3968(m_carInObjective, 0) == NULL &&
                (m_carInObjective->m_nGettingInDoorFlags & 4) == 0) {
                m_vehDoor = 8;
                bFoundDoor = true;
            } else if ((m_nPedFlags & 0x2000000000000ULL) == 0) {
                if (FUN_003f3968(m_carInObjective, 1) == NULL &&
                    (m_carInObjective->m_nGettingInDoorFlags & 2) == 0) {
                    m_vehDoor = 0xB;
                    bFoundDoor = true;
                } else if (FUN_003f3968(m_carInObjective, 2) == NULL &&
                           (m_carInObjective->m_nGettingInDoorFlags & 8) == 0) {
                    m_vehDoor = 9;
                    bFoundDoor = true;
                }
            }
            for (s32 seat = 2; seat < m_carInObjective->m_nMaxPassengers; seat++) {
                if (FUN_003f3968(m_carInObjective, seat) == NULL &&
                    (m_carInObjective->m_nGettingInDoorFlags & 4) == 0) {
                    m_vehDoor = 8;
                    bFoundDoor = true;
                }
            }
            if (bFoundDoor) {
                CVectorPad doorPos;
                FUN_00303800(&doorPos, m_carInObjective, m_vehDoor, this);
                SetPosn(doorPos.x, doorPos.y, doorPos.z);
                FUN_003017e0(this, m_carInObjective, m_vehDoor, 0);
            }
        }
        m_objectiveTimer = 0;
        // fall through
    case 18:
    enter_car_as_driver:
        if (m_carInObjective == NULL || FUN_00219d50(this)) {
            if (FUN_00219d50(this)) {
                if (m_pMyVehicle != m_carInObjective) {
                    FUN_003028b8(this, m_pMyVehicle, 0);
                }
            } else if (m_nPedState != 0x11) {
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            }
            break;
        }
        if (m_carInObjective->m_nFlags1_3 == 7) {
            break;
        }
        if (D_004CD104 < m_leaveCarTimer) {
            SetMoveState(1);
            break;
        }
        if (!FUN_001fd9e0(this)) {
            break;
        }
        if (m_nPedState == 0x11 || m_nPedState == 0x10 || m_nPedState == 0x16) {
            break;
        }
        if (m_prevObjective == 9) {
            if (diffToTarget.MagnitudeSqr() < 20.0f) {
                RestorePreviousObjective();
                FUN_00392f10(this);
                return;
            }
            if (m_objective == 0x12 && m_carInObjective->m_pDriver != NULL &&
                !IsPlayer() &&
                (static_cast<CPed*>(m_carInObjective->m_pDriver))->m_objective == m_prevObjective &&
                (static_cast<CPed*>(m_carInObjective->m_pDriver))->m_objective == 1) {
                // handled below
            } else if (m_objective == 0x12 && m_carInObjective->m_pDriver != NULL &&
                       !IsPlayer() &&
                       (static_cast<CPed*>(m_carInObjective->m_pDriver))->m_objective == m_prevObjective) {
                FUN_003bb670(this, 0x11, m_carInObjective);
                m_carInObjective->m_nFlags260 &= ~0x1000000000000000ULL;
            }
        } else if (m_carInObjective != NULL && m_carInObjective->m_pDriver != NULL &&
                   m_objective != 0x11) {
            CPed* drv = static_cast<CPed*>(m_carInObjective->m_pDriver);
            if (drv->m_nPedType == m_nPedType &&
                (CharCreatedBy != 2 || drv->CharCreatedBy != 1)) {
                FUN_003bb670(this, 0x11, m_carInObjective);
                m_carInObjective->m_nFlags260 &= ~0x1000000000000000ULL;
            }
        }
        if (FUN_003e9878(m_carInObjective) && m_carInObjective->m_vehType != 6) {
            RestorePreviousObjective();
            FUN_00392f10(this);
            return;
        }
        if (m_carInObjective->m_vehType == 1) {
            if (m_nPedState != 0x19 && m_nPedState != 0x18) {
                FUN_0030a700(this);
            }
        } else if (m_nPedState != 0x18) {
            FUN_0020b460(this, m_carInObjective, 0);
        }
        if (m_nMoveState == 1 && (m_nPedFlags0 & 0x10000ULL) == 0) {
            SetMoveState(4);
        }
        if (m_carInObjective != NULL && m_carInObjective->m_fHealth > 0.0f) {
            CVectorPad d = m_carInObjective->GetPosition() - GetPosition();
            if (FUN_00219d50(this)) {
                break;
            }
            if (static_cast<f32>(D_004883AC) * 50.0f < d.MagnitudeSqr()) {
                if (m_carInObjective->m_pDriver == NULL &&
                    !FUN_003c4318(m_carInObjective) && !FUN_003c4318(this)) {
                    FUN_0027bca8(this, m_carInObjective);
                }
                if (CharCreatedBy != 2 || m_prevObjective == 9 ||
                    (IsPlayer() && *(u16*)(FUN_002852a8(0) + 0x96) == 0)) {
                    RestorePreviousObjective();
                    FUN_00392f10(this);
                    if (FUN_001fd9e0(this)) {
                        SetMyVehicle(NULL);
                    }
                    break;
                }
                FUN_00201ef0(this);
                SetMoveState(1);
                break;
            }
        } else {
            if (FUN_00219d50(this)) {
                break;
            }
        }
        RestorePreviousObjective();
        FUN_00392f10(this);
        if (FUN_001fd9e0(this)) {
            SetMyVehicle(NULL);
        }
        break;

    case 21:
        if (m_pPointGunAt != NULL && m_nPedState != 0x10) {
            FUN_001d0970(this, m_pPointGunAt);
        }
        break;

    case 22: {
        if (m_carInObjective == NULL) {
            FUN_001f0e48(this);
            m_nPedFlags0 |= 0x8000000000ULL;
            break;
        }
        if (GetPedHostInfo()->m_pTarget != NULL) {
            break;
        }
        f32 dist = diffToTarget.Magnitude();
        CWeaponInfo* weapInfo = FUN_00407120(GetWeapon()->m_eWeaponType);
        f32 range = weapInfo->m_fRange;
        if (m_carInObjective != NULL) {
            m_pSeekTarget = m_carInObjective;
            FUN_0036d480(m_carInObjective, &m_pSeekTarget);
        } else {
            m_pSeekTarget = NULL;
        }
        FUN_00218478(this, m_carInObjective);
        FUN_00203e30(this);
        if (range <= dist) {
            m_nPedFlags0 &= ~0x20000000000ULL;
        }
        if (weapInfo->m_eWeaponFire == 0 || m_carInObjective->m_fHealth <= 0.0f ||
            m_carInObjective->m_fHealth <= 250.0f) {
            FUN_001f0e48(this);
            m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            m_nPedFlags0 &= ~0x20000000000ULL;
            break;
        }
        if (m_attackTimer < D_004CD104) {
            if (dist < range) {
                CVectorPad rayStart;
                rayStart.x = m_matrix.right.x * 0.5f + m_matrix.up.x * 0.0f + m_matrix.at.x * 0.6f + m_matrix.pos.x;
                rayStart.y = m_matrix.right.y * 0.5f + m_matrix.up.y * 0.0f + m_matrix.at.y * 0.6f + m_matrix.pos.y;
                rayStart.z = m_matrix.right.z * 0.5f + m_matrix.up.z * 0.0f + m_matrix.at.z * 0.6f + m_matrix.pos.z;
                CVectorPad carPos = m_carInObjective->GetPosition();
                CVectorPad rayDir = carPos - rayStart;
                f32 len = rayDir.Magnitude();
                f32 scale = 1.5f / len;
                CVectorPad raySegStart = rayStart + rayDir * scale;
                CColPoint colPoint;
                CEntity* hitEntity = NULL;
                D_004CD180 = 1;
                FUN_001908c0(&raySegStart, &carPos, &colPoint, &hitEntity, 1, 1, 1, 1, 0, 1, 0, 0, 0);
                D_004CD180 = 0;
                if (hitEntity != m_carInObjective) {
                    FUN_001f0d68(this, m_carInObjective, 0, 0, 0);
                    FUN_00203e30(this);
                    break;
                }
                if (m_nPedState != 0x11) {
                    SetMoveState(1);
                    SetMoveAnim(0);
                    m_nPedFlags0 |= 0x20000000000ULL;
                    FUN_001d0970(this, m_carInObjective);
                    SetWeaponLockOnTarget(m_carInObjective);
                    s32 d = static_cast<s32>(FUN_00443bc8(static_cast<u64>(FUN_00408058()), 1500));
                    FUN_00203ba0(this, d + 500);
                }
                if (range > 10.0f && (m_nPedFlags0 & 0x20000000000ULL) == 0) {
                    s32 d = static_cast<s32>(FUN_00443bc8(static_cast<u64>(FUN_00408058()), 3000));
                    FUN_00203a98(this, d + 2000);
                } else {
                    s32 d = static_cast<s32>(FUN_00443bc8(static_cast<u64>(FUN_00408058()), 250));
                    FUN_00203a98(this, d + 50);
                }
                break;
            }
        }
        if (m_nPedState == 0x10 || (m_nPedFlags0 & 0x20000000000ULL) != 0) {
            break;
        }
        if (dist > 5.0f) {
            FUN_00204038(dist * 0.25f, this, m_carInObjective);
            SetMoveState(4);
        } else if (dist < AbsF(diffToTarget.x) || dist < AbsF(diffToTarget.y) ||
                   (diffToTarget.z > -1.0f && diffToTarget.z < 0.3f)) {
            FUN_00204038(3.0f, this, m_carInObjective);
            SetMoveState(4);
        } else {
            FUN_00201ef0(this);
        }
        break;
    }

    case 23:
        if (FUN_00219d50(this) == 1 && m_pMyVehicle != NULL) {
            FUN_0042a9d8(m_pMyVehicle, &m_nextRoutePointPos);
            FUN_0043b370(m_pMyVehicle);
            if (diffToTarget.MagnitudeSqr() < 400.0f) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                ForceStoredObjective(0x17);
                FUN_003bb670(this, 0x10, m_pMyVehicle);
            }
            break;
        }
        if (diffToTarget.MagnitudeSqr() > 50.0f) {
            if (m_pMyVehicle != NULL) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                break;
            }
            CVectorPad myPos = GetPosition();
            void* objects[6];
            s16 numObjects = 0;
            f32 bestDist = 3600.0f;
            CVehicle* bestVeh = NULL;
            FUN_00194858(25.0f, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
            for (s32 i = 0; i < numObjects; i++) {
                CVehicle* v = static_cast<CVehicle*>(objects[i]);
                f32 d = (v->GetPosition() - myPos).MagnitudeSqr();
                if (d < bestDist &&
                    (m_pedInObjective == NULL || m_pedInObjective->m_pMyVehicle != v)) {
                    bestVeh = v;
                    bestDist = d;
                }
            }
            SetMyVehicle(bestVeh);
            if (m_pMyVehicle != NULL) {
                m_pMyVehicle->AutoPilot.m_nCruiseSpeed = 0;
                FUN_003bb670(this, 0x12, m_pMyVehicle);
            }
            break;
        }
        // fall through
    case 39:
    case 40:
    case 43:
    case 44:
    case 45:
    case 53: {
        if (m_objective != 23) {
            if (m_objectiveTimer < D_004CD104) {
                if (m_attractor == NULL) {
                    m_objectiveTimer = 0;
                    return;
                }
                FUN_003ffee8(FUN_003fe718(), this, m_attractor, 0);
                return;
            }
            if ((m_nPedFlags0 & 0x40000000ULL) != 0) {
                FUN_002097b8(this);
            }
            diffToTarget = m_nextRoutePointPos - GetPosition();
            if (m_objective == 0x2D) {
                if (m_nMoveState == 4 && diffToTarget.MagnitudeSqr() < 4.0f) {
                    SetMoveState(2);
                    m_nPedFlags0 &= ~0x4000ULL;
                }
                if (D_004CD144 < 0.2f && m_attractor != NULL) {
                    FUN_003ffee8(FUN_003fe718(), this, m_attractor, 0);
                    return;
                }
            } else if (m_objective == 0x35) {
                if (m_nMoveState == 4 && diffToTarget.MagnitudeSqr() < 16.0f) {
                    SetMoveState(2);
                    m_nPedFlags0 &= ~0x4000ULL;
                }
                CVehicle* van = FUN_003fe2f0(FUN_003fe718(), m_attractor->m_pEffect);
                if (van != NULL) {
                    if (D_004CD110 * 0.05f < van->m_fDistanceTravelled ||
                        van->m_pDriver == NULL ||
                        !static_cast<CPed*>(van->m_pDriver)->IsPlayer() ||
                        (van->m_pDriver != NULL &&
                         ((static_cast<CPed*>(van->m_pDriver))->m_nPedState == 0x41 ||
                          (static_cast<CPed*>(van->m_pDriver))->m_nPedState == 0x3A)) ||
                        (van->m_nFlags268 & 0x200000ULL) == 0 ||
                        van->m_nEntityStatus == 5) {
                        FUN_003ffee8(FUN_003fe718(), this, m_attractor, 0);
                        return;
                    }
                }
            }
        }

        if (diffToTarget.MagnitudeSqr() <= m_distanceToCountSeekDone * m_distanceToCountSeekDone) {
            if ((m_nPedFlags & 0x4000ULL) == 0) {
                f32 diffHeading = m_fRotationCur - m_attractorHeading;
                f32 s = FUN_0044a2d0(diffHeading);
                if (s > 0.0f) {
                    f32 c = FUN_0044a0e0(diffHeading);
                    if (c > 0.0f) {
                        f32 v = s < -1.0f ? -1.0f : (s > 1.0f ? 1.0f : s);
                        m_attractorHeading = m_fRotationCur - FUN_0044a548(v);
                    } else {
                        f32 v = c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c);
                        m_attractorHeading = m_fRotationCur - FUN_0044a448(v);
                    }
                } else if (s <= 0.0f) {
                    f32 c = FUN_0044a0e0(diffHeading);
                    if (c > 0.0f) {
                        f32 v = s < -1.0f ? -1.0f : (s > 1.0f ? 1.0f : s);
                        m_attractorHeading = m_fRotationCur - FUN_0044a548(v);
                    } else {
                        f32 v = c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c);
                        m_attractorHeading = m_fRotationCur + FUN_0044a448(v);
                    }
                }
                m_nPedFlags = (m_nPedFlags | 0x4000ULL) & ~0x8000ULL;
                m_fRotationDest = m_attractorHeading;
                m_headingRate = 3.5f;
            }
            f32 angleDiff = m_fRotationCur - m_attractorHeading;
            if (AbsF(angleDiff) < m_acceptableHeadingOffset ||
                AbsF(angleDiff + 6.2831855f) < m_acceptableHeadingOffset ||
                AbsF(angleDiff - 6.2831855f) < m_acceptableHeadingOffset) {
                m_fRotationDest = m_fRotationCur;
                m_nPedFlags &= ~0x4000ULL;
                m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
                FUN_00210720(this);
                FUN_003ffff8(FUN_003fe718(), this, m_attractor);
                if (FUN_00400248(FUN_003fe718(), this, m_attractor)) {
                    switch (m_objective) {
                    case 0x27:
                        ClearObjective();
                        FUN_0020ed50(this, (m_nPedFlags & 0x8000ULL) ? 0x16 : 0x15, NULL, 0, 0);
                        return;
                    case 0x28:
                        ClearObjective();
                        FUN_0020ed50(this, 0x19, NULL, 0, 0);
                        return;
                    case 0x2B:
                        ClearObjective();
                        FUN_003bb4e0(this, 0x34);
                        return;
                    case 0x2C: {
                        ClearObjective();
                        m_prevObjective = 0;
                        FUN_003bb4e0(this, 1);
                        f32 waitT = m_attractor->GetHeadOfQueueWaitTime();
                        m_objectiveTimer = FUN_0030c984(static_cast<f32>(D_004CD104) + waitT);
                        return;
                    }
                    case 0x2D:
                        m_prevObjective = 0;
                        FUN_003bb4e0(this, 0x30);
                        return;
                    case 0x35:
                        m_prevObjective = 0;
                        FUN_003bb4e0(this, 0x36);
                        return;
                    }
                } else {
                    m_prevObjective = 0;
                    FUN_003bb4e0(this, 1);
                    m_objectiveTimer = 0;
                    return;
                }
            }
            SetMoveState(1);
            return;
        }
        if (m_nPedStateTimer < D_004CD104 || m_nPedState != 6) {
            FUN_00218500(this, &m_nextRoutePointPos);
            CVectorPad tmpPos;
            FUN_002189e0(&tmpPos, this);
            FUN_00203e90(m_distanceToCountSeekDone, this, &tmpPos);
        }
        return;
    }

    case 24:
    case 25:
    case 49: {
        if (FUN_00219d50(this) == 1 && m_pMyVehicle != NULL) {
            FUN_003bb670(this, 0x10, m_pMyVehicle);
            break;
        }
        CVectorPad areaDiff = m_nextRoutePointPos - GetPosition();
        if (m_distanceToCountSeekDone * m_distanceToCountSeekDone < areaDiff.MagnitudeSqr()) {
            if (m_nPedStateTimer >= D_004CD104 && m_nPedState == 6) {
                break;
            }
            if ((m_nPedFlags0 & 0x40000000ULL) != 0) {
                CVectorPad tmpNode(0.0f, 0.0f, 0.0f);
                FUN_00218500(this, &m_nextRoutePointPos);
                if (!FUN_00218758(this)) {
                    CVectorPad seekPos;
                    FUN_002189e0(&seekPos, this);
                    s32 found = FUN_00307900(this, &seekPos, &tmpNode);
                    if (FUN_00218758(this)) {
                        if (!found) {
                            FUN_00218bc8(&seekPos, this);
                            tmpNode = seekPos;
                        }
                        if ((tmpNode - GetPosition()).MagnitudeSqr2D() < m_distanceToCountSeekDone) {
                            FUN_00218750(this);
                            m_nPedFlags0 &= ~0x40000000ULL;
                        }
                    }
                }
            }
            if (FUN_00218758(this)) {
                FUN_00219018(0.0f, this);
            }
            CVectorPad seekPos;
            FUN_002189e0(&seekPos, this);
            FUN_00203e90(m_distanceToCountSeekDone, this, &seekPos);
        } else {
            m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
            SetMoveState(1);
        }
        break;
    }

    case 28:
        if (m_pedInObjective != NULL) {
            FUN_001f0d68(this, m_pedInObjective, 1, 0, 0);
            if (m_pedInObjective != NULL) {
                m_pSeekTarget = m_pedInObjective;
                FUN_0036d480(m_pedInObjective, &m_pSeekTarget);
            } else {
                m_pSeekTarget = NULL;
            }
            FUN_00203e30(this);
            m_lookTimer = m_attackTimer;
            f32 dist = diffToTarget.Magnitude();
            if (dist < 20.0f) {
                if (m_attackTimer < D_004CD104) {
                    if (m_nPedState == 7 || dist < 2.0f) {
                        FUN_001d0970(this, m_pedInObjective);
                        s32 d = static_cast<s32>(FUN_00443bc8(static_cast<u64>(FUN_00408058()), 1000));
                        FUN_00203ba0(this, d + 500);
                    } else {
                        FUN_00204038(1.0f, this, m_pedInObjective);
                    }
                    FUN_00203a98(this, 1000);
                }
            } else {
                RestorePreviousObjective();
            }
        } else {
            RestorePreviousObjective();
        }
        break;

    case 30:
        if (!FUN_00392da0(1.0f, this)) {
            FUN_00203e90(0.8f, this, &m_nextRoutePointPos);
        } else if (FUN_00392cb0(this) == -1) {
            m_nPedFlags0 |= 0x8000000000ULL | 0x10000000000ULL;
        } else {
            CScriptPathVec pt = FUN_003ab978(static_cast<s16>(FUN_00392cb0(this)));
            m_nextRoutePointPos.x = pt.x;
            m_nextRoutePointPos.y = pt.y;
            m_nextRoutePointPos.z = pt.z;
            m_nextRoutePointPos.pad = pt.pad;
        }
        break;

    case 31:
        if (m_carInObjective == NULL) {
            RestorePreviousObjective();
            FUN_00392f10(this);
            if (FUN_001fd9e0(this)) {
                SetMyVehicle(NULL);
            }
        } else if (D_004CD104 < m_objectiveTimer) {
            if (m_nPedState != 0x1C && m_nPedState != 9 && m_nPedState != 0x14) {
                FUN_0020b460(this, m_carInObjective, 0);
            }
        } else if (!FUN_00219d50(this)) {
            FUN_003bb4e0(this, 0);
            FUN_00206568(this, FUN_00408058() & 7);
            m_objectiveTimer = D_004CD104 + 10000;
            if (FUN_001fd9e0(this)) {
                SetMyVehicle(NULL);
            }
        }
        break;

    case 32:
        if (!FUN_002159a8(this, reinterpret_cast<s32>(m_pRwObject), 15)) {
            if (m_nWaitTimer < D_004CD104) {
                FUN_00174a90(this, 0x88);
                FUN_00215868(4.0f, this, reinterpret_cast<s32>(m_pRwObject), 0, 15);
                m_nWaitTimer = D_004CD104 + 2000;
            }
        }
        break;

    case 33:
        if (m_carInObjective != NULL) {
            FUN_003bb670(this, 0x11, m_carInObjective);
        } else {
            CVectorPad myPos = GetPosition();
            void* objects[6];
            s16 numObjects = 0;
            FUN_00194858(10.0f, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
            f32 bestDist = 15.0f;
            CVehicle* bestTrain = NULL;
            for (s32 i = 0; i < numObjects; i++) {
                CVehicle* train = static_cast<CVehicle*>(objects[i]);
                if (train->m_vehType == 3) {
                    f32 distSqr = (train->GetPosition() - myPos).MagnitudeSqr();
                    if (distSqr < bestDist && train != m_pedInObjective->m_pMyVehicle) {
                        bestDist = distSqr;
                        bestTrain = train;
                    }
                }
            }
            if (bestTrain != NULL) {
                FUN_00219688(this, reinterpret_cast<s32>(bestTrain));
            }
        }
        break;

    case 34:
        if (m_carInObjective != NULL && m_nPedState != 0x1D && m_nPedState != 9 &&
            m_nPedState != 0x14) {
            FUN_0020b460(this, m_carInObjective, 0);
        }
        break;

    case 35:
    case 36:
        if (FUN_00219d50(this)) {
            m_nPedFlags0 |= 0x10000000000ULL;
            RestorePreviousObjective();
            break;
        }
        if (m_carJackTimer < D_004CD104) {
            f32 bestDist = static_cast<f32>(D_004883AC) * 50.0f;
            CVectorPad myPos = GetPosition();
            void* objects[6];
            s16 numObjects = 0;
            FUN_00194858(bestDist, &myPos, 1, &numObjects, 6, objects, 0, 1, 0, 0, 0, 0);
            CVehicle* bestCar = NULL;
            for (s32 i = 0; i < numObjects; i++) {
                CVehicle* car = static_cast<CVehicle*>(objects[i]);
                if (m_objective == 0x24 || car->m_nVehicleCreatedBy != 2) {
                    if (car->m_vecFrictionMoveSpeed.MagnitudeSqr() <= 0.1f &&
                        FUN_003e9930(car, this)) {
                        f32 distSqr = (myPos - car->GetPosition()).MagnitudeSqr();
                        if (distSqr < bestDist) {
                            bestDist = distSqr;
                            bestCar = car;
                        }
                    }
                }
            }
            if (bestCar == NULL) {
                RestorePreviousObjective();
                FUN_00392f10(this);
            } else {
                FUN_003bb670(this, 0x12, bestCar);
                m_carJackTimer = D_004CD104 + 5000;
            }
        }
        break;

    case 37: {
        if (m_pedInObjective == NULL || IsPlayer() ||
            FUN_00219d50(m_pedInObjective) || m_pedInObjective->m_fHealth <= 0.0f ||
            m_pedInObjective->m_nMoveState >= 3) {
            ClearObjective();
            return;
        }
        if (m_pedInObjective->m_objective == 8 && m_pedInObjective->m_pedInObjective == this) {
            FUN_003bb670(this, 10, m_pedInObjective);
            SetMoveState(5);
            return;
        }
        if (m_pedInObjective->m_nPedState == 9 && FUN_00218a48(this) == this) {
            ClearObjective();
            FUN_00205c20(this, m_pedInObjective, 15000);
            m_nPedFlags0 |= 0x40000000ULL;
            FUN_00218750(this);
            SetMoveState(2);
            return;
        }
        if (m_pedInObjective->m_objective == 10 && m_pedInObjective->m_pedInObjective == this) {
            ClearObjective();
            FUN_00205c20(this, m_pedInObjective, 15000);
            m_nPedFlags0 |= 0x40000000ULL;
            FUN_00218750(this);
            SetMoveState(2);
            return;
        }
        CVectorPad d = m_pedInObjective->GetPosition() - GetPosition();
        f32 distSqr = d.MagnitudeSqr();
        if (100.0f < distSqr) {
            ClearObjective();
            FUN_00206568(this, FUN_00408058() & 7);
            break;
        }
        if (1.96f < distSqr) {
            FUN_00204038(1.0f, this, m_pedInObjective);
            CAnimBlendAssociation* walkAnim = FUN_002159a8(this, reinterpret_cast<s32>(m_pRwObject), 2);
            if (walkAnim != NULL) {
                walkAnim->m_fSpeed = 1.3f;
            }
            break;
        }
        CAnimBlendAssociation* anim = FUN_002159a8(this, reinterpret_cast<s32>(m_pRwObject), 0x9E);
        CVectorPad targetDiff(
            GetPosition().x - m_pedInObjective->GetPosition().x,
            GetPosition().y - m_pedInObjective->GetPosition().y,
            0.0f);
        m_fRotationDest = FUN_0044a648(targetDiff.x, targetDiff.y);
        if (anim == NULL) {
            if (!FUN_001fda78(m_pedInObjective)) {
                s32 wtype = GetWeapon()->m_eWeaponType;
                if (wtype != 0 && wtype != 6) {
                    FUN_00200238(this, 0);
                }
                CAnimBlendAssociation* newAnim =
                    FUN_00215868(8.0f, this, reinterpret_cast<s32>(m_pRwObject), 0, 0x9E);
                newAnim->m_nFlags |= 0xC;
            }
            break;
        }
        if ((anim->m_nFlags & 1) == 0 || anim->GetProgress() <= 0.8f) {
            CAnimBlendAssociation* robAnim =
                FUN_00215868(8.0f, this, reinterpret_cast<s32>(m_pRwObject), 7, 0xD6);
            robAnim->m_nFlags |= 0xC;
            FUN_002201a0(m_pedInObjective, this);
            FUN_00174a90(m_pedInObjective, 0x7B);
            FUN_00174a90(this, 0x79);
            m_nPedFlags |= 0x40ULL;
            ClearObjective();
            if (m_pedInObjective->m_objective == 8 && m_pedInObjective->m_pedInObjective == this) {
                FUN_003bb670(this, 10, m_pedInObjective);
                SetMoveState(5);
            } else {
                FUN_00205c20(this, m_pedInObjective, 15000);
                m_nPedFlags0 |= 0x40000000ULL;
                FUN_00218750(this);
                SetMoveState(2);
            }
            FUN_002190c0(this, 5);
        }
        break;
    }

    case 38:
        if (m_leaveCarTimer < D_004CD104 && FUN_00219d50(this) && m_pMyVehicle != NULL) {
            if (m_nPedState != 0x3F && m_nPedState != 0x3C && m_nPedState != 0x35) {
                if (m_pMyVehicle->m_vehType == 1) {
                    FUN_00302430(this, m_pMyVehicle);
                } else if ((m_pMyVehicle->m_nFlags260 & 0x2000000000000ULL) != 0) {
                    FUN_003028b8(this, m_pMyVehicle, 0);
                } else {
                    s32 door = 0xA;
                    if (m_pMyVehicle->m_pDriver != this) {
                        if (FUN_003f3968(m_pMyVehicle, 0) == this) {
                            door = 8;
                        } else if (FUN_003f3968(m_pMyVehicle, 1) == this) {
                            door = 0xB;
                        } else if (FUN_003f3968(m_pMyVehicle, 2) == this) {
                            door = 9;
                        }
                    }
                    FUN_00300818(this, m_pMyVehicle, door, 0);
                }
            }
        }
        break;

    case 46:
        if (m_pedInObjective == NULL) {
            ClearObjective();
            break;
        }
        if ((m_nPedFlags0 & 0x40000000000000ULL) == 0) {
            FUN_001d0198(this, m_pedInObjective, 0);
        }
        if (m_nMoveState == 1 && FUN_001fd9e0(this)) {
            FUN_001f0d68(this, m_pedInObjective, 0, 0, 0);
            FUN_00203e30(this);
        }
        break;

    case 47:
        if (m_leaveCarTimer < D_004CD104 && !FUN_00219d50(this)) {
            m_leaveCarTimer = 0;
            m_objective = 0;
            FUN_00206568(this, static_cast<s8>(m_nPathDir));
        }
        break;

    case 48:
        FUN_00201ef0(this);
        if (m_attractor != NULL && D_004CD144 < 0.2f) {
            FUN_003ffee8(FUN_003fe718(), this, m_attractor, 0);
        }
        break;

    case 50: {
        FUN_001eedf0(this, 0x12);
        if (FUN_00219d50(this)) {
            if (m_pedInObjective != NULL &&
                m_pedInObjective->m_pCurrentPhysSurface == m_pMyVehicle) {
                FUN_003bb670(this, 0x10, m_pMyVehicle);
                break;
            }
            m_nPedFlags0 |= 0x8000000000ULL;
            ClearObjective();
            FUN_0043b558(m_pMyVehicle);
            m_pMyVehicle->AutoPilot.m_nDrivingStyle = 2;
            m_pMyVehicle->AutoPilot.m_nCarMission = 0x30;
            tHandlingData* hd = static_cast<tHandlingData*>(m_pMyVehicle->m_pHandlingData);
            m_pMyVehicle->AutoPilot.m_nCruiseSpeed =
                static_cast<u8>(static_cast<s32>(hd->m_fMaxCruiseVelocity * 60.0f));
            m_pMyVehicle->m_nEntityStatus = 3;
            break;
        }
        if (m_pedInObjective == NULL || m_pedInObjective->m_nPedState == 0x39 ||
            m_pedInObjective->m_nPedState == 0x3A ||
            (m_pCurrentPhysSurface != NULL &&
             m_pedInObjective->m_pCurrentPhysSurface != NULL &&
             m_pedInObjective->m_pCurrentPhysSurface != m_pCurrentPhysSurface &&
             !FUN_00219d50(this))) {
            FUN_001f0e48(this);
            SetMoveAnim(0);
            if (m_pCurrentPhysSurface != NULL &&
                (m_pCurrentPhysSurface->m_nFlags & 0xE) == 4) {
                FUN_003bb670(this, 0x12, m_pCurrentPhysSurface);
            }
            break;
        }
        CVehicle* surfVeh = NULL;
        if (m_pCurrentPhysSurface != NULL && m_pCurrentPhysSurface->IsVehicle()) {
            CVehicle* v = static_cast<CVehicle*>(m_pCurrentPhysSurface);
            if (v->m_vehType == 1 || v->m_vehType == 2) {
                surfVeh = v;
            }
        }
        if (m_nPedType == 6) {
            if (surfVeh == NULL) {
                if ((m_nPhysicalFlags >> 40) & 1) {
                    FUN_00202208(this);
                }
            } else if (m_pedInObjective != NULL && m_pedInObjective->m_nPedState == 0x37 &&
                       m_pedInObjective->m_pMyVehicle == surfVeh) {
                if (m_pedInObjective->IsPlayer()) {
                    FUN_00327478(this, m_pedInObjective, surfVeh);
                } else {
                    FUN_003bb670(this, 0x12, surfVeh);
                }
            } else if (m_pedInObjective != NULL) {
                FUN_003bb670(this, 9, m_pedInObjective);
            } else {
                ClearObjective();
            }
        } else if (surfVeh != NULL) {
            CVectorPad offset = surfVeh->m_matrix.up * 10.0f;
            CVectorPad dest = surfVeh->GetPosition() - offset;
            FUN_003bc148(this, 0x19, &dest);
        } else if (m_pedInObjective != NULL) {
            FUN_003bb670(this, 0xB, m_pedInObjective);
        }
        SetMoveAnim(0);
        break;
    }

    case 51:
        if (m_pedInObjective == NULL || m_objectiveTimer < D_004CD104) {
            m_nPedFlags0 |= 0x10000000000ULL;
        }
        break;

    case 52: {
        FUN_00201ef0(this);
        if (m_attractor == NULL) {
            break;
        }
        CVectorPad myPos = GetPosition();
        s32 x1 = static_cast<s32>((myPos.x - 10.0f) * 0.0125f + 30.0f);
        s32 x2 = static_cast<s32>((myPos.x + 10.0f) * 0.0125f + 30.0f);
        s32 y1 = static_cast<s32>((myPos.y - 10.0f) * 0.0125f + 25.0f);
        s32 y2 = static_cast<s32>((myPos.y + 10.0f) * 0.0125f + 25.0f);
        if (x1 < 0) x1 = 0; if (x1 > 49) x1 = 49;
        if (x2 < 0) x2 = 0; if (x2 > 49) x2 = 49;
        if (y1 < 0) y1 = 0; if (y1 > 49) y1 = 49;
        if (y2 < 0) y2 = 0; if (y2 > 49) y2 = 49;
        f32 bestDist = 100.0f;
        CVehicle* bestBus = NULL;
        for (s32 iy = y1; iy <= y2; iy++) {
            for (s32 ix = x1; ix <= x2; ix++) {
                CSector* sec = FUN_00472698(ix, iy);
                CPtrNodeDoubleLink* node = sec->m_vehicles.m_pNode;
                while (node != NULL) {
                    CVehicle* veh = static_cast<CVehicle*>(node->pItem);
                    node = node->pPrev;
                    if (veh->m_nFlags1_3 == 2 &&
                        (veh->m_nFlags260 & 0x2000000000000ULL) != 0 &&
                        veh->m_vecFrictionMoveSpeed.MagnitudeSqr() < 0.000025f) {
                        f32 distSqr = (myPos - veh->GetPosition()).MagnitudeSqr();
                        if (distSqr < bestDist) {
                            bestDist = distSqr;
                            bestBus = veh;
                        }
                    }
                }
            }
        }
        if (bestBus == NULL) {
            break;
        }
        if (FUN_003f39f0(bestBus) < bestBus->m_nMaxPassengers - 1) {
            FUN_003ffee8(FUN_003fe718(), this, m_attractor, 0);
            FUN_003bb670(this, 0x11, bestBus);
            m_nPedFlags0 |= 0x4000000000000ULL;
            m_nPedFlags |= 0x4000000000ULL;
            CPed* player = static_cast<CPed*>(FUN_0024a430());
            if (FUN_003e9418(bestBus, player) || FUN_003e9520(bestBus, player)) {
                m_nPedFlags |= 0x100000000000ULL;
            }
        } else {
            FUN_003bb4e0(this, 1);
        }
        break;
    }

    case 54: {
        FUN_00201ef0(this);
        CVehicle* van0 = FUN_003fe2f0(FUN_003fe718(), m_attractor->m_pEffect);
        if (m_attractor == NULL) {
            break;
        }
        if (m_nWaitState != 0x13 && van0 != NULL && van0->m_pDriver != NULL &&
            static_cast<CPed*>(van0->m_pDriver)->IsPlayer()) {
            s32 waitTime = 5000;
            FUN_0020ed50(this, 0x13, &waitTime, 0, 0);
            break;
        }
        if (m_attractor == NULL) {
            break;
        }
        CVehicle* van = FUN_003fe2f0(FUN_003fe718(), m_attractor->m_pEffect);
        if (van == NULL) {
            break;
        }
        if (D_004CD110 * 0.05f < van->m_fDistanceTravelled ||
            van->m_pDriver == NULL ||
            !static_cast<CPed*>(van->m_pDriver)->IsPlayer() ||
            (van->m_pDriver != NULL &&
             ((static_cast<CPed*>(van->m_pDriver))->m_nPedState == 0x41 ||
              (static_cast<CPed*>(van->m_pDriver))->m_nPedState == 0x3A)) ||
            (van->m_nFlags268 & 0x200000ULL) == 0 ||
            van->m_nEntityStatus == 5) {
            FUN_003ffee8(FUN_003fe718(), this, m_attractor, 0);
        }
        break;
    }

    default:
        break;
    }

    bool bObjectiveDone = (m_nPedFlags0 & 0x8000000000ULL) != 0;
    bool bTimedOut = false;
    if (!bObjectiveDone) {
        if (m_objectiveTimer == 0 || m_objectiveTimer >= D_004CD104) {
            return;
        }
        bObjectiveDone = true;
        if (CharCreatedBy == 1 && !FUN_00219d50(this)) {
            bTimedOut = true;
        }
    }

    if (bTimedOut && m_objective == 8 && m_nPedState == 0x11) {
        CPedHostInfo* host = GetPedHostInfo();
        if (host->m_pTarget != NULL && host->m_pTarget->IsPed()) {
            CPed* targetPed = static_cast<CPed*>(host->m_pTarget);
            if (targetPed->m_nPedState != 0x3A && targetPed->m_nPedState != 0x39 &&
                m_objectiveTimer != 0) {
                bObjectiveDone = false;
                m_objectiveTimer = D_004CD104 - 1;
                FUN_003bb3d8(this, 2000);
            }
        }
    }

    if (!bObjectiveDone) {
        return;
    }

    RestorePreviousObjective();
    if (m_objectiveTimer == 0 || D_004CD104 < m_objectiveTimer) {
        m_objectiveTimer = D_004CD104 - 1;
    }
    if (bTimedOut) {
        m_nPedState = 1;
        FUN_00206568(this, FUN_00408058() & 7);
    } else if (FUN_001fd9e0(this)) {
        FUN_00392f10(this);
    }
    FUN_001f13d0(this);
    FUN_001f0e48(this);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game2", FUN_003bc9a8);
#endif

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
