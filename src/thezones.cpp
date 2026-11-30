#include "common.h"
#include "CVector.h"
#include "CTheZones.h"

extern "C" {
    extern u8 D_004CD128;
    extern u8 D_004E4910[];
    extern s32 D_004CD118;
    extern u8 D_004CD148;
    extern const char D_004B8CB8[];

    void FUN_0024a150(CVectorPad* out);
    f64 FUN_00445600(f32 x);
    void FUN_0045d568(char* dst, const char* src);
    void FUN_0045f378(char* buf, const char* fmt, ...);
    s32 FUN_002287e8(s32 h1, s32 h2);

    void FUN_00367450(CTheZones* self);
    s32 FUN_00367528(CTheZones* self, const CVectorPad* pos, CZone* zone);
    u16 FUN_003675c0(CTheZones* self, const char* name, s32 type);
    u16 FUN_00367710(CTheZones* self, const char* name, s32 type);
    s32 FUN_00367880(CTheZones* self, const CVectorPad* pos);
    s32 FUN_003679d8(CTheZones* self, const CVectorPad* pos);
    CZone* FUN_00367ac8(CTheZones* self, const CVectorPad* pos);
    CZone* FUN_00367bb0(CTheZones* self, const CVectorPad* pos);
    CZone* FUN_00367c98(CTheZones* self, const CVectorPad* pos, s32 checkType0, s32 checkType1);
    CZoneInfo* FUN_00367da8(CTheZones* self, const CVectorPad* pos, u8 day);
    CZoneInfo* FUN_00367e00(CTheZones* self, const char* name, u8 day);
    void FUN_00367e68(CTheZones* self, s16 zoneIdx, u8 day, s16 carDensity, s16 copDensity, s16* thresholds);
    void FUN_00367f28(CTheZones* self, s16 zoneIdx, u8 day, s16* thresholds);
    void FUN_00367fb8(CTheZones* self, s16 zoneIdx, u8 day, s16 pedDensity, s16 p5, s16 p6, s16 p7, s16 p8, s16 p9, s16 p10, s16 p11, s16 p12, s16 p13, s16 p14);
    void FUN_003680f8(CTheZones* self, s16 zoneIdx, u8 day, u16 carDensity);
    void FUN_00368158(CTheZones* self, s16 zoneIdx, u8 day, u16 pedDensity);
    void FUN_003681b8(CTheZones* self, s16 zoneIdx, u8 day, u16 pedGroup);
    CZone* FUN_00368218(CTheZones* self, u16 idx);
    CZone* FUN_00368230(CTheZones* self, u16 idx);
    CZone* FUN_00368248(CTheZones* self, u16 idx);
    void FUN_00368260(CTheZones* self, const CVectorPad* pos, CZoneInfo* out);
    s16 FUN_00368678(CTheZones* self, const CVectorPad* pos);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00367450(CTheZones* self) {
    u8* playerInfo = D_004E4910 + (u32)D_004CD128 * 400;
    if (*(u32*)playerInfo != 0) {
        u8* remoteVeh = *(u8**)(playerInfo + 4);
        CVectorPad pos;
        if (remoteVeh == NULL || (*(u64*)(remoteVeh + 0x260) & 0x80000000000ULL) == 0) {
            CVectorPad tmp;
            FUN_0024a150(&tmp);
            pos.x = tmp.x;
            pos.y = tmp.y;
            pos.z = tmp.z;
            pos.pad = tmp.pad;
        } else {
            pos.x = *(f32*)(remoteVeh + 0x30);
            pos.y = *(f32*)(remoteVeh + 0x34);
            pos.z = *(f32*)(remoteVeh + 0x38);
            pos.pad = *(f32*)(remoteVeh + 0x3C);
        }
        self->m_CurrLevel = FUN_00367880(self, &pos);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367450);
#endif

INCLUDE_ASM("asm/nonmatchings/thezones", func_00367518);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
s32 FUN_00367528(CTheZones* self, const CVectorPad* pos, CZone* zone) {
    if (zone->minx <= pos->x && pos->x <= zone->maxx &&
        zone->miny <= pos->y && pos->y <= zone->maxy &&
        zone->minz <= pos->z && pos->z <= zone->maxz) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367528);
#endif

INCLUDE_ASM("asm/nonmatchings/thezones", func_003675B8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u16 FUN_003675c0(CTheZones* self, const char* name, s32 type) {
    u64 buf = 0;
    FUN_0045d568((char*)&buf, name);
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
    return 0xFFFF;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u16 FUN_00367710(CTheZones* self, const char* name, s32 type) {
    u64 buf = 0;
    self->FindIndex++;
    FUN_0045d568((char*)&buf, name);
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
    return 0xFFFF;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_00367880(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!FUN_00367528(self, pos, self->MapZoneArray)) {
        FUN_0045f378(buf, D_004B8CB8, FUN_00445600(pos->x), FUN_00445600(pos->y), FUN_00445600(pos->z));
    }
    s32 level = 0;
    if (pos->z <= -100.0f) {
        return 3;
    }
    for (u16 i = 1; i < self->TotalNumberOfMapZones; i++) {
        CZone* z = &self->MapZoneArray[i];
        if (FUN_00367528(self, pos, z)) {
            s32 zLevel = z->level;
            self->m_CurrZoneIndex = i;
            if (zLevel == D_004CD118) {
                return zLevel;
            }
            if ((u32)(zLevel - 1) < 3) {
                level = zLevel;
            }
        }
    }
    return level;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003679d8(CTheZones* self, const CVectorPad* pos) {
    if (pos->z <= -100.0f) {
        return 3;
    }
    s32 level = D_004CD118;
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
            if (level == D_004CD118) {
                return level;
            }
        }
    }
    return level;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZone* FUN_00367ac8(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!FUN_00367528(self, pos, self->NavigationZoneArray)) {
        FUN_0045f378(buf, D_004B8CB8, FUN_00445600(pos->x), FUN_00445600(pos->y), FUN_00445600(pos->z));
    }
    CZone* found = self->NavigationZoneArray;
    for (u16 i = 1; i < self->TotalNumberOfNavigationZones; i++) {
        if (FUN_00367528(self, pos, &self->NavigationZoneArray[i])) {
            return &self->NavigationZoneArray[i];
        }
    }
    return found;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZone* FUN_00367bb0(CTheZones* self, const CVectorPad* pos) {
    char buf[112];
    if (!FUN_00367528(self, pos, self->InfoZoneArray)) {
        FUN_0045f378(buf, D_004B8CB8, FUN_00445600(pos->x), FUN_00445600(pos->y), FUN_00445600(pos->z));
    }
    CZone* found = self->InfoZoneArray;
    for (u16 i = 1; i < self->TotalNumberOfInfoZones; i++) {
        if (FUN_00367528(self, pos, &self->InfoZoneArray[i])) {
            return &self->InfoZoneArray[i];
        }
    }
    return found;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZone* FUN_00367c98(CTheZones* self, const CVectorPad* pos, s32 checkType0, s32 checkType1) {
    FUN_00367528(self, pos, self->NavigationZoneArray);
    CZone* z = self->NavigationZoneArray;
    CZone* best = NULL;
    if ((checkType0 && z->type == 0) || (checkType1 && z->type == 1)) {
        best = z;
    }
    CZone* cur = z->child;
    while (cur != NULL) {
        if (!FUN_00367528(self, pos, cur)) {
            cur = cur->next;
        } else if ((checkType0 && cur->type == 0) || (checkType1 && cur->type == 1)) {
            best = cur;
            cur = cur->child;
        } else {
            cur = cur->child;
        }
    }
    return best;
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZoneInfo* FUN_00367da8(CTheZones* self, const CVectorPad* pos, u8 day) {
    CZone* z = FUN_00367bb0(self, pos);
    return &self->ZoneInfoArray[z ? (day ? z->zoneinfoDay : z->zoneinfoNight) : 0];
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CZoneInfo* FUN_00367e00(CTheZones* self, const char* name, u8 day) {
    u16 zidx = FUN_003675c0(self, name, 2);
    CZone* z = FUN_00368218(self, zidx);
    return &self->ZoneInfoArray[z ? (day ? z->zoneinfoDay : z->zoneinfoNight) : 0];
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00367e68(CTheZones* self, s16 zoneIdx, u8 day, s16 carDensity, s16 copDensity, s16* thresholds) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    u16 idx = day ? z->zoneinfoDay : z->zoneinfoNight;
    CZoneInfo* info = &self->ZoneInfoArray[idx];
    info->carDensity = (u16)carDensity;
    info->gangPedDensity = (u16)copDensity;
    info->copThreshold[0] = (u16)(copDensity + thresholds[0]);
    for (s32 i = 0; i < 8; i++) {
        info->copThreshold[i + 1] = (u16)(thresholds[i + 1] + info->copThreshold[i]);
    }
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00367f28(CTheZones* self, s16 zoneIdx, u8 day, s16* thresholds) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    u16 idx = day ? z->zoneinfoDay : z->zoneinfoNight;
    CZoneInfo* info = &self->ZoneInfoArray[idx];
    info->carThreshold[0] = (u16)thresholds[0];
    for (s32 i = 0; i < 12; i++) {
        info->carThreshold[i + 1] = (u16)(thresholds[i + 1] + info->carThreshold[i]);
    }
}

// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_00367fb8(CTheZones* self, s16 zoneIdx, u8 day, s16 pedDensity, s16 p5, s16 p6, s16 p7, s16 p8, s16 p9, s16 p10, s16 p11, s16 p12, s16 p13, s16 p14) {
    CZone* z = FUN_00368218(self, (u16)zoneIdx);
    u16 idx = day ? z->zoneinfoDay : z->zoneinfoNight;
    CZoneInfo* info = &self->ZoneInfoArray[idx];
    info->pedThreshold[1] = (u16)p6;
    info->pedDensity = (u16)pedDensity;
    info->pedThreshold[5] = (u16)p10;
    info->pedThreshold[2] = (u16)p7;
    info->pedThreshold[6] = (u16)p11;
    info->pedThreshold[3] = (u16)p8;
    info->pedThreshold[7] = (u16)p12;
    info->pedThreshold[4] = (u16)p9;
    info->pedThreshold[8] = (u16)p13;
    info->pedThreshold[0] = (u16)(p5 + p14);
    info->copPedDensity = (u16)p14;
    for (s32 i = 0; i < 8; i++) {
        info->pedThreshold[i + 1] = (u16)(info->pedThreshold[i + 1] + info->pedThreshold[i]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_003675c0);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367710);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367880);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_003679d8);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367ac8);
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00367bb0);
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
void FUN_00368260(CTheZones* self, const CVectorPad* pos, CZoneInfo* out) {
    CZoneInfo* dayInfo = FUN_00367da8(self, pos, 1);
    CZoneInfo* nightInfo = FUN_00367da8(self, pos, 0);

    if (FUN_002287e8(8, 19)) {
        out->carDensity = dayInfo->carDensity;
        for (s32 i = 0; i < 13; i++) {
            out->carThreshold[i] = dayInfo->carThreshold[i];
        }
        for (s32 i = 0; i < 9; i++) {
            out->copThreshold[i] = dayInfo->copThreshold[i];
        }
        out->gangPedDensity = dayInfo->gangPedDensity;
        out->pedDensity = dayInfo->pedDensity;
        out->copPedDensity = dayInfo->copPedDensity;
        for (s32 i = 0; i < 9; i++) {
            out->pedThreshold[i] = dayInfo->pedThreshold[i];
        }
    } else if (FUN_002287e8(22, 5)) {
        out->carDensity = nightInfo->carDensity;
        for (s32 i = 0; i < 13; i++) {
            out->carThreshold[i] = nightInfo->carThreshold[i];
        }
        for (s32 i = 0; i < 9; i++) {
            out->copThreshold[i] = nightInfo->copThreshold[i];
        }
        out->gangPedDensity = nightInfo->gangPedDensity;
        out->pedDensity = nightInfo->pedDensity;
        out->copPedDensity = nightInfo->copPedDensity;
        for (s32 i = 0; i < 9; i++) {
            out->pedThreshold[i] = nightInfo->pedThreshold[i];
        }
    } else {
        f32 dayWeight;
        f32 nightWeight;
        if (FUN_002287e8(19, 22)) {
            nightWeight = (f32)(u8)(D_004CD148 - 19) * 0.33333334f;
            dayWeight = 1.0f - nightWeight;
        } else {
            dayWeight = (f32)(u8)(D_004CD148 - 5) * 0.33333334f;
            nightWeight = 1.0f - dayWeight;
        }
        out->carDensity = (u16)(s32)((f32)dayInfo->carDensity * nightWeight + (f32)nightInfo->carDensity * dayWeight);
        for (s32 i = 0; i < 13; i++) {
            out->carThreshold[i] = (u16)(s32)((f32)nightInfo->carThreshold[i] * nightWeight + (f32)nightInfo->carThreshold[i] * dayWeight);
        }
        for (s32 i = 0; i < 9; i++) {
            out->copThreshold[i] = (u16)(s32)((f32)nightInfo->copThreshold[i] * nightWeight + (f32)nightInfo->copThreshold[i] * dayWeight);
        }
        out->gangPedDensity = (u16)(s32)((f32)nightInfo->gangPedDensity * nightWeight + (f32)nightInfo->gangPedDensity * dayWeight);
        out->pedDensity = (u16)(s32)((f32)nightInfo->pedDensity * nightWeight + (f32)nightInfo->pedDensity * dayWeight);
        out->copPedDensity = (u16)(s32)((f32)nightInfo->copPedDensity * nightWeight + (f32)nightInfo->copPedDensity * dayWeight);
        for (s32 i = 0; i < 9; i++) {
            out->pedThreshold[i] = (u16)(s32)((f32)nightInfo->pedThreshold[i] * nightWeight + (f32)nightInfo->pedThreshold[i] * dayWeight);
        }
    }

    if (FUN_002287e8(5, 19)) {
        out->pedGroup = dayInfo->pedGroup;
    } else {
        out->pedGroup = nightInfo->pedGroup;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/thezones", FUN_00368260);
#endif

INCLUDE_ASM("asm/nonmatchings/thezones", func_00368670);

s16 FUN_00368678(CTheZones* self, const CVectorPad* pos) {
    for (u16 i = 0; i < self->NumberOfAudioZones; i++) {
        CZone* z = FUN_00368230(self, self->AudioZoneArray[i]);
        if (FUN_00367528(self, pos, z)) {
            return (s16)i;
        }
    }
    return -1;
}
