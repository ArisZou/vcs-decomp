#include "common.h"
#include "CVector.h"
#include "CTheZones.h"
#include "CPlayerInfo.h"
#include "CAutomobile.h"

extern "C" {
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern const char D_004B8CB8[];

    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    f64 fptodp(f32 x) __asm__("FUN_00445600");
    char* StrCpy(char* dst, const char* src) __asm__("FUN_0045d568");
    void FormatString(char* buf, const char* fmt, ...) __asm__("FUN_0045f378");
    s32 GetIsTimeInRange(s32 h1, s32 h2) __asm__("FUN_002287e8");

    void CTheZones_Update(CTheZones* self) __asm__("FUN_00367450");
    s32 FUN_00367528(CTheZones* self, const CVectorPad* pos, CZone* zone);
#ifdef NON_MATCHING
    s16 CTheZones_FindZoneByLabel(CTheZones* self, const char* name, s32 type) __asm__("FUN_003675c0");
    s16 CTheZones_FindNextZoneByLabel(CTheZones* self, const char* name, s32 type) __asm__("FUN_00367710");
#else
    s16 FUN_003675c0(CTheZones* self, const char* name, s32 type);
    s16 FUN_00367710(CTheZones* self, const char* name, s32 type);
#endif
    s32 CTheZones_GetLevelFromPosition(CTheZones* self, const CVectorPad* pos) __asm__("FUN_00367880");
    s32 CTheZones_GetLevelFromPosition2D(CTheZones* self, const CVectorPad* pos) __asm__("FUN_003679d8");
#ifdef NON_MATCHING
    CZone* CTheZones_FindNavigationZoneForPosition(CTheZones* self, const CVectorPad* pos) __asm__("FUN_00367ac8");
#else
    CZone* FUN_00367ac8(CTheZones* self, const CVectorPad* pos);
#endif
#ifdef NON_MATCHING
    CZone* CTheZones_FindInfoZoneForPosition(CTheZones* self, const CVectorPad* pos) __asm__("FUN_00367bb0");
#else
    CZone* FUN_00367bb0(CTheZones* self, const CVectorPad* pos);
#endif
    CZone* CTheZones_FindSmallestNavigationZoneForPosition(CTheZones* self, const CVectorPad* pos, s32 checkType0, s32 checkType1) __asm__("FUN_00367c98");
    CZoneInfo* FUN_00367da8(CTheZones* self, const CVectorPad* pos, u8 day);
    CZoneInfo* CTheZones_GetZoneInfoForName(CTheZones* self, const char* name, u8 day) __asm__("FUN_00367e00");
    void CTheZones_SetZoneCarInfo(CTheZones* self, s16 zoneIdx, u8 day, s16 carDensity, s16 copCarDensity, s16* gangCarDensities) __asm__("FUN_00367e68");
    void CTheZones_SetZoneCivilianCarInfo(CTheZones* self, s16 zoneIdx, u8 day, s16* carDensities) __asm__("FUN_00367f28");
    void CTheZones_SetZonePedInfo(CTheZones* self, s16 zoneIdx, u8 day, s16 pedDensity,
        s16 gang0Density, s16 gang1Density, s16 gang2Density, s16 gang3Density,
        s16 gang4Density, s16 gang5Density, s16 gang6Density, s16 gang7Density,
        s16 gang8Density, s16 copDensity) __asm__("FUN_00367fb8");
    void FUN_003680f8(CTheZones* self, s16 zoneIdx, u8 day, u16 carDensity);
    void FUN_00368158(CTheZones* self, s16 zoneIdx, u8 day, u16 pedDensity);
    void FUN_003681b8(CTheZones* self, s16 zoneIdx, u8 day, u16 pedGroup);
    CZone* FUN_00368218(CTheZones* self, u16 idx);
    CZone* FUN_00368230(CTheZones* self, u16 idx);
    CZone* FUN_00368248(CTheZones* self, u16 idx);
    void CTheZones_GetZoneInfoForTimeOfDay(CTheZones* self, const CVectorPad* pos, CZoneInfo* out) __asm__("FUN_00368260");
#ifdef NON_MATCHING
    s16 CTheZones_FindAudioZoneForPosition(CTheZones* self, const CVectorPad* pos) __asm__("FUN_00368678");
#else
    s16 FUN_00368678(CTheZones* self, const CVectorPad* pos);
#endif
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CTheZones_Update(CTheZones* self) {
    CPlayerInfo& player = gPlayers[PlayerInFocus];
    if (player.m_pPed != NULL) {
        CVectorPad pos;
        CVehicle* remoteVehicle = player.m_pRemoteVehicle;
        if (remoteVehicle != NULL && remoteVehicle->m_bIsLocked) {
            pos = remoteVehicle->GetPosition();
        } else {
            FindPlayerCoors(&pos);
        }
        self->m_CurrLevel = CTheZones_GetLevelFromPosition(self, &pos);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367450);
#endif

INCLUDE_ASM("asm/nonmatchings/thezones", func_00367518);

s32 FUN_00367528(CTheZones* self, const CVectorPad* pos, CZone* zone) {
    if (zone->minx <= pos->x && pos->x <= zone->maxx &&
        pos->y >= zone->miny && pos->y <= zone->maxy &&
        zone->minz <= pos->z && pos->z <= zone->maxz) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/thezones", func_003675B8);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s16 CTheZones_FindZoneByLabel(CTheZones* self, const char* name, s32 type) {
    union {
        u64 packed;
        char text[8];
    } label;
    label.packed = 0;
    StrCpy(label.text, name);
    switch (type) {
        case 0:
        case 1:
            self->FindIndex = 0;
            if (self->TotalNumberOfNavigationZones != 0) {
                do {
                    CZone* zone = FUN_00368230(self, self->FindIndex);
                    if (zone->name64 == label.packed) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfNavigationZones);
            }
            break;
        case 2:
            self->FindIndex = 0;
            if (self->TotalNumberOfInfoZones != 0) {
                do {
                    CZone* zone = FUN_00368218(self, self->FindIndex);
                    if (zone->name64 == label.packed) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfInfoZones);
            }
            break;
        case 3:
            self->FindIndex = 0;
            if (self->TotalNumberOfMapZones != 0) {
                do {
                    CZone* zone = FUN_00368248(self, self->FindIndex);
                    if (zone->name64 == label.packed) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfMapZones);
            }
            break;
    }
    return -1;
}

#else
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s16 FUN_003675c0(CTheZones* self, const char* name, s32 type) {
    u64 buf = 0;
    StrCpy((char*)&buf, name);
    switch (type) {
        case 0:
        case 1:
            self->FindIndex = 0;
            if (self->TotalNumberOfNavigationZones != 0) {
                do {
                    CZone* z = FUN_00368230(self, self->FindIndex);
                    if (z->name64 == buf) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfNavigationZones);
            }
            break;
        case 2:
            self->FindIndex = 0;
            if (self->TotalNumberOfInfoZones != 0) {
                do {
                    CZone* z = FUN_00368218(self, self->FindIndex);
                    if (z->name64 == buf) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfInfoZones);
            }
            break;
        case 3:
            self->FindIndex = 0;
            if (self->TotalNumberOfMapZones != 0) {
                do {
                    CZone* z = FUN_00368248(self, self->FindIndex);
                    if (z->name64 == buf) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfMapZones);
            }
            break;
    }
    return -1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s16 CTheZones_FindNextZoneByLabel(CTheZones* self, const char* name, s32 type) {
    union {
        u64 packed;
        char text[8];
    } label;
    label.packed = 0;
    self->FindIndex++;
    StrCpy(label.text, name);
    switch (type) {
        case 0:
        case 1:
            if (self->FindIndex < self->TotalNumberOfNavigationZones) {
                do {
                    CZone* zone = FUN_00368230(self, self->FindIndex);
                    if (zone->name64 == label.packed) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfNavigationZones);
            }
            break;
        case 2:
            if (self->FindIndex < self->TotalNumberOfInfoZones) {
                do {
                    CZone* zone = FUN_00368218(self, self->FindIndex);
                    if (zone->name64 == label.packed) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfInfoZones);
            }
            break;
        case 3:
            if (self->FindIndex < self->TotalNumberOfMapZones) {
                do {
                    CZone* zone = FUN_00368248(self, self->FindIndex);
                    if (zone->name64 == label.packed) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfMapZones);
            }
            break;
    }
    return -1;
}

#else
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s16 FUN_00367710(CTheZones* self, const char* name, s32 type) {
    u64 buf = 0;
    self->FindIndex++;
    StrCpy((char*)&buf, name);
    switch (type) {
        case 0:
        case 1:
            if (self->FindIndex < self->TotalNumberOfNavigationZones) {
                do {
                    CZone* z = FUN_00368230(self, self->FindIndex);
                    if (z->name64 == buf) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfNavigationZones);
            }
            break;
        case 2:
            if (self->FindIndex < self->TotalNumberOfInfoZones) {
                do {
                    CZone* z = FUN_00368218(self, self->FindIndex);
                    if (z->name64 == buf) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfInfoZones);
            }
            break;
        case 3:
            if (self->FindIndex < self->TotalNumberOfMapZones) {
                do {
                    CZone* z = FUN_00368248(self, self->FindIndex);
                    if (z->name64 == buf) {
                        return self->FindIndex;
                    }
                    self->FindIndex++;
                } while (self->FindIndex < self->TotalNumberOfMapZones);
            }
            break;
    }
    return -1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CTheZones_GetLevelFromPosition(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!self->PointLiesWithinZone(pos, self->MapZoneArray)) {
        FormatString(buf, D_004B8CB8, fptodp(pos->x), fptodp(pos->y), fptodp(pos->z));
    }
    s32 level = 0;
    if (pos->z <= -100.0f) {
        return 3;
    }
    for (u16 i = 1; i < self->TotalNumberOfMapZones; i++) {
        CZone* z = &self->MapZoneArray[i];
        if (self->PointLiesWithinZone(pos, z)) {
            s32 zLevel = z->level;
            self->m_CurrZoneIndex = i;
            if (zLevel == CGame_currLevel) {
                return zLevel;
            }
            if ((u32)(zLevel - 1) < 3) {
                level = zLevel;
            }
        }
    }
    return level;
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367880);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CTheZones_GetLevelFromPosition2D(CTheZones* self, const CVectorPad* pos) {
    s32 level = CGame_currLevel;
    if (pos->z <= -100.0f) {
        return 3;
    }
    CZone* z = &self->MapZoneArray[1];
    CZone* end = &self->MapZoneArray[self->TotalNumberOfMapZones];
    for (; z != end; z++) {
        if (z->minx <= pos->x && pos->x <= z->maxx &&
            z->miny <= pos->y && pos->y <= z->maxy) {
            s32 zLevel = z->level;
            if (zLevel == 4) {
                zLevel = 1;
            } else if (zLevel == 5) {
                zLevel = 2;
            }
            level = zLevel;
            if (level == CGame_currLevel) {
                return level;
            }
        }
    }
    return level;
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_003679d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CZone* CTheZones_FindNavigationZoneForPosition(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!self->PointLiesWithinZone(pos, self->NavigationZoneArray)) {
        FormatString(buf, D_004B8CB8, fptodp(pos->x), fptodp(pos->y), fptodp(pos->z));
    }
    CZone* found = self->NavigationZoneArray;
    for (u16 i = 1; i < self->TotalNumberOfNavigationZones; i++) {
        if (self->PointLiesWithinZone(pos, &self->NavigationZoneArray[i])) {
            found = &self->NavigationZoneArray[i];
            break;
        }
    }
    return found;
}
#else
// Byte-matched against ee-gcc2.95.3
CZone* FUN_00367ac8(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!FUN_00367528(self, pos, self->NavigationZoneArray)) {
        FormatString(buf, D_004B8CB8, fptodp(pos->x), fptodp(pos->y), fptodp(pos->z));
    }
    CZone* found = self->NavigationZoneArray;
    for (u16 i = 1; i < self->TotalNumberOfNavigationZones; i++) {
        if (FUN_00367528(self, pos, &self->NavigationZoneArray[i])) {
            found = &self->NavigationZoneArray[i];
            break;
        }
    }
    return found;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CZone* CTheZones_FindInfoZoneForPosition(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!self->PointLiesWithinZone(pos, self->InfoZoneArray)) {
        FormatString(buf, D_004B8CB8, fptodp(pos->x), fptodp(pos->y), fptodp(pos->z));
    }
    CZone* found = self->InfoZoneArray;
    for (u16 i = 1; i < self->TotalNumberOfInfoZones; i++) {
        if (self->PointLiesWithinZone(pos, &self->InfoZoneArray[i])) {
            found = &self->InfoZoneArray[i];
            break;
        }
    }
    return found;
}
#else
// Byte-matched against ee-gcc2.95.3
CZone* FUN_00367bb0(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!FUN_00367528(self, pos, self->InfoZoneArray)) {
        FormatString(buf, D_004B8CB8, fptodp(pos->x), fptodp(pos->y), fptodp(pos->z));
    }
    CZone* found = self->InfoZoneArray;
    for (u16 i = 1; i < self->TotalNumberOfInfoZones; i++) {
        if (FUN_00367528(self, pos, &self->InfoZoneArray[i])) {
            found = &self->InfoZoneArray[i];
            break;
        }
    }
    return found;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZone* CTheZones_FindSmallestNavigationZoneForPosition(CTheZones* self, const CVectorPad* pos, s32 checkType0, s32 checkType1) {
    self->PointLiesWithinZone(pos, self->NavigationZoneArray);
    CZone* z = self->NavigationZoneArray;
    CZone* best = NULL;
    if (checkType0 && z->type == 0) {
        best = z;
    } else if (checkType1 && z->type == 1) {
        best = z;
    }
    CZone* cur = z->child;
    while (cur != NULL) {
        if (!self->PointLiesWithinZone(pos, cur)) {
            cur = cur->next;
        } else {
            if (checkType0 && cur->type == 0) {
                best = cur;
            } else if (checkType1 && cur->type == 1) {
                best = cur;
            }
            cur = cur->child;
        }
    }
    return best;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZoneInfo* FUN_00367da8(CTheZones* self, const CVectorPad* pos, u8 day) {
    CZone* z = CTheZones_FindInfoZoneForPosition(self, pos);
    CZoneInfo* out = &self->ZoneInfoArray[0];
    if (z != NULL) {
        out = &self->ZoneInfoArray[day ? z->zoneinfoDay : z->zoneinfoNight];
    }
    return out;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZoneInfo* CTheZones_GetZoneInfoForName(CTheZones* self, const char* name, u8 day) {
    u16 zidx = CTheZones_FindZoneByLabel(self, name, 2);
    CZone* z = FUN_00368218(self, zidx);
    CZoneInfo* out = &self->ZoneInfoArray[0];
    if (z != NULL) {
        out = &self->ZoneInfoArray[day ? z->zoneinfoDay : z->zoneinfoNight];
    }
    return out;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CTheZones_SetZoneCarInfo(CTheZones* self, s16 zoneIdx, u8 day, s16 carDensity, s16 copCarDensity, s16* gangCarDensities) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    CZoneInfo* info = &self->ZoneInfoArray[day ? z->zoneinfoDay : z->zoneinfoNight];
    info->carDensity = (u16)carDensity;
    info->gangPedDensity = (u16)copCarDensity;
    info->copThreshold[0] = (u16)(copCarDensity + gangCarDensities[0]);
    u16* p = &info->copThreshold[1];
    s16* q = &gangCarDensities[1];
    for (s32 i = 7; i >= 0; i--) {
        *p = (u16)(*q + *(p - 1));
        p++;
        q++;
    }
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CTheZones_SetZoneCivilianCarInfo(CTheZones* self, s16 zoneIdx, u8 day, s16* carDensities) {
    CZone* zone = FUN_00368218(self, (u16)zoneIdx);
    CZoneInfo* info = &self->ZoneInfoArray[day ? zone->zoneinfoDay : zone->zoneinfoNight];
    info->carThreshold[0] = (u16)carDensities[0];
    for (s32 i = 1; i < 13; i++) {
        info->carThreshold[i] = (u16)(carDensities[i] + info->carThreshold[i - 1]);
    }
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CTheZones_SetZonePedInfo(CTheZones* self, s16 zoneIdx, u8 day, s16 pedDensity,
    s16 gang0Density, s16 gang1Density, s16 gang2Density, s16 gang3Density,
    s16 gang4Density, s16 gang5Density, s16 gang6Density, s16 gang7Density,
    s16 gang8Density, s16 copDensity) {
    CZone* zone = FUN_00368218(self, (u16)zoneIdx);
    CZoneInfo* info = &self->ZoneInfoArray[day ? zone->zoneinfoDay : zone->zoneinfoNight];
    info->pedDensity = (u16)pedDensity;
    info->copPedDensity = (u16)copDensity;
    info->pedThreshold[0] = (u16)(gang0Density + copDensity);
    info->pedThreshold[1] = (u16)gang1Density;
    info->pedThreshold[2] = (u16)gang2Density;
    info->pedThreshold[3] = (u16)gang3Density;
    info->pedThreshold[4] = (u16)gang4Density;
    info->pedThreshold[5] = (u16)gang5Density;
    info->pedThreshold[6] = (u16)gang6Density;
    info->pedThreshold[7] = (u16)gang7Density;
    info->pedThreshold[8] = (u16)gang8Density;
    for (s32 i = 1; i < 9; i++) {
        info->pedThreshold[i] = (u16)(info->pedThreshold[i] + info->pedThreshold[i - 1]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367c98);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367da8);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367e00);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367e68);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367f28);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367fb8);
#endif

void FUN_003680f8(CTheZones* self, s16 zoneIdx, u8 day, u16 carDensity) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    u16 idx = day ? z->zoneinfoDay : z->zoneinfoNight;
    self->ZoneInfoArray[idx].carDensity = carDensity;
}

void FUN_00368158(CTheZones* self, s16 zoneIdx, u8 day, u16 pedDensity) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    u16 idx = day ? z->zoneinfoDay : z->zoneinfoNight;
    self->ZoneInfoArray[idx].pedDensity = pedDensity;
}

void FUN_003681b8(CTheZones* self, s16 zoneIdx, u8 day, u16 pedGroup) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    u16 idx = day ? z->zoneinfoDay : z->zoneinfoNight;
    self->ZoneInfoArray[idx].pedGroup = pedGroup;
}

CZone* FUN_00368218(CTheZones* self, u16 idx) {
    return &self->InfoZoneArray[idx];
}

CZone* FUN_00368230(CTheZones* self, u16 idx) {
    return &self->NavigationZoneArray[idx];
}

CZone* FUN_00368248(CTheZones* self, u16 idx) {
    return &self->MapZoneArray[idx];
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register allocation diff only)
void CTheZones_GetZoneInfoForTimeOfDay(CTheZones* self, const CVectorPad* pos, CZoneInfo* out) {
    CZoneInfo* day = FUN_00367da8(self, pos, 1);
    CZoneInfo* night = FUN_00367da8(self, pos, 0);

    if (GetIsTimeInRange(8, 19)) {
        out->carDensity = day->carDensity;
        for (s32 i = 0; i < 13; i++) {
            out->carThreshold[i] = day->carThreshold[i];
        }
        for (s32 i = 0; i < 9; i++) {
            out->copThreshold[i] = day->copThreshold[i];
        }
        out->gangPedDensity = day->gangPedDensity;
        out->pedDensity = day->pedDensity;
        out->copPedDensity = day->copPedDensity;
        for (s32 i = 0; i < 9; i++) {
            out->pedThreshold[i] = day->pedThreshold[i];
        }
    } else if (GetIsTimeInRange(22, 5)) {
        out->carDensity = night->carDensity;
        for (s32 i = 0; i < 13; i++) {
            out->carThreshold[i] = night->carThreshold[i];
        }
        for (s32 i = 0; i < 9; i++) {
            out->copThreshold[i] = night->copThreshold[i];
        }
        out->gangPedDensity = night->gangPedDensity;
        out->pedDensity = night->pedDensity;
        out->copPedDensity = night->copPedDensity;
        for (s32 i = 0; i < 9; i++) {
            out->pedThreshold[i] = night->pedThreshold[i];
        }
    } else {
        f32 dayWeight;
        f32 nightWeight;
        if (GetIsTimeInRange(19, 22)) {
            nightWeight = (f32)(u8)(ms_nGameClockHours - 19) * 0.33333334f;
            dayWeight = 1.0f - nightWeight;
        } else {
            dayWeight = (f32)(u8)(ms_nGameClockHours - 5) * 0.33333334f;
            nightWeight = 1.0f - dayWeight;
        }
        out->carDensity = (u16)(s32)((f32)day->carDensity * nightWeight + (f32)night->carDensity * dayWeight);
        for (s32 i = 0; i < 13; i++) {
            out->carThreshold[i] = (u16)(s32)((f32)night->carThreshold[i] * nightWeight + (f32)night->carThreshold[i] * dayWeight);
        }
        for (s32 i = 0; i < 9; i++) {
            out->copThreshold[i] = (u16)(s32)((f32)night->copThreshold[i] * nightWeight + (f32)night->copThreshold[i] * dayWeight);
        }
        out->gangPedDensity = (u16)(s32)((f32)night->gangPedDensity * nightWeight + (f32)night->gangPedDensity * dayWeight);
        out->pedDensity = (u16)(s32)((f32)night->pedDensity * nightWeight + (f32)night->pedDensity * dayWeight);
        out->copPedDensity = (u16)(s32)((f32)night->copPedDensity * nightWeight + (f32)night->copPedDensity * dayWeight);
        for (s32 i = 0; i < 9; i++) {
            out->pedThreshold[i] = (u16)(s32)((f32)night->pedThreshold[i] * nightWeight + (f32)night->pedThreshold[i] * dayWeight);
        }
    }

    if (GetIsTimeInRange(5, 19)) {
        out->pedGroup = day->pedGroup;
    } else {
        out->pedGroup = night->pedGroup;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00368260);
#endif

INCLUDE_ASM("asm/nonmatchings/thezones", func_00368670);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s16 CTheZones_FindAudioZoneForPosition(CTheZones* self, const CVectorPad* pos) {
    for (u16 i = 0; i < self->NumberOfAudioZones; i++) {
        CZone* zone = FUN_00368230(self, self->AudioZoneArray[i]);
        if (self->PointLiesWithinZone(pos, zone)) {
            return (s16)i;
        }
    }
    return -1;
}
#else
s16 FUN_00368678(CTheZones* self, const CVectorPad* pos) {
    for (u16 i = 0; i < self->NumberOfAudioZones; i++) {
        CZone* z = FUN_00368230(self, self->AudioZoneArray[i]);
        if (FUN_00367528(self, pos, z)) {
            return (s16)i;
        }
    }
    return -1;
}
#endif
