#include "CWanted.h"
#include "CPool.h"
#include "CPed.h"
#include "CAutomobile.h"

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 D_00489EE8;
    extern s32 D_00489EEC;
    extern s32 CStats_WantedStarsAttained __asm__("D_004CD470");
    extern s32 CStats_WantedStarsEvaded __asm__("D_004CD478");

    void FUN_003ab280(CWanted* wanted);
    s32 FUN_003ab2a8(CWanted* wanted, s32 type, s32 id, const CVectorPad* pos, s32 reported, s32 policeDoesntCare);
    void FUN_003ab388(CWanted* wanted);
    void FUN_003ab458(CWanted* wanted, s32 type, const CVectorPad* pos, s32 policeDoesntCare);
    void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
    CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    void CPedSetLastPedState(CPed* ped, s32 state) __asm__("FUN_002190c0");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s32 GetRandomNumberInRange(u32 a, s32 b) __asm__("FUN_00443bc8");
    bool CPed_SetWanderPath(CPed* ped, s8 pathStateDest) __asm__("FUN_00206568");

#ifdef NON_MATCHING
    void CWanted_Initialise(CWanted* wanted) __asm__("FUN_003aa608");
    void FUN_003aa730(CWanted* wanted);
    void CWanted_Update(CWanted* wanted) __asm__("FUN_003aa760");
    void CWanted_UpdateWantedLevel(CWanted* wanted) __asm__("FUN_003aa918");
    void CWanted_RegisterCrime(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) __asm__("FUN_003aaad8");
    void CWanted_RegisterCrime_Immediately(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) __asm__("FUN_003aab08");
#else
    void FUN_003aa608(CWanted* wanted);
    void FUN_003aa730(CWanted* wanted);
    void CWanted_Update(CWanted* wanted) __asm__("FUN_003aa760");
    void FUN_003aa918(CWanted* wanted);
    void FUN_003aaad8(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare);
    void FUN_003aab08(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare);
#endif
    void CWanted_SetWantedLevel(CWanted* wanted, s32 level) __asm__("FUN_003aab80");
    void FUN_003aac38(CWanted* wanted, s32 level);
    void FUN_003aac80(CWanted* wanted, s32 level);
    void CWanted_SetMaximumWantedLevel(s32 level) __asm__("FUN_003aace0");
    s32 FUN_003aada0(CWanted* wanted);
    s32 FUN_003aadb0(CWanted* wanted);
    s32 FUN_003aade8(CWanted* wanted);
    s32 FUN_003aae20(CWanted* wanted);
#ifdef NON_MATCHING
    s32 CWanted_NumOfHelisRequired(CWanted* wanted) __asm__("FUN_003aae58");
    void CWanted_ClearCops(CWanted* wanted) __asm__("FUN_003aaeb0");
#else
    s32 FUN_003aae58(CWanted* wanted);
    void FUN_003aaeb0(CWanted* wanted);
#endif
    void CWanted_ResetPolicePursuit(CWanted* wanted) __asm__("FUN_003aaed8");
    s32 CWanted_WorkOutPolicePresence(f32 radius, const CVectorPad* pos) __asm__("FUN_003aafb0");
}

static inline f32 VecMag(f32 dx, f32 dy, f32 dz) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(dx * dx + dy * dy + dz * dz));
    return res;
}

#ifdef NON_MATCHING
void CWanted_Initialise(CWanted* wanted) {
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
#else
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
#endif

void FUN_003aa730(CWanted* wanted) {
    CWanted_ResetPolicePursuit(wanted);
#ifdef NON_MATCHING
    CWanted_Initialise(wanted);
#else
    FUN_003aa608(wanted);
#endif
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWanted_Update(CWanted* wanted) {
    if (m_snTimeInMilliseconds > wanted->m_nLastTimeSuspended + 20000) {
        wanted->m_nMinChaos = 0;
        wanted->m_nMinWantedLevel = 0;
    }

    if (m_snTimeInMilliseconds - (u32)wanted->m_nLastUpdateTime > 1000) {
        if (wanted->m_nWantedLevel < 2) {
            CVectorPad pos;
            FindPlayerCoors(&pos);
            if (!CWanted_WorkOutPolicePresence(18.0f, &pos)) {
                s32 chaos = wanted->m_nChaos - 1;
                wanted->m_nLastUpdateTime = m_snTimeInMilliseconds;
                wanted->m_nChaos = (chaos < 0) ? 0 : chaos;
                CWanted_UpdateWantedLevel(wanted);
            }
        } else {
            wanted->m_nLastUpdateTime = m_snTimeInMilliseconds;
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

#ifdef NON_MATCHING
void CWanted_UpdateWantedLevel(CWanted* wanted) {
    s32 oldLevel = wanted->m_nWantedLevel;
    if (wanted->m_nChaos > D_00489EEC) {
        wanted->m_nChaos = D_00489EEC;
    }

    if (wanted->m_nChaos >= 4800) {
        CStats_WantedStarsAttained += 6 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 6;
        wanted->m_MaximumLawEnforcerVehicles = 4;
        wanted->m_MaxCops = 10;
        wanted->m_RoadblockDensity = 30;
    } else if (wanted->m_nChaos >= 2400) {
        CStats_WantedStarsAttained += 5 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 5;
        wanted->m_MaximumLawEnforcerVehicles = 4;
        wanted->m_MaxCops = 8;
        wanted->m_RoadblockDensity = 24;
    } else if (wanted->m_nChaos >= 1200) {
        CStats_WantedStarsAttained += 4 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 4;
        wanted->m_MaximumLawEnforcerVehicles = 3;
        wanted->m_MaxCops = 6;
        wanted->m_RoadblockDensity = 18;
    } else if (wanted->m_nChaos >= 550) {
        CStats_WantedStarsAttained += 3 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 3;
        wanted->m_MaximumLawEnforcerVehicles = 3;
        wanted->m_MaxCops = 4;
        wanted->m_RoadblockDensity = 12;
    } else if (wanted->m_nChaos >= 180) {
        CStats_WantedStarsAttained += 2 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 2;
        wanted->m_MaximumLawEnforcerVehicles = 2;
        wanted->m_MaxCops = 3;
        wanted->m_RoadblockDensity = 0;
    } else if (wanted->m_nChaos >= 40) {
        CStats_WantedStarsAttained += 1 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 1;
        wanted->m_MaximumLawEnforcerVehicles = 1;
        wanted->m_MaxCops = 2;
        wanted->m_RoadblockDensity = 0;
    } else {
        if (wanted->m_nWantedLevel == 1) {
            CStats_WantedStarsEvaded++;
        }
        wanted->m_nWantedLevel = 0;
        wanted->m_MaximumLawEnforcerVehicles = 0;
        wanted->m_MaxCops = 0;
        wanted->m_RoadblockDensity = 0;
    }

    if (oldLevel != wanted->m_nWantedLevel) {
        wanted->m_nLastWantedLevelChange = m_snTimeInMilliseconds;
    }
}
#else
void FUN_003aa918(CWanted* wanted) {
    s32 oldLevel = wanted->m_nWantedLevel;
    if (wanted->m_nChaos > D_00489EEC) {
        wanted->m_nChaos = D_00489EEC;
    }

    if (wanted->m_nChaos >= 4800) {
        CStats_WantedStarsAttained += 6 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 6;
        wanted->m_MaximumLawEnforcerVehicles = 4;
        wanted->m_MaxCops = 10;
        wanted->m_RoadblockDensity = 30;
    } else if (wanted->m_nChaos >= 2400) {
        CStats_WantedStarsAttained += 5 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 5;
        wanted->m_MaximumLawEnforcerVehicles = 4;
        wanted->m_MaxCops = 8;
        wanted->m_RoadblockDensity = 24;
    } else if (wanted->m_nChaos >= 1200) {
        CStats_WantedStarsAttained += 4 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 4;
        wanted->m_MaximumLawEnforcerVehicles = 3;
        wanted->m_MaxCops = 6;
        wanted->m_RoadblockDensity = 18;
    } else if (wanted->m_nChaos >= 550) {
        CStats_WantedStarsAttained += 3 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 3;
        wanted->m_MaximumLawEnforcerVehicles = 3;
        wanted->m_MaxCops = 4;
        wanted->m_RoadblockDensity = 12;
    } else if (wanted->m_nChaos >= 180) {
        CStats_WantedStarsAttained += 2 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 2;
        wanted->m_MaximumLawEnforcerVehicles = 2;
        wanted->m_MaxCops = 3;
        wanted->m_RoadblockDensity = 0;
    } else if (wanted->m_nChaos >= 40) {
        CStats_WantedStarsAttained += 1 - wanted->m_nWantedLevel;
        wanted->m_nWantedLevel = 1;
        wanted->m_MaximumLawEnforcerVehicles = 1;
        wanted->m_MaxCops = 2;
        wanted->m_RoadblockDensity = 0;
    } else {
        if (wanted->m_nWantedLevel == 1) {
            CStats_WantedStarsEvaded++;
        }
        wanted->m_nWantedLevel = 0;
        wanted->m_MaximumLawEnforcerVehicles = 0;
        wanted->m_MaxCops = 0;
        wanted->m_RoadblockDensity = 0;
    }

    if (oldLevel != wanted->m_nWantedLevel) {
        wanted->m_nLastWantedLevelChange = m_snTimeInMilliseconds;
    }
}
#endif

#ifdef NON_MATCHING
void CWanted_RegisterCrime(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) {
    FUN_003ab2a8(wanted, type, id, pos, 0, policeDoesntCare);
}
#else
void FUN_003aaad8(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) {
    FUN_003ab2a8(wanted, type, id, pos, 0, policeDoesntCare);
}
#endif

#ifdef NON_MATCHING
void CWanted_RegisterCrime_Immediately(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) {
    if (!FUN_003ab2a8(wanted, type, id, pos, 0, policeDoesntCare)) {
        FUN_003ab458(wanted, type, pos, policeDoesntCare);
    }
}
#else
void FUN_003aab08(CWanted* wanted, s32 type, const CVectorPad* pos, s32 id, s32 policeDoesntCare) {
    if (!FUN_003ab2a8(wanted, type, id, pos, 0, policeDoesntCare)) {
        FUN_003ab458(wanted, type, pos, policeDoesntCare);
    }
}
#endif

#ifdef NON_MATCHING
void CWanted_SetWantedLevel(CWanted* wanted, s32 level) {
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
    CWanted_UpdateWantedLevel(wanted);
}
#else
/* Uses jtbl_004BC270 in asm/data/rodata.rodata.s */
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/wanted", FUN_003aab80);
#endif

void FUN_003aac38(CWanted* wanted, s32 level) {
    CWanted_SetMaximumWantedLevel(level);
    CWanted_SetWantedLevel(wanted, level);
#ifdef NON_MATCHING
    CWanted_UpdateWantedLevel(wanted);
#else
    FUN_003aa918(wanted);
#endif
}

void FUN_003aac80(CWanted* wanted, s32 level) {
    if (wanted->m_nWantedLevel < wanted->m_nMinWantedLevel) {
        CWanted_SetWantedLevel(wanted, wanted->m_nMinWantedLevel);
    }
    if (wanted->m_nWantedLevel < level) {
        CWanted_SetWantedLevel(wanted, level);
    }
}

#ifdef NON_MATCHING
void CWanted_SetMaximumWantedLevel(s32 level) {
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

#ifdef NON_MATCHING
s32 CWanted_NumOfHelisRequired(CWanted* wanted) {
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

void CWanted_ClearCops(CWanted* wanted) {
    for (s32 i = 9; i >= 0; i--) {
        wanted->m_pCops[i] = NULL;
    }
    wanted->m_CurrentCops = 0;
}
#else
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
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWanted_ResetPolicePursuit(CWanted* wanted) {
    for (s32 i = 0; i < 10; i++) {
        CPed* cop = wanted->m_pCops[i];
        if (cop != NULL) {
            cop->m_bIsInPursuit = 0;
            cop->m_objective = 0;
            cop->m_prevObjective = 0;
            CPedSetLastPedState(cop, 0);
            s32 pedState = cop->m_nPedState;
            if (pedState == 0x3A) {
                wanted->m_pCops[i] = NULL;
            } else if (pedState == 0x39) {
                wanted->m_pCops[i] = NULL;
            } else {
                u32 rnd = GetRandomNumber();
                s32 path = GetRandomNumberInRange(rnd, 8);
                CPed_SetWanderPath(cop, (s8)path);
                wanted->m_pCops[i] = NULL;
            }
        }
    }
    wanted->m_CurrentCops = 0;
}

s32 CWanted_WorkOutPolicePresence(f32 radius, const CVectorPad* pos) {
    s32 count = 0;

    CPool* pedPool = CPools::GetPedPool();
    for (s32 i = pedPool->m_nSize - 1; i >= 0; i--) {
        CPed* ped = pedPool->GetSlot<CPed>(i);
        if (ped != NULL) {
            s16 model = ped->m_nModelIndex;
            if (model == 8 || model == 9 || model == 10 || model == 11 ||
                model == 0x75 || model == 0x76 || model == 0x77) {
                f32 dx = pos->x - ped->GetPosition().x;
                f32 dy = pos->y - ped->GetPosition().y;
                f32 dz = pos->z - ped->GetPosition().z;
                if (VecMag(dx, dy, dz) < radius) {
                    count++;
                }
            }
        }
    }

    CPool* vehiclePool = CPools::GetVehiclePool();
    for (s32 i = vehiclePool->m_nSize - 1; i >= 0; i--) {
        CVehicle* vehicle = vehiclePool->GetSlot<CVehicle>(i, 0x8C0);
        if (vehicle != NULL) {
            s16 model = vehicle->m_nModelIndex;
            if (vehicle->m_bIsLawEnforcer ||
                model == 0x105 || model == 0xDB || model == 0xCF || model == 0xEA) {
                if (vehicle != FindPlayerVehicle()) {
                    u32 status = vehicle->m_nEntityStatus;
                    if (status != STATUS_ABANDONED && status != STATUS_WRECKED) {
                        f32 dx = pos->x - vehicle->GetPosition().x;
                        f32 dy = pos->y - vehicle->GetPosition().y;
                        f32 dz = pos->z - vehicle->GetPosition().z;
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
