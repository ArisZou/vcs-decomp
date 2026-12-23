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
    extern void* D_00487AA8;
    extern u8 D_0048748C;
    extern u8 D_0048748D;
    extern u8 D_0048748E;
    extern u32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
    extern u32 D_004CD610;
    extern u8 D_0051C395;
    extern u32 D_0051C78C;
    extern u32 D_0051C790;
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
    extern u8 D_00749110[];
    extern u8 D_00480550[];
    extern u8 TheCamera[] __asm__("D_006F44D0");
    extern u8 TheCamera_m_matrix_pos_x[] __asm__("D_006F4500");
    extern u8 D_0051F710[];
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern u8 gFireManager[] __asm__("D_0051D7D0");
    extern u8 gVolatileHeap[] __asm__("D_0051C660");
    extern u8 D_00716600[];

    extern const char D_004BCF40[];
    extern const char D_004BCF58[];
    extern const char D_004BCF70[];
    extern const char D_004BCF80[];
    extern const char D_004BCF98[];
    extern const char D_004BCFA8[];
    extern const char D_004BCFC8[];
    extern const char D_004BCFE8[];
    extern const char D_004BCFF8[];
    extern const char D_004BD010[];
    extern const char D_004BD028[];
    extern const char D_004BD058[];
    extern const char D_004BD068[];
    extern const char D_004BD070[];
    extern const char D_004BD078[];
    extern const char D_004BD080[];
    extern const char D_004BD088[];
    extern const char D_004BD090[];

    void FUN_001790d0(void);
    void FUN_002215a0(s32);
    void* FUN_001aba60(s32, s32, s32);
    void FUN_0018f400(f32, void*);
    void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
    void FUN_001ab9e0(f32, f32, void*, s32);
    void FUN_001a6920(void);
    void FUN_0036d838(void);
    void FUN_003a5770(void);
    void FUN_003321f0(void);
    void FUN_003f3a80(s32);
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void FUN_0031bd98(void*, s32);
    void* AllocMemory(u32) __asm__("FUN_002bd148");
    void* CText_Construct(void*) __asm__("FUN_003fb340");
    void FUN_003fa960(void*);
    u32 CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void FUN_003b74d0(u32);
    void CTimer_Initialise(void) __asm__("FUN_002f4858");
    void FUN_001b0578(void*);
    void FUN_002fa390(void*);
    void FUN_0021df88(void);
    void StrCpy(void*, const char*) __asm__("FUN_0045d568");
    void FUN_001a9930(void*, u32);
    void FUN_00288100(void);
    u32 FUN_0021deb0(void);
    void FUN_0021e170(const char*, const char*, u32, s32);
    void FUN_0024c400(void);
    void FUN_0036d428(void);
    void FUN_003775d0(void*);
    void FUN_0037c6d0(void*, void*);
    void FUN_0021af40(void);
    void FUN_00244d00(void);
    void FUN_003e3638(void);
    void FUN_003e5cb0(void);
    void FUN_0042c2e8(void);
    void FUN_0023b218(void);
    void FUN_003ae990(void);
    void CEmpireHud_Alloc(void) __asm__("FUN_00470cb0");
    void FUN_00104988(void*);
    void FUN_003b1070(void);
    void FUN_002fcc28(void);
    void FUN_00370db0(void);
    void FUN_0018f570(void);
    void FUN_0027dc40(void);
    void FUN_001e81c8(void);
    void FUN_004379e0(void);
    void FUN_001dd8f0(void);
    void FUN_003da400(void);
    void FUN_001aaa90(void);
    void FUN_002472b0(void*);
    void FUN_002653e0(f32);
    s32 CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
    void FUN_003cb880(void);
    void FUN_003cb828(void);
    void FUN_003ab6d8(void);
    void FUN_002791d0(void);
    void FUN_003cb8a8(void);
    void FUN_0035c0c8(void);
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void FUN_00110928(void*);
    void FUN_00110a90(void*);
    void FUN_002c0d40(void);
    void FUN_0040a358(void);
    void FUN_002afce8(void);
    void FUN_003896f8(void);
    void FUN_00318ce0(void);
    void FUN_00407478(void);
    void FUN_002baf40(void);
    void FUN_0012c2d0(void);
    void FUN_002ef4c0(void*);
    void FUN_00228700(s32);
    s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
    void FUN_00253f98(void*, void*, s32);
    void FUN_00289c20(void);
    void FUN_0025ba40(void);
    s32 FUN_00255308(s32);
    void FUN_00365898(void);
    void FUN_002e9c50(void);
    void FUN_0025eab8(void);
    void FUN_00243350(void);
    void FUN_002a9568(void);
    void FUN_0036ae10(void);
    void FUN_0018ccd8(void);
    void FUN_00166ae0(void);
    void FUN_00225b08(void);
    void FUN_00187770(void);
    void FUN_001755e0(void);
    void FUN_0022d098(void);
    void FUN_00273668(void);
    void FUN_002fcc40(void);
    void FUN_00255d88(void);
    void FUN_002559c8(void);
    void FUN_00378dd8(void*);
    void FUN_003cbe90(void*);
    u32 GetPad(s32) __asm__("FUN_002852a8");
    void FUN_002837f0(u32, s32);
    void cDMAudio_ChangeMusicMode(void*, s32) __asm__("FUN_002fa908");
    void FUN_0031bf18(void*);
    void FUN_00437ae8(void);
    void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
    void FUN_0023b860(void*);
    void FUN_003cc0d8(s32);
    void FUN_003cc0e0(s32);
    void FUN_001e80e0(void);
    void FUN_003a6858(void);
    void FUN_002fa518(void*);
    void FUN_002435b8(void);
    void FUN_0025dae0(void);
    void FUN_0025bb58(void);
    void FUN_00256a48(s32);
    void FUN_00256b08(void);
    void FUN_0018f5d0(void);
    void FUN_0024d728(void);
    void FUN_002f4938(void);
    void FUN_003cb800(void);
    void FUN_00117110(void*);
    void FUN_0022be28(void);
    extern "C" void FUN_003da448(void);
    void FUN_00166c68(void);
    void FUN_004740b0(void*);
    void FUN_0047e9c0(void*);
    void FUN_0047ea18(void*);
    void FUN_0047ea70(void*);
    void* CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
    void* SetRGBA(void*, s32, s32, s32, s32) __asm__("FUN_003287d8");
    void* FUN_0021dbf0(const char*);
    s32 FUN_0021cd20(s32, s32, s32, s32, s32, s32, s32);
    void FUN_0021dad8(s32);
    void FUN_003b6918(u32, const char*, s32);
    void FUN_003ae720(void);
    void FUN_003ad818(void);
    void FUN_002fa8e8(void*, u32);
    void CCamera_SetFadeColour(void*, s32, s32, s32) __asm__("FUN_0037c3f8");
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void FUN_003e5cf8(void);
    void CPad_UpdatePads(void) __asm__("FUN_00284390");
    void FUN_002aac20(void*, s32);
    void FUN_00280450(void*);
    void FUN_003ac960(void);
    void FUN_003b5138(u32);
    void FUN_00367450(void*);
    void FUN_002f4d98(void);
    void FUN_003cb9d8(void);
    void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
    void FUN_002e4428(void*);
    void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
    void FUN_002fcc38(void);
    void FUN_002fcc50(void);
    void FUN_002850b0(void);
    void FUN_00228840(void);
    void FUN_003e3720(void);
    void FUN_00244d48(void);
    void FUN_003a6860(void);
    void FUN_0022d1f8(void);
    void FUN_002e9d00(void);
    void FUN_002a9578(void);
    void FUN_00407590(void);
    void FUN_002baf78(void);
    void FUN_0012c370(void);
    void FUN_00279240(void);
    void FUN_001e9c90(void);
    void FUN_002bd478(void*);
    void FUN_002afe80(s32);
    void FUN_002f4d78(void);
    void FUN_002f4cf0(void);
    void FUN_002c0d88(void);
    void FUN_003da278(void);
    void FUN_0025f140(void);
    void FUN_0018cd88(void);
    void FUN_00243730(void);
    void FUN_001878f0(void);
    void FUN_0023b260(void);
    void FUN_001933c0(void);
    void FUN_00408c30(void*);
    void FUN_001dd978(void);
    void FUN_0025bba8(void);
    void FUN_0036afd0(void);
    void FUN_00167610(void);
    void FUN_00225b38(void);
    void FUN_001ccec0(void*);
    void FUN_0040ce30(void);
    void FUN_0024c428(void);
    void FUN_00175620(void);
    void FUN_0027e1c8(void);
    void FUN_0027c308(void);
    void FUN_0038d710(void);
    void FUN_0038d7a0(void);
    void FUN_002ef6a8(void*);
    void FUN_00430148(void);
    void FUN_0040a9e0(void);
    void FUN_00433008(void);
    void FUN_00433188(void);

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
    FUN_001790d0(); // CFileMgr::Initialise
    FUN_002215a0(6); // CdStreamInit(MAX_CDCHANNELS)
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

    FUN_0018f400(2000.0f, camera); // RwCameraSetFarClipPlane
    RwCameraSetNearClipPlane(0.9f, Scene_camera); // RwCameraSetNearClipPlane
    FUN_001ab9e0(0.7f, 1.3333334f, Scene_camera, 0); // CameraSize
    FUN_001a6920();
    FUN_0036d838();
    FUN_003a5770();
    FUN_003321f0();
    FUN_003f3a80(0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    FUN_0031bd98(TheHud, 0);
    return 1;
}
#else
void FUN_003b99c0(void) {
    u8 buf[0x120];
}

s32 FUN_003b99d0(void) {
    FUN_001790d0();
    FUN_002215a0(6);
    return 1;
}

s32 FUN_003b99f8(void) {
    FUN_003b99c0();
    void* camera = FUN_001aba60(0x280, 0x1C0, 1);
    Scene_camera = camera;
    if (camera == NULL) {
        return 0;
    }
    FUN_0018f400(2000.0f, camera);
    RwCameraSetNearClipPlane(0.9f, Scene_camera);
    FUN_001ab9e0(0.7f, 1.3333334f, Scene_camera, 0);
    FUN_001a6920();
    FUN_0036d838();
    FUN_003a5770();
    FUN_003321f0();
    FUN_003f3a80(0);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    FUN_0031bd98(TheHud, 0);
    return 1;
}
#endif

#ifdef NON_MATCHING
s32 CGame::InitialiseOnceAfterRW(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    FUN_003fa960(gTextObject);
    FUN_003b74d0(CMenuManager_GetInstance());
    CTimer_Initialise();
    FUN_001b0578(gWeaponModels);
    FUN_002fa390(DMAudio);
    return 1;
}

s32 CGame::Initialise(const char* datFile) {
    FUN_0021df88();
    StrCpy(D_00749110, datFile);
    FUN_001a9930(D_00480550, 0x40000040);
    FUN_00288100();
    CGame_currLevel = 1;
    CGame_currArea = 0;
    FUN_0021e170(D_004BCF40, D_004BCF58, FUN_0021deb0(), 0);
    FUN_0024c400();
    FUN_0036d428();
    FUN_003775d0(TheCamera);
    FUN_0037c6d0(TheCamera, Scene_camera);
    FUN_0021af40();
    FUN_00244d00();
    FUN_003e3638();
    FUN_003e5cb0();
    FUN_0042c2e8();
    FUN_0023b218();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00104988(gpEmpireHudList);
    FUN_003b1070();
    FUN_002fcc28();
    FUN_00370db0();
    FUN_0018f570();
    FUN_0027dc40();
    FUN_001e81c8();
    FUN_004379e0();
    FUN_001dd8f0();
    FUN_003da400();
    FUN_001aaa90();
    for (s32 playerIndex = 0; playerIndex < 1; playerIndex++) {
        FUN_002472b0(gPlayers + playerIndex * 0x190);
    }
    FUN_002653e0(120.0f);
    D_004CD424 = 500.0f;
    FUN_0021e170(D_004BCF40, D_004BCF70, 0, 0);
    CStreaming_LoadAllRequestedModels(0);
    FUN_003cb880();
    FUN_003cb828();
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_LoadAllRequestedModels(0);
    FUN_003ab6d8();
    FUN_002791d0();
    FUN_003cb8a8();
    CStreaming_LoadAllRequestedModels(0);
    FUN_0035c0c8();
    FUN_0021e170(D_004BCF40, D_004BCF58, 0, 0);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00110928(gRadar);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00110a90(gRadar);
    FUN_002c0d40();
    FUN_0021e170(D_004BCF40, D_004BCF80, 0, 0);
    FUN_0040a358();
    FUN_0021e170(D_004BCF40, D_004BCF58, 0, 0);
    FUN_002afce8();
    PlayerInFocus = 0;
    FUN_003896f8();
    FUN_00318ce0();
    FUN_00407478();
    FUN_002baf40();
    FUN_0012c2d0();
    FUN_002ef4c0(D_0051F710);
    FUN_0021e170(D_004BCF40, D_004BCF98, 0, 0);
    if (D_0048A620 != 0) {
        D_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    FUN_00228700(1000);
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        for (u32* node = CTheScripts_pActiveScripts; node != NULL; node = reinterpret_cast<u32*>(*node)) {
            if (reinterpret_cast<u8*>(node)[0x20A] != 0) {
                FUN_00253f98(CTheScripts_MissionCleanUp, node, 1);
            }
        }
    }
    FUN_00289c20();
    FUN_0025ba40();
    s32 result = FUN_00255308(CMenuManager_m_bWantToLoad);
    CMenuManager_m_bWantToLoad = 0;
    FUN_00365898();
    FUN_0021e170(D_004BCF40, D_004BCF58, 0, 0);
    FUN_002e9c50();
    FUN_0025eab8();
    FUN_00243350();
    FUN_002a9568();
    FUN_0036ae10();
    FUN_0018ccd8();
    FUN_00166ae0();
    FUN_00225b08();
    FUN_00187770();
    FUN_001755e0();
    FUN_0021e170(D_004BCF40, D_004BCFA8, 0, 0);
    FUN_0021e170(D_004BCF40, D_004BCFC8, 0, 0);
    FUN_0022d098();
    FUN_00273668();
    FUN_002fcc40();
    FUN_0021e170(D_004BCF40, D_004BCFE8, FUN_0021deb0(), 0);
    FUN_00255d88();
    FUN_0021e170(D_004BCF40, D_004BCFF8, 0, 0);
    FUN_002559c8();
    FUN_0021e170(D_004BCF40, D_004BD010, 0, 0);
    FUN_00378dd8(TheCamera);
    FUN_0021e170(D_004BCF40, D_004BD028, 0, 0);
    FUN_003cbe90(TheCamera + 0x30);
    FUN_0021e170(D_004BCF40, D_004BD058, 0, 0);
    D_004CD614 = CGame_currLevel;
    FUN_002837f0(GetPad(0), 1);
    FUN_002837f0(GetPad(1), 1);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return result;
}

s32 CGame::ReInitGameObjectVariables(s32 bRestart) {
    FUN_00228700(1000);
    FUN_0024c400();
    FUN_003775d0(TheCamera);
    FUN_0037c6d0(TheCamera, Scene_camera);
    FUN_0021af40();
    FUN_003e3638();
    FUN_0023b218();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00104988(gpEmpireHudList);
    FUN_00370db0();
    D_004CD2D0 = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    FUN_0031bf18(TheHud);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00110928(gRadar);
    FUN_00437ae8();
    FUN_002653e0(120.0f);
    D_004CD424 = 500.0f;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    FUN_0023b860(pWorldLevel);
    FUN_003cc0d8(0);
    FUN_003cc0e0(1);
    FUN_003cc0e0(2);
    CStreaming_LoadAllRequestedModels(0);
    CGame_currArea = 0;
    FUN_002791d0();
    FUN_002c0d40();
    FUN_002afce8();
    u8* player = gPlayers;
    for (s16 playerIndex = 0; playerIndex < 1; playerIndex++) {
        FUN_002472b0(player);
        player += 0x190;
    }
    PlayerInFocus = 0;
    FUN_002baf40();
    FUN_0012c2d0();
    FUN_00289c20();
    FUN_002ef4c0(D_0051F710);
    s32 result = FUN_00255308(bRestart);
    FUN_00365898();
    CTimer_Initialise();
    FUN_003da400();
    FUN_002e9c50();
    FUN_00243350();
    FUN_002a9568();
    FUN_001dd8f0();
    if (bRestart == 0) {
        FUN_0025ba40();
    }
    FUN_00166ae0();
    FUN_00225b08();
    FUN_00187770();
    FUN_00244d00();
    FUN_001e80e0();
    FUN_0025eab8();
    FUN_0022d098();
    FUN_003a6858();
    FUN_002837f0(GetPad(0), 1);
    FUN_002837f0(GetPad(1), 1);
    return result;
}
#else
s32 FUN_003b9ae0(void) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    FUN_003fa960(gTextObject);
    FUN_003b74d0(CMenuManager_GetInstance());
    CTimer_Initialise();
    FUN_001b0578(gWeaponModels);
    FUN_002fa390(DMAudio);
    return 1;
}

s32 FUN_003b9b60(const char* datFile) {
    FUN_0021df88();
    StrCpy(D_00749110, datFile);
    FUN_001a9930(D_00480550, 0x40000040);
    FUN_00288100();
    CGame_currLevel = 1;
    CGame_currArea = 0;
    FUN_0021e170(D_004BCF40, D_004BCF58, FUN_0021deb0(), 0);
    FUN_0024c400();
    FUN_0036d428();
    FUN_003775d0(TheCamera);
    FUN_0037c6d0(TheCamera, Scene_camera);
    FUN_0021af40();
    FUN_00244d00();
    FUN_003e3638();
    FUN_003e5cb0();
    FUN_0042c2e8();
    FUN_0023b218();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00104988(gpEmpireHudList);
    FUN_003b1070();
    FUN_002fcc28();
    FUN_00370db0();
    FUN_0018f570();
    FUN_0027dc40();
    FUN_001e81c8();
    FUN_004379e0();
    FUN_001dd8f0();
    FUN_003da400();
    FUN_001aaa90();
    for (s32 i = 0; i < 1; i++) {
        FUN_002472b0(gPlayers + i * 0x190);
    }
    FUN_002653e0(120.0f);
    D_004CD424 = 500.0f;
    FUN_0021e170(D_004BCF40, D_004BCF70, 0, 0);
    CStreaming_LoadAllRequestedModels(0);
    FUN_003cb880();
    FUN_003cb828();
    CStreaming_LoadAllRequestedModels(0);
    CStreaming_LoadAllRequestedModels(0);
    FUN_003ab6d8();
    FUN_002791d0();
    FUN_003cb8a8();
    CStreaming_LoadAllRequestedModels(0);
    FUN_0035c0c8();
    FUN_0021e170(D_004BCF40, D_004BCF58, 0, 0);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00110928(gRadar);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00110a90(gRadar);
    FUN_002c0d40();
    FUN_0021e170(D_004BCF40, D_004BCF80, 0, 0);
    FUN_0040a358();
    FUN_0021e170(D_004BCF40, D_004BCF58, 0, 0);
    FUN_002afce8();
    PlayerInFocus = 0;
    FUN_003896f8();
    FUN_00318ce0();
    FUN_00407478();
    FUN_002baf40();
    FUN_0012c2d0();
    FUN_002ef4c0(D_0051F710);
    FUN_0021e170(D_004BCF40, D_004BCF98, 0, 0);
    if (D_0048A620 != 0) {
        D_0048A620 = 0;
        CClock_ms_nLastClockTick = m_snTimeInMilliseconds;
    }
    FUN_00228700(1000);
    if (CTheScripts_IsPlayerOnAMission() != 0) {
        for (u32* node = CTheScripts_pActiveScripts; node != NULL; node = (u32*)*node) {
            if (*((u8*)node + 0x20A) != 0) {
                FUN_00253f98(CTheScripts_MissionCleanUp, node, 1);
            }
        }
    }
    FUN_00289c20();
    FUN_0025ba40();
    s32 res = FUN_00255308(CMenuManager_m_bWantToLoad);
    CMenuManager_m_bWantToLoad = 0;
    FUN_00365898();
    FUN_0021e170(D_004BCF40, D_004BCF58, 0, 0);
    FUN_002e9c50();
    FUN_0025eab8();
    FUN_00243350();
    FUN_002a9568();
    FUN_0036ae10();
    FUN_0018ccd8();
    FUN_00166ae0();
    FUN_00225b08();
    FUN_00187770();
    FUN_001755e0();
    FUN_0021e170(D_004BCF40, D_004BCFA8, 0, 0);
    FUN_0021e170(D_004BCF40, D_004BCFC8, 0, 0);
    FUN_0022d098();
    FUN_00273668();
    FUN_002fcc40();
    FUN_0021e170(D_004BCF40, D_004BCFE8, FUN_0021deb0(), 0);
    FUN_00255d88();
    FUN_0021e170(D_004BCF40, D_004BCFF8, 0, 0);
    FUN_002559c8();
    FUN_0021e170(D_004BCF40, D_004BD010, 0, 0);
    FUN_00378dd8(TheCamera);
    FUN_0021e170(D_004BCF40, D_004BD028, 0, 0);
    FUN_003cbe90(TheCamera + 0x30);
    FUN_0021e170(D_004BCF40, D_004BD058, 0, 0);
    D_004CD614 = CGame_currLevel;
    FUN_002837f0(GetPad(0), 1);
    FUN_002837f0(GetPad(1), 1);
    cDMAudio_ChangeMusicMode(DMAudio, 1);
    return res;
}

s32 FUN_003ba0c8(s32 bRestart) {
    FUN_00228700(1000);
    FUN_0024c400();
    FUN_003775d0(TheCamera);
    FUN_0037c6d0(TheCamera, Scene_camera);
    FUN_0021af40();
    FUN_003e3638();
    FUN_0023b218();
    FUN_003ae990();
    if (gpEmpireHudList == NULL) {
        CEmpireHud_Alloc();
    }
    FUN_00104988(gpEmpireHudList);
    FUN_00370db0();
    D_004CD2D0 = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    FUN_0031bf18(TheHud);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00110928(gRadar);
    FUN_00437ae8();
    FUN_002653e0(120.0f);
    D_004CD424 = 500.0f;
    if (pWorldLevel == NULL) {
        CWorldLevel_Alloc();
    }
    FUN_0023b860(pWorldLevel);
    FUN_003cc0d8(0);
    FUN_003cc0e0(1);
    FUN_003cc0e0(2);
    CStreaming_LoadAllRequestedModels(0);
    CGame_currArea = 0;
    FUN_002791d0();
    FUN_002c0d40();
    FUN_002afce8();
    u8* player = gPlayers;
    for (s16 i = 0; i < 1; i++) {
        FUN_002472b0(player);
        player += 0x190;
    }
    PlayerInFocus = 0;
    FUN_002baf40();
    FUN_0012c2d0();
    FUN_00289c20();
    FUN_002ef4c0(D_0051F710);
    s32 res = FUN_00255308(bRestart);
    FUN_00365898();
    CTimer_Initialise();
    FUN_003da400();
    FUN_002e9c50();
    FUN_00243350();
    FUN_002a9568();
    FUN_001dd8f0();
    if (bRestart == 0) {
        FUN_0025ba40();
    }
    FUN_00166ae0();
    FUN_00225b08();
    FUN_00187770();
    FUN_00244d00();
    FUN_001e80e0();
    FUN_0025eab8();
    FUN_0022d098();
    FUN_003a6858();
    FUN_002837f0(GetPad(0), 1);
    FUN_002837f0(GetPad(1), 1);
    return res;
}
#endif

#ifdef NON_MATCHING
void CGame::ShutDownForRestart(void) {
    FUN_002fa518(DMAudio);
    FUN_002435b8();
    u8* player = gPlayers;
    for (s16 playerIndex = 0; playerIndex < 1; playerIndex++) {
        FUN_002472b0(player);
        player += 0x190;
    }
    FUN_0025dae0();
    FUN_0025bb58();
    FUN_00256a48(0);
    FUN_00256b08();
    FUN_0018f5d0();
    FUN_0024d728();
    FUN_002f4938();
    FUN_003cb800();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00117110(gRadar);
    FUN_0022be28();
    FUN_0042c2e8();
    FUN_003da448();
    FUN_00166c68();
    FUN_004740b0(ms_pPedPool);
    FUN_0047e9c0(ms_pVehiclePool);
    FUN_0047ea18(ms_pObjectPool);
    FUN_0047ea70(D_00487AA8);
}
#else
void FUN_003ba350(void) {
    FUN_002fa518(DMAudio);
    FUN_002435b8();
    u8* player = gPlayers;
    for (s16 i = 0; i < 1; i++) {
        FUN_002472b0(player);
        player += 0x190;
    }
    FUN_0025dae0();
    FUN_0025bb58();
    FUN_00256a48(0);
    FUN_00256b08();
    FUN_0018f5d0();
    FUN_0024d728();
    FUN_002f4938();
    FUN_003cb800();
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    FUN_00117110(gRadar);
    FUN_0022be28();
    FUN_0042c2e8();
    FUN_003da448();
    FUN_00166c68();
    FUN_004740b0(ms_pPedPool);
    FUN_0047e9c0(ms_pVehiclePool);
    FUN_0047ea18(ms_pObjectPool);
    FUN_0047ea70(D_00487AA8);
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
        FUN_0021dbf0(D_004BD068);
        FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
        FUN_0021dad8(1);
        FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
        FUN_0021dad8(1);
        if (CMenuManager_m_bWantToLoad != 0 || b_FoundRecentSavedGameWantToLoad != 0) {
            FUN_003ae720();
            for (s32 i = 0; i < 40; i++) {
                FUN_003b6918(CMenuManager_GetInstance(), D_004BD070, 1);
            }
        } else {
            for (s32 i = 0; i < 40; i++) {
                FUN_003b6918(CMenuManager_GetInstance(), D_004BD078, 1);
            }
        }
    }
    b_FoundRecentSavedGameWantToLoad = 0;
    FUN_003775d0(TheCamera);
    if (CMenuManager_m_bWantToLoad != 0) {
        FUN_003ae720();
    }
    s32 res = FUN_003ba0c8(CMenuManager_m_bWantToLoad);
    if (CMenuManager_m_bWantToLoad != 0) {
        FUN_003ad818();
        if (res == 1) {
            FUN_002fa8e8(DMAudio, m_snTimeInMilliseconds);
            FUN_0022d098();
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_0021dad8(1);
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_0021dad8(1);
            for (s32 i = 0; i < 70; i++) {
                FUN_003b6918(CMenuManager_GetInstance(), D_004BD080, 1);
            }
        } else if (D_004CD610 != 0) {
            D_004CD610 = 0;
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_0021dad8(1);
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_0021dad8(1);
            for (s32 i = 0; i < 70; i++) {
                FUN_003b6918(CMenuManager_GetInstance(), D_004BD088, 1);
            }
            CCamera_SetFadeColour(TheCamera, 0, 0, 0);
            FUN_003ba350();
            CTimer_Stop();
            CTimer_Initialise();
            FUN_003ba0c8(0);
            CGame_currLevel = 0;
            FUN_003e5cf8();
        } else {
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_0021dad8(1);
            FUN_0021cd20(0, 0, 0, 0, 0, 0, 0xFF);
            FUN_0021dad8(1);
            for (s32 i = 0; i < 70; i++) {
                FUN_003b6918(CMenuManager_GetInstance(), D_004BD090, 1);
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
        FUN_00255d88();
        FUN_002559c8();
        FUN_00378dd8(TheCamera);
        FUN_003cbe90(TheCamera + 0x30);
        D_0051C395 = 0;
        FUN_00378dd8(TheCamera);
        FUN_003cbe90(TheCamera + 0x30);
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
    FUN_00280450(gGameState);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    FrontEndState* frontEnd = reinterpret_cast<FrontEndState*>(gGameState);
    if (frontEnd->gamePaused == 0 && m_CodePause == 0) {
        if (D_00489F08 != 0) {
            FUN_003ac960();
            D_00489F08 = 0;
        }
        FUN_003b5138(CMenuManager_GetInstance());
    }
    if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
        FUN_00367450(TheZones);
        FUN_002f4d98();
        FUN_003cb9d8();
        FUN_002f4d98();
    }
    D_00488050 = 0;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    FUN_002e4428(gpEmpireMgr);
    if (m_UserPause == 0 && m_CodePause == 0) {
        CSprite2d_InitPerFrame();
        FUN_002fcc38();
        FUN_002fcc50();
        FUN_002850b0();
        if (D_0048A620 == 0) {
            FUN_00228840();
        }
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_003e3720();
        }
        FUN_002559c8();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_00244d48();
            FUN_003a6860();
            FUN_0022d1f8();
            FUN_002e9d00();
            FUN_002a9578();
            FUN_00407590();
            FUN_002baf78();
            FUN_0012c370();
        }
        FUN_00279240();
        FUN_001e9c90();
        FUN_002bd478(gFireManager);
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_002f4d98();
            FUN_002afe80(1);
            FUN_002f4d78();
            FUN_002f4cf0();
        }
        FUN_002c0d88();
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        frontEnd = reinterpret_cast<FrontEndState*>(gGameState);
        if (frontEnd->menuActive == 0) {
            FUN_003da278();
        }
        FUN_0025f140();
        FUN_0018cd88();
        FUN_00243730();
        FUN_001878f0();
        if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
            FUN_0023b260();
        }
        FUN_001933c0();
        FUN_00408c30(D_00716600);
        FUN_001dd978();
        FUN_0025bba8();
        FUN_0036afd0();
        FUN_00167610();
        FUN_00225b38();
        FUN_001ccec0(gTimeCycle);
        FUN_0040ce30();
        if (CMenuManager_m_bWantToLoad == 0 && CMenuManager_m_bWantToRestart == 0) {
            FUN_00378dd8(TheCamera);
        }
        FUN_0024c428();
        FUN_00175620();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_0027e1c8();
            FUN_0027c308();
            FUN_0038d710();
            FUN_0038d7a0();
            FUN_002ef6a8(D_0051F710);
        }
        FUN_00430148();
        FUN_0040a9e0();
        FUN_00433008();
        FUN_00433188();
    }
}

s32 CGame::CanSeeWaterFromCurrArea(void) {
    return (CGame_currArea == 0 || CGame_currArea == 4 || CGame_currArea == 2 || CGame_currArea == 1);
}
#else
void FUN_003ba8d8(void) {
    if (CMenuManager_m_bWantToLoad != 0) {
        FUN_00255d88();
        FUN_002559c8();
        FUN_00378dd8(TheCamera);
        FUN_003cbe90(TheCamera + 0x30);
        D_0051C395 = 0;
        FUN_00378dd8(TheCamera);
        FUN_003cbe90(TheCamera + 0x30);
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
    FUN_00280450(gGameState);
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)((u8*)gGameState + 0x20) == 0 && m_CodePause == 0) {
        if (D_00489F08 != 0) {
            FUN_003ac960();
            D_00489F08 = 0;
        }
        FUN_003b5138(CMenuManager_GetInstance());
    }
    if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
        FUN_00367450(TheZones);
        FUN_002f4d98();
        FUN_003cb9d8();
        FUN_002f4d98();
    }
    D_00488050 = 0;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    FUN_002e4428(gpEmpireMgr);
    if (m_UserPause == 0 && m_CodePause == 0) {
        CSprite2d_InitPerFrame();
        FUN_002fcc38();
        FUN_002fcc50();
        FUN_002850b0();
        if (D_0048A620 == 0) {
            FUN_00228840();
        }
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_003e3720();
        }
        FUN_002559c8();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_00244d48();
            FUN_003a6860();
            FUN_0022d1f8();
            FUN_002e9d00();
            FUN_002a9578();
            FUN_00407590();
            FUN_002baf78();
            FUN_0012c370();
        }
        FUN_00279240();
        FUN_001e9c90();
        FUN_002bd478(gFireManager);
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_002f4d98();
            FUN_002afe80(1);
            FUN_002f4d78();
            FUN_002f4cf0();
        }
        FUN_002c0d88();
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)((u8*)gGameState + 0x1C) == 0) {
            FUN_003da278();
        }
        FUN_0025f140();
        FUN_0018cd88();
        FUN_00243730();
        FUN_001878f0();
        if (CMenuManager_m_bWantToLoad == 0 && D_00486DF0 == 0) {
            FUN_0023b260();
        }
        FUN_001933c0();
        FUN_00408c30(D_00716600);
        FUN_001dd978();
        FUN_0025bba8();
        FUN_0036afd0();
        FUN_00167610();
        FUN_00225b38();
        FUN_001ccec0(gTimeCycle);
        FUN_0040ce30();
        if (CMenuManager_m_bWantToLoad == 0 && CMenuManager_m_bWantToRestart == 0) {
            FUN_00378dd8(TheCamera);
        }
        FUN_0024c428();
        FUN_00175620();
        if (CMenuManager_m_bWantToLoad == 0) {
            FUN_0027e1c8();
            FUN_0027c308();
            FUN_0038d710();
            FUN_0038d7a0();
            FUN_002ef6a8(D_0051F710);
        }
        FUN_00430148();
        FUN_0040a9e0();
        FUN_00433008();
        FUN_00433188();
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
