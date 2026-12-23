#include "common.h"

#define REG_DMAC_CTRL             (*(volatile u32*)0x1000E000)
#define REG_DMAC_STAT             (*(volatile u32*)0x1000E010)
#define REG_DMAC_PCR              (*(volatile u32*)0x1000E020)
#define REG_DMAC_SQWC             (*(volatile u32*)0x1000E030)
#define REG_DMAC_ENABLER          (*(volatile u32*)0x1000F520)
#define REG_DMAC_ENABLEW          (*(volatile u32*)0x1000F590)
#define REG_DMAC_3_IPU_FROM_CHCR  (*(volatile u32*)0x1000B000)
#define REG_DMAC_3_IPU_FROM_MADR  (*(volatile u32*)0x1000B010)
#define REG_DMAC_3_IPU_FROM_QWC   (*(volatile u32*)0x1000B020)
#define REG_DMAC_4_IPU_TO_CHCR    (*(volatile u32*)0x1000B400)
#define REG_DMAC_4_IPU_TO_MADR    (*(volatile u32*)0x1000B410)
#define REG_DMAC_4_IPU_TO_QWC     (*(volatile u32*)0x1000B420)
#define REG_DMAC_4_IPU_TO_TADR    (*(volatile u32*)0x1000B430)
#define REG_IPU_CMD               (*(volatile u32*)0x10002000)
#define REG_IPU_CTRL              (*(volatile u32*)0x10002010)
#define REG_IPU_BP                (*(volatile u32*)0x10002020)

static inline f32 SqrtF(f32 x) {
    f32 res;
    __asm__("sqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 AbsF(f32 x) {
    f32 res;
    __asm__("abs.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

extern "C" {
    /* Globals / Data */
    extern u32 gTimeCycle __asm__("D_00486838");
    extern u8 gStuntJumps_004874A0[] __asm__("D_004874A0");
    extern u8 gStuntJumps_004874A4[] __asm__("D_004874A4");
    extern u32 gStuntJumps_004874A8 __asm__("D_004874A8");
    extern u32 gStuntJumps_004874AC __asm__("D_004874AC");
    extern u32 gStuntJumps_004874B0 __asm__("D_004874B0");
    extern u32 gStuntJumps_004874B4 __asm__("D_004874B4");
    extern u32 gStuntJumps_004874B8 __asm__("D_004874B8");
    extern u32 gStuntJumps_004874BC __asm__("D_004874BC");
    extern u32 gStuntJumps_004874C0 __asm__("D_004874C0");
    extern u32 gpWaterRaster __asm__("D_004874C8");
    extern u32* gStuntJumps_004874CC __asm__("D_004874CC");
    extern u32 gStuntJumps_004874D0 __asm__("D_004874D0");
    extern u32* gStuntJumps_004874D4 __asm__("D_004874D4");
    extern u32 gStuntJumps_004874D8 __asm__("D_004874D8");
    extern u32* gStuntJumps_004874DC __asm__("D_004874DC");
    extern u32 gStuntJumps_004874E0 __asm__("D_004874E0");
    extern u32* gStuntJumps_004874E4 __asm__("D_004874E4");
    extern u32 gStuntJumps_004874E8 __asm__("D_004874E8");
    extern u32* gStuntJumps_004874EC __asm__("D_004874EC");
    extern u32 gStuntJumps_004874F4 __asm__("D_004874F4");
    extern s32 gStuntJumps_004874F8 __asm__("D_004874F8");
    extern u32 gStuntJumps_00487500 __asm__("D_00487500");
    extern u32 gStuntJumps_00487504 __asm__("D_00487504");
    extern u32 gStuntJumps_0048750C __asm__("D_0048750C");
    extern u32 gStuntJumps_00487510 __asm__("D_00487510");
    extern s32 gStuntJumps_00487514 __asm__("D_00487514");
    extern s32 gStuntJumps_00487518 __asm__("D_00487518");
    extern f32 gStuntJumps_00487520 __asm__("D_00487520");
    extern f32 gStuntJumps_00487524 __asm__("D_00487524");
    extern f32 gStuntJumps_00487528 __asm__("D_00487528");
    extern f32 gStuntJumps_0048752C __asm__("D_0048752C");
    extern f32 gStuntJumps_00487530 __asm__("D_00487530");
    extern f32 gStuntJumps_00487534 __asm__("D_00487534");
    extern f32 gStuntJumps_00487538 __asm__("D_00487538");
    extern f32 gStuntJumps_0048753C __asm__("D_0048753C");
    extern f32 gStuntJumps_00487540 __asm__("D_00487540");
    extern f32 gStuntJumps_00487544 __asm__("D_00487544");
    extern f32 gStuntJumps_00487548 __asm__("D_00487548");
    extern f32 gStuntJumps_0048754C __asm__("D_0048754C");
    extern f32 gStuntJumps_00487550 __asm__("D_00487550");
    extern f32 gStuntJumps_00487554 __asm__("D_00487554");
    extern f32 gStuntJumps_00487558 __asm__("D_00487558");
    extern f32 gStuntJumps_0048755C __asm__("D_0048755C");
    extern u32 gStuntJumps_00487560 __asm__("D_00487560");
    extern u32 gStuntJumps_00487564 __asm__("D_00487564");
    extern volatile u32* gStuntJumps_00487588[] __asm__("D_00487588");
    extern s32 gStuntJumps_004875B0 __asm__("D_004875B0");
    extern s32 gStuntJumps_004875B4 __asm__("D_004875B4");
    extern u8 gStuntJumps_004875C0[] __asm__("D_004875C0");
    extern u8 gStuntJumps_004875D0[] __asm__("D_004875D0");
    extern u8 gStuntJumps_004875E0[] __asm__("D_004875E0");
    extern u8 gStuntJumps_004875F0[] __asm__("D_004875F0");
    extern u8 gStuntJumps_00487630[] __asm__("D_00487630");
    extern u32 gStuntJumps_00487670 __asm__("D_00487670");
    extern u32 gStuntJumps_00487674 __asm__("D_00487674");
    extern u32 gStuntJumps_00487678 __asm__("D_00487678");
    extern u32 gStuntJumps_0048767C __asm__("D_0048767C");
    extern u16 gStuntJumps_00487680[] __asm__("D_00487680");
    extern u16 gStuntJumps_00487708[] __asm__("D_00487708");
    extern s32 gStuntJumps_00487724 __asm__("D_00487724");
    extern s32 gStuntJumps_00487728 __asm__("D_00487728");
    extern s32 gStuntJumps_0048772C __asm__("D_0048772C");
    extern s32 gStuntJumps_00487730 __asm__("D_00487730");
    extern s32 gStuntJumps_00487738 __asm__("D_00487738");
    extern s32 gStuntJumps_0048773C __asm__("D_0048773C");
    extern s32 gStuntJumps_00487744 __asm__("D_00487744");
    extern s32 gStuntJumps_00487748 __asm__("D_00487748");
    extern s32 gStuntJumps_0048774C __asm__("D_0048774C");
    extern s32 gStuntJumps_00487750 __asm__("D_00487750");
    extern s32 gStuntJumps_00487754 __asm__("D_00487754");
    extern s32 gStuntJumps_00487A60 __asm__("D_00487A60");
    extern u32 gStuntJumps_00487A90 __asm__("D_00487A90");
    extern s32 gStuntJumps_00488060 __asm__("D_00488060");
    extern u32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
    extern s32 GsRegQueueCount __asm__("D_00488308");
    extern u32 TheZones __asm__("D_00488C60");
    extern u32 gStuntJumps_00489EAC __asm__("D_00489EAC");
    extern s32 gStuntJumps_00489F18 __asm__("D_00489F18");
    extern s32 gStuntJumps_00489F1C __asm__("D_00489F1C");
    extern s32 gStuntJumps_00489F20 __asm__("D_00489F20");
    extern s32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
    extern u32 gTextObject __asm__("D_0048A2A0");
    extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
    extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
    extern u32 gpMenuPrefs __asm__("D_0048F3D0");
    extern u32 gRadar __asm__("D_0048F548");
    extern u32 gStuntJumps_0048FDB8 __asm__("D_0048FDB8");
    extern u32 gStuntJumps_004905E8 __asm__("D_004905E8");
    extern const char gStuntJumps_004AFD30[] __asm__("D_004AFD30");
    extern const char gStuntJumps_004AFD38[] __asm__("D_004AFD38");
    extern const char gStuntJumps_004AFD40[] __asm__("D_004AFD40");
    extern const char gStuntJumps_004AFD48[] __asm__("D_004AFD48");
    extern const char gStuntJumps_004AFD58[] __asm__("D_004AFD58");
    extern const char gStuntJumps_004AFD68[] __asm__("D_004AFD68");
    extern const char gStuntJumps_004AFD70[] __asm__("D_004AFD70");
    extern const char gStuntJumps_004AFD78[] __asm__("D_004AFD78");
    extern const char gStuntJumps_004AFD80[] __asm__("D_004AFD80");
    extern const char gStuntJumps_004AFD88[] __asm__("D_004AFD88");
    extern const char gStuntJumps_004AFD90[] __asm__("D_004AFD90");
    extern const char gStuntJumps_004AFDD8[] __asm__("D_004AFDD8");
    extern const char gStuntJumps_004AFDE8[] __asm__("D_004AFDE8");
    extern const char gStuntJumps_004AFDF8[] __asm__("D_004AFDF8");
    extern const char gStuntJumps_004AFE00[] __asm__("D_004AFE00");
    extern const char gStuntJumps_004AFE18[] __asm__("D_004AFE18");
    extern const char gStuntJumps_004AFE28[] __asm__("D_004AFE28");
    extern const char gStuntJumps_004AFFB0[] __asm__("D_004AFFB0");
    extern const char gStuntJumps_004AFFC0[] __asm__("D_004AFFC0");
    extern const char gStuntJumps_004B0028[] __asm__("D_004B0028");
    extern const char gStuntJumps_004B00A8[] __asm__("D_004B00A8");
    extern const char gStuntJumps_004B00B0[] __asm__("D_004B00B0");
    extern const char gStuntJumps_004B0128[] __asm__("D_004B0128");
    extern const char gStuntJumps_004B0148[] __asm__("D_004B0148");
    extern u32 gStuntJumps_004B0150 __asm__("D_004B0150");
    extern u8 gStuntJumps_004B0154 __asm__("D_004B0154");
    extern const char gStuntJumps_004B0158[] __asm__("D_004B0158");
    extern u32 gStuntJumps_004B0160[] __asm__("D_004B0160");
    extern u32 gStuntJumps_004B0190[] __asm__("D_004B0190");
    extern const char gStuntJumps_004B01C0[] __asm__("D_004B01C0");
    extern const char gStuntJumps_004B01D0[] __asm__("D_004B01D0");
    extern u8 gStuntJumps_004B01D8[] __asm__("D_004B01D8");
    extern const char gStuntJumps_004B01F8[] __asm__("D_004B01F8");
    extern const char gStuntJumps_004B0200[] __asm__("D_004B0200");
    extern const char gStuntJumps_004B0208[] __asm__("D_004B0208");
    extern const char gStuntJumps_004B0210[] __asm__("D_004B0210");
    extern const char gStuntJumps_004B0218[] __asm__("D_004B0218");
    extern const char gStuntJumps_004B0220[] __asm__("D_004B0220");
    extern const char gStuntJumps_004B0228[] __asm__("D_004B0228");
    extern const char gStuntJumps_004B0230[] __asm__("D_004B0230");
    extern const char gStuntJumps_004B0238[] __asm__("D_004B0238");
    extern const char gStuntJumps_004B0240[] __asm__("D_004B0240");
    extern const char gStuntJumps_004B0248[] __asm__("D_004B0248");
    extern const char gStuntJumps_004B0250[] __asm__("D_004B0250");
    extern const char gStuntJumps_004B0258[] __asm__("D_004B0258");
    extern const char gStuntJumps_004B0260[] __asm__("D_004B0260");
    extern const char gStuntJumps_004B02B8[] __asm__("D_004B02B8");
    extern const char gStuntJumps_004B02C0[] __asm__("D_004B02C0");
    extern const char gStuntJumps_004B02C8[] __asm__("D_004B02C8");
    extern const char gStuntJumps_004B02D0[] __asm__("D_004B02D0");
    extern const char gStuntJumps_004B02F8[] __asm__("D_004B02F8");
    extern u8 gStuntJumps_004B0328[] __asm__("D_004B0328");
    extern const char gStuntJumps_004B03D8[] __asm__("D_004B03D8");
    extern const char gStuntJumps_004B03E8[] __asm__("D_004B03E8");
    extern const char gStuntJumps_004B03F0[] __asm__("D_004B03F0");
    extern const char gStuntJumps_004B0418[] __asm__("D_004B0418");
    extern u8 gEmptyString[] __asm__("D_004CD030");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u8 ms_nGameClockHours __asm__("D_004CD148");
    extern s32 NewWeatherType __asm__("D_004CD2A0");
    extern s32 m_UserPause __asm__("D_004CD2AC");
    extern u8 gStuntJumps_004CD428 __asm__("D_004CD428");
    extern f32 gStuntJumps_004CD42C __asm__("D_004CD42C");
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern f32 ScriptParams[] __asm__("D_0050DEF8");
    extern u32 gStuntJumps_0050DF04 __asm__("D_0050DF04");
    extern f32 gStuntJumps_00510378 __asm__("D_00510378");
    extern f32 gStuntJumps_0051037C __asm__("D_0051037C");
    extern s32 gStuntJumps_00510380 __asm__("D_00510380");
    extern f32 gStuntJumps_00510390[] __asm__("D_00510390");
    extern s32 gStuntJumps_005103A0 __asm__("D_005103A0");
    extern s32 gStuntJumps_005103B0[] __asm__("D_005103B0");
    extern s32 gStuntJumps_005103C0 __asm__("D_005103C0");
    extern u32 gStuntJumps_005103C4 __asm__("D_005103C4");
    extern f32 gStuntJumps_005103D0[] __asm__("D_005103D0");
    extern s32 gStuntJumps_005103E0 __asm__("D_005103E0");
    extern s32 gStuntJumps_005103F0[] __asm__("D_005103F0");
    extern s32 gStuntJumps_00510400 __asm__("D_00510400");
    extern u32 gStuntJumps_00510404 __asm__("D_00510404");
    extern u32 gStuntJumps_00510410[] __asm__("D_00510410");
    extern u32 gStuntJumps_00510438 __asm__("D_00510438");
    extern u32 gStuntJumps_0051043C __asm__("D_0051043C");
    extern s32 gStuntJumps_00510440[] __asm__("D_00510440");
    extern u64* gStuntJumps_00510450[] __asm__("D_00510450");
    extern u8 TheMemoryCard[] __asm__("D_00510480");
    extern u8 gStuntJumps_00510940[] __asm__("D_00510940");
    extern u8 gStuntJumps_00510EC0[] __asm__("D_00510EC0");
    extern u8 gStuntJumps_00510F50[] __asm__("D_00510F50");
    extern u8 gStuntJumps_00510F58[] __asm__("D_00510F58");
    extern u8 gStuntJumps_00510F68[] __asm__("D_00510F68");
    extern s32* gStuntJumps_00510F7C __asm__("D_00510F7C");
    extern s32* gStuntJumps_00510F80 __asm__("D_00510F80");
    extern s32* gStuntJumps_00510F90 __asm__("D_00510F90");
    extern u8 gStuntJumps_00510FA4[] __asm__("D_00510FA4");
    extern u8 gStuntJumps_00510FC4[] __asm__("D_00510FC4");
    extern u8 gStuntJumps_00510FE4[] __asm__("D_00510FE4");
    extern u8 gStuntJumps_00511040[] __asm__("D_00511040");
    extern u8 gStuntJumps_00511440[] __asm__("D_00511440");
    extern s32 gStuntJumps_00511460 __asm__("D_00511460");
    extern u8 gStuntJumps_00511940[] __asm__("D_00511940");
    extern s32* gVolatileHeap[] __asm__("D_0051C660");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 GsBuffer[] __asm__("D_00520F90");
    extern u8 GsState[] __asm__("D_006EDCA0");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern f32 gStuntJumps_006FE980[] __asm__("D_006FE980");
    extern u8 TempBufferRenderVertices[] __asm__("D_00709650");
    extern u8 TempBufferRenderIndexList[] __asm__("D_0070C650");
    extern s32 TempBufferIndicesStored __asm__("D_0070CE50");
    extern s32 TempBufferVerticesStored __asm__("D_0070CE54");
    extern u16 gStuntJumps_0070EE70[] __asm__("D_0070EE70");
    extern u8 gStuntJumps_0070F058[] __asm__("D_0070F058");
    extern u8 gStuntJumps_0070F078[] __asm__("D_0070F078");
    extern s32 gStuntJumps_0070F098[] __asm__("D_0070F098");
    extern u16 gStuntJumps_0070F0B8[] __asm__("D_0070F0B8");
    extern u8 gStuntJumps_0070F2B8[] __asm__("D_0070F2B8");
    extern u32 gParticleData __asm__("D_0070F318");
    extern u32 gStuntJumps_00729510[] __asm__("D_00729510");
    extern f32 CParticle_m_SinTable[] __asm__("D_0072D658");
    extern f32 CParticle_m_CosTable[] __asm__("D_0072E658");

    /* PS2 Kernel */
    s32 CreateSema(void* param);
    s32 DeleteSema(s32 id);
    s32 SignalSema(s32 id);
    s32 WaitSema(s32 id);

    /* External functions */
    void StuntJumpsFn_0010b270(const char*, s32, const char*, s32) __asm__("FUN_0010b270");
    void StuntJumpsFn_00111130(u32) __asm__("FUN_00111130");
    void StuntJumpsFn_001112b8(u32) __asm__("FUN_001112b8");
    s32 StuntJumpsFn_00112498(u32, s32, s32, u64) __asm__("FUN_00112498");
    void StuntJumpsFn_00113418(u32) __asm__("FUN_00113418");
    void StuntJumpsFn_00114758(u32, f32*, f32*) __asm__("FUN_00114758");
    void StuntJumpsFn_00114978(u32, f32*, f32*) __asm__("FUN_00114978");
    void StuntJumpsFn_00114c98(f32, u32, f32*, f32*) __asm__("FUN_00114c98");
    void StuntJumpsFn_00114d80(f32, u32, f32*, f32*) __asm__("FUN_00114d80");
    u32 StuntJumpsFn_00115030(u32, f32*) __asm__("FUN_00115030");
    void StuntJumpsFn_001153b0(u32, u32) __asm__("FUN_001153b0");
    void StuntJumpsFn_00117f90(u32, s32, s16) __asm__("FUN_00117f90");
    void StuntJumpsFn_00118360(f32, f32, f32, u32, s32, s32, s32, s32, u32, s32) __asm__("FUN_00118360");
    u32 StuntJumpsFn_0011a458(f32, f32, void*) __asm__("FUN_0011a458");
    void StuntJumpsFn_0011a680(u32) __asm__("FUN_0011a680");
    void StuntJumpsFn_0011a690(f32, u32) __asm__("FUN_0011a690");
    void StuntJumpsFn_0011aec8(f32, f32, u32, f32*, f32*, void**) __asm__("FUN_0011aec8");
    void* CAutomobile_Construct(void*, s16, s32, s32) __asm__("FUN_001337f0");
    void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
    void Timer2_SetScissorRect(s32, s32, s32, s32) __asm__("FUN_00175408");
    u32 StuntJumpsFn_00179188(const char*, const char*) __asm__("FUN_00179188");
    void CFileMgr_Read(u32, void*, s32) __asm__("FUN_001791a8");
    void StuntJumpsFn_00179208(u32) __asm__("FUN_00179208");
    void Rect_Set(f32, f32, f32, f32, void*) __asm__("FUN_0017a818");
    void CWorld_Add(void*) __asm__("FUN_0018f8f8");
    f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
    f32 CWorld_FindGroundZFor3DCoord(f32, f32, f32, void*) __asm__("FUN_001967f8");
    void Init2DRenderState(void) __asm__("FUN_0019b118");
    void StuntJumpsFn_001a76f8(void*, u32) __asm__("FUN_001a76f8");
    void CParticle_AddParticle(s32, s32, void*, void*, s32, s32, s32, s32, s32) __asm__("FUN_001e9040");
    void* CFileMgr_OpenFile(const char*) __asm__("FUN_002206f0");
    void FileClose(void*) __asm__("FUN_00220710");
    void StuntJumpsFn_00220730(void*, u32, s32) __asm__("FUN_00220730");
    s32 FileGetSize(void*) __asm__("FUN_00220750");
    s32 FileRead(void*, void*, s32) __asm__("FUN_00220778");
    void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    f32* FindPlayerCentreOfWorld(void) __asm__("FUN_0024a4d0");
    void CRunningScript_CollectParameters(void*, void*, s32, void*) __asm__("FUN_00254b90");
    void CPad_UpdatePads(void) __asm__("FUN_00284390");
    u8* GetPad(s32) __asm__("FUN_002852a8");
    s32 StuntJumpsFn_00285700(void*) __asm__("FUN_00285700");
    s32 StuntJumpsFn_00285858(void*) __asm__("FUN_00285858");
    s32 StuntJumpsFn_00286b78(void*) __asm__("FUN_00286b78");
    s32 StuntJumpsFn_002872a8(void*) __asm__("FUN_002872a8");
    s32 StuntJumpsFn_00287300(void*) __asm__("FUN_00287300");
    s32 StuntJumpsFn_00287358(void*) __asm__("FUN_00287358");
    s32 StuntJumpsFn_002873b0(void*) __asm__("FUN_002873b0");
    s32 StuntJumpsFn_00287410(void*) __asm__("FUN_00287410");
    s32 StuntJumpsFn_00287430(void*) __asm__("FUN_00287430");
    s32 StuntJumpsFn_00287450(void*) __asm__("FUN_00287450");
    s32 StuntJumpsFn_00287470(void*) __asm__("FUN_00287470");
    s32 StuntJumpsFn_00287490(void*) __asm__("FUN_00287490");
    s32 StuntJumpsFn_002874e0(void*) __asm__("FUN_002874e0");
    s32 StuntJumpsFn_00287530(void*) __asm__("FUN_00287530");
    s32 StuntJumpsFn_00287580(void*) __asm__("FUN_00287580");
    u32 StuntJumpsFn_002af128(u32) __asm__("FUN_002af128");
    void StuntJumpsFn_002af130(u32, u32) __asm__("FUN_002af130");
    u32 StuntJumpsFn_002af148(u32) __asm__("FUN_002af148");
    void StuntJumpsFn_002af150(u32, u32) __asm__("FUN_002af150");
    s32 StuntJumpsFn_002af158(u32) __asm__("FUN_002af158");
    void StuntJumpsFn_002af160(u32, s32) __asm__("FUN_002af160");
    s32 StuntJumpsFn_002af168(u32) __asm__("FUN_002af168");
    void StuntJumpsFn_002af170(u32, s32) __asm__("FUN_002af170");
    void StuntJumpsFn_002af3b0(u32, void*) __asm__("FUN_002af3b0");
    u8* StuntJumpsFn_002af3c8(u32) __asm__("FUN_002af3c8");
    u32 StuntJumpsFn_002af3d0(u32) __asm__("FUN_002af3d0");
    void StuntJumpsFn_002af3e0(u32, u32) __asm__("FUN_002af3e0");
    s32 StuntJumpsFn_002af3e8(u32) __asm__("FUN_002af3e8");
    void StuntJumpsFn_002af3f0(u32, s32) __asm__("FUN_002af3f0");
    s32 MenuPrefs_GetWidescreen(u32) __asm__("FUN_002af658");
    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void HeapFree(void*, void*) __asm__("FUN_002bc9f8");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(void*) __asm__("FUN_002bd1d8");
    void CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
    u32 StuntJumpsFn_002eba90(void*, s32, s32, s32, s32) __asm__("FUN_002eba90");
    void StuntJumpsFn_002ebeb8(u32) __asm__("FUN_002ebeb8");
    void StuntJumpsFn_002ebec0(u32, s32, s32) __asm__("FUN_002ebec0");
    void StuntJumpsFn_002ebf58(f32, f32, f32, u32) __asm__("FUN_002ebf58");
    void StuntJumpsFn_002ec018(f32, f32, u32) __asm__("FUN_002ec018");
    void StuntJumpsFn_002ec070(f32, f32, f32, u32) __asm__("FUN_002ec070");
    void StuntJumpsFn_002ec0e0(u32) __asm__("FUN_002ec0e0");
    void StuntJumpsFn_002ec1a8(u32, void*, void*) __asm__("FUN_002ec1a8");
    void StuntJumpsFn_002ec1c0(u32) __asm__("FUN_002ec1c0");
    void StuntJumpsFn_002ec1e0(u32, void*) __asm__("FUN_002ec1e0");
    void StuntJumpsFn_002ec360(u32) __asm__("FUN_002ec360");
    void StuntJumpsFn_002ec528(u32) __asm__("FUN_002ec528");
    void StuntJumpsFn_002ec538(u32, u32) __asm__("FUN_002ec538");
    void StuntJumpsFn_002ec540(u32, u32) __asm__("FUN_002ec540");
    void CTimer_Update(void) __asm__("FUN_002f4960");
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void Timer2_SetTextureMatrix(void*) __asm__("FUN_002f7090");
    void StuntJumpsFn_002f7b30(void) __asm__("FUN_002f7b30");
    void PlayFrontEndSound(void*, s32, s32) __asm__("FUN_002fa808");
    s32 RwIm3DTransform(void*, s32, s32, s32) __asm__("FUN_002fbfa8");
    void RwIm3DEnd(void) __asm__("FUN_002fc1f0");
    void RwIm3DRenderIndexedPrimitive(s32, void*, s32) __asm__("FUN_002fc2e8");
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    void GsState_SetFlags(void*, s32, s32) __asm__("FUN_00317e20");
    void StuntJumpsFn_00317fb8(void*, u32, s32, s32) __asm__("FUN_00317fb8");
    void SetRGBA(void*, u8, u8, u8, u8) __asm__("FUN_003287d8");
    f32 StuntJumpsFn_0032e3d0(void*, void*) __asm__("FUN_0032e3d0");
    void StuntJumpsFn_0032e440(void*) __asm__("FUN_0032e440");
    u32* RwTextureRead(const char*, s32) __asm__("FUN_00346c80");
    void UpdateBoatWakes(f32, f32) __asm__("FUN_00359bc0");
    void RenderBoatWakes(void) __asm__("FUN_00359d08");
    u32 StuntJumpsFn_003614c8(f32, void*) __asm__("FUN_003614c8");
    void StuntJumpsFn_00361770(u32) __asm__("FUN_00361770");
    u32 StuntJumpsFn_003673f8(s32) __asm__("FUN_003673f8");
    s32 StuntJumpsFn_00367528(u32, void*, u32) __asm__("FUN_00367528");
    s32 CTheZones_FindSmallestNavigationZoneForPosition(u32, void*, s32, s32) __asm__("FUN_00367c98");
    void CEntity_RegisterReference(void*, void*) __asm__("FUN_0036d480");
    void StuntJumpsFn_00370ef0(u32, void*) __asm__("FUN_00370ef0");
    void StuntJumpsFn_00370f50(u32, void*) __asm__("FUN_00370f50");
    void StuntJumpsFn_00371730(u32, void*) __asm__("FUN_00371730");
    void StuntJumpsFn_00376ca0(void) __asm__("FUN_00376ca0");
    void StuntJumpsFn_0037c8e8(void*, s32) __asm__("FUN_0037c8e8");
    void StuntJumpsFn_0037dda0(void*, void*, s32, s32, s32) __asm__("FUN_0037dda0");
    s32 CCamera_IsSphereVisible(f32, void*, void*, void*) __asm__("FUN_003816f8");
    void StuntJumpsFn_0039cd88(f32, f32, f32, f32, void*) __asm__("FUN_0039cd88");
    u32 CTxdStore_FindTxdSlot(void*) __asm__("FUN_003a5830");
    void CTxdStore_SetCurrentTxd(u32) __asm__("FUN_003a5ad8");
    void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
    void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
    void StuntJumpsFn_003ad460(void*) __asm__("FUN_003ad460");
    void StuntJumpsFn_003ad480(void*) __asm__("FUN_003ad480");
    s32 StuntJumpsFn_003ad4a0(void*) __asm__("FUN_003ad4a0");
    s32 StuntJumpsFn_003ad4f8(void*) __asm__("FUN_003ad4f8");
    s32 StuntJumpsFn_003ad668(void*, void*) __asm__("FUN_003ad668");
    s32 StuntJumpsFn_003ad720(void*, void*) __asm__("FUN_003ad720");
    void StuntJumpsFn_003ad850(u32) __asm__("FUN_003ad850");
    void StuntJumpsFn_003adf68(void) __asm__("FUN_003adf68");
    void StuntJumpsFn_003adff8(u64) __asm__("FUN_003adff8");
    s32 StuntJumpsFn_003ae160(s32) __asm__("FUN_003ae160");
    s32 StuntJumpsFn_003ae480(s32, void*) __asm__("FUN_003ae480");
    s32 CMenuManager_GetIsMenuActive(u32) __asm__("FUN_003b5130");
    u32 StuntJumpsFn_003b58d8(u32, s32) __asm__("FUN_003b58d8");
    s32 StuntJumpsFn_003bacf8(void) __asm__("FUN_003bacf8");
    f32 StuntJumpsFn_003c4b08(void*) __asm__("FUN_003c4b08");
    void StuntJumpsFn_003cbd50(void) __asm__("FUN_003cbd50");
    void StuntJumpsFn_003cbe10(void) __asm__("FUN_003cbe10");
    void StuntJumpsFn_003ce068(u32, const char*, s32) __asm__("FUN_003ce068");
    void CSprite2d_ctor(void*) __asm__("FUN_003dfb58");
    void CSprite2d_dtor(void*, s32) __asm__("FUN_003dfb68");
    void StuntJumpsFn_003dfbb0(void*) __asm__("FUN_003dfbb0");
    void CSprite2d_SetTexture(void*, void*) __asm__("FUN_003dfbc8");
    void CSprite2d_Draw(void*, void*, void*) __asm__("FUN_003dff20");
    void CSprite2d_DrawRect(void*, void*, s32) __asm__("FUN_003e0b10");
    void* CVehicle_NewFromPool(s32) __asm__("FUN_003e68e0");
    s32 GetVehicleAppearance(void*) __asm__("FUN_003e6938");
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_PrintString(u32, s32, s32) __asm__("FUN_003f3d10");
    void Font_PrintStringInternal(void*, s32, s32, void*, void*, s32) __asm__("FUN_003f3d88");
    void Font_SetStyle(s32) __asm__("FUN_003f4000");
    void Font_SetColor(void*) __asm__("FUN_003f4020");
    f32* Font_GetColor(void) __asm__("FUN_003f4040");
    void Font_DrawRect(void*) __asm__("FUN_003f4050");
    void Font_SetScale(f32) __asm__("FUN_003f40b0");
    s32 StuntJumpsFn_003f4110(void) __asm__("FUN_003f4110");
    f32 Font_GetHeight(void) __asm__("FUN_003f4138");
    void Font_SetJustify(s32) __asm__("FUN_003f41e0");
    s32 CFont_CountLines(u32, s32, void*, s32) __asm__("FUN_003f4308");
    void StuntJumpsFn_003f9e48(void*) __asm__("FUN_003f9e48");
    void StuntJumpsFn_003f9e50(void*) __asm__("FUN_003f9e50");
    void StuntJumpsFn_003f9f48(void*, void*) __asm__("FUN_003f9f48");
    u32 StuntJumpsFn_003fa868(void*) __asm__("FUN_003fa868");
    void StuntJumpsFn_003fadb0(u32, void*) __asm__("FUN_003fadb0");
    u32 Text_Get(u32, const char*) __asm__("FUN_003fb1a8");
    s32 StuntJumpsFn_003fb218(u32, void*) __asm__("FUN_003fb218");
    u32 CText_Construct(void*) __asm__("FUN_003fb340");
    s32 StuntJumpsFn_003fd650(f32, f32, f32, void*) __asm__("FUN_003fd650");
    void CMatrix_ResetOrientation(void*) __asm__("FUN_004037e8");
    void StuntJumpsFn_00403820(void*, s32) __asm__("FUN_00403820");
    void StuntJumpsFn_00403848(f32, f32, f32, f32, void*) __asm__("FUN_00403848");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    s32 CCullZones_CamNoRain(void) __asm__("FUN_0040d478");
    s32 CCullZones_PlayerNoRain(void) __asm__("FUN_0040d490");
    void StuntJumpsFn_0040e130(const char*) __asm__("FUN_0040e130");
    u32 StuntJumpsFn_0040fb70(f32, void*, s32, s32, void*) __asm__("FUN_0040fb70");
    void GaragesNode_Init(void*) __asm__("FUN_00410380");
    void GaragesNode_Destroy(void*, s32) __asm__("FUN_00410448");
    s32 MenuWidget_IsFocused(void*) __asm__("FUN_004109a0");
    s32 StuntJumpsFn_00410ab0(void*) __asm__("FUN_00410ab0");
    void CCarCtrl_JoinCarWithRoadSystem(void*) __asm__("FUN_0043b580");
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 FloorF(f32) __asm__("FUN_0044a1e8");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    void StuntJumpsFn_0044f1f8(void*) __asm__("FUN_0044f1f8");
    s32 StuntJumpsFn_0044f668(void) __asm__("FUN_0044f668");
    s32 StuntJumpsFn_0044f920(s32, s32, const void*, s32) __asm__("FUN_0044f920");
    void StuntJumpsFn_0044fa48(s32, s32, const void*) __asm__("FUN_0044fa48");
    void StuntJumpsFn_0044fa80(s32) __asm__("FUN_0044fa80");
    s32 StuntJumpsFn_0044fbf0(s32, s32, s32) __asm__("FUN_0044fbf0");
    s32 StuntJumpsFn_0044fd08(s32, s32, s32) __asm__("FUN_0044fd08");
    s32 StuntJumpsFn_0044fe80(s32, void*, void*) __asm__("FUN_0044fe80");
    void StuntJumpsFn_0044ffa0(s32, s32, void*, void*, void*) __asm__("FUN_0044ffa0");
    s32 StuntJumpsFn_00450120(s32, s32, const void*, s32, s32, void*) __asm__("FUN_00450120");
    s32 StuntJumpsFn_00450300(s32, s32, const void*, s32) __asm__("FUN_00450300");
    s32 StuntJumpsFn_00450440(s32, s32) __asm__("FUN_00450440");
    s32 StuntJumpsFn_00450510(s32, s32, const void*) __asm__("FUN_00450510");
    void StuntJumpsFn_00450630(s32) __asm__("FUN_00450630");
    void StuntJumpsFn_004506f0(s32, s32, const void*, void*, s32) __asm__("FUN_004506f0");
    void StuntJumpsFn_004508c8(s32, s32, const void*) __asm__("FUN_004508c8");
    void StuntJumpsFn_00452208(void*) __asm__("FUN_00452208");
    void MemCpy(void*, const void*, s32) __asm__("FUN_0045ce10");
    void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
    s32 StrCmp(const void*, const void*) __asm__("FUN_0045d41c");
    s32 StrLen(const void*) __asm__("FUN_0045d680");
    s32 StuntJumpsFn_0045d980(const void*, const void*, s32) __asm__("FUN_0045d980");
    void strncpy(void*, const void*, s32) __asm__("FUN_0045db48");
    void FormatString(void*, const char*, ...) __asm__("FUN_0045f378");
    void StuntJumpsFn_0046d4a8(void) __asm__("FUN_0046d4a8");
    void StuntJumpsFn_0046d4f8(void) __asm__("FUN_0046d4f8");
    void* StlPoolAlloc(u32) __asm__("FUN_0046fc98");
    void StlPoolFree(void*) __asm__("FUN_0046fcf0");
    void String_Assign(void*, const void*, s32) __asm__("FUN_0046fe48");
    void RGBA_Make(void*, u8, u8, u8, u8) __asm__("FUN_00470e40");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    u32 CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void StuntJumpsFn_004719a8(const char*, ...) __asm__("FUN_004719a8");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void StuntJumpsFn_00474188(void*, const char*, s32, const void*, s32) __asm__("FUN_00474188");
    u32 GsBuffer_GetFreeSpace(void*) __asm__("FUN_00478628");
    void StuntJumpsFn_00478bf0(u32) __asm__("FUN_00478bf0");
    void StuntJumpsFn_00478c88(u32, void*) __asm__("FUN_00478c88");

    /* Unit functions */
    void MenuMapScreenDtor(void* self, s32 a1) __asm__("FUN_0026b818");
    void MenuMapScreenOnActivate(void* self) __asm__("FUN_0026b880");
    void MenuMapScreenOnShow(void* self) __asm__("FUN_0026b8a0");
    void MenuMapScreenUpdateIcons(void) __asm__("FUN_0026b8c0");
    void MenuMapScreenRefresh(void* self) __asm__("FUN_0026b998");
    u32 MenuMapScreenIsActive(void* self) __asm__("FUN_0026ba40");
    void DrawMapBackground(void* self) __asm__("FUN_0026ba60");
    void UpdateMapScreen(void* self) __asm__("FUN_0026be00");
    f32 SmoothStepEase(f32 t) __asm__("FUN_0026dcb8");
    void MenuMapScreenDrawOverlayNoop(void) __asm__("FUN_0026dce8");
    void DrawPauseMapCrosshair(s32 self) __asm__("FUN_0026dcf0");
    void DrawPauseMapInfo(s32 self) __asm__("FUN_0026de08");
    void DrawPauseMapLegend(s32 self) __asm__("FUN_0026e488");
    void MenuMapScreenLoadTexture(s32 self) __asm__("FUN_0026e948");
    void SetWaterModeAndRebuild(void* a0, u32 a1) __asm__("FUN_0026e998");
    void InitWaterWaveMaps(void) __asm__("FUN_0026e9b8");
    void InitialiseWaterLevel(void) __asm__("FUN_0026ea28");
    u32 GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 flag) __asm__("FUN_0026ee50");
    u32 GetWaterLevelNoWaves(f32 x, f32 y, f32* outZ) __asm__("FUN_0026f108");
    f32* GetWaterNormal(f32* out, f32 x, f32 y) __asm__("FUN_0026f1a8");
    u32 GetWaterTextureHandle(void) __asm__("FUN_0026f348");
    void UpdateWaterWaves(void) __asm__("FUN_0026f358");
    void RenderWater(void) __asm__("FUN_0026f550");
    void RenderWaterEffects(void) __asm__("FUN_0026fef8");
    void WaterInitStub(void) __asm__("FUN_0026ff30");
    void StuntJumpsFn_0026ff38(void) __asm__("FUN_0026ff38");
    u32 WaterShutdownStub(f32* pos, s32 margin) __asm__("FUN_0026ff40");
    void UpdateWaterSeagulls(void) __asm__("FUN_0026fff8");
    void UpdateWaterBoats(void) __asm__("FUN_002702c0");
    void UpdateWaterParticles(void) __asm__("FUN_00270550");
    void RenderTransparentWater(void) __asm__("FUN_002705c8");
    void DrawWaterSurfaceTile(f32 x, f32 y, f32 z) __asm__("FUN_00271420");
    void DrawWaterSurfaceTile256(f32 x, f32 y, f32 z) __asm__("FUN_002714c8");
    void DrawWaterSurfaceTile64(f32 x, f32 y, f32 z) __asm__("FUN_00271570");
    void AddWaterEffectAtPos(f32 x, f32 y, f32 z) __asm__("FUN_00271618");
    u32 GetDistanceToWater(f32 x, f32 y) __asm__("FUN_002717f8");
    void FlushWaterRenderBatch(s32 flag) __asm__("FUN_002719f8");
    void CleanupWaterWaveMaps(s32 param) __asm__("FUN_00271af0");
    f32 GetWaterNoiseRandom(void) __asm__("FUN_00271b48");
    void CreateWaterMeshes(void) __asm__("FUN_00271b78");
    void InitWaterTileRender(void) __asm__("FUN_00271fe0");
    void StuntJumpsFn_00271fe8(f32 x, f32 y, f32 z, u32* color) __asm__("FUN_00271fe8");
    void FlushDmaChain(void) __asm__("FUN_002721f8");
    void DmaChainAppend(u32 addr, u32 tag) __asm__("FUN_00272268");
    void DmaChainPrepend(u32 addr, s32 tag) __asm__("FUN_002722c8");
    void InitDmacState(void) __asm__("FUN_00272318");
    void DmaSetChannelConfig(s32 ch, s32 a1, s32 a2, s32 a3, s32 a4, u32 sqwc0, s32 sqwc1) __asm__("FUN_002723a0");
    void StuntJumpsFn_002723e8(u32 ch, u32 addr) __asm__("FUN_002723e8");
    void* OpenBufferedFile(const void* path, const char* mode) __asm__("FUN_00272510");
    u32 BufferedFileClose(void* f) __asm__("FUN_00272628");
    u32 BufferedFileRead(s32 dst, s32 size, s32 count, u32* f) __asm__("FUN_00272670");
    s32 BufferedFileSeek(u32* f, s32 offset, s32 whence) __asm__("FUN_002727b0");
    void SetFilePathPrefix(const char* prefix) __asm__("FUN_00272860");
    void* CustomStreamOpen(s32 type, u32 mode, const void* arg) __asm__("FUN_002728b8");
    u32 CustomStreamClose(void* stream) __asm__("FUN_002729a8");
    void* CustomStreamSkip(void* stream, u64 offset) __asm__("FUN_00272a00");
    u32 CustomStreamRead(s32* stream, void* dst, u32 size) __asm__("FUN_00272a78");
    void ResetPathPrefixBuffer(s32 a0, s32 a1) __asm__("FUN_00272b08");
    void InitPathPrefixBuffer(void) __asm__("FUN_00272b38");
    void ReleaseStuntJumpPool(void) __asm__("FUN_00272b58");
    void FreeStuntJumpPoolNode(void* a0) __asm__("FUN_00272b80");
    void ClearPoolList(s32* list) __asm__("FUN_00272ba8");
    u64 ScriptSetCoordWithGroundZ_1(void* L) __asm__("FUN_00272c30");
    u64 ScriptSetCoordWithGroundZ_2(void* L) __asm__("FUN_00272cf0");
    u64 ScriptSetCoordWithGroundZ_3(void* L) __asm__("FUN_00272db0");
    void RenderCredits(void) __asm__("FUN_00272e78");
    u32 PrintCreditText(f32 scale, f32 y, u32 text, u64 offset) __asm__("FUN_00273080");
    void BuildCreditsList(s32 startIdx) __asm__("FUN_00273180");
    void ClearCreditsList(void) __asm__("FUN_00273610");
    u32 IsStuntJumpInactive(void) __asm__("FUN_00273658");
    void ShutdownCreditsList(void) __asm__("FUN_00273668");
    void ResetCreditsList(s32 a0, s32 a1) __asm__("FUN_00273688");
    void InitCreditsList(void) __asm__("FUN_002736b8");
    u64 IdentityU64(u64 a0) __asm__("FUN_002736e0");
    void PlaneFromPointNormal(f32* out, f32* n, f32* p) __asm__("FUN_002736f0");
    u32 GetIpuStreamBlockIndex(s32* p, u32 madr) __asm__("FUN_00273770");
    void SetDmacIpuFromChcr(u32 val) __asm__("FUN_002737b8");
    void SetDmacIpuToChcr(u32 val) __asm__("FUN_00273828");
    void SetDmaTag(u64* tag, s32 addr, u64 id, u64 qwc) __asm__("FUN_00273898");
    u32 InitIpuStreamBuffer(void* p, u32 buf, u32 tag, s32 numBlocks, u32 pts, u32 numPts) __asm__("FUN_002738c0");
    u32 ResetIpuStreamBuffer(u32* p) __asm__("FUN_00273938");
    void GetIpuStreamWriteBuffers(s32* p, s32* p0, s32* s0, s32* p1, s32* s1) __asm__("FUN_00273a98");
    void AdvanceIpuStreamWrite(s32 p, s32 size) __asm__("FUN_00273b90");
    u32 IpuStreamCommit(void* p) __asm__("FUN_00273be8");
    u32 IpuStreamPause(s32 p) __asm__("FUN_00273de8");
    u32 IpuStreamResume(void* p) __asm__("FUN_00273ef8");
    u32 IpuStreamClose(s32 p) __asm__("FUN_00274228");
    s32 IpuStreamGetPos(s32 p) __asm__("FUN_00274280");
    void IpuStreamAlignBlock(s32 p) __asm__("FUN_002742d0");
    u64 AudioStreamConsumePts(s32 p, s32 pts) __asm__("FUN_00274328");
    u32 EnqueueAudioStreamPts(void* p, void* pts) __asm__("FUN_00274488");
    u32 AudioStreamPollPts(s32* p, u64* out) __asm__("FUN_00274598");
    void* SpawnPlayerPreviewObject(f32 x, f32 y, f32 z, f32 angle, s16 model) __asm__("FUN_00274740");
    void SetPlayerActionState(u32 a0) __asm__("FUN_002749b8");
    void* InitMemoryCardPort(void* self) __asm__("FUN_00274af0");
    void* InitMemoryCardManager(void* self) __asm__("FUN_00274b70");
    u32 MemCard_FileExists(s32 mgr, s32 port, const void* name) __asm__("FUN_00274c08");
    u32 MemCard_CompareFileTimes(void* mgr, void* a, void* b) __asm__("FUN_00274c98");
    u32 MemCard_GetInfo(s32 mgr, s32 port) __asm__("FUN_00274cf0");
    u32 MemCard_CheckCard(s32 mgr, s32 port) __asm__("FUN_00274de8");
    u32 StuntJumpsFn_00274eb0(s32 mgr, s32 port, s32 a2, s32 a3, s32 a4, s32 a5) __asm__("FUN_00274eb0");
    s32 MemCard_Format(s32 mgr, s32 port) __asm__("FUN_00274fd0");
    u32 MemCard_GetDir(s32 mgr, s32 port) __asm__("FUN_00275068");
    u32 MemCard_Mkdir(s32 mgr, s32 port, const void* dir) __asm__("FUN_00275128");
    u32 MemCard_Chdir(s32 mgr, s32 port, const void* dir) __asm__("FUN_002751d8");
    u32 WriteMemCardIconSys(void* mgr, s32 port, const void* s0, const void* s1, const void* s2, u32* fd) __asm__("FUN_00275278");
    u32 OpenMemCardIconSys(void* mgr, s32 port, u32* fd) __asm__("FUN_002754a8");
    u32 CreateMemCardIcons(s32 mgr, s32 port) __asm__("FUN_00275508");
    u32 VerifyMemCardIconSys(void* mgr, s32 port) __asm__("FUN_00275538");
    u32 WriteMemCardIcons(void* mgr, s32 port) __asm__("FUN_00275628");
    u32 CloseMemCardFile(s32 mgr, u32 fd) __asm__("FUN_00275890");
    s32 OpenMemCardFile(s32 mgr, s32 port, const void* path, s32 mode) __asm__("FUN_00275918");
    s32 ReadMemCardFile(s32 mgr, u32 fd, void* buf, s32 size) __asm__("FUN_002759e8");
    u32 MemCard_DeleteFile(s32 mgr, s32 port, const void* name) __asm__("FUN_00275aa8");
    u32 WriteMemCardFile(s32 mgr, u32 fd, const void* buf, s32 size) __asm__("FUN_00275b70");
    u32 MemCard_CheckSpaceForSave(void* mgr, s32 slot) __asm__("FUN_00275cb8");
    u32 SaveGameToSlot(void* mgr, s32 slot) __asm__("FUN_00275dd8");
    u32 UpdateFileTimestamp(void* mgr, s32 port, const void* path) __asm__("FUN_00275fa0");
    u32 ListMcDirectory(s32 mgr, s32 port, const void* filter) __asm__("FUN_002760d8");
    u32 WriteSaveFilePadding(void* mgr, s32 port, const void* name) __asm__("FUN_00276190");
    u64 McFindLatestSave(void* mgr, s32 port, void* out) __asm__("FUN_002762a8");
    void ClearMcDirEntries(s32 mgr, s32 port) __asm__("FUN_00276488");
    u32 MemCard_CountSaveDirs(s32 mgr, s32 port, s32* out) __asm__("FUN_00276528");
    u32 MemoryCard_ChangeToRoot(s32 mgr, s32 port, s32* out) __asm__("FUN_002765b8");
    u32 MemoryCard_HasRootDir(void* mgr, s32 port) __asm__("FUN_00276648");
    u32 MemoryCard_DeleteSaveDir(void* mgr, s32 port) __asm__("FUN_00276670");
    s32 MemoryCard_GetSaveState(void) __asm__("FUN_002767f0");
    u32 MemoryCard_CreateSaveDir(void* mgr, s32 slot, u32 a2, s32* fd) __asm__("FUN_00276800");
    u32 MemCardVerifySaveFiles(void* mgr, s32 port) __asm__("FUN_00276ab0");
    s32 MemCardScanSaveSlots(void* mgr, s32 port) __asm__("FUN_00276bf0");
    s32 MemCardCheckSaveSlots(s32 mgr, s32 port) __asm__("FUN_00277318");
    u32 MemCardIsSlotEmpty(void* mgr, s32 slot) __asm__("FUN_00277658");
    u16* MemCardGetSlotName(void* mgr, s32 slot) __asm__("FUN_00277670");
    u32 MemCardCheckSpaceForSave(void* mgr, s32 port) __asm__("FUN_00277688");
    void MemCardPrepareSaveFile(void* mgr, u64 slot) __asm__("FUN_002778a8");
    void MemCardSetSaveSlotInfo(s32 mgr, s32 slot) __asm__("FUN_002779f0");
    u32 MemCardHasOtherFreeSlot(void* mgr, u8 port, u8 slot) __asm__("FUN_00277a90");
    void MemCardCopyAsciiToWide(void* mgr, const u8* src, u16* dst) __asm__("FUN_00277b20");
    u32 AsciiToSjisChar(u32 ch) __asm__("FUN_00277b70");
    void AsciiToSjisString(const char* src, u16* dst) __asm__("FUN_00277c60");
    u32 MemCardInit(void) __asm__("FUN_00277d00");
    void MemCardNotifyResult(s32 a0, s32 a1) __asm__("FUN_00277db0");
    void MemCardResetCallback(void) __asm__("FUN_00277de0");
    void MemCardResetState(void) __asm__("FUN_00277e00");
    void MemCardFinishOperation(s32 ok, s32 err) __asm__("FUN_00277f08");
    void MemCardUpdateGetInfo(void* a0, s32 res, s32 done) __asm__("FUN_00277f58");
    u64 MemCardGetDirFileCount(void* a0, s32 res, s32 done) __asm__("FUN_00278008");
    void MemCardDeleteSaveFile(void* a0, s32 res, s32 done) __asm__("FUN_00278128");
    void MemCardCheckSaveFileExists(void* a0, s32 res, s32 done) __asm__("FUN_00278218");
    void McCalcSaveDirSizeCallback(void* a0, s32 res, s32 done) __asm__("FUN_00278310");
    void McGetDirEntriesCallback(void* a0, s32 res, s32 done) __asm__("FUN_00278490");
    void McFindSaveFileCallback(void* a0, s32 res, s32 done) __asm__("FUN_002786f0");
    void MemCardLoadSaveFile(void* a0, s32 res, s32 done) __asm__("FUN_002788e0");
    void MemCardWriteSaveFile(void) __asm__("FUN_00278c68");
    void MemCardDeleteFile(void* a0, s32 res, s32 done) __asm__("FUN_00278e08");
    s32 StuntJumpsFn_00272480(u32 ch, s32 timeout) __asm__("FUN_00272480");
    s32 UpdateMemCardAsync(s32 a0, s32 a1, s32* a2) __asm__("FUN_00278f48");
    void ResetColorState(s32 a0, s32 a1) __asm__("FUN_00279170");
    void MemCardResetSaveProgress(void) __asm__("FUN_002791b0");
}

#ifdef NON_MATCHING
void* MenuMapScreenCtor(void* self) __asm__("FUN_0026b678");
void* MenuMapScreenCtor(void* self) {
    u8* bytes = static_cast<u8*>(self);
    GaragesNode_Init(self);
    bytes[0xdc] = 0;
    *reinterpret_cast<void**>(bytes + 0x28) = &gStuntJumps_004905E8;
    CSprite2d_ctor(bytes + 0xe0);

    *reinterpret_cast<f32*>(bytes + 0xe4) = 240.0f;
    *reinterpret_cast<f32*>(bytes + 0xe8) = 115.0f;
    *reinterpret_cast<f32*>(bytes + 0xf0) = 110.0f;
    *reinterpret_cast<f32*>(bytes + 0xfc) = 4.0f;
    *reinterpret_cast<f32*>(bytes + 0x100) = 8.0f;
    *reinterpret_cast<f32*>(bytes + 0x104) = 100.0f;
    *reinterpret_cast<f32*>(bytes + 0x108) = 580.0f;
    bytes[0x111] = 1;
    *reinterpret_cast<u32*>(bytes + 0xec) = 0;
    *reinterpret_cast<u32*>(bytes + 0xf4) = 0;
    *reinterpret_cast<u32*>(bytes + 0xf8) = 0;
    *reinterpret_cast<u32*>(bytes + 0x10c) = 1;
    bytes[0x110] = 0;

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    *reinterpret_cast<u32*>(StuntJumpsFn_002af3c8(gpMenuPrefs)) = reinterpret_cast<u32>(gStuntJumps_004AFD30);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    *reinterpret_cast<s16*>(StuntJumpsFn_002af3c8(gpMenuPrefs) + 4) = 0x30;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    *reinterpret_cast<u32*>(StuntJumpsFn_002af3c8(gpMenuPrefs) + 8) = reinterpret_cast<u32>(gStuntJumps_004AFD38);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    *reinterpret_cast<s16*>(StuntJumpsFn_002af3c8(gpMenuPrefs) + 0xc) = 0x31;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    *reinterpret_cast<u32*>(StuntJumpsFn_002af3c8(gpMenuPrefs) + 0x10) = reinterpret_cast<u32>(gStuntJumps_004AFD40);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    *reinterpret_cast<s16*>(StuntJumpsFn_002af3c8(gpMenuPrefs) + 0x14) = 0x32;
    return self;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026b678);
#endif

#ifdef NON_MATCHING
void MenuMapScreenDtor(void* self, s32 deleteFlags) __asm__("FUN_0026b818");
void MenuMapScreenDtor(void* self, s32 deleteFlags) {
    u8* bytes = static_cast<u8*>(self);
    void* mapWidget = bytes + 0xe0;
    *reinterpret_cast<void**>(bytes + 0x28) = &gStuntJumps_004905E8;
    StuntJumpsFn_003dfbb0(mapWidget);
    CSprite2d_dtor(mapWidget, 2);
    GaragesNode_Destroy(self, deleteFlags);
}
#else
extern "C" {
    void MenuMapScreenDtor(void* self, s32 a1) __asm__("FUN_0026b818");
    void MenuMapScreenOnActivate(void* self) __asm__("FUN_0026b880");
    void MenuMapScreenOnShow(void* self) __asm__("FUN_0026b8a0");
    void MenuMapScreenUpdateIcons(void) __asm__("FUN_0026b8c0");
    void MenuMapScreenRefresh(void* self) __asm__("FUN_0026b998");
    u32 MenuMapScreenIsActive(void* self) __asm__("FUN_0026ba40");
    f32 SmoothStepEase(f32 t) __asm__("FUN_0026dcb8");
    void MenuMapScreenDrawOverlayNoop(void) __asm__("FUN_0026dce8");
    void MenuMapScreenLoadTexture(s32 self) __asm__("FUN_0026e948");
    void SetWaterModeAndRebuild(void* a0, u32 a1) __asm__("FUN_0026e998");
    u32 GetWaterTextureHandle(void) __asm__("FUN_0026f348");
    void RenderWaterEffects(void) __asm__("FUN_0026fef8");
    void WaterInitStub(void) __asm__("FUN_0026ff30");
    void StuntJumpsFn_0026ff38(void) __asm__("FUN_0026ff38");
    void DrawWaterSurfaceTile(f32 x, f32 y, f32 z) __asm__("FUN_00271420");
    void DrawWaterSurfaceTile256(f32 x, f32 y, f32 z) __asm__("FUN_002714c8");
    void DrawWaterSurfaceTile64(f32 x, f32 y, f32 z) __asm__("FUN_00271570");
    void InitWaterTileRender(void) __asm__("FUN_00271fe0");
    void DmaChainAppend(u32 addr, u32 tag) __asm__("FUN_00272268");
    void DmaChainPrepend(u32 addr, s32 tag) __asm__("FUN_002722c8");
    u32 BufferedFileClose(void* f) __asm__("FUN_00272628");
    void SetFilePathPrefix(const char* prefix) __asm__("FUN_00272860");
    void ResetPathPrefixBuffer(s32 a0, s32 a1) __asm__("FUN_00272b08");
    void InitPathPrefixBuffer(void) __asm__("FUN_00272b38");
    void ReleaseStuntJumpPool(void) __asm__("FUN_00272b58");
    void FreeStuntJumpPoolNode(void* a0) __asm__("FUN_00272b80");
    u32 IsStuntJumpInactive(void) __asm__("FUN_00273658");
    void ShutdownCreditsList(void) __asm__("FUN_00273668");
    void InitCreditsList(void) __asm__("FUN_002736b8");
    u64 IdentityU64(u64 a0) __asm__("FUN_002736e0");
    u32 GetIpuStreamBlockIndex(s32* p, u32 madr) __asm__("FUN_00273770");
    void SetDmaTag(u64* tag, s32 addr, u64 id, u64 qwc) __asm__("FUN_00273898");
    void AdvanceIpuStreamWrite(s32 p, s32 size) __asm__("FUN_00273b90");
    u32 IpuStreamClose(s32 p) __asm__("FUN_00274228");
    s32 IpuStreamGetPos(s32 p) __asm__("FUN_00274280");
    void IpuStreamAlignBlock(s32 p) __asm__("FUN_002742d0");
    u32 MemCard_CompareFileTimes(void* mgr, void* a, void* b) __asm__("FUN_00274c98");
    u32 MemCard_GetInfo(s32 mgr, s32 port) __asm__("FUN_00274cf0");
    u32 MemCard_CheckCard(s32 mgr, s32 port) __asm__("FUN_00274de8");
    u32 StuntJumpsFn_00274eb0(s32 mgr, s32 port, s32 a2, s32 a3, s32 a4, s32 a5) __asm__("FUN_00274eb0");
    u32 MemCard_Mkdir(s32 mgr, s32 port, const void* dir) __asm__("FUN_00275128");
    u32 MemCard_Chdir(s32 mgr, s32 port, const void* dir) __asm__("FUN_002751d8");
    u32 OpenMemCardIconSys(void* mgr, s32 port, u32* fd) __asm__("FUN_002754a8");
    u32 CreateMemCardIcons(s32 mgr, s32 port) __asm__("FUN_00275508");
    u32 CloseMemCardFile(s32 mgr, u32 fd) __asm__("FUN_00275890");
    u32 MemCard_DeleteFile(s32 mgr, s32 port, const void* name) __asm__("FUN_00275aa8");
    u32 MemCard_CheckSpaceForSave(void* mgr, s32 slot) __asm__("FUN_00275cb8");
    u32 MemCard_CountSaveDirs(s32 mgr, s32 port, s32* out) __asm__("FUN_00276528");
    u32 MemoryCard_ChangeToRoot(s32 mgr, s32 port, s32* out) __asm__("FUN_002765b8");
    u32 MemoryCard_HasRootDir(void* mgr, s32 port) __asm__("FUN_00276648");
    s32 MemoryCard_GetSaveState(void) __asm__("FUN_002767f0");
    u32 MemCardVerifySaveFiles(void* mgr, s32 port) __asm__("FUN_00276ab0");
    u32 MemCardIsSlotEmpty(void* mgr, s32 slot) __asm__("FUN_00277658");
    u16* MemCardGetSlotName(void* mgr, s32 slot) __asm__("FUN_00277670");
    void MemCardSetSaveSlotInfo(s32 mgr, s32 slot) __asm__("FUN_002779f0");
    void MemCardCopyAsciiToWide(void* mgr, const u8* src, u16* dst) __asm__("FUN_00277b20");
    void MemCardNotifyResult(s32 a0, s32 a1) __asm__("FUN_00277db0");
    void MemCardResetCallback(void) __asm__("FUN_00277de0");
    void MemCardFinishOperation(s32 ok, s32 err) __asm__("FUN_00277f08");
    void MemCardResetSaveProgress(void) __asm__("FUN_002791b0");
}

void MenuMapScreenDtor(void* self, s32 a1) {
    s32 p = (s32)self + 0xe0;
    *(void**)((s32)self + 0x28) = &gStuntJumps_004905E8;
    StuntJumpsFn_003dfbb0((void*)p);
    CSprite2d_dtor((void*)p, 2);
    GaragesNode_Destroy(self, a1);
}
#endif

#ifdef NON_MATCHING
void MenuMapScreenOnActivate(void* self) __asm__("FUN_0026b880");
void MenuMapScreenOnActivate(void* self) {
    DrawMapBackground(self);
}
#else
void MenuMapScreenOnActivate(void* self) {
    DrawMapBackground(self);
}
#endif

#ifdef NON_MATCHING
void MenuMapScreenOnShow(void* self) __asm__("FUN_0026b8a0");
void MenuMapScreenOnShow(void* self) {
    DrawMapBackground(self);
}
#else
void MenuMapScreenOnShow(void* self) {
    DrawMapBackground(self);
}
#endif

#ifdef NON_MATCHING
void MenuMapScreenUpdateIcons(void) __asm__("FUN_0026b8c0");
void MenuMapScreenUpdateIcons(void) {
    u32 menuRoot = CMenuManager_GetInstance();
    u32 mapWidget = StuntJumpsFn_003b58d8(menuRoot, 4);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (StuntJumpsFn_002af168(gpMenuPrefs) != 0) {
        StuntJumpsFn_003ce068(mapWidget, gStuntJumps_004AFD48, 0);
    } else {
        StuntJumpsFn_003ce068(mapWidget, gStuntJumps_004AFD48, 1);
    }
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (StuntJumpsFn_002af148(gpMenuPrefs) != 0) {
        StuntJumpsFn_003ce068(mapWidget, gStuntJumps_004AFD58, 0);
    } else {
        StuntJumpsFn_003ce068(mapWidget, gStuntJumps_004AFD58, 1);
    }
}
#else
void MenuMapScreenUpdateIcons(void) {
    u32 uVar1 = CMenuManager_GetInstance();
    uVar1 = StuntJumpsFn_003b58d8(uVar1, 4);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (StuntJumpsFn_002af168(gpMenuPrefs) != 0) {
        StuntJumpsFn_003ce068(uVar1, gStuntJumps_004AFD48, 0);
    } else {
        StuntJumpsFn_003ce068(uVar1, gStuntJumps_004AFD48, 1);
    }
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (StuntJumpsFn_002af148(gpMenuPrefs) != 0) {
        StuntJumpsFn_003ce068(uVar1, gStuntJumps_004AFD58, 0);
    } else {
        StuntJumpsFn_003ce068(uVar1, gStuntJumps_004AFD58, 1);
    }
}
#endif

#ifdef NON_MATCHING
void MenuMapScreenRefresh(void* self) __asm__("FUN_0026b998");
void MenuMapScreenRefresh(void* self) {
    MenuMapScreenUpdateIcons();
    UpdateMapScreen(self);
}
#else
void MenuMapScreenRefresh(void* self) {
    MenuMapScreenUpdateIcons();
    UpdateMapScreen(self);
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_0026B9C8);

#ifdef NON_MATCHING
u32 MenuMapScreenIsActive(void* self) __asm__("FUN_0026ba40");
u32 MenuMapScreenIsActive(void* self) {
    return StuntJumpsFn_00410ab0(self) != 0;
}
#else
u32 MenuMapScreenIsActive(void* self) {
    return StuntJumpsFn_00410ab0(self) != 0;
}
#endif

#ifdef NON_MATCHING
void DrawMapBackground(void* self) __asm__("FUN_0026ba60");
void DrawMapBackground(void* self) {
    u8 rect[16];
    u8 color[16];
    u8* page = static_cast<u8*>(self);

    GsState_SetFlags(GsState, 1, 1);
    Timer2_SetScissorRect(*reinterpret_cast<s32*>(page + 0x10), *reinterpret_cast<s32*>(page + 0x14),
                 *reinterpret_cast<s32*>(page + 0x18), *reinterpret_cast<s32*>(page + 0x1c));

    if (gRadar == 0) {
        CRadar_Alloc();
    }
    StuntJumpsFn_00111130(gRadar);
    if (gRadar == 0) {
        CRadar_Alloc();
    }
    s32 radar = gRadar;
    *reinterpret_cast<u32*>(radar + 0x1adc) = *reinterpret_cast<u32*>(page + 0xe4);
    *reinterpret_cast<u32*>(radar + 0x1ae0) = *reinterpret_cast<u32*>(page + 0xe8);
    if (gRadar == 0) {
        CRadar_Alloc();
    }
    *reinterpret_cast<u32*>(gRadar + 0x1ae4) = *reinterpret_cast<u32*>(page + 0xf0);

    RwRenderStateSet(7, 2);
    RwRenderStateSet(2, 1);

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    s32 isWidescreen = MenuPrefs_GetWidescreen(gpMenuPrefs);
    f32 aspectScale = isWidescreen != 0 ? 1.0f : 1.3333334f;
    f32 zoom = *reinterpret_cast<f32*>(page + 0xf0);
    f32 centerX = *reinterpret_cast<f32*>(page + 0xe4);
    f32 centerY = *reinterpret_cast<f32*>(page + 0xe8);

    CRect_Init(centerX - aspectScale * zoom, centerY - zoom,
                 centerX + aspectScale * zoom, centerY + zoom, rect);
    SetRGBA(color, 0xff, 0xff, 0xff, 0xff);
    CSprite2d_Draw(page + 0xe0, rect, color);
    MenuMapScreenDrawOverlayNoop();

    if (MenuWidget_IsFocused(self) != 0) {
        DrawPauseMapCrosshair(reinterpret_cast<s32>(page));
    }

    if (gPlayers[static_cast<u32>(PlayerInFocus) * 100] != 0) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (StuntJumpsFn_002af3e8(gpMenuPrefs) != -1) {
            if (gRadar == 0) {
                CRadar_Alloc();
            }
            s32 radarPtr = gRadar;
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            s32 selectedIdx = StuntJumpsFn_002af3e8(gpMenuPrefs);
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            u8* legendTable = StuntJumpsFn_002af3c8(gpMenuPrefs);
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            s32 iconIdx = StuntJumpsFn_002af3e8(gpMenuPrefs);
            StuntJumpsFn_00117f90(radarPtr, selectedIdx, *reinterpret_cast<s16*>(legendTable + iconIdx * 8 + 4));
        }

        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        u32 showMarker = StuntJumpsFn_002af3d0(gpMenuPrefs);
        if (showMarker == 0 || gStuntJumps_00488060 == 0) {
            Timer2_SetScissorRect(*reinterpret_cast<s32*>(page + 0x10), *reinterpret_cast<s32*>(page + 0x14),
                         *reinterpret_cast<s32*>(page + 0x18), *reinterpret_cast<s32*>(page + 0x1c));
            if (gRadar == 0) {
                CRadar_Alloc();
            }
            StuntJumpsFn_00113418(gRadar);
        } else {
            s32 isActive = static_cast<u32>(*reinterpret_cast<s32*>(page + 0xec) + 0x4b0) <= m_snTimeInMillisecondsPauseMode;
            if (gRadar == 0) {
                CRadar_Alloc();
            }
            StuntJumpsFn_00118360(*reinterpret_cast<f32*>(page + 0xf4), *reinterpret_cast<f32*>(page + 0xf8),
                         0.6f, gRadar,
                         *reinterpret_cast<s32*>(page + 0x10), *reinterpret_cast<s32*>(page + 0x14),
                         *reinterpret_cast<s32*>(page + 0x18), *reinterpret_cast<s32*>(page + 0x1c),
                         *reinterpret_cast<u32*>(page + 0x54), isActive);
        }

        DrawPauseMapInfo(reinterpret_cast<s32>(page));
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (StuntJumpsFn_002af158(gpMenuPrefs) != 0) {
            DrawPauseMapLegend(reinterpret_cast<s32>(page));
        }
    }

    if (gRadar == 0) {
        CRadar_Alloc();
    }
    StuntJumpsFn_001112b8(gRadar);
    GsState_SetFlags(GsState, 0, 0);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026ba60);
#endif

#ifdef NON_MATCHING
struct PauseMapPage {
    u8 pad00[0x10];
    s32 viewLeft;      // 0x10
    s32 viewTop;       // 0x14
    s32 viewRight;     // 0x18
    s32 viewBottom;    // 0x1c
    u8 pad20[0xbc];
    u8 legendSubMenu;  // 0xdc
    u8 padDD[0x07];
    f32 mapOffsetX;    // 0xe4
    f32 mapOffsetY;    // 0xe8
    u32 zoomStartTime; // 0xec
    f32 zoom;          // 0xf0
    f32 cursorX;       // 0xf4
    f32 cursorY;       // 0xf8
    f32 scrollSpeed;   // 0xfc
    f32 zoomStep;      // 0x100
    f32 minZoom;       // 0x104
    f32 maxZoom;       // 0x108
    s32 playScrollSfx; // 0x10c
    u8 initialized;    // 0x110
    u8 legendLock;     // 0x111
};

static inline f32 ClampF(f32 val, f32 lo, f32 hi) {
    if (val < lo) {
        val = lo;
    }
    if (val > hi) {
        val = hi;
    }
    return val;
}

static inline f32 MinF(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static inline f32 MaxF(f32 a, f32 b) {
    return (a > b) ? a : b;
}

static inline u32 GetRadar(void) {
    if (gRadar == 0) {
        CRadar_Alloc();
    }
    return gRadar;
}

static inline u32 GetMenu(void) {
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    return gpMenuPrefs;
}

static inline void CalcMapCursorScreenPos(const PauseMapPage* page, f32* out) {
    out[0] = (f32)(page->viewRight / 2) + page->cursorX + 1.0f;
    out[1] = (f32)(page->viewBottom / 2) + page->cursorY;
}

void UpdateMapScreen(PauseMapPage* page) __asm__("FUN_0026be00");
void UpdateMapScreen(PauseMapPage* page) {
    if (gStuntJumps_00487A60 != 0) {
        return;
    }

    if (MenuWidget_IsFocused(page) == 0) {
        page->legendLock = 1;
        return;
    }

    u32 radar = GetRadar();
    StuntJumpsFn_00111130(radar);
    radar = GetRadar();
    *reinterpret_cast<f32*>(radar + 0x1adc) = page->mapOffsetX;
    *reinterpret_cast<f32*>(radar + 0x1ae0) = page->mapOffsetY;
    radar = GetRadar();
    *reinterpret_cast<f32*>(radar + 0x1ae4) = page->zoom;

    if (gStuntJumps_00510380 == 0) {
        gStuntJumps_00510380 = 1;
        gStuntJumps_00510378 = 0.0f;
        gStuntJumps_0051037C = 0.0f;
    }

    if (page->initialized == 0) {
        if (FindPlayerPed() != NULL) {
            page->zoomStartTime = m_snTimeInMillisecondsPauseMode;
        }
        page->initialized = 1;
        radar = GetRadar();
        f32 screenPos[2];
        f32 radarPos[4];
        CalcMapCursorScreenPos(page, screenPos);
        StuntJumpsFn_00114978(radar, radarPos, screenPos);
        radar = GetRadar();
        StuntJumpsFn_00114d80(1.0f, radar, &gStuntJumps_00510378, radarPos);
    }

    radar = GetRadar();
    f32 targetPos[4];
    f32 tmpWorld[4];
    f32 storedX = *reinterpret_cast<f32*>(radar + 0x1af0);
    f32 storedY = *reinterpret_cast<f32*>(radar + 0x1af4);
    f32 storedZ = *reinterpret_cast<f32*>(radar + 0x1af8);
    f32 storedW = *reinterpret_cast<f32*>(radar + 0x1afc);

    f32 stickX = 0.0f;
    f32 stickY = 0.0f;
    if (storedX == 0.0f && storedY == 0.0f && storedZ == 0.0f) {
        f32* playerPos = FindPlayerCentreOfWorld();
        targetPos[0] = playerPos[0];
        targetPos[1] = playerPos[1];
        targetPos[2] = playerPos[2];
        targetPos[3] = playerPos[3];
    } else {
        targetPos[0] = storedX;
        targetPos[1] = storedY;
        targetPos[2] = storedZ;
        targetPos[3] = storedW;
        tmpWorld[0] = targetPos[0];
        tmpWorld[1] = targetPos[1];
        tmpWorld[2] = targetPos[2];
        tmpWorld[3] = targetPos[3];
    }

    if (FindPlayerPed() != NULL) {
        f32 radarOut[4];
        f32 screenOut[2];
        radar = GetRadar();
        tmpWorld[0] = targetPos[0];
        tmpWorld[1] = targetPos[1];
        StuntJumpsFn_00114c98(1.0f, radar, radarOut, tmpWorld);
        radar = GetRadar();
        StuntJumpsFn_00114758(radar, screenOut, radarOut);
    }

    bool autoZoomOut = false;
    bool autoZoomIn = false;
    f32 zoomDelta = 0.0f;
    if (page->zoomStartTime != 0 && m_snTimeInMillisecondsPauseMode < page->zoomStartTime + 0x4b0U) {
        f32 t = 1.0f - SmoothStepEase(static_cast<f32>(static_cast<s32>(page->zoomStartTime - (m_snTimeInMillisecondsPauseMode - 0x4b0))) * 0.00083333335f);
        if (page->zoom > 400.0f) {
            autoZoomOut = true;
        } else if (page->zoom < 400.0f) {
            autoZoomIn = true;
        }

        radar = GetRadar();
        f32 screenPos[2];
        f32 radarPos[4];
        f32 worldPos[4];
        CalcMapCursorScreenPos(page, screenPos);
        StuntJumpsFn_00114978(radar, radarPos, screenPos);
        radar = GetRadar();
        StuntJumpsFn_00114d80(1.0f, radar, worldPos, radarPos);

        f32 interpWorld[2];
        f32 interpRadar[2];
        f32 interpScreen[2];
        interpWorld[0] = gStuntJumps_00510378 + (targetPos[0] - gStuntJumps_00510378) * t;
        interpWorld[1] = gStuntJumps_0051037C + (targetPos[1] - gStuntJumps_0051037C) * t;
        radar = GetRadar();
        StuntJumpsFn_00114c98(1.0f, radar, interpRadar, interpWorld);
        radar = GetRadar();
        StuntJumpsFn_00114758(radar, interpScreen, interpRadar);

        f32 curScreen[2];
        CalcMapCursorScreenPos(page, curScreen);
        stickX = interpScreen[0] - curScreen[0];
        stickY = interpScreen[1] - curScreen[1];
        zoomDelta = (t * 290.0f + 110.0f) - page->zoom;
    }

    u8* pad = GetPad(0);
    if (StuntJumpsFn_00286b78(pad) != 0) {
        StuntJumpsFn_002af150(GetMenu(), 0);
        StuntJumpsFn_002af160(GetMenu(), 1);
    }

    pad = GetPad(0);
    if (*reinterpret_cast<s16*>(pad + 0x2a) == 0 && *reinterpret_cast<s16*>(pad + 0x5a) != 0) {
        u32 menu = GetMenu();
        if (StuntJumpsFn_002af158(menu) == 0 && page->legendLock == 0) {
            u32 cur = StuntJumpsFn_002af148(GetMenu());
            StuntJumpsFn_002af150(GetMenu(), cur ^ 1);
        } else {
            StuntJumpsFn_002af160(GetMenu(), 0);
        }
    }

    if (StuntJumpsFn_002af158(GetMenu()) != 0) {
        bool up = (StuntJumpsFn_00287358(GetPad(0)) != 0) || (StuntJumpsFn_00287530(GetPad(0)) != 0);
        bool down = (StuntJumpsFn_002873b0(GetPad(0)) != 0) || (StuntJumpsFn_00287580(GetPad(0)) != 0);
        if (up || down) {
            if (page->legendSubMenu == 1) {
                u32 cur = StuntJumpsFn_002af3d0(GetMenu());
                StuntJumpsFn_002af3e0(GetMenu(), cur ^ 1);
            } else {
                s32 idx = StuntJumpsFn_002af3e8(GetMenu());
                s32 nextIdx = up ? (idx - 1) : (idx + 1);
                StuntJumpsFn_002af3f0(GetMenu(), nextIdx);
            }
        }

        if (gStuntJumps_00488060 == 0) {
            page->legendSubMenu = 0;
        } else {
            bool leftOrRight =
                (StuntJumpsFn_00287300(GetPad(0)) != 0) ||
                (StuntJumpsFn_002874e0(GetPad(0)) != 0) ||
                (StuntJumpsFn_002872a8(GetPad(0)) != 0) ||
                (StuntJumpsFn_00287490(GetPad(0)) != 0);
            if (leftOrRight) {
                page->legendSubMenu = (page->legendSubMenu == 0) ? 1 : 0;
            }
        }
    }

    pad = GetPad(0);
    if (*reinterpret_cast<s16*>(pad + 0x26) != 0 && *reinterpret_cast<s16*>(pad + 0x56) == 0) {
        PlayFrontEndSound(DMAudio, 0xaa, 0);
        if (StuntJumpsFn_002af168(GetMenu()) == 0) {
            f32 screenPos[2];
            f32 radarPos[4];
            f32 worldPos[4];
            radar = GetRadar();
            CalcMapCursorScreenPos(page, screenPos);
            StuntJumpsFn_00114978(radar, radarPos, screenPos);
            radar = GetRadar();
            StuntJumpsFn_00114d80(1.0f, radar, worldPos, radarPos);

            f32 waypointPos[3];
            waypointPos[0] = worldPos[0];
            waypointPos[1] = worldPos[1];
            waypointPos[2] = 0.0f;
            StuntJumpsFn_002af3b0(GetMenu(), waypointPos);

            radar = GetRadar();
            u32 blip = StuntJumpsFn_00115030(radar, waypointPos);
            StuntJumpsFn_002af130(GetMenu(), blip);
            if (StuntJumpsFn_002af128(GetMenu()) != 0) {
                StuntJumpsFn_002af170(GetMenu(), 1);
            }
        } else {
            StuntJumpsFn_002af170(GetMenu(), 0);
            radar = GetRadar();
            u32 blip = StuntJumpsFn_002af128(GetMenu());
            StuntJumpsFn_001153b0(radar, blip);
            StuntJumpsFn_002af130(GetMenu(), 0);
        }
    }

    // Zoom out (L1) or auto-zoom in
    pad = GetPad(0);
    bool l1Held = (*reinterpret_cast<s16*>(pad + 0x0e) != 0) && (*reinterpret_cast<s16*>(GetPad(0) + 0x0a) == 0);
    if ((l1Held && !autoZoomOut) || autoZoomIn) {
        f32 step = autoZoomIn ? zoomDelta : page->zoomStep;
        if (page->zoom + step < page->maxZoom) {
            f32 screenPos[2];
            f32 radarPos[4];
            f32 newScreen[2];
            radar = GetRadar();
            CalcMapCursorScreenPos(page, screenPos);
            StuntJumpsFn_00114978(radar, radarPos, screenPos);

            page->zoom += step;
            f32 maxOff = page->zoom - page->minZoom;
            bool movedY = false;
            bool movedX = false;

            if (page->cursorY != 0.0f && AbsF(page->cursorY) > 0.01f) {
                page->mapOffsetY = (page->cursorY < 0.0f) ? (114.0f + maxOff) : (114.0f - maxOff);
                movedY = true;
            } else if (page->mapOffsetY != 114.0f) {
                page->mapOffsetY = (page->mapOffsetY - 114.0f) * ((page->zoom + page->zoomStep) / page->zoom) + 114.0f;
            }

            if (page->cursorX != 0.0f && AbsF(page->cursorX) > 0.01f) {
                page->mapOffsetX = (page->cursorX < 0.0f) ? (240.0f + maxOff) : (240.0f - maxOff);
                movedX = true;
            } else if (page->mapOffsetX != 240.0f) {
                page->mapOffsetX = (page->mapOffsetX - 240.0f) * ((page->zoom + page->zoomStep) / page->zoom) + 240.0f;
            }

            radar = GetRadar();
            StuntJumpsFn_00114758(radar, newScreen, radarPos);
            f32 dx = newScreen[0] - static_cast<f32>(page->viewRight / 2 + 1);
            f32 dy = newScreen[1] - static_cast<f32>(page->viewBottom) * 0.5f;

            if (page->cursorX >= 0.0f && dx < 0.0f) {
                page->cursorX = 0.0f;
            } else if (page->cursorX <= 0.0f && dx > 0.0f) {
                page->cursorX = 0.0f;
            } else if (movedX && ((dx > 0.0f && page->mapOffsetX < 0.0f) || (dx < 0.0f && page->mapOffsetX > 0.0f))) {
                page->cursorX = dx;
            }

            if (page->cursorY >= 0.0f && dy < 0.0f) {
                page->cursorY = 0.0f;
            } else if (page->cursorY <= 0.0f && dy > 0.0f) {
                page->cursorY = 0.0f;
            } else if (movedY && ((dy > 0.0f && page->mapOffsetY < 0.0f) || (dy < 0.0f && page->mapOffsetY > 0.0f))) {
                page->cursorY = dy;
            }

            s32 halfH = page->viewBottom / 2;
            s32 halfW = page->viewRight / 2;
            page->cursorY = ClampF(page->cursorY, static_cast<f32>(1 - halfH), static_cast<f32>(halfH));
            page->cursorX = ClampF(page->cursorX, static_cast<f32>(1 - halfW), static_cast<f32>(halfW - 1));
        }
    }

    // Zoom in (R1) or auto-zoom out
    pad = GetPad(0);
    bool r1Held = (*reinterpret_cast<s16*>(pad + 0x0a) != 0) && (*reinterpret_cast<s16*>(GetPad(0) + 0x0e) == 0);
    if ((r1Held && !autoZoomIn) || autoZoomOut) {
        f32 step = autoZoomOut ? zoomDelta : -page->zoomStep;
        if (page->zoom > page->minZoom) {
            f32 screenPos[2];
            f32 radarPos[4];
            f32 newScreen[2];
            radar = GetRadar();
            CalcMapCursorScreenPos(page, screenPos);
            StuntJumpsFn_00114978(radar, radarPos, screenPos);

            page->zoom += step;
            f32 maxOff = page->zoom - page->minZoom;
            f32 maxY = 114.0f + maxOff;
            f32 minY = 114.0f - maxOff;
            f32 maxX = 240.0f + maxOff;
            f32 minX = 240.0f - maxOff;
            bool movedY = false;
            bool movedX = false;

            if (page->cursorY != 0.0f && AbsF(page->cursorY) > 0.01f) {
                page->mapOffsetY = (page->cursorY < 0.0f) ? maxY : minY;
                movedY = true;
            } else {
                if (page->mapOffsetY != 114.0f) {
                    page->mapOffsetY = (page->mapOffsetY - 114.0f) * ((page->zoom - page->zoomStep) / page->zoom) + 114.0f;
                }
                if (page->mapOffsetY > maxY || page->mapOffsetY < minY) {
                    page->mapOffsetY = ClampF(page->mapOffsetY, minY, maxY);
                    movedY = true;
                }
            }

            if (page->cursorX != 0.0f && AbsF(page->cursorX) > 0.01f) {
                page->mapOffsetX = (page->cursorX < 0.0f) ? maxX : minX;
                movedX = true;
            } else {
                if (page->mapOffsetX != 240.0f) {
                    page->mapOffsetX = (page->mapOffsetX - 240.0f) * ((page->zoom - page->zoomStep) / page->zoom) + 240.0f;
                }
                if (page->mapOffsetX > maxX || page->mapOffsetX < minX) {
                    page->mapOffsetX = ClampF(page->mapOffsetX, minX, maxX);
                    movedX = true;
                }
            }

            radar = GetRadar();
            StuntJumpsFn_00114758(radar, newScreen, radarPos);
            f32 dx = newScreen[0] - static_cast<f32>(page->viewRight / 2 + 1);
            f32 dy = newScreen[1] - static_cast<f32>(page->viewBottom) * 0.5f;

            if (page->cursorX > 0.0f && dx < 0.0f) {
                page->cursorX = 0.0f;
            } else if (page->cursorX < 0.0f && dx > 0.0f) {
                page->cursorX = 0.0f;
            } else if (movedX && ((dx > 0.0f && page->mapOffsetX < 0.0f) || (dx < 0.0f && page->mapOffsetX > 0.0f))) {
                page->cursorX = dx;
            }

            if (page->cursorY > 0.0f && dy < 0.0f) {
                page->cursorY = 0.0f;
            } else if (page->cursorY < 0.0f && dy > 0.0f) {
                page->cursorY = 0.0f;
            } else if (movedY && ((dy > 0.0f && page->mapOffsetY < 0.0f) || (dy < 0.0f && page->mapOffsetY > 0.0f))) {
                page->cursorY = dy;
            }

            s32 halfH = page->viewBottom / 2;
            s32 halfW = page->viewRight / 2;
            page->cursorY = ClampF(page->cursorY, static_cast<f32>(1 - halfH), static_cast<f32>(halfH));
            page->cursorX = ClampF(page->cursorX, static_cast<f32>(1 - halfW), static_cast<f32>(halfW - 1));
        }
    }

    // D-pad / analog stick panning
    bool scrolled = false;
    f32 speed = 0.0f;

    // Up
    bool panUpInput = (StuntJumpsFn_00287410(GetPad(0)) != 0) || (StuntJumpsFn_00285858(GetPad(0)) < 0);
    if ((panUpInput && StuntJumpsFn_002af158(GetMenu()) == 0) || stickY < 0.0f) {
        if (stickY < 0.0f) {
            speed = -stickY;
        } else {
            if (StuntJumpsFn_00287410(GetPad(0)) != 0) {
                speed = page->scrollSpeed;
            }
            if (StuntJumpsFn_00285858(GetPad(0)) < 0) {
                speed = static_cast<f32>(StuntJumpsFn_00285858(GetPad(0))) * -0.0625f;
            }
        }
        scrolled = true;
        if ((page->cursorY == 0.0f || AbsF(page->cursorY) < 0.01f) &&
            page->mapOffsetY < (page->zoom - page->minZoom) + 114.0f) {
            page->mapOffsetY += speed;
        } else if (page->cursorY > 0.0f && page->cursorY - speed < 0.0f && page->zoom > page->minZoom) {
            page->cursorY = 0.0f;
        } else {
            f32 minC = static_cast<f32>(1 - page->viewBottom / 2);
            page->cursorY = MaxF(page->cursorY - speed, minC);
        }
    }

    // Down
    bool panDownInput = (StuntJumpsFn_00287430(GetPad(0)) != 0) || (StuntJumpsFn_00285858(GetPad(0)) > 0);
    if ((panDownInput && StuntJumpsFn_002af158(GetMenu()) == 0) || stickY > 0.0f) {
        if (stickY > 0.0f) {
            speed = stickY;
        } else {
            if (StuntJumpsFn_00287430(GetPad(0)) != 0) {
                speed = page->scrollSpeed;
            }
            if (StuntJumpsFn_00285858(GetPad(0)) > 0) {
                speed = static_cast<f32>(StuntJumpsFn_00285858(GetPad(0))) * 0.0625f;
            }
        }
        scrolled = true;
        if ((page->cursorY == 0.0f || AbsF(page->cursorY) < 0.01f) &&
            page->mapOffsetY > 114.0f - (page->zoom - page->minZoom)) {
            page->mapOffsetY -= speed;
        } else if (page->cursorY < 0.0f && page->cursorY + speed > 0.0f && page->zoom > page->minZoom) {
            page->cursorY = 0.0f;
        } else {
            f32 maxC = static_cast<f32>(page->viewBottom / 2);
            page->cursorY = MinF(page->cursorY + speed, maxC);
        }
    }

    // Left
    bool panLeftInput = (StuntJumpsFn_00287450(GetPad(0)) != 0) || (StuntJumpsFn_00285700(GetPad(0)) < 0);
    if ((panLeftInput && StuntJumpsFn_002af158(GetMenu()) == 0) || stickX < 0.0f) {
        if (stickX < 0.0f) {
            speed = -stickX;
        } else {
            if (StuntJumpsFn_00287450(GetPad(0)) != 0) {
                speed = page->scrollSpeed;
            }
            if (StuntJumpsFn_00285700(GetPad(0)) < 0) {
                speed = static_cast<f32>(StuntJumpsFn_00285700(GetPad(0))) * -0.0625f;
            }
        }
        scrolled = true;
        if ((page->cursorX == 0.0f || AbsF(page->cursorX) < 0.01f) &&
            page->mapOffsetX < (page->zoom - page->minZoom) + 240.0f) {
            page->mapOffsetX += speed;
        } else if (page->cursorX > 0.0f && page->cursorX - speed < 0.0f && page->zoom > page->minZoom) {
            page->cursorX = 0.0f;
        } else {
            f32 minC = static_cast<f32>(1 - page->viewRight / 2);
            page->cursorX = MaxF(page->cursorX - speed, minC);
        }
    }

    // Right
    bool panRightInput = (StuntJumpsFn_00287470(GetPad(0)) != 0) || (StuntJumpsFn_00285700(GetPad(0)) > 0);
    if ((panRightInput && StuntJumpsFn_002af158(GetMenu()) == 0) || stickX > 0.0f) {
        if (stickX > 0.0f) {
            speed = stickX;
        } else {
            if (StuntJumpsFn_00287470(GetPad(0)) != 0) {
                speed = page->scrollSpeed;
            }
            if (StuntJumpsFn_00285700(GetPad(0)) > 0) {
                speed = static_cast<f32>(StuntJumpsFn_00285700(GetPad(0))) * 0.0625f;
            }
        }
        scrolled = true;
        if ((page->cursorX == 0.0f || AbsF(page->cursorX) < 0.01f) &&
            page->mapOffsetX > 240.0f - (page->zoom - page->minZoom)) {
            page->mapOffsetX -= speed;
        } else if (page->cursorX < 0.0f && page->cursorX + speed > 0.0f && page->zoom > page->minZoom) {
            page->cursorX = 0.0f;
        } else {
            f32 maxC = static_cast<f32>(page->viewRight / 2 - 1);
            page->cursorX = MinF(page->cursorX + speed, maxC);
        }
    }

    // Clamp cursor to world bounds
    f32 boundWorld[2];
    f32 boundRadar[2];
    f32 boundScreen[2];

    boundWorld[0] = -1900.0f;
    boundWorld[1] = -1880.0f;
    radar = GetRadar();
    StuntJumpsFn_00114c98(1.0f, radar, boundRadar, boundWorld);
    radar = GetRadar();
    StuntJumpsFn_00114758(radar, boundScreen, boundRadar);
    f32 boundMinY = MaxF(boundScreen[1] - static_cast<f32>(page->viewBottom) * 0.5f, 0.0f);
    f32 boundMaxX = MinF(boundScreen[0] - static_cast<f32>(page->viewRight / 2 + 1), 0.0f);
    page->cursorY = MinF(page->cursorY, boundMinY);
    page->cursorX = MaxF(page->cursorX, boundMaxX);

    boundWorld[0] = 1150.0f;
    boundWorld[1] = 1900.0f;
    radar = GetRadar();
    StuntJumpsFn_00114c98(1.0f, radar, boundRadar, boundWorld);
    radar = GetRadar();
    StuntJumpsFn_00114758(radar, boundScreen, boundRadar);
    f32 boundMaxY = MinF(boundScreen[1] - static_cast<f32>(page->viewBottom) * 0.5f, 0.0f);
    f32 boundMinX = MaxF(boundScreen[0] - static_cast<f32>(page->viewRight / 2 + 1), 0.0f);
    page->cursorY = MaxF(page->cursorY, boundMaxY);
    page->cursorX = MinF(page->cursorX, boundMinX);

    if (scrolled) {
        if (page->playScrollSfx != 0) {
            page->playScrollSfx = 0;
            PlayFrontEndSound(DMAudio, 0xc5, 0);
        }
    } else {
        page->playScrollSfx = 1;
    }

    StuntJumpsFn_001112b8(GetRadar());
    if (page->legendLock != 0 && *reinterpret_cast<s16*>(GetPad(0) + 0x2a) == 0) {
        page->legendLock = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026be00);
#endif

#ifdef NON_MATCHING
f32 SmoothStepEase(f32 t) __asm__("FUN_0026dcb8");
f32 SmoothStepEase(f32 t) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    return 1.0f - (((t3 + t3) - t2 * 3.0f) + 1.0f);
}
#else
f32 SmoothStepEase(f32 t) {
    f32 t3 = t * t * t;
    return 1.0f - (((t3 + t3) - t * t * 3.0f) + 1.0f);
}
#endif

#ifdef NON_MATCHING
void MenuMapScreenDrawOverlayNoop(void) __asm__("FUN_0026dce8");
void MenuMapScreenDrawOverlayNoop(void) {
}
#else
void MenuMapScreenDrawOverlayNoop(void) {
}
#endif

#ifdef NON_MATCHING
struct PauseMapPageView {
    u8 pad00[0x10];
    s32 viewLeft;   // 0x10
    s32 viewTop;    // 0x14
    s32 viewRight;  // 0x18
    s32 viewBottom; // 0x1c
    u8 pad20[0xd4];
    f32 cursorX;    // 0xf4
    f32 cursorY;    // 0xf8
};

void DrawPauseMapCrosshair(PauseMapPageView* page) __asm__("FUN_0026dcf0");
void DrawPauseMapCrosshair(PauseMapPageView* page) {
    u8 rect[16];
    u8 horizColor[4];
    u8 vertColor[12];
    f32 centerY = static_cast<f32>(page->viewBottom / 2) + page->cursorY;
    CRect_Init(static_cast<f32>(page->viewLeft), centerY - 1.0f,
                 static_cast<f32>(page->viewRight), centerY + 1.0f, rect);
    SetRGBA(horizColor, 0xff, 0x8b, 0xc2, 0xb4);
    CSprite2d_DrawRect(rect, horizColor, 1);

    f32 centerX = static_cast<f32>(page->viewRight / 2) + page->cursorX;
    CRect_Init(centerX - 1.0f, 0.0f, centerX + 1.0f, 401.0f, rect);
    SetRGBA(vertColor, 0xff, 0x8b, 0xc2, 0xb4);
    CSprite2d_DrawRect(rect, vertColor, 1);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026dcf0);
#endif

#ifdef NON_MATCHING
void DrawPauseMapInfo(u8* page) __asm__("FUN_0026de08");
void DrawPauseMapInfo(u8* page) {
    u8 color[16];
    u8 clipRect1[16];
    f32 outPos[2];
    f32 screenPos[4];
    f32 queryPos[3];
    u8 textOut[512];
    u8 clipRect2[16];
    u8 bgColor[16];

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (StuntJumpsFn_002af148(gpMenuPrefs) != 0) {
        f32 boxHeight = 22.0f;
        if (gRadar == 0) {
            CRadar_Alloc();
        }
        u16 count = *reinterpret_cast<u16*>(gRadar + 0x268);
        f32 negHalfCount = -static_cast<f32>(count - 1) * 0.5f;
        s32 rows = static_cast<s32>(-FloorF(negHalfCount));
        for (s32 i = 0; i < rows; i++) {
            boxHeight += 16.0f;
        }

        Font_SetStyle(1);
        Font_Reset();
        Font_SetScale(0.6f);

        u8* col = page + 0x50;
        RGBA_Make(color, col[0], col[1], col[2], col[3]);
        Font_SetColor(color);

        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        u32 legendTitle = Text_Get(gTextObject, gStuntJumps_004AFD68);
        s32 x = 0x2b;
        s32 y = 0x3b;
        s32 idx = 1;
        s32 colCount = 0;

        Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, clipRect1);
        CFont_CountLines(legendTitle, 0, clipRect1, 1);

        s32 titleLines = static_cast<s32>(Font_GetHeight());
        f32 lineHeight = 0.0f;
        f32 titleOffset = static_cast<f32>(titleLines) * lineHeight + 8.0f;
        boxHeight += titleOffset;

        CRect_Init(13.0f, boxHeight + 45.0f, 467.0f, 45.0f, color);
        SetRGBA(bgColor, 100, 100, 100, 190);
        CSprite2d_DrawRect(color, bgColor, 1);

        while (true) {
            if (gRadar == 0) {
                CRadar_Alloc();
            }
            if (idx >= *reinterpret_cast<u16*>(gRadar + 0x268)) {
                break;
            }
            if (gRadar == 0) {
                CRadar_Alloc();
            }
            s32 radarPtr = gRadar;
            if (gRadar == 0) {
                CRadar_Alloc();
            }
            u64 iconEntry = *reinterpret_cast<u64*>(gRadar + idx * 8 + 0x0c);
            if (StuntJumpsFn_00112498(radarPtr, x, y, iconEntry) != 0) {
                y = static_cast<s32>(static_cast<f32>(y) + 16.0f);
            } else {
                colCount++;
                if (colCount == 2) {
                    rows--;
                    colCount = 0;
                }
            }
            if (idx == rows) {
                x = 0xf0;
                y = 0x3b;
            }
            idx++;
        }

        if (gRadar == 0) {
            CRadar_Alloc();
        }
        ZeroMemory(reinterpret_cast<void*>(gRadar + 0x264), 0, 4);

        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        u32 legendTitle2 = Text_Get(gTextObject, gStuntJumps_004AFD68);
        Font_PrintString(legendTitle2, 0x2b, static_cast<s32>((boxHeight + 45.0f) - titleOffset));
    }

    if (gRadar == 0) {
        CRadar_Alloc();
    }
    s32 viewLeft = *reinterpret_cast<s32*>(page + 0x10);
    s32 viewTop = *reinterpret_cast<s32*>(page + 0x14);
    s32 viewRight = *reinterpret_cast<s32*>(page + 0x18);
    s32 viewBottom = *reinterpret_cast<s32*>(page + 0x1c);
    f32 cursorX = *reinterpret_cast<f32*>(page + 0xf4);
    f32 cursorY = *reinterpret_cast<f32*>(page + 0xf8);

    screenPos[0] = static_cast<f32>(viewRight / 2) + cursorX + 1.0f;
    screenPos[1] = static_cast<f32>(viewBottom / 2) + cursorY;
    StuntJumpsFn_00114978(gRadar, reinterpret_cast<f32*>(color), screenPos);

    if (gRadar == 0) {
        CRadar_Alloc();
    }
    StuntJumpsFn_00114d80(1.0f, gRadar, outPos, reinterpret_cast<f32*>(color));

    queryPos[0] = outPos[0];
    queryPos[1] = outPos[1];
    queryPos[2] = 25.0f;

    s32 zone = 0;
    if (StuntJumpsFn_00367528(TheZones, queryPos, *reinterpret_cast<s32*>(TheZones + 0xc)) != 0) {
        zone = CTheZones_FindSmallestNavigationZoneForPosition(TheZones, queryPos, 1, 0);
    }

    if (zone != 0) {
        StuntJumpsFn_001a76f8(textOut, StuntJumpsFn_003673f8(zone));
    } else {
        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        StuntJumpsFn_001a76f8(textOut, Text_Get(gTextObject, gStuntJumps_004AFD70));
    }

    Font_SetStyle(2);
    Font_Reset();
    Font_SetScale(*reinterpret_cast<f32*>(page + 0x5c));
    Font_SetJustify(1);

    f32 boxLeft = static_cast<f32>(viewLeft) + 20.0f;
    f32 boxTop = static_cast<f32>(viewTop) + 20.0f;
    f32 boxRight = static_cast<f32>(viewLeft + viewRight) - 20.0f;
    f32 boxBottom = static_cast<f32>(viewTop + viewBottom);
    Rect_Set(boxLeft, boxTop, boxRight, boxBottom, clipRect2);

    u8* fontCol = reinterpret_cast<u8*>(Font_GetColor());
    u8* dstCol = reinterpret_cast<u8*>(screenPos);
    dstCol[0] = fontCol[0];
    dstCol[1] = fontCol[1];
    dstCol[2] = fontCol[2];
    dstCol[3] = fontCol[3];

    f32 textHeight = static_cast<f32>(StuntJumpsFn_003f4110()) * 0.5f;
    Font_PrintStringInternal(textOut, static_cast<s32>(boxLeft), static_cast<s32>(boxBottom - textHeight),
                 screenPos, clipRect2, 0);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026de08);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_0026E480);

#ifdef NON_MATCHING
void DrawPauseMapLegend(u8* page) __asm__("FUN_0026e488");
void DrawPauseMapLegend(u8* page) {
    u8 rect[16];
    u8 fontColor[4];
    u8 bgColor[12];
    f32 top = 45.0f;
    f32 bottom = (static_cast<f32>(gStuntJumps_00488060 + 1) * 16.0f + 35.0f) + top;
    CRect_Init(13.0f, bottom, 467.0f, top, rect);
    SetRGBA(bgColor, 100, 100, 100, 190);
    CSprite2d_DrawRect(rect, bgColor, 1);

    Font_SetStyle(1);
    Font_Reset();
    Font_SetScale(0.6f);

    u8* col = page + 0x54;
    RGBA_Make(fontColor, col[0], col[1], col[2], col[3]);
    Font_SetColor(fontColor);

    u8* titleCol = (page[0xdc] != 0) ? (page + 0x50) : (page + 0x54);
    RGBA_Make(fontColor, titleCol[0], titleCol[1], titleCol[2], titleCol[3]);
    Font_SetColor(fontColor);

    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    u32 titleText = Text_Get(gTextObject, gStuntJumps_004AFD78);
    Font_PrintString(titleText, 0x2b, 0x3b);

    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    if (StuntJumpsFn_002af3e8(gpMenuPrefs) == -1) {
        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        u32 valueText = Text_Get(gTextObject, gStuntJumps_004AFD80);
        Font_PrintString(valueText, 0x139, 0x3b);
    } else {
        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        u32 textBuf = gTextObject;
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        u8* legendTable = StuntJumpsFn_002af3c8(gpMenuPrefs);
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        s32 selectedIdx = StuntJumpsFn_002af3e8(gpMenuPrefs);
        const char* label = *reinterpret_cast<const char**>(legendTable + selectedIdx * 8);
        u32 valueText = Text_Get(textBuf, label);
        Font_PrintString(valueText, 0x139, 0x3b);
    }

    s32 nextY = static_cast<s32>(static_cast<f32>(0x3b) + 16.0f);
    if (gStuntJumps_00488060 != 0) {
        u8* optCol = (page[0xdc] == 1) ? (page + 0x54) : (page + 0x50);
        RGBA_Make(fontColor, optCol[0], optCol[1], optCol[2], optCol[3]);
        Font_SetColor(fontColor);

        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        u32 optText = Text_Get(gTextObject, gStuntJumps_004AFD88);
        Font_PrintString(optText, 0x2b, nextY);

        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (StuntJumpsFn_002af3d0(gpMenuPrefs) != 0) {
            if (gTextObject == 0) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            u32 stateText = Text_Get(gTextObject, gStuntJumps_004AFD90);
            Font_PrintString(stateText, 0x139, nextY);
        } else {
            if (gTextObject == 0) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            u32 stateText = Text_Get(gTextObject, gStuntJumps_004AFD80);
            Font_PrintString(stateText, 0x139, nextY);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026e488);
#endif

#ifdef NON_MATCHING
void MenuMapScreenLoadTexture(void* self) __asm__("FUN_0026e948");
void MenuMapScreenLoadTexture(void* self) {
    u8* bytes = static_cast<u8*>(self);
    CTxdStore_PushCurrentTxd();
    u32 txdSlot = CTxdStore_FindTxdSlot(*reinterpret_cast<void**>(gStuntJumps_004874A4));
    CTxdStore_SetCurrentTxd(txdSlot);
    CSprite2d_SetTexture(bytes + 0xe0, *reinterpret_cast<void**>(gStuntJumps_004874A0));
    CTxdStore_PopCurrentTxd();
}
#else
void MenuMapScreenLoadTexture(s32 self) {
    CTxdStore_PushCurrentTxd();
    u32 uVar1 = CTxdStore_FindTxdSlot(*(void**)gStuntJumps_004874A4);
    CTxdStore_SetCurrentTxd(uVar1);
    CSprite2d_SetTexture((void*)(self + 0xe0), *(void**)gStuntJumps_004874A0);
    CTxdStore_PopCurrentTxd();
}
#endif

#ifdef NON_MATCHING
void SetWaterModeAndRebuild(void* self, u32 mode) __asm__("FUN_0026e998");
void SetWaterModeAndRebuild(void* self, u32 mode) {
    (void)self;
    gStuntJumps_004874C0 = mode;
    InitialiseWaterLevel();
}
#else
void SetWaterModeAndRebuild(void* a0, u32 a1) {
    gStuntJumps_004874C0 = a1;
    InitialiseWaterLevel();
}
#endif

#ifdef NON_MATCHING
void InitWaterWaveMaps(void) __asm__("FUN_0026e9b8");
void InitWaterWaveMaps(void) {
    void* mem = AllocMemory(0x76b0);
    gStuntJumps_00487500 = StuntJumpsFn_003614c8(32.0f, mem);
    mem = AllocMemory(0x45e0);
    gStuntJumps_00487504 = StuntJumpsFn_0011a458(32.0f, 32.0f, mem);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026e9b8);
#endif

#ifdef NON_MATCHING
struct WaterEventCallback {
    s32 refCount;
    void* vtable;
    void (*callback)(s32);
};

struct WaterEventVector {
    WaterEventCallback** begin;
    WaterEventCallback** end;
    WaterEventCallback** reserved;
    WaterEventCallback** capacity;
};

static inline void WaterEventAddRef(WaterEventCallback* cb) {
    if (cb != NULL) {
        cb->refCount++;
    }
}

static inline void WaterEventRelease(WaterEventCallback* cb) {
    if (cb != NULL && --cb->refCount == 0) {
        FreeMemory(cb);
    }
}

void InitialiseWaterLevel(void) __asm__("FUN_0026ea28");
void InitialiseWaterLevel(void) {
    InitWaterWaveMaps();
    WaterInitStub();

    WaterEventCallback* cb = static_cast<WaterEventCallback*>(AllocMemory(sizeof(WaterEventCallback)));
    cb->refCount = 0;
    cb->vtable = &gStuntJumps_0048FDB8;
    cb->callback = CleanupWaterWaveMaps;
    WaterEventAddRef(cb);

    u8* managerBytes = reinterpret_cast<u8*>(gVolatileHeap);
    WaterEventVector* listeners = reinterpret_cast<WaterEventVector*>(managerBytes + 0x138);
    if (listeners->end != listeners->capacity) {
        if (listeners->end != NULL) {
            *listeners->end = cb;
            WaterEventAddRef(cb);
        }
        listeners->end++;
    } else {
        s32 oldCount = listeners->end - listeners->begin;
        s32 growCount = (oldCount != 0) ? oldCount : 1;
        s32 newCount = oldCount + growCount;
        u32 newBytes = static_cast<u32>(newCount) * sizeof(WaterEventCallback*);

        WaterEventCallback** newBegin = NULL;
        if (newCount != 0) {
            if (newBytes <= 0x100) {
                newBegin = static_cast<WaterEventCallback**>(StlPoolAlloc(newBytes));
            } else {
                newBegin = static_cast<WaterEventCallback**>(AllocMemory(static_cast<s32>(newBytes)));
            }
        }

        WaterEventCallback** dst = newBegin;
        for (WaterEventCallback** src = listeners->begin; src != listeners->end; ++src, ++dst) {
            if (dst != NULL) {
                *dst = *src;
                WaterEventAddRef(*src);
            }
        }
        for (s32 i = 0; i < growCount; ++i, ++dst) {
            if (dst != NULL) {
                *dst = cb;
                WaterEventAddRef(cb);
            }
        }

        for (WaterEventCallback** cur = listeners->begin; cur != listeners->end; ++cur) {
            WaterEventRelease(*cur);
        }

        if (listeners->begin != NULL) {
            u32 oldBytes = static_cast<u32>(listeners->capacity - listeners->begin) * sizeof(WaterEventCallback*);
            if (oldBytes <= 0x100) {
                StlPoolFree(listeners->begin);
            } else {
                FreeMemory(listeners->begin);
            }
        }

        listeners->begin = newBegin;
        listeners->end = dst;
        listeners->capacity = newBegin + newCount;
    }

    if (*reinterpret_cast<s32*>(managerBytes + 0x130) != 0) {
        typedef void (*CallbackFn)(WaterEventCallback*, s32);
        CallbackFn* vtbl = reinterpret_cast<CallbackFn*>(cb->vtable);
        vtbl[2](cb, 0);
    }

    WaterEventRelease(cb);

    CTxdStore_PushCurrentTxd();
    u32 txd = CTxdStore_FindTxdSlot(const_cast<char*>(gStuntJumps_004AFDD8));
    CTxdStore_SetCurrentTxd(txd);

    if (gStuntJumps_004874CC == NULL) {
        gStuntJumps_004874CC = RwTextureRead(gStuntJumps_004AFDE8, 0);
    }
    gpWaterRaster = *gStuntJumps_004874CC;

    if (gStuntJumps_004874D4 == NULL) {
        gStuntJumps_004874D4 = RwTextureRead(gStuntJumps_004AFDF8, 0);
    }
    gStuntJumps_004874D0 = *gStuntJumps_004874D4;

    if (gStuntJumps_004874DC == NULL) {
        gStuntJumps_004874DC = RwTextureRead(gStuntJumps_004AFE00, 0);
    }
    gStuntJumps_004874D8 = *gStuntJumps_004874DC;

    if (gStuntJumps_004874E4 == NULL) {
        gStuntJumps_004874E4 = RwTextureRead(gStuntJumps_004AFE18, 0);
    }
    gStuntJumps_004874E0 = *gStuntJumps_004874E4;

    if (gStuntJumps_004874EC == NULL) {
        gStuntJumps_004874EC = RwTextureRead(gStuntJumps_004AFE28, 0);
    }
    gStuntJumps_004874E8 = *gStuntJumps_004874EC;

    CTxdStore_PopCurrentTxd();
    CreateWaterMeshes();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026ea28);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_0026EE48);

#ifdef NON_MATCHING
struct WaterWaveSample {
    u8 pad00[0x18];
    f32 zOffset; // 0x18
};

struct WaterLevelData {
    u8 pad00[0x4];
    f32* heights;     // 0x04
    u8 pad08[0x1004];
    s8 grid[1];       // 0x100c
};

u32 GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 ignoreHeightCheck) __asm__("FUN_0026ee50");
u32 GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 ignoreHeightCheck) {
    WaterWaveSample* samples[4];
    f32 u;
    f32 v;
    *outZ = 6.0f;
    if (-2400.0f <= x) {
        if (1600.0f < x) return 1;
        if (y < -2000.0f) return 1;
        if (2000.0f < y) return 1;
        WaterLevelData* waterData = reinterpret_cast<WaterLevelData*>(gStuntJumps_004874C0);
        s32 idx = static_cast<s32>((y + 2048.0f) * 0.03125f)
                + static_cast<s32>((x + 2048.0f + 400.0f) * 0.03125f) * 0x80;
        s8 cell = waterData->grid[idx];
        if (cell == -0x80) {
            return 0;
        }
        v = 0.0f;
        u = 0.0f;
        StuntJumpsFn_0011aec8(x, y, gStuntJumps_00487504, &u, &v, reinterpret_cast<void**>(samples));
        f32 waterZ = waterData->heights[static_cast<u8>(cell)];
        *outZ = waterZ;
        waterZ = waterZ + samples[0]->zOffset * (1.0f - u) * (1.0f - v)
                        + samples[1]->zOffset * u * (1.0f - v)
                        + samples[2]->zOffset * (1.0f - u) * v
                        + samples[3]->zOffset * u * v;
        *outZ = waterZ;
        if (ignoreHeightCheck == 0) {
            bool belowWater = (50.0f < waterZ - z);
            if (2.457f <= z && -212.0f <= x && x <= -110.0f && -1330.0f <= y && y <= -1451.0f) {
                belowWater = true;
            }
            if (belowWater) {
                *outZ = 0.0f;
                return 0;
            }
        }
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026ee50);
#endif

#ifdef NON_MATCHING
u32 GetWaterLevelNoWaves(f32 x, f32 y, f32* outZ) __asm__("FUN_0026f108");
u32 GetWaterLevelNoWaves(f32 x, f32 y, f32* outZ) {
    if (gStuntJumps_004874C0 == 0) {
        *outZ = 0.0f;
        return 0;
    }
    WaterLevelData* waterData = reinterpret_cast<WaterLevelData*>(gStuntJumps_004874C0);
    s32 idx = static_cast<s32>((y + 2048.0f) * 0.03125f)
            + static_cast<s32>((x + 2048.0f + 400.0f) * 0.03125f) * 0x80;
    u8 cell = static_cast<u8>(waterData->grid[idx]);
    if (cell == 0x80) {
        return 0;
    }
    *outZ = waterData->heights[cell];
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026f108);
#endif

#ifdef NON_MATCHING
struct WaterWaveNormalSample {
    u8 pad00[0x4];
    f32 nx; // 0x04
    f32 ny; // 0x08
    f32 nz; // 0x0c
};

f32* GetWaterNormal(f32* out, f32 x, f32 y) __asm__("FUN_0026f1a8");
f32* GetWaterNormal(f32* out, f32 x, f32 y) {
    WaterWaveNormalSample* samples[4];
    f32 u = 0.0f;
    f32 v = 0.0f;
    StuntJumpsFn_0011aec8(x, y, gStuntJumps_00487504, &u, &v, reinterpret_cast<void**>(samples));
    f32 w00 = (1.0f - u) * (1.0f - v);
    f32 w10 = u * (1.0f - v);
    f32 w01 = (1.0f - u) * v;
    f32 w11 = u * v;
    out[0] = samples[0]->nx * w00 + samples[1]->nx * w10 + samples[2]->nx * w01 + samples[3]->nx * w11;
    out[1] = samples[0]->ny * w00 + samples[1]->ny * w10 + samples[2]->ny * w01 + samples[3]->ny * w11;
    out[2] = samples[0]->nz * w00 + samples[1]->nz * w10 + samples[2]->nz * w01 + samples[3]->nz * w11;
    out[3] = 0.0f;
    return out;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026f1a8);
#endif

#ifdef NON_MATCHING
u32 GetWaterTextureHandle(void) __asm__("FUN_0026f348");
u32 GetWaterTextureHandle(void) {
    return gStuntJumps_004874F8;
}
#else
u32 GetWaterTextureHandle(void) {
    return (u32)gStuntJumps_004874F8;
}
#endif

#ifdef NON_MATCHING
void UpdateWaterWaves(void) __asm__("FUN_0026f358");
void UpdateWaterWaves(void) {
    f32 waveStep = gStuntJumps_004CD42C * 0.0005f + 0.0006f;
    f32 waveAngle = static_cast<f32>(m_snTimeInMilliseconds & 0xfff) * 0.0015339808f;
    if (m_UserPause == 0 && m_CodePause == 0) {
        gStuntJumps_00487548 += waveStep;
        gStuntJumps_0048754C += waveStep;
        gStuntJumps_00487550 += waveStep * 1.1f + GameSin(waveAngle) * 0.0005f;
        gStuntJumps_00487554 -= waveStep * 1.2f + GameCos(waveAngle * 1.3f) * 0.0005f;
    }
    if (gStuntJumps_00487514 != 0) {
        UpdateBoatWakes(waveStep, waveAngle);
    }
    if (1.0f <= gStuntJumps_00487550) gStuntJumps_00487550 = 0.0f;
    if (gStuntJumps_00487554 <= 0.0f) gStuntJumps_00487554 = 1.0f;
    if (1.0f <= gStuntJumps_00487548) gStuntJumps_00487548 = 0.0f;
    if (1.0f <= gStuntJumps_0048754C) gStuntJumps_0048754C = 0.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026f358);
#endif

#ifdef NON_MATCHING
void RenderWater(void) __asm__("FUN_0026f550");
void RenderWater(void) {
    struct WaterColorRGBA {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };

    struct WaterLevelGridData {
        u8 pad00[0x4];
        f32* heights;     // 0x04
        u8 pad08[0x4];
        u8 grid[1];       // 0x0c
    };

    f32 waterZ = 0.0f;
    if (gStuntJumps_004874F8 > 0) {
        gStuntJumps_004874F8--;
    }

    if (StuntJumpsFn_003bacf8() == 0) {
        return;
    }

    UpdateWaterWaves();
    TempBufferVerticesStored = 0;
    TempBufferIndicesStored = 0;
    gStuntJumps_004CD428 = 0;

    u8* timeCycle = reinterpret_cast<u8*>(gTimeCycle);
    u32 waterColorPacked =
        (static_cast<u32>(static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x3350))) & 0xffU) |
        ((static_cast<u32>(static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x3354))) & 0xffU) << 8) |
        ((static_cast<u32>(static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x3358))) & 0xffU) << 16) |
        0xff000000U;

    RwRenderStateSet(1, gpWaterRaster);
    RwRenderStateSet(0xb, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 1);

    f32* camPos = reinterpret_cast<f32*>(TheCamera + 0x30);
    f32 camX = camPos[0];
    f32 camY = camPos[1];
    f32 camZ = camPos[2];

    f32 viewDist;
    if (camZ < 15.0f) {
        viewDist = gStuntJumps_00487530;
    } else if (camZ > 60.0f) {
        viewDist = gStuntJumps_00487534;
    } else {
        viewDist = gStuntJumps_00487530 + (gStuntJumps_00487534 - gStuntJumps_00487530) * (camZ - 15.0f) * 0.022222223f;
    }

    s32 minX = static_cast<s32>(((camX - viewDist) + 2048.0f + 400.0f) * 0.0078125f);
    s32 maxX = static_cast<s32>((camX + viewDist + 2048.0f + 400.0f) * 0.0078125f + 1.0f);
    s32 minY = static_cast<s32>(((camY - viewDist) + 2048.0f) * 0.0078125f);
    s32 maxY = static_cast<s32>((camY + viewDist + 2048.0f) * 0.0078125f + 1.0f);

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;
    if (minX >= 0x1f) minX = 0x1f;
    if (maxX < 0) maxX = 0;
    if (maxY < 0) maxY = 0;
    if (minY >= 0x1f) minY = 0x1f;
    if (maxX >= 0x1f) maxX = 0x1f;
    if (maxY >= 0x1f) maxY = 0x1f;

    f32 viewDistSq = viewDist * viewDist;

    WaterColorRGBA color;
    SetRGBA(
        &color,
        static_cast<u8>(waterColorPacked & 0xff),
        static_cast<u8>((waterColorPacked >> 8) & 0xff),
        static_cast<u8>((waterColorPacked >> 16) & 0xff),
        static_cast<u8>((waterColorPacked >> 24) & 0xff));
    color.r >>= 1;
    color.g >>= 1;
    color.b >>= 1;

    u32* waterMeshes = &gStuntJumps_004874B8;
    for (s32 i = 0; i < 2; i++) {
        u32 mesh = waterMeshes[i];
        StuntJumpsFn_002ec540(mesh, color.a);
        StuntJumpsFn_002ec538(
            mesh,
            (static_cast<u32>(color.a) << 24) |
                (static_cast<u32>(color.b) << 16) |
                (static_cast<u32>(color.g) << 8) |
                static_cast<u32>(color.r));
        StuntJumpsFn_002ec1c0(mesh);
    }

    WaterLevelGridData* waterData = reinterpret_cast<WaterLevelGridData*>(gStuntJumps_004874C0);
    f32 minDetailDistSq = (gStuntJumps_00487544 - 128.0f) * (gStuntJumps_00487544 - 128.0f);

    for (s32 gx = minX; gx <= maxX; gx++) {
        s32 row0 = (gx * 2) * 0x40;
        s32 row1 = (gx * 2 + 1) * 0x40;
        for (s32 gy = minY; gy <= maxY; gy++) {
            s32 col0 = gy * 2;
            s32 col1 = col0 + 1;
            u8 c00 = waterData->grid[row0 + col0];
            u8 c10 = waterData->grid[row1 + col0];
            u8 c01 = waterData->grid[row0 + col1];
            u8 c11 = waterData->grid[row1 + col1];

            if ((c00 & 0x80) == 0 || (c10 & 0x80) == 0 ||
                (c01 & 0x80) == 0 || (c11 & 0x80) == 0) {
                f32 worldX = static_cast<f32>(gx - 0x10) * 128.0f - 400.0f;
                f32 worldY = static_cast<f32>(gy - 0x10) * 128.0f;
                f32 dx = camX - (worldX + 64.0f);
                f32 dy = camY - (worldY + 64.0f);
                f32 distSq = dx * dx + dy * dy;

                if (distSq <= viewDistSq) {
                    gStuntJumps_004CD428 = 1;
                    if ((c00 & 0x80) == 0) waterZ = waterData->heights[c00];
                    if ((c10 & 0x80) == 0) waterZ = waterData->heights[c10];
                    if ((c01 & 0x80) == 0) waterZ = waterData->heights[c01];
                    if ((c11 & 0x80) == 0) waterZ = waterData->heights[c11];

                    if (minDetailDistSq <= distSq) {
                        DrawWaterSurfaceTile(worldX, worldY, waterZ);
                    }
                }
            }
        }
    }

    for (s32 i = 0; i < 0x1a; i++) {
        f32 worldX = (static_cast<f32>(i) * 256.0f - 2048.0f - 1280.0f) + 128.0f - 400.0f;
        f32 dx = worldX - camX;
        f32 dxSq = dx * dx;
        for (s32 j = 0; j < 5; j++) {
            f32 baseY = static_cast<f32>(j) * 256.0f - 2048.0f - 1280.0f;
            f32 y0 = baseY + 128.0f;
            f32 dy0 = y0 - camY;
            if (SqrtF(dxSq + dy0 * dy0) <= viewDistSq) {
                DrawWaterSurfaceTile256(worldX - 128.0f, y0 - 128.0f, 0.0f);
            }

            f32 y1 = -y0;
            f32 dy1 = y1 - camY;
            if (SqrtF(dxSq + dy1 * dy1) <= viewDistSq) {
                DrawWaterSurfaceTile256(worldX - 128.0f, y1 - 128.0f, 0.0f);
            }
        }
    }

    for (s32 j = 5; j < 0x15; j++) {
        f32 worldY = (static_cast<f32>(j) * 256.0f - 2048.0f - 1280.0f) + 128.0f;
        f32 dy = worldY - camY;
        f32 dySq = dy * dy;
        for (s32 i = 0; i < 5; i++) {
            f32 x0 = (static_cast<f32>(i) * 256.0f - 2048.0f - 1280.0f) + 128.0f - 400.0f;
            f32 dx0 = x0 - camX;
            if (SqrtF(dx0 * dx0 + dySq) <= viewDistSq) {
                DrawWaterSurfaceTile256(x0 - 128.0f, worldY - 128.0f, 0.0f);
            }

            f32 x1 = (static_cast<f32>(-i) * 256.0f + 2048.0f + 1280.0f) - 128.0f - 400.0f;
            f32 dx1 = x1 - camX;
            if (SqrtF(dx1 * dx1 + dySq) <= viewDistSq) {
                DrawWaterSurfaceTile256(x1 - 128.0f, worldY - 128.0f, 0.0f);
            }
        }
    }

    RwRenderStateSet(1, gpWaterRaster);
    u32* meshTable = &gStuntJumps_004874B0;
    for (s32 level = 2; level < 4; level++) {
        u32 mesh = meshTable[level];
        StuntJumpsFn_002ebeb8(mesh);
        f32 uvScale = static_cast<f32>(0x20 << (level & 0x1f)) * 0.03125f;
        for (s32 u = 0; u < 2; u++) {
            for (s32 v = 0; v < 2; v++) {
                StuntJumpsFn_002ebec0(mesh, u, v);
                StuntJumpsFn_002ec018(
                    static_cast<f32>(u) * uvScale + gStuntJumps_00487548,
                    static_cast<f32>(v) * uvScale + gStuntJumps_0048754C,
                    mesh);
            }
        }
        StuntJumpsFn_002ec0e0(mesh);
        StuntJumpsFn_002ec360(mesh);
        StuntJumpsFn_002ec528(mesh);
    }

    FlushWaterRenderBatch(0);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RenderWaterEffects();
    Init2DRenderState();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026f550);
#endif

#ifdef NON_MATCHING
void RenderWaterEffects(void) __asm__("FUN_0026fef8");
void RenderWaterEffects(void) {
    if (gStuntJumps_004CD428 != 0) {
        UpdateWaterSeagulls();
        UpdateWaterBoats();
        UpdateWaterParticles();
    }
}
#else
void RenderWaterEffects(void) {
    if (gStuntJumps_004CD428 != 0) {
        UpdateWaterSeagulls();
        UpdateWaterBoats();
        UpdateWaterParticles();
    }
}
#endif

#ifdef NON_MATCHING
void WaterInitStub(void) __asm__("FUN_0026ff30");
void WaterInitStub(void) {
}
#else
void WaterInitStub(void) {
}
#endif

#ifdef NON_MATCHING
void WaterShutdownStub(void) __asm__("FUN_0026ff38");
void WaterShutdownStub(void) {
}
#else
void StuntJumpsFn_0026ff38(void) {
}
#endif

#ifdef NON_MATCHING
u32 IsOutsideWaterGridMargin(f32* pos, s32 margin) __asm__("FUN_0026ff40");
u32 IsOutsideWaterGridMargin(f32* pos, s32 margin) {
    s32 gridX = static_cast<s32>(pos[0] * 0.0125f + 30.0f);
    s32 gridY = static_cast<s32>(pos[1] * 0.0125f + 25.0f);
    if (gridX >= 50) gridX = 49;
    if (gridY >= 50) gridY = 49;
    if (gridX < 0) gridX = 0;
    if (gridY < 0) gridY = 0;
    if (margin <= gridX && gridX < 50 - margin && margin <= gridY && gridY < 50 - margin) {
        return 0;
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026ff40);
#endif

#ifdef NON_MATCHING
void UpdateWaterSeagulls(void) __asm__("FUN_0026fff8");
void UpdateWaterSeagulls(void) {
    f32 pos[4];
    f32 vel[4];
    f32 camX = TheCamera[0x30 / 4];
    f32 camY = TheCamera[0x34 / 4];
    f32 camZ = TheCamera[0x38 / 4];
    u32 camW = reinterpret_cast<u32*>(TheCamera)[0x3c / 4];
    u8 currentHour = ms_nGameClockHours;
    if (CCullZones_CamNoRain() == 0 && CCullZones_PlayerNoRain() == 0 && (NewWeatherType == 0 || NewWeatherType == 4) && static_cast<u8>(currentHour - 7) < 13) {
        if (gStuntJumps_005103A0 == 0) {
            gStuntJumps_00510390[2] = 0.0f;
            gStuntJumps_005103A0 = 1;
            gStuntJumps_00510390[0] = 0.0f;
            gStuntJumps_00510390[1] = 0.0f;
        }
        if (gStuntJumps_005103C0 == 0) {
            gStuntJumps_005103B0[2] = 0;
            gStuntJumps_005103C0 = 1;
            gStuntJumps_005103B0[0] = 0;
            gStuntJumps_005103B0[1] = 0;
        }
        if (AbsF(gStuntJumps_00510390[0] - camX) + AbsF(gStuntJumps_00510390[1] - camY) + AbsF(gStuntJumps_00510390[2] - camZ) <= 1.5f) {
            if (5000 < static_cast<u32>(m_snTimeInMilliseconds - gStuntJumps_005103C4) && 1000 < static_cast<u32>(m_snTimeInMilliseconds - gStuntJumps_00487560)) {
                gStuntJumps_00487560 = m_snTimeInMilliseconds;
                pos[0] = camX;
                pos[1] = camY;
                pos[2] = camZ;
                reinterpret_cast<u32*>(pos)[3] = camW;
                f32 dist = RandFloat01() * 60.0f + 90.0f;
                u32 angleIdx = GetRandomNumber() & 0x3ff;
                pos[1] += dist * (CParticle_m_SinTable[angleIdx] + CParticle_m_CosTable[angleIdx]);
                pos[0] += dist * (CParticle_m_CosTable[angleIdx] - CParticle_m_SinTable[angleIdx]);
                pos[2] += RandFloat01() * 20.0f + 10.0f;
                vel[0] = RandFloat01() * 2.0f - 1.0f;
                vel[1] = RandFloat01() * 2.0f - 1.0f;
                vel[2] = 0.0f;
                CParticle_AddParticle(0, 0x52, pos, vel, 0, 0, 0, 0, 0);
            }
        } else {
            reinterpret_cast<u32*>(gStuntJumps_00510390)[3] = camW;
            gStuntJumps_005103C4 = m_snTimeInMilliseconds;
            gStuntJumps_00510390[0] = camX;
            gStuntJumps_00510390[1] = camY;
            gStuntJumps_00510390[2] = camZ;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_0026fff8);
#endif

#ifdef NON_MATCHING
struct WaterPedEntity {
    u8 pad00[0x30];
    f32 posX;  // 0x30
    f32 posY;  // 0x34
    f32 posZ;  // 0x38
    u32 posW;  // 0x3c
};

void UpdateWaterBoats(void) __asm__("FUN_002702c0");
void UpdateWaterBoats(void) {
    f32 pos[4];
    f32 vel[4];
    f32 waterZ[4];
    WaterPedEntity* ped = reinterpret_cast<WaterPedEntity*>(FindPlayerPed());
    pos[0] = ped->posX;
    pos[1] = ped->posY;
    pos[2] = ped->posZ;
    reinterpret_cast<u32*>(pos)[3] = ped->posW;

    if (gStuntJumps_005103E0 == 0) {
        gStuntJumps_005103D0[2] = 0.0f;
        gStuntJumps_005103E0 = 1;
        gStuntJumps_005103D0[0] = 0.0f;
        gStuntJumps_005103D0[1] = 0.0f;
    }
    if (gStuntJumps_00510400 == 0) {
        gStuntJumps_005103F0[2] = 0;
        gStuntJumps_00510400 = 1;
        gStuntJumps_005103F0[0] = 0;
        gStuntJumps_005103F0[1] = 0;
    }

    f32 distMoved = AbsF(gStuntJumps_005103D0[0] - pos[0])
                  + AbsF(gStuntJumps_005103D0[1] - pos[1])
                  + AbsF(gStuntJumps_005103D0[2] - pos[2]);
    if (distMoved <= 1.5f) {
        if (5000 < static_cast<u32>(m_snTimeInMilliseconds - gStuntJumps_00510404) &&
            4000 < static_cast<u32>(m_snTimeInMilliseconds - gStuntJumps_00487564)) {
            gStuntJumps_00487564 = m_snTimeInMilliseconds;
            f32 dist = RandFloat01() * 300.0f + 450.0f;
            u32 angleIdx = GetRandomNumber() & 0x3ff;
            pos[1] += dist * (CParticle_m_SinTable[angleIdx] + CParticle_m_CosTable[angleIdx]);
            pos[0] += dist * (CParticle_m_CosTable[angleIdx] - CParticle_m_SinTable[angleIdx]);
            if (GetWaterLevelNoWaves(pos[0], pos[1], waterZ) != 0 && WaterShutdownStub(pos, 1) != 0) {
                pos[2] = waterZ[0] + 9.5f;
                vel[1] = 0.0f;
                vel[2] = 0.0f;
                vel[0] = RandFloat01() * 0.2f - 0.1f;
                u32 variant = GetRandomNumber();
                CParticle_AddParticle(0, 0x53, pos, vel, 0, 0, 0, variant & 7, 0);
            }
        }
    } else {
        gStuntJumps_00510404 = m_snTimeInMilliseconds;
        gStuntJumps_005103D0[0] = pos[0];
        gStuntJumps_005103D0[1] = pos[1];
        gStuntJumps_005103D0[2] = pos[2];
        reinterpret_cast<u32*>(gStuntJumps_005103D0)[3] = reinterpret_cast<u32*>(pos)[3];
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002702c0);
#endif

#ifdef NON_MATCHING
struct WaterParticleNode {
    u8 pad00[0x20];
    s32 endTime;             // 0x20
    u8 pad24[0x09];
    u8 alpha;                // 0x2d
    u8 pad2e[0x0c];
    s16 expired;             // 0x3a
    u8 pad3c[0x0c];
    WaterParticleNode* next; // 0x48
};

void UpdateWaterParticles(void) __asm__("FUN_00270550");
void UpdateWaterParticles(void) {
    WaterParticleNode* node = *reinterpret_cast<WaterParticleNode**>(gParticleData + 0x2b4c);
    if (node != 0) {
        s32 endTime = node->endTime;
        while (true) {
            u32 currentTime = m_snTimeInMilliseconds;
            if (static_cast<u32>(endTime - 32000) < currentTime &&
                currentTime < static_cast<u32>(endTime - 22000)) {
                u32 nextAlpha = node->alpha + 1;
                if (nextAlpha > 0xc0) {
                    nextAlpha = 0xc0;
                }
                node->alpha = static_cast<u8>(nextAlpha);
            }
            if (static_cast<u32>(endTime - 10000) < currentTime) {
                node->expired = 1;
            }
            node = node->next;
            if (node == 0) {
                break;
            }
            endTime = node->endTime;
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00270550);
#endif

#ifdef NON_MATCHING
void RenderTransparentWater(void) __asm__("FUN_002705c8");
void RenderTransparentWater(void) {
    struct WaterColorRGBA {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };

    struct WaterLevelGridData {
        u8 pad00[0x4];
        f32* heights;        // 0x04
        u8 pad08[0x4];
        u8 coarseGrid[0x1000]; // 0x0c
        u8 fineGrid[1];      // 0x100c
    };

    gStuntJumps_004874F4 ^= 1;
    bool lookingPosX = false;
    bool lookingNegX = false;
    bool lookingPosY = false;
    bool lookingNegY = false;

    if (StuntJumpsFn_003bacf8() == 0) {
        return;
    }

    f32 detailDist = gStuntJumps_00487540;
    f32 detailDistSq = detailDist * detailDist;
    f32 midDetailDist = gStuntJumps_00487538 + (gStuntJumps_00487540 - gStuntJumps_0048753C);

    f32* camForward = reinterpret_cast<f32*>(TheCamera + 0x10);
    f32* camPos = reinterpret_cast<f32*>(TheCamera + 0x30);
    f32 fwdX = camForward[0];
    f32 fwdY = camForward[1];
    f32 fwdZ = camForward[2];
    f32 camX = camPos[0];
    f32 camY = camPos[1];
    f32 camZ = camPos[2];

    if (fwdZ > -0.8f) {
        if (AbsF(fwdY) < AbsF(fwdX)) {
            if (fwdX > 0.0f) {
                lookingPosX = true;
            } else {
                lookingNegX = true;
            }
        } else {
            if (fwdY > 0.0f) {
                lookingPosY = true;
            } else {
                lookingNegY = true;
            }
        }
    }

    f32 viewDist;
    if (camZ < 15.0f) {
        viewDist = gStuntJumps_00487530;
    } else if (camZ > 60.0f) {
        viewDist = gStuntJumps_00487534;
    } else {
        viewDist = gStuntJumps_00487530 + (gStuntJumps_00487534 - gStuntJumps_00487530) * (camZ - 15.0f) * 0.022222223f;
    }
    f32 viewDistSq = viewDist * viewDist;

    u8* timeCycle = reinterpret_cast<u8*>(gTimeCycle);
    u32 r = static_cast<u32>(static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x3350))) & 0xffU;
    u32 g = static_cast<u32>(static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x3354))) & 0xffU;
    u32 b = static_cast<u32>(static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x3358))) & 0xffU;
    s32 alphaRaw = static_cast<s32>(*reinterpret_cast<f32*>(timeCycle + 0x335c));

    u32 opaqueColor = r | (g << 8) | (b << 16) | 0xff000000U;
    u32 rgb = r | (g << 8) | (b << 16);
    u32 alphaColor = rgb | (static_cast<u32>(alphaRaw) << 24);
    if ((static_cast<u32>(alphaRaw) & 0xffU) < 200) {
        alphaColor = rgb | 0xc8000000U;
    }

    if (camZ > gStuntJumps_00487524) {
        alphaColor |= 0xff000000U;
        gStuntJumps_0048752C = 1.0f;
    } else if (camZ > gStuntJumps_00487520) {
        f32 t = (camZ - gStuntJumps_00487520) / (gStuntJumps_00487524 - gStuntJumps_00487520);
        u32 baseAlpha = alphaColor >> 24;
        u32 newAlpha = baseAlpha + static_cast<u32>(FloatToInt(static_cast<f32>(0xff - baseAlpha) * t));
        if (newAlpha > 0xff) {
            newAlpha = 0xff;
        }
        gStuntJumps_0048752C = gStuntJumps_00487528 + t * (1.0f - gStuntJumps_00487528);
        alphaColor = (alphaColor & 0xffffffU) | (newAlpha << 24);
    }

    gStuntJumps_004CD428 = 0;
    TempBufferVerticesStored = 0;
    TempBufferIndicesStored = 0;

    RwRenderStateSet(1, gpWaterRaster);
    RwRenderStateSet(0xb, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);

    f32 minXf = lookingPosX ? camX : (camX - viewDist);
    f32 maxXf = lookingNegX
        ? ((camX + 2048.0f + 400.0f) * 0.0078125f)
        : ((camX + viewDist + 2048.0f + 400.0f) * 0.0078125f + 1.0f);
    f32 minYf = lookingPosY ? camY : (camY - viewDist);
    f32 maxYf = lookingNegY
        ? ((camY + 2048.0f) * 0.0078125f)
        : ((camY + viewDist + 2048.0f) * 0.0078125f + 1.0f);

    s32 minX = static_cast<s32>((minXf + 2048.0f + 400.0f) * 0.0078125f);
    s32 maxX = static_cast<s32>(maxXf);
    s32 minY = static_cast<s32>((minYf + 2048.0f) * 0.0078125f);
    s32 maxY = static_cast<s32>(maxYf);

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;
    if (minX > 0x1f) minX = 0x1f;
    if (maxX < 0) maxX = 0;
    if (maxX > 0x1f) maxX = 0x1f;
    if (minY > 0x1f) minY = 0x1f;
    if (maxY < 0) maxY = 0;
    if (maxY > 0x1f) maxY = 0x1f;

    WaterColorRGBA color;
    SetRGBA(
        &color,
        static_cast<u8>(alphaColor & 0xff),
        static_cast<u8>((alphaColor >> 8) & 0xff),
        static_cast<u8>((alphaColor >> 16) & 0xff),
        static_cast<u8>((alphaColor >> 24) & 0xff));
    color.r >>= 1;
    color.g >>= 1;
    color.b >>= 1;

    u32* waterMeshes = &gStuntJumps_004874B0;
    for (s32 i = 0; i < 2; i++) {
        u32 mesh = waterMeshes[i];
        StuntJumpsFn_002ec540(mesh, color.a);
        StuntJumpsFn_002ec538(
            mesh,
            (static_cast<u32>(color.a) << 24) |
                (static_cast<u32>(color.b) << 16) |
                (static_cast<u32>(color.g) << 8) |
                static_cast<u32>(color.r));
        StuntJumpsFn_002ec1c0(mesh);
    }

    WaterLevelGridData* waterData = reinterpret_cast<WaterLevelGridData*>(gStuntJumps_004874C0);
    f32 fineDetailDistSq = gStuntJumps_00487544 * gStuntJumps_00487544;
    f32 midDetailThresholdSq = (midDetailDist + 16.0f) * (midDetailDist + 16.0f);
    void* frustum = TheCamera + 0xaa0;

    for (s32 gx = minX; gx <= maxX; gx++) {
        s32 row0 = gx * 0x80;
        s32 row1 = row0 + 0x40;
        for (s32 gy = minY; gy <= maxY; gy++) {
            s32 col = gy * 2;
            u8 c00 = waterData->coarseGrid[row0 + col];
            u8 c10 = waterData->coarseGrid[row1 + col];
            u8 c01 = waterData->coarseGrid[row0 + col + 1];
            u8 c11 = waterData->coarseGrid[row1 + col + 1];

            if ((c00 & 0x80) == 0 || (c10 & 0x80) == 0 ||
                (c01 & 0x80) == 0 || (c11 & 0x80) == 0) {
                f32 centerX = (static_cast<f32>(gx - 0x10) * 128.0f - 400.0f) + 64.0f;
                f32 centerY = static_cast<f32>(gy - 0x10) * 128.0f + 64.0f;
                f32 dx = camX - centerX;
                f32 dy = camY - centerY;
                f32 distSq = dx * dx + dy * dy;

                if (distSq < viewDistSq) {
                    f32 spherePos[3] = { centerX, centerY, 0.0f };
                    if (CCamera_IsSphereVisible(181.76f, TheCamera, spherePos, frustum) != 0 &&
                        distSq < fineDetailDistSq) {
                        for (s32 sx = gx * 2; sx <= gx * 2 + 1; sx++) {
                            for (s32 sy = gy * 2; sy <= gy * 2 + 1; sy++) {
                                u8 cell = waterData->coarseGrid[sx * 0x40 + sy];
                                if ((cell & 0x80) == 0) {
                                    f32 tileX = static_cast<f32>(sx - 0x20) * 64.0f - 400.0f;
                                    f32 tileY = static_cast<f32>(sy - 0x20) * 64.0f;
                                    f32 tdx = camX - (tileX + 32.0f);
                                    f32 tdy = camY - (tileY + 32.0f);
                                    f32 tDistSq = tdx * tdx + tdy * tdy;

                                    if (tDistSq < viewDistSq) {
                                        f32 tileSphere[3] = { tileX + 32.0f, tileY + 32.0f, 0.0f };
                                        if (CCamera_IsSphereVisible(90.88f, TheCamera, tileSphere, frustum) != 0) {
                                            if (tDistSq >= midDetailThresholdSq) {
                                                DrawWaterSurfaceTile64(tileX, tileY, waterData->heights[cell]);
                                            } else {
                                                s32 fx = sy * 2;
                                                for (s32 subX = 0; subX < 2; subX++) {
                                                    for (s32 subY = 0; subY < 2; subY++) {
                                                        u8 fineCell = waterData->fineGrid[fx + subY + ((sx * 2 + subX) * 0x80)];
                                                        if ((fineCell & 0x80) == 0) {
                                                            f32 subPosX = tileX + static_cast<f32>(subX) * 32.0f;
                                                            f32 subPosY = tileY + static_cast<f32>(subY) * 32.0f;
                                                            f32 sdx = camX - (subPosX + 16.0f);
                                                            f32 sdy = camY - (subPosY + 16.0f);
                                                            if (sdx * sdx + sdy * sdy < detailDistSq) {
                                                                StuntJumpsFn_00271fe8(subPosX, subPosY, waterData->heights[fineCell], &alphaColor);
                                                            } else {
                                                                AddWaterEffectAtPos(subPosX, subPosY, waterData->heights[fineCell]);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    RwRenderStateSet(1, gpWaterRaster);
    RwRenderStateSet(1, gpWaterRaster);

    for (s32 level = 0; level < 2; level++) {
        u32 mesh = waterMeshes[level];
        StuntJumpsFn_002ebeb8(mesh);
        f32 uvScale = static_cast<f32>(0x20 << (level & 0x1f)) * 0.03125f;
        for (s32 u = 0; u < 2; u++) {
            for (s32 v = 0; v < 2; v++) {
                StuntJumpsFn_002ebec0(mesh, u, v);
                StuntJumpsFn_002ec018(
                    static_cast<f32>(u) * uvScale + gStuntJumps_00487548,
                    static_cast<f32>(v) * uvScale + gStuntJumps_0048754C,
                    mesh);
            }
        }
        StuntJumpsFn_002ec0e0(mesh);
        StuntJumpsFn_002ec360(mesh);
        StuntJumpsFn_002ec528(mesh);
    }

    if (gStuntJumps_004CD428 != 0) {
        RwRenderStateSet(1, gpWaterRaster);
        gStuntJumps_00729510[GsRegQueueCount * 2 + 2] = 0x48;
        gStuntJumps_00729510[GsRegQueueCount * 2] = 0x5c002;
        GsRegQueueCount++;
        StuntJumpsFn_00317fb8(GsState, gStuntJumps_004874D8, 1, 1);
        StuntJumpsFn_002f7b30();
        StuntJumpsFn_002ec360(gStuntJumps_004874A8);
        StuntJumpsFn_002ec528(gStuntJumps_004874A8);
    }

    FlushWaterRenderBatch(0);
    if (gStuntJumps_00487514 != 0) {
        RenderBoatWakes();
    }
    Init2DRenderState();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002705c8);
#endif

#ifdef NON_MATCHING
void DrawWaterSurfaceTile(f32 x, f32 y, f32 z) __asm__("FUN_00271420");
void DrawWaterSurfaceTile(f32 x, f32 y, f32 z) {
    u8 transform[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(transform);
    StuntJumpsFn_003f9e50(transform);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    pos[3] = 1.0f;
    StuntJumpsFn_003f9f48(transform, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874B8, transform);
}
#else
void DrawWaterSurfaceTile(f32 x, f32 y, f32 z) {
    u8 mat[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(mat);
    StuntJumpsFn_003f9e50(mat);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    pos[3] = 1.0f;
    StuntJumpsFn_003f9f48(mat, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874B8, mat);
}
#endif

#ifdef NON_MATCHING
void DrawWaterSurfaceTile256(f32 x, f32 y, f32 z) __asm__("FUN_002714c8");
void DrawWaterSurfaceTile256(f32 x, f32 y, f32 z) {
    u8 transform[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(transform);
    StuntJumpsFn_003f9e50(transform);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    pos[3] = 1.0f;
    StuntJumpsFn_003f9f48(transform, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874BC, transform);
}
#else
void DrawWaterSurfaceTile256(f32 x, f32 y, f32 z) {
    u8 mat[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(mat);
    StuntJumpsFn_003f9e50(mat);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    pos[3] = 1.0f;
    StuntJumpsFn_003f9f48(mat, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874BC, mat);
}
#endif

#ifdef NON_MATCHING
void DrawWaterSurfaceTile64(f32 x, f32 y, f32 z) __asm__("FUN_00271570");
void DrawWaterSurfaceTile64(f32 x, f32 y, f32 z) {
    u8 transform[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(transform);
    StuntJumpsFn_003f9e50(transform);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    pos[3] = 1.0f;
    StuntJumpsFn_003f9f48(transform, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874B4, transform);
}
#else
void DrawWaterSurfaceTile64(f32 x, f32 y, f32 z) {
    u8 mat[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(mat);
    StuntJumpsFn_003f9e50(mat);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    pos[3] = 1.0f;
    StuntJumpsFn_003f9f48(mat, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874B4, mat);
}
#endif

#ifdef NON_MATCHING
void AddWaterEffectAtPos(f32 x, f32 y, f32 z) __asm__("FUN_00271618");
void AddWaterEffectAtPos(f32 x, f32 y, f32 z) {
    u8 mat[64];
    f32 pos[4];
    StuntJumpsFn_003f9e48(mat);
    StuntJumpsFn_003f9e50(mat);
    pos[0] = x + gStuntJumps_006FE980[0];
    pos[3] = 1.0f;
    pos[1] = y + gStuntJumps_006FE980[1];
    pos[2] = (z - 0.5f) + gStuntJumps_006FE980[2];
    StuntJumpsFn_003f9f48(mat, pos);
    StuntJumpsFn_002ec1e0(gStuntJumps_004874B0, mat);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00271618);
#endif

#ifdef NON_MATCHING
u32 GetDistanceToWater(f32 x, f32 y) __asm__("FUN_002717f8");
u32 GetDistanceToWater(f32 x, f32 y) {
    f32 minDistSq = 1e10f;
    s32 x0 = static_cast<s32>(((x - 75.0f) + 400.0f + 2048.0f) * 0.03125f - 1.0f);
    s32 x1 = static_cast<s32>((x + 75.0f + 400.0f + 2048.0f) * 0.03125f + 1.0f);
    s32 y0 = static_cast<s32>(((y - 75.0f) + 2048.0f) * 0.03125f - 1.0f);
    s32 y1 = static_cast<s32>((y + 75.0f + 2048.0f) * 0.03125f + 1.0f);
    if (x0 < 0) x0 = 0;
    if (x1 < 0) x1 = 0;
    if (y0 < 0) y0 = 0;
    if (y1 < 0) y1 = 0;
    if (x0 > 0x7f) x0 = 0x7f;
    if (x1 > 0x7f) x1 = 0x7f;
    if (y0 > 0x7f) y0 = 0x7f;
    if (y1 > 0x7f) y1 = 0x7f;
    WaterLevelData* waterData = reinterpret_cast<WaterLevelData*>(gStuntJumps_004874C0);
    for (s32 ix = x0; ix <= x1; ix++) {
        s8* cell = &waterData->grid[y0 + ix * 0x80];
        for (s32 iy = y0; iy <= y1; iy++, cell++) {
            if ((static_cast<u8>(*cell) & 0x80) == 0) {
                f32 dy = (static_cast<f32>(iy - 0x40) * 32.0f + 32.0f) - y;
                f32 dx = ((static_cast<f32>(ix - 0x40) * 32.0f + 32.0f) - 400.0f) - x;
                f32 distSq = dx * dx + dy * dy;
                if (distSq < minDistSq) {
                    minDistSq = distSq;
                }
            }
        }
    }
    f32 dist = SqrtF(minDistSq) - 23.0f;
    if (dist < 0.0f) dist = 0.0f;
    if (dist > 75.0f) dist = 75.0f;
    union { f32 f; u32 u; } conv;
    conv.f = dist;
    return conv.u;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002717f8);
#endif

#ifdef NON_MATCHING
void FlushWaterRenderBatch(s32 flag) __asm__("FUN_002719f8");
void FlushWaterRenderBatch(s32 flag) {
    u8 state[48];
    if (TempBufferVerticesStored != 0 && RwIm3DTransform(TempBufferRenderVertices, TempBufferVerticesStored, 0, 1) != 0) {
        CMatrix_ResetOrientation(state);
        if (flag == 0) {
            StuntJumpsFn_00403848(1.0f, gStuntJumps_00487548, 1.0f, gStuntJumps_0048754C, state);
        } else {
            StuntJumpsFn_00403848(1.0f, gStuntJumps_00487558, 1.0f, gStuntJumps_0048755C, state);
        }
        Timer2_SetTextureMatrix(state);
        RwIm3DRenderIndexedPrimitive(3, TempBufferRenderIndexList, TempBufferIndicesStored);
        RwIm3DEnd();
        StuntJumpsFn_00403820(state, 2);
    }
    TempBufferVerticesStored = 0;
    TempBufferIndicesStored = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002719f8);
#endif

#ifdef NON_MATCHING
void CleanupWaterWaveMaps(s32 mode) __asm__("FUN_00271af0");
void CleanupWaterWaveMaps(s32 mode) {
    if (mode == 0 || mode == 3) {
        StuntJumpsFn_00361770(gStuntJumps_00487500);
        StuntJumpsFn_0011a680(gStuntJumps_00487504);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00271af0);
#endif

#ifdef NON_MATCHING
f32 GetWaterNoiseRandom(void) __asm__("FUN_00271b48");
f32 GetWaterNoiseRandom(void) {
    f32 r = RandFloat01();
    return r + r - 1.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00271b48);
#endif

#ifdef NON_MATCHING
void CreateWaterMeshes(void) __asm__("FUN_00271b78");
void CreateWaterMeshes(void) {
    gStuntJumps_004874A8 = StuntJumpsFn_002eba90(AllocMemory(0x90), 17, 17, 100, 1);
    gStuntJumps_004874AC = StuntJumpsFn_0040fb70(0.25f, AllocMemory(0x34), 3, 3, (void*)GetWaterNoiseRandom);

    for (s32 pass = 0; pass < 2; ++pass) {
        StuntJumpsFn_002ebeb8(gStuntJumps_004874A8);
        f32 v = 0.0f;
        f32 y = 0.0f;
        for (s32 j = 0; j < 17; ++j) {
            f32 u = 0.0f;
            f32 x = 0.0f;
            for (s32 i = 0; i < 17; ++i) {
                StuntJumpsFn_002ebec0(gStuntJumps_004874A8, i, j);
                StuntJumpsFn_002ebf58(x, y, 0.0f, gStuntJumps_004874A8);
                StuntJumpsFn_002ec018(u, v, gStuntJumps_004874A8);
                StuntJumpsFn_002ec070(0.0f, 1.0f, 0.0f, gStuntJumps_004874A8);
                x += 2.0f;
                u += 0.0625f;
            }
            y += 2.0f;
            v += 0.0625f;
        }
        StuntJumpsFn_002ec0e0(gStuntJumps_004874A8);
        StuntJumpsFn_002ec528(gStuntJumps_004874A8);
    }

    f32 minBounds[4];
    f32 maxBounds[4];
    StuntJumpsFn_0039cd88(0.0f, 0.0f, -10.0f, 0.0f, minBounds);
    StuntJumpsFn_0039cd88(32.0f, 32.0f, 10.0f, 0.0f, maxBounds);
    StuntJumpsFn_002ec1a8(gStuntJumps_004874A8, minBounds, maxBounds);

    u32* waterMeshes = &gStuntJumps_004874B0;
    waterMeshes[0] = StuntJumpsFn_002eba90(AllocMemory(0x90), 2, 2, 150, 0);
    waterMeshes[1] = StuntJumpsFn_002eba90(AllocMemory(0x90), 2, 2, 200, 0);
    waterMeshes[2] = StuntJumpsFn_002eba90(AllocMemory(0x90), 2, 2, 150, 0);
    waterMeshes[3] = StuntJumpsFn_002eba90(AllocMemory(0x90), 2, 2, 50, 0);

    s32 size = 32;
    for (s32 idx = 0; idx < 4; ++idx) {
        f32 sizeF = static_cast<f32>(size);
        f32 uvScale = sizeF * 0.03125f;
        for (s32 pass = 0; pass < 2; ++pass) {
            StuntJumpsFn_002ebeb8(waterMeshes[idx]);
            for (s32 j = 0; j < 2; ++j) {
                for (s32 i = 0; i < 2; ++i) {
                    StuntJumpsFn_002ebec0(waterMeshes[idx], j, i);
                    StuntJumpsFn_002ebf58(static_cast<f32>(j * size), static_cast<f32>(i * size), 0.0f, waterMeshes[idx]);
                    StuntJumpsFn_002ec018(static_cast<f32>(j) * uvScale, static_cast<f32>(i) * uvScale, waterMeshes[idx]);
                }
            }
            StuntJumpsFn_002ec0e0(waterMeshes[idx]);
            StuntJumpsFn_002ec528(waterMeshes[idx]);
        }

        StuntJumpsFn_0039cd88(0.0f, 0.0f, -1.2f, 1.0f, minBounds);
        StuntJumpsFn_0039cd88(sizeF, sizeF, 1.2f, 1.0f, maxBounds);
        StuntJumpsFn_002ec1a8(waterMeshes[idx], minBounds, maxBounds);
        size *= 2;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00271b78);
#endif

#ifdef NON_MATCHING
void InitWaterTileRender(void) __asm__("FUN_00271fe0");
void InitWaterTileRender(void) {
}
#else
void InitWaterTileRender(void) {
}
#endif

#ifdef NON_MATCHING
void RenderWaterTile(f32 x, f32 y, f32 z, u32* color) __asm__("FUN_00271fe8");
void RenderWaterTile(f32 x, f32 y, f32 z, u32* color) {
    u8 col[4];
    f32 pos[4];
    u8 mat[64];
    gStuntJumps_004874F8 = 0x14;
    if (gStuntJumps_004CD428 == 0) {
        if (gStuntJumps_00487518 != 0) {
            StuntJumpsFn_0011a690(gStuntJumps_004CD42C, gStuntJumps_00487504);
        }
        u32 packedColor = *color;
        u32* waterColor = reinterpret_cast<u32*>(gStuntJumps_00487504 + 0x10);
        *waterColor = (packedColor & 0xff000000) + (packedColor & 0xff0000) + (packedColor & 0xff00) + (packedColor & 0xff);
        gStuntJumps_004CD428 = 1;
        InitWaterTileRender();
        const u8* rgba = reinterpret_cast<const u8*>(color);
        SetRGBA(col, rgba[0], rgba[1], rgba[2], rgba[3]);
        col[2] >>= 1;
        col[1] >>= 1;
        col[0] >>= 1;
        u32 halvedColor = (static_cast<u32>(col[3]) * 0x1000000 +
                           static_cast<u32>(col[2]) * 0x10000 +
                           static_cast<u32>(col[1]) * 0x100) |
                          static_cast<u32>(col[0]);
        StuntJumpsFn_002ec538(gStuntJumps_004874A8, halvedColor);
        StuntJumpsFn_002ec540(gStuntJumps_004874A8, col[3]);
        StuntJumpsFn_002ec1c0(gStuntJumps_004874A8);
    }
    pos[1] = y + 16.0f;
    pos[2] = z + 2.0f;
    pos[0] = x + 16.0f;
    if (StuntJumpsFn_003fd650(32.0f, 32.0f, 4.0f, pos) == 0) {
        StuntJumpsFn_003f9e48(mat);
        StuntJumpsFn_003f9e50(mat);
        pos[0] = x + gStuntJumps_006FE980[0];
        pos[2] = z + gStuntJumps_006FE980[2];
        pos[3] = 1.0f;
        pos[1] = y + gStuntJumps_006FE980[1];
        StuntJumpsFn_003f9f48(mat, pos);
        StuntJumpsFn_002ec1e0(gStuntJumps_004874A8, mat);
        gStuntJumps_00489EAC = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00271fe8);
#endif

#ifdef NON_MATCHING
void FlushDmaChain(void) __asm__("FUN_002721f8");
void FlushDmaChain(void) {
    u32 oldMode = gStuntJumps_00510410[1];
    if (gStuntJumps_00510438 != 0) {
        gStuntJumps_00510410[1] = oldMode | 0x41;
        u8* tailTag = reinterpret_cast<u8*>(gStuntJumps_0051043C);
        tailTag[3] = 0x70;
        StuntJumpsFn_002723e8(1, gStuntJumps_00510438);
        gStuntJumps_00510438 = 0;
    }
    gStuntJumps_00510410[1] = oldMode;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002721f8);
#endif

#ifdef NON_MATCHING
void DmaChainAppend(u32 addr, u32 tag) __asm__("FUN_00272268");
void DmaChainAppend(u32 addr, u32 tag) {
    if (gStuntJumps_00510438 == 0) {
        gStuntJumps_00510438 = addr;
        gStuntJumps_0051043C = tag;
        return;
    }
    u32 phys = addr & 0xcfffffff;
    if ((phys & 0xc0000000) != 0) {
        phys += 0x40000000;
    }
    u8* tailTag = reinterpret_cast<u8*>(gStuntJumps_0051043C);
    tailTag[3] = 0x20;
    *reinterpret_cast<u32*>(tailTag + 4) = phys;
    gStuntJumps_0051043C = tag;
}
#else
void DmaChainAppend(u32 addr, u32 tag) {
    if (gStuntJumps_00510438 == 0) {
        gStuntJumps_00510438 = addr;
        gStuntJumps_0051043C = tag;
        return;
    }
    u32 phys = addr & 0xcfffffff;
    if ((phys & 0xc0000000) != 0) {
        phys += 0x40000000;
    }
    *(u8*)(gStuntJumps_0051043C + 3) = 0x20;
    *(u32*)(gStuntJumps_0051043C + 4) = phys;
    gStuntJumps_0051043C = tag;
}
#endif

#ifdef NON_MATCHING
void DmaChainPrepend(u32 addr, u32 tag) __asm__("FUN_002722c8");
void DmaChainPrepend(u32 addr, u32 tag) {
    if (gStuntJumps_00510438 == 0) {
        gStuntJumps_00510438 = addr;
        gStuntJumps_0051043C = tag;
        return;
    }
    u32 phys = gStuntJumps_00510438 & 0xcfffffff;
    if ((phys & 0xc0000000) != 0) {
        phys += 0x40000000;
    }
    u8* newTag = reinterpret_cast<u8*>(tag);
    *reinterpret_cast<u32*>(newTag + 4) = phys;
    newTag[3] = 0x20;
    gStuntJumps_00510438 = addr;
}
#else
void DmaChainPrepend(u32 addr, s32 tag) {
    if (gStuntJumps_00510438 == 0) {
        gStuntJumps_00510438 = addr;
        gStuntJumps_0051043C = (u32)tag;
        return;
    }
    u32 phys = gStuntJumps_00510438 & 0xcfffffff;
    if ((phys & 0xc0000000) != 0) {
        phys += 0x40000000;
    }
    *(u32*)(tag + 4) = phys;
    *(u8*)(tag + 3) = 0x20;
    gStuntJumps_00510438 = addr;
}
#endif

#ifdef NON_MATCHING
void InitDmacState(void) __asm__("FUN_00272318");
void InitDmacState(void) {
    REG_DMAC_CTRL = 1;
    u32 stat = REG_DMAC_STAT;
    REG_DMAC_STAT = (stat & 0x631f0000) | 0xe31f;
    REG_DMAC_PCR = 0;
    REG_DMAC_ENABLEW = 0;
    gStuntJumps_00510438 = 0;
    gStuntJumps_0051043C = 0;
    u32* channelMode = &gStuntJumps_00510410[9];
    s32 idx = 9;
    do {
        *channelMode = 1;
        idx--;
        channelMode--;
    } while (idx >= 0);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272318);
#endif

#ifdef NON_MATCHING
void DmaSetChannelConfig(s32 channel, s32 dir, s32 mod, s32 tte, s32 asp, u32 sqwc0, s32 sqwc1) __asm__("FUN_002723a0");
void DmaSetChannelConfig(s32 channel, s32 dir, s32 mod, s32 tte, s32 asp, u32 sqwc0, s32 sqwc1) {
    u32 chcr = (dir != 0) ? 1u : 0u;
    if (mod != 0) {
        chcr |= 0x40u;
    }
    if (tte != 0) {
        chcr |= 0x80u;
    }
    REG_DMAC_SQWC = sqwc0 | (static_cast<u32>(sqwc1) << 16);
    if (asp != 0) {
        chcr |= 0x08u;
    }
    gStuntJumps_00510410[channel] = chcr;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002723a0);
#endif

#ifdef NON_MATCHING
void StuntJumpsFn_002723e8(u32 ch, u32 addr) {
    u32 phys = addr & 0xcfffffff;
    volatile u32* chcr = gStuntJumps_00487588[ch];
    if ((addr & 0xc0000000) != 0) {
        phys += 0x40000000;
    }
    chcr[0xc] = phys;
    chcr[8] = 0;
    REG_DMAC_STAT = 1 << (ch & 0x1f);
    *chcr = (gStuntJumps_00510410[ch] & 0xfffffff3) | 0x104;
    __asm__ volatile("sync");
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002723e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (handwritten Sony PS2 SDK sceDmaSync)
s32 StuntJumpsFn_00272480(u32 ch, s32 timeout) {
    volatile u32* chcr = gStuntJumps_00487588[ch];
    __asm__ volatile("sync\n\tsync.p");
    u32 count = (u32)(timeout - 1);
    while ((*chcr & 0x100) != 0) {
        do {
            u32 low = count & 0x7F;
            count--;
            if (low == 0) {
                break;
            }
            if (count == 0) {
                goto done;
            }
        } while (true);
    }
done:
    REG_DMAC_PCR = 1 << (ch & 0x1F);
    if (count == 0) {
        return 0;
    }
    while ((*chcr & 0x100) != 0) {
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00272470);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272480);
#endif

#ifdef NON_MATCHING
struct OpenFilePathStr {
    u32 length;   // 0x00
    u8* data;     // 0x04
};

void* OpenBufferedFile(const void* path, const char* mode) __asm__("FUN_00272510");
void* OpenBufferedFile(const void* path, const char* mode) {
    OpenFilePathStr resolved;
    resolved.length = 0;
    resolved.data = gEmptyString;

    OpenFilePathStr formatted;
    u32 pathLen = StrLen(path);
    StuntJumpsFn_00474188(&formatted, reinterpret_cast<const char*>(reinterpret_cast<u32*>(&gStuntJumps_00510440)[1]), gStuntJumps_00510440[0], path, pathLen);
    String_Assign(&resolved, formatted.data, formatted.length);
    if (formatted.data != gEmptyString) {
        void* alloc = GetMainHeap();
        HeapFree(alloc, formatted.data);
    }

    void* handle = CFileMgr_OpenFile(reinterpret_cast<const char*>(resolved.data));
    if (handle == 0) {
        if (resolved.data != gEmptyString) {
            void* alloc = GetMainHeap();
            HeapFree(alloc, resolved.data);
        }
        return 0;
    }

    u32* file = static_cast<u32*>(AllocMemory(0x14));
    file[0] = reinterpret_cast<u32>(handle);
    file[2] = 0xffffffff;
    file[1] = 0;
    file[4] = 0;

    if (resolved.data != gEmptyString) {
        void* alloc = GetMainHeap();
        HeapFree(alloc, resolved.data);
    }
    return file;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272510);
#endif

#ifdef NON_MATCHING
struct BufferedFile {
    void* handle;     // 0x00
    u32 position;     // 0x04
    u32 blockOffset;  // 0x08
    u32 bytesInBlock; // 0x0c
    u8* buffer;       // 0x10
};

u32 BufferedFileClose(BufferedFile* file) __asm__("FUN_00272628");
u32 BufferedFileClose(BufferedFile* file) {
    FileClose(file->handle);
    if (file->buffer != NULL) {
        OperatorDeleteArray(file->buffer);
    }
    FreeMemory(file);
    return 1;
}
#else
u32 BufferedFileClose(void* f) {
    u32* p = (u32*)f;
    FileClose((void*)p[0]);
    if (p[4] != 0) {
        OperatorDeleteArray((void*)p[4]);
    }
    FreeMemory(f);
    return 1;
}
#endif

#ifdef NON_MATCHING
u32 BufferedFileRead(u8* dst, s32 size, s32 count, BufferedFile* file) __asm__("FUN_00272670");
u32 BufferedFileRead(u8* dst, s32 size, s32 count, BufferedFile* file) {
    const u32 kBlockSize = 0x8000u;
    const u32 kBlockMask = 0xffff8000u;

    u32 totalBytes = static_cast<u32>(count * size);
    u32 bytesRead = 0;
    while (bytesRead < totalBytes) {
        u32 blockOffset = file->blockOffset;
        u32 position;
        if ((file->position & kBlockMask) == blockOffset) {
            position = file->position;
        } else {
            if (file->buffer == NULL) {
                file->buffer = static_cast<u8*>(OperatorNewArray(kBlockSize));
            }
            position = file->position;
            file->blockOffset = position & kBlockMask;
            StuntJumpsFn_00220730(file->handle, static_cast<s32>(file->blockOffset), 0);
            s32 fileSize = FileGetSize(file->handle);
            s32 remaining = fileSize - static_cast<s32>(file->blockOffset);
            s32 chunk = static_cast<s32>(kBlockSize);
            if (remaining < static_cast<s32>(kBlockSize) + 1) {
                chunk = remaining;
            }
            file->bytesInBlock = FileRead(file->handle, file->buffer, chunk);
            blockOffset = file->blockOffset;
            position = file->position;
        }
        u32 offsetInBlock = position - blockOffset;
        s32 available = static_cast<s32>(file->bytesInBlock) - static_cast<s32>(offsetInBlock);
        if (available == 0) {
            return bytesRead;
        }
        s32 toCopy = static_cast<s32>(totalBytes - bytesRead);
        if (available < toCopy) {
            toCopy = available;
        }
        MemCpy(dst + bytesRead, file->buffer + offsetInBlock, toCopy);
        bytesRead += static_cast<u32>(toCopy);
        file->position += static_cast<u32>(toCopy);
    }
    return bytesRead;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272670);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_002727A0);

#ifdef NON_MATCHING
s32 BufferedFileSeek(BufferedFile* file, s32 offset, s32 whence) __asm__("FUN_002727b0");
s32 BufferedFileSeek(BufferedFile* file, s32 offset, s32 whence) {
    if (whence == 0) {
        file->position = static_cast<u32>(offset);
    } else if (whence == 1) {
        file->position = static_cast<u32>(static_cast<s32>(file->position) + offset);
    } else if (whence == 2) {
        file->position = static_cast<u32>(FileGetSize(file->handle) - offset);
    }
    s32 fileSize = FileGetSize(file->handle);
    s32 pos = static_cast<s32>(file->position);
    s32 clamped = 0;
    if (pos >= 0) {
        clamped = pos;
        if (fileSize < pos) {
            clamped = fileSize;
        }
    }
    file->position = static_cast<u32>(clamped);
    return clamped;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002727b0);
#endif

#ifdef NON_MATCHING
void SetFilePathPrefix(const char* prefix) __asm__("FUN_00272860");
void SetFilePathPrefix(const char* prefix) {
    s32 length = (prefix != NULL) ? StrLen(prefix) : 0;
    String_Assign(gStuntJumps_00510440, prefix, length);
}
#else
void SetFilePathPrefix(const char* prefix) {
    String_Assign(gStuntJumps_00510440, prefix, (prefix != NULL) ? StrLen(prefix) : 0);
}
#endif

#ifdef NON_MATCHING
struct CustomStreamMemory {
    u32 start;  // 0x00
    u32 length; // 0x04
};

struct CustomStream {
    s32 type;     // 0x00
    u32 access;   // 0x04
    u32 pad08;    // 0x08
    union {
        BufferedFile* file;
        u32 position;
    };            // 0x0c
    u32 length;   // 0x10
    u32 memStart; // 0x14
    u32 pad18;    // 0x18
};

CustomStream* CustomStreamOpen(s32 type, u32 mode, const void* arg) __asm__("FUN_002728b8");
CustomStream* CustomStreamOpen(s32 type, u32 mode, const void* arg) {
    char modeStr[16];
    char* modePtr = modeStr;
    if (type == 2) {
        if ((mode & 1) != 0) {
            *modePtr++ = 'r';
        }
        if ((mode & 2) != 0) {
            *modePtr++ = 'w';
        }
        modePtr[0] = 'b';
        modePtr[1] = '\0';
        arg = OpenBufferedFile(arg, modeStr);
        if (arg == NULL) {
            return NULL;
        }
        type = 1;
    }
    if (type == 1) {
        CustomStream* stream = static_cast<CustomStream*>(AllocMemory(sizeof(CustomStream)));
        stream->type = 1;
        stream->access = mode;
        stream->file = static_cast<BufferedFile*>(const_cast<void*>(arg));
        return stream;
    }
    if (type == 3) {
        const CustomStreamMemory* mem = static_cast<const CustomStreamMemory*>(arg);
        CustomStream* stream = static_cast<CustomStream*>(AllocMemory(sizeof(CustomStream)));
        stream->type = 3;
        stream->access = mode;
        stream->memStart = mem->start;
        stream->position = 0;
        stream->length = mem->length;
        return stream;
    }
    return NULL;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002728b8);
#endif

#ifdef NON_MATCHING
u32 CustomStreamClose(CustomStream* stream) __asm__("FUN_002729a8");
u32 CustomStreamClose(CustomStream* stream) {
    if (stream != NULL) {
        if (stream->type == 1) {
            BufferedFileClose(stream->file);
        } else if (stream->type != 3) {
            return 0;
        }
        FreeMemory(stream);
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002729a8);
#endif

#ifdef NON_MATCHING
CustomStream* CustomStreamSkip(CustomStream* stream, u64 offset) __asm__("FUN_00272a00");
CustomStream* CustomStreamSkip(CustomStream* stream, u64 offset) {
    if (stream->type == 1) {
        BufferedFileSeek(reinterpret_cast<u32*>(stream->file), static_cast<s32>(offset & 0xffffffff), 1);
        return stream;
    }
    if (stream->type == 3) {
        u64 remaining = static_cast<u64>(stream->length - stream->position);
        if (remaining < offset) {
            offset = remaining;
        }
        stream->position += static_cast<u32>(offset);
        return stream;
    }
    return NULL;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272a00);
#endif

#ifdef NON_MATCHING
u32 CustomStreamRead(CustomStream* stream, void* dst, u32 size) __asm__("FUN_00272a78");
u32 CustomStreamRead(CustomStream* stream, void* dst, u32 size) {
    if (stream->type == 1) {
        return BufferedFileRead(reinterpret_cast<s32>(dst), 1, static_cast<s32>(size),
                            reinterpret_cast<u32*>(stream->file));
    }
    if (stream->type == 3) {
        u32 remaining = stream->length - stream->position;
        u32 bytesToRead = size;
        if (remaining < size) {
            bytesToRead = remaining;
        }
        MemCpy(dst, reinterpret_cast<void*>(stream->memStart + stream->position),
                     static_cast<s32>(bytesToRead));
        stream->position += bytesToRead;
        return bytesToRead;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272a78);
#endif

#ifdef NON_MATCHING
struct PathPrefixBuffer {
    u32 length;   // 0x00
    u32 dataAddr; // 0x04
};

void ResetPathPrefixBuffer(s32 enable, s32 flags) __asm__("FUN_00272b08");
void ResetPathPrefixBuffer(s32 enable, s32 flags) {
    if (flags == 0xffff && enable != 0) {
        PathPrefixBuffer* buffer = reinterpret_cast<PathPrefixBuffer*>(gStuntJumps_00510440);
        buffer->dataAddr = reinterpret_cast<u32>(gEmptyString);
        buffer->length = 0;
    }
}
#else
void ResetPathPrefixBuffer(s32 a0, s32 a1) {
    if (a1 == 0xffff && a0 != 0) {
        u32* p = (u32*)gStuntJumps_00510440;
        p[1] = (u32)gEmptyString;
        p[0] = 0;
    }
}
#endif

#ifdef NON_MATCHING
void InitPathPrefixBuffer(void) __asm__("FUN_00272b38");
void InitPathPrefixBuffer(void) {
    ResetPathPrefixBuffer(1, 0xffff);
}
#else
void InitPathPrefixBuffer(void) {
    ResetPathPrefixBuffer(1, 0xffff);
}
#endif

#ifdef NON_MATCHING
void ReleaseStuntJumpPool(void) __asm__("FUN_00272b58");
void ReleaseStuntJumpPool(void) {
    StuntJumpsFn_00478bf0(gStuntJumps_00487A90);
}
#else
void ReleaseStuntJumpPool(void) {
    StuntJumpsFn_00478bf0(gStuntJumps_00487A90);
}
#endif

#ifdef NON_MATCHING
void FreeStuntJumpPoolNode(void* node) __asm__("FUN_00272b80");
void FreeStuntJumpPoolNode(void* node) {
    StuntJumpsFn_00478c88(gStuntJumps_00487A90, node);
}
#else
void FreeStuntJumpPoolNode(void* a0) {
    StuntJumpsFn_00478c88(gStuntJumps_00487A90, a0);
}
#endif

#ifdef NON_MATCHING
struct PoolListNode {
    u8 pad00[0x0c];
    PoolListNode* prev; // 0x0c
    PoolListNode* next; // 0x10
};

struct PoolList {
    PoolListNode* head; // 0x00
};

void ClearPoolList(PoolList* list) __asm__("FUN_00272ba8");
void ClearPoolList(PoolList* list) {
    PoolListNode* cur = list->head;
    while (cur != NULL) {
        PoolListNode* next = cur->next;
        if (list->head == cur) {
            list->head = next;
        }
        if (cur->prev != NULL) {
            cur->prev->next = cur->next;
        }
        if (cur->next != NULL) {
            cur->next->prev = cur->prev;
        }
        FreeStuntJumpPoolNode(cur);
        cur = next;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272ba8);
#endif

#ifdef NON_MATCHING
struct ScriptCoordArgs {
    u8 pad00[0x10];
    u8 buffer[1]; // 0x10
};

u64 ScriptSetCoordWithGroundZ_1(ScriptCoordArgs* script) __asm__("FUN_00272c30");
u64 ScriptSetCoordWithGroundZ_1(ScriptCoordArgs* script) {
    f32 pos[3];
    CRunningScript_CollectParameters(script, script->buffer, 4, ScriptParams);
    pos[0] = ScriptParams[0];
    if (ScriptParams[2] == -100.0f || ScriptParams[2] <= -250.0f) {
        pos[2] = CWorld_FindGroundZForCoord(ScriptParams[0], ScriptParams[1]);
    } else {
        pos[2] = ScriptParams[2];
    }
    pos[1] = ScriptParams[1];
    StuntJumpsFn_00370ef0(gStuntJumps_0050DF04, pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272c30);
#endif

#ifdef NON_MATCHING
u64 ScriptSetCoordWithGroundZ_2(ScriptCoordArgs* script) __asm__("FUN_00272cf0");
u64 ScriptSetCoordWithGroundZ_2(ScriptCoordArgs* script) {
    f32 pos[3];
    CRunningScript_CollectParameters(script, script->buffer, 4, ScriptParams);
    pos[0] = ScriptParams[0];
    if (ScriptParams[2] == -100.0f || ScriptParams[2] <= -250.0f) {
        pos[2] = CWorld_FindGroundZForCoord(ScriptParams[0], ScriptParams[1]);
    } else {
        pos[2] = ScriptParams[2];
    }
    pos[1] = ScriptParams[1];
    StuntJumpsFn_00370f50(gStuntJumps_0050DF04, pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272cf0);
#endif

#ifdef NON_MATCHING
u64 ScriptSetCoordWithGroundZ_3(ScriptCoordArgs* script) __asm__("FUN_00272db0");
u64 ScriptSetCoordWithGroundZ_3(ScriptCoordArgs* script) {
    f32 pos[3];
    CRunningScript_CollectParameters(script, script->buffer, 4, ScriptParams);
    pos[0] = ScriptParams[0];
    if (ScriptParams[2] == -100.0f || ScriptParams[2] <= -250.0f) {
        pos[2] = CWorld_FindGroundZForCoord(ScriptParams[0], ScriptParams[1]);
    } else {
        pos[2] = ScriptParams[2];
    }
    pos[1] = ScriptParams[1];
    StuntJumpsFn_00371730(gStuntJumps_0050DF04, pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272db0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00272E70);

#ifdef NON_MATCHING
struct CreditEntry {
    u32 offsetY; // 0x00
    u32 text;    // 0x04
};

struct CreditsBuffer {
    u8 pad00[0x14];
    s32 count; // 0x14
};

struct CreditsPadState {
    u8 pad00[0x22];
    s16 cross;      // 0x22
    u8 pad24[0x06];
    s16 square;     // 0x2a
    u8 pad2c[0x26];
    s16 prevCross;  // 0x52
};

static inline CreditsBuffer* GetCreditsBuffer(void) {
    if (gTextObject == 0) {
        void* buf = AllocMemory(5000);
        gTextObject = CText_Construct(buf);
    }
    return reinterpret_cast<CreditsBuffer*>(gTextObject);
}

void RenderCredits(void) __asm__("FUN_00272e78");
void RenderCredits(void) {
    u8 rect[16];
    if (gStuntJumps_004875B0 == 0) {
        return;
    }

    u32 mgr = CMenuManager_GetInstance();
    if (CMenuManager_GetIsMenuActive(mgr) != 0) {
        return;
    }

    CPad_UpdatePads();
    CreditsPadState* pad = reinterpret_cast<CreditsPadState*>(GetPad(0));
    if (pad->cross != 0 && pad->prevCross == 0) {
        ClearCreditsList();
        return;
    }

    Init2DRenderState();
    pad = reinterpret_cast<CreditsPadState*>(GetPad(0));
    if (pad->square == 0) {
        gStuntJumps_004875B4 += 1;
    } else {
        gStuntJumps_004875B4 += 0x14;
    }

    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(2);
    Rect_Set(40.0f, 0.0f, 440.0f, 272.0f, rect);
    Font_DrawRect(rect);

    CreditEntry* entries = reinterpret_cast<CreditEntry*>(gStuntJumps_00510450[0]);
    for (s32 i = 0; i < GetCreditsBuffer()->count; i++) {
        PrintCreditText(0.6f, static_cast<f32>(gStuntJumps_004875B4), entries[i].text,
                     static_cast<u64>(entries[i].offsetY));
    }

    if (reinterpret_cast<u32*>(TheCamera)[(0x6f4d14 - 0x6f44d0) / 4] != 0) {
        StuntJumpsFn_00376ca0();
    }

    s32 lastOffset = static_cast<s32>(entries[GetCreditsBuffer()->count - 1].offsetY);
    if (lastOffset - (gStuntJumps_004875B4 - 0x1c0) < -0x100) {
        ClearCreditsList();
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00272e78);
#endif

#ifdef NON_MATCHING
u32 PrintCreditText(f32 scale, f32 scrollY, u32 text, u64 offsetY) __asm__("FUN_00273080");
u32 PrintCreditText(f32 scale, f32 scrollY, u32 text, u64 offsetY) {
    u8 col[16];
    f32 lineY = (static_cast<f32>(static_cast<u32>(offsetY)) + 498.0f) - scrollY;
    if (-206.0f < lineY && lineY < 398.0f) {
        Font_SetStyle(1);
        RGBA_Make(col, 0xdc, 0xdc, 0xdc, 0xff);
        Font_SetScale(scale);
        Font_SetColor(col);
        Font_PrintString(text, 0x132, static_cast<s32>(lineY - 1.0f));
        return 1;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273080);
#endif

#ifdef NON_MATCHING
void BuildCreditsList(s32 startIdx) __asm__("FUN_00273180");
void BuildCreditsList(s32 startIdx) {
    char headerKey[16];
    char lineKey[16];
    u8 rect[16];

    FormatString(headerKey, gStuntJumps_004AFFB0, startIdx + 1);
    CreditsBuffer* buf = GetCreditsBuffer();
    StuntJumpsFn_003fadb0(reinterpret_cast<u32>(buf), headerKey);

    gStuntJumps_004875B4 = 0x30;
    gStuntJumps_004875B0 = 1;
    gStuntJumps_00510450[1] = gStuntJumps_00510450[0];

    s32 lineIdx = 0;
    s32 yOffset = 0;
    s32 creditIdx = 0;
    while (creditIdx < GetCreditsBuffer()->count) {
        s32 nextStart = startIdx + 1;
        FormatString(lineKey, gStuntJumps_004AFFC0, nextStart, lineIdx + 1);
        if (StuntJumpsFn_003fb218(reinterpret_cast<u32>(GetCreditsBuffer()), lineKey) == 0) {
            startIdx = nextStart;
            lineIdx = 0;
            FormatString(lineKey, gStuntJumps_004AFFC0, nextStart + 1, 1);
        }

        Font_SetStyle(1);
        Font_SetScale(0.6f);
        u32 text = Text_Get(reinterpret_cast<u32>(GetCreditsBuffer()), lineKey);
        Rect_Set(0.0f, 0.0f, 478.0f, 270.0f, rect);
        s32 numLines = CFont_CountLines(text, 0, rect, 1);
        f32 lineHeight = Font_GetHeight();
        s32 stepY = static_cast<s32>(static_cast<f32>(numLines) * lineHeight);

        CreditEntry entry;
        entry.offsetY = static_cast<u32>(yOffset);
        entry.text = Text_Get(reinterpret_cast<u32>(GetCreditsBuffer()), lineKey);

        u64* begin = gStuntJumps_00510450[0];
        u64* end = gStuntJumps_00510450[1];
        u64* cap = gStuntJumps_00510450[3];
        if (end != cap) {
            if (end != NULL) {
                *reinterpret_cast<CreditEntry*>(end) = entry;
            }
            gStuntJumps_00510450[1] = end + 1;
        } else {
            s32 oldCount = end - begin;
            s32 growCount = (oldCount != 0) ? oldCount : 1;
            s32 newCount = oldCount + growCount;
            u32 newBytes = static_cast<u32>(newCount) * sizeof(u64);

            u64* newBegin = NULL;
            if (newCount != 0) {
                if (newBytes <= 0x100) {
                    newBegin = static_cast<u64*>(StlPoolAlloc(newBytes));
                } else {
                    newBegin = static_cast<u64*>(AllocMemory(static_cast<s32>(newBytes)));
                }
            }

            u64* dst = newBegin;
            for (u64* src = begin; src != end; ++src, ++dst) {
                if (dst != NULL) {
                    *dst = *src;
                }
            }
            for (s32 i = 0; i < growCount; ++i, ++dst) {
                if (dst != NULL) {
                    *reinterpret_cast<CreditEntry*>(dst) = entry;
                }
            }

            if (begin != NULL) {
                u32 oldBytes = static_cast<u32>(cap - begin) * sizeof(u64);
                if (oldBytes <= 0x100) {
                    StlPoolFree(begin);
                } else {
                    FreeMemory(begin);
                }
            }

            gStuntJumps_00510450[0] = newBegin;
            gStuntJumps_00510450[1] = dst;
            gStuntJumps_00510450[3] = newBegin + newCount;
        }

        yOffset += stepY;
        lineIdx++;
        creditIdx++;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273180);
#endif

#ifdef NON_MATCHING
void ClearCreditsList(void) __asm__("FUN_00273610");
void ClearCreditsList(void) {
    gStuntJumps_004875B0 = 0;
    u64* end = gStuntJumps_00510450[1];
    for (u64* entry = gStuntJumps_00510450[0]; entry != end; entry++) {
    }
    gStuntJumps_00510450[1] = gStuntJumps_00510450[0];
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273610);
#endif

#ifdef NON_MATCHING
u32 IsStuntJumpInactive(void) __asm__("FUN_00273658");
u32 IsStuntJumpInactive(void) {
    return (u32)(gStuntJumps_004875B0 ^ 1);
}
#else
u32 IsStuntJumpInactive(void) {
    return (u32)(gStuntJumps_004875B0 ^ 1);
}
#endif

#ifdef NON_MATCHING
void ShutdownCreditsList(void) __asm__("FUN_00273668");
void ShutdownCreditsList(void) {
    ClearCreditsList();
}
#else
void ShutdownCreditsList(void) {
    ClearCreditsList();
}
#endif

#ifdef NON_MATCHING
void ResetCreditsList(s32 shouldReset, s32 flags) __asm__("FUN_00273688");
void ResetCreditsList(s32 shouldReset, s32 flags) {
    if (flags == 0xffff && shouldReset != 0) {
        gStuntJumps_00510450[0] = NULL;
        gStuntJumps_00510450[3] = NULL;
        gStuntJumps_00510450[1] = NULL;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273688);
#endif

#ifdef NON_MATCHING
void InitCreditsList(void) __asm__("FUN_002736b8");
void InitCreditsList(void) {
    ResetCreditsList(1, 0xffff);
}
#else
void InitCreditsList(void) {
    ResetCreditsList(1, 0xffff);
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_002736D8);

#ifdef NON_MATCHING
u64 IdentityU64(u64 value) __asm__("FUN_002736e0");
u64 IdentityU64(u64 value) {
    return value;
}
#else
u64 IdentityU64(u64 a0) {
    return a0;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_002736E8);

#ifdef NON_MATCHING
void PlaneFromPointNormal(f32* outPlane, f32* normal, f32* point) __asm__("FUN_002736f0");
void PlaneFromPointNormal(f32* outPlane, f32* normal, f32* point) {
    f32 unitNormal[4];
    f32 originPoint[4];
    originPoint[0] = point[0];
    originPoint[1] = point[1];
    originPoint[2] = point[2];
    originPoint[3] = point[3];
    unitNormal[0] = normal[0];
    unitNormal[1] = normal[1];
    unitNormal[2] = normal[2];
    unitNormal[3] = normal[3];
    StuntJumpsFn_0032e440(unitNormal);
    unitNormal[3] = 0.0f;
    originPoint[3] = 0.0f;
    outPlane[0] = unitNormal[0];
    outPlane[1] = unitNormal[1];
    outPlane[2] = unitNormal[2];
    outPlane[3] = 0.0f;
    f32 dist = StuntJumpsFn_0032e3d0(unitNormal, originPoint);
    outPlane[3] = -dist;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002736f0);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00273750);

#ifdef NON_MATCHING
struct IpuPtsEntry {
    u64 pts;    // 0x00
    u64 dts;    // 0x08
    u32 offset; // 0x10
    u32 flags;  // 0x14
};

struct IpuStreamBuffer {
    u32 buffer;       // 0x00
    u32 tagAddr;      // 0x04
    u32 numBlocks;    // 0x08
    s32 readBlock;    // 0x0c
    s32 queuedBlocks; // 0x10
    s32 writeOffset;  // 0x14
    u32 bufferSize;   // 0x18
    u32 pad1c[9];     // 0x1c
    u32 semaId;       // 0x40
    u32 isActive;     // 0x44
    u64 ptsBaseTime;  // 0x48
    u32 ptsTable;     // 0x50
    u32 numPts;       // 0x54
    u32 ptsReadIdx;   // 0x58
    u32 ptsWriteIdx;  // 0x5c
};

u32 GetIpuStreamBlockIndex(const IpuStreamBuffer* stream, u32 madr) __asm__("FUN_00273770");
u32 GetIpuStreamBlockIndex(const IpuStreamBuffer* stream, u32 madr) {
    u32 endTagAddr = (stream->numBlocks * 0x10 + stream->tagAddr + 0x10) & 0xfffffff;
    if (madr == endTagAddr) {
        return 0;
    }
    return (madr - stream->buffer) >> 0xb;
}
#else
u32 GetIpuStreamBlockIndex(s32* p, u32 madr) {
    if (madr == ((u32)(p[2] * 0x10 + p[1] + 0x10) & 0xfffffff)) {
        return 0;
    }
    return (madr - (u32)*p) >> 0xb;
}
#endif

#ifdef NON_MATCHING
void SetDmacIpuFromChcr(u32 val) __asm__("FUN_002737b8");
void SetDmacIpuFromChcr(u32 val) {
    StuntJumpsFn_0046d4a8();
    REG_DMAC_ENABLEW = REG_DMAC_ENABLER | 0x10000;
    REG_DMAC_3_IPU_FROM_CHCR = val;
    REG_DMAC_ENABLEW = REG_DMAC_ENABLER & 0xfffeffff;
    StuntJumpsFn_0046d4f8();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002737b8);
#endif

#ifdef NON_MATCHING
void SetDmacIpuToChcr(u32 val) __asm__("FUN_00273828");
void SetDmacIpuToChcr(u32 val) {
    StuntJumpsFn_0046d4a8();
    REG_DMAC_ENABLEW = REG_DMAC_ENABLER | 0x10000;
    REG_DMAC_4_IPU_TO_CHCR = val;
    REG_DMAC_ENABLEW = REG_DMAC_ENABLER & 0xfffeffff;
    StuntJumpsFn_0046d4f8();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273828);
#endif

#ifdef NON_MATCHING
void SetDmaTag(u64* tag, s32 addr, u64 id, u64 qwc) __asm__("FUN_00273898");
void SetDmaTag(u64* tag, s32 addr, u64 id, u64 qwc) {
    u64 addrField = static_cast<u64>(addr) << 32;
    u64 idField = (id & 0xffffffffULL) << 28;
    u64 qwcField = qwc & 0xffffffffULL;
    *tag = addrField | idField | qwcField;
}
#else
void SetDmaTag(u64* tag, s32 addr, u64 id, u64 qwc) {
    *tag = ((u64)addr << 32) | ((id << 32) >> 4) | ((qwc << 32) >> 32);
}
#endif

#ifdef NON_MATCHING
u32 InitIpuStreamBuffer(IpuStreamBuffer* stream, u32 buf, u32 tag, s32 numBlocks, u32 pts, u32 numPts) __asm__("FUN_002738c0");
u32 InitIpuStreamBuffer(IpuStreamBuffer* stream, u32 buf, u32 tag, s32 numBlocks, u32 pts, u32 numPts) {
    u32 semaParam[4];
    stream->buffer = buf;
    stream->ptsTable = pts;
    stream->numPts = numPts;
    semaParam[1] = 1;
    stream->tagAddr = (tag & 0xfffffff) | 0x20000000;
    stream->bufferSize = static_cast<u32>(numBlocks << 0xb);
    semaParam[2] = 1;
    stream->numBlocks = static_cast<u32>(numBlocks);
    stream->semaId = static_cast<u32>(CreateSema(semaParam));
    ResetIpuStreamBuffer(reinterpret_cast<u32*>(stream));
    stream->ptsBaseTime = 0;
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002738c0);
#endif

#ifdef NON_MATCHING
u32 ResetIpuStreamBuffer(IpuStreamBuffer* stream) __asm__("FUN_00273938");
u32 ResetIpuStreamBuffer(IpuStreamBuffer* stream) {
    stream->isActive = 1;
    stream->readBlock = 0;
    stream->queuedBlocks = 0;
    stream->writeOffset = 0;
    stream->ptsReadIdx = 0;
    stream->ptsWriteIdx = 0;
    s32 numPts = static_cast<s32>(stream->numPts);
    IpuPtsEntry* ptsEntries = reinterpret_cast<IpuPtsEntry*>(stream->ptsTable);
    for (s32 i = 0; i < numPts; i++) {
        ptsEntries[i].pts = 0xffffffffffffffffULL;
        ptsEntries[i].dts = 0xffffffffffffffffULL;
        ptsEntries[i].offset = 0;
        ptsEntries[i].flags = 0;
    }
    s32 numBlocks = static_cast<s32>(stream->numBlocks);
    u64* tags = reinterpret_cast<u64*>(stream->tagAddr);
    s32 i = 0;
    for (; i < numBlocks; i++) {
        u32 blockAddr = (i * 0x800 + stream->buffer) & 0xfffffff;
        SetDmaTag(tags + i * 2, static_cast<s32>(blockAddr), 3, 0x80);
    }
    SetDmaTag(tags + i * 2, static_cast<s32>(stream->tagAddr & 0xfffffff), 2, 0);
    REG_DMAC_4_IPU_TO_QWC = 0;
    REG_DMAC_4_IPU_TO_MADR = stream->buffer & 0xfffffff;
    REG_DMAC_4_IPU_TO_TADR = stream->tagAddr & 0xfffffff;
    SetDmacIpuToChcr(5);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273938);
#endif

#ifdef NON_MATCHING
void GetIpuStreamWriteBuffers(IpuStreamBuffer* stream, s32* outPtr0, s32* outSize0, s32* outPtr1, s32* outSize1) __asm__("FUN_00273a98");
void GetIpuStreamWriteBuffers(IpuStreamBuffer* stream, s32* outPtr0, s32* outSize0, s32* outPtr1, s32* outSize1) {
    WaitSema(static_cast<s32>(stream->semaId));
    s32 totalSize = static_cast<s32>(stream->bufferSize);
    s32 offset = ((stream->readBlock + stream->queuedBlocks) * 0x800 + stream->writeOffset) % totalSize;
    s32 available = (static_cast<s32>(stream->numBlocks) - (stream->queuedBlocks + 2)) * 0x800 - stream->writeOffset;
    s32 tailSpace = totalSize - offset;
    if (tailSpace < available) {
        *outPtr0 = static_cast<s32>(stream->buffer) + offset;
        *outSize0 = tailSpace;
        *outPtr1 = static_cast<s32>(stream->buffer);
        *outSize1 = available - tailSpace;
    } else {
        *outPtr0 = static_cast<s32>(stream->buffer) + offset;
        *outSize0 = available;
        *outPtr1 = 0;
        *outSize1 = 0;
    }
    SignalSema(static_cast<s32>(stream->semaId));
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273a98);
#endif

#ifdef NON_MATCHING
void AdvanceIpuStreamWrite(IpuStreamBuffer* stream, s32 size) __asm__("FUN_00273b90");
void AdvanceIpuStreamWrite(IpuStreamBuffer* stream, s32 size) {
    WaitSema(static_cast<s32>(stream->semaId));
    stream->writeOffset += size;
    stream->ptsBaseTime += static_cast<u64>(static_cast<s64>(size));
    SignalSema(static_cast<s32>(stream->semaId));
}
#else
void AdvanceIpuStreamWrite(s32 p, s32 size) {
    WaitSema(*(s32*)(p + 0x40));
    *(s32*)(p + 0x14) += size;
    *(s64*)(p + 0x48) = (s64)size + *(s64*)(p + 0x48);
    SignalSema(*(s32*)(p + 0x40));
}
#endif

#ifdef NON_MATCHING
struct IpuRingStream {
    u32 ringBase;     // 0x00
    u32 tagBase;      // 0x04
    s32 blockCount;   // 0x08
    s32 readBlock;    // 0x0c
    s32 queuedBlocks; // 0x10
    s32 pendingBytes; // 0x14
    u8 pad18[0x28];
    s32 semaId;       // 0x40
    s32 isActive;     // 0x44
};

u32 IpuStreamCommit(IpuRingStream* stream) __asm__("FUN_00273be8");
u32 IpuStreamCommit(IpuRingStream* stream) {
    bool chainedPrev = false;
    WaitSema(stream->semaId);
    if (stream->isActive == 0) {
        StuntJumpsFn_0040e130(reinterpret_cast<const char*>(0x4b0028));
        return 0;
    }

    SetDmacIpuToChcr(5);
    u32 chcr = REG_DMAC_4_IPU_TO_CHCR;
    u32 madr = REG_DMAC_4_IPU_TO_MADR;
    s32 curBlock = static_cast<s32>(GetIpuStreamBlockIndex(reinterpret_cast<s32*>(stream), madr));
    s32 blockCount = stream->blockCount;
    s32 consumed = ((curBlock + blockCount) - stream->readBlock) % blockCount;
    s32 queued = stream->queuedBlocks - consumed;
    s32 readBlock = (stream->readBlock + consumed) % blockCount;
    stream->queuedBlocks = queued;
    stream->readBlock = readBlock;

    s32 writeRaw = readBlock + queued;
    s32 writeBlock = writeRaw % blockCount;
    s32 pending = stream->pendingBytes;
    s32 newBlocks = pending / 0x800;
    stream->pendingBytes = pending - newBlocks * 0x800;

    if (newBlocks > 0) {
        s32 prevBlock = (writeRaw + blockCount - 1) % blockCount;
        chainedPrev = true;
        SetDmaTag(reinterpret_cast<u64*>(stream->tagBase + prevBlock * 0x10),
                     static_cast<s32>(stream->ringBase + prevBlock * 0x800), 3, 0x80);
    }

    for (s32 i = 0; i < newBlocks; i++) {
        u64 id = (i == newBlocks - 1) ? 0 : 3;
        SetDmaTag(reinterpret_cast<u64*>(stream->tagBase + writeBlock * 0x10),
                     static_cast<s32>(stream->ringBase + writeBlock * 0x800), id, 0x80);
        writeBlock = (writeBlock + 1) % stream->blockCount;
    }

    stream->queuedBlocks += newBlocks;
    if (stream->queuedBlocks != 0) {
        if (chainedPrev) {
            chcr = (chcr & 0x0fffffffu) | 0x30000000u;
        }
        SetDmacIpuToChcr(chcr | 0x100u);
    }

    SignalSema(stream->semaId);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273be8);
#endif

#ifdef NON_MATCHING
struct IpuStreamState {
    u8 pad00[0x1c];
    u32 toIpuMadr;    // 0x1c
    u32 toIpuTadr;    // 0x20
    u32 toIpuQwc;     // 0x24
    u32 toIpuChcr;    // 0x28
    u32 fromIpuMadr;  // 0x2c
    u32 fromIpuQwc;   // 0x30
    u32 fromIpuChcr;  // 0x34
    u32 ipuBp;        // 0x38
    u32 ipuCtrl;      // 0x3c
    s32 semaId;       // 0x40
    u32 isActive;     // 0x44
};

u32 IpuStreamPause(IpuStreamState* stream) __asm__("FUN_00273de8");
u32 IpuStreamPause(IpuStreamState* stream) {
    WaitSema(stream->semaId);
    stream->isActive = 0;
    SetDmacIpuToChcr(5);
    stream->toIpuMadr = REG_DMAC_4_IPU_TO_MADR;
    stream->toIpuTadr = REG_DMAC_4_IPU_TO_TADR;
    stream->toIpuQwc = REG_DMAC_4_IPU_TO_QWC;
    stream->toIpuChcr = REG_DMAC_4_IPU_TO_CHCR;
    while ((REG_IPU_CTRL & 0xf0) != 0) {
    }
    SetDmacIpuFromChcr(0);
    stream->fromIpuMadr = REG_DMAC_3_IPU_FROM_MADR;
    stream->fromIpuQwc = REG_DMAC_3_IPU_FROM_QWC;
    stream->fromIpuChcr = REG_DMAC_3_IPU_FROM_CHCR;
    stream->ipuBp = REG_IPU_BP;
    stream->ipuCtrl = REG_IPU_CTRL;
    SignalSema(stream->semaId);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273de8);
#endif

#ifdef NON_MATCHING
struct IpuResumeState {
    u32 ringBase;     // 0x00
    u32 tagBase;      // 0x04
    u32 blockCount;   // 0x08
    u32 readBlock;    // 0x0c
    u32 queuedBlocks; // 0x10
    u8 pad14[0x08];
    u32 toIpuMadr;    // 0x1c
    u32 toIpuTadr;    // 0x20
    u32 toIpuQwc;     // 0x24
    u32 toIpuChcr;    // 0x28
    u32 fromIpuMadr;  // 0x2c
    u32 fromIpuQwc;   // 0x30
    u32 fromIpuChcr;  // 0x34
    u32 ipuBp;        // 0x38
    u32 ipuCtrl;      // 0x3c
    s32 semaId;       // 0x40
    u32 isActive;     // 0x44
};

u32 IpuStreamResume(IpuResumeState* stream) __asm__("FUN_00273ef8");
u32 IpuStreamResume(IpuResumeState* stream) {
    u32 bp = stream->ipuBp;
    s32 rewindQwc = static_cast<s32>(((bp >> 16) & 3) + ((bp >> 8) & 0xf));
    u32 madr = stream->toIpuMadr - static_cast<u32>(rewindQwc * 0x10);
    u32 qwc = stream->toIpuQwc + static_cast<u32>(rewindQwc);
    u32 chcr = stream->toIpuChcr | 0x100u;
    u32 tadr = stream->toIpuTadr;

    WaitSema(stream->semaId);
    u32 ringBase = stream->ringBase;
    if (madr < ringBase) {
        u32 blockCount = stream->blockCount;
        qwc = (ringBase - madr) >> 4;
        tadr = stream->tagBase & 0x0fffffffu;
        madr += blockCount * 0x800;

        u32 tagId = 0;
        if (stream->toIpuMadr != ringBase &&
            stream->toIpuMadr != ringBase + blockCount * 0x800) {
            tagId = 3;
        }
        chcr = (stream->toIpuChcr & 0x0fffffffu) | (tagId << 28) | 0x100u;

        s32 relBlock = static_cast<s32>(blockCount - stream->readBlock) % static_cast<s32>(blockCount);
        if (relBlock < 0 || relBlock >= static_cast<s32>(stream->queuedBlocks)) {
            stream->readBlock = blockCount - 1;
            stream->queuedBlocks += 1;
        }
    } else {
        s32 curBlock = static_cast<s32>(GetIpuStreamBlockIndex(reinterpret_cast<s32*>(stream), stream->toIpuMadr));
        s32 rewoundBlock = static_cast<s32>(GetIpuStreamBlockIndex(reinterpret_cast<s32*>(stream), madr));
        if (curBlock != rewoundBlock) {
            u32 blockCount = stream->blockCount;
            u32 ringSize = blockCount << 11;
            u32 queued = stream->queuedBlocks;
            qwc = ((ringBase + curBlock * 0x800) - madr) >> 4;
            tadr = (static_cast<u32>(curBlock * 0x10) + stream->tagBase) & 0x0fffffffu;

            u32 tagId = 3;
            u32 curAddr = ringBase + static_cast<u32>(static_cast<s32>(stream->toIpuMadr - ringBase) % static_cast<s32>(ringSize));
            u32 endAddr = ringBase + static_cast<u32>(static_cast<s32>(stream->readBlock + queued) % static_cast<s32>(blockCount)) * 0x800;
            if (curAddr == endAddr) {
                tagId = 0;
            }
            chcr = (stream->toIpuChcr & 0x0fffffffu) | (tagId << 28) | 0x100u;

            s32 relBlock = static_cast<s32>((static_cast<u32>(rewoundBlock) + blockCount) - stream->readBlock) % static_cast<s32>(blockCount);
            if (relBlock < 0 || relBlock >= static_cast<s32>(queued)) {
                stream->readBlock = static_cast<u32>(rewoundBlock);
                stream->queuedBlocks = queued + 1;
            }
        }
    }

    if (stream->fromIpuMadr != 0 && stream->fromIpuQwc != 0) {
        REG_DMAC_3_IPU_FROM_MADR = stream->fromIpuMadr;
        REG_DMAC_3_IPU_FROM_QWC = stream->fromIpuQwc;
        SetDmacIpuFromChcr(stream->fromIpuChcr | 0x100u);
    }

    if (stream->queuedBlocks != 0) {
        while (static_cast<s32>(REG_IPU_CTRL) < 0) {
        }
        REG_IPU_CMD = bp & 0x7fu;
        while (static_cast<s32>(REG_IPU_CTRL) < 0) {
        }
    }

    REG_DMAC_4_IPU_TO_MADR = madr;
    REG_DMAC_4_IPU_TO_TADR = tadr;
    REG_DMAC_4_IPU_TO_QWC = qwc;
    if (stream->queuedBlocks != 0) {
        SetDmacIpuToChcr(chcr);
    }
    REG_IPU_CTRL = stream->ipuCtrl;
    stream->isActive = 1;
    SignalSema(stream->semaId);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00273ef8);
#endif

#ifdef NON_MATCHING
u32 IpuStreamClose(IpuStreamBuffer* stream) __asm__("FUN_00274228");
u32 IpuStreamClose(IpuStreamBuffer* stream) {
    SetDmacIpuToChcr(5);
    REG_DMAC_4_IPU_TO_QWC = 0;
    REG_DMAC_4_IPU_TO_MADR = 0;
    REG_DMAC_4_IPU_TO_TADR = 0;
    DeleteSema(stream->semaId);
    return 1;
}
#else
u32 IpuStreamClose(s32 p) {
    SetDmacIpuToChcr(5);
    REG_DMAC_4_IPU_TO_QWC = 0;
    REG_DMAC_4_IPU_TO_MADR = 0;
    REG_DMAC_4_IPU_TO_TADR = 0;
    DeleteSema(*(s32*)(p + 0x40));
    return 1;
}
#endif

#ifdef NON_MATCHING
s32 IpuStreamGetPos(IpuStreamBuffer* stream) __asm__("FUN_00274280");
s32 IpuStreamGetPos(IpuStreamBuffer* stream) {
    WaitSema(stream->semaId);
    s32 pos = stream->queuedBlocks * 0x800 + stream->writeOffset;
    SignalSema(stream->semaId);
    return pos;
}
#else
s32 IpuStreamGetPos(s32 p) {
    WaitSema(*(s32*)(p + 0x40));
    s32 res = *(s32*)(p + 0x10) * 0x800 + *(s32*)(p + 0x14);
    SignalSema(*(s32*)(p + 0x40));
    return res;
}
#endif

#ifdef NON_MATCHING
void IpuStreamAlignBlock(IpuStreamBuffer* stream) __asm__("FUN_002742d0");
void IpuStreamAlignBlock(IpuStreamBuffer* stream) {
    WaitSema(stream->semaId);
    s32 cur = stream->writeOffset;
    stream->writeOffset = ((cur + 0x7ff) / 0x800) << 0xb;
    SignalSema(stream->semaId);
}
#else
void IpuStreamAlignBlock(s32 p) {
    WaitSema(*(s32*)(p + 0x40));
    s32 cur = *(s32*)(p + 0x14);
    *(s32*)(p + 0x14) = ((cur + 0x7ff) / 0x800) << 0xb;
    SignalSema(*(s32*)(p + 0x40));
}
#endif

#ifdef NON_MATCHING
struct AudioStreamPtsEntry {
    s64 pts0;     // 0x00
    s64 pts1;     // 0x08
    s32 offset;   // 0x10
    s32 size;     // 0x14
};

struct AudioStreamPtsQueue {
    u8 pad00[0x08];
    s32 blockCount;             // 0x08
    u8 pad0c[0x44];
    AudioStreamPtsEntry* entries; // 0x50
    s32 capacity;               // 0x54
    s32 count;                  // 0x58
    s32 writeIdx;               // 0x5c
};

u64 AudioStreamConsumePts(AudioStreamPtsQueue* queue, AudioStreamPtsEntry* incoming) __asm__("FUN_00274328");
u64 AudioStreamConsumePts(AudioStreamPtsQueue* queue, AudioStreamPtsEntry* incoming) {
    bool keepGoing = true;
    s32 readIdx = ((queue->writeIdx - queue->count) + queue->capacity) % queue->capacity;
    s32 ringSize = queue->blockCount * 0x800;

    if (queue->count > 0) {
        AudioStreamPtsEntry* entry = &queue->entries[readIdx];
        if (entry->size != 0) {
            while (incoming->size != 0) {
                s32 entryOffset = entry->offset;
                if (((entryOffset + ringSize) - incoming->offset) % ringSize < incoming->size) {
                    s32 entrySize = entry->size;
                    s32 overlap = (incoming->offset + incoming->size) - entryOffset;
                    if (entrySize < overlap) {
                        overlap = entrySize;
                    }
                    entry->size = entrySize - overlap;
                    entry->offset = (entryOffset + overlap) % ringSize;
                    if (entry->size == 0) {
                        if (entry->pts0 >= 0) {
                            entry->size = 0;
                            entry->pts0 = -1;
                            entry->pts1 = -1;
                            entry->offset = 0;
                        }
                        s32 newCount = queue->count - 1;
                        if (newCount < 0) {
                            newCount = 0;
                        }
                        queue->count = newCount;
                    }
                } else {
                    keepGoing = false;
                }

                readIdx = (readIdx + 1) % queue->capacity;
                if (!keepGoing) {
                    return 0;
                }
                entry = &queue->entries[readIdx];
                if (entry->size == 0) {
                    return 0;
                }
            }
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274328);
#endif

#ifdef NON_MATCHING
struct AudioStreamPts {
    s64 pts0;    // 0x00
    s64 pts1;    // 0x08
    s32 field10; // 0x10
    u32 field14; // 0x14
};

struct AudioStreamQueue {
    u8 pad00[0x40];
    s32 semaId;              // 0x40
    u8 pad44[0x0c];
    AudioStreamPts* entries; // 0x50
    s32 capacity;            // 0x54
    s32 count;               // 0x58
    s32 writeIdx;            // 0x5c
};

u32 EnqueueAudioStreamPts(AudioStreamQueue* queue, AudioStreamPts* pts) __asm__("FUN_00274488");
u32 EnqueueAudioStreamPts(AudioStreamQueue* queue, AudioStreamPts* pts) {
    u32 result = 0;
    WaitSema(queue->semaId);
    if (queue->count < queue->capacity) {
        AudioStreamConsumePts(reinterpret_cast<s32>(queue), reinterpret_cast<s32>(pts));
        if (pts->pts0 < 0 && pts->pts1 < 0) {
            result = 1;
        } else {
            AudioStreamPts& dst = queue->entries[queue->writeIdx];
            dst.pts0 = pts->pts0;
            dst.pts1 = pts->pts1;
            dst.field10 = pts->field10;
            dst.field14 = pts->field14;
            queue->count += 1;
            queue->writeIdx = (queue->writeIdx + 1) % queue->capacity;
            result = 1;
        }
    }
    SignalSema(queue->semaId);
    return result;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274488);
#endif

#ifdef NON_MATCHING
struct AudioStreamPollState {
    u32 ringBase;                 // 0x00
    u8 pad04[0x04];
    s32 blockCount;               // 0x08
    u8 pad0c[0x2c];
    u32 ipuBp;                    // 0x38
    u8 pad3c[0x04];
    s32 semaId;                   // 0x40
    u8 pad44[0x0c];
    AudioStreamPtsEntry* entries; // 0x50
    s32 capacity;                 // 0x54
    s32 count;                    // 0x58
    s32 writeIdx;                 // 0x5c
};

u32 AudioStreamPollPts(AudioStreamPollState* stream, u64* outPts) __asm__("FUN_00274598");
u32 AudioStreamPollPts(AudioStreamPollState* stream, u64* outPts) {
    bool found = false;
    s32 madr = static_cast<s32>(REG_DMAC_4_IPU_TO_MADR);
    u32 regBp = REG_IPU_BP;
    u32 savedBp = stream->ipuBp;
    s32 ringSize = stream->blockCount * 0x800;

    WaitSema(stream->semaId);
    outPts[1] = 0xffffffffffffffffULL;
    outPts[0] = 0xffffffffffffffffULL;

    s32 ringBase = static_cast<s32>(stream->ringBase);
    s32 count = stream->count;
    s32 writeIdx = stream->writeIdx;
    s32 rewindQwc = static_cast<s32>(((regBp >> 16) & 3) + ((regBp >> 8) & 0xf));
    s32 bitOffset = static_cast<s32>(savedBp & 0x7f) >> 3;
    s32 curOffset = ((madr - rewindQwc * 0x10 + bitOffset + ringSize) - ringBase) % ringSize;

    for (s32 i = 0; i < count && !found; i++) {
        s32 idx = ((writeIdx - count) + stream->capacity + i) % stream->capacity;
        AudioStreamPtsEntry* entry = &stream->entries[idx];
        s32 dist = ((curOffset + ringSize) - entry->offset) % ringSize;
        if (dist < entry->size) {
            found = true;
            outPts[0] = static_cast<u64>(entry->pts0);
            outPts[1] = static_cast<u64>(entry->pts1);
            entry->pts0 = -1;
            entry->pts1 = -1;
            s32 dec = (stream->count > 1) ? 1 : stream->count;
            stream->count -= dec;
        }
    }

    SignalSema(stream->semaId);
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274598);
#endif

#ifdef NON_MATCHING
struct PreviewEntity {
    f32 right[4];    // 0x00
    f32 forward[4];  // 0x10
    f32 up[4];       // 0x20
    f32 pos[4];      // 0x30
    u8 pad40[0x08];
    u64 statusFlags; // 0x48
    u8 pad50[0x155];
    u8 field1a5;     // 0x1a5
    u8 pad1a6[0x05];
    u8 field1ab;     // 0x1ab
    u8 pad1ac[0x05];
    u8 field1b1;     // 0x1b1
    u8 pad1b2[0x05];
    u8 field1b7;     // 0x1b7
    u8 pad1b8[0x50];
    f32 field208;    // 0x208
    u8 pad20c[0x08];
    u8 field214;     // 0x214
    u8 field215;     // 0x215
    u8 field216;     // 0x216
    u8 field217;     // 0x217
    u8 pad218[0x48];
    u64 extraFlags;  // 0x260
};

void* SpawnPlayerPreviewObject(f32 x, f32 y, f32 z, f32 angle, s16 model) __asm__("FUN_00274740");
void* SpawnPlayerPreviewObject(f32 x, f32 y, f32 z, f32 angle, s16 model) {
    u8 colPoint[16];
    PreviewEntity* entity = static_cast<PreviewEntity*>(CVehicle_NewFromPool(0x820));
    entity = static_cast<PreviewEntity*>(CAutomobile_Construct(entity, model, 2, 1));
    f32 groundZ = CWorld_FindGroundZFor3DCoord(x, y, z + 2.0f, colPoint);
    f32 minZ = StuntJumpsFn_003c4b08(entity);
    f32 cosAngle = GameCos(angle);
    f32 sinAngle = GameSin(angle);

    entity->right[0] = cosAngle;
    entity->right[1] = sinAngle;
    entity->right[2] = 0.0f;
    entity->forward[0] = -sinAngle;
    entity->forward[1] = cosAngle;
    entity->forward[2] = 0.0f;
    entity->up[0] = 0.0f;
    entity->up[1] = 0.0f;
    entity->up[2] = 1.0f;
    entity->pos[0] = x;
    entity->pos[1] = y;
    entity->pos[2] = groundZ + minZ;
    entity->statusFlags = (entity->statusFlags & 0xfffffffffffffe0fULL) | 0xc0;
    entity->extraFlags |= 0x80000000000ULL;

    CCarCtrl_JoinCarWithRoadSystem(entity);
    entity->field1a5 = 0;
    entity->field217 = 9;
    entity->field208 = 9.0f;
    entity->field215 = 0;
    entity->field216 = 0;
    entity->field214 = 0;
    entity->field1b7 = 0;
    entity->field1b1 = 0;
    entity->field1ab = 0;
    entity->extraFlags |= 0x100000000000ULL;
    CWorld_Add(entity);

    PreviewEntity* playerVeh = static_cast<PreviewEntity*>(FindPlayerVehicle());
    if (playerVeh != NULL) {
        playerVeh->statusFlags = (playerVeh->statusFlags & 0xfffffffffffffe0fULL) | 0xd0;
    }

    u32 playerIdx = PlayerInFocus;
    void** previewSlot = reinterpret_cast<void**>(gPlayers + playerIdx * 400 + 4);
    *previewSlot = entity;
    if (*previewSlot != NULL) {
        CEntity_RegisterReference(*previewSlot, previewSlot);
    }

    s32 type = GetVehicleAppearance(*previewSlot);
    if (type == 5 || type == 3) {
        StuntJumpsFn_0037dda0(TheCamera, entity, 0x12, 1, 1);
        StuntJumpsFn_0037c8e8(TheCamera, 0);
    } else {
        StuntJumpsFn_0037dda0(TheCamera, entity, 3, 1, 1);
    }
    return entity;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274740);
#endif

#ifdef NON_MATCHING
struct PlayerActionPed {
    u8 pad00[0x48];
    u64 stateFlags;      // 0x48
    u8 pad50[0x210];
    union {
        u64 statusFlags; // 0x260
        struct {
            u32 statusFlagsLo;
            s8 actionState; // 0x264
        };
    };
};

struct PlayerActionInfo {
    u8 pad00[0x04];
    PlayerActionPed* ped; // 0x04
    u8 pad08[0xe0];
    u32 actionActive;     // 0xe8
    u32 actionParam;      // 0xec
    u32 actionPending;    // 0xf0
    u32 actionTime;       // 0xf4
    u8 padF8[0x98];       // total size 0x190 (400)
};

void SetPlayerActionState(u32 actionParam) __asm__("FUN_002749b8");
void SetPlayerActionState(u32 actionParam) {
    PlayerActionInfo* players = reinterpret_cast<PlayerActionInfo*>(gPlayers);
    PlayerActionPed* ped = players[static_cast<u32>(PlayerInFocus)].ped;
    if (ped->actionState == 2) {
        if (((ped->stateFlags >> 4) & 0x1f) != 5) {
            ped->stateFlags = (ped->stateFlags & 0xfffffffffffffe0fULL) | 0x40;
        }
        players[static_cast<u32>(PlayerInFocus)].ped->actionState = 1;
        CCarCtrl_NumMissionCars -= 1;
        CCarCtrl_NumRandomCars += 1;
    }
    players[static_cast<u32>(PlayerInFocus)].ped->statusFlags &= 0xfffff7ffffffffffULL;
    u32 playerIdx = PlayerInFocus;
    players[playerIdx].actionTime = m_snTimeInMilliseconds;
    players[playerIdx].actionActive = 1;
    players[playerIdx].actionParam = actionParam;
    players[playerIdx].actionPending = 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002749b8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00274AE0);

#ifdef NON_MATCHING
struct MemoryCardPortEntry {
    u8 pad00[0x18];
};

struct MemoryCardPort {
    u8 pad00[0x08];
    u32 field08;                    // 0x08
    u32 field0c;                    // 0x0c
    u32 field10;                    // 0x10
    char name[0x28];                // 0x14
    u8 pad3c[0x3c4];
    MemoryCardPortEntry entries[8]; // 0x400
};

struct MemoryCardManager {
    u32 field00;             // 0x00
    u8 pad04[0x08];
    u8 field0c;              // 0x0c
    u8 pad0d[0x87];
    u32 field94;             // 0x94
    u8 pad98[0x28];
    MemoryCardPort ports[2]; // 0xc0 (stride 0x4c0)
};

MemoryCardPort* InitMemoryCardPort(MemoryCardPort* port) __asm__("FUN_00274af0");
MemoryCardPort* InitMemoryCardPort(MemoryCardPort* port) {
    MemoryCardPortEntry* entry = port->entries;
    for (s32 i = 7; i >= 0; i--) {
        StuntJumpsFn_003ad460(entry);
        entry++;
    }
    port->field08 = 0;
    port->field0c = 0;
    port->field10 = 0;
    strncpy(port->name, gStuntJumps_00487630, 0x27);
    return port;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274af0);
#endif

#ifdef NON_MATCHING
MemoryCardManager* InitMemoryCardManager(MemoryCardManager* manager) __asm__("FUN_00274b70");
MemoryCardManager* InitMemoryCardManager(MemoryCardManager* manager) {
    MemoryCardPort* port = manager->ports;
    for (s32 i = 1; i >= 0; i--) {
        InitMemoryCardPort(port);
        port++;
    }
    manager->field00 = 0;
    reinterpret_cast<u32*>(manager)[0x160] = 1;
    manager->field94 = 0;
    *reinterpret_cast<u32*>(&manager->ports[0]) = 0;
    manager->field0c = 0;
    gStuntJumps_00489F1C = 0x6d6;
    gStuntJumps_00489F18 = 0;
    b_FoundRecentSavedGameWantToLoad = 0;
    return manager;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274b70);
#endif

#ifdef NON_MATCHING
struct MemCardDirEntry {
    u8 pad00[0x20];
    char name[0x20]; // 0x20
};

struct MemCardPort {
    s32 portIndex;                 // 0x00 (mgr + port * 0x4c0 + 0xc0)
    s32 unk04;                     // 0x04 (mgr + port * 0x4c0 + 0xc4)
    s32 cardType;                  // 0x08 (mgr + port * 0x4c0 + 0xc8)
    s32 freeSpace;                 // 0x0c (mgr + port * 0x4c0 + 0xcc)
    s32 formatted;                 // 0x10 (mgr + port * 0x4c0 + 0xd0)
    u8 pad14[0x2c];
    MemCardDirEntry dirTable[0xf]; // 0x40 (mgr + port * 0x4c0 + 0x100)
    u8 pad400[0xc0];
};

struct MemCardManager {
    u8 pad00[0x54];
    s32 lastResult;        // 0x54
    u8 pad58[0x3c];
    s32 activePort;        // 0x94
    u8 pad98[0x28];
    MemCardPort ports[2];  // 0xc0
};

u32 MemCard_FileExists(MemCardManager* mgr, s32 port, const char* fileName) __asm__("FUN_00274c08");
u32 MemCard_FileExists(MemCardManager* mgr, s32 port, const char* fileName) {
    if (MemCard_GetDir(reinterpret_cast<s32>(mgr), port) == 0x1b) {
        MemCardDirEntry* entry = mgr->ports[port].dirTable;
        for (s32 i = 0; i < 0xf; i++) {
            if (StrCmp(fileName, entry->name) == 0) {
                return 1;
            }
            entry++;
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274c08);
#endif

#ifdef NON_MATCHING
u32 MemCard_CompareFileTimes(MemCardManager* mgr, void* firstTime, void* secondTime) __asm__("FUN_00274c98");
u32 MemCard_CompareFileTimes(MemCardManager* mgr, void* firstTime, void* secondTime) {
    (void)mgr;
    if (StuntJumpsFn_003ad668(firstTime, secondTime) != 0) {
        return 1;
    }
    if (StuntJumpsFn_003ad720(firstTime, secondTime) != 0) {
        return 2;
    }
    return 0;
}
#else
u32 MemCard_CompareFileTimes(void* mgr, void* a, void* b) {
    if (StuntJumpsFn_003ad668(a, b) != 0) {
        return 1;
    }
    if (StuntJumpsFn_003ad720(a, b) != 0) {
        return 2;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 MemCard_GetInfo(MemCardManager* mgr, s32 port) __asm__("FUN_00274cf0");
u32 MemCard_GetInfo(MemCardManager* mgr, s32 port) {
    s32 cardType = 0;
    s32 formatted = 0;
    s32 syncCmd = 1;
    s32 syncResult = 0;

    StuntJumpsFn_0044ffa0(mgr->ports[port].portIndex, 0, &cardType, 0, &formatted);
    StuntJumpsFn_0044fe80(0, &syncCmd, &syncResult);

    if (cardType == 2) {
        if (syncResult == -1 || syncResult == 0) {
            mgr->lastResult = (formatted == 0) ? 1 : 0x1b;
            return static_cast<u32>(mgr->lastResult);
        }
        if (syncResult == -2) {
            mgr->lastResult = 1;
            return 1;
        }
        if (syncResult == -5) {
            mgr->lastResult = 2;
            return 2;
        }
    }

    StuntJumpsFn_004719a8(gStuntJumps_004B0128, port);
    mgr->lastResult = 0;
    return 0;
}
#else
u32 MemCard_GetInfo(s32 mgr, s32 port) {
    s32 buf[4];
    buf[2] = 1;
    buf[0] = 0;
    buf[1] = 0;
    StuntJumpsFn_0044ffa0(*(s32*)(port * 0x4c0 + mgr + 0xc0), 0, &buf[0], 0, &buf[1]);
    StuntJumpsFn_0044fe80(0, &buf[2], &buf[3]);
    if (buf[0] == 2) {
        if ((u32)(buf[3] + 1) < 2) {
            if (buf[1] == 0) {
                *(s32*)(mgr + 0x54) = 1;
            } else {
                *(s32*)(mgr + 0x54) = 0x1b;
            }
            return *(u32*)(mgr + 0x54);
        }
        if (buf[3] == -2) {
            *(s32*)(mgr + 0x54) = 1;
            return 1;
        }
        if (buf[3] == -5) {
            *(s32*)(mgr + 0x54) = 2;
            return 2;
        }
    }
    StuntJumpsFn_004719a8(gStuntJumps_004B0128, port);
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 MemCard_CheckCard(MemCardManager* mgr, s32 port) __asm__("FUN_00274de8");
u32 MemCard_CheckCard(MemCardManager* mgr, s32 port) {
    s32 cardType = 0;
    s32 syncCmd = 1;
    s32 syncResult = 0;

    StuntJumpsFn_0044ffa0(mgr->ports[port].portIndex, 0, &cardType, 0, 0);
    StuntJumpsFn_0044fe80(0, &syncCmd, &syncResult);

    if (cardType == 2) {
        if (syncResult == -1 || syncResult == 0) {
            mgr->lastResult = 0x1b;
            return 0x1b;
        }
        if (syncResult == -2) {
            mgr->lastResult = 1;
            return 1;
        }
        if (syncResult == -5) {
            mgr->lastResult = 2;
            return 2;
        }
    }

    mgr->lastResult = 0;
    return 0;
}
#else
u32 MemCard_CheckCard(s32 mgr, s32 port) {
    s32 buf[4];
    buf[1] = 1;
    buf[0] = 0;
    StuntJumpsFn_0044ffa0(*(s32*)(port * 0x4c0 + mgr + 0xc0), 0, buf, 0, 0);
    StuntJumpsFn_0044fe80(0, &buf[1], &buf[2]);
    if (buf[0] == 2) {
        if ((u32)(buf[2] + 1) < 2) {
            *(s32*)(mgr + 0x54) = 0x1b;
            return 0x1b;
        }
        if (buf[2] == -2) {
            *(s32*)(mgr + 0x54) = 1;
            return 1;
        }
        if (buf[2] == -5) {
            *(s32*)(mgr + 0x54) = 2;
            return 2;
        }
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 MemCard_GetInfo(MemCardManager* mgr, s32 port, s32 resetUnk04, s32 unused, s32 saveFree, s32 saveFormatted) __asm__("FUN_00274eb0");
u32 MemCard_GetInfo(MemCardManager* mgr, s32 port, s32 resetUnk04, s32 unused, s32 saveFree, s32 saveFormatted) {
    (void)unused;
    s32 cmd = 1;
    s32 type = 0;
    s32 freeClusters = 0;
    s32 isFormatted = 0;
    s32 syncResult = 0;
    MemCardPort* cardPort = &mgr->ports[port];

    cardPort->cardType = 0;
    cardPort->freeSpace = 0;
    cardPort->formatted = 0;

    StuntJumpsFn_0044ffa0(cardPort->portIndex, 0, &type, &freeClusters, &isFormatted);
    StuntJumpsFn_0044fe80(0, &cmd, &syncResult);

    if (type == 2) {
        if (static_cast<u32>(syncResult + 1) < 2) {
            if (resetUnk04 != 0) {
                cardPort->unk04 = 0;
            }
            cardPort->cardType = type;
            if (saveFree != 0) {
                cardPort->freeSpace = freeClusters;
            }
            if (saveFormatted != 0) {
                cardPort->formatted = isFormatted;
            }
            mgr->lastResult = 0x1b;
            return 0x1b;
        }
        if (syncResult == -2) {
            mgr->lastResult = 1;
            return 1;
        }
    }
    mgr->lastResult = 0;
    return 0;
}
#else
u32 StuntJumpsFn_00274eb0(s32 mgr, s32 port, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 b[4];
    s32 r[4];
    s32 base = port * 0x4c0 + mgr;
    b[3] = 1;
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    *(s32*)(base + 200) = 0;
    *(s32*)(base + 0xcc) = 0;
    *(s32*)(base + 0xd0) = 0;
    StuntJumpsFn_0044ffa0(*(s32*)(base + 0xc0), 0, &b[0], &b[1], &b[2]);
    StuntJumpsFn_0044fe80(0, &b[3], r);
    if (b[0] == 2) {
        if ((u32)(r[0] + 1) < 2) {
            if (a2 != 0) *(s32*)(base + 0xc4) = 0;
            *(s32*)(base + 200) = b[0];
            if (a4 != 0) *(s32*)(base + 0xcc) = b[1];
            if (a5 != 0) *(s32*)(base + 0xd0) = b[2];
            *(s32*)(mgr + 0x54) = 0x1b;
            return 0x1b;
        }
        if (r[0] == -2) {
            *(s32*)(mgr + 0x54) = 1;
            return 1;
        }
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 MemCard_Format(MemCardManager* mgr, s32 port) __asm__("FUN_00274fd0");
s32 MemCard_Format(MemCardManager* mgr, s32 port) {
    s32 cmd = 0x10;
    s32 syncResult = 0;
    s32 status = MemCard_CheckCard(reinterpret_cast<s32>(mgr), port);
    if (status == 0x1b) {
        StuntJumpsFn_00450440(mgr->ports[port].portIndex, 0);
        StuntJumpsFn_0044fe80(0, &cmd, &syncResult);
        if (syncResult < 0) {
            status = 0xd;
            mgr->lastResult = 0xd;
        } else {
            status = 0x1b;
            mgr->lastResult = 0x1b;
        }
    }
    return status;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00274fd0);
#endif

#ifdef NON_MATCHING
u32 MemCard_GetDir(MemCardManager* mgr, s32 port) __asm__("FUN_00275068");
u32 MemCard_GetDir(MemCardManager* mgr, s32 port) {
    s32 cmd = 0xd;
    s32 syncResult = 0;
    ClearMcDirEntries(reinterpret_cast<s32>(mgr), port);
    StuntJumpsFn_00450120(mgr->ports[port].portIndex, 0, gStuntJumps_004B0148, 0, 0xf, mgr->ports[port].dirTable);
    StuntJumpsFn_0044fe80(0, &cmd, &syncResult);
    u32 status = 0x1b;
    if (syncResult < 0) {
        if (syncResult == -2) {
            status = 1;
        } else if (syncResult == -4) {
            status = 0xe;
        } else {
            mgr->lastResult = 0;
            return 0;
        }
    }
    mgr->lastResult = status;
    return status;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275068);
#endif

#ifdef NON_MATCHING
u32 MemCard_Mkdir(MemCardManager* mgr, s32 port, const char* dirName) __asm__("FUN_00275128");
u32 MemCard_Mkdir(MemCardManager* mgr, s32 port, const char* dirName) {
    s32 cmd = 0xb;
    s32 syncResult = 0;
    StuntJumpsFn_0044fa48(mgr->ports[port].portIndex, 0, dirName);
    StuntJumpsFn_0044fe80(0, &cmd, &syncResult);
    if (syncResult == 0) {
        mgr->lastResult = 0x1b;
        return 0x1b;
    }
    if (syncResult == -2) {
        mgr->lastResult = 1;
        return 1;
    }
    if (syncResult == -3) {
        mgr->lastResult = 0xf;
        return 0xf;
    }
    if (syncResult == -4) {
        mgr->lastResult = 0x10;
        return 0x10;
    }
    mgr->lastResult = 0;
    return 0;
}
#else
u32 MemCard_Mkdir(s32 mgr, s32 port, const void* dir) {
    s32 buf[4];
    buf[0] = 0xb;
    StuntJumpsFn_0044fa48(*(s32*)(port * 0x4c0 + mgr + 0xc0), 0, dir);
    StuntJumpsFn_0044fe80(0, &buf[0], &buf[1]);
    if (buf[1] == 0) {
        *(s32*)(mgr + 0x54) = 0x1b;
        return 0x1b;
    }
    if (buf[1] == -2) {
        *(s32*)(mgr + 0x54) = 1;
        return 1;
    }
    if (buf[1] == -3) {
        *(s32*)(mgr + 0x54) = 0xf;
        return 0xf;
    }
    if (buf[1] == -4) {
        *(s32*)(mgr + 0x54) = 0x10;
        return 0x10;
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 MemCard_Chdir(MemCardManager* mgr, s32 port, const char* dirName) __asm__("FUN_002751d8");
u32 MemCard_Chdir(MemCardManager* mgr, s32 port, const char* dirName) {
    s32 cmd = 0xc;
    s32 syncResult = 0;
    StuntJumpsFn_00450300(mgr->ports[port].portIndex, 0, dirName, 0);
    StuntJumpsFn_0044fe80(0, &cmd, &syncResult);
    if (syncResult == 0) {
        mgr->lastResult = 0x1b;
        return 0x1b;
    }
    if (syncResult == -2) {
        mgr->lastResult = 1;
        return 1;
    }
    if (syncResult == -4) {
        mgr->lastResult = 3;
        return 3;
    }
    mgr->lastResult = 0;
    return 0;
}
#else
u32 MemCard_Chdir(s32 mgr, s32 port, const void* dir) {
    s32 buf[4];
    buf[0] = 0xc;
    StuntJumpsFn_00450300(*(s32*)(port * 0x4c0 + mgr + 0xc0), 0, dir, 0);
    StuntJumpsFn_0044fe80(0, &buf[0], &buf[1]);
    if (buf[1] == 0) {
        *(s32*)(mgr + 0x54) = 0x1b;
        return 0x1b;
    }
    if (buf[1] == -2) {
        *(s32*)(mgr + 0x54) = 1;
        return 1;
    }
    if (buf[1] == -4) {
        *(s32*)(mgr + 0x54) = 3;
        return 3;
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
struct McIconSys {
    u8 magic[4];        // 0x00
    u16 flags;          // 0x04
    u16 titleBreakOffset; // 0x06
    u32 pad08;          // 0x08
    u32 bgTransparency; // 0x0c
    u32 bgColor[16];    // 0x10..0x4f
    u32 lightDir[12];   // 0x50..0x7f
    u32 lightColor[12]; // 0x80..0xaf
    u32 ambientColor[4];// 0xb0..0xbf
    u8 title[68];       // 0xc0..0x103
    u8 iconName0[64];   // 0x104..0x143
    u8 iconName1[64];   // 0x144..0x183
    u8 iconName2[64];   // 0x184..0x1c3
    u8 reserved[512];   // 0x1c4..0x3c3
};

struct MemCardPortSlot {
    u8 pad00[0xc0];
    s32 port;           // 0xc0
    u8 padc4[0x3fc];
};

u32 WriteMemCardIconSys(void* mgr, s32 port, const void* iconName0, const void* iconName1, const void* iconName2, u32* fd) __asm__("FUN_00275278");
u32 WriteMemCardIconSys(void* mgr, s32 port, const void* iconName0, const void* iconName1, const void* iconName2, u32* fd) {
    (void)port;
    u8 magic[5];
    char title[8];
    McIconSys iconSys;
    u32 colors[16];
    u32* lightData = reinterpret_cast<u32*>(&gStuntJumps_004B0160);
    u32* ambientData = reinterpret_cast<u32*>(&gStuntJumps_00487670);

    magic[0] = gStuntJumps_004B0150;
    magic[1] = reinterpret_cast<u8*>(&gStuntJumps_004B0150)[1];
    magic[2] = reinterpret_cast<u8*>(&gStuntJumps_004B0150)[2];
    magic[3] = reinterpret_cast<u8*>(&gStuntJumps_004B0150)[3];
    magic[4] = gStuntJumps_004B0154;
    strncpy(title, gStuntJumps_004B0158, 8);

    ZeroMemory(colors, 0, sizeof(colors));
    colors[0] = 0x80;
    colors[5] = 0x80;
    colors[10] = 0x80;
    colors[12] = 0x80;
    colors[13] = 0x80;
    colors[14] = 0x80;

    ZeroMemory(&iconSys, 0, sizeof(iconSys));
    iconSys.titleBreakOffset = 0x18;
    iconSys.bgTransparency = 0x60;
    for (s32 i = 0; i < 16; ++i) {
        iconSys.bgColor[i] = colors[i];
    }
    for (s32 i = 0; i < 12; ++i) {
        iconSys.lightDir[i] = lightData[i];
    }
    for (s32 i = 0; i < 12; ++i) {
        iconSys.lightColor[i] = reinterpret_cast<u32*>(&gStuntJumps_004B0190)[i];
    }
    for (s32 i = 0; i < 4; ++i) {
        iconSys.ambientColor[i] = ambientData[i];
    }

    AsciiToSjisString(title, reinterpret_cast<u16*>(iconSys.title));
    strncpy(iconSys.iconName0, iconName0, 0x3f);
    strncpy(iconSys.iconName1, iconName1, 0x3f);
    strncpy(iconSys.iconName2, iconName2, 0x3f);
    strncpy(iconSys.magic, magic, 4);

    MemCardManager* manager = static_cast<MemCardManager*>(mgr);
    u32 handle = *fd;
    if (manager->lastResult == 0x1b) {
        WriteMemCardFile(reinterpret_cast<s32>(mgr), handle, &iconSys, sizeof(iconSys));
        handle = *fd;
        if (manager->lastResult == 0x1b) {
            CloseMemCardFile(reinterpret_cast<s32>(mgr), handle);
            return manager->lastResult == 0x1b;
        }
    }
    CloseMemCardFile(reinterpret_cast<s32>(mgr), handle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275278);
#endif

#ifdef NON_MATCHING
u32 OpenMemCardIconSys(void* mgr, s32 port, u32* fd) __asm__("FUN_002754a8");
u32 OpenMemCardIconSys(void* mgr, s32 port, u32* fd) {
    MemCardManager* manager = static_cast<MemCardManager*>(mgr);
    MemCardPortSlot* slots = static_cast<MemCardPortSlot*>(mgr);

    *fd = static_cast<u32>(OpenMemCardFile(reinterpret_cast<s32>(mgr), slots[port].port, gStuntJumps_004B01C0, 0x203));
    return manager->lastResult == 0x1b;
}
#else
u32 OpenMemCardIconSys(void* mgr, s32 port, u32* fd) {
    *fd = (u32)OpenMemCardFile((s32)mgr, *(s32*)(port * 0x4c0 + (s32)mgr + 0xc0), gStuntJumps_004B01C0, 0x203);
    return *(s32*)((s32)mgr + 0x54) == 0x1b;
}
#endif

#ifdef NON_MATCHING
u32 CreateMemCardIcons(void* mgr, s32 port) __asm__("FUN_00275508");
u32 CreateMemCardIcons(void* mgr, s32 port) {
    MemCardPortSlot* slots = static_cast<MemCardPortSlot*>(mgr);

    return WriteMemCardIcons(mgr, slots[port].port) == 1;
}
#else
u32 CreateMemCardIcons(s32 mgr, s32 port) {
    return WriteMemCardIcons((void*)mgr, *(s32*)(port * 0x4c0 + mgr + 0xc0)) == 1;
}
#endif

#ifdef NON_MATCHING
u32 VerifyMemCardIconSys(void* mgr, s32 port) __asm__("FUN_00275538");
u32 VerifyMemCardIconSys(void* mgr, s32 port) {
    u8 buf[0x3d0];
    u8 expectedMagic[5];
    MemCardManager* manager = static_cast<MemCardManager*>(mgr);
    MemCardPortSlot* slots = reinterpret_cast<MemCardPortSlot*>(mgr);

    expectedMagic[0] = gStuntJumps_004B0150;
    expectedMagic[1] = reinterpret_cast<u8*>(&gStuntJumps_004B0150)[1];
    expectedMagic[2] = reinterpret_cast<u8*>(&gStuntJumps_004B0150)[2];
    expectedMagic[3] = reinterpret_cast<u8*>(&gStuntJumps_004B0150)[3];
    expectedMagic[4] = gStuntJumps_004B0154;

    s32 fd = OpenMemCardFile(reinterpret_cast<s32>(mgr), slots[port].port, gStuntJumps_004B01C0, 1);
    u32 ok = 0;
    if (manager->lastResult == 0x1b) {
        ReadMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd), buf, 0x3c4);
        if (manager->lastResult == 0x1b && StuntJumpsFn_0045d980(buf, expectedMagic, 4) == 0) {
            CloseMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd));
            return manager->lastResult == 0x1b;
        }
    }
    CloseMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd));
    return ok;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275538);
#endif

#ifdef NON_MATCHING
u32 WriteMemCardIcons(void* mgr, s32 port, const void* iconName0, const void* iconName1, const void* iconName2) __asm__("FUN_00275628");
u32 WriteMemCardIcons(void* mgr, s32 port, const void* iconName0, const void* iconName1, const void* iconName2) {
    const s32 kIconSize = 0xc346;
    u8 path0[80];
    u8 path1[80];
    u8 path2[80];
    u8 name0[32];
    u8 name1[32];
    u8 name2[32];
    u8 targetName[32];

    void* iconBuf = OperatorNewArray(kIconSize);
    strncpy(name0, iconName0, 0x1f);
    strncpy(name1, iconName1, 0x1f);
    strncpy(name2, iconName2, 0x1f);

    s32 prefixLen = StrLen(gStuntJumps_004875F0);
    strncpy(path0, gStuntJumps_004875F0, 0x4f);
    strncpy(path1, gStuntJumps_004875F0, 0x4f);
    strncpy(path2, gStuntJumps_004875F0, 0x4f);
    s32 remain = 0x4f - prefixLen;
    strncpy(path0 + prefixLen, iconName0, remain);
    strncpy(path1 + prefixLen, iconName1, remain);
    strncpy(path2 + prefixLen, iconName2, remain);

    u32 srcFile = StuntJumpsFn_00179188(reinterpret_cast<const char*>(path0), gStuntJumps_004B01D0);
    CFileMgr_Read(srcFile, iconBuf, kIconSize);
    StuntJumpsFn_00179208(srcFile);

    MemCardManager* manager = static_cast<MemCardManager*>(mgr);
    MemCardPortSlot* slots = reinterpret_cast<MemCardPortSlot*>(mgr);
    for (s32 i = 1; i <= 3; ++i) {
        if (i == 1) {
            strncpy(targetName, name0, 0x1f);
        } else if (i == 2) {
            strncpy(targetName, name1, 0x1f);
        } else if (i == 3) {
            strncpy(targetName, name2, 0x1f);
        }
        s32 fd = OpenMemCardFile(reinterpret_cast<s32>(mgr), slots[port].port, targetName, 0x203);
        if (manager->lastResult != 0x1b) {
            if (iconBuf != 0) {
                OperatorDeleteArray(iconBuf);
            }
            return 0xffffffff;
        }
        WriteMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd), iconBuf, kIconSize);
        if (manager->lastResult != 0x1b) {
            if (iconBuf != 0) {
                OperatorDeleteArray(iconBuf);
            }
            return 0xffffffff;
        }
        CloseMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd));
        if (manager->lastResult != 0x1b) {
            if (iconBuf != 0) {
                OperatorDeleteArray(iconBuf);
            }
            return 0xffffffff;
        }
    }
    if (iconBuf != 0) {
        OperatorDeleteArray(iconBuf);
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275628);
#endif

#ifdef NON_MATCHING
u32 CloseMemCardFile(void* mgr, u32 fd) __asm__("FUN_00275890");
u32 CloseMemCardFile(void* mgr, u32 fd) {
    MemCardManager* manager = static_cast<MemCardManager*>(mgr);
    s32 cmdStatus[4];

    cmdStatus[0] = 3;
    StuntJumpsFn_0044fa80(static_cast<s32>(fd));
    StuntJumpsFn_0044fe80(0, &cmdStatus[0], &cmdStatus[1]);
    if (cmdStatus[1] == 0) {
        manager->lastResult = 0x1b;
        return 0x1b;
    }
    if (cmdStatus[1] == -2) {
        manager->lastResult = 1;
        return 1;
    }
    if (cmdStatus[1] == -4) {
        manager->lastResult = 4;
        return 4;
    }
    manager->lastResult = 0;
    return 0;
}
#else
u32 CloseMemCardFile(s32 mgr, u32 fd) {
    s32 buf[4];
    buf[0] = 3;
    StuntJumpsFn_0044fa80((s32)fd);
    StuntJumpsFn_0044fe80(0, &buf[0], &buf[1]);
    if (buf[1] == 0) {
        *(s32*)(mgr + 0x54) = 0x1b;
        return 0x1b;
    }
    if (buf[1] == -2) {
        *(s32*)(mgr + 0x54) = 1;
        return 1;
    }
    if (buf[1] == -4) {
        *(s32*)(mgr + 0x54) = 4;
        return 4;
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 OpenMemCardFile(void* mgr, s32 port, const void* path, s32 mode) __asm__("FUN_00275918");
s32 OpenMemCardFile(void* mgr, s32 port, const void* path, s32 mode) {
    s32 cmdStatus[4];
    MemCardManager* manager = static_cast<MemCardManager*>(mgr);
    MemCardPortSlot* slots = static_cast<MemCardPortSlot*>(mgr);

    cmdStatus[0] = 2;
    StuntJumpsFn_0044f920(slots[port].port, 0, path, mode);
    StuntJumpsFn_0044fe80(0, &cmdStatus[0], &cmdStatus[1]);

    u32 result = 0x1b;
    if (cmdStatus[1] < 0) {
        if (cmdStatus[1] == -2) {
            result = 1;
            cmdStatus[1] = 1;
        } else if (cmdStatus[1] == -3) {
            result = 0x11;
            cmdStatus[1] = 0x11;
        } else if (cmdStatus[1] == -4) {
            result = 0x12;
            cmdStatus[1] = 0x12;
        } else if (cmdStatus[1] == -5) {
            result = 0x13;
            cmdStatus[1] = 0x13;
        } else if (cmdStatus[1] == -7) {
            result = 0x14;
            cmdStatus[1] = 0x14;
        } else {
            return 0;
        }
    }
    manager->lastResult = result;
    return cmdStatus[1];
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275918);
#endif

#ifdef NON_MATCHING
s32 ReadMemCardFile(void* mgr, u32 fd, void* buf, s32 size) __asm__("FUN_002759e8");
s32 ReadMemCardFile(void* mgr, u32 fd, void* buf, s32 size) {
    s32 cmdStatus[4];
    MemCardManager* manager = static_cast<MemCardManager*>(mgr);

    cmdStatus[0] = 5;
    StuntJumpsFn_0044fbf0(static_cast<s32>(fd), reinterpret_cast<s32>(buf), size);
    StuntJumpsFn_0044fe80(0, &cmdStatus[0], &cmdStatus[1]);

    u32 result;
    if (cmdStatus[1] < 0 || size < cmdStatus[1]) {
        if (cmdStatus[1] == -2) {
            result = 1;
            cmdStatus[1] = 1;
        } else if (cmdStatus[1] == -4) {
            result = 0x15;
            cmdStatus[1] = 0x15;
        } else if (cmdStatus[1] == -5) {
            result = 0x16;
            cmdStatus[1] = 0x16;
        } else {
            manager->lastResult = 0;
            return 0;
        }
    } else {
        result = 0x1b;
    }
    manager->lastResult = result;
    return cmdStatus[1];
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002759e8);
#endif

#ifdef NON_MATCHING
u32 MemCard_DeleteFile(MemCardManager* manager, s32 port, const void* name) __asm__("FUN_00275aa8");
u32 MemCard_DeleteFile(MemCardManager* manager, s32 port, const void* name) {
    s32 cmdStatus[4];
    cmdStatus[0] = 0xf;
    StuntJumpsFn_00450510(manager->ports[port].portIndex, 0, name);
    StuntJumpsFn_0044fe80(0, &cmdStatus[0], &cmdStatus[1]);
    if (cmdStatus[1] == 0) {
        manager->lastResult = 0x1b;
        return 0x1b;
    }
    if (cmdStatus[1] == -2) {
        manager->lastResult = 1;
        return 1;
    }
    if (cmdStatus[1] == -4) {
        manager->lastResult = 5;
        return 5;
    }
    if (cmdStatus[1] == -5) {
        manager->lastResult = 6;
        return 6;
    }
    if (cmdStatus[1] == -6) {
        manager->lastResult = 7;
        return 7;
    }
    manager->lastResult = 0;
    return 0;
}
#else
u32 MemCard_DeleteFile(s32 mgr, s32 port, const void* name) {
    s32 buf[4];
    buf[0] = 0xf;
    StuntJumpsFn_00450510(*(s32*)(port * 0x4c0 + mgr + 0xc0), 0, name);
    StuntJumpsFn_0044fe80(0, &buf[0], &buf[1]);
    if (buf[1] == 0) {
        *(s32*)(mgr + 0x54) = 0x1b;
        return 0x1b;
    }
    if (buf[1] == -2) {
        *(s32*)(mgr + 0x54) = 1;
        return 1;
    }
    if (buf[1] == -4) {
        *(s32*)(mgr + 0x54) = 5;
        return 5;
    }
    if (buf[1] == -5) {
        *(s32*)(mgr + 0x54) = 6;
        return 6;
    }
    if (buf[1] == -6) {
        *(s32*)(mgr + 0x54) = 7;
        return 7;
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 WriteMemCardFile(void* mgr, u32 fd, const void* buf, s32 size) __asm__("FUN_00275b70");
u32 WriteMemCardFile(void* mgr, u32 fd, const void* buf, s32 size) {
    s32 cmdStatus[4];
    MemCardManager* manager = static_cast<MemCardManager*>(mgr);

    cmdStatus[0] = 6;
    cmdStatus[1] = 0;
    cmdStatus[2] = 0;
    StuntJumpsFn_0044fd08(static_cast<s32>(fd), reinterpret_cast<s32>(buf), size);
    StuntJumpsFn_0044fe80(0, &cmdStatus[0], &cmdStatus[1]);

    u32 result;
    if (cmdStatus[1] == -2) {
        result = 1;
    } else if (cmdStatus[1] == -3) {
        result = 8;
    } else if (cmdStatus[1] == -4) {
        result = 9;
    } else if (cmdStatus[1] == -5) {
        result = 10;
    } else if (cmdStatus[1] == -8) {
        result = 0xc;
    } else if (cmdStatus[1] < -9) {
        manager->lastResult = 0;
        return 0;
    } else {
        cmdStatus[0] = 10;
        StuntJumpsFn_00450630(static_cast<s32>(fd));
        StuntJumpsFn_0044fe80(0, &cmdStatus[0], &cmdStatus[2]);
        if (cmdStatus[2] == -2) {
            result = 1;
        } else if (cmdStatus[2] == -4) {
            result = 0xb;
        } else if (cmdStatus[2] < -9) {
            manager->lastResult = 0;
            return 0;
        } else {
            result = 0x1b;
        }
    }
    manager->lastResult = result;
    return result;
}
#else
__asm__(".balign 8\nnop\nnop\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275b70);
#endif

#ifdef NON_MATCHING
u32 MemCard_CheckSpaceForSave(MemCardManager* manager, s32 slot) __asm__("FUN_00275cb8");
u32 MemCard_CheckSpaceForSave(MemCardManager* manager, s32 slot) {
    s32 freeCount[4];
    manager->activePort = 0;
    StuntJumpsFn_00274eb0(reinterpret_cast<s32>(manager), 0, 0, 0, 1, 0);
    if (manager->lastResult != 0x1b) {
        return 1;
    }
    freeCount[0] = 0;
    MemCard_CountSaveDirs(reinterpret_cast<s32>(manager), manager->activePort, freeCount);
    s32 needsNewDir = freeCount[0] < 1;
    if (MemCardIsSlotEmpty(manager, slot) != 0) {
        s32 hasFreeSlot = 0;
        u32 freeClusters = static_cast<u32>(manager->ports[manager->activePort].freeSpace);
        if (freeClusters < static_cast<u32>(needsNewDir + 0x60)) {
            return 0;
        }
        for (s32 i = 0; i < 8; i++) {
            if (MemCardIsSlotEmpty(manager, i) == 0) {
                hasFreeSlot = 1;
                break;
            }
        }
        if (hasFreeSlot) {
            return 1;
        }
        s32 hasIcon = MemoryCard_HasRootDir(manager, manager->activePort);
        if (manager->ports[manager->activePort].freeSpace < 0x146 - hasIcon) {
            return 0;
        }
    }
    return 1;
}
#else
u32 MemCard_CheckSpaceForSave(void* mgr, s32 slot) {
    s32 freeCnt[4];
    s32 m = (s32)mgr;
    *(s32*)(m + 0x94) = 0;
    StuntJumpsFn_00274eb0(m, 0, 0, 0, 1, 0);
    if (*(s32*)(m + 0x54) != 0x1b) {
        return 1;
    }
    freeCnt[0] = 0;
    MemCard_CountSaveDirs(m, *(s32*)(m + 0x94), freeCnt);
    s32 bVar1 = freeCnt[0] < 1;
    if (MemCardIsSlotEmpty(mgr, slot) != 0) {
        s32 hasFree = 0;
        if (*(u32*)(*(s32*)(m + 0x94) * 0x4c0 + m + 0xcc) < (u32)(bVar1 + 0x60)) {
            return 0;
        }
        for (s32 i = 0; i < 8; i++) {
            if (MemCardIsSlotEmpty(mgr, i) == 0) {
                hasFree = 1;
                break;
            }
        }
        if (hasFree) {
            return 1;
        }
        s32 hasIcon = MemoryCard_HasRootDir(mgr, *(s32*)(m + 0x94));
        if (*(s32*)(*(s32*)(m + 0x94) * 0x4c0 + m + 0xcc) < 0x146 - hasIcon) {
            return 0;
        }
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
struct McDirEntry {
    u8 pad00;
    u8 createSec;
    u8 createMin;
    u8 createHour;
    u8 createDay;
    u8 createMonth;
    u16 createYear;
    u8 pad08;
    u8 modSec;
    u8 modMin;
    u8 modHour;
    u8 modDay;
    u8 modMonth;
    u16 modYear;
    u32 size;
    u16 attr;
    u16 pad16;
    u8 pad18[0x08];
    char name[0x20];
};

struct McPortInfo {
    s32 port;
    s32 pad04[2];
    u32 freeClusters;
    u8 pad10[0x30];
    McDirEntry entries[15];
    u8 pad400[0xc0];
};

struct McManager {
    u8 pad00[0x54];
    s32 status;
    u8 pad58[0x3c];
    s32 activePort;
    u8 pad98[0x28];
    McPortInfo ports[2];
};

struct McFileTimestamp {
    u8 pad00;
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
    u8 pad08[0x38];
};

struct McRtcClock {
    u8 pad00;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad04;
    u8 day;
    u8 month;
    u8 year;
    u8 pad08[0x08];
};

static inline u8 BcdToBin(u8 value) {
    return static_cast<u8>((value >> 4) * 10 + (value & 0xf));
}

u32 SaveGameToSlot(McManager* mgr, s32 slot) __asm__("FUN_00275dd8");
u32 SaveGameToSlot(McManager* mgr, s32 slot) {
    s32 freeCount[4];
    mgr->activePort = 0;
    StuntJumpsFn_00274eb0(reinterpret_cast<s32>(mgr), 0, 0, 0, 1, 0);
    u32 result = 0;
    if (mgr->status == 0x1b) {
        freeCount[0] = 0;
        MemCard_CountSaveDirs(reinterpret_cast<s32>(mgr), mgr->activePort, freeCount);
        s32 needsExtraCluster = freeCount[0] < 1;
        u32 isSlotEmpty = MemCardIsSlotEmpty(mgr, slot);
        if (isSlotEmpty != 0) {
            u32 freeClusters = mgr->ports[mgr->activePort].freeClusters;
            if (freeClusters < static_cast<u32>(needsExtraCluster + 0x60) ||
                freeClusters < static_cast<u32>(needsExtraCluster)) {
                mgr->status = 0x18;
                return 0;
            }
        }
        if (MemCardIsSlotEmpty(mgr, slot) != 1) {
            MemCardSetSaveSlotInfo(reinterpret_cast<s32>(mgr), slot);
        }
        StuntJumpsFn_003adf68();
        s32 fd = OpenMemCardFile(reinterpret_cast<s32>(mgr), mgr->activePort, gStuntJumps_0070F058, 0x203);
        if (mgr->status == 0x1b) {
            StuntJumpsFn_003ad850(static_cast<u32>(fd));
            CloseMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd));
            if (mgr->status == 0x1b) {
                UpdateFileTimestamp(mgr, 0, gStuntJumps_0070F058);
                strncpy(gStuntJumps_0070F078, gStuntJumps_0070F058, 0x1d);
                result = 1;
            } else {
                strncpy(gStuntJumps_0070F078, gStuntJumps_0070F058, 0x1d);
                UpdateFileTimestamp(mgr, 0, gStuntJumps_0070F058);
                result = 0;
            }
        } else {
            strncpy(gStuntJumps_0070F078, gStuntJumps_0070F058, 0x1d);
            result = 0;
        }
    }
    return result;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275dd8);
#endif

#ifdef NON_MATCHING
u32 UpdateFileTimestamp(void* mgr, s32 port, const void* path) __asm__("FUN_00275fa0");
u32 UpdateFileTimestamp(void* mgr, s32 port, const void* path) {
    (void)mgr;
    McFileTimestamp fileInfo;
    McRtcClock clock;
    s32 syncState[4];
    syncState[0] = 0xe;
    syncState[1] = 0;
    StuntJumpsFn_0044f1f8(&clock);
    StuntJumpsFn_00452208(&clock);
    fileInfo.minute = BcdToBin(clock.minute);
    fileInfo.second = BcdToBin(clock.second);
    fileInfo.hour = BcdToBin(clock.hour);
    fileInfo.day = BcdToBin(clock.day);
    fileInfo.month = BcdToBin(clock.month);
    fileInfo.year = static_cast<u16>(BcdToBin(clock.year) + 2000);
    StuntJumpsFn_004506f0(port, 0, path, &fileInfo, 1);
    StuntJumpsFn_0044fe80(0, &syncState[0], &syncState[1]);
    return syncState[1] == 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00275fa0);
#endif

#ifdef NON_MATCHING
u32 ListMcDirectory(McManager* mgr, s32 port, const void* filter) __asm__("FUN_002760d8");
u32 ListMcDirectory(McManager* mgr, s32 port, const void* filter) {
    s32 syncState[4];
    syncState[0] = 0xd;
    McPortInfo& portInfo = mgr->ports[port];
    StuntJumpsFn_00450120(portInfo.port, 0, filter, 0, 0xf, portInfo.entries);
    StuntJumpsFn_0044fe80(0, &syncState[0], &syncState[1]);
    u32 ret = 0x1a;
    s32 status = 0x1b;
    if (syncState[1] != 0) {
        ret = 0x1b;
        if (syncState[1] < 1) {
            if (syncState[1] == -2) {
                status = 1;
                ret = 1;
            } else if (syncState[1] == -4) {
                status = 0xe;
                ret = 0xe;
            } else {
                mgr->status = 0;
                return 0;
            }
        }
    }
    mgr->status = status;
    return ret;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002760d8);
#endif

#ifdef NON_MATCHING
struct McScratchBuffer {
    u8 pad00[0x1c];
    u8* top;
};

u32 WriteSaveFilePadding(McManager* mgr, s32 port, const void* name) __asm__("FUN_00276190");
u32 WriteSaveFilePadding(McManager* mgr, s32 port, const void* name) {
    s32 fd = OpenMemCardFile(reinterpret_cast<s32>(mgr), mgr->ports[port].port, name, 0x203);
    u32 ok = 0;
    if (mgr->status == 0x1b) {
        McScratchBuffer* scratch = reinterpret_cast<McScratchBuffer*>(GsBuffer);
        scratch->top -= 0xc360;
        u32 avail = GsBuffer_GetFreeSpace(GsBuffer);
        u8* buf = 0;
        if (avail > 0xc35f) {
            buf = scratch->top;
        }
        buf[0xc359] = 5;
        WriteMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd), buf, 0xc35a);
        WriteMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd), buf, 0xfc9e);
        WriteMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd), buf, 0xfc9e);
        if (mgr->status == 0x1b) {
            CloseMemCardFile(reinterpret_cast<s32>(mgr), static_cast<u32>(fd));
            ok = mgr->status == 0x1b;
        }
    }
    return ok;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00276190);
#endif

#ifdef NON_MATCHING
u64 McFindLatestSave(McManager* mgr, s32 port, void* outName) __asm__("FUN_002762a8");
u64 McFindLatestSave(McManager* mgr, s32 port, void* outName) {
    u8 curTime[24];
    u8 bestTime[24];
    u64 found = 0;

    StuntJumpsFn_003ad460(curTime);
    StuntJumpsFn_003ad460(bestTime);

    if (MemCardCheckSaveSlots(reinterpret_cast<s32>(mgr), port) != 0x1b) {
        return 0;
    }

    u8* slotTimes = reinterpret_cast<u8*>(mgr) + port * 0x4c0 + 0x4c0;
    u16* nameEntry = gStuntJumps_0070F0B8;
    for (s32 i = 0; i < 8; i++) {
        u8* src = slotTimes + i * 24;
        for (s32 j = 0; j < 24; j++) {
            curTime[j] = src[j];
        }
        if (StuntJumpsFn_003ad4f8(curTime) != 0) {
            found = 1;
            if (MemCard_CompareFileTimes(mgr, curTime, bestTime) == 1) {
                for (s32 j = 0; j < 24; j++) {
                    bestTime[j] = curTime[j];
                }
                u32 namePtr = StuntJumpsFn_003fa868(nameEntry);
                strncpy(outName, reinterpret_cast<const void*>(namePtr), 0x1c);
            } else if (MemCard_CompareFileTimes(mgr, curTime, bestTime) == 0) {
                for (s32 j = 0; j < 24; j++) {
                    bestTime[j] = curTime[j];
                }
                u32 namePtr = StuntJumpsFn_003fa868(nameEntry);
                strncpy(outName, reinterpret_cast<const void*>(namePtr), 0x1c);
            }
        }
        nameEntry += 0x1e;
    }

    if (StuntJumpsFn_003ad4a0(bestTime) != 0) {
        found = 0;
    }
    return found;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002762a8);
#endif

#ifdef NON_MATCHING
void ClearMcDirEntries(McManager* mgr, s32 port) __asm__("FUN_00276488");
void ClearMcDirEntries(McManager* mgr, s32 port) {
    McDirEntry* entries = mgr->ports[port].entries;
    for (s32 i = 0; i < 15; i++) {
        McDirEntry& entry = entries[i];
        entry.size = 0;
        entry.attr = 0;
        entry.createSec = 0;
        entry.createMin = 0;
        entry.createHour = 0;
        entry.createDay = 0;
        entry.createMonth = 0;
        entry.createYear = 0;
        entry.modSec = 0;
        entry.modMin = 0;
        entry.modHour = 0;
        entry.modDay = 0;
        entry.modMonth = 0;
        entry.modYear = 0;
        ZeroMemory(entry.name, 0, sizeof(entry.name));
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00276488);
#endif

#ifdef NON_MATCHING
u32 MemCard_CountSaveDirs(MemCardManager* manager, s32 port, s32* outCount) __asm__("FUN_00276528");
u32 MemCard_CountSaveDirs(MemCardManager* manager, s32 port, s32* outCount) {
    s32 cmdStatus[4];
    *outCount = 0;
    cmdStatus[0] = 0x12;
    StuntJumpsFn_004508c8(port, 0, gStuntJumps_00487630);
    StuntJumpsFn_0044fe80(0, cmdStatus, outCount);
    if (*outCount >= 0) {
        manager->lastResult = 0x1b;
        return 1;
    }
    if (*outCount == -2) {
        manager->lastResult = 1;
        return 0;
    }
    manager->lastResult = 0;
    return 0;
}
#else
u32 MemCard_CountSaveDirs(s32 mgr, s32 port, s32* out) {
    s32 buf[4];
    *out = 0;
    buf[0] = 0x12;
    StuntJumpsFn_004508c8(port, 0, gStuntJumps_00487630);
    StuntJumpsFn_0044fe80(0, buf, out);
    if (*out >= 0) {
        *(s32*)(mgr + 0x54) = 0x1b;
        return 1;
    }
    if (*out == -2) {
        *(s32*)(mgr + 0x54) = 1;
        return 0;
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 MemoryCard_ChangeToRoot(McManager* cardMgr, s32 port, s32* outResult) __asm__("FUN_002765b8");
u32 MemoryCard_ChangeToRoot(McManager* cardMgr, s32 port, s32* outResult) {
    const s32 kMcOk = 0x1b;
    const s32 kMcNoFormat = 1;
    const s32 kMcCmdChdir = 0x12;

    s32 cmd[4];
    *outResult = 0;
    cmd[0] = kMcCmdChdir;
    StuntJumpsFn_004508c8(port, 0, gStuntJumps_004B01D8);
    StuntJumpsFn_0044fe80(0, cmd, outResult);
    if (*outResult >= 0) {
        cardMgr->status = kMcOk;
        return 1;
    }
    if (*outResult == -2) {
        cardMgr->status = kMcNoFormat;
        return 0;
    }
    cardMgr->status = 0;
    return 0;
}
#else
u32 MemoryCard_ChangeToRoot(s32 mgr, s32 port, s32* out) {
    s32 buf[4];
    *out = 0;
    buf[0] = 0x12;
    StuntJumpsFn_004508c8(port, 0, gStuntJumps_004B01D8);
    StuntJumpsFn_0044fe80(0, buf, out);
    if (*out >= 0) {
        *(s32*)(mgr + 0x54) = 0x1b;
        return 1;
    }
    if (*out == -2) {
        *(s32*)(mgr + 0x54) = 1;
        return 0;
    }
    *(s32*)(mgr + 0x54) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
u32 MemoryCard_HasRootDir(McManager* cardMgr, s32 port) __asm__("FUN_00276648");
u32 MemoryCard_HasRootDir(McManager* cardMgr, s32 port) {
    s32 result[4];
    result[0] = 0;
    MemoryCard_ChangeToRoot(cardMgr, port, result);
    return result[0] > 0;
}
#else
u32 MemoryCard_HasRootDir(void* mgr, s32 port) {
    s32 cnt[4];
    cnt[0] = 0;
    MemoryCard_ChangeToRoot((s32)mgr, port, cnt);
    return cnt[0] > 0;
}
#endif

#ifdef NON_MATCHING
struct McSaveDirEntry {
    u16 attr;        // 0x00 (slot + 0x114 + i * 0x40)
    u8 pad02[0x0a];
    char name[0x34]; // 0x0c (slot + 0x120 + i * 0x40)
};

struct McSavePortSlot {
    u8 pad00[0xcc];
    s32 freeClusters; // 0xcc
    u8 padD0[0x04];
    char dirName[1];  // 0xd4
    char saveName[0x3f]; // 0xd5
    McSaveDirEntry entries[14]; // 0x114
    u8 pad494[0x2c];
};

u32 MemoryCard_DeleteSaveDir(void* mgr, s32 port) __asm__("FUN_00276670");
u32 MemoryCard_DeleteSaveDir(void* mgr, s32 port) {
    const s32 kMcOk = 0x1b;
    McManager* cardMgr = static_cast<McManager*>(mgr);
    McSavePortSlot* slots = static_cast<McSavePortSlot*>(mgr);

    MemCard_Chdir(reinterpret_cast<s32>(mgr), cardMgr->activePort, slots[cardMgr->activePort].dirName);
    if (cardMgr->status != kMcOk) {
        return 0;
    }

    MemCard_GetDir(reinterpret_cast<s32>(mgr), port);
    MemCard_DeleteFile(reinterpret_cast<s32>(mgr), port, gStuntJumps_004B01C0);

    McSavePortSlot* slot = &slots[port];
    McSaveDirEntry* entry = &slot->entries[14];
    for (s32 i = 14; i > 1; i--) {
        if ((entry->attr & 3) != 0 && entry->name[0] != '\0' &&
            StrCmp(slot->saveName, entry->name) != 0 &&
            StrCmp(gStuntJumps_004B01C0, entry->name) != 0) {
            MemCard_DeleteFile(reinterpret_cast<s32>(mgr), port, entry->name);
        }
        entry--;
    }

    MemCard_DeleteFile(reinterpret_cast<s32>(mgr), port, slot->saveName);
    MemCard_Chdir(reinterpret_cast<s32>(mgr), cardMgr->activePort, gStuntJumps_004B01D8);
    MemCard_DeleteFile(reinterpret_cast<s32>(mgr), port, slots[cardMgr->activePort].dirName);
    return cardMgr->status == kMcOk;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00276670);
#endif

#ifdef NON_MATCHING
s32 MemoryCard_GetSaveState(void) __asm__("FUN_002767f0");
s32 MemoryCard_GetSaveState(void) {
    return gStuntJumps_00489F20;
}
#else
s32 MemoryCard_GetSaveState(void) {
    return gStuntJumps_00489F20;
}
#endif

#ifdef NON_MATCHING
u32 MemoryCard_CreateSaveDir(void* mgr, s32 slot, u32 saveSlot, s32* outFd) __asm__("FUN_00276800");
u32 MemoryCard_CreateSaveDir(void* mgr, s32 slot, u32 saveSlot, s32* outFd) {
    (void)saveSlot;
    const s32 kMcOk = 0x1b;
    const s32 kMcNoSpace = 0x0f;
    const s32 kMcFormatted = 0x1a;
    const s32 kMinFreeClusters = 0x146;

    u8 rootPath[4];
    s32 mgrAddr = reinterpret_cast<s32>(mgr);
    s32 globalMgrAddr = reinterpret_cast<s32>(TheMemoryCard);
    McManager* cardMgr = static_cast<McManager*>(mgr);
    McSavePortSlot* slots = static_cast<McSavePortSlot*>(mgr);

    StuntJumpsFn_00274eb0(globalMgrAddr, slot, 0, 0, 1, 1);
    if (cardMgr->status != kMcOk) {
        return 0;
    }

    s32 hasIcon = MemoryCard_HasRootDir(mgr, cardMgr->activePort);
    if (slots[cardMgr->activePort].freeClusters < kMinFreeClusters - hasIcon) {
        cardMgr->status = kMcNoSpace;
        return 0;
    }

    rootPath[0] = gStuntJumps_004B01D8[0];
    rootPath[1] = gStuntJumps_004B01D8[1];
    MemCard_Chdir(globalMgrAddr, 0, rootPath);
    if (cardMgr->status != kMcOk) {
        return 0;
    }

    s32 dirResult = ListMcDirectory(mgrAddr, 0, NULL);
    if (cardMgr->status != kMcOk) {
        return 0;
    }

    if (dirResult != kMcFormatted || MemCard_Mkdir(mgrAddr, 0, slots[0].dirName) == kMcOk) {
        MemCard_Chdir(mgrAddr, 0, slots[0].dirName);
        if (cardMgr->status != kMcOk) {
            return 0;
        }
        MemCard_GetDir(mgrAddr, 0);
        if (cardMgr->status != kMcOk) {
            return 0;
        }

        s32 hasFile0 = MemCard_FileExists(globalMgrAddr, 0, gStuntJumps_004B01C0);
        if (cardMgr->status != kMcOk) {
            return 0;
        }
        s32 hasFile1 = MemCard_FileExists(globalMgrAddr, 0, gStuntJumps_004875C0);
        if (cardMgr->status != kMcOk) {
            return 0;
        }
        s32 hasFile2 = MemCard_FileExists(globalMgrAddr, 0, gStuntJumps_004875D0);
        if (cardMgr->status != kMcOk) {
            return 0;
        }
        s32 hasFile3 = MemCard_FileExists(globalMgrAddr, 0, gStuntJumps_004875E0);
        if (cardMgr->status != kMcOk) {
            return 0;
        }

        bool allFilesExist = (hasFile3 != 0 && hasFile2 != 0 && hasFile1 != 0 && hasFile0 != 0);
        if ((allFilesExist ||
             (OpenMemCardIconSys(mgr, 0, reinterpret_cast<u32*>(outFd)) != 0 && CreateMemCardIcons(mgrAddr, 0) != 0)) &&
            WriteSaveFilePadding(mgr, 0, slots[slot].saveName) != 0) {
            return 1;
        }
        CloseMemCardFile(mgrAddr, static_cast<u32>(*outFd));
    }

    MemoryCard_DeleteSaveDir(mgr, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00276800);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00276AA8);

#ifdef NON_MATCHING
struct MemCardSaveDirEntry {
    u8 pad00[0x110];
    u32 size;         // 0x110
    u16 attr;         // 0x114
    u8 pad116[0x0a];
    u8 name[0x20];    // 0x120
};

struct MemCardPortInfo {
    u8 pad00[0x0c];
    s32 freeClusters; // 0x0c (mgr + 0xcc)
    u8 pad10[0x04];
    char rootDir[0x6c]; // 0x14 (mgr + 0xd4)
    u8 pad80[0x440];
};

struct MemCardMgr {
    u8 pad00[0x54];
    s32 status;       // 0x54
    u8 pad58[0x3c];
    s32 currentPort;  // 0x94
    u8 pad98[0x28];
    MemCardPortInfo ports[2]; // 0xc0 (stride 0x4c0)
};

u32 MemCardVerifySaveFiles(MemCardMgr* mgr, s32 port) __asm__("FUN_00276ab0");
u32 MemCardVerifySaveFiles(MemCardMgr* mgr, s32 port) {
    MemCardMgr* globalMgr = reinterpret_cast<MemCardMgr*>(TheMemoryCard);
    s32 globalMgrAddr = reinterpret_cast<s32>(globalMgr);
    s32 mgrAddr = reinterpret_cast<s32>(mgr);

    StuntJumpsFn_00274eb0(globalMgrAddr, port, 0, 0, 1, 1);
    if (globalMgr->status != 0x1b) {
        return 0;
    }
    MemCard_Chdir(globalMgrAddr, port, mgr->ports[0].rootDir);
    if (globalMgr->status != 0x1b) {
        return 0;
    }
    MemCard_GetDir(mgrAddr, port);
    if (globalMgr->status != 0x1b) {
        return 0;
    }
    if (MemCard_FileExists(globalMgrAddr, port, gStuntJumps_004B01C0) != 0 &&
        MemCard_FileExists(globalMgrAddr, port, gStuntJumps_004875C0) != 0 &&
        MemCard_FileExists(globalMgrAddr, port, gStuntJumps_004875D0) != 0 &&
        MemCard_FileExists(globalMgrAddr, port, gStuntJumps_004875E0) != 0 &&
        MemCard_FileExists(mgrAddr, port, &mgr->ports[port].rootDir[1]) != 0) {
        return VerifyMemCardIconSys(mgr, port) != 0;
    }
    return 0;
}
#else
u32 MemCardVerifySaveFiles(void* mgr, s32 port) {
    StuntJumpsFn_00274eb0((s32)TheMemoryCard, port, 0, 0, 1, 1);
    if (*(s32*)(TheMemoryCard + 0x54) != 0x1b) return 0;
    MemCard_Chdir((s32)TheMemoryCard, port, (void*)((s32)mgr + 0xd4));
    if (*(s32*)(TheMemoryCard + 0x54) != 0x1b) return 0;
    MemCard_GetDir((s32)mgr, port);
    if (*(s32*)(TheMemoryCard + 0x54) != 0x1b) return 0;
    if (MemCard_FileExists((s32)TheMemoryCard, port, gStuntJumps_004B01C0) != 0 &&
        MemCard_FileExists((s32)TheMemoryCard, port, gStuntJumps_004875C0) != 0 &&
        MemCard_FileExists((s32)TheMemoryCard, port, gStuntJumps_004875D0) != 0 &&
        MemCard_FileExists((s32)TheMemoryCard, port, gStuntJumps_004875E0) != 0 &&
        MemCard_FileExists((s32)mgr, port, (void*)(port * 0x4c0 + (s32)mgr + 0xd5)) != 0) {
        return VerifyMemCardIconSys(mgr, port) != 0;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
struct MemCardSaveDate {
    u32 second;       // 0x00
    u32 minute;       // 0x04
    u32 hour;         // 0x08
    u32 day;          // 0x0c
    u32 month;        // 0x10
    u32 year;         // 0x14
};

s32 MemCardScanSaveSlots(MemCardMgr* mgr, s32 port) __asm__("FUN_00276bf0");
s32 MemCardScanSaveSlots(MemCardMgr* mgr, s32 port) {
    char slotStr[0x20];
    MemCardSaveDate slotDates;
    char dateBuf[0x20];
    s32 dateLen = 0;

    for (s32 i = 0; i < 8; i++) {
        gStuntJumps_0070F098[i] = 1;
        gStuntJumps_0070F0B8[i * 0x1e] = 0;
        gStuntJumps_0070EE70[i * 0x1e + dateLen] = 0;

        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        const u16* emptyText = reinterpret_cast<const u16*>(Text_Get(gTextObject, gStuntJumps_004B01F8));
        dateLen = 0;
        u16* dst = &gStuntJumps_0070EE70[i * 0x1e];
        while (*emptyText != 0) {
            *dst++ = *emptyText++;
            dateLen++;
        }
    }

    MemCardMgr* cardMgr = reinterpret_cast<MemCardMgr*>(TheMemoryCard);
    StuntJumpsFn_00274eb0(reinterpret_cast<s32>(cardMgr), port, 0, 0, 1, 1);
    s32 status = mgr->status;
    if (status != 0x1b) {
        return status;
    }

    MemCard_Chdir(reinterpret_cast<s32>(cardMgr), port, cardMgr->ports[0].rootDir);
    if (mgr->status != status && mgr->status != 3) {
        return mgr->status;
    }

    MemCard_GetDir(reinterpret_cast<s32>(mgr), port);
    if (mgr->status != 0x1b && mgr->status != 0x0e) {
        return mgr->status;
    }

    StuntJumpsFn_003ad460(&slotDates);

    u8* mgrBytes = reinterpret_cast<u8*>(mgr);
    static const char* const kMonthKeys[12] = {
        gStuntJumps_004B0200, gStuntJumps_004B0208, gStuntJumps_004B0210, gStuntJumps_004B0218,
        gStuntJumps_004B0220, gStuntJumps_004B0228, gStuntJumps_004B0230, gStuntJumps_004B0238,
        gStuntJumps_004B0240, gStuntJumps_004B0248, gStuntJumps_004B0250, gStuntJumps_004B0258,
    };

    for (s32 slot = 0; slot < 8; slot++) {
        for (s32 dirIdx = 5; dirIdx < 15; dirIdx++) {
            u8* entryBase = TheMemoryCard + dirIdx * 0x40;
            MemCardSaveDirEntry* entry = reinterpret_cast<MemCardSaveDirEntry*>(entryBase);
            if (entry->name[0] == 0) {
                continue;
            }

            s32 found = 0;
            s32 portEntryOff = port * 0x4c0 + dirIdx * 0x40;
            u8* portDirName = mgrBytes + portEntryOff + 0x120;
            u8* portTitleSrc = mgrBytes + portEntryOff + 0x120;

            if ((entry->attr & 0x80) != 0 && entry->size > 0x17fff) {
                for (s32 probe = 5; probe < 15 && !found; probe++) {
                    FormatString(slotStr, gStuntJumps_004B00A8, slot + 1);
                    if (static_cast<u8>(slotStr[0]) == portDirName[0]) {
                        gStuntJumps_0070F098[slot] = 0;
                        found = 1;
                        MemCardCopyAsciiToWide(mgr, portTitleSrc, &gStuntJumps_0070F0B8[slot * 0x1e]);
                        s32 slotRes = StuntJumpsFn_003ae160(slot);
                        if (slotRes != 0x1b) {
                            return slotRes;
                        }
                        gStuntJumps_0070EE70[slot * 0x1e + dateLen] = 0;
                        s32 curPort = cardMgr->currentPort;
                        u8* srcDate = gStuntJumps_00510940 + curPort * 0x4c0 + slot * 0x18;
                        slotDates = *reinterpret_cast<MemCardSaveDate*>(srcDate);
                        dateBuf[dateLen] = 0;

                        u32 monthName = 0;
                        if (slotDates.month >= 1 && slotDates.month <= 12) {
                            if (gTextObject == 0) {
                                gTextObject = CText_Construct(AllocMemory(5000));
                            }
                            monthName = StuntJumpsFn_003fa868(reinterpret_cast<void*>(
                                Text_Get(gTextObject, kMonthKeys[slotDates.month - 1])));
                        }
                        FormatString(dateBuf, gStuntJumps_004B0260, slotDates.day, monthName,
                                     slotDates.year, slotDates.hour, slotDates.minute,
                                     slotDates.second);
                        MemCardCopyAsciiToWide(mgr, reinterpret_cast<const u8*>(dateBuf),
                                     &gStuntJumps_0070EE70[slot * 0x1e]);
                    }
                }
            } else {
                for (s32 probe = 5; probe < 15 && !found; probe++) {
                    FormatString(slotStr, gStuntJumps_004B00A8, slot + 1);
                    if (static_cast<u8>(slotStr[0]) == portDirName[0]) {
                        gStuntJumps_0070F098[slot] = 2;
                        found = 1;
                        MemCardCopyAsciiToWide(mgr, portTitleSrc, &gStuntJumps_0070F0B8[slot * 0x1e]);
                    }
                }
            }
        }
    }

    return 0x1b;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00276bf0);
#endif

#ifdef NON_MATCHING
s32 MemCardCheckSaveSlots(MemCardMgr* mgr, s32 port) __asm__("FUN_00277318");
s32 MemCardCheckSaveSlots(MemCardMgr* mgr, s32 port) {
    u8 tempBuf[0x24];
    char slotStr[0x20];
    MemCardSaveDate slotDates;

    StuntJumpsFn_003ad460(tempBuf);

    for (s32 i = 0; i < 8; i++) {
        gStuntJumps_0070F098[i] = 1;
        gStuntJumps_0070F0B8[i * 0x1e] = 0;
        gStuntJumps_0070EE70[i * 0x1e] = 0;
        StuntJumpsFn_003ad480(gStuntJumps_00510940 + i * 0x18);
    }

    MemCardMgr* cardMgr = reinterpret_cast<MemCardMgr*>(TheMemoryCard);
    StuntJumpsFn_00274eb0(reinterpret_cast<s32>(cardMgr), port, 0, 0, 1, 1);
    s32 status = mgr->status;
    if (status != 0x1b) {
        return status;
    }

    MemCard_Chdir(reinterpret_cast<s32>(cardMgr), port, cardMgr->ports[0].rootDir);
    if (mgr->status != status && mgr->status != 3) {
        return mgr->status;
    }

    MemCard_GetDir(reinterpret_cast<s32>(mgr), port);
    if (mgr->status != 0x1b && mgr->status != 0x0e) {
        return mgr->status;
    }

    StuntJumpsFn_003ad460(&slotDates);

    u8* mgrBytes = reinterpret_cast<u8*>(mgr);
    MemCardSaveDate* globalDates = reinterpret_cast<MemCardSaveDate*>(gStuntJumps_00510940);

    for (s32 slot = 0; slot < 8; slot++) {
        for (s32 dirIdx = 5; dirIdx < 15; dirIdx++) {
            u8* entryBase = TheMemoryCard + 0x140 + (dirIdx - 5) * 0x40;
            MemCardSaveDirEntry* entry = reinterpret_cast<MemCardSaveDirEntry*>(entryBase);
            if (entry->name[0] == 0) {
                continue;
            }
            if ((entry->attr & 0x80) == 0 || entry->size <= 0x17fff) {
                continue;
            }

            s32 found = 0;
            s32 portEntryOff = port * 0x4c0 + (dirIdx - 5) * 0x40;
            u8* portDirName = mgrBytes + portEntryOff + 0x140 + 0x120;
            u8* portTitleSrc = mgrBytes + portEntryOff + 0x0c0 + 0x180 + 0x20;

            for (s32 probe = 5; probe < 15 && !found; probe++) {
                FormatString(slotStr, gStuntJumps_004B00A8, slot + 1);
                if (static_cast<u8>(slotStr[0]) == portDirName[0]) {
                    gStuntJumps_0070F098[slot] = 0;
                    found = 1;
                    MemCardCopyAsciiToWide(mgr, portTitleSrc, &gStuntJumps_0070F0B8[slot * 0x1e]);
                    s32 slotRes = StuntJumpsFn_003ae160(slot);
                    if (slotRes != 0x1b) {
                        return slotRes;
                    }
                    gStuntJumps_0070EE70[slot * 0x1e] = 0;
                    s32 curPort = cardMgr->currentPort;
                    u8* srcDate = reinterpret_cast<u8*>(globalDates) + curPort * 0x4c0 + slot * 0x18;
                    slotDates = *reinterpret_cast<MemCardSaveDate*>(srcDate);
                    reinterpret_cast<u8*>(&slotDates)[0x20] = 0;
                }
            }
        }
    }

    return 0x1b;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277318);
#endif

#ifdef NON_MATCHING
u32 MemCardIsSlotEmpty(void* mgr, s32 slot) __asm__("FUN_00277658");
u32 MemCardIsSlotEmpty(void* mgr, s32 slot) {
    (void)mgr;
    return gStuntJumps_0070F098[slot];
}
#else
u32 MemCardIsSlotEmpty(void* mgr, s32 slot) {
    return (u32)gStuntJumps_0070F098[slot];
}
#endif

#ifdef NON_MATCHING
u16* MemCardGetSlotName(void* mgr, s32 slot) __asm__("FUN_00277670");
u16* MemCardGetSlotName(void* mgr, s32 slot) {
    (void)mgr;
    return &gStuntJumps_0070EE70[slot * 0x1e];
}
#else
u16* MemCardGetSlotName(void* mgr, s32 slot) {
    return &gStuntJumps_0070EE70[slot * 0x1e];
}
#endif

#ifdef NON_MATCHING
u32 MemCardCheckSpaceForSave(MemCardMgr* mgr, s32 port) __asm__("FUN_00277688");
u32 MemCardCheckSpaceForSave(MemCardMgr* mgr, s32 port) {
    s32 freeCount[4];
    s32 mgrAddr = reinterpret_cast<s32>(mgr);

    MemCard_GetInfo(mgrAddr, port);
    if (mgr->status == 1) {
        return 0;
    }
    if (mgr->status == 0) {
        return 3;
    }

    if (MemCardVerifySaveFiles(mgr, port) == 0) {
        if (mgr->status == 0) {
            return 3;
        }
        MemoryCard_DeleteSaveDir(mgr, port);
        if (mgr->status == 0) {
            return 3;
        }
        StuntJumpsFn_00274eb0(reinterpret_cast<s32>(TheMemoryCard), port, 0, 0, 1, 1);
        if (mgr->status == 0) {
            return 3;
        }
        s32 hasIcon = MemoryCard_HasRootDir(mgr, mgr->currentPort);
        if (mgr->ports[mgr->currentPort].freeClusters < 0x146 - hasIcon) {
            return 1;
        }
    } else {
        freeCount[0] = 0;
        MemCard_CountSaveDirs(mgrAddr, mgr->currentPort, freeCount);
        s32 needsExtra = (freeCount[0] < 1) ? 1 : 0;
        MemCardMgr* cardMgr = reinterpret_cast<MemCardMgr*>(TheMemoryCard);
        s32 cardMgrAddr = reinterpret_cast<s32>(cardMgr);

        if (MemCard_GetInfo(cardMgrAddr, 0) == 0x1b &&
            MemCard_Chdir(cardMgrAddr, 0, cardMgr->ports[0].rootDir) != 0) {
            s32 portIdx;
            if (McFindLatestSave(TheMemoryCard, 0, gStuntJumps_0070F2B8) == 1) {
                if (StuntJumpsFn_003ae480(0, gStuntJumps_0070F2B8) != 0) {
                    goto check_card;
                }
                StuntJumpsFn_00274eb0(cardMgrAddr, port, 0, 0, 1, 1);
                if (cardMgr->status == 0) {
                    goto check_card;
                }
                portIdx = mgr->currentPort;
            } else {
                StuntJumpsFn_00274eb0(cardMgrAddr, port, 0, 0, 1, 1);
                portIdx = mgr->currentPort;
            }
            if (mgr->ports[portIdx].freeClusters < needsExtra + 0x60) {
                return 2;
            }
        }
check_card:
        if (MemCard_GetInfo(cardMgrAddr, 0) != 0x1b) {
            return 3;
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277688);
#endif

#ifdef NON_MATCHING
void MemCardPrepareSaveFile(void* mgr, u64 slot) __asm__("FUN_002778a8");
void MemCardPrepareSaveFile(void* mgr, u64 slot) {
    s32 fd[4];
    s32 shouldWrite = 1;
    u32 openResult = 0;

    fd[0] = -1;
    StuntJumpsFn_003adff8(slot);

    if (MemCardVerifySaveFiles(mgr, 0) == 0) {
        MemoryCard_DeleteSaveDir(mgr, 0);
        openResult = MemoryCard_CreateSaveDir(mgr, 0, static_cast<u32>(slot), fd);
        shouldWrite = static_cast<s32>(openResult);
    } else if (MemCardHasOtherFreeSlot(TheMemoryCard, 0, static_cast<u8>(slot & 0xff)) == 0) {
        MemCard_DeleteFile(reinterpret_cast<s32>(mgr), 0, gStuntJumps_004B01C0);
        OpenMemCardIconSys(mgr, 0, reinterpret_cast<u32*>(fd));
    }

    if (shouldWrite != 0) {
        SaveGameToSlot(mgr, static_cast<s32>(slot));
    }

    if ((openResult != 0 || fd[0] != -1) &&
        WriteMemCardIconSys(mgr, 0, gStuntJumps_004875C0, gStuntJumps_004875D0, gStuntJumps_004875E0, reinterpret_cast<u32*>(fd)) == 0) {
        MemoryCard_DeleteSaveDir(mgr, 0);
    }

    CTimer_Stop();
    StuntJumpsFn_003cbe10();
    StuntJumpsFn_003cbd50();
    CTimer_Update();
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002778a8);
#endif

#ifdef NON_MATCHING
void MemCardSetSaveSlotInfo(s32 mgr, s32 slot) __asm__("FUN_002779f0");
void MemCardSetSaveSlotInfo(s32 mgr, s32 slot) {
    u8* bytes = reinterpret_cast<u8*>(mgr);
    s32 selectedPort = *reinterpret_cast<s32*>(bytes + 0x94);
    s32 state = *reinterpret_cast<s32*>(bytes + 0x54);
    void* slotData = bytes + selectedPort * 0x4c0 + 0xd4;

    MemCard_Chdir(reinterpret_cast<s32>(TheMemoryCard), 0, slotData);
    if (state == 0x1b) {
        u32 slotName = StuntJumpsFn_003fa868(&gStuntJumps_0070F0B8[slot * 0x1e]);
        MemCard_DeleteFile(reinterpret_cast<s32>(TheMemoryCard), 0, reinterpret_cast<void*>(slotName));
    }
}
#else
void MemCardSetSaveSlotInfo(s32 mgr, s32 slot) {
    MemCard_Chdir((s32)TheMemoryCard, 0, (void*)(*(s32*)(mgr + 0x94) * 0x4c0 + mgr + 0xd4));
    if (*(s32*)(mgr + 0x54) == 0x1b) {
        u32 name = StuntJumpsFn_003fa868(&gStuntJumps_0070F0B8[slot * 0x1e]);
        MemCard_DeleteFile((s32)TheMemoryCard, 0, (void*)name);
    }
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00277A88);

#ifdef NON_MATCHING
u32 MemCardHasOtherFreeSlot(void* mgr, u8 port, u8 slot) __asm__("FUN_00277a90");
u32 MemCardHasOtherFreeSlot(void* mgr, u8 port, u8 slot) {
    u32 hasOtherFree = 0;
    if (MemCardScanSaveSlots(mgr, static_cast<s32>(port)) != 0) {
        for (u8 i = 0; i < 8; i++) {
            if (slot != i && MemCardIsSlotEmpty(mgr, static_cast<s32>(i)) == 0) {
                hasOtherFree = 1;
            }
        }
    }
    return hasOtherFree;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277a90);
#endif

#ifdef NON_MATCHING
void MemCardCopyAsciiToWide(void* mgr, const u8* src, u16* dst) __asm__("FUN_00277b20");
void MemCardCopyAsciiToWide(void* mgr, const u8* src, u16* dst) {
    (void)mgr;
    if (src != NULL) {
        while (*src != 0) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}
#else
void MemCardCopyAsciiToWide(void* mgr, const u8* src, u16* dst) {
    if (src != NULL) {
        while (*src != 0) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00277B60);

#ifdef NON_MATCHING
u32 AsciiToSjisChar(u32 ch) __asm__("FUN_00277b70");
u32 AsciiToSjisChar(u32 ch) {
    u32 byte = ch & 0xff;
    s32 punctBase = 0;
    s32 rangeIdx = 0;
    if (byte - 0x20 < 0x10) {
        punctBase = 1;
    } else if (byte - 0x30 < 10) {
        rangeIdx = 0;
    } else if (byte - 0x3a < 7) {
        punctBase = 0xb;
    } else if (byte - 0x41 < 0x1a) {
        rangeIdx = 1;
    } else if (byte - 0x5b < 6) {
        punctBase = 0x25;
    } else if (byte - 0x61 < 0x1a) {
        rangeIdx = 2;
    } else if (byte - 0x7b < 4) {
        punctBase = 0x3f;
    } else {
        return 0;
    }
    if (punctBase == 0) {
        return (gStuntJumps_00487708[rangeIdx * 2] + byte - gStuntJumps_00487708[rangeIdx * 2 + 1]) & 0xffff;
    }
    return gStuntJumps_00487680[(byte - (punctBase + 0x1f)) * 2];
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277b70);
#endif

#ifdef NON_MATCHING
void AsciiToSjisString(const char* src, u16* dst) __asm__("FUN_00277c60");
void AsciiToSjisString(const char* src, u16* dst) {
    s32 len = StrLen(src);
    s32 i = 0;
    u16* out = dst;
    for (; i < len; i++, out++) {
        u32 sjis = AsciiToSjisChar(static_cast<u8>(src[i]));
        *out = static_cast<u16>((sjis >> 8) & 0xff) | static_cast<u16>((sjis & 0xff) << 8);
    }
    dst[i] = 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277c60);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00277CF8);

#ifdef NON_MATCHING
u32 MemCardInit(void) __asm__("FUN_00277d00");
u32 MemCardInit(void) {
    StuntJumpsFn_0010b270(gStuntJumps_004B02B8, 0, gStuntJumps_004B00B0, 0);
    StuntJumpsFn_0010b270(gStuntJumps_004B02C0, 0, gStuntJumps_004B00B0, 0);
    StuntJumpsFn_0010b270(gStuntJumps_004B02C8, 0, gStuntJumps_004B00B0, 0);
    if (StuntJumpsFn_0044f668() == 0) {
        StuntJumpsFn_004719a8(gStuntJumps_004B02F8);
        return 1;
    } else {
        StuntJumpsFn_004719a8(gStuntJumps_004B02D0);
        return 0xffffffff;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277d00);
#endif

INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00277DAC);

#ifdef NON_MATCHING
void MemCardNotifyResult(s32 success, s32 errorCode) __asm__("FUN_00277db0");
void MemCardNotifyResult(s32 success, s32 errorCode) {
    if (errorCode == 0xffff && success != 0) {
        InitMemoryCardManager(TheMemoryCard);
    }
}
#else
void MemCardNotifyResult(s32 a0, s32 a1) {
    if (a1 == 0xffff && a0 != 0) {
        InitMemoryCardManager(TheMemoryCard);
    }
}
#endif

#ifdef NON_MATCHING
void MemCardResetCallback(void) __asm__("FUN_00277de0");
void MemCardResetCallback(void) {
    MemCardNotifyResult(1, 0xffff);
}
#else
void MemCardResetCallback(void) {
    MemCardNotifyResult(1, 0xffff);
}
#endif

#ifdef NON_MATCHING
void MemCardResetState(void) __asm__("FUN_00277e00");
void MemCardResetState(void) {
    gStuntJumps_00487728 = gStuntJumps_00487724;
    gStuntJumps_0048772C = -1;
    gStuntJumps_00487724 = 0;
    gStuntJumps_00487730 = 0;
    u64* src = reinterpret_cast<u64*>(gStuntJumps_004B0328);
    u64* dst = reinterpret_cast<u64*>(gStuntJumps_00510F68);
    for (s32 i = 0; i < 4; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    }
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    *reinterpret_cast<u32*>(dst + 3) = *reinterpret_cast<u32*>(src + 3);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277e00);
#endif

#ifdef NON_MATCHING
struct MemCardOpResult {
    s32 ok;
    s32 state;
    s32 err;
};

void MemCardFinishOperation(s32 ok, s32 err) __asm__("FUN_00277f08");
void MemCardFinishOperation(s32 ok, s32 err) {
    s32 state = gStuntJumps_00487730;
    MemCardOpResult* results = reinterpret_cast<MemCardOpResult*>(gStuntJumps_00510EC0);
    MemCardOpResult& entry = results[gStuntJumps_00487724];
    entry.ok = ok;
    entry.state = state;
    entry.err = err;
    MemCardResetState();
}
#else
void MemCardFinishOperation(s32 ok, s32 err) {
    s32 st = gStuntJumps_00487730;
    s32 off = gStuntJumps_00487724 * 0xc;
    *(s32*)(gStuntJumps_00510EC0 + off) = ok;
    *(s32*)(gStuntJumps_00510EC0 + off + 4) = st;
    *(s32*)(gStuntJumps_00510EC0 + off + 8) = err;
    MemCardResetState();
}
#endif

#ifdef NON_MATCHING
struct MemCardRequest {
    s32 port;
    s32 slot;
};

void MemCardUpdateGetInfo(void* context, s32 result, s32 done) __asm__("FUN_00277f58");
void MemCardUpdateGetInfo(void* context, s32 result, s32 done) {
    (void)context;
    if (gStuntJumps_00487730 == 0) {
        MemCardRequest* req = reinterpret_cast<MemCardRequest*>(gStuntJumps_00510F68);
        result = StuntJumpsFn_00450440(req->port, req->slot);
        if (result >= 0) {
            gStuntJumps_00487730 += 1;
            return;
        }
        gStuntJumps_00487744 = result;
    } else {
        if (gStuntJumps_00487730 != 1 || done != 1) {
            return;
        }
        if (result >= 0) {
            MemCardFinishOperation(1, 0);
            return;
        }
        gStuntJumps_00487744 = result;
    }
    MemCardFinishOperation(0, result);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00277f58);
#endif

#ifdef NON_MATCHING
struct MemCardSlotContext {
    s32 port;       // 0x00
    s32 slot;       // 0x04
    u8 pad08[0x18];
    s32* fileCount; // 0x20
    s32 buffer;     // 0x24
    u8 pad28[0x10];
    s32 size;       // 0x38
};

u64 MemCardGetDirFileCount(void* context, s32 result, s32 done) __asm__("FUN_00278008");
u64 MemCardGetDirFileCount(void* context, s32 result, s32 done) {
    u8 path[64];
    (void)context;
    MemCardSlotContext* slotCtx = reinterpret_cast<MemCardSlotContext*>(gStuntJumps_00510F68);
    if (gStuntJumps_00487730 == 0) {
        *slotCtx->fileCount = 0;
        FormatString(path, gStuntJumps_004B03D8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        gStuntJumps_00487744 = StuntJumpsFn_00450120(slotCtx->port, slotCtx->slot, path, 0, 0x14, gStuntJumps_00511440);
        gStuntJumps_00487730 += 1;
    } else if (gStuntJumps_00487730 == 1 && done == 1) {
        if (result < 0) {
            gStuntJumps_00487744 = result;
            MemCardFinishOperation(0, result);
            return 0;
        }
        *slotCtx->fileCount += result - 2;
        MemCardFinishOperation(1, 0);
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278008);
#endif

#ifdef NON_MATCHING
void MemCardDeleteSaveFile(void* context, s32 result, s32 done) __asm__("FUN_00278128");
void MemCardDeleteSaveFile(void* context, s32 result, s32 done) {
    u8 path[64];
    (void)context;
    if (gStuntJumps_00487730 == 0) {
        if (gStuntJumps_0048773C < 2) {
            MemCardFinishOperation(0, -3);
        } else {
            MemCardSlotContext* slotCtx = reinterpret_cast<MemCardSlotContext*>(gStuntJumps_00510F68);
            FormatString(path, gStuntJumps_004B03E8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
            StuntJumpsFn_0044fa48(slotCtx->port, slotCtx->slot, path);
            gStuntJumps_00487730 += 1;
        }
    } else if (gStuntJumps_00487730 == 1 && done == 1) {
        if (result < 0) {
            gStuntJumps_00487744 = result;
            MemCardFinishOperation(0, result);
        } else {
            MemCardFinishOperation(1, 0);
        }
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278128);
#endif

#ifdef NON_MATCHING
void MemCardCheckSaveFileExists(void* context, s32 result, s32 done) __asm__("FUN_00278218");
void MemCardCheckSaveFileExists(void* context, s32 result, s32 done) {
    u8 path[64];
    (void)context;
    if (gStuntJumps_00487730 == 0) {
        MemCardSlotContext* slotCtx = reinterpret_cast<MemCardSlotContext*>(gStuntJumps_00510F68);
        FormatString(path, gStuntJumps_004B03E8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 status = StuntJumpsFn_00450120(slotCtx->port, slotCtx->slot, path, 0, 1, gStuntJumps_00511040);
        if (status < 0) {
            gStuntJumps_00487744 = status;
            MemCardFinishOperation(0, status);
        } else {
            gStuntJumps_00487730 += 1;
        }
    } else if (gStuntJumps_00487730 == 1 && done == 1) {
        *gStuntJumps_00510F7C = (result > 0) ? 1 : 0;
        MemCardFinishOperation(1, 0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278218);
#endif

#ifdef NON_MATCHING
struct McAsyncRequest {
    s32 port;              // 0x00
    s32 slot;              // 0x04
    void* dirEntries;      // 0x08
    McDirEntry* outEntry;  // 0x0c
    u8 pad10[0x1c];
    s32 skipCount;         // 0x2c
    s32 maxEntries;        // 0x30
    s32* outCount;         // 0x34
};

void McCalcSaveDirSizeCallback(void* ctx, s32 res, s32 done) __asm__("FUN_00278310");
void McCalcSaveDirSizeCallback(void* ctx, s32 res, s32 done) {
    (void)ctx;
    u8 path[64];
    s32 sum = 0;
    McAsyncRequest* req = reinterpret_cast<McAsyncRequest*>(gStuntJumps_00510F68);
    if (gStuntJumps_00487730 == 0) {
        FormatString(path, gStuntJumps_004B03D8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 status = StuntJumpsFn_00450120(req->port, req->slot, path, 0, 0x14, gStuntJumps_00511440);
        if (status < 0) {
            gStuntJumps_00487744 = status;
            MemCardFinishOperation(0, status);
        } else {
            gStuntJumps_00487730 += 1;
        }
    } else if (gStuntJumps_00487730 == 1 && done == 1) {
        if (res < 0) {
            *gStuntJumps_00510F80 = -1;
            gStuntJumps_00487744 = res;
        } else {
            if (static_cast<u32>(res - 2) > 0x12) {
                MemCardFinishOperation(0, gStuntJumps_00487744);
                return;
            }
            s32 entryCount = res - 1;
            McDirEntry* entries = reinterpret_cast<McDirEntry*>(gStuntJumps_00511440);
            for (s32 i = res; i > 0; i--) {
                sum += static_cast<u32>(entries->size + 0x3ff) >> 10;
                entries++;
            }
            *gStuntJumps_00510F80 = sum + entryCount / 2 + 2;
        }
        MemCardFinishOperation(1, 0);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278310);
#endif

#ifdef NON_MATCHING
void McGetDirEntriesCallback(void* ctx, s32 res, s32 done) __asm__("FUN_00278490");
void McGetDirEntriesCallback(void* ctx, s32 res, s32 done) {
    (void)ctx;
    u8 path[64];
    McAsyncRequest* req = reinterpret_cast<McAsyncRequest*>(gStuntJumps_00510F68);
    FormatString(path, gStuntJumps_004B03F0, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FE4);
    if (gStuntJumps_00487730 == 1) {
        if (done != 1) return;
        if (res >= 0) {
            if (res < gStuntJumps_0048774C) {
                *req->outCount = 0;
                MemCardFinishOperation(1, 0);
                return;
            }
            gStuntJumps_00487750 += res;
            gStuntJumps_0048774C = req->skipCount - gStuntJumps_00487750;
            if (gStuntJumps_0048774C == 0) {
                gStuntJumps_00487730 = 2;
                return;
            }
            if (gStuntJumps_0048774C > 0x10) {
                gStuntJumps_0048774C = 0x10;
            }
            StuntJumpsFn_00450120(req->port, req->slot, path, 1, gStuntJumps_0048774C, gStuntJumps_00511040);
            return;
        }
    } else if (gStuntJumps_00487730 == 0) {
        gStuntJumps_00487750 = 0;
        gStuntJumps_0048774C = req->skipCount;
        if (gStuntJumps_0048774C == 0) {
            gStuntJumps_00487730 = 2;
            gStuntJumps_00487750 = 0;
            gStuntJumps_00487754 = 0;
            return;
        }
        gStuntJumps_00487754 = 1;
        if (gStuntJumps_0048774C > 0x10) {
            gStuntJumps_0048774C = 0x10;
        }
        s32 status = StuntJumpsFn_00450120(req->port, req->slot, path, 0, gStuntJumps_0048774C, gStuntJumps_00511040);
        if (status >= 0) {
            gStuntJumps_00487730 = 1;
            return;
        }
        gStuntJumps_00487744 = status;
        MemCardFinishOperation(0, gStuntJumps_00487744);
        return;
    } else if (gStuntJumps_00487730 == 2) {
        s32 status = StuntJumpsFn_00450120(req->port, req->slot, path, gStuntJumps_00487754,
                                  req->maxEntries, req->dirEntries);
        if (status >= 0) {
            gStuntJumps_00487730 = 3;
            return;
        }
        gStuntJumps_00487744 = status;
        MemCardFinishOperation(0, gStuntJumps_00487744);
        return;
    } else if (gStuntJumps_00487730 == 3) {
        if (done != 1) return;
        if (res >= 0) {
            *req->outCount = res;
            MemCardFinishOperation(1, 0);
            return;
        }
    } else {
        return;
    }
    gStuntJumps_00487744 = res;
    MemCardFinishOperation(0, gStuntJumps_00487744);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278490);
#endif

#ifdef NON_MATCHING
void McFindSaveFileCallback(void* ctx, s32 res, s32 done) __asm__("FUN_002786f0");
void McFindSaveFileCallback(void* ctx, s32 res, s32 done) {
    (void)ctx;
    u8 path[64];
    s32 found = 0;
    McAsyncRequest* req = reinterpret_cast<McAsyncRequest*>(gStuntJumps_00510F68);
    if (gStuntJumps_00487730 == 0) {
        if (gStuntJumps_00510F90 != NULL) {
            *gStuntJumps_00510F90 = 0;
        }
        FormatString(path, gStuntJumps_004B03D8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 status = StuntJumpsFn_00450120(req->port, req->slot, path, 0, 0x14, gStuntJumps_00511440);
        if (status >= 0) {
            gStuntJumps_00487730 += 1;
            return;
        }
        gStuntJumps_00487744 = status;
    } else {
        if (gStuntJumps_00487730 != 1 || done != 1) return;
        if (res >= 0) {
            if (static_cast<u32>(res - 2) > 0x12) {
                MemCardFinishOperation(0, gStuntJumps_00487744);
                return;
            }
            McDirEntry* entry = reinterpret_cast<McDirEntry*>(gStuntJumps_00511440);
            for (s32 i = 0; i < res && !found; i++, entry++) {
                found = StrCmp(gStuntJumps_00510FC4, entry->name) == 0;
                if (found) {
                    if (gStuntJumps_00510F90 != NULL) {
                        *gStuntJumps_00510F90 = entry->size;
                    }
                    if (req->outEntry != NULL) {
                        *req->outEntry = *entry;
                    }
                }
            }
            if (!found && gStuntJumps_00510F90 != NULL) {
                *gStuntJumps_00510F90 = -1;
            }
            MemCardFinishOperation(1, 0);
            return;
        }
        gStuntJumps_00487744 = res;
    }
    MemCardFinishOperation(0, gStuntJumps_00487744);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002786f0);
#endif

#ifdef NON_MATCHING
void MemCardLoadSaveFile(void* context, s32 result, s32 done) __asm__("FUN_002788e0");
void MemCardLoadSaveFile(void* context, s32 result, s32 done) {
    u8 path[64];
    (void)context;
    MemCardSlotContext* slotCtx = reinterpret_cast<MemCardSlotContext*>(gStuntJumps_00510F68);

    switch (gStuntJumps_00487730) {
    case 0: {
        s32 dirLen = StrLen(gStuntJumps_00510FA4);
        if (dirLen > 9 || StrLen(gStuntJumps_00510FC4) > 0x20) {
            MemCardFinishOperation(0, gStuntJumps_00487744);
            return;
        }
        FormatString(path, gStuntJumps_004B03E8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 err = StuntJumpsFn_00450120(slotCtx->port, slotCtx->slot, path, 0, 1, gStuntJumps_00511040);
        if (err >= 0) {
            gStuntJumps_00487730 = 1;
            return;
        }
        gStuntJumps_00487744 = err;
        break;
    }
    case 1: {
        if (done != 1) {
            return;
        }
        if (result < 0) {
            gStuntJumps_00487744 = result;
            break;
        }
        if (result < 1) {
            gStuntJumps_00487744 = -4;
            MemCardFinishOperation(0, -4);
            return;
        }
        FormatString(path, gStuntJumps_004B03D8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 err = StuntJumpsFn_00450120(slotCtx->port, slotCtx->slot, path, 0, 0x14, gStuntJumps_00511440);
        if (err >= 0) {
            gStuntJumps_00487730 = 2;
            return;
        }
        gStuntJumps_00487744 = err;
        break;
    }
    case 2: {
        if (done != 1) {
            return;
        }
        if (result < 0) {
            gStuntJumps_00487744 = result;
            break;
        }
        if (static_cast<u32>(result - 2) > 0x12) {
            FormatString(path, gStuntJumps_004B03D8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
            MemCardFinishOperation(0, gStuntJumps_00487744);
            return;
        }
        FormatString(path, gStuntJumps_004B03E8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 err = StuntJumpsFn_00450300(slotCtx->port, slotCtx->slot, path, 0);
        if (err < 0) {
            gStuntJumps_00487744 = err;
        } else {
            StuntJumpsFn_0044fe80(0, 0, &gStuntJumps_00487744);
            if (gStuntJumps_00487744 >= 0) {
                err = StuntJumpsFn_0044f920(slotCtx->port, slotCtx->slot, gStuntJumps_00510FC4, 0x202);
                if (err >= 0) {
                    gStuntJumps_00487730 = 3;
                    return;
                }
                gStuntJumps_00487744 = err;
            }
        }
        break;
    }
    case 3: {
        if (done != 1) {
            return;
        }
        if (result < 0) {
            gStuntJumps_00487744 = result;
            break;
        }
        gStuntJumps_00487748 = result;
        s32 err = StuntJumpsFn_0044fd08(result, slotCtx->buffer, slotCtx->size);
        if (err >= 0) {
            gStuntJumps_00487730 = 4;
            return;
        }
        gStuntJumps_00487744 = err;
        break;
    }
    case 4:
        if (done != 1) {
            return;
        }
        if (result >= 0) {
            StuntJumpsFn_0044fa80(gStuntJumps_00487748);
            gStuntJumps_00487730 = 5;
            return;
        }
        gStuntJumps_00487744 = result;
        break;
    case 5:
        if (done != 1) {
            return;
        }
        if (result >= 0) {
            gStuntJumps_00487748 = -1;
            MemCardFinishOperation(1, 0);
            return;
        }
        gStuntJumps_00487744 = result;
        break;
    default:
        return;
    }

    MemCardFinishOperation(0, gStuntJumps_00487744);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_002788e0);
#endif

#ifdef NON_MATCHING
void MemCardWriteSaveFile(void) __asm__("FUN_00278c68");
void MemCardWriteSaveFile(void) {
    u8 path[64];
    MemCardSlotContext* slotCtx = reinterpret_cast<MemCardSlotContext*>(gStuntJumps_00510F68);

    if (gStuntJumps_00487730 == 0) {
        FormatString(path, gStuntJumps_004B03E8, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4);
        s32 chdirRes = StuntJumpsFn_00450300(slotCtx->port, slotCtx->slot, path, 0);
        StuntJumpsFn_0044fe80(0, 0, &gStuntJumps_00487744);
        if (chdirRes >= 0 && gStuntJumps_00487744 == 0) {
            s32 openRes = StuntJumpsFn_0044f920(slotCtx->port, slotCtx->slot, gStuntJumps_00510FC4, 1);
            StuntJumpsFn_0044fe80(0, 0, &gStuntJumps_00487748);
            if (openRes < 0 || gStuntJumps_00487748 < 0 ||
                StuntJumpsFn_0044fbf0(gStuntJumps_00487748, slotCtx->buffer, slotCtx->size) < 0) {
                gStuntJumps_00487744 = gStuntJumps_00487748;
                MemCardFinishOperation(0, gStuntJumps_00487744);
                return;
            }
            gStuntJumps_00487730 += 1;
            return;
        }
    } else {
        if (gStuntJumps_00487730 != 1) {
            return;
        }
        StuntJumpsFn_0044fe80(0, 0, &gStuntJumps_00487744);
        if (gStuntJumps_00487744 >= 0) {
            StuntJumpsFn_0044fa80(gStuntJumps_00487748);
            StuntJumpsFn_0044fe80(0, 0, &gStuntJumps_00487744);
            gStuntJumps_00487748 = -1;
            MemCardFinishOperation(1, 0);
            return;
        }
    }
    MemCardFinishOperation(0, gStuntJumps_00487744);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278c68);
#endif

#ifdef NON_MATCHING
void MemCardDeleteFile(void* context, s32 result, s32 done) __asm__("FUN_00278e08");
void MemCardDeleteFile(void* context, s32 result, s32 done) {
    u8 path[64];
    (void)context;
    MemCardSlotContext* slotCtx = reinterpret_cast<MemCardSlotContext*>(gStuntJumps_00510F68);

    if (gStuntJumps_00487730 == 0) {
        FormatString(path, gStuntJumps_004B0418, gStuntJumps_00510F50, gStuntJumps_00510F58, gStuntJumps_00510FA4, gStuntJumps_00510FC4);
        result = StuntJumpsFn_00450510(slotCtx->port, slotCtx->slot, path);
        if (result >= 0) {
            gStuntJumps_00487730 += 1;
            return;
        }
        gStuntJumps_00487744 = result;
    } else {
        if (gStuntJumps_00487730 != 1 || done != 1) {
            return;
        }
        if (result >= 0) {
            MemCardFinishOperation(1, 0);
            return;
        }
        gStuntJumps_00487744 = result;
    }
    MemCardFinishOperation(0, result);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00278e08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (jump table in rodata; splat split StuntJumpsFn_00278EF0/StuntJumpsFn_00279148)
s32 UpdateMemCardAsync(s32 port, s32 slot, s32* outInfo) __asm__("FUN_00278f48");
s32 UpdateMemCardAsync(s32 port, s32 slot, s32* outInfo) {
    s32 cmd = -1;
    s32 result = -1;
    s32 syncRes = StuntJumpsFn_0044fe80(1, &cmd, &result);
    if (syncRes == 1) {
        gStuntJumps_00487744 = result;
    }

    s32* info = &gStuntJumps_00487738;
    void* cmdPtr = reinterpret_cast<void*>(cmd);

    switch (gStuntJumps_00487724) {
    case 0:
        if (gStuntJumps_0048772C == -1) {
            StuntJumpsFn_0044ffa0(port, slot, &info[0], &info[1], &info[2]);
        }
        break;
    case 1:
        if (syncRes == -1) {
            if (info[0] == 2) {
                gStuntJumps_00487724 = gStuntJumps_0048772C;
                gStuntJumps_0048772C = syncRes;
            } else {
                MemCardResetState();
                return -1;
            }
        }
        break;
    case 2:
        MemCardUpdateGetInfo(cmdPtr, result, syncRes);
        break;
    case 3:
        MemCardCheckSaveFileExists(cmdPtr, result, syncRes);
        break;
    case 4:
        MemCardDeleteSaveFile(cmdPtr, result, syncRes);
        break;
    case 5:
        MemCardGetDirFileCount(cmdPtr, result, syncRes);
        break;
    case 6:
        McGetDirEntriesCallback(cmdPtr, result, syncRes);
        break;
    case 7:
        McCalcSaveDirSizeCallback(cmdPtr, result, syncRes);
        break;
    case 8:
        McFindSaveFileCallback(cmdPtr, result, syncRes);
        break;
    case 9:
        MemCardDeleteFile(cmdPtr, result, syncRes);
        break;
    case 10:
        MemCardWriteSaveFile();
        break;
    case 11:
        MemCardLoadSaveFile(cmdPtr, result, syncRes);
        break;
    }

    if (outInfo != NULL) {
        outInfo[0] = info[0];
        outInfo[1] = info[1];
        outInfo[2] = info[2];
    }
    return gStuntJumps_00487724;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00278EF0);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", func_00279148);
#endif

#ifdef NON_MATCHING
struct StuntJumpColorState {
    u8 pad00[0x04];
    f32 r; // 0x04
    f32 g; // 0x08
    f32 b; // 0x0c
    f32 a; // 0x10
};

void ResetColorState(s32 enable, s32 mask) __asm__("FUN_00279170");
void ResetColorState(s32 enable, s32 mask) {
    if (mask == 0xffff && enable != 0) {
        StuntJumpColorState* state = reinterpret_cast<StuntJumpColorState*>(gStuntJumps_00511940);
        state->b = 0.0f;
        state->a = 1.0f;
        state->r = 0.0f;
        state->g = 0.0f;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/stuntjumps", FUN_00279170);
#endif

#ifdef NON_MATCHING
void MemCardResetSaveProgress(void) __asm__("FUN_002791b0");
void MemCardResetSaveProgress(void) {
    ResetColorState(1, 0xffff);
}
#else
void MemCardResetSaveProgress(void) {
    ResetColorState(1, 0xffff);
}
#endif
