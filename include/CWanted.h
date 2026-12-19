#ifndef CWANTED_H
#define CWANTED_H

#include "common.h"
#include "CVector.h"

class CPed;

enum eCrimeType {
    CRIME_NONE = 0,
    CRIME_POSSESSION_GUN = 1,
    CRIME_HIT_PED = 2,
    CRIME_HIT_COP = 3,
    CRIME_SHOOT_PED = 4,
    CRIME_SHOOT_COP = 5,
    CRIME_STEAL_CAR = 6,
    CRIME_RUN_REDLIGHT = 7,
    CRIME_RECKLESS_DRIVING = 8,
    CRIME_SPEEDING = 9,
    CRIME_RUNOVER_PED = 10,
    CRIME_RUNOVER_COP = 11,
    CRIME_SHOOT_HELI = 12,
    CRIME_PED_BURNED = 13,
    CRIME_COP_BURNED = 14,
    CRIME_VEHICLE_BURNED = 15,
    CRIME_DESTROYED_CESSNA = 16,
    CRIME_EXPLOSION = 17,
    CRIME_HIT_PED_NASTYWEAPON = 18,
    CRIME_HIT_COP_NASTYWEAPON = 19,
};

struct CCrimeBeingQd {
    s32 m_nType;
    s32 m_nId;
    u32 m_nTime;
    u32 m_pad0C;
    CVectorPad m_vecPosn;
    s32 m_bReported;
    s32 m_bPoliceDoesntCare;
    u32 m_pad28;
    u32 m_pad2C;
};

struct CWanted {
    s32 m_nChaos;
    s32 m_nMinChaos;
    s32 m_nLastUpdateTime;
    u32 m_nLastWantedLevelChange;
    u32 m_nLastTimeSuspended;
    f32 m_fCrimeSensitivity;
    u64 m_CurrentCops : 8;
    u64 m_MaxCops : 8;
    u64 m_MaximumLawEnforcerVehicles : 8;
    u64 m_CopsBeatingSuspect : 8;
    s64 m_RoadblockDensity : 16;
    u64 m_bIgnoredByCops : 1;
    u64 m_bIgnoredByEveryone : 1;
    u64 m_bSwatRequired : 1;
    u64 m_bFbiRequired : 1;
    u64 m_bArmyRequired : 1;
    s32 m_nWantedLevel;
    s32 m_nMinWantedLevel;
    u32 m_pad28;
    u32 m_pad2C;
    CCrimeBeingQd m_aCrimes[16];
    CPed* m_pCops[10];

    void ClearQdCrimes();
    bool AddCrimeToQ(eCrimeType type, s32 id, const CVectorPad& pos, bool reported, bool policeDoesntCare);
    void UpdateCrimesQ();
    void ReportCrimeNow(eCrimeType type, const CVectorPad& coors, bool policeDoesntCare);
};

#endif /* CWANTED_H */
