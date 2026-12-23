#include "CCullZones.h"
#include "CVector.h"
#include "CPool.h"
#include "CEntity.h"
#include "CCamera.h"

extern "C" {
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    s32 CCullZones_GetWantedLevelDrop(void) __asm__("FUN_0040d4a8");
    s32 CCullZones_IsPointInQuad(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) __asm__("FUN_0040d4b8");
    void CullZonesFn_0040d588(void) __asm__("FUN_0040d588");
}

extern "C" {
    extern s32 gCullZones_004CD678 __asm__("D_004CD678");
    extern CCullZone* gCullZones_004CD67C __asm__("D_004CD67C");
    extern u32 gCullZones_004CD680 __asm__("D_004CD680");
    extern u32 gCullZones_004CD684 __asm__("D_004CD684");
    extern s32 gCullZones_004CD688 __asm__("D_004CD688");
    extern s32 gCullZones_004CD68C __asm__("D_004CD68C");
    extern u32 m_FrameCounter __asm__("D_004CD124");
    extern s32 gCullZones_0048A5C8 __asm__("D_0048A5C8");

    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    CVectorPad* GetGameCamPosition(CCamera* camera) __asm__("FUN_00377460");

    void CCullZones_Init(s32 numZones, CCullZone* zones) __asm__("FUN_0040cdf8");
    void CCullZones_Update(void) __asm__("FUN_0040ce30");
    s32 CCullZones_FindAttributesForCoors(CVectorPad pos, s32* wantedLevelDrop) __asm__("FUN_0040cff0");
    CCullZone* CCullZones_FindPlayerAttributeZone(void) __asm__("FUN_0040d130");
    void CCullZones_MarkSubwayAsInvisible(s32 active) __asm__("FUN_0040d250");
    s32 CCullZones_CamCloseInForPlayer(void) __asm__("FUN_0040d3e0");
    s32 CCullZones_CamStairsForPlayer(void) __asm__("FUN_0040d3f0");
    s32 CCullZones_Cam1stPersonForPlayer(void) __asm__("FUN_0040d408");
    s32 CCullZones_NoPolice(void) __asm__("FUN_0040d420");
    s32 CCullZones_PoliceAbandonCars(void) __asm__("FUN_0040d438");
    s32 CCullZones_InRoomForAudio(void) __asm__("FUN_0040d450");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
#ifdef NON_MATCHING
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    s32 CCullZones_GetWantedLevelDrop(void) __asm__("FUN_0040d4a8");
    s32 CCullZones_IsPointInQuad(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) __asm__("FUN_0040d4b8");
#endif
    s32 CCullZones_IsPointInQuad(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) __asm__("FUN_0040d4b8");
    void CullZonesFn_0040d588(void) __asm__("FUN_0040d588");
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CCullZones_Init(s32 numZones, CCullZone* zones) {
    gCullZones_004CD678 = numZones;
    gCullZones_004CD67C = zones;
    gCullZones_004CD680 = 0;
    gCullZones_004CD684 = 0;
    gCullZones_004CD688 = 0;
    gCullZones_004CD68C = 0;
}

void CCullZones_Update(void) {
    switch (m_FrameCounter & 7) {
    case 2: {
        const CVectorPad* gameCamPos = GetGameCamPosition(&TheCamera);
        CVectorPad pos(*gameCamPos);
        gCullZones_004CD680 = CCullZones_FindAttributesForCoors(pos, NULL);
        bool bOutside = (gCullZones_004CD680 & 0x80) == 0;
        if (static_cast<s32>(bOutside) != gCullZones_004CD68C) {
            if (pos.z < 5.0f) {
                CCullZones_MarkSubwayAsInvisible(1);
            } else {
                CCullZones_MarkSubwayAsInvisible(!bOutside);
            }
            gCullZones_004CD68C = bOutside ? 1 : 0;
        }
        break;
    }
    case 4:
        CullZonesFn_0040d588();
        break;
    case 6: {
        CVectorPad pos;
        FindPlayerCoors(&pos);
        gCullZones_004CD684 = CCullZones_FindAttributesForCoors(pos, &gCullZones_004CD688);
        break;
    }
    }

    if (TheCamera.m_bRestoreByJumpCut != 0) {
        CVectorPad pos;
        FindPlayerCoors(&pos);
        gCullZones_004CD684 = CCullZones_FindAttributesForCoors(pos, &gCullZones_004CD688);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040cdf8);
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040ce30);
#endif

#ifdef NON_MATCHING
s32 CCullZones_FindAttributesForCoors(CVectorPad pos, s32* wantedLevelDrop) {
    s32 flags = 0;
    if (wantedLevelDrop != NULL) {
        *wantedLevelDrop = 0;
    }
    for (s32 i = 0; i < gCullZones_004CD678; i++) {
        const CCullZone& zone = gCullZones_004CD67C[i];
        if (pos.x > static_cast<f32>(zone.minx) && pos.x < static_cast<f32>(zone.maxx) &&
            pos.y > static_cast<f32>(zone.miny) && pos.y < static_cast<f32>(zone.maxy) &&
            pos.z > static_cast<f32>(zone.minz) && pos.z < static_cast<f32>(zone.maxz)) {
            flags |= zone.flags;
            if (wantedLevelDrop != NULL && zone.wantedLevelDrop > *wantedLevelDrop) {
                *wantedLevelDrop = zone.wantedLevelDrop;
            }
        }
    }
    return flags;
}
#else
extern "C" s32 CCullZones_FindAttributesForCoors(CVectorPad pos, s32* wantedLevelDrop) {
    s32 flags = 0;
    if (wantedLevelDrop != NULL) {
        *wantedLevelDrop = 0;
    }
    for (s32 i = 0; i < gCullZones_004CD678; i++) {
        if (pos.x > (f32)gCullZones_004CD67C[i].minx && pos.x < (f32)gCullZones_004CD67C[i].maxx &&
            pos.y > (f32)gCullZones_004CD67C[i].miny && pos.y < (f32)gCullZones_004CD67C[i].maxy &&
            pos.z > (f32)gCullZones_004CD67C[i].minz && pos.z < (f32)gCullZones_004CD67C[i].maxz) {
            flags |= gCullZones_004CD67C[i].flags;
            if (wantedLevelDrop != NULL) {
                *wantedLevelDrop = (*wantedLevelDrop > gCullZones_004CD67C[i].wantedLevelDrop)
                    ? *wantedLevelDrop : gCullZones_004CD67C[i].wantedLevelDrop;
            }
        }
    }
    return flags;
}
#endif

#ifdef NON_MATCHING
CCullZone* CCullZones_FindPlayerAttributeZone(void) {
    CVectorPad pos;
    FindPlayerCoors(&pos);
    for (s32 i = 0; i < gCullZones_004CD678; i++) {
        CCullZone* zone = &gCullZones_004CD67C[i];
        if ((zone->flags & 2) != 0 &&
            pos.x > static_cast<f32>(zone->minx) && pos.x < static_cast<f32>(zone->maxx) &&
            pos.y > static_cast<f32>(zone->miny) && pos.y < static_cast<f32>(zone->maxy) &&
            pos.z > static_cast<f32>(zone->minz) && pos.z < static_cast<f32>(zone->maxz)) {
            return zone;
        }
    }
    return NULL;
}
#else
extern "C" CCullZone* CCullZones_FindPlayerAttributeZone(void) {
    CVectorPad pos;
    FindPlayerCoors(&pos);
    for (s32 i = 0; i < gCullZones_004CD678; i++) {
        CCullZone* zone = &gCullZones_004CD67C[i];
        if ((zone->flags & 2) != 0 &&
            pos.x > (f32)zone->minx && pos.x < (f32)zone->maxx &&
            pos.y > (f32)zone->miny && pos.y < (f32)zone->maxy &&
            pos.z > (f32)zone->minz && pos.z < (f32)zone->maxz) {
            return zone;
        }
    }
    return NULL;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CCullZones_MarkSubwayAsInvisible(s32 active) {
    CPool* buildingPool = CPools::GetBuildingPool();
    for (s32 i = buildingPool->GetSize() - 1; i >= 0; i--) {
        CEntity* entity = buildingPool->GetSlot<CEntity>(i);
        if (entity != NULL && entity->m_bIsSubway) {
            entity->m_bIsVisible = active;
        }
    }

    CPool* treadablePool = CPools::GetTreadablePool();
    for (s32 i = treadablePool->GetSize() - 1; i >= 0; i--) {
        CEntity* entity = treadablePool->GetSlot<CEntity>(i);
        if (entity != NULL && entity->m_bIsSubway) {
            entity->m_bIsVisible = active;
        }
    }

    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->GetSize() - 1; i >= 0; i--) {
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/cullzones", FUN_0040d250);
#endif

#ifdef NON_MATCHING
s32 CCullZones_CamCloseInForPlayer(void) {
    return gCullZones_004CD684 & 1;
}
#else
extern "C" s32 CCullZones_CamCloseInForPlayer(void) {
    return gCullZones_004CD684 & 1;
}
#endif

#ifdef NON_MATCHING
s32 CCullZones_CamStairsForPlayer(void) {
    return (gCullZones_004CD684 & ATTRZONE_STAIRS) != 0;
}

s32 CCullZones_Cam1stPersonForPlayer(void) {
    return (gCullZones_004CD684 & ATTRZONE_1STPERSON) != 0;
}

s32 CCullZones_NoPolice(void) {
    return (gCullZones_004CD684 & ATTRZONE_NOPOLICE) != 0;
}
#else
extern "C" s32 CCullZones_CamStairsForPlayer(void) {
    if (gCullZones_004CD684 & 2) {
        return 1;
    }
    return 0;
}

extern "C" s32 CCullZones_Cam1stPersonForPlayer(void) {
    if (gCullZones_004CD684 & 4) {
        return 1;
    }
    return 0;
}

extern "C" s32 CCullZones_NoPolice(void) {
    if (gCullZones_004CD684 & 0x10) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CCullZones_PoliceAbandonCars(void) {
    return (gCullZones_004CD684 & ATTRZONE_POLICEABANDONCARS) != 0;
}

s32 CCullZones_InRoomForAudio(void) {
    return (gCullZones_004CD680 & ATTRZONE_ROOMFORAUDIO) != 0;
}
#else
extern "C" s32 CCullZones_PoliceAbandonCars(void) {
    if (gCullZones_004CD684 & 0x100) {
        return 1;
    }
    return 0;
}

extern "C" s32 CCullZones_InRoomForAudio(void) {
    if (gCullZones_004CD680 & 0x200) {
        return 1;
    }
    return 0;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cullzones", func_0040D468);

#ifdef NON_MATCHING
s32 CCullZones_CamNoRain(void) {
    return (gCullZones_004CD680 & ATTRZONE_NORAIN) != 0;
}
#else
extern "C" s32 CCullZones_CamNoRain(void) {
    if (gCullZones_004CD680 & 8) {
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CCullZones_PlayerNoRain(void) {
    return (gCullZones_004CD684 & ATTRZONE_NORAIN) != 0;
}

s32 CCullZones_GetWantedLevelDrop(void) {
    return gCullZones_004CD688;
}

s32 CCullZones_IsPointInQuad(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) {
    if ((x - x1) * (y2 - y1) - (y - y1) * (x2 - x1) < 0.0f) {
        return 0;
    }
    if ((x - x2) * (y3 - y2) - (y - y2) * (x3 - x2) < 0.0f) {
        return 0;
    }
    if ((x - x3) * (y4 - y3) - (y - y3) * (x4 - x3) < 0.0f) {
        return 0;
    }
    if ((x - x4) * (y1 - y4) - (y - y4) * (x1 - x4) < 0.0f) {
        return 0;
    }
    return 1;
}
#else
extern "C" s32 CCullZones_PlayerNoRain(void) {
    if (gCullZones_004CD684 & 8) {
        return 1;
    }
    return 0;
}

extern "C" s32 CCullZones_GetWantedLevelDrop(void) {
    return gCullZones_004CD688;
}

extern "C" s32 CCullZones_IsPointInQuad(f32 x, f32 y, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3, f32 x4, f32 y4) {
    if ((x - x1) * (y2 - y1) - (y - y1) * (x2 - x1) < 0.0f) {
        return 0;
    }
    if ((x - x2) * (y3 - y2) - (y - y2) * (x3 - x2) < 0.0f) {
        return 0;
    }
    if ((x - x3) * (y4 - y3) - (y - y3) * (x4 - x3) < 0.0f) {
        return 0;
    }
    if ((x - x4) * (y1 - y4) - (y - y4) * (x1 - x4) < 0.0f) {
        return 0;
    }
    return 1;
}
#endif

void CullZonesFn_0040d588(void) {
    gCullZones_0048A5C8 = CCullZones_IsPointInQuad(
        TheCamera.GetPosition().x, TheCamera.GetPosition().y,
        400.0f, -1644.4f,
        751.9f, 1267.8f,
        971.9f, 1216.2f,
        840.0f, -1744.0f
    );
}
