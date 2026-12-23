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
    extern f32 gGame_004CD424 __asm__("D_004CD424");
    extern void* gRadar __asm__("D_0048F548");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern u32 gGame_0048A620 __asm__("D_0048A620");
    extern u32 CClock_ms_nLastClockTick __asm__("D_004CD348");
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern u32* CTheScripts_pActiveScripts __asm__("D_004CD3C4");
    extern u32 CMenuManager_m_bWantToLoad __asm__("D_0048A650");
    extern u32 gGame_004CD614 __asm__("D_004CD614");
    extern u8 gGame_004CD2D0 __asm__("D_004CD2D0");
    extern void* pWorldLevel __asm__("D_0048F4F8");
    extern void* ms_pPedPool __asm__("D_00487A94");
    extern void* ms_pVehiclePool __asm__("D_00487A98");
    extern void* ms_pObjectPool __asm__("D_00487AA4");
    extern void* gGame_00487AA8 __asm__("D_00487AA8");
    extern u8 gGame_0048748C __asm__("D_0048748C");
    extern u8 gGame_0048748D __asm__("D_0048748D");
    extern u8 gGame_0048748E __asm__("D_0048748E");
    extern u32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
    extern u32 gGame_004CD610 __asm__("D_004CD610");
    extern u8 gGame_0051C395 __asm__("D_0051C395");
    extern u32 gGame_0051C78C __asm__("D_0051C78C");
    extern u32 gFontDrawEnabled __asm__("D_0051C790");
    extern void* gGameState __asm__("D_0048F820");
    extern u32 m_CodePause __asm__("D_004CD11C");
    extern u32 gGame_00489F08 __asm__("D_00489F08");
    extern u32 gGame_00486DF0 __asm__("D_00486DF0");
    extern void* TheZones __asm__("D_00488C60");
    extern u32 gGame_00488050 __asm__("D_00488050");
    extern void* gpEmpireMgr __asm__("D_0048F050");
    extern u32 m_UserPause __asm__("D_004CD2AC");
    extern void* gTimeCycle __asm__("D_00486838");
    extern u32 gGame_0048A63C __asm__("D_0048A63C");
    extern u32 gGame_0048A640 __asm__("D_0048A640");
    extern u32 gGame_0048A648 __asm__("D_0048A648");
    extern u32 CMenuManager_m_bWantToRestart __asm__("D_0048A654");

    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 gGame_00749110[] __asm__("D_00749110");
    extern u8 gGame_00480550[] __asm__("D_00480550");
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8 TheCamera_m_matrix_pos_x[] __asm__("D_006F4500");
    extern u8 gGame_0051F710[] __asm__("D_0051F710");
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern u8 gFireManager[] __asm__("D_0051D7D0");
    extern u8 gVolatileHeap[] __asm__("D_0051C660");
    extern u8 gGame_00716600[] __asm__("D_00716600");

    extern const char gGame_004BCF40[] __asm__("D_004BCF40");
    extern const char gGame_004BCF58[] __asm__("D_004BCF58");
    extern const char gGame_004BCF70[] __asm__("D_004BCF70");
    extern const char gGame_004BCF80[] __asm__("D_004BCF80");
    extern const char gGame_004BCF98[] __asm__("D_004BCF98");
    extern const char gGame_004BCFA8[] __asm__("D_004BCFA8");
    extern const char gGame_004BCFC8[] __asm__("D_004BCFC8");
    extern const char gGame_004BCFE8[] __asm__("D_004BCFE8");
    extern const char gGame_004BCFF8[] __asm__("D_004BCFF8");
    extern const char gGame_004BD010[] __asm__("D_004BD010");
    extern const char gGame_004BD028[] __asm__("D_004BD028");
    extern const char gGame_004BD058[] __asm__("D_004BD058");
    extern const char gGame_004BD068[] __asm__("D_004BD068");
    extern const char gGame_004BD070[] __asm__("D_004BD070");
    extern const char gGame_004BD078[] __asm__("D_004BD078");
    extern const char gGame_004BD080[] __asm__("D_004BD080");
    extern const char gGame_004BD088[] __asm__("D_004BD088");
    extern const char gGame_004BD090[] __asm__("D_004BD090");

    void CFileMgr_Initialise(void) __asm__("FUN_001790d0");
    void CdStreamInit(s32) __asm__("FUN_002215a0");
    void* CameraCreate(s32, s32, s32) __asm__("FUN_001aba60");
    void RwCameraSetFarClipPlane(f32, void*) __asm__("FUN_0018f400");
    void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
    void CameraSize(f32, f32, void*, s32) __asm__("FUN_001ab9e0");
    void GameFn_001a6920(void) __asm__("FUN_001a6920");
    void GameFn_0036d838(void) __asm__("FUN_0036d838");
    void GameFn_003a5770(void) __asm__("FUN_003a5770");
    void GameFn_003321f0(void) __asm__("FUN_003321f0");
    void Font_Init(s32) __asm__("FUN_003f3a80");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void GameFn_0031bd98(void*, s32) __asm__("FUN_0031bd98");
    void* AllocMemory(u32) __asm__("FUN_002bd148");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void GameFn_003fa960(void*) __asm__("FUN_003fa960");
    u32 CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void GameFn_003b74d0(u32) __asm__("FUN_003b74d0");
    void CTimer_Initialise(void) __asm__("FUN_002f4858");
    void GameFn_001b0578(void*) __asm__("FUN_001b0578");
    void Audio_Initialise(void*) __asm__("FUN_002fa390");
    void GameFn_0021df88(void) __asm__("FUN_0021df88");
    void StrCpy(void*, const char*) __asm__("FUN_0045d568");
    void GameFn_001a9930(void*, u32) __asm__("FUN_001a9930");
    void GameFn_00288100(void) __asm__("FUN_00288100");
    u32 GameFn_0021deb0(void) __asm__("FUN_0021deb0");
    void GameFn_0021e170(const char*, const char*, u32, s32) __asm__("FUN_0021e170");
    void GameFn_0024c400(void) __asm__("FUN_0024c400");
    void GameFn_0036d428(void) __asm__("FUN_0036d428");
    void GameFn_003775d0(void*) __asm__("FUN_003775d0");
    void GameFn_0037c6d0(void*, void*) __asm__("FUN_0037c6d0");
    void GameFn_0021af40(void) __asm__("FUN_0021af40");
    void GameFn_00244d00(void) __asm__("FUN_00244d00");
    void GameFn_003e3638(void) __asm__("FUN_003e3638");
    void GameFn_003e5cb0(void) __asm__("FUN_003e5cb0");
    void GameFn_0042c2e8(void) __asm__("FUN_0042c2e8");
    void GameFn_0023b218(void) __asm__("FUN_0023b218");
    void GameFn_003ae990(void) __asm__("FUN_003ae990");
    void CEmpireHud_Alloc(void) __asm__("FUN_00470cb0");
    void GameFn_00104988(void*) __asm__("FUN_00104988");
    void GameFn_003b1070(void) __asm__("FUN_003b1070");
    void GameFn_002fcc28(void) __asm__("FUN_002fcc28");
    void GameFn_00370db0(void) __asm__("FUN_00370db0");
    void GameFn_0018f570(void) __asm__("FUN_0018f570");
    void GameFn_0027dc40(void) __asm__("FUN_0027dc40");
    void GameFn_001e81c8(void) __asm__("FUN_001e81c8");
    void GameFn_004379e0(void) __asm__("FUN_004379e0");
    void GameFn_001dd8f0(void) __asm__("FUN_001dd8f0");
    void GameFn_003da400(void) __asm__("FUN_003da400");
    void GameFn_001aaa90(void) __asm__("FUN_001aaa90");
    void GameFn_002472b0(void*) __asm__("FUN_002472b0");
    void GameFn_002653e0(f32) __asm__("FUN_002653e0");
    s32 CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
    void GameFn_003cb880(void) __asm__("FUN_003cb880");
    void GameFn_003cb828(void) __asm__("FUN_003cb828");
    void GameFn_003ab6d8(void) __asm__("FUN_003ab6d8");
    void GameFn_002791d0(void) __asm__("FUN_002791d0");
    void GameFn_003cb8a8(void) __asm__("FUN_003cb8a8");
    void GameFn_0035c0c8(void) __asm__("FUN_0035c0c8");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void GameFn_00110928(void*) __asm__("FUN_00110928");
    void GameFn_00110a90(void*) __asm__("FUN_00110a90");
    void GameFn_002c0d40(void) __asm__("FUN_002c0d40");
    void GameFn_0040a358(void) __asm__("FUN_0040a358");
    void GameFn_002afce8(void) __asm__("FUN_002afce8");
    void GameFn_003896f8(void) __asm__("FUN_003896f8");
    void GameFn_00318ce0(void) __asm__("FUN_00318ce0");
    void GameFn_00407478(void) __asm__("FUN_00407478");
    void GameFn_002baf40(void) __asm__("FUN_002baf40");
    void GameFn_0012c2d0(void) __asm__("FUN_0012c2d0");
    void GameFn_002ef4c0(void*) __asm__("FUN_002ef4c0");
    void GameFn_00228700(s32) __asm__("FUN_00228700");
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    void GameFn_00253f98(void*, void*, s32) __asm__("FUN_00253f98");
    void GameFn_00289c20(void) __asm__("FUN_00289c20");
    void GameFn_0025ba40(void) __asm__("FUN_0025ba40");
    s32 GameFn_00255308(s32) __asm__("FUN_00255308");
    void GameFn_00365898(void) __asm__("FUN_00365898");
    void GameFn_002e9c50(void) __asm__("FUN_002e9c50");
    void GameFn_0025eab8(void) __asm__("FUN_0025eab8");
    void GameFn_00243350(void) __asm__("FUN_00243350");
    void GameFn_002a9568(void) __asm__("FUN_002a9568");
    void GameFn_0036ae10(void) __asm__("FUN_0036ae10");
    void GameFn_0018ccd8(void) __asm__("FUN_0018ccd8");
    void GameFn_00166ae0(void) __asm__("FUN_00166ae0");
    void GameFn_00225b08(void) __asm__("FUN_00225b08");
    void GameFn_00187770(void) __asm__("FUN_00187770");
    void GameFn_001755e0(void) __asm__("FUN_001755e0");
    void GameFn_0022d098(void) __asm__("FUN_0022d098");
    void GameFn_00273668(void) __asm__("FUN_00273668");
    void GameFn_002fcc40(void) __asm__("FUN_002fcc40");
    void GameFn_00255d88(void) __asm__("FUN_00255d88");
    void GameFn_002559c8(void) __asm__("FUN_002559c8");
    void GameFn_00378dd8(void*) __asm__("FUN_00378dd8");
    void GameFn_003cbe90(void*) __asm__("FUN_003cbe90");
    u32 GetPad(s32) __asm__("FUN_002852a8");
    void GameFn_002837f0(u32, s32) __asm__("FUN_002837f0");
    void cDMAudio_ChangeMusicMode(void*, s32) __asm__("FUN_002fa908");
    void GameFn_0031bf18(void*) __asm__("FUN_0031bf18");
    void GameFn_00437ae8(void) __asm__("FUN_00437ae8");
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void GameFn_0023b860(void*) __asm__("FUN_0023b860");
    void GameFn_003cc0d8(s32) __asm__("FUN_003cc0d8");
    void GameFn_003cc0e0(s32) __asm__("FUN_003cc0e0");
    void GameFn_001e80e0(void) __asm__("FUN_001e80e0");
    void GameFn_003a6858(void) __asm__("FUN_003a6858");
    void Audio_SetE18(void*) __asm__("FUN_002fa518");
    void GameFn_002435b8(void) __asm__("FUN_002435b8");
    void GameFn_0025dae0(void) __asm__("FUN_0025dae0");
    void GameFn_0025bb58(void) __asm__("FUN_0025bb58");
    void GameFn_00256a48(s32) __asm__("FUN_00256a48");
    void GameFn_00256b08(void) __asm__("FUN_00256b08");
    void GameFn_0018f5d0(void) __asm__("FUN_0018f5d0");
    void GameFn_0024d728(void) __asm__("FUN_0024d728");
    void GameFn_002f4938(void) __asm__("FUN_002f4938");
    void GameFn_003cb800(void) __asm__("FUN_003cb800");
    void GameFn_00117110(void*) __asm__("FUN_00117110");
    void GameFn_0022be28(void) __asm__("FUN_0022be28");
    extern "C" void GameFn_003da448(void) __asm__("FUN_003da448");
    void GameFn_00166c68(void) __asm__("FUN_00166c68");
    void GameFn_004740b0(void*) __asm__("FUN_004740b0");
    void GameFn_0047e9c0(void*) __asm__("FUN_0047e9c0");
    void GameFn_0047ea18(void*) __asm__("FUN_0047ea18");
    void GameFn_0047ea70(void*) __asm__("FUN_0047ea70");
    void* CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
    void* SetRGBA(void*, s32, s32, s32, s32) __asm__("FUN_003287d8");
    void* GameFn_0021dbf0(const char*) __asm__("FUN_0021dbf0");
    s32 GameFn_0021cd20(s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_0021cd20");
    void GameFn_0021dad8(s32) __asm__("FUN_0021dad8");
    void GameFn_003b6918(u32, const char*, s32) __asm__("FUN_003b6918");
    void GameFn_003ae720(void) __asm__("FUN_003ae720");
    void GameFn_003ad818(void) __asm__("FUN_003ad818");
    void Audio_SetCB0(void*, u32) __asm__("FUN_002fa8e8");
    void CCamera_SetFadeColour(void*, s32, s32, s32) __asm__("FUN_0037c3f8");
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void GameFn_003e5cf8(void) __asm__("FUN_003e5cf8");
    void CPad_UpdatePads(void) __asm__("FUN_00284390");
    void GameFn_002aac20(void*, s32) __asm__("FUN_002aac20");
    void GameFn_00280450(void*) __asm__("FUN_00280450");
    void GameFn_003ac960(void) __asm__("FUN_003ac960");
    void GameFn_003b5138(u32) __asm__("FUN_003b5138");
    void GameFn_00367450(void*) __asm__("FUN_00367450");
    void GameFn_002f4d98(void) __asm__("FUN_002f4d98");
    void GameFn_003cb9d8(void) __asm__("FUN_003cb9d8");
    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
    void GameFn_002e4428(void*) __asm__("FUN_002e4428");
    void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
    void GameFn_002fcc38(void) __asm__("FUN_002fcc38");
    void GameFn_002fcc50(void) __asm__("FUN_002fcc50");
    void GameFn_002850b0(void) __asm__("FUN_002850b0");
    void GameFn_00228840(void) __asm__("FUN_00228840");
    void GameFn_003e3720(void) __asm__("FUN_003e3720");
    void GameFn_00244d48(void) __asm__("FUN_00244d48");
    void GameFn_003a6860(void) __asm__("FUN_003a6860");
    void GameFn_0022d1f8(void) __asm__("FUN_0022d1f8");
    void GameFn_002e9d00(void) __asm__("FUN_002e9d00");
    void GameFn_002a9578(void) __asm__("FUN_002a9578");
    void GameFn_00407590(void) __asm__("FUN_00407590");
    void GameFn_002baf78(void) __asm__("FUN_002baf78");
    void GameFn_0012c370(void) __asm__("FUN_0012c370");
    void GameFn_00279240(void) __asm__("FUN_00279240");
    void GameFn_001e9c90(void) __asm__("FUN_001e9c90");
    void GameFn_002bd478(void*) __asm__("FUN_002bd478");
    void GameFn_002afe80(s32) __asm__("FUN_002afe80");
    void GameFn_002f4d78(void) __asm__("FUN_002f4d78");
    void GameFn_002f4cf0(void) __asm__("FUN_002f4cf0");
    void GameFn_002c0d88(void) __asm__("FUN_002c0d88");
    void GameFn_003da278(void) __asm__("FUN_003da278");
    void GameFn_0025f140(void) __asm__("FUN_0025f140");
    void GameFn_0018cd88(void) __asm__("FUN_0018cd88");
    void GameFn_00243730(void) __asm__("FUN_00243730");
    void GameFn_001878f0(void) __asm__("FUN_001878f0");
    void GameFn_0023b260(void) __asm__("FUN_0023b260");
    void GameFn_001933c0(void) __asm__("FUN_001933c0");
    void GameFn_00408c30(void*) __asm__("FUN_00408c30");
    void GameFn_001dd978(void) __asm__("FUN_001dd978");
    void GameFn_0025bba8(void) __asm__("FUN_0025bba8");
    void GameFn_0036afd0(void) __asm__("FUN_0036afd0");
    void GameFn_00167610(void) __asm__("FUN_00167610");
    void GameFn_00225b38(void) __asm__("FUN_00225b38");
    void GameFn_001ccec0(void*) __asm__("FUN_001ccec0");
    void GameFn_0040ce30(void) __asm__("FUN_0040ce30");
    void GameFn_0024c428(void) __asm__("FUN_0024c428");
    void GameFn_00175620(void) __asm__("FUN_00175620");
    void GameFn_0027e1c8(void) __asm__("FUN_0027e1c8");
    void GameFn_0027c308(void) __asm__("FUN_0027c308");
    void GameFn_0038d710(void) __asm__("FUN_0038d710");
    void GameFn_0038d7a0(void) __asm__("FUN_0038d7a0");
    void GameFn_002ef6a8(void*) __asm__("FUN_002ef6a8");
    void GameFn_00430148(void) __asm__("FUN_00430148");
    void GameFn_0040a9e0(void) __asm__("FUN_0040a9e0");
    void GameFn_00433008(void) __asm__("FUN_00433008");
    void GameFn_00433188(void) __asm__("FUN_00433188");

    void CTimer_Update(void) __asm__("FUN_002f4960");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");

    void Game_ValidateVersion(void) __asm__("FUN_003b99c0");
    s32 Game_InitialiseOnceBeforeRW(void) __asm__("FUN_003b99d0");
    s32 Game_InitialiseRenderWare(void) __asm__("FUN_003b99f8");
    s32 Game_InitialiseOnceAfterRW(void) __asm__("FUN_003b9ae0");
    s32 Game_Initialise(const char* datFile) __asm__("FUN_003b9b60");
    s32 Game_ReInitGameObjectVariables(s32 bRestart) __asm__("FUN_003ba0c8");
    void Game_ShutDownForRestart(void) __asm__("FUN_003ba350");
    void Game_Process(void) __asm__("FUN_003ba8d8");
    s32 Game_CanSeeWaterFromCurrArea(void) __asm__("FUN_003bacc0");
    s32 Game_CanSeeWaterArea(void) __asm__("FUN_003bacf8");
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
    void* camera = CameraCreate(screenWidth, screenHeight, 1); // CameraCreate
    Scene_camera = camera;
    if (camera == NULL) {
        return 0;
    }

    RwCameraSetFarClipPlane(2000.0f, camera); // RwCameraSetFarClipPlane
    RwCameraSetNearClipPlane(0.9f, Scene_camera); // RwCameraSetNearClipPlane
    CameraSize(0.7f, 1.3333334f, Scene_camera, 0); // CameraSize
    GameFn_001a6920();
    GameFn_0036d838();
    GameFn_003a5770();
    GameFn_003321f0();
    Font_Init(0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    GameFn_0031bd98(TheHud, 0);
    return 1;
}
#else
void Game_ValidateVersion(void) {
    u8 buf[0x120];
}

s32 Game_InitialiseOnceBeforeRW(void) {
    CFileMgr_Initialise();
    CdStreamInit(6);
    return 1;
}

s32 Game_InitialiseRenderWare(void) {
    Game_ValidateVersion();
    void* camera = CameraCreate(0x280, 0x1C0, 1);
    Scene_camera = camera;
    if (camera == NULL) {
        return 0;
    }
    RwCameraSetFarClipPlane(2000.0f, camera);
    RwCameraSetNearClipPlane(0.9f, Scene_camera);
    CameraSize(0.7f, 1.3333334f, Scene_camera, 0);
    GameFn_001a6920();
    GameFn_0036d838();
    GameFn_003a5770();
    GameFn_003321f0();
    Font_Init(0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    GameFn_0031bd98(TheHud, 0);
    return 1;
}
#endif

#ifdef NON_MATCHING
s32 CGame::InitialiseOnceAfterRW(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    GameFn_003fa960(gTextObject);
    GameFn_003b74d0(CMenuManager_GetInstance());
    CTimer_Initialise();
    GameFn_001b0578(gWeaponModels);
    Audio_Initialise(DMAudio);
    return 1;
}

s32 CGame::Initialise(const char* datFile) {
    GameFn_0021df88();
    StrCpy(gGame_00749110, datFile);
    GameFn_001a9930(gGame_00480550, 0x40000040);
    GameFn_00288100();
    CGame_currLevel = 1;
    CGame_currArea = 0;
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, GameFn_0021deb0(), 0);
    GameFn_0024c400();
    GameFn_0036d428();
    GameFn_003775d0(TheCamera);
    GameFn_0037c6d0(TheCamera, Scene_camera);
    GameFn_0021af40();
    GameFn_00244d00();
    GameFn_003e3638();
    GameFn_003e5cb0();
    GameFn_0042c2e8();
    GameFn_0023b218();
    GameFn_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    GameFn_00104988(gpEmpireHudList);
    GameFn_003b1070();
    GameFn_002fcc28();
    GameFn_00370db0();
    GameFn_0018f570();
    GameFn_0027dc40();
    GameFn_001e81c8();
    GameFn_004379e0();
    GameFn_001dd8f0();
    GameFn_003da400();
    GameFn_001aaa90();
    for (s32 playerIndex = 0; playerIndex < 1; playerIndex++) {
        GameFn_002472b0(gPlayers + playerIndex * 0x190);
    }
    GameFn_002653e0(120.0f);
    gGame_004CD424 = 500.0f;
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF70, 0, 0);
    CStreaming_LoadAllRequestedModels(0);
    GameFn_003cb880();
    GameFn_003cb828();
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_LoadAllRequestedModels(0);
    GameFn_003ab6d8();
    GameFn_002791d0();
    GameFn_003cb8a8();
    CStreaming_LoadAllRequestedModels(0);
    GameFn_0035c0c8();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, 0, 0);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00110928(gRadar);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00110a90(gRadar);
    GameFn_002c0d40();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF80, 0, 0);
    GameFn_0040a358();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, 0, 0);
    GameFn_002afce8();
    PlayerInFocus = 0;
    GameFn_003896f8();
    GameFn_00318ce0();
    GameFn_00407478();
    GameFn_002baf40();
    GameFn_0012c2d0();
    GameFn_002ef4c0(gGame_0051F710);
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF98, 0, 0);
    if (gGame_0048A620 != 0) {
        gGame_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    GameFn_00228700(1000);
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        for (u32* node = CTheScripts_pActiveScripts; node != NULL; node = reinterpret_cast<u32*>(*node)) {
            if (reinterpret_cast<u8*>(node)[0x20A] != 0) {
                GameFn_00253f98(CTheScripts_MissionCleanUp, node, 1);
            }
        }
    }
    GameFn_00289c20();
    GameFn_0025ba40();
    s32 result = GameFn_00255308(CMenuManager_m_bWantToLoad);
    CMenuManager_m_bWantToLoad = 0;
    GameFn_00365898();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, 0, 0);
    GameFn_002e9c50();
    GameFn_0025eab8();
    GameFn_00243350();
    GameFn_002a9568();
    GameFn_0036ae10();
    GameFn_0018ccd8();
    GameFn_00166ae0();
    GameFn_00225b08();
    GameFn_00187770();
    GameFn_001755e0();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFA8, 0, 0);
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFC8, 0, 0);
    GameFn_0022d098();
    GameFn_00273668();
    GameFn_002fcc40();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFE8, GameFn_0021deb0(), 0);
    GameFn_00255d88();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFF8, 0, 0);
    GameFn_002559c8();
    GameFn_0021e170(gGame_004BCF40, gGame_004BD010, 0, 0);
    GameFn_00378dd8(TheCamera);
    GameFn_0021e170(gGame_004BCF40, gGame_004BD028, 0, 0);
    GameFn_003cbe90(TheCamera + 0x30);
    GameFn_0021e170(gGame_004BCF40, gGame_004BD058, 0, 0);
    gGame_004CD614 = CGame_currLevel;
    GameFn_002837f0(GetPad(0), 1);
    GameFn_002837f0(GetPad(1), 1);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return result;
}

s32 CGame::ReInitGameObjectVariables(s32 bRestart) {
    GameFn_00228700(1000);
    GameFn_0024c400();
    GameFn_003775d0(TheCamera);
    GameFn_0037c6d0(TheCamera, Scene_camera);
    GameFn_0021af40();
    GameFn_003e3638();
    GameFn_0023b218();
    GameFn_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    GameFn_00104988(gpEmpireHudList);
    GameFn_00370db0();
    gGame_004CD2D0 = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    GameFn_0031bf18(TheHud);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00110928(gRadar);
    GameFn_00437ae8();
    GameFn_002653e0(120.0f);
    gGame_004CD424 = 500.0f;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    GameFn_0023b860(pWorldLevel);
    GameFn_003cc0d8(0);
    GameFn_003cc0e0(1);
    GameFn_003cc0e0(2);
    CStreaming_LoadAllRequestedModels(0);
    CGame_currArea = 0;
    GameFn_002791d0();
    GameFn_002c0d40();
    GameFn_002afce8();
    u8* player = gPlayers;
    for (s16 playerIndex = 0; playerIndex < 1; playerIndex++) {
        GameFn_002472b0(player);
        player += 0x190;
    }
    PlayerInFocus = 0;
    GameFn_002baf40();
    GameFn_0012c2d0();
    GameFn_00289c20();
    GameFn_002ef4c0(gGame_0051F710);
    s32 result = GameFn_00255308(bRestart);
    GameFn_00365898();
    CTimer_Initialise();
    GameFn_003da400();
    GameFn_002e9c50();
    GameFn_00243350();
    GameFn_002a9568();
    GameFn_001dd8f0();
    if (bRestart == 0) {
        GameFn_0025ba40();
    }
    GameFn_00166ae0();
    GameFn_00225b08();
    GameFn_00187770();
    GameFn_00244d00();
    GameFn_001e80e0();
    GameFn_0025eab8();
    GameFn_0022d098();
    GameFn_003a6858();
    GameFn_002837f0(GetPad(0), 1);
    GameFn_002837f0(GetPad(1), 1);
    return result;
}
#else
s32 Game_InitialiseOnceAfterRW(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    GameFn_003fa960(gTextObject);
    GameFn_003b74d0(CMenuManager_GetInstance());
    CTimer_Initialise();
    GameFn_001b0578(gWeaponModels);
    Audio_Initialise(DMAudio);
    return 1;
}

s32 Game_Initialise(const char* datFile) {
    GameFn_0021df88();
    StrCpy(gGame_00749110, datFile);
    GameFn_001a9930(gGame_00480550, 0x40000040);
    GameFn_00288100();
    CGame_currLevel = 1;
    CGame_currArea = 0;
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, GameFn_0021deb0(), 0);
    GameFn_0024c400();
    GameFn_0036d428();
    GameFn_003775d0(TheCamera);
    GameFn_0037c6d0(TheCamera, Scene_camera);
    GameFn_0021af40();
    GameFn_00244d00();
    GameFn_003e3638();
    GameFn_003e5cb0();
    GameFn_0042c2e8();
    GameFn_0023b218();
    GameFn_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    GameFn_00104988(gpEmpireHudList);
    GameFn_003b1070();
    GameFn_002fcc28();
    GameFn_00370db0();
    GameFn_0018f570();
    GameFn_0027dc40();
    GameFn_001e81c8();
    GameFn_004379e0();
    GameFn_001dd8f0();
    GameFn_003da400();
    GameFn_001aaa90();
    for (s32 i = 0; i < 1; i++) {
        GameFn_002472b0(gPlayers + i * 0x190);
    }
    GameFn_002653e0(120.0f);
    gGame_004CD424 = 500.0f;
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF70, 0, 0);
    CStreaming_LoadAllRequestedModels(0);
    GameFn_003cb880();
    GameFn_003cb828();
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_LoadAllRequestedModels(0);
    GameFn_003ab6d8();
    GameFn_002791d0();
    GameFn_003cb8a8();
    CStreaming_LoadAllRequestedModels(0);
    GameFn_0035c0c8();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, 0, 0);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00110928(gRadar);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00110a90(gRadar);
    GameFn_002c0d40();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF80, 0, 0);
    GameFn_0040a358();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, 0, 0);
    GameFn_002afce8();
    PlayerInFocus = 0;
    GameFn_003896f8();
    GameFn_00318ce0();
    GameFn_00407478();
    GameFn_002baf40();
    GameFn_0012c2d0();
    GameFn_002ef4c0(gGame_0051F710);
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF98, 0, 0);
    if (gGame_0048A620 != 0) {
        gGame_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    GameFn_00228700(1000);
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        for (u32* node = CTheScripts_pActiveScripts; node != NULL; node = (u32*)*node) {
            if (*((u8*)node + 0x20A) != 0) {
                GameFn_00253f98(CTheScripts_MissionCleanUp, node, 1);
            }
        }
    }
    GameFn_00289c20();
    GameFn_0025ba40();
    s32 res = GameFn_00255308(CMenuManager_m_bWantToLoad);
    CMenuManager_m_bWantToLoad = 0;
    GameFn_00365898();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCF58, 0, 0);
    GameFn_002e9c50();
    GameFn_0025eab8();
    GameFn_00243350();
    GameFn_002a9568();
    GameFn_0036ae10();
    GameFn_0018ccd8();
    GameFn_00166ae0();
    GameFn_00225b08();
    GameFn_00187770();
    GameFn_001755e0();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFA8, 0, 0);
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFC8, 0, 0);
    GameFn_0022d098();
    GameFn_00273668();
    GameFn_002fcc40();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFE8, GameFn_0021deb0(), 0);
    GameFn_00255d88();
    GameFn_0021e170(gGame_004BCF40, gGame_004BCFF8, 0, 0);
    GameFn_002559c8();
    GameFn_0021e170(gGame_004BCF40, gGame_004BD010, 0, 0);
    GameFn_00378dd8(TheCamera);
    GameFn_0021e170(gGame_004BCF40, gGame_004BD028, 0, 0);
    GameFn_003cbe90(TheCamera + 0x30);
    GameFn_0021e170(gGame_004BCF40, gGame_004BD058, 0, 0);
    gGame_004CD614 = CGame_currLevel;
    GameFn_002837f0(GetPad(0), 1);
    GameFn_002837f0(GetPad(1), 1);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return res;
}

s32 Game_ReInitGameObjectVariables(s32 bRestart) {
    GameFn_00228700(1000);
    GameFn_0024c400();
    GameFn_003775d0(TheCamera);
    GameFn_0037c6d0(TheCamera, Scene_camera);
    GameFn_0021af40();
    GameFn_003e3638();
    GameFn_0023b218();
    GameFn_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    GameFn_00104988(gpEmpireHudList);
    GameFn_00370db0();
    gGame_004CD2D0 = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    GameFn_0031bf18(TheHud);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00110928(gRadar);
    GameFn_00437ae8();
    GameFn_002653e0(120.0f);
    gGame_004CD424 = 500.0f;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    GameFn_0023b860(pWorldLevel);
    GameFn_003cc0d8(0);
    GameFn_003cc0e0(1);
    GameFn_003cc0e0(2);
    CStreaming_LoadAllRequestedModels(0);
    CGame_currArea = 0;
    GameFn_002791d0();
    GameFn_002c0d40();
    GameFn_002afce8();
    u8* player = gPlayers;
    for (s16 i = 0; i < 1; i++) {
        GameFn_002472b0(player);
        player += 0x190;
    }
    PlayerInFocus = 0;
    GameFn_002baf40();
    GameFn_0012c2d0();
    GameFn_00289c20();
    GameFn_002ef4c0(gGame_0051F710);
    s32 res = GameFn_00255308(bRestart);
    GameFn_00365898();
    CTimer_Initialise();
    GameFn_003da400();
    GameFn_002e9c50();
    GameFn_00243350();
    GameFn_002a9568();
    GameFn_001dd8f0();
    if (bRestart == 0) {
        GameFn_0025ba40();
    }
    GameFn_00166ae0();
    GameFn_00225b08();
    GameFn_00187770();
    GameFn_00244d00();
    GameFn_001e80e0();
    GameFn_0025eab8();
    GameFn_0022d098();
    GameFn_003a6858();
    GameFn_002837f0(GetPad(0), 1);
    GameFn_002837f0(GetPad(1), 1);
    return res;
}
#endif

#ifdef NON_MATCHING
void CGame::ShutDownForRestart(void) {
    Audio_SetE18(DMAudio);
    GameFn_002435b8();
    u8* player = gPlayers;
    for (s16 playerIndex = 0; playerIndex < 1; playerIndex++) {
        GameFn_002472b0(player);
        player += 0x190;
    }
    GameFn_0025dae0();
    GameFn_0025bb58();
    GameFn_00256a48(0);
    GameFn_00256b08();
    GameFn_0018f5d0();
    GameFn_0024d728();
    GameFn_002f4938();
    GameFn_003cb800();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00117110(gRadar);
    GameFn_0022be28();
    GameFn_0042c2e8();
    GameFn_003da448();
    GameFn_00166c68();
    GameFn_004740b0(ms_pPedPool);
    GameFn_0047e9c0(ms_pVehiclePool);
    GameFn_0047ea18(ms_pObjectPool);
    GameFn_0047ea70(gGame_00487AA8);
}
#else
void Game_ShutDownForRestart(void) {
    Audio_SetE18(DMAudio);
    GameFn_002435b8();
    u8* player = gPlayers;
    for (s16 i = 0; i < 1; i++) {
        GameFn_002472b0(player);
        player += 0x190;
    }
    GameFn_0025dae0();
    GameFn_0025bb58();
    GameFn_00256a48(0);
    GameFn_00256b08();
    GameFn_0018f5d0();
    GameFn_0024d728();
    GameFn_002f4938();
    GameFn_003cb800();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    GameFn_00117110(gRadar);
    GameFn_0022be28();
    GameFn_0042c2e8();
    GameFn_003da448();
    GameFn_00166c68();
    GameFn_004740b0(ms_pPedPool);
    GameFn_0047e9c0(ms_pVehiclePool);
    GameFn_0047ea18(ms_pObjectPool);
    GameFn_0047ea70(gGame_00487AA8);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (s6/s7/s8 GCSE register allocation diff only)
void CGame::InitialiseWhenRestarting(void) {
    u8 rect[16];
    u8 color[16];
    CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, rect);
    SetRGBA(color, 0xFF, 0xFF, 0xFF, 0xFF);
    gGame_0048748C = 0;
    gGame_0048748D = 0;
    gGame_0048748E = 0;
    CTimer_Initialise();
    if (b_FoundRecentSavedGameWantToLoad == 1 || CMenuManager_m_bWantToLoad == 0) {
        GameFn_0021dbf0(gGame_004BD068);
        GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
        GameFn_0021dad8(1);
        GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
        GameFn_0021dad8(1);
        if (CMenuManager_m_bWantToLoad != 0 || b_FoundRecentSavedGameWantToLoad != 0) {
            GameFn_003ae720();
            for (s32 i = 0; i < 40; i++) {
                GameFn_003b6918(CMenuManager_GetInstance(), gGame_004BD070, 1);
            }
        } else {
            for (s32 i = 0; i < 40; i++) {
                GameFn_003b6918(CMenuManager_GetInstance(), gGame_004BD078, 1);
            }
        }
    }
    b_FoundRecentSavedGameWantToLoad = 0;
    GameFn_003775d0(TheCamera);
    if (CMenuManager_m_bWantToLoad != 0) {
        GameFn_003ae720();
    }
    s32 res = Game_ReInitGameObjectVariables(CMenuManager_m_bWantToLoad);
    if (CMenuManager_m_bWantToLoad != 0) {
        GameFn_003ad818();
        if (res == 1) {
            Audio_SetCB0(DMAudio, m_snTimeInMilliseconds);
            GameFn_0022d098();
            GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            GameFn_0021dad8(1);
            GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            GameFn_0021dad8(1);
            for (s32 i = 0; i < 70; i++) {
                GameFn_003b6918(CMenuManager_GetInstance(), gGame_004BD080, 1);
            }
        } else if (gGame_004CD610 != 0) {
            gGame_004CD610 = 0;
            GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            GameFn_0021dad8(1);
            GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            GameFn_0021dad8(1);
            for (s32 i = 0; i < 70; i++) {
                GameFn_003b6918(CMenuManager_GetInstance(), gGame_004BD088, 1);
            }
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            Game_ShutDownForRestart();
            CTimer_Stop();
            CTimer_Initialise();
            Game_ReInitGameObjectVariables(0);
            CGame_currLevel = 0;
            GameFn_003e5cf8();
        } else {
            GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            GameFn_0021dad8(1);
            GameFn_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            GameFn_0021dad8(1);
            for (s32 i = 0; i < 70; i++) {
                GameFn_003b6918(CMenuManager_GetInstance(), gGame_004BD090, 1);
            }
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            Game_ShutDownForRestart();
            CTimer_Stop();
            CTimer_Initialise();
            Game_ReInitGameObjectVariables(0);
            CGame_currLevel = 0;
            GameFn_003e5cf8();
        }
    }
    CMenuManager_m_bWantToLoad = 1;
    CTimer_Update();
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    gGame_0048A63C = 0;
    gGame_0048A640 = 0;
    gGame_0048A648 = 0;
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
        GameFn_00255d88();
        GameFn_002559c8();
        GameFn_00378dd8(TheCamera);
        GameFn_003cbe90(TheCamera + 0x30);
        gGame_0051C395 = 0;
        GameFn_00378dd8(TheCamera);
        GameFn_003cbe90(TheCamera + 0x30);
        CMenuManager_m_bWantToLoad = 0;
    }
    CPad_UpdatePads();
    AudioManagerState* audio = reinterpret_cast<AudioManagerState*>(gVolatileHeap);
    if (audio->state == 1 && audio->subState == 0) {
        GameFn_002aac20(audio, 0);
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    GameFn_00280450(gGameState);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    FrontEndState* frontEnd = reinterpret_cast<FrontEndState*>(gGameState);
    if (frontEnd->gamePaused == 0 && m_CodePause == 0) {
        if (gGame_00489F08 != 0) {
            GameFn_003ac960();
            gGame_00489F08 = 0;
        }
        GameFn_003b5138(CMenuManager_GetInstance());
    }
    if (CMenuManager_m_bWantToLoad == 0 && gGame_00486DF0 == 0) {
        GameFn_00367450(TheZones);
        GameFn_002f4d98();
        GameFn_003cb9d8();
        GameFn_002f4d98();
    }
    gGame_00488050 = 0;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    GameFn_002e4428(gpEmpireMgr);
    if (m_UserPause == 0 && m_CodePause == 0) {
        CSprite2d_InitPerFrame();
        GameFn_002fcc38();
        GameFn_002fcc50();
        GameFn_002850b0();
        if (gGame_0048A620 == 0) {
            GameFn_00228840();
        }
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_003e3720();
        }
        GameFn_002559c8();
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_00244d48();
            GameFn_003a6860();
            GameFn_0022d1f8();
            GameFn_002e9d00();
            GameFn_002a9578();
            GameFn_00407590();
            GameFn_002baf78();
            GameFn_0012c370();
        }
        GameFn_00279240();
        GameFn_001e9c90();
        GameFn_002bd478(gFireManager);
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_002f4d98();
            GameFn_002afe80(1);
            GameFn_002f4d78();
            GameFn_002f4cf0();
        }
        GameFn_002c0d88();
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        frontEnd = reinterpret_cast<FrontEndState*>(gGameState);
        if (frontEnd->menuActive == 0) {
            GameFn_003da278();
        }
        GameFn_0025f140();
        GameFn_0018cd88();
        GameFn_00243730();
        GameFn_001878f0();
        if (CMenuManager_m_bWantToLoad == 0 && gGame_00486DF0 == 0) {
            GameFn_0023b260();
        }
        GameFn_001933c0();
        GameFn_00408c30(gGame_00716600);
        GameFn_001dd978();
        GameFn_0025bba8();
        GameFn_0036afd0();
        GameFn_00167610();
        GameFn_00225b38();
        GameFn_001ccec0(gTimeCycle);
        GameFn_0040ce30();
        if (CMenuManager_m_bWantToLoad == 0 && CMenuManager_m_bWantToRestart == 0) {
            GameFn_00378dd8(TheCamera);
        }
        GameFn_0024c428();
        GameFn_00175620();
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_0027e1c8();
            GameFn_0027c308();
            GameFn_0038d710();
            GameFn_0038d7a0();
            GameFn_002ef6a8(gGame_0051F710);
        }
        GameFn_00430148();
        GameFn_0040a9e0();
        GameFn_00433008();
        GameFn_00433188();
    }
}

s32 CGame::CanSeeWaterFromCurrArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 4 || CGame_currArea == 2 || CGame_currArea == 1);
}
#else
void Game_Process(void) {
    if (CMenuManager_m_bWantToLoad != 0) {
        GameFn_00255d88();
        GameFn_002559c8();
        GameFn_00378dd8(TheCamera);
        GameFn_003cbe90(TheCamera + 0x30);
        gGame_0051C395 = 0;
        GameFn_00378dd8(TheCamera);
        GameFn_003cbe90(TheCamera + 0x30);
        CMenuManager_m_bWantToLoad = 0;
    }
    CPad_UpdatePads();
    u8* audio = gVolatileHeap;
    if (*(u32*)(audio + 0x12C) == 1 && *(u32*)(audio + 0x130) == 0) {
        GameFn_002aac20(audio, 0);
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    GameFn_00280450(gGameState);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)((u8*)gGameState + 0x20) == 0 && m_CodePause == 0) {
        if (gGame_00489F08 != 0) {
            GameFn_003ac960();
            gGame_00489F08 = 0;
        }
        GameFn_003b5138(CMenuManager_GetInstance());
    }
    if (CMenuManager_m_bWantToLoad == 0 && gGame_00486DF0 == 0) {
        GameFn_00367450(TheZones);
        GameFn_002f4d98();
        GameFn_003cb9d8();
        GameFn_002f4d98();
    }
    gGame_00488050 = 0;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    GameFn_002e4428(gpEmpireMgr);
    if (m_UserPause == 0 && m_CodePause == 0) {
        CSprite2d_InitPerFrame();
        GameFn_002fcc38();
        GameFn_002fcc50();
        GameFn_002850b0();
        if (gGame_0048A620 == 0) {
            GameFn_00228840();
        }
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_003e3720();
        }
        GameFn_002559c8();
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_00244d48();
            GameFn_003a6860();
            GameFn_0022d1f8();
            GameFn_002e9d00();
            GameFn_002a9578();
            GameFn_00407590();
            GameFn_002baf78();
            GameFn_0012c370();
        }
        GameFn_00279240();
        GameFn_001e9c90();
        GameFn_002bd478(gFireManager);
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_002f4d98();
            GameFn_002afe80(1);
            GameFn_002f4d78();
            GameFn_002f4cf0();
        }
        GameFn_002c0d88();
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)((u8*)gGameState + 0x1C) == 0) {
            GameFn_003da278();
        }
        GameFn_0025f140();
        GameFn_0018cd88();
        GameFn_00243730();
        GameFn_001878f0();
        if (CMenuManager_m_bWantToLoad == 0 && gGame_00486DF0 == 0) {
            GameFn_0023b260();
        }
        GameFn_001933c0();
        GameFn_00408c30(gGame_00716600);
        GameFn_001dd978();
        GameFn_0025bba8();
        GameFn_0036afd0();
        GameFn_00167610();
        GameFn_00225b38();
        GameFn_001ccec0(gTimeCycle);
        GameFn_0040ce30();
        if (CMenuManager_m_bWantToLoad == 0 && CMenuManager_m_bWantToRestart == 0) {
            GameFn_00378dd8(TheCamera);
        }
        GameFn_0024c428();
        GameFn_00175620();
        if (CMenuManager_m_bWantToLoad == 0) {
            GameFn_0027e1c8();
            GameFn_0027c308();
            GameFn_0038d710();
            GameFn_0038d7a0();
            GameFn_002ef6a8(gGame_0051F710);
        }
        GameFn_00430148();
        GameFn_0040a9e0();
        GameFn_00433008();
        GameFn_00433188();
    }
}
s32 Game_CanSeeWaterFromCurrArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 4 || CGame_currArea == 2 || CGame_currArea == 1);
}
#endif

#ifdef NON_MATCHING
s32 CGame::CanSeeWaterArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 2 || CGame_currArea == 1);
}
#else
s32 Game_CanSeeWaterArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 2 || CGame_currArea == 1);
}
#endif
