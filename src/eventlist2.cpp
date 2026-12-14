#include "common.h"
#include "CAutomobile.h"
#include "CCamera.h"
#include "CCollision.h"
#include "CCoronas.h"
#include "CModelInfo.h"
#include "CPed.h"

extern "C" {
    extern u8 D_00490630[];
    extern u8 D_004B0600[];
    extern CBaseModelInfo** D_00486518;
    extern u32 D_004CD104;
    extern f32 D_004CD110;
    extern f32 D_004878A0;
    extern s32 D_004878AC;
    extern s32 D_004878B0;
    extern s32 D_00487A20;
    extern CRegisteredCorona D_00512560[56];

    void FUN_00471070(void*, void*, void*);
    void FUN_0046fcf0(void*, u32);
    void FUN_002bd1a8(void*, ...);
    s32 FUN_0034a220(CPhysical* phys);
    s32 FUN_0018fc88(const CVectorPad* p1, const CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 unk8, s32 unk9);
    s32 FUN_001921a0(f32 z, const CVectorPad* pos, void* outColPoint, void* outEntity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, void* poly, s32 ignore);
    void* FUN_00197908(f32 radius, const CVectorPad* pos, CEntity* ignore, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 unk9, s32 unk10);
    s32 FUN_003774a8(CCamera* cam);
    void FUN_00406ef8(CVectorPad* pos, s32 unk);

    u8* FUN_00279ab8(u8*);
    void FUN_00279b20(u8*, u32);
    s32 FUN_0027a1a8(CPhysical* phys, CVehicle* veh, const CVectorPad* p1, const CVectorPad* p2);
}

extern "C" u8* FUN_00279ab8(u8* param_1) {
    u8 tmp[16];
    *(void**)(param_1 + 0x28) = D_00490630;
    FUN_00471070(param_1, D_004B0600, tmp);
    *(u32*)(param_1 + 0x24) = 1;
    *(f32*)(param_1 + 0x20) = 1.0f;
    *(u32*)(param_1 + 0x10) = 0;
    *(u32*)(param_1 + 0x14) = 0;
    *(u32*)(param_1 + 0x18) = 0;
    *(u32*)(param_1 + 0x1C) = 0;
    return param_1;
}

extern "C" void FUN_00279b20(u8* param_1, u32 param_2) {
    *(void**)(param_1 + 0x28) = D_00490630;
    u32 begin = *(u32*)(param_1 + 0);
    u32 cap = *(u32*)(param_1 + 0xC);
    u32 size = cap - begin;
    if (begin != 0) {
        if (size >= 0x101) {
            FUN_002bd1a8((void*)begin, size);
        } else {
            FUN_0046fcf0((void*)begin, size);
        }
    }
    if (param_2 & 1) {
        FUN_002bd1a8((void*)param_1);
    }
}

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_00279ba0);

INCLUDE_ASM("asm/nonmatchings/eventlist2", func_0027A1A4);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 FUN_0027a1a8(CPhysical* phys, CVehicle* veh, const CVectorPad* p1, const CVectorPad* p2) {
    u8 colPoint[64];
    CEntity* hitEnt;
    if (FUN_0034a220(phys) != 0) {
        return 0;
    }
    if (FUN_0018fc88(p1, p2, 1, 0, 0, 1, 0, 0, 0, 0) == 0) {
        return 0;
    }
    if (((veh->m_nPhysicalFlags >> 40) & 1) == 0) {
        s32 vehType = veh->m_vehType;
        if (vehType != 5 && vehType != 4 && vehType != 2) {
            if (FUN_001921a0(p2->z - 12.0f, p2, colPoint, &hitEnt, 1, 0, 0, 1, 0, 0, NULL, 0) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027a1a8);
#endif

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027a2a8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b008);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::PositionAnyPedOutOfCollision() {
    CVehicle* veh = NULL;
    CVectorPad posNearVeh;
    CVectorPad posSomewhereClose;
    bool putNearVeh = false;
    bool putSomewhereClose = false;
    s32 smallestDistNearVeh = 999;
    s32 smallestDistSomewhereClose = 999;

    CVectorPad potentialPos;
    potentialPos.y = GetPosition().y - 3.5f;
    potentialPos.z = GetPosition().z;

    for (s32 yTry = 0; yTry < 15; yTry++) {
        potentialPos.x = GetPosition().x - 3.5f;

        for (s32 xTry = 0; xTry < 15; xTry++) {
            FUN_00406ef8(&potentialPos, 0);
            CVectorPad posCopy(potentialPos);
            if (FUN_00197908(0.6f, &posCopy, this, 1, 0, 0, 1, 0, 0, 0, 0) == NULL) {
                f32 dx = potentialPos.x - GetPosition().x;
                f32 dy = potentialPos.y - GetPosition().y;
                f32 dz = potentialPos.z - GetPosition().z;
                f32 potentialChangeSqr = dx * dx + dy * dy + dz * dz;
                CVectorPad posCopy2(potentialPos);
                veh = (CVehicle*)FUN_00197908(0.6f, &posCopy2, this, 0, 1, 0, 0, 0, 0, 0, 0);
                if (veh != NULL) {
                    if (potentialChangeSqr < (f32)smallestDistNearVeh) {
                        posNearVeh = potentialPos;
                        putNearVeh = true;
                        smallestDistNearVeh = (s32)potentialChangeSqr;
                    }
                } else if (potentialChangeSqr < (f32)smallestDistSomewhereClose) {
                    smallestDistSomewhereClose = (s32)potentialChangeSqr;
                    posSomewhereClose = potentialPos;
                    putSomewhereClose = true;
                }
            }
            potentialPos.x += 0.5f;
        }
        potentialPos.y += 0.5f;
    }

    if (!putSomewhereClose && !putNearVeh) {
        return false;
    }

    if (putSomewhereClose) {
        SetPosn(posSomewhereClose.x, posSomewhereClose.y, posSomewhereClose.z);
    } else {
        CVectorPad vehSize = D_00486518[veh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax;
        posNearVeh.z += vehSize.z;
        SetPosn(posNearVeh.x, posNearVeh.y, posNearVeh.z);
    }
    return true;
}

extern "C" s32 FUN_0027b5d8(void* ped) {
    return ((CPed*)ped)->PositionAnyPedOutOfCollision() ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b5d8);
#endif

#ifdef NON_MATCHING
static inline bool WarpPedNearPosOffScreen(CPed* ped, const CVectorPad& warpToPos) {
    bool teleported = false;
    CVectorPad distVec(warpToPos.x - ped->GetPosition().x, warpToPos.y - ped->GetPosition().y, warpToPos.z - ped->GetPosition().z);
    f32 halfOfDist = CVectorSqrt(distVec.x * distVec.x + distVec.y * distVec.y + distVec.z * distVec.z) * 0.5f;
    f32 invHalfDist = 1.0f / halfOfDist;
    CVectorPad halfNormalizedDist(distVec.x * invHalfDist, distVec.y * invHalfDist, distVec.z * invHalfDist);

    CVectorPad appropriatePos = ped->GetPosition();
    s32 tryCount = (s32)halfOfDist;
    if (tryCount > 10) {
        tryCount = 10;
    }
    for (s32 i = 0; i < tryCount; i++) {
        appropriatePos.x += halfNormalizedDist.x;
        appropriatePos.y += halfNormalizedDist.y;
        appropriatePos.z += halfNormalizedDist.z;
        CVectorPad zCorrectedPos = appropriatePos;
        FUN_00406ef8(&zCorrectedPos, 0);

        f32 diff1 = zCorrectedPos.z - warpToPos.z;
        if (diff1 < 0.0f) diff1 = -diff1;
        f32 diff2 = zCorrectedPos.z - appropriatePos.z;
        if (diff2 < 0.0f) diff2 = -diff2;

        if (diff1 < 3.0f || diff2 < 3.0f) {
            appropriatePos.z = zCorrectedPos.z;
            if (!D_006F44D0.IsSphereVisible(0.6f, &appropriatePos, &D_006F44D0.m_cameraMatrix) &&
                FUN_0018fc88(&appropriatePos, &warpToPos, 1, 1, 0, 1, 0, 0, 0, 0) != 0) {
                CVectorPad posCopy = appropriatePos;
                if (FUN_00197908(0.6f, &posCopy, ped, 1, 1, 0, 1, 0, 0, 0, 0) == NULL) {
                    teleported = true;
                    CVectorPad tpPos = appropriatePos;
                    ped->Teleport(tpPos);
                }
            }
        }
    }
    ped->m_leaveCarTimer = D_004CD104 + 3000;
    return teleported;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::WarpPedToNearLeaderOffScreen() {
    if (GetIsOnScreen() || m_leaveCarTimer > D_004CD104) {
        return false;
    }
    CVectorPad warpToPos = m_leader->GetPosition();
    return WarpPedNearPosOffScreen(this, warpToPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b958);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::WarpPedToNearEntityOffScreen(CEntity* warpTo) {
    if (GetIsOnScreen() || m_leaveCarTimer > D_004CD104) {
        return false;
    }
    CVectorPad warpToPos = warpTo->GetPosition();
    return WarpPedNearPosOffScreen(this, warpToPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027bca8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CRegisteredCorona::Update() {
    if (!registeredThisFrame) {
        alpha = 0;
    }

    if (LOScheck) {
        const CVectorPad& camPos = D_006F44D0.m_matrix.pos;
        if ((D_004878AC != 0 && id == CCoronas::SUN_CORONA) ||
            !(camPos.x > -2400.0f && camPos.x < 1600.0f && camPos.y > -2000.0f && camPos.y < 2000.0f) ||
            !(coors.x > -2400.0f && coors.x < 1600.0f && coors.y > -2000.0f && coors.y < 2000.0f) ||
            FUN_0018fc88(&coors, &camPos, 1, 0, 0, 0, 0, 0, 0, 0) == 0) {
            f32 next = (f32)fadeAlpha - 15.0f * D_004CD110;
            fadeAlpha = (u8)(next > 0.0f ? next : 0.0f);
            goto done_fade;
        }
    }

    if (offScreen) {
        f32 next = (f32)fadeAlpha - 15.0f * D_004CD110;
        fadeAlpha = (u8)(next > 0.0f ? next : 0.0f);
    } else {
        if (fadeAlpha < alpha) {
            f32 next = (f32)fadeAlpha + 15.0f * D_004CD110;
            f32 target = (f32)alpha;
            fadeAlpha = (u8)(next < target ? next : target);
            if (D_004878B0 != 0) {
                fadeAlpha = alpha;
            }
        } else if (alpha < fadeAlpha) {
            f32 next = (f32)fadeAlpha - 15.0f * D_004CD110;
            f32 target = (f32)alpha;
            fadeAlpha = (u8)(next > target ? next : target);
        }

        if (id == CCoronas::SUN_CORONA) {
            f32 next = D_004878A0 - D_004CD110 * 0.06f;
            D_004878A0 = next > 0.6f ? next : 0.6f;
        }
    }

done_fade:
    if (fadeAlpha == 0 && !firstUpdate) {
        id = 0;
    }
    firstUpdate = 0;
    registeredThisFrame = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027bff8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCoronas::Update() {
    f32 nextMult = D_004878A0 + D_004CD110 * 0.03f;
    D_004878A0 = nextMult < 1.0f ? nextMult : 1.0f;

    CCam& cam = D_006F44D0.Cams[D_006F44D0.ActiveCam];
    s32 camLook = 0;
    if (cam.LookingLeft) camLook |= 1;
    if (cam.LookingRight) camLook |= 2;
    if (cam.LookingBehind) camLook |= 4;
    if (FUN_003774a8(&D_006F44D0) == 0) camLook |= 8;

    if (camLook == D_00487A20) {
        s32 nextB = D_004878B0 - 1;
        D_004878B0 = nextB < 0 ? 0 : nextB;
    } else {
        D_004878B0 = 3;
    }
    D_00487A20 = camLook;

    for (s32 i = 0; i < 56; i++) {
        if (D_00512560[i].id != 0) {
            D_00512560[i].Update();
        }
    }
}

extern "C" void FUN_0027c308(void) {
    CCoronas::Update();
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027c308);
#endif

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027c418);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027cfb8);

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027d488);
