#include "common.h"
#include "CCamera.h"
#include "CClock.h"
#include "CPad.h"
#include "CTimer.h"
#include "CTimeCycle.h"
#include "CWeather.h"
#include "waypoints.h"

extern "C" {
extern u8 gStreamingHeap[] __asm__("D_0051F420");
extern u8* gSave_00489EF0 __asm__("D_00489EF0");
extern u8* gSave_00489EF4 __asm__("D_00489EF4");
extern u8* gSave_00489EF8 __asm__("D_00489EF8");
extern u32 gSave_00489EFC __asm__("D_00489EFC");
extern u32 gSave_00489F00 __asm__("D_00489F00");
extern u32 gSave_00489F04 __asm__("D_00489F04");
extern u32 gSave_00489F10 __asm__("D_00489F10");
extern u32 gSave_00489F14 __asm__("D_00489F14");
extern u32 gSave_00489F20 __asm__("D_00489F20");
extern u32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
extern u32 CGame_currArea __asm__("D_00489F7C");
extern f32 gSave_00489EE4 __asm__("D_00489EE4");
extern u32 gSave_00488284 __asm__("D_00488284");
extern u32 gSave_0048653C __asm__("D_0048653C");
extern u32 bHasPlayerCheated __asm__("D_00487A54");
extern u32 gSave_00487A58 __asm__("D_00487A58");
extern u32 gSave_0048A168 __asm__("D_0048A168");
extern u32 gTextObject __asm__("D_0048A2A0");
extern u32 gpMenuPrefs __asm__("D_0048F3D0");
extern u32 gRadarRaw __asm__("D_0048F548");
extern CRadar* gRadar __asm__("D_0048F548");
extern u32 gpFrontendSource __asm__("D_0048FCB0");

extern u32 CGame_currLevel __asm__("D_004CD118");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern char gSave_004CD1C0[] __asm__("D_004CD1C0");
extern u16 OldWeatherType __asm__("D_004CD29E");
extern u16 NewWeatherType __asm__("D_004CD2A0");
extern u8 ms_nGameClockSeconds __asm__("D_004CD2C4");
extern u32 CClock_ms_nMillisecondsPerGameMinute __asm__("D_004CD344");
extern u32 CClock_ms_nLastClockTick __asm__("D_004CD348");
extern u16 gSave_004CD608 __asm__("D_004CD608");
extern u32 gSave_004CD60C __asm__("D_004CD60C");

extern f32 TheCamera_m_matrix_pos_x[] __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");

extern u8 gPlayers[] __asm__("D_004E4910");
struct CMemoryCard {
    u8 pad0[0x54];
    s32 status;       // 0x54 -> gSave_005104D4
    u8 pad58[0x3C];
    s32 slot;         // 0x94 -> gSave_00510514
    u8 pad98[0x3C];
    u8 dir[0x4C0 * 2 - 0xD4]; // 0xD4 -> gSave_00510554
};
extern CMemoryCard TheMemoryCard __asm__("D_00510480");
#define gSave_005104D4 (TheMemoryCard.status)
#define gSave_00510514 (TheMemoryCard.slot)
#define gSave_00510554 (TheMemoryCard.dir)
extern u8 gSave_00510940[] __asm__("D_00510940");
extern u8 DMAudio[] __asm__("D_00520D60");
struct Float4 { f32 a, b, c, d; };

struct CSaveDataBlockHeader {
    char tag[4];
    u32 size;
};

struct CDate {
    s32 m_nSecond;
    s32 m_nMinute;
    s32 m_nHour;
    s32 m_nDay;
    s32 m_nMonth;
    s32 m_nYear;
};

union CSaveVector {
    Float4 m_Float4;
    struct {
        u32 m_nValue[3];
        u8 m_bFlag;
        u8 m_nPad[3];
    } m_Parts;
};

struct CSaveSimpleVars {
    u32 m_nUnk00;
    u32 m_nVersion;
    u32 m_nGameLevel;
    u32 m_nGameArea;
    u32 m_nUnk10;
    u32 m_nUnk14;
    u32 m_nUnk18;
    u8 m_nClockHour;
    u8 m_nClockMinute;
    u16 m_nUnk1E;
    u32 m_nGameTimer;
    f32 m_fTimeScale;
    f32 m_fTimeStep;
    f32 m_fTimeStepNonClipped;
    f32 m_fUnk30;
    u32 m_nFrameCounter;
    u16 m_nOldWeather;
    u16 m_nNewWeather;
    u16 m_nUnk3C;
    u16 m_nPad3E;
    u32 m_nUnk40;
    f32 m_fWeatherInterpolation;
    f32 m_fCameraX;
    f32 m_fCameraY;
    f32 m_fCameraZ;
    f32 m_fUnk54;
    f32 m_fUnk58;
    u32 m_nUnk5C;
    u32 m_nUnk60;
    f32 m_fUnk64;
    u32 m_nUnk68;
    u8 m_bUnk6C;
    u8 m_bSubtitles;
    u16 m_nPad6E;
    u32 m_nUnk70;
    u32 m_nUnk74;
    u32 m_nUnk78;
    u32 m_nUnk7C;
    u32 m_nWidescreen;
    u32 m_nMusicVolume;
    u32 m_nSfxVolume;
    u8 m_nUnk8C;
    u8 m_bUnk8D;
    u8 m_nPad8E[2];
    u32 m_nUnk90;
    u8 m_nPad94[0x24];
    u16 m_nUnk_B8;
    u16 m_nPadBA;
    u32 m_nUnkBC;
    u8 m_bUnkC0;
    u8 m_nPadC1[3];
    u32 m_nUnkC4;
    u32 m_nUnkC8;
    u8 m_bUnkCC;
    u8 m_nPadCD[3];
    u32 m_nUnkD0;
    u32 m_nUnkD4;
    u8 m_bUnkD8;
    u8 m_bUnkD9;
    u8 m_nPadDA[2];
    CSaveVector m_VectorAndFlag;
    CDate m_Date;
};
extern Float4 gSave_0070EE40 __asm__("D_0070EE40");
extern u8 gSave_0070EE50[] __asm__("D_0070EE50");
extern u32 gSave_0070F050 __asm__("D_0070F050");
extern char gSave_0070F058[] __asm__("D_0070F058");
extern char gSave_0070F059[] __asm__("D_0070F059");
extern u16 gSave_0070F0B8[] __asm__("D_0070F0B8");
extern char gSave_0070F298[] __asm__("D_0070F298");
extern char gSave_0070F2B8[] __asm__("D_0070F2B8");
extern u32 gSave_0070F2D8[] __asm__("D_0070F2D8");
extern u32 gSave_0070F2F8 __asm__("D_0070F2F8");

extern const char gSave_004BC418[] __asm__("D_004BC418");
extern const char gSave_004BC420[] __asm__("D_004BC420");
extern const char gSave_004BC428[] __asm__("D_004BC428");
extern const char gSave_004BC430[] __asm__("D_004BC430");
extern const char gSave_004BC438[] __asm__("D_004BC438");
extern const char gSave_004BC440[] __asm__("D_004BC440");
extern const char gSave_004BC448[] __asm__("D_004BC448");
extern const char gSave_004BC450[] __asm__("D_004BC450");
extern const char gSave_004BC458[] __asm__("D_004BC458");
extern const char gSave_004BC460[] __asm__("D_004BC460");
extern const char gSave_004BC468[] __asm__("D_004BC468");
extern const char gSave_004BC470[] __asm__("D_004BC470");
extern const char gSave_004BC478[] __asm__("D_004BC478");
extern const char gSave_004BC480[] __asm__("D_004BC480");
extern u8 MusicManager[] __asm__("D_004E41E0");

void SaveFn_001181a8(u32, void*, u32*) __asm__("FUN_001181a8");
void SaveFn_00118288(u32, void*, u32) __asm__("FUN_00118288");
u32 SaveFn_00115030(u32, void*) __asm__("FUN_00115030");
void SaveFn_00133398(void) __asm__("FUN_00133398");
void SaveFn_00181b78(void) __asm__("FUN_00181b78");
void SaveFn_00188a20(void*) __asm__("FUN_00188a20");
void SaveFn_0018f1a8(u32, u32) __asm__("FUN_0018f1a8");
void SaveFn_00228700(u32) __asm__("FUN_00228700");
void SaveFn_00228750(u8, u8) __asm__("FUN_00228750");
void SaveFn_00249080(void*, void*, u32*) __asm__("FUN_00249080");
void SaveFn_002493b0(void*, void*, u32) __asm__("FUN_002493b0");
s32 FindPlayerPed(void) __asm__("FUN_0024a430");
void SaveFn_0024d5b8(s32) __asm__("FUN_0024d5b8");
void SaveFn_00259f70(void*, u32*) __asm__("FUN_00259f70");
s32 SaveFn_0025a348(void*, u32) __asm__("FUN_0025a348");
void SaveFn_0025e008(void*, u32*) __asm__("FUN_0025e008");
void SaveFn_0025e2e8(void*, u32) __asm__("FUN_0025e2e8");
s32 SaveFn_00274cf0(void*, s32) __asm__("FUN_00274cf0");
s32 SaveFn_00274eb0(void*, s32, s32, s32, s32, s32) __asm__("FUN_00274eb0");
s32 SaveFn_002751d8(void*, s32, void*) __asm__("FUN_002751d8");
s32 SaveFn_00275890(void*, s32) __asm__("FUN_00275890");
s32 SaveFn_00275918(void*, s32, const char*, s32) __asm__("FUN_00275918");
void SaveFn_002759e8(void*, s32, void*, s32) __asm__("FUN_002759e8");
void SaveFn_00275b70(void*, s32, const void*, s32) __asm__("FUN_00275b70");
s32 SaveFn_002762a8(void*, s32, char*) __asm__("FUN_002762a8");
u32 SaveFn_002767f0(void*) __asm__("FUN_002767f0");
void SaveFn_00285070(void) __asm__("FUN_00285070");
void SaveFn_00287198(void) __asm__("FUN_00287198");
void SaveFn_0028e980(void*, u32*) __asm__("FUN_0028e980");
void SaveFn_0028fab8(void*, u32) __asm__("FUN_0028fab8");
u8 SaveFn_002af0f8(u32) __asm__("FUN_002af0f8");
void SaveFn_002af100(u32, s32) __asm__("FUN_002af100");
u32 SaveFn_002af108(u32) __asm__("FUN_002af108");
void SaveFn_002af110(u32, u32) __asm__("FUN_002af110");
u32 SaveFn_002af118(u32) __asm__("FUN_002af118");
void SaveFn_002af120(u32, u8) __asm__("FUN_002af120");
s32 SaveFn_002af128(u32) __asm__("FUN_002af128");
void SaveFn_002af130(u32, u32) __asm__("FUN_002af130");
u8 SaveFn_002af138(u32) __asm__("FUN_002af138");
void SaveFn_002af140(u32, s32) __asm__("FUN_002af140");
u8 SaveFn_002af168(u32) __asm__("FUN_002af168");
void SaveFn_002af170(u32, s32) __asm__("FUN_002af170");
u8 SaveFn_002af270(u32) __asm__("FUN_002af270");
void SaveFn_002af278(u32, u8) __asm__("FUN_002af278");
u32 SaveFn_002af310(u32) __asm__("FUN_002af310");
void SaveFn_002af318(u32, u32) __asm__("FUN_002af318");
u32 SaveFn_002af320(u32) __asm__("FUN_002af320");
void SaveFn_002af328(u32, u32) __asm__("FUN_002af328");
s32 SaveFn_002af330(u32) __asm__("FUN_002af330");
void SaveFn_002af338(u32, s32) __asm__("FUN_002af338");
u32* SaveFn_002af3a8(u32) __asm__("FUN_002af3a8");
void SaveFn_002af3b0(u32, void*) __asm__("FUN_002af3b0");
u8 SaveFn_002af3d0(u32) __asm__("FUN_002af3d0");
void SaveFn_002af3e0(u32, u8) __asm__("FUN_002af3e0");
u8 SaveFn_002af3e8(u32) __asm__("FUN_002af3e8");
void SaveFn_002af3f0(u32, u8) __asm__("FUN_002af3f0");
u32 SaveFn_002af420(u32) __asm__("FUN_002af420");
void SaveFn_002af428(u32, u32) __asm__("FUN_002af428");
u32 SaveFn_002af430(u32) __asm__("FUN_002af430");
void SaveFn_002af438(u32, u32) __asm__("FUN_002af438");
u8 SaveFn_002af440(u32) __asm__("FUN_002af440");
void SaveFn_002af448(u32, s32) __asm__("FUN_002af448");
u8 SaveFn_002af450(u32) __asm__("FUN_002af450");
void SaveFn_002af458(u32, s32) __asm__("FUN_002af458");
u32 MenuPrefs_GetWidescreen(u32) __asm__("FUN_002af658");
void SaveFn_002af660(u32, u32) __asm__("FUN_002af660");
u8 SaveFn_002af678(u32) __asm__("FUN_002af678");
void SaveFn_002af680(u32, s32) __asm__("FUN_002af680");
void* SaveFn_002bc730(void*, s32) __asm__("FUN_002bc730");
void HeapFree(void*, void*) __asm__("FUN_002bc9f8");
u32 AllocMemory(s32) __asm__("FUN_002bd148");
void SaveFn_002fa538(void*, u8) __asm__("FUN_002fa538");
void SaveFn_002fa5b0(void*, u8) __asm__("FUN_002fa5b0");
void SaveFn_003cb800(void) __asm__("FUN_003cb800");
void CStreaming_MakeSpaceFor(s32) __asm__("FUN_003cc030");
void SaveFn_003cc118(void) __asm__("FUN_003cc118");
char* SaveFn_003fa868(void*) __asm__("FUN_003fa868");
void* Text_Get(u32, const void*) __asm__("FUN_003fb1a8");
u32 CText_Construct(u32) __asm__("FUN_003fb340");
s32 SaveFn_0044f1f8(void*) __asm__("FUN_0044f1f8");
void SaveFn_00452208(void*) __asm__("FUN_00452208");
void MemCpy(void*, const void*, u32) __asm__("FUN_0045ce10");
void ZeroMemory(void*, s32, u32) __asm__("FUN_0045cfb8");
void strcat(char*, const char*) __asm__("FUN_0045d14c");
void StrCpy(char*, const char*) __asm__("FUN_0045d568");
u32 StrLen(const char*) __asm__("FUN_0045d680");
void strncat(char*, const char*, u32) __asm__("FUN_0045d7c8");
s32 SaveFn_0045d980(const void*, const void*, u32) __asm__("FUN_0045d980");
void strncpy(char*, const void*, u32) __asm__("FUN_0045db48");
void FormatString(char*, const char*, ...) __asm__("FUN_0045f378");
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void SaveFn_004719a8(const char*) __asm__("FUN_004719a8");
void CRadar_Alloc(void) __asm__("FUN_00471a48");
void FrontendSource_Alloc(void) __asm__("FUN_00473e30");
u32* CMenuPrefs_GetInstance(void) __asm__("FUN_004769a0");

void* SaveFn_003ac678(s32 size) __asm__("FUN_003ac678");
void SaveFn_003ac6b0(void* ptr) __asm__("FUN_003ac6b0");
void SaveFn_003ac6d8(void* buf, u32 size) __asm__("FUN_003ac6d8");
#ifdef NON_MATCHING
void* GetSaveBuffer(void) __asm__("FUN_003ac700");
bool IsSaveBlockTag(const char* tag) __asm__("FUN_003ac800");
u32 GetSaveBlockSize(void) __asm__("FUN_003ac838");
#else
void* GetSaveBuffer(void) __asm__("FUN_003ac700");
bool IsSaveBlockTag(const char* tag) __asm__("FUN_003ac800");
u32 GetSaveBlockSize(void) __asm__("FUN_003ac838");
#define GetSaveBuffer GetSaveBuffer
#define IsSaveBlockTag IsSaveBlockTag
#define GetSaveBlockSize GetSaveBlockSize
#endif
#ifdef NON_MATCHING
void* GetSaveBlockData(void) __asm__("FUN_003ac848");
void ReadSaveDataBlock(void* dst, u32 maxSize) __asm__("FUN_003ac8c0");
void ResetSaveBuffer(void) __asm__("FUN_003ac960");
#else
void* GetSaveBlockData(void) __asm__("FUN_003ac848");
void ReadSaveDataBlock(void* dst, u32 maxSize) __asm__("FUN_003ac8c0");
void ResetSaveBuffer(void) __asm__("FUN_003ac960");
#define GetSaveBlockData GetSaveBlockData
#define ReadSaveDataBlock ReadSaveDataBlock
#define ResetSaveBuffer ResetSaveBuffer
#endif
void WriteSaveDataBlock(const char* tag, const void* data, s32 size) __asm__("FUN_003ac710");
bool ReadSaveDataBlockChecked(void* dst, u32 maxSize) __asm__("FUN_003ac858");
void SaveFn_003ac930(void) __asm__("FUN_003ac930");
void SaveSimpleVars(CSaveSimpleVars* vars) __asm__("FUN_003ac9c8");
void LoadSimpleVars(CSaveSimpleVars* vars) __asm__("FUN_003acef0");
void* CDate_Clear(u32* dt) __asm__("FUN_003ad460");
void CDate_Reset(u32* dt) __asm__("FUN_003ad480");
s32 CDate_IsEmpty(s32* dt) __asm__("FUN_003ad4a0");
s32 IsDateValid(u32* dt) __asm__("FUN_003ad4f8");
bool GetLocalDate(CDate* date) __asm__("FUN_003ad560");
s32 IsDateLater(u32* a, u32* b) __asm__("FUN_003ad668");
s32 IsDateEarlier(u32* a, u32* b) __asm__("FUN_003ad720");
#ifdef NON_MATCHING
void SetDate(CDate* date, const s8* sec, const s8* min, const s8* hour, const s8* day, const s8* month, s16 year) __asm__("FUN_003ad7e0");
void ResetSlotDates(void) __asm__("FUN_003ad818");
#else
void SetDate(s32* dt, s8* s, s8* m, s8* h, s8* d, s8* mo, s16 y) __asm__("FUN_003ad7e0");
void ResetSlotDates(void) __asm__("FUN_003ad818");
#endif
s32 SaveGameToSlot(s32 slot) __asm__("FUN_003ad850");
s32 LoadSavedGame(void) __asm__("FUN_003adae0");
#ifdef NON_MATCHING
s32 OpenSaveFile(s32* outFd, s32* outSize) __asm__("FUN_003addf8");
#else
s32 OpenSaveFile(s32* outFd, s32* outSize) __asm__("FUN_003addf8");
#endif
bool ReadFromMemCard(s32 fd, void* buf, s32 size) __asm__("FUN_003ade98");
bool SaveFn_003adee0(s32 slot) __asm__("FUN_003adee0");
void ResetCameraAfterLoad(void) __asm__("FUN_003adf68");
void SanitizeSaveName(char* name) __asm__("FUN_003adfa0");
void MakeValidSaveName(s32 slot) __asm__("FUN_003adff8");
u16* GetSlotSaveName(s32 slot) __asm__("FUN_003ae148");
s32 PopulateSlotSaveDate(s32 slot) __asm__("FUN_003ae160");
s32 CheckDataNotCorrupt(s32 slot, char* name) __asm__("FUN_003ae480");
bool RestoreForStartLoad(void) __asm__("FUN_003ae720");
#ifdef NON_MATCHING
s32 AlignSaveSize(s32 size) __asm__("FUN_003ae810");
void SetSaveHeader(const Float4* header, u32 b, u32 c) __asm__("FUN_003ae8f8");
#else
s32 AlignSaveSize(s32 size) __asm__("FUN_003ae810");
void SetSaveHeader(Float4* a, u32 b, u32 c) __asm__("FUN_003ae8f8");
#endif
s32 FindMostRecentSavedGame(void) __asm__("FUN_003ae820");
void SaveFn_003ae938(s32 a, s32 b) __asm__("FUN_003ae938");
void SaveFn_003ae970(void) __asm__("FUN_003ae970");
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void* AllocSaveBuffer(s32 size) {
    CStreaming_MakeSpaceFor(size);
    return SaveFn_002bc730(gStreamingHeap, size);
}

void FreeSaveBuffer(void* buffer) {
    HeapFree(gStreamingHeap, buffer);
}

void InitSaveBuffer(void* buffer, u32 size) {
    gSave_00489EF0 = static_cast<u8*>(buffer);
    gSave_00489EF4 = gSave_00489EF0;
    gSave_00489EF8 = gSave_00489EF0;
    gSave_00489F04 = size;
}
#else
void* SaveFn_003ac678(s32 size) {
    CStreaming_MakeSpaceFor(size);
    return SaveFn_002bc730(gStreamingHeap, size);
}
__asm__(".balign 8\n");

void SaveFn_003ac6b0(void* ptr) {
    HeapFree(gStreamingHeap, ptr);
}
__asm__(".balign 8\n");

void SaveFn_003ac6d8(void* buf, u32 size) {
    gSave_00489EF0 = (u8*)buf;
    gSave_00489EF4 = (u8*)buf;
    gSave_00489EF8 = (u8*)buf;
    gSave_00489F04 = size;
}

#endif

#ifdef NON_MATCHING
void* GetSaveBuffer(void) {
    return gSave_00489EF0;
}
#else
void* GetSaveBuffer(void) {
    return gSave_00489EF0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void WriteSaveDataBlock(const char* tag, const void* data, s32 size) {
    if (data == NULL || size == 0) {
        return;
    }

    u32 alignedSize = (u32)(size + 3) & ~3U;
    CSaveDataBlockHeader* header = (CSaveDataBlockHeader*)gSave_00489EF4;
    header->tag[0] = tag[0];
    header->tag[1] = tag[1];
    header->tag[2] = tag[2];
    header->tag[3] = tag[3];
    header->size = (u32)size;

    u8* payload = gSave_00489EF4 + sizeof(CSaveDataBlockHeader);
    ZeroMemory(payload, 0, alignedSize);
    MemCpy(payload, data, size);
    gSave_00489EF4 = payload + alignedSize;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac710);
#endif

#ifdef NON_MATCHING
bool IsSaveBlockTag(const char* tag) {
    return SaveFn_0045d980(gSave_00489EF8, tag, 4) == 0;
}
#else
bool IsSaveBlockTag(const char* tag) {
    return SaveFn_0045d980(gSave_00489EF8, tag, 4) == 0;
}
#endif
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/save", func_003AC830);

#ifdef NON_MATCHING
u32 GetSaveBlockSize(void) {
    return reinterpret_cast<CSaveDataBlockHeader*>(gSave_00489EF8)->size;
}
#else
u32 GetSaveBlockSize(void) {
    return *(u32*)(gSave_00489EF8 + 4);
}
#endif

#ifdef NON_MATCHING
void* GetSaveBlockData(void) {
    return gSave_00489EF8 + sizeof(CSaveDataBlockHeader);
}
#else
void* GetSaveBlockData(void) {
    return gSave_00489EF8 + 8;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool ReadSaveDataBlockChecked(void* dst, u32 maxSize) {
    CSaveDataBlockHeader* header = (CSaveDataBlockHeader*)gSave_00489EF8;
    u32 size = header->size;
    if (size > maxSize) {
        return false;
    }

    MemCpy(dst, gSave_00489EF8 + sizeof(CSaveDataBlockHeader), size);
    gSave_00489EF8 += size + sizeof(CSaveDataBlockHeader);
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac858);
#endif

#ifdef NON_MATCHING
void ReadSaveDataBlock(void* dst, u32 maxSize) {
    CSaveDataBlockHeader* header = (CSaveDataBlockHeader*)gSave_00489EF8;
    u32 size = header->size;
    u8* data = gSave_00489EF8 + sizeof(CSaveDataBlockHeader);
    if (maxSize < size) {
        MemCpy(dst, data, maxSize);
    } else {
        MemCpy(dst, data, size);
    }
    gSave_00489EF8 += size + sizeof(CSaveDataBlockHeader);
}
#else
void ReadSaveDataBlock(void* dst, u32 maxSize) {
    u8* p = gSave_00489EF8;
    u32 sz = *(u32*)(p + 4);
    u8* src = p + 8;
    if (maxSize < sz) {
        MemCpy(dst, src, maxSize);
    } else {
        MemCpy(dst, src, sz);
    }
    gSave_00489EF8 += sz + 8;
}
#endif

void SaveFn_003ac930(void) {
    gSave_00489EF8 += ((*(u32*)(gSave_00489EF8 + 4) + 3) & ~3U) + 8;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ResetSaveBuffer(void) {
    if (GetSaveBuffer() != NULL) {
        SaveFn_003ac6b0(GetSaveBuffer());
        gSave_00489EF0 = NULL;
        gSave_00489EF4 = NULL;
        gSave_00489EF8 = NULL;
        gSave_00489F04 = 0;
    }
    u32* pendingCount = &gSave_00489F10;
    gSave_00489F14 = 0;
    *pendingCount = 0;
}
#else
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void ResetSaveBuffer(void) {
    if (GetSaveBuffer() != NULL) {
        SaveFn_003ac6b0(GetSaveBuffer());
        gSave_00489EF0 = NULL;
        gSave_00489EF4 = NULL;
        gSave_00489EF8 = NULL;
        gSave_00489F04 = 0;
    }
    u32* f10 = &gSave_00489F10;
    gSave_00489F14 = 0;
    *f10 = 0;
}
#endif
__asm__(".balign 8\n");


#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void SaveSimpleVars(CSaveSimpleVars* vars) {
    vars->m_nVersion = 3;
    vars->m_nGameLevel = CGame_currLevel;
    vars->m_nGameArea = CGame_currArea;
    vars->m_nUnk10 = CMenuPrefs_GetInstance()[1];
    vars->m_nUnk14 = CClock_ms_nMillisecondsPerGameMinute;
    vars->m_nUnk18 = CClock_ms_nLastClockTick;
    vars->m_nClockHour = CClock::ms_nGameClockHours;
    vars->m_nClockMinute = CClock::ms_nGameClockMinutes;
    vars->m_nUnk1E = ms_nGameClockSeconds;
    vars->m_nGameTimer = gSave_00488284 + CTimer::m_snTimeInMilliseconds;
    vars->m_fTimeScale = CTimer::ms_fTimeScale;
    vars->m_fTimeStep = CTimer::ms_fTimeStep;
    vars->m_fTimeStepNonClipped = CTimer::ms_fTimeStepNonClipped;
    vars->m_fUnk30 = gSave_00489EE4;
    vars->m_nFrameCounter = CTimer::m_FrameCounter;
    vars->m_nOldWeather = OldWeatherType;
    vars->m_nNewWeather = NewWeatherType;
    vars->m_nUnk3C = gSave_004CD608;
    vars->m_nUnk40 = gSave_004CD60C;
    vars->m_fWeatherInterpolation = CWeather::InterpolationValue;
    vars->m_fCameraX = TheCamera.m_matrix.pos.x;
    vars->m_fCameraY = TheCamera.m_matrix.pos.y;
    vars->m_fCameraZ = TheCamera.m_matrix.pos.z;
    vars->m_fUnk54 = TheCamera.CarZoomIndicator;
    vars->m_fUnk58 = TheCamera.PedZoomIndicator;
    vars->m_nUnk5C = gTimeCycle->m_nExtraColour;
    vars->m_nUnk60 = gTimeCycle->m_bExtraColourOn;
    vars->m_fUnk64 = gTimeCycle->m_fExtraColourInter;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnk68 = SaveFn_002af108(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bUnk6C = SaveFn_002af138(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bSubtitles = SaveFn_002af0f8(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnk70 = SaveFn_002af118(gpMenuPrefs);
    vars->m_nUnk74 = gSave_0048653C;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnk78 = SaveFn_002af420(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnk7C = SaveFn_002af430(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nWidescreen = MenuPrefs_GetWidescreen(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nMusicVolume = SaveFn_002af310(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nSfxVolume = SaveFn_002af320(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnk8C = SaveFn_002af270(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bUnk8D = SaveFn_002af450(gpMenuPrefs);
    vars->m_nUnk_B8 = CPad::GetPad(0)->Mode;
    vars->m_nUnkBC = gSave_00487A58;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bUnkC0 = SaveFn_002af440(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_VectorAndFlag.m_Parts.m_bFlag = SaveFn_002af678(gpMenuPrefs);
    vars->m_nUnkC8 = gSave_0048A168;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bUnkCC = SaveFn_002af168(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnkD0 = SaveFn_002af3a8(gpMenuPrefs)[0];
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnkD4 = SaveFn_002af3a8(gpMenuPrefs)[1];
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_nUnk90 = (SaveFn_002af330(gpMenuPrefs) != 0);
    vars->m_nUnkC4 = bHasPlayerCheated;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bUnkD8 = SaveFn_002af3e8(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    vars->m_bUnkD9 = SaveFn_002af3d0(gpMenuPrefs);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    vars->m_VectorAndFlag.m_Float4.a = gRadar->m_vecRadarOrigin.x;
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    vars->m_VectorAndFlag.m_Float4.b = gRadar->m_vecRadarOrigin.y;
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    vars->m_VectorAndFlag.m_Float4.c = gRadar->m_vecRadarOrigin.z;
    GetLocalDate(&vars->m_Date);
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ac9c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void LoadSimpleVars(CSaveSimpleVars* vars) {
    u32 ipodData[2];
    u32 blipData[3];

    CMenuPrefs_GetInstance();
    CGame_currLevel = vars->m_nGameLevel;
    CGame_currArea = vars->m_nGameArea;
    gSave_00488284 = vars->m_nGameTimer;
    CTimer::ms_fTimeScale = vars->m_fTimeScale;
    CTimer::ms_fTimeStep = vars->m_fTimeStep;
    CTimer::ms_fTimeStepNonClipped = vars->m_fTimeStepNonClipped;
    gSave_00489EE4 = vars->m_fUnk30;
    CTimer::m_FrameCounter = vars->m_nFrameCounter;
    OldWeatherType = vars->m_nOldWeather;
    NewWeatherType = vars->m_nNewWeather;
    gSave_004CD608 = vars->m_nUnk3C;
    gSave_004CD60C = vars->m_nUnk40;
    CWeather::InterpolationValue = vars->m_fWeatherInterpolation;
    TheCamera.m_matrix.pos.x = vars->m_fCameraX;
    TheCamera.m_matrix.pos.y = vars->m_fCameraY;
    TheCamera.m_matrix.pos.z = vars->m_fCameraZ;
    TheCamera.CarZoomIndicator = vars->m_fUnk54;
    TheCamera.PedZoomIndicator = vars->m_fUnk58;
    gTimeCycle->m_nExtraColour = vars->m_nUnk5C;
    gTimeCycle->m_bExtraColourOn = vars->m_nUnk60;
    gTimeCycle->m_fExtraColourInter = vars->m_fUnk64;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af110(gpMenuPrefs, vars->m_nUnk68);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af140(gpMenuPrefs, vars->m_bUnk6C != 0);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af100(gpMenuPrefs, vars->m_bSubtitles != 0);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af120(gpMenuPrefs, static_cast<u8>(vars->m_nUnk70));
    gSave_0048653C = vars->m_nUnk74;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af428(gpMenuPrefs, vars->m_nUnk78);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af438(gpMenuPrefs, vars->m_nUnk7C);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af660(gpMenuPrefs, vars->m_nWidescreen);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    u32 x = SaveFn_002af420(gpMenuPrefs);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    u32 y = SaveFn_002af430(gpMenuPrefs);
    SaveFn_0018f1a8(x, y);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af318(gpMenuPrefs, vars->m_nMusicVolume);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af328(gpMenuPrefs, vars->m_nSfxVolume);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af278(gpMenuPrefs, vars->m_nUnk8C);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af458(gpMenuPrefs, vars->m_bUnk8D != 0);
    CPad::GetPad(0)->Mode = vars->m_nUnk_B8;
    gSave_00487A58 = vars->m_nUnkBC;
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af680(gpMenuPrefs, vars->m_VectorAndFlag.m_Parts.m_bFlag != 0);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af448(gpMenuPrefs, vars->m_bUnkC0 != 0);
    gSave_0048A168 = vars->m_nUnkC8;
    bHasPlayerCheated = vars->m_nUnkC4;
    if (vars->m_bUnkCC == 0) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        SaveFn_002af170(gpMenuPrefs, 0);
    } else {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        ipodData[0] = vars->m_nUnkD0;
        ipodData[1] = vars->m_nUnkD4;
        SaveFn_002af3b0(gpMenuPrefs, ipodData);
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        blipData[0] = vars->m_nUnkD0;
        u32 prefs = gpMenuPrefs;
        blipData[1] = vars->m_nUnkD4;
        blipData[2] = 0;
        if (gRadar == NULL) {
            CRadar_Alloc();
        }
        SaveFn_002af130(prefs, SaveFn_00115030(gRadarRaw, blipData));
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (SaveFn_002af128(gpMenuPrefs) != 0) {
            if (gpMenuPrefs == 0) {
                MenuPrefs_Initialise();
            }
            SaveFn_002af170(gpMenuPrefs, 1);
        }
    }
    if (vars->m_nUnk90 != 0 && gpFrontendSource == 0) {
        FrontendSource_Alloc();
    }
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af338(gpMenuPrefs, 0);
    if (gpFrontendSource == 0) {
        FrontendSource_Alloc();
    }
    SaveFn_00228700(vars->m_nUnk14);
    SaveFn_00228750(vars->m_nClockHour, vars->m_nClockMinute);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af3f0(gpMenuPrefs, vars->m_bUnkD8);
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    SaveFn_002af3e0(gpMenuPrefs, vars->m_bUnkD9);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    gRadar->m_vecRadarOrigin.x = vars->m_VectorAndFlag.m_Float4.a;
    gRadar->m_vecRadarOrigin.y = vars->m_VectorAndFlag.m_Float4.b;
    gRadar->m_vecRadarOrigin.z = vars->m_VectorAndFlag.m_Float4.c;
    gRadar->m_vecRadarOrigin.pad = vars->m_VectorAndFlag.m_Float4.d;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003acef0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CDate* CDate_Clear(CDate* date) __asm__("FUN_003ad460");
CDate* CDate_Clear(CDate* date) {
    date->m_nSecond = 0;
    date->m_nMinute = 0;
    date->m_nHour = 0;
    date->m_nDay = 0;
    date->m_nMonth = 0;
    date->m_nYear = 0;
    return date;
}

void CDate_Reset(CDate* date) __asm__("FUN_003ad480");
void CDate_Reset(CDate* date) {
    date->m_nSecond = 0;
    date->m_nMinute = 0;
    date->m_nHour = 0;
    date->m_nDay = 0;
    date->m_nMonth = 0;
    date->m_nYear = 0;
}

bool CDate_IsEmpty(const CDate* date) __asm__("FUN_003ad4a0");
bool CDate_IsEmpty(const CDate* date) {
    return date->m_nSecond == 0 && date->m_nMinute == 0 && date->m_nHour == 0 &&
           date->m_nDay == 0 && date->m_nMonth == 0 && date->m_nYear == 0;
}
#else
void* CDate_Clear(u32* dt) {
    dt[0] = 0;
    dt[1] = 0;
    dt[2] = 0;
    dt[3] = 0;
    dt[4] = 0;
    dt[5] = 0;
    return dt;
}

void CDate_Reset(u32* dt) {
    dt[0] = 0;
    dt[1] = 0;
    dt[2] = 0;
    dt[3] = 0;
    dt[4] = 0;
    dt[5] = 0;
}

s32 CDate_IsEmpty(s32* dt) {
    if (dt[0] == 0 && dt[1] == 0 && dt[2] == 0 && dt[3] == 0 && dt[4] == 0 && dt[5] == 0) {
        return 1;
    }
    return 0;
}

#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 IsDateValid(const CDate* date) __asm__("FUN_003ad4f8");
s32 IsDateValid(const CDate* date) {
    u32 sec = date->m_nSecond, min = date->m_nMinute, hour = date->m_nHour;
    u32 day = date->m_nDay, mon = date->m_nMonth;
    return sec < 60 && min < 60 && hour < 24 && day != 0 && day < 32 && mon != 0 && mon < 13;
}
#else
s32 IsDateValid(u32* dt) {
    if (dt[0] < 60 && dt[1] < 60 && dt[2] < 24 && dt[3] != 0 && dt[3] < 32 && dt[4] != 0 && dt[4] < 13) {
        return 1;
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool GetLocalDate(CDate* date) {
    s8 sec, min, hour, day, mon;
    s16 year;
    u8 clk[8];

    if (SaveFn_0044f1f8(clk) == 0) {
        return false;
    }
    SaveFn_00452208(clk);
    sec = (clk[1] >> 4) * 10 + (clk[1] & 0xF);
    min = (clk[2] >> 4) * 10 + (clk[2] & 0xF);
    hour = (clk[3] >> 4) * 10 + (clk[3] & 0xF);
    day = (clk[5] >> 4) * 10 + (clk[5] & 0xF);
    mon = (clk[6] >> 4) * 10 + (clk[6] & 0xF);
    year = (clk[7] & 0xF) + (clk[7] >> 4) * 10 + 2000;
    SetDate(date, &sec, &min, &hour, &day, &mon, year);
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad560);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 IsDateLater(const CDate* a, const CDate* b) __asm__("FUN_003ad668");
s32 IsDateLater(const CDate* a, const CDate* b) {
    if (static_cast<u32>(a->m_nYear) > static_cast<u32>(b->m_nYear)) return 1;
    if (a->m_nYear != b->m_nYear) return 0;
    if (static_cast<u32>(a->m_nMonth) > static_cast<u32>(b->m_nMonth)) return 1;
    if (a->m_nMonth != b->m_nMonth) return 0;
    if (static_cast<u32>(a->m_nDay) > static_cast<u32>(b->m_nDay)) return 1;
    if (a->m_nDay != b->m_nDay) return 0;
    if (static_cast<u32>(a->m_nHour) > static_cast<u32>(b->m_nHour)) return 1;
    if (a->m_nHour != b->m_nHour) return 0;
    if (static_cast<u32>(a->m_nMinute) > static_cast<u32>(b->m_nMinute)) return 1;
    if (a->m_nMinute != b->m_nMinute) return 0;
    return static_cast<u32>(a->m_nSecond) > static_cast<u32>(b->m_nSecond);
}
#else
s32 IsDateLater(u32* a, u32* b) {
    if (a[5] > b[5]) return 1;
    if (a[5] == b[5]) {
        if (a[4] > b[4]) return 1;
        if (a[4] == b[4]) {
            if (a[3] > b[3]) return 1;
            if (a[3] == b[3]) {
                if (a[2] > b[2]) return 1;
                if (a[2] == b[2]) {
                    if (a[1] > b[1]) return 1;
                    if (a[1] == b[1] && a[0] > b[0]) return 1;
                }
            }
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 IsDateEarlier(const CDate* a, const CDate* b) __asm__("FUN_003ad720");
s32 IsDateEarlier(const CDate* a, const CDate* b) {
    if (static_cast<u32>(a->m_nYear) < static_cast<u32>(b->m_nYear)) return 1;
    if (a->m_nYear != b->m_nYear) return 0;
    if (static_cast<u32>(a->m_nMonth) < static_cast<u32>(b->m_nMonth)) return 1;
    if (a->m_nMonth != b->m_nMonth) return 0;
    if (static_cast<u32>(a->m_nDay) < static_cast<u32>(b->m_nDay)) return 1;
    if (a->m_nDay != b->m_nDay) return 0;
    if (static_cast<u32>(a->m_nHour) < static_cast<u32>(b->m_nHour)) return 1;
    if (a->m_nHour != b->m_nHour) return 0;
    if (static_cast<u32>(a->m_nMinute) < static_cast<u32>(b->m_nMinute)) return 1;
    if (a->m_nMinute != b->m_nMinute) return 0;
    return static_cast<u32>(a->m_nSecond) < static_cast<u32>(b->m_nSecond);
}
#else
s32 IsDateEarlier(u32* a, u32* b) {
    if (a[5] < b[5]) return 1;
    if (a[5] == b[5]) {
        if (a[4] < b[4]) return 1;
        if (a[4] == b[4]) {
            if (a[3] < b[3]) return 1;
            if (a[3] == b[3]) {
                if (a[2] < b[2]) return 1;
                if (a[2] == b[2]) {
                    if (a[1] < b[1]) return 1;
                    if (a[1] == b[1] && a[0] < b[0]) return 1;
                }
            }
        }
    }
    return 0;
}
#endif
__asm__(".balign 8\n\tnop\n\tnop\n");

#ifdef NON_MATCHING
void SetDate(CDate* date, const s8* sec, const s8* min, const s8* hour, const s8* day, const s8* month, s16 year) {
    date->m_nSecond = *sec;
    date->m_nMinute = *min;
    date->m_nHour = *hour;
    date->m_nDay = *day;
    date->m_nMonth = *month;
    date->m_nYear = year;
}

void ResetSlotDates(void) {
    for (s32 i = 0; i <= 8; i++) {
        gSave_0070F2D8[i] = static_cast<u32>(-1);
    }
}
#else
void SetDate(s32* dt, s8* s, s8* m, s8* h, s8* d, s8* mo, s16 y) {
    dt[0] = *s;
    dt[1] = *m;
    dt[2] = *h;
    dt[3] = *d;
    dt[4] = *mo;
    dt[5] = y;
}

void ResetSlotDates(void) {
    for (s32 i = 0; i <= 8; i++) {
        gSave_0070F2D8[i] = (u32)-1;
    }
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 SaveGameToSlot(s32 slot) {
    u32 scriptSize = 0;
    u32 garageSize = 0;
    u32 statsSize = 0;
    u32 pedTypeSize = 0;
    CSaveSimpleVars simpleVars;
    u32 checksum = 0;

    void* tmpBuf = SaveFn_003ac678(0x18000);
    ResetSaveBuffer();
    void* workBuf = SaveFn_003ac678(0x18000);
    SaveFn_003ac6d8(workBuf, 0x18000);
    CDate_Clear((u32*)&simpleVars.m_Date);
    SaveSimpleVars(&simpleVars);
    WriteSaveDataBlock(gSave_004BC418, &simpleVars, 0x104);

    SaveFn_00259f70(tmpBuf, &scriptSize);
    WriteSaveDataBlock(gSave_004BC420, tmpBuf, scriptSize);

    SaveFn_0025e008(tmpBuf, &garageSize);
    WriteSaveDataBlock(gSave_004BC428, tmpBuf, garageSize);

    SaveFn_00249080(gPlayers + (u32)PlayerInFocus * 100, tmpBuf, &statsSize);
    WriteSaveDataBlock(gSave_004BC430, tmpBuf, statsSize);

    SaveFn_0028e980(tmpBuf, &pedTypeSize);
    WriteSaveDataBlock(gSave_004BC438, tmpBuf, pedTypeSize);

    if (gRadarRaw == 0) {
        CRadar_Alloc();
    }
    SaveFn_001181a8(gRadarRaw, tmpBuf, &pedTypeSize);
    WriteSaveDataBlock(gSave_004BC440, tmpBuf, pedTypeSize);

    checksum = 0;
    SaveFn_00275b70(&TheMemoryCard, slot, GetSaveBuffer(), AlignSaveSize(0x17FFC));
    if (gSave_005104D4 == 0x1B) {
        u8* p = (u8*)GetSaveBuffer();
        u8* base = (u8*)GetSaveBuffer();
        s32 size = (s32)AlignSaveSize(0x17FFC);
        while (p - base < size) {
            checksum += *p++;
        }

        SaveFn_00275b70(&TheMemoryCard, slot, &checksum, 4);
        if (gSave_005104D4 == 0x1B) {
            SaveFn_00285070();
            if (tmpBuf != NULL) {
                SaveFn_003ac6b0(tmpBuf);
            }
            ResetSaveBuffer();
            return 1;
        }
    }

    if (tmpBuf != NULL) {
        SaveFn_003ac6b0(tmpBuf);
    }
    ResetSaveBuffer();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ad850);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003ADAD8);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 LoadSavedGame(void) {
    CSaveSimpleVars simpleVars;
    s32 fd = 0;
    s32 fileSize = 0;

    gSave_0070F050 = 0;
    CMenuPrefs_GetInstance();
    SaveFn_00287198();
    if (OpenSaveFile(&fd, &fileSize) != 0) {
        CStreaming_MakeSpaceFor(0x18000);
        void* buf = SaveFn_002bc730(gStreamingHeap, 0x18000);
        SaveFn_003ac6d8(buf, 0x18000);
        SaveFn_002759e8(&TheMemoryCard, fd, GetSaveBuffer(), 0x18000);
        if (gSave_005104D4 == 0x1B) {
            CDate_Clear(reinterpret_cast<u32*>(&simpleVars.m_Date));
            if (IsSaveBlockTag(gSave_004BC418)) {
                ReadSaveDataBlock(&simpleVars, sizeof(simpleVars));
                if (IsSaveBlockTag(gSave_004BC420)) {
                    void* p = GetSaveBlockData();
                    u32 sz = GetSaveBlockSize();
                    if (SaveFn_0025a348(p, sz) != 0) {
                        SaveFn_003ac930();
                        LoadSimpleVars(&simpleVars);
                        if (IsSaveBlockTag(gSave_004BC428)) {
                            p = GetSaveBlockData();
                            sz = GetSaveBlockSize();
                            SaveFn_0025e2e8(p, sz);
                            SaveFn_003ac930();
                            SaveFn_00181b78();
                            SaveFn_00133398();
                            if (IsSaveBlockTag(gSave_004BC448)) {
                                u32 idx = PlayerInFocus;
                                p = GetSaveBlockData();
                                sz = GetSaveBlockSize();
                                SaveFn_002493b0(gPlayers + idx * 100, p, sz);
                                SaveFn_003ac930();
                                if (IsSaveBlockTag(gSave_004BC450)) {
                                    p = GetSaveBlockData();
                                    sz = GetSaveBlockSize();
                                    SaveFn_0028fab8(p, sz);
                                    SaveFn_003ac930();
                                    if (IsSaveBlockTag(gSave_004BC458)) {
                                        if (gRadarRaw == 0) {
                                            CRadar_Alloc();
                                        }
                                        u32 mgr = gRadarRaw;
                                        p = GetSaveBlockData();
                                        sz = GetSaveBlockSize();
                                        SaveFn_00118288(mgr, p, sz);
                                        SaveFn_003ac930();
                                        SaveFn_003cb800();
                                        if (gpMenuPrefs == 0) {
                                            MenuPrefs_Initialise();
                                        }
                                        SaveFn_002fa5b0(DMAudio, static_cast<u8>(SaveFn_002af310(gpMenuPrefs)));
                                        if (gpMenuPrefs == 0) {
                                            MenuPrefs_Initialise();
                                        }
                                        SaveFn_002fa538(DMAudio, static_cast<u8>(SaveFn_002af320(gpMenuPrefs)));
                                        SaveFn_00275890(&TheMemoryCard, fd);
                                        ResetSaveBuffer();
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ResetSaveBuffer();
        } else {
            SaveFn_00275890(&TheMemoryCard, fd);
            ResetSaveBuffer();
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adae0);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003ADDF0);

#ifdef NON_MATCHING
s32 OpenSaveFile(s32* outFd, s32* outSize) {
    SaveFn_002751d8(&TheMemoryCard, gSave_00510514, gSave_00510554 + gSave_00510514 * 0x4C0);
    if (gSave_005104D4 != 0x1B) {
        return 0;
    }
    *outFd = SaveFn_00275918(&TheMemoryCard, gSave_00510514, gSave_0070F298, 1);
    if (gSave_005104D4 != 0x1B) {
        SaveFn_00275890(&TheMemoryCard, *outFd);
        return 0;
    }
    return 1;
}
#else
s32 OpenSaveFile(s32* outFd, s32* outSize) {
    SaveFn_002751d8(&TheMemoryCard, gSave_00510514, gSave_00510554 + gSave_00510514 * 0x4C0);
    if (gSave_005104D4 != 0x1B) {
        return 0;
    }
    *outFd = SaveFn_00275918(&TheMemoryCard, gSave_00510514, gSave_0070F298, 1);
    if (gSave_005104D4 != 0x1B) {
        SaveFn_00275890(&TheMemoryCard, *outFd);
        return 0;
    }
    return 1;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
bool ReadFromMemCard(s32 fd, void* buf, s32 size) {
    SaveFn_002759e8(&TheMemoryCard, fd, buf, size);
    return gSave_005104D4 == 0x1B;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ade98);
#endif

bool SaveFn_003adee0(s32 slot) {
    StrCpy(gSave_0070F298, SaveFn_003fa868(gSave_0070F0B8 + slot * 0x1E));
    if (CheckDataNotCorrupt(slot, gSave_0070F298) != 0) {
        SaveFn_003cc118();
        return true;
    }
    return false;
}
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/save", func_003ADF58);

struct SaveCameraView {
    u8 pad0[0xC68];
    f32 currentAngle;
    u8 pad1[0x64];
    f32 targetAngle;
};

#ifdef NON_MATCHING
void ResetCameraAfterLoad(void) {
    SaveFn_0024d5b8(0x168);
    SaveCameraView* camera = reinterpret_cast<SaveCameraView*>(FindPlayerPed());
    camera->targetAngle = camera->currentAngle;
    SaveFn_00188a20(MusicManager);
}

void SanitizeSaveName(char* name) {
    for (; *name != '\0' && *name != '\n'; name++) {
        if (*name == '?') {
            *name = ' ';
        }
    }
}
#else
void ResetCameraAfterLoad(void) {
    SaveFn_0024d5b8(0x168);
    s32 p = FindPlayerPed();
    *(f32*)(p + 0xCD0) = *(f32*)(p + 0xC68);
    SaveFn_00188a20(MusicManager);
}

void SanitizeSaveName(char* str) {
    while (*str != '\0' && *str != '\n') {
        if (*str == '?') {
            *str = ' ';
        }
        str++;
    }
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void MakeValidSaveName(s32 slot) {
    char missionName[112];

    gSave_0070F058[0] = '\0';
    FormatString(gSave_0070F058, gSave_004BC460, slot + 1);
    if (gSave_004CD1C0[0] == '\0') {
        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        StrCpy(missionName, SaveFn_003fa868(Text_Get(gTextObject, gSave_004BC470)));
        strncat(gSave_0070F059, missionName, 0x15);
    } else {
        if (gTextObject == 0) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        StrCpy(missionName, SaveFn_003fa868(Text_Get(gTextObject, gSave_004CD1C0)));
        strncat(gSave_0070F059, missionName, 0x15);
        if (StrLen(missionName) > 0x15) {
            strncat(gSave_0070F059, gSave_004BC468, 3);
        }
    }
    SanitizeSaveName(gSave_0070F058);
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003adff8);
#endif

#ifdef NON_MATCHING
u16* GetSlotSaveName(s32 slot) {
    return gSave_0070F0B8 + slot * 0x1E;
}
#else
u16* GetSlotSaveName(s32 slot) {
    return gSave_0070F0B8 + slot * 0x1E;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 PopulateSlotSaveDate(s32 slot) {
    char path[112];
    char name[112];
    CSaveSimpleVars simpleVars;
    CDate defaultDate;
    s8 sec, min, hour, day, mon;

    CDate_Clear(reinterpret_cast<u32*>(&simpleVars.m_Date));
    CDate_Clear(reinterpret_cast<u32*>(&defaultDate));
    sec = 0;
    min = 0;
    hour = 0;
    day = 1;
    mon = 1;
    SetDate(&defaultDate, &sec, &min, &hour, &day, &mon, 2000);
    SaveFn_00274eb0(&TheMemoryCard, gSave_00510514, 0, 0, 1, 1);
    s32 res = gSave_005104D4;
    if (gSave_005104D4 == 0x1B) {
        ResetSaveBuffer();
        CDate_Reset(reinterpret_cast<u32*>(gSave_00510940 + slot * 0x18 + gSave_00510514 * 0x4C0));
        StrCpy(name, SaveFn_003fa868(gSave_0070F0B8 + slot * 0x1E));
        strncpy(path, gSave_00510554 + gSave_00510514 * 0x4C0, 99);
        strncat(path, gSave_004BC478, 99);
        strcat(path, name);
        s32 fd = SaveFn_00275918(&TheMemoryCard, gSave_00510514, path, 1);
        if (gSave_005104D4 == 0x1B) {
            CStreaming_MakeSpaceFor(0x10C);
            void* buf = SaveFn_002bc730(gStreamingHeap, 0x10C);
            SaveFn_003ac6d8(buf, 0x10C);
            SaveFn_002759e8(&TheMemoryCard, fd, GetSaveBuffer(), 0x10C);
            if (gSave_005104D4 == 0x1B) {
                IsSaveBlockTag(gSave_004BC418);
                if (ReadSaveDataBlockChecked(&simpleVars, sizeof(simpleVars))) {
                    CDate* slotDate = reinterpret_cast<CDate*>(
                        gSave_00510940 + gSave_00510514 * 0x4C0 + slot * 0x18);
                    if (CDate_IsEmpty(reinterpret_cast<s32*>(&simpleVars.m_Date)) == 0 &&
                        IsDateValid(&simpleVars.m_Date) != 0) {
                        *slotDate = simpleVars.m_Date;
                    } else {
                        *slotDate = defaultDate;
                    }
                    ResetSaveBuffer();
                    SaveFn_00275890(&TheMemoryCard, fd);
                    res = 0x1B;
                } else {
                    SaveFn_00275890(&TheMemoryCard, fd);
                    ResetSaveBuffer();
                    SaveFn_004719a8(gSave_004BC480);
                    res = gSave_005104D4;
                }
            } else {
                SaveFn_00275890(&TheMemoryCard, fd);
                ResetSaveBuffer();
                res = gSave_005104D4;
            }
        } else {
            SaveFn_00275890(&TheMemoryCard, fd);
            res = gSave_005104D4;
        }
    }
    return res;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae160);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CheckDataNotCorrupt(s32 slot, char* name) {
    char path[128];
    u32 version = 0;
    u32 fileChecksum = 0;
    u32 bytesRead = 0;

    gSave_0070F050 = 0;
    CStreaming_MakeSpaceFor(0x18000);
    u8* buf = static_cast<u8*>(SaveFn_002bc730(gStreamingHeap, 0x18000));
    strncpy(path, gSave_00510554 + gSave_00510514 * 0x4C0, 99);
    strncat(path, gSave_004BC478, 99);
    strcat(path, name);
    SaveFn_002751d8(&TheMemoryCard, gSave_00510514, gSave_00510554 + gSave_00510514 * 0x4C0);
    if (gSave_005104D4 == 0x1B) {
        s32 fd = SaveFn_00275918(&TheMemoryCard, gSave_00510514, path, 1);
        if (gSave_005104D4 == 0x1B) {
            StrCpy(name, path);
            s32 block = 0;
            do {
                u32 chunkSize = AlignSaveSize(0x17FFC);
                if (!ReadFromMemCard(fd, buf, chunkSize)) {
                    HeapFree(gStreamingHeap, buf);
                    goto close_fail;
                }
                for (u8* p = buf; p - buf < static_cast<s32>(AlignSaveSize(0x17FFC)); p++) {
                    bytesRead++;
                    gSave_0070F050 += *p;
                }
                if (block == 0) {
                    __builtin_memcpy(&version, buf + 0x34, sizeof(version));
                }
                block++;
            } while (0x18000U - bytesRead > 4 && block < 8);
            HeapFree(gStreamingHeap, buf);
            if (!ReadFromMemCard(fd, &fileChecksum, 4)) {
close_fail:
                SaveFn_00275890(&TheMemoryCard, fd);
            } else {
                if (SaveFn_00275890(&TheMemoryCard, fd) != 0) {
                    if (gSave_0070F050 == fileChecksum) {
                        gSave_00489F20 = version;
                        return 1;
                    }
                    return 0;
                }
            }
        } else if (buf != NULL) {
            HeapFree(gStreamingHeap, buf);
            return 0;
        }
    } else if (buf != NULL) {
        HeapFree(gStreamingHeap, buf);
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae480);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3
bool RestoreForStartLoad(void) {
    u8 buf[999];
    s32 fd = SaveFn_00275918(&TheMemoryCard, gSave_00510514, gSave_0070F298, 1);
    s32 status = gSave_005104D4;
    if (status != 0x1B)
        return false;
    SaveFn_002759e8(&TheMemoryCard, fd, buf, 999);
    if (gSave_005104D4 != status)
        return false;
    __builtin_memcpy(&TheCamera_m_matrix_pos_x[0], buf + 0x3C, sizeof(f32));
    __builtin_memcpy(&TheCamera_m_matrix_pos_x[1], buf + 0x40, sizeof(f32));
    __builtin_memcpy(&CGame_currLevel, buf + 0x38, sizeof(u32));
    __builtin_memcpy(&TheCamera_m_matrix_pos_x[2], buf + 0x44, sizeof(f32));
    SaveFn_00275890(&TheMemoryCard, fd);
    return gSave_005104D4 == 0x1B;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae720);
#endif

#ifdef NON_MATCHING
s32 AlignSaveSize(s32 size) {
    return (size + 3) & -4;
}
#else
s32 AlignSaveSize(s32 size) {
    return (size + 3) & -4;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FindMostRecentSavedGame(void) {
    if (SaveFn_00274cf0(&TheMemoryCard, 0) == 0x1B &&
        SaveFn_002751d8(&TheMemoryCard, 0, gSave_00510554) != 0 &&
        SaveFn_002762a8(&TheMemoryCard, 0, gSave_0070F2B8) == 1 &&
        CheckDataNotCorrupt(0, gSave_0070F2B8) == 1) {
        b_FoundRecentSavedGameWantToLoad = 1;
        StrCpy(gSave_0070F298, gSave_0070F2B8);
        CGame_currLevel = SaveFn_002767f0(&TheMemoryCard);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/save", FUN_003ae820);
#endif

INCLUDE_ASM("asm/nonmatchings/save", func_003AE8F0);

#ifdef NON_MATCHING
void SetSaveHeader(const Float4* header, u32 b, u32 c) {
    gSave_0070EE40.a = header->a;
    gSave_0070EE40.b = header->b;
    gSave_0070EE40.c = header->c;
    gSave_0070EE40.d = header->d;
    gSave_00489EFC = b;
    gSave_00489F00 = c;
}
#else
void SetSaveHeader(Float4* a, u32 b, u32 c) {
    gSave_0070EE40.a = a->a;
    gSave_0070EE40.b = a->b;
    gSave_0070EE40.c = a->c;
    gSave_0070EE40.d = a->d;
    gSave_00489EFC = b;
    gSave_00489F00 = c;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void ClearSaveSlotInfo(bool doClear, s32 slot) {
    if (slot == 0xFFFF && doClear) {
        ZeroMemory(gSave_0070EE50, 0, 0x1C);
    }
}

void ClearAllSaveSlotInfo(void) {
    ClearSaveSlotInfo(true, 0xFFFF);
}
#else
void SaveFn_003ae938(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        ZeroMemory(gSave_0070EE50, 0, 0x1C);
    }
}
__asm__(".balign 8\n");

void SaveFn_003ae970(void) {
    SaveFn_003ae938(1, 0xFFFF);
}
#endif
