#include "common.h"
#include "CPlayerInfo.h"
#include "FrontendXtra.h"

extern "C" {
    extern s32 BestPositions[] __asm__("D_004CD468");
    extern s32 D_007419F8[];
    extern s32 D_00741A20[];
    extern s32 D_00741A48[];
    extern s32 D_00741A70[];
    extern s32 D_00741AA0[];
    extern s32 D_00741AD0[];
    extern s32 D_00741AF0[];
    extern s32 D_00741B10[];
    extern s32 D_00741B20[];
    extern s32 D_004CD4B8;
    extern s32 D_004CD4BC;
    extern s32 D_00741B30[];
    extern s32 D_00741B50[];
    extern f32 CStats_FavoriteRadioStationList[9] __asm__("D_00741B70");
    extern s32 LivesSavedWithAmbulance __asm__("D_004CD484");
    extern s32 CriminalsCaught __asm__("D_004CD488");
    extern s32 FiresExtinguished __asm__("D_004CD498");
    extern s32 HighestLevelVigilanteMission __asm__("D_004CD490");
    extern s32 HighestLevelAmbulanceMission __asm__("D_004CD494");
    extern s32 HighestLevelFireMission __asm__("D_004CD48C");
    extern s32 NumberKillFrenziesPassed __asm__("D_004CD4A0");
    extern s32 TotalNumberKillFrenzies __asm__("D_004CD4A4");
    extern s32 TotalNumberMissions __asm__("D_004CD4A8");
    extern f32 WeaponBudget __asm__("D_004CD4B0");
    extern u16 StatFlags __asm__("D_004CD4C8");
    extern s32 TotalLegitimateKills __asm__("D_004CD4C0");
    extern s32 KillsSinceLastCheckpoint __asm__("D_004CD4C4");
    extern s32 TimesArrested __asm__("D_004CD398");
    extern s32 TimesDied __asm__("D_004CD394");
    extern s32 HelisDestroyed __asm__("D_004CD464");
    extern u8 CPlayerInfo_m_nMoney[] __asm__("D_004E49CC");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 bHasPlayerCheated __asm__("D_00487A54");
    extern s32 CStats_CheatedCount __asm__("D_004CD43C");
    extern s32 RoundsFiredByPlayer __asm__("D_004CD460");
    extern s32 CStats_BulletsThatHit __asm__("D_004CD474");
    extern f32 ProgressMade __asm__("D_004CD18C");
    extern f32 TotalProgressInGame __asm__("D_004CD190");

    extern s32 CarsExploded __asm__("D_004CD450");
    extern s32 PeopleKilledByOthers __asm__("D_004CD454");
    extern s32 PeopleKilledByPlayer __asm__("D_004CD458");
    extern s32 BoatsExploded __asm__("D_004CD45C");
    extern s32 PedsKilledOfThisType[] __asm__("D_00741998");
    extern s32 TyresPopped __asm__("D_004CD154");
    extern s32 KgsOfExplosivesUsed __asm__("D_004CD46C");
    extern s32 CStats_WantedStarsAttained __asm__("D_004CD470");
    extern s32 HeadsPopped __asm__("D_004CD2FC");
    extern s32 CStats_DaysPassed __asm__("D_004CD354");
    extern s32 CStats_WantedStarsEvaded __asm__("D_004CD478");
    extern s32 Sprayings __asm__("D_004CD47C");
    extern s32 MaximumJumpHeight __asm__("D_004CD198");
    extern s32 SafeHouseVisits __asm__("D_004CD480");
    extern s32 MaximumJumpSpins __asm__("D_004CD1A0");
    extern s32 MaximumJumpDistance __asm__("D_004CD194");
    extern s32 NumberOfUniqueJumpsFound __asm__("D_004CD1A8");
    extern s32 MaximumJumpFlips __asm__("D_004CD19C");
    extern s32 MissionsGiven __asm__("D_004CD1B8");
    extern s32 BestStuntJump __asm__("D_004CD1A4");
    extern s32 PassengersDroppedOffWithTaxi __asm__("D_004CD1B0");
    extern s32 TotalNumberOfUniqueJumps __asm__("D_004CD1AC");
    extern s32 DistanceTravelledOnFoot __asm__("D_004CD38C");
    extern s32 D_004CD1C8;
    extern s32 DistanceTravelledByCar __asm__("D_004CD37C");
    extern s32 MoneyMadeWithTaxi __asm__("D_004CD1B4");
    extern s32 DistanceTravelledByBoat __asm__("D_004CD384");
    extern s32 DistanceTravelledBySwimming __asm__("D_004CD388");
    extern s32 DistanceTravelledByBike __asm__("D_004CD380");
    extern s32 DistanceTravelledByHelicopter __asm__("D_004CD378");
    extern s32 PhotosTaken __asm__("D_004CD49C");
    extern s32 TimesDrowned __asm__("D_004CD2F8");
    extern s32 SeagullsKilled __asm__("D_004CD4AC");
    extern s32 LongestWheelie __asm__("D_004CD368");
    extern s32 LongestStoppie __asm__("D_004CD370");
    extern s32 Longest2Wheel __asm__("D_004CD360");
    extern s32 LongestWheelieDist __asm__("D_004CD36C");
    extern s32 LongestStoppieDist __asm__("D_004CD374");
    extern s32 Longest2WheelDist __asm__("D_004CD364");
    extern s32 LongestFaceplantDist __asm__("D_004CD1D4");
    extern s32 AutoPaintingBudget __asm__("D_004CD4B4");
    extern s32 PropertyDamage __asm__("D_004CD150");
    extern s32 HighestChaseValue __asm__("D_004CD390");
    extern u8 D_004CD1E8[];
    extern s32 D_0072D3D8[];
    extern s32 D_004CD1FC;
    extern s32 D_004CD208;
    extern s32 D_004CD200;
    extern s32 D_004CD274;
    extern s32 D_004CD204;
    extern s32 D_004CD27C;
    extern s32 D_004CD270;
    extern u8 D_004CD281;
    extern s32 D_004CD278;
    extern u8 D_004CD283;
    extern u8 D_004CD280;
    extern u8 D_004CD282;
    extern u8 LastMissionPassedName[] __asm__("D_004CD1C0");
    extern s32 IndustrialPassed __asm__("D_004CD264");
    extern s32 CommercialPassed __asm__("D_004CD268");
    extern s32 SuburbanPassed __asm__("D_004CD26C");
    extern s32 PamphletMissionPassed __asm__("D_004CD188");
    extern s32 D_004CD440;
    extern u16 D_004CD1E2;
    extern u16 D_004CD1E0;
    extern s32 D_004CD1DC;
    extern s32 D_004CD1D8;
    extern s32 D_004CD250;
    extern s32 D_004CD24C;
    extern s32 D_004CD298;
    extern s32 D_004CD254;
    extern s32 D_004CD1F0;
    extern s32 D_004CD1D0;
    extern s32 D_004CD220;
    extern s32 D_004CD21C;
    extern s32 D_004CD20C;
    extern s32 D_004CD284;
    extern s32 D_004CD210;
    extern s32 D_004CD214;
    extern s32 D_004CD218;
    extern s32 D_004CD224;
    extern s32 D_004CD228;
    extern s32 D_004CD22C;
    extern s32 D_004CD230;
    extern s32 D_004CD234;
    extern s32 D_004CD238;
    extern s32 D_004CD288;
    extern s32 D_004CD23C;
    extern s32 D_004CD240;
    extern s32 D_004CD28C;
    extern s32 D_004CD290;
    extern s32 D_004CD244;
    extern s32 D_004CD294;
    extern s32 D_004CD248;
    extern s32 D_004CD1F4;
    extern s32 D_004CD1F8;
    extern s32 D_004CD258;
    extern s32 D_004CD25C;
    extern s32 D_004CD260;

    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern char D_004B0DC0[];
    extern char D_004B0DC8[];
    extern char D_004B0DD0[];
    extern char D_004B0DD8[];
    extern char D_004B0DE0[];
    extern char D_004B0DE8[];
    extern char D_004B0DF0[];
    extern char D_004B0DF8[];
    extern char D_004B0E00[];
    extern char D_004B0E08[];
    extern char D_004B0E10[];
    extern char D_004B0E18[];
    extern char D_004B0E20[];
    extern char D_004B0E28[];
    extern char D_004B0E30[];
    extern char D_004B0E38[];
    extern char D_004B0E40[];
    extern char D_004B0E48[];
    extern char D_004B0E50[];
    extern char D_004B0E58[];
    extern char D_004B0E60[];
    extern char D_004B0E68[];
    extern char D_004B0E70[];
    extern char D_004B0E78[];
    extern char D_004B0E80[];
    extern char D_004B0E88[];
    extern char D_004B0E90[];
    extern char D_004B0E98[];
    extern char D_004B0EA0[];
    extern char D_004B0EA8[];
    extern char D_004B0EB0[];
    extern char D_004B0EB8[];
    extern char D_004B0EC0[];
    extern char D_004B0EC8[];
    extern char D_004B0ED0[];
    extern char D_004B0ED8[];
    extern char D_004B0EE0[];
    extern char D_004B0EE8[];
    extern char D_004B0EF0[];
    extern char D_004B0EF8[];
    extern char D_004B0F00[];
    extern char D_004B0F08[];
    extern char D_004B0F10[];
    extern char D_004B0F18[];
    extern char D_004B0F20[];
    extern char D_004B0F28[];
    extern char D_004B0F30[];
    extern char D_004B0F38[];
    extern char D_004B0F40[];
    extern char D_004B0F48[];
    extern char D_004B0F50[];
    extern char D_004B0F58[];
    extern char D_004B0F60[];
    extern char D_004B0F68[];
    extern char D_004B0F70[];
    extern char D_004B0F78[];
    extern char D_004B0F80[];

    extern char D_004B0F88[];
    extern char D_004B0F90[];
    extern char D_004B0F98[];
    extern char D_004B0FA0[];
    extern char D_004B0FA8[];
    extern char D_004B0FB0[];
    extern char D_004B0FB8[];
    extern char D_004B0FC0[];
    extern char D_004B0FC8[];
    extern char D_004B0FD0[];
    extern char D_004B0FD8[];
    extern char D_004B0FE0[];
    extern char D_004B0FE8[];
    extern char D_004B0FF0[];
    extern char D_004B0FF8[];
    extern char D_004B1000[];
    extern char D_004B1008[];
    extern char D_004B1010[];
    extern char D_004B1018[];
    extern char D_004B1020[];
    extern char D_004B1028[];
    extern u8 DMAudio[] __asm__("D_00520D60");

    f32* Audio_GetRadioState(void* audio) __asm__("FUN_002facb0");
    void InitFXString(FXString* out, const char* str, void* tmp) __asm__("FUN_00471070");

    void CStats_Init(void) __asm__("FUN_00289c20");
    void CStats_UpdateMaxArrayStat(s32 idx, s32 val) __asm__("FUN_0028a270");
    void CStats_UpdateMinArrayStat(s32 idx, s32 val) __asm__("FUN_0028a298");
    void FUN_0028a2c0(s32 idx, s32 val);
    void FUN_0028a2f0(s32 idx, s32 val);
    void FUN_0028a320(s32 idx, s32 val);
    void FUN_0028a350(s32 idx, s32 val);
    void FUN_0028a380(s32 idx, s32 val);
    void FUN_0028a3b0(s32 idx, s32 val);
    void FUN_0028a3e0(s32 idx, s32 val);
    void FUN_0028a410(s32 idx, s32 val);
    void CStats_UpdateMinPosStat(s32 val) __asm__("FUN_0028a440");
    void CStats_UpdateMinPosStat2(s32 val) __asm__("FUN_0028a468");
    void FUN_0028a490(s32 idx, s32 val);
    void FUN_0028a4c0(s32 idx, s32 val);
    s32 CStats_UpdatePrefs(void) __asm__("FUN_0028a4f0");
    f32 CStats_GetPref(s32 idx) __asm__("FUN_0028a560");
    s32 CStats_FindMaxPref(void) __asm__("FUN_0028a578");
    s32 CStats_FindMinPref(void) __asm__("FUN_0028a5c8");
    void CStats_IncrementStat4CD484(void) __asm__("FUN_0028a618");
    void CStats_IncrementStat4CD488(void) __asm__("FUN_0028a630");
    void CStats_IncrementStat4CD498(void) __asm__("FUN_0028a648");
    void CStats_UpdateMaxStat4CD490(s32 val) __asm__("FUN_0028a660");
    void CStats_UpdateMaxStat4CD494(s32 val) __asm__("FUN_0028a678");
    void CStats_UpdateMaxStat4CD48C(s32 val) __asm__("FUN_0028a690");
    FXString* FindCriminalRatingString(FXString* out) __asm__("FUN_0028a6b0");
    char* CStats_FindChaseRatingString(f32 val) __asm__("FUN_0028ace0");
    void CStats_IncrementStat4CD4A0(void) __asm__("FUN_0028afc0");
    void CStats_SetStat4CD4A4(s32 val) __asm__("FUN_0028afd8");
    void CStats_IncrementStat4CD4A8(void) __asm__("FUN_0028afe8");
    void CStats_AddStat4CD4B0(s32 val) __asm__("FUN_0028b000");
    void CStats_SetFlagBit4CD4C8(u8 bit) __asm__("FUN_0028b020");
    void FUN_0028b060(u8 bit);
    void CStats_CommitStat4CD4C4To4CD4C0(void) __asm__("FUN_0028b0a0");
    void CStats_ResetStat4CD4C4(void) __asm__("FUN_0028b0c0");
    s32 CStats_FindCriminalRatingNumber(void) __asm__("FUN_0028b0d0");
    f32 CStats_GetPercentageProgress(void) __asm__("FUN_0028b270");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scheduling diff only)
#define CLEAR_ARR(arr, count, val) for (i = 0; i < (count); i++) (arr)[i] = (val)

void CStats_Init(void) {
    s32 i;

    CarsExploded = 0;
    PeopleKilledByOthers = 0;
    PeopleKilledByPlayer = 0;
    BoatsExploded = 0;
    RoundsFiredByPlayer = 0;
    CLEAR_ARR(PedsKilledOfThisType, 23, 0);
    HelisDestroyed = 0;
    ProgressMade = 0.0f;
    TyresPopped = 0;
    KgsOfExplosivesUsed = 0;
    CStats_WantedStarsAttained = 0;
    CStats_BulletsThatHit = 0;
    TimesArrested = 0;
    HeadsPopped = 0;
    CStats_DaysPassed = 0;
    CStats_WantedStarsEvaded = 0;
    Sprayings = 0;
    TimesDied = 0;
    MaximumJumpHeight = 0;
    SafeHouseVisits = 0;
    MaximumJumpSpins = 0;
    MaximumJumpDistance = 0;
    NumberOfUniqueJumpsFound = 0;
    MaximumJumpFlips = 0;
    MissionsGiven = 0;
    BestStuntJump = 0;
    PassengersDroppedOffWithTaxi = 0;
    TotalNumberOfUniqueJumps = 0;
    DistanceTravelledOnFoot = 0;
    D_004CD1C8 = 0;
    DistanceTravelledByCar = 0;
    MoneyMadeWithTaxi = 0;
    DistanceTravelledByBoat = 0;
    DistanceTravelledBySwimming = 0;
    LivesSavedWithAmbulance = 0;
    DistanceTravelledByBike = 0;
    CriminalsCaught = 0;
    DistanceTravelledByHelicopter = 0;
    HighestLevelVigilanteMission = 0;
    HighestLevelAmbulanceMission = 0;
    HighestLevelFireMission = 0;
    FiresExtinguished = 0;
    PhotosTaken = 0;
    NumberKillFrenziesPassed = 0;
    TotalNumberKillFrenzies = 0;
    TotalNumberMissions = 0;
    TimesDrowned = 0;
    SeagullsKilled = 0;
    WeaponBudget = 0.0f;
    LongestWheelie = 0;
    LongestStoppie = 0;
    Longest2Wheel = 0;
    LongestWheelieDist = 0;
    LongestStoppieDist = 0;
    Longest2WheelDist = 0;
    LongestFaceplantDist = 0;
    AutoPaintingBudget = 0;
    PropertyDamage = 0;
    HighestChaseValue = 0;
    CStats_CheatedCount = 0;
    CLEAR_ARR(BestPositions, 1, 0);
    CLEAR_ARR(D_007419F8, 9, 0x7fffffff);
    CLEAR_ARR(D_00741A20, 9, 0);
    CLEAR_ARR(D_00741A48, 9, 0);
    CLEAR_ARR(D_00741A70, 12, 0);
    CLEAR_ARR(D_00741AA0, 12, 0);
    CLEAR_ARR(D_00741AD0, 8, 0);
    CLEAR_ARR(D_00741AF0, 8, 0);
    CLEAR_ARR(D_00741B10, 4, 0);
    CLEAR_ARR(D_00741B20, 4, 0);
    CLEAR_ARR(D_00741B30, 8, 0);
    CLEAR_ARR(D_00741B50, 8, 0);
    for (i = 0; i < 6; i++) {
        D_004CD1E8[i] = 0;
    }
    CLEAR_ARR(D_0072D3D8, 6, 0);
    D_004CD4B8 = 0;
    D_004CD1FC = 0;
    D_004CD4BC = 0;
    D_004CD208 = 0;
    D_004CD200 = 0;
    D_004CD274 = 0;
    D_004CD204 = 0;
    D_004CD27C = 0;
    D_004CD270 = 0;
    D_004CD281 = 0;
    D_004CD278 = 0;
    D_004CD283 = 0;
    D_004CD280 = 0;
    D_004CD282 = 0;
    TotalLegitimateKills = 0;
    KillsSinceLastCheckpoint = 0;
    for (i = 0; i < 8; i++) {
        LastMissionPassedName[i] = 0;
    }
    IndustrialPassed = 0;
    CommercialPassed = 0;
    SuburbanPassed = 0;
    PamphletMissionPassed = 0;
    D_004CD440 = 0;
    CStats_UpdatePrefs();
    StatFlags = 0;
    D_004CD1E2 = 0;
    D_004CD1E0 = 0;
    D_004CD1DC = 0;
    D_004CD1D8 = 0;
    D_004CD250 = 0;
    D_004CD24C = 0;
    D_004CD298 = 0;
    D_004CD254 = 0;
    D_004CD1F0 = 0;
    D_004CD1D0 = 0;
    D_004CD220 = 0;
    D_004CD21C = 0;
    D_004CD20C = 0;
    D_004CD284 = 0;
    D_004CD210 = 0x7fffffff;
    D_004CD214 = 0x7fffffff;
    D_004CD218 = 0x7fffffff;
    D_004CD224 = 0;
    D_004CD228 = 0;
    D_004CD22C = 0;
    D_004CD230 = 0;
    D_004CD234 = 0;
    D_004CD238 = 0x7fffffff;
    D_004CD288 = 0x7fffffff;
    D_004CD23C = 0x7fffffff;
    D_004CD240 = 0x7fffffff;
    D_004CD28C = 0x7fffffff;
    D_004CD290 = 0x7fffffff;
    D_004CD244 = 0x7fffffff;
    D_004CD294 = 0x7fffffff;
    D_004CD248 = 0x7fffffff;
    D_004CD1F4 = 0;
    D_004CD1F8 = 0;
    D_004CD258 = 0x7fffffff;
    D_004CD25C = 0;
    D_004CD260 = 0;
}
#undef CLEAR_ARR
#else
INCLUDE_ASM("asm/nonmatchings/stats", FUN_00289c20);
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxArrayStat(s32 idx, s32 val) {
    s32 cur = BestPositions[idx];
    if (cur <= val) {
        cur = val;
    }
    BestPositions[idx] = cur;
}
#else
extern "C" void FUN_0028a270(s32 idx, s32 val) {
    s32 cur = BestPositions[idx];
    if (cur <= val) {
        cur = val;
    }
    BestPositions[idx] = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMinArrayStat(s32 idx, s32 val) {
    s32 cur = D_007419F8[idx];
    if (val <= cur) {
        cur = val;
    }
    D_007419F8[idx] = cur;
}
#else
extern "C" void FUN_0028a298(s32 idx, s32 val) {
    s32 cur = D_007419F8[idx];
    if (val <= cur) {
        cur = val;
    }
    D_007419F8[idx] = cur;
}
#endif

static inline void UpdateMinPosArray(s32* arr, s32 idx, s32 val) {
    s32* p = &arr[idx];
    s32 cur = *p;
    if (cur == 0) {
        *p = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    *p = cur;
}

void FUN_0028a2c0(s32 idx, s32 val) { UpdateMinPosArray(D_00741A20, idx, val); }
void FUN_0028a2f0(s32 idx, s32 val) { UpdateMinPosArray(D_00741A48, idx, val); }
void FUN_0028a320(s32 idx, s32 val) { UpdateMinPosArray(D_00741A70, idx, val); }
void FUN_0028a350(s32 idx, s32 val) { UpdateMinPosArray(D_00741AA0, idx, val); }
void FUN_0028a380(s32 idx, s32 val) { UpdateMinPosArray(D_00741AD0, idx, val); }
void FUN_0028a3b0(s32 idx, s32 val) { UpdateMinPosArray(D_00741AF0, idx, val); }
void FUN_0028a3e0(s32 idx, s32 val) { UpdateMinPosArray(D_00741B10, idx, val); }
void FUN_0028a410(s32 idx, s32 val) { UpdateMinPosArray(D_00741B20, idx, val); }

#ifdef NON_MATCHING
void CStats_UpdateMinPosStat(s32 val) {
    s32 cur = D_004CD4B8;
    if (cur == 0) {
        D_004CD4B8 = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    D_004CD4B8 = cur;
}
#else
extern "C" void FUN_0028a440(s32 val) {
    s32 cur = D_004CD4B8;
    if (cur == 0) {
        D_004CD4B8 = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    D_004CD4B8 = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMinPosStat2(s32 val) {
    s32 cur = D_004CD4BC;
    if (cur == 0) {
        D_004CD4BC = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    D_004CD4BC = cur;
}
#else
extern "C" void FUN_0028a468(s32 val) {
    s32 cur = D_004CD4BC;
    if (cur == 0) {
        D_004CD4BC = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    D_004CD4BC = cur;
}
#endif

void FUN_0028a490(s32 idx, s32 val) { UpdateMinPosArray(D_00741B30, idx, val); }
void FUN_0028a4c0(s32 idx, s32 val) { UpdateMinPosArray(D_00741B50, idx, val); }

#ifdef NON_MATCHING
s32 CStats_UpdatePrefs(void) {
    s32 allZero = 1;
    f32* prefs = Audio_GetRadioState(DMAudio);
    for (s32 i = 0; i < 9; i++) {
        f32 v = prefs[i];
        CStats_FavoriteRadioStationList[i] = v;
        if (v != 0.0f) {
            allZero = 0;
        }
    }
    return allZero;
}
#else
extern "C" s32 FUN_0028a4f0(void) {
    s32 allZero = 1;
    f32* prefs = Audio_GetRadioState(DMAudio);
    for (s32 i = 0; i < 9; i++) {
        f32 v = prefs[i];
        CStats_FavoriteRadioStationList[i] = v;
        if (v != 0.0f) {
            allZero = 0;
        }
    }
    return allZero;
}
#endif

#ifdef NON_MATCHING
f32 CStats_GetPref(s32 idx) {
    return CStats_FavoriteRadioStationList[idx];
}
#else
extern "C" f32 FUN_0028a560(s32 idx) {
    return CStats_FavoriteRadioStationList[idx];
}
#endif

#ifdef NON_MATCHING
s32 CStats_FindMaxPref(void) {
    s32 bestIdx = 0;
    f32 bestVal = CStats_FavoriteRadioStationList[0];
    for (s32 i = 1; i < 9; i++) {
        if (CStats_FavoriteRadioStationList[i] > bestVal) {
            bestVal = CStats_FavoriteRadioStationList[i];
            bestIdx = i;
        }
    }
    return bestIdx;
}
#else
extern "C" s32 FUN_0028a578(void) {
    s32 bestIdx = 0;
    f32 bestVal = CStats_FavoriteRadioStationList[0];
    for (s32 i = 1; i < 9; i++) {
        if (CStats_FavoriteRadioStationList[i] > bestVal) {
            bestVal = CStats_FavoriteRadioStationList[i];
            bestIdx = i;
        }
    }
    return bestIdx;
}
#endif

#ifdef NON_MATCHING
s32 CStats_FindMinPref(void) {
    s32 bestIdx = 0;
    f32 bestVal = CStats_FavoriteRadioStationList[0];
    for (s32 i = 1; i < 9; i++) {
        if (CStats_FavoriteRadioStationList[i] < bestVal) {
            bestVal = CStats_FavoriteRadioStationList[i];
            bestIdx = i;
        }
    }
    return bestIdx;
}
#else
extern "C" s32 FUN_0028a5c8(void) {
    s32 bestIdx = 0;
    f32 bestVal = CStats_FavoriteRadioStationList[0];
    for (s32 i = 1; i < 9; i++) {
        if (CStats_FavoriteRadioStationList[i] < bestVal) {
            bestVal = CStats_FavoriteRadioStationList[i];
            bestIdx = i;
        }
    }
    return bestIdx;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD484(void) {
    LivesSavedWithAmbulance++;
}
#else
extern "C" void FUN_0028a618(void) {
    LivesSavedWithAmbulance++;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD488(void) {
    CriminalsCaught++;
}
#else
extern "C" void FUN_0028a630(void) {
    CriminalsCaught++;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD498(void) {
    FiresExtinguished++;
}
#else
extern "C" void FUN_0028a648(void) {
    FiresExtinguished++;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxStat4CD490(s32 val) {
    s32 cur = HighestLevelVigilanteMission;
    if (cur <= val) {
        cur = val;
    }
    HighestLevelVigilanteMission = cur;
}
#else
extern "C" void FUN_0028a660(s32 val) {
    s32 cur = HighestLevelVigilanteMission;
    if (cur <= val) {
        cur = val;
    }
    HighestLevelVigilanteMission = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxStat4CD494(s32 val) {
    s32 cur = HighestLevelAmbulanceMission;
    if (cur <= val) {
        cur = val;
    }
    HighestLevelAmbulanceMission = cur;
}
#else
extern "C" void FUN_0028a678(s32 val) {
    s32 cur = HighestLevelAmbulanceMission;
    if (cur <= val) {
        cur = val;
    }
    HighestLevelAmbulanceMission = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxStat4CD48C(s32 val) {
    s32 cur = HighestLevelFireMission;
    if (cur <= val) {
        cur = val;
    }
    HighestLevelFireMission = cur;
}
#else
extern "C" void FUN_0028a690(s32 val) {
    s32 cur = HighestLevelFireMission;
    if (cur <= val) {
        cur = val;
    }
    HighestLevelFireMission = cur;
}
#endif

INCLUDE_ASM("asm/nonmatchings/stats", func_0028A6A8);

struct Unk4E4910 {
    u8 pad0[0xbc];
    s32 f_bc;
    s32 f_c0;
    u8 pad1[400 - 0xc4];
};

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// Returns the criminal rating string for the current player in `out`.
#define RET_RATING(str) do { InitFXString(out, (str), tmp); return out; } while (0)

FXString* FindCriminalRatingString(FXString* out) {
    s32 rating = CStats_FindCriminalRatingNumber();
    u8 tmp[16];
    if (rating < 0) {
        if (rating >= -499) RET_RATING(D_004B0DC0);
        else if (rating >= -1999) RET_RATING(D_004B0DC8);
        else if (rating >= -3999) RET_RATING(D_004B0DD0);
        else if (rating >= -5999) RET_RATING(D_004B0DD8);
        else RET_RATING(D_004B0DE0);
    } else if (rating < 20) {
        RET_RATING(D_004B0DE8);
    } else if (rating < 50) {
        RET_RATING(D_004B0DF0);
    } else if (rating < 75) {
        RET_RATING(D_004B0DF8);
    } else if (rating < 100) {
        RET_RATING(D_004B0E00);
    } else if (rating < 120) {
        RET_RATING(D_004B0E08);
    } else if (rating < 150) {
        RET_RATING(D_004B0E10);
    } else if (rating < 200) {
        RET_RATING(D_004B0E18);
    } else if (rating < 240) {
        RET_RATING(D_004B0E20);
    } else if (rating < 270) {
        RET_RATING(D_004B0E28);
    } else if (rating < 300) {
        RET_RATING(D_004B0E30);
    } else if (rating < 335) {
        RET_RATING(D_004B0E38);
    } else if (rating < 370) {
        RET_RATING(D_004B0E40);
    } else if (rating < 400) {
        RET_RATING(D_004B0E48);
    } else if (rating < 450) {
        RET_RATING(D_004B0E50);
    } else if (rating < 500) {
        RET_RATING(D_004B0E58);
    } else if (rating < 550) {
        RET_RATING(D_004B0E60);
    } else if (rating < 600) {
        RET_RATING(D_004B0E68);
    } else if (rating < 610) {
        RET_RATING(D_004B0E70);
    } else if (rating < 650) {
        RET_RATING(D_004B0E78);
    } else if (rating < 700) {
        RET_RATING(D_004B0E80);
    } else if (rating < 850) {
        RET_RATING(D_004B0E88);
    } else if (rating < 1000) {
        RET_RATING(D_004B0E90);
    } else if (rating < 1005) {
        RET_RATING(D_004B0E98);
    } else if (rating < 1150) {
        RET_RATING(D_004B0EA0);
    } else if (rating < 1300) {
        if (TimesArrested > 0) {
            RET_RATING(D_004B0EA8);
        } else {
            RET_RATING(D_004B0EA0);
        }
    } else if (rating < 1500) {
        RET_RATING(D_004B0EB0);
    } else if (rating < 1700) {
        RET_RATING(D_004B0EB8);
    } else if (rating < 2000) {
        RET_RATING(D_004B0EC0);
    } else if (rating < 2100) {
        RET_RATING(D_004B0EC8);
    } else if (rating < 2300) {
        RET_RATING(D_004B0ED0);
    } else if (rating < 2500) {
        RET_RATING(D_004B0ED8);
    } else if (rating < 2750) {
        RET_RATING(D_004B0EE0);
    } else if (rating < 3000) {
        RET_RATING(D_004B0EE8);
    } else if (rating < 3500) {
        RET_RATING(D_004B0EF0);
    } else if (rating < 4000) {
        RET_RATING(D_004B0EF8);
    } else if (rating < 5000) {
        RET_RATING(D_004B0F00);
    } else if (rating < 7500) {
        RET_RATING(D_004B0F08);
    } else if (rating < 10000) {
        RET_RATING(D_004B0F10);
    } else if (rating < 20000) {
        RET_RATING(D_004B0F18);
    } else if (rating < 30000) {
        RET_RATING(D_004B0F20);
    } else if (rating < 40000) {
        RET_RATING(D_004B0F28);
    } else if (rating < 50000) {
        RET_RATING(D_004B0F30);
    } else if (rating < 65000) {
        RET_RATING(D_004B0F38);
    } else if (rating < 80000) {
        RET_RATING(D_004B0F40);
    } else if (rating < 100000) {
        RET_RATING(D_004B0F48);
    } else if (rating < 150000) {
        RET_RATING(D_004B0F50);
    } else if (rating < 200000) {
        RET_RATING(D_004B0F58);
    } else if (rating < 300000) {
        RET_RATING(D_004B0F60);
    } else if (rating < 375000) {
        RET_RATING(D_004B0F68);
    } else if (rating < 500000) {
        RET_RATING(D_004B0F70);
    } else if (rating < 1000000) {
        RET_RATING(D_004B0F78);
    } else {
        if (gPlayers[PlayerInFocus].m_nVisibleMoney > 10000000) {
            InitFXString(out, D_004B0F80, tmp);
        } else {
            InitFXString(out, D_004B0F78, tmp);
        }
        return out;
    }
}
#undef RET_RATING
#else
INCLUDE_ASM("asm/nonmatchings/stats", FUN_0028a6b0);
#endif

static inline f32 LoadFpuConst(f32 v) {
    __asm__ volatile("nop" : "+f"(v));
    return v;
}

#ifdef NON_MATCHING
char* CStats_FindChaseRatingString(f32 val) {
    if (val < 20.0f) return D_004B0F88;
    if (val < 50.0f) return D_004B0F90;
    if (val < 75.0f) return D_004B0F98;
    if (val < 100.0f) return D_004B0FA0;
    if (val < 150.0f) return D_004B0FA8;
    if (val < 200.0f) return D_004B0FB0;
    if (val < 250.0f) return D_004B0FB8;
    if (val < 300.0f) return D_004B0FC0;
    if (val < 350.0f) return D_004B0FC8;
    if (val < 400.0f) return D_004B0FD0;
    if (val < 500.0f) return D_004B0FD8;
    if (val < 600.0f) return D_004B0FE0;
    if (val < 700.0f) return D_004B0FE8;
    if (val < 800.0f) return D_004B0FF0;
    if (val < 900.0f) return D_004B0FF8;
    if (val < 1000.0f) return D_004B1000;
    if (val < 1200.0f) return D_004B1008;
    if (val < 1400.0f) return D_004B1010;
    if (val < 1600.0f) return D_004B1018;
    if (val < 1800.0f) return D_004B1020;
    return D_004B1028;
}
#else
extern "C" char* FUN_0028ace0(f32 val) {
    if (val < LoadFpuConst(20.0f)) return D_004B0F88;
    if (val < LoadFpuConst(50.0f)) return D_004B0F90;
    if (val < LoadFpuConst(75.0f)) return D_004B0F98;
    if (val < LoadFpuConst(100.0f)) return D_004B0FA0;
    if (val < LoadFpuConst(150.0f)) return D_004B0FA8;
    if (val < LoadFpuConst(200.0f)) return D_004B0FB0;
    if (val < LoadFpuConst(250.0f)) return D_004B0FB8;
    if (val < LoadFpuConst(300.0f)) return D_004B0FC0;
    if (val < LoadFpuConst(350.0f)) return D_004B0FC8;
    if (val < LoadFpuConst(400.0f)) return D_004B0FD0;
    if (val < LoadFpuConst(500.0f)) return D_004B0FD8;
    if (val < LoadFpuConst(600.0f)) return D_004B0FE0;
    if (val < LoadFpuConst(700.0f)) return D_004B0FE8;
    if (val < LoadFpuConst(800.0f)) return D_004B0FF0;
    if (val < LoadFpuConst(900.0f)) return D_004B0FF8;
    if (val < LoadFpuConst(1000.0f)) return D_004B1000;
    if (val < LoadFpuConst(1200.0f)) return D_004B1008;
    if (val < LoadFpuConst(1400.0f)) return D_004B1010;
    if (val < LoadFpuConst(1600.0f)) return D_004B1018;
    if (val < LoadFpuConst(1800.0f)) return D_004B1020;
    return D_004B1028;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD4A0(void) {
    NumberKillFrenziesPassed++;
}
#else
extern "C" void FUN_0028afc0(void) {
    NumberKillFrenziesPassed++;
}
#endif

#ifdef NON_MATCHING
void CStats_SetStat4CD4A4(s32 val) {
    TotalNumberKillFrenzies = val;
}
#else
extern "C" void FUN_0028afd8(s32 val) {
    TotalNumberKillFrenzies = val;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD4A8(void) {
    TotalNumberMissions++;
}
#else
extern "C" void FUN_0028afe8(void) {
    TotalNumberMissions++;
}
#endif

#ifdef NON_MATCHING
void CStats_AddStat4CD4B0(s32 val) {
    WeaponBudget += static_cast<f32>(val);
}
#else
extern "C" void FUN_0028b000(s32 val) {
    WeaponBudget += (f32)val;
}
#endif

#ifdef NON_MATCHING
void CStats_SetFlagBit4CD4C8(u8 bit) {
    if (bit < 16) {
        if (!(StatFlags & (1 << bit))) {
            StatFlags |= static_cast<u16>(1 << bit);
        }
    }
}
#else
extern "C" void FUN_0028b020(u8 bit) {
    if (bit < 16) {
        if (!(StatFlags & (1 << bit))) {
            StatFlags |= (u16)(1 << bit);
        }
    }
}
#endif

void FUN_0028b060(u8 bit) {
    if (bit < 16) {
        if (StatFlags & (1 << bit)) {
            StatFlags &= ~(u16)(1 << bit);
        }
    }
}

#ifdef NON_MATCHING
void CStats_CommitStat4CD4C4To4CD4C0(void) {
    TotalLegitimateKills += KillsSinceLastCheckpoint;
    KillsSinceLastCheckpoint = 0;
}
#else
extern "C" void FUN_0028b0a0(void) {
    TotalLegitimateKills += KillsSinceLastCheckpoint;
    KillsSinceLastCheckpoint = 0;
}
#endif

#ifdef NON_MATCHING
void CStats_ResetStat4CD4C4(void) {
    KillsSinceLastCheckpoint = 0;
}
#else
extern "C" void FUN_0028b0c0(void) {
    KillsSinceLastCheckpoint = 0;
}
#endif

#ifdef NON_MATCHING
s32 CStats_FindCriminalRatingNumber(void) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    s32 rating = TotalLegitimateKills - TimesArrested * 3 - TimesDied * 3 + HelisDestroyed * 30 +
                 LivesSavedWithAmbulance + CriminalsCaught + HighestLevelAmbulanceMission * 10 + HighestLevelFireMission * 10 + FiresExtinguished +
                 players[PlayerInFocus].m_nMoney / 5000;
    if (bHasPlayerCheated != 0 || CStats_CheatedCount > 0) {
        rating -= CStats_CheatedCount;
        if (rating < -9999) {
            rating = -10000;
        }
    } else {
        if (rating < 1) {
            rating = 0;
        }
    }
    if (RoundsFiredByPlayer > 100) {
        rating = static_cast<s32>(
            static_cast<f32>(rating) +
            (static_cast<f32>(CStats_BulletsThatHit) / static_cast<f32>(RoundsFiredByPlayer)) * 500.0f);
    }
    if (TotalProgressInGame != 0.0f) {
        rating = static_cast<s32>(
            static_cast<f32>(rating) + (ProgressMade / TotalProgressInGame) * 1000.0f);
    }
    return rating;
}
#else
extern "C" s32 FUN_0028b0d0(void) {
    s32 rating = TotalLegitimateKills - TimesArrested * 3 - TimesDied * 3 + HelisDestroyed * 30 +
                 LivesSavedWithAmbulance + CriminalsCaught + HighestLevelAmbulanceMission * 10 + HighestLevelFireMission * 10 + FiresExtinguished +
                 ((Unk4E4910*)gPlayers)[(u32)PlayerInFocus].f_bc / 5000;
    if (bHasPlayerCheated != 0 || CStats_CheatedCount > 0) {
        rating -= CStats_CheatedCount;
        if (rating < -9999) {
            rating = -10000;
        }
    } else {
        if (rating < 1) {
            rating = 0;
        }
    }
    if (RoundsFiredByPlayer > 100) {
        rating = (s32)((f32)rating + ((f32)CStats_BulletsThatHit / (f32)RoundsFiredByPlayer) * 500.0f);
    }
    if (TotalProgressInGame != 0.0f) {
        rating = (s32)((f32)rating + (ProgressMade / TotalProgressInGame) * 1000.0f);
    }
    return rating;
}
#endif

extern "C" f32 CStats_GetPercentageProgress(void) {
    f32 pct = (TotalProgressInGame == 0.0f) ? 0.0f : (ProgressMade * 100.0f) / TotalProgressInGame;
    f32 limit = 100.0f;
    __asm__ volatile("nop" : "+f"(limit));
    pct = (limit >= pct) ? pct : limit;
    return pct;
}
