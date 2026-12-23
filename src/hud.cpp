#include "common.h"
#include "CHud.h"
#include "CPlayerInfo.h"
#include "CPed.h"
#include "CModelInfo.h"
#include "CPool.h"
#include "RwTexture.h"
#include "CRunningScript.h"
#include "CRect.h"
#include "CRGBA.h"
#include "CCamera.h"
#include "waypoints.h"
#include "CCutsceneMgr.h"

extern "C" {

extern const char gHud_004B6ED8[] __asm__("D_004B6ED8");
extern const char gHud_004B7498[] __asm__("D_004B7498");
extern const char gHud_004B74A0[] __asm__("D_004B74A0");
extern const char gHud_004B7390[] __asm__("D_004B7390");
extern const char gHud_004B7398[] __asm__("D_004B7398");
extern const char gHud_004B73A0[] __asm__("D_004B73A0");
extern const char gHud_004B73A8[] __asm__("D_004B73A8");
extern const char gHud_004B72C0[] __asm__("D_004B72C0");
extern const char gHud_004B7230[] __asm__("D_004B7230");
extern const char gHud_004B72F8[] __asm__("D_004B72F8");
extern const char gHud_004B7318[] __asm__("D_004B7318");
extern const char gHud_004B7328[] __asm__("D_004B7328");
extern const char gHud_004B7338[] __asm__("D_004B7338");
extern const char gHud_004B7348[] __asm__("D_004B7348");

extern u32 gHud_004883E4 __asm__("D_004883E4");
extern u32 gHud_004883E8 __asm__("D_004883E8");
extern u32 gHud_004883EC __asm__("D_004883EC");
extern u32 gHud_004883F0 __asm__("D_004883F0");
extern u32 gHud_004883F4 __asm__("D_004883F4");
extern const char* gHud_004883F8[] __asm__("D_004883F8");
extern s16 gHud_004883E0 __asm__("D_004883E0");
extern s16 gHud_004883E2 __asm__("D_004883E2");
extern u8 gHud_00488638 __asm__("D_00488638");
extern u8 gHud_00481CD8 __asm__("D_00481CD8");
extern CBaseModelInfo** ms_modelInfoPtrs __asm__("D_00486518");
extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
extern u32 gHud_0048A63C __asm__("D_0048A63C");
extern s32 HealthFlashTimer __asm__("D_0048863C");
extern s32 gHud_00488640 __asm__("D_00488640");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern s32 ms_numModelInfos __asm__("D_004CD10C");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u8 ms_nGameClockHours __asm__("D_004CD148");
extern u8 ms_nGameClockMinutes __asm__("D_004CD149");
extern u8 ms_nGameClockSeconds __asm__("D_004CD2C4");
extern s32 m_UserPause __asm__("D_004CD2AC");
extern CPlayerInfo gPlayers[] __asm__("D_004E4910");
extern u8 DMAudio[] __asm__("D_00520D60");
extern void* gpMenuPrefs __asm__("D_0048F3D0");
extern CRadar* gRadar __asm__("D_0048F548");
extern CCutsceneMgr* gGameState __asm__("D_0048F820");
extern intro_text_line CTheScripts_IntroTextLines[20] __asm__("D_0050D010");
extern intro_script_rectangle gHud_0050DD30[16] __asm__("D_0050DD30");
extern void* gHud_0050DEB0[16] __asm__("D_0050DEB0");
extern u8 GsState[] __asm__("D_006EDCA0");
extern CCamera TheCamera __asm__("D_006F44D0");
extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");

extern f32 gHud_006EDE28[] __asm__("D_006EDE28");
extern f32 gHud_006EDE48[] __asm__("D_006EDE48");
extern f32 gHud_006EDE68[] __asm__("D_006EDE68");
extern u16 gHud_006EDE88 __asm__("D_006EDE88");
extern f32 gHud_006EDE8C __asm__("D_006EDE8C");
extern u16 gHud_006EDE90 __asm__("D_006EDE90");
extern u16 gHud_006EDE92 __asm__("D_006EDE92");
extern f32 gHud_006EDE94 __asm__("D_006EDE94");
extern f32 gHud_006EDE98 __asm__("D_006EDE98");
extern u32 gHud_006EDEA0[] __asm__("D_006EDEA0");
extern u16 gHud_006EDEB0[] __asm__("D_006EDEB0");
extern u32 gHud_006EDEB8 __asm__("D_006EDEB8");

void HudFn_00113d50(void*) __asm__("FUN_00113d50");
void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
void Rect_Set(CRect*, f32, f32, f32, f32) __asm__("FUN_0017a818");
void AsciiToUnicode(const char*, u16*) __asm__("FUN_001a7660");
s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
s32 HudFn_002af0f8(void*) __asm__("FUN_002af0f8");
s32 HudFn_002af118(void*) __asm__("FUN_002af118");
s32 HudFn_002af138(void*) __asm__("FUN_002af138");
s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
void HudFn_002af6e0(f32, CHudFadeBar*) __asm__("FUN_002af6e0");
void HudFn_002af7c8(f32, CHudFadeBar*, CRect*, void*, void*, void*, CRGBA) __asm__("FUN_002af7c8");
CRect* CRect_Init(CRect*, f32, f32, f32, f32) __asm__("FUN_002bf1d8");
void HudFn_002dfe10(void) __asm__("FUN_002dfe10");
void PlayFrontEndSound(void*, s32, s32) __asm__("FUN_002fa808");
s32 FloatToInt(f32) __asm__("FUN_0030c984");
void GsState_SetFlags(void*, s32, s32) __asm__("FUN_00317e20");
RwTexture* HudFn_00346b00(RwTexDictionary*, u32) __asm__("FUN_00346b00");
u32 RwTextureRead(const char*, const char*) __asm__("FUN_00346c80");
s32 HudFn_00377418(void*) __asm__("FUN_00377418");
void CSprite_RenderBufferedOneXLUSprite(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8) __asm__("FUN_003a03a8");
s32 CTxdStore_FindTxdSlot(const char*) __asm__("FUN_003a5830");
void CTxdStore_SetCurrentTxd(s32) __asm__("FUN_003a5ad8");
void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
void HudFn_003aea70(void*, const void*, s32) __asm__("FUN_003aea70");
s32 HudFn_003aeb18(const void*, const void*, s32) __asm__("FUN_003aeb18");
void HudFn_003af768(const void*, s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_003af768");
void HudFn_003aff20(void*) __asm__("FUN_003aff20");
void HudFn_003dfc10(void*, const char*, const char*) __asm__("FUN_003dfc10");
void CSprite2d_Draw(void* sprite, CRect* rect, CRGBA* col) __asm__("FUN_003dff20");
void CSprite2d_DrawRect(CRect* rect, CRGBA* col, s32 bScale) __asm__("FUN_003e0b10");
void Font_Reset(void) __asm__("FUN_003f3c30");
void Font_PrintString(void*, s32, s32) __asm__("FUN_003f3d10");
void Font_PrintStringInternal(u16*, s32, s32, CRGBA*, CRect*, s32) __asm__("FUN_003f3d88");
void Font_SetStyle(s32) __asm__("FUN_003f4000");
void Font_SetColor(CRGBA*) __asm__("FUN_003f4020");
void Font_DrawRect(CRect*) __asm__("FUN_003f4050");
void Font_SetScale(f32) __asm__("FUN_003f40b0");
f32 Font_GetHeight(void) __asm__("FUN_003f4138");
void HudFn_003f4180(s32) __asm__("FUN_003f4180");
void RGBA_Make(CRGBA*, u8, u8, u8, u8) __asm__("FUN_00470e40");
void Font_SetJustify(s32) __asm__("FUN_003f41e0");
s32 Font_GetStringWidth(u16*, s32, s32, CRect*, s32) __asm__("FUN_003f4280");
void HudFn_003f44e8(s32) __asm__("FUN_003f44e8");
CWeaponInfo* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
void FormatString(char*, const char*, ...) __asm__("FUN_0045f378");
void SetRGBA(CRGBA*, u8, u8, u8, u8) __asm__("FUN_003287d8");
void HudFn_003dff80(void* sprite, CRect* rect, CRGBA* col, f32 u0, f32 v0, f32 u1, f32 v1, f32 u3, f32 v3, f32 u2, f32 v2) __asm__("FUN_003dff80");
f32 ceilf(f32) __asm__("FUN_0044a008");
f32 fmodf(f32, f32) __asm__("FUN_0044a8e8");
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void CRadar_Alloc(void) __asm__("FUN_00471a48");
void CGameState_Alloc(void) __asm__("FUN_00472cf8");
void* CMenuPrefs_GetInstance(void) __asm__("FUN_004769a0");

void CHud_Initialise(CHud* hud) __asm__("FUN_0031bd98");
void CHud_ReInitialise(CHud* hud) __asm__("FUN_0031bf18");
void CHud_ResetBigMessages(CHud* hud) __asm__("FUN_0031c0d8");
void CHud_SetHelpMessage(CHud* hud, u16* message, s32 quick, s32 displayForever, s32 addToBrief) __asm__("FUN_0031c180");
void CHud_SetZoneName(CHud* hud, u16* zoneName) __asm__("FUN_0031c168");
f32 HudFn_0031c328(CHud* hud, s32 idx, s32 val) __asm__("FUN_0031c328");
void CHud_ResetMessages(u8* hud) __asm__("FUN_0031c968");
void HudFn_0031ca80(CHud* hud) __asm__("FUN_0031ca80");
void HudFn_0031eb18(CHud* hud) __asm__("FUN_0031eb18");
void HudFn_0031ed10(CHud* hud) __asm__("FUN_0031ed10");
void HudFn_0031ef08(f32 x, f32 y, void* hud, const char* str, s32 secondSet) __asm__("FUN_0031ef08");
f32 CHud_GetRadarWidth(void) __asm__("FUN_0031f270");
f32 CHud_GetRadarX(void) __asm__("FUN_0031f2d0");
void CHud_UpdateHudAlpha(u8* hud) __asm__("FUN_0031f2f0");
s32 CHud_GetDrawRadar(u8* hud) __asm__("FUN_0031f3a8");
void HudFn_0031f478(CHud* hud) __asm__("FUN_0031f478");
void HudFn_0031fce8(CHud* hud) __asm__("FUN_0031fce8");
void HudFn_0031fdf0(CHud* hud) __asm__("FUN_0031fdf0");
void HudFn_0031fff0(CHud* hud) __asm__("FUN_0031fff0");
void HudFn_00320338(CHud* hud) __asm__("FUN_00320338");
void HudFn_00320710(CHud* hud) __asm__("FUN_00320710");
void HudFn_003209d0(CHud* hud) __asm__("FUN_003209d0");
void HudFn_00320c08(CHud* hud) __asm__("FUN_00320c08");
void HudFn_00320f28(CHud* hud) __asm__("FUN_00320f28");
void HudFn_00321500(CHud* hud) __asm__("FUN_00321500");
void HudFn_00321758(CHud* hud) __asm__("FUN_00321758");
void HudFn_003219e0(CHud* hud) __asm__("FUN_003219e0");
void HudFn_00321cf8(CHud* hud) __asm__("FUN_00321cf8");
void HudFn_003221a0(CHud* hud) __asm__("FUN_003221a0");
void HudFn_00322668(CHud* hud) __asm__("FUN_00322668");
void HudFn_00322760(CHud* hud) __asm__("FUN_00322760");
void HudFn_00322900(CHud* hud) __asm__("FUN_00322900");
void HudFn_00322c08(CHud* hud) __asm__("FUN_00322c08");
void HudFn_00323018(CHud* hud) __asm__("FUN_00323018");
void HudFn_00323fe8(CHud* hud) __asm__("FUN_00323fe8");

#ifdef NON_MATCHING
void CHud_Initialise(CHud* hud) {
    s32 slot = CTxdStore_FindTxdSlot(gHud_004B7390);
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(slot);

    const char** table = gHud_004883F8;
    for (s32 i = 0; i < 0x48; i++) {
        HudFn_003dfc10(&hud->m_Sprites[i], table[0], table[1]);
        table += 2;
    }

    if (gHud_004883E4 == 0) {
        gHud_004883E4 = RwTextureRead(gHud_004B72C0, NULL);
    }
    if (gHud_004883E8 == 0) {
        gHud_004883E8 = RwTextureRead(gHud_004B7230, NULL);
    }
    if (gHud_004883F0 == 0) {
        gHud_004883F0 = RwTextureRead(gHud_004B72F8, NULL);
    }
    if (gHud_004883F4 == 0) {
        gHud_004883F4 = RwTextureRead(gHud_004B7318, gHud_004B7328);
    }
    if (gHud_004883EC == 0) {
        gHud_004883EC = RwTextureRead(gHud_004B7338, gHud_004B7348);
    }
    CTxdStore_PopCurrentTxd();
    CHud_ReInitialise(hud);
}
#else
extern "C" {
    void HudFn_0031bd98(u8* hud) __asm__("FUN_0031bd98");
    void HudFn_0031c0d8(u8* hud) __asm__("FUN_0031c0d8");
    void HudFn_0031c168(u8* hud, s32 val) __asm__("FUN_0031c168");
    void CHud_SetUnk18(u8* hud, s32 val) __asm__("FUN_0031c170");
    s32 CHud_GetUnk18(u8* hud) __asm__("FUN_0031c178");
    s32 CHud_IsHelpMessageDisplayed(u8* hud) __asm__("FUN_0031c310");
    void CHud_SetVehicleName(u8* hud, s32 val) __asm__("FUN_0031c320");
    void CHud_ResetMessages(u8* hud) __asm__("FUN_0031c968");
    void CHud_ClearBigMessages(u8* hud, s16 a, s16 b) __asm__("FUN_0031ca18");
    void HudFn_0031d8a8(u8* hud, u16* text, u8 flag) __asm__("FUN_0031d8a8");
    u8* HudFn_0031da80(u8* hud, u16 idx) __asm__("FUN_0031da80");
    void HudFn_0031da98(u8* hud, u16* text) __asm__("FUN_0031da98");
    void CHud_ClearBigMessages0And2(u8* hud) __asm__("FUN_0031db00");
    void CHud_UnusedDrawHook(void) __asm__("FUN_0031ef00");
    f32 CHud_GetRadarWidth(void) __asm__("FUN_0031f270");
    f32 CHud_GetRadarHeight(void) __asm__("FUN_0031f2c0");
    f32 CHud_GetRadarX(void) __asm__("FUN_0031f2d0");
    f32 CHud_GetRadarY(void) __asm__("FUN_0031f2e0");
    void CHud_UpdateHudAlpha(u8* hud) __asm__("FUN_0031f2f0");
    void CHud_SetFontTitleStyle(void) __asm__("FUN_0031f368");
    s32 CHud_GetDrawRadar(u8* hud) __asm__("FUN_0031f3a8");
    void CHud_SetDrawRadar(u8* hud, s32 val) __asm__("FUN_0031f3b0");
    s32 CHud_GetZoneName(u8* hud) __asm__("FUN_0031f3b8");
    void CHud_SetLastZoneName(u8* hud, s32 val) __asm__("FUN_0031f3c0");
    u16 CHud_GetClockTargetDuration(u8* hud) __asm__("FUN_0031f3c8");
    void CHud_SetClockTargetDuration(u8* hud, s16 val) __asm__("FUN_0031f3d0");
    void CHud_SetClockTargetActive(u8* hud, u8 val) __asm__("FUN_0031f3d8");
    u8 CHud_GetHudAlpha(u8* hud) __asm__("FUN_0031f3e0");
    s16 CHud_GetItemToFlash(u8* hud) __asm__("FUN_0031f3e8");
    void CHud_SetItemToFlash(u8* hud, s16 val) __asm__("FUN_0031f3f0");
    void HudFn_0031f430(u8* hud, u8 idx, s32 val) __asm__("FUN_0031f430");
    s32 HudFn_0031f448(u8* hud) __asm__("FUN_0031f448");
    void HudFn_0031f450(u8* hud, s32 val) __asm__("FUN_0031f450");
    void HudFn_0031f458(u8* hud, s32 val) __asm__("FUN_0031f458");
    void HudFn_0031f460(u8* hud, u8 val) __asm__("FUN_0031f460");
    void HudFn_0031f468(u8* hud, u8 val) __asm__("FUN_0031f468");
    s32 HudFn_0031f470(u8* hud) __asm__("FUN_0031f470");
}

void HudFn_0031bd98(u8* hud) {
    s32 slot = CTxdStore_FindTxdSlot(gHud_004B7390);
    CTxdStore_PushCurrentTxd();
    CTxdStore_SetCurrentTxd(slot);

    const char** table = gHud_004883F8;
    for (s32 i = 0; i < 0x48; i++) {
        HudFn_003dfc10(hud + 0x2AE4 + i * 4, table[0], table[1]);
        table += 2;
    }

    if (gHud_004883E4 == 0) {
        gHud_004883E4 = RwTextureRead(gHud_004B72C0, NULL);
    }
    if (gHud_004883E8 == 0) {
        gHud_004883E8 = RwTextureRead(gHud_004B7230, NULL);
    }
    if (gHud_004883F0 == 0) {
        gHud_004883F0 = RwTextureRead(gHud_004B72F8, NULL);
    }
    if (gHud_004883F4 == 0) {
        gHud_004883F4 = RwTextureRead(gHud_004B7318, gHud_004B7328);
    }
    if (gHud_004883EC == 0) {
        gHud_004883EC = RwTextureRead(gHud_004B7338, gHud_004B7348);
    }
    CTxdStore_PopCurrentTxd();
    CHud_ReInitialise((CHud*)hud);
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void CHud_ReInitialise(CHud* hud) {
    for (s32 i = 7; i >= 0; i--) {
        gHud_006EDE28[i] = 0.0f;
    }
    CHud_ResetBigMessages(hud);
    hud->m_bDrawRadar = 1;
    hud->m_bWantsToDrawHud = 1;
    hud->m_nUnk2C20 = 0;
    hud->m_nUnk2C24 = 0;
    hud->m_bHideRadar = 0;
    hud->m_bMessageFlag = 0;

    for (s32 i = 2; i >= 0; i--) {
        gHud_006EDEA0[i] = 0;
        gHud_006EDEB0[i] = 0;
    }

    gHud_006EDEB8 = 0;
    hud->m_ItemToFlash = ITEM_NONE;
    hud->m_nSpriteBrightness = 0;
    for (u8 i = 0; i < 13; i++) {
        hud->m_aHudItems[i] = 1;
    }

    gHud_004883E0 = 0;
    gHud_006EDE8C = 150.0f;
    gHud_006EDE88 = 0;
    gHud_006EDE90 = 0;
    hud->m_PagerMessage[0] = 0;
    gHud_004883E2 = 0;
    gHud_006EDE92 = 0;
    gHud_006EDE98 = 0.0f;
    gHud_006EDE94 = 0.0f;

    CPlayerInfo* players = gPlayers;
    hud->m_nLastTimeEnergyLost = players[PlayerInFocus].m_nTimeTankShotGun;
    hud->m_nEnergyLostState = FADE_DISABLED;
    hud->m_nEnergyLostTimer = 0;
    hud->m_nEnergyLostFadeTimer = 0;
    hud->m_nLastDisplayScore = players[PlayerInFocus].m_nVisibleMoney;
    hud->m_nWeaponState = FADE_DISABLED;
    hud->m_nClockState = 1;
    hud->m_nDisplayScoreState = FADE_DISABLED;
    hud->m_nWantedState = FADE_DISABLED;
    hud->m_nDisplayScoreTimer = 0;
    hud->m_nDisplayScoreFadeTimer = 0;
    hud->m_nLastWanted = 0;
    hud->m_nWantedTimer = 0;
    hud->m_nWantedFadeTimer = 0;
    hud->m_nLastWeapon = 0;
    hud->m_nWeaponTimer = 0;
    hud->m_nWeaponFadeTimer = 0;
    hud->m_nUnk2C28 = 0;
    hud->m_nUnk2C2C = 0;
    hud->m_bShowTopMoney = 0;
    hud->m_nUnk18 = 0;
    hud->m_nClockBeepState = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031bf18);
#endif

#ifdef NON_MATCHING
void CHud_ResetBigMessages(CHud* hud) {
    CHud_ResetMessages((u8*)hud);
    for (s32 i = 0; i < 8; i++) {
        if (gHud_006EDE28[i] == 0.0f) {
            for (s32 j = 255; j >= 0; j--) {
                hud->m_BigMessage[i][j] = 0;
            }
        }
    }
}

void CHud_SetZoneName(CHud* hud, u16* zoneName) {
    hud->m_pZoneName = zoneName;
}
#else
void HudFn_0031c0d8(u8* hud) {
    CHud_ResetMessages(hud);
    u8* base = hud + 0x21E;
    for (s32 i = 0; i < 8; i++) {
        if (gHud_006EDE28[i] == 0.0f) {
            u16* p = (u16*)((i << 9) + (u32)base + 0x1FE);
            for (s32 j = 0xFF; j >= 0; j--) {
                *p-- = 0;
            }
        }
    }
}

void HudFn_0031c168(u8* hud, s32 val) {
    *(s32*)(hud + 0x0C) = val;
}
#endif

#ifdef NON_MATCHING
void CHud_SetUnk18(CHud* hud, s32 val) __asm__("FUN_0031c170");
void CHud_SetUnk18(CHud* hud, s32 val) {
    hud->m_nUnk18 = val;
}

s32 CHud_GetUnk18(CHud* hud) __asm__("FUN_0031c178");
s32 CHud_GetUnk18(CHud* hud) {
    return hud->m_nUnk18;
}
#else
void CHud_SetUnk18(u8* hud, s32 val) {
    *(s32*)(hud + 0x18) = val;
}

s32 CHud_GetUnk18(u8* hud) {
    return *(s32*)(hud + 0x18);
}
#endif

#ifdef NON_MATCHING
void CHud_SetHelpMessage(CHud* hud, u16* message, s32 quick, s32 displayForever, s32 addToBrief) {
    if (message == NULL) {
        hud->m_bHideRadar = 0;
    } else if (addToBrief != 0) {
        HudFn_003af768(message, -1, -1, -1, -1, -1, -1, 0);
    }

    u16* helpMessage = hud->m_aHelpText1;
    u16* lastHelpMessage = hud->m_aHelpText2;
    u16* helpMessageToPrint = hud->m_aHelpText3;
    for (u16 i = 0; i < 0x100; i++) {
        helpMessage[i] = 0;
        lastHelpMessage[i] = 0;
        helpMessageToPrint[i] = 0;
    }

    HudFn_003aea70(helpMessage, message, 0x100);
    HudFn_003aff20(helpMessage);

    if (hud->m_nHelpState == 0 || HudFn_003aeb18(helpMessage, helpMessageToPrint, 0x100) == 0) {
        for (u16 i = 0; i < 0x100; i++) {
            lastHelpMessage[i] = 0;
        }
        if (message == NULL) {
            helpMessage[0] = 0;
            helpMessageToPrint[0] = 0;
            hud->m_nHelpState = 0;
        }
        if (displayForever == 0) {
            hud->m_nHelpState = 0;
            hud->m_nHelpMode = 0;
        } else {
            hud->m_nHelpState = 1;
            HudFn_003aea70(helpMessageToPrint, helpMessage, 0x100);
            HudFn_003aea70(lastHelpMessage, helpMessage, 0x100);
            hud->m_nHelpMode = displayForever;
        }
        hud->m_nHelpTime = quick;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031c180);
#endif

#ifdef NON_MATCHING
s32 CHud_IsHelpMessageDisplayed(CHud* hud) __asm__("FUN_0031c310");
s32 CHud_IsHelpMessageDisplayed(CHud* hud) {
    return hud->m_nHelpState != 0;
}
#else
s32 CHud_IsHelpMessageDisplayed(u8* hud) {
    return *(s32*)(hud + 0x2A78) != 0;
}
#endif

#ifdef NON_MATCHING
void CHud_SetVehicleName(CHud* hud, u16* vehicleName) __asm__("FUN_0031c320");
void CHud_SetVehicleName(CHud* hud, u16* vehicleName) {
    hud->m_pVehicleName = vehicleName;
}
#else
void CHud_SetVehicleName(u8* hud, s32 val) {
    *(s32*)(hud + 0x2A88) = val;
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
f32 CHud::DrawFadeState(DRAW_FADE_STATE fadingElement, s32 forceFadingIn) {
    f32 alpha = 255.0f;
    s32 timer = 0;
    s32 operation = 0;
    s32 fadeTimer = 0;

    switch (fadingElement) {
        case HUD_WANTED_FADING:
            operation = m_nWantedState;
            timer = m_nWantedTimer;
            fadeTimer = m_nWantedFadeTimer;
            break;
        case HUD_ENERGY_FADING:
            operation = m_nEnergyLostState;
            timer = m_nEnergyLostTimer;
            fadeTimer = m_nEnergyLostFadeTimer;
            break;
        case HUD_SCORE_FADING:
            operation = m_nDisplayScoreState;
            timer = m_nDisplayScoreTimer;
            fadeTimer = m_nDisplayScoreFadeTimer;
            break;
        case HUD_WEAPON_FADING:
            operation = m_nWeaponState;
            timer = m_nWeaponTimer;
            fadeTimer = m_nWeaponFadeTimer;
            break;
        default:
            break;
    }

    if (forceFadingIn != 0) {
        switch (operation) {
            case FADED_OUT:
                fadeTimer = 0;
            case START_FADE_OUT:
            case FADING_OUT:
                operation = FADING_IN;
                timer = 5;
                break;
            default:
                break;
        }
    }

    if (operation != FADED_OUT && operation != FADE_DISABLED) {
        switch (operation) {
            case START_FADE_OUT:
                fadeTimer = 1000;
                alpha = 255.0f;
                if ((f32)timer > 10000.0f) {
                    operation = FADING_OUT;
                    fadeTimer = 3000;
                }
                break;
            case FADING_IN:
                fadeTimer += FloatToInt(ms_fTimeStep * 20.0f);
                if ((f32)fadeTimer > 1000.0f) {
                    fadeTimer = 1000;
                    operation = START_FADE_OUT;
                }
                alpha = (f32)fadeTimer * (255.0f / 1000.0f);
                break;
            case FADING_OUT:
                fadeTimer -= FloatToInt(ms_fTimeStep * 20.0f);
                if ((f32)fadeTimer < 0.0f) {
                    fadeTimer = 0;
                    operation = FADED_OUT;
                }
                alpha = (f32)fadeTimer * (255.0f / 1000.0f);
                break;
            default:
                break;
        }
        timer += FloatToInt(ms_fTimeStep * 20.0f);
    }

    switch (fadingElement) {
        case HUD_WANTED_FADING:
            m_nWantedState = operation;
            m_nWantedTimer = timer;
            m_nWantedFadeTimer = fadeTimer;
            break;
        case HUD_ENERGY_FADING:
            m_nEnergyLostState = operation;
            m_nEnergyLostTimer = timer;
            m_nEnergyLostFadeTimer = fadeTimer;
            break;
        case HUD_SCORE_FADING:
            m_nDisplayScoreState = operation;
            m_nDisplayScoreTimer = timer;
            m_nDisplayScoreFadeTimer = fadeTimer;
            break;
        case HUD_WEAPON_FADING:
            m_nWeaponState = operation;
            m_nWeaponTimer = timer;
            m_nWeaponFadeTimer = fadeTimer;
            break;
        default:
            break;
    }

    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (alpha > 255.0f) {
        alpha = 255.0f;
    }
    return alpha;
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::Draw() {
    if (gHud_0048A63C == 0) {
        GsState_SetFlags(GsState, 1, 1);
        CHud_UpdateHudAlpha((u8*)this);
        RwRenderStateSet(7, 1);
        RwRenderStateSet(2, 1);
        RwRenderStateSet(10, 0);

        if (TheCamera.m_WideScreenOn == 0) {
            HudFn_00323018(this);
            if (gHud_00481CD8 != 0) {
                HudFn_00323fe8(this);
            }
            if (m_bDrawRadar == 1) {
                if (gpMenuPrefs == NULL) {
                    MenuPrefs_Initialise();
                }
                if (HudFn_002af138(gpMenuPrefs) != 0) {
                    DrawMoneyCounter();
                }
                HudFn_0031f478(this);

                CPlayerInfo* players = (CPlayerInfo*)gPlayers;
                if (players[PlayerInFocus].m_nTimeTankShotGun == (u32)m_nLastTimeEnergyLost) {
                    DrawFadeState(HUD_ENERGY_FADING, 0);
                } else {
                    DrawFadeState(HUD_ENERGY_FADING, 1);
                    m_nLastTimeEnergyLost = players[PlayerInFocus].m_nTimeTankShotGun;
                }

                if (m_nEnergyLostState != 0) {
                    HudFn_0031fce8(this);
                    if (DrawMeters() == 0) {
                        DrawArmourBar();
                    }
                }

                HudFn_0031fdf0(this);
                HudFn_0031fff0(this);
                if (m_nUnk18 == 0) {
                    HudFn_00320338(this);
                }
                HudFn_00320710(this);

                if (m_nClockState == 1) {
                    if (gpMenuPrefs == NULL) {
                        MenuPrefs_Initialise();
                    }
                    if (HudFn_002af138(gpMenuPrefs) != 0) {
                        DrawClock();
                    }
                }
                m_bUnk2C1C = 0;
                m_bUnk2C1D = 0;

                HudFn_003209d0(this);
                HudFn_00320c08(this);
                HudFn_00320f28(this);
                HudFn_00321500(this);
            } else {
                if (m_nUnk2C28 != 0) {
                    HudFn_00323018(this);
                }
                if (m_bShowTopMoney != 0) {
                    DrawMoneyCounter();
                }
            }
        } else {
            if (m_nUnk2C28 != 0) {
                HudFn_00323018(this);
            }
            if (m_bShowTopMoney != 0) {
                DrawMoneyCounter();
            }
        }

        if (m_bWantsToDrawHud == 1 && TheCamera.m_WideScreenOn == 0 && m_bDrawRadar == 1) {
            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            HudFn_00113d50(gRadar);
        }

        if (m_UserPause == 0) {
            HudFn_00321758(this);
            HudFn_003219e0(this);
            HudFn_00321cf8(this);
            HudFn_003221a0(this);
            HudFn_00322668(this);
            HudFn_00322760(this);
            HudFn_00322900(this);
            HudFn_00322c08(this);
        }
    }
    HudFn_002dfe10();
    GsState_SetFlags(GsState, 0, 0);
}
extern "C" {
f32 HudFn_0031c328(CHud* hud, s32 idx, s32 val) {
    return hud->DrawFadeState((DRAW_FADE_STATE)idx, val);
}
void HudFn_0031c628(CHud* hud) {
    hud->Draw();
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031c328);
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031c628);
#endif

#ifdef NON_MATCHING
void CHud_ResetMessages(CHud* hud) __asm__("FUN_0031c968");
void CHud_ResetMessages(CHud* hud) {
    hud->m_nUnk2420 = 0;
    CHud_SetZoneName(hud, NULL);
    hud->m_pLastZoneName = NULL;
    hud->m_ZoneState = 0;
    hud->m_nUnk18 = 0;

    for (s32 i = 0; i < 256; i++) {
        hud->m_aHelpText1[i] = 0;
        hud->m_aHelpText2[i] = 0;
        hud->m_aHelpText3[i] = 0;
    }

    hud->m_nHelpTimer = 0;
    hud->m_fHelpThreshold = 1.0f;
    hud->m_nHelpFadeTimer = 0;
    hud->m_nHelpState = 0;
    hud->m_nHelpTime = 0;
    hud->m_nHelpMode = 0;
    hud->m_pVehicleName = NULL;
    hud->m_pLastVehicleName = NULL;
    hud->m_pVehicleNameToPrint = NULL;
    hud->m_VehicleNameTimer = 0;
    hud->m_VehicleFadeTimer = 0;
    hud->m_VehicleState = 0;

    for (s32 i = 255; i >= 0; i--) {
        hud->m_Message[i] = 0;
    }
}

void CHud_ClearBigMessages(CHud* hud, s16 exclude1, s16 exclude2) __asm__("FUN_0031ca18");
void CHud_ClearBigMessages(CHud* hud, s16 exclude1, s16 exclude2) {
    for (s32 i = 0; i < 8; i++) {
        if (i != exclude1 && i != exclude2) {
            for (s32 j = 255; j >= 0; j--) {
                hud->m_BigMessage[i][j] = 0;
            }
        }
    }
}
#else
void CHud_ResetMessages(u8* hud) {
    *(s32*)(hud + 0x2420) = 0;
    CHud_SetZoneName((CHud*)hud, 0);
    *(s32*)(hud + 0x10) = 0;
    *(s32*)(hud + 0x2428) = 0;
    *(s32*)(hud + 0x18) = 0;

    u16* p = (u16*)(hud + 0x2870);
    for (s32 i = 0; i < 0x100; i++) {
        p[i - 0x200] = 0;
        p[i - 0x100] = 0;
        p[i] = 0;
    }

    *(s32*)(hud + 0x2A70) = 0;
    *(f32*)(hud + 0x2A84) = 1.0f;
    *(s32*)(hud + 0x2A74) = 0;
    *(s32*)(hud + 0x2A78) = 0;
    *(s32*)(hud + 0x2A7C) = 0;
    *(s32*)(hud + 0x2A80) = 0;
    *(s32*)(hud + 0x2A88) = 0;
    *(s32*)(hud + 0x2A8C) = 0;
    *(s32*)(hud + 0x2A9C) = 0;
    *(s32*)(hud + 0x2A90) = 0;
    *(s32*)(hud + 0x2A94) = 0;
    *(s32*)(hud + 0x2A98) = 0;

    u16* q = (u16*)(hud + 0x21A);
    for (s32 i = 0xFF; i >= 0; i--) {
        *q-- = 0;
    }
}

void CHud_ClearBigMessages(u8* hud, s16 a, s16 b) {
    u8* base = hud + 0x21E;
    for (s32 i = 0; i < 8; i++) {
        if (i != a && i != b) {
            u16* p = (u16*)((i << 9) + (u32)base + 0x1FE);
            for (s32 j = 0xFF; j >= 0; j--) {
                *p-- = 0;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawAfterFade() {
    RwRenderStateSet(7, 1);
    RwRenderStateSet(2, 1);
    RwRenderStateSet(10, 0);

    if (m_UserPause != 0) {
        return;
    }

    if (m_nUnk18 != 0) {
        HudFn_00320338(this);
    }

    if (m_Message[0] != 0 && m_BigMessage[2][0] == 0 && m_bMessageFlag == 1) {
        u8 messageFlag = m_bMessageFlag;
        if (m_nZoneState != 0) {
            m_nZoneState = 3;
        }
        if (m_nVehicleState != 0) {
            m_nVehicleState = 3;
        }

        Font_SetStyle(1);
        Font_Reset();
        Font_SetJustify(2);

        if (TheCamera_m_WideScreenOn == 0) {
            if (gHud_00488638 != 0) {
                m_Message[0] = 0;
            }
            gHud_00488638 = 0;

            CRect rect;
            Rect_Set(&rect, 0.0f, 221.0f, 10000.0f, 272.0f);
            Font_DrawRect(&rect);
            Rect_Set(&rect, 0.0f, 0.0f, 478.0f, 270.0f);
            s32 width = Font_GetStringWidth(m_Message, 0, 0, &rect, 1);

            if (gpMenuPrefs == NULL) {
                MenuPrefs_Initialise();
            }
            if (HudFn_002af118(gpMenuPrefs) == 2 || m_nUnk2C20 == 2 || m_nUnk2C24 == 2 || (f32)width <= 292.0f) {
                Rect_Set(&rect, 24.0f, 0.0f, 456.0f, 272.0f);
                Font_DrawRect(&rect);
                Font_PrintString(m_Message, 0, 0xDD);
            } else {
                f32 radarX = CHud_GetRadarX();
                f32 radarW = CHud_GetRadarWidth();
                s32 margin = (s32)((480.0f - (456.0f - (radarX + 24.0f + radarW))) * 0.5f);
                Rect_Set(&rect, (f32)margin, 0.0f, (f32)(480 - margin), 272.0f);
                Font_DrawRect(&rect);
                Font_PrintString(m_Message, 0, 0xDD);
            }

            if (gRadar == NULL) {
                CRadar_Alloc();
            }
            gRadar->m_bHudMessageActive = 1;
        } else {
            gHud_00488638 = messageFlag;
            if (gpMenuPrefs == NULL) {
                MenuPrefs_Initialise();
            }
            if (HudFn_002af0f8(gpMenuPrefs) != 0) {
                if (gGameState == NULL) {
                    CGameState_Alloc();
                }
                if (gGameState->m_bRunning != 0) {
                    CRect rect;
                    Rect_Set(&rect, 24.0f, 0.0f, 456.0f, 272.0f);
                    Font_DrawRect(&rect);
                    Font_PrintString(m_Message, 0, 0xD9);
                }
            }
        }
    }

    for (u16 i = 0; i < 20; i++) {
        intro_text_line* line = &CTheScripts_IntroTextLines[i];
        if (line->m_Text[0] != 0 && !line->m_bTextBeforeFade) {
            Font_SetStyle(line->m_nFont);
            Font_Reset();
            Font_SetScale(line->m_fScaleY);

            CRGBA col;
            RGBA_Make(&col, line->m_sColor.r, line->m_sColor.g, line->m_sColor.b, line->m_sColor.a);
            Font_SetColor(&col);

            if (line->m_bJustify) {
                Font_SetJustify(1);
            }
            if (line->m_bRightJustify) {
                Font_SetJustify(4);
            }
            if (line->m_bCentered) {
                Font_SetJustify(2);
            }

            s32 wrapX = (s32)line->m_fWrapX;
            s32 atX = (s32)line->m_fAtX;
            CRect rect;
            Rect_Set(&rect, 0.0f, 0.0f, 10000.0f, 272.0f);
            Font_DrawRect(&rect);

            HudFn_003f4180(line->m_bTextProportional);
            Rect_Set(&rect, 0.0f, 0.0f, 478.0f, 270.0f);
            s32 width = Font_GetStringWidth(line->m_Text, 0, 0, &rect, 1);

            if (atX + width > 480) {
                atX = 0;
                if (480 - width >= 0) {
                    atX = 480 - width;
                }
            }

            Rect_Set(&rect, 0.0f, 0.0f, (f32)wrapX, 272.0f);
            Font_DrawRect(&rect);
            Font_PrintString(line->m_Text, atX, (s32)line->m_fAtY);
        }
    }

    for (u16 i = 0; i < 16; i++) {
        intro_script_rectangle* r = &gHud_0050DD30[i];
        if (r->m_bIsUsed != 0 && r->m_bBeforeFade == 0) {
            if (r->m_nTextureId < 0) {
                CRect rect;
                CRect_Init(&rect, r->m_sRect.left, r->m_sRect.top, r->m_sRect.right, r->m_sRect.bottom);
                CSprite2d_DrawRect(&rect, &r->m_sColor, 1);
            } else {
                CRect rect;
                CRect_Init(&rect, r->m_sRect.left, r->m_sRect.top, r->m_sRect.right, r->m_sRect.bottom);
                CSprite2d_Draw(&gHud_0050DEB0[r->m_nTextureId], &rect, &r->m_sColor);
            }
        }
    }

    if (m_BigMessage[3][0] != 0) {
        Font_SetStyle(1);
        Font_Reset();
        Font_SetJustify(10);

        CRGBA col;
        RGBA_Make(&col, 0, 0x6A, 0xA4, m_HudAlpha);
        Font_SetColor(&col);

        CRect rect;
        Rect_Set(&rect, 0.0f, 196.0f, 10000.0f, 272.0f);
        Font_DrawRect(&rect);
        Rect_Set(&rect, 0.0f, 0.0f, 478.0f, 270.0f);
        s32 width = Font_GetStringWidth(m_BigMessage[3], 0, 0, &rect, 1);

        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        if (HudFn_002af118(gpMenuPrefs) == 2 || m_nUnk2C20 == 2 || m_nUnk2C24 == 2 ||
            m_bDrawRadar != 1 || (f32)width <= 292.0f) {
            Rect_Set(&rect, 0.0f, 196.0f, 480.0f, 272.0f);
            Font_DrawRect(&rect);
        } else {
            f32 radarX = CHud_GetRadarX();
            f32 radarW = CHud_GetRadarWidth();
            Rect_Set(&rect, radarX + 24.0f + radarW, 196.0f, 480.0f, 272.0f);
            Font_DrawRect(&rect);
        }
        Font_PrintString(m_BigMessage[3], 0, 0);
    }

    if (m_BigMessage[1][0] == 0 && m_BigMessage[6][0] == 0 && m_BigMessage[4][0] != 0) {
        Font_SetStyle(1);
        Font_Reset();
        Font_SetJustify(2);

        CRGBA col;
        RGBA_Make(&col, 8, 0x8F, 0x3B, m_HudAlpha);
        Font_SetColor(&col);
        Font_PrintString(m_BigMessage[4], 0, 0xC4);
    }

    if (gHud_006EDE98 > 0.0f) {
        gHud_006EDE98 -= (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
    }

    if (m_BigMessage[5][0] != 0 && gHud_006EDE98 <= 0.0f) {
        switch (gHud_004883E2) {
            case 0:
                gHud_004883E2 = 1;
                gHud_006EDE94 = 380.0f;
                break;
            case 1:
                if (gHud_006EDE94 > 2.0f) {
                    f32 d = gHud_006EDE94 * 0.16666667f;
                    if (d > 40.0f) {
                        d = 40.0f;
                    }
                    gHud_006EDE94 -= d;
                } else {
                    gHud_004883E2 = 2;
                    gHud_006EDE92 = 0;
                }
                break;
            case 2:
                gHud_006EDE92 += (u16)FloatToInt(ms_fTimeStep * 20.0f);
                if ((s16)gHud_006EDE92 > 1500) {
                    gHud_004883E2 = 3;
                }
                break;
            case 3:
                {
                    f32 d = gHud_006EDE94 * 0.2f;
                    if (d < 30.0f) {
                        d = 30.0f;
                    }
                    gHud_006EDE94 -= d;
                    if (gHud_006EDE94 < -380.0f) {
                        gHud_004883E2 = 0;
                        gHud_006EDE98 = 5000.0f;
                    }
                }
                break;
            default:
                break;
        }
        if (m_BigMessage[1][0] == 0 && m_BigMessage[6][0] == 0) {
            Font_SetStyle(1);
            Font_Reset();
            Font_SetJustify(2);
            Font_PrintString(m_BigMessage[5], 0, 200);
        }
    }

    if (m_BigMessage[1][0] == 0) {
        gHud_006EDE28[1] = 0.0f;
        return;
    }

    if (gHud_006EDE28[1] == 0.0f) {
        gHud_006EDE48[1] = -60.0f;
        gHud_006EDE28[1] = 1.0f;
        m_nUnk2424 = 0;
        m_nVehicleState = 0;
        return;
    }

    gHud_006EDE28[1] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
    if (gHud_006EDE48[1] < 620.0f) {
        gHud_006EDE48[1] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f) * 0.3f;
        gHud_006EDE68[1] += (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
        if (gHud_006EDE68[1] > 255.0f) {
            gHud_006EDE68[1] = 255.0f;
        }
    } else {
        if (gHud_006EDE28[1] >= 5000.0f) {
            gHud_006EDE28[1] = 5000.0f;
            if (HudFn_00377418(&TheCamera) != 2) {
                gHud_006EDE68[1] -= (f32)(u32)FloatToInt(ms_fTimeStep * 20.0f);
            }
        }
        if (gHud_006EDE68[1] <= 0.0f) {
            gHud_006EDE68[1] = 0.0f;
            m_BigMessage[1][0] = 0;
            gHud_006EDE28[1] = 0.0f;
        }
    }

    CRGBA col;
    RGBA_Make(&col, 0xDC, 0xAC, 2, 0xFF);
    Font_SetStyle(0);
    Font_Reset();
    Font_SetJustify(4);
    Font_SetColor(&col);
    Font_SetScale(1.2f);

    CRect rect;
    Rect_Set(&rect, 0.0f, 0.0f, 460.0f, 272.0f);
    f32 h = Font_GetHeight();
    Font_PrintStringInternal(m_BigMessage[1], 0, (s32)(268.0f - h), &col, &rect, 0);
}
extern "C" {
void HudFn_0031ca80(CHud* hud) {
    hud->DrawAfterFade();
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031ca80);
#endif

#ifdef NON_MATCHING
}
void CHud::SetMessage(u16* message, u8 flag) {
    u16 i = 0;
    if (*message != 0) {
        do {
            m_Message[i] = message[i];
            i++;
        } while (i <= 0xFF && message[i] != 0);
    }
    m_Message[i] = 0;
    m_bMessageFlag = flag;
}
extern "C" {
#else
void HudFn_0031d8a8(u8* hud, u16* text, u8 flag) {
    u16 i = 0;
    if (*text != 0) {
        u16* dst = (u16*)(hud + 0x1C);
        do {
            u16* q = dst + i;
            *q = text[i];
            i++;
        } while (i <= 0xFF && text[i] != 0);
    }
    *(s16*)((u32)hud + (i << 1) + 0x1C) = 0;
    hud[0x21C] = flag;
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::SetBigMessage(u16* message, u16 style) {
    if (gHud_006EDE28[style] != 0.0f) {
        return;
    }
    u16 i = 0;
    if (style == 5) {
        if (*message != 0) {
            do {
                if (message[i] != m_LastBigMessage[5][i]) {
                    gHud_006EDE98 = 0;
                    gHud_004883E2 = 0;
                }
                m_BigMessage[5][i] = message[i];
                m_LastBigMessage[5][i] = message[i];
                i++;
            } while (i <= 0xFF && message[i] != 0);
        }
    } else if (message == NULL) {
        m_BigMessage[style][0] = 0;
    } else {
        if (*message != 0) {
            do {
                m_BigMessage[style][i] = message[i];
                i++;
            } while (i <= 0xFF && message[i] != 0);
        }
        *message = 0;
    }
    m_BigMessage[style][i] = 0;
    m_LastBigMessage[style][i] = 0;
}
extern "C" {
void HudFn_0031d910(CHud* hud, u16* message, u16 style) {
    hud->SetBigMessage(message, style);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031d910);
#endif

#ifdef NON_MATCHING
}
u16* CHud::GetBigMessage(u16 style) {
    return m_BigMessage[style];
}

void CHud::SetPagerMessage(u16* message) {
    u16 i = 0;
    if (*message != 0) {
        do {
            m_PagerMessage[i] = message[i];
            i++;
        } while (i <= 0xFF && message[i] != 0);
    }
    m_PagerMessage[i] = 0;
}
extern "C" {
#else
u8* HudFn_0031da80(u8* hud, u16 idx) {
    return hud + (idx * 0x200 + 0x21E);
}
__asm__(".balign 8\n");

void HudFn_0031da98(u8* hud, u16* text) {
    u16 i = 0;
    if (*text != 0) {
        u16* dst = (u16*)(hud + 0x221E);
        do {
            u16* q = dst + i;
            *q = text[i];
            i++;
        } while (i <= 0xFF && text[i] != 0);
    }
    *(s16*)((u32)hud + (i << 1) + 0x221E) = 0;
}
#endif

#ifdef NON_MATCHING
void CHud_ClearBigMessages0And2(CHud* hud) __asm__("FUN_0031db00");
void CHud_ClearBigMessages0And2(CHud* hud) {
    gHud_006EDE28[2] = 0.0f;
    hud->m_BigMessage[2][0] = 0;
    gHud_006EDE28[0] = 0.0f;
    hud->m_BigMessage[0][0] = 0;
}
#else
void CHud_ClearBigMessages0And2(u8* hud) {
    gHud_006EDE28[2] = 0.0f;
    *(s16*)(hud + 0x61E) = 0;
    gHud_006EDE28[0] = 0.0f;
    *(s16*)(hud + 0x21E) = 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
}
static inline void DrawStatusBar(CHud* hud, f32 val, f32 maxVal, s32 isZero, f32 y1, f32 y2, s32 insideIdx, s32 darkIdx, s32 plusYBig, s32 plusYSmall) {
    f32 clamped = val;
    if (maxVal < val) {
        clamped = maxVal;
    } else if (val < 0.0f) {
        clamped = 0.0f;
    }

    f32 fWidth = (clamped / maxVal) * 40.0f + 16.0f + 4.0f;
    f32 u = fWidth * 0.015625f;
    if (isZero) {
        u = 0.0f;
        fWidth = 0.0f;
    } else if (val == maxVal) {
        u = 1.0f;
        fWidth = 64.0f;
    }

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    fWidth *= (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 0.68f : 0.85f;

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 x1 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 x2 = fWidth + ((MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f);
    CRect rect;
    CRect_Init(&rect, x1, y1, x2, y2);
    CRGBA col1;
    SetRGBA(&col1, 0xFF, 0xFF, 0xFF, hud->m_HudAlpha);
    HudFn_003dff80(&hud->m_Sprites[insideIdx], &rect, &col1, 0.0f, 0.0f, u, 0.0f, 0.0f, 1.0f, u, 1.0f);

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 base1 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 base2 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 endX = base2 + ((MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 43.52f : 54.4f);
    CRect rect2;
    CRect_Init(&rect2, fWidth + base1, y1, endX, y2);
    rect = rect2;
    CRGBA col2;
    SetRGBA(&col2, 0xFF, 0xFF, 0xFF, hud->m_HudAlpha);
    HudFn_003dff80(&hud->m_Sprites[darkIdx], &rect, &col2, u, 0.0f, 1.0f, 0.0f, u, 1.0f, 1.0f, 1.0f);

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    x1 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    base2 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    endX = base2 + ((MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 43.52f : 54.4f);
    CRect rect3;
    CRect_Init(&rect3, x1, y1, endX, y2);
    rect = rect3;
    CRGBA col3;
    SetRGBA(&col3, 0xFF, 0xFF, 0xFF, hud->m_HudAlpha);
    HudFn_003dff80(&hud->m_Sprites[62], &rect, &col3, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);

    if (maxVal > 100.0f) {
        Font_SetStyle(1);
        Font_Reset();
        CRGBA fontCol;
        RGBA_Make(&fontCol, 0xFF, 0xFF, 0xFF, hud->m_HudAlpha);
        Font_SetColor(&fontCol);
        u16 plusStr[2];
        plusStr[0] = '+';
        plusStr[1] = 0;
        if (maxVal > 125.0f) {
            Font_SetScale(0.9f);
            if (gpMenuPrefs == NULL) {
                MenuPrefs_Initialise();
            }
            s32 x = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 0x181 : 0x172;
            Font_PrintString(plusStr, x, plusYBig);
        } else {
            Font_SetScale(0.7f);
            if (gpMenuPrefs == NULL) {
                MenuPrefs_Initialise();
            }
            s32 x = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 0x185 : 0x176;
            Font_PrintString(plusStr, x, plusYSmall);
        }
    }
}

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawHealthBar(s16 value) {
    if (m_aHudItems[ITEM_HEALTH] == 0) {
        return;
    }

    CPlayerInfo* players = gPlayers;
    CPlayerPed* playerPed = players[PlayerInFocus].m_pPed;
    if (m_ItemToFlash == ITEM_HEALTH && playerPed->m_fHealth > 10.0f) {
        if (--HealthFlashTimer == -1) {
            HealthFlashTimer = 50;
            m_ItemToFlash = ITEM_NONE;
        }
    }

    DrawStatusBar(this, (f32)value, (f32)players[PlayerInFocus].m_nMaxHealth, value == 0,
                  41.0f, 51.0f, 61, 58, 0x22, 0x27);
}
extern "C" {
void HudFn_0031db20(void* hud, s16 value) {
    ((CHud*)hud)->DrawHealthBar(value);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031db20);
#endif
#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s32 CHud::DrawMeters() {
    CPlayerInfo* players = gPlayers;
    CPlayerPed* playerPed = players[PlayerInFocus].m_pPed;
    if (playerPed == NULL) {
        return 0;
    }

    if (playerPed->m_bIsInWater) {
        if (m_BreathFade.m_nState != 1) {
            m_BreathFade.m_nState = 3;
        } else if (m_StaminaFade.m_nState != 0 && m_StaminaFade.m_nState != 4) {
            m_StaminaFade.m_nState = 2;
        }
    } else {
        if (m_BreathFade.m_nState != 1) {
            m_BreathFade.m_nState = 3;
        }
        if (m_StaminaFade.m_nState != 1) {
            m_StaminaFade.m_nState = 3;
        }
    }

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 x1 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 375.0f : 360.0f;

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 x2 = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 439.0f : 424.0f;

    CRect rect;
    CRect_Init(&rect, x1, 39.0f, x2, 29.0f);

    s32 ret = 0;
    HudFn_002af6e0(0.02f, &m_StaminaFade);
    if (m_StaminaFade.m_nState != 1 && m_aHudItems[10] != 0) {
        CRGBA col = { 0x1F, 0x1F, 0x7F, 0 };
        HudFn_002af7c8(playerPed->m_fSprintStamina, &m_StaminaFade, &rect, &m_Sprites[60], &m_Sprites[57], &m_Sprites[62], col);
        ret = 1;
    }

    HudFn_002af6e0(0.02f, &m_BreathFade);
    if (m_BreathFade.m_nState != 1 && m_aHudItems[11] != 0) {
        CRGBA col = { 0x1F, 0x7F, 0x1F, 0 };
        HudFn_002af7c8(playerPed->m_fBreath / playerPed->m_fMaxBreath, &m_BreathFade, &rect, &m_Sprites[60], &m_Sprites[57], &m_Sprites[62], col);
        ret = 1;
    }

    return ret;
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031e168);
#endif
#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawArmourBar() {
    if (m_aHudItems[ITEM_ARMOUR] == 0) {
        return;
    }
    if (m_ItemToFlash == ITEM_ARMOUR && (m_FrameCounter & 8) == 0) {
        return;
    }

    CPlayerInfo* players = gPlayers;
    CPlayerPed* playerPed = players[PlayerInFocus].m_pPed;
    if (playerPed->m_fArmour <= 1.0f) {
        return;
    }

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (HudFn_002af138(gpMenuPrefs) == 0) {
        return;
    }

    u32 armourLossTime = (u32)players[PlayerInFocus].m_nUpsideDownCounter;
    if (armourLossTime != 0) {
        if (armourLossTime + 2000U >= m_snTimeInMilliseconds && (m_FrameCounter & 4) == 0) {
            return;
        }
    }

    if (m_ItemToFlash == ITEM_ARMOUR && playerPed->m_fArmour > 10.0f) {
        if (--gHud_00488640 == -1) {
            gHud_00488640 = 50;
            m_ItemToFlash = ITEM_NONE;
        }
    }

    s32 armourVal = (s16)(s32)playerPed->m_fArmour;
    DrawStatusBar(this, (f32)armourVal, (f32)players[PlayerInFocus].m_nMaxArmour, armourVal == 0,
                  29.0f, 39.0f, 60, 57, 0x16, 0x1B);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031e3f8);
#endif
#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawMoneyCounter() {
    if (m_aHudItems[2] == 0) {
        return;
    }
    CPlayerInfo* players = (CPlayerInfo*)gPlayers;
    if (m_nLastDisplayScore == players[PlayerInFocus].m_nVisibleMoney) {
        HudFn_0031c328(this, 2, 0);
    } else {
        HudFn_0031c328(this, 2, 1);
        m_nLastDisplayScore = players[PlayerInFocus].m_nVisibleMoney;
    }
    if (m_nDisplayScoreState == 0) {
        return;
    }
    char buf[208];
    if (*(s32*)((u8*)CMenuPrefs_GetInstance() + 4) == 4) {
        FormatString(buf, gHud_004B7398, players[PlayerInFocus].m_nVisibleMoney);
    } else {
        FormatString(buf, gHud_004B73A0, players[PlayerInFocus].m_nVisibleMoney);
    }
    f32 y;
    if ((TheCamera_m_WideScreenOn != 0 || CHud_GetDrawRadar((u8*)this) == 0) && m_bShowTopMoney != 0) {
        y = 16.0f;
    } else {
        y = 53.0f;
    }
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 x = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 386.0f : 373.0f;
    DrawTimeAndCashNumbers(buf, x, y, 1);
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawClock() {
    if (m_aHudItems[1] == 0) {
        return;
    }
    if (m_nClockTargetDuration != 0) {
        if (m_bClockTargetActive == 0) {
            u32 hours = m_nClockTargetDuration / 60;
            s32 mins = (s32)fmodf((f32)m_nClockTargetDuration, 60.0f);
            s32 targetMin = (s32)m_nClockTargetMinute - mins;
            if (targetMin < 0) {
                hours++;
                targetMin += 60;
            }
            s32 targetHour = (s32)m_nClockTargetHour - hours;
            if (targetHour < 0) {
                targetHour += 24;
            }
            if (ms_nGameClockHours == targetHour && ms_nGameClockMinutes == targetMin) {
                m_bClockTargetActive = 1;
            }
        }
        if (m_bClockTargetActive != 0) {
            if (ms_nGameClockHours == m_nClockTargetHour && ms_nGameClockMinutes == m_nClockTargetMinute) {
                m_bClockTargetActive = 0;
                m_nClockTargetDuration = 0;
            }
        }
    }
    if (m_bClockTargetActive == 1 && ms_nGameClockSeconds >= 0x1F) {
        m_nClockBeepState = 1;
        return;
    }
    if (m_nClockBeepState == 1) {
        PlayFrontEndSound(DMAudio, 0xA8, 0);
    }
    m_nClockBeepState = 0;
    char buf[208];
    FormatString(buf, gHud_004B73A8, ms_nGameClockHours, ms_nGameClockMinutes);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 x = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 386.0f : 373.0f;
    DrawTimeAndCashNumbers(buf, x, 17.0f, 0);
}
extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031eb18);
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031ed10);
#endif
INCLUDE_ASM("asm/nonmatchings/hud", func_0031EEF0);

#ifdef NON_MATCHING
void CHud_UnusedDrawHook(void) __asm__("FUN_0031ef00");
void CHud_UnusedDrawHook(void) {
}
#else
void CHud_UnusedDrawHook(void) {
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawTimeAndCashNumbers(const char* str, f32 x, f32 y, u8 secondSet) {
    CRGBA color;
    SetRGBA(&color, 0xFF, 0xFF, 0xFF, m_HudAlpha);

    f32 width;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        width = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 9.0f : 8.25f;
    } else {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        width = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 12.0f : 11.0f;
    }

    while (*str != '\0') {
        u8 c = (u8)*str;
        u8 tmp = (u8)(c - '0');
        if (tmp < 10) {
            c = (secondSet != 0) ? (u8)(c - '%') : tmp;
        } else if (c == 0x16) {
            if (secondSet == 0) {
                CRGBA col;
                SetRGBA(&col, 0xF1, 0xAA, 0x39, m_HudAlpha);
                color = col;
            } else {
                CRGBA col;
                SetRGBA(&col, 0x3E, 0x8D, 0xBC, m_HudAlpha);
                color = col;
            }
        } else {
            c = (secondSet != 0) ? 0x15 : 10;
        }

        u32 row = c >> 3;
        u32 col = c - (row << 3);
        f32 width2 = width;
        if (c == 0x16) {
            width2 = width + 3.0f;
        }

        CRect rect;
        CRect_Init(&rect, x, y, x + width2, y + 10.0f);
        f32 u = (f32)col * 0.125f;
        f32 v = (f32)row * 0.265625f;
        str++;
        HudFn_003dff80(&m_Sprites[59], &rect, &color, u, v, u + 0.125f, v, u, v + 0.265625f, u + 0.125f, v + 0.265625f);

        x += (width - 2.0f);
        if (c == 10) {
            x -= 4.0f;
        }
        x = ceilf(x * 1.3333334f) * 0.75f;
    }
}
extern "C" {
void HudFn_0031ef08(f32 x, f32 y, void* hud, const char* str, s32 secondSet) {
    ((CHud*)hud)->DrawTimeAndCashNumbers(str, x, y, (u8)secondSet);
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031ef08);
#endif

#ifdef NON_MATCHING
f32 CHud_GetRadarWidth(void) __asm__("FUN_0031f270");
f32 CHud_GetRadarWidth(void) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        return 48.0f;
    }
    return 64.0f;
}
#else
f32 CHud_GetRadarWidth(void) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        return 48.0f;
    }
    return 64.0f;
}
#endif

#ifdef NON_MATCHING
f32 CHud_GetRadarHeight(void) __asm__("FUN_0031f2c0");
f32 CHud_GetRadarHeight(void) {
    return 48.0f;
}
#else
f32 CHud_GetRadarHeight(void) {
    return 48.0f;
}
#endif

#ifdef NON_MATCHING
f32 CHud_GetRadarX(void) __asm__("FUN_0031f2d0");
f32 CHud_GetRadarX(void) {
    return 28.0f;
}
#else
f32 CHud_GetRadarX(void) {
    return 28.0f;
}
#endif

#ifdef NON_MATCHING
f32 CHud_GetRadarY(void) __asm__("FUN_0031f2e0");
f32 CHud_GetRadarY(void) {
    return 204.0f;
}
#else
f32 CHud_GetRadarY(void) {
    return 204.0f;
}
#endif

#ifdef NON_MATCHING
void CHud_UpdateHudAlpha(CHud* hud) __asm__("FUN_0031f2f0");
void CHud_UpdateHudAlpha(CHud* hud) {
    if (hud->m_nHudFadeTimer == 0) {
        if (hud->m_HudAlpha < 0xD1) {
            hud->m_HudAlpha += 8;
            if (hud->m_HudAlpha > 0xD1) {
                hud->m_HudAlpha = 0xD1;
            }
        }
    } else {
        hud->m_nHudFadeTimer -= 1;
        if (hud->m_HudAlpha > 100) {
            hud->m_HudAlpha -= 8;
            if (hud->m_HudAlpha < 100) {
                hud->m_HudAlpha = 100;
            }
        }
    }
}
#else
void CHud_UpdateHudAlpha(u8* hud) {
    if (*(s32*)(hud + 0x2C18) == 0) {
        if (hud[0x2C0C] < 0xD1) {
            hud[0x2C0C] += 8;
            if (hud[0x2C0C] > 0xD1) {
                hud[0x2C0C] = 0xD1;
            }
        }
    } else {
        *(s32*)(hud + 0x2C18) -= 1;
        if (hud[0x2C0C] > 100) {
            hud[0x2C0C] -= 8;
            if (hud[0x2C0C] < 100) {
                hud[0x2C0C] = 100;
            }
        }
    }
}
__asm__(".balign 8\n");
#endif

INCLUDE_ASM("asm/nonmatchings/hud", func_0031F360);

#ifdef NON_MATCHING
void CHud_SetFontTitleStyle(void) __asm__("FUN_0031f368");
void CHud_SetFontTitleStyle(void) {
    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(0x14);
    Font_SetScale(0.6f);
}
#else
void CHud_SetFontTitleStyle(void) {
    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(0x14);
    Font_SetScale(0.6f);
}
#endif

#ifdef NON_MATCHING
s32 CHud_GetDrawRadar(CHud* hud) __asm__("FUN_0031f3a8");
s32 CHud_GetDrawRadar(CHud* hud) {
    return hud->m_bDrawRadar;
}
#else
s32 CHud_GetDrawRadar(u8* hud) {
    return *(s32*)(hud + 0x242C);
}
#endif

#ifdef NON_MATCHING
void CHud_SetDrawRadar(CHud* hud, s32 drawRadar) __asm__("FUN_0031f3b0");
void CHud_SetDrawRadar(CHud* hud, s32 drawRadar) {
    hud->m_bDrawRadar = drawRadar;
}
#else
void CHud_SetDrawRadar(u8* hud, s32 val) {
    *(s32*)(hud + 0x242C) = val;
}
#endif

#ifdef NON_MATCHING
u16* CHud_GetZoneName(CHud* hud) __asm__("FUN_0031f3b8");
u16* CHud_GetZoneName(CHud* hud) {
    return hud->m_pZoneName;
}
#else
s32 CHud_GetZoneName(u8* hud) {
    return *(s32*)(hud + 0x0C);
}
#endif

#ifdef NON_MATCHING
void CHud_SetLastZoneName(CHud* hud, u16* lastZoneName) __asm__("FUN_0031f3c0");
void CHud_SetLastZoneName(CHud* hud, u16* lastZoneName) {
    hud->m_pLastZoneName = lastZoneName;
}
#else
void CHud_SetLastZoneName(u8* hud, s32 val) {
    *(s32*)(hud + 0x10) = val;
}
#endif

#ifdef NON_MATCHING
u16 CHud_GetClockTargetDuration(CHud* hud) __asm__("FUN_0031f3c8");
u16 CHud_GetClockTargetDuration(CHud* hud) {
    return hud->m_nClockTargetDuration;
}
#else
u16 CHud_GetClockTargetDuration(u8* hud) {
    return *(u16*)(hud + 0x2C10);
}
#endif

#ifdef NON_MATCHING
void CHud_SetClockTargetDuration(CHud* hud, u16 duration) __asm__("FUN_0031f3d0");
void CHud_SetClockTargetDuration(CHud* hud, u16 duration) {
    hud->m_nClockTargetDuration = duration;
}
#else
void CHud_SetClockTargetDuration(u8* hud, s16 val) {
    *(s16*)(hud + 0x2C10) = val;
}
#endif

#ifdef NON_MATCHING
void CHud_SetClockTargetActive(CHud* hud, u8 active) __asm__("FUN_0031f3d8");
void CHud_SetClockTargetActive(CHud* hud, u8 active) {
    hud->m_bClockTargetActive = active;
}
#else
void CHud_SetClockTargetActive(u8* hud, u8 val) {
    hud[0x2C12] = val;
}
#endif

#ifdef NON_MATCHING
u8 CHud_GetHudAlpha(CHud* hud) __asm__("FUN_0031f3e0");
u8 CHud_GetHudAlpha(CHud* hud) {
    return hud->m_HudAlpha;
}
#else
u8 CHud_GetHudAlpha(u8* hud) {
    return hud[0x2C0C];
}
#endif

#ifdef NON_MATCHING
s16 CHud_GetItemToFlash(CHud* hud) __asm__("FUN_0031f3e8");
s16 CHud_GetItemToFlash(CHud* hud) {
    return hud->m_ItemToFlash;
}
#else
s16 CHud_GetItemToFlash(u8* hud) {
    return *(s16*)(hud + 0x2438);
}
#endif

#ifdef NON_MATCHING
void CHud_SetItemToFlash(CHud* hud, s16 item) __asm__("FUN_0031f3f0");
void CHud_SetItemToFlash(CHud* hud, s16 item) {
    hud->m_ItemToFlash = item;
    if (item == 10) {
        hud->m_StaminaFade.m_nState = 4;
        hud->m_StaminaFade.m_nTimer = 40;
    } else if (item == 11) {
        hud->m_BreathFade.m_nState = 4;
        hud->m_BreathFade.m_nTimer = 40;
    }
}
#else
void CHud_SetItemToFlash(u8* hud, s16 val) {
    *(s16*)(hud + 0x2438) = val;
    if (val == 10) {
        u8* p = hud + 0x2C04;
        p[1] = 4;
        p[2] = 0x28;
    } else if (val == 11) {
        u8* p = hud + 0x2C07;
        p[1] = 4;
        p[2] = 0x28;
    }
}
#endif

#ifdef NON_MATCHING
}

void CHud::SetHudItemState(u8 item, s32 state) {
    m_aHudItems[item] = state;
}

s32 CHud::GetUnk2C14() {
    return m_nUnk2C14;
}

void CHud::SetUnk2C14(s32 val) {
    m_nUnk2C14 = val;
}

extern "C" {
#else
void HudFn_0031f430(u8* hud, u8 idx, s32 val) {
    hud += idx * 4;
    *(s32*)(hud + 0x243C) = val;
}

s32 HudFn_0031f448(u8* hud) {
    return *(s32*)(hud + 0x2C14);
}

void HudFn_0031f450(u8* hud, s32 val) {
    *(s32*)(hud + 0x2C14) = val;
}
#endif

#ifdef NON_MATCHING
}
void CHud::SetHideRadar(s32 hide) {
    m_bHideRadar = hide;
}

void CHud::SetClockTargetHour(u8 hour) {
    m_nClockTargetHour = hour;
}

void CHud::SetClockTargetMinute(u8 minute) {
    m_nClockTargetMinute = minute;
}
extern "C" {
#else
void HudFn_0031f458(u8* hud, s32 val) {
    *(s32*)(hud + 0x2430) = val;
}

void HudFn_0031f460(u8* hud, u8 val) {
    hud[0x2C0D] = val;
}

void HudFn_0031f468(u8* hud, u8 val) {
    hud[0x2C0E] = val;
}
#endif

#ifdef NON_MATCHING
}
s32 CHud::GetVehicleState() {
    return m_VehicleState;
}
extern "C" {
#else
s32 HudFn_0031f470(u8* hud) {
    return *(s32*)(hud + 0x2A98);
}
#endif

#ifdef NON_MATCHING
}
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CHud::DrawWeaponIcon() {
    if (m_aHudItems[0] == 0) {
        return;
    }

    CPlayerInfo* players = (CPlayerInfo*)gPlayers;
    CPlayerPed* playerPed = players[PlayerInFocus].m_pPed;

    f32 alpha;
    if (m_nLastWeapon == playerPed->GetWeapon()->m_eWeaponType) {
        alpha = DrawFadeState(HUD_WEAPON_FADING, 0);
    } else {
        alpha = DrawFadeState(HUD_WEAPON_FADING, 1);
        m_nLastWeapon = playerPed->GetWeapon()->m_eWeaponType;
    }

    if ((f32)m_HudAlpha < alpha) {
        alpha = (f32)m_HudAlpha;
    }

    if (m_nWeaponState == 0) {
        return;
    }

    CWeapon* curWeapon = playerPed->GetWeapon();
    s32 ammoTotal = curWeapon->m_nAmmoTotal;
    s32 ammoAmount = GetWeaponInfoForType(curWeapon->m_eWeaponType)->m_nAmountofAmmunition;
    s32 weaponType = playerPed->GetWeapon()->m_eWeaponType;
    CWeaponInfo* weaponInfo = GetWeaponInfoForType(weaponType);

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    f32 right = (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 465.0f : 470.0f;

    f32 left;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        left = right - ((MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 45.5f : 59.0f);
    } else {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        left = right - ((MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) ? 40.5f : 54.0f);
    }

    CRect rect;
    CRect_Init(&rect, left, 16.0f, right, 60.0f);

    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (HudFn_002af138(gpMenuPrefs) == 0) {
        return;
    }

    s32 modelId = weaponInfo->m_nModelId;
    if (modelId <= 0 || weaponType == 0xD) {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        if (HudFn_002af138(gpMenuPrefs) != 0) {
            s32 spriteIdx = (weaponType == 0) ? 0 : 0x45;
            CRGBA col;
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, (u8)(s32)alpha);
            HudFn_003dff80(&m_Sprites[spriteIdx], &rect, &col, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        }
    } else {
        CBaseModelInfo* weaponModel = (modelId < ms_numModelInfos) ? ms_modelInfoPtrs[modelId] : NULL;
        RwTexDictionary* weaponTxd = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(weaponModel->m_txdSlot)->texDict;
        if (weaponTxd != NULL) {
            CBaseModelInfo* weaponModel2 = (modelId < ms_numModelInfos) ? ms_modelInfoPtrs[modelId] : NULL;
            RwTexture* weaponIcon = HudFn_00346b00(weaponTxd, weaponModel2->m_hashKey);
            if (weaponIcon != NULL) {
                RwRenderStateSet(4, 0);
                RwRenderStateSet(1, (s32)weaponIcon->raster);
                rect.top *= 1.6470588f;
                rect.bottom *= 1.6470588f;
                rect.right *= 1.3333334f;
                rect.left *= 1.3333334f;
                f32 halfW = (rect.right - rect.left) * 0.5f;
                f32 halfH = (rect.top - rect.bottom) * 0.5f;
                CSprite_RenderBufferedOneXLUSprite(rect.left + halfW, rect.bottom + halfH, 1.0f, halfW, halfH, 1.0f,
                             0xFF, 0xFF, 0xFF, 0xFF, m_HudAlpha);
                RwRenderStateSet(6, 0);
            }
        }
    }

    if (m_aHudItems[12] != 0) {
        Font_SetStyle(3);
        Font_Reset();
        Font_SetScale(0.24f);
        Font_SetJustify(0x12);

        s32 diff = ammoTotal - playerPed->GetWeapon()->m_nAmmoInClip;
        s32 clamped = 10000;
        if (diff < 10001) {
            clamped = diff;
        }
        if (clamped == 10000) {
            return;
        }
        if (CDarkel_FrenzyOnGoing() != 0) {
            return;
        }

        s32 wt = playerPed->GetWeapon()->m_eWeaponType;
        if (wt == 0 || wt == 0x24 || wt == 0x27) {
            return;
        }
        if (GetWeaponInfoForType(wt)->m_nWeaponSlot < 2) {
            return;
        }

        CRGBA col;
        RGBA_Make(&col, 0xFF, 0xFF, 0xFF, (u8)(s32)alpha);
        Font_SetColor(&col);

        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        if (HudFn_002af138(gpMenuPrefs) == 0) {
            return;
        }

        u16 wBuf[200];
        if ((u32)(ammoAmount - 2) < 0x3E6U) {
            char sepBuf[16];
            f32 xOff = 0.0f;
            s32 curType = playerPed->GetWeapon()->m_eWeaponType;
            if (curType == 0x23 || curType == 0x22) {
                FormatString(sepBuf, gHud_004B7498);
                xOff = -4.0f;
            } else {
                FormatString(sepBuf, gHud_004B74A0);
            }

            char totalBuf[16];
            char clipBuf[16];
            CWeapon* w = playerPed->GetWeapon();
            if (w->m_eWeaponType == 0x21) {
                s32 totalDisp = (ammoTotal - w->m_nAmmoInClip) / 10;
                if (totalDisp > 9999) {
                    totalDisp = 9999;
                }
                FormatString(totalBuf, gHud_004B6ED8, totalDisp);

                s32 clipDisp = playerPed->GetWeapon()->m_nAmmoInClip / 10;
                if (clipDisp > 9999) {
                    clipDisp = 9999;
                }
                FormatString(clipBuf, gHud_004B6ED8, clipDisp);
            } else {
                s32 totalDisp = ammoTotal - w->m_nAmmoInClip;
                if (totalDisp > 9999) {
                    totalDisp = 9999;
                }
                FormatString(totalBuf, gHud_004B6ED8, totalDisp);
                FormatString(clipBuf, gHud_004B6ED8, playerPed->GetWeapon()->m_nAmmoInClip);
            }

            HudFn_003f44e8(0);
            CRect textRect;

            Rect_Set(&textRect, 414.0f, 39.0f, 438.0f, 53.0f);
            Font_DrawRect(&textRect);
            Font_SetJustify(0x14);
            AsciiToUnicode(totalBuf, wBuf);
            Font_PrintString(wBuf, 0, 0);

            Rect_Set(&textRect, xOff * 0.5f + 438.0f, 39.0f, xOff * 0.5f + 444.0f, 53.0f);
            Font_DrawRect(&textRect);
            Font_SetJustify(0x12);
            AsciiToUnicode(sepBuf, wBuf);
            Font_PrintString(wBuf, 0, 0);

            Rect_Set(&textRect, xOff + 444.0f, 39.0f, xOff + 462.0f, 53.0f);
            Font_DrawRect(&textRect);
            Font_SetJustify(0x11);
            AsciiToUnicode(clipBuf, wBuf);
            Font_PrintString(wBuf, 0, 0);
        } else {
            char singleBuf[208];
            FormatString(singleBuf, gHud_004B6ED8, ammoTotal);
            AsciiToUnicode(singleBuf, wBuf);
            Rect_Set((CRect*)&col, 411.0f, 39.0f, 462.0f, 53.0f);
            Font_DrawRect((CRect*)&col);
            Font_PrintString(wBuf, 0, 0);
        }
    }
}
extern "C" {
void HudFn_0031f478(CHud* hud) {
    hud->DrawWeaponIcon();
}
#else
INCLUDE_ASM("asm/nonmatchings/hud", FUN_0031f478);
#endif

}
