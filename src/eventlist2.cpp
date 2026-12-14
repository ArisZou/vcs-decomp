#include "common.h"
#include "CAutomobile.h"
#include "CCamera.h"
#include "CCollision.h"
#include "CCoronas.h"
#include "CModelInfo.h"
#include "CPathFind.h"
#include "CPed.h"

extern "C" {
    extern u8 D_00490630[];
    extern u8 D_004B0600[];
    extern u8 D_004B0678[];
    extern u8 D_004B0680[];
    extern CBaseModelInfo** D_00486518;
    extern u32 D_004CD104;
    extern f32 D_004CD110;
    extern u32 D_004CD124;
    extern f32 D_004CD13C;
    extern f32 D_004878A0;
    extern s32 D_004878AC;
    extern s32 D_004878B0;
    extern s32 D_00487A20;
    extern void** D_00487764;
    extern void* D_0051E490;
    extern CRegisteredCorona D_00512560[56];

    void FUN_00471070(void*, void*, void*);
    void FUN_00470f88(void*);
    void* FUN_0046fc98(u32);
    void FUN_0046fcf0(void*, u32);
    void* FUN_002bd148(u32);
    void FUN_002bd1a8(void*, ...);
    void* FUN_0045cebc(void*, const void*, u32);
    void FUN_003e29f8(void*, s32, s32);
    void* FUN_00387ad0(void*, void*);
    void* FUN_00387e40(void*, void*);
    s32 FUN_004605f0(void*);
    s32 FUN_004605d0(const char*);
    f32 FUN_004453a8(s32);
    s32 FUN_0034a220(CPhysical* phys);
    s32 FUN_0018fc88(const CVectorPad* p1, const CVectorPad* p2, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 unk8, s32 unk9);
    s32 FUN_001921a0(f32 z, const CVectorPad* pos, void* outColPoint, void* outEntity, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 seeThrough, void* poly, s32 ignore);
    void* FUN_00197908(f32 radius, const CVectorPad* pos, CEntity* ignore, s32 buildings, s32 vehicles, s32 peds, s32 objects, s32 dummies, s32 doSeeThroughCheck, s32 unk9, s32 unk10);
    s32 FUN_003774a8(CCamera* cam);
    void FUN_00406ef8(CVectorPad* pos, s32 unk);
    s32 FUN_00268880(f32 distLimit, CPathFind* paths, CVectorPad* pos, u8 type, s32 ignoreDisabled, s32 ignoreBetweenLevels, s32 ignoreSelected, s32 bWaterPath, s32 extra);
    f32 FUN_0044a648(f32 y, f32 x);
    void FUN_00175198(s32 state, s32 value);
    s32 FUN_0039fc48(const CVectorPad* pos, CVectorPad* screenPos, f32* w, f32* h, s32 checkSize);
    f32 FUN_0018f448(void* camera);
    void FUN_0039ff48(f32 x, f32 y, f32 z, f32 halfW, f32 halfH, f32 recipz, u8 r, u8 g, u8 b, u8 a, u8 unk);
    void FUN_0039fde8(void);

    u8* FUN_00279ab8(u8*);
    void FUN_00279b20(u8*, u32);
    s32 FUN_00279ba0(void* self, void* xmlNode);
    s32 FUN_0027a1a8(CPhysical* phys, CVehicle* veh, const CVectorPad* p1, const CVectorPad* p2);
    s32 FUN_0027b008(void* ped);
    void FUN_0027cfb8(void);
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

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
static inline void FreeTempStr(u8* s[4]) {
    if (s[0] != NULL) {
        u32 size = (u32)(s[3] - s[0]);
        if (size < 0x101) {
            FUN_0046fcf0(s[0], size);
        } else {
            FUN_002bd1a8(s[0], size);
        }
    }
}

extern "C" s32 FUN_00279ba0(void* self, void* xmlNode) {
    u8** dst = (u8**)self;
    u8* str[4];
    u8 dummy[16];

    FUN_003e29f8(str, 0x87, 0);
    u8* node = (u8*)FUN_00387ad0(xmlNode, str[0]);
    FreeTempStr(str);

    u8* child = *(u8**)(node + 0x18);
    void* text = (*(s32*)(child + 0x24) == 0) ? (void*)D_004B0600 : *(void**)(child + 0x20);
    FUN_00471070(str, text, dummy);

    if (str != dst) {
        u8* dstIt = dst[0];
        u8* srcIt = str[0];
        for (; srcIt != str[1]; srcIt++) {
            if (dstIt == dst[1]) {
                u32 rem = (u32)(str[1] - srcIt);
                u32 curLen = (u32)(dst[1] - dst[0]);
                if (!(rem < 0xFFFFFFFF && curLen <= (u32)(-rem - 2))) {
                    FUN_00470f88(dst);
                }
                if ((u32)(dst[3] - dst[0]) - 1 < curLen + rem) {
                    u32 add = (rem > curLen) ? rem : curLen;
                    u32 cap = curLen + add + 1;
                    u8* nb = NULL;
                    if (cap != 0) {
                        nb = (cap < 0x101) ? (u8*)FUN_0046fc98(cap) : (u8*)FUN_002bd148(cap);
                    }
                    u8* out = nb;
                    if (dst[1] != dst[0]) {
                        out = (u8*)FUN_0045cebc(nb, dst[0], curLen) + curLen;
                    }
                    if (str[1] != srcIt) {
                        u32 copyLen = (u32)(str[1] - srcIt);
                        out = (u8*)FUN_0045cebc(out, srcIt, copyLen) + copyLen;
                    }
                    *out = 0;
                    FreeTempStr(dst);
                    dst[1] = out;
                    dst[3] = nb + cap;
                    dst[0] = nb;
                } else {
                    u8* rest = srcIt + 1;
                    if (str[1] != rest) {
                        FUN_0045cebc(dst[1] + 1, rest, (u32)(str[1] - rest));
                    }
                    dst[1][rem] = 0;
                    *dst[1] = *srcIt;
                    dst[1] += rem;
                }
                goto done_copy;
            }
            *dstIt++ = *srcIt;
        }
        srcIt = dst[1];
        if (dstIt != srcIt) {
            FUN_0045cebc(dstIt, srcIt, 1);
            dst[1] -= (u32)(srcIt - dstIt);
        }
    }
done_copy:
    FreeTempStr(str);

    FUN_003e29f8(str, 0x89, 0);
    void* node89 = FUN_00387ad0(xmlNode, str[0]);
    FreeTempStr(str);
    s32 val10 = FUN_004605f0(FUN_00387e40(node89, D_004B0678));
    s32 val14 = FUN_004605f0(FUN_00387e40(node89, D_004B0680));
    *(s32*)((u8*)self + 0x10) = val10;
    *(s32*)((u8*)self + 0x14) = val14;

    FUN_003e29f8(str, 0x8A, 0);
    void* node8A = FUN_00387ad0(xmlNode, str[0]);
    FreeTempStr(str);
    if (node8A != NULL) {
        FUN_003e29f8(str, 0xAD, 0);
        s32 val24 = FUN_004605f0(FUN_00387e40(node8A, str[0]));
        FreeTempStr(str);
        *(u32*)((u8*)self + 0x24) = (val24 != 0) ? 1 : 0;
    }

    FUN_003e29f8(str, 0x8B, 0);
    void* node8B = FUN_00387ad0(xmlNode, str[0]);
    FreeTempStr(str);
    FUN_003e29f8(str, 0xB1, 0);
    s32 val18 = FUN_004605f0(FUN_00387e40(node8B, str[0]));
    FreeTempStr(str);
    FUN_003e29f8(str, 0xB2, 0);
    s32 val1C = FUN_004605f0(FUN_00387e40(node8B, str[0]));
    FreeTempStr(str);
    *(s32*)((u8*)self + 0x1C) = val1C;
    *(s32*)((u8*)self + 0x18) = val18;

    FUN_003e29f8(str, 0x8C, 0);
    u8* node8C = (u8*)FUN_00387ad0(xmlNode, str[0]);
    FreeTempStr(str);
    if (node8C != NULL) {
        u8* child8C = *(u8**)(node8C + 0x18);
        if (child8C != NULL) {
            const char* text8C = (*(s32*)(child8C + 0x24) == 0) ? (const char*)D_004B0600 : *(const char**)(child8C + 0x20);
            f32 f = FUN_004453a8(FUN_004605d0(text8C));
            if (f > 1.0f) f = 1.0f;
            if (f < 0.0f) f = 0.0f;
            *(f32*)((u8*)self + 0x20) = f;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_00279ba0);
#endif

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

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
bool CPed::PositionPedOutOfCollision() {
    CVehicle* ent = m_pMyVehicle;
    if (ent == NULL) {
        ent = m_pLastVehicle;
        if (ent == NULL) {
            return false;
        }
    }

    CVectorPad targetPos = ent->GetPosition();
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

        for (s32 xTry = 14; xTry >= 0; xTry--) {
            FUN_00406ef8(&potentialPos, 0);
            CVectorPad diff(potentialPos.x - targetPos.x, potentialPos.y - targetPos.y, potentialPos.z - targetPos.z);
            f32 dist = CVectorSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
            f32 scale = (dist + 0.6f) / dist;
            CVectorPad scaledDiff(diff.x * scale, diff.y * scale, diff.z * scale);
            CVectorPad testPos(targetPos.x + scaledDiff.x, targetPos.y + scaledDiff.y, targetPos.z + scaledDiff.z);
            if (FUN_0018fc88(&targetPos, &testPos, 1, 0, 0, 1, 0, 0, 0, 0) != 0) {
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
            }
            potentialPos.x += 0.5f;
        }
        potentialPos.y += 0.5f;
    }

    if (putSomewhereClose) {
        SetPosn(posSomewhereClose.x, posSomewhereClose.y, posSomewhereClose.z);
        return true;
    }
    if (putNearVeh) {
        CVectorPad vehSize = D_00486518[veh->m_nModelIndex]->GetColModel()->m_boundBox.m_vecMax;
        posNearVeh.z += vehSize.z;
        SetPosn(posNearVeh.x, posNearVeh.y, posNearVeh.z);
        return true;
    }

    s32 foundNode = FUN_00268880(999999.9f, D_00487490, &targetPos, 1, 1, 0, 0, 0, 0);
    if (foundNode < 0) {
        return false;
    }

    CVectorPad nodePos = D_00487490->m_pathNodes[foundNode].GetPos();
    FUN_00406ef8(&nodePos, 0);
    m_matrix.SetTranslate(nodePos);
    f32 heading = m_matrix.right.y;
    f32 fx = -ent->m_matrix.up.x;
    f32 fy = ent->m_matrix.up.y;
    if (fx != 0.0f || fy != 0.0f) {
        heading = FUN_0044a648(fx, fy);
    }
    SetHeading(heading);
    return true;
}

extern "C" s32 FUN_0027b008(void* ped) {
    return ((CPed*)ped)->PositionPedOutOfCollision() ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027b008);
#endif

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

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCoronas::RenderReflections() {
    if (D_004CD13C <= 0.0f) {
        for (s32 i = 0; i < 56; i++) {
            D_00512560[i].renderReflection = 0;
        }
        return;
    }

    FUN_00175198(0xB, 0);
    FUN_00175198(6, 0);
    FUN_00175198(4, 0);
    FUN_00175198(10, 1);
    FUN_00175198(8, 2);
    FUN_00175198(9, 2);
    FUN_00175198(1, *(s32*)D_00487764);

    u8 colPoint[80];
    CEntity* hitEnt;
    for (s16 i = 0; i < 56; i++) {
        CRegisteredCorona& corona = D_00512560[i];
        if (corona.id == 0) continue;
        if (corona.fadeAlpha == 0 && corona.alpha == 0) continue;
        if (corona.reflection == 0) continue;

        if (corona.renderReflection) {
            if (((D_004CD124 + i) & 0xF) == 0 &&
                FUN_001921a0(-1000.0f, &corona.coors, colPoint, &hitEnt, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
                corona.heightAboveRoad = corona.coors.z - *(f32*)(colPoint + 8);
            }
        } else {
            if (FUN_001921a0(-1000.0f, &corona.coors, colPoint, &hitEnt, 1, 0, 0, 0, 1, 0, NULL, 0) != 0) {
                corona.heightAboveRoad = corona.coors.z - *(f32*)(colPoint + 8);
                corona.renderReflection = 1;
            }
        }

        if (corona.renderReflection && corona.heightAboveRoad < 20.0f) {
            if (corona.coors.z - corona.heightAboveRoad <= D_006F44D0.m_matrix.pos.z) {
                CVectorPad coors = corona.coors;
                coors.z -= 2.0f * corona.heightAboveRoad;
                CVectorPad spriteCoors;
                f32 spritew, spriteh;
                if (FUN_0039fc48(&coors, &spriteCoors, &spritew, &spriteh, 1) != 0) {
                    f32 drawDist = 0.75f * corona.drawDist;
                    if (drawDist > 55.0f) drawDist = 55.0f;
                    if (spriteCoors.z < drawDist) {
                        f32 fadeDistance = drawDist * 0.5f;
                        f32 distanceFade;
                        if (spriteCoors.z < fadeDistance) {
                            distanceFade = 1.0f;
                        } else {
                            distanceFade = 1.0f - (spriteCoors.z - fadeDistance) / fadeDistance;
                            if (distanceFade > 1.0f) distanceFade = 1.0f;
                            if (distanceFade < 0.0f) distanceFade = 0.0f;
                        }
                        s16 intensity = (s16)(distanceFade * D_004CD13C * (20.0f - corona.heightAboveRoad) * 230.0f * ((f32)corona.fadeAlpha * 0.00019607844f));
                        f32 recipz = 1.0f / FUN_0018f448(D_0051E490);
                        FUN_0039ff48(
                            spriteCoors.x, spriteCoors.y, (f32)(s32)0x00FFFFFE,
                            spritew * corona.size * 0.75f,
                            spriteh * corona.size * 2.0f,
                            recipz,
                            ((s32)corona.red * intensity) >> 8 & 0xFF,
                            ((s32)corona.green * intensity) >> 8 & 0xFF,
                            ((s32)corona.blue * intensity) >> 8 & 0xFF,
                            0xFF, 0xFF);
                    }
                }
            }
        }
    }

    FUN_0039fde8();
    FUN_00175198(8, 5);
    FUN_00175198(9, 6);
    FUN_00175198(10, 0);
    FUN_00175198(6, 1);
    FUN_00175198(4, 1);
}

extern "C" void FUN_0027cfb8(void) {
    CCoronas::RenderReflections();
}
#else
INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027cfb8);
#endif

INCLUDE_ASM("asm/nonmatchings/eventlist2", FUN_0027d488);
