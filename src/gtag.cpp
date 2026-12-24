#include "CGTag.h"

#ifdef NON_MATCHING

extern "C" {
    extern void* gGtagBuffer __asm__("D_00488788");
    extern s32 gIsReloading __asm__("D_0048A66C");
    extern u8 gGameDtzPath[] __asm__("D_004B8060");

    extern void* gThePaths __asm__("D_00487490");
    extern void* gModelInfo __asm__("D_00481960");
    extern void* gAnimGroups __asm__("D_004860E0");
    extern void* ms_pBuildingPool __asm__("D_00487A9C");
    extern void* gTreadablePool __asm__("D_00487AA0");
    extern void* gDummyPool __asm__("D_00487AAC");
    extern void* gEntryInfoNodePool __asm__("D_00487A90");
    extern void* gPtrNodePool __asm__("D_00487A8C");
    extern void* gColStore __asm__("D_004CD590");
    extern void* gStreamingInfo __asm__("D_0048A9A0");
    extern void* TheZones __asm__("D_00488C60");
    extern void* gWorldSectors __asm__("D_00486464");
    extern void* gWorldLists __asm__("D_0048646C");
    extern void* gpModelIndices __asm__("D_0048A040");
    extern void* gWeaponModels __asm__("D_00486560");
    extern void* gObjectData __asm__("D_00488054");
    extern void* gAnimManager __asm__("D_0048F048");
    extern void* gPedTypeMgr __asm__("D_0048F04C");
    extern void* gPlayerSkinMgr __asm__("D_0048FF48");
    extern void* gWeatherTable __asm__("D_0048A118");
    extern void* gWaterLevels __asm__("D_004CD594");
    extern GtagTimeCycleBlock* gTimeCycle __asm__("D_00486838");
    extern void* gCarGroups __asm__("D_00488014");
    extern void* gParticleData __asm__("D_0070F318");
    extern void* TheHud __asm__("D_0048F374");
    extern void* gGameState __asm__("D_0048F820");
    extern void* gRadar __asm__("D_0048F548");

    void* GetMainHeap(void) __asm__("FUN_002bb658");
    void* HeapAlloc(void* heap, s32 size) __asm__("FUN_002bc730");
    void HeapFree(void* heap, void* ptr) __asm__("FUN_002bc9f8");
    void* FileOpen(void* path) __asm__("FUN_002206f0");
    s32 FileGetSize(void* file) __asm__("FUN_00220750");
    s32 FileRead(void* file, void* dst, s32 size) __asm__("FUN_00220778");
    void FileClose(void* file) __asm__("FUN_00220710");
    void ZlibInflate(void* dst, void* src, s32 size, s32 arg) __asm__("FUN_0021fa38");
    void* RelocateAndInitResourceChunk(void* hdr, void* buf, s32 flag) __asm__("FUN_00324a50");

    void CModelInfo_Load2dEffects(void* count, void* effects) __asm__("FUN_001a7d50");
    void CPlaceable_LoadData(void* dataA, void* dataB) __asm__("FUN_003a5e50");
    void CMissionAudio_Init(void* data, void* pool) __asm__("FUN_0010d580");
    void CRenderer_InitData(void* data) __asm__("FUN_00396128");
    void CStreaming_Init(void* data) __asm__("FUN_003cb7e0");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    void CAnimManager_Init(void* mgr, void* data) __asm__("FUN_00224d80");
    void CAudioManager_InitData(void* data) __asm__("FUN_00305ff8");
    void CCarGenerator_InitA(void* data) __asm__("FUN_003da438");
    void CCarGenerator_InitB(void* data) __asm__("FUN_003da460");
    void CPedType_Alloc(void) __asm__("FUN_0046ff70");
    void CPedType_Init(void* mgr, void* data) __asm__("FUN_003297a8");
    void CPlayerSkin_Alloc(void) __asm__("FUN_00475fa0");
    void CPlayerSkin_Init(void* mgr, void* data) __asm__("FUN_001b5150");
    void CCullZones_Init(void* count, void* zones) __asm__("FUN_0040cdf8");
    void CText_Init(void* keys, void* data) __asm__("FUN_003fba58");
    void CStuntJumps_Init(s32 unused, void* data) __asm__("FUN_0026e998");
    void CWeaponInfo_LoadWeaponData(void* data) __asm__("FUN_00407110");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_Init(void* hud, void* data) __asm__("FUN_0031bd98");
    void CSpecialFX_Init(void* data) __asm__("FUN_0016bf08");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CGameState_Init(void* state, void* data) __asm__("FUN_00280138");
    void CModelInfo_Load(void* count, void* modelInfos) __asm__("FUN_001a8198");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void CRadar_Init(void* radar, void* data) __asm__("FUN_00110a88");
    void CEscalators_Init(void* data, void* count) __asm__("FUN_00246840");
    void CPlaneManager_Init(void* data) __asm__("FUN_0022d088");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void CMenuManager_Init(void* mgr, void* data) __asm__("FUN_003b68f8");
    void CFont_InitA(void* data) __asm__("FUN_003f4240");
    void CFont_InitB(void* data) __asm__("FUN_003f4260");
    void CFont_InitC(void* data) __asm__("FUN_003f3a80");
}

s32 CGTag::Load(void) {
    GtagHeader hdr;
    void* buf = HeapAlloc(GetMainHeap(), GTAG_BUFFER_SIZE);
    gGtagBuffer = buf;

    void* file = FileOpen(gGameDtzPath);
    s32 fileSize = FileGetSize(file);
    void* compressedDst = (u8*)buf - (((fileSize + 0xF) & ~0xF) - GTAG_BUFFER_SIZE);
    FileRead(file, compressedDst, FileGetSize(file));
    FileClose(file);
    ZlibInflate(buf, compressedDst, GTAG_BUFFER_SIZE, 0);

    hdr.magic = GTAG_MAGIC;
    hdr.version = GTAG_VERSION;
    void** table = (void**)RelocateAndInitResourceChunk(&hdr, buf, gIsReloading == 0);
    hdr.data = table;
    if (table == NULL) {
        return 0;
    }

    gThePaths = table[GTAG_PATHS];
    gModelInfo = table[GTAG_MODEL_INFO];
    gAnimGroups = table[GTAG_ANIM_GROUPS];
    ms_pBuildingPool = table[GTAG_BUILDING_POOL];
    gTreadablePool = table[GTAG_TREADABLE_POOL];
    gDummyPool = table[GTAG_DUMMY_POOL];
    gEntryInfoNodePool = table[GTAG_ENTRY_INFO_NODE_POOL];
    gPtrNodePool = table[GTAG_PTR_NODE_POOL];
    gColStore = table[GTAG_COL_STORE];
    gStreamingInfo = table[GTAG_STREAMING_INFO];
    TheZones = table[GTAG_THE_ZONES];
    gWorldSectors = table[GTAG_WORLD_SECTORS];
    gWorldLists = table[GTAG_WORLD_LISTS];

    CModelInfo_Load2dEffects(table[GTAG_2D_EFFECTS_COUNT], table[GTAG_2D_EFFECTS]);
    gpModelIndices = table[GTAG_SPECIAL_MODELS];
    CPlaceable_LoadData(table[GTAG_MODEL_DATA_A], table[GTAG_MODEL_DATA_B]);
    gWeaponModels = table[GTAG_WEAPON_MODELS];
    CMissionAudio_Init(table[GTAG_AUDIO_DATA], table[GTAG_AUDIO_POOL]);
    gObjectData = table[GTAG_OBJECT_DATA];
    CRenderer_InitData(table[GTAG_RENDER_DATA]);

    if (gIsReloading == 0) {
        CStreaming_Init(table[GTAG_STREAMING]);
    }
    if (gAnimManager == NULL) {
        CAnimManager_Alloc();
    }
    CAnimManager_Init(gAnimManager, table[GTAG_ANIM_MANAGER]);
    CAudioManager_InitData(table[GTAG_AUDIO_MGR]);
    CCarGenerator_InitA(table[GTAG_CARGEN_A]);
    CCarGenerator_InitB(table[GTAG_CARGEN_B]);
    if (gPedTypeMgr == NULL) {
        CPedType_Alloc();
    }
    CPedType_Init(gPedTypeMgr, table[GTAG_PED_TYPES]);
    if (gPlayerSkinMgr == NULL) {
        CPlayerSkin_Alloc();
    }
    CPlayerSkin_Init(gPlayerSkinMgr, table[GTAG_PLAYER_SKINS]);
    CCullZones_Init(table[GTAG_CULL_ZONES_COUNT], table[GTAG_CULL_ZONES]);
    CText_Init(table[GTAG_TEXT_KEYS], table[GTAG_TEXT_DATA]);
    if (gIsReloading == 0) {
        CStuntJumps_Init(0, table[GTAG_STUNT_JUMPS]);
    }
    gWeatherTable = table[GTAG_WEATHER_TABLE];
    gWaterLevels = table[GTAG_WATER_LEVELS];

    *gTimeCycle = *(GtagTimeCycleBlock*)table[GTAG_TIMECYCLE];

    gCarGroups = table[GTAG_CAR_GROUPS];
    gParticleData = table[GTAG_PARTICLE_DATA];
    CWeaponInfo_LoadWeaponData(table[GTAG_WEAPON_INFO]);
    if (gIsReloading == 0) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        CHud_Init(TheHud, table[GTAG_HUD]);
    }
    CSpecialFX_Init(table[GTAG_SPECIAL_FX]);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    CGameState_Init(gGameState, table[GTAG_GAME_STATE]);
    CModelInfo_Load(table[GTAG_MODEL_INFOS_COUNT], table[GTAG_MODEL_INFOS]);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_Init(gRadar, table[GTAG_RADAR]);
    CEscalators_Init(table[GTAG_ESCALATORS], table[GTAG_ESCALATORS_COUNT]);
    if (gIsReloading == 0) {
        CPlaneManager_Init(table[GTAG_PLANE_MANAGER]);
    }
    CMenuManager_Init(CMenuManager_GetInstance(), table[GTAG_MENU_MANAGER]);
    CFont_InitA(table[GTAG_FONT_A]);
    CFont_InitB(table[GTAG_FONT_B]);
    CFont_InitC(table[GTAG_FONT_C]);
    return 1;
}

s32 CGTag::Unload(void) {
    void* buf = gGtagBuffer;
    if (buf == NULL) {
        return 0;
    }
    HeapFree(GetMainHeap(), buf);
    gGtagBuffer = NULL;
    return 1;
}

#else
INCLUDE_ASM("asm/nonmatchings/gtag", FUN_003321f0);
INCLUDE_ASM("asm/nonmatchings/gtag", FUN_003325f0);
#endif
