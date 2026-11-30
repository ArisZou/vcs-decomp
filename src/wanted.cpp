#include "CWanted.h"
#include "CPool.h"

extern "C" {
    extern u32 D_004CD104;
    extern s32 D_00489EE8;
    extern s32 D_00489EEC;
    extern s32 D_004CD470;
    extern s32 D_004CD478;
    extern CPool* D_00487A94;
    extern CPool* D_00487A98;

    void FUN_003ab280(CWanted* wanted);
    s32 FUN_003ab2a8(CWanted* wanted, s32 type, s32 id, const CVectorPad* pos, s32 reported, s32 policeDoesntCare);
    void FUN_003ab388(CWanted* wanted);
    void FUN_003ab458(CWanted* wanted, s32 type, const CVectorPad* pos, s32 policeDoesntCare);
    void FUN_0024a150(CVectorPad* out);
    u8* FUN_0024a2d0(void);
    void FUN_002190c0(u8* ped, s32 arg);
    u32 FUN_00408058(void);
    s32 FUN_00443bc8(u32 a, s32 b);
    void FUN_00206568(u8* ped, s8 arg);

    void FUN_003aa608(CWanted* wanted);
    void FUN_003aa730(CWanted* wanted);
    void FUN_003aa760(CWanted* wanted);
    void FUN_003aa918(CWanted* wanted);
    void FUN_003aaad8(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare);
    void FUN_003aab08(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare);
    void FUN_003aab80(CWanted* wanted, s32 level);
    void FUN_003aac38(CWanted* wanted, s32 level);
    void FUN_003aac80(CWanted* wanted, s32 level);
    void FUN_003aace0(s32 level);
    s32 FUN_003aada0(CWanted* wanted);
    s32 FUN_003aadb0(CWanted* wanted);
    s32 FUN_003aade8(CWanted* wanted);
    s32 FUN_003aae20(CWanted* wanted);
    s32 FUN_003aae58(CWanted* wanted);
    void FUN_003aaeb0(CWanted* wanted);
    void FUN_003aaed8(CWanted* wanted);
    s32 FUN_003aafb0(f32 radius, const CVectorPad* pos);
}

static inline f32 VecMag(f32 dx, f32 dy, f32 dz) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(dx * dx + dy * dy + dz * dz));
    return res;
}

void FUN_003aa608(CWanted* wanted) {
    wanted->m_CurrentCops = 0;
    wanted->m_MaxCops = 0;
    wanted->m_MaximumLawEnforcerVehicles = 0;
    wanted->m_RoadblockDensity = 0;
    wanted->m_fCrimeSensitivity = 1.0f;
    wanted->m_nChaos = 0;
    wanted->m_nMinChaos = 0;
    wanted->m_nLastUpdateTime = 0;
    wanted->m_nLastWantedLevelChange = 0;
    wanted->m_nLastTimeSuspended = 0;
    wanted->m_bIgnoredByCops = 0;
    wanted->m_bIgnoredByEveryone = 0;
    wanted->m_bSwatRequired = 0;
    wanted->m_bFbiRequired = 0;
    wanted->m_bArmyRequired = 0;
    wanted->m_nWantedLevel = 0;
    wanted->m_nMinWantedLevel = 0;
    wanted->m_CopsBeatingSuspect = 0;
    for (s32 i = 9; i >= 0; i--) {
        wanted->m_pCops[i] = NULL;
    }
    FUN_003ab280(wanted);
}

void FUN_003aa730(CWanted* wanted) {
    FUN_003aaed8(wanted);
    FUN_003aa608(wanted);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003aa760(CWanted* wanted) {
    if (D_004CD104 > wanted->m_nLastTimeSuspended + 20000) {
        wanted->m_nMinChaos = 0;
        wanted->m_nMinWantedLevel = 0;
    }

    if (D_004CD104 - (u32)wanted->m_nLastUpdateTime > 1000) {
        if (wanted->m_nWantedLevel < 2) {
            CVectorPad pos;
            FUN_0024a150(&pos);
            if (!FUN_003aafb0(18.0f, &pos)) {
                s32 chaos = wanted->m_nChaos - 1;
                wanted->m_nLastUpdateTime = D_004CD104;
                wanted->m_nChaos = (chaos < 0) ? 0 : chaos;
                FUN_003aa918(wanted);
            }
        } else {
            wanted->m_nLastUpdateTime = D_004CD104;
        }

        FUN_003ab388(wanted);

        u8 cops = 0;
        bool hasNull = false;
        bool needCompact = false;
        for (u8 i = 0; i < 10; i++) {
            if (wanted->m_pCops[i] != NULL) {
                if (hasNull) {
                    needCompact = true;
                }
                cops++;
            } else {
                hasNull = true;
            }
        }
        if (cops != wanted->m_CurrentCops) {
            wanted->m_CurrentCops = cops;
        }
        if (needCompact) {
            for (u8 i = 0; i < 10; i++) {
                if (wanted->m_pCops[i] == NULL) {
                    bool done = true;
                    for (u8 j = i; j < 10; j++) {
                        if (wanted->m_pCops[j] != NULL) {
                            wanted->m_pCops[i] = wanted->m_pCops[j];
                            wanted->m_pCops[j] = NULL;
                            done = false;
                            break;
                        }
                    }
                    if (done) {
                        return;
                    }
                }
            }
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/wanted", FUN_003aa760);
#endif

INCLUDE_ASM("asm/nonmatchings/wanted", func_003AA914);

void FUN_003aa918(CWanted* wanted) {
    s32 oldLevel = wanted->m_nWantedLevel;
    if (wanted->m_nChaos > D_00489EEC) {
        wanted->m_nChaos = D_00489EEC;
    }

    if (wanted->m_nChaos >= 4800) {
        D_004CD470 += 6 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 6;
        wanted->m_MaximumLawEnforcerVehicles = 4;
        wanted->m_MaxCops = 10;
        wanted->m_RoadblockDensity = 30;
    } else if (wanted->m_nChaos >= 2400) {
        D_004CD470 += 5 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 5;
        wanted->m_MaximumLawEnforcerVehicles = 4;
        wanted->m_MaxCops = 8;
        wanted->m_RoadblockDensity = 24;
    } else if (wanted->m_nChaos >= 1200) {
        D_004CD470 += 4 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 4;
        wanted->m_MaximumLawEnforcerVehicles = 3;
        wanted->m_MaxCops = 6;
        wanted->m_RoadblockDensity = 18;
    } else if (wanted->m_nChaos >= 550) {
        D_004CD470 += 3 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 3;
        wanted->m_MaximumLawEnforcerVehicles = 3;
        wanted->m_MaxCops = 4;
        wanted->m_RoadblockDensity = 12;
    } else if (wanted->m_nChaos >= 180) {
        D_004CD470 += 2 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 2;
        wanted->m_MaximumLawEnforcerVehicles = 2;
        wanted->m_MaxCops = 3;
        wanted->m_RoadblockDensity = 0;
    } else if (wanted->m_nChaos >= 40) {
        D_004CD470 += 1 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 1;
        wanted->m_MaximumLawEnforcerVehicles = 1;
        wanted->m_MaxCops = 2;
        wanted->m_RoadblockDensity = 0;
    } else {
        if (wanted->m_nWantedLevel == 1) {
            D_004CD478++;
        }
        wanted->m_nWantedLevel = 0;
        wanted->m_MaximumLawEnforcerVehicles = 0;
        wanted->m_MaxCops = 0;
        wanted->m_RoadblockDensity = 0;
    }

    if (oldLevel != wanted->m_nWantedLevel) {
        wanted->m_nLastWantedLevelChange = D_004CD104;
    }
}

void FUN_003aaad8(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) {
    FUN_003ab2a8(wanted, type, id, pos, 0, policeDoesntCare);
}

void FUN_003aab08(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) {
    if (!FUN_003ab2a8(wanted, type, id, pos, 0, policeDoesntCare)) {
        FUN_003ab458(wanted, type, pos, policeDoesntCare);
    }
}

#ifdef NON_MATCHING
void FUN_003aab80(CWanted* wanted, s32 level) {
    if (level > D_00489EE8) {
        level = D_00489EE8;
    }
    FUN_003ab280(wanted);
    switch (level) {
    case 0:
        wanted->m_nChaos = 0;
        break;
    case 1:
        wanted->m_nChaos = 60;
        break;
    case 2:
        wanted->m_nChaos = 200;
        break;
    case 3:
        wanted->m_nChaos = 570;
        break;
    case 4:
        wanted->m_nChaos = 1220;
        break;
    case 5:
        wanted->m_nChaos = 2420;
        break;
    case 6:
        wanted->m_nChaos = 4820;
        break;
    }
    FUN_003aa918(wanted);
}
#else
/* Uses jtbl_004BC270 in asm/data/rodata.rodata.s */
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/wanted", FUN_003aab80);
#endif

void FUN_003aac38(CWanted* wanted, s32 level) {
    FUN_003aace0(level);
    FUN_003aab80(wanted, level);
    FUN_003aa918(wanted);
}

void FUN_003aac80(CWanted* wanted, s32 level) {
    if (wanted->m_nWantedLevel < wanted->m_nMinWantedLevel) {
        FUN_003aab80(wanted, wanted->m_nMinWantedLevel);
    }
    if (wanted->m_nWantedLevel < level) {
        FUN_003aab80(wanted, level);
    }
}

#ifdef NON_MATCHING
void FUN_003aace0(s32 level) {
    switch (level) {
    case 0:
        D_00489EE8 = 0;
        D_00489EEC = 0;
        break;
    case 1:
        D_00489EE8 = 1;
        D_00489EEC = 110;
        break;
    case 2:
        D_00489EE8 = 2;
        D_00489EEC = 365;
        break;
    case 3:
        D_00489EE8 = 3;
        D_00489EEC = 875;
        break;
    case 4:
        D_00489EE8 = 4;
        D_00489EEC = 1800;
        break;
    case 5:
        D_00489EE8 = 5;
        D_00489EEC = 3600;
        break;
    case 6:
        D_00489EE8 = 6;
        D_00489EEC = 7200;
        break;
    }
}
#else
/* Uses jtbl_004BC290 in asm/data/rodata.rodata.s */
INCLUDE_ASM("asm/nonmatchings/wanted", FUN_003aace0);
#endif

s32 FUN_003aada0(CWanted* wanted) {
    return wanted->m_nWantedLevel > 2;
}

s32 FUN_003aadb0(CWanted* wanted) {
    return wanted->m_nWantedLevel == 4 || wanted->m_bSwatRequired;
}

s32 FUN_003aade8(CWanted* wanted) {
    return wanted->m_nWantedLevel == 5 || wanted->m_bFbiRequired;
}

s32 FUN_003aae20(CWanted* wanted) {
    return wanted->m_nWantedLevel == 6 || wanted->m_bArmyRequired;
}

s32 FUN_003aae58(CWanted* wanted) {
    if (wanted->m_bIgnoredByCops || wanted->m_bIgnoredByEveryone) {
        return 0;
    }
    switch (wanted->m_nWantedLevel) {
    case 3:
    case 4:
        return 1;
    case 5:
    case 6:
        return 1;
    default:
        return 0;
    }
}

void FUN_003aaeb0(CWanted* wanted) {
    for (s32 i = 9; i >= 0; i--) {
        wanted->m_pCops[i] = NULL;
    }
    wanted->m_CurrentCops = 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003aaed8(CWanted* wanted) {
    for (s32 i = 0; i < 10; i++) {
        u8* cop = (u8*)wanted->m_pCops[i];
        if (cop != NULL) {
            *(s32*)(cop + 0x908) = 0;
            *(s32*)(cop + 0x8A4) = 0;
            *(s32*)(cop + 0x280) = 0;
            FUN_002190c0(cop, 0);
            s32 obj = *(s32*)(cop + 0x8C4);
            if (obj == 0x3A) {
                wanted->m_pCops[i] = NULL;
            } else if (obj == 0x39) {
                wanted->m_pCops[i] = NULL;
            } else {
                u32 rnd = FUN_00408058();
                s32 r = FUN_00443bc8(rnd, 8);
                FUN_00206568(cop, (s8)r);
                wanted->m_pCops[i] = NULL;
            }
        }
    }
    wanted->m_CurrentCops = 0;
}

s32 FUN_003aafb0(f32 radius, const CVectorPad* pos) {
    s32 count = 0;
    CPool* vehPool = D_00487A94;
    for (s32 i = vehPool->m_nSize - 1; i >= 0; i--) {
        u8* veh = NULL;
        if (i >= 0 && i < vehPool->m_nSize && (vehPool->m_byteMap[i] & 0x80) == 0) {
            veh = (u8*)vehPool->m_pSlots + i * 0xD20;
        }
        if (veh != NULL) {
            s16 model = *(s16*)(veh + 0x56);
            if (model == 8 || model == 9 || model == 10 || model == 11 ||
                model == 0x75 || model == 0x76 || model == 0x77) {
                f32 dx = pos->x - *(f32*)(veh + 0x30);
                f32 dy = pos->y - *(f32*)(veh + 0x34);
                f32 dz = pos->z - *(f32*)(veh + 0x38);
                if (VecMag(dx, dy, dz) < radius) {
                    count++;
                }
            }
        }
    }

    CPool* pedPool = D_00487A98;
    for (s32 i = pedPool->m_nSize - 1; i >= 0; i--) {
        u8* ped = NULL;
        if (i >= 0 && i < pedPool->m_nSize && (pedPool->m_byteMap[i] & 0x80) == 0) {
            ped = (u8*)pedPool->m_pSlots + i * 0x8C0;
        }
        if (ped != NULL) {
            if ((*(u64*)(ped + 0x260) & 0x10000000000ULL) != 0 ||
                *(s16*)(ped + 0x56) == 0x105 ||
                *(s16*)(ped + 0x56) == 0xDB ||
                *(s16*)(ped + 0x56) == 0xCF ||
                *(s16*)(ped + 0x56) == 0xEA) {
                if (ped != FUN_0024a2d0()) {
                    u32 state = (*(u64*)(ped + 0x48) >> 4) & 0x1F;
                    if (state != 4 && state != 5) {
                        f32 dx = pos->x - *(f32*)(ped + 0x30);
                        f32 dy = pos->y - *(f32*)(ped + 0x34);
                        f32 dz = pos->z - *(f32*)(ped + 0x38);
                        if (VecMag(dx, dy, dz) < radius) {
                            count++;
                        }
                    }
                }
            }
        }
    }
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/wanted", FUN_003aaed8);
INCLUDE_ASM("asm/nonmatchings/wanted", FUN_003aafb0);
#endif
