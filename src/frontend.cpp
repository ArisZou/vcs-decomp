#include "common.h"
#include "FrontendMenu.h"
#include "FrontendXtra.h"
#include "CPad.h"
#include "CHud.h"
#include "CRGBA.h"
#include "CRect.h"
#include "waypoints.h"

// Minimal typed view of the entity-tracking manager behind D_0048FB90.
struct CEntityTracker {
    u8 m_pad00[0x1F0];
    s32 m_nFlag1F0; // 0x1F0
};

// Frontend 2D rectangle layout used by the font renderer: (left, bottom, right, top).
struct FontRect {
    f32 left;   // 0x00
    f32 bottom; // 0x04
    f32 right;  // 0x08
    f32 top;    // 0x0C
};

// Font glyph table entry (14 bytes).
struct FontGlyph {
    s16 m_nLeft;   // 0x00
    s16 m_nWidth;  // 0x02
    s16 m_nRight;  // 0x04
    u16 m_nHeight; // 0x06
    u16 m_nChar;   // 0x08
    u16 m_nU;      // 0x0A
    u16 m_nV;      // 0x0C
};

// Texture raster format view used when binding a font texture.
struct FontTextureRaster {
    u8 m_pad00[0x0C];
    u32 m_nFormat; // 0x0C
};

struct FontTexture {
    FontTextureRaster* m_pRaster; // 0x00
};

// Streaming/reload callback registered for the font texture.
struct FontReloadCallback;
struct FontReloadCallbackVTable {
    void* m_pUnk00; // 0x00
    void* m_pUnk04; // 0x04
    void (*m_pInvoke)(FontReloadCallback* callback, s32 mode); // 0x08
};

struct FontReloadCallback {
    s32 m_nRefCount;                     // 0x00
    FontReloadCallbackVTable* m_pVTable; // 0x04
    void (*m_pNotify)(s32 mode);         // 0x08
};

extern "C" {

// External data symbols
extern u8 D_0070F308;
extern s32 D_0070F310;
extern s32 D_0070F314;
extern u8 gParticleData __asm__("D_0070F318");
extern const char* D_0072A67C;
extern void* gpMenuPrefs __asm__("D_0048F3D0");
extern void* pWorldLevel __asm__("D_0048F4F8");
extern s32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
extern u8 TheMemoryCard __asm__("D_00510480");
extern u8* gRadar __asm__("D_0048F548");
extern CHud* TheHud __asm__("D_0048F374");
extern s32 D_00489F0C;
extern u8 DMAudio __asm__("D_00520D60");
extern u8 SampleManager __asm__("D_004CDA08");
extern void* gTextObject __asm__("D_0048A2A0");
extern FontTexture** D_00489F70;
extern s32 GsRegQueueCount __asm__("D_00488308");
extern u32 D_00729510Regs[] __asm__("D_00729510");
extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
extern s32 D_00487424;
extern s32 bHasPlayerCheated __asm__("D_00487A54");
extern s32 D_00487A60;
extern s32 D_0048A65C;
extern CEntityTracker* D_0048FB90;
extern s32 gFontDrawEnabled __asm__("D_0051C790");
extern s32** D_0051C798;
extern s32** D_0051C79C;
extern s32** D_0051C7A4;
extern void* D_004BC8A0;
extern u8 MusicManager __asm__("D_004E41E0");
extern u8 D_004E4755;
extern u8 D_004E4756;
extern u8 D_004E4757;
extern u8 D_004CDA0E;
extern s32 D_00489F5C;
extern s32 D_00489F60;
extern s32 D_00489F64;
extern s32 D_00489F68;
extern s32 D_00489F6C;
extern s32 gMemcardUIState __asm__("D_0048A674");
extern s32 CPad_bDisplayNoControllerMessage __asm__("D_004CD338");
extern s32 CPad_bObsoleteControllerMessage __asm__("D_004CD33C");
extern FontReloadCallbackVTable D_0048FDB8;

extern const char D_004BC788[];
extern const char D_004BC7C0[];
extern const char D_004BC8A8[];
extern const char D_004BC8B8[];
extern const char D_004BC8C8[];
extern const char D_004BC8F0[];
extern const char D_004BC8F8[];
extern const char D_004BC910[];
extern const char D_004BC920[];
extern const char D_004BC930[];
extern const char D_004BC940[];
extern const char D_004BC958[];
extern const char D_004BC968[];
extern const char D_004BC970[];
extern const char D_004BC978[];
extern const char D_004BC990[];
extern const char D_004BC9A0[];
extern const char D_004BC9B8[];
extern const char D_004BC9D0[];
extern const char D_004BC9E8[];
extern const char D_004BC9F8[];
extern s64 D_004BCA08;
extern s64 D_004BCA10;
extern const char D_004BCBA0[];
extern const char D_004BCBB0[];
extern const char D_004BCBC0[];
extern const char D_004BCBD0[];
extern const char D_004BCBE0[];
extern const char D_004BCBF8[];
extern const char D_004BCA18[];
extern const char D_004BCA20[];
extern const char D_004BCA28[];
extern const char D_004BCA30[];
extern const char D_004BCA38[];
extern const char D_004BCA40[];
extern const char D_004BCA48[];
extern const char D_004BCA58[];
extern const char D_004BCA60[];
extern const char D_004BCA68[];
extern const char D_004BCA70[];
extern const char D_004BCA78[];
extern const char D_004BCA80[];
extern const char D_004BCA88[];
extern const char D_004BCA90[];
extern const char D_004BCA98[];
extern const char D_004BCAA0[];
extern const char D_004BCAA8[];
extern const char D_004BCAB0[];
extern const char D_004BCAB8[];
extern const char D_004BCAC0[];
extern const char D_004BCAC8[];
extern const char D_004BCAD8[];
extern const char D_004BCAE0[];
extern const char D_004BCAE8[];
extern const char D_004BCAF0[];
extern const char D_004BCAF8[];
extern const char D_004BCB00[];
extern const char D_004BCB08[];
extern const char D_004BCB10[];
extern const char D_004BCB18[];
extern const char D_004BCB28[];
extern const char D_004BCB30[];
extern const char D_004BCB38[];
extern const char D_004BCB40[];
extern const char D_004BCB48[];
extern const char D_004BCB50[];
extern const char D_004BCB58[];
extern const char D_004BCB60[];
extern const char D_004BCB68[];
extern const char D_004BCB78[];
extern const char D_004BCB80[];
extern const char D_004BCB90[];
extern const char D_004BCC08[];
extern const char D_004BCC10[];
extern const char D_004BCC20[];
extern const char D_004BCC30[];
extern const char D_004BCC40[];
extern const char D_004BCC50[];
extern const char D_004BCC60[];
extern const char D_004BCC78[];
extern const char D_004BCCB0[];
extern const char D_004BCCB8[];

// External functions
void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
void CWorldLevel_Alloc(void) __asm__("FUN_00471458");
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void CHud_Alloc(void) __asm__("FUN_00470cf8");
void CRadar_Alloc(void) __asm__("FUN_00471a48");
void* AllocMemory(s32 size) __asm__("FUN_002bd148");
void FreeMemory(void* ptr) __asm__("FUN_002bd1a8");
void StlPoolFree(void* ptr) __asm__("FUN_0046fcf0");
void* StlPoolAlloc(u32 size) __asm__("FUN_0046fc98");
void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
s32 CTxdStore_FindTxdSlot(const char* name) __asm__("FUN_003a5830");
s32 FUN_003a57c8(const char* name);
void* WorldSectors_GetDictionaryBuffer(void* txdStore) __asm__("FUN_00241a18");
void ZlibInflate(void* dict, s32 size, s32 flags, s32 unk) __asm__("FUN_0021fa38");
void FUN_003a5f60(void* dict, s32 slot);
void FUN_003a5b98(s32 slot);
void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
void FUN_003a5da8(s32 slot);
void FUN_003a5988(s32 slot, s32 a, s32 b);
s32 StrCmp(const char* a, const char* b) __asm__("FUN_0045d41c");
void FrontendPage_FocusDefaultWidget(void* page) __asm__("FUN_003ce330");
void FrontendPage_ResetWidgets(void* page) __asm__("FUN_003cde90");
void FrontendPage_ProcessInput(void* page) __asm__("FUN_003cdff8");
s32 MenuPrefs_GetWidescreen(void* obj) __asm__("FUN_002af658");
s32 MemCardScanSaveSlots(void* obj, s32 idx) __asm__("FUN_00276bf0");
s32 FUN_003adee0(u8 arg);
void ResetSaveBuffer(void) __asm__("FUN_003ac960");
void Timer2_SetScissorRect(s32 x, s32 y, s32 w, s32 h) __asm__("FUN_00175408");
void CSprite2d_DrawBuffer(void) __asm__("FUN_003dfdd8");
void* CSprite2d_ctor(void* mem) __asm__("FUN_003dfb58");
void* Font_GetName(void* obj) __asm__("FUN_00262c70");
void CSprite2d_SetTextureMask(void* a, void* b, const char* name) __asm__("FUN_003dfc10");
void Font_SetAtlasWidth(void* obj, s16 val) __asm__("FUN_002615e0");
void Font_SetAtlasHeight(void* obj, s16 val) __asm__("FUN_002615f0");
void CSprite2d_SetRenderState(void* obj) __asm__("FUN_003e0ad0");
void CTxdStore_SetCurrentTxd(void* arg) __asm__("FUN_003a5ad8");
s32 WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
u32 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
u32 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
u32 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
s32 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
u32 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
void Timer2_SetFrameBuffer(s32 a, s32 b, u32 c, u32 d, u32 e, s64 f) __asm__("FUN_002f71a0");
void Timer2_SetZBuffer(s32 a, s32 b, u32 c, s32 d) __asm__("FUN_002f72c8");
void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
void FUN_00266738(u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, u32 g, u32 h);
s32 FUN_002af668(void* obj);
void FUN_002af670(void* obj, s32 val);
void FUN_002af278(void* obj, u8 val);
void* GetPad(s32 idx) __asm__("FUN_002852a8");
s32 FUN_00286d78(void* pad);
s32 FUN_00286d28(void* pad);
s32 FUN_00287300(void* pad);
s32 FUN_002874e0(void* pad);
s32 FUN_002872a8(void* pad);
s32 FUN_00287490(void* pad);
s32 FUN_00287358(void* pad);
s32 FUN_00287530(void* pad);
s32 FUN_002873b0(void* pad);
s32 FUN_00287580(void* pad);
void CPad_ClearControllerState(void* ptr) __asm__("FUN_00283788");
void CPad_UpdatePads(void) __asm__("FUN_00284390");
void FrontendPage_Destroy(void* page, s32 flags) __asm__("FUN_003cdc58");
void EnableStreaming(void) __asm__("FUN_003cbd78");
void StartUserPause(void) __asm__("FUN_002f4d58");
void EndUserPause(void) __asm__("FUN_002f4d68");
void CTimer_Initialise(void) __asm__("FUN_002f4858");
void CTimer_Stop(void) __asm__("FUN_002f4d30");
void Audio_MusicCallB610(void* obj) __asm__("FUN_002fa8c8");
void cDMAudio_ChangeMusicMode(void* obj, u8 val) __asm__("FUN_002fa908");
void FUN_0010e2c8(void* obj, u8 val);
void FrontendPage_ShutdownWidgets(void* page) __asm__("FUN_003cf588");
void FrontendPage_InitWidgets(void* page) __asm__("FUN_003cf4e0");
void FrontendPage_ResetSelectionWidgets(void* page) __asm__("FUN_003ce260");
void FrontendPage_FocusWidgetByName(void* page, void* str) __asm__("FUN_003ce370");
void FrontendPage_Update(void* page) __asm__("FUN_003cddd0");
void FrontendPage_Draw(void* page) __asm__("FUN_003cdf20");
s32 Memcard_AnyFlagSet(void) __asm__("FUN_00108640");
void FUN_00473bc0(void);
void FUN_0017c350(void* obj, s32 val);
s32 StrCaseCmp(const char* a, const char* b) __asm__("FUN_00461b00");
u32 StrLen(const char* s) __asm__("FUN_0045d680");
void StrCpy(char* dst, const char* src) __asm__("FUN_0045d568");
void strcat(char* dst, const char* src) __asm__("FUN_0045d14c");
void* FrontendPage_Init(void* mem, const char* name) __asm__("FUN_003cd978");
s32 ClearAndFadeTaskCamera(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) __asm__("FUN_0021cd20");
void EndTaskFrame(s32 a) __asm__("FUN_0021dad8");
void SetLoadingScreenText(s32 a) __asm__("FUN_0021e160");
void LoadingScreen(s32 a, s32 b, s32 c, s32 d) __asm__("FUN_0021e170");
void CSprite2d_InitPerFrame(void) __asm__("FUN_003dfc50");
void Init2DRenderState(void) __asm__("FUN_0019b118");
void CRect_Init(f32 x1, f32 y1, f32 x2, f32 y2, void* rect) __asm__("FUN_002bf1d8");
void SetRGBA(void* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
void CSprite2d_DrawRect(void* rect, void* col, s32 a) __asm__("FUN_003e0b10");
void Font_SetStyle(s32 a) __asm__("FUN_003f4000");
void Font_Reset(void) __asm__("FUN_003f3c30");
void Rect_Set(f32 a, f32 b, f32 c, f32 d, void* rect) __asm__("FUN_0017a818");
void Font_DrawRect(void* rect) __asm__("FUN_003f4050");
void Font_SetJustify(s32 a) __asm__("FUN_003f41e0");
void RGBA_Make(void* col, s32 a, s32 r, s32 g, s32 b) __asm__("FUN_00470e40");
void Font_SetColor(void* col) __asm__("FUN_003f4020");
void Font_SetScale(f32 a) __asm__("FUN_003f40b0");
void* CText_Construct(void* mem) __asm__("FUN_003fb340");
void* Text_Get(void* obj, const char* s) __asm__("FUN_003fb1a8");
void Font_PrintString(void* s, s32 a, s32 b) __asm__("FUN_003f3d10");
void InitFXString(void* s, const char* lit, void* tmp) __asm__("FUN_00471070");
void* Font_GetTxdSlot(void) __asm__("FUN_002615d8");
s32 Font_GetAtlasWidth(void* tex) __asm__("FUN_002615e8");
s32 Font_GetAtlasHeight(void* tex) __asm__("FUN_002615f8");
s32 Font_GetStyle(void) __asm__("FUN_003f4010");
void CSprite2d_AddToBuffer(f32 u0, f32 v0, f32 u1, f32 v1, f32 u2, f32 v2, f32 u3, f32 v3, void* rect, void* col) __asm__("FUN_003dfce8");
f32 FloorF(f32 x) __asm__("FUN_0044a1e8");
void* GetMainHeap(void) __asm__("FUN_002bb658");
s32 Font_GetState1F0(void) __asm__("FUN_003f4250");
void* HeapAlloc(void* a, s32 b) __asm__("FUN_002bc730");
s32 Font_GetState1F4(void) __asm__("FUN_003f4270");
s32* FUN_0047e960(void* mem, void* a, void* b);
void FUN_0018a240(void* obj);
void FUN_00285230(void);
void DisableStreaming(void) __asm__("FUN_003cbda0");
void FUN_00189150(void);
s32 FUN_002af270(void* obj);
s32 FUN_002af330(void* obj);
void PlayFrontEndSound(void* obj, s32 a, s32 b) __asm__("FUN_002fa808");
void Audio_Service(void* obj) __asm__("FUN_002fa3d0");
void FUN_00286e90(void);
void* MenuPage_FindElement(void* page, void* str) __asm__("FUN_003ce150");
s32 MenuWidget_IsFocused(void* elem) __asm__("FUN_004109a0");
void FUN_003e0c18(void* rect, void* c1, void* c2, void* c3, void* c4);
void* MemMoveBytes(void* dst, const void* src, s32 len) __asm__("FUN_0045cebc");
void GaragesNode_ClearList(void* elem, s32 val) __asm__("FUN_004108c8");
void GaragesNode_AddListItem(void* elem, s32 a, s32 b, void* c, void* d) __asm__("FUN_004106b0");
void FrontendPage_SetFocusedWidget(void* page, void* str) __asm__("FUN_003ce1f8");
void FUN_0017c408(void* obj, s64 a, s64 b);
void RwRenderStateSet(s32 a, s32 b) __asm__("FUN_00175198");
s32 MemCardCheckSpaceForSave(void* obj, s32 idx) __asm__("FUN_00277688");
void FUN_00474258(void* str);
void ThrowStringLengthError(void* str) __asm__("FUN_00470f88");
extern u8 D_0047FA50;
extern u8 gMenuElemTypeInfo __asm__("D_0047A7D0");

// CMenuManager defined in FrontendMenu.h

// Forward declarations for internal calls
void Frontend_DrawBackground(void) __asm__("FUN_003b4430");
CMenuManager* CMenuManager_Create(CMenuManager* self) __asm__("FUN_003b45e8");
void CMenuManager_Destroy(CMenuManager* self, s32 deleteFlag) __asm__("FUN_003b4958");
void CMenuManager_SetDrawState(CMenuManager* self, s32 state) __asm__("FUN_003b4a48");
void CMenuManager_StartUp(CMenuManager* self, s32 setupFlag) __asm__("FUN_003b4b30");
void CMenuManager_ShutDown(CMenuManager* self) __asm__("FUN_003b4e00");
void CMenuManager_DestroyPages(CMenuManager* self) __asm__("FUN_003b4eb0");
void CMenuManager_Deactivate(CMenuManager* self) __asm__("FUN_003b4fd8");
s32 CMenuManager_GetIsMenuActive(CMenuManager* self) __asm__("FUN_003b5130");
void CMenuManager_Update(CMenuManager* self) __asm__("FUN_003b5138");
void* CMenuManager_GetMpPage(CMenuManager* self, u32 pageIndex) __asm__("FUN_003b58d8");
void* CMenuManager_FindPage(CMenuManager* self, const char* name) __asm__("FUN_003b5960");
void* CMenuManager_FindWidePage(CMenuManager* self, const char* name, s32* outIdx) __asm__("FUN_003b5a48");
void* CMenuManager_GetFocusPage(CMenuManager* self) __asm__("FUN_003b5ba8");
void CMenuManager_SwitchPage(CMenuManager* self, const char* name) __asm__("FUN_003b5bd8");
void FUN_003b6218(CMenuManager* self);
void CMenuManager_ActivatePage(CMenuManager* self) __asm__("FUN_003b6250");
s32 FUN_003b62d8(CMenuManager* self);
s32 FUN_003b62f0(CMenuManager* self, const char* name);
s32 FUN_003b6488(CMenuManager* self, const char* a, const char* b);
s32 FUN_003b6628(CMenuManager* self, const char* name);
s32 CMenuManager_LoadTxd(CMenuManager* self) __asm__("FUN_003b67c0");
void FUN_003b6890(CMenuManager* self);
void FUN_003b6910(CMenuManager* self, s32 val);
void FUN_003b6b28(CMenuManager* self, s32 val);
void* FrontendPage_InitSubPage(void* mem, const char* a, const char* b) __asm__("FUN_003cdae0");
void CMenuManager_ProcessPageInput(CMenuManager* self) __asm__("FUN_003b5380");
void CMenuManager_Draw(CMenuManager* self) __asm__("FUN_003b53f8");
s32 CMenuManager_GetInputKey(CMenuManager* self, s32* outKey) __asm__("FUN_003b5758");
void FUN_003b6c20(CMenuManager* self, s32 val);
void FUN_003b6c28(CMenuManager* self, s32 a, void* b, void* c);
void FUN_003b6d38(CMenuManager* self, s32 a, void* b, void* c);
void CMenuManager_OpenPage(CMenuManager* self, const char* name) __asm__("FUN_003b7ba8");
s32 CMenuManager_SetWidgetSelected(CMenuManager* self, const char* pageName, const char* elemName, u8 selected) __asm__("FUN_003b8698");
u8 CMenuManager_GetWidgetSelected(CMenuManager* self, const char* pageName, const char* elemName) __asm__("FUN_003b89c8");
void Font_OnTextureReload(s32 mode) __asm__("FUN_003b9890");
void CMenuManager_InitPageWidgets(CMenuManager* self) __asm__("FUN_003b6b38");
void CMenuManager_ShowErrorPage(CMenuManager* self, s32 code, s32 flag) __asm__("FUN_003b6e48");
void CMenuManager_ProcessRequests(CMenuManager* self) __asm__("FUN_003b7428");
void CMenuManager_CreatePages(CMenuManager* self) __asm__("FUN_003b74d0");
void CMenuManager_SetSliderValue(CMenuManager* self, s32 val) __asm__("FUN_003b7898");
void CMenuManager_ResetPageWidgets(CMenuManager* self) __asm__("FUN_003b78b0");
void CMenuManager_MessageScreen(CMenuManager* self, const char* text, s32 fade) __asm__("FUN_003b6918");
void CMenuManager_ReloadPages(CMenuManager* self) __asm__("FUN_003b7938");
void CMenuManager_SelectPage(CMenuManager* self, const char* name) __asm__("FUN_003b7aa8");
void CMenuManager_ShowMissionPage(CMenuManager* self, s32 flag) __asm__("FUN_003b7c80");
void CMenuManager_UpdatePage(CMenuManager* self, const char* name) __asm__("FUN_003b8248");
void FUN_003b85a0(CMenuManager* self);
void FUN_003b85d8(CMenuManager* self);
s32 CMenuManager_SetPageLayout(CMenuManager* self, void* page) __asm__("FUN_003b85f8");
void Font_BindTexture(void* tex) __asm__("FUN_003b8ce8");
void Font_DrawBackgroundRect(s32 unused, FontRect* rect) __asm__("FUN_003b8dc8");
void Font_DrawGlyph(f32 scale, void* tex, FontGlyph* glyph, FontRect* rect, CRGBA* color) __asm__("FUN_003b8ea0");
void Font_DrawBorder(s32 unused, FontRect* rect, s32 pad, CRGBA* color) __asm__("FUN_003b9418");
void Font_RegisterTextureCallback(void) __asm__("FUN_003b95b0");
void* FUN_003b9938(void* p);
void FUN_003b9968(s32 a, s32 b);

static inline CRadar* Frontend_GetRadar(void) {
    return reinterpret_cast<CRadar*>(gRadar);
}

static inline void MenuString_Free(FXString* str) {
    if (str->m_pBegin != NULL) {
        if ((u32)(str->m_pCap - str->m_pBegin) < 0x101) {
            StlPoolFree(str->m_pBegin);
        } else {
            FreeMemory(str->m_pBegin);
        }
    }
}

static inline CFrontendXtraWidget* Frontend_CastXtraWidget(void* elem) {
    typedef s32 (*DynCastFn)(void*, void*);
    return (elem != NULL &&
            reinterpret_cast<DynCastFn*>(static_cast<CFrontendWidget*>(elem)->m_vtable)[3](elem, &gMenuElemTypeInfo) != 0)
        ? static_cast<CFrontendXtraWidget*>(elem)
        : NULL;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void Frontend_DrawBackground(void) {
    s32 posX = WaterLevel_GetCurrentDisplayXOffset();
    u32 width = WaterLevel_GetDisplayWidth();
    u32 height = WaterLevel_GetDisplayHeight();
    u32 mode = WaterLevel_GetDisplayField58();
    s32 posY = WaterLevel_GetDisplayXOffset();
    u32 scale = WaterLevel_GetDisplayFlags();
    Timer2_SetFrameBuffer(0, posX << 0xB, width, height, mode, -1);
    Timer2_SetZBuffer(0, posY << 0xB, scale, 0);
    s32 idx = GsRegQueueCount;
    D_00729510Regs[idx * 2 + 1] = 0x47;
    D_00729510Regs[idx * 2] = 0x30002;
    GsRegQueueCount = idx + 1;
    Timer2_FlushTexGsRegs();
    FUN_00266738(width, height, 0, 0, 0, 0, 0x800 - (width >> 1), 0x800 - (height >> 1));
    Timer2_SetFrameBuffer(0, posX << 0xB, width, height, mode, 0);
    Timer2_SetZBuffer(0, posY << 0xB, scale, 0);
    Timer2_FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4430);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B4580);

#ifdef NON_MATCHING
void SetReadyForCutsceneMessage(s32 enabled, s32 triggerId) __asm__("FUN_003b4588");
void SetReadyForCutsceneMessage(s32 enabled, s32 triggerId) {
    if (triggerId == 0xFFFF && enabled != 0) {
        D_0070F308 = 0x3B;
        D_0072A67C = D_004BC788;
    }
}

void TriggerReadyForCutsceneMessage(void) __asm__("FUN_003b45c0");
void TriggerReadyForCutsceneMessage(void) {
    SetReadyForCutsceneMessage(1, 0xFFFF);
}
#else
void FUN_003b4588(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        D_0070F308 = 0x3B;
        D_0072A67C = D_004BC788;
    }
}

void FUN_003b45c0(void) {
    FUN_003b4588(1, 0xFFFF);
}
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B45E0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
CMenuManager* CMenuManager_Create(CMenuManager* self) {
    self->m_masterPage = NULL;
    self->m_pagesBegin = NULL;
    self->m_pagesEnd = NULL;
    self->m_pagesCap = NULL;
    self->m_mpPagesBegin = NULL;
    self->m_mpPagesEnd = NULL;
    self->m_mpPagesCap = NULL;
    self->m_unk28 = 0;
    self->m_unk3C = 0;
    self->m_bActive = 0;
    self->m_bTxdLoaded = 0;
    self->m_bMpTxdLoaded = 0;
    self->m_unk4C = 0;
    self->m_unk50 = 0;
    self->m_unk54 = 0;
    self->m_unk58 = 0;
    self->m_unk5C = 0;
    self->m_unk60 = 0;
    self->m_unk64 = NULL;
    self->m_unk68 = 0;
    self->m_txdSlot = 0;
    self->m_unk70 = 0;
    self->m_unk7C = 1;
    self->m_unk80 = 0;
    self->m_unk84 = 0;
    self->m_unk88 = 0;
    self->m_activeMpPage = -1;
    self->m_activePage = -1;

    s32* cb = FUN_0047e960(AllocMemory(0x14), D_004BC8A0, self);
    if (cb != NULL) {
        *cb += 1;
    }
    s32** cur = D_0051C79C;
    if (cur == D_0051C7A4) {
        s32 one = 1;
        s32 sz = (s32)(cur - D_0051C798);
        s32* pAdd = &one;
        if (sz != 0) {
            pAdd = &sz;
        }
        u32 bytes = (u32)(sz + *pAdd) * 4;
        s32** newBuf;
        if (sz + *pAdd == 0) {
            bytes = 0;
            newBuf = NULL;
        } else if (bytes < 0x101) {
            newBuf = static_cast<s32**>(StlPoolAlloc(bytes));
        } else {
            newBuf = static_cast<s32**>(AllocMemory(bytes));
        }
        s32** dst = newBuf;
        for (s32** src = D_0051C798; src != cur; src++, dst++) {
            if (dst != NULL) {
                s32* elem = *src;
                *dst = elem;
                if (elem != NULL) {
                    *elem += 1;
                }
            }
        }
        if (one == 1) {
            if (dst != NULL) {
                *dst = cb;
                if (cb != NULL) {
                    *cb += 1;
                }
            }
            dst++;
        } else {
            for (s32 k = one; k != 0; k--, dst++) {
                if (dst != NULL) {
                    *dst = cb;
                    if (cb != NULL) {
                        *cb += 1;
                    }
                }
            }
        }
        s32** end = D_0051C79C;
        for (s32** p = D_0051C798; p != end; p++) {
            s32* elem = *p;
            if (elem != NULL) {
                *elem -= 1;
                if (*elem == 0) {
                    FreeMemory(elem);
                }
            }
        }
        if (D_0051C798 != NULL) {
            if (((u32)((s32)D_0051C7A4 - (s32)D_0051C798)) < 0x101) {
                StlPoolFree(D_0051C798);
            } else {
                FreeMemory(D_0051C798);
            }
        }
        D_0051C7A4 = reinterpret_cast<s32**>(reinterpret_cast<u8*>(newBuf) + bytes);
        D_0051C798 = newBuf;
        D_0051C79C = dst;
    } else {
        if (cur != NULL) {
            *cur = cb;
            if (cb != NULL) {
                *cb += 1;
            }
        }
        D_0051C79C = cur + 1;
    }
    if (gFontDrawEnabled != 0) {
        typedef void (*CallbackInvoke)(s32*, s32);
        CallbackInvoke invoke = reinterpret_cast<CallbackInvoke>(cb[1] + 8);
        invoke(cb, 0);
    }
    if (cb != NULL) {
        *cb -= 1;
        if (*cb == 0) {
            FreeMemory(cb);
        }
    }
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b45e8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_Destroy(CMenuManager* self, s32 deleteFlag) {
    if (CMenuManager_GetIsMenuActive(self) != 0) {
        CMenuManager_ShutDown(self);
    }
    CMenuManager_DestroyPages(self);
    if (self->m_mpPagesBegin != NULL) {
        u32 bytes = (u32)(self->m_mpPagesCap - self->m_mpPagesBegin) * 4;
        if (bytes < 0x101) {
            StlPoolFree(self->m_mpPagesBegin);
        } else {
            FreeMemory(self->m_mpPagesBegin);
        }
    }
    if (self->m_pagesBegin != NULL) {
        u32 bytes = (u32)(self->m_pagesCap - self->m_pagesBegin) * 4;
        if (bytes < 0x101) {
            StlPoolFree(self->m_pagesBegin);
        } else {
            FreeMemory(self->m_pagesBegin);
        }
    }
    if (self->m_masterPage != NULL) {
        FrontendPage_Destroy(self->m_masterPage, 3);
    }
    if ((deleteFlag & 1) != 0) {
        FreeMemory(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4958);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_SetDrawState(CMenuManager* self, s32 state) {
    if (self->m_unk70 == 0) {
        return;
    }
    if (state < 3) {
        if (state > 0) {
            FUN_003b6890(self);
        }
    } else if (state == 3) {
        CMenuManager_LoadTxd(self);
        CMenuManager_InitPageWidgets(self);
        const char** pageName = static_cast<const char**>(CMenuManager_GetFocusPage(self));
        if (StrCmp(*pageName, D_004BC8A8) == 0 ||
            StrCmp(*static_cast<const char**>(CMenuManager_GetFocusPage(self)), D_004BC8B8) == 0) {
            CMenuManager_ShowErrorPage(static_cast<CMenuManager*>(CMenuManager_GetInstance()), 1, 0);
            CMenuManager* mgr = static_cast<CMenuManager*>(CMenuManager_GetInstance());
            mgr->m_unk60 = 0;
            mgr->m_unk64 = D_004BC8B8;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4a48);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B4B28);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_StartUp(CMenuManager* self, s32 setupFlag) {
    u8 textBuf[16];
    u8 tempBuf[16];
    bool canStart = true;
    FUN_0018a240(&MusicManager);
    FUN_00285230();
    if (self->m_unk3C != 0 || self->m_unk54 != 0) {
        canStart = false;
        if (self->m_unk54 != 0 && self->m_unk60 != 0) {
            canStart = true;
        }
    }
    if (!canStart) {
        return;
    }
    self->m_unk70 = 1;
    FUN_003b6b28(self, 0);
    DisableStreaming();
    StartUserPause();
    FUN_003b6910(static_cast<CMenuManager*>(CMenuManager_GetInstance()), 0);
    CMenuManager_ResetPageWidgets(self);
    CMenuManager_LoadTxd(self);
    CMenuManager_InitPageWidgets(self);
    if (setupFlag != 0) {
        self->m_unk84 = 0;
        self->m_unk7C = D_004E4757;
        if (D_004E4756 == 'n' || D_004E4755 == 'n') {
            self->m_unk7C = 1;
        }
        FUN_00189150();
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        s32 lang = FUN_002af270(gpMenuPrefs);
        self->m_unk80 = lang;
        if (lang == 9) {
            if (gpMenuPrefs == NULL) {
                MenuPrefs_Initialise();
            }
            if (FUN_002af330(gpMenuPrefs) != 1) {
                if (gpMenuPrefs == NULL) {
                    MenuPrefs_Initialise();
                }
                FUN_002af278(gpMenuPrefs, 0);
            }
        }
    }
    PlayFrontEndSound(&DMAudio, 0xAA, 0);
    cDMAudio_ChangeMusicMode(&DMAudio, 0);
    Audio_Service(&DMAudio);
    self->m_unk88 = D_004CDA0E;
    FUN_0010e2c8(&SampleManager, 0x7F);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    gRadar[0x1AD9] = 1;
    if (self->m_unk64 == NULL) {
        if (D_0048A65C == 0) {
            FrontendPage_FocusDefaultWidget(self->m_masterPage);
            CMenuManager_SetSliderValue(self, 0);
            FUN_003b6218(self);
        } else {
            if (bHasPlayerCheated == 0) {
                CMenuManager_SwitchPage(self, D_004BC940);
            } else {
                CMenuManager_SwitchPage(self, D_004BC930);
            }
            CMenuManager_ActivatePage(self);
        }
    } else {
        CMenuManager_SwitchPage(self, self->m_unk64);
        CMenuManager_ActivatePage(self);
        if (StrCmp(self->m_unk64, D_004BC8A8) == 0 ||
            StrCmp(self->m_unk64, D_004BC8B8) == 0) {
            CMenuManager_SetSliderValue(self, 1);
            InitFXString(textBuf, D_004BC920, tempBuf);
            FrontendPage_FocusWidgetByName(self->m_masterPage, textBuf);
            self->m_unk64 = NULL;
        } else {
            self->m_unk64 = NULL;
        }
    }
    self->m_bActive = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4b30);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_ShutDown(CMenuManager* self) {
    if (self->m_unk54 == 0) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        if (FUN_002af668(gpMenuPrefs) != 0) {
            CMenuManager_ReloadPages(self);
        }
        void* pad = GetPad(0);
        if (FUN_00286d78(pad) != 0) {
            u8* p0 = static_cast<u8*>(GetPad(0));
            CPad_ClearControllerState(p0 + 2);
            u8* p1 = static_cast<u8*>(GetPad(0));
            CPad_ClearControllerState(p1 + 0x32);
        }
        FUN_003b6890(self);
        CMenuManager_Deactivate(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4e00);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_DestroyPages(CMenuManager* self) {
    if (self->m_bMpTxdLoaded != 0) {
        if (self->m_masterPage != NULL) {
            FrontendPage_Destroy(self->m_masterPage, 3);
        }
        self->m_masterPage = NULL;
        u32 pageIndex = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                if (self->m_pagesBegin[pageIndex] != NULL) {
                    FrontendPage_Destroy(self->m_pagesBegin[pageIndex], 3);
                }
                pageIndex++;
            } while (pageIndex < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
        self->m_pagesEnd = self->m_pagesBegin;
        pageIndex = 0;
        if ((u32)(self->m_mpPagesEnd - self->m_mpPagesBegin) != 0) {
            do {
                if (self->m_mpPagesBegin[pageIndex] != NULL) {
                    FrontendPage_Destroy(self->m_mpPagesBegin[pageIndex], 3);
                }
                pageIndex++;
            } while (pageIndex < (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin));
        }
        self->m_mpPagesEnd = self->m_mpPagesBegin;
        self->m_bMpTxdLoaded = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4eb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_Deactivate(CMenuManager* self) {
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    Frontend_GetRadar()->m_bFrontendOpen = 0;
    self->m_unk70 = 0;
    D_00489F0C = 0;
    EnableStreaming();
    EndUserPause();
    Audio_MusicCallB610(&DMAudio);
    if (self->m_unk80 == 9 && self->m_unk84 == 0) {
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        FUN_002af278(gpMenuPrefs, static_cast<u8>(self->m_unk80));
    }
    cDMAudio_ChangeMusicMode(&DMAudio, static_cast<u8>(self->m_unk7C));
    FUN_0010e2c8(&SampleManager, static_cast<u8>(self->m_unk88));
    u32 pageIndex = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FrontendPage_ShutdownWidgets(self->m_pagesBegin[pageIndex]);
            pageIndex++;
        } while (pageIndex < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
    self->m_bActive = 0;
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    TheHud->m_nVehicleState = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b4fd8);
#endif

s32 FUN_003b5130(CMenuManager* self) {
    return self->m_bActive;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_Update(CMenuManager* self) {
    CMenuManager_ProcessRequests(self);
    if ((TheCamera_m_WideScreenOn == 0 || D_00487424 != 0) && self->m_unk68 == 0 && D_00487A60 == 0) {
        CPad* pad = CPad::GetPad(0);
        bool toggleMenu = false;
        if ((pad->DisablePlayerControls & 0x200) == 0) {
            CPad* pad2 = CPad::GetPad(0);
            if (pad2->NewState.Start != 0 && pad2->OldState.Start == 0) {
                toggleMenu = true;
            }
        }
        if (!toggleMenu) {
            CPad* pad3 = CPad::GetPad(0);
            if (!((FUN_00286d78(pad3) == 0 || self->m_unk28 == 0 || CMenuManager_GetIsMenuActive(self) == 0) &&
                  D_0048A65C == 0 && self->m_unk30[0] == 0)) {
                toggleMenu = true;
            }
        }
        if (toggleMenu) {
            if (CMenuManager_GetIsMenuActive(self) == 0) {
                self->m_unk30[0] = 0;
                CMenuManager_StartUp(self, 1);
                if (D_0048A65C != 0) {
                    D_0048A65C = 0;
                }
            } else if (Memcard_AnyFlagSet() == 0) {
                CMenuManager_ShutDown(self);
            }
            goto check_active;
        }
    }
    if (self->m_unk50 != 0 && Memcard_AnyFlagSet() == 0) {
        self->m_unk50 = 0;
        CMenuManager_ShutDown(self);
    }

check_active:
    if (CMenuManager_GetIsMenuActive(self) != 0 && self->m_unk68 == 0) {
        if (FUN_003b62d8(self) != 0) {
            if (D_0048FB90 == NULL) {
                FUN_00473bc0();
            }
            if (D_0048FB90->m_nFlag1F0 != 0) {
                if (D_0048FB90 == NULL) {
                    FUN_00473bc0();
                }
                FUN_0017c350(D_0048FB90, 0);
            }
        }
        FrontendPage_Update(self->m_masterPage);
        u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((count & 0xFF) != 0) {
            s8 idx = self->m_activePage;
            if (idx >= 0 && (u32)idx <= count && self->m_pagesBegin[idx] != NULL) {
                FrontendPage_Update(self->m_pagesBegin[idx]);
            }
        }
        if (CMenuManager_GetIsMenuActive(self) != 0 && self->m_unk68 == 0) {
            CMenuManager_ProcessPageInput(self);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5138);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_ProcessPageInput(CMenuManager* self) {
    if (self->m_unk28 == 0) {
        u32 pageCount = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((pageCount & 0xFF) != 0) {
            s8 pageIndex = self->m_activePage;
            if (pageIndex >= 0 && (u32)pageIndex <= pageCount && self->m_pagesBegin[pageIndex] != NULL) {
                FrontendPage_ProcessInput(self->m_pagesBegin[pageIndex]);
            }
        }
    } else {
        FrontendPage_ProcessInput(self->m_masterPage);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5380);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_Draw(CMenuManager* self) {
    FXString str;
    u8 strTmp[16];
    CRect rect;
    CRGBA c0[4];
    CRGBA c1;

    if (CMenuManager_GetIsMenuActive(self) == 0) {
        return;
    }
    s32 mode = self->m_unk4C;
    if (mode == 1) {
        CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &rect);
        SetRGBA(&c1, 0, 0, 0, 0xFF);
        CSprite2d_DrawRect(&rect, &c1, 1);
    } else if (mode == 0) {
        u32 pageCount = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((pageCount & 0xFF) != 0) {
            s8 pageIndex = self->m_activePage;
            if (pageIndex >= 0 && (u32)pageIndex <= pageCount && self->m_pagesBegin[pageIndex] != NULL) {
                FrontendPage_Draw(self->m_pagesBegin[pageIndex]);
            }
        }
        FrontendPage_Draw(self->m_masterPage);
        u32 mpPageCount = (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin);
        if (mpPageCount != 0) {
            s8 mpPageIndex = self->m_activeMpPage;
            if (mpPageIndex >= 0 && (u32)mpPageIndex < mpPageCount && self->m_mpPagesBegin[mpPageIndex] != NULL) {
                FrontendPage_Draw(self->m_mpPagesBegin[mpPageIndex]);
            }
        }
    } else if (mode == 3) {
        u32 pageCount = (u32)(self->m_pagesEnd - self->m_pagesBegin);
        if ((pageCount & 0xFF) != 0) {
            s8 pageIndex = self->m_activePage;
            if (pageIndex >= 0 && (u32)pageIndex <= pageCount && self->m_pagesBegin[pageIndex] != NULL) {
                FrontendPage_Draw(self->m_pagesBegin[pageIndex]);
            }
        }
        u32 mpPageCount = (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin);
        if (mpPageCount != 0) {
            s8 mpPageIndex = self->m_activeMpPage;
            if (mpPageIndex >= 0 && (u32)mpPageIndex < mpPageCount && self->m_mpPagesBegin[mpPageIndex] != NULL) {
                FrontendPage_Draw(self->m_mpPagesBegin[mpPageIndex]);
            }
        }
        const char** pageName = static_cast<const char**>(self->m_pagesBegin[self->m_activePage]);
        if (StrCmp(*pageName, D_004BC910) == 0 ||
            StrCmp(*static_cast<const char**>(self->m_pagesBegin[self->m_activePage]), D_004BC8F8) == 0) {
            InitFXString(&str, D_004BC958, strTmp);
            void* elem = MenuPage_FindElement(self->m_pagesBegin[self->m_activePage], &str);
            MenuString_Free(&str);
            if (elem != NULL && MenuWidget_IsFocused(elem) != 0) {
                CRect_Init(15.0f, 262.0f, 165.0f, 247.0f, &rect);
                c0[0].r = 0; c0[0].g = 0; c0[0].b = 0; c0[0].a = 0xFF;
                c0[1].r = 0; c0[1].g = 0; c0[1].b = 0; c0[1].a = 0xFF;
                c0[2].r = 0; c0[2].g = 0; c0[2].b = 0; c0[2].a = 0xFF;
                c0[3].r = 0; c0[3].g = 0; c0[3].b = 0; c0[3].a = 0xFF;
                FUN_003e0c18(&rect, &c0[0], &c0[1], &c0[2], &c0[3]);
            }
        }
    }
    if (Memcard_AnyFlagSet() == 0) {
        FUN_00286e90();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b53f8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CMenuManager_GetInputKey(CMenuManager* self, s32* outKey) {
    if (D_00487A60 == 0) {
        CPad* pad = CPad::GetPad(0);
        if ((pad->DisablePlayerControls & 0x200) == 0) {
            s32 key = 3;
            if (FUN_00287300(CPad::GetPad(0)) == 0 && FUN_002874e0(CPad::GetPad(0)) == 0) {
                key = 2;
                if (FUN_002872a8(CPad::GetPad(0)) == 0 && FUN_00287490(CPad::GetPad(0)) == 0) {
                    if (FUN_00287358(CPad::GetPad(0)) != 0 || FUN_00287530(CPad::GetPad(0)) != 0) {
                        *outKey = 0;
                        return 1;
                    }
                    key = 1;
                    if (FUN_002873b0(CPad::GetPad(0)) == 0 && FUN_00287580(CPad::GetPad(0)) == 0) {
                        key = 5;
                        if (FUN_00286d78(CPad::GetPad(0)) == 0) {
                            key = 4;
                            if (FUN_00286d28(CPad::GetPad(0)) == 0) {
                                *outKey = 7;
                                return 0;
                            }
                        }
                    }
                }
            }
            *outKey = key;
            return 1;
        }
    }
    *outKey = 7;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5758);
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B58B0);

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* CMenuManager_GetMpPage(CMenuManager* self, u32 pageIndex) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        pageIndex += 6;
    }
    if (pageIndex < (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin)) {
        return self->m_mpPagesBegin[pageIndex];
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b58d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* CMenuManager_FindPage(CMenuManager* self, const char* name) {
    if (name == D_004BC968) {
        return self->m_masterPage;
    }
    void* widePage = CMenuManager_FindWidePage(self, name, NULL);
    if (widePage != NULL) {
        return widePage;
    }
    u32 pageIndex = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            void* page = self->m_pagesBegin[pageIndex];
            if (StrCaseCmp(*static_cast<const char**>(page), name) == 0) {
                return page;
            }
            pageIndex++;
        } while (pageIndex < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5960);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* CMenuManager_FindWidePage(CMenuManager* self, const char* name, s32* outIdx) {
    char wideName[256];
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        u32 nameLen = StrLen(name);
        u32 suffixLen = StrLen(D_004BC970);
        if (suffixLen < nameLen) {
            if (StrCaseCmp(name + (nameLen - suffixLen), D_004BC970) == 0) {
                StrCpy(wideName, name);
            } else {
                StrCpy(wideName, name);
                strcat(wideName, D_004BC970);
            }
        } else {
            StrCpy(wideName, name);
            strcat(wideName, D_004BC970);
        }
        u32 pageIndex = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                void* page = self->m_pagesBegin[pageIndex];
                if (outIdx != NULL) {
                    *outIdx = static_cast<s32>(pageIndex);
                }
                if (StrCaseCmp(*static_cast<const char**>(page), wideName) == 0) {
                    return page;
                }
                pageIndex++;
            } while (pageIndex < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5a48);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void* FUN_003b5ba8(CMenuManager* self) {
    if (self->m_unk28 != 0) {
        return self->m_masterPage;
    }
    return self->m_pagesBegin[self->m_activePage];
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5ba8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_SwitchPage(CMenuManager* self, const char* name) {
    FXString str1;
    FXString str2;
    u8 tmp1[16];
    u8 tmp2[16];
    s32 pageIndex;
    typedef s32 (*DynCastFn)(void*, void*);

    if (name == D_004BC7C0) {
        self->m_activePage = -1;
        return;
    }
    if (StrCmp(name, D_004BC978) == 0) {
        FUN_003b6c20(self, 5);
        CMenuManager_SwitchPage(self, D_004BC990);
        InitFXString(&str1, D_004BC9A0, tmp1);
        void* elem = MenuPage_FindElement(self->m_pagesBegin[self->m_activePage], &str1);
        MenuString_Free(&str1);
        if (elem == NULL) return;
        CFrontendWidget* widget = static_cast<CFrontendWidget*>(elem);
        DynCastFn* vtable = reinterpret_cast<DynCastFn*>(widget->m_vtable);
        if (vtable[3](elem, &D_0047FA50) == 0) return;
        GaragesNode_ClearList(elem, 4);
        InitFXString(&str1, D_004BC7C0, tmp2);
        InitFXString(&str2, D_004BC7C0, tmp1);
        FUN_003b6c28(self, 8, &str1, &str2);
        MenuString_Free(&str2);
        MenuString_Free(&str1);
        return;
    }
    if (StrCmp(name, D_004BC9B8) == 0) {
        FUN_003b6c20(self, 6);
        CMenuManager_SwitchPage(self, D_004BC990);
        InitFXString(&str1, D_004BC9A0, tmp1);
        void* elem = MenuPage_FindElement(self->m_pagesBegin[self->m_activePage], &str1);
        MenuString_Free(&str1);
        if (elem == NULL) return;
        CFrontendWidget* widget = static_cast<CFrontendWidget*>(elem);
        DynCastFn* vtable = reinterpret_cast<DynCastFn*>(widget->m_vtable);
        if (vtable[3](elem, &D_0047FA50) == 0) return;
        GaragesNode_ClearList(elem, 4);
        InitFXString(&str1, D_004BC7C0, tmp1);
        InitFXString(&str2, D_004BC7C0, tmp2);
        FUN_003b6c28(self, 9, &str1, &str2);
        MenuString_Free(&str2);
        MenuString_Free(&str1);
        return;
    }
    if (StrCmp(name, D_004BC9D0) == 0) {
        FUN_003b6c20(self, 7);
        CMenuManager_SwitchPage(self, D_004BC990);
        InitFXString(&str1, D_004BC9A0, tmp1);
        void* elem = MenuPage_FindElement(self->m_pagesBegin[self->m_activePage], &str1);
        MenuString_Free(&str1);
        if (elem == NULL) return;
        CFrontendWidget* widget = static_cast<CFrontendWidget*>(elem);
        DynCastFn* vtable = reinterpret_cast<DynCastFn*>(widget->m_vtable);
        if (vtable[3](elem, &D_0047FA50) == 0) return;
        GaragesNode_ClearList(elem, 4);
        InitFXString(&str1, D_004BC7C0, tmp1);
        InitFXString(&str2, D_004BC7C0, tmp2);
        FUN_003b6c28(self, 0x19, &str1, &str2);
        MenuString_Free(&str2);
        MenuString_Free(&str1);
        InitFXString(&str1, D_004BC9E8, tmp1);
        InitFXString(&str2, D_004BC7C0, tmp2);
        FUN_003b6c28(self, 3, &str1, &str2);
        MenuString_Free(&str2);
        MenuString_Free(&str1);
        return;
    }
    void* page = CMenuManager_FindWidePage(self, name, &pageIndex);
    if (page == NULL) {
        u32 i = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                void* candidate = self->m_pagesBegin[i];
                if (StrCaseCmp(*static_cast<const char**>(candidate), name) == 0) {
                    pageIndex = static_cast<s32>(i);
                    page = candidate;
                }
                i++;
            } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
        if (page == NULL) {
            self->m_activePage = -1;
            return;
        }
    }
    self->m_activePage = static_cast<s8>(pageIndex);
    FrontendPage_FocusDefaultWidget(page);
    FrontendPage_ResetSelectionWidgets(page);
    if (self->m_unk28 == 0) {
        FUN_003b85a0(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b5bd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6218(CMenuManager* self) {
    self->m_unk28 = 1;
    FUN_003b85d8(self);
    FUN_003b6910((CMenuManager*)CMenuManager_GetInstance(), 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6218);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_ActivatePage(CMenuManager* self) {
    self->m_unk2C = 0;
    self->m_unk28 = 0;
    FUN_003b85a0(self);
    void* page = self->m_pagesBegin[self->m_activePage];
    if (StrCmp(*static_cast<const char**>(page), D_004BC910) == 0) {
        FrontendPage_FocusDefaultWidget(page);
    }
    FUN_003b6910(static_cast<CMenuManager*>(CMenuManager_GetInstance()), 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6250);
#endif

s32 FUN_003b62d8(CMenuManager* self) {
    return self->m_unk28;
}

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B62E0);

static inline void PushPage(void**& begin, void**& end, void**& cap, void* page) {
    if (end == cap) {
        s32 one = 1;
        s32 sz = (s32)(end - begin);
        s32* pAdd = &one;
        if (sz != 0) pAdd = &sz;
        u32 bytes = (u32)(sz + *pAdd) * 4;
        void** newBuf;
        if (sz + *pAdd == 0) {
            newBuf = NULL;
            bytes = 0;
        } else if (bytes < 0x101) {
            newBuf = (void**)StlPoolAlloc(bytes);
        } else {
            newBuf = (void**)AllocMemory(bytes);
        }
        void** dst;
        if (end == begin) {
            dst = newBuf;
        } else {
            void* p = MemMoveBytes(newBuf, begin, (s32)end - (s32)begin);
            dst = (void**)((u8*)p + ((s32)end - (s32)begin));
        }
        for (s32 k = one; k != 0; k--, dst++) {
            *dst = page;
        }
        if (begin != NULL) {
            if ((u32)((s32)cap - (s32)begin) < 0x101) StlPoolFree(begin);
            else FreeMemory(begin);
        }
        begin = newBuf;
        cap = (void**)((u8*)newBuf + bytes);
        end = dst;
    } else {
        if (end != NULL) {
            *end = page;
        }
        end++;
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b62f0(CMenuManager* self, const char* name) {
    void* page = FrontendPage_Init(AllocMemory(0x4C), name);
    PushPage(self->m_pagesBegin, self->m_pagesEnd, self->m_pagesCap, page);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b62f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b6488(CMenuManager* self, const char* a, const char* b) {
    void* page = FrontendPage_InitSubPage(AllocMemory(0x4C), a, b);
    PushPage(self->m_pagesBegin, self->m_pagesEnd, self->m_pagesCap, page);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6488);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 FUN_003b6628(CMenuManager* self, const char* name) {
    void* page = FrontendPage_Init(AllocMemory(0x4C), name);
    PushPage(self->m_mpPagesBegin, self->m_mpPagesEnd, self->m_mpPagesCap, page);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6628);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CMenuManager_LoadTxd(CMenuManager* self) {
    if (self->m_bTxdLoaded == 0) {
        CTxdStore_PushCurrentTxd();
        s32 slot = CTxdStore_FindTxdSlot(D_004BC9F8);
        if (slot == -1) {
            slot = FUN_003a57c8(D_004BC9F8);
        }
        if (pWorldLevel == NULL) {
            CWorldLevel_Alloc();
        }
        void* dictionary = WorldSectors_GetDictionaryBuffer(pWorldLevel);
        ZlibInflate(dictionary, self->m_txdSlot, 0x100000, 0);
        FUN_003a5f60(dictionary, slot);
        self->m_bTxdLoaded = 1;
        FUN_003a5b98(slot);
        CTxdStore_PopCurrentTxd();
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b67c0);
#endif

void FUN_003b6890(CMenuManager* self) {
    if (self->m_bTxdLoaded != 0) {
        s32 slot = CTxdStore_FindTxdSlot(D_004BC9F8);
        if (slot != -1) {
            self->m_bTxdLoaded = 0;
            FUN_003a5da8(slot);
            FUN_003a5988(slot, 0, 0);
        }
    }
}

void FUN_003b68f8(CMenuManager* self, s32 val) {
    self->m_txdSlot = val;
}

s32 FUN_003b6900(CMenuManager* self) {
    return self->m_unk3C;
}

void FUN_003b6908(CMenuManager* self, s32 val) {
    self->m_unk3C = val;
}

void FUN_003b6910(CMenuManager* self, s32 val) {
    self->m_unk4C = val;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMenuManager_MessageScreen(CMenuManager* self, const char* text, s32 fade) {
    CRect rect1;
    CRGBA col1;
    CRect rect2;
    CRGBA col2;
    if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, (fade != 0) ? 0xFF : 0) != 0) {
        CSprite2d_InitPerFrame();
        Init2DRenderState();
        CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &rect1);
        SetRGBA(&col1, 0xFF, 0xFF, 0xFF, 0xFF);
        if (fade != 0) {
            CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &rect2);
            SetRGBA(&col2, 0, 0, 0, 0xFF);
            CSprite2d_DrawRect(&rect2, &col2, 1);
        }
        Font_SetStyle(1);
        Font_Reset();
        Rect_Set(20.0f, 20.0f, 458.0f, 250.0f, &rect2);
        Font_DrawRect(&rect2);
        Font_SetJustify(0x12);
        RGBA_Make(&rect2, 0x1E, 0xFF, 0xFF, 0xFF);
        Font_SetColor(&rect2);
        Font_SetScale(0.7f);
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        Font_PrintString(Text_Get(gTextObject, text), 0, 0);
        EndTaskFrame(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6918);
#endif

s32 FUN_003b6b18(CMenuManager* self) {
    return self->m_unk54;
}

void FUN_003b6b20(CMenuManager* self, s32 val) {
    self->m_unk54 = val;
}

void FUN_003b6b28(CMenuManager* self, s32 val) {
    self->m_unk68 = val;
}

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B6B30);

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMenuManager_InitPageWidgets(CMenuManager* self) {
    FrontendPage_InitWidgets(self->m_masterPage);
    u32 pageIndex = 0;
    if ((u32)(self->m_mpPagesEnd - self->m_mpPagesBegin) != 0) {
        do {
            FrontendPage_InitWidgets(self->m_mpPagesBegin[pageIndex]);
            pageIndex++;
        } while (pageIndex < (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin));
    }
    pageIndex = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FrontendPage_InitWidgets(self->m_pagesBegin[pageIndex]);
            pageIndex++;
        } while (pageIndex < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6b38);
#endif

void FUN_003b6c20(CMenuManager* self, s32 val) {
    self->m_unk78 = val;
}

static inline void SetConfirmActionHelper(CMenuManager* self, s32 op, s32 actionId, void* arg1, void* arg2) {
    FXString nameStr;
    u8 allocScratch[16];
    InitFXString(&nameStr, D_004BC9A0, allocScratch);
    CFrontendWidget* widget = (CFrontendWidget*)MenuPage_FindElement(self->m_pagesBegin[self->m_activePage], &nameStr);
    if (nameStr.m_pBegin != NULL) {
        if ((u32)(nameStr.m_pCap - nameStr.m_pBegin) < 0x101) {
            StlPoolFree(nameStr.m_pBegin);
        } else {
            FreeMemory(nameStr.m_pBegin);
        }
    }
    if (widget != NULL) {
        typedef s32 (*DynCastFn)(CFrontendWidget*, void*);
        DynCastFn* vtable = (DynCastFn*)widget->m_vtable;
        if (vtable[3](widget, &D_0047FA50) != 0) {
            CFrontendWidget* casted = vtable[3](widget, &D_0047FA50) ? widget : NULL;
            GaragesNode_AddListItem(casted, op, actionId, arg1, arg2);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6c28(CMenuManager* self, s32 a, void* b, void* c) {
    SetConfirmActionHelper(self, 4, a, b, c);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6c28);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b6d38(CMenuManager* self, s32 a, void* b, void* c) {
    SetConfirmActionHelper(self, 5, a, b, c);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6d38);
#endif

static inline void FreeString(s32* str) {
    if (str[0] != 0) {
        if ((u32)(str[3] - str[0]) < 0x101) {
            StlPoolFree((void*)str[0]);
        } else {
            FreeMemory((void*)str[0]);
        }
    }
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMenuManager_ShowErrorPage(CMenuManager* self, s32 code, s32 flag) {
    s32 str1[4], str2[4], str3[4], str4[4];
    u8 tmp1[16], tmp2[16], tmp3[16], tmp4[16];
    u8 tmp5[16], tmp6[16], tmp7[16], tmp8[16];
    FUN_003b6c20(self, code);
    void* masterPage = CMenuManager_FindPage(self, D_004BC968);
    InitFXString(str1, D_004BC920, tmp1);
    FrontendPage_SetFocusedWidget(masterPage, str1);
    FreeString(str1);
    CMenuManager_SwitchPage(self, D_004BC8B8);
    InitFXString(str1, D_004BC9A0, tmp1);
    void* elem = MenuPage_FindElement(self->m_pagesBegin[self->m_activePage], str1);
    FreeString(str1);
    if (elem != NULL) {
        typedef s32 (*DynCastFn)(void*, void*);
        CFrontendWidget* widget = static_cast<CFrontendWidget*>(elem);
        DynCastFn* vtable = reinterpret_cast<DynCastFn*>(widget->m_vtable);
        if (vtable[3](widget, &D_0047FA50) != 0) {
            CFrontendWidget* casted = vtable[3](widget, &D_0047FA50) != 0 ? widget : NULL;
            GaragesNode_ClearList(casted, 4);
            CFrontendWidget* casted2 = vtable[3](widget, &D_0047FA50) != 0 ? widget : NULL;
            GaragesNode_ClearList(casted2, 5);
            InitFXString(str1, D_004BC8A8, tmp2);
            InitFXString(str3, D_004BC7C0, tmp3);
            FUN_003b6c28(self, 3, str1, str3);
            FreeString(str3);
            FreeString(str1);
            InitFXString(str1, D_004BC8A8, tmp1);
            InitFXString(str4, D_004BC7C0, tmp4);
            FUN_003b6d38(self, 3, str1, str4);
            FreeString(str4);
            FreeString(str1);
            if (D_0048FB90 == NULL) {
                FUN_00473bc0();
            }
            FUN_0017c408(D_0048FB90, D_004BCA08, D_004BCA10);
            if (flag == 0) {
                InitFXString(str1, D_004BC7C0, tmp1);
                InitFXString(str2, D_004BC7C0, tmp7);
                FUN_003b6c28(self, 6, str1, str2);
                FreeString(str2);
                FreeString(str1);
                InitFXString(str1, D_004BC7C0, tmp1);
                InitFXString(str2, D_004BC7C0, tmp8);
                FUN_003b6d38(self, 6, str1, str2);
                FreeString(str2);
                FreeString(str1);
            } else {
                InitFXString(str1, D_004BC7C0, tmp1);
                InitFXString(str2, D_004BC7C0, tmp5);
                FUN_003b6c28(self, 5, str1, str2);
                FreeString(str2);
                FreeString(str1);
                InitFXString(str1, D_004BC7C0, tmp1);
                InitFXString(str2, D_004BC7C0, tmp6);
                FUN_003b6d38(self, 5, str1, str2);
                FreeString(str2);
                FreeString(str1);
            }
        }
    }
    CMenuManager_ActivatePage(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b6e48);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMenuManager_ProcessRequests(CMenuManager* self) {
    if (self->m_unk58 != 0 && CMenuManager_GetIsMenuActive(self) != 0) {
        if (self->m_unk5C != 0) {
            FUN_003b6890(self);
            FUN_003b6910(self, 1);
        } else {
            self->m_unk58 = 0;
            FUN_003b6890(self);
            CMenuManager_Deactivate(self);
        }
    }
    if (self->m_unk60 != 0) {
        if (CMenuManager_GetIsMenuActive(self) != 0) {
            CMenuManager_StartUp(self, 0);
        }
        self->m_unk60 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7428);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMenuManager_CreatePages(CMenuManager* self) {
    if (self->m_bMpTxdLoaded == 0) {
        if (CTxdStore_FindTxdSlot(D_004BC9F8) == -1) {
            FUN_003a57c8(D_004BC9F8);
        }
        void* masterPage = FrontendPage_Init(AllocMemory(0x4C), D_004BC8F0);
        void* oldMasterPage = self->m_masterPage;
        if (masterPage != oldMasterPage && oldMasterPage != NULL) {
            FrontendPage_Destroy(oldMasterPage, 3);
        }
        self->m_masterPage = masterPage;
        FUN_003b62f0(self, D_004BCA18);
        FUN_003b62f0(self, D_004BCA20);
        FUN_003b62f0(self, D_004BCA28);
        FUN_003b62f0(self, D_004BCA30);
        FUN_003b62f0(self, D_004BCA38);
        FUN_003b62f0(self, D_004BCA40);
        FUN_003b62f0(self, D_004BCA48);
        FUN_003b62f0(self, D_004BCA58);
        FUN_003b6488(self, D_004BCA60, D_004BCA68);
        FUN_003b6488(self, D_004BCA60, D_004BCA70);
        FUN_003b6488(self, D_004BCA60, D_004BCA78);
        FUN_003b6488(self, D_004BCA60, D_004BCA80);
        FUN_003b6488(self, D_004BCA60, D_004BCA88);
        FUN_003b6488(self, D_004BCA60, D_004BCA90);
        FUN_003b6488(self, D_004BCA60, D_004BCA98);
        FUN_003b6488(self, D_004BCA60, D_004BCAA0);
        FUN_003b6488(self, D_004BCA60, D_004BCAA8);
        FUN_003b6488(self, D_004BCA60, D_004BCAB0);
        FUN_003b6488(self, D_004BCA60, D_004BCAB8);
        FUN_003b6488(self, D_004BCA60, D_004BCAC0);
        FUN_003b6488(self, D_004BCA60, D_004BCAC8);
        FUN_003b6488(self, D_004BCAD8, D_004BCAE0);
        FUN_003b6488(self, D_004BCAD8, D_004BCAE8);
        FUN_003b6488(self, D_004BCAD8, D_004BCAF0);
        FUN_003b6488(self, D_004BCAD8, D_004BCAF8);
        FUN_003b6488(self, D_004BCAD8, D_004BCB00);
        FUN_003b6488(self, D_004BCAD8, D_004BCB08);
        FUN_003b6488(self, D_004BCAD8, D_004BCB10);
        FUN_003b6488(self, D_004BCAD8, D_004BCB18);
        FUN_003b6628(self, D_004BCB28);
        FUN_003b6628(self, D_004BCB30);
        FUN_003b6628(self, D_004BCB38);
        FUN_003b6628(self, D_004BCB40);
        FUN_003b6628(self, D_004BCB48);
        FUN_003b6628(self, D_004BCB50);
        FUN_003b6628(self, D_004BCB58);
        FUN_003b6628(self, D_004BCB60);
        FUN_003b6628(self, D_004BCB68);
        FUN_003b6628(self, D_004BCB78);
        FUN_003b6628(self, D_004BCB80);
        FUN_003b6628(self, D_004BCB90);
        self->m_bMpTxdLoaded = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b74d0);
#endif

void FUN_003b7860(CMenuManager* self) {
    if (self->m_unk58 != 0) {
        FUN_003b6910(self, 2);
    }
    self->m_unk5C = 0;
}

void FUN_003b7898(CMenuManager* self, s32 val) {
    self->m_activeMpPage = (s8)val;
    D_0070F310 = (s8)val;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CMenuManager_ResetPageWidgets(CMenuManager* self) {
    u32 pageIndex = 0;
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FrontendPage_ResetWidgets(self->m_pagesBegin[pageIndex]);
            pageIndex++;
        } while (pageIndex < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b78b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_ReloadPages(CMenuManager* self) {
    FXString str;
    u8 strTmp[16];
    CPad* pad = CPad::GetPad(0);
    pad->DisablePlayerControls |= 0x200;
    SetLoadingScreenText(1);
    LoadingScreen(0, 0, 0, 0);
    LoadingScreen(0, 0, 0, 0);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    FUN_002af670(gpMenuPrefs, 0);
    CMenuManager_DestroyPages(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    CMenuManager_CreatePages(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    CMenuManager_ResetPageWidgets(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    CMenuManager_LoadTxd(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    CMenuManager_InitPageWidgets(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
    if (FUN_003b62d8(self) != 0) {
        InitFXString(&str, D_004BC8C8, strTmp);
        FrontendPage_FocusWidgetByName(CMenuManager_GetFocusPage(static_cast<CMenuManager*>(CMenuManager_GetInstance())), &str);
    }
    FrontendPage_ResetSelectionWidgets(CMenuManager_FindPage(static_cast<CMenuManager*>(CMenuManager_GetInstance()), D_004BC910));
    for (s32 i = 9; i >= 0; i--) {
        CPad_UpdatePads();
    }
    pad = CPad::GetPad(0);
    pad->DisablePlayerControls &= 0xFDFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7938);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_SelectPage(CMenuManager* self, const char* name) {
    if (name != D_004BC7C0) {
        u32 i = 0;
        if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
            do {
                void* page = self->m_pagesBegin[i];
                if (StrCaseCmp(static_cast<CFrontendPage*>(page)->m_szName, name) == 0) {
                    FUN_003b6910(self, 3);
                    self->m_activePage = (s8)i;
                    FrontendPage_FocusDefaultWidget(page);
                    FrontendPage_ResetSelectionWidgets(page);
                    if (self->m_unk28 == 0) {
                        FUN_003b85a0(static_cast<CMenuManager*>(CMenuManager_GetInstance()));
                    }
                    return;
                }
                i++;
            } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
        }
    }
    self->m_activePage = -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7aa8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_OpenPage(CMenuManager* self, const char* name) {
    u32 i = 0;
    self->m_unk70 = 1;
    StartUserPause();
    FUN_003b6910(static_cast<CMenuManager*>(CMenuManager_GetInstance()), 0);
    CMenuManager_LoadTxd(self);
    if ((u32)(self->m_pagesEnd - self->m_pagesBegin) != 0) {
        do {
            FrontendPage_InitWidgets(self->m_pagesBegin[i]);
            i++;
        } while (i < (u32)(self->m_pagesEnd - self->m_pagesBegin));
    }
    CMenuManager_SelectPage(self, name);
    self->m_unk28 = 0;
    self->m_bActive = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7ba8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_ShowMissionPage(CMenuManager* self, s32 flag) {
    s32 str[4];
    u8 strTmp[16];
    const char* pageName = NULL;
    InitFXString(str, D_004BCBA0, strTmp);
    void* elem = MenuPage_FindElement(CMenuManager_FindPage(static_cast<CMenuManager*>(CMenuManager_GetInstance()), D_004BCBB0), str);
    if (flag == 0) {
        CMenuManager_OpenPage(self, D_004BCBC0);
        for (s32 i = 0x59; i >= 0; i--) {
            ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
            RwRenderStateSet(7, 2);
            CMenuManager_UpdatePage(self, D_004BCBC0);
            RwRenderStateSet(7, 1);
            EndTaskFrame(0);
        }
        s32 st = MemCardCheckSpaceForSave(&TheMemoryCard, 0);
        if (st == 1) {
            pageName = D_004BCBB0;
            Frontend_CastXtraWidget(elem)->m_nSelected = 1;
        } else if (st == 0) {
            FreeString(str);
            return;
        } else if (st == 2) {
            pageName = D_004BCBB0;
            Frontend_CastXtraWidget(elem)->m_nSelected = 2;
        } else if (st == 3) {
            pageName = D_004BCBB0;
            Frontend_CastXtraWidget(elem)->m_nSelected = 0;
        }
    } else {
        pageName = D_004BCBD0;
    }
    CTimer_Initialise();
    StartUserPause();
    gMemcardUIState = 0;
    s32 done = 0;
    if (CMenuManager_GetIsMenuActive(self) == 0) {
        CMenuManager_OpenPage(self, pageName);
    }
    do {
        CPad_UpdatePads();
        D_00489F68++;
        if (D_00489F68 > 0x1E || gMemcardUIState == 2) {
            s32 st = MemCardCheckSpaceForSave(&TheMemoryCard, 0);
            D_00489F68 = 0;
            if (D_00489F6C != st) {
                D_00489F6C = st;
            }
            if (st == 1) {
                pageName = D_004BCBB0;
                Frontend_CastXtraWidget(elem)->m_nSelected = 1;
            } else if (st == 0) {
                pageName = NULL;
                done = 1;
            } else if (st == 2) {
                pageName = D_004BCBB0;
                Frontend_CastXtraWidget(elem)->m_nSelected = 2;
            } else if (st == 3) {
                pageName = D_004BCBB0;
                Frontend_CastXtraWidget(elem)->m_nSelected = 0;
            }
            gMemcardUIState = 0;
        }
        ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
        RwRenderStateSet(7, 2);
        if (CPad_bDisplayNoControllerMessage == 0 && CPad_bObsoleteControllerMessage == 0 && D_00489F5C == 0) {
            if ((D_00489F64 == 0 || --D_00489F64 == 0) && pageName != NULL) {
                CMenuManager_UpdatePage(self, pageName);
            } else {
                CMenuManager_UpdatePage(self, D_004BCBF8);
            }
            if (gMemcardUIState == 2) {
                D_00489F64 = 5;
            }
        } else {
            if (CPad_bObsoleteControllerMessage != 0 || CPad_bDisplayNoControllerMessage != 0 || D_00489F5C == 0) {
                D_00489F5C = 1;
                D_00489F60 = 0x46;
            } else {
                D_00489F60--;
                if (D_00489F60 < 1) {
                    D_00489F5C = 0;
                    done = 0;
                    gMemcardUIState = 2;
                }
            }
            CMenuManager_SetWidgetSelected(self, D_004BCBD0, D_004BCBE0, 0);
            CMenuManager_UpdatePage(self, D_004BCBD0);
        }
        RwRenderStateSet(7, 1);
        EndTaskFrame(0);
    } while (CPad_bDisplayNoControllerMessage != 0 || CPad_bObsoleteControllerMessage != 0 || D_00489F5C != 0 || (gMemcardUIState != 1 && done == 0));
    ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
    EndTaskFrame(0);
    ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xFF);
    EndTaskFrame(0);
    EndUserPause();
    CTimer_Stop();
    gMemcardUIState = 0;
    FreeString(str);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b7c80);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void CMenuManager_UpdatePage(CMenuManager* self, const char* name) {
    void* page = CMenuManager_FindPage(self, name);
    u32 count = (u32)(self->m_pagesEnd - self->m_pagesBegin);
    if ((count & 0xFF) != 0) {
        s8 idx = self->m_activePage;
        if (idx >= 0 && (u32)idx <= count) {
            void* cur = self->m_pagesBegin[idx];
            if (cur != NULL) {
                if (page != NULL && page != cur) {
                    CMenuManager_SelectPage(self, name);
                    self->m_unk28 = 0;
                    cur = page;
                }
                if (cur != NULL) {
                    FrontendPage_Update(cur);
                    FrontendPage_Draw(cur);
                }
            }
        }
    }
    if (CMenuManager_GetIsMenuActive(self) != 0) {
        CMenuManager_ProcessPageInput(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8248);
#endif

#ifdef NON_MATCHING
void CMenuManager_LoadMpFrontendTxd(CMenuManager* self) __asm__("FUN_003b8320");
void CMenuManager_LoadMpFrontendTxd(CMenuManager* self) {
    if (self->m_bMpTxdLoaded == 0) {
        if (CTxdStore_FindTxdSlot(D_004BC9F8) == -1) {
            FUN_003a57c8(D_004BC9F8);
        }
        FUN_003b6488(self, D_004BCAD8, D_004BCC08);
        FUN_003b6488(self, D_004BCAD8, D_004BCC10);
        FUN_003b6488(self, D_004BCAD8, D_004BCC20);
        FUN_003b6488(self, D_004BCAD8, D_004BCC30);
        self->m_bMpTxdLoaded = 1;
    }
}
#else
void FUN_003b8320(CMenuManager* self) {
    if (self->m_bMpTxdLoaded == 0) {
        if (CTxdStore_FindTxdSlot(D_004BC9F8) == -1) {
            FUN_003a57c8(D_004BC9F8);
        }
        FUN_003b6488(self, D_004BCAD8, D_004BCC08);
        FUN_003b6488(self, D_004BCAD8, D_004BCC10);
        FUN_003b6488(self, D_004BCAD8, D_004BCC20);
        FUN_003b6488(self, D_004BCAD8, D_004BCC30);
        self->m_bMpTxdLoaded = 1;
    }
}
#endif

#ifdef NON_MATCHING
void CMenuManager_UnloadFrontendTxd(CMenuManager* self) __asm__("FUN_003b83d8");
void CMenuManager_UnloadFrontendTxd(CMenuManager* self) {
    if (self->m_bTxdLoaded != 0) {
        s32 slot = CTxdStore_FindTxdSlot(D_004BC9F8);
        if (slot != -1) {
            self->m_bTxdLoaded = 0;
            FUN_003a5da8(slot);
        }
        FUN_003a5988(slot, 0, 0);
        CMenuManager_DestroyPages(self);
        self->m_bActive = 0;
    }
}
#else
void FUN_003b83d8(CMenuManager* self) {
    if (self->m_bTxdLoaded != 0) {
        s32 slot = CTxdStore_FindTxdSlot(D_004BC9F8);
        if (slot != -1) {
            self->m_bTxdLoaded = 0;
            FUN_003a5da8(slot);
        }
        FUN_003a5988(slot, 0, 0);
        CMenuManager_DestroyPages(self);
        self->m_bActive = 0;
    }
}
#endif

s32 FUN_003b8450(CMenuManager* self) {
    if (MemCardScanSaveSlots(&TheMemoryCard, 0) != 0) {
        CMenuManager_SelectPage(self, D_004BCC40);
        return 1;
    }
    return 0;
}

s32 FUN_003b84a0(CMenuManager* self) {
    if (MemCardScanSaveSlots(&TheMemoryCard, 0) == 1) {
        CMenuManager_SelectPage(self, D_004BCC50);
        return 1;
    }
    return 0;
}

#ifdef NON_MATCHING
s32 CMenuManager_HandleModeSelect(CMenuManager* self, u8 arg) __asm__("FUN_003b84f0");
s32 CMenuManager_HandleModeSelect(CMenuManager* self, u8 arg) {
    if (FUN_003adee0(arg) != 0) {
        CMenuManager* mgr = (CMenuManager*)CMenuManager_GetInstance();
        mgr->m_unk58 = 1;
        ResetSaveBuffer();
        b_FoundRecentSavedGameWantToLoad = 1;
    } else {
        CMenuManager* mgr = (CMenuManager*)CMenuManager_GetInstance();
        CMenuManager_SwitchPage(mgr, D_004BCC60);
        CMenuManager_ActivatePage((CMenuManager*)CMenuManager_GetInstance());
    }
    return 0;
}
#else
s32 FUN_003b84f0(CMenuManager* self, u8 arg) {
    if (FUN_003adee0(arg) != 0) {
        CMenuManager* mgr = (CMenuManager*)CMenuManager_GetInstance();
        mgr->m_unk58 = 1;
        ResetSaveBuffer();
        b_FoundRecentSavedGameWantToLoad = 1;
    } else {
        CMenuManager* mgr = (CMenuManager*)CMenuManager_GetInstance();
        CMenuManager_SwitchPage(mgr, D_004BCC60);
        CMenuManager_ActivatePage((CMenuManager*)CMenuManager_GetInstance());
    }
    return 0;
}
#endif

s32 FUN_003b8568(CMenuManager* self) {
    CMenuManager_SwitchPage(self, D_004BCC78);
    CMenuManager_ActivatePage(self);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void FUN_003b85a0(CMenuManager* self) {
    if (self->m_pagesBegin[self->m_activePage] != NULL) {
        CMenuManager_SetPageLayout(self, self->m_pagesBegin[self->m_activePage]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b85a0);
#endif

void FUN_003b85d8(CMenuManager* self) {
    CMenuManager_SetPageLayout(self, self->m_masterPage);
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CMenuManager_SetPageLayout(CMenuManager* self, void* page) {
    CFrontendPage* typedPage = static_cast<CFrontendPage*>(page);
    s32 idx = typedPage->m_nLayout;
    u32 out;
    if (idx < 0 || (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin) <= (u32)idx) {
        out = (u32)(self->m_mpPagesEnd - self->m_mpPagesBegin);
    } else {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        out = idx;
        if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
            out = idx + 6;
        }
    }
    CMenuManager_SetSliderValue(self, (s8)out);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b85f8);
#endif

static inline CFrontendWidget* FindElementCast(const char* pageName, const char* elemName) {
    FXString s1;
    FXString s2;
    u8 tmp[16];
    FUN_00474258(&s1);
    InitFXString(&s2, elemName, tmp);
    char* end1 = s1.m_pEnd;
    if (&s2 != &s1) {
        char* dst = s1.m_pBegin;
        if (s2.m_pBegin != s2.m_pEnd) {
            char* src = s2.m_pBegin;
            if (dst == end1) {
            append_rest:
                if (src != s2.m_pEnd) {
                    u32 addLen = static_cast<u32>(s2.m_pEnd - src);
                    u32 curLen = static_cast<u32>(s1.m_pEnd - s1.m_pBegin);
                    if (addLen > 0xFFFFFFFEU || curLen > static_cast<u32>(-static_cast<s32>(addLen) - 2)) {
                        ThrowStringLengthError(&s1);
                    }
                    if (static_cast<u32>(s1.m_pCap - s1.m_pBegin - 1) < curLen + addLen) {
                        u32 maxLen = (addLen <= curLen) ? curLen : addLen;
                        u32 cap = curLen + maxLen + 1;
                        char* newBuf;
                        if (cap == 0) newBuf = NULL;
                        else if (cap < 0x101) newBuf = static_cast<char*>(StlPoolAlloc(cap));
                        else newBuf = static_cast<char*>(AllocMemory(cap));
                        char* p = newBuf;
                        if (s1.m_pEnd != s1.m_pBegin) {
                            p = static_cast<char*>(MemMoveBytes(newBuf, s1.m_pBegin, static_cast<s32>(s1.m_pEnd - s1.m_pBegin))) + (s1.m_pEnd - s1.m_pBegin);
                        }
                        if (s2.m_pEnd != src) {
                            p = static_cast<char*>(MemMoveBytes(p, src, static_cast<s32>(s2.m_pEnd - src))) + (s2.m_pEnd - src);
                        }
                        *p = '\0';
                        if (s1.m_pBegin != NULL) {
                            if (static_cast<u32>(s1.m_pCap - s1.m_pBegin) < 0x101) StlPoolFree(s1.m_pBegin);
                            else FreeMemory(s1.m_pBegin);
                        }
                        s1.m_pCap = newBuf + cap;
                        s1.m_pBegin = newBuf;
                        s1.m_pEnd = p;
                    } else {
                        char* p2 = src + 1;
                        if (s2.m_pEnd != p2) {
                            MemMoveBytes(s1.m_pEnd + 1, p2, static_cast<s32>(s2.m_pEnd - p2));
                        }
                        s1.m_pEnd[addLen] = '\0';
                        *s1.m_pEnd = *src;
                        s1.m_pEnd += addLen;
                    }
                    goto done_assign;
                }
            } else {
                while (true) {
                    *dst++ = *src++;
                    if (src == s2.m_pEnd) break;
                    if (dst == s1.m_pEnd) goto append_rest;
                }
            }
        }
        if (dst != s1.m_pEnd) {
            MemMoveBytes(dst, s1.m_pEnd, 1);
            s1.m_pEnd -= (end1 - dst);
        }
    }
done_assign:
    FreeString(reinterpret_cast<s32*>(&s2));
    CFrontendWidget* elem = static_cast<CFrontendWidget*>(
        MenuPage_FindElement(CMenuManager_FindPage(static_cast<CMenuManager*>(CMenuManager_GetInstance()), pageName), &s1)
    );
    typedef s32 (*DynCastFn)(void*, void*);
    CFrontendWidget* casted = (elem != NULL && reinterpret_cast<DynCastFn*>(elem->m_vtable)[3](elem, &gMenuElemTypeInfo) != 0) ? elem : NULL;
    FreeString(reinterpret_cast<s32*>(&s1));
    return casted;
}

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 CMenuManager_SetWidgetSelected(CMenuManager* self, const char* pageName, const char* elemName, u8 selected) {
    CFrontendXtraWidget* widget = static_cast<CFrontendXtraWidget*>(FindElementCast(pageName, elemName));
    widget->m_nSelected = selected;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8698);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u8 CMenuManager_GetWidgetSelected(CMenuManager* self, const char* pageName, const char* elemName) {
    CFrontendXtraWidget* widget = static_cast<CFrontendXtraWidget*>(FindElementCast(pageName, elemName));
    return widget->m_nSelected;
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b89c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void Font_BindTexture(void* tex) {
    CTxdStore_SetCurrentTxd(Font_GetTxdSlot());
    if (D_00489F70 == NULL) {
        D_00489F70 = static_cast<FontTexture**>(CSprite2d_ctor(AllocMemory(4)));
    }
    CSprite2d_SetTextureMask(D_00489F70, Font_GetName(tex), D_004BCCB0);
    u32 format = (*D_00489F70)->m_pRaster->m_nFormat;
    Font_SetAtlasWidth(tex, static_cast<s16>(1 << (format & 0x3F)));
    format = (*D_00489F70)->m_pRaster->m_nFormat;
    Font_SetAtlasHeight(tex, static_cast<s16>(1 << (format >> 6)));
    CSprite2d_SetRenderState(D_00489F70);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8ce8);
#endif

#ifdef NON_MATCHING
void Font_EndBatch(void) __asm__("FUN_003b8dc0");
void Font_EndBatch(void) {
}
#else
void FUN_003b8dc0(void) {
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void Font_DrawBackgroundRect(s32 unused, FontRect* rect) {
    FontRect r = *rect;
    s32 x = static_cast<s32>(r.left);
    s32 y = static_cast<s32>(r.top);
    s32 w = static_cast<s32>(-FloorF(r.left - r.right));
    s32 h = static_cast<s32>(-FloorF(r.top - r.bottom));
    Timer2_SetScissorRect(x, y, w, h);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8dc8);
#endif

#ifdef NON_MATCHING
void Font_ResetScissorRect(void) __asm__("FUN_003b8e78");
void Font_ResetScissorRect(void) {
    Timer2_SetScissorRect(0, 0, 0x280, 0x1C0);
}
#else
void FUN_003b8e78(void) {
    Timer2_SetScissorRect(0, 0, 0x280, 0x1C0);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void Font_DrawGlyph(f32 scale, void* tex, FontGlyph* glyph, FontRect* rect, CRGBA* color) {
    u8 col[16];
    FontRect rectBuf;
    f32 half = 0.5f;
    SetRGBA(col, color->r, color->g, color->b, color->a);
    CRect_Init(rect->left, rect->top, rect->right, rect->bottom, &rectBuf);
    if (Font_GetStyle() == 2) {
        rectBuf.right -= 1.0f;
    }
    f32 u0 = (static_cast<f32>(glyph->m_nU) + half) / static_cast<f32>(Font_GetAtlasWidth(tex));
    f32 v0 = static_cast<f32>(glyph->m_nV) / static_cast<f32>(Font_GetAtlasHeight(tex));
    f32 u1 = ((static_cast<f32>(glyph->m_nU) - half) + static_cast<f32>(glyph->m_nLeft + glyph->m_nWidth + glyph->m_nRight) / scale) / static_cast<f32>(Font_GetAtlasWidth(tex));
    f32 v1 = static_cast<f32>(glyph->m_nV) / static_cast<f32>(Font_GetAtlasHeight(tex));
    f32 u2 = (static_cast<f32>(glyph->m_nU) + half) / static_cast<f32>(Font_GetAtlasWidth(tex));
    f32 v2 = (static_cast<f32>(glyph->m_nV) + (static_cast<f32>(glyph->m_nHeight) - half)) / static_cast<f32>(Font_GetAtlasHeight(tex));
    f32 u3 = ((static_cast<f32>(glyph->m_nU) - half) + static_cast<f32>(glyph->m_nLeft + glyph->m_nWidth + glyph->m_nRight) / scale) / static_cast<f32>(Font_GetAtlasWidth(tex));
    f32 v3 = (static_cast<f32>(glyph->m_nV) + (static_cast<f32>(glyph->m_nHeight) - half)) / static_cast<f32>(Font_GetAtlasHeight(tex));
    CSprite2d_AddToBuffer(u0, v0, u1, v1, u2, v2, u3, v3, &rectBuf, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b8ea0);
#endif

#ifdef NON_MATCHING
void Font_EndDraw(void) __asm__("FUN_003b9368");
void Font_EndDraw(void) {
    CSprite2d_DrawBuffer();
}
#else
void FUN_003b9368(void) {
    CSprite2d_DrawBuffer();
}
__asm__(".balign 8\n");
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B9388);

#ifdef NON_MATCHING
void Font_DrawFilledRect(s32 unused, FontRect* rect, s32 pad, CRGBA* color) __asm__("FUN_003b9390");
void Font_DrawFilledRect(s32 unused, FontRect* rect, s32 pad, CRGBA* color) {
    FontRect rectBuf;
    CRGBA col;
    f32 fpad = static_cast<f32>(pad);
    CRect_Init(rect->left - fpad, rect->bottom - fpad, rect->right + fpad, rect->top + fpad, &rectBuf);
    SetRGBA(&col, color->r, color->g, color->b, color->a);
    CSprite2d_DrawRect(&rectBuf, &col, 1);
}
#else
void FUN_003b9390(s32 unused, f32* rect, s32 pad, u8* rgba) {
    u8 rectBuf[16];
    u8 colBuf[16];
    f32 fpad = (f32)pad;
    CRect_Init(rect[0] - fpad, rect[3] - fpad, rect[2] + fpad, rect[1] + fpad, rectBuf);
    SetRGBA(colBuf, rgba[0], rgba[1], rgba[2], rgba[3]);
    CSprite2d_DrawRect(rectBuf, colBuf, 1);
}
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void Font_DrawBorder(s32 unused, FontRect* rect, s32 pad, CRGBA* color) {
    FontRect rectBuf;
    CRGBA col;
    f32 fpad = static_cast<f32>(pad);
    f32 one = 1.0f;
    CRect_Init(rect->left - fpad, rect->top - fpad, rect->right + fpad, (rect->top - fpad) + 1.0f, &rectBuf);
    SetRGBA(&col, color->r, color->g, color->b, color->a);
    CSprite2d_DrawRect(&rectBuf, &col, 1);
    CRect_Init(rect->left - fpad, rect->bottom + fpad, rect->right + fpad, (rect->bottom + fpad) - one, &rectBuf);
    SetRGBA(&col, color->r, color->g, color->b, color->a);
    CSprite2d_DrawRect(&rectBuf, &col, 1);
    CRect_Init(rect->left - fpad, rect->top - fpad, (rect->left - fpad) + one, rect->bottom + fpad, &rectBuf);
    SetRGBA(&col, color->r, color->g, color->b, color->a);
    CSprite2d_DrawRect(&rectBuf, &col, 1);
    CRect_Init(rect->right + fpad, rect->top - fpad, (rect->right + fpad) - one, rect->bottom + fpad, &rectBuf);
    SetRGBA(&col, color->r, color->g, color->b, color->a);
    CSprite2d_DrawRect(&rectBuf, &col, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b9418);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void Font_RegisterTextureCallback(void) {
    Font_Reset();
    if (Font_GetState1F4() == 0) {
        return;
    }
    FontReloadCallback* cb = static_cast<FontReloadCallback*>(AllocMemory(0xC));
    cb->m_pNotify = Font_OnTextureReload;
    cb->m_nRefCount = 0;
    cb->m_pVTable = &D_0048FDB8;
    if (cb != NULL) {
        cb->m_nRefCount = 1;
    }
    s32** cur = D_0051C79C;
    if (cur == D_0051C7A4) {
        s32 one = 1;
        s32 sz = static_cast<s32>(cur - D_0051C798);
        s32 add = (sz != 0) ? sz : one;
        u32 bytes = static_cast<u32>(sz + add) * 4;
        s32** newBuf;
        if (sz + add == 0) {
            bytes = 0;
            newBuf = NULL;
        } else if (bytes < 0x101) {
            newBuf = static_cast<s32**>(StlPoolAlloc(bytes));
        } else {
            newBuf = static_cast<s32**>(AllocMemory(bytes));
        }
        s32** dst = newBuf;
        for (s32** src = D_0051C798; src != cur; ++src, ++dst) {
            if (dst != NULL) {
                s32* elem = *src;
                *dst = elem;
                if (elem != NULL) {
                    *elem += 1;
                }
            }
        }
        if (dst != NULL) {
            *dst = reinterpret_cast<s32*>(cb);
            if (cb != NULL) {
                cb->m_nRefCount += 1;
            }
        }
        dst++;
        s32** end = D_0051C79C;
        for (s32** p = D_0051C798; p != end; ++p) {
            s32* elem = *p;
            if (elem != NULL) {
                *elem -= 1;
                if (*elem == 0) {
                    FreeMemory(elem);
                }
            }
        }
        if (D_0051C798 != NULL) {
            u32 oldBytes = static_cast<u32>(D_0051C7A4 - D_0051C798) * 4;
            if (oldBytes < 0x101) {
                StlPoolFree(D_0051C798);
            } else {
                FreeMemory(D_0051C798);
            }
        }
        D_0051C7A4 = newBuf + (bytes / sizeof(s32*));
        D_0051C798 = newBuf;
        D_0051C79C = dst;
    } else {
        if (cur != NULL) {
            *cur = reinterpret_cast<s32*>(cb);
            if (cb != NULL) {
                cb->m_nRefCount += 1;
            }
        }
        D_0051C79C = cur + 1;
    }
    if (gFontDrawEnabled != 0) {
        cb->m_pVTable->m_pInvoke(cb, 0);
    }
    if (cb != NULL) {
        cb->m_nRefCount -= 1;
        if (cb->m_nRefCount == 0) {
            FreeMemory(cb);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/frontend", FUN_003b95b0);
#endif

#ifdef NON_MATCHING
void Font_OnTextureReload(s32 mode) __asm__("FUN_003b9890");
void Font_OnTextureReload(s32 mode) {
    s32 slot = CTxdStore_FindTxdSlot(D_004BCCB8);
    if (static_cast<u32>(mode - 1) < 2) {
        FUN_003a5988(slot, 0, 0);
    } else {
        void* tex = HeapAlloc(GetMainHeap(), Font_GetState1F0());
        D_0070F314 = reinterpret_cast<s32>(tex);
        ZlibInflate(tex, Font_GetState1F4(), 0x100000, 0);
        FUN_003a5f60(tex, slot);
    }
}
#else
void FUN_003b9890(s32 mode) {
    s32 slot = CTxdStore_FindTxdSlot(D_004BCCB8);
    if ((u32)(mode - 1) < 2) {
        FUN_003a5988(slot, 0, 0);
    } else {
        void* tex = HeapAlloc(GetMainHeap(), Font_GetState1F0());
        D_0070F314 = (s32)tex;
        ZlibInflate(tex, Font_GetState1F4(), 0x100000, 0);
        FUN_003a5f60(tex, slot);
    }
}
#endif

#ifdef NON_MATCHING
struct FrontendTableEntry {
    u8 m_pad00[0x80];
    s32 m_nState;
};

struct FrontendTable {
    FrontendTableEntry* m_pEntries;
};

void* Frontend_IdentityPtr(void* ptr) __asm__("FUN_003b9938");
void* Frontend_IdentityPtr(void* ptr) {
    return ptr;
}

void Frontend_ResetEntryStates(FrontendTable* table) __asm__("FUN_003b9940");
void Frontend_ResetEntryStates(FrontendTable* table) {
    for (s32 i = 0; i < 90; i++) {
        table->m_pEntries[i].m_nState = 0;
    }
}

void Frontend_HandleInitEvent(s32 enabled, s32 triggerId) __asm__("FUN_003b9968");
void Frontend_HandleInitEvent(s32 enabled, s32 triggerId) {
    if (triggerId == 0xFFFF && enabled != 0) {
        Frontend_IdentityPtr(&gParticleData);
    }
}
#else
void* FUN_003b9938(void* p) {
    return p;
}

void FUN_003b9940(u8** p) {
    s32 off = 0;
    for (s32 i = 0x59; i >= 0; i--) {
        *(s32*)(off + (s32)(*p) + 0x80) = 0;
        off += 0x84;
    }
}

void FUN_003b9968(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        FUN_003b9938(&gParticleData);
    }
}
#endif

#ifdef NON_MATCHING
void Frontend_NotifyReloadDefault(void) __asm__("FUN_003b9998");
void Frontend_NotifyReloadDefault(void) {
    FUN_003b9968(1, 0xFFFF);
}
#else
void FUN_003b9998(void) {
    FUN_003b9968(1, 0xFFFF);
}
#endif

INCLUDE_ASM("asm/nonmatchings/frontend", func_003B99B8);

} // extern "C"
