#include "CWanted.h"

extern "C" {
    extern u32 D_004CD104;
    extern u16 D_004CD4CA;
    extern u8 D_00520D60[];
    extern const char D_004BC2B0[];

    s32 FUN_0040d4a8(void);
    void FUN_00473dc8(const char* msg);
    void FUN_002fa6a8(void* audio, s32 type, const CVectorPad* pos);
    void FUN_003aa918(CWanted* wanted);

    void FUN_003ab280(CWanted* wanted);
    s32 FUN_003ab2a8(CWanted* wanted, s32 type, s32 id, const CVectorPad* pos, s32 reported, s32 policeDoesntCare);
    void FUN_003ab388(CWanted* wanted);
    void FUN_003ab458(CWanted* wanted, s32 type, const CVectorPad* pos, s32 policeDoesntCare);
}

void FUN_003ab280(CWanted* wanted) {
    for (s32 i = 15; i >= 0; i--) {
        wanted->m_aCrimes[i].m_nType = CRIME_NONE;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003ab2a8(CWanted* wanted, s32 type, s32 id, const CVectorPad* pos, s32 reported, s32 policeDoesntCare) {
    CCrimeBeingQd* c = wanted->m_aCrimes;
    CCrimeBeingQd* end = &wanted->m_aCrimes[16];
    do {
        if (c->m_nType == type && c->m_nId == id) {
            if (c->m_bReported) {
                return 1;
            }
            if (reported) {
                c->m_bReported = reported;
            }
            return 0;
        }
        c++;
    } while (c < end);

    s32 i;
    for (i = 0; i < 16; i++) {
        if (wanted->m_aCrimes[i].m_nType == CRIME_NONE) {
            break;
        }
    }

    if (i < 16) {
        wanted->m_aCrimes[i].m_nType = type;
        wanted->m_aCrimes[i].m_nId = id;
        wanted->m_aCrimes[i].m_vecPosn = *pos;
        wanted->m_aCrimes[i].m_nTime = D_004CD104;
        wanted->m_aCrimes[i].m_bReported = reported;
        wanted->m_aCrimes[i].m_bPoliceDoesntCare = policeDoesntCare;
    }
    return 0;
}

void FUN_003ab388(CWanted* wanted) {
    CWanted* w = wanted;
    s32 i = 15;
    do {
        if (w->m_aCrimes[0].m_nType != CRIME_NONE) {
            if (D_004CD104 > w->m_aCrimes[0].m_nTime + 500) {
                if (!w->m_aCrimes[0].m_bReported) {
                    FUN_003ab458(wanted, w->m_aCrimes[0].m_nType, &w->m_aCrimes[0].m_vecPosn, w->m_aCrimes[0].m_bPoliceDoesntCare);
                    w->m_aCrimes[0].m_bReported = 1;
                }
            }
            if (D_004CD104 > w->m_aCrimes[0].m_nTime + 10000) {
                w->m_aCrimes[0].m_nType = CRIME_NONE;
            }
        }
        w = (CWanted*)((u8*)w + sizeof(CCrimeBeingQd));
        i--;
    } while (i >= 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/crime", FUN_003ab2a8);
INCLUDE_ASM("asm/nonmatchings/crime", FUN_003ab388);
#endif

#ifdef NON_MATCHING
void FUN_003ab458(CWanted* wanted, s32 type, const CVectorPad* pos, s32 policeDoesntCare) {
    f32 sensitivity;
    if (D_004CD4CA == 1) {
        sensitivity = wanted->m_fCrimeSensitivity * 0.3f;
    } else {
        sensitivity = wanted->m_fCrimeSensitivity;
    }

    s32 wantedLevelDrop = FUN_0040d4a8();
    if (wantedLevelDrop > 100) {
        wantedLevelDrop = 100;
    }

    f32 chaos = (1.0f - (f32)wantedLevelDrop * 0.01f) * sensitivity;
    if (policeDoesntCare) {
        chaos *= 0.333f;
    }

    switch (type) {
    case CRIME_POSSESSION_GUN:
        break;
    case CRIME_HIT_PED:
        wanted->m_nChaos += 5.0f * chaos;
        break;
    case CRIME_HIT_COP:
        wanted->m_nChaos += 45.0f * chaos;
        break;
    case CRIME_SHOOT_PED:
        wanted->m_nChaos += 30.0f * chaos;
        break;
    case CRIME_SHOOT_COP:
        wanted->m_nChaos += 80.0f * chaos;
        break;
    case CRIME_STEAL_CAR:
        wanted->m_nChaos += 15.0f * chaos;
        break;
    case CRIME_RUN_REDLIGHT:
        wanted->m_nChaos += 10.0f * chaos;
        break;
    case CRIME_RECKLESS_DRIVING:
        wanted->m_nChaos += 5.0f * chaos;
        break;
    case CRIME_SPEEDING:
        wanted->m_nChaos += 5.0f * chaos;
        break;
    case CRIME_RUNOVER_PED:
        wanted->m_nChaos += 18.0f * chaos;
        break;
    case CRIME_RUNOVER_COP:
        wanted->m_nChaos += 80.0f * chaos;
        break;
    case CRIME_SHOOT_HELI:
        wanted->m_nChaos += 400.0f * chaos;
        break;
    case CRIME_PED_BURNED:
        wanted->m_nChaos += 20.0f * chaos;
        break;
    case CRIME_COP_BURNED:
        wanted->m_nChaos += 80.0f * chaos;
        break;
    case CRIME_VEHICLE_BURNED:
        wanted->m_nChaos += 20.0f * chaos;
        break;
    case CRIME_DESTROYED_CESSNA:
        wanted->m_nChaos += 500.0f * chaos;
        break;
    case CRIME_EXPLOSION:
        wanted->m_nChaos += 25.0f * chaos;
        break;
    case CRIME_HIT_PED_NASTYWEAPON:
        wanted->m_nChaos += 35.0f * chaos;
        break;
    case CRIME_HIT_COP_NASTYWEAPON:
        wanted->m_nChaos += 100.0f * chaos;
        break;
    default:
        FUN_00473dc8(D_004BC2B0);
        break;
    }

    if (wanted->m_nChaos < wanted->m_nMinChaos) {
        wanted->m_nChaos = wanted->m_nMinChaos;
    }
    FUN_002fa6a8(D_00520D60, type, pos);
    FUN_003aa918(wanted);
}
#else
/* Uses jtbl_004BC2E0 in asm/data/rodata.rodata.s */
INCLUDE_ASM("asm/nonmatchings/crime", FUN_003ab458);
#endif

INCLUDE_ASM("asm/nonmatchings/crime", func_003AB6D0);
