#include "common.h"
#include "lua_core.h"
#include <math.h>
#include "CRGBA.h"
#include "CRect.h"
#include "CCamera.h"
#include "CAutomobile.h"
#include "CObject.h"
#include "FrontendMenu.h"
#include "CPed.h"
#include "CAnimManager.h"
#include "CModelInfo.h"
#include "CPool.h"
#include "RwTexture.h"
#include "CPad.h"
#include "CHud.h"
#include "CTimeCycle.h"

struct CSprite2d {
    RwTexture* m_pTexture;
};

struct FileReadRequest;
struct FileRequestManager;

struct TaskTempString {
    s32 m_nLength;
    char* m_pData;
};

struct LuaErrorState {
    u8 m_pad00[8];            // 0x00..0x07
    void* m_pVtable;          // 0x08
    TaskTempString m_message; // 0x0C..0x13
    lua_State* m_pLuaState;   // 0x14..0x17
};

struct SifRpcClientData {
    void* m_pServerData;    // 0x00
    s32 m_nServerId;        // 0x04
    s32 m_nSemaId;          // 0x08
    u8 m_pad0C[0x18];       // 0x0C..0x23
    s32 m_nRpcState;        // 0x24
    u8 m_pad28[0x10];       // 0x28..0x37
};

struct SifRpcStreamRequest {
    u32 m_nChannel;         // 0x00
    u32 m_nDestination;     // 0x04
    u32 m_nLsn;             // 0x08
    u32 m_nSize;            // 0x0C
    u32 m_nReserved;        // 0x10
};

struct SifRpcStreamReply {
    u32 m_nResult;          // 0x00
    u32 m_nError;           // 0x04
};

static inline f32 fast_sqrtf(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#define sqrtf fast_sqrtf

struct CRope;

struct ScriptEffectEntry {
    u16 m_nId;                      // 0x00
    u16 m_nPad02;                   // 0x02
    u32 m_nPad04[3];                // 0x04..0x0F
    CVectorPad m_vecPos;            // 0x10..0x1F
    CVectorPad m_vecTarget;         // 0x20..0x2F
    f32 m_fSize;                    // 0x30
    u8 m_nRed;                      // 0x34
    u8 m_nGreen;                    // 0x35
    u8 m_nBlue;                     // 0x36
    u8 m_nPad37;                    // 0x37
    u8 m_nPad38[8];                 // 0x38..0x3F
};

struct ScriptEffectList {
    u16 m_nNextId;                  // 0x00
    u16 m_nPad02;                   // 0x02
    ScriptEffectEntry** m_pBegin;   // 0x04
    ScriptEffectEntry** m_pEnd;     // 0x08
    u32 m_nUnk0C;                   // 0x0C
    ScriptEffectEntry** m_pCapacity;// 0x10
};

extern "C" {
    extern s32 gTasks_00481960 __asm__("D_00481960");
    extern s32 gTasks_00481CD4 __asm__("D_00481CD4");
    extern s32 gTasks_004864C8 __asm__("D_004864C8");
    extern s32 ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 gTasks_00486520 __asm__("D_00486520");
    extern s32 gTasks_00486DDC __asm__("D_00486DDC");
    extern s32 gTasks_00486DE0 __asm__("D_00486DE0");
    extern s32 gTasks_00486DE4 __asm__("D_00486DE4");
    extern s32 gTasks_00486DF0 __asm__("D_00486DF0");
    extern s32 gTasks_00486DF8 __asm__("D_00486DF8");
    extern f32 gTasks_00486E04 __asm__("D_00486E04");
    extern s32 gTasks_00486E08 __asm__("D_00486E08");
    extern s32 gTasks_00486E14 __asm__("D_00486E14");
    extern s32 gTasks_00486E18 __asm__("D_00486E18");
    extern s32 gTasks_00486E1C __asm__("D_00486E1C");
    extern s32 gTasks_00486E20 __asm__("D_00486E20");
    extern f32 gTasks_00486E24 __asm__("D_00486E24");
    extern s32 gTasks_00486E28 __asm__("D_00486E28");
    extern f32 gTasks_00486E2C __asm__("D_00486E2C");
    extern s32 gTasks_00486E30 __asm__("D_00486E30");
    extern s32 gTasks_00486E34 __asm__("D_00486E34");
    extern f32 gTasks_00486E38 __asm__("D_00486E38");
    extern u8 gTasks_00486E40[] __asm__("D_00486E40");
    extern s32 gTasks_00486E4C __asm__("D_00486E4C");
    extern const char* gTasks_00486E54 __asm__("D_00486E54");
    extern s32 gTasks_00486E64 __asm__("D_00486E64");
    extern s32 gTasks_00486E80 __asm__("D_00486E80");
    extern u16* gTasks_00486E84 __asm__("D_00486E84");
    extern s32 gTasks_00486E88 __asm__("D_00486E88");
    extern s32 gTasks_00486E8C __asm__("D_00486E8C");
    extern s32 gTasks_00486E90 __asm__("D_00486E90");
    extern s32 gTasks_00486E94 __asm__("D_00486E94");
    extern s32 gTasks_00486E98 __asm__("D_00486E98");
    extern s32 gTasks_00486EA0 __asm__("D_00486EA0");
    extern char gTasks_004ACEF8[] __asm__("D_004ACEF8");
    extern const char gTasks_004ACF00[] __asm__("D_004ACF00");
    extern const char gTasks_004ACF08[] __asm__("D_004ACF08");
    extern const char gTasks_004ACF10[] __asm__("D_004ACF10");
    extern const char gTasks_004ACF18[] __asm__("D_004ACF18");
    extern const char gTasks_004ACF28[] __asm__("D_004ACF28");
    extern const char gTasks_004ACF70[] __asm__("D_004ACF70");
    extern f32 gTasks_00486EC8 __asm__("D_00486EC8");
    extern f32 gTasks_00486ECC __asm__("D_00486ECC");
    extern u32 gTasks_00486ED0[] __asm__("D_00486ED0");
    extern s32 gTasks_00486F50 __asm__("D_00486F50");
    extern f32 CDraw_ms_fFOV __asm__("D_00487484");
    extern s32 CDraw_ms_fAspectRatio __asm__("D_00487488");
    extern s32 gTasks_0048748C __asm__("D_0048748C");
    extern s32 gTasks_0048748D __asm__("D_0048748D");
    extern s32 gTasks_0048748E __asm__("D_0048748E");
    extern s32 gTasks_0048748F __asm__("D_0048748F");
    extern s32 gThePaths __asm__("D_00487490");
    extern s32 gpWaterRaster __asm__("D_004874C8");
    extern s32 gTasks_00487A48 __asm__("D_00487A48");
    extern s32* ms_pPedPool __asm__("D_00487A94");
    extern s32* ms_pVehiclePool __asm__("D_00487A98");
    extern s32* ms_pObjectPool __asm__("D_00487AA4");
    extern s32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
    extern s32 gTasks_00488370 __asm__("D_00488370");
    extern s32 gpShadowPedTex __asm__("D_0048916C");
    extern s32 gpShadowExplosionTex __asm__("D_0048917C");
    extern s32 gpFightRingTex __asm__("D_004891A4");
    extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
    extern s32 b_FoundRecentSavedGameWantToLoad __asm__("D_00489F24");
    extern s32 CGame_nastyGame __asm__("D_00489F80");
    extern s32 gTasks_00489F84 __asm__("D_00489F84");
    extern s32 gTasks_00489F88 __asm__("D_00489F88");
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern s32 gTextObject __asm__("D_0048A2A0");
    extern s32 gTasks_0048A62C __asm__("D_0048A62C");
    extern s32 CPed_bUseNewPathFinding __asm__("D_0048A638");
    extern s32 CMenuManager_m_bWantToLoad __asm__("D_0048A650");
    extern s32 CMenuManager_m_bWantToRestart __asm__("D_0048A654");
    extern s32 gTasks_0048A668 __asm__("D_0048A668");
    extern s32 gTasks_0048A66C __asm__("D_0048A66C");
    extern s32 gTasks_0048A670 __asm__("D_0048A670");
    extern s32 gTasks_0048A9C0 __asm__("D_0048A9C0");
    extern s32 gAnimManager __asm__("D_0048F048");
    extern s32 gpEmpireHudList __asm__("D_0048F370");
    extern s32 TheHud __asm__("D_0048F374");
    extern s32 gpMenuPrefs __asm__("D_0048F3D0");
    extern s32 pWorldLevel __asm__("D_0048F4F8");
    extern s32 gTasks_0048F4FC __asm__("D_0048F4FC");
    extern s32 gGameState __asm__("D_0048F820");
    extern LuaErrorState* gTasks_0048FB70 __asm__("D_0048FB70");
    extern s32 gpFrontendSource __asm__("D_0048FCB0");
    extern s32 gTasks_00490158 __asm__("D_00490158");
    extern s32 gTasks_00490160 __asm__("D_00490160");
    extern s32 gTasks_00490180 __asm__("D_00490180");
    extern u64 gTasks_004ABFD0[] __asm__("D_004ABFD0");
    extern char gTasks_004AC130[] __asm__("D_004AC130");
    extern char gTasks_004AC148[] __asm__("D_004AC148");
    extern char gTasks_004AC150[] __asm__("D_004AC150");
    extern const char gTasks_004AC638[] __asm__("D_004AC638");
    extern const char gTasks_004AC640[] __asm__("D_004AC640");
    extern const char gTasks_004ACFE0[] __asm__("D_004ACFE0");
    extern const char gTasks_004ACFE8[] __asm__("D_004ACFE8");
    extern const char gTasks_004ACFF0[] __asm__("D_004ACFF0");
    extern const char gTasks_004AD008[] __asm__("D_004AD008");
    extern const char gTasks_004AC648[] __asm__("D_004AC648");
    extern const char gTasks_004AC660[] __asm__("D_004AC660");
    extern const char gTasks_004AC668[] __asm__("D_004AC668");
    extern const char gTasks_004AC680[] __asm__("D_004AC680");
    extern const char gTasks_004AC690[] __asm__("D_004AC690");
    extern const char gTasks_004AC698[] __asm__("D_004AC698");
    extern const char gTasks_004AC6A0[] __asm__("D_004AC6A0");
    extern const char gTasks_004AC6A8[] __asm__("D_004AC6A8");
    extern const char gTasks_004AC788[] __asm__("D_004AC788");
    extern char gTasks_004AC770[] __asm__("D_004AC770");
    extern u8 gTasks_004AC7F8[] __asm__("D_004AC7F8");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 MusicManager[] __asm__("D_004E41E0");
    extern u8 GsBuffer[] __asm__("D_00520F90");
    extern u8 CUserDisplay_OnscnTimer[] __asm__("D_0050AA18");
    extern const char gTasks_004AD090[] __asm__("D_004AD090");
    extern const char gTasks_004AD0A0[] __asm__("D_004AD0A0");
    extern const char gTasks_004AD0D0[] __asm__("D_004AD0D0");
    extern u32 gTasks_004AD0E0[] __asm__("D_004AD0E0");
    extern u32 gTasks_004AD0E8[] __asm__("D_004AD0E8");
    extern u32 gTasks_004AD0F8[] __asm__("D_004AD0F8");
    extern u32 gTasks_004AD108[] __asm__("D_004AD108");
    extern const char gTasks_004AD118[] __asm__("D_004AD118");
    extern u32 gTasks_004AD120[] __asm__("D_004AD120");
    extern u32 gTasks_004AD138[] __asm__("D_004AD138");
    extern u32 gTasks_004AD148[] __asm__("D_004AD148");
    extern u32 gTasks_004AD160[] __asm__("D_004AD160");
    extern u32 gTasks_004AD180[] __asm__("D_004AD180");
    extern const char gTasks_004AD188[] __asm__("D_004AD188");
    extern const char gTasks_004AD1C0[] __asm__("D_004AD1C0");
    extern const char gTasks_004AD1E0[] __asm__("D_004AD1E0");
    extern u32 gTasks_004AD220[] __asm__("D_004AD220");
    extern u32 gTasks_004AD1F8[] __asm__("D_004AD1F8");
    extern u32 gTasks_004AD210[] __asm__("D_004AD210");
    extern const char gTasks_004AD240[] __asm__("D_004AD240");
    extern const char gTasks_004AD250[] __asm__("D_004AD250");
    extern const char gTasks_004AD260[] __asm__("D_004AD260");
    extern const char gTasks_004AD270[] __asm__("D_004AD270");
    extern const char gTasks_004AD280[] __asm__("D_004AD280");
    extern const char gTasks_004AD298[] __asm__("D_004AD298");
    extern u32 gTasks_004AD300[] __asm__("D_004AD300");
    extern const char gTasks_004AD368[] __asm__("D_004AD368");
    extern const char gTasks_004AD370[] __asm__("D_004AD370");
    extern const char gTasks_004AD378[] __asm__("D_004AD378");
    extern const char gTasks_004AD380[] __asm__("D_004AD380");
    extern char gEmptyString[] __asm__("D_004CD030");
    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern s32 gTasks_004CD2DC __asm__("D_004CD2DC");
    extern s32 gTasks_004CD2E0 __asm__("D_004CD2E0");
    extern s32 gTasks_004CD328 __asm__("D_004CD328");
    extern s16 gTasks_004CD32C __asm__("D_004CD32C");
    extern s32 gTasks_004CD330 __asm__("D_004CD330");
    extern s32 CPad_bDisplayNoControllerMessage __asm__("D_004CD338");
    extern s32 CPad_bObsoleteControllerMessage __asm__("D_004CD33C");
    extern s32 gTasks_004CD340 __asm__("D_004CD340");
    extern s32 gTasks_004FE9A0 __asm__("D_004FE9A0");
    extern s32 gTasks_004FF1B0 __asm__("D_004FF1B0");
    extern s32 gTasks_004FF7D0 __asm__("D_004FF7D0");
    extern char gTasks_004FF7D8[] __asm__("D_004FF7D8");
    extern s32 gTasks_004FF858 __asm__("D_004FF858");
    extern CSprite2d gTasks_004FF868 __asm__("D_004FF868");
    extern s32 gTasks_004FF880 __asm__("D_004FF880");
    extern u8 gTasks_004FF890[] __asm__("D_004FF890");
    extern s32 gTasks_004FF8A0 __asm__("D_004FF8A0");
    extern char gTasks_004FF8A8[] __asm__("D_004FF8A8");
    extern u32 gTasks_005038A8[] __asm__("D_005038A8");
    extern u32 gTasks_005038B4[] __asm__("D_005038B4");
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern u32 gTasks_005058A8[] __asm__("D_005058A8");
    extern SifRpcClientData gCdStreamRpcClient __asm__("D_00505B48");
    extern SifRpcStreamRequest gCdStreamRequest __asm__("D_00505B80");
    extern SifRpcStreamReply gCdStreamReply __asm__("D_00505BC0");
    extern s32 gTasks_00505BC4 __asm__("D_00505BC4");
    extern u32 gTasks_00505C00[] __asm__("D_00505C00");
    extern s32 ScriptParams __asm__("D_0050DEF8");
    extern s32 gTasks_0050DEFC __asm__("D_0050DEFC");
    extern s32 gTasks_0050DF00 __asm__("D_0050DF00");
    extern s32 gTasks_0050DF04 __asm__("D_0050DF04");
    extern s32 gTasks_0050DF08 __asm__("D_0050DF08");
    extern s32 gTasks_0050DF10 __asm__("D_0050DF10");
    extern s32 gTasks_0050DF14 __asm__("D_0050DF14");
    extern s32 gTasks_0050DF1C __asm__("D_0050DF1C");
    extern u8 gVolatileHeap[] __asm__("D_0051C660");
    extern s32 gTasks_0051C790 __asm__("D_0051C790");
    extern s32 Scene_camera __asm__("D_0051E490");
    extern s32 gTasks_0051E4B0 __asm__("D_0051E4B0");
    extern s32 gNetworkSession __asm__("D_006EDF34");
    extern u64* gTasks_006EDFF4 __asm__("D_006EDFF4");
    extern s32 gTasks_006EE230 __asm__("D_006EE230");
    extern s32 TheCamera_Cams __asm__("D_006F4540");
    extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
    extern RwIm3DVertexStub TempBufferRenderVertices[] __asm__("D_00709650");

#define gTasks_00486EA4 (*(u32*)((u8*)&gTasks_00486E98 + 0xc))
#define gTasks_004AC010 ((u32*)((u8*)gTasks_004ABFD0 + 0x40))
#define gTasks_004CD334 (*(u32*)((u8*)&gTasks_004CD330 + 0x4))
#define gTasks_004FE9A4 (*(u32*)((u8*)&gTasks_004FE9A0 + 0x4))
#define gTasks_004FE9A8 (*(u32*)((u8*)&gTasks_004FE9A0 + 0x8))
#define gTasks_004FF1B4 (*(u32*)((u8*)&gTasks_004FF1B0 + 0x4))
#define gTasks_004FF1B8 (*(u32*)((u8*)&gTasks_004FF1B0 + 0x8))
#define gTasks_004FF884 (*(u32*)((u8*)&gTasks_004FF880 + 0x4))
#define gTasks_004FF88C (*(u32*)((u8*)&gTasks_004FF880 + 0xc))
#define gTasks_005038B0 (*(u32*)((u8*)&gTasks_005038A8 + 0x8))
#define gTasks_005058AC (*(u32*)((u8*)&gTasks_005058A8 + 0x4))
#define gTasks_005058B0 (*(u32*)((u8*)&gTasks_005058A8 + 0x8))
#define gTasks_005058B4 (*(u32*)((u8*)&gTasks_005058A8 + 0xc))
#define gTasks_005058BC (*(u32*)((u8*)&gTasks_005058A8 + 0x14))
#define gTasks_00505B6C (*(u32*)((u8*)&gTasks_005058A8 + 0x2c4))
#define gTasks_00505B84 (*(u32*)((u8*)&gCdStreamRequest + 0x4))
#define gTasks_00505B88 (*(u32*)((u8*)&gCdStreamRequest + 0x8))
#define gTasks_00505B8C (*(u32*)((u8*)&gCdStreamRequest + 0xc))
#define gTasks_00505B90 (*(u32*)((u8*)&gCdStreamRequest + 0x10))
#define gTasks_00505C04 (*(u32*)((u8*)&gTasks_00505C00 + 0x4))
#define gTasks_00505C10 (*(u32*)((u8*)&gTasks_00505C00 + 0x10))
#define gTasks_00505C20 (*(u32*)((u8*)&gTasks_00505C00 + 0x20))
#define gTasks_00505C24 (*(u32*)((u8*)&gTasks_00505C00 + 0x24))
#define gTasks_00505C28 (*(u32*)((u8*)&gTasks_00505C00 + 0x28))
#define gTasks_00505C30 (*(u32*)((u8*)&gTasks_00505C00 + 0x30))
#define gTasks_005079C4 (*(u32*)((u8*)&gTasks_00505C00 + 0x1dc4))
#define gTasks_0050DF0C (*(u32*)((u8*)&gTasks_0050DF08 + 0x4))
#define gTasks_0050DF18 (*(u32*)((u8*)&gTasks_0050DF14 + 0x4))
#define gTasks_0050DF20 (*(u32*)((u8*)&gTasks_0050DF1C + 0x4))
#define gTasks_0050DF24 (*(u32*)((u8*)&gTasks_0050DF1C + 0x8))
#define gTasks_0050DF28 (*(u32*)((u8*)&gTasks_0050DF1C + 0xc))
#define gTasks_006EDFEC (*(u32*)((u8*)&gNetworkSession + 0xb8))
#define gTasks_006EDFF8 (*(u32*)((u8*)&gTasks_006EDFF4 + 0x4))
#define gTasks_006EE000 (*(u32*)((u8*)&gTasks_006EDFF4 + 0xc))
#define TheCamera_ActiveCam (*(u32*)((u8*)&gTasks_006EE230 + 0x62f0))
#define gTasks_006F4C9C (*(u32*)((u8*)&TheCamera_Cams + 0x75c))
#define gTasks_006F4FC4 (*(f32*)((u8*)&TheCamera_m_WideScreenOn + 0x2b0))

    void TasksFn_00104af8(...) __asm__("FUN_00104af8");
    u64 TasksFn_00108640(...) __asm__("FUN_00108640");
    void TasksFn_00108dc8(...) __asm__("FUN_00108dc8");
    void TasksFn_00108f30(...) __asm__("FUN_00108f30");
    void TasksFn_001091d0(...) __asm__("FUN_001091d0");
    u64 lua_gettop(...) __asm__("FUN_00109770");
    void lua_settop(...) __asm__("FUN_00109788");
    void lua_pushvalue(...) __asm__("FUN_00109928");
    u64 lua_type(...) __asm__("FUN_00109970");
    u64 lua_isnumber(...) __asm__("FUN_00109a20");
    f32 lua_tonumber(...) __asm__("FUN_00109b90");
    u64 lua_toboolean(...) __asm__("FUN_00109be8");
    const char* lua_tostring(...) __asm__("FUN_00109c38");
    void lua_pushnil(...) __asm__("FUN_00109e68");
    void lua_pushnumber(f32 a, ...) __asm__("FUN_00109e80");
    void lua_pushstring(...) __asm__("FUN_00109f28");
    void lua_pushboolean(...) __asm__("FUN_0010a148");
    void lua_gettable(...) __asm__("FUN_0010a190");
    void lua_rawget(...) __asm__("FUN_0010a1e0");
    void lua_rawgeti(...) __asm__("FUN_0010a228");
    void lua_newtable(...) __asm__("FUN_0010a288");
    void lua_rawseti(...) __asm__("FUN_0010a4b0");
    u64 TasksFn_00128780(...) __asm__("FUN_00128780");
    void TasksFn_0012c898(...) __asm__("FUN_0012c898");
    u64 CObject_Construct(...) __asm__("FUN_00130f40");
    u64 TasksFn_00131380(...) __asm__("FUN_00131380");
    void TasksFn_00132318(...) __asm__("FUN_00132318");
    CAnimBlendAssociation* RpAnimBlendClumpGetFirstAssociation(void* clump) __asm__("FUN_001566e0");
    void TasksFn_00167650(...) __asm__("FUN_00167650");
    u64 TasksFn_001676c8(...) __asm__("FUN_001676c8");
    void CPed_Say(...) __asm__("FUN_00174a90");
    u64 RwRenderStateSet(...) __asm__("FUN_00175198");
    void TransformPoints4f(...) __asm__("FUN_00175338");
    void RpAnimBlendClumpInit(void* clump) __asm__("FUN_00178648");
    void* AtomicRemoveAnimFromSkinCB(void* atomic, void* data) __asm__("FUN_003c2d30");
    void TasksFn_00178750(...) __asm__("FUN_00178750");
    void TasksFn_00178770(...) __asm__("FUN_00178770");
    void TasksFn_00179230(...) __asm__("FUN_00179230");
    void TasksFn_00179268(...) __asm__("FUN_00179268");
    void Rect_Set(f32 a, f32 b, f32 c, f32 d, void* e) __asm__("FUN_0017a818");
    void TasksFn_0017aca8(...) __asm__("FUN_0017aca8");
    u64 TasksFn_0017b900(...) __asm__("FUN_0017b900");
    u64 TasksFn_0017c1a0(...) __asm__("FUN_0017c1a0");
    u64 TasksFn_0017c1d0(...) __asm__("FUN_0017c1d0");
    u64 TasksFn_0017c200(...) __asm__("FUN_0017c200");
    u64 TasksFn_0017c258(...) __asm__("FUN_0017c258");
    void TasksFn_00181ed8(...) __asm__("FUN_00181ed8");
    void TasksFn_00187960(...) __asm__("FUN_00187960");
    u64 TasksFn_0018bbe0(...) __asm__("FUN_0018bbe0");
    u64 TasksFn_0018ce80(...) __asm__("FUN_0018ce80");
    u64 TasksFn_0018ddc0(...) __asm__("FUN_0018ddc0");
    void TasksFn_0018e380(...) __asm__("FUN_0018e380");
    void CAnimBlendAssociation_SetCurrentTime(f32 a, u64 b = 0) __asm__("FUN_0018eb70");
    void TasksFn_0018ec48(...) __asm__("FUN_0018ec48");
    void TasksFn_0018ec98(...) __asm__("FUN_0018ec98");
    void CAnimBlendAssociation_SetFinishCallback(...) __asm__("FUN_0018ece8");
    void TasksFn_0018ed00(...) __asm__("FUN_0018ed00");
    u64 TasksFn_0018ee48(...) __asm__("FUN_0018ee48");
    u64 TasksFn_0018f1c8(...) __asm__("FUN_0018f1c8");
    void TasksFn_0018f400(u64 self, f32 value) __asm__("FUN_0018f400");
    u64 TasksFn_0018f4a0(...) __asm__("FUN_0018f4a0");
    void TasksFn_0018f4a8(u64 self, f32 value) __asm__("FUN_0018f4a8");
    void CWorld_Add(...) __asm__("FUN_0018f8f8");
    void CWorld_Remove(...) __asm__("FUN_0018fa50");
    u64 CWorld_ProcessLineOfSight(...) __asm__("FUN_001908c0");
    f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
    f32 CWorld_FindGroundZFor3DCoord(f32 a, f32 b, f32 c, void* d) __asm__("FUN_001967f8");
    void TasksFn_00199d68(...) __asm__("FUN_00199d68");
    f32 luaL_checknumber(u64 a, u64 b) __asm__("FUN_0019a318");
    s64 TasksFn_0019b0a0(...) __asm__("FUN_0019b0a0");
    void Init2DRenderState(...) __asm__("FUN_0019b118");
    s32 IsClumpSkinned(void* clump) __asm__("FUN_0019b320");
    u64 GetAnimHierarchyFromSkinClump(...) __asm__("FUN_0019b478");
    void TasksFn_001a6310(...) __asm__("FUN_001a6310");
    void TasksFn_001a7d60(...) __asm__("FUN_001a7d60");
    s32 luaO_int2fb(u32 x) __asm__("FUN_001a9a20");
    s32 luaO_log2(u32 x) __asm__("FUN_001a9a58");
    u64 TasksFn_001a9ef0(...) __asm__("FUN_001a9ef0");
    void TasksFn_001ab9e0(f32 a, f32 b, u64 c, u64 d = 0) __asm__("FUN_001ab9e0");
    void TasksFn_001cf610(...) __asm__("FUN_001cf610");
    void TasksFn_001cf848(...) __asm__("FUN_001cf848");
    u64 TasksFn_001cf9d0(...) __asm__("FUN_001cf9d0");
    u64 TasksFn_001cfa90(...) __asm__("FUN_001cfa90");
    void TasksFn_001d0198(...) __asm__("FUN_001d0198");
    u64 CPed_TransformToNode(...) __asm__("FUN_001d8e20");
    u64 TasksFn_001ddb38(...) __asm__("FUN_001ddb38");
    void TasksFn_001e10e8(...) __asm__("FUN_001e10e8");
    void TasksFn_001ead88(...) __asm__("FUN_001ead88");
    void SetMoveState(...) __asm__("FUN_001ef918");
    u64 TasksFn_001effb0(...) __asm__("FUN_001effb0");
    void CPed_SetLookFlag(...) __asm__("FUN_001f0d68");
    void CPed_ClearLookFlag(...) __asm__("FUN_001f0e48");
    void CPed_ClearAimFlag(...) __asm__("FUN_001f13d0");
    u64 IsPedInControl(...) __asm__("FUN_001fd9e0");
    u64 TasksFn_001ffa80(...) __asm__("FUN_001ffa80");
    void CPed_ResetPedState(...) __asm__("FUN_00201ef0");
    void CPed_SetLookTimer(...) __asm__("FUN_00203a70");
    void TasksFn_00203a98(...) __asm__("FUN_00203a98");
    void TasksFn_00203ba0(...) __asm__("FUN_00203ba0");
    void TasksFn_002047d0(...) __asm__("FUN_002047d0");
    void CPed_ResetPathNodes(...) __asm__("FUN_002097b8");
    u64 IsPedPlayer(...) __asm__("FUN_0020c310");
    u64 CPed_IsGangMember(...) __asm__("FUN_0020c320");
    void TasksFn_0020eb78(...) __asm__("FUN_0020eb78");
    void CPed_SetWaitState(...) __asm__("FUN_0020ed50");
    void TasksFn_00211f70(...) __asm__("FUN_00211f70");
    void TasksFn_00214a90(...) __asm__("FUN_00214a90");
    u64 CPed_BlendAnimation(f32 a, ...) __asm__("FUN_00215868");
    u64 CPed_AddAnimation(...) __asm__("FUN_00215928");
    u64 CPed_GetAnimAssociation(...) __asm__("FUN_002159a8");
    u64 TasksFn_0023ac08(...) __asm__("FUN_0023ac08");
    void TasksFn_0023ba70(...) __asm__("FUN_0023ba70");
    void TasksFn_0023ce30(...) __asm__("FUN_0023ce30");
    u64 TasksFn_0023d050(...) __asm__("FUN_0023d050");
    u64 TasksFn_0023d158(...) __asm__("FUN_0023d158");
    void TasksFn_0023d1f0(...) __asm__("FUN_0023d1f0");
    void TasksFn_0023d3a0(...) __asm__("FUN_0023d3a0");
    u64 TasksFn_0023d570(...) __asm__("FUN_0023d570");
    void TasksFn_0023e3c0(...) __asm__("FUN_0023e3c0");
    u64 TasksFn_0023e748(...) __asm__("FUN_0023e748");
    void TasksFn_002411d0(...) __asm__("FUN_002411d0");
    u64 TasksFn_002419f8(...) __asm__("FUN_002419f8");
    u64 TasksFn_00242da8(...) __asm__("FUN_00242da8");
    void TasksFn_002438a0(...) __asm__("FUN_002438a0");
    u64 FindPlayerVehicle(...) __asm__("FUN_0024a2d0");
    u64 FindPlayerPed(...) __asm__("FUN_0024a430");
    u64 RpHAnimHierarchyGetMatrixArray(...) __asm__("FUN_0024e878");
    u64 RpHAnimIDGetIndex(...) __asm__("FUN_0024e880");
    u64 CRunningScript_CollectParameters(...) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(...) __asm__("FUN_00254f70");
    void TasksFn_00256588(f32 a, f32 b, f32 c, f32 d, s32 e, s32 f, u64 g) __asm__("FUN_00256588");
    void TasksFn_0025cd98(...) __asm__("FUN_0025cd98");
    void TasksFn_00263798(...) __asm__("FUN_00263798");
    u64 TasksFn_00263948(...) __asm__("FUN_00263948");
    u64 TasksFn_00265208(...) __asm__("FUN_00265208");
    u64 TasksFn_002653f0(...) __asm__("FUN_002653f0");
    void TasksFn_00267308(...) __asm__("FUN_00267308");
    u64 TasksFn_0026af18(...) __asm__("FUN_0026af18");
    u64 TasksFn_0026b180(...) __asm__("FUN_0026b180");
    u64 TasksFn_0026b428(...) __asm__("FUN_0026b428");
    void TasksFn_00272e78(...) __asm__("FUN_00272e78");
    u64 TasksFn_00277688(...) __asm__("FUN_00277688");
    u64 TasksFn_00277d00(...) __asm__("FUN_00277d00");
    void TasksFn_0027c418(...) __asm__("FUN_0027c418");
    u64 TasksFn_0027d488(...) __asm__("FUN_0027d488");
    void CCoronas_RegisterCorona(f32 a, f32 b, s32 c, f32 d, s32 e, u32 f, u32 g, u32 h, u32 i, void* j, s32 k, s32 l) __asm__("FUN_0027dd10");
    void TasksFn_002804c8(...) __asm__("FUN_002804c8");
    void TasksFn_002836b0(...) __asm__("FUN_002836b0");
    void CPad_UpdatePads(...) __asm__("FUN_00284390");
    void TasksFn_00285230(...) __asm__("FUN_00285230");
    void TasksFn_00285258(...) __asm__("FUN_00285258");
    u64 GetPad(...) __asm__("FUN_002852a8");
    void TasksFn_00287198(...) __asm__("FUN_00287198");
    void TasksFn_002a9708(...) __asm__("FUN_002a9708");
    void TasksFn_002aac20(...) __asm__("FUN_002aac20");
    void TasksFn_002aacb8(...) __asm__("FUN_002aacb8");
    void TasksFn_002af100(...) __asm__("FUN_002af100");
    u64 TasksFn_002af108(...) __asm__("FUN_002af108");
    u64 MenuPrefs_GetWidescreen(...) __asm__("FUN_002af658");
    void TasksFn_002af660(...) __asm__("FUN_002af660");
    u64 TasksFn_002b2908(...) __asm__("FUN_002b2908");
    void TasksFn_002bafd0(...) __asm__("FUN_002bafd0");
    u64 GetMainHeap(...) __asm__("FUN_002bb658");
    void TasksFn_002bbca0(...) __asm__("FUN_002bbca0");
    u64 CSimpleAllocator_GetFreeSpace(...) __asm__("FUN_002bc1a8");
    u64 TasksFn_002bc1c8(...) __asm__("FUN_002bc1c8");
    void TasksFn_002bc220(...) __asm__("FUN_002bc220");
    u64 TasksFn_002bc730(...) __asm__("FUN_002bc730");
    void HeapFree(...) __asm__("FUN_002bc9f8");
    void TasksFn_002bcc50(...) __asm__("FUN_002bcc50");
    void CSimpleAllocator_SetNodeLock(...) __asm__("FUN_002bcf88");
    void TasksFn_002bcfc0(...) __asm__("FUN_002bcfc0");
    void TasksFn_002bd0c8(...) __asm__("FUN_002bd0c8");
    u64 AllocMemory(...) __asm__("FUN_002bd148");
    void FreeMemory(...) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(...) __asm__("FUN_002bd1d8");
    u64 CRect_Ctor(...) __asm__("FUN_002bf1a8");
    void CRect_Init(f32 a = 0, f32 b = 0, f32 c = 0, f32 d = 0, void* e = 0) __asm__("FUN_002bf1d8");
    u64 TasksFn_002bf408(...) __asm__("FUN_002bf408");
    void RpClumpDestroy(void* clump) __asm__("FUN_002c0178");
    u64 RpClumpForAllAtomics(...) __asm__("FUN_002c01f8");
    u64 TasksFn_002c0f98(...) __asm__("FUN_002c0f98");
    u64 CWeapon_IsTypeMelee(...) __asm__("FUN_002cea70");
    u64 TasksFn_002cea98(...) __asm__("FUN_002cea98");
    u64 TasksFn_002ceb08(...) __asm__("FUN_002ceb08");
    void TasksFn_002d7850(...) __asm__("FUN_002d7850");
    u64 TasksFn_002d7870(...) __asm__("FUN_002d7870");
    u64 TasksFn_002d78e0(...) __asm__("FUN_002d78e0");
    u64 TasksFn_002d79f0(...) __asm__("FUN_002d79f0");
    u64 TasksFn_002d7aa0(...) __asm__("FUN_002d7aa0");
    void TasksFn_002e5688(...) __asm__("FUN_002e5688");
    void TasksFn_002e5900(...) __asm__("FUN_002e5900");
    void CStreaming_RegisterPointer(...) __asm__("FUN_002e5e88");
    void CStreaming_UnregisterPointer(...) __asm__("FUN_002e5f50");
    void luaX_checklimit(...) __asm__("FUN_002f1e98");
    void luaX_syntaxerror(...) __asm__("FUN_002f1f90");
    u64 TasksFn_002f2020(...) __asm__("FUN_002f2020");
    void luaX_setinput(...) __asm__("FUN_002f2160");
#ifdef NON_MATCHING
    s32 TasksFn_002f3058(LexState* state, SemInfo* seminfo) __asm__("FUN_002f3058");
#else
    u32 TasksFn_002f3058(...) __asm__("FUN_002f3058");
#endif
    void CTimer_Initialise(...) __asm__("FUN_002f4858");
    u64 CTimer_Update(...) __asm__("FUN_002f4960");
    void CTimer_Stop(...) __asm__("FUN_002f4d30");
    f32 TasksFn_002f4de8(void) __asm__("FUN_002f4de8");
    void TasksFn_002f9ce8(...) __asm__("FUN_002f9ce8");
    void TasksFn_002fa118(...) __asm__("FUN_002fa118");
    u64 TasksFn_002fa128(...) __asm__("FUN_002fa128");
    void TasksFn_002fa3b0(...) __asm__("FUN_002fa3b0");
    void TasksFn_002fa3d0(...) __asm__("FUN_002fa3d0");
    void cDMAudio_ChangeMusicMode(...) __asm__("FUN_002fa908");
    u64 RwIm3DTransform(...) __asm__("FUN_002fbfa8");
    u64 RwIm3DEnd(...) __asm__("FUN_002fc1f0");
    u64 RwIm3DRenderIndexedPrimitive(...) __asm__("FUN_002fc2e8");
    u64 TasksFn_002fcc80(...) __asm__("FUN_002fcc80");
    void NotifyTargetPedJacked(...) __asm__("FUN_00307550");
    void CPed_SetDuck(...) __asm__("FUN_0030a150");
    void TasksFn_0030a520(...) __asm__("FUN_0030a520");
    s32 FloatToInt(f32 a) __asm__("FUN_0030c984");
    void TasksFn_00317930(...) __asm__("FUN_00317930");
    void TasksFn_00318f38(...) __asm__("FUN_00318f38");
    void TasksFn_0031c628(...) __asm__("FUN_0031c628");
    void TasksFn_0031ca80(...) __asm__("FUN_0031ca80");
    u64 SetRGBA(...) __asm__("FUN_003287d8");
    void TasksFn_00328978(...) __asm__("FUN_00328978");
    void TasksFn_0032cd20(...) __asm__("FUN_0032cd20");
    u64 TasksFn_003321f0(...) __asm__("FUN_003321f0");
    u64 TasksFn_003325f0(...) __asm__("FUN_003325f0");
    void TasksFn_00346a00(...) __asm__("FUN_00346a00");
    u64 TasksFn_00346a80(...) __asm__("FUN_00346a80");
    u64 TasksFn_00346b80(...) __asm__("FUN_00346b80");
    void CPhysical_AddToMovingList(...) __asm__("FUN_00347c28");
    void SetFrictionMoveSpeed(...) __asm__("FUN_003562c0");
    u64 TasksFn_003563d0(...) __asm__("FUN_003563d0");
    void TasksFn_0035cd78(...) __asm__("FUN_0035cd78");
    void TasksFn_0035cd98(...) __asm__("FUN_0035cd98");
    void TasksFn_0035d0d0(...) __asm__("FUN_0035d0d0");
    void TasksFn_0035d308(...) __asm__("FUN_0035d308");
    void TasksFn_0035d560(...) __asm__("FUN_0035d560");
    void TasksFn_0036b7e0(...) __asm__("FUN_0036b7e0");
    void CEntity_RegisterReference(...) __asm__("FUN_0036d480");
    void CleanUpOldReference(...) __asm__("FUN_0036d4f8");
    void TasksFn_0036ebf8(...) __asm__("FUN_0036ebf8");
    void TasksFn_0036ef38(...) __asm__("FUN_0036ef38");
    u64 TasksFn_003703a8(...) __asm__("FUN_003703a8");
    void TasksFn_00370480(...) __asm__("FUN_00370480");
    u64 TasksFn_00370668(...) __asm__("FUN_00370668");
    u64 WaterLevel_GetDisplayXOffset(...) __asm__("FUN_00370b60");
    void TasksFn_00376ca0(...) __asm__("FUN_00376ca0");
    void CCamera_Fade(...) __asm__("FUN_00376d90");
    u64 TasksFn_00377418(...) __asm__("FUN_00377418");
    void TasksFn_0037b620(...) __asm__("FUN_0037b620");
    void TasksFn_0037bf10(...) __asm__("FUN_0037bf10");
    void TasksFn_003814a0(...) __asm__("FUN_003814a0");
    u32 CCamera_IsSphereVisible(f32 a, ...) __asm__("FUN_003816f8");
    u32 CShadows_StoreStaticShadow(f32 a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g, f32 h, s32 i, u8 j, u32 k, void* l, s16 m, u8 n, u8 o, u8 p) __asm__("FUN_003899b0");
    void TasksFn_0038b248(...) __asm__("FUN_0038b248");
    void TasksFn_0038b850(...) __asm__("FUN_0038b850");
    u64 TasksFn_0038e9f8(...) __asm__("FUN_0038e9f8");
    u64 TasksFn_003905f0(...) __asm__("FUN_003905f0");
    u64 luaM_realloc_(...) __asm__("FUN_003906e0");
    void TasksFn_00396670(...) __asm__("FUN_00396670");
    u64 TasksFn_003a57c8(...) __asm__("FUN_003a57c8");
    u64 CTxdStore_FindTxdSlot(...) __asm__("FUN_003a5830");
    void TasksFn_003a5a30(...) __asm__("FUN_003a5a30");
    void TasksFn_003a5fd8(...) __asm__("FUN_003a5fd8");
    u64 TasksFn_003a6a80(...) __asm__("FUN_003a6a80");
    u64 TasksFn_003aa3d8(...) __asm__("FUN_003aa3d8");
    void TasksFn_003aac80(...) __asm__("FUN_003aac80");
    u64 TasksFn_003ae820(...) __asm__("FUN_003ae820");
    void TasksFn_003aee80(...) __asm__("FUN_003aee80");
    u64 TasksFn_003b10c8(...) __asm__("FUN_003b10c8");
    void luaK_nil(...) __asm__("FUN_003b2938");
    u64 TasksFn_003b2a20(...) __asm__("FUN_003b2a20");
    u64 TasksFn_003b2b50(...) __asm__("FUN_003b2b50");
    void luaK_patchlist(...) __asm__("FUN_003b2e90");
    void luaK_patchtohere(...) __asm__("FUN_003b2ed0");
    void luaK_concat(...) __asm__("FUN_003b2f10");
    void luaK_checkstack(...) __asm__("FUN_003b2fa0");
    void luaK_reserveregs(...) __asm__("FUN_003b3008");
    u32 TasksFn_003b31b0(...) __asm__("FUN_003b31b0");
    u64 TasksFn_003b31e0(f32 a, u64 b) __asm__("FUN_003b31e0");
    void luaK_setcallreturns(...) __asm__("FUN_003b3248");
    void luaK_dischargevars(...) __asm__("FUN_003b32d0");
    void luaK_exp2nextreg(...) __asm__("FUN_003b3728");
    u64 TasksFn_003b3788(...) __asm__("FUN_003b3788");
    void luaK_exp2val(...) __asm__("FUN_003b3808");
    u64 TasksFn_003b3848(...) __asm__("FUN_003b3848");
    void luaK_storevar(...) __asm__("FUN_003b38f0");
    void luaK_self(...) __asm__("FUN_003b3a10");
    void luaK_goiftrue(...) __asm__("FUN_003b3bc8");
    void luaK_goiffalse(...) __asm__("FUN_003b3c80");
    void luaK_indexed(...) __asm__("FUN_003b3e08");
    void luaK_prefix(...) __asm__("FUN_003b3e40");
    void luaK_infix(...) __asm__("FUN_003b3f08");
    void luaK_posfix(...) __asm__("FUN_003b4058");
    void luaK_fixline(...) __asm__("FUN_003b4298");
    u64 TasksFn_003b42b8(...) __asm__("FUN_003b42b8");
    u64 TasksFn_003b43b0(...) __asm__("FUN_003b43b0");
    u64 TasksFn_003b43f0(...) __asm__("FUN_003b43f0");
    s32 luaK_numberK(FuncState* fs = 0, lua_Number r = 0) __asm__("FUN_003b31e0");
    void luaK_dischargevars(FuncState* fs = 0, expdesc* e = 0) __asm__("FUN_003b32d0");
    void luaK_self(FuncState* fs = 0, expdesc* e = 0, expdesc* key = 0) __asm__("FUN_003b3a10");
    void luaK_prefix(FuncState* fs = 0, UnOpr op = OPR_NOUNOPR, expdesc* e = 0) __asm__("FUN_003b3e40");
    void luaK_infix(FuncState* fs = 0, BinOpr op = OPR_NOBINOPR, expdesc* v = 0) __asm__("FUN_003b3f08");
    void luaK_posfix(FuncState* fs = 0, BinOpr op = OPR_NOBINOPR, expdesc* v1 = 0, expdesc* v2 = 0) __asm__("FUN_003b4058");
    void luaK_fixline(FuncState* fs = 0, s32 line = 0) __asm__("FUN_003b4298");
    void luaK_nil(FuncState* fs, s32 from, s32 n) __asm__("FUN_003b2938");
    void luaK_patchtohere(FuncState* fs, s32 list) __asm__("FUN_003b2ed0");
    void luaK_checkstack(FuncState* fs = 0, s32 n = 0) __asm__("FUN_003b2fa0");
    void luaK_reserveregs(FuncState* fs, s32 n) __asm__("FUN_003b3008");
    void luaK_setcallreturns(FuncState* fs, expdesc* e, s32 nresults) __asm__("FUN_003b3248");
    void luaK_exp2nextreg(FuncState* fs, expdesc* e) __asm__("FUN_003b3728");
    s32 luaK_codeABC(FuncState* fs, OpCode o, s32 a, s32 b, s32 c) __asm__("FUN_003b43b0");
    s32 luaK_codeABx(FuncState* fs, OpCode o, s32 a, u32 bc) __asm__("FUN_003b43f0");
    s32 luaK_jump(FuncState* fs) __asm__("FUN_003b2a20");
    s32 luaK_getlabel(FuncState* fs) __asm__("FUN_003b2b50");
    void luaK_patchlist(FuncState* fs, s32 list, s32 target) __asm__("FUN_003b2e90");
    void luaK_concat(FuncState* fs, s32* l1, s32 l2) __asm__("FUN_003b2f10");
    void luaK_goiftrue(FuncState* fs, expdesc* e) __asm__("FUN_003b3bc8");
    void luaK_goiffalse(FuncState* fs, expdesc* e) __asm__("FUN_003b3c80");
    void luaK_storevar(FuncState* fs, expdesc* var, expdesc* ex) __asm__("FUN_003b38f0");
    s32 luaK_code(FuncState* fs, Instruction i, s32 line) __asm__("FUN_003b42b8");
    void luaX_checklimit(LexState* ls, s32 value, s32 limit, const void* msg) __asm__("FUN_002f1e98");
    u64 CMenuManager_GetIsMenuActive(...) __asm__("FUN_003b5130");
    void TasksFn_003b53f8(...) __asm__("FUN_003b53f8");
    void TasksFn_003b6910(...) __asm__("FUN_003b6910");
    void TasksFn_003b7860(...) __asm__("FUN_003b7860");
    u64 TasksFn_003b7c80(...) __asm__("FUN_003b7c80");
    void TasksFn_003b8320(...) __asm__("FUN_003b8320");
    void TasksFn_003b83d8(...) __asm__("FUN_003b83d8");
    u64 TasksFn_003b99d0(...) __asm__("FUN_003b99d0");
    u64 TasksFn_003b99f8(...) __asm__("FUN_003b99f8");
    u64 TasksFn_003b9ae0(...) __asm__("FUN_003b9ae0");
    u64 TasksFn_003b9b60(...) __asm__("FUN_003b9b60");
    void TasksFn_003ba350(...) __asm__("FUN_003ba350");
    void TasksFn_003ba478(...) __asm__("FUN_003ba478");
    u64 TasksFn_003ba8d8(...) __asm__("FUN_003ba8d8");
    void CPed_SetObjectiveTimer(...) __asm__("FUN_003bb3d8");
    void SetPedObjective(...) __asm__("FUN_003bb670");
    u64 TasksFn_003c6000(...) __asm__("FUN_003c6000");
    void TasksFn_003cba28(...) __asm__("FUN_003cba28");
    void CStreaming_LoadAllRequestedModels(...) __asm__("FUN_003cba50");
    u64 CStreaming_HasModelLoaded(...) __asm__("FUN_003cba78");
    void TasksFn_003cbc88(...) __asm__("FUN_003cbc88");
    void TasksFn_003cbe38(...) __asm__("FUN_003cbe38");
    void CStreaming_MakeSpaceFor(...) __asm__("FUN_003cc030");
    void TasksFn_003cd8a0(...) __asm__("FUN_003cd8a0");
    u64 TasksFn_003cf700(...) __asm__("FUN_003cf700");
    void TasksFn_003cf9d8(...) __asm__("FUN_003cf9d8");
    f32 TasksFn_003cfd48(...) __asm__("FUN_003cfd48");
    u64 CSprite2d_ctor(...) __asm__("FUN_003dfb58");
    void CSprite2d_InitPerFrame(...) __asm__("FUN_003dfc50");
    void CSprite2d_Draw(...) __asm__("FUN_003dff20");
    void TasksFn_003dffd0(...) __asm__("FUN_003dffd0");
    void CSprite2d_DrawRect(...) __asm__("FUN_003e0b10");
    void TasksFn_003e0c18(...) __asm__("FUN_003e0c18");
    void TasksFn_003e52c8(...) __asm__("FUN_003e52c8");
    u64 CVehicle_CanBeDeleted(...) __asm__("FUN_003e69f0");
    void CVehicle_RemovePassenger(...) __asm__("FUN_003e8ab8");
    void TasksFn_003e8f50(...) __asm__("FUN_003e8f50");
    u64 TasksFn_003e9418(...) __asm__("FUN_003e9418");
    u64 IsVehicleDriver(...) __asm__("FUN_003e9520");
    u64 CVehicle_GetPassenger(...) __asm__("FUN_003f3968");
    void TasksFn_003f3c20(...) __asm__("FUN_003f3c20");
    void Font_Reset(...) __asm__("FUN_003f3c30");
    void Font_PrintString(...) __asm__("FUN_003f3d10");
    void Font_SetStyle(...) __asm__("FUN_003f4000");
    void Font_SetColor(...) __asm__("FUN_003f4020");
    void Font_DrawRect(...) __asm__("FUN_003f4050");
    u64 TasksFn_003f4110(...) __asm__("FUN_003f4110");
    void Font_SetJustify(...) __asm__("FUN_003f41e0");
    u64 CFont_CountLines(...) __asm__("FUN_003f4308");
    void TasksFn_003fa960(...) __asm__("FUN_003fa960");
    void TasksFn_003fb130(...) __asm__("FUN_003fb130");
    u64 Text_Get(...) __asm__("FUN_003fb1a8");
    u64 CText_Construct(...) __asm__("FUN_003fb340");
    u64 TasksFn_003fb3d8(...) __asm__("FUN_003fb3d8");
    u64 TasksFn_003fb3e0(...) __asm__("FUN_003fb3e0");
    u64 TasksFn_003fb3e8(...) __asm__("FUN_003fb3e8");
    u64 TasksFn_003fb3f0(...) __asm__("FUN_003fb3f0");
    u64 TasksFn_003fb3f8(...) __asm__("FUN_003fb3f8");
    u16* CText_GetCDErrorText(s32 self) __asm__("FUN_003fb3d8");
    u16* CText_GetLoadIn2Text(s32 self) __asm__("FUN_003fb3e0");
    u16* CText_GetWrongCDText(s32 self) __asm__("FUN_003fb3e8");
    u16* CText_GetOpenCDText(s32 self) __asm__("FUN_003fb3f0");
    u16* CText_GetNoCDText(s32 self) __asm__("FUN_003fb3f8");
    u64 TasksFn_003fb400(...) __asm__("FUN_003fb400");
    u64 TasksFn_004019d0(...) __asm__("FUN_004019d0");
    u64 GetWeaponInfoForType(...) __asm__("FUN_00407120");
    void TasksFn_004076b0(...) __asm__("FUN_004076b0");
    void TasksFn_00408028(...) __asm__("FUN_00408028");
    u64 GetRandomNumber(...) __asm__("FUN_00408058");
    u64 CCullZones_CamNoRain(...) __asm__("FUN_0040d478");
    void TasksFn_0040d7d8(...) __asm__("FUN_0040d7d8");
    void TasksFn_0040d898(...) __asm__("FUN_0040d898");
    void TasksFn_0040d8b8(...) __asm__("FUN_0040d8b8");
    void CPointLights_AddLight(f32 a, f32 b, f32 c, f32 d, u8 e, void* f, void* g, u8 h, u32 i) __asm__("FUN_0040e1d0");
    u64 TasksFn_0040e600(...) __asm__("FUN_0040e600");
    u64 TasksFn_0042baa8(...) __asm__("FUN_0042baa8");
    void CCarCtrl_SwitchVehicleToRealPhysics(...) __asm__("FUN_0043b558");
    void TasksFn_004431d8(...) __asm__("FUN_004431d8");
    u64 TasksFn_00443bc8(...) __asm__("FUN_00443bc8");
    f32 GameCos(f32 a) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 a) __asm__("FUN_0044a2d0");
    f32 Tan(f32 a) __asm__("FUN_0044a3c0");
    f32 fmodf(f32 a, f32 b) __asm__("FUN_0044a8e8");
    f32 PowF(f32 a, f32 b) __asm__("FUN_0044aa28");
    void TasksFn_0044e480(...) __asm__("FUN_0044e480");
    u64 TasksFn_0044ed60(...) __asm__("FUN_0044ed60");
    u64 MemCpy(...) __asm__("FUN_0045ce10");
    u64 MemMoveBytes(...) __asm__("FUN_0045cebc");
    u64 ZeroMemory(...) __asm__("FUN_0045cfb8");
    u64 strcat(...) __asm__("FUN_0045d14c");
    u64 StrCmp(...) __asm__("FUN_0045d41c");
    void StrCpy(...) __asm__("FUN_0045d568");
    u64 StrLen(...) __asm__("FUN_0045d680");
    void FormatString(...) __asm__("FUN_0045f378");
    u64 StrCaseCmp(...) __asm__("FUN_00461b00");
    u64 TasksFn_00462178(...) __asm__("FUN_00462178");
    void FlushCacheRange(...) __asm__("FUN_00467e60");
    void FlushCacheRange(u32 start, u32 end) __asm__("FUN_00467e60");
    u64 DelayThread(...) __asm__("FUN_00468318");
    void sceSifInitRpc(...) __asm__("FUN_0046a530");
    void sceSifInitRpc(s32 mode) __asm__("FUN_0046a530");
    u64 TasksFn_0046ab78(...) __asm__("FUN_0046ab78");
    s32 sceSifBindRpc(SifRpcClientData* client, u32 rpcId, s32 mode) __asm__("FUN_0046ab78");
    u64 TasksFn_0046ad58(...) __asm__("FUN_0046ad58");
    s32 sceSifCallRpc(SifRpcClientData* client, u32 rpcNumber, s32 mode,
                      void* sendBuffer, s32 sendSize, void* recvBuffer, s32 recvSize,
                      void* endFunc, void* endParam) __asm__("FUN_0046ad58");
    u64 TasksFn_0046c7b8(...) __asm__("FUN_0046c7b8");
    u64 TasksFn_0046c880(...) __asm__("FUN_0046c880");
    u64 TasksFn_0046c9e8(...) __asm__("FUN_0046c9e8");
    u64 TasksFn_0046e278(...) __asm__("FUN_0046e278");
    void TasksFn_0046f8c0(...) __asm__("FUN_0046f8c0");
    u64 StlPoolAlloc(...) __asm__("FUN_0046fc98");
    void StlPoolFree(...) __asm__("FUN_0046fcf0");
    void TasksFn_0046fd28(...) __asm__("FUN_0046fd28");
    void CAnimManager_Alloc(...) __asm__("FUN_0046fe00");
    void CEmpireHud_Alloc(...) __asm__("FUN_00470cb0");
    void CHud_Alloc(...) __asm__("FUN_00470cf8");
    void TasksFn_00470d40(...) __asm__("FUN_00470d40");
    void RGBA_Make(...) __asm__("FUN_00470e40");
    void MenuPrefs_Initialise(...) __asm__("FUN_00470fa8");
    u64 CMenuManager_GetInstance(...) __asm__("FUN_00471400");
    void CWorldLevel_Alloc(...) __asm__("FUN_00471458");
    void TasksFn_004714a0(...) __asm__("FUN_004714a0");
    u64 CPedPool_GetAt(...) __asm__("FUN_00471788");
    u64 CVehiclePool_GetAt(...) __asm__("FUN_004717d0");
    void DPRINT(...) __asm__("FUN_004719a8");
    void DPRINT(const char* format) __asm__("FUN_004719a8");
    void CPlaceable_SetPosn(f32 a, f32 b, f32 c, u64 d = 0) __asm__("FUN_00472688");
    void CGameState_Alloc(...) __asm__("FUN_00472cf8");
    void TasksFn_00473b68(...) __asm__("FUN_00473b68");
    void FrontendSource_Alloc(...) __asm__("FUN_00473e30");
    u64 TasksFn_00474188(...) __asm__("FUN_00474188");
    u64 TasksFn_004766a8(...) __asm__("FUN_004766a8");
    u64 TasksFn_00476770(...) __asm__("FUN_00476770");
    u64 CMenuPrefs_GetInstance(...) __asm__("FUN_004769a0");
    u64 TasksFn_00476c40(...) __asm__("FUN_00476c40");
    u64 TasksFn_00476eb8(...) __asm__("FUN_00476eb8");
    void TasksFn_00477300(...) __asm__("FUN_00477300");
    void TasksFn_00477490(...) __asm__("FUN_00477490");

    void SwimClimbFinishCB(struct TaskAnimAssoc* assoc = 0, struct TaskPed* ped = 0) __asm__("FUN_002161f8");
    void ProcessPedVehicleDriveBy(struct TaskPed* ped = 0) __asm__("FUN_002163b8");
    void StopPedTaskAnims(struct TaskPed* ped = 0) __asm__("FUN_00216560");
    u32 UpdatePedDriveByBurstTimer(struct TaskPed* ped = 0) __asm__("FUN_00216690");
    void FirePedDriveByWeapon(struct TaskPed* ped = 0) __asm__("FUN_00216768");
    void FirePedDriveByWeaponAtTarget(struct TaskPed* ped = 0, u64 target = 0) __asm__("FUN_002168e8");
    void StartPedDriveBy(struct TaskPed* ped = 0) __asm__("FUN_00216a10");
    void UpdatePedCarDriveByAim(struct TaskPed* ped = 0, f32* targetPos = 0) __asm__("FUN_00216b60");
    void UpdatePedBikeDriveByAim(struct TaskPed* ped = 0, f32* targetPos = 0) __asm__("FUN_00217188");
    void UpdatePedBoatDriveByAim(struct TaskPed* ped = 0, f32* targetPos = 0) __asm__("FUN_002175e8");
    void StopPedDriveBy(struct TaskPed* ped = 0) __asm__("FUN_00217950");
    u32 CanPedDriveBy(struct TaskPed* ped = 0) __asm__("FUN_00217a88");
    void UpdatePedDriveByTarget(struct TaskPed* ped = 0, struct TaskMatrixEntity* target = 0, s64 hasTarget = 0) __asm__("FUN_00217af8");
    f32* GetTaskTargetWorldPos(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_00217e58");
    void SetTaskTargetEntityAndPos(struct TaskPed* ped = 0, struct TaskMatrixEntity* target = 0, f32* worldPos = 0) __asm__("FUN_00217f60");
    void MovePedToAlignTargetWithPoint(struct TaskPed* ped = 0, u64 pointArg = 0) __asm__("FUN_002180f0");
    void SetPedPosToTaskTarget(struct TaskPed* ped = 0) __asm__("FUN_00218298");
    void SetTaskTargetFromEntityPoint(struct TaskPed* ped = 0, u64 pointArg = 0) __asm__("FUN_002183c0");
    void SetPedMoveSpeedRatio(f32 speedRatio = 0, struct TaskPed* ped = 0) __asm__("FUN_00218400");
    void CPed_SetTaskTargetEntity(struct TaskPed* ped = 0, struct TaskMatrixEntity* target = 0) __asm__("FUN_00218478");
    void SetPedTaskTargetPos(struct TaskPed* ped = 0, f32* targetPos = 0) __asm__("FUN_00218500");
    void SetPedSecondaryTargetEntity(struct TaskPed* ped = 0, struct TaskMatrixEntity* target = 0) __asm__("FUN_002185d0");
    void TasksFn_00218640(s32 param_1 = 0, f32 * param_2 = 0) __asm__("FUN_00218640");
    void SetPedFleeFromPos(struct TaskPed* ped = 0, const f32* from = 0) __asm__("FUN_00218640");
    void SetPedTaskValue408(struct TaskPed* ped = 0, s32 value = 0) __asm__("FUN_002186b0");
    void SetPedLookTargetEntity(struct TaskPed* ped = 0, struct TaskMatrixEntity* target = 0) __asm__("FUN_002186e8");
    void TasksFn_00218738(s32 param_1 = 0, u32 * param_2 = 0) __asm__("FUN_00218738");
    void SetPedEventOrThreat(struct TaskPed* ped = 0, const f32* eventPos = 0) __asm__("FUN_00218738");
    void ClearNextPathNode(struct TaskPed* ped = 0) __asm__("FUN_00218750");
    u32 CPed_HasNextPathNode(struct TaskPed* ped = 0) __asm__("FUN_00218758");
    void GetPedMoveTarget2D(struct TaskPed* ped = 0, f32* outPos = 0) __asm__("FUN_00218788");
    void GetPedMoveTarget3D(struct TaskPed* ped = 0, f32* outPos = 0) __asm__("FUN_00218818");
    void TasksFn_002188e0(s32 param_1 = 0, u32 param_2 = 0) __asm__("FUN_002188e0");
    void SetPedPathNodeTimer(struct TaskPed* ped = 0, u32 time = 0) __asm__("FUN_002188e0");
    u32 TasksFn_002188e8(s32 param_1 = 0) __asm__("FUN_002188e8");
    u32 GetPedPathNodeTimer(struct TaskPed* ped = 0) __asm__("FUN_002188e8");
    f32* GetPedTaskPos410(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_002188f0");
    void SetPedTaskPos410(struct TaskPed* ped = 0, const f32* pos = 0) __asm__("FUN_00218958");
    struct TaskMatrixEntity* GetPedMoveTargetEntity(struct TaskPed* ped = 0) __asm__("FUN_00218990");
    f32* CPed_GetSeekPosition(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_002189e0");
    struct TaskMatrixEntity* GetPedFleeFrom(struct TaskPed* ped = 0) __asm__("FUN_00218a48");
    f32* GetPedFleePosition(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_00218a98");
    void UpdatePedMoveTargetPosFromEntity(struct TaskPed* ped = 0) __asm__("FUN_00218af8");
#ifdef NON_MATCHING
    u32 GetThreatEntity(struct TaskPed* ped = 0) __asm__("FUN_00218b38");
#else
    u32 GetThreatEntity(s32 param_1 = 0) __asm__("FUN_00218b38");
#endif
    struct S8_218b40 { f32 x, y; S8_218b40() {} };
    S8_218b40 GetPedEventOrThreat(struct TaskPed* ped = 0) __asm__("FUN_00218b40");
    void SetPedRefEntity3AC(struct TaskPed* ped = 0, struct TaskMatrixEntity* entity = 0) __asm__("FUN_00218b58");
    struct TaskMatrixEntity* GetPedRefEntity3AC(struct TaskPed* ped = 0) __asm__("FUN_00218ba8");
    f32* GetPedPathNodePos(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_00218bc8");
    f32* GetPedCurrentPathNode2D(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_00218c20");
    void UpdatePedTaskTargetFromPath(struct TaskPed* ped = 0) __asm__("FUN_00218ce8");
    u64 CanPedUseTaskPathA(struct TaskPed* ped = 0) __asm__("FUN_00218d48");
    u64 CanPedUseTaskPathB(struct TaskPed* ped = 0) __asm__("FUN_00218db0");
    void UpdatePedLastPathNode(struct TaskPed* ped = 0) __asm__("FUN_00218e18");
    void CPed_HandlePathNodeReached(struct TaskPed* ped = 0, s32 node = 0) __asm__("FUN_00218e38");
    void CPed_HandlePathNodeRejected(struct TaskPed* ped = 0, s32 node = 0) __asm__("FUN_00218e40");
    u32 IsPedNextPathNodeInvalid(struct TaskPed* ped = 0, s32 node = 0) __asm__("FUN_00218e48");
    u32 UpdatePedPathFindingState(struct TaskPed* ped = 0, u8 maxNodes = 0, u8* outFound = 0, u64 outArg = 0) __asm__("FUN_00218e90");
    void SetPedTaskTargetRadius(f32 radius = 0, struct TaskPed* ped = 0) __asm__("FUN_00218f20");
    f32 GetPedTaskTargetRadius(struct TaskPed* ped = 0) __asm__("FUN_00218f68");
    u32 IsPedPathFinished(struct TaskPed* ped = 0) __asm__("FUN_00218f98");
    void SetPedTaskFlag22(struct TaskPed* ped = 0) __asm__("FUN_00218ff0");
    void OffsetPedPathTargetZ(f32 zOffset = 0, struct TaskPed* ped = 0) __asm__("FUN_00219018");
    void SetPedTaskValue8A0(struct TaskPed* ped = 0, u32 value = 0) __asm__("FUN_00219078");
    void CPed_SetLastPedState(struct TaskPed* ped = 0, u32 state = 0) __asm__("FUN_002190c0");
    u32 CheckPedTaskState(struct TaskPed* ped = 0) __asm__("FUN_002190c8");
    void RandomizePedStateFlag38(struct TaskPed* ped = 0) __asm__("FUN_00219148");
#ifdef NON_MATCHING
    s32 WrapPedStateStep(u64 ped = 0, s32 step = 0) __asm__("FUN_002191b0");
#else
    s32 WrapPedStateStep(u64 param_1 = 0, s32 param_2 = 0) __asm__("FUN_002191b0");
#endif
    void StepPedStateBits34To36(struct TaskPed* ped = 0) __asm__("FUN_002191d0");
    void StepPedStateBits34To36Reverse(struct TaskPed* ped = 0) __asm__("FUN_00219258");
    u32 CheckPedTaskStateFlags(struct TaskPed* ped = 0) __asm__("FUN_002192e0");
    void SetPedState(struct TaskPed* ped = 0, s32 newState = 0) __asm__("FUN_00219340");
    void CPed_SetVehicleAnim(struct TaskPed* ped = 0, struct TaskAnimAssoc* animAssoc = 0) __asm__("FUN_00219418");
    u32 CPed_GetVehicleAnim(s32 pedAddress = 0) __asm__("FUN_00219438");
    void CopyPedState860(struct TaskPed* ped = 0, const struct TaskPedState860* src = 0) __asm__("FUN_00219440");
    void SetPedTaskState8F4(struct TaskPed* ped = 0, s32 newState = 0) __asm__("FUN_00219590");
    void CPed_SetMyVehicle(struct TaskPed* ped = 0, struct TaskPedVehicle* vehicle = 0) __asm__("FUN_002195d8");
    void SetPedRefEntity484(struct TaskPed* ped = 0, void* refEntity = 0) __asm__("FUN_00219688");
    void DetachPedTaskIfState11(struct TaskPed* ped = 0) __asm__("FUN_002196d8");
    void TriggerPedEntityAction(struct TaskPed* ped = 0) __asm__("FUN_002197b0");
    void UpdatePedSafePositions(struct TaskPed* ped = 0) __asm__("FUN_00219898");
    u64 GetPedDefaultTaskIfUnset(struct TaskPed* ped = 0) __asm__("FUN_00219a38");
#ifdef NON_MATCHING
    u8 IsPedTypeBodyguard(s64 pedType = 0) __asm__("FUN_00219a68");
#else
    u8 IsPedTypeBodyguard(s64 param_1 = 0) __asm__("FUN_00219a68");
#endif
    u32 CanPedEngageTarget(struct TaskPed* ped = 0, struct TaskPed* target = 0) __asm__("FUN_00219a78");
    void CleanupPedAnimAssocs(struct TaskPed* ped = 0) __asm__("FUN_00219c00");
    void SetInVehicle(struct TaskPed* ped = 0, s32 inCar = 0) __asm__("FUN_00219cb8");
    u8 IsPedInVehicleTaskState(struct TaskPed* ped = 0) __asm__("FUN_00219cc0");
    u64 IsPedInVehicle(struct TaskPed* ped = 0) __asm__("FUN_00219d50");
    u32 IsPedSpecialType(struct TaskPed* ped = 0) __asm__("FUN_00219d80");
    void SetPedPositionToHandBone(struct TaskPed* ped = 0) __asm__("FUN_00219dd8");
    void RemovePedFromVehicle(struct TaskPed* ped = 0, u64 taskState = 0) __asm__("FUN_00219f08");
#ifdef NON_MATCHING
    void CPed_HandleDamage(struct TaskPed* ped = 0, u64 flags = 0) __asm__("FUN_00219ff8");
#else
    void CPed_HandleDamage(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00219ff8");
#endif
    u32 GetPedWeaponAnimGroup(struct TaskPed* ped = 0) __asm__("FUN_0021a000");
    u32 IsPedWithinVehicleDropHeight(f32 groundZ = 0.0f, struct TaskPed* ped = 0) __asm__("FUN_0021a0d8");
    void IsPedWithinEntityDropHeight(struct TaskMatrixEntity* entity = 0, struct TaskPed* ped = 0) __asm__("FUN_0021a158");
    void ResetTaskGroundCache(s64 force = 0, s64 mode = 0) __asm__("FUN_0021a178");
    void TasksFn_0021a1f0(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021a1f0");
    void PushLuaVector3(f32 x = 0, f32 y = 0, f32 z = 0, u64 luaState = 0) __asm__("FUN_0021a210");
    void PushLuaVector3Ptr(u64 luaState = 0, u32* vec = 0) __asm__("FUN_0021a2b0");
    u64 ReadLuaVector3(u64 outVec = 0, u64 luaState = 0, s32 stackIndex = 0, s64 allowEntity = 0) __asm__("FUN_0021a2d8");
    s32 ReadLuaColorRGBA(u64 luaState = 0, u64 stackIndex = 0) __asm__("FUN_0021a520");
    u64 ReadLuaVector3OrScalar(u64 outVec = 0, u64 luaState = 0, u64 stackIndex = 0) __asm__("FUN_0021a7a8");
    u32 LuaGetTableIntAtIndex(u64 luaState = 0) __asm__("FUN_0021a960");
#ifdef NON_MATCHING
    u32 LuaPushIsTaskStackEmpty(u64 luaState = 0) __asm__("FUN_0021a9b8");
#else
    u32 LuaPushIsTaskStackEmpty(u64 param_1 = 0) __asm__("FUN_0021a9b8");
#endif
    u32 LuaPopStackInt(u64 luaState = 0, u64 unused = 0) __asm__("FUN_0021a9e8");
    u32 LuaBitwiseAndShift(u64 luaState = 0) __asm__("FUN_0021aa78");
#ifdef NON_MATCHING
    void SendTaskNetIntMessage(u32 value = 0) __asm__("FUN_0021ab40");
#else
    void SendTaskNetIntMessage(u32 value = 0) __asm__("FUN_0021ab40");
#endif
    u64 LuaSendTaskNetIntMessage(u64 luaState = 0) __asm__("FUN_0021ab90");
    u64 LuaTaskDelayAndDispatch(u64 luaState = 0, u64 unused = 0) __asm__("FUN_0021abe0");
    u64 LuaSetTaskIntVar(u64 luaState = 0) __asm__("FUN_0021ac60");
    u8 LuaGetTaskIntVar(u64 luaState = 0) __asm__("FUN_0021acf0");
    u64 LuaSetTaskBoolVar(u64 luaState = 0) __asm__("FUN_0021ad68");
#ifdef NON_MATCHING
    u64 LuaUpdateStreaming(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021ae08");
#else
    u64 LuaUpdateStreaming(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021ae08");
#endif
#ifdef NON_MATCHING
    u32 LuaReadVector3ArgsAndReturnFalse(u64 luaState = 0) __asm__("FUN_0021ae28");
#else
    u32 LuaReadVector3ArgsAndReturnFalse(u64 param_1 = 0) __asm__("FUN_0021ae28");
#endif
    u32 LuaPushIsFlagZero(u64 luaState = 0) __asm__("FUN_0021ae88");
    u32 LuaPushCounterFloat(u64 luaState = 0) __asm__("FUN_0021aec8");
#ifdef NON_MATCHING
    void ResetTaskScriptFlag(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021af40");
#else
    void ResetTaskScriptFlag(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021af40");
#endif
#ifdef NON_MATCHING
    void TaskNoOpCallback(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021af50");
#else
    void TaskNoOpCallback(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021af50");
#endif
    u64 ScriptCmdReadAndDispatch6(u64 script = 0) __asm__("FUN_0021af58");
    u64 ScriptCmdCollect4Params(s32 script = 0) __asm__("FUN_0021afc8");
    u64 ScriptCmdCollect2AndDispatch(u64 script = 0) __asm__("FUN_0021aff8");
    u64 ScriptCmdCheckCondition(s32 script = 0) __asm__("FUN_0021b068");
    u64 ScriptCmdCheckConditionAlt(s32 script = 0) __asm__("FUN_0021b130");
    u64 ScriptCmdSetPairFromParams(u64 script = 0) __asm__("FUN_0021b200");
    u64 ScriptCmdCollectAndUpdateCond(u64 script = 0) __asm__("FUN_0021b258");
    u64 ScriptCmdCheckIntParamAndUpdateCond(u64 script = 0) __asm__("FUN_0021b2f8");
    u64 ScriptCmdDrawLightBeam(u64 script = 0) __asm__("FUN_0021b3c0");
    u64 ScriptCmdCollectAndStore1Param(u64 script = 0) __asm__("FUN_0021b7a0");
    u64 ScriptCmdDispatchManager2Params(u64 script = 0) __asm__("FUN_0021b7f8");
    u64 ScriptCmdQueryManagerHandle(u64 script = 0) __asm__("FUN_0021b870");
    u64 ScriptCmdQueryManagerValue(u64 script = 0) __asm__("FUN_0021b918");
    u64 ScriptCmdQueryManagerVector(u64 script = 0) __asm__("FUN_0021b9b8");
    u64 ScriptCmdSetFloatFlagFromParam(s32 script = 0) __asm__("FUN_0021ba78");
    u64 ScriptCmdSetBoolFlagFromParam(s32 script = 0) __asm__("FUN_0021bad0");
    u64 ScriptCmdRegisterCorona(s32 script = 0) __asm__("FUN_0021bb18");
    u64 ScriptCmdRegisterProjectedCorona(s32 script = 0) __asm__("FUN_0021bc50");
    u64 ScriptCmdSetByteFlagFromParam(s32 script = 0) __asm__("FUN_0021bf10");
    u32 RbTreeFindOrCreateEntry(u64 map = 0, s32 key = 0) __asm__("FUN_0021bf50");
    void RbTreeEraseByKey(u64 map = 0, s32 key = 0) __asm__("FUN_0021c048");
    void InitTaskSubObject(s32 holder = 0) __asm__("FUN_0021c1f8");
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback1(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c238");
#else
    void TaskSubsystemNoOpCallback1(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021c238");
#endif
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback2(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c240");
#else
    void TaskSubsystemNoOpCallback2(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021c240");
#endif
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback3(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c248");
#else
    void TaskSubsystemNoOpCallback3(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021c248");
#endif
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback4(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c258");
#else
    void TaskSubsystemNoOpCallback4(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021c258");
#endif
    u64 SetTaskPendingFlag(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c260");
    void FlushTaskStreamingAndQueue(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c270");
    u64 RunTaskFlushAndDispatch(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c300");
    void ResetTaskStreamingQueues(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c3a8");
#ifdef NON_MATCHING
    void RunTaskWorldLevelDispatch(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c408");
#else
    void RunTaskWorldLevelDispatch(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_0021c408");
#endif
    u64 FlushTaskPoolsAndDispatch(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c468");
    u64 InitTaskMemoryAndCallbacks(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c5e8");
    u64 TryInitTaskMemoryAndCallbacks(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c928");
    void ResetTaskSubsystemsAndTimers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c980");
    void ResetTaskScratchpadAndBuffers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021ca70");
    void FinishTaskDisplaySetup(s32 mode = 0) __asm__("FUN_0021cad0");
    void FinishTaskDisplaySetup(s32 mode = 0) __asm__("FUN_0021cad0");
    void InitTaskGraphicsAndBuffers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021cb98");
    void InitTaskGraphicsAndBuffers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021cb98");
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback5(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021cd18");
#else
    void TaskSubsystemNoOpCallback5(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021cd18");
#endif
    u32 ClearAndFadeTaskCamera(u8 r1 = 0, u8 g1 = 0, u8 b1 = 0, u8 r2 = 0, u8 g2 = 0, u8 b2 = 0, s16 alpha = 0) __asm__("FUN_0021cd20");
    u32 ClearAndFadeTaskCamera(u8 r1 = 0, u8 g1 = 0, u8 b1 = 0, u8 r2 = 0, u8 g2 = 0, u8 b2 = 0, s16 alpha = 0) __asm__("FUN_0021cd20");
    u32 SetupTaskCameraAndFade(s16 fadeR1 = 0, s16 fadeG1 = 0, s16 fadeB1 = 0, s16 fadeR2 = 0, s16 fadeG2 = 0, s16 fadeB2 = 0, s16 fadeAlpha = 0) __asm__("FUN_0021ce80");
#ifdef NON_MATCHING
    void RenderTaskClouds(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d048");
#else
    void RenderTaskClouds(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021d048");
#endif
    void RenderTaskFadeOverlay(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d068");
    void RenderTaskLoadingScreen(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d350");
#ifdef NON_MATCHING
    void UpdateLoadingScreenFrame(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d9e0");
#else
    void UpdateLoadingScreenFrame(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021d9e0");
#endif
#ifdef NON_MATCHING
    void EndTaskFrame(s64 frameMode = 0) __asm__("FUN_0021dad8");
#else
    void EndTaskFrame(s64 param_1 = 0) __asm__("FUN_0021dad8");
#endif
#ifdef NON_MATCHING
    u32 IsTaskRenderModeAvailable() __asm__("FUN_0021dba8");
#else
    u32 IsTaskRenderModeAvailable(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021dba8");
#endif
#ifdef NON_MATCHING
    u64 InitTaskRenderMode(u64 arg0 = 0) __asm__("FUN_0021dbb0");
#else
    u64 InitTaskRenderMode(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021dbb0");
#endif
#ifdef NON_MATCHING
    u32 IsTaskSplashScreenActive(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021dbe0");
#else
    u32 IsTaskSplashScreenActive(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021dbe0");
#endif
#ifdef NON_MATCHING
    CSprite2d* LoadSplash(const char* name = 0) __asm__("FUN_0021dbf0");
    void DestroySplashScreen() __asm__("FUN_0021de00");
    const char* GetRandomSplashScreen() __asm__("FUN_0021deb0");
    const char* GetLevelSplashScreen(s32 level = 0) __asm__("FUN_0021df78");
    void ResetLoadingScreenBar() __asm__("FUN_0021df88");
    void DrawLoadingScreenBar(f32 progress = 0) __asm__("FUN_0021dfb0");
#else
    u64 LoadSplash(s64 param_1 = 0) __asm__("FUN_0021dbf0");
    void DestroySplashScreen(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021de00");
    u64 GetRandomSplashScreen(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021deb0");
    u64 GetLevelSplashScreen(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021df78");
    void ResetLoadingScreenBar(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021df88");
    void DrawLoadingScreenBar(f32 param_1 = 0) __asm__("FUN_0021dfb0");
#endif
#ifdef NON_MATCHING
    void SetLoadingScreenText(s32 textId = 0) __asm__("FUN_0021e160");
    void LoadingScreen(const char* str1 = 0, const char* str2 = 0,
                       const char* splashScreen = 0, s32 progressMode = 0) __asm__("FUN_0021e170");
    void LoadingIslandScreen(const char* levelName = 0) __asm__("FUN_0021e590");
    void TaskGameLoopNoOpCallback1(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021e720");
    void ProcessSlowMode(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021e728");
    void TaskGameLoopNoOpCallback2(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021e948");
#else
    void SetLoadingScreenText(u32 param_1 = 0) __asm__("FUN_0021e160");
    void LoadingScreen(s64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s64 param_4 = 0) __asm__("FUN_0021e170");
    void LoadingIslandScreen(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021e590");
    void TaskGameLoopNoOpCallback1(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021e720");
    void ProcessSlowMode(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021e728");
    void TaskGameLoopNoOpCallback2(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021e948");
#endif
#ifdef NON_MATCHING
    u32 ProcessTaskFrame(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021e950");
    void RunTaskMainLoop(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021ed88");
    void RenderTaskSky(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021eef0");
    void TaskFrameNoOp(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021efb0");
    void PreRenderTaskScene(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021efb8");
    void RenderTask2D(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021f348");
#else
    u32 ProcessTaskFrame(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021e950");
    void RunTaskMainLoop(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021ed88");
    void RenderTaskSky(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021eef0");
    void TaskFrameNoOp(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021efb0");
    void PreRenderTaskScene(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021efb8");
    void RenderTask2D(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021f348");
#endif
    void DrawTaskFrontendMenu(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021f7d8");
    void TasksFn_0021f900(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021f900");
    u32 AppEventHandler(u32 event = 0, void* param = 0) __asm__("FUN_0021f950");
    void ResetTaskRenderFlags(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021fa20");
    void ResetTaskRenderFlags(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021fa20");
    u64 ZlibInflate(u8* dst = 0, void* src = 0, u32 size = 0, s32* outSize = 0) __asm__("FUN_0021fa38");
    void InitSplashSpriteCallback(s64 param_1 = 0, s64 param_2 = 0) __asm__("FUN_0021fae8");
    void InitSplashSpriteCallback(s64 enabled = 0, s64 eventId = 0) __asm__("FUN_0021fae8");
    void InitSplashSprite(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_0021fb18");
    void InitSplashSprite(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021fb18");
    void TasksFn_0021fb38(u64 param_1 = 0, s32 param_2 = 0) __asm__("FUN_0021fb38");
    void CPed_ReactToPointGun(CPed* ped = 0, CPed* pedWithGun = 0) __asm__("FUN_0021fb38");
    void TasksFn_002200c0(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002200c0");
    void CPed_ReactToAttackAsPlayer(CPed* ped = 0, CEntity* attacker = 0) __asm__("FUN_002200c0");
    void TasksFn_002201a0(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_002201a0");
    void CPed_ReactToAttack(CPed* ped = 0, CEntity* attacker = 0) __asm__("FUN_002201a0");
    void ResetFileMgrStateCallback(s64 param_1 = 0, s64 param_2 = 0) __asm__("FUN_002206a0");
    void ResetFileMgrStateCallback(s64 enabled = 0, s64 eventId = 0) __asm__("FUN_002206a0");
    void InitFileMgrState(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_002206d0");
    void InitFileMgrState(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_002206d0");
    void TasksFn_002206f0(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_002206f0");
    s32 CFileMgr_OpenFile(const char* path = 0) __asm__("FUN_002206f0");
    void TasksFn_00220710(s32 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00220710");
    void FileClose(s32 fileId = 0) __asm__("FUN_00220710");
    void FileSeek(s32 _a0 = 0, s32 _a1 = 0, s32 _a2 = 0) __asm__("FUN_00220730");
    void FileSeek(s32 fileId = 0, s32 offset = 0, s32 whence = 0) __asm__("FUN_00220730");
    void TasksFn_00220750(s32 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00220750");
    u32 FileGetSize(s32 fileId = 0) __asm__("FUN_00220750");
    u32 TasksFn_00220778(u64 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0) __asm__("FUN_00220778");
    u32 FileRead(s32 fileId = 0, void* dst = 0, u32 size = 0) __asm__("FUN_00220778");
    u32 TasksFn_00220840(s64 param_1 = 0, u32 * param_2 = 0) __asm__("FUN_00220840");
    u32 FileReleaseRequest(FileReadRequest* request = 0, u32* outResult = 0) __asm__("FUN_00220840");
    void ProcessFileLoader(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00220890");
    void ProcessFileLoader() __asm__("FUN_00220890");
    void TasksFn_002208d0(u64 param_1 = 0) __asm__("FUN_002208d0");
    void CFileMgr_CancelReadRequest(s32 requestHandle = 0) __asm__("FUN_002208d0");
    void TasksFn_00220918(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00220918");
    u32 CFileMgr_PollReadRequest(s32 requestHandle = 0, u32* outSize = 0) __asm__("FUN_00220918");
    void TasksFn_00220970(u64 param_1 = 0) __asm__("FUN_00220970");
    u32 CFileMgr_WaitReadRequest(s32 requestHandle = 0) __asm__("FUN_00220970");
    void CFileMgr_BuildDiscIndex(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_002209b8");
    void CFileMgr_BuildDiscIndex() __asm__("FUN_002209b8");
    u8 IsLoadingScreenTextActive(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_002209e0");
    u8 IsLoadingScreenTextActive() __asm__("FUN_002209e0");
    void TasksFn_002209f0(u64 param_1 = 0) __asm__("FUN_002209f0");
    void IndexDiscDirectoryRecursive(const char* path = 0) __asm__("FUN_002209f0");
    void TasksFn_00220b88(u8 * param_1 = 0, char * param_2 = 0) __asm__("FUN_00220b88");
    void CFileMgr_ResolvePath(char* outPath = 0, const char* inPath = 0) __asm__("FUN_00220b88");
    s32 TasksFn_00220c68(u64 param_1 = 0) __asm__("FUN_00220c68");
    s32 CFileMgr_OpenIndexedFile(const char* path = 0) __asm__("FUN_00220c68");
    u64 CFileMgr_CloseIndexedFile(s32 param_1 = 0) __asm__("FUN_00220dc0");
    u64 CFileMgr_CloseIndexedFile(s32 fileId = 0) __asm__("FUN_00220dc0");
    u64 CFileMgr_SeekIndexedFile(s32 param_1 = 0, s32 param_2 = 0, s32 param_3 = 0) __asm__("FUN_00220df0");
    u64 CFileMgr_SeekIndexedFile(s32 fileId = 0, s32 offset = 0, s32 whence = 0) __asm__("FUN_00220df0");
    u32 CFileMgr_GetIndexedFileSize(s32 param_1 = 0) __asm__("FUN_00220e88");
    u32 CFileMgr_GetIndexedFileSize(s32 fileId = 0) __asm__("FUN_00220e88");
    u32 CFileMgr_GetIndexedFilePos(s32 param_1 = 0) __asm__("FUN_00220ea8");
    u32 CFileMgr_GetIndexedFilePos(s32 fileId = 0) __asm__("FUN_00220ea8");
    s32 CFileMgr_ReadIndexedFile(s32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0) __asm__("FUN_00220ec8");
    s32 CFileMgr_ReadIndexedFile(s32 fileId = 0, u64 dst = 0, s32 size = 0, u64 callback = 0, u64 queueType = 0) __asm__("FUN_00220ec8");
    u32 CFileMgr_ProcessReadQueue(u64 param_1 = 0) __asm__("FUN_00220fa8");
    u32 CFileMgr_ProcessReadQueue(u64 managerAddress = 0) __asm__("FUN_00220fa8");
    s32 CFileMgr_GetPendingReadRequest(s32 param_1 = 0) __asm__("FUN_002210d0");
    s32 CFileMgr_GetPendingReadRequest(s32 managerAddress = 0) __asm__("FUN_002210d0");
    u64 CFileMgr_InitialiseReadManager(u64 param_1 = 0) __asm__("FUN_002210f8");
    u64 CFileMgr_InitialiseReadManager(u64 managerAddress = 0) __asm__("FUN_002210f8");
    s32 CFileMgr_SubmitReadRequest(s32 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0, u32 param_4 = 0, s32 param_5 = 0, u32 param_6 = 0) __asm__("FUN_00221190");
    s32 CFileMgr_SubmitReadRequest(s32 managerAddress = 0, u64 fileId = 0, u32 buffer = 0, u32 size = 0, s32 delay = 0, u32 callback = 0) __asm__("FUN_00221190");
    void CFileMgr_RemoveReadRequest(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_00221278");
    void CFileMgr_RemoveReadRequest(s32 managerAddress = 0, s32 requestAddress = 0) __asm__("FUN_00221278");
    u32 TasksFn_002212e0(s32 param_1 = 0, s32 param_2 = 0, s64 param_3 = 0) __asm__("FUN_002212e0");
    u32 CFileMgr_FinishReadRequest(FileRequestManager* manager = 0, FileReadRequest* request = 0, u32* outResult = 0) __asm__("FUN_002212e0");
    u32 TasksFn_00221368(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00221368");
    u32 CFileMgr_WaitForReadRequestResult(FileRequestManager* manager = 0, FileReadRequest* request = 0) __asm__("FUN_00221368");
    FileReadRequest* TasksFn_002213d0(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, s64 param_5 = 0, u64 param_6 = 0) __asm__("FUN_002213d0");
    FileReadRequest* CFileMgr_RequestRead(u64 fileId = 0, u64 buffer = 0, u64 size = 0, s32 delay = 0, s64 callback = 0, u64 unused = 0) __asm__("FUN_002213d0");
    void TasksFn_002214b8(u64 param_1 = 0, s64 param_2 = 0, s64 param_3 = 0) __asm__("FUN_002214b8");
    void CFileMgr_ProcessReadRequests(FileRequestManager* manager = 0, s32 doProcess = 0, s32 waitForCompletion = 0) __asm__("FUN_002214b8");
    void TasksFn_00221540(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00221540");
    void CFileMgr_SetReadRequestName(u64 handle = 0, const char* name = 0) __asm__("FUN_00221540");
    void CFileMgr_WaitForReadRequests(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00221548");
    void CFileMgr_WaitForReadRequests(u64 doProcess = 0, u64 waitForCompletion = 0) __asm__("FUN_00221548");
    void CdStreamInit(u32 numChannels = 0) __asm__("FUN_002215a0");
    void CdStreamHandleError(u32 errorCode = 0) __asm__("FUN_00221678");
    void CdStreamUpdate() __asm__("FUN_002217f0");
    u32 CdStreamRead(u32 channel = 0, u64 destination = 0, u32 lsn = 0, s64 size = 0) __asm__("FUN_00221818");
    u32 CdStreamGetStatus(u32 channel = 0) __asm__("FUN_002218f0");
    u32 CdStreamSync() __asm__("FUN_00221968");
    LuaErrorState* LuaTaskError_Init(LuaErrorState* self = 0) __asm__("FUN_002219d8");
    void LuaTaskError_Append(const char* name = 0, const char* message = 0) __asm__("FUN_00221a08");
    s64 LuaTaskError_CheckStatus(s64 status = 0) __asm__("FUN_00221bb0");
    void LuaTaskError_ExecuteString(LuaErrorState* self = 0, const TaskTempString* code = 0) __asm__("FUN_00221c50");
    void luaX_next(LexState* ls = 0) __asm__("FUN_00221c88");
    void luaX_lookahead(LexState* ls = 0) __asm__("FUN_00221ce8");
    const char* luaX_token2str(LexState* ls, s32 token) __asm__("FUN_002f2020");
    const char* luaO_pushfstring(lua_State* L, const char* fmt, ...) __asm__("FUN_001a9ef0");
    void luaX_syntaxerror(LexState* ls, const char* msg) __asm__("FUN_002f1f90");
    void error_expected(LexState* ls = 0, s32 token = 0) __asm__("FUN_00221d18");
    s32 testnext(LexState* ls = 0, s32 c = 0) __asm__("FUN_00221d68");
    void check(LexState* ls = 0, s32 c = 0) __asm__("FUN_00221d98");
    void check_match(LexState* ls = 0, s32 what = 0, s32 who = 0, s32 where = 0) __asm__("FUN_00221de0");
    TString* str_checkname(LexState* ls = 0) __asm__("FUN_00221ea0");
    void init_exp(expdesc* e = 0, expkind k = VVOID, s32 i = 0) __asm__("FUN_00221ee8");
    void TasksFn_00221f00(s32 param_1 = 0, u32 * param_2 = 0, u64 param_3 = 0) __asm__("FUN_00221f00");
    void codestring(LexState* ls = 0, expdesc* e = 0, TString* s = 0) __asm__("FUN_00221f00");
    void checkname(LexState* ls = 0, expdesc* e = 0) __asm__("FUN_00221f40");
    s32 luaI_registerlocalvar(LexState* ls = 0, TString* varname = 0) __asm__("FUN_00221f80");
    void new_localvar(LexState* ls = 0, TString* name = 0, s32 n = 0) __asm__("FUN_00222020");
    void adjustlocalvars(LexState* ls = 0, s32 nvars = 0) __asm__("FUN_002220a0");
    void removevars(LexState* ls = 0, s32 tolevel = 0) __asm__("FUN_00222100");
#ifdef NON_MATCHING
    void new_localvarstr(LexState* ls = 0, const char* name = 0, s32 n = 0) __asm__("FUN_00222160");
    void create_local(LexState* ls = 0, const char* name = 0) __asm__("FUN_002221c0");
    u32 indexupvalue(FuncState* fs = 0, TString* name = 0, expdesc* v = 0) __asm__("FUN_002221f8");
    s32 searchvar(FuncState* fs = 0, TString* name = 0) __asm__("FUN_00222348");
    void markupval(FuncState* fs = 0, s32 level = 0) __asm__("FUN_002223a0");
    void singlevaraux(FuncState* fs = 0, TString* name = 0, expdesc* var = 0, s32 base = 0) __asm__("FUN_002223d8");
#else
    void new_localvarstr(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0) __asm__("FUN_00222160");
    void create_local(s32 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002221c0");
    u32 indexupvalue(s32 * param_1 = 0, u32 param_2 = 0, s32 * param_3 = 0) __asm__("FUN_002221f8");
    s32 searchvar(s32 * param_1 = 0, s32 param_2 = 0) __asm__("FUN_00222348");
    void markupval(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_002223a0");
    void singlevaraux(s64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s64 param_4 = 0) __asm__("FUN_002223d8");
#endif
#ifdef NON_MATCHING
    TString* singlevar(LexState* ls = 0, expdesc* var = 0, s32 base = 0) __asm__("FUN_002224d8");
    void adjust_assign(LexState* ls = 0, s32 nvars = 0, s32 nexps = 0, expdesc* e = 0) __asm__("FUN_00222538");
    void code_params(LexState* ls = 0, s32 nparams = 0, s32 dots = 0) __asm__("FUN_002225e8");
    void enterblock(FuncState* fs = 0, BlockCnt* bl = 0, s32 isbreakable = 0) __asm__("FUN_00222670");
    void leaveblock(FuncState* fs = 0) __asm__("FUN_00222698");
    void pushclosure(LexState* ls = 0, FuncState* func = 0, expdesc* v = 0) __asm__("FUN_00222710");
#else
    u64 singlevar(s32 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0) __asm__("FUN_002224d8");
    void adjust_assign(s32 param_1 = 0, s32 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0) __asm__("FUN_00222538");
    void code_params(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0) __asm__("FUN_002225e8");
    void enterblock(s32 param_1 = 0, u32 * param_2 = 0, u32 param_3 = 0) __asm__("FUN_00222670");
    void leaveblock(u64 param_1 = 0) __asm__("FUN_00222698");
    void pushclosure(s32 param_1 = 0, s32 * param_2 = 0, u64 param_3 = 0) __asm__("FUN_00222710");
#endif
    void TasksFn_00222838(s32 param_1 = 0, s32 * param_2 = 0) __asm__("FUN_00222838");
    void open_func(LexState* ls = 0, FuncState* fs = 0) __asm__("FUN_00222838");
    void TasksFn_002228e0(u64 param_1 = 0) __asm__("FUN_002228e0");
    void close_func(LexState* ls = 0) __asm__("FUN_002228e0");
    u32 TasksFn_00222a70(u64 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0) __asm__("FUN_00222a70");
    Proto* luaY_parser(lua_State* L = 0, ZIO* z = 0, Mbuffer* buff = 0) __asm__("FUN_00222a70");
    void TasksFn_00222b18(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00222b18");
    void luaY_field(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00222b18");
    void TasksFn_00222b80(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00222b80");
    void luaY_index(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00222b80");
    void TasksFn_00222bd8(u64 param_1 = 0, s32 param_2 = 0) __asm__("FUN_00222bd8");
    struct ConsControl;
    void recfield(LexState* ls = 0, ConsControl* cc = 0) __asm__("FUN_00222bd8");
    Proto* luaF_newproto(lua_State* L = 0) __asm__("FUN_003a6a80");
    Table* luaH_new(lua_State* L = 0, s32 narray = 0, s32 lnhash = 0) __asm__("FUN_00242da8");
    TString* luaS_newlstr(lua_State* L = 0, const char* str = 0, u64 len = 0) __asm__("FUN_002bf408");
    void luaX_setinput(lua_State* L = 0, LexState* LS = 0, ZIO* z = 0, TString* source = 0) __asm__("FUN_002f2160");
    void chunk(LexState* ls = 0) __asm__("FUN_00224ce0");
    void expr(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00223ad0");
    s32 luaK_exp2anyreg(FuncState* fs = 0, expdesc* e = 0) __asm__("FUN_003b3788");
    void luaK_exp2val(FuncState* fs = 0, expdesc* e = 0) __asm__("FUN_003b3808");
    void luaK_indexed(FuncState* fs = 0, expdesc* t = 0, expdesc* k = 0) __asm__("FUN_003b3e08");
    s32 luaK_exp2RK(FuncState* fs = 0, expdesc* e = 0) __asm__("FUN_003b3848");
    void closelistfield(FuncState* fs = 0, ConsControl* cc = 0) __asm__("FUN_00222cd8");
    void lastlistfield(FuncState* fs = 0, ConsControl* cc = 0) __asm__("FUN_00222d58");
    void listfield(LexState* ls = 0, ConsControl* cc = 0) __asm__("FUN_00222e08");
    void constructor(LexState* ls = 0, expdesc* t = 0) __asm__("FUN_00222e70");
    void parlist(LexState* ls = 0) __asm__("FUN_00223080");
    void body(LexState* ls = 0, expdesc* e = 0, s32 needself = 0, s32 line = 0) __asm__("FUN_00223168");
    s32 explist1(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00223228");
    void funcargs(LexState* ls = 0, expdesc* f = 0) __asm__("FUN_002232a0");
    void prefixexp(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00223440");
    void primaryexp(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_002234f8");
    void simpleexp(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00223660");
    UnOpr getunopr(s32 op = 0) __asm__("FUN_002237b8");
    BinOpr getbinopr(s32 op = 0) __asm__("FUN_002237e8");
    BinOpr subexpr(LexState* ls = 0, expdesc* v = 0, s32 limit = 0) __asm__("FUN_00223950");
    s32 block_follow(s32 token = 0) __asm__("FUN_00223af0");
    void block(LexState* ls = 0) __asm__("FUN_00223b40");
    struct LHS_assign;
    void check_conflict(LexState* ls = 0, LHS_assign* lh = 0, expdesc* v = 0) __asm__("FUN_00223b90");
    void assignment(LexState* ls = 0, LHS_assign* lh = 0, s32 nvars = 0) __asm__("FUN_00223c38");
    void cond(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00223da0");
    void whilestat(LexState* ls = 0, s32 line = 0) __asm__("FUN_00223e00");
    void repeatstat(LexState* ls = 0, s32 line = 0) __asm__("FUN_00224010");
    s32 exp1(LexState* ls = 0) __asm__("FUN_002240b8");
    void forbody(LexState* ls = 0, s32 base = 0, s32 line = 0, s32 nvars = 0, s32 isnum = 0) __asm__("FUN_002240f8");
    void fornum(LexState* ls = 0, TString* varname = 0, s32 line = 0) __asm__("FUN_00224220");
    void forlist(LexState* ls = 0, TString* indexname = 0) __asm__("FUN_00224350");
    void forstat(LexState* ls = 0, s32 line = 0) __asm__("FUN_00224478");
    void test_then_block(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00224560");
    void ifstat(LexState* ls = 0, s32 line = 0) __asm__("FUN_002245b0");
    void localfunc(LexState* ls = 0) __asm__("FUN_002246d8");
    void localstat(LexState* ls = 0) __asm__("FUN_002247a0");
    u8 funcname(LexState* ls = 0, expdesc* v = 0) __asm__("FUN_00224840");
    void funcstat(LexState* ls = 0, s32 line = 0) __asm__("FUN_002248d8");
    void exprstat(LexState* ls = 0) __asm__("FUN_00224950");
    void retstat(LexState* ls = 0) __asm__("FUN_002249c8");
    void breakstat(LexState* ls = 0) __asm__("FUN_00224ad0");
    s32 TasksFn_00223228(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00223228");
    void TasksFn_002232a0(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002232a0");
    void TasksFn_00223440(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00223440");
    void TasksFn_002234f8(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002234f8");
    void TasksFn_00223660(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00223660");
    u32 TasksFn_002237b8(s32 param_1 = 0) __asm__("FUN_002237b8");
    u32 TasksFn_002237e8(s32 param_1 = 0) __asm__("FUN_002237e8");
    s64 TasksFn_00223950(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0) __asm__("FUN_00223950");
    void TasksFn_00223ad0(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00223ad0");
    u32 TasksFn_00223af0(s32 param_1 = 0) __asm__("FUN_00223af0");
    void TasksFn_00223b40(u64 param_1 = 0) __asm__("FUN_00223b40");
    void TasksFn_00223b90(s32 param_1 = 0, u32 * param_2 = 0, s32 param_3 = 0) __asm__("FUN_00223b90");
    void TasksFn_00223c38(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0) __asm__("FUN_00223c38");
    void TasksFn_00223da0(s32 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00223da0");
    void TasksFn_00223e00(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00223e00");
    void TasksFn_00224010(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224010");
    u32 TasksFn_002240b8(u8 * param_1 = 0) __asm__("FUN_002240b8");
    void TasksFn_002240f8(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, s64 param_5 = 0) __asm__("FUN_002240f8");
    void TasksFn_00224220(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0) __asm__("FUN_00224220");
    void TasksFn_00224350(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224350");
    void TasksFn_00224478(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224478");
    void TasksFn_00224560(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224560");
    void TasksFn_002245b0(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002245b0");
    void TasksFn_002246d8(u64 param_1 = 0) __asm__("FUN_002246d8");
    void TasksFn_002247a0(u64 param_1 = 0) __asm__("FUN_002247a0");
    u8 TasksFn_00224840(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224840");
    void TasksFn_002248d8(u64 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002248d8");
    void TasksFn_00224950(u64 param_1 = 0) __asm__("FUN_00224950");
    void TasksFn_002249c8(u64 param_1 = 0) __asm__("FUN_002249c8");
    void TasksFn_00224ad0(u64 param_1 = 0) __asm__("FUN_00224ad0");
    u32 statement(LexState* ls = 0) __asm__("FUN_00224b90");
    void TasksFn_00224d80(s32 param_1 = 0, u32 param_2 = 0) __asm__("FUN_00224d80");
    s32 TasksFn_00224d90(s32 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224d90");
    s32 CAnimManager_GetAnimationBlockIndex(s32 param_1 = 0, u64 param_2 = 0) __asm__("FUN_00224e48");
    s32 TasksFn_00224ea0(s32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0) __asm__("FUN_00224ea0");
    s32 TasksFn_00224f48(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_00224f48");
    u64 TasksFn_00224f60(s32 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0) __asm__("FUN_00224f60");
    u64 TasksFn_00224f98(s32 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0) __asm__("FUN_00224f98");
    u64 CAnimManager_AddAnimation(u64 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0) __asm__("FUN_00224fd0");
    u64 TasksFn_002250a0(u64 param_1 = 0, s32 param_2 = 0, s64 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0) __asm__("FUN_002250a0");
    u64 CAnimManager_BlendAnimation(f32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0, s16 param_5 = 0) __asm__("FUN_00225148");
    void TasksFn_00225378(u64 param_1 = 0) __asm__("FUN_00225378");
    void TasksFn_00225610(u64 param_1 = 0, s64 param_2 = 0) __asm__("FUN_00225610");
    void TasksFn_00225888(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_00225888");
    void TasksFn_002258b8(s32 param_1 = 0, u64 param_2 = 0) __asm__("FUN_002258b8");
    void TasksFn_00225910(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_00225910");
    u16 TasksFn_00225940(s32 param_1 = 0, s32 param_2 = 0) __asm__("FUN_00225940");
    u32 ClumpHasAnimAssociation(void* manager = 0, void* clump = 0, s16 animId = 0) __asm__("FUN_00225978");
    void CAnimManager_LoadAnimBlock(CAnimManager* manager = 0, s32 blockIndex = 0, CAnimBlendHierarchy** hierarchies = 0, void* buffer = 0) __asm__("FUN_002259a8");
    f32 GetRopeNodeSpacing(s32 param_1 = 0) __asm__("FUN_00225af0");
    f32 GetRopeNodeSpacing(s32 ropeType = 0) __asm__("FUN_00225af0");
    void CRopes_Init(void) __asm__("FUN_00225b08");
    void CRopes_Update(void) __asm__("FUN_00225b38");
    void TasksFn_00225b90(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00225b90");
    void CRopes_Render(void) __asm__("FUN_00225b90");
    CRope* CRopes_FindRopeById(u32 id = 0) __asm__("FUN_00225be8");
    u32 CRopes_RegisterRope(u32 id = 0, u32 ropeType = 0, const CVectorPad* pos = 0, u32 unk = 0, s64 setUpdateTimer = 0) __asm__("FUN_00225c20");
    void CRopes_SetSpeedOfTopNode(u32 id = 0, const CVectorPad* speed = 0) __asm__("FUN_00225e70");
    u32 CRopes_FindCoorsAlongRope(f32 t = 0, u32 id = 0, CVectorPad* coors = 0) __asm__("FUN_00225ed0");
    CRope* CRope_ClearEntityRefs(CRope* rope = 0) __asm__("FUN_00226000");
    void CRope_Update(CRope* rope = 0) __asm__("FUN_00226060");
    void CRope_UpdateAttachedEntities(CRope* rope = 0) __asm__("FUN_00226360");
    void CRope_AttachToVehicle(CRope* rope = 0) __asm__("FUN_00227008");
    void CRope_Render(CRope* rope = 0) __asm__("FUN_00227348");
    u32 CRopes_CreateRopeWithSwatComingDown(CVectorPad* pos = 0) __asm__("FUN_00227448");
    void CRope_CreateVisualObject(CRope* rope = 0) __asm__("FUN_00227560");
    void CRope_Init(CRope* rope = 0) __asm__("FUN_002276a8");
    void CRope_Destroy(CRope* rope = 0) __asm__("FUN_00227700");
    void CRope_ReleaseSecondaryEntity(CRope* rope = 0) __asm__("FUN_00227770");
    f32 GetEntityModelBoundMaxZ(CEntity* entity = 0) __asm__("FUN_002277d8");
    f32 GetEntityModelBoundMinZ(CEntity* entity = 0) __asm__("FUN_00227800");
    u32 CRope_ConstrainToTarget(CRope* rope = 0, const CVectorPad* target = 0, CVectorPad* outPos = 0) __asm__("FUN_00227828");
    void CRope_AttachNearbyObject(CRope* rope = 0) __asm__("FUN_00227e80");
    void CRopes_ClearAllEntityRefs(s64 enabled = 0, s64 eventId = 0) __asm__("FUN_00228328");
#ifndef NON_MATCHING
    void TasksFn_00227770(s32 param_1 = 0) __asm__("FUN_00227770");
    f32 TasksFn_002277d8(s32 param_1 = 0) __asm__("FUN_002277d8");
    f32 TasksFn_00227800(s32 param_1 = 0) __asm__("FUN_00227800");
    u32 TasksFn_00227828(u32 * param_1 = 0, f32 * param_2 = 0, f32 * param_3 = 0) __asm__("FUN_00227828");
    void TasksFn_00227e80(u32 * param_1 = 0) __asm__("FUN_00227e80");
    void CRopes_ClearAllEntityRefs(s64 param_1 = 0, s64 param_2 = 0) __asm__("FUN_00228328");
#endif
    void TasksFn_00228388(u64 _a0 = 0, u64 _a1 = 0) __asm__("FUN_00228388");
    ScriptEffectList* ScriptEffectList_Init(ScriptEffectList* list = 0) __asm__("FUN_002283a8");
    u16 ScriptEffectList_Add(ScriptEffectList* list = 0, const CVectorPad* pos = 0, const CVectorPad* target = 0, u32 color = 0, f32 size = 0.0f) __asm__("FUN_002283c8");
    void ScriptEffectList_Remove(ScriptEffectList* list = 0, u16 id = 0) __asm__("FUN_002285a8");
    ScriptEffectEntry* ScriptEffectEntry_Init(ScriptEffectEntry* entry = 0, u16 id = 0, const CVectorPad* pos = 0, const CVectorPad* target = 0, f32 size = 0.0f, u32 color = 0) __asm__("FUN_00228648");
}

#ifdef NON_MATCHING
struct TaskAnimHierarchy {
  u8 pad_00[0x20];
  f32 totalTime;
};

struct TaskAnimAssoc {
  u8 pad_00[0x08];
  u32 flags;
  u8 pad_0C[0x14];
  TaskAnimHierarchy* hierarchy;
  f32 currentTime;
  u8 pad_28[0x04];
  u32 blendDelta;
  s16 animId;
  s16 animGroupId;
};

struct TaskPedVehicle {
  f32 matrix[16];
  u8 pad_40[0x1C];
  u8* vtable;
  u8 pad_60[0x200];
  u64 flags;
  u8 pad_268[0xEC];
  s32 vehicleType;
  u8 pad_358[0x2C];
  struct TaskPed* driver;
};

struct TaskPedWeapon {
  u8 pad_00[0x04];
  s32 weaponType;
  u8 pad_08[0x14];
};

struct TaskWeaponInfo {
  u8 pad_00[0x30];
  f32 fireOffset[4];
};

struct TaskPedBoneInfo {
  u8 pad_00[0x14];
  u32 handBoneId;
};

struct TaskMatrixEntity {
  f32 matrix[16];
};

struct TaskPathNode {
  s16 x;
  s16 y;
  s8 z;
};

struct TaskPedState860 {
  u32 data00[4];
  void* refEntity10;
  u32 data14[7];
  u64 flags30;
};

struct TaskPed {
  f32 matrix[16];
  u8 pad_40[0x08];
  u64 pathFlags48;
  u32 assocGroupId;
  u8 pad_54[0x08];
  u8* vtable;
  u8 pad_60[0x150];
  f32 targetOffset[4];
  TaskMatrixEntity* targetEntity;
  u8 pad_1C4[0x04];
  u64 stateFlags1C8;
  u64 stateFlags1D0;
  u64 flags;
  u8 pad_1E0[0xE0];
  TaskPedBoneInfo* handBoneInfo;
  u8 pad_2C4[0x10];
  TaskPedBoneInfo* boneInfo;
  u8 pad_2D8[0x34];
  TaskAnimAssoc* currentAnimAssoc;
  s32 currentAnimId;
  s32 currentAnimGroupId;
  u8 pad_318[0x44];
  u32 flags35C;
  u8 taskState360[0x18];
  u8 taskRadius378;
  u8 taskRadiusMax379;
  u8 pad_37A;
  s8 moveSpeedTier;
  u8 pad_37C[0x08];
  u32 taskFlags384;
  s16 pathNodeCount;
  s16 pathNodeIndex;
  TaskPathNode* pathNodes[8];
  TaskMatrixEntity* refEntity3AC;
  u8 pad_3B0[0x54];
  s32 taskValue404;
  s32 taskValue408;
  u8 pad_40C[0x04];
  f32 taskPos410[4];
  u8 pad_420[0x10];
  f32 taskRadius430;
  u8 pad_434[0x0C];
  f32 moveTargetPos[4];
  TaskMatrixEntity* moveTargetEntity;
  f32 fleePos[2];
  TaskMatrixEntity* secondaryTargetEntity;
  f32 eventOrThreat[2];
  union {
    TaskMatrixEntity* lookTargetEntity;
    TaskMatrixEntity* threatEntity;
  };
  u32 pathNodeTimer;
  void* taskRefEntity470;
  u8 pad_474[0x0C];
  TaskPedVehicle* vehicle;
  void* refEntity484;
  u8 pad_488[0xC8];
  s32 pedType550;
  u8 pad_554[0x20];
  TaskPedWeapon weapons[1];
  u8 pad_590[0x140];
  u32 driveByWaitTimer;
  u32 driveByFireTimer;
  u8 pad_6D8[0x20];
  TaskPed* nearbyPeds[32];
  u8 pad_778[0x02];
  s16 nearbyPedCount;
  u8 pad_77C[0x0D];
  s8 activeWeaponSlot;
  u8 pad_78A[0x36];
  u32 safePos7C0[4];
  u32 safePos7D0[4];
  u8 pad_7E0[0x30];
  f32 moveSpeedRatio;
  u8 pad_814[0x0C];
  TaskPed* targetPed820;
  u8 pad_824[0x34];
  s32 field858;
  u8 pad_85C[0x04];
  TaskPedState860 state860;
  u8 pad_898[0x08];
  u32 taskValue8A0;
  s32 taskSubState8A4;
  u8 pad_8A8[0x1C];
  s32 taskState8C4;
  u32 m_nLastPedState;
  u8 pad_8CC[0x28];
  s32 taskState8F4;
};

void SwimClimbFinishCB(TaskAnimAssoc* assoc, TaskPed* ped) {
  if ((ped->flags & 1) == 0) {
    return;
  }

  if (IsPedPlayer((u64)ped) != 0) {
    CPed_ClearLookFlag((u64)ped);
    u64 arg = TasksFn_0023ac08((u64)ped);
    TasksFn_001d0198((u64)ped, arg, 0);
  }

  s16 animId = assoc->animId;
  u64 targetId = 0;
  bool blendAnim = false;
  if (animId == 0xeb) {
    targetId = 0xec;
    blendAnim = true;
  } else if (animId == 0xf2) {
    targetId = 0xf3;
    blendAnim = true;
  }

  if (blendAnim) {
    TaskAnimAssoc* nextAssoc = (TaskAnimAssoc*)CPed_BlendAnimation(4.0f, (u64)ped, ped->assocGroupId, 0x3b, targetId);
    CAnimBlendAssociation_SetCurrentTime(nextAssoc->hierarchy->totalTime * 0.5f, (u64)nextAssoc);
    nextAssoc->blendDelta = 0;
    return;
  }

  TaskAnimAssoc* nextAssoc = NULL;
  if (animId == 0xee || animId == 0xf0) {
    nextAssoc = (TaskAnimAssoc*)CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xed);
    animId = assoc->animId;
  }
  if (animId == 0xef || animId == 0xf1) {
    nextAssoc = (TaskAnimAssoc*)CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xec);
    animId = assoc->animId;
  }
  if (animId == 0xf5 || animId == 0xf7) {
    nextAssoc = (TaskAnimAssoc*)CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xf4);
    animId = assoc->animId;
  }
  if (animId == 0xf6 || animId == 0xf8) {
    nextAssoc = (TaskAnimAssoc*)CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xf3);
  }

  if (nextAssoc != NULL) {
    nextAssoc->blendDelta = 0;
  }
  assoc->currentTime = -1000.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002161f8);
#endif
#ifdef NON_MATCHING
void ProcessPedVehicleDriveBy(TaskPed* ped) {
  TaskPedVehicle* vehicle = ped->vehicle;
  if (vehicle != NULL && vehicle->vehicleType == 1) {
    return;
  }

  u64 canDriveBy = (ped->flags >> 3) & 1;
  if (vehicle != NULL) {
    if ((vehicle->flags & 0x1000000000000ULL) != 0) {
      canDriveBy = 0;
    }
    if (IsVehicleDriver((s32)vehicle, (u64)ped) != 0) {
      canDriveBy = 0;
    }
  }

  bool validWeapon = false;
  TaskPedWeapon* weapon = &ped->weapons[ped->activeWeaponSlot];
  if (weapon != NULL) {
    s32 weaponType = weapon->weaponType;
    if (weaponType != 0x18 && weaponType != 0x19 && weaponType != 0x1a && weaponType != 0x1b) {
      canDriveBy = 0;
    } else {
      validWeapon = true;
    }
  }
  if (!validWeapon) {
    canDriveBy = 0;
  }

  TasksFn_001effb0((u64)ped);
  if (GetThreatEntity(ped) == 0) {
    canDriveBy = 0;
  }

  if (canDriveBy == 0) {
    if ((ped->flags & 1) != 0) {
      StopPedDriveBy(ped);
    }
    return;
  }

  if ((ped->flags & 1) == 0) {
    StartPedDriveBy(ped);
  }

  vehicle = ped->vehicle;
  if (vehicle->vehicleType == 6) {
    s32 animData = GetThreatEntity(ped);
    UpdatePedBikeDriveByAim(ped, (f32*)(animData + 0x30));
  } else if (vehicle->vehicleType == 9) {
    s32 animData = GetThreatEntity(ped);
    UpdatePedBoatDriveByAim(ped, (f32*)(animData + 0x30));
  } else {
    s32 animData = GetThreatEntity(ped);
    UpdatePedCarDriveByAim(ped, (f32*)(animData + 0x30));
  }

  if (IsPedPlayer((u64)ped) == 0) {
    FirePedDriveByWeapon(ped);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002163b8);
#endif
#ifdef NON_MATCHING
void StopPedTaskAnims(TaskPed* ped) {
  s32 animIds[19];
  const s32* src = (const s32*)gTasks_004ABFD0;
  for (s32 i = 0; i < 19; i++) {
    animIds[i] = src[i];
  }

  for (s32 i = 0; animIds[i] != 0xad; i++) {
    u64 assoc = CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, animIds[i]);
    if (assoc != 0) {
      TasksFn_0018ed00(assoc);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216560);
#endif
#ifdef NON_MATCHING
u32 UpdatePedDriveByBurstTimer(TaskPed* ped) {
  if (ped->driveByFireTimer != 0) {
    if (ped->driveByFireTimer < m_snTimeInMilliseconds) {
      TasksFn_00203a98((u64)ped, 500);
      ped->driveByFireTimer = 0;
    }
    return 1;
  }

  if (ped->driveByWaitTimer == 0) {
    u32 r = GetRandomNumber();
    s64 mod = TasksFn_00443bc8(r, 2);
    if ((mod << 1) >> 32 == 0) {
      ped->driveByFireTimer = 1;
    } else {
      ped->driveByWaitTimer = 1;
    }
    return 0;
  }

  if (m_snTimeInMilliseconds <= ped->driveByWaitTimer) {
    return 0;
  }

  u32 r = GetRandomNumber();
  s64 mod = TasksFn_00443bc8(r, 500);
  TasksFn_00203ba0((u64)ped, (s32)((u64)(mod << 1) >> 32) + 500);
  ped->driveByWaitTimer = 0;
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216690);
#endif
#ifdef NON_MATCHING
void FirePedDriveByWeapon(TaskPed* ped) {
  TaskAnimAssoc* assoc = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xeb);
  if (assoc != NULL && (assoc->flags & 1) != 0) {
    return;
  }

  assoc = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xf2);
  if (assoc != NULL && (assoc->flags & 1) != 0) {
    return;
  }

  u32 shouldFire = UpdatePedDriveByBurstTimer(ped);
  TaskPedWeapon* weapon = &ped->weapons[ped->activeWeaponSlot];
  TaskWeaponInfo* weaponInfo = (TaskWeaponInfo*)GetWeaponInfoForType(weapon->weaponType);
  if (weaponInfo == NULL) {
    return;
  }

  u64 target = GetThreatEntity(ped);
  if (target == 0) {
    return;
  }

  f32 muzzlePos[4];
  muzzlePos[0] = weaponInfo->fireOffset[0];
  muzzlePos[1] = weaponInfo->fireOffset[1];
  muzzlePos[2] = weaponInfo->fireOffset[2];
  muzzlePos[3] = weaponInfo->fireOffset[3];

  u64 clump = GetAnimHierarchyFromSkinClump(ped->assocGroupId);
  s32 boneIdx = RpHAnimIDGetIndex(clump, ped->boneInfo->handBoneId);
  s32 matrices = RpHAnimHierarchyGetMatrixArray(clump);

  typedef u64 (*SetTargetFn)(TaskPed*, u64);
  SetTargetFn setTarget = *(SetTargetFn*)(ped->vtable + 0x7c);
  setTarget(ped, GetThreatEntity(ped));
  if (shouldFire != 0) {
    TransformPoints4f(muzzlePos, muzzlePos, 1, matrices + boneIdx * 0x40);
    TasksFn_002c0f98((u64)weapon, (u64)ped, muzzlePos);
  }
  setTarget(ped, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216768);
#endif
#ifdef NON_MATCHING
void FirePedDriveByWeaponAtTarget(TaskPed* ped, u64 target) {
  u32 shouldFire = UpdatePedDriveByBurstTimer(ped);
  TaskPedWeapon* weapon = &ped->weapons[ped->activeWeaponSlot];
  TaskWeaponInfo* weaponInfo = (TaskWeaponInfo*)GetWeaponInfoForType(weapon->weaponType);
  if (weaponInfo == NULL) {
    return;
  }

  f32 muzzlePos[4];
  muzzlePos[0] = weaponInfo->fireOffset[0];
  muzzlePos[1] = weaponInfo->fireOffset[1];
  muzzlePos[2] = weaponInfo->fireOffset[2];
  muzzlePos[3] = weaponInfo->fireOffset[3];

  u64 clump = GetAnimHierarchyFromSkinClump(ped->assocGroupId);
  s32 boneIdx = RpHAnimIDGetIndex(clump, ped->boneInfo->handBoneId);
  s32 matrices = RpHAnimHierarchyGetMatrixArray(clump);

  typedef u64 (*SetTargetFn)(TaskPed*, u64);
  SetTargetFn setTarget = *(SetTargetFn*)(ped->vtable + 0x7c);
  setTarget(ped, target);
  if (shouldFire != 0) {
    TransformPoints4f(muzzlePos, muzzlePos, 1, matrices + boneIdx * 0x40);
    TasksFn_002c0f98((u64)weapon, (u64)ped, muzzlePos);
  }
  setTarget(ped, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002168e8);
#endif
#ifdef NON_MATCHING
void StartPedDriveBy(TaskPed* ped) {
  CPed_SetVehicleAnim(ped, NULL);

  TaskPedVehicle* vehicle = ped->vehicle;
  s32 vehicleType = vehicle->vehicleType;
  if (vehicleType == 9) {
    TasksFn_00178770(ped->assocGroupId, 0);
    TaskAnimAssoc* assoc = (TaskAnimAssoc*)CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xf9);
    if (assoc != NULL) {
      assoc->flags &= ~1u;
    }
  } else if (vehicleType != 6) {
    s64 seat1Ped = CVehicle_GetPassenger((s32)vehicle, 1);
    bool isRightSide = (seat1Ped == (s64)(u64)ped);
    if (!isRightSide) {
      s64 seat3Ped = CVehicle_GetPassenger((s32)vehicle, 3);
      isRightSide = (seat3Ped == (s64)(u64)ped);
    }

    u64 animAssoc;
    if (isRightSide) {
      ped->stateFlags1D0 |= 0x8000000000000000ULL;
      animAssoc = CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xf2);
    } else {
      ped->stateFlags1D0 &= 0x7fffffffffffffffULL;
      animAssoc = CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, 0xeb);
    }
    CAnimBlendAssociation_SetFinishCallback(animAssoc, 0x2161f8, (u64)ped);
  }

  u64 flags = ped->flags | 1;
  ped->flags = flags;
  if ((s64)ped->stateFlags1D0 < 0) {
    flags |= 3;
  } else {
    flags = (flags & ~2ULL) | 1;
  }
  ped->flags = flags;
  ped->driveByFireTimer = 0;
  ped->driveByWaitTimer = 0;
  ped->flags |= 4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216a10);
#endif
#ifdef NON_MATCHING
void UpdatePedCarDriveByAim(TaskPed* ped, f32* targetPos) {
  f32 targetX = targetPos[0];
  f32 targetY = targetPos[1];
  f32 targetZ = targetPos[2];

  TaskAnimAssoc* enterAssoc = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xeb);
  if (enterAssoc != NULL && (enterAssoc->flags & 1) != 0) {
    return;
  }

  const f32* m = ped->vehicle->matrix;
  f32 dx = targetX - m[12];
  f32 dy = targetY - m[13];
  f32 dz = targetZ - m[14];
  f32 localX = m[0] * dx + m[1] * dy + m[2] * dz;
  f32 localY = m[4] * dx + m[5] * dy + m[6] * dz;
  f32 localZ = m[8] * dx + m[9] * dy + m[10] * dz;

  f32 lenSq = localX * localX + localY * localY + localZ * localZ;
  if (lenSq <= 0.0f) {
    localX = 1.0f;
  } else {
    f32 invLen = 1.0f / sqrtf(lenSq);
    localX *= invLen;
    localY *= invLen;
    localZ *= invLen;
  }

  f32 forwardDot = localY;
  u64 isLeft = (localX < 0.0f) ? 1ULL : 0ULL;
  u64 isForward = (0.0f <= forwardDot) ? 1ULL : 0ULL;
  s64 transitionAnimId = 2;

  bool isRightSide = ((s64)ped->stateFlags1D0 < 0);
  bool aimLeft = ((ped->flags & 2) == 0);
  bool needUpdateCurrent = false;

  if (isRightSide) {
    if (aimLeft) {
      if (isLeft == 1) {
        transitionAnimId = isForward ? 0xf8 : 0xf6;
      } else {
        needUpdateCurrent = true;
      }
    } else {
      if (isLeft == 0) {
        transitionAnimId = isForward ? 0xf7 : 0xf5;
      } else {
        needUpdateCurrent = true;
      }
    }
  } else {
    if (aimLeft) {
      if (isLeft == 1) {
        transitionAnimId = isForward ? 0xf0 : 0xee;
      } else {
        needUpdateCurrent = true;
      }
    } else {
      if (isLeft == 0) {
        transitionAnimId = isForward ? 0xf1 : 0xef;
      } else {
        needUpdateCurrent = true;
      }
    }
  }

  if (needUpdateCurrent) {
    u64 currentAnimId;
    if (isRightSide) {
      currentAnimId = aimLeft ? 0xf4 : 0xf3;
    } else {
      currentAnimId = aimLeft ? 0xec : 0xed;
    }
    TaskAnimAssoc* aimAssoc = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, currentAnimId);
    if (aimAssoc != NULL) {
      f32 minDot = aimLeft ? -1.4f : -1.2f;
      f32 maxDot = aimLeft ? 1.1f : 1.2f;
      f32 clamped = forwardDot;
      if (clamped < minDot) {
        clamped = minDot;
      } else if (clamped >= maxDot) {
        clamped = maxDot;
      }
      f32 progress = 1.0f - (clamped - minDot) / (maxDot - minDot);
      CAnimBlendAssociation_SetCurrentTime(aimAssoc->hierarchy->totalTime * progress, (u64)aimAssoc);
    }
  }

  if (transitionAnimId != 2) {
    TaskAnimAssoc* existing = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, transitionAnimId);
    if (existing == NULL) {
      ped->flags35C &= ~4u;
      CPed_ClearLookFlag((u64)ped);
      CPed_ClearAimFlag((u64)ped);
      TasksFn_00178770(ped->assocGroupId, 0);
      TaskAnimAssoc* newAssoc = (TaskAnimAssoc*)CPed_AddAnimation((u64)ped, ped->assocGroupId, 0x3b, transitionAnimId);
      newAssoc->blendDelta = 0x3f19999a;
      CAnimBlendAssociation_SetFinishCallback((u64)newAssoc, 0x2161f8, (u64)ped);
    }
  }

  ped->flags = (ped->flags & ~6ULL) | (isLeft << 1) | (isForward << 2);
  ped->stateFlags1C8 &= ~0x100ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00216b60);
#endif
#ifdef NON_MATCHING
void UpdatePedBikeDriveByAim(TaskPed* ped, f32* targetPos) {
  f32 targetX = targetPos[0];
  f32 targetY = targetPos[1];
  f32 targetZ = targetPos[2];

  TaskPedVehicle* vehicle = ped->vehicle;
  const f32* m = vehicle->matrix;
  f32 dx = targetX - m[12];
  f32 dy = targetY - m[13];
  f32 dz = targetZ - m[14];
  f32 localX = m[0] * dx + m[1] * dy + m[2] * dz;
  f32 localY = m[4] * dx + m[5] * dy + m[6] * dz;
  f32 localZ = m[8] * dx + m[9] * dy + m[10] * dz;

  f32 lenSq = localX * localX + localY * localY + localZ * localZ;
  if (lenSq <= 0.0f) {
    localX = 1.0f;
  } else {
    f32 invLen = 1.0f / sqrtf(lenSq);
    localX *= invLen;
    localY *= invLen;
    localZ *= invLen;
  }

  u64 animId;
  if (localY < 0.5f) {
    animId = (localX < 0.0f) ? 0xc9 : 0xca;
  } else {
    animId = 0xcb;
  }

  TaskAnimAssoc* assoc = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, animId);
  if (assoc == NULL || assoc->currentTime < 0.0f) {
    typedef u64 (*GetAnimGroupFn)(TaskPedVehicle*);
    GetAnimGroupFn getAnimGroup = *(GetAnimGroupFn*)(vehicle->vtable + 0xc0);
    u64 animGroup = getAnimGroup(vehicle);
    CPed_BlendAnimation(8.0f, (u64)ped, ped->assocGroupId, animGroup, animId);
  }

  ped->stateFlags1C8 |= 0x100ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217188);
#endif
#ifdef NON_MATCHING
void UpdatePedBoatDriveByAim(TaskPed* ped, f32* targetPos) {
  f32 targetX = targetPos[0];
  f32 targetY = targetPos[1];
  f32 targetZ = targetPos[2];

  const f32* m = ped->vehicle->matrix;
  f32 dx = targetX - m[12];
  f32 dy = targetY - m[13];
  f32 dz = targetZ - m[14];
  f32 localX = m[0] * dx + m[1] * dy + m[2] * dz;
  f32 localY = m[4] * dx + m[5] * dy + m[6] * dz;
  f32 localZ = m[8] * dx + m[9] * dy + m[10] * dz;

  f32 lenSq = localX * localX + localY * localY + localZ * localZ;
  if (lenSq <= 0.0f) {
    localX = 1.0f;
  } else {
    f32 invLen = 1.0f / sqrtf(lenSq);
    localX *= invLen;
    localY *= invLen;
    localZ *= invLen;
  }

  TaskAnimAssoc* assoc = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xf9);
  if (assoc != NULL && (assoc->flags & 1) == 0 && localY <= 0.0f) {
    CAnimBlendAssociation_SetCurrentTime((localX + 1.0f) * 0.5f * assoc->hierarchy->totalTime, (u64)assoc);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002175e8);
#endif
#ifdef NON_MATCHING
void StopPedDriveBy(TaskPed* ped) {
  TaskPedVehicle* vehicle = ped->vehicle;
  s32 vehicleType = vehicle->vehicleType;
  if (vehicleType != 9) {
    if (vehicleType == 6) {
      TaskAnimAssoc* assocCB = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xcb);
      TaskAnimAssoc* assocC9 = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xc9);
      TaskAnimAssoc* assocCA = (TaskAnimAssoc*)CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, 0xca);
      if (assocCB != NULL) {
        assocCB->currentTime = -1000.0f;
      }
      if (assocC9 != NULL) {
        assocC9->currentTime = -1000.0f;
      }
      if (assocCA != NULL) {
        assocCA->currentTime = -1000.0f;
      }
      vehicle = ped->vehicle;
      typedef u64 (*GetAnimGroupFn)(TaskPedVehicle*);
      GetAnimGroupFn getAnimGroup = *(GetAnimGroupFn*)(vehicle->vtable + 0xc0);
      u64 animGroup = getAnimGroup(vehicle);
      CPed_BlendAnimation(1.0f, (u64)ped, ped->assocGroupId, animGroup, 0xcc);
    } else {
      CPed_BlendAnimation(4.0f, (u64)ped, ped->assocGroupId, 0, 99);
    }
  }

  ped->flags &= ~1ULL;
  ped->stateFlags1C8 &= ~0x100ULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217950);
#endif
#ifdef NON_MATCHING
u32 CanPedDriveBy(TaskPed* ped) {
  TaskPedVehicle* vehicle = ped->vehicle;
  if (vehicle != NULL && (vehicle->flags & 0x1000000000000ULL) != 0) {
    return 0;
  }

  if ((ped->flags & 8) == 0 || ped->vehicle == NULL) {
    return 0;
  }

  return (TasksFn_003e9418((u64)ped->vehicle, (u64)ped) != 0) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217a88);
#endif
#ifdef NON_MATCHING
void UpdatePedDriveByTarget(TaskPed* ped, TaskMatrixEntity* target, s64 hasTarget)
{
  if ((ped->flags & 0x100000000ULL) == 0) {
    TasksFn_00178750(ped->assocGroupId);
    if (gAnimManager == 0) {
      CAnimManager_Alloc();
    }
    u64 animAssoc = CAnimManager_AddAnimation(gAnimManager, ped->assocGroupId, 0x59, 0x19e);
    CPed_SetVehicleAnim(ped, (TaskAnimAssoc*)animAssoc);
    ped->flags |= 0x100000000ULL;
  }

  if (hasTarget == 0) {
    TaskAnimAssoc* curAssoc = (TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped);
    if (curAssoc != NULL && ((TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped))->animId == 0x19d) {
      TaskAnimAssoc* prevAssoc = (TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped);
      prevAssoc->currentTime = -1000.0f;
      if (gAnimManager == 0) {
        CAnimManager_Alloc(0);
      }
      u64 idleAssoc = CAnimManager_BlendAnimation(1.0f, gAnimManager, ped->assocGroupId, 0x59, 0x19e);
      CPed_SetVehicleAnim(ped, (TaskAnimAssoc*)idleAssoc);
    }
    return;
  }

  if (target == NULL) {
    return;
  }

  f32 dirX = target->matrix[12] - ped->matrix[12];
  f32 dirY = target->matrix[13] - ped->matrix[13];
  f32 dirZ = target->matrix[14] - ped->matrix[14];
  f32 lenSq = dirX * dirX + dirY * dirY + dirZ * dirZ;
  if (lenSq <= 0.0f) {
    dirX = 1.0f;
  } else {
    f32 invLen = 1.0f / sqrtf(lenSq);
    dirX *= invLen;
    dirY *= invLen;
  }

  TaskAnimAssoc* curAssoc = (TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped);
  if (curAssoc != NULL && ((TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped))->animId == 0x19e) {
    TaskAnimAssoc* idleAssoc = (TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped);
    idleAssoc->currentTime = -1000.0f;
  }

  if (gAnimManager == 0) {
    CAnimManager_Alloc();
  }
  u64 aimAssoc = CAnimManager_BlendAnimation(1.0f, gAnimManager, ped->assocGroupId, 0x59, 0x19d);
  CPed_SetVehicleAnim(ped, (TaskAnimAssoc*)aimAssoc);

  curAssoc = (TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped);
  if (curAssoc != NULL) {
    f32 rightX = ped->matrix[0];
    f32 rightY = ped->matrix[1];
    f32 rightZ = ped->matrix[2];
    f32 totalTime = ((TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped))->hierarchy->totalTime;
    f32 curTime = ((TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped))->currentTime;
    u64 animHandle = CPed_GetVehicleAnim((s32)ped);
    f32 targetDot = dirX * rightX + dirY * rightY + dirZ * 0.0f + 1.0f;
    f32 desiredTime = (targetDot * 0.5f) * totalTime;
    CAnimBlendAssociation_SetCurrentTime(curTime + (desiredTime - curTime) * 0.1f, animHandle);
    TaskAnimAssoc* updatedAssoc = (TaskAnimAssoc*)CPed_GetVehicleAnim((s32)ped);
    updatedAssoc->flags &= ~1u;
  }

  if (dirX * ped->matrix[4] + dirY * ped->matrix[5] + ped->matrix[6] * 0.0f > 0.0f) {
    FirePedDriveByWeaponAtTarget(ped, (u64)target);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217af8);
#endif
#ifdef NON_MATCHING
f32* GetTaskTargetWorldPos(f32* outPos, TaskPed* ped)
{
  TaskMatrixEntity* targetEntity = ped->targetEntity;
  if (targetEntity == NULL) {
    outPos[0] = ped->targetOffset[0];
    outPos[1] = ped->targetOffset[1];
    outPos[2] = ped->targetOffset[2];
    outPos[3] = ped->targetOffset[3];
    return outPos;
  }

  const f32* m = targetEntity->matrix;
  f32 ox = ped->targetOffset[0];
  f32 oy = ped->targetOffset[1];
  f32 oz = ped->targetOffset[2];
  outPos[0] = m[0] * ox + m[4] * oy + m[8] * oz + m[12];
  outPos[1] = m[1] * ox + m[5] * oy + m[9] * oz + m[13];
  outPos[2] = m[2] * ox + m[6] * oy + m[10] * oz + m[14];
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217e58);
#endif
#ifdef NON_MATCHING
void SetTaskTargetEntityAndPos(TaskPed* ped, TaskMatrixEntity* target, f32* worldPos)
{
  if (ped->targetEntity != NULL) {
    CleanUpOldReference((s32)ped->targetEntity, (u64)&ped->targetEntity);
  }
  ped->targetEntity = target;
  if (target == NULL) {
    ped->targetOffset[0] = worldPos[0];
    ped->targetOffset[1] = worldPos[1];
    ped->targetOffset[2] = worldPos[2];
    ped->targetOffset[3] = worldPos[3];
    ped->targetEntity = NULL;
    return;
  }

  CEntity_RegisterReference((s64)target, (u64)&ped->targetEntity);
  const f32* m = ped->targetEntity->matrix;
  f32 dx = worldPos[0] - m[12];
  f32 dy = worldPos[1] - m[13];
  f32 dz = worldPos[2] - m[14];
  ped->targetOffset[0] = m[0] * dx + m[1] * dy + m[2] * dz;
  ped->targetOffset[1] = m[4] * dx + m[5] * dy + m[6] * dz;
  ped->targetOffset[2] = m[8] * dx + m[9] * dy + m[10] * dz;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217f60);
#endif
#ifdef NON_MATCHING
void MovePedToAlignTargetWithPoint(TaskPed* ped, u64 pointArg)
{
  f32 targetWorldPos[3];
  f32 pointWorldPos[3];
  TaskMatrixEntity* targetEntity = ped->targetEntity;

  if (targetEntity == NULL) {
    targetWorldPos[0] = ped->targetOffset[0];
    targetWorldPos[1] = ped->targetOffset[1];
    targetWorldPos[2] = ped->targetOffset[2];
  } else {
    const f32* m = targetEntity->matrix;
    f32 ox = ped->targetOffset[0];
    f32 oy = ped->targetOffset[1];
    f32 oz = ped->targetOffset[2];
    pointWorldPos[0] = m[0] * ox + m[4] * oy + m[8] * oz;
    pointWorldPos[1] = m[1] * ox + m[5] * oy + m[9] * oz;
    pointWorldPos[2] = m[2] * ox + m[6] * oy + m[10] * oz;
    targetWorldPos[0] = pointWorldPos[0] + m[12];
    targetWorldPos[1] = pointWorldPos[1] + m[13];
    targetWorldPos[2] = pointWorldPos[2] + m[14];
  }

  CPed_TransformToNode((u64)ped, pointWorldPos, pointArg);

  f32 dx = pointWorldPos[0] - targetWorldPos[0];
  f32 dy = pointWorldPos[1] - targetWorldPos[1];
  f32 dz = pointWorldPos[2] - targetWorldPos[2];
  f32 newX = ped->matrix[12] - dx;
  f32 newY = ped->matrix[13] - dy;
  f32 newZ = ped->matrix[14] - dz;
  CPlaceable_SetPosn(newX, newY, newZ, (u64)ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002180f0);
#endif
#ifdef NON_MATCHING
void SetPedPosToTaskTarget(TaskPed* ped)
{
  f32 targetWorldPos[3];
  TaskMatrixEntity* targetEntity = ped->targetEntity;

  if (targetEntity == NULL) {
    targetWorldPos[0] = ped->targetOffset[0];
    targetWorldPos[1] = ped->targetOffset[1];
    targetWorldPos[2] = ped->targetOffset[2];
  } else {
    const f32* m = targetEntity->matrix;
    f32 ox = ped->targetOffset[0];
    f32 oy = ped->targetOffset[1];
    f32 oz = ped->targetOffset[2];
    targetWorldPos[0] = m[0] * ox + m[4] * oy + m[8] * oz + m[12];
    targetWorldPos[1] = m[1] * ox + m[5] * oy + m[9] * oz + m[13];
    targetWorldPos[2] = m[2] * ox + m[6] * oy + m[10] * oz + m[14];
  }

  CPlaceable_SetPosn(targetWorldPos[0], targetWorldPos[1], targetWorldPos[2], (u64)ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218298);
#endif
#ifdef NON_MATCHING
void SetTaskTargetFromEntityPoint(TaskPed* ped, u64 pointArg)
{
  f32 pointWorldPos[4];

  CPed_TransformToNode((u64)ped, pointWorldPos, pointArg);
  SetTaskTargetEntityAndPos(ped, ped->targetEntity, pointWorldPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002183c0);
#endif
#ifdef NON_MATCHING
void SetPedMoveSpeedRatio(f32 speedRatio, TaskPed* ped) {
  u8 taskStateBuf[96];

  ped->moveSpeedRatio = speedRatio;
  if (CPed_bUseNewPathFinding != 0) {
    TasksFn_003cf700(taskStateBuf, (u64)ped);
    f32 maxSpeed = (f32)TasksFn_003cfd48(taskStateBuf);
    ped->moveSpeedTier = (s8)(s32)((speedRatio / maxSpeed) * 4.0f);
    TasksFn_003cf9d8(taskStateBuf, 2);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218400);
#endif
#ifdef NON_MATCHING
void CPed_SetTaskTargetEntity(TaskPed* ped, TaskMatrixEntity* target) {
  if (ped->moveTargetEntity != NULL) {
    CleanUpOldReference((s32)ped->moveTargetEntity, (s32)&ped->moveTargetEntity);
  }
  ped->moveTargetEntity = target;
  if (target != NULL) {
    TasksFn_002047d0((u64)ped, (s32)&target->matrix[12]);
    if (ped->moveTargetEntity != NULL) {
      CEntity_RegisterReference((s32)ped->moveTargetEntity, (s32)&ped->moveTargetEntity);
    }
  }
  if (CPed_bUseNewPathFinding != 0 && target == NULL) {
    TasksFn_0017aca8((s32)&ped->taskState360);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218478);
#endif
#ifdef NON_MATCHING
void SetPedTaskTargetPos(TaskPed* ped, f32* targetPos) {
  u8 tempPosA[16];
  u8 tempPosB[16];

  ped->moveTargetPos[0] = targetPos[0];
  ped->moveTargetPos[1] = targetPos[1];
  ped->moveTargetPos[2] = targetPos[2];
  ped->moveTargetPos[3] = targetPos[3];
  TasksFn_002047d0((u64)ped, (s32)targetPos);
  if (CPed_bUseNewPathFinding != 0) {
    if (targetPos[0] == 0.0f && targetPos[1] == 0.0f) {
      TasksFn_0017aca8((s32)&ped->taskState360);
    } else if ((ped->taskFlags384 & 0x1e) != 0) {
      TasksFn_0017b900(tempPosA, (s32)&ped->taskState360);
      TasksFn_0017c258(tempPosB, (s32)&ped->taskState360);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218500);
#endif
#ifdef NON_MATCHING
void SetPedSecondaryTargetEntity(TaskPed* ped, TaskMatrixEntity* target) {
  if (ped->secondaryTargetEntity != NULL) {
    CleanUpOldReference((s32)ped->secondaryTargetEntity, (s32)&ped->secondaryTargetEntity);
  }
  ped->secondaryTargetEntity = target;
  if (target != NULL) {
    CEntity_RegisterReference((u64)target, (s32)&ped->secondaryTargetEntity);
  }
  if ((CPed_bUseNewPathFinding != 0) && (target == NULL)) {
    TasksFn_0017aca8((s32)ped->taskState360);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002185d0);
#endif
#ifdef NON_MATCHING
void SetPedFleeFromPos(TaskPed* ped, const f32* from) {
  ped->fleePos[0] = from[0];
  ped->fleePos[1] = from[1];
  if (CPed_bUseNewPathFinding != 0 && from[0] == 0.0f && from[1] == 0.0f) {
    TasksFn_0017aca8((s32)ped->taskState360);
  }
}
#else
extern "C" {
    void TasksFn_00218640(s32 param_1, f32 * param_2) __asm__("FUN_00218640");
    void TasksFn_00218738(s32 param_1, u32 * param_2) __asm__("FUN_00218738");
    void TasksFn_00218750(s32 param_1) __asm__("FUN_00218750");
    void TasksFn_002188e0(s32 param_1, u32 param_2) __asm__("FUN_002188e0");
    u32 TasksFn_002188e8(s32 param_1) __asm__("FUN_002188e8");
    S8_218b40 TasksFn_00218b40(s32 param_2) __asm__("FUN_00218b40");
    void TasksFn_00218e18(s32 param_1) __asm__("FUN_00218e18");
    void TasksFn_00218e38(u64 _a0, u64 _a1) __asm__("FUN_00218e38");
    void TasksFn_00218e40(u64 _a0, u64 _a1) __asm__("FUN_00218e40");
    u32 TasksFn_00218e48(s32 param_1, s32 param_2) __asm__("FUN_00218e48");
    void TasksFn_002190c0(s32 param_1, u32 param_2) __asm__("FUN_002190c0");
    s32 WrapPedStateStep(u64 param_1, s32 param_2) __asm__("FUN_002191b0");
    u8 IsPedTypeBodyguard(s64 param_1) __asm__("FUN_00219a68");
    void TasksFn_00219cb8(u64 _a0, u64 _a1) __asm__("FUN_00219cb8");
    void CPed_HandleDamage(u64 _a0, u64 _a1) __asm__("FUN_00219ff8");
    void TasksFn_0021a1f0(u64 _a0, u64 _a1) __asm__("FUN_0021a1f0");
    u32 LuaPushIsTaskStackEmpty(u64 param_1) __asm__("FUN_0021a9b8");
    u64 LuaUpdateStreaming(u64 _a0, u64 _a1) __asm__("FUN_0021ae08");
    u32 LuaReadVector3ArgsAndReturnFalse(u64 param_1) __asm__("FUN_0021ae28");
    void ResetTaskScriptFlag(u64 _a0, u64 _a1) __asm__("FUN_0021af40");
    void TaskNoOpCallback(u64 _a0, u64 _a1) __asm__("FUN_0021af50");
    void TaskSubsystemNoOpCallback1(u64 _a0, u64 _a1) __asm__("FUN_0021c238");
    void TaskSubsystemNoOpCallback2(u64 _a0, u64 _a1) __asm__("FUN_0021c240");
    void TaskSubsystemNoOpCallback3(u64 _a0, u64 _a1) __asm__("FUN_0021c248");
    void TaskSubsystemNoOpCallback4(u64 _a0, u64 _a1) __asm__("FUN_0021c258");
    void RunTaskWorldLevelDispatch(u64 param_1, u64 param_2) __asm__("FUN_0021c408");
    void TaskSubsystemNoOpCallback5(u64 _a0, u64 _a1) __asm__("FUN_0021cd18");
    void RenderTaskClouds(u64 _a0, u64 _a1) __asm__("FUN_0021d048");
    u32 IsTaskRenderModeAvailable(u64 _a0, u64 _a1) __asm__("FUN_0021dba8");
    u32 IsTaskSplashScreenActive(u64 _a0, u64 _a1) __asm__("FUN_0021dbe0");
    u64 GetLevelSplashScreen(u64 _a0, u64 _a1) __asm__("FUN_0021df78");
    void ResetLoadingScreenBar(u64 _a0, u64 _a1) __asm__("FUN_0021df88");
    void SetLoadingScreenText(u32 param_1) __asm__("FUN_0021e160");
    void TaskGameLoopNoOpCallback1(u64 _a0, u64 _a1) __asm__("FUN_0021e720");
    void TaskGameLoopNoOpCallback2(u64 _a0, u64 _a1) __asm__("FUN_0021e948");
    void TaskFrameNoOp(u64 _a0, u64 _a1) __asm__("FUN_0021efb0");
    void TasksFn_002206f0(u64 _a0, u64 _a1) __asm__("FUN_002206f0");
    void TasksFn_00220710(s32 _a0, u64 _a1) __asm__("FUN_00220710");
    void TasksFn_00220750(s32 _a0, u64 _a1) __asm__("FUN_00220750");
    void TasksFn_00220970(u64 param_1) __asm__("FUN_00220970");
    void TasksFn_00221540(u64 _a0, u64 _a1) __asm__("FUN_00221540");
    void TasksFn_00221c50(s32 param_1, s32 param_2) __asm__("FUN_00221c50");
    void TasksFn_00221ce8(u8 * param_1) __asm__("FUN_00221ce8");
    u8 TasksFn_00221d68(u8 * param_1, s32 param_2) __asm__("FUN_00221d68");
    void TasksFn_00221ee8(u32 * param_1, u32 param_2, u32 param_3) __asm__("FUN_00221ee8");
    void TasksFn_00221f00(s32 param_1, u32 * param_2, u64 param_3) __asm__("FUN_00221f00");
    void markupval(s32 param_1, s32 param_2) __asm__("FUN_002223a0");
    void enterblock(s32 param_1, u32 * param_2, u32 param_3) __asm__("FUN_00222670");
    void TasksFn_00223ad0(u64 param_1, u64 param_2) __asm__("FUN_00223ad0");
    void TasksFn_00224d80(s32 param_1, u32 param_2) __asm__("FUN_00224d80");
    s32 TasksFn_00224ea0(s32 param_1, u64 param_2, s32 param_3) __asm__("FUN_00224ea0");
    s32 TasksFn_00224f48(s32 param_1, s32 param_2) __asm__("FUN_00224f48");
    u64 TasksFn_00224f60(s32 param_1, s32 param_2, u64 param_3) __asm__("FUN_00224f60");
    u64 TasksFn_00224f98(s32 param_1, s32 param_2, u64 param_3) __asm__("FUN_00224f98");
    void TasksFn_00225888(s32 param_1, s32 param_2) __asm__("FUN_00225888");
    void TasksFn_00225910(s32 param_1, s32 param_2) __asm__("FUN_00225910");
    f32 TasksFn_002277d8(s32 param_1) __asm__("FUN_002277d8");
    f32 TasksFn_00227800(s32 param_1) __asm__("FUN_00227800");
    void TasksFn_00228388(u64 _a0, u64 _a1) __asm__("FUN_00228388");
}

void TasksFn_00218640(s32 param_1, f32 * param_2)
{
  *(f32 *)(param_1 + 0x454) = *param_2;
  *(f32 *)(param_1 + 0x458) = param_2[1];
  if (((CPed_bUseNewPathFinding != 0) && (*param_2 == 0.0f)) && (param_2[1] == 0.0f)) {
    TasksFn_0017aca8(param_1 + 0x360);
  }
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void SetPedTaskValue408(TaskPed* ped, s32 value) {
  ped->taskValue408 = value;
  if ((CPed_bUseNewPathFinding != 0) && (value == 0)) {
    TasksFn_0017aca8((s32)ped->taskState360);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002186b0);
#endif
#ifdef NON_MATCHING
void SetPedLookTargetEntity(TaskPed* ped, TaskMatrixEntity* target) {
  if (ped->lookTargetEntity != NULL) {
    CleanUpOldReference((s32)ped->lookTargetEntity, (s32)&ped->lookTargetEntity);
  }
  ped->lookTargetEntity = target;
  if (target != NULL) {
    CEntity_RegisterReference((u64)target, (s32)&ped->lookTargetEntity);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002186e8);
#endif
#ifdef NON_MATCHING
void SetPedEventOrThreat(TaskPed* ped, const f32* eventPos) {
  ped->eventOrThreat[0] = eventPos[0];
  ped->eventOrThreat[1] = eventPos[1];
}
#else
void TasksFn_00218738(s32 param_1, u32 * param_2)
{
  *(f32 *)(param_1 + 0x460) = *(f32 *)param_2;
  *(f32 *)(param_1 + 0x464) = *((f32 *)param_2 + 1);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void ClearNextPathNode(TaskPed* ped) {
  ped->taskValue408 = 0;
}
#else
extern "C" void TasksFn_00218750(s32 param_1)
{
  *(u32 *)(param_1 + 0x408) = 0;
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
struct TaskCompressedCoord {
  s16 x;
  s16 y;
  s8 z;
};

u32 CPed_HasNextPathNode(TaskPed* ped) {
  if (CPed_bUseNewPathFinding == 0) {
    return (u32)(ped->taskValue408 != 0);
  }
  return (((s32)ped->taskFlags384 >> 21) & 1U) ^ 1U;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218758);
#endif
#ifdef NON_MATCHING
void GetPedMoveTarget2D(TaskPed* ped, f32* outPos) {
  if (CPed_bUseNewPathFinding == 0) {
    const TaskCompressedCoord* node = (const TaskCompressedCoord*)ped->taskValue408;
    outPos[0] = (f32)node->x * 0.125f;
    outPos[1] = (f32)node->y * 0.125f;
  } else {
    f32 pos[4];
    TasksFn_0017b900(pos, ped->taskState360);
    outPos[0] = pos[0];
    outPos[1] = pos[1];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218788);
#endif
#ifdef NON_MATCHING
void GetPedMoveTarget3D(TaskPed* ped, f32* outPos) {
  if (CPed_bUseNewPathFinding == 0) {
    const TaskCompressedCoord* node = (const TaskCompressedCoord*)ped->taskValue408;
    outPos[0] = (f32)node->x * 0.125f;
    outPos[1] = (f32)node->y * 0.125f;
    f32 z = (f32)node->z;
    if (node->z < 0) {
      outPos[2] = z - 100.0f;
    } else {
      outPos[2] = z;
    }
  } else {
    f32 pos[4];
    TasksFn_0017b900(pos, ped->taskState360);
    outPos[0] = pos[0];
    outPos[3] = pos[3];
    outPos[1] = pos[1];
    outPos[2] = pos[2];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218818);
#endif
#ifdef NON_MATCHING
void SetPedPathNodeTimer(TaskPed* ped, u32 time) {
  ped->pathNodeTimer = time;
}

u32 GetPedPathNodeTimer(TaskPed* ped) {
  return ped->pathNodeTimer;
}
#else
void TasksFn_002188e0(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0x46c) = param_2;
  return;
}
u32 TasksFn_002188e8(s32 param_1)
{
  return *(u32 *)(param_1 + 0x46c);
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
f32* GetPedTaskPos410(f32* outPos, TaskPed* ped)
{
  if (CPed_bUseNewPathFinding == 0) {
    outPos[0] = ped->taskPos410[0];
    outPos[1] = ped->taskPos410[1];
    outPos[2] = ped->taskPos410[2];
    outPos[3] = ped->taskPos410[3];
  } else {
    TasksFn_0017b900((u64)outPos, (s32)ped->taskState360);
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002188f0);
#endif
#ifdef NON_MATCHING
void SetPedTaskPos410(TaskPed* ped, const f32* pos)
{
  if (CPed_bUseNewPathFinding == 0) {
    ped->taskPos410[0] = pos[0];
    ped->taskPos410[1] = pos[1];
    ped->taskPos410[2] = pos[2];
    ped->taskPos410[3] = pos[3];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218958);
#endif
#ifdef NON_MATCHING
TaskMatrixEntity* GetPedMoveTargetEntity(TaskPed* ped)
{
  TaskMatrixEntity* target;

  if (CPed_bUseNewPathFinding == 0) {
    target = ped->moveTargetEntity;
  } else {
    target = NULL;
    if (((ped->taskFlags384 >> 1) & 0xf) != 0) {
      target = (TaskMatrixEntity*)TasksFn_0017c200((u64)&ped->taskState360);
    }
  }
  return target;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218990);
#endif
#ifdef NON_MATCHING
f32* CPed_GetSeekPosition(f32* outPos, TaskPed* ped) {
  if (CPed_bUseNewPathFinding == 0) {
    outPos[0] = ped->moveTargetPos[0];
    outPos[1] = ped->moveTargetPos[1];
    outPos[2] = ped->moveTargetPos[2];
    outPos[3] = ped->moveTargetPos[3];
  } else {
    TasksFn_0017c258((u64)outPos, (u64)ped->taskState360);
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002189e0);
#endif
#ifdef NON_MATCHING
TaskMatrixEntity* GetPedFleeFrom(TaskPed* ped) {
  TaskMatrixEntity* entity;

  if (CPed_bUseNewPathFinding == 0) {
    entity = ped->secondaryTargetEntity;
  } else {
    entity = NULL;
    if (((ped->taskFlags384 >> 1) & 0xf) != 0) {
      entity = (TaskMatrixEntity*)TasksFn_0017c200((u64)&ped->taskState360);
    }
  }
  return entity;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218a48);
#endif
#ifdef NON_MATCHING
f32* GetPedFleePosition(f32* outPos, TaskPed* ped) {
  f32 tempPos[2];

  if (CPed_bUseNewPathFinding == 0) {
    outPos[0] = ped->fleePos[0];
    outPos[1] = ped->fleePos[1];
  } else {
    TasksFn_0017c258((u64)tempPos, (u64)ped->taskState360);
    outPos[0] = tempPos[0];
    outPos[1] = tempPos[1];
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218a98);
#endif
#ifdef NON_MATCHING
void UpdatePedMoveTargetPosFromEntity(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding == 0) {
    TaskMatrixEntity* target = ped->moveTargetEntity;
    ped->moveTargetPos[0] = target->matrix[12];
    ped->moveTargetPos[1] = target->matrix[13];
    ped->moveTargetPos[2] = target->matrix[14];
    ped->moveTargetPos[3] = target->matrix[15];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218af8);
#endif
#ifdef NON_MATCHING
u32 GetThreatEntity(TaskPed* ped) {
  return (u32)ped->threatEntity;
}
#else
u32 GetThreatEntity(s32 param_1)
{
  return *(u32 *)(param_1 + 0x468);
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
S8_218b40 GetPedEventOrThreat(TaskPed* ped)
{
  S8_218b40 pos;
  pos.x = ped->eventOrThreat[0];
  pos.y = ped->eventOrThreat[1];
  return pos;
}
#else
extern "C" S8_218b40 TasksFn_00218b40(s32 param_2)
{
  return *(S8_218b40 *)(param_2 + 0x460);
}
#endif
#ifdef NON_MATCHING
void SetPedRefEntity3AC(TaskPed* ped, TaskMatrixEntity* entity)
{
  if (ped->refEntity3AC != NULL) {
    CleanUpOldReference((s32)ped->refEntity3AC, (s32)&ped->refEntity3AC);
  }
  ped->refEntity3AC = entity;
  if (entity != NULL) {
    CEntity_RegisterReference((u64)entity, (s32)&ped->refEntity3AC);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218b58);
#endif
#ifdef NON_MATCHING
TaskMatrixEntity* GetPedRefEntity3AC(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding == 0) {
    return ped->refEntity3AC;
  }
  return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ba8);
#endif
#ifdef NON_MATCHING
f32* GetPedPathNodePos(f32* outPos, TaskPed* ped) {
  if (CPed_bUseNewPathFinding == 0) {
    TasksFn_0026b428((u64)outPos, ped->taskValue408, (ped->pathFlags48 >> 0x36) & 0xff);
  } else {
    TasksFn_0017b900((u64)outPos, (s32)ped->taskState360);
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218bc8);
#endif
#ifdef NON_MATCHING
f32* GetPedCurrentPathNode2D(f32* outPos, TaskPed* ped) {
  if (CPed_bUseNewPathFinding == 0) {
    TaskPathNode* node = ped->pathNodes[ped->pathNodeIndex];
    outPos[0] = (f32)node->x * 0.125f;
    outPos[1] = (f32)node->y * 0.125f;
  } else {
    f32 tmp[2];
    TasksFn_0017b900(tmp, (s32)ped->taskState360);
    outPos[0] = tmp[0];
    outPos[1] = tmp[1];
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218c20);
#endif
#ifdef NON_MATCHING
void UpdatePedTaskTargetFromPath(TaskPed* ped) {
  if (CPed_bUseNewPathFinding == 0) {
    f32 nodePos[2];
    GetPedCurrentPathNode2D(nodePos, ped);
    f32 targetPos[3];
    targetPos[0] = nodePos[0];
    targetPos[1] = nodePos[1];
    targetPos[2] = ped->matrix[14];
    SetPedTaskTargetPos(ped, targetPos);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ce8);
#endif
#ifdef NON_MATCHING
u64 CanPedUseTaskPathA(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding != 0) {
    return TasksFn_0017c1d0((s32)ped->taskState360);
  }
  if (ped->taskValue404 != 0 && ped->taskValue408 != 0 &&
      ped->taskValue404 != ped->taskValue408 &&
      TasksFn_0026b180(gThePaths, (u64)(u32)ped->taskValue404, (u64)(u32)ped->taskValue408) != 0) {
    return 1;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218d48);
#endif
#ifdef NON_MATCHING
u64 CanPedUseTaskPathB(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding != 0) {
    return TasksFn_0017c1a0((s32)ped->taskState360);
  }
  if (ped->taskValue404 != 0 && ped->taskValue408 != 0 &&
      ped->taskValue404 != ped->taskValue408 &&
      TasksFn_0026af18(gThePaths, (u64)(u32)ped->taskValue404, (u64)(u32)ped->taskValue408) != 0) {
    return 1;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218db0);
#endif
#ifdef NON_MATCHING
void UpdatePedLastPathNode(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding == 0) {
    ped->taskValue404 = ped->taskValue408;
  }
}
#else
extern "C" void TasksFn_00218e18(s32 param_1)
{
  if (CPed_bUseNewPathFinding == 0) {
    *(u32 *)(param_1 + 0x404) = *(u32 *)(param_1 + 0x408);
  }
  return;
}
#endif
#ifdef NON_MATCHING
void CPed_HandlePathNodeReached(TaskPed* ped, s32 node)
{
  (void)ped;
  (void)node;
}
#else
extern "C" void TasksFn_00218e38(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
void CPed_HandlePathNodeRejected(TaskPed* ped, s32 node)
{
  (void)ped;
  (void)node;
}
#else
extern "C" void TasksFn_00218e40(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
u32 IsPedNextPathNodeInvalid(TaskPed* ped, s32 node)
{
  if (CPed_bUseNewPathFinding != 0) {
    return 0;
  }
  s32 nextNode = ped->taskValue408;
  if (nextNode == 0 || nextNode == node || nextNode == ped->taskValue404) {
    return 1;
  }
  return 0;
}
#else
extern "C" u32 TasksFn_00218e48(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  if (CPed_bUseNewPathFinding != 0) {
    return 0;
  }
  iVar1 = *(s32 *)(param_1 + 0x408);
  if (((iVar1 == 0) || (iVar1 == param_2)) || (iVar1 == *(s32 *)(param_1 + 0x404))) {
    return 1;
  }
  return 0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 UpdatePedPathFindingState(TaskPed* ped, u8 maxNodes, u8* outFound, u64 outArg)
{
  if (CPed_bUseNewPathFinding != 0) {
    *outFound = 0;
    return 1;
  }
  f32 pos[4];
  pos[0] = ped->matrix[12];
  pos[1] = ped->matrix[13];
  pos[2] = ped->matrix[14];
  pos[3] = ped->matrix[15];
  TasksFn_00267308(gThePaths, 1, (s32)pos, (s32)&ped->taskValue404, (s32)&ped->taskValue408, maxNodes, (u64)outFound, outArg);
  if (ped->taskValue408 == 0) {
    return 0;
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218e90);
#endif
#ifdef NON_MATCHING
void SetPedTaskTargetRadius(f32 radius, TaskPed* ped)
{
  if (CPed_bUseNewPathFinding == 0) {
    ped->taskRadius430 = radius;
    return;
  }
  ped->taskRadius378 = (u8)(s32)radius;
  ped->taskRadiusMax379 = (u8)(s32)(radius + 2.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218f20);
#endif
#ifdef NON_MATCHING
f32 GetPedTaskTargetRadius(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding == 0) {
    return ped->taskRadius430;
  }
  return (f32)ped->taskRadius378;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218f68);
#endif
#ifdef NON_MATCHING
u32 IsPedPathFinished(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding != 0) {
    return (ped->taskFlags384 >> 21) & 1;
  }
  if (ped->pathNodeCount == 0 ||
      ped->pathNodeCount <= ped->pathNodeIndex ||
      ped->pathNodes[ped->pathNodeIndex] == NULL) {
    return 1;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218f98);
#endif
#ifdef NON_MATCHING
void SetPedTaskFlag22(TaskPed* ped)
{
  if (CPed_bUseNewPathFinding != 0) {
    ped->taskFlags384 |= 0x400000;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ff0);
#endif
#ifdef NON_MATCHING
void OffsetPedPathTargetZ(f32 zOffset, TaskPed* ped)
{
  f32 targetPos[4];

  if (CPed_bUseNewPathFinding == 0) {
    GetPedPathNodePos(targetPos, ped);
    targetPos[2] += zOffset;
    SetPedTaskTargetPos(ped, targetPos);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219018);
#endif
#ifdef NON_MATCHING
void SetPedTaskValue8A0(TaskPed* ped, u32 value)
{
  if (CPed_bUseNewPathFinding != 0) {
    CPed_SetTaskTargetEntity(ped, reinterpret_cast<TaskMatrixEntity*>(static_cast<u64>(value)));
  }
  ped->taskValue8A0 = value;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219078);
#endif
#ifdef NON_MATCHING
void CPed_SetLastPedState(TaskPed* ped, u32 state)
{
  ped->m_nLastPedState = state;
}
#else
extern "C" void TasksFn_002190c0(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0x8c8) = param_2;
  return;
}
#endif
__asm__(".balign 8\n");
struct TaskEntityVtable {
  u8 pad_00[0x08];
  s32 (*getModelIndex)(void* self);
  u8 pad_0C[0x08];
  void (*onEnterState)(void* self, TaskPed* ped);
  void (*removeRef)(void* self, TaskPed* ped, s32 arg2, s32 arg3);
};

struct TaskEntity {
  u8 pad_00[0x08];
  u32 flags;
  TaskPed* ownerPed;
  u8 pad_10[0x18];
  TaskEntityVtable* vtable;
};

struct TaskModelInfo {
  u8 pad_00[0x28];
  u64 flags;
  u8 pad_30[0x10];
};

struct TaskModelInfoStore {
  u8 pad_00[0x08];
  TaskModelInfo* entries;
};

#ifdef NON_MATCHING
u32 CheckPedTaskState(TaskPed* ped) {
  if (ped->taskState8C4 == 0x11) {
    typedef TaskEntity* (*GetTargetFn)(TaskPed*);
    GetTargetFn getTarget = *(GetTargetFn*)(ped->vtable + 0x70);
    TaskEntity* target = getTarget(ped);

    s32 modelIndex = target->vtable->getModelIndex(target);
    TaskModelInfoStore* store = (TaskModelInfoStore*)gTasks_00481960;
    if ((store->entries[modelIndex].flags & (1ULL << 34)) != 0) {
      return 0;
    }
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002190c8);
#endif
#ifdef NON_MATCHING
void RandomizePedStateFlag38(TaskPed* ped) {
  u32 randVal = GetRandomNumber();
  s64 modVal = TasksFn_00443bc8(randVal, 2);
  if (((modVal << 1) >> 32) == 0) {
    ped->stateFlags1C8 |= 0x4000000000ULL;
  } else {
    ped->stateFlags1C8 &= ~0x4000000000ULL;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219148);
#endif
#ifdef NON_MATCHING
s32 WrapPedStateStep(u64 ped, s32 step)
{
  (void)ped;
  if (step >= 8) {
    return 0;
  }
  return (step < 0) ? 7 : step;
}
#else
s32 WrapPedStateStep(u64 param_1, s32 param_2)
{
  s32 iVar1;
  
  if (7 < param_2) {
    return 0;
  }
  iVar1 = 7;
  if (-1 < param_2) {
    iVar1 = param_2;
  }
  return iVar1;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void StepPedStateBits34To36(TaskPed* ped) {
  u64 stateFlags = ped->stateFlags1C8;
  s32 value = (s32)((stateFlags >> 34) & 7);
  if ((stateFlags & 0x4000000000ULL) == 0) {
    value -= 1;
  } else {
    value += 1;
  }
  u64 wrapped = (u64)WrapPedStateStep((u64)ped, value);
  ped->stateFlags1C8 = (ped->stateFlags1C8 & ~0x1c00000000ULL) | ((wrapped & 7) << 34);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002191d0);
#endif
#ifdef NON_MATCHING
void StepPedStateBits34To36Reverse(TaskPed* ped) {
  u64 stateFlags = ped->stateFlags1C8;
  s32 value = (s32)((stateFlags >> 34) & 7);
  if ((stateFlags & 0x4000000000ULL) == 0) {
    value += 1;
  } else {
    value -= 1;
  }
  u64 wrapped = (u64)WrapPedStateStep((u64)ped, value);
  ped->stateFlags1C8 = (ped->stateFlags1C8 & ~0x1c00000000ULL) | ((wrapped & 7) << 34);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219258);
#endif
#ifdef NON_MATCHING
u32 CheckPedTaskStateFlags(TaskPed* ped) {
  s32 taskState = ped->taskState8C4;
  if (taskState != 0x3a) {
    if (taskState == 0x41) {
      return 1;
    }
    if (taskState == 0x2d) {
      if ((ped->stateFlags1D0 & 0x1000) != 0 && (ped->stateFlags1C8 & 0x400000000000ULL) == 0) {
        return 1;
      }
      return 0;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002192e0);
#endif
#ifdef NON_MATCHING
void SetPedState(TaskPed* ped, s32 newState) {
  s32 oldState = ped->taskState8C4;
  if (newState == oldState) {
    return;
  }

  if (oldState == 0xb) {
    if (ped->taskRefEntity470 != NULL) {
      CleanUpOldReference((s32)ped->taskRefEntity470, (s32)&ped->taskRefEntity470);
      ped->taskRefEntity470 = NULL;
    }
    CPed_ResetPathNodes((u64)ped);
  } else if (oldState == 0x2c) {
    TasksFn_00211f70((u64)ped);
  }

  if (newState == 0x32) {
    CPed_SetLastPedState(ped, 0x32);
  }

  if (newState == 0x11) {
    typedef TaskEntity* (*GetEntityFn)(TaskPed*);
    GetEntityFn getEntity = *(GetEntityFn*)(ped->vtable + 0x70);
    TaskEntity* entity = getEntity(ped);
    entity->vtable->onEnterState(entity, ped);
    ped->taskState8C4 = 0x11;
  } else {
    ped->taskState8C4 = newState;
  }

  typedef u64 (*NotifyStateFn)(TaskPed*, u32);
  NotifyStateFn notifyState = *(NotifyStateFn*)(ped->vtable + 0x80);
  notifyState(ped, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219340);
#endif
#ifdef NON_MATCHING
void CPed_SetVehicleAnim(TaskPed* ped, TaskAnimAssoc* animAssoc)
{
  ped->currentAnimAssoc = animAssoc;
  if (animAssoc != NULL) {
    ped->currentAnimGroupId = animAssoc->animGroupId;
    ped->currentAnimId = animAssoc->animId;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219418);
#endif
#ifdef NON_MATCHING
u32 CPed_GetVehicleAnim(s32 pedAddress)
{
  return (u32)((TaskPed*)pedAddress)->currentAnimAssoc;
}
#else
extern "C" u32 CPed_GetVehicleAnim(s32 param_1)
{
  return *(u32 *)(param_1 + 0x30c);
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CopyPedState860(TaskPed* ped, const TaskPedState860* src)
{
  if (ped->state860.refEntity10 != NULL) {
    CleanUpOldReference((s32)ped->state860.refEntity10, (s32)&ped->state860.refEntity10);
  }
  ped->state860.data00[0] = src->data00[0];
  ped->state860.data00[1] = src->data00[1];
  ped->state860.data00[2] = src->data00[2];
  ped->state860.data00[3] = src->data00[3];
  ped->state860.refEntity10 = src->refEntity10;
  ped->state860.data14[0] = src->data14[0];
  ped->state860.data14[1] = src->data14[1];
  ped->state860.data14[2] = src->data14[2];
  ped->state860.data14[3] = src->data14[3];
  ped->state860.data14[4] = src->data14[4];
  ped->state860.data14[5] = src->data14[5];
  ped->state860.data14[6] = src->data14[6];
  *(u32*)&ped->state860.flags30 = *(const u32*)&src->flags30;
  u64 bit32 = (src->flags30 & (1ULL << 32));
  u64 bit33 = (src->flags30 & (1ULL << 33));
  u64 bit34 = (src->flags30 & (1ULL << 34));
  ped->state860.flags30 = (ped->state860.flags30 & ~(7ULL << 32)) | bit32 | bit33 | bit34;
  if (ped->state860.refEntity10 != NULL) {
    CEntity_RegisterReference((s32)ped->state860.refEntity10, (s32)&ped->state860.refEntity10);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219440);
#endif
#ifdef NON_MATCHING
void SetPedTaskState8F4(TaskPed* ped, s32 newState)
{
  if (newState != ped->taskState8F4) {
    if (newState == 2) {
      gTasks_004CD328++;
    } else if (ped->taskState8F4 == 2) {
      gTasks_004CD328--;
    }
    ped->taskState8F4 = newState;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219590);
#endif
#ifdef NON_MATCHING
void CPed_SetMyVehicle(TaskPed* ped, TaskPedVehicle* vehicle)
{
  TaskPedVehicle* oldVehicle = ped->vehicle;
  if (vehicle != oldVehicle) {
    if (oldVehicle != NULL && vehicle != NULL) {
      if (oldVehicle->driver == ped) {
        TasksFn_003e8f50((u64)oldVehicle);
        oldVehicle = ped->vehicle;
      } else {
        CVehicle_RemovePassenger((s32)oldVehicle, (s32)ped);
        oldVehicle = ped->vehicle;
      }
      if (oldVehicle != NULL) {
        CleanUpOldReference((s32)oldVehicle, (s32)&ped->vehicle);
      }
      ped->vehicle = NULL;
      oldVehicle = ped->vehicle;
    }
    if (oldVehicle != NULL) {
      CleanUpOldReference((s32)oldVehicle, (s32)&ped->vehicle);
    }
    ped->vehicle = vehicle;
    if (vehicle != NULL) {
      CEntity_RegisterReference((s32)vehicle, (s32)&ped->vehicle);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002195d8);
#endif
#ifdef NON_MATCHING
void SetPedRefEntity484(TaskPed* ped, void* refEntity) {
  if (ped->refEntity484 != NULL) {
    CleanUpOldReference((s32)ped->refEntity484, (s32)&ped->refEntity484);
  }
  ped->refEntity484 = refEntity;
  if (refEntity != NULL) {
    CEntity_RegisterReference((s32)refEntity, (s32)&ped->refEntity484);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219688);
#endif
#ifdef NON_MATCHING
void DetachPedTaskIfState11(TaskPed* ped) {
  bool isBusyState = false;
  if (ped->taskState8C4 == 9 || ped->taskState8C4 == 8) {
    isBusyState = true;
  }
  if (!isBusyState) {
    typedef TaskEntity* (*GetEntityFn)(TaskPed*);
    GetEntityFn getEntity = *(GetEntityFn*)(ped->vtable + 0x70);
    TaskEntity* entity = getEntity(ped);
    s32 modelIdx = entity->vtable->getModelIndex(entity);
    TaskModelInfoStore* store = (TaskModelInfoStore*)gTasks_00481960;
    if (((store->entries[modelIdx].flags >> 0x22) & 1) == 0 && ped->taskState8C4 == 0x11) {
      entity = getEntity(ped);
      entity->vtable->removeRef(entity, ped, 0, 1);
      CPed_ResetPedState((u64)ped);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002196d8);
#endif
#ifdef NON_MATCHING
void TriggerPedEntityAction(TaskPed* ped) {
  typedef TaskEntity* (*GetEntityFn)(TaskPed*);
  GetEntityFn getEntity = *(GetEntityFn*)(ped->vtable + 0x70);
  TaskEntity* entity = getEntity(ped);
  if (entity->ownerPed != NULL && (getEntity(ped)->ownerPed->pathFlags48 & 0xe) == 6) {
    TaskPed* owner = getEntity(ped)->ownerPed;
    bool isExcludedState = (owner->taskState8C4 == 0x3a || owner->taskState8C4 == 0x39);
    s64 currentPlayer = FindPlayerPed();
    if ((currentPlayer == (s64)ped || FindPlayerPed() == (s32)owner) && !isExcludedState) {
      CPed_Say((u64)ped, 0x89);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002197b0);
#endif
#ifdef NON_MATCHING
void UpdatePedSafePositions(TaskPed* ped) {
  typedef TaskEntity* (*GetEntityFn)(TaskPed*);
  GetEntityFn getEntity = *(GetEntityFn*)(ped->vtable + 0x70);
  s32 vehicleFound = 0;

  if (ped->taskState8C4 == 0x11 || getEntity(ped)->ownerPed != NULL) {
    s64 result = TasksFn_003c6000((u64)ped, &vehicleFound);
    if (vehicleFound != 0 && vehicleFound != (s32)ped->vehicle &&
        ped->taskState8C4 != 0x37 && IsPedInVehicle(ped) == 0) {
      TaskEntity* entity = getEntity(ped);
      bool useAltPos = ((entity->flags >> 10) & 1) != 0;
      if (result < 3) {
        u32* pos = useAltPos ? ped->safePos7D0 : ped->safePos7C0;
        CPlaceable_SetPosn(pos[0], pos[1], pos[2], (u64)ped);
        return;
      }
      if (!useAltPos) {
        const u32* curPos = (const u32*)&ped->matrix[12];
        ped->safePos7C0[0] = curPos[0];
        ped->safePos7C0[1] = curPos[1];
        ped->safePos7C0[2] = curPos[2];
        ped->safePos7C0[3] = curPos[3];
        return;
      }
      CPlaceable_SetPosn(ped->safePos7D0[0], ped->safePos7D0[1], ped->safePos7D0[2], (u64)ped);
      return;
    }
  }

  const u32* curPos = (const u32*)&ped->matrix[12];
  ped->safePos7C0[0] = curPos[0];
  ped->safePos7C0[1] = curPos[1];
  ped->safePos7C0[2] = curPos[2];
  ped->safePos7C0[3] = curPos[3];
  ped->safePos7D0[0] = curPos[0];
  ped->safePos7D0[1] = curPos[1];
  ped->safePos7D0[2] = curPos[2];
  ped->safePos7D0[3] = curPos[3];
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219898);
#endif
#ifdef NON_MATCHING
u64 GetPedDefaultTaskIfUnset(TaskPed* ped)
{
  if (ped->field858 == 0) {
    return TasksFn_003563d0((u64)ped);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219a38);
#endif
#ifdef NON_MATCHING
u8 IsPedTypeBodyguard(s64 pedType)
{
  return pedType == 10;
}
#else
u8 IsPedTypeBodyguard(s64 param_1)
{
  return param_1 == 10;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 CanPedEngageTarget(TaskPed* ped, TaskPed* target)
{
  if (ped->pedType550 == 6) {
    return 1;
  }

  if ((ped->taskState8F4 == 2) && ((ped->flags & 0x2000000000ULL) != 0)) {
    return 1;
  }

  TaskPedWeapon* weapon = &ped->weapons[ped->activeWeaponSlot];
  if (CWeapon_IsTypeMelee((s32)weapon) != 1) {
    return 1;
  }

  if (IsPedPlayer((u64)target) == 0) {
    return 1;
  }

  for (s32 i = 0; i < target->nearbyPedCount; i++) {
    TaskPed* other = target->nearbyPeds[i];
    if (other == NULL) {
      continue;
    }

    f32 dx = other->matrix[12] - target->matrix[12];
    f32 dy = other->matrix[13] - target->matrix[13];
    f32 dz = other->matrix[14] - target->matrix[14];
    if (dx * dx + dy * dy + dz * dz >= 900.0f) {
      continue;
    }

    TaskPedWeapon* otherWeapon = &other->weapons[other->activeWeaponSlot];
    if (otherWeapon == NULL) {
      continue;
    }

    if (TasksFn_002ceb08((s32)otherWeapon) != 0 && other->targetPed820 == target) {
      return 0;
    }
  }

  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219a78);
#endif
#ifdef NON_MATCHING
void CleanupPedAnimAssocs(TaskPed* ped)
{
  struct AnimAssocNode {
    AnimAssocNode* next;
    u8 pad_04[0x2E];
    s16 animGroupId;
  };
  struct AnimManager {
    u8 pad_00[0x0C];
    u8* data;
  };
  struct AnimGroupEntry {
    u8 pad_00[0x14];
    s32 animData;
  };

  AnimAssocNode** listHead = *(AnimAssocNode***)(ped->assocGroupId + 0x18);
  AnimAssocNode* assoc = *listHead;
  while (assoc != NULL) {
    if (gAnimManager == 0) {
      CAnimManager_Alloc();
    }
    AnimManager* mgr = (AnimManager*)gAnimManager;
    u8* groupTable = *(u8**)(mgr->data + 0x1014c);
    AnimGroupEntry* entry = *(AnimGroupEntry**)(groupTable + assoc->animGroupId * 0x14);
    if (entry == NULL || entry->animData == 0) {
      TasksFn_0018ed00(assoc);
      assoc = *listHead;
    } else {
      assoc = assoc->next;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219c00);
#endif
#ifdef NON_MATCHING
void SetInVehicle(TaskPed* ped, s32 inCar)
{
  (void)ped;
  (void)inCar;
}
#else
extern "C" void TasksFn_00219cb8(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u8 IsPedInVehicleTaskState(TaskPed* ped)
{
  bool inVehicleState = false;

  switch (ped->taskState8C4) {
  case 0x10:
  case 0x16:
    if (ped->vehicle != NULL) {
      inVehicleState = TasksFn_003e9418((u64)ped->vehicle, (u64)ped) != 0;
    }
    break;
  case 0x32:
  case 0x33:
  case 0x37:
  case 0x39:
  case 0x3a:
  case 0x3c:
  case 0x3f:
  case 0x45:
    inVehicleState = true;
    break;
  case 0x41:
    inVehicleState = ped->taskSubState8A4 != 0x10 && ped->taskSubState8A4 != 0x26;
    break;
  default:
    break;
  }

  return inVehicleState;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219cc0);
#endif
#ifdef NON_MATCHING
u64 IsPedInVehicle(TaskPed* ped)
{
  if (ped->vehicle != NULL) {
    return IsPedInVehicleTaskState(ped);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219d50);
#endif
#ifdef NON_MATCHING
u32 IsPedSpecialType(TaskPed* ped)
{
  if (CGame_nastyGame != 0) {
    return 1;
  }

  switch (ped->pedType550) {
  case 7:
  case 8:
  case 9:
  case 0xc:
  case 0xd:
  case 0xf:
    return 1;
  default:
    return 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219d80);
#endif
#ifdef NON_MATCHING
void SetPedPositionToHandBone(TaskPed* ped) {
  u64 clump = GetAnimHierarchyFromSkinClump(ped->assocGroupId);
  s32 boneIdx = RpHAnimIDGetIndex(clump, ped->handBoneInfo->handBoneId);
  f32* boneMatrix = (f32*)(RpHAnimHierarchyGetMatrixArray(clump) + boneIdx * 0x40);
  CPlaceable_SetPosn(*(u32*)&boneMatrix[12], *(u32*)&boneMatrix[13],
               *(u32*)&ped->matrix[14], (u64)ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219dd8);
#endif
#ifdef NON_MATCHING
void RemovePedFromVehicle(TaskPed* ped, u64 taskState) {
  TaskPedVehicle* vehicle = ped->vehicle;
  if (vehicle == NULL) {
    return;
  }

  u8 exitPos[16];
  if (vehicle->driver == ped) {
    TasksFn_003e8f50((u64)vehicle);
    TasksFn_002fcc80(exitPos, (u32)ped->vehicle, 10);
  } else {
    CVehicle_RemovePassenger((s32)vehicle, (s32)ped);
    if ((TaskPed*)CVehicle_GetPassenger((u32)ped->vehicle, 0) == ped) {
      TasksFn_002fcc80(exitPos, (u32)ped->vehicle, 8);
    }
    if ((TaskPed*)CVehicle_GetPassenger((u32)ped->vehicle, 1) == ped) {
      TasksFn_002fcc80(exitPos, (u32)ped->vehicle, 0xb);
    }
    if ((TaskPed*)CVehicle_GetPassenger((u32)ped->vehicle, 2) == ped) {
      TasksFn_002fcc80(exitPos, (u32)ped->vehicle, 9);
    }
  }
  SetPedState(ped, taskState);
  CPed_SetMyVehicle(ped, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00219f08);
#endif
#ifdef NON_MATCHING
void CPed_HandleDamage(TaskPed* ped, u64 flags)
{
  (void)ped;
  (void)flags;
}
#else
void CPed_HandleDamage(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 GetPedWeaponAnimGroup(TaskPed* ped) {
  TaskPedWeapon* weapon = &ped->weapons[ped->activeWeaponSlot];
  s32 weaponType = weapon->weaponType;
  if (weaponType == 0x20) {
    return 0x1f;
  }
  switch (weaponType) {
    case 3:
    case 6:
    case 9:
    case 10:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
      return 0x20;
    case 0xb:
    case 0x21:
    case 0x23:
      return 0x24;
    default:
      return (TasksFn_002cea98((s32)weapon) != 0) ? 0x21 : 0x1e;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a000);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021A0D0);
#endif
#ifdef NON_MATCHING
u32 IsPedWithinVehicleDropHeight(f32 groundZ, TaskPed* ped)
{
  if (IsPedInVehicle(ped) == 0) {
    return 1;
  }

  TaskPedVehicle* vehicle = ped->vehicle;
  if (vehicle == NULL) {
    return 1;
  }

  s32 vehicleType = vehicle->vehicleType;
  if ((vehicleType == 5 || vehicleType == 4) && (ped->matrix[14] - groundZ > 3.0f)) {
    return 0;
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a0d8);
#endif
#ifdef NON_MATCHING
void IsPedWithinEntityDropHeight(TaskMatrixEntity* entity, TaskPed* ped)
{
  IsPedWithinVehicleDropHeight(entity->matrix[14], ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a158);
#endif
#ifdef NON_MATCHING
void ResetTaskGroundCache(s64 force, s64 mode)
{
  if (mode == 0xffff && force != 0) {
    gTasks_004FE9A0 = 0;
    gTasks_004FE9A4 = 0;
    gTasks_004FE9A8 = 0xbf000000;
    // Retail SLUS_215.90 loop body is empty (nops); no memory is cleared here.
    for (s32 i = 0x1e; i >= 0; i--) {
    }
    gTasks_004FF1B0 = 0xbf800000;
    gTasks_004FF1B4 = 0xbf800000;
    gTasks_004FF1B8 = 0xbf800000;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a178);
#endif
void TasksFn_0021a1f0(u64 _a0, u64 _a1)
{
  ResetTaskGroundCache(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void PushLuaVector3(f32 x, f32 y, f32 z, u64 luaState)
{
  lua_newtable(luaState);
  lua_pushnumber(x, luaState);
  lua_rawseti(luaState, -2, 1);
  lua_pushnumber(y, luaState);
  lua_rawseti(luaState, -2, 2);
  lua_pushnumber(z, luaState);
  lua_rawseti(luaState, -2, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a210);
#endif
#ifdef NON_MATCHING
void PushLuaVector3Ptr(u64 luaState, u32* vec)
{
  f32* v = reinterpret_cast<f32*>(vec);
  PushLuaVector3(v[0], v[1], v[2], luaState);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a2b0);
#endif
#ifdef NON_MATCHING
struct LuaTaskEntity {
  u8 pad_00[0x04];
  u8 spawnFlag;
  u8 pad_05[0x05];
  u16 modelInfo[2];
  u8 pad_0E[0x6A];
  u8* placeable;
  u8 pad_7C[0x08];
  u8* vtable;
};

struct LuaTaskPlaceable {
  u8 pad_00[0x40];
  u32 pos[4];
};

u64 ReadLuaVector3(u64 outVec, u64 luaState, s32 stackIndex, s64 allowEntity)
{
  if (stackIndex < 0) {
    s32 top = lua_gettop(luaState);
    stackIndex = stackIndex + 1 + top;
  }

  s64 luaType = lua_type(luaState, stackIndex);
  u32* dst = (u32*)outVec;

  if (luaType == 5) {
    lua_rawgeti(luaState, stackIndex, 1);
    lua_rawgeti(luaState, stackIndex, 2);
    lua_rawgeti(luaState, stackIndex, 3);

    s64 hasX = lua_isnumber(luaState, -3);
    s64 hasY = (hasX != 0) ? lua_isnumber(luaState, -2) : 0;
    if (hasX == 0 || hasY == 0) {
      char* errMsg = (allowEntity == 0) ? gTasks_004AC148 : gTasks_004AC130;
      TasksFn_00199d68(luaState, stackIndex, errMsg);
    }

    f32 vecX = lua_tonumber(luaState, -3);
    f32 vecY = lua_tonumber(luaState, -2);
    f32 vecZ;
    if (lua_isnumber(luaState, -1) == 0) {
      vecZ = -100.0f;
    } else {
      vecZ = lua_tonumber(luaState, -1);
    }
    lua_settop(luaState, -4);

    f32* dstF = (f32*)dst;
    dstF[0] = vecX;
    dstF[1] = vecY;
    dstF[2] = vecZ;
    dst[3] = 0;
  } else {
    s64 entityPtr = 0;
    if (allowEntity != 0) {
      entityPtr = TasksFn_0042baa8(luaState, stackIndex);
    }
    LuaTaskEntity* entity = (LuaTaskEntity*)entityPtr;
    if (entityPtr == 0) {
      TasksFn_00199d68(luaState, stackIndex, gTasks_004AC130);
      return outVec;
    }
    u8* vtable = entity->vtable;

    typedef u64 (*IsTypeFn)(s64, u32);
    IsTypeFn isType = *(IsTypeFn*)(vtable + 0x0c);
    if (isType(entityPtr, 0x472ce8) == 0) {
      LuaTaskPlaceable* placeable;
      if (entity->placeable == NULL) {
        u32 modelInfo = (u32)entity->modelInfo[0] | ((u32)entity->modelInfo[1] << 16);
        u8 outFlag[16];
        u32 created = TasksFn_0038e9f8(entityPtr, &modelInfo, outFlag);
        entity->placeable = (u8*)created;
        entity->spawnFlag = outFlag[0];
        placeable = (LuaTaskPlaceable*)created;
      } else {
        placeable = (LuaTaskPlaceable*)entity->placeable;
      }
      dst[0] = placeable->pos[0];
      dst[1] = placeable->pos[1];
      dst[2] = placeable->pos[2];
      dst[3] = placeable->pos[3];
    } else {
      u32* entityPos = (u32*)TasksFn_00128780(entityPtr);
      dst[0] = entityPos[0];
      dst[1] = entityPos[1];
      dst[2] = entityPos[2];
      dst[3] = entityPos[3];
    }
  }

  return outVec;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a2d8);
#endif
#ifdef NON_MATCHING
static inline f32 ClampColorChannel(f32 value)
{
  if (value < 0.0f) {
    return 0.0f;
  }
  if (value >= 255.0f) {
    return 255.0f;
  }
  return value;
}

s32 ReadLuaColorRGBA(u64 luaState, u64 stackIndex)
{
  if (lua_isnumber(luaState, stackIndex) != 0) {
    f32 packed = (f32)luaL_checknumber(luaState, stackIndex);
    return (s32)packed;
  }

  u64 savedTop = lua_gettop(luaState);
  if (lua_type(luaState, stackIndex) != 5) {
    lua_pushstring(luaState, (u32)&gTasks_004AC150);
    lua_gettable(luaState, 0xffffffffffffd8efULL);
    lua_pushvalue(luaState, stackIndex);
    lua_rawget(luaState, 0xfffffffffffffffeULL);
    stackIndex = lua_gettop(luaState);
  }

  lua_rawgeti(luaState, stackIndex, 1);
  f32 rVal = (f32)lua_tonumber(luaState, 0xffffffffffffffffULL);
  s32 r = FloatToInt(ClampColorChannel(rVal));

  lua_rawgeti(luaState, stackIndex, 2);
  f32 gVal = (f32)lua_tonumber(luaState, 0xffffffffffffffffULL);
  s32 g = FloatToInt(ClampColorChannel(gVal));

  lua_rawgeti(luaState, stackIndex, 3);
  f32 bVal = (f32)lua_tonumber(luaState, 0xffffffffffffffffULL);
  s32 b = FloatToInt(ClampColorChannel(bVal));

  lua_rawgeti(luaState, stackIndex, 4);
  s32 a;
  if (lua_isnumber(luaState, 0xffffffffffffffffULL) == 0) {
    a = 0xff;
  } else {
    f32 aVal = (f32)lua_tonumber(luaState, 0xffffffffffffffffULL);
    a = FloatToInt(ClampColorChannel(aVal));
  }

  lua_settop(luaState, savedTop);
  return a + b * 0x100 + g * 0x10000 + r * 0x1000000;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a520);
#endif
#ifdef NON_MATCHING
u64 ReadLuaVector3OrScalar(u64 outVec, u64 luaState, u64 stackIndex)
{
  f32 x;
  f32 y;
  f32 z;

  if (lua_type(luaState, stackIndex) == 5) {
    lua_rawgeti(luaState, stackIndex, 1);
    x = luaL_checknumber(luaState, 0xffffffffffffffffULL);

    lua_rawgeti(luaState, stackIndex, 2);
    y = x;
    if (lua_isnumber(luaState, 0xffffffffffffffffULL) != 0) {
      y = lua_tonumber(luaState, 0xffffffffffffffffULL);
    }

    lua_rawgeti(luaState, stackIndex, 3);
    z = x;
    if (lua_isnumber(luaState, 0xffffffffffffffffULL) != 0) {
      z = lua_tonumber(luaState, 0xffffffffffffffffULL);
    }

    lua_settop(luaState, 0xfffffffffffffffcULL);
  } else {
    x = luaL_checknumber(luaState, stackIndex);
    y = x;
    z = x;
  }

  f32* dst = (f32*)outVec;
  dst[0] = x;
  dst[1] = y;
  dst[2] = z;
  dst[3] = 0.0f;
  return outVec;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a7a8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021A8C8);
#endif
#ifdef NON_MATCHING
u32 LuaGetTableIntAtIndex(u64 luaState)
{
  s32 index = (s32)lua_tonumber(luaState, 1);
  s32* table = (s32*)gTasks_006EDFEC;
  lua_pushnumber((f32)table[index], luaState);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a960);
#endif
#ifdef NON_MATCHING
struct LuaTaskStack {
  u32* data;
  s32 count;
};

u32 LuaPushIsTaskStackEmpty(u64 luaState)
{
  LuaTaskStack* stack = (LuaTaskStack*)gTasks_006EDFF4;
  lua_pushboolean(luaState, stack->count == 0);
  return 1;
}
#else
extern "C" u32 LuaPushIsTaskStackEmpty(u64 param_1)
{
  lua_pushboolean(param_1,*(s32 *)((u8 *)gTasks_006EDFF4 + 4) == 0);
  return 1;
}
#endif
#ifdef NON_MATCHING
u32 LuaPopStackInt(u64 luaState, u64 unused)
{
  s32 count = gTasks_006EDFF4[1];
  if (count == 0) {
    lua_pushnil(luaState);
  }
  else {
    u32 value = ((u32*)gTasks_006EDFF4[0])[count - 1];
    gTasks_006EDFF4[1] = count - 1;
    lua_pushnumber((f32)value, luaState);
  }
  return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a9e8);
#endif
#ifdef NON_MATCHING
u32 LuaBitwiseAndShift(u64 luaState)
{
  f32 lhsFloat = lua_tonumber(luaState, 1);
  u64 lhs = FloatToInt(lhsFloat);
  f32 rhsFloat = lua_tonumber(luaState, 2);
  u64 rhs = FloatToInt(rhsFloat);
  u64 result = lhs & rhs;

  f32 shiftFloat = (f32)lua_tonumber(luaState, 3);
  s32 shift = (s32)shiftFloat;
  if (shift > 0) {
    result = (u64)(s32)((u32)result << (shift & 0x1f));
  }
  else if (shift < 0) {
    result = (u64)(s32)((u32)result >> (-shift & 0x1f));
  }

  f32 outFloat;
  if ((s64)result < 0) {
    outFloat = (f32)(s32)(result & 0xffffffff);
  }
  else {
    outFloat = (f32)(s32)result;
  }
  lua_pushnumber(outFloat, luaState);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021aa78);
#endif
#ifdef NON_MATCHING
void SendTaskNetIntMessage(u32 value)
{
  struct TaskNetIntMsg {
    u16 type;
    u8 senderId;
    u8 pad;
    u32 value;
  };
  struct TaskNetReply {
    u8 pad[2];
    u16 flags;
  };
  struct TaskNetManager {
    u8 pad[0x3c];
    u16 channelId;
  };

  TaskNetIntMsg msg;
  TaskNetReply reply;
  TaskNetManager* manager = (TaskNetManager*)gNetworkSession;

  msg.senderId = gTasks_006EE230;
  msg.type = 8;
  reply.flags = 0;
  msg.value = value;
  TasksFn_00328978(&msg, manager->channelId, &reply, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ab40);
#endif
#ifdef NON_MATCHING
u64 LuaSendTaskNetIntMessage(u64 luaState)
{
  if (lua_isnumber(luaState, -1) != 0) {
    f32 value = (f32)lua_tonumber(luaState, -1);
    SendTaskNetIntMessage((s32)value);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ab90);
#endif
#ifdef NON_MATCHING
u64 LuaTaskDelayAndDispatch(u64 luaState, u64 unused)
{
  struct TaskDelayState {
    u32 shouldDispatch;
    u32 delayCount;
    u32 field08;
  };

  (void)luaState;
  (void)unused;

  TaskDelayState state = *(const TaskDelayState*)gTasks_006EDFF4;
  while (state.delayCount != 0) {
    state.delayCount--;
  }
  if (state.shouldDispatch != 0) {
    OperatorDeleteArray((u64)state.shouldDispatch);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021abe0);
#endif
#ifdef NON_MATCHING
u64 LuaSetTaskIntVar(u64 luaState)
{
  if ((lua_isnumber(luaState, 1) != 0) && (lua_isnumber(luaState, 2) != 0)) {
    f32 index = (f32)lua_tonumber(luaState, 1);
    f32 value = (f32)lua_tonumber(luaState, 2);
    (&gTasks_006EDFF8)[(s32)index] = (u32)(s32)value;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ac60);
#endif
#ifdef NON_MATCHING
u8 LuaGetTaskIntVar(u64 luaState)
{
  s64 hasArg = lua_isnumber(luaState, 1);
  if (hasArg != 0) {
    f32 index = (f32)lua_tonumber(luaState, 1);
    lua_pushnumber((f32)(s32)(&gTasks_006EDFF8)[(s32)index], luaState);
  }
  return hasArg != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021acf0);
#endif
#ifdef NON_MATCHING
u64 LuaSetTaskBoolVar(u64 luaState)
{
  if ((lua_isnumber(luaState, 1) != 0) && (lua_type(luaState, 2) == 1)) {
    f32 index = (f32)lua_tonumber(luaState, 1);
    s64 flag = lua_toboolean(luaState, 2);
    (&gTasks_006EE000)[(s32)index] = (u32)(flag != 0);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ad68);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021AE00);
#endif
#ifdef NON_MATCHING
u64 LuaUpdateStreaming(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  TasksFn_003cbe38();
  return 0;
}
#else
extern "C" u64 LuaUpdateStreaming(u64 _a0, u64 _a1)
{
  TasksFn_003cbe38();
  return 0;
}
#endif
#ifdef NON_MATCHING
u32 LuaReadVector3ArgsAndReturnFalse(u64 luaState)
{
  f32 unusedVector[4];

  ReadLuaVector3((u64)unusedVector, luaState, 1, 1);
  lua_tonumber(luaState, 2);
  lua_tonumber(luaState, 3);
  lua_pushboolean(luaState, 0);
  return 1;
}
#else
extern "C" u32 LuaReadVector3ArgsAndReturnFalse(u64 param_1)
{
  u8 auStack_30 [32];
  
  ReadLuaVector3((u64)auStack_30,param_1,1,1);
  lua_tonumber(param_1,2);
  lua_tonumber(param_1,3);
  lua_pushboolean(param_1,0);
  return 1;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 LuaPushIsFlagZero(u64 luaState) {
  if (gTasks_00486E08 == 0) {
    lua_pushboolean(luaState, 1);
  } else {
    lua_pushboolean(luaState, 0);
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ae88);
#endif
#ifdef NON_MATCHING
u32 LuaPushCounterFloat(u64 luaState) {
  struct CounterState {
    u32 pad_00;
    u32 value;
  };
  CounterState* state = (CounterState*)CMenuPrefs_GetInstance();
  lua_pushnumber((f32)state->value, luaState);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021aec8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021AF30);
#endif
#ifdef NON_MATCHING
void ResetTaskScriptFlag(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  gTasks_004CD32C = 0;
}
#else
extern "C" void ResetTaskScriptFlag(u64 _a0, u64 _a1)
{
  gTasks_004CD32C = 0;
  return;
}
#endif
#ifdef NON_MATCHING
void TaskNoOpCallback(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
extern "C" void TaskNoOpCallback(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 ScriptCmdReadAndDispatch6(u64 script) {
  struct ScriptDispatchParams {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    s32 arg4;
    s32 arg5;
  };
  ScriptDispatchParams* params = (ScriptDispatchParams*)&ScriptParams;
  CRunningScript_CollectParameters(script, script + 0x10, 6, (u64)params);
  TasksFn_00256588(params->x, params->y, params->z, params->w, params->arg4, params->arg5, script);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021af58);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdCollect4Params(s32 script)
{
  CRunningScript_CollectParameters(script, script + 0x10, 4, (u64)&ScriptParams);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021afc8);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdCollect2AndDispatch(u64 script)
{
  CRunningScript_CollectParameters(script, (s32)script + 0x10, 2, (u64)&ScriptParams);
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc(0);
  }
  TasksFn_0023d570(pWorldLevel, ScriptParams, gTasks_0050DEFC);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021aff8);
#endif
#ifdef NON_MATCHING
struct ScriptCondState {
  u8 pad_00[0x206];
  u16 logicalOp;
  u8 pad_208;
  u8 condResult;
  u8 pad_20A[0x02];
  u8 notFlag;
};

u64 ScriptCmdCheckCondition(s32 script)
{
  ScriptCondState* state = (ScriptCondState*)script;
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  s64 status = TasksFn_0023d050(pWorldLevel);
  bool cond = (state->notFlag == 0) ? (status != 0) : (status != 1);

  u16 logicalOp = state->logicalOp;
  if (logicalOp == 0) {
    state->condResult = cond;
  } else {
    state->logicalOp = logicalOp - 1;
    if (logicalOp < 9) {
      state->condResult = (state->condResult != 0) ? cond : false;
    } else {
      state->condResult = (state->condResult == 0) ? cond : true;
      if (state->logicalOp < 0x15) {
        state->logicalOp = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b068);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdCheckConditionAlt(s32 script)
{
  ScriptCondState* state = (ScriptCondState*)script;
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  s64 status = TasksFn_002419f8(pWorldLevel);
  bool cond = (state->notFlag == 0) ? (status != 0) : (status != 1);

  u16 logicalOp = state->logicalOp;
  if (logicalOp == 0) {
    state->condResult = cond;
  } else {
    state->logicalOp = logicalOp - 1;
    if (logicalOp < 9) {
      state->condResult = (state->condResult != 0) ? cond : false;
    } else {
      state->condResult = (state->condResult == 0) ? cond : true;
      if (state->logicalOp < 0x15) {
        state->logicalOp = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b130);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021B1F8);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdSetPairFromParams(u64 script)
{
  CRunningScript_CollectParameters(script, (s32)script + 0x10, 2, 0x50def8);
  gTasks_004CD330 = ScriptParams;
  gTasks_004CD334 = gTasks_0050DEFC;
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b200);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdCollectAndUpdateCond(u64 script)
{
  ScriptCondState* state = (ScriptCondState*)script;
  CRunningScript_CollectParameters(script, (s32)script + 0x10, 1, 0x50def8);
  bool cond = (state->notFlag != 0);

  u16 logicalOp = state->logicalOp;
  if (logicalOp == 0) {
    state->condResult = cond;
  } else {
    state->logicalOp = logicalOp - 1;
    if (logicalOp < 9) {
      state->condResult = (state->condResult != 0) && cond;
    } else {
      state->condResult = (state->condResult != 0) || cond;
      if (state->logicalOp < 0x15) {
        state->logicalOp = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b258);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdCheckIntParamAndUpdateCond(u64 script)
{
  ScriptCondState* state = (ScriptCondState*)script;
  CRunningScript_CollectParameters(script, (s32)script + 0x10, 1, 0x50def8);
  bool cond = (CGame_currLevel == ScriptParams);
  if (state->notFlag != 0) {
    cond = !cond;
  }

  u16 logicalOp = state->logicalOp;
  if (logicalOp == 0) {
    state->condResult = cond;
  } else {
    state->logicalOp = logicalOp - 1;
    if (logicalOp < 9) {
      state->condResult = (state->condResult != 0) && cond;
    } else {
      state->condResult = (state->condResult != 0) || cond;
      if (state->logicalOp < 0x15) {
        state->logicalOp = 0;
      }
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b2f8);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdDrawLightBeam(u64 script)
{
  s32 scriptAddr = (s32)script;
  CRunningScript_CollectParameters(script, scriptAddr + 0x10, 0xd, 0x50def8);

  f32 radius = gTasks_0050DF24;
  u32 b = gTasks_0050DF18;
  u32 g = gTasks_0050DF14;
  u32 r = gTasks_0050DF10;
  u32 alpha = gTasks_0050DF1C;
  f32 coronaSize = gTasks_0050DF20;
  u32 skipCorona = gTasks_0050DF28 & 1;
  u32 skipLineOfSight = ((s32)gTasks_0050DF28 >> 1) & 1;

  f32 startPos[4];
  startPos[0] = ScriptParams;
  startPos[1] = gTasks_0050DEFC;
  startPos[2] = gTasks_0050DF00;
  startPos[3] = 0.0f;

  f32 dir[4];
  dir[0] = gTasks_0050DF04 - ScriptParams;
  dir[1] = gTasks_0050DF08 - gTasks_0050DEFC;
  dir[2] = gTasks_0050DF0C - gTasks_0050DF00;

  f32 lenSq = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
  f32 normDir[4];
  if (lenSq <= 0.0f) {
    normDir[0] = 1.0f;
    normDir[1] = dir[1];
    normDir[2] = dir[2];
  } else {
    f32 invLen = 1.0f / sqrtf(lenSq);
    normDir[0] = dir[0] * invLen;
    normDir[1] = dir[1] * invLen;
    normDir[2] = dir[2] * invLen;
  }

  s32 scriptParam = *(s32*)(scriptAddr + 0x10);
  s32 id = scriptAddr + scriptParam
         + FloatToInt(gTasks_0050DF04)
         + FloatToInt(gTasks_0050DF08)
         + FloatToInt(gTasks_0050DF0C)
         + FloatToInt(radius);

  f32 endPos[4];
  endPos[0] = startPos[0] + normDir[0] * 130.0f;
  endPos[1] = startPos[1] + normDir[1] * 130.0f;
  endPos[2] = startPos[2] + normDir[2] * 130.0f;

  f32 hitPos[4];
  hitPos[0] = startPos[0];
  hitPos[1] = startPos[1];
  hitPos[2] = startPos[2];
  hitPos[3] = startPos[3];

  f32 colPos[4];
  u8 colPoint[16];

  if (skipLineOfSight == 0 &&
      CWorld_ProcessLineOfSight(startPos, endPos, colPos, colPoint, 1, 0, 0, 0, 0, 0, 0, 0, 0) != 0) {
    hitPos[0] = colPos[0];
    hitPos[1] = colPos[1];
    hitPos[2] = colPos[2] + radius + radius;
    hitPos[3] = colPos[3];
    if (startPos[2] < hitPos[2]) {
      hitPos[2] = startPos[2];
    }
    CShadows_StoreStaticShadow(radius + radius, 0, 0, -(radius + radius), 12.0f, 1.0f, 80.0f, 0, id, 2,
                 gpShadowExplosionTex, hitPos, (s16)alpha, r & 0xff, g & 0xff, b & 0xff);
  }

  f32 lightPos[4];
  lightPos[0] = hitPos[0];
  lightPos[1] = hitPos[1];
  lightPos[2] = hitPos[2];
  lightPos[3] = hitPos[3];

  f32 lightDir[4];
  lightDir[0] = 0.0f;
  lightDir[1] = 0.0f;
  lightDir[2] = -1.0f;
  CPointLights_AddLight(radius + radius, (f32)(s32)r, (f32)(s32)g, (f32)(s32)b, 1, lightPos,
               lightDir, 1, 1);

  if (skipCorona == 0) {
    CCoronas_RegisterCorona(coronaSize * 3.0f, 50.0f, 0, 1.5f, id, r & 0xff, g & 0xff, b & 0xff,
                 alpha & 0xff, startPos, 0, 0);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b3c0);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdCollectAndStore1Param(u64 script)
{
  s32 paramAddr = (s32)script + 0x10;
  CRunningScript_CollectParameters(script, paramAddr, 1, 0x50def8);
  CRunningScript_StoreParameters(script, paramAddr, 1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b7a0);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdDispatchManager2Params(u64 script)
{
  CRunningScript_CollectParameters(script, (s32)script + 0x10, 2, 0x50def8);
  u32 arg0 = ScriptParams;
  u32 arg1 = gTasks_0050DEFC;
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  TasksFn_0023d3a0(pWorldLevel, arg0, arg1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b7f8);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdQueryManagerHandle(u64 script)
{
  s32 paramAddr = (s32)script + 0x10;
  CRunningScript_CollectParameters(script, paramAddr, 1, 0x50def8);
  u32 arg = ScriptParams;
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  u64 result = TasksFn_0023d158(pWorldLevel, arg);
  if ((s64)result >= 0) {
    result |= 0x1000000;
  }
  ScriptParams = (u32)result;
  CRunningScript_StoreParameters(script, paramAddr, 1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b870);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdQueryManagerValue(u64 script)
{
  s32 paramAddr = (s32)script + 0x10;
  CRunningScript_CollectParameters(script, paramAddr, 1, 0x50def8);
  u32 handle = ScriptParams;
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  u8 posOut[16];
  u32 valueOut[4];
  TasksFn_0023d1f0(pWorldLevel, handle, posOut, valueOut);
  ScriptParams = valueOut[0];
  CRunningScript_StoreParameters(script, paramAddr, 1);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b918);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdQueryManagerVector(u64 script)
{
  s32 paramAddr = (s32)script + 0x10;
  CRunningScript_CollectParameters(script, paramAddr, 1, 0x50def8);
  u32 handle = ScriptParams;
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  u32 vecOut[3];
  u8 valueOut[16];
  TasksFn_0023d1f0(pWorldLevel, handle, vecOut, valueOut);
  ScriptParams = vecOut[0];
  gTasks_0050DEFC = vecOut[1];
  gTasks_0050DF00 = vecOut[2];
  CRunningScript_StoreParameters(script, paramAddr, 3);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021b9b8);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdSetFloatFlagFromParam(s32 script)
{
  CRunningScript_CollectParameters(script, script + 0x10, 1, 0x50def8);
  if (ScriptParams == 0) {
    gTasks_00486520 = 0xbf800000;
  } else {
    gTasks_00486520 = 0;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ba78);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdSetBoolFlagFromParam(s32 script)
{
  CRunningScript_CollectParameters(script, script + 0x10, 1, 0x50def8);
  gTasks_0048A9C0 = (u32)(ScriptParams != 0);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bad0);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdRegisterCorona(s32 script)
{
  u32 pos[3];

  CRunningScript_CollectParameters(script, script + 0x10, 8, 0x50def8);
  f32 radius = gTasks_0050DF14;
  pos[0] = ScriptParams;
  pos[1] = gTasks_0050DEFC;
  pos[2] = gTasks_0050DF00;
  s32 scriptOffset = *(s32 *)(script + 0x10);
  s32 idX = FloatToInt(ScriptParams);
  u32 coronaType = gTasks_0050DF10;
  s32 idY = FloatToInt(pos[1]);
  u32 colorG = gTasks_0050DF08;
  u32 colorR = gTasks_0050DF04;
  s32 idZ = FloatToInt(pos[2]);
  CShadows_StoreStaticShadow(radius + radius, 0, 0, -radius + -radius, 12.0f, 1.0f, 200.0f, 0,
               script + scriptOffset + idX + idY + idZ, 1, gpFightRingTex, pos, (s16)coronaType,
               colorR & 0xff, colorG & 0xff, gTasks_0050DF0C & 0xff);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bb18);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdRegisterProjectedCorona(s32 script)
{
  f32 startPos[4];
  f32 dirNorm[4];
  f32 endPos[4];
  f32 hitPos[4];
  f32 coronaPos[4];
  u8 colPoint[16];

  CRunningScript_CollectParameters(script, script + 0x10, 9, 0x50def8);
  f32 radius = gTasks_0050DF14;
  startPos[0] = ScriptParams;
  startPos[1] = gTasks_0050DEFC;
  startPos[2] = gTasks_0050DF00;
  endPos[0] = gTasks_0050DF04 - ScriptParams;
  endPos[1] = gTasks_0050DF08 - gTasks_0050DEFC;
  endPos[2] = gTasks_0050DF0C - gTasks_0050DF00;
  f32 lenSq = endPos[0] * endPos[0] + endPos[1] * endPos[1] + endPos[2] * endPos[2];
  if (lenSq <= 0.0f) {
    dirNorm[0] = 1.0f;
    dirNorm[1] = endPos[1];
    dirNorm[2] = endPos[2];
  } else {
    f32 invLen = 1.0f / sqrtf(lenSq);
    dirNorm[0] = endPos[0] * invLen;
    dirNorm[1] = endPos[1] * invLen;
    dirNorm[2] = endPos[2] * invLen;
  }
  s32 scriptOffset = *(s32 *)(script + 0x10);
  s32 idX = FloatToInt(gTasks_0050DF04);
  u32 coronaType = gTasks_0050DF10;
  s32 idY = FloatToInt(gTasks_0050DF08);
  s32 idZ = FloatToInt(gTasks_0050DF0C);
  s32 idR = FloatToInt(radius);
  endPos[0] = startPos[0] + dirNorm[0] * 130.0f;
  endPos[1] = startPos[1] + dirNorm[1] * 130.0f;
  endPos[2] = startPos[2] + dirNorm[2] * 130.0f;
  coronaPos[0] = startPos[0];
  coronaPos[1] = startPos[1];
  coronaPos[2] = startPos[2];
  s64 hit = CWorld_ProcessLineOfSight(startPos, endPos, hitPos, colPoint, 1, 0, 0, 0, 0, 0, 0, 0, 0);
  if (hit != 0) {
    coronaPos[0] = hitPos[0];
    coronaPos[1] = hitPos[1];
    coronaPos[2] = hitPos[2] + radius + radius;
    if (startPos[2] < coronaPos[2]) {
      coronaPos[2] = startPos[2];
    }
    CShadows_StoreStaticShadow(radius + radius, 0, 0, -radius + -radius, 12.0f, 1.0f, 120.0f, 0,
                 script + scriptOffset + idX + idY + idZ + idR, 1, gpShadowPedTex, coronaPos,
                 (s16)coronaType, 0, 0, 0);
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bc50);
#endif
#ifdef NON_MATCHING
u64 ScriptCmdSetByteFlagFromParam(s32 script)
{
  CRunningScript_CollectParameters(script, script + 0x10, 1, 0x50def8);
  gTasks_004CD2DC = (u8)ScriptParams;
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bf10);
#endif
#ifdef NON_MATCHING
struct RbTreeNode {
  u32 color;
  RbTreeNode* parent;
  RbTreeNode* left;
  RbTreeNode* right;
  s32 key;
  void* value;
};

struct RbTreeMap {
  u32 pad_00;
  RbTreeNode* header;
  s32 size;
};

struct RbTreePair {
  s32 key;
  u32 value;
};

struct RbTreeEntryVtable {
  u8 pad_00[0x18];
  u64 (*onInsert)();
};

struct RbTreeEntry {
  s16 key;
  u8 pad_02[0x4E];
  RbTreeEntryVtable* vtable;
};

struct TaskSubObjectHolder {
  u8 pad_00[0x18];
  u32 subObject;
};

u32 RbTreeFindOrCreateEntry(u64 mapPtr, s32 key) {
  RbTreeMap* map = (RbTreeMap*)(u32)mapPtr;
  RbTreeNode* header = map->header;
  RbTreeNode* pos = header;
  RbTreeNode* cur = header->parent;

  if (cur != NULL) {
    while (cur != NULL) {
      if (cur->key < key) {
        cur = cur->right;
      } else {
        pos = cur;
        cur = cur->left;
      }
    }
  }

  RbTreeEntry* existing = (RbTreeEntry*)pos->value;
  if (pos == header || (s64)existing->key != (s64)key) {
    RbTreeNode* hint = pos;
    u64 mem = AllocMemory(0x54);
    u32 entry = TasksFn_003aa3d8(mem, key);
    RbTreePair pairA;
    RbTreePair pairB;
    pairA.key = key;
    pairA.value = entry;
    pairB.key = key;
    pairB.value = entry;
    RbTreeNode* inserted = NULL;
    TasksFn_00476c40(&inserted, mapPtr, &hint, &pairA);
    pos = inserted;
    RbTreeEntry* insertedEntry = (RbTreeEntry*)inserted->value;
    insertedEntry->vtable->onInsert();
  }

  return (u32)pos->value;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021bf50);
#endif
#ifdef NON_MATCHING
void RbTreeEraseByKey(u64 mapPtr, s32 key) {
  RbTreeMap* map = (RbTreeMap*)(u32)mapPtr;
  RbTreeNode* header = map->header;

  RbTreeNode* first = header;
  RbTreeNode* cur = header->parent;
  while (cur != NULL) {
    if (cur->key < key) {
      cur = cur->right;
    } else {
      first = cur;
      cur = cur->left;
    }
  }

  RbTreeNode* last = header;
  cur = header->parent;
  while (cur != NULL) {
    if (key < cur->key) {
      last = cur;
      cur = cur->left;
    } else {
      cur = cur->right;
    }
  }

  for (RbTreeNode* it = first; it != last; it = (RbTreeNode*)TasksFn_004766a8(it)) {
  }

  if (first == header->left && last == header) {
    if (map->size != 0) {
      TasksFn_0046fd28(mapPtr, (u32)header->parent);
      header->left = header;
      header->parent = NULL;
      header->right = header;
      map->size = 0;
    }
    return;
  }

  RbTreeNode* it = first;
  while (it != last) {
    RbTreeNode* next = (RbTreeNode*)TasksFn_004766a8(it);
    s64 removed = TasksFn_00476eb8(it, &header->parent, &header->left, &header->right);
    if (removed != 0) {
      StlPoolFree(removed, 0x18);
    }
    map->size--;
    it = next;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c048);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021C1E0);
#endif
#ifdef NON_MATCHING
void InitTaskSubObject(s32 holderPtr) {
  TaskSubObjectHolder* holder = (TaskSubObjectHolder*)holderPtr;
  u64 mem = AllocMemory(0x14);
  holder->subObject = TasksFn_004019d0(mem);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c1f8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021C230);
#endif
#ifdef NON_MATCHING
void TaskSubsystemNoOpCallback1(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
extern "C" void TaskSubsystemNoOpCallback1(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
void TaskSubsystemNoOpCallback2(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
extern "C" void TaskSubsystemNoOpCallback2(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
void TaskSubsystemNoOpCallback3(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
extern "C" void TaskSubsystemNoOpCallback3(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".word 0\n.word 0\n");
#ifdef NON_MATCHING
void TaskSubsystemNoOpCallback4(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
void TaskSubsystemNoOpCallback4(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 SetTaskPendingFlag(u64 unused0, u64 unused1) {
  (void)unused0;
  (void)unused1;
  gTasks_0048A62C = 1;
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c260);
#endif
#ifdef NON_MATCHING
void FlushTaskStreamingAndQueue(u64 unused0, u64 unused1) {
  (void)unused0;
  (void)unused1;
  CStreaming_LoadAllRequestedModels(0);
  s32 streamState = pWorldLevel;
  if (streamState == 0) {
    CWorldLevel_Alloc();
    streamState = pWorldLevel;
  }
  while (TasksFn_002419f8(streamState) == 0) {
    TasksFn_002411d0(streamState, 1);
  }
  TasksFn_003cd8a0();
  if (TasksFn_002bc1c8(0x51f420) != 0) {
    TasksFn_002bc220(0x51f420);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c270);
#endif
#ifdef NON_MATCHING
u64 RunTaskFlushAndDispatch(u64 arg0, u64 arg1) {
  if (gTasks_00486E14 != 0) {
    gTasks_00486E14 = 0;
    return 0;
  }
  gTasks_00486E14 = 1;
  FlushTaskStreamingAndQueue();
  TasksFn_002bcfc0(0x51f420);
  TasksFn_002e5900();
  CStreaming_MakeSpaceFor(arg1);
  TasksFn_003cd8a0();
  TasksFn_002bcfc0(0x51f420);
  TasksFn_002e5900();
  gTasks_00486E14 = 0;
  return TasksFn_002bc730(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c300);
#endif
#ifdef NON_MATCHING
void ResetTaskStreamingQueues(u64 arg0, u64 arg1) {
  TasksFn_002aacb8(0x51c660, 0);
  TasksFn_002aac20(0x51c660, 0);
  TasksFn_002bc730(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c3a8);
#endif
#ifdef NON_MATCHING
void RunTaskWorldLevelDispatch(u64 arg0, u64 arg1)
{
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  TasksFn_0023ce30(pWorldLevel);
  TasksFn_002bc730(arg0, arg1);
}
#else
void RunTaskWorldLevelDispatch(u64 param_1, u64 param_2)
{
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  TasksFn_0023ce30(pWorldLevel);
  TasksFn_002bc730(param_1,param_2);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
struct TaskPoolHeader {
  u8 pad_00[0x08];
  s32 size;
};

struct TaskPoolEntity {
  u8 pad_00[0x5c];
  u8* vtable;
};

typedef u64 (*TaskEntityDispatchFn)(s64, s32);

u64 FlushTaskPoolsAndDispatch(u64 arg0, u64 arg1) {
  if (gTasks_00486E18 != 0) {
    gTasks_00486E18 = 0;
    return 0;
  }

  gTasks_00486E18 = 1;
  s64 prevState = CSimpleAllocator_GetFreeSpace(arg0);

  TaskPoolHeader* pedPool = (TaskPoolHeader*)ms_pPedPool;
  for (s32 i = 0; i < pedPool->size; i++) {
    s64 entity = CPedPool_GetAt((s32)pedPool, i);
    if (entity != 0 && TasksFn_001ffa80(entity) != 0) {
      CWorld_Remove(entity, 1);
      TaskEntityDispatchFn dispatch = *(TaskEntityDispatchFn*)(((TaskPoolEntity*)entity)->vtable + 0x10);
      dispatch(entity, 3);
    }
  }

  TaskPoolHeader* vehiclePool = (TaskPoolHeader*)ms_pVehiclePool;
  for (s32 i = 0; i < vehiclePool->size; i++) {
    s64 entity = CVehiclePool_GetAt((s32)vehiclePool, i);
    if (entity != 0 && CVehicle_CanBeDeleted(entity) != 0) {
      CWorld_Remove(entity, 1);
      TaskEntityDispatchFn dispatch = *(TaskEntityDispatchFn*)(((TaskPoolEntity*)entity)->vtable + 0x10);
      dispatch(entity, 3);
    }
  }

  if (CSimpleAllocator_GetFreeSpace(arg0) != prevState) {
    gTasks_00486E18 = 0;
  }
  return TasksFn_002bc730(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c468);
#endif
#ifdef NON_MATCHING
u64 InitTaskMemoryAndCallbacks(u64 arg0, u64 arg1) {
  TasksFn_002bcc50(0x51f420, 0x21c300);
  TasksFn_002bcc50(0x51c660, 0x21c3a8);
  TasksFn_002bcc50(GetMainHeap(), 0x21c468);
  TasksFn_002bcc50(0x6f3db8, 0x21c408);

  struct PoolBucketConfig {
    s32 blockSize;
    s32 poolSize;
  };
  static const PoolBucketConfig kPoolBuckets[] = {
      {0x04, 0x2000},  {0x08, 0x0400},  {0x0c, 0x0c00},  {0x10, 0x0c00},
      {0x18, 0x0c00},  {0x20, 0x0800},  {0x28, 0x3c00},  {0x30, 0x0c00},
      {0x38, 0xf400},  {0x40, 0x0800},  {0x50, 0x1800},  {0x60, 0x1000},
      {0x70, 0xa000},  {0x80, 0x2800},  {0x90, 0x1800},  {0xa0, 0x0800},
      {0xb0, 0x45000}, {0xc0, 0x0800},  {0xd0, 0x1800},  {0xe0, 0x2800},
      {0xf0, 0x8800},  {0x100, 0x5800},
  };
  for (u32 i = 0; i < sizeof(kPoolBuckets) / sizeof(kPoolBuckets[0]); i++) {
    TasksFn_002bd0c8(GetMainHeap(), kPoolBuckets[i].blockSize, kPoolBuckets[i].poolSize);
  }

  TasksFn_00408028(TasksFn_0046e278());
  ResetTaskSubsystemsAndTimers();
  CFileMgr_BuildDiscIndex();
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc();
  }
  TasksFn_0023ba70(pWorldLevel);
  if (gpFrontendSource == 0) {
    FrontendSource_Alloc();
  }
  gTasks_00486E1C = 0;
  if (TasksFn_002d78e0(0x14, 0) != 0) {
    TasksFn_002e5688(0x51f420);
    InitTaskGraphicsAndBuffers();
    ResetTaskScratchpadAndBuffers();
    FinishTaskDisplaySetup(0);
    TasksFn_003b9ae0();
    RunTaskMainLoop();
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c5e8);
#endif
#ifdef NON_MATCHING
u64 TryInitTaskMemoryAndCallbacks(u64 arg0, u64 arg1)
{
  TasksFn_004431d8();
  if (SetTaskPendingFlag(arg0, arg1) == 0) {
    return 0;
  }
  return InitTaskMemoryAndCallbacks(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c928);
#endif
#ifdef NON_MATCHING
void ResetTaskSubsystemsAndTimers(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  struct TaskSubsystemState {
    u8 pad_00[0x92];
    u16 resetFlag;
  };

  TasksFn_00179230();
  TaskSubsystemNoOpCallback3();
  TasksFn_00179268();
  TaskSubsystemNoOpCallback1();
  TaskSubsystemNoOpCallback2();
  TaskSubsystemNoOpCallback5();
  TasksFn_002836b0();

  TaskSubsystemState* state = (TaskSubsystemState*)GetPad(0);
  state->resetFlag = 0;

  u32* timerCounter = (u32*)CMenuPrefs_GetInstance();
  *timerCounter = 0;

  gTasks_00489F84 = 0;
  gTasks_00489F88 = 0;
  CGame_nastyGame = 1;

  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }
  TasksFn_002af100(gpMenuPrefs, 0);

  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }
  TasksFn_002af660(gpMenuPrefs, 0);

  TasksFn_00277d00(0x510480);
  CGame_nastyGame = 1;
  gTasks_00489F84 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c980);
#endif
#ifdef NON_MATCHING
void ResetTaskScratchpadAndBuffers(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  TasksFn_0040d7d8();
  TasksFn_0040d8b8(0x4ac5f8, 0, 1000000);
  TasksFn_0040d8b8(0x4ac618, 0, 10);
  TasksFn_0040d898();
  ZeroMemory(0x70000000, 0, 0x4000);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ca70);
#endif
#ifdef NON_MATCHING
void FinishTaskDisplaySetup(s32 mode)
{
  if (mode == 1) {
    InitTaskRenderMode(0);
    gTasks_00486DF8 = 1;
  } else {
    if (gTasks_00486DF8 == 0) {
      InitTaskRenderMode(0);
    } else if (gTasks_0048A670 != 0) {
      TasksFn_00370480(3, 3, 640, 448, 0, 640, 448, 0, 0x31);
      TasksFn_003321f0();
    }
    LoadingScreen(0, 0, gTasks_004AC638, 0);
    LoadingScreen(0, 0, 0, 0);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021cad0);
#endif
#ifdef NON_MATCHING
struct TaskGlobalContext {
  u8 pad_00[0x30];
  u32 state30;
};

void InitTaskGraphicsAndBuffers(u64 unused0, u64 unused1)
{
  u64 forceInit = 0;
  u64 initResult = TasksFn_00277688(0x510480, 0);
  for (s32 i = 99; i >= 0; i--) {
    CPad_UpdatePads();
  }
  if ((CPad_bDisplayNoControllerMessage != 0) || (CPad_bObsoleteControllerMessage != 0)) {
    initResult = 1;
    forceInit = 1;
  }
  if (initResult == 0) {
    gTasks_0048A668 = 1;
  } else if (initResult < 4) {
    if (gTextObject == 0) {
      u64 buf = AllocMemory(5000);
      gTextObject = CText_Construct(buf);
    }
    TasksFn_003fb130(gTextObject);
    if (gTextObject == 0) {
      u64 buf = AllocMemory(5000);
      gTextObject = CText_Construct(buf);
    }
    TasksFn_003fa960(gTextObject);
    gTasks_0048A66C = 1;
    FinishTaskDisplaySetup(1);
    u64 ctx = CMenuManager_GetInstance();
    TasksFn_003b8320(ctx);
    RwRenderStateSet(9, 6);
    ctx = CMenuManager_GetInstance();
    TasksFn_003b7c80(ctx, forceInit);
    gTasks_0048A66C = 0;
    TasksFn_003f3c20();
    ctx = CMenuManager_GetInstance();
    TasksFn_003b83d8(ctx);
    TasksFn_003325f0();
    TasksFn_00370668();
    TasksFn_00317930(0x520f90);
    gTasks_0048A670 = 1;
    TaskGlobalContext* globalCtx = reinterpret_cast<TaskGlobalContext*>(CMenuManager_GetInstance());
    globalCtx->state30 = 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021cb98);
#endif
#ifdef NON_MATCHING
void TaskSubsystemNoOpCallback5(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
void TaskSubsystemNoOpCallback5(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
struct TaskRgbaColor {
  u8 r;
  u8 g;
  u8 b;
  u8 a;
};

u32 ClearAndFadeTaskCamera(u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2, s16 alpha)
{
  TaskRgbaColor colors[2];
  u8 rect[16];

  TasksFn_002653f0();
  u8 alphaByte = (u8)alpha;
  colors[0].r = r1;
  colors[0].g = g1;
  colors[0].b = b1;
  colors[0].a = alphaByte;
  colors[1].r = r2;
  colors[1].g = g2;
  colors[1].b = b2;
  colors[1].a = alphaByte;

  f32 viewWindow = Tan(CDraw_ms_fFOV * 0.008726647f);
  TasksFn_001ab9e0(viewWindow, CDraw_ms_fAspectRatio, Scene_camera, 0);
  TasksFn_0036ebf8(Scene_camera);
  if (TasksFn_002d7870(Scene_camera) == 0) {
    return 0;
  }

  TasksFn_0018f4a0(Scene_camera, &colors[0], 6);
  CSprite2d_InitPerFrame();
  if (alpha != 0) {
    CRect_Init(0, 0, 640.0f, 448.0f, rect);
    TasksFn_003e0c18(rect, &colors[1], &colors[1], &colors[0], &colors[0]);
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021cd20);
#endif
#ifdef NON_MATCHING
u32 SetupTaskCameraAndFade(s16 fadeR1, s16 fadeG1, s16 fadeB1, s16 fadeR2, s16 fadeG2, s16 fadeB2, s16 fadeAlpha)
{
  f32 halfFovTan = Tan(CDraw_ms_fFOV * 0.008726647f);
  TasksFn_002653f0();
  TasksFn_001ab9e0(halfFovTan, CDraw_ms_fAspectRatio, Scene_camera, 0);
  TasksFn_0036ebf8(Scene_camera);
  if (TasksFn_002d7870(Scene_camera) == 0) {
    return 0;
  }

  bool useSpecialClear = false;
  s16 camMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
  if (camMode == CCam::MODE_1STPERSON && FindPlayerVehicle() != 0) {
    CVehicle* playerVehicle = reinterpret_cast<CVehicle*>(FindPlayerVehicle());
    s32 vehicleType = playerVehicle->m_vehType;
    useSpecialClear = (u32)(vehicleType - 4) < 2;
  }

  if (useSpecialClear) {
    TasksFn_0018f4a0(Scene_camera, &gTasks_004FF858, 7);
  } else {
    TasksFn_0018f4a0(Scene_camera, &gTasks_004FF858, 6);
  }

  TasksFn_003814a0(&TheCamera);
  RwRenderStateSet(1, gpWaterRaster);
  RwRenderStateSet(7, 2);
  TasksFn_0018ddc0(fadeR1, fadeG1, fadeB1, fadeR2, fadeG2, fadeB2, fadeAlpha);
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ce80);
#endif
#ifdef NON_MATCHING
void RenderTaskClouds(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  TasksFn_0018e380();
}
#else
void RenderTaskClouds(u64 _a0, u64 _a1)
{
  TasksFn_0018e380();
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void RenderTaskFadeOverlay(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  CMenuManager* menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
  if (CMenuManager_GetIsMenuActive(menu) != 0) {
    menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
    if (menu->m_unk58 == 0) {
      gTasks_00486DE0 = 0;
      return;
    }
  }

  if (gTasks_00486DE0 == 0 && gTasks_0048748F == 0) {
    if (gpMenuPrefs == 0) {
      MenuPrefs_Initialise(0);
    }
    if (TasksFn_002af108(gpMenuPrefs) > 0xff) {
      return;
    }
  }

  u64 overlayTex = (u64)LoadSplash(NULL);
  u32 fadeAlpha = (u32)gTasks_0048748F;
  CRect rect;
  CRect rectCopy;
  CRect_Ctor(&rectCopy);
  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }

  u32 camFade = TasksFn_002af108(gpMenuPrefs);
  if (camFade > 0x100) {
    camFade = 0x100;
  }
  if (TheCamera.m_bFadeToBlack != 0) {
    fadeAlpha = 0;
  }
  if (camFade < 0x33) {
    camFade = 0x32;
  }

  CRGBA color;
  if (fadeAlpha + 0x100 == camFade) {
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
  } else {
    s32 denom = (fadeAlpha + 0x100) - camFade;
    s32 blendNum = (0x100 - fadeAlpha) * camFade;
    s32 blendAdj = (blendNum < 0) ? (blendNum + 0xff) : blendNum;
    s32 baseAlpha = 0xff - (blendAdj >> 8);
    if (baseAlpha < 0) {
      baseAlpha = 0;
    }
    u32 alphaByte = baseAlpha & 0xff;
    s32 scaledAlpha = alphaByte + (s32)((f32)alphaByte * 0.234375f);
    if (scaledAlpha > 0xff) {
      scaledAlpha = 0xff;
    }

    color.r = (u8)((s32)(gTasks_0048748C * fadeAlpha) / denom);
    color.g = (u8)((s32)(gTasks_0048748D * fadeAlpha) / denom);
    color.b = (u8)((s32)(gTasks_0048748E * fadeAlpha) / denom);
    color.a = (u8)scaledAlpha;
  }

  const f32 screenWidth = 480.0f;
  const f32 screenHeight = 272.0f;
  CRect_Init(0, 0, screenWidth, screenHeight, &rect);
  rectCopy = rect;
  CSprite2d_DrawRect(&rectCopy, &color, 1);

  if (gTasks_0048748F != 0 && TheCamera.m_bFadeToBlack != 0) {
    color.r = 0xff;
    color.g = 0xff;
    color.b = 0xff;
    color.a = gTasks_0048748F;
    CRect_Init(0, 0, screenWidth, screenHeight, &rect);
    TasksFn_003dffd0(overlayTex, &rect, &color, &color, &color, &color);
    return;
  }

  gTasks_00486DE0 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d068);
#endif
#ifdef NON_MATCHING
void RenderTaskLoadingScreen(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  if (gTextObject == 0) {
    u64 promptText = AllocMemory(5000);
    gTextObject = CText_Construct(promptText);
  }

  if (TasksFn_003fb400(gTextObject) == 0) {
    return;
  }

  f32 waitDelay = (gTasks_00486E28 != 0) ? 5.0f : 1.0f;
  m_CodePause = IsLoadingScreenTextActive();
  s32 prevShowPrompt = gTasks_00486E30;
  gTasks_00486E30 = 0;

  bool isWhiteFade = (gTasks_0048748C == -1) && (gTasks_0048748D == -1) && (gTasks_0048748E == -1);

  if (gTasks_00486E24 != 0.0f) {
    CMenuManager* menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
    if (CMenuManager_GetIsMenuActive(menu) == 0) {
      bool allowPrompt = true;
      if (isWhiteFade) {
        allowPrompt = false;
        CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
        if (playerPed != 0) {
          s32 pedState = playerPed->m_nPedState;
          if (pedState == 0x39 || pedState == 0x3a || pedState == 0x41) {
            allowPrompt = true;
          }
        }
      }

      f32 currentTime = (f32)TasksFn_002f4de8();
      if (allowPrompt && (currentTime - gTasks_00486E24 > waitDelay)) {
        gTasks_00486E30 = 1;
        f32 elapsed = currentTime - gTasks_00486E24;
        if (prevShowPrompt == 0) {
          currentTime = (f32)TasksFn_002f4de8();
          gTasks_00486E24 = currentTime - waitDelay;
          elapsed = waitDelay;
        }
        f32 wave = (f32)fmodf((elapsed + elapsed) - 1.0f, 2.0f);
        gTasks_00486E2C = fabsf(wave - 1.0f) * 255.0f;
      }
    }
  }

  if (gTasks_00486E30 == 0 && gTasks_00486E2C != 0.0f) {
    gTasks_00486E2C -= 32.0f;
    if (gTasks_00486E2C < 0.0f) {
      gTasks_00486E2C = 0.0f;
    }
  }

  bool showLoadingText = false;
  if (IsLoadingScreenTextActive() == 0) {
    gTasks_00486E38 = 0.0f;
  } else {
    if (gTasks_00486E38 == 0.0f) {
      gTasks_00486E38 = (f32)TasksFn_002f4de8();
    }
    f32 currentTime = (f32)TasksFn_002f4de8();
    if (currentTime - gTasks_00486E38 > 2.0f) {
      showLoadingText = true;
    }
  }

  u8 colorBuf[16];
  u8 rectBuf[16];
  u8 bgColor[4];
  u8 barColor[12];

  if (showLoadingText || gTasks_00486E2C != 0.0f) {
    Font_SetStyle(1);
    Font_Reset();

    if (showLoadingText) {
      if (isWhiteFade) {
        RGBA_Make(colorBuf, 0, 0, 0, 0xff);
      } else {
        RGBA_Make(colorBuf, 0xed, 0x82, 0xb4, 0xff);
      }
      Font_SetColor(colorBuf);
      Font_SetJustify(2);

      u64 fontStyle = GetPad(0);
      TasksFn_00285258(fontStyle, 0);
      Rect_Set(24.0f, 16.0f, 456.0f, 256.0f, rectBuf);
      Font_DrawRect(rectBuf);

      if (gTasks_00486E24 != 0.0f) {
        CRect_Init(0, 0, 480.0f, 272.0f, colorBuf);
        SetRGBA(bgColor, 0, 0, 0, 0xff);
        CSprite2d_DrawRect(colorBuf, bgColor, 1);
      }

      CMenuManager* menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      if (CMenuManager_GetIsMenuActive(menu) != 0) {
        CRect_Init(0, 76.0f, 480.0f, 196.0f, colorBuf);
        SetRGBA(barColor, 0x32, 0x32, 0x32, 0xd2);
        CSprite2d_DrawRect(colorBuf, barColor, 1);
      }

      Rect_Set(20.0f, 0, 460.0f, 272.0f, colorBuf);
      s32 lineCount = CFont_CountLines(gTasks_00486E84, 0, colorBuf, 1);
      s32 lineHeight = TasksFn_003f4110();
      Font_PrintString(gTasks_00486E84, 0, (s32)(136.0f - (f32)(lineCount * lineHeight) * 0.5f));

      menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      if (CMenuManager_GetIsMenuActive(menu) != 0 && gTasks_00486E34 == 1) {
        CMenuManager* activeMenu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
        s32 audioState = activeMenu->m_unk4C;
        if (audioState == 0 || audioState == 3) {
          gTasks_00486E34 = audioState;
        }
      }
      menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      TasksFn_003b6910(menu, 2);
    }

    if (gTasks_00486E2C != 0.0f) {
      Font_SetJustify(4);
      Rect_Set(24.0f, 16.0f, 456.0f, 256.0f, colorBuf);
      Font_DrawRect(colorBuf);
      Font_SetStyle(0);

      u32 promptAlpha = (s32)gTasks_00486E2C & 0xff;
      if (isWhiteFade) {
        RGBA_Make(colorBuf, 0, 0, 0, promptAlpha);
      } else {
        RGBA_Make(colorBuf, 0xed, 0x82, 0xb4, promptAlpha);
      }
      Font_SetColor(colorBuf);

      if (gTextObject == 0) {
        u64 promptText = AllocMemory(5000);
        gTextObject = CText_Construct(promptText);
      }
      u64 promptStr = TasksFn_003fb3e0(gTextObject);
      Font_PrintString(promptStr, 0x18, 0x10);
    }
  } else {
    CMenuManager* menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
    if (CMenuManager_GetIsMenuActive(menu) != 0 && (gTasks_00486E34 == 0 || gTasks_00486E34 == 3)) {
      menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      TasksFn_003b6910(menu, gTasks_00486E34);
      gTasks_00486E34 = 1;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d350);
#endif
#ifdef NON_MATCHING
void UpdateLoadingScreenFrame(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  if ((s32)TasksFn_003703a8() == gTasks_004FF7D0) {
    return;
  }
  gTasks_004FF7D0 = (s32)TasksFn_003703a8();
  if (TasksFn_00108640() != 0) {
    return;
  }

  if (gTextObject == 0) {
    u64 textMemory = AllocMemory(5000);
    gTextObject = (s32)CText_Construct(textMemory);
  }
  if (TasksFn_003fb400(gTextObject) == 0) {
    return;
  }
  if (gTasks_00486E24 == 0.0f && IsLoadingScreenTextActive() == 0) {
    return;
  }
  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xff) == 0) {
    return;
  }

  CSprite2d_InitPerFrame();
  Init2DRenderState();
  RenderTaskFadeOverlay();
  TasksFn_0021f900();
  EndTaskFrame(1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d9e0);
#endif
#ifdef NON_MATCHING
void EndTaskFrame(s64 frameMode)
{
  if (frameMode != 0) {
    s32 cameraState = (s32)TasksFn_00377418(&TheCamera);
    if (cameraState == 2) {
      if (gTasks_00486E24 == 0.0f) {
        gTasks_00486E24 = (f32)TasksFn_002f4de8();
      }
    } else {
      cameraState = (s32)TasksFn_00377418(&TheCamera);
      if (cameraState == 0) {
        gTasks_00486E24 = 0.0f;
      } else {
        cameraState = (s32)TasksFn_00377418(&TheCamera);
        if (cameraState == 1 && TheCamera.m_fFLOATingFade < 240.0f) {
          gTasks_00486E24 = 0.0f;
        }
      }
    }
  } else {
    gTasks_00486E24 = 0.0f;
  }

  TaskNoOpCallback();
  TasksFn_0018f1c8(Scene_camera);
  TasksFn_002d7850(Scene_camera);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dad8);
#endif
#ifdef NON_MATCHING
u32 IsTaskRenderModeAvailable()
{
  return 1;
}
#else
u32 IsTaskRenderModeAvailable(u64 _a0, u64 _a1)
{
  return 1;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 InitTaskRenderMode(u64 arg0)
{
  (void)arg0;
  if (TasksFn_002d79f0() != 0) {
    return TasksFn_003b99f8();
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dbb0);
#endif
#ifdef NON_MATCHING
u32 IsTaskSplashScreenActive(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  return gTasks_00486DE0;
}
#else
u32 IsTaskSplashScreenActive(u64 _a0, u64 _a1)
{
  return gTasks_00486DE0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
CSprite2d* LoadSplash(const char* name)
{
  if (name == NULL) {
    return &gTasks_004FF868;
  }

  gTasks_00486DE0 = 1;
  s32 txdSlot = CTxdStore_FindTxdSlot(gTasks_004AC640);
  if (txdSlot == -1) {
    txdSlot = (s32)TasksFn_003a57c8(gTasks_004AC640);
  }

  TxdDef* slot = NULL;
  if (txdSlot >= 0) {
    slot = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlot);
  }

  RwTexture* texture = NULL;
  if (slot != NULL && slot->texDict != NULL) {
    texture = (RwTexture*)TasksFn_00346a80(slot->texDict, name);
  }

  if (texture == NULL || texture->raster == NULL) {
    DestroySplashScreen();

    TaskTempString filename;
    filename.m_nLength = 0;
    filename.m_pData = gEmptyString;
    TasksFn_00470d40(&filename, gTasks_004AC648);
    TasksFn_00470d40(&filename, name);
    TasksFn_00470d40(&filename, gTasks_004AC660);
    TasksFn_003a5fd8(filename.m_pData, txdSlot);

    TxdDef* loadedSlot = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlot);
    TasksFn_00346a00(loadedSlot->texDict);
    gTasks_004FF868.m_pTexture = (RwTexture*)TasksFn_00346b80(name);
    CStreaming_RegisterPointer(&gTasks_004FF868, 1, 1);

    if (filename.m_pData != gEmptyString) {
      HeapFree(GetMainHeap(), filename.m_pData);
    }
  }

  CMenuManager* menu = (CMenuManager*)CMenuManager_GetInstance();
  if (menu->m_unk5C != 0) {
    menu = (CMenuManager*)CMenuManager_GetInstance();
    TasksFn_003b7860(menu);
  }
  return &gTasks_004FF868;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dbf0);
#endif
#ifdef NON_MATCHING
void DestroySplashScreen()
{
  gTasks_00486DE0 = 0;
  s32 txdSlot = CTxdStore_FindTxdSlot(gTasks_004AC640);
  if (txdSlot == -1) {
    return;
  }

  TxdDef* slot = NULL;
  if (txdSlot >= 0) {
    slot = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlot);
  }
  if (slot != NULL && slot->texDict != NULL) {
    CStreaming_UnregisterPointer(&gTasks_004FF868, 1);
    gTasks_004FF868.m_pTexture = NULL;
    TasksFn_003a5a30(txdSlot);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021de00);
#endif
#ifdef NON_MATCHING
const char* GetRandomSplashScreen()
{
  if (gTasks_00486E4C == -1) {
    s64 index = TasksFn_00443bc8(GetRandomNumber(), 6);
    gTasks_00486E4C = (s32)((u64)(index << 1) >> 0x20);
  }

  s64 choice = TasksFn_00443bc8(GetRandomNumber(), 2);
  s32 baseIndex = gTasks_00486E4C * 2;
  gTasks_00486E4C = gTasks_00486E4C + 1;
  if (gTasks_00486E4C == 6) {
    gTasks_00486E4C = 0;
  }

  FormatString(gTasks_004FF7D8, gTasks_004AC668,
               gTasks_00486E40[(s32)((u64)(choice << 1) >> 0x20) + baseIndex]);
  return gTasks_004FF7D8;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021deb0);
#endif
#ifdef NON_MATCHING
const char* GetLevelSplashScreen(s32 level)
{
  (void)level;
  return gTasks_00486E54;
}
#else
u64 GetLevelSplashScreen(u64 _a0, u64 _a1)
{
  return (u64)gTasks_00486E54;
}
#endif
#ifdef NON_MATCHING
void ResetLoadingScreenBar()
{
  if (gTasks_00486E04 != 3.0f) {
    gTasks_00486E04 = 0.0f;
  }
}
#else
void ResetLoadingScreenBar(u64 _a0, u64 _a1)
{
  if (gTasks_00486E04 != 3.0f) {
    gTasks_00486E04 = 0.0f;
  }
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void DrawLoadingScreenBar(f32 progress)
{
  CRect rect;
  CRGBA color;

  gTasks_00488370 = 0;

  CRect_Init(34.0f, 248.0f, 151.0f, 258.0f, &rect);
  SetRGBA(&color, 0, 0, 0, 0xcc);
  CSprite2d_DrawRect(&rect, &color, 1);

  CRect_Init(31.0f, 245.0f, 148.0f, 255.0f, &rect);
  SetRGBA(&color, 0, 0, 0, 0xff);
  CSprite2d_DrawRect(&rect, &color, 1);

  CRect_Init(32.0f, 246.0f, 147.0f, 254.0f, &rect);
  SetRGBA(&color, 0xff, 0xff, 0xff, 0xff);
  CSprite2d_DrawRect(&rect, &color, 1);

  CRect_Init(32.0f, 246.0f, progress * 115.0f + 32.0f, 254.0f, &rect);
  SetRGBA(&color, 0xed, 0x82, 0xb4, 0xff);
  CSprite2d_DrawRect(&rect, &color, 1);

  gTasks_00488370 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dfb0);
#endif
#ifdef NON_MATCHING
void SetLoadingScreenText(s32 textId)
{
  gTasks_00486E64 = textId;
}
#else
extern "C" void SetLoadingScreenText(u32 param_1)
{
  gTasks_00486E64 = param_1;
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void LoadingScreen(const char* str1, const char* str2, const char* splashScreen, s32 progressMode)
{
  (void)str2;

  CSprite2d* splash = LoadSplash(splashScreen);
  if (gTasks_0051E4B0 != 0) {
    return;
  }

  bool isMultiGame = false;
  if (str1 != NULL) {
    isMultiGame = (StrCmp(str1, gTasks_004AC680) == 0);
  }

  s16 fadeAlpha = isMultiGame ? 0 : 0xff;
  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, fadeAlpha) == 0) {
    return;
  }

  CSprite2d_InitPerFrame();
  Init2DRenderState();

  CRect rect;
  CRGBA color;
  CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, &rect);
  if (isMultiGame) {
    rect.left = 0.0f;
    rect.top = 1.0f;
    rect.right = 1.0f;
    rect.bottom = 0.0f;
  }

  SetRGBA(&color, 0xff, 0xff, 0xff, 0xff);
  RwRenderStateSet(2, 1);

  rect.left -= 1.0f;
  rect.bottom -= 1.0f;
  rect.right += 1.0f;
  rect.top += 1.0f;

  u64 savedRenderState = TasksFn_002fa128();
  s32 rasterHeight = (s32)WaterLevel_GetDisplayXOffset();
  TasksFn_002fa118(rasterHeight << 11);
  TasksFn_002f9ce8();
  RwRenderStateSet(6, 0);
  RwRenderStateSet(4, 0);
  CSprite2d_Draw(splash, &rect, &color);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(4, 1);
  TasksFn_002fa118(savedRenderState);

  CRect fullScreenRect;
  CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &fullScreenRect);
  rect = fullScreenRect;

  if (gTasks_00486E64 != 0) {
    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(2);
    if (gTasks_00486E64 == 1) {
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      u64 text = Text_Get(gTextObject, gTasks_004AC690);
      Font_PrintString(text, 0, 0xf0);
    } else if (gTasks_00486E64 == 2) {
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      u64 text = Text_Get(gTextObject, gTasks_004AC698);
      Font_PrintString(text, 0, 0x60);
    } else if (gTasks_00486E64 == 3) {
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      u64 text = Text_Get(gTextObject, gTasks_004AC6A0);
      Font_PrintString(text, 0, 0x60);
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      text = Text_Get(gTextObject, gTasks_004AC6A8);
      Font_PrintString(text, 0, 0x96);
    }
  }

  if (str1 != NULL) {
    gTasks_00486E04 += 1.0f;
    f32 progressScale;
    if (progressMode == 0) {
      if (gTasks_00486E04 > 18.0f) {
        gTasks_00486E04 = 18.0f;
      }
      progressScale = 0.055555556f;
    } else {
      if (gTasks_00486E04 > 11.0f) {
        gTasks_00486E04 = 11.0f;
      }
      progressScale = 0.09090909f;
    }
    DrawLoadingScreenBar(gTasks_00486E04 * progressScale);
    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(4);
  }
  EndTaskFrame(0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e170);
#endif
#ifdef NON_MATCHING
void LoadingIslandScreen(const char* levelName)
{
  (void)levelName;

  const char* splashName = GetLevelSplashScreen(CGame_currLevel);
  CSprite2d* splash = LoadSplash(splashName);
  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xff) == 0) {
    return;
  }

  CSprite2d_InitPerFrame();
  Init2DRenderState();

  CRect rect;
  CRGBA color;
  CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, &rect);
  SetRGBA(&color, 0xff, 0xff, 0xff, 0xff);

  CRect backdropRect;
  CRGBA backdropColor;
  CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, &backdropRect);
  SetRGBA(&backdropColor, 0, 0, 0, 0xff);
  CSprite2d_DrawRect(&backdropRect, &backdropColor, 1);
  TasksFn_003dffd0(splash, &rect, &color, &color, &color, &color);
  EndTaskFrame(0);

  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xff) != 0) {
    EndTaskFrame(0);
    TasksFn_003cd8a0();
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e590);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021E718);
#endif
#ifdef NON_MATCHING
void TaskGameLoopNoOpCallback1(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
void TaskGameLoopNoOpCallback1(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void ProcessSlowMode(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  CPad* pad = CPad::GetPad(0);
  CControllerState savedState = pad->NewState;

  bool stopTimer = true;
  while (true) {
    CPad* pad1 = CPad::GetPad(1);
    bool selectJustDown = false;
    if (pad1->NewState.Select != 0 && pad1->OldState.Select == 0) {
      selectJustDown = true;
    }
    if (selectJustDown || CPad::GetPad(1)->NewState.Start != 0) {
      break;
    }

    if (stopTimer) {
      stopTimer = false;
      CTimer_Stop();
    }
    CPad_UpdatePads();
    TasksFn_0018ee48(Scene_camera);
    TasksFn_0018f1c8(Scene_camera);

    pad1 = CPad::GetPad(1);
    selectJustDown = false;
    if (pad1->NewState.Select != 0 && pad1->OldState.Select == 0) {
      selectJustDown = true;
    }
    if (selectJustDown || CPad::GetPad(1)->NewState.Start != 0) {
      break;
    }
  }

  pad = CPad::GetPad(0);
  pad->OldState = savedState;
  pad = CPad::GetPad(0);
  pad->NewState = savedState;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e728);
#endif
#ifdef NON_MATCHING
void TaskGameLoopNoOpCallback2(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
void TaskGameLoopNoOpCallback2(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 ProcessTaskFrame(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  CdStreamUpdate();
  u64 mainHeap = GetMainHeap();
  TasksFn_002bbca0(mainHeap);
  TasksFn_002bbca0(0x51f420);
  if (gTasks_0051C790 != 0) {
    TasksFn_002bbca0((u64)gVolatileHeap);
  }
  CSprite2d_InitPerFrame();
  gTasks_004CD340 = 0;
  gTasks_00486E28 = 1;
  TasksFn_003ba8d8();
  gTasks_00486E28 = 0;
  if (CMenuManager_m_bWantToLoad == 0) {
    TasksFn_002fa3d0(DMAudio);
  }
  TasksFn_001a6310();

  if (gTasks_00486DDC != 0) {
    TheCamera.Fade(0.0f, 0);
    LoadSplash(GetRandomSplashScreen());
    gTasks_0048748F = 0xff;
    TheCamera.m_bFadeToBlack = 1;
    gTasks_00486DDC = 0;
  }

  if (TheCamera.GetScreenFadeStatus() == 2) {
    TasksFn_003b10c8();
    if (gTasks_00486DF0 != 0) {
      CMenuManager_m_bWantToRestart = 1;
      gTasks_00486DF0 = 0;
      CMenuManager_m_bWantToLoad = 1;
    }
  }

  if (CMenuManager_m_bWantToRestart == 0) {
    if (gTasks_00486E20 == 0 && gTasks_00486DE4 == 0) {
      u64 menu = CMenuManager_GetInstance();
      if (CMenuManager_GetIsMenuActive(menu) == 0 && TheCamera.GetScreenFadeStatus() != 2) {
        if (gTasks_004CD2E0 == 0 || CCullZones_CamNoRain() != 0) {
          SetupTaskCameraAndFade((s16)gTimeCycle->m_nCurrentSkyTopRed,
                                 (s16)gTimeCycle->m_nCurrentSkyTopGreen,
                                 (s16)gTimeCycle->m_nCurrentSkyTopBlue,
                                 (s16)gTimeCycle->m_nCurrentSkyBottomRed,
                                 (s16)gTimeCycle->m_nCurrentSkyBottomGreen,
                                 (s16)gTimeCycle->m_nCurrentSkyBottomBlue,
                                 0xff);
        } else {
          SetupTaskCameraAndFade(0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
        }
        Init2DRenderState();
        TasksFn_0018f400(Scene_camera, 2000.0f);
        TasksFn_0018f4a8(Scene_camera, gTimeCycle->m_fCurrentFarClip);
        RenderTaskSky();
        if (0x12bffU < 0xe6670U - (u32)TasksFn_00476770(GsBuffer)) {
          PreRenderTaskScene();
        }
        TaskFrameNoOp();
        if (0x12bffU < 0xe6670U - (u32)TasksFn_00476770(GsBuffer)) {
          TheCamera.RenderMotionBlur();
        }
        RenderTask2D();
      } else {
        TasksFn_002653f0();
        f32 halfFovTan = Tan(CDraw_ms_fFOV * 0.008726647f);
        TasksFn_001ab9e0(halfFovTan, CDraw_ms_fAspectRatio, Scene_camera, 0);
        TasksFn_0036ebf8(Scene_camera);
        TasksFn_002d7870(Scene_camera);
        TasksFn_0018f4a0(Scene_camera, &gTasks_004FF858, 2);
      }
      DrawTaskFrontendMenu();
      RenderTaskFadeOverlay();
      if (gTasks_00486DDC == 0 && CMenuManager_m_bWantToLoad == 1) {
        EndTaskFrame(1);
        return 0;
      }
      gTasks_00486E28 = 1;
      TasksFn_0021f900();
      gTasks_00486E28 = 0;
      TasksFn_00272e78();
      gTasks_00486E28 = 1;
      EndTaskFrame(1);
    }
    if (gTasks_00486DDC != 0) {
      LoadSplash(GetRandomSplashScreen());
      TheCamera.Fade(0.0f, 0);
      TheCamera.m_bFadeToBlack = 1;
      gTasks_0048748F = 0xff;
      gTasks_00486DDC = 0;
    }
    CTimer_Update();
    TaskGameLoopNoOpCallback2();
    u32 result = 1;
    if (gTasks_00487A48 != 0) {
      ProcessSlowMode();
      result = 1;
    }
    return result;
  } else {
    gTasks_00486E24 = 0.0f;
    gTasks_00486DE4 = 1;
    TheCamera.Fade(0.0f, 0);
    TheCamera.m_bFadeToBlack = 1;
    TheCamera.ProcessFade();
    LoadingScreen(0, 0, 0, 0);
    return 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021e950);
#endif
#ifdef NON_MATCHING
void RunTaskMainLoop(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  SetLoadingScreenText(0);
  CTimer_Initialise();
  TasksFn_003b9b60(gTasks_004AC770);
  LoadingScreen(gTasks_004AC788, 0, 0, 0);
  TaskGameLoopNoOpCallback1();
  TasksFn_003ae820();
  if (b_FoundRecentSavedGameWantToLoad != 0) {
    LoadSplash(GetLevelSplashScreen(CGame_currLevel));
  }
  CTimer_Update();
  while (true) {
    TasksFn_001a7d60();
    while (CMenuManager_m_bWantToRestart != 1 && b_FoundRecentSavedGameWantToLoad != 1) {
      ProcessTaskFrame();
    }
    TasksFn_00287198();
    TasksFn_00285230();
    cDMAudio_ChangeMusicMode(DMAudio, 3);
    TasksFn_003ba350();
    CTimer_Stop();
    if (CMenuManager_m_bWantToRestart != 1 && b_FoundRecentSavedGameWantToLoad != 1) {
      break;
    }
    if (b_FoundRecentSavedGameWantToLoad == 1) {
      CMenuManager_m_bWantToRestart = b_FoundRecentSavedGameWantToLoad;
      CMenuManager_m_bWantToLoad = b_FoundRecentSavedGameWantToLoad;
    }
    TasksFn_003ba478();
    CMenuManager_m_bWantToRestart = 0;
    cDMAudio_ChangeMusicMode(DMAudio, 1);
  }
  TasksFn_002fa3b0(DMAudio);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ed88);
#endif
#ifdef NON_MATCHING
void RenderTaskSky(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  TasksFn_0018ce80();
  RenderTaskClouds();
  TasksFn_00108dc8();
  Init2DRenderState();
  if (gTasks_0048F4FC == 0) {
    TasksFn_004714a0();
  }
  TasksFn_00108f30(gTasks_0048F4FC);
  TasksFn_0035d308();
  if (gTasks_0048F4FC == 0) {
    TasksFn_004714a0();
  }
  TasksFn_001091d0(gTasks_0048F4FC);
  TasksFn_0032cd20();
  Init2DRenderState();
  TasksFn_0023e3c0(7, 0xf0, 0xff, 1);
  TasksFn_0036ef38();
  TasksFn_0023e3c0(7, 0x10, 0xff, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021eef0);
#endif
#ifdef NON_MATCHING
void TaskFrameNoOp(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
}
#else
void TaskFrameNoOp(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void PreRenderTaskScene(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

#define TASK_FRAME_BUDGET_OK() (0x12bffU < 0xe6670U - (u32)TasksFn_00476770(GsBuffer))

  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0012c898();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0038b850();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0035cd78();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0038b248();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_004076b0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0036b7e0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  Init2DRenderState();
  TasksFn_0035cd98();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  if (pWorldLevel == 0) {
    CWorldLevel_Alloc(0);
  }
  TasksFn_0023e748(pWorldLevel, 2);
  if (gTasks_0048F4FC == 0) {
    TasksFn_004714a0();
  }
  TasksFn_00108f30(gTasks_0048F4FC);
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0035d0d0();
  Init2DRenderState();
  TasksFn_0023e3c0(7, 0xf0, 0xff, 1);
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0036ef38();
  TasksFn_0023e3c0(7, 0x10, 0xff, 0);
  Init2DRenderState();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_003e52c8();
  TasksFn_0027d488();
  gTasks_004864C8 = 0;
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_00187960();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_002bafd0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_00167650();
  TasksFn_00225b90();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0027c418();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_001ead88();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_00318f38();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0040e600();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_002438a0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  TasksFn_0035d560();

#undef TASK_FRAME_BUDGET_OK
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021efb8);
#endif
#ifdef NON_MATCHING
void RenderTask2D(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  RwRenderStateSet(4, 0);
  RwRenderStateSet(6, 0);
  RwRenderStateSet(10, 1);
  RwRenderStateSet(8, 5);
  RwRenderStateSet(9, 6);
  if (gTasks_00481CD4 != 0) {
    TasksFn_001676c8();
  }
  TasksFn_001e10e8();
  if (TheCamera.m_WideScreenOn != 0) {
    TheCamera.DrawBordersForWideScreen();
  }
  if (gGameState == 0) {
    CGameState_Alloc(0);
  }
  TasksFn_002804c8(gGameState);

  s32 weaponType = 0;
  CPed* playerPed = reinterpret_cast<CPed*>(FindPlayerPed());
  if (playerPed != NULL) {
    weaponType = playerPed->m_Weapons[playerPed->m_nActiveWeaponSlot].m_eWeaponType;
  }

  s32 camMode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
  bool isScopeCamera = (camMode == CCam::MODE_SNIPER || camMode == 0x27 ||
                        camMode == CCam::MODE_ROCKETLAUNCHER || camMode == 0x28 ||
                        camMode == CCam::MODE_CAMERA || camMode == 0x2f);
  bool drawScopeMask = isScopeCamera &&
      (weaponType == 0x1e || weaponType == 0x12 ||
       weaponType == 0x1f || weaponType == 0x27);

  if (!drawScopeMask) {
    if (TheHud == 0) {
      CHud_Alloc();
    }
    CHud* hud = reinterpret_cast<CHud*>(TheHud);
    if (hud->m_nBinocularsMode == 0) {
      goto skip_scope_mask;
    }
  }

  {
    CRect rect;
    CRGBA color;
    SetRGBA(&color, 0, 0, 0, 0xff);

    if (weaponType == 0x12) {
      CRect_Init(0.0f, 0.0f, 480.0f, -44.0f, &rect);
      CSprite2d_DrawRect(&rect, &color, 1);
      CRect_Init(0.0f, 306.0f, 480.0f, 272.0f, &rect);
      CSprite2d_DrawRect(&rect, &color, 1);
    } else if (weaponType == 0x27) {
      CRect_Init(0.0f, 0.0f, 480.0f, 40.0f, &rect);
      CSprite2d_DrawRect(&rect, &color, 1);
      CRect_Init(0.0f, 232.0f, 480.0f, 272.0f, &rect);
      CSprite2d_DrawRect(&rect, &color, 1);
    } else {
      if (TheHud == 0) {
        CHud_Alloc();
      }
      CHud* hud = reinterpret_cast<CHud*>(TheHud);
      if (hud->m_nBinocularsMode != 0) {
        CRect_Init(0.0f, 0.0f, 480.0f, 40.0f, &rect);
        CSprite2d_DrawRect(&rect, &color, 1);
        CRect_Init(0.0f, 232.0f, 480.0f, 272.0f, &rect);
        CSprite2d_DrawRect(&rect, &color, 1);
      } else {
        CRect_Init(0.0f, 0.0f, 480.0f, -74.0f, &rect);
        CSprite2d_DrawRect(&rect, &color, 1);
        CRect_Init(0.0f, 346.0f, 480.0f, 272.0f, &rect);
        CSprite2d_DrawRect(&rect, &color, 1);
      }
    }

    s32 sideBarWidth = 210;
    if (weaponType != 0x27) {
      if (TheHud == 0) {
        CHud_Alloc();
      }
    }
    CHud* hud = reinterpret_cast<CHud*>(TheHud);
    if (weaponType == 0x27 || hud->m_nBinocularsMode != 0) {
      if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
      }
      if (MenuPrefs_GetWidescreen(gpMenuPrefs) != 0) {
        sideBarWidth = 170;
      }
    }

    CRect_Init(0.0f, 0.0f, 240.0f - (f32)sideBarWidth, 272.0f, &rect);
    CSprite2d_DrawRect(&rect, &color, 1);
    CRect_Init(240.0f + (f32)sideBarWidth, 0.0f, 480.0f, 272.0f, &rect);
    CSprite2d_DrawRect(&rect, &color, 1);
  }

skip_scope_mask:
  TasksFn_0018bbe0(MusicManager);
  if (gpEmpireHudList == 0) {
    CEmpireHud_Alloc();
  }
  TasksFn_00104af8(gpEmpireHudList);
  if (TheHud == 0) {
    CHud_Alloc();
  }
  TasksFn_0031c628(TheHud);
  if (gTasks_00481CD4 == 0) {
    TasksFn_001676c8();
  }
  TasksFn_00396670(CUserDisplay_OnscnTimer);
  TasksFn_003aee80();
  TasksFn_002a9708();
  TasksFn_0025cd98();
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f348);
#endif
#ifdef NON_MATCHING
void DrawTaskFrontendMenu(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  CMenuManager* menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
  if (CMenuManager_GetIsMenuActive(menu) == 0) {
    return;
  }

  menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
  TasksFn_003b53f8(menu);
  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }

  u32 fadeLevel = (u32)TasksFn_002af108(gpMenuPrefs);
  f32 fadeValue = (f32)fadeLevel;
  u32 rawAlpha = (u32)(0x7f - (s32)((fadeValue - 140.0f) * 0.43243244f));
  u32 alpha = 0;
  if ((s32)rawAlpha >= 0) {
    alpha = 0xff;
    if ((s32)rawAlpha < 0x100) {
      alpha = rawAlpha;
    }
  }

  CRGBA color;
  SetRGBA(&color, 0, 0, 0, alpha & 0xff);
  CRect rect;
  CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, &rect);
  CSprite2d_DrawRect(&rect, &color, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f7d8);
#endif
#ifdef NON_MATCHING
void TasksFn_0021f900(u64 _a0, u64 _a1)
{
  if (gTasks_00486DE0 == 0) {
    if (TheHud == 0) {
      CHud_Alloc();
    }
    TasksFn_0031ca80(TheHud);
  }
  RenderTaskLoadingScreen();
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f900);
#endif
#ifdef NON_MATCHING
enum TaskAppEvent {
  TASK_EVENT_CAMERA_SIZE = 0,
  TASK_EVENT_RENDER_MODE_CHECK = 7,
  TASK_EVENT_INIT_RENDER_MODE = 0x11,
  TASK_EVENT_STOP_RENDER_MODE = 0x12,
  TASK_EVENT_IDLE = 0x14,
  TASK_EVENT_FRONTEND_IDLE = 0x15,
};

u32 AppEventHandler(u32 event, void* param)
{
  switch (event) {
  case TASK_EVENT_CAMERA_SIZE: {
    f32 halfFovTan = Tan(CDraw_ms_fFOV * 0.008726647f);
    TasksFn_001ab9e0(halfFovTan, 1.7777778f, Scene_camera, (u64)param);
    return 1;
  }
  case TASK_EVENT_RENDER_MODE_CHECK:
    return IsTaskRenderModeAvailable() != 0;
  case TASK_EVENT_INIT_RENDER_MODE:
    return InitTaskRenderMode((u64)param) != 0;
  case TASK_EVENT_IDLE:
    TasksFn_003b99d0();
    return TasksFn_002d7aa0() != 0;
  case TASK_EVENT_STOP_RENDER_MODE:
  case TASK_EVENT_FRONTEND_IDLE:
    return 1;
  default:
    return 2;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021f950);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0021FA18);
#endif
#ifdef NON_MATCHING
void ResetTaskRenderFlags(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  gTasks_00486E20 = 0;
  gTasks_00486DE4 = 0;
}
#else
void ResetTaskRenderFlags(u64 _a0, u64 _a1)
{
  gTasks_00486E20 = 0;
  gTasks_00486DE4 = 0;
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
struct TaskInflateStream {
  void* nextIn;       // 0x00
  u32 availIn;        // 0x04
  u32 pad08[2];       // 0x08..0x0F
  u8* nextOut;        // 0x10
  u32 availOut;       // 0x14
  u32 pad18[4];       // 0x18..0x27
  u32 reserved28;     // 0x28
  u32 reserved2C;     // 0x2C
  u32 reserved30;     // 0x30
  u32 pad34[5];       // 0x34..0x47
};

u64 ZlibInflate(u8* dst, void* src, u32 size, s32* outSize)
{
  if (outSize != NULL) {
    *outSize = 0;
  }

  TaskInflateStream stream;
  stream.reserved28 = 0;
  stream.reserved2C = 0;
  stream.reserved30 = 0;
  TasksFn_00263798(&stream, gTasks_004AC7F8, 0x48);
  stream.availIn = 0x1000000;
  stream.nextIn = src;
  stream.nextOut = dst;
  stream.availOut = size;

  u64 result = TasksFn_00263948(&stream, 4);
  TasksFn_00265208(&stream);
  if (outSize != NULL) {
    *outSize = (s32)(stream.nextOut - dst);
  }
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021fa38);
#endif
#ifdef NON_MATCHING
void InitSplashSpriteCallback(s64 enabled, s64 eventId)
{
  if (eventId == 0xffff && enabled != 0) {
    CSprite2d_ctor(&gTasks_004FF868);
  }
}
#else
void InitSplashSpriteCallback(s64 param_1, s64 param_2)
{
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    CSprite2d_ctor((u64)&gTasks_004FF868);
  }
  return;
}
#endif
#ifdef NON_MATCHING
void InitSplashSprite(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  InitSplashSpriteCallback(1, 0xffff);
}
#else
void InitSplashSprite(u64 _a0, u64 _a1)
{
  InitSplashSpriteCallback(1,0xffff);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CPed_ReactToPointGun(CPed* ped, CPed* pedWithGun)
{
    f32 dx = ped->m_matrix.pos.x - pedWithGun->m_matrix.pos.x;
    f32 dy = ped->m_matrix.pos.y - pedWithGun->m_matrix.pos.y;

    if (ped->IsPlayer()) {
        return;
    }
    if (!ped->IsPedInControl()) {
        return;
    }
    if (ped->CharCreatedBy == CPed::MISSION_CHAR && !ped->bCrouchWhenScared) {
        return;
    }
    if (ped->m_leader == pedWithGun) {
        return;
    }
    if (ped->m_nWaitState == 0x11 || ped->m_nWaitState == 0x12) {
        return;
    }
    if (dx * dx + dy * dy > 225.0f) {
        return;
    }

    if ((ped->m_nPedType == PEDTYPE_GANG7 || ped->m_nPedType == PEDTYPE_GANG9) &&
        pedWithGun == reinterpret_cast<CPed*>(FindPlayerPed())) {
        return;
    }
    if (ped->m_leader != NULL) {
        if (reinterpret_cast<CPed*>(FindPlayerPed()) == ped->m_leader) {
            return;
        }
        ped->ClearLeader();
    }

    if ((ped->m_pedStats->m_nPedStatsFlags & 0x80) != 0 &&
        (ped->m_nPedState != 0x10 || ped->GetWeapon()->IsTypeMelee()) &&
        ped->m_nPedState != CPed::PED_FLEE_ENTITY &&
        ped->m_nPedState != 0x16) {
        s32 waitTime = (s32)((u64)(TasksFn_00443bc8(GetRandomNumber(), 3000) << 1) >> 32) + 3000;
        ped->SetWaitState(0x12, &waitTime, 0, 0);
        ped->SetDelayedSound(0x76, 0x5dc);
        ped->m_pLookTarget = pedWithGun;
        CEntity_RegisterReference(pedWithGun, &ped->m_pLookTarget);
        ped->SetMoveState(CPed::PEDMOVE_NONE);
        return;
    }

    if (ped->m_nPedType != pedWithGun->m_nPedType) {
        if (ped->IsGangMember() || ped->m_nPedType == PEDTYPE_EMERGENCY ||
            ped->m_nPedType == PEDTYPE_FIREMAN) {
            NotifyTargetPedJacked(ped, pedWithGun);
        }

        if (ped->m_nPedType == PEDTYPE_COP) {
            if (pedWithGun->IsPlayer()) {
                TasksFn_003aac80(pedWithGun->GetWanted(), 2);
                if (ped->bKindaStayInSamePlace || ped->bCrouchWhenShooting) {
                    s32 duckTime = (s32)((u64)(TasksFn_00443bc8(GetRandomNumber(), 2000) << 1) >> 32) + 1000;
                    CPed_SetDuck(ped, duckTime, 0);
                    return;
                }
            }
            return;
        }

        if (ped->m_nPedState == 0x10 && !ped->GetWeapon()->IsTypeMelee()) {
            return;
        }
        if (ped->m_nPedState == CPed::PED_FLEE_ENTITY) {
            if (!pedWithGun->IsPlayer()) {
                return;
            }
            if (GetPedFleeFrom(reinterpret_cast<TaskPed*>(ped)) ==
                reinterpret_cast<TaskMatrixEntity*>(pedWithGun)) {
                return;
            }
        }
        if (ped->m_nPedState != 0x16 && ped->m_objective != 8) {
            s32 waitTime = (s32)((u64)(TasksFn_00443bc8(GetRandomNumber(), 3000) << 1) >> 32) + 3000;
            ped->SetWaitState(0x11, &waitTime, 0, 0);
            ped->Say(0x76);
            ped->m_pLookTarget = pedWithGun;
            CEntity_RegisterReference(pedWithGun, &ped->m_pLookTarget);
            ped->SetMoveState(CPed::PEDMOVE_NONE);
            if (ped->m_nPedState == CPed::PED_FLEE_ENTITY) {
                SetPedSecondaryTargetEntity(reinterpret_cast<TaskPed*>(ped),
                                            reinterpret_cast<TaskMatrixEntity*>(pedWithGun));
            }

            if (reinterpret_cast<CPed*>(FindPlayerPed()) == pedWithGun && ped->bRichFromMugging) {
                s32 money = (s32)((u64)(TasksFn_00443bc8(GetRandomNumber(), 200) << 1) >> 32) + 100;
                s32 pickupCount = money / 0x28 + 1;
                s32 moneyPerPickup = money / pickupCount;
                for (s32 i = 0; i < pickupCount; i++) {
                    u8 angle = (u8)GetRandomNumber();
                    f32 pickupX =
                        ped->m_matrix.pos.x + GameSin((f32)angle * 0.024543693f) * 1.5f;
                    angle = (u8)GetRandomNumber();
                    f32 pickupY =
                        ped->m_matrix.pos.y + GameCos((f32)angle * 0.024543693f) * 1.5f;
                    s32 found = 0;
                    f32 groundZ = CWorld_FindGroundZFor3DCoord(
                        pickupX, pickupY, ped->m_matrix.pos.z, &found);
                    if (found != 0) {
                        u16 pickupModel = *reinterpret_cast<u16*>(gpModelIndices + 0x50);
                        s32 amount = moneyPerPickup + ((s32)GetRandomNumber() & 7);
                        CVectorPad pickupPos;
                        pickupPos.x = pickupX;
                        pickupPos.y = pickupY;
                        pickupPos.z = groundZ + 0.5f;
                        pickupPos.pad = ped->m_matrix.pos.z;
                        TasksFn_001ddb38(&pickupPos, pickupModel, 8, amount, 0, 0, 0);
                    }
                }
                ped->bRichFromMugging = false;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021fb38);
#endif
#ifdef NON_MATCHING
void CPed_ReactToAttackAsPlayer(CPed* ped, CEntity* attacker)
{
    bool isGangException =
        (ped->m_nPedType == PEDTYPE_GANG7 || ped->m_nPedType == PEDTYPE_GANG9);
    if ((!isGangException || !attacker->IsPed() ||
         !static_cast<CPed*>(attacker)->IsPlayer()) &&
        ped->IsPlayer() && attacker->IsPed()) {
        TasksFn_0030a520(ped, attacker);
        ped->SetLookFlag(attacker, 1, 0, 0);
        ped->SetLookTimer(700);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002200c0);
#endif
#ifdef NON_MATCHING
void CPed_ReactToAttack(CPed* ped, CEntity* attacker)
{
    CPed* attackerPed = attacker->IsPed() ? static_cast<CPed*>(attacker) : NULL;

    if (ped->CharCreatedBy == CPed::RANDOM_CHAR) {
        if (ped->m_objective == 8 && attackerPed != NULL &&
            ped->m_pedInObjective == attackerPed) {
            ped->SetObjectiveTimer(0);
            ped->SetObjectiveTimer(20000);
        }
    }

    if (ped->m_nPedState == CPed::PED_FIGHT) {
        return;
    }
    if (ped->IsPlayer()) {
        return;
    }

    if (ped->m_nPedState == CPed::PED_DRIVING && ped->IsPedInVehicle() &&
        ped->m_pMyVehicle != NULL) {
        CVehicle* vehicle = ped->m_pMyVehicle;
        CPed* driver = vehicle->m_pDriver;
        if (driver == ped ||
            (driver != NULL && driver->m_nPedState == CPed::PED_DRIVING &&
             driver->m_objective != 0x26)) {
            if (vehicle->m_nVehicleCreatedBy != RANDOM_VEHICLE) {
                return;
            }
            if (vehicle->m_nEntityStatus != STATUS_SIMPLE &&
                vehicle->m_nEntityStatus != STATUS_PHYSICS) {
                return;
            }
            if (vehicle->AutoPilot.m_nCarMission != MISSION_CRUISE) {
                return;
            }
            CCarCtrl_SwitchVehicleToRealPhysics(vehicle);
            vehicle->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_AVOID_CARS;
            vehicle->AutoPilot.m_nCruiseSpeed =
                (s8)(s32)(reinterpret_cast<tHandlingData*>(vehicle->m_pHandlingData)
                              ->m_fMaxCruiseVelocity * 60.0f);
            vehicle->m_nEntityStatus = STATUS_PHYSICS;
            return;
        }
    }

    if (!ped->IsPedInControl() && ped->m_nPedState != CPed::PED_DRIVING) {
        return;
    }
    if (ped->CharCreatedBy == CPed::MISSION_CHAR && !ped->bRespondsToThreats) {
        return;
    }
    if (ped->m_leader == attacker) {
        return;
    }
    if (ped->m_leader != NULL &&
        reinterpret_cast<CPed*>(FindPlayerPed()) == ped->m_leader) {
        return;
    }
    if (attackerPed == NULL) {
        return;
    }

    if (ped->bNotAllowedToDuck) {
        if (!attackerPed->GetWeapon()->IsTypeMelee()) {
            ped->m_duckAndCoverTimer = m_snTimeInMilliseconds;
            return;
        }
    } else if (ped->bKindaStayInSamePlace || ped->bCrouchWhenShooting) {
        s32 duckTime = (s32)((u64)(TasksFn_00443bc8(GetRandomNumber(), 2000) << 1) >> 32) + 1000;
        CPed_SetDuck(ped, duckTime, 0);
        return;
    }

    if (ped->m_nWaitState == 0x1f) {
        ped->ClearWaitState();
    } else {
        if ((s32)(100 - attackerPed->m_pedStats->m_temper) <
            (s32)ped->m_pedStats->m_fear) {
            SetPedObjective(ped, 10, attacker);
            ped->SetMoveState(CPed::PEDMOVE_RUN);
            if (!attackerPed->GetWeapon()->IsTypeMelee()) {
                return;
            }
            ped->Say(0x8e);
            return;
        }
        if (ped->m_pedStats == attackerPed->m_pedStats) {
            return;
        }

        bool shouldFlee = true;
        if ((attackerPed->m_nField79C &
             (1U << ((u32)(ped->m_nPedType - 7) & 0x1f))) == 0 &&
            CanPedEngageTarget(reinterpret_cast<TaskPed*>(ped),
                               reinterpret_cast<TaskPed*>(attackerPed)) != 0) {
            shouldFlee = false;
        }
        if (shouldFlee) {
            SetPedObjective(ped, 10, attacker);
            ped->SetMoveState(CPed::PEDMOVE_RUN);
            return;
        }

        if (ped->IsGangMember() || ped->m_nPedType == PEDTYPE_EMERGENCY ||
            ped->m_nPedType == PEDTYPE_FIREMAN) {
            NotifyTargetPedJacked(ped, attacker);
        }

        s32 count = 0;
        s32 pedType = ped->m_nPedType;
        if (pedType == PEDTYPE_COP || (pedType >= 0xA && pedType < 0xC)) {
            count = 1;
        }
        if (attacker->IsPed()) {
            s32 attackerType = attackerPed->m_nPedType;
            if (attackerType == PEDTYPE_COP ||
                (attackerType >= 0xA && attackerType < 0xC)) {
                count++;
            }
        }

        if (count == 2 ||
            (!attackerPed->GetWeapon()->IsTypeMelee() &&
             ped->GetWeapon()->IsTypeMelee())) {
            ped->SetMoveState(CPed::PEDMOVE_RUN);
            SetPedObjective(ped, 10, attacker);
            return;
        }
    }

    SetPedObjective(ped, 8, attacker);
    ped->SetObjectiveTimer(20000);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002201a0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00220668);
#endif
#ifdef NON_MATCHING
void ResetFileMgrStateCallback(s64 enabled, s64 eventId)
{
    if (eventId == 0xffff && enabled != 0) {
        gTasks_004FF880 = 0;
        gTasks_004FF884 = 0;
        gTasks_004FF88C = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002206a0);
#endif
#ifdef NON_MATCHING
void InitFileMgrState(u64 unused0, u64 unused1)
{
    (void)unused0;
    (void)unused1;
    ResetFileMgrStateCallback(1, 0xffff);
}
#else
void InitFileMgrState(u64 _a0, u64 _a1)
{
  ResetFileMgrStateCallback(1,0xffff);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
s32 CFileMgr_OpenFile(const char* path)
{
    return CFileMgr_OpenIndexedFile(path);
}
#else
extern "C" void TasksFn_002206f0(u64 _a0, u64 _a1)
{
  TasksFn_00220c68(_a0);
  return;
}
#endif
#ifdef NON_MATCHING
void FileClose(s32 fileId)
{
    CFileMgr_CloseIndexedFile(fileId);
}
#else
void TasksFn_00220710(s32 _a0, u64 _a1)
{
  CFileMgr_CloseIndexedFile(_a0);
  return;
}
#endif
#ifdef NON_MATCHING
void FileSeek(s32 fileId, s32 offset, s32 whence)
{
    CFileMgr_SeekIndexedFile(fileId, offset, whence);
}
#else
void FileSeek(s32 _a0, s32 _a1, s32 _a2)
{
  CFileMgr_SeekIndexedFile(_a0, _a1, _a2);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 FileGetSize(s32 fileId)
{
    return CFileMgr_GetIndexedFileSize(fileId);
}
#else
void TasksFn_00220750(s32 _a0, u64 _a1)
{
  CFileMgr_GetIndexedFileSize(_a0);
  return;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", func_00220770);
#ifdef NON_MATCHING
u32 FileRead(s32 fileId, void* dst, u32 size)
{
  u32 alignedSize = (size + 0xF) & ~0xFU;
  u8* dstBytes = static_cast<u8*>(dst);

  if (alignedSize != size) {
    MemCpy(gTasks_004FF890, dstBytes + size, alignedSize - size);
  }
  CFileMgr_ReadIndexedFile(fileId, reinterpret_cast<u64>(dst), static_cast<s32>(size), 0, 5);
  while (CdStreamGetStatus(5) != 0) {
    UpdateLoadingScreenFrame();
    DelayThread(1000);
  }
  if (alignedSize != size) {
    MemCpy(dstBytes + size, gTasks_004FF890, alignedSize - size);
  }
  return size;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220778);
INCLUDE_ASM("asm/nonmatchings/tasks", func_0022083C);
#endif
#ifdef NON_MATCHING
struct FileReadRequest {
  u32 m_nPad00;               // 0x00
  FileReadRequest* m_pNext;   // 0x04
  FileReadRequest* m_pPrev;   // 0x08
  u32 m_nBuffer;              // 0x0C
  u32 m_nPad10;               // 0x10
  s32 m_nFileId;              // 0x14
  u32 m_nFilePos;             // 0x18
  s32 m_nSize;                // 0x1C
  u32 m_nBytesRead;           // 0x20
  s32 m_nTime;                // 0x24
  u32 m_nPad28;               // 0x28
  u32 m_nResult;              // 0x2C
  u32 m_nState;               // 0x30
  u32 m_nCallback;            // 0x34
};

typedef void (*FileRequestCallback)(FileReadRequest*);

struct FileRequestListHead {
  u32 m_nPad00;               // 0x00
  FileReadRequest* m_pNext;   // 0x04
  FileReadRequest* m_pPrev;   // 0x08
};

struct FileRequestManager {
  u8 m_pad00[8];                    // 0x00..0x07
  void* m_pVtable;                  // 0x08
  FileReadRequest m_aRequests[0x40]; // 0x0C..0xE0B
  FileRequestListHead m_freeList;   // 0xE0C..0xE17
  FileRequestListHead m_activeList; // 0xE18..0xE23
  FileReadRequest* m_pCurrent;      // 0xE24
};

u32 FileReleaseRequest(FileReadRequest* request, u32* outResult)
{
  if (request != NULL) {
    if (outResult != NULL) {
      *outResult = request->m_nResult;
    }
    if (request->m_pNext != NULL) {
      request->m_pNext->m_pPrev = request->m_pPrev;
      request->m_pPrev->m_pNext = request->m_pNext;
      request->m_pNext = NULL;
    }
    FreeMemory(request);
  }
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220840);
#endif
#ifdef NON_MATCHING
void ProcessFileLoader()
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  CFileMgr_ProcessReadQueue(gTasks_00490158);
}
#else
void ProcessFileLoader(u64 _a0, u64 _a1)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  CFileMgr_ProcessReadQueue(gTasks_00490158);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CFileMgr_CancelReadRequest(s32 requestHandle)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  CFileMgr_RemoveReadRequest(gTasks_00490158, requestHandle);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002208d0);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_PollReadRequest(s32 requestHandle, u32* outSize)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  return TasksFn_002212e0(gTasks_00490158, requestHandle, reinterpret_cast<s64>(outSize));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220918);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_WaitReadRequest(s32 requestHandle)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  return TasksFn_00221368(gTasks_00490158, requestHandle);
}
#else
void TasksFn_00220970(u64 param_1)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  TasksFn_00221368(gTasks_00490158,param_1);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CFileMgr_BuildDiscIndex()
{
  TasksFn_0044ed60(0);
  IndexDiscDirectoryRecursive(gTasks_004ACEF8);
}
#else
void CFileMgr_BuildDiscIndex(u64 _a0, u64 _a1)
{
  TasksFn_0044ed60(0);
  TasksFn_002209f0((u64)&gTasks_004ACEF8);
  return;
}
#endif
#ifdef NON_MATCHING
u8 IsLoadingScreenTextActive()
{
  return gTasks_00486E80 != 0;
}
#else
u8 IsLoadingScreenTextActive(u64 _a0, u64 _a1)
{
  return gTasks_00486E80 != 0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
struct PS2FileStatus {
  u32 st_mode;
  u8 m_pad04[0x3C];
};

struct PS2DirEntry {
  PS2FileStatus d_stat;
  char d_name[256];
};

struct PS2CdFileInfo {
  u32 m_nLsn;
  u32 m_nSize;
};

struct DiscIndexEntry {
  char* m_pName;
  u32 m_nUnused;
  u32 m_nLsn;
  u32 m_nSize;
};

void IndexDiscDirectoryRecursive(const char* path)
{
  s32 dirHandle = static_cast<s32>(TasksFn_0046c7b8(path));
  if (dirHandle < 0) {
    return;
  }

  char fullPath[0x100];
  PS2DirEntry entry;
  PS2CdFileInfo fileInfo;

  while (TasksFn_0046c9e8(dirHandle, &entry) != 0) {
    u32 mode = entry.d_stat.st_mode & 0xF000;
    StrCpy(fullPath, path);
    strcat(fullPath, gTasks_004ACF00);
    strcat(fullPath, entry.d_name);

    if (mode == 0x2000) {
      char* name = gTasks_004FF8A8 + gTasks_00486E88;
      StrCpy(name, fullPath + 7);
      TasksFn_0044e480(&fileInfo, name);

      DiscIndexEntry* entries = reinterpret_cast<DiscIndexEntry*>(gTasks_005038A8);
      s32 index = gTasks_00486E8C;
      entries[index].m_pName = name;
      entries[index].m_nLsn = fileInfo.m_nLsn;
      gTasks_005038B4[index * 4] = fileInfo.m_nSize;

      gTasks_00486E88 += static_cast<s32>(StrLen(name)) + 1;
      gTasks_00486E8C = index + 1;
    }

    if (mode == 0x1000 && StrCmp(entry.d_name, gTasks_004ACF08) != 0 &&
        StrCmp(entry.d_name, gTasks_004ACF10) != 0) {
      IndexDiscDirectoryRecursive(fullPath);
    }
  }

  TasksFn_0046c880(dirHandle);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002209f0);
#endif
#ifdef NON_MATCHING
struct DiscFileEntry {
  char* m_pName;   // 0x00
  u32 m_nLsn;      // 0x04
  u32 m_nSize;     // 0x08
  u32 m_nPos;      // 0x0C
  s32 m_nId;       // 0x10
};

void CFileMgr_ResolvePath(char* outPath, const char* inPath)
{
  char* dst = outPath;
  char* lastNonSpace = outPath;
  const char* src = inPath;

  while (*src != '\0') {
    char c = *src++;
    if (c == '/') {
      c = '\\';
    } else if (c >= 'a' && c <= 'z') {
      c = static_cast<char>(c - ('a' - 'A'));
    }
    *dst++ = c;
    if (c != ' ') {
      lastNonSpace = dst;
    }
  }
  *lastNonSpace = '\0';

  if (TasksFn_00462178(outPath, gTasks_004ACF18) != 0) {
    outPath[7] = '\0';
    strcat(outPath, outPath + 0xF);
  }
  if (TasksFn_00462178(inPath, gTasks_004ACF28) == 0) {
    strcat(outPath, gTasks_004ACF28);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220b88);
#endif
#ifdef NON_MATCHING
s32 CFileMgr_OpenIndexedFile(const char* path)
{
  char resolvedPath[256];

  CFileMgr_ResolvePath(resolvedPath, path);

  s32 index = 0;
  while (index < gTasks_00486E8C &&
         StrCmp(reinterpret_cast<DiscIndexEntry*>(gTasks_005038A8)[index].m_pName, resolvedPath + 7) != 0) {
    index++;
  }
  if (index == gTasks_00486E8C) {
    return 0;
  }

  if (gTasks_00486E94 == -1) {
    ZeroMemory(reinterpret_cast<u32>(gTasks_005058A8), 0, sizeof(DiscFileEntry) * 0x20);
  }

  DiscFileEntry* files = reinterpret_cast<DiscFileEntry*>(gTasks_005058A8);
  DiscIndexEntry* entries = reinterpret_cast<DiscIndexEntry*>(gTasks_005038A8);
  s32 slot = 1;
  if (files[1].m_pName != 0) {
    slot = 2;
    while (slot < 0x20 && files[slot].m_pName != 0) {
      slot++;
    }
  }
  if (slot == 0x20) {
    return 0;
  }

  DiscIndexEntry& entry = entries[index];
  DiscFileEntry& file = files[slot];
  file.m_pName = entry.m_pName;
  file.m_nLsn = entry.m_nLsn;
  file.m_nSize = entry.m_nSize;
  gTasks_00486E94++;
  file.m_nId = gTasks_00486E94;
  gTasks_00486E90++;
  file.m_nPos = 0;
  return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220c68);
#endif
#ifdef NON_MATCHING
u64 CFileMgr_CloseIndexedFile(s32 fileId)
{
  DiscFileEntry* files = reinterpret_cast<DiscFileEntry*>(gTasks_005058A8);
  gTasks_00486E90--;
  files[fileId].m_pName = 0;
  return 0;
}
#else
u64 CFileMgr_CloseIndexedFile(s32 param_1)
{
  gTasks_00486E90 = gTasks_00486E90 + -1;
  *(u32 *)((u8*)gTasks_005058A8 + param_1 * 0x14) = 0;
  return 0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 CFileMgr_SeekIndexedFile(s32 fileId, s32 offset, s32 whence)
{
  DiscFileEntry* files = reinterpret_cast<DiscFileEntry*>(gTasks_005058A8);
  DiscFileEntry& file = files[fileId];

  if (whence == 2) {
    offset = static_cast<s32>(file.m_nSize) - offset;
  } else if (whence == 1) {
    offset += static_cast<s32>(file.m_nPos);
  }
  if (offset < 0) {
    offset = 0;
  }
  file.m_nPos = static_cast<u32>(offset);

  s32 size = static_cast<s32>(file.m_nSize);
  if (offset <= size) {
    size = offset;
  }
  file.m_nPos = static_cast<u32>(size);
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220df0);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_GetIndexedFileSize(s32 fileId)
{
  return reinterpret_cast<DiscFileEntry*>(gTasks_005058A8)[fileId].m_nSize;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220e88);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_GetIndexedFilePos(s32 fileId)
{
  return reinterpret_cast<DiscFileEntry*>(gTasks_005058A8)[fileId].m_nPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220ea8);
#endif
#ifdef NON_MATCHING
s32 CFileMgr_ReadIndexedFile(s32 fileId, u64 dst, s32 size, u64 callback, u64 queueType)
{
  DiscFileEntry* file = &reinterpret_cast<DiscFileEntry*>(gTasks_005058A8)[fileId];

  s32 pos = static_cast<s32>(file->m_nPos);
  s32 sectorOffset = pos;
  if (pos < 0) {
    sectorOffset = pos + 0x7FF;
  }
  sectorOffset >>= 11;

  gTasks_004FF8A0 = static_cast<s32>((static_cast<u32>(size) + 0x7FFU) & 0xFFFFF800U);
  CdStreamRead(static_cast<u32>(queueType), dst,
               file->m_nLsn + static_cast<u32>(sectorOffset),
               -static_cast<s64>(size));

  s32 newPos = static_cast<s32>(file->m_nPos) + size;
  gTasks_00486E98++;
  if (newPos < 0) {
    newPos = 0;
  }
  s32 result = gTasks_00486E98;
  file->m_nPos = static_cast<u32>(newPos);
  s32 clampedPos = static_cast<s32>(file->m_nSize);
  if (newPos <= static_cast<s32>(file->m_nSize)) {
    clampedPos = newPos;
  }
  file->m_nPos = static_cast<u32>(clampedPos);
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220ec8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00220FA0);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_ProcessReadQueue(u64 managerAddress)
{
  FileRequestManager* manager = reinterpret_cast<FileRequestManager*>(managerAddress);
  u32 result = 1;

  if (CdStreamGetStatus(0) == 0) {
    if (manager->m_pCurrent != NULL) {
      FileReadRequest* current = manager->m_pCurrent;
      current->m_nResult = static_cast<u32>(current->m_nSize);
      current->m_nBytesRead = static_cast<u32>(current->m_nSize);
      current->m_nSize = 0;
      current->m_pNext->m_pPrev = current->m_pPrev;
      current->m_pPrev->m_pNext = current->m_pNext;
      current->m_pNext = NULL;

      u32 callback = current->m_nCallback;
      if (callback == 0) {
        manager->m_pCurrent = NULL;
      } else {
        reinterpret_cast<FileRequestCallback>(callback)(current);
        manager->m_pCurrent = NULL;
      }
    }

    FileReadRequest* next =
        reinterpret_cast<FileReadRequest*>(CFileMgr_GetPendingReadRequest(static_cast<s32>(managerAddress)));
    manager->m_pCurrent = next;
    if (next == NULL) {
      result = 1;
      if (manager->m_activeList.m_pNext == reinterpret_cast<FileReadRequest*>(&manager->m_activeList)) {
        result = 0;
      }
    } else {
      CSimpleAllocator_SetNodeLock(gStreamingHeap, next->m_nBuffer, 0);
      u32 savedPos = CFileMgr_GetIndexedFilePos(static_cast<u32>(next->m_nFileId));
      CFileMgr_SeekIndexedFile(next->m_nFileId, static_cast<s32>(next->m_nFilePos), 0);
      FileReadRequest* current = manager->m_pCurrent;
      CFileMgr_ReadIndexedFile(current->m_nFileId, static_cast<u64>(current->m_nBuffer),
                               current->m_nSize, static_cast<u64>(current->m_nCallback), 0);
      CFileMgr_SeekIndexedFile(manager->m_pCurrent->m_nFileId, static_cast<s32>(savedPos), 0);
      result = 1;
    }
  }
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220fa8);
#endif
#ifdef NON_MATCHING
s32 CFileMgr_GetPendingReadRequest(s32 managerAddress)
{
  FileRequestManager* manager = reinterpret_cast<FileRequestManager*>(managerAddress);
  FileReadRequest* request = manager->m_activeList.m_pNext;
  if (request == reinterpret_cast<FileReadRequest*>(&manager->m_activeList)) {
    request = NULL;
  }
  return reinterpret_cast<s32>(request);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002210d0);
#endif
#ifdef NON_MATCHING
u64 CFileMgr_InitialiseReadManager(u64 managerAddress)
{
  FileRequestManager* manager = reinterpret_cast<FileRequestManager*>(managerAddress);
  manager->m_pVtable = &gTasks_00490160;

  s32 remaining = 0x3F;
  FileReadRequest* request = &manager->m_aRequests[0];
  do {
    request->m_pNext = NULL;
    remaining--;
    request++;
  } while (remaining != -1);

  FileRequestListHead* freeList = &manager->m_freeList;
  FileReadRequest* freeListHead = reinterpret_cast<FileReadRequest*>(freeList);
  freeList->m_pPrev = freeListHead;
  freeList->m_pNext = freeListHead;

  FileRequestListHead* activeList = &manager->m_activeList;
  FileReadRequest* activeListHead = reinterpret_cast<FileReadRequest*>(activeList);
  activeList->m_pNext = activeListHead;
  activeList->m_pPrev = activeListHead;

  request = &manager->m_aRequests[0];
  for (s32 i = 0; i < 0x40; i++) {
    FileReadRequest* oldTail = freeList->m_pPrev;
    request->m_pNext = freeListHead;
    request->m_pPrev = oldTail;
    oldTail->m_pNext = request;
    freeList->m_pPrev = request;
    request++;
  }

  manager->m_pCurrent = NULL;
  return managerAddress;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002210f8);
#endif
#ifdef NON_MATCHING
s32 CFileMgr_SubmitReadRequest(s32 managerAddress, u64 fileId, u32 buffer, u32 size, s32 delay, u32 callback)
{
  FileRequestManager* manager = reinterpret_cast<FileRequestManager*>(managerAddress);
  FileRequestListHead* freeList = &manager->m_freeList;
  FileReadRequest* freeListHead = reinterpret_cast<FileReadRequest*>(freeList);
  FileReadRequest* request = freeList->m_pNext;

  if (request == freeListHead) {
    request = NULL;
  } else {
    request->m_nBuffer = buffer;
    request->m_nFileId = static_cast<s32>(fileId);
    u32 savedPos = CFileMgr_GetIndexedFilePos(static_cast<u32>(fileId));
    request->m_nFilePos = savedPos;
    request->m_nSize = static_cast<s32>(size);
    request->m_nCallback = callback;
    request->m_nBytesRead = 0;
    request->m_nResult = 0;
    request->m_nState = 0;
    request->m_nPad28 = 0;
    if (delay != 0) {
      delay += m_snTimeInMillisecondsPauseMode;
    }
    request->m_nTime = delay;

    request->m_pNext->m_pPrev = request->m_pPrev;
    request->m_pPrev->m_pNext = request->m_pNext;
    request->m_pNext = NULL;

    FileRequestListHead* activeList = &manager->m_activeList;
    FileReadRequest* activeListHead = reinterpret_cast<FileReadRequest*>(activeList);
    FileReadRequest* oldTail = activeList->m_pPrev;
    request->m_pNext = activeListHead;
    request->m_pPrev = oldTail;
    oldTail->m_pNext = request;
    activeList->m_pPrev = request;
  }
  return reinterpret_cast<s32>(request);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221190);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221270);
#endif
#ifdef NON_MATCHING
void CFileMgr_RemoveReadRequest(s32 managerAddress, s32 requestAddress)
{
  FileRequestManager* manager = reinterpret_cast<FileRequestManager*>(managerAddress);
  FileReadRequest* request = reinterpret_cast<FileReadRequest*>(requestAddress);

  if (request != NULL && request->m_pNext != NULL && manager->m_pCurrent != request) {
    request->m_nResult = request->m_nBytesRead;
    request->m_pNext->m_pPrev = request->m_pPrev;
    request->m_pPrev->m_pNext = request->m_pNext;
    request->m_pNext = NULL;
    if (request->m_nCallback != 0) {
      reinterpret_cast<FileRequestCallback>(request->m_nCallback)(request);
    }
  }
}
#else
void CFileMgr_RemoveReadRequest(s32 param_1, s32 param_2)
{
  if (((param_2 != 0) && (*(s32 *)(param_2 + 4) != 0)) && (*(s32 *)(param_1 + 0xe24) != param_2)) {
    *(u32 *)(param_2 + 0x2c) = *(u32 *)(param_2 + 0x20);
    *(u32 *)(*(s32 *)(param_2 + 4) + 8) = *(u32 *)(param_2 + 8);
    *(u32 *)(*(s32 *)(param_2 + 8) + 4) = *(u32 *)(param_2 + 4);
    *(u32 *)(param_2 + 4) = 0;
    if (*(u64 (**)(...))(param_2 + 0x34) != (u64 (*)(...))0) {
      (*(u64 (*)(...))*(u32*)(param_2 + 0x34))(param_2);
    }
  }
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 CFileMgr_FinishReadRequest(FileRequestManager* manager, FileReadRequest* request, u32* outResult)
{
  CFileMgr_ProcessReadQueue(reinterpret_cast<u64>(manager));

  u32 finished = 0;
  if (request->m_pNext == NULL) {
    finished = 1;
    if (outResult != NULL) {
      *outResult = request->m_nResult;
    }
    request->m_nFileId = 0;

    FileRequestListHead* freeList = &manager->m_freeList;
    FileReadRequest* oldTail = freeList->m_pPrev;
    request->m_pNext = reinterpret_cast<FileReadRequest*>(freeList);
    request->m_pPrev = oldTail;
    oldTail->m_pNext = request;
    freeList->m_pPrev = request;
  }
  return finished;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002212e0);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_WaitForReadRequestResult(FileRequestManager* manager, FileReadRequest* request)
{
  u32 result = 0;
  request->m_nState = 1;

  while (true) {
    UpdateLoadingScreenFrame();
    if (CFileMgr_FinishReadRequest(manager, request, &result) != 0) {
      break;
    }
    DelayThread(1000);
  }
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221368);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002213C8);
#endif
#ifdef NON_MATCHING
FileReadRequest* CFileMgr_RequestRead(u64 fileId, u64 buffer, u64 size, s32 delay, s64 callback, u64 unused)
{
  (void)unused;

  if (callback == 0) {
    if (gTasks_00490158 == 0) {
      TasksFn_00477300();
    }
    FileReadRequest* request = reinterpret_cast<FileReadRequest*>(
        CFileMgr_SubmitReadRequest(gTasks_00490158, fileId, static_cast<u32>(buffer),
                                   static_cast<u32>(size), delay, 0));
    ProcessFileLoader();
    return request;
  }

  FileReadRequest* request = reinterpret_cast<FileReadRequest*>(AllocMemory(0x38));
  request->m_pNext = NULL;
  request->m_nResult = 0;
  request->m_nCallback = static_cast<u32>(callback);
  CFileMgr_ReadIndexedFile(static_cast<s32>(fileId), buffer, static_cast<s32>(size),
                           static_cast<u64>(callback), 4);
  request->m_nResult = static_cast<u32>(size);
  return request;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002213d0);
#endif
#ifdef NON_MATCHING
void CFileMgr_ProcessReadRequests(FileRequestManager* manager, s32 doProcess, s32 waitForCompletion)
{
  if (doProcess == 0) {
    return;
  }

  TasksFn_003cba28();
  if (waitForCompletion != 0) {
    while (CFileMgr_ProcessReadQueue(reinterpret_cast<u64>(manager)) != 0) {
      TasksFn_003cba28();
      UpdateLoadingScreenFrame();
      DelayThread(1000);
    }
  }
  TasksFn_003cba28();
  TasksFn_003cd8a0();
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002214b8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221538);
#endif
#ifdef NON_MATCHING
void CFileMgr_SetReadRequestName(u64 handle, const char* name)
{
  (void)handle;
  (void)name;
}
#else
void TasksFn_00221540(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
void CFileMgr_WaitForReadRequests(u64 doProcess, u64 waitForCompletion)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  CFileMgr_ProcessReadRequests(reinterpret_cast<FileRequestManager*>(gTasks_00490158),
                               static_cast<s32>(doProcess),
                               static_cast<s32>(waitForCompletion));
}
#else
void CFileMgr_WaitForReadRequests(u64 param_1, u64 param_2)
{
  if (gTasks_00490158 == 0) {
    TasksFn_00477300();
  }
  TasksFn_002214b8(gTasks_00490158,param_1,param_2);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CdStreamInit(u32 numChannels)
{
  sceSifInitRpc(0);
  while (true) {
    if (sceSifBindRpc(&gCdStreamRpcClient, 0x65686577u, 0) < 0) {
      DPRINT(gTasks_004ACF70);
    }
    if (gCdStreamRpcClient.m_nRpcState != 0) {
      break;
    }
    for (s32 spin = 9999; spin != 0; --spin) {
    }
  }

  gCdStreamRequest.m_nChannel = numChannels;
  sceSifCallRpc(&gCdStreamRpcClient, 0, 0, &gCdStreamRequest, 0x10, NULL, 0, NULL, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002215a0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221670);
#endif
#ifdef NON_MATCHING
void CdStreamHandleError(u32 errorCode)
{
  u16* errorText = NULL;
  bool validError = true;

  switch (errorCode) {
  case 0xfb:
    if (gTextObject == 0) {
      u64 textMemory = AllocMemory(5000);
      gTextObject = static_cast<s32>(CText_Construct(textMemory));
    }
    errorText = CText_GetOpenCDText(gTextObject);
    break;
  case 0xfc:
    if (gTextObject == 0) {
      u64 textMemory = AllocMemory(5000);
      gTextObject = static_cast<s32>(CText_Construct(textMemory));
    }
    errorText = CText_GetWrongCDText(gTextObject);
    break;
  case 0xfd:
    if (gTextObject == 0) {
      u64 textMemory = AllocMemory(5000);
      gTextObject = static_cast<s32>(CText_Construct(textMemory));
    }
    errorText = CText_GetNoCDText(gTextObject);
    break;
  case 0xfe:
    if (gTextObject == 0) {
      u64 textMemory = AllocMemory(5000);
      gTextObject = static_cast<s32>(CText_Construct(textMemory));
    }
    errorText = CText_GetLoadIn2Text(gTextObject);
    break;
  case 0xff:
    if (gTextObject == 0) {
      u64 textMemory = AllocMemory(5000);
      gTextObject = static_cast<s32>(CText_Construct(textMemory));
    }
    errorText = CText_GetCDErrorText(gTextObject);
    break;
  default:
    validError = false;
    break;
  }

  gTasks_00486E80 = static_cast<s32>(errorCode);
  gTasks_00486E84 = errorText;
  if (validError) {
    m_CodePause = 1;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221678);
#endif
#ifdef NON_MATCHING
void CdStreamUpdate()
{
  CdStreamSync();
  CdStreamHandleError(static_cast<u32>(gTasks_00505BC4));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002217f0);
#endif
#ifdef NON_MATCHING
u32 CdStreamRead(u32 channel, u64 destination, u32 lsn, s64 size)
{
  s32 size32 = static_cast<s32>(size);
  u32 byteCount;
  if (size32 < 0) {
    byteCount = static_cast<u32>(-size32);
  } else {
    byteCount = static_cast<u32>(size32) << 11;
  }

  u32 destAddr = static_cast<u32>(destination);
  u32 alignedByteCount = (byteCount + 0x7ffu) & 0xfffff800u;
  FlushCacheRange(destAddr, destAddr + alignedByteCount);

  gCdStreamRequest.m_nChannel = channel;
  gCdStreamRequest.m_nDestination = destAddr;
  gCdStreamRequest.m_nLsn = lsn;
  gCdStreamRequest.m_nSize = static_cast<u32>(size32);
  gCdStreamRequest.m_nReserved = 0;
  sceSifCallRpc(&gCdStreamRpcClient, 1, 0, &gCdStreamRequest, 0x10,
                &gCdStreamReply, 0x10, NULL, NULL);
  CdStreamHandleError(gCdStreamReply.m_nError);
  return gCdStreamReply.m_nResult;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221818);
#endif
#ifdef NON_MATCHING
u32 CdStreamGetStatus(u32 channel)
{
  gCdStreamRequest.m_nChannel = channel;
  sceSifCallRpc(&gCdStreamRpcClient, 2, 0, &gCdStreamRequest, 0x10,
                &gCdStreamReply, 0x10, NULL, NULL);
  CdStreamHandleError(gCdStreamReply.m_nError);
  return gCdStreamReply.m_nResult;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002218f0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221960);
#endif
#ifdef NON_MATCHING
u32 CdStreamSync()
{
  sceSifCallRpc(&gCdStreamRpcClient, 5, 0, NULL, 0, &gCdStreamReply, 0x10, NULL, NULL);
  return gCdStreamReply.m_nResult;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221968);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002219B8);
#endif
#ifdef NON_MATCHING
LuaErrorState* LuaTaskError_Init(LuaErrorState* self)
{
  self->m_pVtable = &gTasks_00490180;
  self->m_message.m_pData = gEmptyString;
  self->m_message.m_nLength = 0;
  self->m_pLuaState = NULL;
  return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002219d8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221A00);
#endif
#ifdef NON_MATCHING
void LuaTaskError_Append(const char* name, const char* message)
{
  if (name != NULL) {
    if (gTasks_0048FB70 == NULL) {
      TasksFn_00473b68();
    }
    TaskTempString separator;
    TaskTempString line;
    TasksFn_0046f8c0(&separator, gTasks_004ACFE0, StrLen(gTasks_004ACFE0));
    TasksFn_00474188(&line, name, StrLen(name), separator.m_pData, separator.m_nLength);
    TasksFn_00477490(&gTasks_0048FB70->m_message, &line);
    if (line.m_pData != gEmptyString) {
      HeapFree(GetMainHeap(), line.m_pData);
    }
    if (separator.m_pData != gEmptyString) {
      HeapFree(GetMainHeap(), separator.m_pData);
    }
  }
  if (gTasks_0048FB70 == NULL) {
    TasksFn_00473b68();
  }
  TaskTempString lineEnd;
  TaskTempString line;
  TasksFn_0046f8c0(&lineEnd, gTasks_004ACFE8, StrLen(gTasks_004ACFE8));
  TasksFn_00474188(&line, message, StrLen(message), lineEnd.m_pData, lineEnd.m_nLength);
  TasksFn_00477490(&gTasks_0048FB70->m_message, &line);
  if (line.m_pData != gEmptyString) {
    HeapFree(GetMainHeap(), line.m_pData);
  }
  if (lineEnd.m_pData != gEmptyString) {
    HeapFree(GetMainHeap(), lineEnd.m_pData);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221a08);
#endif
#ifdef NON_MATCHING
s64 LuaTaskError_CheckStatus(s64 status)
{
  if (status != 0) {
    if (gTasks_0048FB70 == NULL) {
      TasksFn_00473b68();
    }
    const char* errorMessage = lua_tostring(gTasks_0048FB70->m_pLuaState, -1);
    if (errorMessage == NULL) {
      errorMessage = gTasks_004ACFF0;
    }
    LuaTaskError_Append(gTasks_004AD008, errorMessage);
    if (gTasks_0048FB70 == NULL) {
      TasksFn_00473b68();
    }
    lua_settop(gTasks_0048FB70->m_pLuaState, -2);
  }
  return status;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221bb0);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221C48);
#endif
#ifdef NON_MATCHING
void LuaTaskError_ExecuteString(LuaErrorState* self, const TaskTempString* code)
{
  s64 status = TasksFn_0019b0a0(self->m_pLuaState, code->m_pData);
  LuaTaskError_CheckStatus(status);
}
#else
extern "C" {
s64 LuaTaskError_CheckStatus(s64 param_1) __asm__("FUN_00221bb0");
void TasksFn_00221c50(s32 param_1, s32 param_2)
{
  u64 uVar1;
  
  uVar1 = TasksFn_0019b0a0(*(u32 *)(param_1 + 0x14),*(u32 *)(param_2 + 4));
  LuaTaskError_CheckStatus(uVar1);
  return;
}
}
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00221C78);
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void luaX_next(LexState* ls)
{
  ls->lastline = ls->linenumber;
  if (ls->lookahead.token == TK_EOS) {
    ls->t.token = TasksFn_002f3058(ls, &ls->t.seminfo);
  } else {
    ls->t.token = ls->lookahead.token;
    ls->t.seminfo = ls->lookahead.seminfo;
    ls->lookahead.token = TK_EOS;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221c88);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void luaX_lookahead(LexState* ls)
{
  ls->lookahead.token = TasksFn_002f3058(ls, &ls->lookahead.seminfo);
}
#else
extern "C" {
void TasksFn_00221ce8(u8 * param_1)
{
  *(u32 *)(param_1 + 0x14) = TasksFn_002f3058(param_1, param_1 + 0x18);
}
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void error_expected(LexState* ls, s32 token)
{
  luaX_syntaxerror(ls, luaO_pushfstring(ls->L, gTasks_004AD090,
                                        luaX_token2str(ls, token)));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221d18);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 testnext(LexState* ls, s32 c)
{
  if (ls->t.token == c) {
    luaX_next(ls);
    return 1;
  }
  return 0;
}
#else
extern "C" u8 TasksFn_00221d68(u8 * param_1, s32 param_2)
{
  if (*(s32 *)(param_1 + 0xC) == param_2) {
    luaX_next(reinterpret_cast<LexState*>(param_1));
    return 1;
  }
  return 0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void check(LexState* ls, s32 c)
{
  if (!testnext(ls, c)) {
    error_expected(ls, c);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221d98);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void check_match(LexState* ls, s32 what, s32 who, s32 where)
{
  if (!testnext(ls, what)) {
    if (where == ls->linenumber) {
      error_expected(ls, what);
    } else {
      luaX_syntaxerror(ls, luaO_pushfstring(ls->L, gTasks_004AD0A0,
                                            luaX_token2str(ls, what),
                                            luaX_token2str(ls, who), where));
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221de0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
TString* str_checkname(LexState* ls)
{
  if (ls->t.token != TK_NAME) {
    luaX_syntaxerror(ls, gTasks_004AD0D0);
  }
  TString* ts = ls->t.seminfo.ts;
  luaX_next(ls);
  return ts;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221ea0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void init_exp(expdesc* e, expkind k, s32 i)
{
  e->f = e->t = NO_JUMP;
  e->k = k;
  e->info = i;
}
#else
extern "C" void TasksFn_00221ee8(u32 * param_1, u32 param_2, u32 param_3)
{
  s32 *p = (s32 *)param_1;
  p[1] = (s32)param_3;
  p[3] = -1;
  p[0] = (s32)param_2;
  p[4] = -1;
}
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void codestring(LexState* ls, expdesc* e, TString* s)
{
  s32 index = (s32)TasksFn_003b31b0(ls->fs, s);
  init_exp(e, VK, index);
}
#else
void TasksFn_00221f00(s32 param_1, u32 * param_2, u64 param_3)
{
  u32 ret = TasksFn_003b31b0(*(u32 *)(param_1 + 0x1C), param_3);
  init_exp(reinterpret_cast<expdesc*>(param_2), static_cast<expkind>(4), (s32)ret);
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void checkname(LexState* ls, expdesc* e)
{
  codestring(ls, e, str_checkname(ls));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221f40);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 luaI_registerlocalvar(LexState* ls, TString* varname)
{
  FuncState* fs = ls->fs;
  Proto* f = fs->f;
  luaM_growvector(ls->L, f->locvars, fs->nlocvars, f->sizelocvars,
                  LocVar, MAX_INT, gTasks_004AD0E0);
  s32 index = fs->nlocvars;
  f->locvars[index].varname = varname;
  fs->nlocvars = index + 1;
  return index;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00221f80);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void new_localvar(LexState* ls, TString* name, s32 n)
{
  FuncState* fs = ls->fs;
  luaX_checklimit(ls, fs->nactvar + n + 1, MAXVARS, gTasks_004AD0E8);
  fs->actvar[fs->nactvar + n] = luaI_registerlocalvar(ls, name);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222020);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void adjustlocalvars(LexState* ls, s32 nvars)
{
  FuncState* fs = ls->fs;
  fs->nactvar += nvars;
  for (; nvars != 0; --nvars) {
    LocVar& var = fs->f->locvars[fs->actvar[fs->nactvar - nvars]];
    var.startpc = fs->pc;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002220a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void removevars(LexState* ls, s32 tolevel)
{
  FuncState* fs = ls->fs;
  while (fs->nactvar > tolevel) {
    --fs->nactvar;
    LocVar& var = fs->f->locvars[fs->actvar[fs->nactvar]];
    var.endpc = fs->pc;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222100);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void new_localvarstr(LexState* ls, const char* name, s32 n)
{
  TString* ts = reinterpret_cast<TString*>(TasksFn_002bf408(ls->L, name, StrLen(name)));
  new_localvar(ls, ts, n);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222160);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (scheduling diff only)
void create_local(LexState* ls, const char* name)
{
  new_localvarstr(ls, name, 0);
  adjustlocalvars(ls, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002221c0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 indexupvalue(FuncState* fs, TString* name, expdesc* v)
{
  Proto* f = fs->f;
  for (u32 i = 0; i < f->nups; ++i) {
    if (fs->upvalues[i].k == v->k && fs->upvalues[i].info == v->info) {
      return i;
    }
  }
  luaX_checklimit(fs->ls, f->nups + 1, MAXUPVALUES, gTasks_004AD0F8);
  luaM_growvector(fs->L, f->upvalues, f->nups, f->sizeupvalues,
                  TString*, MAX_INT, gTasks_004AD0E0);
  f->upvalues[f->nups] = name;
  fs->upvalues[f->nups] = *v;
  return (u32)f->nups++;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002221f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 searchvar(FuncState* fs, TString* name)
{
  for (s32 i = fs->nactvar - 1; i >= 0; --i) {
    if (name == fs->f->locvars[fs->actvar[i]].varname) {
      return i;
    }
  }
  return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222348);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void markupval(FuncState* fs, s32 level)
{
  BlockCnt* block = fs->bl;
  while (block != NULL && block->nactvar > level) {
    block = block->previous;
  }
  if (block != NULL) {
    block->upval = 1;
  }
}
#else
void markupval(s32 param_1, s32 param_2)
{
  s32 *node = *(s32 **)(param_1 + 0x14);
  while (node != NULL && node[2] > param_2) {
    node = (s32 *)*node;
  }
  if (node != NULL) {
    node[3] = 1;
  }
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void singlevaraux(FuncState* fs, TString* name, expdesc* var, s32 base)
{
  if (fs == NULL) {
    init_exp(var, VGLOBAL, NO_REG);
  } else {
    s32 v = searchvar(fs, name);
    if (v >= 0) {
      init_exp(var, VLOCAL, v);
      if (base == 0) {
        markupval(fs, v);
      }
    } else {
      singlevaraux(fs->prev, name, var, 0);
      if (var->k == VGLOBAL) {
        if (base != 0) {
          var->info = (s32)TasksFn_003b31b0(fs, name);
        }
      } else {
        var->info = (s32)indexupvalue(fs, name, var);
        var->k = VUPVAL;
      }
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002223d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
TString* singlevar(LexState* ls, expdesc* var, s32 base)
{
  TString* varname = str_checkname(ls);
  singlevaraux(ls->fs, varname, var, base);
  return varname;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002224d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void adjust_assign(LexState* ls, s32 nvars, s32 nexps, expdesc* e)
{
  FuncState* fs = ls->fs;
  s32 extra = nvars - nexps;
  if (e->k == VCALL) {
    extra++;
    if (extra > 0) {
      luaK_reserveregs(fs, extra - 1);
    } else {
      extra = 0;
    }
    luaK_setcallreturns(fs, e, extra);
  } else {
    if (e->k != VVOID) {
      luaK_exp2nextreg(fs, e);
    }
    if (extra > 0) {
      s32 reg = fs->freereg;
      luaK_reserveregs(fs, extra);
      luaK_nil(fs, reg, extra);
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222538);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void code_params(LexState* ls, s32 nparams, s32 dots)
{
  FuncState* fs = ls->fs;
  adjustlocalvars(ls, nparams);
  luaX_checklimit(ls, fs->nactvar, MAXPARAMS, gTasks_004AD108);
  fs->f->numparams = (lu_byte)fs->nactvar;
  fs->f->is_vararg = (lu_byte)dots;
  if (dots != 0) {
    create_local(ls, gTasks_004AD118);
  }
  luaK_reserveregs(fs, fs->nactvar);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002225e8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void enterblock(FuncState* fs, BlockCnt* bl, s32 isbreakable)
{
  bl->breaklist = NO_JUMP;
  bl->isbreakable = isbreakable;
  bl->nactvar = fs->nactvar;
  bl->upval = 0;
  bl->previous = fs->bl;
  fs->bl = bl;
}
#else
void enterblock(s32 param_1, u32 * param_2, u32 param_3)
{
  s32 *p = (s32 *)param_2;
  s32 tmp;
  p[4] = (s32)param_3;
  p[1] = -1;
  tmp = *(s32 *)(param_1 + 0x34);
  p[3] = 0;
  p[2] = tmp;
  p[0] = *(s32 *)(param_1 + 0x14);
  *(s32 **)(param_1 + 0x14) = p;
}
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void leaveblock(FuncState* fs)
{
  BlockCnt* bl = fs->bl;
  fs->bl = bl->previous;
  removevars(fs->ls, bl->nactvar);
  if (bl->upval != 0) {
    luaK_codeABC(fs, OP_CLOSE, bl->nactvar, 0, 0);
  }
  fs->freereg = fs->nactvar;
  luaK_patchtohere(fs, bl->breaklist);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222698);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void pushclosure(LexState* ls, FuncState* func, expdesc* v)
{
  FuncState* fs = ls->fs;
  Proto* f = fs->f;
  luaM_growvector(ls->L, f->p, fs->np, f->sizep, Proto*,
                  MAXARG_Bx, gTasks_004AD120);
  f->p[fs->np++] = func->f;
  init_exp(v, VRELOCABLE, luaK_codeABx(fs, OP_CLOSURE, 0, fs->np - 1));
  for (s32 i = 0; i < (s32)func->f->nups; ++i) {
    OpCode op = (func->upvalues[i].k == VLOCAL) ? OP_MOVE : OP_GETUPVAL;
    luaK_codeABC(fs, op, 0, func->upvalues[i].info, 0);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222710);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void open_func(LexState* ls, FuncState* fs)
{
  Proto* f = luaF_newproto(ls->L);
  fs->f = f;
  fs->prev = ls->fs;
  fs->ls = ls;
  fs->L = ls->L;
  ls->fs = fs;
  fs->pc = 0;
  fs->lasttarget = 0;
  fs->jpc = NO_JUMP;
  fs->freereg = 0;
  fs->nk = 0;
  fs->h = luaH_new(ls->L, 0, 0);
  fs->np = 0;
  fs->nlocvars = 0;
  fs->nactvar = 0;
  fs->bl = NULL;
  f->source = ls->source;
  f->maxstacksize = 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222838);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void close_func(LexState* ls)
{
  lua_State* L = ls->L;
  FuncState* fs = ls->fs;
  Proto* f = fs->f;
  removevars(ls, 0);
  luaK_codeABC(fs, OP_RETURN, 0, 1, 0);
  luaM_reallocvector(L, f->code, f->sizecode, fs->pc, Instruction);
  f->sizecode = fs->pc;
  luaM_reallocvector(L, f->lineinfo, f->sizelineinfo, fs->pc, s32);
  f->sizelineinfo = fs->pc;
  luaM_reallocvector(L, f->k, f->sizek, fs->nk, TObject);
  f->sizek = fs->nk;
  luaM_reallocvector(L, f->p, f->sizep, fs->np, Proto*);
  f->sizep = fs->np;
  luaM_reallocvector(L, f->locvars, f->sizelocvars, fs->nlocvars, LocVar);
  f->sizelocvars = fs->nlocvars;
  luaM_reallocvector(L, f->upvalues, f->sizeupvalues, f->nups, TString*);
  f->sizeupvalues = f->nups;
  ls->fs = fs->prev;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002228e0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
Proto* luaY_parser(lua_State* L, ZIO* z, Mbuffer* buff)
{
  LexState lexstate;
  FuncState funcstate;
  lexstate.buff = buff;
  lexstate.nestlevel = 0;
  TString* source = luaS_newlstr(L, z->name, StrLen(z->name));
  luaX_setinput(L, &lexstate, z, source);
  open_func(&lexstate, &funcstate);
  luaX_next(&lexstate);
  chunk(&lexstate);
  if (lexstate.t.token != TK_EOS) {
    luaX_syntaxerror(&lexstate, reinterpret_cast<const char*>(gTasks_004AD138));
  }
  close_func(&lexstate);
  return funcstate.f;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222a70);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void luaY_field(LexState* ls, expdesc* v)
{
  FuncState* fs = ls->fs;
  expdesc key;
  luaK_exp2anyreg(fs, v);
  luaX_next(ls);
  checkname(ls, &key);
  luaK_indexed(fs, v, &key);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222b18);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void luaY_index(LexState* ls, expdesc* v)
{
  luaX_next(ls);
  expr(ls, v);
  luaK_exp2val(ls->fs, v);
  check(ls, ']');
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222b80);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
struct ConsControl {
  expdesc v;
  expdesc* t;
  s32 nh;
  s32 na;
  s32 tostore;
};

void recfield(LexState* ls, ConsControl* cc)
{
  FuncState* fs = ls->fs;
  s32 reg = fs->freereg;
  expdesc key;
  expdesc val;
  if (ls->t.token == TK_NAME) {
    luaX_checklimit(ls, cc->nh, MAX_INT, gTasks_004AD148);
    cc->nh++;
    checkname(ls, &key);
  } else {
    luaY_index(ls, &key);
  }
  check(ls, '=');
  luaK_exp2RK(fs, &key);
  expr(ls, &val);
  s32 keyRK = luaK_exp2RK(fs, &key);
  s32 valRK = luaK_exp2RK(fs, &val);
  luaK_codeABC(fs, OP_SETTABLE, cc->t->info, keyRK, valRK);
  fs->freereg = reg;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222bd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void closelistfield(FuncState* fs, ConsControl* cc)
{
  if (cc->v.k == VVOID) {
    return;
  }
  luaK_exp2nextreg(fs, &cc->v);
  cc->v.k = VVOID;
  if (cc->tostore == LFIELDS_PER_FLUSH) {
    luaK_codeABx(fs, OP_SETLIST, cc->t->info, cc->na - 1);
    cc->tostore = 0;
    fs->freereg = cc->t->info + 1;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222cd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void lastlistfield(FuncState* fs, ConsControl* cc)
{
  if (cc->tostore == 0) {
    return;
  }
  if (cc->v.k == VCALL) {
    luaK_setcallreturns(fs, &cc->v, LUA_MULTRET);
    luaK_codeABx(fs, OP_SETLISTO, cc->t->info, cc->na - 1);
  } else {
    if (cc->v.k != VVOID) {
      luaK_exp2nextreg(fs, &cc->v);
    }
    luaK_codeABx(fs, OP_SETLIST, cc->t->info, cc->na - 1);
  }
  fs->freereg = cc->t->info + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222d58);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void listfield(LexState* ls, ConsControl* cc)
{
  expr(ls, &cc->v);
  luaX_checklimit(ls, cc->na, MAXARG_Bx, gTasks_004AD148);
  cc->na++;
  cc->tostore++;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222e08);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void constructor(LexState* ls, expdesc* t)
{
  FuncState* fs = ls->fs;
  s32 line = ls->linenumber;
  s32 pc = luaK_codeABC(fs, OP_NEWTABLE, 0, 0, 0);
  ConsControl cc;
  cc.na = cc.nh = cc.tostore = 0;
  cc.t = t;
  init_exp(t, VRELOCABLE, pc);
  init_exp(&cc.v, VVOID, 0);
  luaK_exp2nextreg(ls->fs, t);
  check(ls, '{');
  do {
    testnext(ls, ';');
    if (ls->t.token == '}') {
      break;
    }
    closelistfield(fs, &cc);
    switch (ls->t.token) {
      case TK_NAME:
        luaX_lookahead(ls);
        if (ls->lookahead.token != '=') {
          listfield(ls, &cc);
        } else {
          recfield(ls, &cc);
        }
        break;
      case '[':
        recfield(ls, &cc);
        break;
      default:
        listfield(ls, &cc);
        break;
    }
  } while (testnext(ls, ',') || testnext(ls, ';'));
  check_match(ls, '}', '{', line);
  lastlistfield(fs, &cc);
  SETARG_B(fs->f->code[pc], luaO_int2fb((u32)cc.na));
  SETARG_C(fs->f->code[pc], luaO_log2((u32)cc.nh) + 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222e70);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void parlist(LexState* ls)
{
  s32 nparams = 0;
  s32 dots = 0;
  if (ls->t.token != ')') {
    do {
      switch (ls->t.token) {
        case TK_DOTS:
          dots = 1;
          luaX_next(ls);
          break;
        case TK_NAME:
          new_localvar(ls, str_checkname(ls), nparams++);
          break;
        default:
          luaX_syntaxerror(ls, reinterpret_cast<const char*>(gTasks_004AD160));
          break;
      }
    } while (!dots && testnext(ls, ','));
  }
  code_params(ls, nparams, dots);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223080);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void body(LexState* ls, expdesc* e, s32 needself, s32 line)
{
  FuncState new_fs;
  open_func(ls, &new_fs);
  new_fs.f->lineDefined = line;
  check(ls, '(');
  if (needself) {
    create_local(ls, reinterpret_cast<const char*>(gTasks_004AD180));
  }
  parlist(ls);
  check(ls, ')');
  chunk(ls);
  check_match(ls, TK_END, TK_FUNCTION, line);
  close_func(ls);
  pushclosure(ls, &new_fs, e);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223168);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 explist1(LexState* ls, expdesc* v)
{
  s32 count = 1;
  expr(ls, v);
  while (testnext(ls, ',') != 0) {
    luaK_exp2nextreg(ls->fs, v);
    expr(ls, v);
    ++count;
  }
  return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223228);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_0022329C);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void funcargs(LexState* ls, expdesc* f)
{
  FuncState* fs = ls->fs;
  expdesc args;
  s32 line = ls->linenumber;
  switch (ls->t.token) {
    case '{':
      constructor(ls, &args);
      break;
    case '(':
      if (line != ls->lastline) {
        luaX_syntaxerror(ls, gTasks_004AD188);
      }
      luaX_next(ls);
      if (ls->t.token == ')') {
        args.k = VVOID;
      } else {
        explist1(ls, &args);
        luaK_setcallreturns(fs, &args, LUA_MULTRET);
      }
      check_match(ls, ')', '(', line);
      break;
    case TK_STRING:
      codestring(ls, &args, ls->t.seminfo.ts);
      luaX_next(ls);
      break;
    default:
      luaX_syntaxerror(ls, gTasks_004AD1C0);
      return;
  }
  s32 base = f->info;
  s32 nparams;
  if (args.k == VCALL) {
    nparams = LUA_MULTRET;
  } else {
    if (args.k != VVOID) {
      luaK_exp2nextreg(fs, &args);
    }
    nparams = fs->freereg - (base + 1);
  }
  init_exp(f, VCALL, luaK_codeABC(fs, OP_CALL, base, nparams + 1, 2));
  luaK_fixline(fs, line);
  fs->freereg = base + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002232a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void prefixexp(LexState* ls, expdesc* v)
{
  switch (ls->t.token) {
    case '(': {
      s32 line = ls->linenumber;
      luaX_next(ls);
      expr(ls, v);
      check_match(ls, ')', '(', line);
      luaK_dischargevars(ls->fs, v);
      break;
    }
    case TK_NAME:
      singlevar(ls, v, 1);
      break;
    default:
      luaX_syntaxerror(ls, gTasks_004AD1E0);
      break;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223440);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void primaryexp(LexState* ls, expdesc* v)
{
  FuncState* fs = ls->fs;
  prefixexp(ls, v);
  for (;;) {
    switch (ls->t.token) {
      case '.':
        luaY_field(ls, v);
        break;
      case '[': {
        expdesc key;
        luaK_exp2anyreg(fs, v);
        luaY_index(ls, &key);
        luaK_indexed(fs, v, &key);
        break;
      }
      case ':': {
        expdesc key;
        luaX_next(ls);
        checkname(ls, &key);
        luaK_self(fs, v, &key);
        funcargs(ls, v);
        break;
      }
      case '(':
      case TK_STRING:
      case '{':
        luaK_exp2nextreg(fs, v);
        funcargs(ls, v);
        break;
      default:
        return;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002234f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void simpleexp(LexState* ls, expdesc* v)
{
  s32 token = ls->t.token;
  if (token == '{') {
    constructor(ls, v);
    return;
  }
  if (token == TK_FUNCTION) {
    luaX_next(ls);
    body(ls, v, 0, ls->linenumber);
    return;
  }
  if (token == TK_STRING) {
    codestring(ls, v, ls->t.seminfo.ts);
  } else {
    expkind kind;
    s32 value = 0;
    if (token == TK_NIL) {
      kind = VNIL;
    } else if (token == TK_FALSE) {
      kind = VFALSE;
    } else if (token == TK_TRUE) {
      kind = VTRUE;
    } else if (token == TK_NUMBER) {
      kind = VK;
      value = luaK_numberK(ls->fs, ls->t.seminfo.r);
    } else {
      primaryexp(ls, v);
      return;
    }
    init_exp(v, kind, value);
  }
  luaX_next(ls);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223660);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
UnOpr getunopr(s32 op)
{
  switch (op) {
    case '-':
      return OPR_MINUS;
    case TK_NOT:
      return OPR_NOT;
    default:
      return OPR_NOUNOPR;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002237b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
BinOpr getbinopr(s32 op)
{
  switch (op) {
    case '+': return OPR_ADD;
    case '-': return OPR_SUB;
    case '*': return OPR_MULT;
    case '/': return OPR_DIV;
    case '^': return OPR_POW;
    case TK_CONCAT: return OPR_CONCAT;
    case TK_NE:
    case TK_NE2: return OPR_NE;
    case TK_EQ: return OPR_EQ;
    case '<': return OPR_LT;
    case TK_LE: return OPR_LE;
    case '>': return OPR_GT;
    case TK_GE: return OPR_GE;
    case TK_AND: return OPR_AND;
    case TK_OR: return OPR_OR;
    default: return OPR_NOBINOPR;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002237e8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
BinOpr subexpr(LexState* ls, expdesc* v, s32 limit)
{
  const u8* priority = reinterpret_cast<const u8*>(gTasks_004AD300);
  expdesc v2;

  s32 nestlevel = ls->nestlevel + 1;
  ls->nestlevel = nestlevel;
  if (nestlevel >= 0xc9) {
    luaX_syntaxerror(ls, reinterpret_cast<const char*>(gTasks_004AD1F8));
  }

  UnOpr uop = getunopr(ls->t.token);
  if (uop == OPR_NOUNOPR) {
    simpleexp(ls, v);
  } else {
    luaX_next(ls);
    subexpr(ls, v, 8);
    luaK_prefix(ls->fs, uop, v);
  }

  BinOpr op = getbinopr(ls->t.token);
  while (op != OPR_NOBINOPR && static_cast<s32>(priority[op * 2]) > limit) {
    luaX_next(ls);
    luaK_infix(ls->fs, op, v);
    BinOpr nextop = subexpr(ls, &v2, priority[op * 2 + 1]);
    luaK_posfix(ls->fs, op, v, &v2);
    op = nextop;
  }

  ls->nestlevel = ls->nestlevel - 1;
  return op;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223950);
#endif
#ifdef NON_MATCHING
void expr(LexState* ls, expdesc* v)
{
  subexpr(ls, v, -1);
}
#else
void TasksFn_00223ad0(u64 param_1, u64 param_2)
{
  TasksFn_00223950(param_1, param_2, -1);
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 block_follow(s32 token)
{
  switch (token) {
    case TK_ELSE:
    case TK_ELSEIF:
    case TK_END:
    case TK_UNTIL:
    case TK_EOS:
      return 1;
    default:
      return 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223af0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void block(LexState* ls)
{
  FuncState* fs = ls->fs;
  BlockCnt bl;

  enterblock(fs, &bl, 0);
  chunk(ls);
  leaveblock(fs);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223b40);
#endif
#ifdef NON_MATCHING
struct LHS_assign {
  LHS_assign* prev;
  expdesc v;
};

// Logic-verified against SLUS_215.90
void check_conflict(LexState* ls, LHS_assign* lh, expdesc* v)
{
  FuncState* fs = ls->fs;
  s32 extra = fs->freereg;
  bool conflict = false;

  for (; lh; lh = lh->prev) {
    if (lh->v.k == VINDEXED) {
      if (lh->v.info == v->info) {
        conflict = true;
        lh->v.info = extra;
      }
      if (lh->v.aux == v->info) {
        conflict = true;
        lh->v.aux = extra;
      }
    }
  }

  if (conflict) {
    luaK_codeABC(fs, OP_MOVE, fs->freereg, v->info, 0);
    luaK_reserveregs(fs, 1);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223b90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void assignment(LexState* ls, LHS_assign* lh, s32 nvars)
{
  expdesc e;

  if (lh->v.k < VLOCAL || lh->v.k > VINDEXED) {
    luaX_syntaxerror(ls, reinterpret_cast<const char*>(gTasks_004AD210));
  }
  if (testnext(ls, ',') != 0) {
    LHS_assign nv;
    nv.prev = lh;
    primaryexp(ls, &nv.v);
    if (nv.v.k == VLOCAL) {
      check_conflict(ls, lh, &nv.v);
    }
    assignment(ls, &nv, nvars + 1);
  } else {
    check(ls, '=');
    s32 nexps = explist1(ls, &e);
    if (nexps != nvars) {
      adjust_assign(ls, nvars, nexps, &e);
      if (nexps > nvars) {
        ls->fs->freereg -= nexps - nvars;
      }
    } else {
      luaK_setcallreturns(ls->fs, &e, 1);
      luaK_storevar(ls->fs, &lh->v, &e);
      return;
    }
  }
  init_exp(&e, VNONRELOC, ls->fs->freereg - 1);
  luaK_storevar(ls->fs, &lh->v, &e);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223c38);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void cond(LexState* ls, expdesc* v)
{
  expr(ls, v);
  if (v->k == VNIL) {
    v->k = VFALSE;
  }
  luaK_goiftrue(ls->fs, v);
  luaK_patchtohere(ls->fs, v->t);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223da0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void whilestat(LexState* ls, s32 line)
{
  Instruction codeexp[106];
  FuncState* fs = ls->fs;

  luaX_next(ls);
  s32 whileinit = luaK_jump(fs);
  s32 expinit = luaK_getlabel(fs);
  expdesc v;
  expr(ls, &v);
  if (v.k == VK) {
    v.k = VTRUE;
  }
  s32 lineexp = ls->linenumber;
  luaK_goiffalse(fs, &v);
  luaK_concat(fs, &v.f, fs->jpc);
  fs->jpc = NO_JUMP;
  s32 sizeexp = fs->pc - expinit;
  if (sizeexp > 100) {
    luaX_syntaxerror(ls, reinterpret_cast<const char*>(gTasks_004AD220));
  }
  for (s32 i = 0; i < sizeexp; ++i) {
    codeexp[i] = fs->f->code[expinit + i];
  }
  fs->pc = expinit;
  BlockCnt bl;
  enterblock(fs, &bl, 1);
  check(ls, TK_DO);
  s32 blockinit = luaK_getlabel(fs);
  block(ls);
  luaK_patchtohere(fs, whileinit);
  if (v.t != NO_JUMP) {
    v.t += fs->pc - expinit;
  }
  if (v.f != NO_JUMP) {
    v.f += fs->pc - expinit;
  }
  for (s32 i = 0; i < sizeexp; ++i) {
    luaK_code(fs, codeexp[i], lineexp);
  }
  check_match(ls, TK_END, TK_WHILE, line);
  leaveblock(fs);
  luaK_patchlist(fs, v.t, blockinit);
  luaK_patchtohere(fs, v.f);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223e00);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void repeatstat(LexState* ls, s32 line)
{
  FuncState* fs = ls->fs;
  s32 repeat_init = luaK_getlabel(fs);
  expdesc v;
  BlockCnt bl;

  enterblock(fs, &bl, 1);
  luaX_next(ls);
  block(ls);
  check_match(ls, TK_UNTIL, TK_REPEAT, line);
  cond(ls, &v);
  luaK_patchlist(fs, v.f, repeat_init);
  leaveblock(fs);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224010);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
s32 exp1(LexState* ls)
{
  expdesc e;

  expr(ls, &e);
  s32 k = e.k;
  luaK_exp2nextreg(ls->fs, &e);
  return k;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002240b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void forbody(LexState* ls, s32 base, s32 line, s32 nvars, s32 isnum)
{
  BlockCnt bl;
  FuncState* fs = ls->fs;

  adjustlocalvars(ls, nvars);
  check(ls, TK_DO);
  enterblock(fs, &bl, 1);
  s32 prep = luaK_getlabel(fs);
  block(ls);
  luaK_patchtohere(fs, prep - 1);
  s32 endfor;
  if (isnum) {
    endfor = luaK_codeABx(fs, OP_FORLOOP, base, (u32)(NO_JUMP + MAXARG_sBx));
  } else {
    endfor = luaK_codeABC(fs, OP_TFORLOOP, base, 0, nvars - 3);
  }
  luaK_fixline(fs, line);
  if (!isnum) {
    endfor = luaK_jump(fs);
  }
  luaK_patchlist(fs, endfor, prep);
  leaveblock(fs);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002240f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void fornum(LexState* ls, TString* varname, s32 line)
{
  FuncState* fs = ls->fs;
  s32 base = fs->freereg;

  new_localvar(ls, varname, 0);
  new_localvarstr(ls, gTasks_004AD240, 1);
  new_localvarstr(ls, gTasks_004AD250, 2);
  check(ls, '=');
  exp1(ls);
  check(ls, ',');
  exp1(ls);
  if (testnext(ls, ',') == 0) {
    luaK_codeABx(fs, OP_LOADK, fs->freereg, luaK_numberK(fs, 1.0f));
    luaK_reserveregs(fs, 1);
  } else {
    exp1(ls);
  }
  luaK_codeABC(fs, OP_SUB, fs->freereg - 3, fs->freereg - 3, fs->freereg - 1);
  luaK_jump(fs);
  forbody(ls, base, line, 3, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224220);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void forlist(LexState* ls, TString* indexname)
{
  FuncState* fs = ls->fs;
  expdesc e;
  s32 count = 0;
  s32 base = fs->freereg;

  new_localvarstr(ls, gTasks_004AD260, count++);
  new_localvarstr(ls, gTasks_004AD270, count++);
  new_localvar(ls, indexname, count++);
  while (testnext(ls, ',') != 0) {
    new_localvar(ls, str_checkname(ls), count++);
  }
  check(ls, TK_IN);
  s32 line = ls->linenumber;
  s32 extra = explist1(ls, &e);
  adjust_assign(ls, count, extra, &e);
  luaK_checkstack(fs, 3);
  luaK_codeABx(fs, OP_TFORPREP, base, (u32)(NO_JUMP + MAXARG_sBx));
  forbody(ls, base, line, count, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224350);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224474);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void forstat(LexState* ls, s32 line)
{
  FuncState* fs = ls->fs;
  BlockCnt bl;

  enterblock(fs, &bl, 0);
  luaX_next(ls);
  TString* varname = str_checkname(ls);
  switch (ls->t.token) {
    case '=':
      fornum(ls, varname, line);
      break;
    case ',':
    case TK_IN:
      forlist(ls, varname);
      break;
    default:
      luaX_syntaxerror(ls, gTasks_004AD280);
      break;
  }
  check_match(ls, TK_END, TK_FOR, line);
  leaveblock(fs);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224478);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void test_then_block(LexState* ls, expdesc* v)
{
  luaX_next(ls);
  cond(ls, v);
  check(ls, TK_THEN);
  block(ls);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224560);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void ifstat(LexState* ls, s32 line)
{
  FuncState* fs = ls->fs;
  expdesc v;
  s32 escapelist = NO_JUMP;

  test_then_block(ls, &v);
  while (ls->t.token == TK_ELSEIF) {
    luaK_concat(fs, &escapelist, luaK_jump(fs));
    luaK_patchtohere(fs, v.f);
    test_then_block(ls, &v);
  }
  if (ls->t.token == TK_ELSE) {
    luaK_concat(fs, &escapelist, luaK_jump(fs));
    luaK_patchtohere(fs, v.f);
    luaX_next(ls);
    block(ls);
  } else {
    luaK_concat(fs, &escapelist, v.f);
  }
  luaK_patchtohere(fs, escapelist);
  check_match(ls, TK_END, TK_IF, line);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002245b0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void localfunc(LexState* ls)
{
  FuncState* fs = ls->fs;
  expdesc v;
  expdesc b;

  new_localvar(ls, str_checkname(ls), 0);
  init_exp(&v, VLOCAL, fs->freereg);
  luaK_reserveregs(fs, 1);
  adjustlocalvars(ls, 1);
  body(ls, &b, 0, ls->linenumber);
  luaK_storevar(fs, &v, &b);
  s32 index = fs->nactvar - 1;
  s32 localIndex = fs->actvar[index];
  fs->f->locvars[localIndex].startpc = fs->pc;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002246d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void localstat(LexState* ls)
{
  s32 nvars = 0;
  do {
    TString* varname = str_checkname(ls);
    new_localvar(ls, varname, nvars);
    ++nvars;
  } while (testnext(ls, ',') != 0);

  expdesc e;
  s32 nexps;
  if (testnext(ls, '=') != 0) {
    nexps = explist1(ls, &e);
  } else {
    e.k = VVOID;
    nexps = 0;
  }
  adjust_assign(ls, nvars, nexps, &e);
  adjustlocalvars(ls, nvars);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002247a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u8 funcname(LexState* ls, expdesc* v)
{
  singlevar(ls, v, 1);
  while (ls->t.token == '.') {
    luaY_field(ls, v);
  }
  if (ls->t.token == ':') {
    luaY_field(ls, v);
    return 1;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224840);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void funcstat(LexState* ls, s32 line)
{
  expdesc v;
  expdesc b;
  luaX_next(ls);
  u8 ismethod = funcname(ls, &v);
  body(ls, &b, (s32)ismethod, line);
  luaK_storevar(ls->fs, &v, &b);
  luaK_fixline(ls->fs, line);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002248d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void exprstat(LexState* ls)
{
  FuncState* fs = ls->fs;
  LHS_assign lh;
  primaryexp(ls, &lh.v);
  if (lh.v.k == VCALL) {
    luaK_setcallreturns(fs, &lh.v, 0);
  } else {
    lh.prev = NULL;
    assignment(ls, &lh, 1);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224950);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void retstat(LexState* ls)
{
  FuncState* fs = ls->fs;
  luaX_next(ls);
  s32 first;
  s32 nret;
  if (block_follow(ls->t.token) != 0 || ls->t.token == ';') {
    first = 0;
    nret = 0;
  } else {
    expdesc e;
    nret = explist1(ls, &e);
    if (e.k == VCALL) {
      luaK_setcallreturns(fs, &e, -1);
      if (nret == 1) {
        Instruction* instr = &fs->f->code[e.info];
        SET_OPCODE(*instr, OP_TAILCALL);
      }
      first = fs->nactvar;
      nret = -1;
    } else if (nret == 1) {
      first = luaK_exp2anyreg(fs, &e);
    } else {
      luaK_exp2nextreg(fs, &e);
      first = fs->nactvar;
    }
  }
  luaK_codeABC(fs, OP_RETURN, first, nret + 1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002249c8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void breakstat(LexState* ls)
{
  FuncState* fs = ls->fs;
  BlockCnt* bl = fs->bl;
  s32 upval = 0;
  luaX_next(ls);
  while (bl != NULL && bl->isbreakable == 0) {
    upval |= bl->upval;
    bl = bl->previous;
  }
  if (bl == NULL) {
    luaX_syntaxerror(ls, gTasks_004AD298);
  }
  if (upval != 0) {
    luaK_codeABC(fs, OP_CLOSE, bl->nactvar, 0, 0);
  }
  s32 j = luaK_jump(fs);
  luaK_concat(fs, &bl->breaklist, j);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224ad0);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224B88);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 statement(LexState* ls)
{
  s32 line = ls->linenumber;
  switch (ls->t.token) {
    case TK_BREAK:
      breakstat(ls);
      return 1;
    case TK_DO:
      luaX_next(ls);
      block(ls);
      check_match(ls, TK_END, TK_DO, line);
      return 0;
    case TK_FOR:
      forstat(ls, line);
      return 0;
    case TK_FUNCTION:
      funcstat(ls, line);
      return 0;
    case TK_IF:
      ifstat(ls, line);
      return 0;
    case TK_LOCAL:
      luaX_next(ls);
      if (testnext(ls, TK_FUNCTION) != 0) {
        localfunc(ls);
      } else {
        localstat(ls);
      }
      return 0;
    case TK_REPEAT:
      repeatstat(ls, line);
      return 0;
    case TK_RETURN:
      retstat(ls);
      return 1;
    case TK_WHILE:
      whilestat(ls, line);
      return 0;
    default:
      exprstat(ls);
      return 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224b90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void chunk(LexState* ls)
{
  s32 status = 0;
  ls->nestlevel++;
  if (ls->nestlevel >= 201) {
    luaX_syntaxerror(ls, reinterpret_cast<const char*>(gTasks_004AD1F8));
  }
  while (status == 0 && block_follow(ls->t.token) == 0) {
    status = (s32)statement(ls);
    testnext(ls, ';');
    ls->fs->freereg = ls->fs->nactvar;
  }
  ls->nestlevel--;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224ce0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAnimManager::Init(CAnimManagerData* pData)
{
  m_pData = pData;
}
#else
void TasksFn_00224d80(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0xc) = param_2;
  return;
}
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224D88);
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CAnimBlock* CAnimManager::GetAnimationBlock(const char* name)
{
  for (s32 i = 0; i < m_pData->m_numAnimBlocks; i++) {
    if (StrCaseCmp(m_pData->m_animBlocks[i].m_name, name) == 0) {
      return &m_pData->m_animBlocks[i];
    }
  }
  return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224d90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CAnimManager::GetAnimationBlockIndex(const char* name)
{
  CAnimBlock* animBlock = GetAnimationBlock(name);
  if (animBlock == NULL) {
    return -1;
  }
  return (s32)(animBlock - m_pData->m_animBlocks);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224e48);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
CAnimBlendHierarchy* CAnimManager::GetAnimation(const char* name, CAnimBlock* animBlock)
{
  CAnimBlendHierarchy* anim = &m_pData->m_pAnimations[animBlock->m_firstIndex];
  for (s32 i = 0; i < animBlock->m_numAnims; i++) {
    if (StrCaseCmp(anim->m_szName, name) == 0) {
      return anim;
    }
    anim++;
  }
  return NULL;
}
#else
s32 TasksFn_00224ea0(s32 param_1, u64 param_2, s32 param_3)
{
  s64 lVar1;
  s32 iVar2;
  s32 iVar3;
  
  iVar3 = 0;
  iVar2 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1013c) + *(s32 *)(param_3 + 0x1c) * 0x28;
  if (0 < *(s32 *)(param_3 + 0x20)) {
    do {
      lVar1 = StrCaseCmp(iVar2 + 4,param_2);
      if (lVar1 == 0) {
        return iVar2;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x28;
    } while (iVar3 < *(s32 *)(param_3 + 0x20));
  }
  return 0;
}
#endif
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224F40);
#ifdef NON_MATCHING
const char* CAnimManager::GetAnimGroupName(s32 groupId)
{
  return m_pData->m_aAnimAssocDefinitions[groupId].m_szName;
}
#else
s32 TasksFn_00224f48(s32 param_1, s32 param_2)
{
  return *(s32 *)(param_1 + 0xc) + param_2 * 0x34;
}
#endif
#ifdef NON_MATCHING
CAnimBlendAssociation* CAnimManager::CreateAnimAssociation(s32 groupId, s32 animId)
{
  return m_pData->m_pAnimAssocGroups[groupId].CopyAnimation(animId);
}
#else
u64 TasksFn_00224f60(s32 param_1, s32 param_2, u64 param_3)
{
  return TasksFn_001cfa90(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1014c) + param_2 * 0x14,param_3);
  
}
#endif
#ifdef NON_MATCHING
CAnimBlendAssociation* CAnimManager::GetAnimAssociation(s32 groupId, s32 animId)
{
  return m_pData->m_pAnimAssocGroups[groupId].GetAnimation(animId);
}
#else
u64 TasksFn_00224f98(s32 param_1, s32 param_2, u64 param_3)
{
  return TasksFn_001cf9d0(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1014c) + param_2 * 0x14,param_3);
  
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
struct CRpClumpAnimPlugin {
  u8 m_pad00[0x18];                 // 0x00..0x17
  CAnimBlendClumpData* m_pAnimData; // 0x18..0x1B
};

static inline void PrependAnimAssociation(CAnimBlendClumpData* clumpData,
                                          CAnimBlendAssociation* anim)
{
  if (clumpData->m_pNext != NULL) {
    clumpData->m_pNext->m_pPrev = anim;
  }
  anim->m_pNext = clumpData->m_pNext;
  anim->m_pPrev = reinterpret_cast<CAnimBlendAssociation*>(clumpData);
  clumpData->m_pNext = anim;
}

CAnimBlendAssociation* CAnimManager::AddAnimation(void* clump, s32 groupId, s32 animId)
{
  CAnimBlendAssociation* anim = CreateAnimAssociation(groupId, animId);
  CAnimBlendClumpData* clumpData = reinterpret_cast<CRpClumpAnimPlugin*>(clump)->m_pAnimData;

  if ((anim->m_nFlags & ASSOC_MOVEMENT) == 0) {
    anim->Start(0.0f);
  } else {
    CAnimBlendAssociation* syncanim = NULL;
    for (CAnimBlendAssociation* link = clumpData->m_pNext; link != NULL; link = link->m_pNext) {
      if ((link->m_nFlags & ASSOC_MOVEMENT) != 0) {
        syncanim = link;
        break;
      }
    }
    if (syncanim != NULL) {
      anim->SyncAnimation(syncanim);
      anim->m_nFlags |= ASSOC_RUNNING;
    } else {
      anim->Start(0.0f);
    }
  }

  anim->m_nUnk40 = 1;
  PrependAnimAssociation(clumpData, anim);
  return anim;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224fd0);
#endif
#ifdef NON_MATCHING
CAnimBlendAssociation* CAnimManager::AddAnimationAndSync(void* clump, CAnimBlendAssociation* syncanim,
                                                         s32 groupId, s32 animId)
{
  CAnimBlendAssociation* anim = CreateAnimAssociation(groupId, animId);
  CAnimBlendClumpData* clumpData = reinterpret_cast<CRpClumpAnimPlugin*>(clump)->m_pAnimData;

  if ((anim->m_nFlags & ASSOC_MOVEMENT) != 0 && syncanim != NULL) {
    anim->SyncAnimation(syncanim);
    anim->m_nFlags |= ASSOC_RUNNING;
  } else {
    anim->Start(0.0f);
  }

  PrependAnimAssociation(clumpData, anim);
  anim->m_nUnk40 = 1;
  return anim;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002250a0);
#endif
#ifdef NON_MATCHING
CAnimBlendAssociation* CAnimManager::BlendAnimation(void* clump, s32 groupId, s32 animId, f32 delta)
{
  CAnimBlendAssociation* found = NULL;
  CAnimBlendAssociation* movementAnim = NULL;
  bool removePrevAnim = false;
  CAnimBlendClumpData* clumpData = reinterpret_cast<CRpClumpAnimPlugin*>(clump)->m_pAnimData;

  CAnimBlendAssociation* templateAnim = GetAnimAssociation(groupId, animId);
  bool isMovement = (templateAnim->m_nFlags & ASSOC_MOVEMENT) != 0;
  templateAnim = GetAnimAssociation(groupId, animId);
  bool isPartial = (templateAnim->m_nFlags & ASSOC_PARTIAL) != 0;
  templateAnim = GetAnimAssociation(groupId, animId);

  if ((templateAnim->m_nFlags & 0x100000) == 0 && clumpData->m_pNext != NULL) {
    CAnimBlendAssociation* link;
    for (link = clumpData->m_pNext; link != NULL; link = link->m_pNext) {
      if (isMovement && (link->m_nFlags & ASSOC_MOVEMENT) != 0) {
        movementAnim = link;
      }

      if (link->m_nAnimId == animId) {
        found = link;
        continue;
      }
      if ((link->m_nFlags & 0x100000) != 0) {
        continue;
      }
      if (((link->m_nFlags & ASSOC_PARTIAL) != 0) != isPartial) {
        continue;
      }

      if (link->m_fBlendAmount > 0.0f) {
        f32 blendDelta = -delta * link->m_fBlendAmount;
        if (blendDelta < link->m_fBlendDelta || !isPartial) {
          link->m_fBlendDelta = blendDelta;
        }
      } else {
        link->m_fBlendDelta = -1.0f;
      }
      removePrevAnim = true;
      link->m_nFlags |= ASSOC_DELETEFADEDOUT;
    }
  }

  if (found == NULL) {
    found = AddAnimationAndSync(clump, movementAnim, groupId, animId);
    if (!removePrevAnim && !isPartial) {
      found->m_fBlendAmount = 1.0f;
      return found;
    }
    found->m_fBlendDelta = delta;
    found->m_fBlendAmount = 0.0f;
  } else {
    found->m_fBlendDelta = (1.0f - found->m_fBlendAmount) * delta;
    if ((found->m_nFlags & ASSOC_RUNNING) == 0 &&
        found->m_fCurrentTime == found->m_pHierarchy->m_fTotalTime) {
      found->Start(0.0f);
    }
  }
  return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225148);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAnimManager::CreateAnimAssocGroups()
{
  for (s32 i = 0; i < m_pData->m_numAnimAssocGroups; i++) {
    CAnimBlendAssocGroup* group = &m_pData->m_pAnimAssocGroups[i];
    group->m_nGroupId = (u32)i;

    CAnimAssocDefinition* def = &m_pData->m_aAnimAssocDefinitions[i];
    CAnimBlock* block = GetAnimationBlock(def->m_szBlockName);
    if (block == NULL || block->m_bLoaded == 0 || group->m_pAnimBlock != NULL) {
      continue;
    }

    CBaseModelInfo* mi = CModelInfo::GetModelInfo(8);
    mi->GetRwObject();
    void* clump = mi->CreateInstance();
    RpAnimBlendClumpInit(clump);

    group->m_nFirstAnimId = def->m_nFirstAnimId;
    group->CreateAssociations(def->m_szBlockName, clump, (s32)def->m_nNumAnims);

    for (u32 j = 0; j < group->m_nNumAssociations; j++) {
      CAnimAssocDesc* desc = &m_pData->m_aAnimAssocDescs[def->m_nFirstAnimId + j];
      CAnimBlendAssociation* assoc = group->GetAnimation(desc->m_nAnimId);
      assoc->m_nFlags |= desc->m_nFlags;
    }

    if (IsClumpSkinned(clump) != 0) {
      RpClumpForAllAtomics(clump, AtomicRemoveAnimFromSkinCB, NULL);
    }
    RpClumpDestroy(clump);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225378);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00225600);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAnimManager::RemoveAnimBlock(s32 block)
{
  CAnimBlock* animBlock = &m_pData->m_animBlocks[block];

  s16 animGroupId = -1;
  if (block == GetAnimationBlockIndex(gTasks_004AD368)) {
    animGroupId = 3;
  }
  if (block == GetAnimationBlockIndex(gTasks_004AD370)) {
    animGroupId = 5;
  }
  if (block == GetAnimationBlockIndex(gTasks_004AD378)) {
    animGroupId = 4;
  }
  if (block == GetAnimationBlockIndex(gTasks_004AD380)) {
    animGroupId = 6;
  }

  CPool* pedPool = CPools::GetPedPool();
  for (s32 i = 0; i < pedPool->m_nSize; i++) {
    CPed* ped = static_cast<CPed*>(pedPool->GetSlotRaw(i, 0xD20));
    if (ped == NULL || ped->m_pRwObject == NULL) {
      continue;
    }

    CAnimBlendAssociation* assoc = RpAnimBlendClumpGetFirstAssociation(ped->m_pRwObject);
    while (assoc != NULL) {
      CAnimBlendAssociation* toRemove = NULL;
      if (assoc->m_nGroupId == animGroupId) {
        toRemove = assoc;
      }
      assoc = assoc->m_pNext;
      if (toRemove != NULL) {
        TasksFn_0018ed00(toRemove);
      }
    }
  }

  for (s32 i = 0; i < m_pData->m_numAnimAssocGroups; i++) {
    CAnimBlendAssocGroup* group = &m_pData->m_pAnimAssocGroups[i];
    if (group->m_pAnimBlock == animBlock) {
      group->DestroyAssociations();
    }
  }

  if (animBlock->m_pAnimBuffer != NULL) {
    if (animBlock->m_numAnims != 0) {
      for (s32 i = 0; i < animBlock->m_numAnims; i++) {
        CStreaming_UnregisterPointer(&m_pData->m_pAnimations[animBlock->m_firstIndex + i], 4);
      }
    }
    CStreaming_UnregisterPointer(&animBlock->m_pAnimBuffer, 4);
    HeapFree(gStreamingHeap, animBlock->m_pAnimBuffer);
  }

  animBlock->m_nRefCount = 0;
  animBlock->m_pAnimBuffer = NULL;
  animBlock->m_bLoaded = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225610);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAnimManager::AddAnimBlockRef(s32 block)
{
  m_pData->m_animBlocks[block].m_nRefCount++;
}
#else
void TasksFn_00225888(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  *(s16 *)(iVar1 + 0x18) = *(s16 *)(iVar1 + 0x18) + 1;
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAnimManager::RemoveAnimBlockRef(s32 block)
{
  CAnimBlock* animBlock = &m_pData->m_animBlocks[block];
  if (--animBlock->m_nRefCount == 0) {
    TasksFn_003cbc88(block);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002258b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CAnimManager::RemoveAnimBlockRefWithoutDelete(s32 block)
{
  m_pData->m_animBlocks[block].m_nRefCount--;
}
#else
void TasksFn_00225910(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  *(s16 *)(iVar1 + 0x18) = *(s16 *)(iVar1 + 0x18) + -1;
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CAnimManager::GetNumRefsToAnimBlock(s32 block)
{
  return m_pData->m_animBlocks[block].m_nRefCount;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225940);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00225968);
#endif
struct CRpClumpAnimAssociation {
  u8 m_pad00[0x18];
  CAnimBlendAssociation* m_pAssociation; // 0x18
};

struct CRopeParam {
  s32 m_nType;          // 0x00
  f32 m_fSegmentLength; // 0x04
};

struct CRope {
  s32 m_nType;             // 0x00
  u32 m_bActive;           // 0x04
  u32 m_bWasRegistered;    // 0x08
  u32 m_unk;               // 0x0C
  u32 m_nId;               // 0x10
  u32 m_nUpdateTimer;      // 0x14
  u8 m_pad18[0x08];        // 0x18..0x1F
  CVectorPad m_pos[32];    // 0x20..0x21F
  CVectorPad m_speed[32];  // 0x220..0x41F
  u32 m_nOwner;            // 0x420
  u32 m_pEntity;           // 0x424
  u32 m_pSecondaryEntity;  // 0x428
  u32 m_nUnk42C;           // 0x42C
  f32 m_fUnk430;           // 0x430
  u8 m_pad434[0x0C];       // 0x434..0x43F
};

extern "C" {
  extern CRopeParam CRope_ms_aParams[] __asm__("D_00486EA0");
  extern CRope CRopes_aRopes[8] __asm__("D_00505C00");
}

#ifdef NON_MATCHING
u32 ClumpHasAnimAssociation(void* manager, void* clump, s16 animId)
{
  (void)manager;
  CAnimBlendAssociation* assoc =
      reinterpret_cast<CRpClumpAnimAssociation*>(clump)->m_pAssociation;
  while (assoc != NULL) {
    if (assoc->m_nAnimId == animId) {
      return 1;
    }
    assoc = assoc->m_pNext;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225978);
#endif
#ifdef NON_MATCHING
void CAnimManager_LoadAnimBlock(CAnimManager* manager, s32 blockIndex,
                                CAnimBlendHierarchy** hierarchies, void* buffer)
{
  CAnimBlock* animBlock = &manager->m_pData->m_animBlocks[blockIndex];
  for (u32 i = 0; i < (u32)animBlock->m_numAnims; i++) {
    CAnimBlendHierarchy* dst =
        &manager->m_pData->m_pAnimations[animBlock->m_firstIndex + i];
    *dst = *hierarchies[i];
    CStreaming_RegisterPointer(dst, 4, 1);
  }
  manager->CreateAnimAssocGroups();
  animBlock->m_pAnimBuffer = buffer;
  animBlock->m_bLoaded = 1;
  CStreaming_RegisterPointer(&animBlock->m_pAnimBuffer, 4, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002259a8);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff: v0 vs a0)
f32 GetRopeNodeSpacing(s32 ropeType)
{
  return CRope_ms_aParams[ropeType].m_fSegmentLength;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225af0);
#endif
#ifdef NON_MATCHING
void CRopes_Init(void)
{
  for (s32 i = 7; i >= 0; i--) {
    CRopes_aRopes[i].m_bActive = 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b08);
#endif
#ifdef NON_MATCHING
void CRopes_Update(void)
{
  CRope* rope = CRopes_aRopes;
  CRope* ropeEnd = rope + 8;
  do {
    if (rope->m_bActive != 0) {
      CRope_Update(rope);
    }
    rope++;
  } while (rope < ropeEnd);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b38);
#endif
#ifdef NON_MATCHING
void CRopes_Render(void)
{
  CRope* rope = CRopes_aRopes;
  CRope* ropeEnd = rope + 8;
  do {
    if (rope->m_bActive != 0) {
      CRope_Render(rope);
    }
    rope++;
  } while (rope < ropeEnd);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b90);
#endif
#ifdef NON_MATCHING
CRope* CRopes_FindRopeById(u32 id)
{
  for (s32 i = 0; i < 8; i++) {
    CRope* rope = &CRopes_aRopes[i];
    if (rope->m_nId == id) {
      return rope;
    }
  }
  return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225be8);
#endif
#ifdef NON_MATCHING
u32 CRopes_RegisterRope(u32 id, u32 ropeType, const CVectorPad* pos, u32 unk, s64 setUpdateTimer)
{
  for (s32 i = 0; i < 8; i++) {
    CRope* rope = &CRopes_aRopes[i];
    if (rope->m_bActive != 0 && rope->m_nId == id) {
      rope->m_pos[0] = *pos;
      rope->m_speed[0] = CVectorPad(0.0f, 0.0f, 0.0f);
      rope->m_bWasRegistered = 1;
      CRope_CreateVisualObject(rope);
      return 1;
    }
  }

  for (s32 i = 0; i < 8; i++) {
    CRope* rope = &CRopes_aRopes[i];
    if (rope->m_bActive == 0) {
      rope->m_nId = id;
      rope->m_nType = ropeType;
      rope->m_pos[0] = *pos;
      rope->m_nOwner = unk;
      CRope_Init(rope);
      if (setUpdateTimer != 0) {
        rope->m_nUpdateTimer = m_snTimeInMilliseconds + 20000;
      } else {
        rope->m_nUpdateTimer = 0;
      }

      f32 delta = GetRopeNodeSpacing(rope->m_nType) * 0.03125f;
      for (s32 j = 1; j < 32; j++) {
        rope->m_pos[j] = rope->m_pos[j - 1];
        if ((j & 1) != 0) {
          rope->m_pos[j].x += delta;
        } else {
          rope->m_pos[j].x -= delta;
        }
        rope->m_speed[j] = CVectorPad(0.0f, 0.0f, 0.0f);
      }
      rope->m_bActive = 1;
      CRope_CreateVisualObject(rope);
      return 1;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225c20);
#endif
#ifdef NON_MATCHING
void CRopes_SetSpeedOfTopNode(u32 id, const CVectorPad* speed)
{
  for (s32 i = 0; i < 8; i++) {
    CRope* rope = &CRopes_aRopes[i];
    if (rope->m_bActive != 0 && rope->m_nId == id) {
      rope->m_speed[0] = *speed;
      return;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225e70);
#endif
#ifdef NON_MATCHING
u32 CRopes_FindCoorsAlongRope(f32 t, u32 id, CVectorPad* coors)
{
  for (s32 i = 0; i < 8; i++) {
    CRope* rope = &CRopes_aRopes[i];
    if (rope->m_bActive != 0 && rope->m_nId == id) {
      if (t < 0.0f) {
        t = 0.0f;
      } else if (t >= 0.999f) {
        t = 0.999f;
      }

      f32 scaled = t * 31.0f;
      s32 node = (s32)scaled;
      f32 frac = scaled - (f32)node;
      f32 oneMinusFrac = 1.0f - frac;
      const CVectorPad& p0 = rope->m_pos[node];
      const CVectorPad& p1 = rope->m_pos[node + 1];
      coors->x = oneMinusFrac * p0.x + frac * p1.x;
      coors->y = oneMinusFrac * p0.y + frac * p1.y;
      coors->z = oneMinusFrac * p0.z + frac * p1.z;
      coors->pad = 0.0f;
      return 1;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225ed0);
#endif
#ifdef NON_MATCHING
CRope* CRope_ClearEntityRefs(CRope* rope)
{
  rope->m_pEntity = 0;
  rope->m_pSecondaryEntity = 0;
  return rope;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226000);
#endif
#ifdef NON_MATCHING
void CRope_Update(CRope* rope)
{
  if (ms_fTimeStep <= 0.0f) {
    return;
  }

  f32 step = PowF(0.85f, ms_fTimeStep);
  if (rope->m_bWasRegistered == 0 && rope->m_nUpdateTimer < (u32)m_snTimeInMilliseconds) {
    rope->m_speed[0].z -= 0.0015f * ms_fTimeStep;
    rope->m_pos[0] += rope->m_speed[0] * ms_fTimeStep;
  }

  for (s32 i = 1; i < 32; i++) {
    CVectorPad prevPos = rope->m_pos[i];
    rope->m_pos[i] += rope->m_speed[i] * step * ms_fTimeStep;
    rope->m_pos[i].z -= 0.05f * ms_fTimeStep;

    CVectorPad dist = rope->m_pos[i] - rope->m_pos[i - 1];
    f32 spacing = GetRopeNodeSpacing(rope->m_nType) * 0.03125f;
    f32 scale = spacing / sqrtf(dist.x * dist.x + dist.y * dist.y + dist.z * dist.z);
    rope->m_pos[i] = rope->m_pos[i - 1] + dist * scale;
    rope->m_speed[i] = (rope->m_pos[i] - prevPos) * (1.0f / ms_fTimeStep);
  }

  if (rope->m_nType >= 2) {
    CRope_UpdateAttachedEntities(rope);
  }
  if (rope->m_bWasRegistered == 0 && rope->m_pos[0].z < 0.0f) {
    CRope_Destroy(rope);
  }
  rope->m_bWasRegistered = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226060);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CRope::Update entity attachment / VCS swat rope physics)
void CRope_UpdateAttachedEntities(CRope* rope)
{
  if (rope->m_fUnk430 < 0.01f) {
    rope->m_fUnk430 = 0.01f;
  } else if (rope->m_fUnk430 > 0.9f) {
    rope->m_fUnk430 = 0.9f;
  }

  CPhysical* secondary = reinterpret_cast<CPhysical*>(rope->m_pSecondaryEntity);
  f32 coupling;
  if (secondary == NULL) {
    CPhysical* primary = reinterpret_cast<CPhysical*>(rope->m_pEntity);
    primary->m_bFlag9 = 1;
    coupling = gTasks_00486EC8;
  } else {
    secondary->m_nStaticFrames = 0;
    f32 mass = secondary->m_fMass;
    secondary->m_bFlag9 = 1;
    coupling = gTasks_00486EC8 + mass * 0.00083333335f * gTasks_00486ECC;
    if (coupling > 0.5f) {
      coupling = 0.5f;
    }
    reinterpret_cast<CPhysical*>(rope->m_pEntity)->m_bFlag9 = 0;
  }

  CPhysical* attached = (secondary != NULL)
      ? secondary
      : reinterpret_cast<CPhysical*>(rope->m_pEntity);

  if (attached != NULL) {
    CVectorPad basePos = attached->m_matrix.pos;

    if (secondary == attached) {
      f32 topOffset = GetEntityModelBoundMaxZ(attached)
                    - GetEntityModelBoundMinZ(reinterpret_cast<CEntity*>(rope->m_pEntity));
      basePos.x = attached->m_matrix.at.x * topOffset + attached->m_matrix.pos.x;
      basePos.y = attached->m_matrix.at.y * topOffset + attached->m_matrix.pos.y;
      basePos.z = attached->m_matrix.at.z * topOffset + attached->m_matrix.pos.z;
    }

    CVectorPad targetPos = basePos;
    CVectorPad solvedPos;
    if (CRope_ConstrainToTarget(rope, &targetPos, &solvedPos) != 0) {
      f32 dx = solvedPos.x - basePos.x;
      f32 dy = solvedPos.y - basePos.y;
      f32 dz = solvedPos.z - basePos.z;
      CPlaceable_SetPosn(attached->m_matrix.pos.x + dx,
                         attached->m_matrix.pos.y + dy,
                         attached->m_matrix.pos.z + dz,
                         reinterpret_cast<u64>(attached));

      CVectorPad ropeDir;
      ropeDir.x = solvedPos.x - rope->m_pos[0].x;
      ropeDir.y = solvedPos.y - rope->m_pos[0].y;
      ropeDir.z = solvedPos.z - rope->m_pos[0].z;

      CPhysical* owner = reinterpret_cast<CPhysical*>(rope->m_nOwner);
      CVectorPad ownerVel;
      ownerVel.x = owner->m_vecMoveSpeed.x + owner->m_vecMoveFriction.x;
      ownerVel.y = owner->m_vecMoveSpeed.y + owner->m_vecMoveFriction.y;
      ownerVel.z = owner->m_vecMoveSpeed.z + owner->m_vecMoveFriction.z;

      CVectorPad topDelta;
      topDelta.x = rope->m_pos[0].x - solvedPos.x;
      topDelta.y = rope->m_pos[0].y - solvedPos.y;
      topDelta.z = rope->m_pos[0].z - solvedPos.z;

      CVectorPad speed = CrossProduct(ownerVel, topDelta);
      speed.x += owner->m_vecFrictionMoveSpeed.x + owner->m_vecTurnSpeed.x;
      speed.y += owner->m_vecFrictionMoveSpeed.y + owner->m_vecTurnSpeed.y;
      speed.z += owner->m_vecFrictionMoveSpeed.z + owner->m_vecTurnSpeed.z;

      CVectorPad targetVel;
      targetVel.x = attached->m_vecFrictionMoveSpeed.x - speed.x;
      targetVel.y = attached->m_vecFrictionMoveSpeed.y - speed.y;
      targetVel.z = attached->m_vecFrictionMoveSpeed.z - speed.z;

      f32 lenSq = ropeDir.x * ropeDir.x + ropeDir.y * ropeDir.y + ropeDir.z * ropeDir.z;
      if (lenSq <= 0.0f) {
        ropeDir.x = 1.0f;
      } else {
        f32 invLen = 1.0f / sqrtf(lenSq);
        ropeDir.x *= invLen;
        ropeDir.y *= invLen;
        ropeDir.z *= invLen;
      }

      f32 proj = ropeDir.x * targetVel.x + ropeDir.y * targetVel.y + ropeDir.z * targetVel.z;
      if (proj > 0.0f) {
        targetVel.x -= proj * ropeDir.x;
        targetVel.y -= proj * ropeDir.y;
        targetVel.z -= proj * ropeDir.z;
      }
      targetVel.x += speed.x;
      targetVel.y += speed.y;
      targetVel.z += speed.z;

      f32 invCoupling = 1.0f - coupling;
      CVectorPad speedDelta;
      speedDelta.x = targetVel.x - attached->m_vecFrictionMoveSpeed.x;
      speedDelta.y = targetVel.y - attached->m_vecFrictionMoveSpeed.y;
      speedDelta.z = targetVel.z - attached->m_vecFrictionMoveSpeed.z;

      CVectorPad attachedSpeed;
      attachedSpeed.x = attached->m_vecFrictionMoveSpeed.x + invCoupling * speedDelta.x;
      attachedSpeed.y = attached->m_vecFrictionMoveSpeed.y + invCoupling * speedDelta.y;
      attachedSpeed.z = attached->m_vecFrictionMoveSpeed.z + invCoupling * speedDelta.z;
      attachedSpeed.pad = attached->m_vecFrictionMoveSpeed.pad;
      SetFrictionMoveSpeed(attached, &attachedSpeed);

      CVectorPad ownerSpeed;
      ownerSpeed.x = owner->m_vecFrictionMoveSpeed.x - coupling * speedDelta.x;
      ownerSpeed.y = owner->m_vecFrictionMoveSpeed.y - coupling * speedDelta.y;
      ownerSpeed.z = owner->m_vecFrictionMoveSpeed.z - coupling * speedDelta.z;
      ownerSpeed.pad = owner->m_vecFrictionMoveSpeed.pad;
      SetFrictionMoveSpeed(owner, &ownerSpeed);

      CVectorPad newAt;
      newAt.x = -ropeDir.x;
      newAt.y = -ropeDir.y;
      newAt.z = -ropeDir.z;

      if (secondary == NULL) {
        CVectorPad oldUp = attached->m_matrix.up;
        CVectorPad newRight = CrossProduct(oldUp, newAt);
        CVectorPad newUp = CrossProduct(newAt, newRight);
        attached->m_matrix.right.x = newRight.x;
        attached->m_matrix.right.y = newRight.y;
        attached->m_matrix.right.z = newRight.z;
        attached->m_matrix.up.x = newUp.x;
        attached->m_matrix.up.y = newUp.y;
        attached->m_matrix.up.z = newUp.z;
        attached->m_matrix.at.x = newAt.x;
        attached->m_matrix.at.y = newAt.y;
        attached->m_matrix.at.z = newAt.z;
      } else {
        // Retail temporary-matrix ownership cleanup checks (unreachable in practice).
        volatile u64 tempMatrixFlagsA = 0;
        void* volatile tempMatrixPtrA = NULL;
        tempMatrixFlagsA = tempMatrixFlagsA & ~1ULL;

        CMatrix oldMatrix = attached->m_matrix;
        CVectorPad oldUp = attached->m_matrix.up;
        CVectorPad newRight = CrossProduct(oldUp, newAt);
        CVectorPad newUp = CrossProduct(newAt, newRight);
        attached->m_matrix.right.x = newRight.x;
        attached->m_matrix.right.y = newRight.y;
        attached->m_matrix.right.z = newRight.z;
        attached->m_matrix.up.x = newUp.x;
        attached->m_matrix.up.y = newUp.y;
        attached->m_matrix.up.z = newUp.z;
        attached->m_matrix.at.x = newAt.x;
        attached->m_matrix.at.y = newAt.y;
        attached->m_matrix.at.z = newAt.z;

        volatile u64 tempMatrixFlagsB = 0;
        void* volatile tempMatrixPtrB = NULL;
        tempMatrixFlagsB = tempMatrixFlagsB & ~1ULL;

        attached->m_matrix.right.x = attached->m_matrix.right.x * 0.1f + oldMatrix.right.x * 0.9f;
        attached->m_matrix.right.y = attached->m_matrix.right.y * 0.1f + oldMatrix.right.y * 0.9f;
        attached->m_matrix.right.z = attached->m_matrix.right.z * 0.1f + oldMatrix.right.z * 0.9f;
        attached->m_matrix.up.x = attached->m_matrix.up.x * 0.1f + oldMatrix.up.x * 0.9f;
        attached->m_matrix.up.y = attached->m_matrix.up.y * 0.1f + oldMatrix.up.y * 0.9f;
        attached->m_matrix.up.z = attached->m_matrix.up.z * 0.1f + oldMatrix.up.z * 0.9f;
        attached->m_matrix.at.x = attached->m_matrix.at.x * 0.1f + oldMatrix.at.x * 0.9f;
        attached->m_matrix.at.y = attached->m_matrix.at.y * 0.1f + oldMatrix.at.y * 0.9f;
        attached->m_matrix.at.z = attached->m_matrix.at.z * 0.1f + oldMatrix.at.z * 0.9f;

        if ((tempMatrixFlagsB & 1ULL) != 0) {
          if (tempMatrixPtrB != NULL) {
            DestroyRwMatrix(tempMatrixPtrB);
          }
        }
        if ((tempMatrixFlagsA & 1ULL) != 0) {
          if (tempMatrixPtrA != NULL) {
            DestroyRwMatrix(tempMatrixPtrA);
          }
        }
      }

      attached->UpdateRW();
      if (attached->m_bFlag11 || attached->m_bFlag43) {
        attached->m_bFlag11 = 0;
        CPhysical_AddToMovingList(attached);
      }
    }

    if (secondary != NULL) {
      volatile u64 tempMatrixFlagsC = 0;
      void* volatile tempMatrixPtrC = NULL;
      tempMatrixFlagsC = tempMatrixFlagsC & ~1ULL;

      CMatrix tempMatrix = secondary->m_matrix;
      CPhysical* primary = reinterpret_cast<CPhysical*>(rope->m_pEntity);
      SetFrictionMoveSpeed(primary, &secondary->m_vecFrictionMoveSpeed);

      f32 topOffset = GetEntityModelBoundMaxZ(secondary)
                    - GetEntityModelBoundMinZ(reinterpret_cast<CEntity*>(rope->m_pEntity));
      tempMatrix.pos.x = secondary->m_matrix.at.x * topOffset + secondary->m_matrix.pos.x;
      tempMatrix.pos.y = secondary->m_matrix.at.y * topOffset + secondary->m_matrix.pos.y;
      tempMatrix.pos.z = secondary->m_matrix.at.z * topOffset + secondary->m_matrix.pos.z;

      primary->m_matrix = tempMatrix;
      primary->UpdateRW();

      if ((tempMatrixFlagsC & 1ULL) != 0) {
        if (tempMatrixPtrC != NULL) {
          DestroyRwMatrix(tempMatrixPtrC);
        }
      }
    }

    CPhysical* primary = reinterpret_cast<CPhysical*>(rope->m_pEntity);
    if (primary != NULL) {
      if (primary->m_bFlag11 || primary->m_bFlag43) {
        primary->m_bFlag11 = 0;
        CPhysical_AddToMovingList(primary);
      }
    }
  }

  secondary = reinterpret_cast<CPhysical*>(rope->m_pSecondaryEntity);
  if (secondary == NULL) {
    if (rope->m_nUnk42C == 0) {
      CRope_AttachToVehicle(rope);
      CRope_AttachNearbyObject(rope);
    } else {
      rope->m_nUnk42C--;
    }
  } else {
    if (!secondary->m_bFlag53) {
      CRope_ReleaseSecondaryEntity(rope);
    }
    secondary = reinterpret_cast<CPhysical*>(rope->m_pSecondaryEntity);
    if (secondary != NULL) {
      if (secondary->m_bFlag21) {
        CRope_ReleaseSecondaryEntity(rope);
      }
      secondary = reinterpret_cast<CPhysical*>(rope->m_pSecondaryEntity);
      if (secondary != NULL && secondary->IsVehicle()) {
        CVehicle* vehicle = reinterpret_cast<CVehicle*>(secondary);
        if (vehicle->m_vehType == 6 && vehicle->m_pDriver != NULL) {
          CRope_ReleaseSecondaryEntity(rope);
        }
      }
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226360);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CRope_AttachToVehicle(CRope* rope)
{
  CPool* vehiclePool = reinterpret_cast<CPool*>(ms_pVehiclePool);
  CVehicle* attachedVehicle = NULL;
  f32 attachZ = 0.0f;

  for (s32 i = vehiclePool->m_nSize - 1; i >= 0; i--) {
    CVehicle* vehicle = vehiclePool->GetSlot<CVehicle>(i, 0x8c0);
    if (vehicle == NULL ||
        !vehicle->m_bFlag53 ||
        (vehicle->m_vehType != 0 && vehicle->m_vehType != 6) ||
        vehicle->m_bFlag21) {
      continue;
    }

    f32 height = GetEntityModelBoundMaxZ(vehicle);
    f32 candidateX = vehicle->m_matrix.at.x * height + vehicle->m_matrix.pos.x;
    f32 candidateY = vehicle->m_matrix.at.y * height + vehicle->m_matrix.pos.y;
    f32 candidateZ = vehicle->m_matrix.at.z * height + vehicle->m_matrix.pos.z;
    f32 dx = candidateX - rope->m_pos[31].x;
    f32 dy = candidateY - rope->m_pos[31].y;
    f32 dz = candidateZ - rope->m_pos[31].z;
    if (sqrtf(dx * dx + dy * dy + dz * dz) >= 1.5f) {
      continue;
    }

    attachedVehicle = vehicle;
    attachZ = candidateZ;
    break;
  }

  if (attachedVehicle == NULL) {
    return;
  }

  rope->m_pSecondaryEntity = reinterpret_cast<u32>(attachedVehicle);
  CEntity_RegisterReference(attachedVehicle,
                            reinterpret_cast<CEntity**>(&rope->m_pSecondaryEntity));
  attachedVehicle->m_nPhysicalFlags |= 0x2000000000000000ULL;
  if (attachedVehicle->m_nEntityStatus == STATUS_SIMPLE) {
    attachedVehicle->m_nEntityStatus = STATUS_PHYSICS;
  }

  f32 height = GetEntityModelBoundMaxZ(attachedVehicle);
  CPlaceable_SetPosn(attachedVehicle->m_matrix.at.x * height + attachedVehicle->m_matrix.pos.x,
                     attachedVehicle->m_matrix.at.y * height + attachedVehicle->m_matrix.pos.y,
                     attachedVehicle->m_matrix.at.z * height + attachedVehicle->m_matrix.pos.z,
                     rope->m_pEntity);
  reinterpret_cast<CEntity*>(rope->m_pEntity)->m_bFlag9 = 0;

  f32 zDelta = rope->m_pos[31].z - attachZ;
  if (zDelta > 0.0f) {
    f32 spacing = GetRopeNodeSpacing(rope->m_nType);
    f32 value = rope->m_fUnk430 - zDelta / spacing - (spacing * 0.03125f) / spacing;
    if (value < 0.01f) {
      value = 0.01f;
    }
    rope->m_fUnk430 = value;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227008);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CRope_Render(CRope* rope)
{
  if (CCamera_IsSphereVisible(20.0f, &TheCamera, &rope->m_pos[16],
                              &TheCamera.m_cameraMatrix) == 0) {
    return;
  }

  RwIm3DVertexStub* vertex = TempBufferRenderVertices;
  for (s32 i = 0; i < 32; i++) {
    vertex->x = rope->m_pos[i].x;
    vertex->y = rope->m_pos[i].y;
    vertex->z = rope->m_pos[i].z;
    vertex->r = 0x80;
    vertex->g = 0x80;
    vertex->b = 0x80;
    vertex->a = 100;
    vertex++;
  }

  RwRenderStateSet(10, 1);
  RwRenderStateSet(8, 5);
  RwRenderStateSet(9, 6);
  RwRenderStateSet(1, 0);
  if (RwIm3DTransform(TempBufferRenderVertices, 0x20, 0, 0x18) != 0) {
    RwIm3DRenderIndexedPrimitive(2, gTasks_00486ED0, 0x3e);
    RwIm3DEnd();
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227348);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 CRopes_CreateRopeWithSwatComingDown(CVectorPad* pos)
{
  if (CStreaming_HasModelLoaded(9) == 0) {
    return 0;
  }

  CVectorPad ropePos = *pos;
  if (CRopes_RegisterRope(gTasks_00486F50 + 100, 1, &ropePos, 0, 1) == 0) {
    return 0;
  }

  CPed* swat = reinterpret_cast<CPed*>(TasksFn_002b2908(6, 3, pos, 0, 1));
  swat->m_nUnk930 = 1;
  swat->m_bFlag9 = 0;
  swat->m_nUnk934 = gTasks_00486F50 + 100;
  if (gAnimManager == 0) {
    CAnimManager_Alloc(0);
  }
  CAnimManager_BlendAnimation(4.0f, gAnimManager,
                              reinterpret_cast<s32>(swat->m_pRwObject), 0, 0xa7);
  gTasks_00486F50 = (gTasks_00486F50 + 1) & 0xff;
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227448);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00227558);
#endif
#ifdef NON_MATCHING
struct CRopeModelIndices {
  u8 m_pad00[0x8C];          // 0x00..0x8B
  u16 m_nRopeModelType3;     // 0x8C
  u16 m_nRopeModelType4;     // 0x8E
  u16 m_nRopeModelType2;     // 0x90
};

// Logic-verified against SLUS_215.90
void CRope_CreateVisualObject(CRope* rope)
{
  if (rope->m_pEntity != 0) {
    return;
  }

  u16 modelIndex;
  switch (rope->m_nType) {
    case 3:
      modelIndex = reinterpret_cast<const CRopeModelIndices*>(gpModelIndices)
                       ->m_nRopeModelType3;
      break;
    case 2:
      modelIndex = reinterpret_cast<const CRopeModelIndices*>(gpModelIndices)
                       ->m_nRopeModelType2;
      break;
    case 4:
      modelIndex = reinterpret_cast<const CRopeModelIndices*>(gpModelIndices)
                       ->m_nRopeModelType4;
      break;
    default:
      return;
  }

  void* memory = reinterpret_cast<void*>(TasksFn_00131380(0x1f0));
  CObject* object = reinterpret_cast<CObject*>(CObject_Construct(memory, modelIndex, 1));
  rope->m_pEntity = reinterpret_cast<u32>(object);
  if (object != NULL) {
    CEntity_RegisterReference(object,
                              reinterpret_cast<CEntity**>(&rope->m_pEntity));
  }
  CPlaceable_SetPosn(rope->m_pos[31].x, rope->m_pos[31].y, rope->m_pos[31].z,
                     reinterpret_cast<u64>(object));
  object->ObjectCreatedBy = 5;
  object->m_bFlag9 = 1;
  object->m_nEntityStatus = STATUS_PHYSICS;
  CWorld_Add(object);
  object->m_bFlag11 = 0;
  CPhysical_AddToMovingList(object);
  rope->m_nUnk42C = 0;
  rope->m_pSecondaryEntity = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227560);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CRope_Init(CRope* rope)
{
  rope->m_speed[0].x = 0.0f;
  rope->m_speed[0].y = 0.0f;
  rope->m_speed[0].z = 0.0f;
  rope->m_speed[0].pad = 0.0f;
  rope->m_fUnk430 = 0.5f;
  rope->m_bWasRegistered = 1;
  rope->m_unk = 0;
  rope->m_pEntity = 0;
  rope->m_pSecondaryEntity = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002276a8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void CRope_Destroy(CRope* rope)
{
  rope->m_nType = 0;
  if (rope->m_pSecondaryEntity != 0) {
    CRope_ReleaseSecondaryEntity(rope);
  }

  CEntity* entity = reinterpret_cast<CEntity*>(rope->m_pEntity);
  if (entity != NULL) {
    CWorld_Remove(entity, 1);
    entity = reinterpret_cast<CEntity*>(rope->m_pEntity);
    if (entity != NULL) {
      entity->DestroyEntity(3);
    }
  }
  rope->m_pEntity = 0;
  rope->m_bActive = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227700);
#endif
#ifdef NON_MATCHING
void CRope_ReleaseSecondaryEntity(CRope* rope)
{
  CPhysical* entity = reinterpret_cast<CPhysical*>(rope->m_pSecondaryEntity);
  if (entity != NULL) {
    entity->m_nPhysicalFlags &= ~0x2000000000000000ULL;
    rope->m_pSecondaryEntity = 0;
  }
  entity = reinterpret_cast<CPhysical*>(rope->m_pEntity);
  entity->m_bFlag9 = 1;
  rope->m_nUnk42C = 0x3c;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227770);
#endif
#ifdef NON_MATCHING
f32 GetEntityModelBoundMaxZ(CEntity* entity)
{
  CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex];
  return modelInfo->GetColModel()->m_boundBox.m_vecMax.z;
}
#else
f32 TasksFn_002277d8(s32 param_1)
{
  return *(f32 *)
          (*(s32 *)(*(s32 *)(*(s16 *)(param_1 + 0x56) * 4 + ms_modelInfoPtrs) + 0x14) + 0x28);
}
#endif
#ifdef NON_MATCHING
f32 GetEntityModelBoundMinZ(CEntity* entity)
{
  CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex];
  return modelInfo->GetColModel()->m_boundBox.m_vecMin.z;
}
#else
f32 TasksFn_00227800(s32 param_1)
{
  return *(f32 *)
          (*(s32 *)(*(s32 *)(*(s16 *)(param_1 + 0x56) * 4 + ms_modelInfoPtrs) + 0x14) + 0x18);
}
#endif
#ifdef NON_MATCHING
u32 CRope_ConstrainToTarget(CRope* rope, const CVectorPad* target, CVectorPad* outPos)
{
  f32 spacing = GetRopeNodeSpacing(rope->m_nType) * 0.03125f;
  f32 dx = target->x - rope->m_pos[0].x;
  f32 dy = target->y - rope->m_pos[0].y;
  f32 dz = target->z - rope->m_pos[0].z;

  rope->m_pos[31].x = target->x;
  rope->m_pos[31].y = target->y;
  rope->m_pos[31].z = target->z;
  rope->m_pos[31].pad = target->pad;

  f32 targetDist = sqrtf(dx * dx + dy * dy + dz * dz);
  if (targetDist < spacing * 31.0f) {
    for (s32 pass = 1; pass <= 6; pass++) {
      for (s32 i = 30; i >= 1; i--) {
        CVectorPad& node = rope->m_pos[i];
        CVectorPad& next = rope->m_pos[i + 1];
        f32 sx = next.x - node.x;
        f32 sy = next.y - node.y;
        f32 sz = next.z - node.z;
        f32 dist = sqrtf(sx * sx + sy * sy + sz * sz);
        if (!(spacing < dist)) {
          break;
        }

        f32 t = spacing / dist;
        f32 oldX = node.x;
        f32 oldY = node.y;
        f32 oldZ = node.z;
        f32 newX = next.x + t * (oldX - next.x);
        f32 newY = next.y + t * (oldY - next.y);
        f32 newZ = next.z + t * (oldZ - next.z);
        node.x = newX;
        node.y = newY;
        node.z = newZ;

        f32 invTimeStep = 1.0f / ms_fTimeStep;
        CVectorPad& speed = rope->m_speed[i];
        speed.x = invTimeStep * (newX - oldX);
        speed.y = invTimeStep * (newY - oldY);
        speed.z = invTimeStep * (newZ - oldZ);
      }

      for (s32 i = 1; i <= 30; i++) {
        CVectorPad& node = rope->m_pos[i];
        CVectorPad& prev = rope->m_pos[i - 1];
        f32 sx = node.x - prev.x;
        f32 sy = node.y - prev.y;
        f32 sz = node.z - prev.z;
        f32 dist = sqrtf(sx * sx + sy * sy + sz * sz);
        if (spacing < dist) {
          f32 t = spacing / dist;
          node.x = prev.x + t * sx;
          node.y = prev.y + t * sy;
          node.z = prev.z + t * sz;
        }
      }
    }

    for (s32 i = 30; i >= 1; i--) {
      CVectorPad& node = rope->m_pos[i];
      CVectorPad& next = rope->m_pos[i + 1];
      f32 sx = next.x - node.x;
      f32 sy = next.y - node.y;
      f32 sz = next.z - node.z;
      f32 dist = sqrtf(sx * sx + sy * sy + sz * sz);
      if (dist <= spacing) {
        break;
      }
      f32 t = spacing / dist;
      node.x = next.x + t * (node.x - next.x);
      node.y = next.y + t * (node.y - next.y);
      node.z = next.z + t * (node.z - next.z);
    }
    return 0;
  }

  f32 scale = (spacing * 31.0f) / targetDist;
  outPos->x = rope->m_pos[0].x + scale * dx;
  outPos->y = rope->m_pos[0].y + scale * dy;
  outPos->z = rope->m_pos[0].z + scale * dz;

  f32 stepX = dx;
  f32 stepY = dy;
  f32 stepZ = dz;
  for (s32 i = 1; i < 32; i++) {
    f32 lenSq = stepX * stepX + stepY * stepY + stepZ * stepZ;
    if (lenSq <= 0.0f) {
      stepX = 1.0f;
    } else {
      f32 invLen = 1.0f / sqrtf(lenSq);
      stepX *= invLen;
      stepY *= invLen;
      stepZ *= invLen;
    }
    f32 index = (f32)i;
    stepX *= spacing;
    stepY *= spacing;
    stepZ *= spacing;
    rope->m_pos[i].x = rope->m_pos[0].x + index * stepX;
    rope->m_pos[i].y = rope->m_pos[0].y + index * stepY;
    rope->m_pos[i].z = rope->m_pos[0].z + index * stepZ;
  }
  return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227828);
#endif
#ifdef NON_MATCHING
void CRope_AttachNearbyObject(CRope* rope)
{
  if (rope->m_pSecondaryEntity != 0) {
    return;
  }

  CPhysical* primary = reinterpret_cast<CPhysical*>(rope->m_pEntity);
  CPool* objectPool = CPools::GetObjectPool();
  for (s32 i = objectPool->m_nSize - 1; i >= 0; i--) {
    CObject* candidate = static_cast<CObject*>(objectPool->GetSlotRaw(i, 0x220));
    if (candidate == NULL || !candidate->m_bFlag53 || candidate == primary) {
      continue;
    }

    f32 candidateMaxZ = GetEntityModelBoundMaxZ(candidate);
    f32 candidateX = candidate->m_matrix.at.x * candidateMaxZ + candidate->m_matrix.pos.x;
    f32 candidateY = candidate->m_matrix.at.y * candidateMaxZ + candidate->m_matrix.pos.y;
    f32 candidateZ = candidate->m_matrix.at.z * candidateMaxZ + candidate->m_matrix.pos.z;

    f32 primaryMinZ = GetEntityModelBoundMinZ(primary);
    f32 baseX = rope->m_pos[31].x + primary->m_matrix.at.x * primaryMinZ;
    f32 baseY = rope->m_pos[31].y + primary->m_matrix.at.y * primaryMinZ;
    f32 baseZ = rope->m_pos[31].z + primary->m_matrix.at.z * primaryMinZ;

    f32 diffX = candidateX - baseX;
    f32 diffY = candidateY - baseY;
    f32 diffZ = candidateZ - baseZ;
    if (sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) >= 1.5f) {
      continue;
    }

    rope->m_pSecondaryEntity = reinterpret_cast<u32>(candidate);
    CEntity_RegisterReference(candidate,
                              reinterpret_cast<CEntity**>(&rope->m_pSecondaryEntity));
    candidate->m_nPhysicalFlags |= 0x2000000000000000ULL;

    CObject* secondary = reinterpret_cast<CObject*>(rope->m_pSecondaryEntity);
    f32 height = GetEntityModelBoundMaxZ(candidate) - GetEntityModelBoundMinZ(primary);
    CPlaceable_SetPosn(secondary->m_matrix.at.x * height + secondary->m_matrix.pos.x,
                       secondary->m_matrix.at.y * height + secondary->m_matrix.pos.y,
                       secondary->m_matrix.at.z * height + secondary->m_matrix.pos.z,
                       rope->m_pEntity);
    primary->m_bFlag9 = 0;

    if ((secondary->m_nFlags & 0x80000000800ULL) != 0) {
      secondary->m_bFlag11 = 0;
      CPhysical_AddToMovingList(secondary);
    }
    secondary->m_nEntityStatus = STATUS_PHYSICS;
    secondary->m_bFlag9 = 1;
    candidate->DetachFromEntity();

    f32 zDelta = baseZ - candidateZ;
    if (0.0f < zDelta) {
      f32 spacing = GetRopeNodeSpacing(rope->m_nType);
      f32 spacing2 = GetRopeNodeSpacing(rope->m_nType);
      f32 value = rope->m_fUnk430 - zDelta / spacing
                  - (spacing2 * 0.03125f) / spacing;
      rope->m_fUnk430 = (value < 0.01f) ? 0.01f : value;
    }
    return;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227e80);
#endif
#ifdef NON_MATCHING
void CRopes_ClearAllEntityRefs(s64 enabled, s64 eventId)
{
  if (eventId == 0xffff && enabled != 0) {
    for (s32 i = 7; i >= 0; i--) {
      CRope_ClearEntityRefs(&CRopes_aRopes[i]);
    }
  }
}
#else
void CRopes_ClearAllEntityRefs(s64 param_1, s64 param_2)
{
  u32 *puVar1;
  s32 iVar2;
  
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    iVar2 = 7;
    puVar1 = gTasks_00505C00;
    do {
      iVar2 = iVar2 + -1;
      CRope_ClearEntityRefs(reinterpret_cast<CRope*>(puVar1));
      puVar1 = puVar1 + 0x110;
    } while (iVar2 != -1);
  }
  return;
}
#endif
void TasksFn_00228388(u64 _a0, u64 _a1)
{
  CRopes_ClearAllEntityRefs(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
ScriptEffectList* ScriptEffectList_Init(ScriptEffectList* list)
{
    list->m_nNextId = 0;
    list->m_pBegin = NULL;
    list->m_pEnd = NULL;
    list->m_pCapacity = NULL;
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002283a8);
#endif
#ifdef NON_MATCHING
u16 ScriptEffectList_Add(ScriptEffectList* list, const CVectorPad* pos,
                         const CVectorPad* target, u32 color, f32 size)
{
    u16 id = list->m_nNextId;
    list->m_nNextId = (u16)((id + 1) & 0x7fff);

    ScriptEffectEntry* entry = reinterpret_cast<ScriptEffectEntry*>(AllocMemory(sizeof(ScriptEffectEntry)));
    ScriptEffectEntry_Init(entry, id, pos, target, size, color);

    if (list->m_pEnd != list->m_pCapacity) {
        if (list->m_pEnd != NULL) {
            *list->m_pEnd = entry;
        }
        list->m_pEnd++;
        return id;
    }

    s32 oldCount = (s32)(list->m_pEnd - list->m_pBegin);
    s32 newCount = oldCount + (oldCount != 0 ? oldCount : 1);
    u32 newBytes;
    ScriptEffectEntry** newBegin;
    if (newCount == 0) {
        newBegin = NULL;
        newBytes = 0;
    } else {
        newBytes = (u32)newCount * sizeof(ScriptEffectEntry*);
        if (newBytes < 0x101) {
            newBegin = reinterpret_cast<ScriptEffectEntry**>(StlPoolAlloc(newBytes));
        } else {
            newBegin = reinterpret_cast<ScriptEffectEntry**>(AllocMemory(newBytes));
        }
    }

    ScriptEffectEntry** newEnd;
    if (list->m_pEnd == list->m_pBegin) {
        newEnd = newBegin;
    } else {
        u32 oldBytes = (u32)((u8*)list->m_pEnd - (u8*)list->m_pBegin);
        u8* moved = reinterpret_cast<u8*>(MemMoveBytes(newBegin, list->m_pBegin, oldBytes));
        newEnd = reinterpret_cast<ScriptEffectEntry**>(moved + oldBytes);
    }
    *newEnd = entry;
    newEnd++;

    if (list->m_pBegin != NULL) {
        u32 oldCapacityBytes = (u32)((u8*)list->m_pCapacity - (u8*)list->m_pBegin);
        if (oldCapacityBytes < 0x101) {
            StlPoolFree(list->m_pBegin, oldCapacityBytes);
        } else {
            FreeMemory(list->m_pBegin);
        }
    }
    list->m_pBegin = newBegin;
    list->m_pCapacity = reinterpret_cast<ScriptEffectEntry**>((u8*)newBegin + newBytes);
    list->m_pEnd = newEnd;
    return id;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002283c8);
#endif
#ifdef NON_MATCHING
void ScriptEffectList_Remove(ScriptEffectList* list, u16 id)
{
    ScriptEffectEntry** it = list->m_pBegin;
    while (it != list->m_pEnd) {
        ScriptEffectEntry* entry = *it;
        if (entry->m_nId == id) {
            FreeMemory(entry);
            ScriptEffectEntry** next = it + 1;
            if (next != list->m_pEnd) {
                u32 bytes = (u32)((u8*)list->m_pEnd - (u8*)next);
                MemMoveBytes(it, next, bytes);
            }
            list->m_pEnd--;
            return;
        }
        it++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002285a8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00228640);
#endif
#ifdef NON_MATCHING
ScriptEffectEntry* ScriptEffectEntry_Init(ScriptEffectEntry* entry, u16 id,
                                          const CVectorPad* pos, const CVectorPad* target,
                                          f32 size, u32 color)
{
    entry->m_nId = id;
    entry->m_vecPos.x = pos->x;
    entry->m_vecPos.y = pos->y;
    entry->m_vecPos.z = pos->z;
    entry->m_vecPos.pad = pos->pad;
    entry->m_vecTarget.x = target->x;
    entry->m_vecTarget.y = target->y;
    entry->m_vecTarget.z = target->z;
    entry->m_vecTarget.pad = target->pad;
    entry->m_fSize = size;
    entry->m_nRed = (u8)(color >> 16);
    entry->m_nGreen = (u8)(color >> 8);
    entry->m_nBlue = (u8)color;
    if (entry->m_vecPos.z <= -100.0f) {
        entry->m_vecPos.z = CWorld_FindGroundZForCoord(entry->m_vecPos.x, entry->m_vecPos.y);
    }
    return entry;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00228648);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002286F8);
#endif
