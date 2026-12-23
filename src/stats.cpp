#include "common.h"
#include "CPlayerInfo.h"
#include "FrontendXtra.h"

extern "C" {
    extern s32 gStats_004CD468[] __asm__("D_004CD468");
    extern s32 gStats_007419F8[] __asm__("D_007419F8");
    extern s32 gStats_00741A20[] __asm__("D_00741A20");
    extern s32 gStats_00741A48[] __asm__("D_00741A48");
    extern s32 gStats_00741A70[] __asm__("D_00741A70");
    extern s32 gStats_00741AA0[] __asm__("D_00741AA0");
    extern s32 gStats_00741AD0[] __asm__("D_00741AD0");
    extern s32 gStats_00741AF0[] __asm__("D_00741AF0");
    extern s32 gStats_00741B10[] __asm__("D_00741B10");
    extern s32 gStats_00741B20[] __asm__("D_00741B20");
    extern s32 gStats_004CD4B8 __asm__("D_004CD4B8");
    extern s32 gStats_004CD4BC __asm__("D_004CD4BC");
    extern s32 gStats_00741B30[] __asm__("D_00741B30");
    extern s32 gStats_00741B50[] __asm__("D_00741B50");
    extern f32 CStats_FavoriteRadioStationList[9] __asm__("D_00741B70");
    extern s32 gStats_004CD484 __asm__("D_004CD484");
    extern s32 gStats_004CD488 __asm__("D_004CD488");
    extern s32 gStats_004CD498 __asm__("D_004CD498");
    extern s32 gStats_004CD490 __asm__("D_004CD490");
    extern s32 gStats_004CD494 __asm__("D_004CD494");
    extern s32 gStats_004CD48C __asm__("D_004CD48C");
    extern s32 gStats_004CD4A0 __asm__("D_004CD4A0");
    extern s32 gStats_004CD4A4 __asm__("D_004CD4A4");
    extern s32 gStats_004CD4A8 __asm__("D_004CD4A8");
    extern f32 gStats_004CD4B0 __asm__("D_004CD4B0");
    extern u16 gStats_004CD4C8 __asm__("D_004CD4C8");
    extern s32 gStats_004CD4C0 __asm__("D_004CD4C0");
    extern s32 gStats_004CD4C4 __asm__("D_004CD4C4");
    extern s32 gStats_004CD398 __asm__("D_004CD398");
    extern s32 gStats_004CD394 __asm__("D_004CD394");
    extern s32 gStats_004CD464 __asm__("D_004CD464");
    extern u8 CPlayerInfo_m_nMoney[] __asm__("D_004E49CC");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 bHasPlayerCheated __asm__("D_00487A54");
    extern s32 CStats_CheatedCount __asm__("D_004CD43C");
    extern s32 gStats_004CD460 __asm__("D_004CD460");
    extern s32 CStats_BulletsThatHit __asm__("D_004CD474");
    extern f32 gStats_004CD18C __asm__("D_004CD18C");
    extern f32 gStats_004CD190 __asm__("D_004CD190");

    extern s32 gStats_004CD450 __asm__("D_004CD450");
    extern s32 gStats_004CD454 __asm__("D_004CD454");
    extern s32 gStats_004CD458 __asm__("D_004CD458");
    extern s32 gStats_004CD45C __asm__("D_004CD45C");
    extern s32 gStats_00741998[] __asm__("D_00741998");
    extern s32 gStats_004CD154 __asm__("D_004CD154");
    extern s32 gStats_004CD46C __asm__("D_004CD46C");
    extern s32 CStats_WantedStarsAttained __asm__("D_004CD470");
    extern s32 gStats_004CD2FC __asm__("D_004CD2FC");
    extern s32 CStats_DaysPassed __asm__("D_004CD354");
    extern s32 CStats_WantedStarsEvaded __asm__("D_004CD478");
    extern s32 gStats_004CD47C __asm__("D_004CD47C");
    extern s32 gStats_004CD198 __asm__("D_004CD198");
    extern s32 gStats_004CD480 __asm__("D_004CD480");
    extern s32 gStats_004CD1A0 __asm__("D_004CD1A0");
    extern s32 gStats_004CD194 __asm__("D_004CD194");
    extern s32 gStats_004CD1A8 __asm__("D_004CD1A8");
    extern s32 gStats_004CD19C __asm__("D_004CD19C");
    extern s32 gStats_004CD1B8 __asm__("D_004CD1B8");
    extern s32 gStats_004CD1A4 __asm__("D_004CD1A4");
    extern s32 gStats_004CD1B0 __asm__("D_004CD1B0");
    extern s32 gStats_004CD1AC __asm__("D_004CD1AC");
    extern s32 gStats_004CD38C __asm__("D_004CD38C");
    extern s32 gStats_004CD1C8 __asm__("D_004CD1C8");
    extern s32 gStats_004CD37C __asm__("D_004CD37C");
    extern s32 gStats_004CD1B4 __asm__("D_004CD1B4");
    extern s32 gStats_004CD384 __asm__("D_004CD384");
    extern s32 gStats_004CD388 __asm__("D_004CD388");
    extern s32 gStats_004CD380 __asm__("D_004CD380");
    extern s32 gStats_004CD378 __asm__("D_004CD378");
    extern s32 gStats_004CD49C __asm__("D_004CD49C");
    extern s32 gStats_004CD2F8 __asm__("D_004CD2F8");
    extern s32 gStats_004CD4AC __asm__("D_004CD4AC");
    extern s32 gStats_004CD368 __asm__("D_004CD368");
    extern s32 gStats_004CD370 __asm__("D_004CD370");
    extern s32 gStats_004CD360 __asm__("D_004CD360");
    extern s32 gStats_004CD36C __asm__("D_004CD36C");
    extern s32 gStats_004CD374 __asm__("D_004CD374");
    extern s32 gStats_004CD364 __asm__("D_004CD364");
    extern s32 gStats_004CD1D4 __asm__("D_004CD1D4");
    extern s32 gStats_004CD4B4 __asm__("D_004CD4B4");
    extern s32 gStats_004CD150 __asm__("D_004CD150");
    extern s32 gStats_004CD390 __asm__("D_004CD390");
    extern u8 gStats_004CD1E8[] __asm__("D_004CD1E8");
    extern s32 gStats_0072D3D8[] __asm__("D_0072D3D8");
    extern s32 gStats_004CD1FC __asm__("D_004CD1FC");
    extern s32 gStats_004CD208 __asm__("D_004CD208");
    extern s32 gStats_004CD200 __asm__("D_004CD200");
    extern s32 gStats_004CD274 __asm__("D_004CD274");
    extern s32 gStats_004CD204 __asm__("D_004CD204");
    extern s32 gStats_004CD27C __asm__("D_004CD27C");
    extern s32 gStats_004CD270 __asm__("D_004CD270");
    extern u8 gStats_004CD281 __asm__("D_004CD281");
    extern s32 gStats_004CD278 __asm__("D_004CD278");
    extern u8 gStats_004CD283 __asm__("D_004CD283");
    extern u8 gStats_004CD280 __asm__("D_004CD280");
    extern u8 gStats_004CD282 __asm__("D_004CD282");
    extern u8 gStats_004CD1C0[] __asm__("D_004CD1C0");
    extern s32 gStats_004CD264 __asm__("D_004CD264");
    extern s32 gStats_004CD268 __asm__("D_004CD268");
    extern s32 gStats_004CD26C __asm__("D_004CD26C");
    extern s32 gStats_004CD188 __asm__("D_004CD188");
    extern s32 gStats_004CD440 __asm__("D_004CD440");
    extern u16 gStats_004CD1E2 __asm__("D_004CD1E2");
    extern u16 gStats_004CD1E0 __asm__("D_004CD1E0");
    extern s32 gStats_004CD1DC __asm__("D_004CD1DC");
    extern s32 gStats_004CD1D8 __asm__("D_004CD1D8");
    extern s32 gStats_004CD250 __asm__("D_004CD250");
    extern s32 gStats_004CD24C __asm__("D_004CD24C");
    extern s32 gStats_004CD298 __asm__("D_004CD298");
    extern s32 gStats_004CD254 __asm__("D_004CD254");
    extern s32 gStats_004CD1F0 __asm__("D_004CD1F0");
    extern s32 gStats_004CD1D0 __asm__("D_004CD1D0");
    extern s32 gStats_004CD220 __asm__("D_004CD220");
    extern s32 gStats_004CD21C __asm__("D_004CD21C");
    extern s32 gStats_004CD20C __asm__("D_004CD20C");
    extern s32 gStats_004CD284 __asm__("D_004CD284");
    extern s32 gStats_004CD210 __asm__("D_004CD210");
    extern s32 gStats_004CD214 __asm__("D_004CD214");
    extern s32 gStats_004CD218 __asm__("D_004CD218");
    extern s32 gStats_004CD224 __asm__("D_004CD224");
    extern s32 gStats_004CD228 __asm__("D_004CD228");
    extern s32 gStats_004CD22C __asm__("D_004CD22C");
    extern s32 gStats_004CD230 __asm__("D_004CD230");
    extern s32 gStats_004CD234 __asm__("D_004CD234");
    extern s32 gStats_004CD238 __asm__("D_004CD238");
    extern s32 gStats_004CD288 __asm__("D_004CD288");
    extern s32 gStats_004CD23C __asm__("D_004CD23C");
    extern s32 gStats_004CD240 __asm__("D_004CD240");
    extern s32 gStats_004CD28C __asm__("D_004CD28C");
    extern s32 gStats_004CD290 __asm__("D_004CD290");
    extern s32 gStats_004CD244 __asm__("D_004CD244");
    extern s32 gStats_004CD294 __asm__("D_004CD294");
    extern s32 gStats_004CD248 __asm__("D_004CD248");
    extern s32 gStats_004CD1F4 __asm__("D_004CD1F4");
    extern s32 gStats_004CD1F8 __asm__("D_004CD1F8");
    extern s32 gStats_004CD258 __asm__("D_004CD258");
    extern s32 gStats_004CD25C __asm__("D_004CD25C");
    extern s32 gStats_004CD260 __asm__("D_004CD260");

    extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
    extern char gStats_004B0DC0[] __asm__("D_004B0DC0");
    extern char gStats_004B0DC8[] __asm__("D_004B0DC8");
    extern char gStats_004B0DD0[] __asm__("D_004B0DD0");
    extern char gStats_004B0DD8[] __asm__("D_004B0DD8");
    extern char gStats_004B0DE0[] __asm__("D_004B0DE0");
    extern char gStats_004B0DE8[] __asm__("D_004B0DE8");
    extern char gStats_004B0DF0[] __asm__("D_004B0DF0");
    extern char gStats_004B0DF8[] __asm__("D_004B0DF8");
    extern char gStats_004B0E00[] __asm__("D_004B0E00");
    extern char gStats_004B0E08[] __asm__("D_004B0E08");
    extern char gStats_004B0E10[] __asm__("D_004B0E10");
    extern char gStats_004B0E18[] __asm__("D_004B0E18");
    extern char gStats_004B0E20[] __asm__("D_004B0E20");
    extern char gStats_004B0E28[] __asm__("D_004B0E28");
    extern char gStats_004B0E30[] __asm__("D_004B0E30");
    extern char gStats_004B0E38[] __asm__("D_004B0E38");
    extern char gStats_004B0E40[] __asm__("D_004B0E40");
    extern char gStats_004B0E48[] __asm__("D_004B0E48");
    extern char gStats_004B0E50[] __asm__("D_004B0E50");
    extern char gStats_004B0E58[] __asm__("D_004B0E58");
    extern char gStats_004B0E60[] __asm__("D_004B0E60");
    extern char gStats_004B0E68[] __asm__("D_004B0E68");
    extern char gStats_004B0E70[] __asm__("D_004B0E70");
    extern char gStats_004B0E78[] __asm__("D_004B0E78");
    extern char gStats_004B0E80[] __asm__("D_004B0E80");
    extern char gStats_004B0E88[] __asm__("D_004B0E88");
    extern char gStats_004B0E90[] __asm__("D_004B0E90");
    extern char gStats_004B0E98[] __asm__("D_004B0E98");
    extern char gStats_004B0EA0[] __asm__("D_004B0EA0");
    extern char gStats_004B0EA8[] __asm__("D_004B0EA8");
    extern char gStats_004B0EB0[] __asm__("D_004B0EB0");
    extern char gStats_004B0EB8[] __asm__("D_004B0EB8");
    extern char gStats_004B0EC0[] __asm__("D_004B0EC0");
    extern char gStats_004B0EC8[] __asm__("D_004B0EC8");
    extern char gStats_004B0ED0[] __asm__("D_004B0ED0");
    extern char gStats_004B0ED8[] __asm__("D_004B0ED8");
    extern char gStats_004B0EE0[] __asm__("D_004B0EE0");
    extern char gStats_004B0EE8[] __asm__("D_004B0EE8");
    extern char gStats_004B0EF0[] __asm__("D_004B0EF0");
    extern char gStats_004B0EF8[] __asm__("D_004B0EF8");
    extern char gStats_004B0F00[] __asm__("D_004B0F00");
    extern char gStats_004B0F08[] __asm__("D_004B0F08");
    extern char gStats_004B0F10[] __asm__("D_004B0F10");
    extern char gStats_004B0F18[] __asm__("D_004B0F18");
    extern char gStats_004B0F20[] __asm__("D_004B0F20");
    extern char gStats_004B0F28[] __asm__("D_004B0F28");
    extern char gStats_004B0F30[] __asm__("D_004B0F30");
    extern char gStats_004B0F38[] __asm__("D_004B0F38");
    extern char gStats_004B0F40[] __asm__("D_004B0F40");
    extern char gStats_004B0F48[] __asm__("D_004B0F48");
    extern char gStats_004B0F50[] __asm__("D_004B0F50");
    extern char gStats_004B0F58[] __asm__("D_004B0F58");
    extern char gStats_004B0F60[] __asm__("D_004B0F60");
    extern char gStats_004B0F68[] __asm__("D_004B0F68");
    extern char gStats_004B0F70[] __asm__("D_004B0F70");
    extern char gStats_004B0F78[] __asm__("D_004B0F78");
    extern char gStats_004B0F80[] __asm__("D_004B0F80");

    extern char gStats_004B0F88[] __asm__("D_004B0F88");
    extern char gStats_004B0F90[] __asm__("D_004B0F90");
    extern char gStats_004B0F98[] __asm__("D_004B0F98");
    extern char gStats_004B0FA0[] __asm__("D_004B0FA0");
    extern char gStats_004B0FA8[] __asm__("D_004B0FA8");
    extern char gStats_004B0FB0[] __asm__("D_004B0FB0");
    extern char gStats_004B0FB8[] __asm__("D_004B0FB8");
    extern char gStats_004B0FC0[] __asm__("D_004B0FC0");
    extern char gStats_004B0FC8[] __asm__("D_004B0FC8");
    extern char gStats_004B0FD0[] __asm__("D_004B0FD0");
    extern char gStats_004B0FD8[] __asm__("D_004B0FD8");
    extern char gStats_004B0FE0[] __asm__("D_004B0FE0");
    extern char gStats_004B0FE8[] __asm__("D_004B0FE8");
    extern char gStats_004B0FF0[] __asm__("D_004B0FF0");
    extern char gStats_004B0FF8[] __asm__("D_004B0FF8");
    extern char gStats_004B1000[] __asm__("D_004B1000");
    extern char gStats_004B1008[] __asm__("D_004B1008");
    extern char gStats_004B1010[] __asm__("D_004B1010");
    extern char gStats_004B1018[] __asm__("D_004B1018");
    extern char gStats_004B1020[] __asm__("D_004B1020");
    extern char gStats_004B1028[] __asm__("D_004B1028");
    extern u8 DMAudio[] __asm__("D_00520D60");

    f32* Audio_GetRadioState(void* audio) __asm__("FUN_002facb0");
    void InitFXString(FXString* out, const char* str, void* tmp) __asm__("FUN_00471070");

    void CStats_Init(void) __asm__("FUN_00289c20");
    void CStats_UpdateMaxArrayStat(s32 idx, s32 val) __asm__("FUN_0028a270");
    void CStats_UpdateMinArrayStat(s32 idx, s32 val) __asm__("FUN_0028a298");
    void StatsFn_0028a2c0(s32 idx, s32 val) __asm__("FUN_0028a2c0");
    void StatsFn_0028a2f0(s32 idx, s32 val) __asm__("FUN_0028a2f0");
    void StatsFn_0028a320(s32 idx, s32 val) __asm__("FUN_0028a320");
    void StatsFn_0028a350(s32 idx, s32 val) __asm__("FUN_0028a350");
    void StatsFn_0028a380(s32 idx, s32 val) __asm__("FUN_0028a380");
    void StatsFn_0028a3b0(s32 idx, s32 val) __asm__("FUN_0028a3b0");
    void StatsFn_0028a3e0(s32 idx, s32 val) __asm__("FUN_0028a3e0");
    void StatsFn_0028a410(s32 idx, s32 val) __asm__("FUN_0028a410");
    void CStats_UpdateMinPosStat(s32 val) __asm__("FUN_0028a440");
    void CStats_UpdateMinPosStat2(s32 val) __asm__("FUN_0028a468");
    void StatsFn_0028a490(s32 idx, s32 val) __asm__("FUN_0028a490");
    void StatsFn_0028a4c0(s32 idx, s32 val) __asm__("FUN_0028a4c0");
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
    void StatsFn_0028b060(u8 bit) __asm__("FUN_0028b060");
    void CStats_CommitStat4CD4C4To4CD4C0(void) __asm__("FUN_0028b0a0");
    void CStats_ResetStat4CD4C4(void) __asm__("FUN_0028b0c0");
    s32 CStats_FindCriminalRatingNumber(void) __asm__("FUN_0028b0d0");
    f32 StatsFn_0028b270(void) __asm__("FUN_0028b270");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (scheduling diff only)
#define CLEAR_ARR(arr, count, val) for (i = 0; i < (count); i++) (arr)[i] = (val)

void CStats_Init(void) {
    s32 i;

    gStats_004CD450 = 0;
    gStats_004CD454 = 0;
    gStats_004CD458 = 0;
    gStats_004CD45C = 0;
    gStats_004CD460 = 0;
    CLEAR_ARR(gStats_00741998, 23, 0);
    gStats_004CD464 = 0;
    gStats_004CD18C = 0.0f;
    gStats_004CD154 = 0;
    gStats_004CD46C = 0;
    CStats_WantedStarsAttained = 0;
    CStats_BulletsThatHit = 0;
    gStats_004CD398 = 0;
    gStats_004CD2FC = 0;
    CStats_DaysPassed = 0;
    CStats_WantedStarsEvaded = 0;
    gStats_004CD47C = 0;
    gStats_004CD394 = 0;
    gStats_004CD198 = 0;
    gStats_004CD480 = 0;
    gStats_004CD1A0 = 0;
    gStats_004CD194 = 0;
    gStats_004CD1A8 = 0;
    gStats_004CD19C = 0;
    gStats_004CD1B8 = 0;
    gStats_004CD1A4 = 0;
    gStats_004CD1B0 = 0;
    gStats_004CD1AC = 0;
    gStats_004CD38C = 0;
    gStats_004CD1C8 = 0;
    gStats_004CD37C = 0;
    gStats_004CD1B4 = 0;
    gStats_004CD384 = 0;
    gStats_004CD388 = 0;
    gStats_004CD484 = 0;
    gStats_004CD380 = 0;
    gStats_004CD488 = 0;
    gStats_004CD378 = 0;
    gStats_004CD490 = 0;
    gStats_004CD494 = 0;
    gStats_004CD48C = 0;
    gStats_004CD498 = 0;
    gStats_004CD49C = 0;
    gStats_004CD4A0 = 0;
    gStats_004CD4A4 = 0;
    gStats_004CD4A8 = 0;
    gStats_004CD2F8 = 0;
    gStats_004CD4AC = 0;
    gStats_004CD4B0 = 0.0f;
    gStats_004CD368 = 0;
    gStats_004CD370 = 0;
    gStats_004CD360 = 0;
    gStats_004CD36C = 0;
    gStats_004CD374 = 0;
    gStats_004CD364 = 0;
    gStats_004CD1D4 = 0;
    gStats_004CD4B4 = 0;
    gStats_004CD150 = 0;
    gStats_004CD390 = 0;
    CStats_CheatedCount = 0;
    CLEAR_ARR(gStats_004CD468, 1, 0);
    CLEAR_ARR(gStats_007419F8, 9, 0x7fffffff);
    CLEAR_ARR(gStats_00741A20, 9, 0);
    CLEAR_ARR(gStats_00741A48, 9, 0);
    CLEAR_ARR(gStats_00741A70, 12, 0);
    CLEAR_ARR(gStats_00741AA0, 12, 0);
    CLEAR_ARR(gStats_00741AD0, 8, 0);
    CLEAR_ARR(gStats_00741AF0, 8, 0);
    CLEAR_ARR(gStats_00741B10, 4, 0);
    CLEAR_ARR(gStats_00741B20, 4, 0);
    CLEAR_ARR(gStats_00741B30, 8, 0);
    CLEAR_ARR(gStats_00741B50, 8, 0);
    for (i = 0; i < 6; i++) {
        gStats_004CD1E8[i] = 0;
    }
    CLEAR_ARR(gStats_0072D3D8, 6, 0);
    gStats_004CD4B8 = 0;
    gStats_004CD1FC = 0;
    gStats_004CD4BC = 0;
    gStats_004CD208 = 0;
    gStats_004CD200 = 0;
    gStats_004CD274 = 0;
    gStats_004CD204 = 0;
    gStats_004CD27C = 0;
    gStats_004CD270 = 0;
    gStats_004CD281 = 0;
    gStats_004CD278 = 0;
    gStats_004CD283 = 0;
    gStats_004CD280 = 0;
    gStats_004CD282 = 0;
    gStats_004CD4C0 = 0;
    gStats_004CD4C4 = 0;
    for (i = 0; i < 8; i++) {
        gStats_004CD1C0[i] = 0;
    }
    gStats_004CD264 = 0;
    gStats_004CD268 = 0;
    gStats_004CD26C = 0;
    gStats_004CD188 = 0;
    gStats_004CD440 = 0;
    CStats_UpdatePrefs();
    gStats_004CD4C8 = 0;
    gStats_004CD1E2 = 0;
    gStats_004CD1E0 = 0;
    gStats_004CD1DC = 0;
    gStats_004CD1D8 = 0;
    gStats_004CD250 = 0;
    gStats_004CD24C = 0;
    gStats_004CD298 = 0;
    gStats_004CD254 = 0;
    gStats_004CD1F0 = 0;
    gStats_004CD1D0 = 0;
    gStats_004CD220 = 0;
    gStats_004CD21C = 0;
    gStats_004CD20C = 0;
    gStats_004CD284 = 0;
    gStats_004CD210 = 0x7fffffff;
    gStats_004CD214 = 0x7fffffff;
    gStats_004CD218 = 0x7fffffff;
    gStats_004CD224 = 0;
    gStats_004CD228 = 0;
    gStats_004CD22C = 0;
    gStats_004CD230 = 0;
    gStats_004CD234 = 0;
    gStats_004CD238 = 0x7fffffff;
    gStats_004CD288 = 0x7fffffff;
    gStats_004CD23C = 0x7fffffff;
    gStats_004CD240 = 0x7fffffff;
    gStats_004CD28C = 0x7fffffff;
    gStats_004CD290 = 0x7fffffff;
    gStats_004CD244 = 0x7fffffff;
    gStats_004CD294 = 0x7fffffff;
    gStats_004CD248 = 0x7fffffff;
    gStats_004CD1F4 = 0;
    gStats_004CD1F8 = 0;
    gStats_004CD258 = 0x7fffffff;
    gStats_004CD25C = 0;
    gStats_004CD260 = 0;
}
#undef CLEAR_ARR
#else
INCLUDE_ASM("asm/nonmatchings/stats", FUN_00289c20);
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxArrayStat(s32 idx, s32 val) {
    s32 cur = gStats_004CD468[idx];
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD468[idx] = cur;
}
#else
extern "C" void CStats_UpdateMaxArrayStat(s32 idx, s32 val) {
    s32 cur = gStats_004CD468[idx];
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD468[idx] = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMinArrayStat(s32 idx, s32 val) {
    s32 cur = gStats_007419F8[idx];
    if (val <= cur) {
        cur = val;
    }
    gStats_007419F8[idx] = cur;
}
#else
extern "C" void CStats_UpdateMinArrayStat(s32 idx, s32 val) {
    s32 cur = gStats_007419F8[idx];
    if (val <= cur) {
        cur = val;
    }
    gStats_007419F8[idx] = cur;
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

void StatsFn_0028a2c0(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741A20, idx, val); }
void StatsFn_0028a2f0(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741A48, idx, val); }
void StatsFn_0028a320(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741A70, idx, val); }
void StatsFn_0028a350(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741AA0, idx, val); }
void StatsFn_0028a380(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741AD0, idx, val); }
void StatsFn_0028a3b0(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741AF0, idx, val); }
void StatsFn_0028a3e0(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741B10, idx, val); }
void StatsFn_0028a410(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741B20, idx, val); }

#ifdef NON_MATCHING
void CStats_UpdateMinPosStat(s32 val) {
    s32 cur = gStats_004CD4B8;
    if (cur == 0) {
        gStats_004CD4B8 = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    gStats_004CD4B8 = cur;
}
#else
extern "C" void CStats_UpdateMinPosStat(s32 val) {
    s32 cur = gStats_004CD4B8;
    if (cur == 0) {
        gStats_004CD4B8 = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    gStats_004CD4B8 = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMinPosStat2(s32 val) {
    s32 cur = gStats_004CD4BC;
    if (cur == 0) {
        gStats_004CD4BC = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    gStats_004CD4BC = cur;
}
#else
extern "C" void CStats_UpdateMinPosStat2(s32 val) {
    s32 cur = gStats_004CD4BC;
    if (cur == 0) {
        gStats_004CD4BC = val;
        return;
    }
    if (val <= cur) {
        cur = val;
    }
    gStats_004CD4BC = cur;
}
#endif

void StatsFn_0028a490(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741B30, idx, val); }
void StatsFn_0028a4c0(s32 idx, s32 val) { UpdateMinPosArray(gStats_00741B50, idx, val); }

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
extern "C" s32 CStats_UpdatePrefs(void) {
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
extern "C" f32 CStats_GetPref(s32 idx) {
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
extern "C" s32 CStats_FindMaxPref(void) {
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
extern "C" s32 CStats_FindMinPref(void) {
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
    gStats_004CD484++;
}
#else
extern "C" void CStats_IncrementStat4CD484(void) {
    gStats_004CD484++;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD488(void) {
    gStats_004CD488++;
}
#else
extern "C" void CStats_IncrementStat4CD488(void) {
    gStats_004CD488++;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD498(void) {
    gStats_004CD498++;
}
#else
extern "C" void CStats_IncrementStat4CD498(void) {
    gStats_004CD498++;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxStat4CD490(s32 val) {
    s32 cur = gStats_004CD490;
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD490 = cur;
}
#else
extern "C" void CStats_UpdateMaxStat4CD490(s32 val) {
    s32 cur = gStats_004CD490;
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD490 = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxStat4CD494(s32 val) {
    s32 cur = gStats_004CD494;
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD494 = cur;
}
#else
extern "C" void CStats_UpdateMaxStat4CD494(s32 val) {
    s32 cur = gStats_004CD494;
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD494 = cur;
}
#endif

#ifdef NON_MATCHING
void CStats_UpdateMaxStat4CD48C(s32 val) {
    s32 cur = gStats_004CD48C;
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD48C = cur;
}
#else
extern "C" void CStats_UpdateMaxStat4CD48C(s32 val) {
    s32 cur = gStats_004CD48C;
    if (cur <= val) {
        cur = val;
    }
    gStats_004CD48C = cur;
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
        if (rating >= -499) RET_RATING(gStats_004B0DC0);
        else if (rating >= -1999) RET_RATING(gStats_004B0DC8);
        else if (rating >= -3999) RET_RATING(gStats_004B0DD0);
        else if (rating >= -5999) RET_RATING(gStats_004B0DD8);
        else RET_RATING(gStats_004B0DE0);
    } else if (rating < 20) {
        RET_RATING(gStats_004B0DE8);
    } else if (rating < 50) {
        RET_RATING(gStats_004B0DF0);
    } else if (rating < 75) {
        RET_RATING(gStats_004B0DF8);
    } else if (rating < 100) {
        RET_RATING(gStats_004B0E00);
    } else if (rating < 120) {
        RET_RATING(gStats_004B0E08);
    } else if (rating < 150) {
        RET_RATING(gStats_004B0E10);
    } else if (rating < 200) {
        RET_RATING(gStats_004B0E18);
    } else if (rating < 240) {
        RET_RATING(gStats_004B0E20);
    } else if (rating < 270) {
        RET_RATING(gStats_004B0E28);
    } else if (rating < 300) {
        RET_RATING(gStats_004B0E30);
    } else if (rating < 335) {
        RET_RATING(gStats_004B0E38);
    } else if (rating < 370) {
        RET_RATING(gStats_004B0E40);
    } else if (rating < 400) {
        RET_RATING(gStats_004B0E48);
    } else if (rating < 450) {
        RET_RATING(gStats_004B0E50);
    } else if (rating < 500) {
        RET_RATING(gStats_004B0E58);
    } else if (rating < 550) {
        RET_RATING(gStats_004B0E60);
    } else if (rating < 600) {
        RET_RATING(gStats_004B0E68);
    } else if (rating < 610) {
        RET_RATING(gStats_004B0E70);
    } else if (rating < 650) {
        RET_RATING(gStats_004B0E78);
    } else if (rating < 700) {
        RET_RATING(gStats_004B0E80);
    } else if (rating < 850) {
        RET_RATING(gStats_004B0E88);
    } else if (rating < 1000) {
        RET_RATING(gStats_004B0E90);
    } else if (rating < 1005) {
        RET_RATING(gStats_004B0E98);
    } else if (rating < 1150) {
        RET_RATING(gStats_004B0EA0);
    } else if (rating < 1300) {
        if (gStats_004CD398 > 0) {
            RET_RATING(gStats_004B0EA8);
        } else {
            RET_RATING(gStats_004B0EA0);
        }
    } else if (rating < 1500) {
        RET_RATING(gStats_004B0EB0);
    } else if (rating < 1700) {
        RET_RATING(gStats_004B0EB8);
    } else if (rating < 2000) {
        RET_RATING(gStats_004B0EC0);
    } else if (rating < 2100) {
        RET_RATING(gStats_004B0EC8);
    } else if (rating < 2300) {
        RET_RATING(gStats_004B0ED0);
    } else if (rating < 2500) {
        RET_RATING(gStats_004B0ED8);
    } else if (rating < 2750) {
        RET_RATING(gStats_004B0EE0);
    } else if (rating < 3000) {
        RET_RATING(gStats_004B0EE8);
    } else if (rating < 3500) {
        RET_RATING(gStats_004B0EF0);
    } else if (rating < 4000) {
        RET_RATING(gStats_004B0EF8);
    } else if (rating < 5000) {
        RET_RATING(gStats_004B0F00);
    } else if (rating < 7500) {
        RET_RATING(gStats_004B0F08);
    } else if (rating < 10000) {
        RET_RATING(gStats_004B0F10);
    } else if (rating < 20000) {
        RET_RATING(gStats_004B0F18);
    } else if (rating < 30000) {
        RET_RATING(gStats_004B0F20);
    } else if (rating < 40000) {
        RET_RATING(gStats_004B0F28);
    } else if (rating < 50000) {
        RET_RATING(gStats_004B0F30);
    } else if (rating < 65000) {
        RET_RATING(gStats_004B0F38);
    } else if (rating < 80000) {
        RET_RATING(gStats_004B0F40);
    } else if (rating < 100000) {
        RET_RATING(gStats_004B0F48);
    } else if (rating < 150000) {
        RET_RATING(gStats_004B0F50);
    } else if (rating < 200000) {
        RET_RATING(gStats_004B0F58);
    } else if (rating < 300000) {
        RET_RATING(gStats_004B0F60);
    } else if (rating < 375000) {
        RET_RATING(gStats_004B0F68);
    } else if (rating < 500000) {
        RET_RATING(gStats_004B0F70);
    } else if (rating < 1000000) {
        RET_RATING(gStats_004B0F78);
    } else {
        if (gPlayers[PlayerInFocus].m_nVisibleMoney > 10000000) {
            InitFXString(out, gStats_004B0F80, tmp);
        } else {
            InitFXString(out, gStats_004B0F78, tmp);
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
    if (val < 20.0f) return gStats_004B0F88;
    if (val < 50.0f) return gStats_004B0F90;
    if (val < 75.0f) return gStats_004B0F98;
    if (val < 100.0f) return gStats_004B0FA0;
    if (val < 150.0f) return gStats_004B0FA8;
    if (val < 200.0f) return gStats_004B0FB0;
    if (val < 250.0f) return gStats_004B0FB8;
    if (val < 300.0f) return gStats_004B0FC0;
    if (val < 350.0f) return gStats_004B0FC8;
    if (val < 400.0f) return gStats_004B0FD0;
    if (val < 500.0f) return gStats_004B0FD8;
    if (val < 600.0f) return gStats_004B0FE0;
    if (val < 700.0f) return gStats_004B0FE8;
    if (val < 800.0f) return gStats_004B0FF0;
    if (val < 900.0f) return gStats_004B0FF8;
    if (val < 1000.0f) return gStats_004B1000;
    if (val < 1200.0f) return gStats_004B1008;
    if (val < 1400.0f) return gStats_004B1010;
    if (val < 1600.0f) return gStats_004B1018;
    if (val < 1800.0f) return gStats_004B1020;
    return gStats_004B1028;
}
#else
extern "C" char* CStats_FindChaseRatingString(f32 val) {
    if (val < LoadFpuConst(20.0f)) return gStats_004B0F88;
    if (val < LoadFpuConst(50.0f)) return gStats_004B0F90;
    if (val < LoadFpuConst(75.0f)) return gStats_004B0F98;
    if (val < LoadFpuConst(100.0f)) return gStats_004B0FA0;
    if (val < LoadFpuConst(150.0f)) return gStats_004B0FA8;
    if (val < LoadFpuConst(200.0f)) return gStats_004B0FB0;
    if (val < LoadFpuConst(250.0f)) return gStats_004B0FB8;
    if (val < LoadFpuConst(300.0f)) return gStats_004B0FC0;
    if (val < LoadFpuConst(350.0f)) return gStats_004B0FC8;
    if (val < LoadFpuConst(400.0f)) return gStats_004B0FD0;
    if (val < LoadFpuConst(500.0f)) return gStats_004B0FD8;
    if (val < LoadFpuConst(600.0f)) return gStats_004B0FE0;
    if (val < LoadFpuConst(700.0f)) return gStats_004B0FE8;
    if (val < LoadFpuConst(800.0f)) return gStats_004B0FF0;
    if (val < LoadFpuConst(900.0f)) return gStats_004B0FF8;
    if (val < LoadFpuConst(1000.0f)) return gStats_004B1000;
    if (val < LoadFpuConst(1200.0f)) return gStats_004B1008;
    if (val < LoadFpuConst(1400.0f)) return gStats_004B1010;
    if (val < LoadFpuConst(1600.0f)) return gStats_004B1018;
    if (val < LoadFpuConst(1800.0f)) return gStats_004B1020;
    return gStats_004B1028;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD4A0(void) {
    gStats_004CD4A0++;
}
#else
extern "C" void CStats_IncrementStat4CD4A0(void) {
    gStats_004CD4A0++;
}
#endif

#ifdef NON_MATCHING
void CStats_SetStat4CD4A4(s32 val) {
    gStats_004CD4A4 = val;
}
#else
extern "C" void CStats_SetStat4CD4A4(s32 val) {
    gStats_004CD4A4 = val;
}
#endif

#ifdef NON_MATCHING
void CStats_IncrementStat4CD4A8(void) {
    gStats_004CD4A8++;
}
#else
extern "C" void CStats_IncrementStat4CD4A8(void) {
    gStats_004CD4A8++;
}
#endif

#ifdef NON_MATCHING
void CStats_AddStat4CD4B0(s32 val) {
    gStats_004CD4B0 += static_cast<f32>(val);
}
#else
extern "C" void CStats_AddStat4CD4B0(s32 val) {
    gStats_004CD4B0 += (f32)val;
}
#endif

#ifdef NON_MATCHING
void CStats_SetFlagBit4CD4C8(u8 bit) {
    if (bit < 16) {
        if (!(gStats_004CD4C8 & (1 << bit))) {
            gStats_004CD4C8 |= static_cast<u16>(1 << bit);
        }
    }
}
#else
extern "C" void CStats_SetFlagBit4CD4C8(u8 bit) {
    if (bit < 16) {
        if (!(gStats_004CD4C8 & (1 << bit))) {
            gStats_004CD4C8 |= (u16)(1 << bit);
        }
    }
}
#endif

void StatsFn_0028b060(u8 bit) {
    if (bit < 16) {
        if (gStats_004CD4C8 & (1 << bit)) {
            gStats_004CD4C8 &= ~(u16)(1 << bit);
        }
    }
}

#ifdef NON_MATCHING
void CStats_CommitStat4CD4C4To4CD4C0(void) {
    gStats_004CD4C0 += gStats_004CD4C4;
    gStats_004CD4C4 = 0;
}
#else
extern "C" void CStats_CommitStat4CD4C4To4CD4C0(void) {
    gStats_004CD4C0 += gStats_004CD4C4;
    gStats_004CD4C4 = 0;
}
#endif

#ifdef NON_MATCHING
void CStats_ResetStat4CD4C4(void) {
    gStats_004CD4C4 = 0;
}
#else
extern "C" void CStats_ResetStat4CD4C4(void) {
    gStats_004CD4C4 = 0;
}
#endif

#ifdef NON_MATCHING
s32 CStats_FindCriminalRatingNumber(void) {
    CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
    s32 rating = gStats_004CD4C0 - gStats_004CD398 * 3 - gStats_004CD394 * 3 + gStats_004CD464 * 30 +
                 gStats_004CD484 + gStats_004CD488 + gStats_004CD494 * 10 + gStats_004CD48C * 10 + gStats_004CD498 +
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
    if (gStats_004CD460 > 100) {
        rating = static_cast<s32>(
            static_cast<f32>(rating) +
            (static_cast<f32>(CStats_BulletsThatHit) / static_cast<f32>(gStats_004CD460)) * 500.0f);
    }
    if (gStats_004CD190 != 0.0f) {
        rating = static_cast<s32>(
            static_cast<f32>(rating) + (gStats_004CD18C / gStats_004CD190) * 1000.0f);
    }
    return rating;
}
#else
extern "C" s32 CStats_FindCriminalRatingNumber(void) {
    s32 rating = gStats_004CD4C0 - gStats_004CD398 * 3 - gStats_004CD394 * 3 + gStats_004CD464 * 30 +
                 gStats_004CD484 + gStats_004CD488 + gStats_004CD494 * 10 + gStats_004CD48C * 10 + gStats_004CD498 +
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
    if (gStats_004CD460 > 100) {
        rating = (s32)((f32)rating + ((f32)CStats_BulletsThatHit / (f32)gStats_004CD460) * 500.0f);
    }
    if (gStats_004CD190 != 0.0f) {
        rating = (s32)((f32)rating + (gStats_004CD18C / gStats_004CD190) * 1000.0f);
    }
    return rating;
}
#endif

f32 StatsFn_0028b270(void) {
    f32 pct = (gStats_004CD190 == 0.0f) ? 0.0f : (gStats_004CD18C * 100.0f) / gStats_004CD190;
    f32 limit = 100.0f;
    __asm__ volatile("nop" : "+f"(limit));
    pct = (limit >= pct) ? pct : limit;
    return pct;
}
