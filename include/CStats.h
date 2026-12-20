#ifndef CSTATS_H
#define CSTATS_H

#include "common.h"
#include "CRGBA.h"
#include "CVector.h"

class CStats {
public:
    enum {
        NUM_PEDTYPES = 23,
        NUM_RADIOS = 9
    };

    static s32 PeopleKilledByPlayer __asm__("D_004CD458");
    static s32 PeopleKilledByOthers __asm__("D_004CD454");
    static s32 CarsExploded __asm__("D_004CD450");
    static s32 BoatsExploded __asm__("D_004CD45C");
    static s32 TyresPopped __asm__("D_004CD154");
    static s32 RoundsFiredByPlayer __asm__("D_004CD460");
    static s32 PedsKilledOfThisType[NUM_PEDTYPES] __asm__("D_00741998");
    static s32 HelisDestroyed __asm__("D_004CD464");
    static f32 ProgressMade __asm__("D_004CD18C");
    static f32 TotalProgressInGame __asm__("D_004CD190");
    static s32 KgsOfExplosivesUsed __asm__("D_004CD46C");
    static s32 BulletsThatHit __asm__("D_004CD474");
    static s32 HeadsPopped __asm__("D_004CD2FC");
    static s32 WantedStarsAttained __asm__("D_004CD470");
    static s32 WantedStarsEvaded __asm__("D_004CD478");
    static s32 TimesArrested __asm__("D_004CD398");
    static s32 TimesDied __asm__("D_004CD394");
    static s32 DaysPassed __asm__("D_004CD354");
    static s32 SafeHouseVisits __asm__("D_004CD480");
    static s32 Sprayings __asm__("D_004CD47C");
    static f32 MaximumJumpDistance __asm__("D_004CD194");
    static f32 MaximumJumpHeight __asm__("D_004CD198");
    static s32 MaximumJumpFlips __asm__("D_004CD19C");
    static s32 MaximumJumpSpins __asm__("D_004CD1A0");
    static s32 BestStuntJump __asm__("D_004CD1A4");
    static s32 NumberOfUniqueJumpsFound __asm__("D_004CD1A8");
    static s32 TotalNumberOfUniqueJumps __asm__("D_004CD1AC");
    static s32 MissionsGiven __asm__("D_004CD1B8");
    static s32 PassengersDroppedOffWithTaxi __asm__("D_004CD1B0");
    static s32 MoneyMadeWithTaxi __asm__("D_004CD1B4");
    static s32 IndustrialPassed __asm__("D_004CD264");
    static s32 CommercialPassed __asm__("D_004CD268");
    static s32 SuburbanPassed __asm__("D_004CD26C");
    static s32 PamphletMissionPassed __asm__("D_004CD188");
    static f32 DistanceTravelledOnFoot __asm__("D_004CD38C");
    static f32 DistanceTravelledBySwimming __asm__("D_004CD388");
    static f32 DistanceTravelledByCar __asm__("D_004CD37C");
    static f32 DistanceTravelledByBike __asm__("D_004CD380");
    static f32 DistanceTravelledByBoat __asm__("D_004CD384");
    static f32 DistanceTravelledByHelicopter __asm__("D_004CD378");
    static s32 LivesSavedWithAmbulance __asm__("D_004CD484");
    static s32 CriminalsCaught __asm__("D_004CD488");
    static s32 FiresExtinguished __asm__("D_004CD498");
    static s32 HighestLevelVigilanteMission __asm__("D_004CD490");
    static s32 HighestLevelAmbulanceMission __asm__("D_004CD494");
    static s32 HighestLevelFireMission __asm__("D_004CD48C");
    static s32 PhotosTaken __asm__("D_004CD49C");
    static s32 NumberKillFrenziesPassed __asm__("D_004CD4A0");
    static s32 TotalNumberKillFrenzies __asm__("D_004CD4A4");
    static s32 TotalNumberMissions __asm__("D_004CD4A8");
    static s32 TimesDrowned __asm__("D_004CD2F8");
    static s32 SeagullsKilled __asm__("D_004CD4AC");
    static f32 WeaponBudget __asm__("D_004CD4B0");
    static s32 LongestWheelie __asm__("D_004CD368");
    static s32 LongestStoppie __asm__("D_004CD370");
    static s32 Longest2Wheel __asm__("D_004CD360");
    static f32 LongestWheelieDist __asm__("D_004CD36C");
    static f32 LongestStoppieDist __asm__("D_004CD374");
    static f32 Longest2WheelDist __asm__("D_004CD364");
    static f32 LongestFaceplantDist __asm__("D_004CD1D4");
    static f32 AutoPaintingBudget __asm__("D_004CD4B4");
    static s32 PropertyDamage __asm__("D_004CD150");
    static u16 StatFlags __asm__("D_004CD4C8");
    static f32 HighestChaseValue __asm__("D_004CD390");
    static s32 BestPositions[1] __asm__("D_004CD468");
    static s32 KillsSinceLastCheckpoint __asm__("D_004CD4C4");
    static s32 TotalLegitimateKills __asm__("D_004CD4C0");
    static char LastMissionPassedName[8] __asm__("D_004CD1C0");
    static s32 CheatedCount __asm__("D_004CD43C");
    static f32 FavoriteRadioStationList[NUM_RADIOS] __asm__("D_00741B70");

    static void CheckPointReachedSuccessfully(void) __asm__("FUN_0028b0a0");
    static s32 PopulateFavoriteRadioStationList(void) __asm__("FUN_0028a4f0");
    static f32 GetPercentageProgress(void) __asm__("FUN_0028b270");
    static s32 ConstructStatLine(s32 rowIdx);
    static void BuildStatLine(const char* key, void* val1, s32 mode, void* val2, s32 flag, s32 indent) __asm__("FUN_0028e2b8");
    static void BuildStatLineStr(const char* key1, const char* key2, s32 indent) __asm__("FUN_0028e7e8");
    static void SaveStats(u8* buf, u32* size);
    static void LoadStats(u8* buf, u32 size);
};

class CPhysical;

struct CEmpireSite {
    s32 m_nOwnerId;                    // 0x00 (index into CEmpireMgr::m_aSiteRank)
    s32 m_nSiteType;                   // 0x04 (row into CEmpireMgr::m_aSiteModelIds)
    s32 m_nLevel;                      // 0x08 (1..3)
    s32 m_nField0C;                    // 0x0C
    s32 m_nState;                      // 0x10
    s32 m_nModelId;                    // 0x14
    s32 m_nField18;                    // 0x18
    s32 m_bHasWorkshop;                // 0x1C
    f32 m_fHeading;                    // 0x20
    u8 m_pad24[0x0C];                  // 0x24..0x2F
    CVectorPad m_vecPos;               // 0x30..0x3F
    s32 m_nField40;                    // 0x40
    CPhysical* m_pObject;              // 0x44
    CPhysical* m_pWorkshop;            // 0x48
    u8 m_pad4C[4];                     // 0x4C..0x4F

    inline void CopyFrom(const CEmpireSite& src) {
        m_nOwnerId = src.m_nOwnerId;
        m_nSiteType = src.m_nSiteType;
        m_nLevel = src.m_nLevel;
        m_nField0C = src.m_nField0C;
        m_nState = src.m_nState;
        m_nModelId = src.m_nModelId;
        m_nField18 = src.m_nField18;
        m_bHasWorkshop = src.m_bHasWorkshop;
        m_fHeading = src.m_fHeading;
        m_vecPos = src.m_vecPos;
        m_nField40 = src.m_nField40;
        m_pObject = src.m_pObject;
        m_pWorkshop = src.m_pWorkshop;
    }
};

struct CEmpireMgr {
    u8 m_pad00[0x08];                  // 0x00..0x07
    void* m_pVtable;                   // 0x08
    s32 m_nTotalSites;                 // 0x0C
    CEmpireSite* m_pSitesBegin;        // 0x10
    CEmpireSite* m_pSitesEnd;          // 0x14
    u8 m_pad18[0x04];                  // 0x18..0x1B
    CEmpireSite* m_pSitesCap;          // 0x1C
    s32 m_aSiteModelIds[7][6];         // 0x20..0xC7
    s32 m_aSiteModelIdsC[7][3];        // 0xC8..0x11B
    s32 m_nConsModelId;                // 0x11C
    CRGBA m_aSiteColors[9];            // 0x120..0x143
    u8 m_aSiteRank[9];                 // 0x144..0x14C
};

struct CMenuPrefs {
    u8 m_pad00[4];
    s32 m_nLanguage;
};

extern "C" {
    extern f32 D_004CD24C;
    extern f32 D_004CD250;
    extern f32 D_004CD254;
    extern f32 D_004CD298;
    extern s32 D_004CD1D0;
    extern s32 D_007419F8[9];
    extern s32 D_00741A20[9];
    extern s32 D_00741A48[9];
    extern s32 D_00741A70[12];
    extern s32 D_00741AA0[12];
    extern s32 D_00741AD0[8];
    extern s32 D_00741AF0[8];
    extern s32 D_00741B10[4];
    extern s32 D_00741B20[4];
    extern s32 D_004CD4B8;
    extern s32 D_004CD4BC;
    extern s32 D_00741B30[8];
    extern s32 D_00741B50[8];
    extern s32 D_0072D3D8[6];
    extern u32 D_004CD1FC;
    extern u32 D_004CD200;
    extern u32 D_004CD204;
    extern u32 D_004CD208;
    extern u32 D_004CD270;
    extern u32 D_004CD274;
    extern u32 D_004CD278;
    extern u32 D_004CD27C;
    extern s32 D_004CD1F0;
    extern s32 D_004CD21C;
    extern s32 D_004CD220;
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
    extern f32 D_004CD1F8;
    extern s32 D_004CD258;
    extern s32 D_004CD25C;
    extern s32 D_004CD260;
    extern u16 D_004CD1E0;
    extern u16 D_004CD1E2;
    extern u8 D_004CD1E8[6];
    extern s32 D_004CD1D8;
    extern s32 D_004CD1DC;
    extern u8 D_004CD280;
    extern u8 D_004CD281;
    extern u8 D_004CD282;
    extern u8 D_004CD283;
}

#endif /* CSTATS_H */
