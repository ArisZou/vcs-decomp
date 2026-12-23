#include "CWanted.h"

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u16 CDarkel_Status __asm__("D_004CD4CA");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern const char D_004BC2B0[];

    s32 CCullZones_GetWantedLevelDrop(void) __asm__("FUN_0040d4a8");
    void DPRINT(const char* msg) __asm__("FUN_00473dc8");
    void Audio_ReportFrontendEvent(void* audio, s32 type, const CVectorPad* pos) __asm__("FUN_002fa6a8");
    void CWanted_UpdateWantedLevel(CWanted* wanted) __asm__("FUN_003aa918");

    void FUN_003ab280(CWanted* wanted);
    s32 FUN_003ab2a8(CWanted* wanted, s32 type, s32 id, const CVectorPad* pos, s32 reported, s32 policeDoesntCare);
    void FUN_003ab388(CWanted* wanted);
    void FUN_003ab458(CWanted* wanted, s32 type, const CVectorPad* pos, s32 policeDoesntCare);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CWanted::ClearQdCrimes() {
    for (s32 i = 0; i < 16; i++) {
        m_aCrimes[i].m_nType = CRIME_NONE;
    }
}

bool CWanted::AddCrimeToQ(eCrimeType type, s32 id, const CVectorPad& pos, bool reported, bool policeDoesntCare) {
    s32 i;

    for (i = 0; i < 16; i++) {
        CCrimeBeingQd& crime = m_aCrimes[i];
        if (crime.m_nType == type && crime.m_nId == id) {
            if (crime.m_bReported) {
                return true;
            }
            if (reported) {
                crime.m_bReported = reported;
            }
            return false;
        }
    }

    for (i = 0; i < 16; i++) {
        CCrimeBeingQd& crime = m_aCrimes[i];
        if (crime.m_nType == CRIME_NONE) {
            crime.m_nType = type;
            crime.m_nId = id;
            crime.m_vecPosn = pos;
            crime.m_nTime = m_snTimeInMilliseconds;
            crime.m_bReported = reported;
            crime.m_bPoliceDoesntCare = policeDoesntCare;
            break;
        }
    }
    return false;
}

void CWanted::UpdateCrimesQ() {
    for (s32 i = 0; i < 16; i++) {
        CCrimeBeingQd& crime = m_aCrimes[i];
        if (crime.m_nType != CRIME_NONE) {
            if (m_snTimeInMilliseconds > crime.m_nTime + 500 && !crime.m_bReported) {
                ReportCrimeNow((eCrimeType)crime.m_nType, crime.m_vecPosn, crime.m_bPoliceDoesntCare != 0);
                crime.m_bReported = true;
            }
            if (m_snTimeInMilliseconds > crime.m_nTime + 10000) {
                crime.m_nType = CRIME_NONE;
            }
        }
    }
}

void FUN_003ab280(CWanted* wanted) {
    wanted->ClearQdCrimes();
}

s32 FUN_003ab2a8(CWanted* wanted, s32 type, s32 id, const CVectorPad* pos, s32 reported, s32 policeDoesntCare) {
    return wanted->AddCrimeToQ((eCrimeType)type, id, *pos, reported != 0, policeDoesntCare != 0) ? 1 : 0;
}

void FUN_003ab388(CWanted* wanted) {
    wanted->UpdateCrimesQ();
}
#else
void FUN_003ab280(CWanted* wanted) {
    for (s32 i = 15; i >= 0; i--) {
        wanted->m_aCrimes[i].m_nType = CRIME_NONE;
    }
}

INCLUDE_ASM("asm/nonmatchings/crime", FUN_003ab2a8);
INCLUDE_ASM("asm/nonmatchings/crime", FUN_003ab388);
#endif

#ifdef NON_MATCHING
void CWanted::ReportCrimeNow(eCrimeType type, const CVectorPad& coors, bool policeDoesntCare) {
    f32 sensitivity;
    if (CDarkel_Status == 1) {
        sensitivity = m_fCrimeSensitivity * 0.3f;
    } else {
        sensitivity = m_fCrimeSensitivity;
    }

    s32 wantedLevelDrop = CCullZones_GetWantedLevelDrop();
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
        m_nChaos += 5.0f * chaos;
        break;
    case CRIME_HIT_COP:
        m_nChaos += 45.0f * chaos;
        break;
    case CRIME_SHOOT_PED:
        m_nChaos += 30.0f * chaos;
        break;
    case CRIME_SHOOT_COP:
        m_nChaos += 80.0f * chaos;
        break;
    case CRIME_STEAL_CAR:
        m_nChaos += 15.0f * chaos;
        break;
    case CRIME_RUN_REDLIGHT:
        m_nChaos += 10.0f * chaos;
        break;
    case CRIME_RECKLESS_DRIVING:
        m_nChaos += 5.0f * chaos;
        break;
    case CRIME_SPEEDING:
        m_nChaos += 5.0f * chaos;
        break;
    case CRIME_RUNOVER_PED:
        m_nChaos += 18.0f * chaos;
        break;
    case CRIME_RUNOVER_COP:
        m_nChaos += 80.0f * chaos;
        break;
    case CRIME_SHOOT_HELI:
        m_nChaos += 400.0f * chaos;
        break;
    case CRIME_PED_BURNED:
        m_nChaos += 20.0f * chaos;
        break;
    case CRIME_COP_BURNED:
        m_nChaos += 80.0f * chaos;
        break;
    case CRIME_VEHICLE_BURNED:
        m_nChaos += 20.0f * chaos;
        break;
    case CRIME_DESTROYED_CESSNA:
        m_nChaos += 500.0f * chaos;
        break;
    case CRIME_EXPLOSION:
        m_nChaos += 25.0f * chaos;
        break;
    case CRIME_HIT_PED_NASTYWEAPON:
        m_nChaos += 35.0f * chaos;
        break;
    case CRIME_HIT_COP_NASTYWEAPON:
        m_nChaos += 100.0f * chaos;
        break;
    default:
        DPRINT(D_004BC2B0);
        break;
    }

    if (m_nChaos < m_nMinChaos) {
        m_nChaos = m_nMinChaos;
    }
    Audio_ReportFrontendEvent(DMAudio, type, &coors);
    CWanted_UpdateWantedLevel(this);
}

void FUN_003ab458(CWanted* wanted, s32 type, const CVectorPad* pos, s32 policeDoesntCare) {
    wanted->ReportCrimeNow((eCrimeType)type, *pos, policeDoesntCare != 0);
}
#else
/* Uses jtbl_004BC2E0 in asm/data/rodata.rodata.s */
INCLUDE_ASM("asm/nonmatchings/crime", FUN_003ab458);
#endif

INCLUDE_ASM("asm/nonmatchings/crime", func_003AB6D0);
