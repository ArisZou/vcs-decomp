#include "common.h"
#include "Game.h"

extern "C" {
    extern void* Scene_camera __asm__("D_0051E490");
    extern void* TheHud __asm__("D_0048F374");
    extern void* gTextObject __asm__("D_0048A2A0");
    extern void* gWeaponModels __asm__("D_00486560");
    extern u32 CGame_currArea __asm__("D_00489F7C");
    extern u32 CGame_currLevel __asm__("D_004CD118");
    extern void* gpEmpireHudList __asm__("D_0048F370");
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern f32 D_004CD424;
    extern void* gRadar __asm__("D_0048F548");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u32 D_0048A620;
    extern u32 CClock_ms_nLastClockTick __asm__("D_004CD348");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32* CTheScripts_pActiveScripts __asm__("D_004CD3C4");
    extern u32 CMenuManager_m_bWantToLoad __asm__("D_0048A650");
    extern u32 D_004CD614;
    extern u8 D_004CD2D0;
    extern void* pWorldLevel __asm__("D_0048F4F8");
    extern void* ms_pPedPool __asm__("D_00487A94");
    extern void* ms_pVehiclePool __asm__("D_00487A98");
    extern void* ms_pObjectPool __asm__("D_00487AA4");
    extern void* ms_pEmpirePool __asm__("D_00487AA8");
    extern u8 D_0048748C;
    extern u8 D_0048748D;
    extern u8 D_0048748E;
    extern u32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
    extern u32 D_004CD610;
    extern u8 D_0051C395;
    extern u32 D_0051C78C;
    extern u32 gFontDrawEnabled __asm__("D_0051C790");
    extern void* gGameState __asm__("D_0048F820");
    extern u32 m_CodePause __asm__("D_004CD11C");
    extern u32 D_00489F08;
    extern u32 D_00486DF0;
    extern void* TheZones __asm__("D_00488C60");
    extern u32 D_00488050;
    extern void* gpEmpireMgr __asm__("D_0048F050");
    extern u32 m_UserPause __asm__("D_004CD2AC");
    extern void* gTimeCycle __asm__("D_00486838");
    extern u32 D_0048A63C;
    extern u32 D_0048A640;
    extern u32 D_0048A648;
    extern u32 CMenuManager_m_bWantToRestart __asm__("D_0048A654");

    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 gCurrentDatFile[] __asm__("D_00749110");
    extern u8 D_00480550[];
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8 TheCamera_m_matrix_pos_x[] __asm__("D_006F4500");
    extern u8 gEmpireMap[] __asm__("D_0051F710");
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern u8 gFireManager[] __asm__("D_0051D7D0");
    extern u8 gVolatileHeap[] __asm__("D_0051C660");
    extern u8 D_00716600[];

    extern const char kStrLoadingTheGame[] __asm__("D_004BCF40");
    extern const char kStrSetupGameVariables[] __asm__("D_004BCF58");
    extern const char kStrSetupStreaming[] __asm__("D_004BCF70");
    extern const char kStrSetupTrafficLights[] __asm__("D_004BCF80");
    extern const char kStrLoadScripts[] __asm__("D_004BCF98");
    extern const char kStrPositionDynamicObjects[] __asm__("D_004BCFA8");
    extern const char kStrInitialiseVehiclePaths[] __asm__("D_004BCFC8");
    extern const char kStrStartScript[] __asm__("D_004BCFE8");
    extern const char kStrTheScriptsProcess[] __asm__("D_004BCFF8");
    extern const char kStrTheCameraProcess[] __asm__("D_004BD010");
    extern const char kStrStreamingLoadScene[] __asm__("D_004BD028");
    extern const char kStrLoadScene[] __asm__("D_004BD058");
    extern const char kStrSplash1[] __asm__("D_004BD068");
    extern const char kStrFeldWr[] __asm__("D_004BD070");
    extern const char kStrRestart[] __asm__("D_004BD078");
    extern const char kStrFeszLs[] __asm__("D_004BD080");
    extern const char kStrFesLoq[] __asm__("D_004BD088");
    extern const char kStrFesLoe[] __asm__("D_004BD090");

    void CFileMgr_Initialise(void) __asm__("FUN_001790d0");
    void CdStreamInit(s32) __asm__("FUN_002215a0");
    void* FUN_001aba60(s32, s32, s32);
    void RwCameraSetFarClipPlane(f32, void*) __asm__("FUN_0018f400");
    void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
    void CameraSize(f32, f32, void*, s32) __asm__("FUN_001ab9e0");
    void LightsCreate(void) __asm__("FUN_001a6920");
    void WaterLevel_InitialiseRenderLists(void) __asm__("FUN_0036d838");
    void FUN_003a5770(void);
    void FUN_003321f0(void);
    void CFont_Init(s32) __asm__("FUN_003f3a80");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_Initialise(void*, s32) __asm__("FUN_0031bd98");
    void* AllocMemory(u32) __asm__("FUN_002bd148");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void CText_Load(void*) __asm__("FUN_003fa960");
    u32 CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void CMenuManager_CreatePages(u32) __asm__("FUN_003b74d0");
    void CTimer_Initialise(void) __asm__("FUN_002f4858");
    void FUN_001b0578(void*);
    void Audio_Initialise(void*) __asm__("FUN_002fa390");
    void ResetLoadingScreenBar(void) __asm__("FUN_0021df88");
    void StrCpy(void*, const char*) __asm__("FUN_0045d568");
    void FUN_001a9930(void*, u32);
    void CPools_Initialise(void) __asm__("FUN_00288100");
    u32 GetRandomSplashScreen(void) __asm__("FUN_0021deb0");
    void LoadingScreen(const char*, const char*, u32, s32) __asm__("FUN_0021e170");
    void RestartTaxi_ResetState(void) __asm__("FUN_0024c400");
    void CReferences_Init(void) __asm__("FUN_0036d428");
    void CCamera_Init(void*) __asm__("FUN_003775d0");
    void SetRwCamera(void*, void*) __asm__("FUN_0037c6d0");
    void ResetTaskScriptFlag(void) __asm__("FUN_0021af40");
    void CScriptPaths_Reset(void) __asm__("FUN_00244d00");
    void CWeather_Init(void) __asm__("FUN_003e3638");
    void FUN_003e5cb0(void);
    void FUN_0042c2e8(void);
    void CUserDisplay_Init(void) __asm__("FUN_0023b218");
    void FUN_003ae990(void);
    void CEmpireHud_Alloc(void) __asm__("FUN_00470cb0");
    void EmpireHudList_Clear(void*) __asm__("FUN_00104988");
    void FUN_003b1070(void);
    void FUN_002fcc28(void);
    void CRestart_Initialise(void) __asm__("FUN_00370db0");
    void CWorld_Initialise(void) __asm__("FUN_0018f570");
    void FUN_0027dc40(void);
    void FUN_001e81c8(void);
    void CCarCtrl_Init(void) __asm__("FUN_004379e0");
    void CPickups_Init(void) __asm__("FUN_001dd8f0");
    void CTheCarGenerators_Init(void) __asm__("FUN_003da400");
    void FUN_001aaa90(void);
    void CPlayerInfo_Clear(void*) __asm__("FUN_002472b0");
    void SetFOV(f32) __asm__("FUN_002653e0");
    s32 CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
    void CStreaming_ProcessQueuedRequests(void) __asm__("FUN_003cb880");
    void CStreaming_RequestInitialPeds(void) __asm__("FUN_003cb828");
    void InitScriptPaths(void) __asm__("FUN_003ab6d8");
    void CEventList_Initialise(void) __asm__("FUN_002791d0");
    void CStreaming_RequestInitialVehicles(void) __asm__("FUN_003cb8a8");
    void FUN_0035c0c8(void);
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void CRadar_Initialise(void*) __asm__("FUN_00110928");
    void CRadar_LoadTextures(void*) __asm__("FUN_00110a90");
    void CWeapon_InitialiseWeapons(void) __asm__("FUN_002c0d40");
    void FUN_0040a358(void);
    void CPopulation_Initialise(void) __asm__("FUN_002afce8");
    void FUN_003896f8(void);
    void FUN_00318ce0(void);
    void FUN_00407478(void);
    void FUN_002baf40(void);
    void CGlass_Init(void) __asm__("FUN_0012c2d0");
    void RefreshEmpireMap(void*) __asm__("FUN_002ef4c0");
    void CClock_Initialise(s32) __asm__("FUN_00228700");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    void CMissionCleanup_Process(void*, void*, s32) __asm__("FUN_00253f98");
    void CStats_Init(void) __asm__("FUN_00289c20");
    void InitScriptGarageSystem(void) __asm__("FUN_0025ba40");
    s32 CTheScripts_Init(s32) __asm__("FUN_00255308");
    void CRenderer_Init(void) __asm__("FUN_00365898");
    void ResetEmpireAircraft(void) __asm__("FUN_002e9c50");
    void CCranes_InitCranes(void) __asm__("FUN_0025eab8");
    void FUN_00243350(void);
    void CDarkel_Init(void) __asm__("FUN_002a9568");
    void CRubbish_Init(void) __asm__("FUN_0036ae10");
    void CClouds_Init(void) __asm__("FUN_0018ccd8");
    void CSpecialFX_Init(void) __asm__("FUN_00166ae0");
    void CRopes_Init(void) __asm__("FUN_00225b08");
    void CWaterCannons_Init(void) __asm__("FUN_00187770");
    void FUN_001755e0(void);
    void InitPlanes(void) __asm__("FUN_0022d098");
    void ShutdownCreditsList(void) __asm__("FUN_00273668");
    void FUN_002fcc40(void);
    void CTheScripts_StartTestScript(void) __asm__("FUN_00255d88");
    void CTheScripts_Process(void) __asm__("FUN_002559c8");
    void CCamera_Process(void*) __asm__("FUN_00378dd8");
    void CStreaming_RequestAtPos3c8a00(void*) __asm__("FUN_003cbe90");
    u32 GetPad(s32) __asm__("FUN_002852a8");
    void CPad_Clear(u32, s32) __asm__("FUN_002837f0");
    void cDMAudio_ChangeMusicMode(void*, s32) __asm__("FUN_002fa908");
    void CHud_ReInitialise(void*) __asm__("FUN_0031bf18");
    void CCarCtrl_ReInit(void) __asm__("FUN_00437ae8");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void WorldSectors_Reset(void*) __asm__("FUN_0023b860");
    void CStreaming_UnusedStub_3cc0d8(s32) __asm__("FUN_003cc0d8");
    void CStreaming_UnusedStub_3cc0e0(s32) __asm__("FUN_003cc0e0");
    void FUN_001e80e0(void);
    void FUN_003a6858(void);
    void Audio_SetE18(void*) __asm__("FUN_002fa518");
    void FUN_002435b8(void);
    void SetAllDoorsBackToOriginalHeight(void) __asm__("FUN_0025dae0");
    void ShutdownScriptGarageSystem(void) __asm__("FUN_0025bb58");
    void CTheScripts_UndoBuildingSwaps(s32) __asm__("FUN_00256a48");
    void CTheScripts_UndoEntityInvisibilitySettings(void) __asm__("FUN_00256b08");
    void CWorld_ShutDown(void) __asm__("FUN_0018f5d0");
    void CGameLogic_ClearShortCut(void) __asm__("FUN_0024d728");
    void Shutdown(void) __asm__("FUN_002f4938");
    void ShutdownStreamingInstance(void) __asm__("FUN_003cb800");
    void CRadar_NullSub(void*) __asm__("FUN_00117110");
    void FUN_0022be28(void);
    extern "C" void CarGen_NoOp_003da448(void) __asm__("FUN_003da448");
    void FUN_00166c68(void);
    void FUN_004740b0(void*);
    void FUN_0047e9c0(void*);
    void FUN_0047ea18(void*);
    void FUN_0047ea70(void*);
    void* CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
    void* SetRGBA(void*, s32, s32, s32, s32) __asm__("FUN_003287d8");
    void* LoadSplash(const char*) __asm__("FUN_0021dbf0");
    s32 ClearAndFadeTaskCamera(s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_0021cd20");
    void EndTaskFrame(s32) __asm__("FUN_0021dad8");
    void CMenuManager_MessageScreen(u32, const char*, s32) __asm__("FUN_003b6918");
    void RestoreForStartLoad(void) __asm__("FUN_003ae720");
    void ResetSlotDates(void) __asm__("FUN_003ad818");
    void Audio_SetCB0(void*, u32) __asm__("FUN_002fa8e8");
    void CCamera_SetFadeColour(void*, s32, s32, s32) __asm__("FUN_0037c3f8");
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void FUN_003e5cf8(void);
    void CPad_UpdatePads(void) __asm__("FUN_00284390");
    void FUN_002aac20(void*, s32);
    void CutsceneUpdateState428470(void*) __asm__("FUN_00280450");
    void ResetSaveBuffer(void) __asm__("FUN_003ac960");
    void CMenuManager_Update(u32) __asm__("FUN_003b5138");
    void CTheZones_Update(void*) __asm__("FUN_00367450");
    void GetCurrentTimeInMicroseconds(void) __asm__("FUN_002f4d98");
    void CStreaming_Process(void) __asm__("FUN_003cb9d8");
    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
    void UpdateEmpireSites(void*) __asm__("FUN_002e4428");
    void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
    void FUN_002fcc38(void);
    void FUN_002fcc50(void);
    void FUN_002850b0(void);
    void FUN_00228840(void);
    void CWeather_Update(void) __asm__("FUN_003e3720");
    void FUN_00244d48(void);
    void FUN_003a6860(void);
    void FUN_0022d1f8(void);
    void UpdateEmpireAircraft(void) __asm__("FUN_002e9d00");
    void FUN_002a9578(void);
    void FUN_00407590(void);
    void FUN_002baf78(void);
    void CGlass_Update(void) __asm__("FUN_0012c370");
    void CEventList_Update(void) __asm__("FUN_00279240");
    void FUN_001e9c90(void);
    void CFireManager_Update(void*) __asm__("FUN_002bd478");
    void CPopulation_Update(s32) __asm__("FUN_002afe80");
    void GetCurrentTimeInCycles(void) __asm__("FUN_002f4d78");
    void GetCyclesPerMillisecond(void) __asm__("FUN_002f4cf0");
    void CWeapon_UpdateWeapons(void) __asm__("FUN_002c0d88");
    void CTheCarGenerators_Process(void) __asm__("FUN_003da278");
    void CCranes_UpdateCranes(void) __asm__("FUN_0025f140");
    void CClouds_Update(void) __asm__("FUN_0018cd88");
    void FUN_00243730(void);
    void CWaterCannons_Update(void) __asm__("FUN_001878f0");
    void FUN_0023b260(void);
    void CWorld_Process(void) __asm__("FUN_001933c0");
    void FUN_00408c30(void*);
    void CPickups_Update(void) __asm__("FUN_001dd978");
    void UpdateScriptGarages(void) __asm__("FUN_0025bba8");
    void FUN_0036afd0(void);
    void FUN_00167610(void);
    void CRopes_Update(void) __asm__("FUN_00225b38");
    void FUN_001ccec0(void*);
    void CCullZones_Update(void) __asm__("FUN_0040ce30");
    void CGameLogic_Update(void) __asm__("FUN_0024c428");
    void FerrisWheel_Update(void) __asm__("FUN_00175620");
    void FUN_0027e1c8(void);
    void FUN_0027c308(void);
    void FUN_0038d710(void);
    void FUN_0038d7a0(void);
    void UpdateEmpireMap(void*) __asm__("FUN_002ef6a8");
    void CCarCtrl_GenerateRandomCars(void) __asm__("FUN_00430148");
    void FUN_0040a9e0(void);
    void CCarCtrl_RemoveDistantCars(void) __asm__("FUN_00433008");
    void CCarCtrl_RemoveCarsIfThePoolGetsFull(void) __asm__("FUN_00433188");

    void CTimer_Update(void) __asm__("FUN_002f4960");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");

    void FUN_003b99c0(void);
    s32 FUN_003b99d0(void);
    s32 FUN_003b99f8(void);
    s32 FUN_003b9ae0(void);
    s32 FUN_003b9b60(const char* datFile);
    s32 FUN_003ba0c8(s32 bRestart);
    void FUN_003ba350(void);
    void FUN_003ba8d8(void);
    s32 FUN_003bacc0(void);
    s32 FUN_003bacf8(void);
}

#ifdef NON_MATCHING
void ValidateVersion(void) __asm__("FUN_003b99c0");
void ValidateVersion(void) {
    u8 versionBuffer[0x120];
    (void)versionBuffer;
}

s32 CGame::InitialiseOnceBeforeRW(void) {
    CFileMgr_Initialise(); // CFileMgr::Initialise
    CdStreamInit(6); // CdStreamInit(MAX_CDCHANNELS)
    return 1;
}

s32 CGame::InitialiseRenderWare(void) {
    ValidateVersion();

    const s32 screenWidth = 640;
    const s32 screenHeight = 448;
    void* camera = FUN_001aba60(screenWidth, screenHeight, 1); // CameraCreate
    Scene_camera = camera;
    if (camera == NULL) {
        return 0;
    }

    RwCameraSetFarClipPlane(2000.0f, camera); // RwCameraSetFarClipPlane
    RwCameraSetNearClipPlane(0.9f, Scene_camera); // RwCameraSetNearClipPlane
    CameraSize(0.7f, 1.3333334f, Scene_camera, 0); // CameraSize
    LightsCreate();
    WaterLevel_InitialiseRenderLists();
    FUN_003a5770();
    FUN_003321f0();
    CFont_Init(0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_Initialise(TheHud, 0);
    return 1;
}
#else
void FUN_003b99c0(void) {
    u8 buf[0x120];
}

s32 FUN_003b99d0(void) {
    CFileMgr_Initialise();
    CdStreamInit(6);
    return 1;
}

s32 FUN_003b99f8(void) {
    FUN_003b99c0();
    void* camera = FUN_001aba60(0x280, 0x1C0, 1);
    Scene_camera = camera;
    if (camera == NULL) {
        return 0;
    }
    RwCameraSetFarClipPlane(2000.0f, camera);
    RwCameraSetNearClipPlane(0.9f, Scene_camera);
    CameraSize(0.7f, 1.3333334f, Scene_camera, 0);
    LightsCreate();
    WaterLevel_InitialiseRenderLists();
    FUN_003a5770();
    FUN_003321f0();
    CFont_Init(0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_Initialise(TheHud, 0);
    return 1;
}
#endif

#ifdef NON_MATCHING
s32 CGame::InitialiseOnceAfterRW(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    CText_Load(gTextObject);
    CMenuManager_CreatePages(CMenuManager_GetInstance());
    CTimer_Initialise();
    FUN_001b0578(gWeaponModels);
    Audio_Initialise(DMAudio);
    return 1;
}

s32 CGame::Initialise(const char* datFile) {
    ResetLoadingScreenBar();
    StrCpy(gCurrentDatFile, datFile);
    FUN_001a9930(D_00480550, 0x40000040);
    CPools_Initialise();
    CGame_currLevel = 1;
    CGame_currArea = 0;
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, GetRandomSplashScreen(), 0);
    RestartTaxi_ResetState();
    CReferences_Init();
    CCamera_Init(TheCamera);
    SetRwCamera(TheCamera, Scene_camera);
    ResetTaskScriptFlag();
    CScriptPaths_Reset();
    CWeather_Init();
    FUN_003e5cb0();
    FUN_0042c2e8();
    CUserDisplay_Init();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_Clear(gpEmpireHudList);
    FUN_003b1070();
    FUN_002fcc28();
    CRestart_Initialise();
    CWorld_Initialise();
    FUN_0027dc40();
    FUN_001e81c8();
    CCarCtrl_Init();
    CPickups_Init();
    CTheCarGenerators_Init();
    FUN_001aaa90();
    for (s32 playerIndex = 0; playerIndex < 1; playerIndex++) {
        CPlayerInfo_Clear(gPlayers + playerIndex * 0x190);
    }
    SetFOV(120.0f);
    D_004CD424 = 500.0f;
    LoadingScreen(kStrLoadingTheGame, kStrSetupStreaming, 0, 0);
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_ProcessQueuedRequests();
    CStreaming_RequestInitialPeds();
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_LoadAllRequestedModels(0);
    InitScriptPaths();
    CEventList_Initialise();
    CStreaming_RequestInitialVehicles();
    CStreaming_LoadAllRequestedModels(0);
    FUN_0035c0c8();
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, 0, 0);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_Initialise(gRadar);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_LoadTextures(gRadar);
    CWeapon_InitialiseWeapons();
    LoadingScreen(kStrLoadingTheGame, kStrSetupTrafficLights, 0, 0);
    FUN_0040a358();
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, 0, 0);
    CPopulation_Initialise();
    PlayerInFocus = 0;
    FUN_003896f8();
    FUN_00318ce0();
    FUN_00407478();
    FUN_002baf40();
    CGlass_Init();
    RefreshEmpireMap(gEmpireMap);
    LoadingScreen(kStrLoadingTheGame, kStrLoadScripts, 0, 0);
    if (D_0048A620 != 0) {
        D_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    CClock_Initialise(1000);
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        for (u32* node = CTheScripts_pActiveScripts; node != NULL; node = reinterpret_cast<u32*>(*node)) {
            if (reinterpret_cast<u8*>(node)[0x20A] != 0) {
                CMissionCleanup_Process(CTheScripts_MissionCleanUp, node, 1);
            }
        }
    }
    CStats_Init();
    InitScriptGarageSystem();
    s32 result = CTheScripts_Init(CMenuManager_m_bWantToLoad);
    CMenuManager_m_bWantToLoad = 0;
    CRenderer_Init();
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, 0, 0);
    ResetEmpireAircraft();
    CCranes_InitCranes();
    FUN_00243350();
    CDarkel_Init();
    CRubbish_Init();
    CClouds_Init();
    CSpecialFX_Init();
    CRopes_Init();
    CWaterCannons_Init();
    FUN_001755e0();
    LoadingScreen(kStrLoadingTheGame, kStrPositionDynamicObjects, 0, 0);
    LoadingScreen(kStrLoadingTheGame, kStrInitialiseVehiclePaths, 0, 0);
    InitPlanes();
    ShutdownCreditsList();
    FUN_002fcc40();
    LoadingScreen(kStrLoadingTheGame, kStrStartScript, GetRandomSplashScreen(), 0);
    CTheScripts_StartTestScript();
    LoadingScreen(kStrLoadingTheGame, kStrTheScriptsProcess, 0, 0);
    CTheScripts_Process();
    LoadingScreen(kStrLoadingTheGame, kStrTheCameraProcess, 0, 0);
    CCamera_Process(TheCamera);
    LoadingScreen(kStrLoadingTheGame, kStrStreamingLoadScene, 0, 0);
    CStreaming_RequestAtPos3c8a00(TheCamera + 0x30);
    LoadingScreen(kStrLoadingTheGame, kStrLoadScene, 0, 0);
    D_004CD614 = CGame_currLevel;
    CPad_Clear(GetPad(0), 1);
    CPad_Clear(GetPad(1), 1);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return result;
}

s32 CGame::ReInitGameObjectVariables(s32 bRestart) {
    CClock_Initialise(1000);
    RestartTaxi_ResetState();
    CCamera_Init(TheCamera);
    SetRwCamera(TheCamera, Scene_camera);
    ResetTaskScriptFlag();
    CWeather_Init();
    CUserDisplay_Init();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_Clear(gpEmpireHudList);
    CRestart_Initialise();
    D_004CD2D0 = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_ReInitialise(TheHud);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_Initialise(gRadar);
    CCarCtrl_ReInit();
    SetFOV(120.0f);
    D_004CD424 = 500.0f;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    WorldSectors_Reset(pWorldLevel);
    CStreaming_UnusedStub_3cc0d8(0);
    CStreaming_UnusedStub_3cc0e0(1);
    CStreaming_UnusedStub_3cc0e0(2);
    CStreaming_LoadAllRequestedModels(0);
    CGame_currArea = 0;
    CEventList_Initialise();
    CWeapon_InitialiseWeapons();
    CPopulation_Initialise();
    u8* player = gPlayers;
    for (s16 playerIndex = 0; playerIndex < 1; playerIndex++) {
        CPlayerInfo_Clear(player);
        player += 0x190;
    }
    PlayerInFocus = 0;
    FUN_002baf40();
    CGlass_Init();
    CStats_Init();
    RefreshEmpireMap(gEmpireMap);
    s32 result = CTheScripts_Init(bRestart);
    CRenderer_Init();
    CTimer_Initialise();
    CTheCarGenerators_Init();
    ResetEmpireAircraft();
    FUN_00243350();
    CDarkel_Init();
    CPickups_Init();
    if (bRestart == 0) {
        InitScriptGarageSystem();
    }
    CSpecialFX_Init();
    CRopes_Init();
    CWaterCannons_Init();
    CScriptPaths_Reset();
    FUN_001e80e0();
    CCranes_InitCranes();
    InitPlanes();
    FUN_003a6858();
    CPad_Clear(GetPad(0), 1);
    CPad_Clear(GetPad(1), 1);
    return result;
}
#else
s32 FUN_003b9ae0(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    CText_Load(gTextObject);
    CMenuManager_CreatePages(CMenuManager_GetInstance());
    CTimer_Initialise();
    FUN_001b0578(gWeaponModels);
    Audio_Initialise(DMAudio);
    return 1;
}

s32 FUN_003b9b60(const char* datFile) {
    ResetLoadingScreenBar();
    StrCpy(gCurrentDatFile, datFile);
    FUN_001a9930(D_00480550, 0x40000040);
    CPools_Initialise();
    CGame_currLevel = 1;
    CGame_currArea = 0;
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, GetRandomSplashScreen(), 0);
    RestartTaxi_ResetState();
    CReferences_Init();
    CCamera_Init(TheCamera);
    SetRwCamera(TheCamera, Scene_camera);
    ResetTaskScriptFlag();
    CScriptPaths_Reset();
    CWeather_Init();
    FUN_003e5cb0();
    FUN_0042c2e8();
    CUserDisplay_Init();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_Clear(gpEmpireHudList);
    FUN_003b1070();
    FUN_002fcc28();
    CRestart_Initialise();
    CWorld_Initialise();
    FUN_0027dc40();
    FUN_001e81c8();
    CCarCtrl_Init();
    CPickups_Init();
    CTheCarGenerators_Init();
    FUN_001aaa90();
    for (s32 i = 0; i < 1; i++) {
        CPlayerInfo_Clear(gPlayers + i * 0x190);
    }
    SetFOV(120.0f);
    D_004CD424 = 500.0f;
    LoadingScreen(kStrLoadingTheGame, kStrSetupStreaming, 0, 0);
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_ProcessQueuedRequests();
    CStreaming_RequestInitialPeds();
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_LoadAllRequestedModels(0);
    InitScriptPaths();
    CEventList_Initialise();
    CStreaming_RequestInitialVehicles();
    CStreaming_LoadAllRequestedModels(0);
    FUN_0035c0c8();
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, 0, 0);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_Initialise(gRadar);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_LoadTextures(gRadar);
    CWeapon_InitialiseWeapons();
    LoadingScreen(kStrLoadingTheGame, kStrSetupTrafficLights, 0, 0);
    FUN_0040a358();
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, 0, 0);
    CPopulation_Initialise();
    PlayerInFocus = 0;
    FUN_003896f8();
    FUN_00318ce0();
    FUN_00407478();
    FUN_002baf40();
    CGlass_Init();
    RefreshEmpireMap(gEmpireMap);
    LoadingScreen(kStrLoadingTheGame, kStrLoadScripts, 0, 0);
    if (D_0048A620 != 0) {
        D_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    CClock_Initialise(1000);
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        for (u32* node = CTheScripts_pActiveScripts; node != NULL; node = (u32*)*node) {
            if (*((u8*)node + 0x20A) != 0) {
                CMissionCleanup_Process(CTheScripts_MissionCleanUp, node, 1);
            }
        }
    }
    CStats_Init();
    InitScriptGarageSystem();
    s32 res = CTheScripts_Init(CMenuManager_m_bWantToLoad);
    CMenuManager_m_bWantToLoad = 0;
    CRenderer_Init();
    LoadingScreen(kStrLoadingTheGame, kStrSetupGameVariables, 0, 0);
    ResetEmpireAircraft();
    CCranes_InitCranes();
    FUN_00243350();
    CDarkel_Init();
    CRubbish_Init();
    CClouds_Init();
    CSpecialFX_Init();
    CRopes_Init();
    CWaterCannons_Init();
    FUN_001755e0();
    LoadingScreen(kStrLoadingTheGame, kStrPositionDynamicObjects, 0, 0);
    LoadingScreen(kStrLoadingTheGame, kStrInitialiseVehiclePaths, 0, 0);
    InitPlanes();
    ShutdownCreditsList();
    FUN_002fcc40();
    LoadingScreen(kStrLoadingTheGame, kStrStartScript, GetRandomSplashScreen(), 0);
    CTheScripts_StartTestScript();
    LoadingScreen(kStrLoadingTheGame, kStrTheScriptsProcess, 0, 0);
    CTheScripts_Process();
    LoadingScreen(kStrLoadingTheGame, kStrTheCameraProcess, 0, 0);
    CCamera_Process(TheCamera);
    LoadingScreen(kStrLoadingTheGame, kStrStreamingLoadScene, 0, 0);
    CStreaming_RequestAtPos3c8a00(TheCamera + 0x30);
    LoadingScreen(kStrLoadingTheGame, kStrLoadScene, 0, 0);
    D_004CD614 = CGame_currLevel;
    CPad_Clear(GetPad(0), 1);
    CPad_Clear(GetPad(1), 1);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return res;
}

s32 FUN_003ba0c8(s32 bRestart) {
    CClock_Initialise(1000);
    RestartTaxi_ResetState();
    CCamera_Init(TheCamera);
    SetRwCamera(TheCamera, Scene_camera);
    ResetTaskScriptFlag();
    CWeather_Init();
    CUserDisplay_Init();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    EmpireHudList_Clear(gpEmpireHudList);
    CRestart_Initialise();
    D_004CD2D0 = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    CHud_ReInitialise(TheHud);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_Initialise(gRadar);
    CCarCtrl_ReInit();
    SetFOV(120.0f);
    D_004CD424 = 500.0f;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    WorldSectors_Reset(pWorldLevel);
    CStreaming_UnusedStub_3cc0d8(0);
    CStreaming_UnusedStub_3cc0e0(1);
    CStreaming_UnusedStub_3cc0e0(2);
    CStreaming_LoadAllRequestedModels(0);
    CGame_currArea = 0;
    CEventList_Initialise();
    CWeapon_InitialiseWeapons();
    CPopulation_Initialise();
    u8* player = gPlayers;
    for (s16 i = 0; i < 1; i++) {
        CPlayerInfo_Clear(player);
        player += 0x190;
    }
    PlayerInFocus = 0;
    FUN_002baf40();
    CGlass_Init();
    CStats_Init();
    RefreshEmpireMap(gEmpireMap);
    s32 res = CTheScripts_Init(bRestart);
    CRenderer_Init();
    CTimer_Initialise();
    CTheCarGenerators_Init();
    ResetEmpireAircraft();
    FUN_00243350();
    CDarkel_Init();
    CPickups_Init();
    if (bRestart == 0) {
        InitScriptGarageSystem();
    }
    CSpecialFX_Init();
    CRopes_Init();
    CWaterCannons_Init();
    CScriptPaths_Reset();
    FUN_001e80e0();
    CCranes_InitCranes();
    InitPlanes();
    FUN_003a6858();
    CPad_Clear(GetPad(0), 1);
    CPad_Clear(GetPad(1), 1);
    return res;
}
#endif

#ifdef NON_MATCHING
void CGame::ShutDownForRestart(void) {
    Audio_SetE18(DMAudio);
    FUN_002435b8();
    u8* player = gPlayers;
    for (s16 playerIndex = 0; playerIndex < 1; playerIndex++) {
        CPlayerInfo_Clear(player);
        player += 0x190;
    }
    SetAllDoorsBackToOriginalHeight();
    ShutdownScriptGarageSystem();
    CTheScripts_UndoBuildingSwaps(0);
    CTheScripts_UndoEntityInvisibilitySettings();
    CWorld_ShutDown();
    CGameLogic_ClearShortCut();
    Shutdown();
    ShutdownStreamingInstance();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_NullSub(gRadar);
    FUN_0022be28();
    FUN_0042c2e8();
    CarGen_NoOp_003da448();
    FUN_00166c68();
    FUN_004740b0(ms_pPedPool);
    FUN_0047e9c0(ms_pVehiclePool);
    FUN_0047ea18(ms_pObjectPool);
    FUN_0047ea70(ms_pEmpirePool);
}
#else
void FUN_003ba350(void) {
    Audio_SetE18(DMAudio);
    FUN_002435b8();
    u8* player = gPlayers;
    for (s16 i = 0; i < 1; i++) {
        CPlayerInfo_Clear(player);
        player += 0x190;
    }
    SetAllDoorsBackToOriginalHeight();
    ShutdownScriptGarageSystem();
    CTheScripts_UndoBuildingSwaps(0);
    CTheScripts_UndoEntityInvisibilitySettings();
    CWorld_ShutDown();
    CGameLogic_ClearShortCut();
    Shutdown();
    ShutdownStreamingInstance();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    CRadar_NullSub(gRadar);
    FUN_0022be28();
    FUN_0042c2e8();
    CarGen_NoOp_003da448();
    FUN_00166c68();
    FUN_004740b0(ms_pPedPool);
    FUN_0047e9c0(ms_pVehiclePool);
    FUN_0047ea18(ms_pObjectPool);
    FUN_0047ea70(ms_pEmpirePool);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (s6/s7/s8 GCSE register allocation diff only)
void CGame::InitialiseWhenRestarting(void) {
    u8 rect[16];
    u8 color[16];
    CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, rect);
    SetRGBA(color, 0xFF, 0xFF, 0xFF, 0xFF);
    D_0048748C = 0;
    D_0048748D = 0;
    D_0048748E = 0;
    CTimer_Initialise();
    if (b_FoundRecentSavedGameWantToLoad == 1 || CMenuManager_m_bWantToLoad == 0) {
        LoadSplash(kStrSplash1);
        ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
        EndTaskFrame(1);
        ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
        EndTaskFrame(1);
        if (CMenuManager_m_bWantToLoad != 0 || b_FoundRecentSavedGameWantToLoad != 0) {
            RestoreForStartLoad();
            for (s32 i = 0; i < 40; i++) {
                CMenuManager_MessageScreen(CMenuManager_GetInstance(), kStrFeldWr, 1);
            }
        } else {
            for (s32 i = 0; i < 40; i++) {
                CMenuManager_MessageScreen(CMenuManager_GetInstance(), kStrRestart, 1);
            }
        }
    }
    b_FoundRecentSavedGameWantToLoad = 0;
    CCamera_Init(TheCamera);
    if (CMenuManager_m_bWantToLoad != 0) {
        RestoreForStartLoad();
    }
    s32 res = FUN_003ba0c8(CMenuManager_m_bWantToLoad);
    if (CMenuManager_m_bWantToLoad != 0) {
        ResetSlotDates();
        if (res == 1) {
            Audio_SetCB0(DMAudio, m_snTimeInMilliseconds);
            InitPlanes();
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            EndTaskFrame(1);
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            EndTaskFrame(1);
            for (s32 i = 0; i < 70; i++) {
                CMenuManager_MessageScreen(CMenuManager_GetInstance(), kStrFeszLs, 1);
            }
        } else if (D_004CD610 != 0) {
            D_004CD610 = 0;
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            EndTaskFrame(1);
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            EndTaskFrame(1);
            for (s32 i = 0; i < 70; i++) {
                CMenuManager_MessageScreen(CMenuManager_GetInstance(), kStrFesLoq, 1);
            }
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            FUN_003ba350();
            CTimer_Stop();
            CTimer_Initialise();
            FUN_003ba0c8(0);
            CGame_currLevel = 0;
            FUN_003e5cf8();
        } else {
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            EndTaskFrame(1);
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            EndTaskFrame(1);
            for (s32 i = 0; i < 70; i++) {
                CMenuManager_MessageScreen(CMenuManager_GetInstance(), kStrFesLoe, 1);
            }
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            FUN_003ba350();
            CTimer_Stop();
            CTimer_Initialise();
            FUN_003ba0c8(0);
            CGame_currLevel = 0;
            FUN_003e5cf8();
        }
    }
    CMenuManager_m_bWantToLoad = 1;
    CTimer_Update();
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    D_0048A63C = 0;
    D_0048A640 = 0;
    D_0048A648 = 0;
}
#else
__asm__(".section .text\n\t.balign 8\n");
INCLUDE_ASM("asm/nonmatchings/game", FUN_003ba478);
#endif

#ifdef NON_MATCHING
namespace {
struct AudioManagerState {
    u8 pad00[0x12C];
    u32 state;
    u32 subState;
};

struct FrontEndState {
    u8 pad00[0x1C];
    s32 menuActive;
    s32 gamePaused;
};
} // namespace

void CGame::Process(void) {
    if (CMenuManager_m_bWantToLoad != 0) {
        CTheScripts_StartTestScript();
        CTheScripts_Process();
        CCamera_Process(TheCamera);
        CStreaming_RequestAtPos3c8a00(TheCamera + 0x30);
        D_0051C395 = 0;
        CCamera_Process(TheCamera);
        CStreaming_RequestAtPos3c8a00(TheCamera + 0x30);
        CMenuManager_m_bWantToLoad = 0;
    }
    CPad_UpdatePads();
    AudioManagerState* audio = reinterpret_cast<AudioManagerState*>(gVolatileHeap);
    if (audio->state == 1 && audio->subState == 0) {
        FUN_002aac20(audio, 0);
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    CutsceneUpdateState428470(gGameState);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    FrontEndState* frontEnd = reinterpret_cast<FrontEndState*>(gGameState);
    if (frontEnd->gamePaused == 0 && m_CodePause == 0) {
        if (D_00489F08 != 0) {
            ResetSaveBuffer();
            D_00489F08 = 0;
        }
        CMenuManager_Update(CMenuManager_GetInstance());
    }
    if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
        CTheZones_Update(TheZones);
        GetCurrentTimeInMicroseconds();
        CStreaming_Process();
        GetCurrentTimeInMicroseconds();
    }
    D_00488050 = 0;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    UpdateEmpireSites(gpEmpireMgr);
    if (m_UserPause == 0 && m_CodePause == 0) {
        CSprite2d_InitPerFrame();
        FUN_002fcc38();
        FUN_002fcc50();
        FUN_002850b0();
        if (D_0048A620 == 0) {
            FUN_00228840();
        }
        if (CMenuManager_m_bWantToLoad == 0) {
            CWeather_Update();
        }
        CTheScripts_Process();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_00244d48();
            FUN_003a6860();
            FUN_0022d1f8();
            UpdateEmpireAircraft();
            FUN_002a9578();
            FUN_00407590();
            FUN_002baf78();
            CGlass_Update();
        }
        CEventList_Update();
        FUN_001e9c90();
        CFireManager_Update(gFireManager);
        if (CMenuManager_m_bWantToLoad == 0) {
            GetCurrentTimeInMicroseconds();
            CPopulation_Update(1);
            GetCurrentTimeInCycles();
            GetCyclesPerMillisecond();
        }
        CWeapon_UpdateWeapons();
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        frontEnd = reinterpret_cast<FrontEndState*>(gGameState);
        if (frontEnd->menuActive == 0) {
            CTheCarGenerators_Process();
        }
        CCranes_UpdateCranes();
        CClouds_Update();
        FUN_00243730();
        CWaterCannons_Update();
        if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
            FUN_0023b260();
        }
        CWorld_Process();
        FUN_00408c30(D_00716600);
        CPickups_Update();
        UpdateScriptGarages();
        FUN_0036afd0();
        FUN_00167610();
        CRopes_Update();
        FUN_001ccec0(gTimeCycle);
        CCullZones_Update();
        if (CMenuManager_m_bWantToLoad == 0 && CMenuManager_m_bWantToRestart == 0) {
            CCamera_Process(TheCamera);
        }
        CGameLogic_Update();
        FerrisWheel_Update();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_0027e1c8();
            FUN_0027c308();
            FUN_0038d710();
            FUN_0038d7a0();
            UpdateEmpireMap(gEmpireMap);
        }
        CCarCtrl_GenerateRandomCars();
        FUN_0040a9e0();
        CCarCtrl_RemoveDistantCars();
        CCarCtrl_RemoveCarsIfThePoolGetsFull();
    }
}

s32 CGame::CanSeeWaterFromCurrArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 4 || CGame_currArea == 2 || CGame_currArea == 1);
}
#else
void FUN_003ba8d8(void) {
    if (CMenuManager_m_bWantToLoad != 0) {
        CTheScripts_StartTestScript();
        CTheScripts_Process();
        CCamera_Process(TheCamera);
        CStreaming_RequestAtPos3c8a00(TheCamera + 0x30);
        D_0051C395 = 0;
        CCamera_Process(TheCamera);
        CStreaming_RequestAtPos3c8a00(TheCamera + 0x30);
        CMenuManager_m_bWantToLoad = 0;
    }
    CPad_UpdatePads();
    u8* audio = gVolatileHeap;
    if (*(u32*)(audio + 0x12C) == 1 && *(u32*)(audio + 0x130) == 0) {
        FUN_002aac20(audio, 0);
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    CutsceneUpdateState428470(gGameState);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)((u8*)gGameState + 0x20) == 0 && m_CodePause == 0) {
        if (D_00489F08 != 0) {
            ResetSaveBuffer();
            D_00489F08 = 0;
        }
        CMenuManager_Update(CMenuManager_GetInstance());
    }
    if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
        CTheZones_Update(TheZones);
        GetCurrentTimeInMicroseconds();
        CStreaming_Process();
        GetCurrentTimeInMicroseconds();
    }
    D_00488050 = 0;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    UpdateEmpireSites(gpEmpireMgr);
    if (m_UserPause == 0 && m_CodePause == 0) {
        CSprite2d_InitPerFrame();
        FUN_002fcc38();
        FUN_002fcc50();
        FUN_002850b0();
        if (D_0048A620 == 0) {
            FUN_00228840();
        }
        if (CMenuManager_m_bWantToLoad == 0) {
            CWeather_Update();
        }
        CTheScripts_Process();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_00244d48();
            FUN_003a6860();
            FUN_0022d1f8();
            UpdateEmpireAircraft();
            FUN_002a9578();
            FUN_00407590();
            FUN_002baf78();
            CGlass_Update();
        }
        CEventList_Update();
        FUN_001e9c90();
        CFireManager_Update(gFireManager);
        if (CMenuManager_m_bWantToLoad == 0) {
            GetCurrentTimeInMicroseconds();
            CPopulation_Update(1);
            GetCurrentTimeInCycles();
            GetCyclesPerMillisecond();
        }
        CWeapon_UpdateWeapons();
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)((u8*)gGameState + 0x1C) == 0) {
            CTheCarGenerators_Process();
        }
        CCranes_UpdateCranes();
        CClouds_Update();
        FUN_00243730();
        CWaterCannons_Update();
        if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
            FUN_0023b260();
        }
        CWorld_Process();
        FUN_00408c30(D_00716600);
        CPickups_Update();
        UpdateScriptGarages();
        FUN_0036afd0();
        FUN_00167610();
        CRopes_Update();
        FUN_001ccec0(gTimeCycle);
        CCullZones_Update();
        if (CMenuManager_m_bWantToLoad == 0 && CMenuManager_m_bWantToRestart == 0) {
            CCamera_Process(TheCamera);
        }
        CGameLogic_Update();
        FerrisWheel_Update();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_0027e1c8();
            FUN_0027c308();
            FUN_0038d710();
            FUN_0038d7a0();
            UpdateEmpireMap(gEmpireMap);
        }
        CCarCtrl_GenerateRandomCars();
        FUN_0040a9e0();
        CCarCtrl_RemoveDistantCars();
        CCarCtrl_RemoveCarsIfThePoolGetsFull();
    }
}
s32 FUN_003bacc0(void) {
    return (CGame_currArea == 0 || CGame_currArea == 4 || CGame_currArea == 2 || CGame_currArea == 1);
}
#endif

#ifdef NON_MATCHING
s32 CGame::CanSeeWaterArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 2 || CGame_currArea == 1);
}
#else
s32 FUN_003bacf8(void) {
    return (CGame_currArea == 0 || CGame_currArea == 2 || CGame_currArea == 1);
}
#endif
