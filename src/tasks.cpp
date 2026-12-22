#include "common.h"
#include "lua_core.h"
#include <math.h>
#include "CRGBA.h"
#include "CRect.h"
#include "CCamera.h"
#include "CAutomobile.h"
#include "FrontendMenu.h"
#include "CPed.h"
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

extern "C" {
    extern s32 D_00481960;
    extern s32 D_00481CD4;
    extern s32 D_004864C8;
    extern s32 ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 D_00486520;
    extern s32 D_00486DDC;
    extern s32 D_00486DE0;
    extern s32 D_00486DE4;
    extern s32 D_00486DF0;
    extern s32 D_00486DF8;
    extern f32 D_00486E04;
    extern s32 D_00486E08;
    extern s32 D_00486E14;
    extern s32 D_00486E18;
    extern s32 D_00486E1C;
    extern s32 D_00486E20;
    extern f32 D_00486E24;
    extern s32 D_00486E28;
    extern f32 D_00486E2C;
    extern s32 D_00486E30;
    extern s32 D_00486E34;
    extern f32 D_00486E38;
    extern u8 D_00486E40[];
    extern s32 D_00486E4C;
    extern const char* D_00486E54;
    extern s32 D_00486E64;
    extern s32 D_00486E80;
    extern u16* D_00486E84;
    extern s32 D_00486E88;
    extern s32 D_00486E8C;
    extern s32 D_00486E90;
    extern s32 D_00486E94;
    extern s32 D_00486E98;
    extern s32 D_00486EA0;
    extern char D_004ACEF8[];
    extern const char D_004ACF00[];
    extern const char D_004ACF08[];
    extern const char D_004ACF10[];
    extern const char D_004ACF18[];
    extern const char D_004ACF28[];
    extern const char D_004ACF70[];
    extern f32 D_00486EC8;
    extern f32 D_00486ECC;
    extern s32 D_00486F50;
    extern f32 CDraw_ms_fFOV __asm__("D_00487484");
    extern s32 CDraw_ms_fAspectRatio __asm__("D_00487488");
    extern s32 D_0048748C;
    extern s32 D_0048748D;
    extern s32 D_0048748E;
    extern s32 D_0048748F;
    extern s32 gThePaths __asm__("D_00487490");
    extern s32 D_004874C8;
    extern s32 D_00487A48;
    extern s32* ms_pPedPool __asm__("D_00487A94");
    extern s32* ms_pVehiclePool __asm__("D_00487A98");
    extern s32* ms_pObjectPool __asm__("D_00487AA4");
    extern s32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
    extern s32 D_00488370;
    extern s32 D_0048916C;
    extern s32 gpShadowExplosionTex __asm__("D_0048917C");
    extern s32 D_004891A4;
    extern CPool* CTxdStore_ms_pTxdPool __asm__("D_00489ECC");
    extern s32 D_00489F24;
    extern s32 CGame_nastyGame __asm__("D_00489F80");
    extern s32 D_00489F84;
    extern s32 D_00489F88;
    extern s32 D_0048A040;
    extern s32 gTextObject __asm__("D_0048A2A0");
    extern s32 D_0048A62C;
    extern s32 D_0048A638;
    extern s32 D_0048A650;
    extern s32 D_0048A654;
    extern s32 D_0048A668;
    extern s32 D_0048A66C;
    extern s32 D_0048A670;
    extern s32 D_0048A9C0;
    extern s32 gAnimManager __asm__("D_0048F048");
    extern s32 gpEmpireHudList __asm__("D_0048F370");
    extern s32 TheHud __asm__("D_0048F374");
    extern s32 gpMenuPrefs __asm__("D_0048F3D0");
    extern s32 pWorldLevel __asm__("D_0048F4F8");
    extern s32 D_0048F4FC;
    extern s32 gGameState __asm__("D_0048F820");
    extern LuaErrorState* D_0048FB70;
    extern s32 D_0048FCB0;
    extern s32 D_00490158;
    extern s32 D_00490160;
    extern s32 D_00490180;
    extern u64 D_004ABFD0[];
    extern char D_004AC130[];
    extern char D_004AC148[];
    extern char D_004AC150[];
    extern const char D_004AC638[];
    extern const char D_004AC640[];
    extern const char D_004ACFE0[];
    extern const char D_004ACFE8[];
    extern const char D_004ACFF0[];
    extern const char D_004AD008[];
    extern const char D_004AC648[];
    extern const char D_004AC660[];
    extern const char D_004AC668[];
    extern const char D_004AC680[];
    extern const char D_004AC690[];
    extern const char D_004AC698[];
    extern const char D_004AC6A0[];
    extern const char D_004AC6A8[];
    extern const char D_004AC788[];
    extern char D_004AC770[];
    extern u8 D_004AC7F8[];
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 MusicManager[] __asm__("D_004E41E0");
    extern u8 D_00520F90[];
    extern u8 D_0050AA18[];
    extern const char D_004AD090[];
    extern const char D_004AD0A0[];
    extern const char D_004AD0D0[];
    extern u32 D_004AD0E0[];
    extern u32 D_004AD0E8[];
    extern u32 D_004AD0F8[];
    extern u32 D_004AD108[];
    extern const char D_004AD118[];
    extern u32 D_004AD120[];
    extern u32 D_004AD138[];
    extern u32 D_004AD148[];
    extern u32 D_004AD160[];
    extern u32 D_004AD180[];
    extern u32 D_004AD188[];
    extern u32 D_004AD1C0[];
    extern u32 D_004AD1E0[];
    extern u32 D_004AD220[];
    extern u32 D_004AD1F8[];
    extern u32 D_004AD210[];
    extern u32 D_004AD240[];
    extern u32 D_004AD250[];
    extern u32 D_004AD260[];
    extern u32 D_004AD270[];
    extern u32 D_004AD280[];
    extern u32 D_004AD298[];
    extern u32 D_004AD300[];
    extern char D_004CD030[];
    extern s32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 CGame_currLevel __asm__("D_004CD118");
    extern s32 m_CodePause __asm__("D_004CD11C");
    extern s32 D_004CD2DC;
    extern s32 D_004CD2E0;
    extern s32 D_004CD328;
    extern s16 D_004CD32C;
    extern s32 D_004CD330;
    extern s32 D_004CD338;
    extern s32 D_004CD33C;
    extern s32 D_004CD340;
    extern s32 D_004FE9A0;
    extern s32 D_004FF1B0;
    extern s32 D_004FF7D0;
    extern char D_004FF7D8[];
    extern s32 D_004FF858;
    extern CSprite2d D_004FF868;
    extern s32 D_004FF880;
    extern u8 D_004FF890[];
    extern s32 D_004FF8A0;
    extern char D_004FF8A8[];
    extern u32 D_005038A8[];
    extern u32 D_005038B4[];
    extern u8 gStreamingHeap[] __asm__("D_0051F420");
    extern u32 D_005058A8[];
    extern SifRpcClientData gCdStreamRpcClient __asm__("D_00505B48");
    extern SifRpcStreamRequest gCdStreamRequest __asm__("D_00505B80");
    extern SifRpcStreamReply gCdStreamReply __asm__("D_00505BC0");
    extern s32 D_00505BC4;
    extern u32 D_00505C00[];
    extern s32 ScriptParams __asm__("D_0050DEF8");
    extern s32 D_0050DEFC;
    extern s32 D_0050DF00;
    extern s32 D_0050DF04;
    extern s32 D_0050DF08;
    extern s32 D_0050DF10;
    extern s32 D_0050DF14;
    extern s32 D_0050DF1C;
    extern s32 D_0051C790;
    extern s32 D_0051E490;
    extern s32 D_0051E4B0;
    extern s32 D_006EDF34;
    extern u64* D_006EDFF4;
    extern s32 D_006EE230;
    extern s32 TheCamera_Cams __asm__("D_006F4540");
    extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
    extern u32 TempBufferRenderVertices[] __asm__("D_00709650");

#define D_00486EA4 (*(u32*)((u8*)&D_00486E98 + 0xc))
#define D_004AC010 ((u32*)((u8*)D_004ABFD0 + 0x40))
#define D_004CD334 (*(u32*)((u8*)&D_004CD330 + 0x4))
#define D_004FE9A4 (*(u32*)((u8*)&D_004FE9A0 + 0x4))
#define D_004FE9A8 (*(u32*)((u8*)&D_004FE9A0 + 0x8))
#define D_004FF1B4 (*(u32*)((u8*)&D_004FF1B0 + 0x4))
#define D_004FF1B8 (*(u32*)((u8*)&D_004FF1B0 + 0x8))
#define D_004FF884 (*(u32*)((u8*)&D_004FF880 + 0x4))
#define D_004FF88C (*(u32*)((u8*)&D_004FF880 + 0xc))
#define D_005038B0 (*(u32*)((u8*)&D_005038A8 + 0x8))
#define D_005058AC (*(u32*)((u8*)&D_005058A8 + 0x4))
#define D_005058B0 (*(u32*)((u8*)&D_005058A8 + 0x8))
#define D_005058B4 (*(u32*)((u8*)&D_005058A8 + 0xc))
#define D_005058BC (*(u32*)((u8*)&D_005058A8 + 0x14))
#define D_00505B6C (*(u32*)((u8*)&D_005058A8 + 0x2c4))
#define D_00505B84 (*(u32*)((u8*)&D_00505B80 + 0x4))
#define D_00505B88 (*(u32*)((u8*)&D_00505B80 + 0x8))
#define D_00505B8C (*(u32*)((u8*)&D_00505B80 + 0xc))
#define D_00505B90 (*(u32*)((u8*)&D_00505B80 + 0x10))
#define D_00505C04 (*(u32*)((u8*)&D_00505C00 + 0x4))
#define D_00505C10 (*(u32*)((u8*)&D_00505C00 + 0x10))
#define D_00505C20 (*(u32*)((u8*)&D_00505C00 + 0x20))
#define D_00505C24 (*(u32*)((u8*)&D_00505C00 + 0x24))
#define D_00505C28 (*(u32*)((u8*)&D_00505C00 + 0x28))
#define D_00505C30 (*(u32*)((u8*)&D_00505C00 + 0x30))
#define D_005079C4 (*(u32*)((u8*)&D_00505C00 + 0x1dc4))
#define D_0050DF0C (*(u32*)((u8*)&D_0050DF08 + 0x4))
#define D_0050DF18 (*(u32*)((u8*)&D_0050DF14 + 0x4))
#define D_0050DF20 (*(u32*)((u8*)&D_0050DF1C + 0x4))
#define D_0050DF24 (*(u32*)((u8*)&D_0050DF1C + 0x8))
#define D_0050DF28 (*(u32*)((u8*)&D_0050DF1C + 0xc))
#define D_006EDFEC (*(u32*)((u8*)&D_006EDF34 + 0xb8))
#define D_006EDFF8 (*(u32*)((u8*)&D_006EDFF4 + 0x4))
#define D_006EE000 (*(u32*)((u8*)&D_006EDFF4 + 0xc))
#define TheCamera_ActiveCam (*(u32*)((u8*)&D_006EE230 + 0x62f0))
#define D_006F4C9C (*(u32*)((u8*)&TheCamera_Cams + 0x75c))
#define D_006F4FC4 (*(f32*)((u8*)&TheCamera_m_WideScreenOn + 0x2b0))

    void FUN_00104af8(...);
    u64 FUN_00108640(...);
    void FUN_00108dc8(...);
    void FUN_00108f30(...);
    void FUN_001091d0(...);
    u64 FUN_00109770(...);
    void FUN_00109788(...);
    void FUN_00109928(...);
    u64 FUN_00109970(...);
    u64 FUN_00109a20(...);
    f32 FUN_00109b90(...);
    u64 FUN_00109be8(...);
    const char* FUN_00109c38(...);
    void FUN_00109e68(...);
    void FUN_00109e80(f32 a, ...);
    void FUN_00109f28(...);
    void FUN_0010a148(...);
    void FUN_0010a190(...);
    void FUN_0010a1e0(...);
    void FUN_0010a228(...);
    void FUN_0010a288(...);
    void FUN_0010a4b0(...);
    u64 FUN_00128780(...);
    void FUN_0012c898(...);
    u64 FUN_00130f40(...);
    u64 FUN_00131380(...);
    void FUN_00132318(...);
    u64 FUN_001566e0(...);
    void FUN_00167650(...);
    u64 FUN_001676c8(...);
    void CPed_Say(...) __asm__("FUN_00174a90");
    u64 RwRenderStateSet(...) __asm__("FUN_00175198");
    void FUN_00175338(...);
    void FUN_00178648(...);
    void FUN_00178750(...);
    void FUN_00178770(...);
    void FUN_00179230(...);
    void FUN_00179268(...);
    void Rect_Set(f32 a, f32 b, f32 c, f32 d, void* e) __asm__("FUN_0017a818");
    void FUN_0017aca8(...);
    u64 FUN_0017b900(...);
    u64 FUN_0017c1a0(...);
    u64 FUN_0017c1d0(...);
    u64 FUN_0017c200(...);
    u64 FUN_0017c258(...);
    void FUN_00181ed8(...);
    void FUN_00187960(...);
    u64 FUN_0018bbe0(...);
    u64 FUN_0018ce80(...);
    u64 FUN_0018ddc0(...);
    void FUN_0018e380(...);
    void CAnimBlendAssociation_SetCurrentTime(f32 a, u64 b = 0) __asm__("FUN_0018eb70");
    void FUN_0018ec48(...);
    void FUN_0018ec98(...);
    void CAnimBlendAssociation_SetFinishCallback(...) __asm__("FUN_0018ece8");
    void FUN_0018ed00(...);
    u64 FUN_0018ee48(...);
    u64 FUN_0018f1c8(...);
    void FUN_0018f400(u64 self, f32 value);
    u64 FUN_0018f4a0(...);
    void FUN_0018f4a8(u64 self, f32 value);
    void CWorld_Add(...) __asm__("FUN_0018f8f8");
    void CWorld_Remove(...) __asm__("FUN_0018fa50");
    u64 CWorld_ProcessLineOfSight(...) __asm__("FUN_001908c0");
    u64 CWorld_FindGroundZForCoord(...) __asm__("FUN_00196778");
    f32 CWorld_FindGroundZFor3DCoord(f32 a, f32 b, f32 c, void* d) __asm__("FUN_001967f8");
    void FUN_00199d68(...);
    f32 FUN_0019a318(u64 a, u64 b);
    s64 FUN_0019b0a0(...);
    void FUN_0019b118(...);
    u64 FUN_0019b320(...);
    u64 GetAnimHierarchyFromSkinClump(...) __asm__("FUN_0019b478");
    void FUN_001a6310(...);
    void FUN_001a7d60(...);
    u64 FUN_001a9a20(...);
    u64 FUN_001a9a58(...);
    u64 FUN_001a9ef0(...);
    void FUN_001ab9e0(f32 a, f32 b, u64 c, u64 d = 0);
    void FUN_001cf610(...);
    void FUN_001cf848(...);
    u64 FUN_001cf9d0(...);
    u64 FUN_001cfa90(...);
    void FUN_001d0198(...);
    u64 FUN_001d8e20(...);
    u64 FUN_001ddb38(...);
    void FUN_001e10e8(...);
    void FUN_001ead88(...);
    void SetMoveState(...) __asm__("FUN_001ef918");
    u64 FUN_001effb0(...);
    void CPed_SetLookFlag(...) __asm__("FUN_001f0d68");
    void CPed_ClearLookFlag(...) __asm__("FUN_001f0e48");
    void FUN_001f13d0(...);
    u64 IsPedInControl(...) __asm__("FUN_001fd9e0");
    u64 FUN_001ffa80(...);
    void CPed_ResetPedState(...) __asm__("FUN_00201ef0");
    void FUN_00203a70(...);
    void FUN_00203a98(...);
    void FUN_00203ba0(...);
    void FUN_002047d0(...);
    void FUN_002097b8(...);
    u64 IsPedPlayer(...) __asm__("FUN_0020c310");
    u64 FUN_0020c320(...);
    void FUN_0020eb78(...);
    void CPed_SetWaitState(...) __asm__("FUN_0020ed50");
    void FUN_00211f70(...);
    void FUN_00214a90(...);
    u64 CPed_BlendAnimation(f32 a, ...) __asm__("FUN_00215868");
    u64 CPed_AddAnimation(...) __asm__("FUN_00215928");
    u64 CPed_GetAnimAssociation(...) __asm__("FUN_002159a8");
    u64 FUN_0023ac08(...);
    void FUN_0023ba70(...);
    void FUN_0023ce30(...);
    u64 FUN_0023d050(...);
    u64 FUN_0023d158(...);
    void FUN_0023d1f0(...);
    void FUN_0023d3a0(...);
    u64 FUN_0023d570(...);
    void FUN_0023e3c0(...);
    u64 FUN_0023e748(...);
    void FUN_002411d0(...);
    u64 FUN_002419f8(...);
    u64 FUN_00242da8(...);
    void FUN_002438a0(...);
    u64 FindPlayerVehicle(...) __asm__("FUN_0024a2d0");
    u64 FindPlayerPed(...) __asm__("FUN_0024a430");
    u64 RpHAnimHierarchyGetMatrixArray(...) __asm__("FUN_0024e878");
    u64 RpHAnimIDGetIndex(...) __asm__("FUN_0024e880");
    u64 CRunningScript_CollectParameters(...) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(...) __asm__("FUN_00254f70");
    void FUN_00256588(f32 a, f32 b, f32 c, f32 d, s32 e, s32 f, u64 g);
    void FUN_0025cd98(...);
    void FUN_00263798(...);
    u64 FUN_00263948(...);
    u64 FUN_00265208(...);
    u64 FUN_002653f0(...);
    void FUN_00267308(...);
    u64 FUN_0026af18(...);
    u64 FUN_0026b180(...);
    u64 FUN_0026b428(...);
    void FUN_00272e78(...);
    u64 FUN_00277688(...);
    u64 FUN_00277d00(...);
    void FUN_0027c418(...);
    u64 FUN_0027d488(...);
    void CCoronas_RegisterCorona(f32 a, f32 b, s32 c, f32 d, s32 e, u32 f, u32 g, u32 h, u32 i, void* j, s32 k, s32 l) __asm__("FUN_0027dd10");
    void FUN_002804c8(...);
    void FUN_002836b0(...);
    void FUN_00284390(...);
    void FUN_00285230(...);
    void FUN_00285258(...);
    u64 GetPad(...) __asm__("FUN_002852a8");
    void FUN_00287198(...);
    void FUN_002a9708(...);
    void FUN_002aac20(...);
    void FUN_002aacb8(...);
    void FUN_002af100(...);
    u64 FUN_002af108(...);
    u64 MenuPrefs_GetWidescreen(...) __asm__("FUN_002af658");
    void FUN_002af660(...);
    u64 FUN_002b2908(...);
    void FUN_002bafd0(...);
    u64 GetMainHeap(...) __asm__("FUN_002bb658");
    void FUN_002bbca0(...);
    u64 FUN_002bc1a8(...);
    u64 FUN_002bc1c8(...);
    void FUN_002bc220(...);
    u64 FUN_002bc730(...);
    void HeapFree(...) __asm__("FUN_002bc9f8");
    void FUN_002bcc50(...);
    void FUN_002bcf88(...);
    void FUN_002bcfc0(...);
    void FUN_002bd0c8(...);
    u64 AllocMemory(...) __asm__("FUN_002bd148");
    void FreeMemory(...) __asm__("FUN_002bd1a8");
    void OperatorDeleteArray(...) __asm__("FUN_002bd1d8");
    u64 CRect_Ctor(...) __asm__("FUN_002bf1a8");
    void CRect_Init(f32 a = 0, f32 b = 0, f32 c = 0, f32 d = 0, void* e = 0) __asm__("FUN_002bf1d8");
    u64 FUN_002bf408(...);
    u64 FUN_002c0178(...);
    u64 RpClumpForAllAtomics(...) __asm__("FUN_002c01f8");
    u64 DestroyRwMatrix(...) __asm__("FUN_002c04c8");
    u64 FUN_002c0f98(...);
    u64 CWeapon_IsTypeMelee(...) __asm__("FUN_002cea70");
    u64 FUN_002cea98(...);
    u64 FUN_002ceb08(...);
    void FUN_002d7850(...);
    u64 FUN_002d7870(...);
    u64 FUN_002d78e0(...);
    u64 FUN_002d79f0(...);
    u64 FUN_002d7aa0(...);
    void FUN_002e5688(...);
    void FUN_002e5900(...);
    void FUN_002e5e88(...);
    void FUN_002e5f50(...);
    void FUN_002f1e98(...);
    void FUN_002f1f90(...);
    u64 FUN_002f2020(...);
    void FUN_002f2160(...);
#ifdef NON_MATCHING
    s32 FUN_002f3058(LexState* state, SemInfo* seminfo);
#else
    u32 FUN_002f3058(...);
#endif
    void FUN_002f4858(...);
    u64 CTimer_Update(...) __asm__("FUN_002f4960");
    void CTimer_Stop(...) __asm__("FUN_002f4d30");
    f32 FUN_002f4de8(void);
    void FUN_002f9ce8(...);
    void FUN_002fa118(...);
    u64 FUN_002fa128(...);
    void FUN_002fa3b0(...);
    void FUN_002fa3d0(...);
    void cDMAudio_ChangeMusicMode(...) __asm__("FUN_002fa908");
    u64 RwIm3DTransform(...) __asm__("FUN_002fbfa8");
    u64 RwIm3DEnd(...) __asm__("FUN_002fc1f0");
    u64 RwIm3DRenderIndexedPrimitive(...) __asm__("FUN_002fc2e8");
    u64 FUN_002fcc80(...);
    void FUN_00307550(...);
    void FUN_0030a150(...);
    void FUN_0030a520(...);
    s32 FloatToInt(f32 a) __asm__("FUN_0030c984");
    void FUN_00317930(...);
    void FUN_00318f38(...);
    void FUN_0031c628(...);
    void FUN_0031ca80(...);
    u64 SetRGBA(...) __asm__("FUN_003287d8");
    void FUN_00328978(...);
    void FUN_0032cd20(...);
    u64 FUN_003321f0(...);
    u64 FUN_003325f0(...);
    void FUN_00346a00(...);
    u64 FUN_00346a80(...);
    u64 FUN_00346b80(...);
    void CPhysical_AddToMovingList(...) __asm__("FUN_00347c28");
    void SetFrictionMoveSpeed(...) __asm__("FUN_003562c0");
    u64 FUN_003563d0(...);
    void FUN_0035cd78(...);
    void FUN_0035cd98(...);
    void FUN_0035d0d0(...);
    void FUN_0035d308(...);
    void FUN_0035d560(...);
    void FUN_0036b7e0(...);
    void CEntity_RegisterReference(...) __asm__("FUN_0036d480");
    void CleanUpOldReference(...) __asm__("FUN_0036d4f8");
    void FUN_0036ebf8(...);
    void FUN_0036ef38(...);
    u64 FUN_003703a8(...);
    void FUN_00370480(...);
    u64 FUN_00370668(...);
    u64 FUN_00370b60(...);
    void FUN_00376ca0(...);
    void FUN_00376d90(...);
    u64 FUN_00377418(...);
    void FUN_0037b620(...);
    void FUN_0037bf10(...);
    void FUN_003814a0(...);
    u32 CCamera_IsSphereVisible(f32 a, ...) __asm__("FUN_003816f8");
    u32 FUN_003899b0(f32 a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g, f32 h, s32 i, u8 j, u32 k, void* l, s16 m, u8 n, u8 o, u8 p);
    void FUN_0038b248(...);
    void FUN_0038b850(...);
    u64 FUN_0038e9f8(...);
    u64 FUN_003905f0(...);
    u64 FUN_003906e0(...);
    void FUN_00396670(...);
    u64 FUN_003a57c8(...);
    u64 CTxdStore_FindTxdSlot(...) __asm__("FUN_003a5830");
    void FUN_003a5a30(...);
    void FUN_003a5fd8(...);
    u64 FUN_003a6a80(...);
    u64 FUN_003aa3d8(...);
    void FUN_003aac80(...);
    u64 FUN_003ae820(...);
    void FUN_003aee80(...);
    u64 FUN_003b10c8(...);
    void FUN_003b2938(...);
    u64 FUN_003b2a20(...);
    u64 FUN_003b2b50(...);
    void FUN_003b2e90(...);
    void FUN_003b2ed0(...);
    void FUN_003b2f10(...);
    void FUN_003b2fa0(...);
    void FUN_003b3008(...);
    u32 FUN_003b31b0(...);
    u64 FUN_003b31e0(f32 a, u64 b);
    void FUN_003b3248(...);
    void FUN_003b32d0(...);
    void FUN_003b3728(...);
    u64 FUN_003b3788(...);
    void FUN_003b3808(...);
    u64 FUN_003b3848(...);
    void FUN_003b38f0(...);
    void FUN_003b3a10(...);
    void FUN_003b3bc8(...);
    void FUN_003b3c80(...);
    void FUN_003b3e08(...);
    void FUN_003b3e40(...);
    void FUN_003b3f08(...);
    void FUN_003b4058(...);
    void FUN_003b4298(...);
    u64 FUN_003b42b8(...);
    u64 FUN_003b43b0(...);
    u64 FUN_003b43f0(...);
    void luaK_nil(FuncState* fs, s32 from, s32 n) __asm__("FUN_003b2938");
    void luaK_patchtohere(FuncState* fs, s32 list) __asm__("FUN_003b2ed0");
    void luaK_reserveregs(FuncState* fs, s32 n) __asm__("FUN_003b3008");
    void luaK_setcallreturns(FuncState* fs, expdesc* e, s32 nresults) __asm__("FUN_003b3248");
    void luaK_exp2nextreg(FuncState* fs, expdesc* e) __asm__("FUN_003b3728");
    s32 luaK_codeABC(FuncState* fs, OpCode o, s32 a, s32 b, s32 c) __asm__("FUN_003b43b0");
    s32 luaK_codeABx(FuncState* fs, OpCode o, s32 a, u32 bc) __asm__("FUN_003b43f0");
    void luaX_checklimit(LexState* ls, s32 value, s32 limit, const void* msg) __asm__("FUN_002f1e98");
    u64 CMenuManager_GetIsMenuActive(...) __asm__("FUN_003b5130");
    void FUN_003b53f8(...);
    void FUN_003b6910(...);
    void FUN_003b7860(...);
    u64 FUN_003b7c80(...);
    void FUN_003b8320(...);
    void FUN_003b83d8(...);
    u64 FUN_003b99d0(...);
    u64 FUN_003b99f8(...);
    u64 FUN_003b9ae0(...);
    u64 FUN_003b9b60(...);
    void FUN_003ba350(...);
    void FUN_003ba478(...);
    u64 FUN_003ba8d8(...);
    void FUN_003bb3d8(...);
    void SetPedObjective(...) __asm__("FUN_003bb670");
    u64 FUN_003c6000(...);
    void FUN_003cba28(...);
    void CStreaming_LoadAllRequestedModels(...) __asm__("FUN_003cba50");
    u64 CStreaming_HasModelLoaded(...) __asm__("FUN_003cba78");
    void FUN_003cbc88(...);
    void FUN_003cbe38(...);
    void FUN_003cc030(...);
    void FUN_003cd8a0(...);
    u64 FUN_003cf700(...);
    void FUN_003cf9d8(...);
    f32 FUN_003cfd48(...);
    u64 CSprite2d_ctor(...) __asm__("FUN_003dfb58");
    void FUN_003dfc50(...);
    void CSprite2d_Draw(...) __asm__("FUN_003dff20");
    void FUN_003dffd0(...);
    void CSprite2d_DrawRect(...) __asm__("FUN_003e0b10");
    void FUN_003e0c18(...);
    void FUN_003e52c8(...);
    u64 FUN_003e69f0(...);
    void FUN_003e8ab8(...);
    void FUN_003e8f50(...);
    u64 FUN_003e9418(...);
    u64 FUN_003e9520(...);
    u64 CVehicle_GetPassenger(...) __asm__("FUN_003f3968");
    void FUN_003f3c20(...);
    void Font_Reset(...) __asm__("FUN_003f3c30");
    void Font_PrintString(...) __asm__("FUN_003f3d10");
    void Font_SetStyle(...) __asm__("FUN_003f4000");
    void Font_SetColor(...) __asm__("FUN_003f4020");
    void Font_DrawRect(...) __asm__("FUN_003f4050");
    u64 FUN_003f4110(...);
    void Font_SetJustify(...) __asm__("FUN_003f41e0");
    u64 FUN_003f4308(...);
    void FUN_003fa960(...);
    void FUN_003fb130(...);
    u64 Text_Get(...) __asm__("FUN_003fb1a8");
    u64 CText_Construct(...) __asm__("FUN_003fb340");
    u64 FUN_003fb3d8(...);
    u64 FUN_003fb3e0(...);
    u64 FUN_003fb3e8(...);
    u64 FUN_003fb3f0(...);
    u64 FUN_003fb3f8(...);
    u16* CText_GetCDErrorText(s32 self) __asm__("FUN_003fb3d8");
    u16* CText_GetLoadIn2Text(s32 self) __asm__("FUN_003fb3e0");
    u16* CText_GetWrongCDText(s32 self) __asm__("FUN_003fb3e8");
    u16* CText_GetOpenCDText(s32 self) __asm__("FUN_003fb3f0");
    u16* CText_GetNoCDText(s32 self) __asm__("FUN_003fb3f8");
    u64 FUN_003fb400(...);
    u64 FUN_004019d0(...);
    u64 GetWeaponInfoForType(...) __asm__("FUN_00407120");
    void FUN_004076b0(...);
    void FUN_00408028(...);
    u64 GetRandomNumber(...) __asm__("FUN_00408058");
    u64 CCullZones_CamNoRain(...) __asm__("FUN_0040d478");
    void FUN_0040d7d8(...);
    void FUN_0040d898(...);
    void FUN_0040d8b8(...);
    void CPointLights_AddLight(f32 a, f32 b, f32 c, f32 d, u8 e, void* f, void* g, u8 h, u32 i) __asm__("FUN_0040e1d0");
    u64 FUN_0040e600(...);
    u64 FUN_0042baa8(...);
    void CCarCtrl_SwitchVehicleToRealPhysics(...) __asm__("FUN_0043b558");
    void FUN_004431d8(...);
    u64 FUN_00443bc8(...);
    f32 GameCos(f32 a) __asm__("FUN_0044a0e0");
    f32 GameSin(f32 a) __asm__("FUN_0044a2d0");
    f32 Tan(f32 a) __asm__("FUN_0044a3c0");
    f32 FUN_0044a8e8(f32 a, f32 b);
    f32 PowF(f32 a) __asm__("FUN_0044aa28");
    void FUN_0044e480(...);
    u64 FUN_0044ed60(...);
    u64 MemCpy(...) __asm__("FUN_0045ce10");
    u64 MemMoveBytes(...) __asm__("FUN_0045cebc");
    u64 ZeroMemory(...) __asm__("FUN_0045cfb8");
    u64 FUN_0045d14c(...);
    u64 StrCmp(...) __asm__("FUN_0045d41c");
    void StrCpy(...) __asm__("FUN_0045d568");
    u64 StrLen(...) __asm__("FUN_0045d680");
    void FormatString(...) __asm__("FUN_0045f378");
    u64 StrCaseCmp(...) __asm__("FUN_00461b00");
    u64 FUN_00462178(...);
    void FUN_00467e60(...);
    void FlushCacheRange(u32 start, u32 end) __asm__("FUN_00467e60");
    u64 FUN_00468318(...);
    void FUN_0046a530(...);
    void sceSifInitRpc(s32 mode) __asm__("FUN_0046a530");
    u64 FUN_0046ab78(...);
    s32 sceSifBindRpc(SifRpcClientData* client, u32 rpcId, s32 mode) __asm__("FUN_0046ab78");
    u64 FUN_0046ad58(...);
    s32 sceSifCallRpc(SifRpcClientData* client, u32 rpcNumber, s32 mode,
                      void* sendBuffer, s32 sendSize, void* recvBuffer, s32 recvSize,
                      void* endFunc, void* endParam) __asm__("FUN_0046ad58");
    u64 FUN_0046c7b8(...);
    u64 FUN_0046c880(...);
    u64 FUN_0046c9e8(...);
    u64 FUN_0046e278(...);
    void FUN_0046f8c0(...);
    u64 StlPoolAlloc(...) __asm__("FUN_0046fc98");
    void StlPoolFree(...) __asm__("FUN_0046fcf0");
    void FUN_0046fd28(...);
    void CAnimManager_Alloc(...) __asm__("FUN_0046fe00");
    void FUN_00470cb0(...);
    void CHud_Alloc(...) __asm__("FUN_00470cf8");
    void FUN_00470d40(...);
    void RGBA_Make(...) __asm__("FUN_00470e40");
    void MenuPrefs_Initialise(...) __asm__("FUN_00470fa8");
    u64 CMenuManager_GetInstance(...) __asm__("FUN_00471400");
    void FUN_00471458(...);
    void FUN_004714a0(...);
    u64 CPedPool_GetAt(...) __asm__("FUN_00471788");
    u64 CVehiclePool_GetAt(...) __asm__("FUN_004717d0");
    void FUN_004719a8(...);
    void DPRINT(const char* format) __asm__("FUN_004719a8");
    void CPlaceable_SetPosn(f32 a, f32 b, f32 c, u64 d = 0) __asm__("FUN_00472688");
    void CGameState_Alloc(...) __asm__("FUN_00472cf8");
    void FUN_00473b68(...);
    void FUN_00473e30(...);
    u64 FUN_00474188(...);
    u64 FUN_004766a8(...);
    u64 FUN_00476770(...);
    u64 FUN_004769a0(...);
    u64 FUN_00476c40(...);
    u64 FUN_00476eb8(...);
    void FUN_00477300(...);
    void FUN_00477490(...);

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
    void FUN_00218640(s32 param_1 = 0, f32 * param_2 = 0);
    void SetPedFleeFromPos(struct TaskPed* ped = 0, const f32* from = 0) __asm__("FUN_00218640");
    void SetPedTaskValue408(struct TaskPed* ped = 0, s32 value = 0) __asm__("FUN_002186b0");
    void SetPedLookTargetEntity(struct TaskPed* ped = 0, struct TaskMatrixEntity* target = 0) __asm__("FUN_002186e8");
    void FUN_00218738(s32 param_1 = 0, u32 * param_2 = 0);
    void SetPedEventOrThreat(struct TaskPed* ped = 0, const f32* eventPos = 0) __asm__("FUN_00218738");
    void ClearNextPathNode(struct TaskPed* ped = 0) __asm__("FUN_00218750");
    u32 HasPedMoveTarget(struct TaskPed* ped = 0) __asm__("FUN_00218758");
    void GetPedMoveTarget2D(struct TaskPed* ped = 0, f32* outPos = 0) __asm__("FUN_00218788");
    void GetPedMoveTarget3D(struct TaskPed* ped = 0, f32* outPos = 0) __asm__("FUN_00218818");
    void FUN_002188e0(s32 param_1 = 0, u32 param_2 = 0);
    void SetPedPathNodeTimer(struct TaskPed* ped = 0, u32 time = 0) __asm__("FUN_002188e0");
    u32 FUN_002188e8(s32 param_1 = 0);
    u32 GetPedPathNodeTimer(struct TaskPed* ped = 0) __asm__("FUN_002188e8");
    f32* GetPedTaskPos410(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_002188f0");
    void SetPedTaskPos410(struct TaskPed* ped = 0, const f32* pos = 0) __asm__("FUN_00218958");
    struct TaskMatrixEntity* GetPedMoveTargetEntity(struct TaskPed* ped = 0) __asm__("FUN_00218990");
    f32* GetPedSeekPosition(f32* outPos = 0, struct TaskPed* ped = 0) __asm__("FUN_002189e0");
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
    s32 FUN_002191b0(u64 param_1 = 0, s32 param_2 = 0);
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
    u8 FUN_00219a68(s64 param_1 = 0);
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
    void FUN_00219ff8(u64 _a0 = 0, u64 _a1 = 0);
#endif
    u32 GetPedWeaponAnimGroup(struct TaskPed* ped = 0) __asm__("FUN_0021a000");
    u32 IsPedWithinVehicleDropHeight(f32 groundZ = 0.0f, struct TaskPed* ped = 0) __asm__("FUN_0021a0d8");
    void IsPedWithinEntityDropHeight(struct TaskMatrixEntity* entity = 0, struct TaskPed* ped = 0) __asm__("FUN_0021a158");
    void ResetTaskGroundCache(s64 force = 0, s64 mode = 0) __asm__("FUN_0021a178");
    void FUN_0021a1f0(u64 _a0 = 0, u64 _a1 = 0);
    void PushLuaVector3(u32 x = 0, u32 y = 0, u32 z = 0, u64 luaState = 0) __asm__("FUN_0021a210");
    void PushLuaVector3Ptr(u64 luaState = 0, u32* vec = 0) __asm__("FUN_0021a2b0");
    u64 ReadLuaVector3(u64 outVec = 0, u64 luaState = 0, s32 stackIndex = 0, s64 allowEntity = 0) __asm__("FUN_0021a2d8");
    s32 ReadLuaColorRGBA(u64 luaState = 0, u64 stackIndex = 0) __asm__("FUN_0021a520");
    u64 ReadLuaVector3OrScalar(u64 outVec = 0, u64 luaState = 0, u64 stackIndex = 0) __asm__("FUN_0021a7a8");
    u32 LuaGetTableIntAtIndex(u64 luaState = 0) __asm__("FUN_0021a960");
#ifdef NON_MATCHING
    u32 LuaPushIsTaskStackEmpty(u64 luaState = 0) __asm__("FUN_0021a9b8");
#else
    u32 FUN_0021a9b8(u64 param_1 = 0);
#endif
    u32 LuaPopStackInt(u64 luaState = 0, u64 unused = 0) __asm__("FUN_0021a9e8");
    u32 LuaBitwiseAndShift(u64 luaState = 0) __asm__("FUN_0021aa78");
#ifdef NON_MATCHING
    void SendTaskNetIntMessage(u32 value = 0) __asm__("FUN_0021ab40");
#else
    void FUN_0021ab40(u32 value = 0);
#endif
    u64 LuaSendTaskNetIntMessage(u64 luaState = 0) __asm__("FUN_0021ab90");
    u64 LuaTaskDelayAndDispatch(u64 luaState = 0, u64 unused = 0) __asm__("FUN_0021abe0");
    u64 LuaSetTaskIntVar(u64 luaState = 0) __asm__("FUN_0021ac60");
    u8 LuaGetTaskIntVar(u64 luaState = 0) __asm__("FUN_0021acf0");
    u64 LuaSetTaskBoolVar(u64 luaState = 0) __asm__("FUN_0021ad68");
#ifdef NON_MATCHING
    u64 LuaUpdateStreaming(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021ae08");
#else
    u64 FUN_0021ae08(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    u32 LuaReadVector3ArgsAndReturnFalse(u64 luaState = 0) __asm__("FUN_0021ae28");
#else
    u32 FUN_0021ae28(u64 param_1 = 0);
#endif
    u32 LuaPushIsFlagZero(u64 luaState = 0) __asm__("FUN_0021ae88");
    u32 LuaPushCounterFloat(u64 luaState = 0) __asm__("FUN_0021aec8");
#ifdef NON_MATCHING
    void ResetTaskScriptFlag(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021af40");
#else
    void FUN_0021af40(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    void TaskNoOpCallback(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021af50");
#else
    void FUN_0021af50(u64 _a0 = 0, u64 _a1 = 0);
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
    void FUN_0021c238(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback2(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c240");
#else
    void FUN_0021c240(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback3(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c248");
#else
    void FUN_0021c248(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback4(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c258");
#else
    void FUN_0021c258(u64 _a0 = 0, u64 _a1 = 0);
#endif
    u64 SetTaskPendingFlag(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c260");
    void FlushTaskStreamingAndQueue(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c270");
    u64 RunTaskFlushAndDispatch(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c300");
    void ResetTaskStreamingQueues(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c3a8");
#ifdef NON_MATCHING
    void RunTaskWorldLevelDispatch(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c408");
#else
    void FUN_0021c408(u64 param_1 = 0, u64 param_2 = 0);
#endif
    u64 FlushTaskPoolsAndDispatch(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c468");
    u64 InitTaskMemoryAndCallbacks(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c5e8");
    u64 TryInitTaskMemoryAndCallbacks(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021c928");
    void ResetTaskSubsystemsAndTimers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021c980");
    void ResetTaskScratchpadAndBuffers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021ca70");
    void FinishTaskDisplaySetup(s32 mode = 0) __asm__("FUN_0021cad0");
    void FUN_0021cad0(s32 mode = 0);
    void InitTaskGraphicsAndBuffers(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021cb98");
    void FUN_0021cb98(u64 unused0 = 0, u64 unused1 = 0);
#ifdef NON_MATCHING
    void TaskSubsystemNoOpCallback5(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021cd18");
#else
    void FUN_0021cd18(u64 _a0 = 0, u64 _a1 = 0);
#endif
    u32 ClearAndFadeTaskCamera(u8 r1 = 0, u8 g1 = 0, u8 b1 = 0, u8 r2 = 0, u8 g2 = 0, u8 b2 = 0, s16 alpha = 0) __asm__("FUN_0021cd20");
    u32 FUN_0021cd20(u8 r1 = 0, u8 g1 = 0, u8 b1 = 0, u8 r2 = 0, u8 g2 = 0, u8 b2 = 0, s16 alpha = 0);
    u32 SetupTaskCameraAndFade(s16 fadeR1 = 0, s16 fadeG1 = 0, s16 fadeB1 = 0, s16 fadeR2 = 0, s16 fadeG2 = 0, s16 fadeB2 = 0, s16 fadeAlpha = 0) __asm__("FUN_0021ce80");
#ifdef NON_MATCHING
    void RenderTaskClouds(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d048");
#else
    void FUN_0021d048(u64 _a0 = 0, u64 _a1 = 0);
#endif
    void RenderTaskFadeOverlay(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d068");
    void RenderTaskLoadingScreen(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d350");
#ifdef NON_MATCHING
    void UpdateLoadingScreenFrame(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021d9e0");
#else
    void FUN_0021d9e0(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    void EndTaskFrame(s64 frameMode = 0) __asm__("FUN_0021dad8");
#else
    void FUN_0021dad8(s64 param_1 = 0);
#endif
#ifdef NON_MATCHING
    u32 IsTaskRenderModeAvailable(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021dba8");
#else
    u32 FUN_0021dba8(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    u64 InitTaskRenderMode(u64 arg0 = 0, u64 arg1 = 0) __asm__("FUN_0021dbb0");
#else
    u64 FUN_0021dbb0(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    u32 IsTaskSplashScreenActive(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021dbe0");
#else
    u32 FUN_0021dbe0(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    CSprite2d* LoadSplash(const char* name = 0) __asm__("FUN_0021dbf0");
    void DestroySplashScreen() __asm__("FUN_0021de00");
    const char* GetRandomSplashScreen() __asm__("FUN_0021deb0");
    const char* GetLevelSplashScreen(s32 level = 0) __asm__("FUN_0021df78");
    void ResetLoadingScreenBar() __asm__("FUN_0021df88");
    void DrawLoadingScreenBar(f32 progress = 0) __asm__("FUN_0021dfb0");
#else
    u64 FUN_0021dbf0(s64 param_1 = 0);
    void FUN_0021de00(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021deb0(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_0021df78(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021df88(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021dfb0(f32 param_1 = 0);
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
    void FUN_0021e160(u32 param_1 = 0);
    void FUN_0021e170(s64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s64 param_4 = 0);
    void FUN_0021e590(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021e720(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021e728(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021e948(u64 _a0 = 0, u64 _a1 = 0);
#endif
#ifdef NON_MATCHING
    u32 ProcessTaskFrame(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021e950");
    void RunTaskMainLoop(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021ed88");
    void RenderTaskSky(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021eef0");
    void TaskFrameNoOp(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021efb0");
    void PreRenderTaskScene(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021efb8");
    void RenderTask2D(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021f348");
#else
    u32 FUN_0021e950(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021ed88(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021eef0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021efb0(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021efb8(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_0021f348(u64 _a0 = 0, u64 _a1 = 0);
#endif
    void DrawTaskFrontendMenu(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021f7d8");
    void FUN_0021f900(u64 _a0 = 0, u64 _a1 = 0);
    u32 AppEventHandler(u32 event = 0, void* param = 0) __asm__("FUN_0021f950");
    void FUN_0021fa20(u64 _a0 = 0, u64 _a1 = 0);
    void ResetTaskRenderFlags(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021fa20");
    u64 ZlibInflate(u8* dst = 0, void* src = 0, u32 size = 0, s32* outSize = 0) __asm__("FUN_0021fa38");
    void FUN_0021fae8(s64 param_1 = 0, s64 param_2 = 0);
    void InitSplashSpriteCallback(s64 enabled = 0, s64 eventId = 0) __asm__("FUN_0021fae8");
    void FUN_0021fb18(u64 _a0 = 0, u64 _a1 = 0);
    void InitSplashSprite(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_0021fb18");
    void FUN_0021fb38(u64 param_1 = 0, s32 param_2 = 0);
    void CPed_ReactToPointGun(CPed* ped = 0, CPed* pedWithGun = 0) __asm__("FUN_0021fb38");
    void FUN_002200c0(u64 param_1 = 0, u64 param_2 = 0);
    void CPed_ReactToAttackAsPlayer(CPed* ped = 0, CEntity* attacker = 0) __asm__("FUN_002200c0");
    void FUN_002201a0(s32 param_1 = 0, s32 param_2 = 0);
    void CPed_ReactToAttack(CPed* ped = 0, CEntity* attacker = 0) __asm__("FUN_002201a0");
    void FUN_002206a0(s64 param_1 = 0, s64 param_2 = 0);
    void ResetFileMgrStateCallback(s64 enabled = 0, s64 eventId = 0) __asm__("FUN_002206a0");
    void FUN_002206d0(u64 _a0 = 0, u64 _a1 = 0);
    void InitFileMgrState(u64 unused0 = 0, u64 unused1 = 0) __asm__("FUN_002206d0");
    void FUN_002206f0(u64 _a0 = 0, u64 _a1 = 0);
    s32 CFileMgr_OpenFile(const char* path = 0) __asm__("FUN_002206f0");
    void FUN_00220710(s32 _a0 = 0, u64 _a1 = 0);
    void FileClose(s32 fileId = 0) __asm__("FUN_00220710");
    void FUN_00220730(s32 _a0 = 0, s32 _a1 = 0, s32 _a2 = 0);
    void FileSeek(s32 fileId = 0, s32 offset = 0, s32 whence = 0) __asm__("FUN_00220730");
    void FUN_00220750(s32 _a0 = 0, u64 _a1 = 0);
    u32 FileGetSize(s32 fileId = 0) __asm__("FUN_00220750");
    u32 FUN_00220778(u64 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0);
    u32 FileRead(s32 fileId = 0, void* dst = 0, u32 size = 0) __asm__("FUN_00220778");
    u32 FUN_00220840(s64 param_1 = 0, u32 * param_2 = 0);
    u32 FileReleaseRequest(FileReadRequest* request = 0, u32* outResult = 0) __asm__("FUN_00220840");
    void FUN_00220890(u64 _a0 = 0, u64 _a1 = 0);
    void ProcessFileLoader() __asm__("FUN_00220890");
    void FUN_002208d0(u64 param_1 = 0);
    void CFileMgr_CancelReadRequest(s32 requestHandle = 0) __asm__("FUN_002208d0");
    void FUN_00220918(u64 param_1 = 0, u64 param_2 = 0);
    u32 CFileMgr_PollReadRequest(s32 requestHandle = 0, u32* outSize = 0) __asm__("FUN_00220918");
    void FUN_00220970(u64 param_1 = 0);
    u32 CFileMgr_WaitReadRequest(s32 requestHandle = 0) __asm__("FUN_00220970");
    void FUN_002209b8(u64 _a0 = 0, u64 _a1 = 0);
    void CFileMgr_BuildDiscIndex() __asm__("FUN_002209b8");
    u8 FUN_002209e0(u64 _a0 = 0, u64 _a1 = 0);
    u8 IsLoadingScreenTextActive() __asm__("FUN_002209e0");
    void FUN_002209f0(u64 param_1 = 0);
    void IndexDiscDirectoryRecursive(const char* path = 0) __asm__("FUN_002209f0");
    void FUN_00220b88(u8 * param_1 = 0, char * param_2 = 0);
    void CFileMgr_ResolvePath(char* outPath = 0, const char* inPath = 0) __asm__("FUN_00220b88");
    s32 FUN_00220c68(u64 param_1 = 0);
    s32 CFileMgr_OpenIndexedFile(const char* path = 0) __asm__("FUN_00220c68");
    u64 FUN_00220dc0(s32 param_1 = 0);
    u64 CFileMgr_CloseIndexedFile(s32 fileId = 0) __asm__("FUN_00220dc0");
    u64 FUN_00220df0(s32 param_1 = 0, s32 param_2 = 0, s32 param_3 = 0);
    u64 CFileMgr_SeekIndexedFile(s32 fileId = 0, s32 offset = 0, s32 whence = 0) __asm__("FUN_00220df0");
    u32 FUN_00220e88(s32 param_1 = 0);
    u32 CFileMgr_GetIndexedFileSize(s32 fileId = 0) __asm__("FUN_00220e88");
    u32 FUN_00220ea8(s32 param_1 = 0);
    u32 CFileMgr_GetIndexedFilePos(s32 fileId = 0) __asm__("FUN_00220ea8");
    s32 FUN_00220ec8(s32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0);
    s32 CFileMgr_ReadIndexedFile(s32 fileId = 0, u64 dst = 0, s32 size = 0, u64 callback = 0, u64 queueType = 0) __asm__("FUN_00220ec8");
    u32 FUN_00220fa8(u64 param_1 = 0);
    u32 CFileMgr_ProcessReadQueue(u64 managerAddress = 0) __asm__("FUN_00220fa8");
    s32 FUN_002210d0(s32 param_1 = 0);
    s32 CFileMgr_GetPendingReadRequest(s32 managerAddress = 0) __asm__("FUN_002210d0");
    u64 FUN_002210f8(u64 param_1 = 0);
    u64 CFileMgr_InitialiseReadManager(u64 managerAddress = 0) __asm__("FUN_002210f8");
    s32 FUN_00221190(s32 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0, u32 param_4 = 0, s32 param_5 = 0, u32 param_6 = 0);
    s32 CFileMgr_SubmitReadRequest(s32 managerAddress = 0, u64 fileId = 0, u32 buffer = 0, u32 size = 0, s32 delay = 0, u32 callback = 0) __asm__("FUN_00221190");
    void FUN_00221278(s32 param_1 = 0, s32 param_2 = 0);
    void CFileMgr_RemoveReadRequest(s32 managerAddress = 0, s32 requestAddress = 0) __asm__("FUN_00221278");
    u32 FUN_002212e0(s32 param_1 = 0, s32 param_2 = 0, s64 param_3 = 0);
    u32 CFileMgr_FinishReadRequest(FileRequestManager* manager = 0, FileReadRequest* request = 0, u32* outResult = 0) __asm__("FUN_002212e0");
    u32 FUN_00221368(u64 param_1 = 0, u64 param_2 = 0);
    u32 CFileMgr_WaitForReadRequestResult(FileRequestManager* manager = 0, FileReadRequest* request = 0) __asm__("FUN_00221368");
    FileReadRequest* FUN_002213d0(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, s64 param_5 = 0, u64 param_6 = 0);
    FileReadRequest* CFileMgr_RequestRead(u64 fileId = 0, u64 buffer = 0, u64 size = 0, s32 delay = 0, s64 callback = 0, u64 unused = 0) __asm__("FUN_002213d0");
    void FUN_002214b8(u64 param_1 = 0, s64 param_2 = 0, s64 param_3 = 0);
    void CFileMgr_ProcessReadRequests(FileRequestManager* manager = 0, s32 doProcess = 0, s32 waitForCompletion = 0) __asm__("FUN_002214b8");
    void FUN_00221540(u64 _a0 = 0, u64 _a1 = 0);
    void CFileMgr_SetReadRequestName(u64 handle = 0, const char* name = 0) __asm__("FUN_00221540");
    void FUN_00221548(u64 param_1 = 0, u64 param_2 = 0);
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
    void FUN_00221f00(s32 param_1 = 0, u32 * param_2 = 0, u64 param_3 = 0);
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
    void FUN_00222160(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    void FUN_002221c0(s32 param_1 = 0, u64 param_2 = 0);
    u32 FUN_002221f8(s32 * param_1 = 0, u32 param_2 = 0, s32 * param_3 = 0);
    s32 FUN_00222348(s32 * param_1 = 0, s32 param_2 = 0);
    void FUN_002223a0(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_002223d8(s64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, s64 param_4 = 0);
#endif
#ifdef NON_MATCHING
    TString* singlevar(LexState* ls = 0, expdesc* var = 0, s32 base = 0) __asm__("FUN_002224d8");
    void adjust_assign(LexState* ls = 0, s32 nvars = 0, s32 nexps = 0, expdesc* e = 0) __asm__("FUN_00222538");
    void code_params(LexState* ls = 0, s32 nparams = 0, s32 dots = 0) __asm__("FUN_002225e8");
    void enterblock(FuncState* fs = 0, BlockCnt* bl = 0, s32 isbreakable = 0) __asm__("FUN_00222670");
    void leaveblock(FuncState* fs = 0) __asm__("FUN_00222698");
    void pushclosure(LexState* ls = 0, FuncState* func = 0, expdesc* v = 0) __asm__("FUN_00222710");
#else
    u64 FUN_002224d8(s32 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    void FUN_00222538(s32 param_1 = 0, s32 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0);
    void FUN_002225e8(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0);
    void FUN_00222670(s32 param_1 = 0, u32 * param_2 = 0, u32 param_3 = 0);
    void FUN_00222698(u64 param_1 = 0);
    void FUN_00222710(s32 param_1 = 0, s32 * param_2 = 0, u64 param_3 = 0);
#endif
    void FUN_00222838(s32 param_1 = 0, s32 * param_2 = 0);
    void FUN_002228e0(u64 param_1 = 0);
    u32 FUN_00222a70(u64 param_1 = 0, u64 param_2 = 0, u32 param_3 = 0);
    void FUN_00222b18(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00222b80(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00222bd8(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00222cd8(u64 param_1 = 0, s32 * param_2 = 0);
    void FUN_00222d58(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00222e08(u64 param_1 = 0, s32 param_2 = 0);
    void FUN_00222e70(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00223080(u64 param_1 = 0);
    void FUN_00223168(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0, u64 param_4 = 0);
    s32 FUN_00223228(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002232a0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00223440(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002234f8(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00223660(u64 param_1 = 0, u64 param_2 = 0);
    u32 FUN_002237b8(s32 param_1 = 0);
    u32 FUN_002237e8(s32 param_1 = 0);
    s64 FUN_00223950(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0);
    void FUN_00223ad0(u64 param_1 = 0, u64 param_2 = 0);
    u32 FUN_00223af0(s32 param_1 = 0);
    void FUN_00223b40(u64 param_1 = 0);
    void FUN_00223b90(s32 param_1 = 0, u32 * param_2 = 0, s32 param_3 = 0);
    void FUN_00223c38(u64 param_1 = 0, u64 param_2 = 0, s64 param_3 = 0);
    void FUN_00223da0(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_00223e00(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224010(u64 param_1 = 0, u64 param_2 = 0);
    u32 FUN_002240b8(u8 * param_1 = 0);
    void FUN_002240f8(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, s64 param_5 = 0);
    void FUN_00224220(u64 param_1 = 0, u64 param_2 = 0, u64 param_3 = 0);
    void FUN_00224350(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224478(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224560(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002245b0(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002246d8(u64 param_1 = 0);
    void FUN_002247a0(u64 param_1 = 0);
    u8 FUN_00224840(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_002248d8(u64 param_1 = 0, u64 param_2 = 0);
    void FUN_00224950(u64 param_1 = 0);
    void FUN_002249c8(u64 param_1 = 0);
    void FUN_00224ad0(u64 param_1 = 0);
    u32 FUN_00224b90(u64 param_1 = 0);
    void FUN_00224ce0(u64 param_1 = 0);
    void FUN_00224d80(s32 param_1 = 0, u32 param_2 = 0);
    s32 FUN_00224d90(s32 param_1 = 0, u64 param_2 = 0);
    s32 FUN_00224e48(s32 param_1 = 0, u64 param_2 = 0);
    s32 FUN_00224ea0(s32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0);
    s32 FUN_00224f48(s32 param_1 = 0, s32 param_2 = 0);
    u64 FUN_00224f60(s32 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0);
    u64 FUN_00224f98(s32 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0);
    u64 CAnimManager_AddAnimation(u64 param_1 = 0, s32 param_2 = 0, u64 param_3 = 0, u64 param_4 = 0) __asm__("FUN_00224fd0");
    u64 FUN_002250a0(u64 param_1 = 0, s32 param_2 = 0, s64 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0);
    u64 CAnimManager_BlendAnimation(f32 param_1 = 0, u64 param_2 = 0, s32 param_3 = 0, u64 param_4 = 0, s16 param_5 = 0) __asm__("FUN_00225148");
    void FUN_00225378(u64 param_1 = 0);
    void FUN_00225610(u64 param_1 = 0, s64 param_2 = 0);
    void FUN_00225888(s32 param_1 = 0, s32 param_2 = 0);
    void FUN_002258b8(s32 param_1 = 0, u64 param_2 = 0);
    void FUN_00225910(s32 param_1 = 0, s32 param_2 = 0);
    u16 FUN_00225940(s32 param_1 = 0, s32 param_2 = 0);
    u32 FUN_00225978(u64 param_1 = 0, s32 param_2 = 0, s16 param_3 = 0);
    void FUN_002259a8(u64 param_1 = 0, s32 param_2 = 0, s32 * param_3 = 0, u32 param_4 = 0);
    f32 FUN_00225af0(s32 param_1 = 0);
    void FUN_00225b08(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00225b38(u64 _a0 = 0, u64 _a1 = 0);
    void FUN_00225b90(u64 _a0 = 0, u64 _a1 = 0);
    u32 * FUN_00225be8(s32 param_1 = 0);
    u32 FUN_00225c20(s32 param_1 = 0, u32 param_2 = 0, u32 * param_3 = 0, u32 param_4 = 0, s64 param_5 = 0);
    void FUN_00225e70(s32 param_1 = 0, u32 * param_2 = 0);
    u32 FUN_00225ed0(f32 param_1 = 0, s32 param_2 = 0, f32 * param_3 = 0);
    u64 FUN_00226000(u64 param_1 = 0);
    void FUN_00226060(u64 param_1 = 0);
    void FUN_00226360(u64 param_1 = 0);
    void FUN_00227008(u32 * param_1 = 0);
    void FUN_00227348(s32 param_1 = 0);
    u32 FUN_00227448(u64 param_1 = 0);
    void FUN_00227560(u32 * param_1 = 0);
    void FUN_002276a8(s32 param_1 = 0);
    void FUN_00227700(u32 * param_1 = 0);
    void FUN_00227770(s32 param_1 = 0);
    f32 FUN_002277d8(s32 param_1 = 0);
    f32 FUN_00227800(s32 param_1 = 0);
    u32 FUN_00227828(u32 * param_1 = 0, f32 * param_2 = 0, f32 * param_3 = 0);
    void FUN_00227e80(u32 * param_1 = 0);
    void FUN_00228328(s64 param_1 = 0, s64 param_2 = 0);
    void FUN_00228388(u64 _a0 = 0, u64 _a1 = 0);
    u64 FUN_002283a8(u64 param_1 = 0);
    u16 FUN_002283c8(u32 param_1 = 0, u16 * param_2 = 0, u64 param_3 = 0, u64 param_4 = 0, u64 param_5 = 0);
    void FUN_002285a8(s32 param_1 = 0, u64 param_2 = 0);
    u64 FUN_00228648(u32 param_1 = 0, u64 param_2 = 0, u16 param_3 = 0, u32 * param_4 = 0, u32 * param_5 = 0, u32 param_6 = 0);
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
    u64 arg = FUN_0023ac08((u64)ped);
    FUN_001d0198((u64)ped, arg, 0);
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
    if (FUN_003e9520((s32)vehicle, (u64)ped) != 0) {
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

  FUN_001effb0((u64)ped);
  if (GetThreatEntity(ped) == 0) {
    canDriveBy = 0;
  }

  if (canDriveBy == 0) {
    if ((ped->flags & 1) != 0) {
      StopPedDriveBy(ped);
    }
    return;
  }

  GetThreatEntity(ped);
  GetThreatEntity(ped);
  GetThreatEntity(ped);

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
  const s32* src = (const s32*)D_004ABFD0;
  for (s32 i = 0; i < 19; i++) {
    animIds[i] = src[i];
  }

  for (s32 i = 0; animIds[i] != 0xad; i++) {
    u64 assoc = CPed_GetAnimAssociation((u64)ped, ped->assocGroupId, animIds[i]);
    if (assoc != 0) {
      FUN_0018ed00(assoc);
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
      FUN_00203a98((u64)ped, 500);
      ped->driveByFireTimer = 0;
    }
    return 1;
  }

  if (ped->driveByWaitTimer == 0) {
    u32 r = GetRandomNumber();
    s64 mod = FUN_00443bc8(r, 2);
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
  s64 mod = FUN_00443bc8(r, 500);
  FUN_00203ba0((u64)ped, (s32)((u64)(mod << 1) >> 32) + 500);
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
    FUN_00175338(muzzlePos, muzzlePos, 1, matrices + boneIdx * 0x40);
    FUN_002c0f98((u64)weapon, (u64)ped, muzzlePos);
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
    FUN_00175338(muzzlePos, muzzlePos, 1, matrices + boneIdx * 0x40);
    FUN_002c0f98((u64)weapon, (u64)ped, muzzlePos);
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
    FUN_00178770(ped->assocGroupId, 0);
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
      FUN_001f13d0((u64)ped);
      FUN_00178770(ped->assocGroupId, 0);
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

  return (FUN_003e9418() != 0) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00217a88);
#endif
#ifdef NON_MATCHING
void UpdatePedDriveByTarget(TaskPed* ped, TaskMatrixEntity* target, s64 hasTarget)
{
  if ((ped->flags & 0x100000000ULL) == 0) {
    FUN_00178750(ped->assocGroupId);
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

  FUN_001d8e20((u64)ped, pointWorldPos, pointArg);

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

  CPlaceable_SetPosn(targetWorldPos[0], targetWorldPos[1], targetWorldPos[2]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218298);
#endif
#ifdef NON_MATCHING
void SetTaskTargetFromEntityPoint(TaskPed* ped, u64 pointArg)
{
  f32 pointWorldPos[4];

  FUN_001d8e20((u64)ped, pointWorldPos, pointArg);
  SetTaskTargetEntityAndPos(ped, ped->targetEntity, pointWorldPos);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002183c0);
#endif
#ifdef NON_MATCHING
void SetPedMoveSpeedRatio(f32 speedRatio, TaskPed* ped) {
  u8 taskStateBuf[96];

  ped->moveSpeedRatio = speedRatio;
  if (D_0048A638 != 0) {
    FUN_003cf700(taskStateBuf, (u64)ped);
    f32 maxSpeed = (f32)FUN_003cfd48(taskStateBuf);
    ped->moveSpeedTier = (s8)(s32)((speedRatio / maxSpeed) * 4.0f);
    FUN_003cf9d8(taskStateBuf, 2);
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
    FUN_002047d0((u64)ped, (s32)&target->matrix[12]);
    if (ped->moveTargetEntity != NULL) {
      CEntity_RegisterReference((s32)ped->moveTargetEntity, (s32)&ped->moveTargetEntity);
    }
  }
  if (D_0048A638 != 0 && target == NULL) {
    FUN_0017aca8((s32)&ped->taskState360);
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
  FUN_002047d0();
  if (D_0048A638 != 0) {
    if (targetPos[0] == 0.0f && targetPos[1] == 0.0f) {
      FUN_0017aca8((s32)&ped->taskState360);
    } else if ((ped->taskFlags384 & 0x1e) != 0) {
      FUN_0017b900(tempPosA, (s32)&ped->taskState360);
      FUN_0017c258(tempPosB, (s32)&ped->taskState360);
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
  if ((D_0048A638 != 0) && (target == NULL)) {
    FUN_0017aca8((s32)ped->taskState360);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002185d0);
#endif
#ifdef NON_MATCHING
void SetPedFleeFromPos(TaskPed* ped, const f32* from) {
  ped->fleePos[0] = from[0];
  ped->fleePos[1] = from[1];
  if (D_0048A638 != 0 && from[0] == 0.0f && from[1] == 0.0f) {
    FUN_0017aca8((s32)ped->taskState360);
  }
}
#else
void FUN_00218640(s32 param_1, f32 * param_2)
{
  *(f32 *)(param_1 + 0x454) = *param_2;
  *(f32 *)(param_1 + 0x458) = param_2[1];
  if (((D_0048A638 != 0) && (*param_2 == 0.0f)) && (param_2[1] == 0.0f)) {
    FUN_0017aca8(param_1 + 0x360);
  }
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void SetPedTaskValue408(TaskPed* ped, s32 value) {
  ped->taskValue408 = value;
  if ((D_0048A638 != 0) && (value == 0)) {
    FUN_0017aca8((s32)ped->taskState360);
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
void FUN_00218738(s32 param_1, u32 * param_2)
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
extern "C" void FUN_00218750(s32 param_1)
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

u32 HasPedMoveTarget(TaskPed* ped) {
  if (D_0048A638 == 0) {
    return (u32)(ped->taskValue408 != 0);
  }
  return (((s32)ped->taskFlags384 >> 21) & 1U) ^ 1U;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218758);
#endif
#ifdef NON_MATCHING
void GetPedMoveTarget2D(TaskPed* ped, f32* outPos) {
  if (D_0048A638 == 0) {
    const TaskCompressedCoord* node = (const TaskCompressedCoord*)ped->taskValue408;
    outPos[0] = (f32)node->x * 0.125f;
    outPos[1] = (f32)node->y * 0.125f;
  } else {
    f32 pos[4];
    FUN_0017b900(pos, ped->taskState360);
    outPos[0] = pos[0];
    outPos[1] = pos[1];
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218788);
#endif
#ifdef NON_MATCHING
void GetPedMoveTarget3D(TaskPed* ped, f32* outPos) {
  if (D_0048A638 == 0) {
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
    FUN_0017b900(pos, ped->taskState360);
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
void FUN_002188e0(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0x46c) = param_2;
  return;
}
u32 FUN_002188e8(s32 param_1)
{
  return *(u32 *)(param_1 + 0x46c);
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
f32* GetPedTaskPos410(f32* outPos, TaskPed* ped)
{
  if (D_0048A638 == 0) {
    outPos[0] = ped->taskPos410[0];
    outPos[1] = ped->taskPos410[1];
    outPos[2] = ped->taskPos410[2];
    outPos[3] = ped->taskPos410[3];
  } else {
    FUN_0017b900((u64)outPos, (s32)ped->taskState360);
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002188f0);
#endif
#ifdef NON_MATCHING
void SetPedTaskPos410(TaskPed* ped, const f32* pos)
{
  if (D_0048A638 == 0) {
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

  if (D_0048A638 == 0) {
    target = ped->moveTargetEntity;
  } else {
    target = NULL;
    if (((ped->taskFlags384 >> 1) & 0xf) != 0) {
      target = (TaskMatrixEntity*)FUN_0017c200();
    }
  }
  return target;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218990);
#endif
#ifdef NON_MATCHING
f32* GetPedSeekPosition(f32* outPos, TaskPed* ped) {
  if (D_0048A638 == 0) {
    outPos[0] = ped->moveTargetPos[0];
    outPos[1] = ped->moveTargetPos[1];
    outPos[2] = ped->moveTargetPos[2];
    outPos[3] = ped->moveTargetPos[3];
  } else {
    FUN_0017c258((u64)outPos, (u64)ped->taskState360);
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002189e0);
#endif
#ifdef NON_MATCHING
TaskMatrixEntity* GetPedFleeFrom(TaskPed* ped) {
  TaskMatrixEntity* entity;

  if (D_0048A638 == 0) {
    entity = ped->secondaryTargetEntity;
  } else {
    entity = NULL;
    if (((ped->taskFlags384 >> 1) & 0xf) != 0) {
      entity = (TaskMatrixEntity*)FUN_0017c200();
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

  if (D_0048A638 == 0) {
    outPos[0] = ped->fleePos[0];
    outPos[1] = ped->fleePos[1];
  } else {
    FUN_0017c258((u64)tempPos, (u64)ped->taskState360);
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
  if (D_0048A638 == 0) {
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
extern "C" S8_218b40 FUN_00218b40(s32 param_2)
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
  if (D_0048A638 == 0) {
    return ped->refEntity3AC;
  }
  return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218ba8);
#endif
#ifdef NON_MATCHING
f32* GetPedPathNodePos(f32* outPos, TaskPed* ped) {
  if (D_0048A638 == 0) {
    FUN_0026b428((u64)outPos, ped->taskValue408, (ped->pathFlags48 >> 0x36) & 0xff);
  } else {
    FUN_0017b900((u64)outPos, (s32)ped->taskState360);
  }
  return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00218bc8);
#endif
#ifdef NON_MATCHING
f32* GetPedCurrentPathNode2D(f32* outPos, TaskPed* ped) {
  if (D_0048A638 == 0) {
    TaskPathNode* node = ped->pathNodes[ped->pathNodeIndex];
    outPos[0] = (f32)node->x * 0.125f;
    outPos[1] = (f32)node->y * 0.125f;
  } else {
    f32 tmp[2];
    FUN_0017b900(tmp, (s32)ped->taskState360);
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
  if (D_0048A638 == 0) {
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
  if (D_0048A638 != 0) {
    return FUN_0017c1d0((s32)ped->taskState360);
  }
  if (ped->taskValue404 != 0 && ped->taskValue408 != 0 &&
      ped->taskValue404 != ped->taskValue408 &&
      FUN_0026b180(gThePaths) != 0) {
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
  if (D_0048A638 != 0) {
    return FUN_0017c1a0((s32)ped->taskState360);
  }
  if (ped->taskValue404 != 0 && ped->taskValue408 != 0 &&
      ped->taskValue404 != ped->taskValue408 &&
      FUN_0026af18(gThePaths) != 0) {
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
  if (D_0048A638 == 0) {
    ped->taskValue404 = ped->taskValue408;
  }
}
#else
extern "C" void FUN_00218e18(s32 param_1)
{
  if (D_0048A638 == 0) {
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
extern "C" void FUN_00218e38(u64 _a0, u64 _a1)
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
extern "C" void FUN_00218e40(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
u32 IsPedNextPathNodeInvalid(TaskPed* ped, s32 node)
{
  if (D_0048A638 != 0) {
    return 0;
  }
  s32 nextNode = ped->taskValue408;
  if (nextNode == 0 || nextNode == node || nextNode == ped->taskValue404) {
    return 1;
  }
  return 0;
}
#else
extern "C" u32 FUN_00218e48(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  if (D_0048A638 != 0) {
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
  if (D_0048A638 != 0) {
    *outFound = 0;
    return 1;
  }
  f32 pos[4];
  pos[0] = ped->matrix[12];
  pos[1] = ped->matrix[13];
  pos[2] = ped->matrix[14];
  pos[3] = ped->matrix[15];
  FUN_00267308(gThePaths, 1, (s32)pos, (s32)&ped->taskValue404, (s32)&ped->taskValue408, maxNodes, (u64)outFound, outArg);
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
  if (D_0048A638 == 0) {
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
  if (D_0048A638 == 0) {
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
  if (D_0048A638 != 0) {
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
  if (D_0048A638 != 0) {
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

  if (D_0048A638 == 0) {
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
  if (D_0048A638 != 0) {
    CPed_SetTaskTargetEntity();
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
extern "C" void FUN_002190c0(s32 param_1, u32 param_2)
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
    TaskModelInfoStore* store = (TaskModelInfoStore*)D_00481960;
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
  s64 modVal = FUN_00443bc8(randVal, 2);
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
s32 FUN_002191b0(u64 param_1, s32 param_2)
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
    FUN_002097b8((u64)ped);
  } else if (oldState == 0x2c) {
    FUN_00211f70();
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
extern "C" u32 FUN_00219438(s32 param_1)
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
      D_004CD328++;
    } else if (ped->taskState8F4 == 2) {
      D_004CD328--;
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
        FUN_003e8f50();
        oldVehicle = ped->vehicle;
      } else {
        FUN_003e8ab8((s32)oldVehicle, (s32)ped);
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
    TaskModelInfoStore* store = (TaskModelInfoStore*)D_00481960;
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
    s64 result = FUN_003c6000((u64)ped, &vehicleFound);
    if (vehicleFound != 0 && vehicleFound != (s32)ped->vehicle &&
        ped->taskState8C4 != 0x37 && IsPedInVehicle(ped) == 0) {
      TaskEntity* entity = getEntity(ped);
      bool useAltPos = ((entity->flags >> 10) & 1) != 0;
      if (result < 3) {
        u32* pos = useAltPos ? ped->safePos7D0 : ped->safePos7C0;
        CPlaceable_SetPosn(pos[0], pos[1], pos[2]);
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
      CPlaceable_SetPosn(ped->safePos7D0[0], ped->safePos7D0[1], ped->safePos7D0[2]);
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
    return FUN_003563d0();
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
u8 FUN_00219a68(s64 param_1)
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

    if (FUN_002ceb08() != 0 && other->targetPed820 == target) {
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
      FUN_0018ed00(assoc);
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
extern "C" void FUN_00219cb8(u64 _a0, u64 _a1)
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
      inVehicleState = FUN_003e9418() != 0;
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
    FUN_003e8f50();
    FUN_002fcc80(exitPos, (u32)ped->vehicle, 10);
  } else {
    FUN_003e8ab8((s32)vehicle, (s32)ped);
    if ((TaskPed*)CVehicle_GetPassenger((u32)ped->vehicle, 0) == ped) {
      FUN_002fcc80(exitPos, (u32)ped->vehicle, 8);
    }
    if ((TaskPed*)CVehicle_GetPassenger((u32)ped->vehicle, 1) == ped) {
      FUN_002fcc80(exitPos, (u32)ped->vehicle, 0xb);
    }
    if ((TaskPed*)CVehicle_GetPassenger((u32)ped->vehicle, 2) == ped) {
      FUN_002fcc80(exitPos, (u32)ped->vehicle, 9);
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
void FUN_00219ff8(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 GetPedWeaponAnimGroup(TaskPed* ped) {
  s32 weaponType = ped->weapons[ped->activeWeaponSlot].weaponType;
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
      return (FUN_002cea98() != 0) ? 0x21 : 0x1e;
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
    D_004FE9A0 = 0;
    D_004FE9A4 = 0;
    D_004FE9A8 = 0xbf000000;
    for (s32 i = 0x1e; i >= 0; i--) {
    }
    D_004FF1B0 = 0xbf800000;
    D_004FF1B4 = 0xbf800000;
    D_004FF1B8 = 0xbf800000;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a178);
#endif
void FUN_0021a1f0(u64 _a0, u64 _a1)
{
  ResetTaskGroundCache(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void PushLuaVector3(u32 x, u32 y, u32 z, u64 luaState)
{
  FUN_0010a288();
  FUN_00109e80(x, luaState);
  FUN_0010a4b0(luaState, -2, 1);
  FUN_00109e80(y, luaState);
  FUN_0010a4b0(luaState, -2, 2);
  FUN_00109e80(z, luaState);
  FUN_0010a4b0(luaState, -2, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021a210);
#endif
#ifdef NON_MATCHING
void PushLuaVector3Ptr(u64 luaState, u32* vec)
{
  (void)luaState;
  PushLuaVector3(vec[0], vec[1], vec[2]);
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
    s32 top = FUN_00109770(luaState);
    stackIndex = stackIndex + 1 + top;
  }

  s64 luaType = FUN_00109970(luaState, stackIndex);
  u32* dst = (u32*)outVec;

  if (luaType == 5) {
    FUN_0010a228(luaState, stackIndex, 1);
    FUN_0010a228(luaState, stackIndex, 2);
    FUN_0010a228(luaState, stackIndex, 3);

    s64 hasX = FUN_00109a20(luaState, -3);
    s64 hasY = (hasX != 0) ? FUN_00109a20(luaState, -2) : 0;
    if (hasX == 0 || hasY == 0) {
      char* errMsg = (allowEntity == 0) ? D_004AC148 : D_004AC130;
      FUN_00199d68(luaState, stackIndex, errMsg);
    }

    f32 vecX = FUN_00109b90(luaState, -3);
    f32 vecY = FUN_00109b90(luaState, -2);
    f32 vecZ;
    if (FUN_00109a20(luaState, -1) == 0) {
      vecZ = -100.0f;
    } else {
      vecZ = FUN_00109b90(luaState, -1);
    }
    FUN_00109788(luaState, -4);

    f32* dstF = (f32*)dst;
    dstF[0] = vecX;
    dstF[1] = vecY;
    dstF[2] = vecZ;
    dst[3] = 0;
  } else {
    s64 entityPtr = 0;
    if (allowEntity != 0) {
      entityPtr = FUN_0042baa8(luaState, stackIndex);
    }
    LuaTaskEntity* entity = (LuaTaskEntity*)entityPtr;
    u8* vtable;
    if (entityPtr == 0) {
      FUN_00199d68(luaState, stackIndex, D_004AC130);
      vtable = *(u8**)0x84;
    } else {
      vtable = entity->vtable;
    }

    typedef u64 (*IsTypeFn)(s64, u32);
    IsTypeFn isType = *(IsTypeFn*)(vtable + 0x0c);
    if (isType(entityPtr, 0x472ce8) == 0) {
      LuaTaskPlaceable* placeable;
      if (entity->placeable == NULL) {
        u32 modelInfo = (u32)entity->modelInfo[0] | ((u32)entity->modelInfo[1] << 16);
        u8 outFlag[16];
        u32 created = FUN_0038e9f8(entityPtr, &modelInfo, outFlag);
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
      u32* entityPos = (u32*)FUN_00128780(entityPtr);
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
static inline u32 ClampColorChannel(f32 value)
{
  if (value < 0.0f) {
    return 0;
  }
  if (value >= 255.0f) {
    return 0x437f0000;
  }
  return (u32)(s32)value;
}

s32 ReadLuaColorRGBA(u64 luaState, u64 stackIndex)
{
  if (FUN_00109a20(luaState, stackIndex) != 0) {
    f32 packed = (f32)FUN_0019a318(luaState, stackIndex);
    return (s32)packed;
  }

  u64 savedTop = FUN_00109770(luaState);
  if (FUN_00109970(luaState, stackIndex) != 5) {
    FUN_00109f28(luaState, (u32)&D_004AC150);
    FUN_0010a190(luaState, 0xffffffffffffd8efULL);
    FUN_00109928(luaState, stackIndex);
    FUN_0010a1e0(luaState, 0xfffffffffffffffeULL);
    stackIndex = FUN_00109770(luaState);
  }

  FUN_0010a228(luaState, stackIndex, 1);
  f32 rVal = (f32)FUN_00109b90(luaState, 0xffffffffffffffffULL);
  s32 r = FloatToInt(ClampColorChannel(rVal));

  FUN_0010a228(luaState, stackIndex, 2);
  f32 gVal = (f32)FUN_00109b90(luaState, 0xffffffffffffffffULL);
  s32 g = FloatToInt(ClampColorChannel(gVal));

  FUN_0010a228(luaState, stackIndex, 3);
  f32 bVal = (f32)FUN_00109b90(luaState, 0xffffffffffffffffULL);
  s32 b = FloatToInt(ClampColorChannel(bVal));

  FUN_0010a228(luaState, stackIndex, 4);
  s32 a;
  if (FUN_00109a20(luaState, 0xffffffffffffffffULL) == 0) {
    a = 0xff;
  } else {
    f32 aVal = (f32)FUN_00109b90(luaState, 0xffffffffffffffffULL);
    a = FloatToInt(ClampColorChannel(aVal));
  }

  FUN_00109788(luaState, savedTop);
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

  if (FUN_00109970(luaState, stackIndex) == 5) {
    FUN_0010a228(luaState, stackIndex, 1);
    x = FUN_0019a318(luaState, 0xffffffffffffffffULL);

    FUN_0010a228(luaState, stackIndex, 2);
    y = x;
    if (FUN_00109a20(luaState, 0xffffffffffffffffULL) != 0) {
      y = FUN_00109b90(luaState, 0xffffffffffffffffULL);
    }

    FUN_0010a228(luaState, stackIndex, 3);
    z = x;
    if (FUN_00109a20(luaState, 0xffffffffffffffffULL) != 0) {
      z = FUN_00109b90(luaState, 0xffffffffffffffffULL);
    }

    FUN_00109788(luaState, 0xfffffffffffffffcULL);
  } else {
    x = FUN_0019a318(luaState, stackIndex);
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
  s32 index = (s32)FUN_00109b90(luaState, 1);
  s32* table = (s32*)D_006EDFEC;
  FUN_00109e80((f32)table[index], luaState);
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
  LuaTaskStack* stack = (LuaTaskStack*)D_006EDFF4;
  FUN_0010a148(luaState, stack->count == 0);
  return 1;
}
#else
extern "C" u32 FUN_0021a9b8(u64 param_1)
{
  FUN_0010a148(param_1,*(s32 *)((u8 *)D_006EDFF4 + 4) == 0);
  return 1;
}
#endif
#ifdef NON_MATCHING
u32 LuaPopStackInt(u64 luaState, u64 unused)
{
  s32 count = D_006EDFF4[1];
  if (count == 0) {
    FUN_00109e68();
  }
  else {
    u32 value = ((u32*)D_006EDFF4[0])[count - 1];
    D_006EDFF4[1] = count - 1;
    FUN_00109e80((f32)value);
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
  f32 lhsFloat = FUN_00109b90(luaState, 1);
  u64 lhs = FloatToInt(lhsFloat);
  f32 rhsFloat = FUN_00109b90(luaState, 2);
  u64 rhs = FloatToInt(rhsFloat);
  u64 result = lhs & rhs;

  f32 shiftFloat = (f32)FUN_00109b90(luaState, 3);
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
  FUN_00109e80(outFloat, luaState);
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
  TaskNetManager* manager = (TaskNetManager*)D_006EDF34;

  msg.senderId = D_006EE230;
  msg.type = 8;
  reply.flags = 0;
  msg.value = value;
  FUN_00328978(&msg, manager->channelId, &reply, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ab40);
#endif
#ifdef NON_MATCHING
u64 LuaSendTaskNetIntMessage(u64 luaState)
{
  if (FUN_00109a20(luaState, -1) != 0) {
    f32 value = (f32)FUN_00109b90(luaState, -1);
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

  TaskDelayState state = *(const TaskDelayState*)D_006EDFF4;
  while (state.delayCount != 0) {
    state.delayCount--;
  }
  if (state.shouldDispatch != 0) {
    OperatorDeleteArray();
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021abe0);
#endif
#ifdef NON_MATCHING
u64 LuaSetTaskIntVar(u64 luaState)
{
  if ((FUN_00109a20(luaState, 1) != 0) && (FUN_00109a20(luaState, 2) != 0)) {
    f32 index = (f32)FUN_00109b90(luaState, 1);
    f32 value = (f32)FUN_00109b90(luaState, 2);
    (&D_006EDFF8)[(s32)index] = (u32)(s32)value;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ac60);
#endif
#ifdef NON_MATCHING
u8 LuaGetTaskIntVar(u64 luaState)
{
  s64 hasArg = FUN_00109a20(luaState, 1);
  if (hasArg != 0) {
    f32 index = (f32)FUN_00109b90(luaState, 1);
    FUN_00109e80((f32)(s32)(&D_006EDFF8)[(s32)index], luaState);
  }
  return hasArg != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021acf0);
#endif
#ifdef NON_MATCHING
u64 LuaSetTaskBoolVar(u64 luaState)
{
  if ((FUN_00109a20(luaState, 1) != 0) && (FUN_00109970(luaState, 2) == 1)) {
    f32 index = (f32)FUN_00109b90(luaState, 1);
    s64 flag = FUN_00109be8(luaState, 2);
    (&D_006EE000)[(s32)index] = (u32)(flag != 0);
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
  FUN_003cbe38();
  return 0;
}
#else
extern "C" u64 FUN_0021ae08(u64 _a0, u64 _a1)
{
  FUN_003cbe38();
  return 0;
}
#endif
#ifdef NON_MATCHING
u32 LuaReadVector3ArgsAndReturnFalse(u64 luaState)
{
  f32 unusedVector[4];

  ReadLuaVector3((u64)unusedVector, luaState, 1, 1);
  FUN_00109b90(luaState, 2);
  FUN_00109b90(luaState, 3);
  FUN_0010a148(luaState, 0);
  return 1;
}
#else
extern "C" u32 FUN_0021ae28(u64 param_1)
{
  u8 auStack_30 [32];
  
  ReadLuaVector3((u64)auStack_30,param_1,1,1);
  FUN_00109b90(param_1,2);
  FUN_00109b90(param_1,3);
  FUN_0010a148(param_1,0);
  return 1;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u32 LuaPushIsFlagZero(u64 luaState) {
  if (D_00486E08 == 0) {
    FUN_0010a148(luaState, 1);
  } else {
    FUN_0010a148(luaState, 0);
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
  CounterState* state = (CounterState*)FUN_004769a0();
  FUN_00109e80((f32)state->value, luaState);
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
  D_004CD32C = 0;
}
#else
extern "C" void FUN_0021af40(u64 _a0, u64 _a1)
{
  D_004CD32C = 0;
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
extern "C" void FUN_0021af50(u64 _a0, u64 _a1)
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
  FUN_00256588(params->x, params->y, params->z, params->w, params->arg4, params->arg5, script);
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
    FUN_00471458(0);
  }
  FUN_0023d570(pWorldLevel, ScriptParams, D_0050DEFC);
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
    FUN_00471458();
  }
  s64 status = FUN_0023d050(pWorldLevel);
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
    FUN_00471458();
  }
  s64 status = FUN_002419f8(pWorldLevel);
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
  D_004CD330 = ScriptParams;
  D_004CD334 = D_0050DEFC;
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

  f32 radius = D_0050DF24;
  u32 b = D_0050DF18;
  u32 g = D_0050DF14;
  u32 r = D_0050DF10;
  u32 alpha = D_0050DF1C;
  f32 coronaSize = D_0050DF20;
  u32 skipCorona = D_0050DF28 & 1;
  u32 skipLineOfSight = ((s32)D_0050DF28 >> 1) & 1;

  f32 startPos[4];
  startPos[0] = ScriptParams;
  startPos[1] = D_0050DEFC;
  startPos[2] = D_0050DF00;
  startPos[3] = 0.0f;

  f32 dir[4];
  dir[0] = D_0050DF04 - ScriptParams;
  dir[1] = D_0050DF08 - D_0050DEFC;
  dir[2] = D_0050DF0C - D_0050DF00;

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
         + FloatToInt(D_0050DF04)
         + FloatToInt(D_0050DF08)
         + FloatToInt(D_0050DF0C)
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
      CWorld_ProcessLineOfSight(startPos, endPos, colPos, colPoint, 1, 0, 0, 0) != 0) {
    hitPos[0] = colPos[0];
    hitPos[1] = colPos[1];
    hitPos[2] = colPos[2] + radius + radius;
    hitPos[3] = colPos[3];
    if (startPos[2] < hitPos[2]) {
      hitPos[2] = startPos[2];
    }
    FUN_003899b0(radius + radius, 0, 0, -(radius + radius), 12.0f, 1.0f, 80.0f, 0, id, 2,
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
  u32 arg1 = D_0050DEFC;
  if (pWorldLevel == 0) {
    FUN_00471458();
  }
  FUN_0023d3a0(pWorldLevel, arg0, arg1);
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
    FUN_00471458();
  }
  u64 result = FUN_0023d158(pWorldLevel, arg);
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
    FUN_00471458();
  }
  u8 posOut[16];
  u32 valueOut[4];
  FUN_0023d1f0(pWorldLevel, handle, posOut, valueOut);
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
    FUN_00471458();
  }
  u32 vecOut[3];
  u8 valueOut[16];
  FUN_0023d1f0(pWorldLevel, handle, vecOut, valueOut);
  ScriptParams = vecOut[0];
  D_0050DEFC = vecOut[1];
  D_0050DF00 = vecOut[2];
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
    D_00486520 = 0xbf800000;
  } else {
    D_00486520 = 0;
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
  D_0048A9C0 = (u32)(ScriptParams != 0);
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
  f32 radius = D_0050DF14;
  pos[0] = ScriptParams;
  pos[1] = D_0050DEFC;
  pos[2] = D_0050DF00;
  s32 scriptOffset = *(s32 *)(script + 0x10);
  s32 idX = FloatToInt(ScriptParams);
  u32 coronaType = D_0050DF10;
  s32 idY = FloatToInt(pos[1]);
  u32 colorG = D_0050DF08;
  u32 colorR = D_0050DF04;
  s32 idZ = FloatToInt(pos[2]);
  FUN_003899b0(radius + radius, 0, 0, -radius + -radius, 12.0f, 1.0f, 200.0f, 0,
               script + scriptOffset + idX + idY + idZ, 1, D_004891A4, pos, (s16)coronaType,
               colorR & 0xff, colorG & 0xff, D_0050DF0C & 0xff);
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
  f32 radius = D_0050DF14;
  startPos[0] = ScriptParams;
  startPos[1] = D_0050DEFC;
  startPos[2] = D_0050DF00;
  endPos[0] = D_0050DF04 - ScriptParams;
  endPos[1] = D_0050DF08 - D_0050DEFC;
  endPos[2] = D_0050DF0C - D_0050DF00;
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
  s32 idX = FloatToInt(D_0050DF04);
  u32 coronaType = D_0050DF10;
  s32 idY = FloatToInt(D_0050DF08);
  s32 idZ = FloatToInt(D_0050DF0C);
  s32 idR = FloatToInt(radius);
  endPos[0] = startPos[0] + dirNorm[0] * 130.0f;
  endPos[1] = startPos[1] + dirNorm[1] * 130.0f;
  endPos[2] = startPos[2] + dirNorm[2] * 130.0f;
  coronaPos[0] = startPos[0];
  coronaPos[1] = startPos[1];
  coronaPos[2] = startPos[2];
  s64 hit = CWorld_ProcessLineOfSight(startPos, endPos, hitPos, colPoint, 1, 0, 0, 0);
  if (hit != 0) {
    coronaPos[0] = hitPos[0];
    coronaPos[1] = hitPos[1];
    coronaPos[2] = hitPos[2] + radius + radius;
    if (startPos[2] < coronaPos[2]) {
      coronaPos[2] = startPos[2];
    }
    FUN_003899b0(radius + radius, 0, 0, -radius + -radius, 12.0f, 1.0f, 120.0f, 0,
                 script + scriptOffset + idX + idY + idZ + idR, 1, D_0048916C, coronaPos,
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
  D_004CD2DC = (u8)ScriptParams;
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
    u32 entry = FUN_003aa3d8(mem, key);
    RbTreePair pairA;
    RbTreePair pairB;
    pairA.key = key;
    pairA.value = entry;
    pairB.key = key;
    pairB.value = entry;
    RbTreeNode* inserted = NULL;
    FUN_00476c40(&inserted, mapPtr, &hint, &pairA);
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

  for (RbTreeNode* it = first; it != last; it = (RbTreeNode*)FUN_004766a8(it)) {
  }

  if (first == header->left && last == header) {
    if (map->size != 0) {
      FUN_0046fd28(mapPtr, (u32)header->parent);
      header->left = header;
      header->parent = NULL;
      header->right = header;
      map->size = 0;
    }
    return;
  }

  RbTreeNode* it = first;
  while (it != last) {
    RbTreeNode* next = (RbTreeNode*)FUN_004766a8(it);
    s64 removed = FUN_00476eb8(it, &header->parent, &header->left, &header->right);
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
  holder->subObject = FUN_004019d0(mem);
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
extern "C" void FUN_0021c238(u64 _a0, u64 _a1)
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
extern "C" void FUN_0021c240(u64 _a0, u64 _a1)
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
extern "C" void FUN_0021c248(u64 _a0, u64 _a1)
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
void FUN_0021c258(u64 _a0, u64 _a1)
{
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 SetTaskPendingFlag(u64 unused0, u64 unused1) {
  (void)unused0;
  (void)unused1;
  D_0048A62C = 1;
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
    FUN_00471458();
    streamState = pWorldLevel;
  }
  while (FUN_002419f8(streamState) == 0) {
    FUN_002411d0(streamState, 1);
  }
  FUN_003cd8a0();
  if (FUN_002bc1c8(0x51f420) != 0) {
    FUN_002bc220(0x51f420);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c270);
#endif
#ifdef NON_MATCHING
u64 RunTaskFlushAndDispatch(u64 arg0, u64 arg1) {
  if (D_00486E14 != 0) {
    D_00486E14 = 0;
    return 0;
  }
  D_00486E14 = 1;
  FlushTaskStreamingAndQueue();
  FUN_002bcfc0(0x51f420);
  FUN_002e5900();
  FUN_003cc030(arg1);
  FUN_003cd8a0();
  FUN_002bcfc0(0x51f420);
  FUN_002e5900();
  D_00486E14 = 0;
  return FUN_002bc730(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c300);
#endif
#ifdef NON_MATCHING
void ResetTaskStreamingQueues(u64 arg0, u64 arg1) {
  FUN_002aacb8(0x51c660, 0);
  FUN_002aac20(0x51c660, 0);
  FUN_002bc730(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c3a8);
#endif
#ifdef NON_MATCHING
void RunTaskWorldLevelDispatch(u64 arg0, u64 arg1)
{
  if (pWorldLevel == 0) {
    FUN_00471458();
  }
  FUN_0023ce30(pWorldLevel);
  FUN_002bc730(arg0, arg1);
}
#else
void FUN_0021c408(u64 param_1, u64 param_2)
{
  if (pWorldLevel == 0) {
    FUN_00471458();
  }
  FUN_0023ce30(pWorldLevel);
  FUN_002bc730(param_1,param_2);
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
  if (D_00486E18 != 0) {
    D_00486E18 = 0;
    return 0;
  }

  D_00486E18 = 1;
  s64 prevState = FUN_002bc1a8();

  TaskPoolHeader* pedPool = (TaskPoolHeader*)ms_pPedPool;
  for (s32 i = 0; i < pedPool->size; i++) {
    s64 entity = CPedPool_GetAt((s32)pedPool, i);
    if (entity != 0 && FUN_001ffa80(entity) != 0) {
      CWorld_Remove(entity, 1);
      TaskEntityDispatchFn dispatch = *(TaskEntityDispatchFn*)(((TaskPoolEntity*)entity)->vtable + 0x10);
      dispatch(entity, 3);
    }
  }

  TaskPoolHeader* vehiclePool = (TaskPoolHeader*)ms_pVehiclePool;
  for (s32 i = 0; i < vehiclePool->size; i++) {
    s64 entity = CVehiclePool_GetAt((s32)vehiclePool, i);
    if (entity != 0 && FUN_003e69f0(entity) != 0) {
      CWorld_Remove(entity, 1);
      TaskEntityDispatchFn dispatch = *(TaskEntityDispatchFn*)(((TaskPoolEntity*)entity)->vtable + 0x10);
      dispatch(entity, 3);
    }
  }

  if (FUN_002bc1a8(arg0) != prevState) {
    D_00486E18 = 0;
  }
  return FUN_002bc730(arg0, arg1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c468);
#endif
#ifdef NON_MATCHING
u64 InitTaskMemoryAndCallbacks(u64 arg0, u64 arg1) {
  FUN_002bcc50(0x51f420, 0x21c300);
  FUN_002bcc50(0x51c660, 0x21c3a8);
  FUN_002bcc50(GetMainHeap(), 0x21c468);
  FUN_002bcc50(0x6f3db8, 0x21c408);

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
    FUN_002bd0c8(GetMainHeap(), kPoolBuckets[i].blockSize, kPoolBuckets[i].poolSize);
  }

  FUN_00408028(FUN_0046e278());
  ResetTaskSubsystemsAndTimers();
  CFileMgr_BuildDiscIndex();
  if (pWorldLevel == 0) {
    FUN_00471458();
  }
  FUN_0023ba70(pWorldLevel);
  if (D_0048FCB0 == 0) {
    FUN_00473e30();
  }
  D_00486E1C = 0;
  if (FUN_002d78e0(0x14, 0) != 0) {
    FUN_002e5688(0x51f420);
    FUN_0021cb98();
    ResetTaskScratchpadAndBuffers();
    FUN_0021cad0(0);
    FUN_003b9ae0();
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
  FUN_004431d8();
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

  FUN_00179230();
  TaskSubsystemNoOpCallback3();
  FUN_00179268();
  TaskSubsystemNoOpCallback1();
  TaskSubsystemNoOpCallback2();
  TaskSubsystemNoOpCallback5();
  FUN_002836b0();

  TaskSubsystemState* state = (TaskSubsystemState*)GetPad(0);
  state->resetFlag = 0;

  u32* timerCounter = (u32*)FUN_004769a0();
  *timerCounter = 0;

  D_00489F84 = 0;
  D_00489F88 = 0;
  CGame_nastyGame = 1;

  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }
  FUN_002af100(gpMenuPrefs, 0);

  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }
  FUN_002af660(gpMenuPrefs, 0);

  FUN_00277d00(0x510480);
  CGame_nastyGame = 1;
  D_00489F84 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021c980);
#endif
#ifdef NON_MATCHING
void ResetTaskScratchpadAndBuffers(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  FUN_0040d7d8();
  FUN_0040d8b8(0x4ac5f8, 0, 1000000);
  FUN_0040d8b8(0x4ac618, 0, 10);
  FUN_0040d898();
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
    D_00486DF8 = 1;
  } else {
    if (D_00486DF8 == 0) {
      InitTaskRenderMode(0);
    } else if (D_0048A670 != 0) {
      FUN_00370480(3, 3, 640, 448, 0, 640, 448, 0);
      FUN_003321f0();
    }
    LoadingScreen(0, 0, D_004AC638, 0);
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
  u64 initResult = FUN_00277688(0x510480, 0);
  for (s32 i = 99; i >= 0; i--) {
    FUN_00284390();
  }
  if ((D_004CD338 != 0) || (D_004CD33C != 0)) {
    initResult = 1;
    forceInit = 1;
  }
  if (initResult == 0) {
    D_0048A668 = 1;
  } else if (initResult < 4) {
    if (gTextObject == 0) {
      u64 buf = AllocMemory(5000);
      gTextObject = CText_Construct(buf);
    }
    FUN_003fb130(gTextObject);
    if (gTextObject == 0) {
      u64 buf = AllocMemory(5000);
      gTextObject = CText_Construct(buf);
    }
    FUN_003fa960(gTextObject);
    D_0048A66C = 1;
    FinishTaskDisplaySetup(1);
    u64 ctx = CMenuManager_GetInstance();
    FUN_003b8320(ctx);
    RwRenderStateSet(9, 6);
    ctx = CMenuManager_GetInstance();
    FUN_003b7c80(ctx, forceInit);
    D_0048A66C = 0;
    FUN_003f3c20();
    ctx = CMenuManager_GetInstance();
    FUN_003b83d8(ctx);
    FUN_003325f0();
    FUN_00370668();
    FUN_00317930(0x520f90);
    D_0048A670 = 1;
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
void FUN_0021cd18(u64 _a0, u64 _a1)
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

  FUN_002653f0();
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
  FUN_001ab9e0(viewWindow, CDraw_ms_fAspectRatio, D_0051E490, 0);
  FUN_0036ebf8(D_0051E490);
  if (FUN_002d7870(D_0051E490) == 0) {
    return 0;
  }

  FUN_0018f4a0(D_0051E490, &colors[0], 6);
  FUN_003dfc50();
  if (alpha != 0) {
    CRect_Init(0, 0, 640.0f, 448.0f, rect);
    FUN_003e0c18(rect, &colors[1], &colors[1], &colors[0], &colors[0]);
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
  FUN_002653f0();
  FUN_001ab9e0(halfFovTan, CDraw_ms_fAspectRatio, D_0051E490, 0);
  FUN_0036ebf8(D_0051E490);
  if (FUN_002d7870(D_0051E490) == 0) {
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
    FUN_0018f4a0(D_0051E490, &D_004FF858, 7);
  } else {
    FUN_0018f4a0(D_0051E490, &D_004FF858, 6);
  }

  FUN_003814a0(&TheCamera);
  RwRenderStateSet(1, D_004874C8);
  RwRenderStateSet(7, 2);
  FUN_0018ddc0(fadeR1, fadeG1, fadeB1, fadeR2, fadeG2, fadeB2, fadeAlpha);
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
  FUN_0018e380();
}
#else
void FUN_0021d048(u64 _a0, u64 _a1)
{
  FUN_0018e380();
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
      D_00486DE0 = 0;
      return;
    }
  }

  if (D_00486DE0 == 0 && D_0048748F == 0) {
    if (gpMenuPrefs == 0) {
      MenuPrefs_Initialise(0);
    }
    if (FUN_002af108(gpMenuPrefs) > 0xff) {
      return;
    }
  }

  u64 overlayTex = (u64)LoadSplash(NULL);
  u32 fadeAlpha = (u32)D_0048748F;
  CRect_Ctor();
  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }

  u32 camFade = FUN_002af108(gpMenuPrefs);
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

    color.r = (u8)((s32)(D_0048748C * fadeAlpha) / denom);
    color.g = (u8)((s32)(D_0048748D * fadeAlpha) / denom);
    color.b = (u8)((s32)(D_0048748E * fadeAlpha) / denom);
    color.a = (u8)scaledAlpha;
  }

  const f32 screenWidth = 480.0f;
  const f32 screenHeight = 272.0f;
  CRect rect;
  CRect rectCopy;
  CRect_Init(0, 0, screenWidth, screenHeight, &rect);
  rectCopy = rect;
  CSprite2d_DrawRect(&rectCopy, &color, 1);

  if (D_0048748F != 0 && TheCamera.m_bFadeToBlack != 0) {
    color.r = 0xff;
    color.g = 0xff;
    color.b = 0xff;
    color.a = D_0048748F;
    CRect_Init(0, 0, screenWidth, screenHeight, &rect);
    FUN_003dffd0(overlayTex, &rect, &color, &color, &color, &color);
    return;
  }

  D_00486DE0 = 0;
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

  if (FUN_003fb400(gTextObject) == 0) {
    return;
  }

  f32 waitDelay = (D_00486E28 != 0) ? 5.0f : 1.0f;
  m_CodePause = IsLoadingScreenTextActive();
  s32 prevShowPrompt = D_00486E30;
  D_00486E30 = 0;

  bool isWhiteFade = (D_0048748C == -1) && (D_0048748D == -1) && (D_0048748E == -1);

  if (D_00486E24 != 0.0f) {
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

      f32 currentTime = (f32)FUN_002f4de8();
      if (allowPrompt && (currentTime - D_00486E24 > waitDelay)) {
        D_00486E30 = 1;
        f32 elapsed = currentTime - D_00486E24;
        if (prevShowPrompt == 0) {
          currentTime = (f32)FUN_002f4de8();
          D_00486E24 = currentTime - waitDelay;
          elapsed = waitDelay;
        }
        f32 wave = (f32)FUN_0044a8e8((elapsed + elapsed) - 1.0f, 0x40000000);
        D_00486E2C = fabsf(wave - 1.0f) * 255.0f;
      }
    }
  }

  if (D_00486E30 == 0 && D_00486E2C != 0.0f) {
    D_00486E2C -= 32.0f;
    if (D_00486E2C < 0.0f) {
      D_00486E2C = 0.0f;
    }
  }

  bool showLoadingText = false;
  if (IsLoadingScreenTextActive() == 0) {
    D_00486E38 = 0.0f;
  } else {
    if (D_00486E38 == 0.0f) {
      D_00486E38 = (f32)FUN_002f4de8();
    }
    f32 currentTime = (f32)FUN_002f4de8();
    if (currentTime - D_00486E38 > 2.0f) {
      showLoadingText = true;
    }
  }

  u8 colorBuf[16];
  u8 rectBuf[16];
  u8 bgColor[4];
  u8 barColor[12];

  if (showLoadingText || D_00486E2C != 0.0f) {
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
      FUN_00285258(fontStyle, 0);
      Rect_Set(24.0f, 16.0f, 456.0f, 256.0f, rectBuf);
      Font_DrawRect(rectBuf);

      if (D_00486E24 != 0.0f) {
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
      s32 lineCount = FUN_003f4308(D_00486E84, 0, colorBuf, 1);
      s32 lineHeight = FUN_003f4110();
      Font_PrintString(D_00486E84, 0, (s32)(136.0f - (f32)(lineCount * lineHeight) * 0.5f));

      menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      if (CMenuManager_GetIsMenuActive(menu) != 0 && D_00486E34 == 1) {
        CMenuManager* activeMenu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
        s32 audioState = activeMenu->m_unk4C;
        if (audioState == 0 || audioState == 3) {
          D_00486E34 = audioState;
        }
      }
      menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      FUN_003b6910(menu, 2);
    }

    if (D_00486E2C != 0.0f) {
      Font_SetJustify(4);
      Rect_Set(24.0f, 16.0f, 456.0f, 256.0f, colorBuf);
      Font_DrawRect(colorBuf);
      Font_SetStyle(0);

      u32 promptAlpha = (s32)D_00486E2C & 0xff;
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
      u64 promptStr = FUN_003fb3e0(gTextObject);
      Font_PrintString(promptStr, 0x18, 0x10);
    }
  } else {
    CMenuManager* menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
    if (CMenuManager_GetIsMenuActive(menu) != 0 && (D_00486E34 == 0 || D_00486E34 == 3)) {
      menu = reinterpret_cast<CMenuManager*>(CMenuManager_GetInstance());
      FUN_003b6910(menu, D_00486E34);
      D_00486E34 = 1;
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

  if ((s32)FUN_003703a8() == D_004FF7D0) {
    return;
  }
  D_004FF7D0 = (s32)FUN_003703a8();
  if (FUN_00108640() != 0) {
    return;
  }

  if (gTextObject == 0) {
    u64 textMemory = AllocMemory(5000);
    gTextObject = (s32)CText_Construct(textMemory);
  }
  if (FUN_003fb400(gTextObject) == 0) {
    return;
  }
  if (D_00486E24 == 0.0f && IsLoadingScreenTextActive() == 0) {
    return;
  }
  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xff) == 0) {
    return;
  }

  FUN_003dfc50();
  FUN_0019b118();
  RenderTaskFadeOverlay();
  FUN_0021f900();
  EndTaskFrame(1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021d9e0);
#endif
#ifdef NON_MATCHING
void EndTaskFrame(s64 frameMode)
{
  if (frameMode != 0) {
    s32 cameraState = (s32)FUN_00377418(&TheCamera);
    if (cameraState == 2) {
      if (D_00486E24 == 0.0f) {
        D_00486E24 = (f32)FUN_002f4de8();
      }
    } else {
      cameraState = (s32)FUN_00377418(&TheCamera);
      if (cameraState == 0) {
        D_00486E24 = 0.0f;
      } else {
        cameraState = (s32)FUN_00377418(&TheCamera);
        if (cameraState == 1 && TheCamera.m_fFLOATingFade < 240.0f) {
          D_00486E24 = 0.0f;
        }
      }
    }
  } else {
    D_00486E24 = 0.0f;
  }

  TaskNoOpCallback();
  FUN_0018f1c8(D_0051E490);
  FUN_002d7850(D_0051E490);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dad8);
#endif
#ifdef NON_MATCHING
u32 IsTaskRenderModeAvailable(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;
  return 1;
}
#else
u32 FUN_0021dba8(u64 _a0, u64 _a1)
{
  return 1;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 InitTaskRenderMode(u64 arg0, u64 arg1)
{
  (void)arg0;
  (void)arg1;
  if (FUN_002d79f0() != 0) {
    return FUN_003b99f8();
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
  return D_00486DE0;
}
#else
u32 FUN_0021dbe0(u64 _a0, u64 _a1)
{
  return D_00486DE0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
CSprite2d* LoadSplash(const char* name)
{
  if (name == NULL) {
    return &D_004FF868;
  }

  D_00486DE0 = 1;
  s32 txdSlot = CTxdStore_FindTxdSlot(D_004AC640);
  if (txdSlot == -1) {
    txdSlot = (s32)FUN_003a57c8(D_004AC640);
  }

  TxdDef* slot = NULL;
  if (txdSlot >= 0) {
    slot = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlot);
  }

  RwTexture* texture = NULL;
  if (slot->texDict != NULL) {
    texture = (RwTexture*)FUN_00346a80(slot->texDict, name);
  }

  if (texture == NULL || texture->raster == NULL) {
    DestroySplashScreen();

    TaskTempString filename;
    filename.m_nLength = 0;
    filename.m_pData = D_004CD030;
    FUN_00470d40(&filename, D_004AC648);
    FUN_00470d40(&filename, name);
    FUN_00470d40(&filename, D_004AC660);
    FUN_003a5fd8(filename.m_pData, txdSlot);

    TxdDef* loadedSlot = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlot);
    FUN_00346a00(loadedSlot->texDict);
    D_004FF868.m_pTexture = (RwTexture*)FUN_00346b80(name);
    FUN_002e5e88(&D_004FF868, 1, 1);

    if (filename.m_pData != D_004CD030) {
      HeapFree(GetMainHeap(), filename.m_pData);
    }
  }

  CMenuManager* menu = (CMenuManager*)CMenuManager_GetInstance();
  if (menu->m_unk5C != 0) {
    menu = (CMenuManager*)CMenuManager_GetInstance();
    FUN_003b7860(menu);
  }
  return &D_004FF868;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dbf0);
#endif
#ifdef NON_MATCHING
void DestroySplashScreen()
{
  D_00486DE0 = 0;
  s32 txdSlot = CTxdStore_FindTxdSlot(D_004AC640);
  if (txdSlot == -1) {
    return;
  }

  TxdDef* slot = NULL;
  if (txdSlot >= 0) {
    slot = CTxdStore_ms_pTxdPool->GetSlot<TxdDef>(txdSlot);
  }
  if (slot->texDict != NULL) {
    FUN_002e5f50(&D_004FF868, 1);
    D_004FF868.m_pTexture = NULL;
    FUN_003a5a30(txdSlot);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021de00);
#endif
#ifdef NON_MATCHING
const char* GetRandomSplashScreen()
{
  if (D_00486E4C == -1) {
    s64 index = FUN_00443bc8(GetRandomNumber(), 6);
    D_00486E4C = (s32)((u64)(index << 1) >> 0x20);
  }

  s64 choice = FUN_00443bc8(GetRandomNumber(), 2);
  s32 baseIndex = D_00486E4C * 2;
  D_00486E4C = D_00486E4C + 1;
  if (D_00486E4C == 6) {
    D_00486E4C = 0;
  }

  FormatString(D_004FF7D8, D_004AC668,
               D_00486E40[(s32)((u64)(choice << 1) >> 0x20) + baseIndex]);
  return D_004FF7D8;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021deb0);
#endif
#ifdef NON_MATCHING
const char* GetLevelSplashScreen(s32 level)
{
  (void)level;
  return D_00486E54;
}
#else
u64 FUN_0021df78(u64 _a0, u64 _a1)
{
  return (u64)D_00486E54;
}
#endif
#ifdef NON_MATCHING
void ResetLoadingScreenBar()
{
  if (D_00486E04 != 3.0f) {
    D_00486E04 = 0.0f;
  }
}
#else
void FUN_0021df88(u64 _a0, u64 _a1)
{
  if (D_00486E04 != 3.0f) {
    D_00486E04 = 0.0f;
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

  D_00488370 = 0;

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

  D_00488370 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021dfb0);
#endif
#ifdef NON_MATCHING
void SetLoadingScreenText(s32 textId)
{
  D_00486E64 = textId;
}
#else
extern "C" void FUN_0021e160(u32 param_1)
{
  D_00486E64 = param_1;
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void LoadingScreen(const char* str1, const char* str2, const char* splashScreen, s32 progressMode)
{
  (void)str2;

  CSprite2d* splash = LoadSplash(splashScreen);
  if (D_0051E4B0 != 0) {
    return;
  }

  bool isMultiGame = false;
  if (str1 != NULL) {
    isMultiGame = (StrCmp(str1, D_004AC680) == 0);
  }

  s16 fadeAlpha = isMultiGame ? 0 : 0xff;
  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, fadeAlpha) == 0) {
    return;
  }

  FUN_003dfc50();
  FUN_0019b118();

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

  u64 savedRenderState = FUN_002fa128();
  s32 rasterHeight = (s32)FUN_00370b60();
  FUN_002fa118(rasterHeight << 11);
  FUN_002f9ce8();
  RwRenderStateSet(6, 0);
  RwRenderStateSet(4, 0);
  CSprite2d_Draw(splash, &rect, &color);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(4, 1);
  FUN_002fa118(savedRenderState);

  CRect fullScreenRect;
  CRect_Init(0.0f, 0.0f, 640.0f, 448.0f, &fullScreenRect);
  rect = fullScreenRect;

  if (D_00486E64 != 0) {
    Font_SetStyle(1);
    Font_Reset();
    Font_SetJustify(2);
    if (D_00486E64 == 1) {
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      u64 text = Text_Get(gTextObject, D_004AC690);
      Font_PrintString(text, 0, 0xf0);
    } else if (D_00486E64 == 2) {
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      u64 text = Text_Get(gTextObject, D_004AC698);
      Font_PrintString(text, 0, 0x60);
    } else if (D_00486E64 == 3) {
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      u64 text = Text_Get(gTextObject, D_004AC6A0);
      Font_PrintString(text, 0, 0x60);
      if (gTextObject == 0) {
        u64 textMemory = AllocMemory(5000);
        gTextObject = CText_Construct(textMemory);
      }
      text = Text_Get(gTextObject, D_004AC6A8);
      Font_PrintString(text, 0, 0x96);
    }
  }

  if (str1 != NULL) {
    D_00486E04 += 1.0f;
    f32 progressScale;
    if (progressMode == 0) {
      if (D_00486E04 > 18.0f) {
        D_00486E04 = 18.0f;
      }
      progressScale = 0.055555556f;
    } else {
      if (D_00486E04 > 11.0f) {
        D_00486E04 = 11.0f;
      }
      progressScale = 0.09090909f;
    }
    DrawLoadingScreenBar(D_00486E04 * progressScale);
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

  FUN_003dfc50();
  FUN_0019b118();

  CRect rect;
  CRGBA color;
  CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, &rect);
  SetRGBA(&color, 0xff, 0xff, 0xff, 0xff);

  CRect backdropRect;
  CRGBA backdropColor;
  CRect_Init(0.0f, 0.0f, 480.0f, 272.0f, &backdropRect);
  SetRGBA(&backdropColor, 0, 0, 0, 0xff);
  CSprite2d_DrawRect(&backdropRect, &backdropColor, 1);
  FUN_003dffd0(splash, &rect, &color, &color, &color, &color);
  EndTaskFrame(0);

  if (ClearAndFadeTaskCamera(0, 0, 0, 0, 0, 0, 0xff) != 0) {
    EndTaskFrame(0);
    FUN_003cd8a0();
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
void FUN_0021e720(u64 _a0, u64 _a1)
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
    FUN_00284390();
    FUN_0018ee48(D_0051E490);
    FUN_0018f1c8(D_0051E490);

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
void FUN_0021e948(u64 _a0, u64 _a1)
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
  FUN_002bbca0(mainHeap);
  FUN_002bbca0(0x51f420);
  if (D_0051C790 != 0) {
    FUN_002bbca0();
  }
  FUN_003dfc50();
  D_004CD340 = 0;
  D_00486E28 = 1;
  FUN_003ba8d8();
  D_00486E28 = 0;
  if (D_0048A650 == 0) {
    FUN_002fa3d0(DMAudio);
  }
  FUN_001a6310();

  if (D_00486DDC != 0) {
    TheCamera.Fade(0.0f, 0);
    LoadSplash(GetRandomSplashScreen());
    D_0048748F = 0xff;
    TheCamera.m_bFadeToBlack = 1;
    D_00486DDC = 0;
  }

  if (TheCamera.GetScreenFadeStatus() == 2) {
    FUN_003b10c8();
    if (D_00486DF0 != 0) {
      D_0048A654 = 1;
      D_00486DF0 = 0;
      D_0048A650 = 1;
    }
  }

  if (D_0048A654 == 0) {
    if (D_00486E20 == 0 && D_00486DE4 == 0) {
      u64 menu = CMenuManager_GetInstance();
      if (CMenuManager_GetIsMenuActive(menu) == 0 && TheCamera.GetScreenFadeStatus() != 2) {
        if (D_004CD2E0 == 0 || CCullZones_CamNoRain() != 0) {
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
        FUN_0019b118();
        FUN_0018f400(D_0051E490, 2000.0f);
        FUN_0018f4a8(D_0051E490, gTimeCycle->m_fCurrentFarClip);
        RenderTaskSky();
        if (0x12bffU < 0xe6670U - (u32)FUN_00476770(D_00520F90)) {
          PreRenderTaskScene();
        }
        TaskFrameNoOp();
        if (0x12bffU < 0xe6670U - (u32)FUN_00476770(D_00520F90)) {
          TheCamera.RenderMotionBlur();
        }
        RenderTask2D();
      } else {
        FUN_002653f0();
        f32 halfFovTan = Tan(CDraw_ms_fFOV * 0.008726647f);
        FUN_001ab9e0(halfFovTan, CDraw_ms_fAspectRatio, D_0051E490, 0);
        FUN_0036ebf8(D_0051E490);
        FUN_002d7870(D_0051E490);
        FUN_0018f4a0(D_0051E490, &D_004FF858, 2);
      }
      DrawTaskFrontendMenu();
      RenderTaskFadeOverlay();
      if (D_00486DDC == 0 && D_0048A650 == 1) {
        EndTaskFrame(1);
        return 0;
      }
      D_00486E28 = 1;
      FUN_0021f900();
      D_00486E28 = 0;
      FUN_00272e78();
      D_00486E28 = 1;
      EndTaskFrame(1);
    }
    if (D_00486DDC != 0) {
      LoadSplash(GetRandomSplashScreen());
      TheCamera.Fade(0.0f, 0);
      TheCamera.m_bFadeToBlack = 1;
      D_0048748F = 0xff;
      D_00486DDC = 0;
    }
    CTimer_Update();
    TaskGameLoopNoOpCallback2();
    u32 result = 1;
    if (D_00487A48 != 0) {
      ProcessSlowMode();
      result = 1;
    }
    return result;
  } else {
    D_00486E24 = 0.0f;
    D_00486DE4 = 1;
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
  FUN_002f4858();
  FUN_003b9b60(D_004AC770);
  LoadingScreen(D_004AC788, 0, 0, 0);
  TaskGameLoopNoOpCallback1();
  FUN_003ae820();
  if (D_00489F24 != 0) {
    LoadSplash(GetLevelSplashScreen(CGame_currLevel));
  }
  CTimer_Update();
  while (true) {
    FUN_001a7d60();
    while (D_0048A654 != 1 && D_00489F24 != 1) {
      ProcessTaskFrame();
    }
    FUN_00287198();
    FUN_00285230();
    cDMAudio_ChangeMusicMode(DMAudio, 3);
    FUN_003ba350();
    CTimer_Stop();
    if (D_0048A654 != 1 && D_00489F24 != 1) {
      break;
    }
    if (D_00489F24 == 1) {
      D_0048A654 = D_00489F24;
      D_0048A650 = D_00489F24;
    }
    FUN_003ba478();
    D_0048A654 = 0;
    cDMAudio_ChangeMusicMode(DMAudio, 1);
  }
  FUN_002fa3b0(DMAudio);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_0021ed88);
#endif
#ifdef NON_MATCHING
void RenderTaskSky(u64 unused0, u64 unused1)
{
  (void)unused0;
  (void)unused1;

  FUN_0018ce80();
  RenderTaskClouds();
  FUN_00108dc8();
  FUN_0019b118();
  if (D_0048F4FC == 0) {
    FUN_004714a0();
  }
  FUN_00108f30(D_0048F4FC);
  FUN_0035d308();
  if (D_0048F4FC == 0) {
    FUN_004714a0();
  }
  FUN_001091d0(D_0048F4FC);
  FUN_0032cd20();
  FUN_0019b118();
  FUN_0023e3c0(7, 0xf0, 0xff, 1);
  FUN_0036ef38();
  FUN_0023e3c0(7, 0x10, 0xff, 0);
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
void FUN_0021efb0(u64 _a0, u64 _a1)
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

#define TASK_FRAME_BUDGET_OK() (0x12bffU < 0xe6670U - (u32)FUN_00476770(D_00520F90))

  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0012c898();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0038b850();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0035cd78();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0038b248();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_004076b0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0036b7e0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0019b118();
  FUN_0035cd98();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  if (pWorldLevel == 0) {
    FUN_00471458(0);
  }
  FUN_0023e748(pWorldLevel, 2);
  if (D_0048F4FC == 0) {
    FUN_004714a0();
  }
  FUN_00108f30(D_0048F4FC);
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0035d0d0();
  FUN_0019b118();
  FUN_0023e3c0(7, 0xf0, 0xff, 1);
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0036ef38();
  FUN_0023e3c0(7, 0x10, 0xff, 0);
  FUN_0019b118();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_003e52c8();
  FUN_0027d488();
  D_004864C8 = 0;
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_00187960();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_002bafd0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_00167650();
  FUN_00225b90();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0027c418();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_001ead88();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_00318f38();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0040e600();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_002438a0();
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  if (!TASK_FRAME_BUDGET_OK()) {
    return;
  }
  FUN_0035d560();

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
  if (D_00481CD4 != 0) {
    FUN_001676c8();
  }
  FUN_001e10e8();
  if (TheCamera.m_WideScreenOn != 0) {
    TheCamera.DrawBordersForWideScreen();
  }
  if (gGameState == 0) {
    CGameState_Alloc(0);
  }
  FUN_002804c8(gGameState);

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
  FUN_0018bbe0(MusicManager);
  if (gpEmpireHudList == 0) {
    FUN_00470cb0();
  }
  FUN_00104af8(gpEmpireHudList);
  if (TheHud == 0) {
    CHud_Alloc();
  }
  FUN_0031c628(TheHud);
  if (D_00481CD4 == 0) {
    FUN_001676c8();
  }
  FUN_00396670(D_0050AA18);
  FUN_003aee80();
  FUN_002a9708();
  FUN_0025cd98();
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
  FUN_003b53f8(menu);
  if (gpMenuPrefs == 0) {
    MenuPrefs_Initialise();
  }

  u32 fadeLevel = (u32)FUN_002af108(gpMenuPrefs);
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
void FUN_0021f900(u64 _a0, u64 _a1)
{
  if (D_00486DE0 == 0) {
    if (TheHud == 0) {
      CHud_Alloc();
    }
    FUN_0031ca80(TheHud);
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
    FUN_001ab9e0(halfFovTan, 1.7777778f, D_0051E490, (u64)param);
    return 1;
  }
  case TASK_EVENT_RENDER_MODE_CHECK:
    return IsTaskRenderModeAvailable() != 0;
  case TASK_EVENT_INIT_RENDER_MODE:
    return InitTaskRenderMode((u64)param) != 0;
  case TASK_EVENT_IDLE:
    FUN_003b99d0();
    return FUN_002d7aa0() != 0;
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
  D_00486E20 = 0;
  D_00486DE4 = 0;
}
#else
void FUN_0021fa20(u64 _a0, u64 _a1)
{
  D_00486E20 = 0;
  D_00486DE4 = 0;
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
  FUN_00263798(&stream, D_004AC7F8, 0x48);
  stream.availIn = 0x1000000;
  stream.nextIn = src;
  stream.nextOut = dst;
  stream.availOut = size;

  u64 result = FUN_00263948(&stream, 4);
  FUN_00265208(&stream);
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
    CSprite2d_ctor(&D_004FF868);
  }
}
#else
void FUN_0021fae8(s64 param_1, s64 param_2)
{
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    CSprite2d_ctor((u64)&D_004FF868);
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
void FUN_0021fb18(u64 _a0, u64 _a1)
{
  FUN_0021fae8(1,0xffff);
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
        s32 waitTime = (s32)((u64)(FUN_00443bc8(GetRandomNumber(), 3000) << 1) >> 32) + 3000;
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
            FUN_00307550(ped, pedWithGun);
        }

        if (ped->m_nPedType == PEDTYPE_COP) {
            if (pedWithGun->IsPlayer()) {
                FUN_003aac80(pedWithGun->GetWanted(), 2);
                if (ped->bKindaStayInSamePlace || ped->bCrouchWhenShooting) {
                    s32 duckTime = (s32)((u64)(FUN_00443bc8(GetRandomNumber(), 2000) << 1) >> 32) + 1000;
                    FUN_0030a150(ped, duckTime, 0);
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
            s32 waitTime = (s32)((u64)(FUN_00443bc8(GetRandomNumber(), 3000) << 1) >> 32) + 3000;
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
                s32 money = (s32)((u64)(FUN_00443bc8(GetRandomNumber(), 200) << 1) >> 32) + 100;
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
                        u16 pickupModel = *reinterpret_cast<u16*>(D_0048A040 + 0x50);
                        s32 amount = moneyPerPickup + ((s32)GetRandomNumber() & 7);
                        CVectorPad pickupPos;
                        pickupPos.x = pickupX;
                        pickupPos.y = pickupY;
                        pickupPos.z = groundZ + 0.5f;
                        pickupPos.pad = ped->m_matrix.pos.z;
                        FUN_001ddb38(&pickupPos, pickupModel, 8, amount, 0, 0, 0);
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
        FUN_0030a520(ped, attacker);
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
        s32 duckTime = (s32)((u64)(FUN_00443bc8(GetRandomNumber(), 2000) << 1) >> 32) + 1000;
        FUN_0030a150(ped, duckTime, 0);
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
            FUN_00307550(ped, attacker);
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
        D_004FF880 = 0;
        D_004FF884 = 0;
        D_004FF88C = 0;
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
void FUN_002206d0(u64 _a0, u64 _a1)
{
  FUN_002206a0(1,0xffff);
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
extern "C" void FUN_002206f0(u64 _a0, u64 _a1)
{
  FUN_00220c68(_a0);
  return;
}
#endif
#ifdef NON_MATCHING
void FileClose(s32 fileId)
{
    CFileMgr_CloseIndexedFile(fileId);
}
#else
void FUN_00220710(s32 _a0, u64 _a1)
{
  FUN_00220dc0(_a0);
  return;
}
#endif
#ifdef NON_MATCHING
void FileSeek(s32 fileId, s32 offset, s32 whence)
{
    CFileMgr_SeekIndexedFile(fileId, offset, whence);
}
#else
void FUN_00220730(s32 _a0, s32 _a1, s32 _a2)
{
  FUN_00220df0(_a0, _a1, _a2);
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
void FUN_00220750(s32 _a0, u64 _a1)
{
  FUN_00220e88(_a0);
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
    MemCpy(D_004FF890, dstBytes + size, alignedSize - size);
  }
  FUN_00220ec8(fileId, reinterpret_cast<u64>(dst), static_cast<s32>(size), 0, 5);
  while (CdStreamGetStatus(5) != 0) {
    UpdateLoadingScreenFrame();
    FUN_00468318(1000);
  }
  if (alignedSize != size) {
    MemCpy(dstBytes + size, D_004FF890, alignedSize - size);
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
  *outResult = request->m_nResult;
  if (request != NULL) {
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
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00220fa8(D_00490158);
}
#else
void FUN_00220890(u64 _a0, u64 _a1)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00220fa8(D_00490158);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CFileMgr_CancelReadRequest(s32 requestHandle)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00221278(D_00490158, requestHandle);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002208d0);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_PollReadRequest(s32 requestHandle, u32* outSize)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  return FUN_002212e0(D_00490158, requestHandle, reinterpret_cast<s64>(outSize));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220918);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_WaitReadRequest(s32 requestHandle)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  return FUN_00221368(D_00490158, requestHandle);
}
#else
void FUN_00220970(u64 param_1)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_00221368(D_00490158,param_1);
  return;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void CFileMgr_BuildDiscIndex()
{
  FUN_0044ed60(0);
  IndexDiscDirectoryRecursive(D_004ACEF8);
}
#else
void FUN_002209b8(u64 _a0, u64 _a1)
{
  FUN_0044ed60(0);
  FUN_002209f0((u64)&D_004ACEF8);
  return;
}
#endif
#ifdef NON_MATCHING
u8 IsLoadingScreenTextActive()
{
  return D_00486E80 != 0;
}
#else
u8 FUN_002209e0(u64 _a0, u64 _a1)
{
  return D_00486E80 != 0;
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
  s32 dirHandle = static_cast<s32>(FUN_0046c7b8(path));
  if (dirHandle < 0) {
    return;
  }

  char fullPath[0x100];
  PS2DirEntry entry;
  PS2CdFileInfo fileInfo;

  while (FUN_0046c9e8(dirHandle, &entry) != 0) {
    u32 mode = entry.d_stat.st_mode & 0xF000;
    StrCpy(fullPath, path);
    FUN_0045d14c(fullPath, D_004ACF00);
    FUN_0045d14c(fullPath, entry.d_name);

    if (mode == 0x2000) {
      char* name = D_004FF8A8 + D_00486E88;
      StrCpy(name, fullPath + 7);
      FUN_0044e480(&fileInfo, name);

      DiscIndexEntry* entries = reinterpret_cast<DiscIndexEntry*>(D_005038A8);
      s32 index = D_00486E8C;
      entries[index].m_pName = name;
      entries[index].m_nLsn = fileInfo.m_nLsn;
      D_005038B4[index * 4] = fileInfo.m_nSize;

      D_00486E88 += static_cast<s32>(StrLen(name)) + 1;
      D_00486E8C = index + 1;
    }

    if (mode == 0x1000 && StrCmp(entry.d_name, D_004ACF08) != 0 &&
        StrCmp(entry.d_name, D_004ACF10) != 0) {
      IndexDiscDirectoryRecursive(fullPath);
    }
  }

  FUN_0046c880(dirHandle);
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

  while (*inPath != '\0') {
    char c = *inPath++;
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

  if (FUN_00462178(outPath, D_004ACF18) != 0) {
    outPath[7] = '\0';
    FUN_0045d14c(outPath, outPath + 0xF);
  }
  if (FUN_00462178(inPath, D_004ACF28) == 0) {
    FUN_0045d14c(outPath, D_004ACF28);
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
  while (index < D_00486E8C &&
         StrCmp(reinterpret_cast<DiscIndexEntry*>(D_005038A8)[index].m_pName, resolvedPath + 7) != 0) {
    index++;
  }
  if (index == D_00486E8C) {
    return 0;
  }

  if (D_00486E94 == -1) {
    ZeroMemory(reinterpret_cast<u32>(D_005058A8), 0, sizeof(DiscFileEntry) * 0x20);
  }

  DiscFileEntry* files = reinterpret_cast<DiscFileEntry*>(D_005058A8);
  DiscIndexEntry* entries = reinterpret_cast<DiscIndexEntry*>(D_005038A8);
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
  D_00486E94++;
  file.m_nId = D_00486E94;
  D_00486E90++;
  file.m_nPos = 0;
  return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220c68);
#endif
#ifdef NON_MATCHING
u64 CFileMgr_CloseIndexedFile(s32 fileId)
{
  DiscFileEntry* files = reinterpret_cast<DiscFileEntry*>(D_005058A8);
  D_00486E90--;
  files[fileId].m_pName = 0;
  return 0;
}
#else
u64 FUN_00220dc0(s32 param_1)
{
  D_00486E90 = D_00486E90 + -1;
  *(u32 *)((u8*)D_005058A8 + param_1 * 0x14) = 0;
  return 0;
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 CFileMgr_SeekIndexedFile(s32 fileId, s32 offset, s32 whence)
{
  DiscFileEntry* files = reinterpret_cast<DiscFileEntry*>(D_005058A8);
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
  return reinterpret_cast<DiscFileEntry*>(D_005058A8)[fileId].m_nSize;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220e88);
#endif
#ifdef NON_MATCHING
u32 CFileMgr_GetIndexedFilePos(s32 fileId)
{
  return reinterpret_cast<DiscFileEntry*>(D_005058A8)[fileId].m_nPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00220ea8);
#endif
#ifdef NON_MATCHING
s32 CFileMgr_ReadIndexedFile(s32 fileId, u64 dst, s32 size, u64 callback, u64 queueType)
{
  DiscFileEntry* file = &reinterpret_cast<DiscFileEntry*>(D_005058A8)[fileId];

  s32 pos = static_cast<s32>(file->m_nPos);
  s32 sectorOffset = pos;
  if (pos < 0) {
    sectorOffset = pos + 0x7FF;
  }
  sectorOffset >>= 11;

  D_004FF8A0 = static_cast<s32>((static_cast<u32>(size) + 0x7FFU) & 0xFFFFF800U);
  CdStreamRead(static_cast<u32>(queueType), dst,
               file->m_nLsn + static_cast<u32>(sectorOffset),
               -static_cast<s64>(size));

  s32 newPos = static_cast<s32>(file->m_nPos) + size;
  D_00486E98++;
  if (newPos < 0) {
    newPos = 0;
  }
  s32 result = D_00486E98;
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
      FUN_002bcf88(gStreamingHeap, next->m_nBuffer, 0);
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
  manager->m_pVtable = &D_00490160;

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
void FUN_00221278(s32 param_1, s32 param_2)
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
    FUN_00468318(1000);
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
    if (D_00490158 == 0) {
      FUN_00477300();
    }
    FileReadRequest* request = reinterpret_cast<FileReadRequest*>(
        CFileMgr_SubmitReadRequest(D_00490158, fileId, static_cast<u32>(buffer),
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

  FUN_003cba28();
  if (waitForCompletion != 0) {
    while (CFileMgr_ProcessReadQueue(reinterpret_cast<u64>(manager)) != 0) {
      FUN_003cba28();
      UpdateLoadingScreenFrame();
      FUN_00468318(1000);
    }
  }
  FUN_003cba28();
  FUN_003cd8a0();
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
void FUN_00221540(u64 _a0, u64 _a1)
{
  return;
}
#endif
#ifdef NON_MATCHING
void CFileMgr_WaitForReadRequests(u64 doProcess, u64 waitForCompletion)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  CFileMgr_ProcessReadRequests(reinterpret_cast<FileRequestManager*>(D_00490158),
                               static_cast<s32>(doProcess),
                               static_cast<s32>(waitForCompletion));
}
#else
void FUN_00221548(u64 param_1, u64 param_2)
{
  if (D_00490158 == 0) {
    FUN_00477300();
  }
  FUN_002214b8(D_00490158,param_1,param_2);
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
      DPRINT(D_004ACF70);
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

  D_00486E80 = static_cast<s32>(errorCode);
  D_00486E84 = errorText;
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
  CdStreamHandleError(static_cast<u32>(D_00505BC4));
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
  self->m_pVtable = &D_00490180;
  self->m_message.m_pData = D_004CD030;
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
    if (D_0048FB70 == NULL) {
      FUN_00473b68();
    }
    TaskTempString separator;
    TaskTempString line;
    FUN_0046f8c0(&separator, D_004ACFE0, StrLen(D_004ACFE0));
    FUN_00474188(&line, name, StrLen(name), separator.m_pData, separator.m_nLength);
    FUN_00477490(&D_0048FB70->m_message, &line);
    if (line.m_pData != D_004CD030) {
      HeapFree(GetMainHeap(), line.m_pData);
    }
    if (separator.m_pData != D_004CD030) {
      HeapFree(GetMainHeap(), separator.m_pData);
    }
  }
  if (D_0048FB70 == NULL) {
    FUN_00473b68();
  }
  TaskTempString lineEnd;
  TaskTempString line;
  FUN_0046f8c0(&lineEnd, D_004ACFE8, StrLen(D_004ACFE8));
  FUN_00474188(&line, message, StrLen(message), lineEnd.m_pData, lineEnd.m_nLength);
  FUN_00477490(&D_0048FB70->m_message, &line);
  if (line.m_pData != D_004CD030) {
    HeapFree(GetMainHeap(), line.m_pData);
  }
  if (lineEnd.m_pData != D_004CD030) {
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
    if (D_0048FB70 == NULL) {
      FUN_00473b68();
    }
    const char* errorMessage = FUN_00109c38(D_0048FB70->m_pLuaState, -1);
    if (errorMessage == NULL) {
      errorMessage = D_004ACFF0;
    }
    LuaTaskError_Append(D_004AD008, errorMessage);
    if (D_0048FB70 == NULL) {
      FUN_00473b68();
    }
    FUN_00109788(D_0048FB70->m_pLuaState, -2);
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
  s64 status = FUN_0019b0a0(self->m_pLuaState, code->m_pData);
  LuaTaskError_CheckStatus(status);
}
#else
extern "C" {
s64 FUN_00221bb0(s64 param_1);
void FUN_00221c50(s32 param_1, s32 param_2)
{
  u64 uVar1;
  
  uVar1 = FUN_0019b0a0(*(u32 *)(param_1 + 0x14),*(u32 *)(param_2 + 4));
  FUN_00221bb0(uVar1);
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
    ls->t.token = FUN_002f3058(ls, &ls->t.seminfo);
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
  ls->lookahead.token = FUN_002f3058(ls, &ls->lookahead.seminfo);
}
#else
extern "C" {
void FUN_00221ce8(u8 * param_1)
{
  *(u32 *)(param_1 + 0x14) = FUN_002f3058(param_1, param_1 + 0x18);
}
}
#endif
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void error_expected(LexState* ls, s32 token)
{
  luaX_syntaxerror(ls, luaO_pushfstring(ls->L, D_004AD090,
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
extern "C" u8 FUN_00221d68(u8 * param_1, s32 param_2)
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
      luaX_syntaxerror(ls, luaO_pushfstring(ls->L, D_004AD0A0,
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
    luaX_syntaxerror(ls, D_004AD0D0);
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
extern "C" void FUN_00221ee8(u32 * param_1, u32 param_2, u32 param_3)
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
  s32 index = (s32)FUN_003b31b0(ls->fs, s);
  init_exp(e, VK, index);
}
#else
void FUN_00221f00(s32 param_1, u32 * param_2, u64 param_3)
{
  u32 ret = FUN_003b31b0(*(u32 *)(param_1 + 0x1C), param_3);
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
                  LocVar, MAX_INT, D_004AD0E0);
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
  FUN_002f1e98(ls, fs->nactvar + n + 1, MAXVARS, D_004AD0E8);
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
  TString* ts = reinterpret_cast<TString*>(FUN_002bf408(ls->L, name, StrLen(name)));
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
  FUN_002f1e98(fs->ls, f->nups + 1, MAXUPVALUES, D_004AD0F8);
  luaM_growvector(fs->L, f->upvalues, f->nups, f->sizeupvalues,
                  TString*, MAX_INT, D_004AD0E0);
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
void FUN_002223a0(s32 param_1, s32 param_2)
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
          var->info = (s32)FUN_003b31b0(fs, name);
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
  luaX_checklimit(ls, fs->nactvar, MAXPARAMS, D_004AD108);
  fs->f->numparams = (lu_byte)fs->nactvar;
  fs->f->is_vararg = (lu_byte)dots;
  if (dots != 0) {
    create_local(ls, D_004AD118);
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
void FUN_00222670(s32 param_1, u32 * param_2, u32 param_3)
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
                  MAXARG_Bx, D_004AD120);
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
void FUN_00222838(s32 param_1, s32 *param_2)
{
  u32 state = (u32)FUN_003a6a80(*(u32 *)(param_1 + 0x20));
  param_2[0] = (s32)state;
  s32 p = *(s32 *)(param_1 + 0x1C);
  param_2[3] = param_1;
  param_2[2] = p;
  param_2[4] = *(s32 *)(param_1 + 0x20);
  *(s32 **)(param_1 + 0x1C) = param_2;
  param_2[8] = -1;
  param_2[6] = 0;
  param_2[7] = 0;
  param_2[9] = 0;
  param_2[10] = 0;
  param_2[1] = (s32)FUN_00242da8(*(u32 *)(param_1 + 0x20), 0, 0);
  param_2[5] = 0;
  param_2[11] = 0;
  param_2[12] = 0;
  param_2[13] = 0;
  *(u8 *)(state + 0x47) = 2;
  *(u32 *)(state + 0x20) = *(u32 *)(param_1 + 0x2C);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222838);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002228e0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  u8 *desc = *(u8 **)(state + 0x1c);
  u32 alloc = *(u32 *)(state + 0x20);
  s32 *info = *(s32 **)desc;
  removevars(reinterpret_cast<LexState*>(param_1), 0);
  FUN_003b43b0(desc, 0x1b, 0, 1, 0);
  *(u32 *)((u8 *)info + 0x0c) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x0c),
      (s64)*(s32 *)((u8 *)info + 0x2c) << 3,
      (s64)*(s32 *)(desc + 0x18) << 3);
  *(s32 *)((u8 *)info + 0x2c) = *(s32 *)(desc + 0x18);
  *(u32 *)((u8 *)info + 0x14) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x14),
      (s64)*(s32 *)((u8 *)info + 0x30) << 2,
      (s64)*(s32 *)(desc + 0x18) << 2);
  *(s32 *)((u8 *)info + 0x30) = *(s32 *)(desc + 0x18);
  *(u32 *)((u8 *)info + 0x08) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x08),
      (s64)*(s32 *)((u8 *)info + 0x28) << 3,
      (s64)*(s32 *)(desc + 0x28) << 3);
  *(s32 *)((u8 *)info + 0x28) = *(s32 *)(desc + 0x28);
  *(u32 *)((u8 *)info + 0x10) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x10),
      (s64)*(s32 *)((u8 *)info + 0x34) << 2,
      (s64)*(s32 *)(desc + 0x2c) << 2);
  *(s32 *)((u8 *)info + 0x34) = *(s32 *)(desc + 0x2c);
  *(u32 *)((u8 *)info + 0x18) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x18),
      (s64)*(s32 *)((u8 *)info + 0x38) * 12,
      (s64)*(s32 *)(desc + 0x30) * 12);
  *(s32 *)((u8 *)info + 0x38) = *(s32 *)(desc + 0x30);
  *(u32 *)((u8 *)info + 0x1c) = (u32)FUN_003906e0(
      alloc, *(u32 *)((u8 *)info + 0x1c),
      (s64)*(s32 *)((u8 *)info + 0x24) << 2,
      (s64)*(u8 *)((u8 *)info + 0x44) << 2);
  *(u32 *)((u8 *)info + 0x24) = *(u8 *)((u8 *)info + 0x44);
  *(u32 *)(state + 0x1c) = *(u32 *)(desc + 0x08);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002228e0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00222a70(u64 param_1, u64 param_2, u32 param_3)
{
  u8 state[0x40];
  u8 nested[0x178];
  *(u32 *)(state + 0x28) = param_3;
  *(u32 *)(state + 0x30) = 0;
  u64 hash = StrLen(*(u32 *)((u8 *)param_2 + 0x10));
  hash = FUN_002bf408((s32)param_1, *(u32 *)((u8 *)param_2 + 0x10), hash);
  FUN_002f2160((s32)param_1, (u64)state, param_2, hash);
  FUN_00222838((s32)state, (s32 *)nested);
  luaX_next(reinterpret_cast<LexState*>(state));
  FUN_00224ce0((u64)state);
  if (*(s32 *)(state + 0xC) != 0x120) {
    FUN_002f1f90((u64)state, D_004AD138);
  }
  FUN_002228e0((u64)state);
  return *(u32 *)nested;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222a70);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222b18(u64 param_1, u64 param_2)
{
  u32 node = *(u32 *)((s32)param_1 + 0x1c);
  u32 buf[8];
  FUN_003b3788(node);
  luaX_next(reinterpret_cast<LexState*>(param_1));
  checkname(reinterpret_cast<LexState*>(param_1), reinterpret_cast<expdesc*>(buf));
  FUN_003b3e08(node, param_2, (u64)buf);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222b18);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222b80(u64 param_1, u64 param_2)
{
  luaX_next(reinterpret_cast<LexState*>(param_1));
  FUN_00223ad0(param_1, param_2);
  FUN_003b3808(*(u32 *)((u8 *)param_1 + 0x1C), param_2);
  check(reinterpret_cast<LexState*>(param_1), 0x5D);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222b80);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222bd8(u64 param_1, s32 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  u32 saved = *(u32 *)(node + 0x24);
  u32 bufA[8];
  u32 bufB[8];
  if (*(s32 *)(state + 0xc) == 0x116) {
    FUN_002f1e98(param_1, *(u32 *)(param_2 + 0x18), 0x7ffffffd, D_004AD148);
    *(s32 *)(param_2 + 0x18) = *(s32 *)(param_2 + 0x18) + 1;
    checkname(reinterpret_cast<LexState*>(param_1), reinterpret_cast<expdesc*>(bufA));
  } else {
    FUN_00222b80(param_1, (u64)bufA);
  }
  check(reinterpret_cast<LexState*>(param_1), 0x3d);
  FUN_003b3848(node, bufA);
  FUN_00223ad0(param_1, (u64)bufB);
  s32 field = *(s32 *)(param_2 + 0x14);
  u64 a = FUN_003b3848(node, bufA);
  u64 b = FUN_003b3848(node, bufB);
  FUN_003b43b0(node, 9, *(u32 *)(field + 4), a, b);
  *(u32 *)(node + 0x24) = saved;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222bd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222cd8(u64 param_1, s32 *param_2)
{
  if (param_2[0] != 0) {
    FUN_003b3728(param_1, param_2);
    param_2[0] = 0;
    if (param_2[8] == 0x20) {
      s32 *ptr = *(s32 **)((u8 *)param_2 + 0x14);
      FUN_003b43f0(param_1, 0x1f, ptr[1], param_2[7] - 1);
      param_2[8] = 0;
      *(u32 *)((u8 *)param_1 + 0x24) = ptr[1] + 1;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222cd8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222d58(u64 param_1, u64 param_2)
{
  u8 *entry = (u8 *)param_2;
  if (*(u32 *)(entry + 0x20) == 0) {
    return;
  }
  u8 *ptr;
  if (*(u32 *)entry == 0xC) {
    FUN_003b3248(param_1, entry, -1);
    ptr = *(u8 **)(entry + 0x14);
    FUN_003b43f0(param_1, 0x20, *(u32 *)(ptr + 4), *(u32 *)(entry + 0x1c) - 1);
  } else {
    if (*(u32 *)entry != 0) {
      FUN_003b3728(param_1, entry);
    }
    ptr = *(u8 **)(entry + 0x14);
    FUN_003b43f0(param_1, 0x1F, *(u32 *)(ptr + 4), *(u32 *)(entry + 0x1c) - 1);
  }
  *(u32 *)((u8 *)param_1 + 0x24) = *(u32 *)(ptr + 4) + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222d58);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222e08(u64 param_1, s32 param_2)
{
  FUN_00223ad0(param_1, (u64)(s64)param_2);
  FUN_002f1e98(param_1, *(u32 *)(param_2 + 0x1c), 0x3ffff, D_004AD148);
  *(u32 *)(param_2 + 0x1c) += 1;
  *(u32 *)(param_2 + 0x20) += 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222e08);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00222e70(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  u32 savedOpcode = *(u32 *)(state + 4);
  u32 reg = (u32)FUN_003b43b0(node, 10, 0, 0, 0);
  u32 buf[9];
  init_exp(reinterpret_cast<expdesc*>(param_2), static_cast<expkind>(10), (s32)reg);
  init_exp(reinterpret_cast<expdesc*>(buf), static_cast<expkind>(0), 0);
  buf[5] = (u32)param_2;
  buf[6] = 0;
  buf[7] = 0;
  buf[8] = 0;
  FUN_003b3728(*(u32 *)(state + 0x1c), param_2);
  check(reinterpret_cast<LexState*>(param_1), 0x7b);
  do {
    testnext(reinterpret_cast<LexState*>(state), 0x3b);
    if (*(s32 *)(state + 0x0c) == 0x7d) {
      break;
    }
    FUN_00222cd8((u64)node, (s32 *)buf);
    s32 opcode = *(s32 *)(state + 0x0c);
    if (opcode == 0x5b) {
      FUN_00222bd8(param_1, (s32)buf);
    } else if (opcode == 0x116) {
      luaX_lookahead(reinterpret_cast<LexState*>(state));
      if (*(s32 *)(state + 0x14) == 0x3d) {
        FUN_00222bd8(param_1, (s32)buf);
      } else {
        FUN_00222e08(param_1, (s32)buf);
      }
    } else {
      FUN_00222e08(param_1, (s32)buf);
    }
  } while (testnext(reinterpret_cast<LexState*>(state), 0x2c) != 0 || testnext(reinterpret_cast<LexState*>(state), 0x3b) != 0);
  check_match(reinterpret_cast<LexState*>(param_1), 0x7d, 0x7b, (s32)savedOpcode);
  FUN_00222d58((u64)node, (u64)buf);
  u64 fieldA = FUN_001a9a20(buf[7]);
  u8 *table = (u8 *)*(u32 *)(*(u32 *)node + 0x0c);
  u64 *record = (u64 *)(table + reg * 8);
  *record = (*record & 0xffffffffff007fffULL) | ((fieldA & 0x1ffULL) << 15);
  u32 fieldB = (u32)FUN_001a9a58(buf[6]) + 1;
  table = (u8 *)*(u32 *)(*(u32 *)node + 0x0c);
  record = (u64 *)(table + reg * 8);
  *record = (*record & 0xffffffffffff803fULL) | ((u64)(fieldB & 0x1ffU) << 6);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00222e70);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223080(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 count = 0;
  s32 flag = 0;
  if (*(s32 *)(state + 0xC) != 0x29) {
    do {
      s32 opcode = *(s32 *)(state + 0xC);
      if (opcode == 0x116) {
        u32 value = reinterpret_cast<u32>(str_checkname(reinterpret_cast<LexState*>(param_1)));
        new_localvar(reinterpret_cast<LexState*>(param_1), reinterpret_cast<TString*>(value), count);
        ++count;
      } else if (opcode == 0x118) {
        flag = 1;
        luaX_next(reinterpret_cast<LexState*>(state));
      } else {
        FUN_002f1f90(param_1, D_004AD160);
      }
      if (flag != 0) {
        break;
      }
    } while (testnext(reinterpret_cast<LexState*>(state), 0x2C) != 0);
  }
  code_params(reinterpret_cast<LexState*>(param_1), count, flag);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223080);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223168(u64 param_1, u64 param_2, s64 param_3, u64 param_4)
{
  u32 buf[0x178];
  FUN_00222838((s32)param_1, (s32 *)buf);
  *(u32 *)(*(u32 *)buf + 0x3C) = (u32)param_4;
  check(reinterpret_cast<LexState*>(param_1), 0x28);
  if (param_3 != 0) {
    create_local(reinterpret_cast<LexState*>(param_1),
                 reinterpret_cast<const char*>(D_004AD180));
  }
  FUN_00223080(param_1);
  check(reinterpret_cast<LexState*>(param_1), 0x29);
  FUN_00224ce0(param_1);
  check_match(reinterpret_cast<LexState*>(param_1), 0x106, 0x109, (s32)param_4);
  FUN_002228e0(param_1);
  pushclosure(reinterpret_cast<LexState*>(param_1),
              reinterpret_cast<FuncState*>(buf),
              reinterpret_cast<expdesc*>(param_2));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223168);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 FUN_00223228(u64 param_1, u64 param_2)
{
  s32 count = 1;
  FUN_00223ad0(param_1, param_2);
  while (testnext(reinterpret_cast<LexState*>(param_1), 0x2c) != 0) {
    ++count;
    FUN_003b3728(*(u32 *)((u8 *)param_1 + 0x1c), param_2);
    FUN_00223ad0(param_1, param_2);
  }
  return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223228);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_0022329C);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002232a0(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  s32 opcode = *(s32 *)(state + 0x0c);
  u32 node = *(u32 *)(state + 0x1c);
  s32 savedOpcode = *(s32 *)(state + 4);
  u32 buf[8];
  if (opcode == 0x7b) {
    FUN_00222e70(param_1, (u64)buf);
  } else if (opcode == 0x28) {
    if (savedOpcode != *(s32 *)(state + 8)) {
      FUN_002f1f90(param_1, D_004AD188);
    }
    luaX_next(reinterpret_cast<LexState*>(state));
    if (*(s32 *)(state + 0x0c) == 0x29) {
      buf[0] = 0;
    } else {
      FUN_00223228(param_1, (u64)buf);
      FUN_003b3248(node, buf, -1);
    }
    check_match(reinterpret_cast<LexState*>(param_1), 0x29, 0x28, savedOpcode);
  } else if (opcode == 0x11f) {
    codestring(reinterpret_cast<LexState*>(param_1), reinterpret_cast<expdesc*>(buf), reinterpret_cast<TString*>(*(u32 *)(state + 0x10)));
    luaX_next(reinterpret_cast<LexState*>(state));
  } else {
    FUN_002f1f90(param_1, D_004AD1C0);
    return;
  }
  s32 regIndex = *(s32 *)((u8 *)param_2 + 4);
  s32 delta;
  if (buf[0] == 0x0c) {
    delta = -1;
  } else {
    s32 current;
    if (buf[0] == 0) {
      current = *(s32 *)(node + 0x24);
    } else {
      FUN_003b3728(node, buf);
      current = *(s32 *)(node + 0x24);
    }
    delta = (current - 1) - regIndex;
  }
  u64 reg = FUN_003b43b0(node, 0x19, regIndex, delta + 1, 2);
  init_exp(reinterpret_cast<expdesc*>(param_2), static_cast<expkind>(0x0c), (s32)reg);
  FUN_003b4298(node, savedOpcode);
  *(s32 *)(node + 0x24) = regIndex + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002232a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223440(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  s32 opcode = *(s32 *)(state + 0xC);
  if (opcode == 0x28) {
    u32 saved = *(u32 *)(state + 4);
    luaX_next(reinterpret_cast<LexState*>(state));
    FUN_00223ad0(param_1, param_2);
    check_match(reinterpret_cast<LexState*>(param_1), 0x29, 0x28, (s32)saved);
    FUN_003b32d0(*(u32 *)(state + 0x1c), param_2);
  } else if (opcode == 0x116) {
    singlevar(reinterpret_cast<LexState*>(param_1),
              reinterpret_cast<expdesc*>(param_2), 1);
  } else {
    FUN_002f1f90(param_1, D_004AD1E0);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223440);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002234f8(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u32 node = *(u32 *)(state + 0x1c);
  u32 buf[8];
  FUN_00223440(param_1, param_2);
  while (true) {
    s32 opcode = *(s32 *)(state + 0xc);
    if (opcode == 0x3a) {
      luaX_next(reinterpret_cast<LexState*>(state));
      checkname(reinterpret_cast<LexState*>(param_1), reinterpret_cast<expdesc*>(buf));
      FUN_003b3a10(node, param_2, (u64)buf);
      FUN_002232a0(param_1, param_2);
    } else if (opcode == 0x28 || opcode == 0x7b || opcode == 0x11f) {
      FUN_003b3728(node, param_2);
      FUN_002232a0(param_1, param_2);
    } else if (opcode == 0x2e) {
      FUN_00222b18(param_1, param_2);
    } else if (opcode == 0x5b) {
      FUN_003b3788(node, param_2);
      FUN_00222b80(param_1, (u64)buf);
      FUN_003b3e08(node, param_2, (u64)buf);
    } else {
      return;
    }
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002234f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223660(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  s32 opcode = *(s32 *)(state + 0xc);
  if (opcode == 0x7b) {
    FUN_00222e70(param_1, param_2);
    return;
  }
  if (opcode == 0x109) {
    luaX_next(reinterpret_cast<LexState*>(state));
    FUN_00223168(param_1, param_2, 0, *(u32 *)(state + 4));
    return;
  }
  if (opcode == 0x11f) {
    codestring(reinterpret_cast<LexState*>(param_1), reinterpret_cast<expdesc*>(param_2), reinterpret_cast<TString*>(*(u32 *)(state + 0x10)));
  } else {
    u32 kind;
    u32 value = 0;
    if (opcode == 0x10d) {
      kind = 1;
    } else if (opcode == 0x107) {
      kind = 3;
    } else if (opcode == 0x113) {
      kind = 2;
    } else if (opcode == 0x11e) {
      kind = 4;
      value = (u32)FUN_003b31e0(*(f32 *)(state + 0x10), *(u32 *)(state + 0x1c));
    } else {
      FUN_002234f8(param_1, param_2);
      return;
    }
    init_exp(reinterpret_cast<expdesc*>(param_2), static_cast<expkind>(kind), (s32)value);
  }
  luaX_next(reinterpret_cast<LexState*>(state));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223660);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (branch/scheduling diff only)
u32 FUN_002237b8(s32 param_1)
{
  switch (param_1) {
    case 0x2D:
      return 0;
    case 0x10E:
      return 1;
    default:
      return 2;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002237b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_002237e8(s32 param_1)
{
  switch (param_1) {
    case 0x101: return 0xc;
    case 0x2f: return 3;
    case 0x2b: return 0;
    case 0x2a: return 2;
    case 0x2d: return 1;
    case 0x3e: return 0xa;
    case 0x3c: return 8;
    case 0x5e: return 4;
    case 0x11a: return 0xb;
    case 0x117: return 5;
    case 0x10f: return 0xd;
    case 0x119: return 7;
    case 0x11b: return 9;
    case 0x11c: return 6;
    case 0x11d: return 6;
    default: return 0xe;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002237e8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_00223950(u64 param_1, u64 param_2, s64 param_3)
{
  u8 *state = (u8 *)param_1;
  u8 *table = (u8 *)D_004AD300;
  u32 buf[8];
  s32 count = *(s32 *)(state + 0x30) + 1;
  *(s32 *)(state + 0x30) = count;
  if (count >= 0xc9) {
    FUN_002f1f90(param_1, D_004AD1F8);
  }
  u32 kind = FUN_002237b8(*(s32 *)(state + 0xc));
  if (kind == 2) {
    FUN_00223660(param_1, param_2);
  } else {
    luaX_next(reinterpret_cast<LexState*>(state));
    FUN_00223950(param_1, param_2, 8);
    FUN_003b3e40(*(u32 *)(state + 0x1c), kind, param_2);
  }
  s64 result = (s64)FUN_002237e8(*(s32 *)(state + 0xc));
  if (result != 0xe) {
    u32 limit = table[result * 2];
    while (param_3 < (s64)limit) {
      luaX_next(reinterpret_cast<LexState*>(state));
      FUN_003b3f08(*(u32 *)(state + 0x1c), (u64)result, param_2);
      s64 next = FUN_00223950(param_1, (u64)buf, (s64)table[result * 2 + 1]);
      FUN_003b4058(*(u32 *)(state + 0x1c), (u64)result, param_2, (u64)buf);
      result = next;
      if (result == 0xe) {
        break;
      }
      limit = table[result * 2];
    }
  }
  *(s32 *)(state + 0x30) = *(s32 *)(state + 0x30) - 1;
  return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223950);
#endif
void FUN_00223ad0(u64 param_1, u64 param_2)
{
  FUN_00223950(param_1, param_2, -1);
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00223af0(s32 param_1)
{
  if (param_1 == 0x114 || param_1 == 0x120) {
    return 1;
  }
  return (u32)(param_1 >= 0x104 && param_1 < 0x107);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223af0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223b40(u64 param_1)
{
  u32 buf[8];
  s32 node = *(s32 *)((u8 *)param_1 + 0x1C);
  enterblock(reinterpret_cast<FuncState*>(node),
             reinterpret_cast<BlockCnt*>(buf), 0);
  FUN_00224ce0(param_1);
  leaveblock(reinterpret_cast<FuncState*>(node));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223b40);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223b90(s32 param_1, u32 *param_2, s32 param_3)
{
  u8 *p = *(u8 **)(param_1 + 0x1C);
  u32 newValue = *(u32 *)(p + 0x24);
  bool found = false;
  while (param_2 != NULL) {
    if (param_2[1] == 8) {
      if (param_2[2] == *(u32 *)(param_3 + 4)) {
        param_2[2] = newValue;
        found = true;
      }
      if (param_2[3] == *(u32 *)(param_3 + 4)) {
        param_2[3] = newValue;
        found = true;
      }
    }
    param_2 = (u32 *)*param_2;
  }
  if (found) {
    FUN_003b43b0((s32)p, 0, *(u32 *)(p + 0x24), *(u32 *)(param_3 + 4), 0);
    FUN_003b3008(p, 1);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223b90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223c38(u64 param_1, u64 param_2, s64 param_3)
{
  u8 *state = (u8 *)param_1;
  s32 *nodeInfo = (s32 *)param_2;
  if ((u32)(nodeInfo[1] - 5) > 3) {
    FUN_002f1f90(param_1, D_004AD210);
  }
  if (testnext(reinterpret_cast<LexState*>(state), 0x2c) != 0) {
    u32 combined[9];
    combined[0] = (u32)param_2;
    FUN_002234f8(param_1, (u64)&combined[1]);
    if (combined[1] == 5) {
      FUN_00223b90((s32)param_1, (u32 *)param_2, (s32)&combined[1]);
    }
    FUN_00223c38(param_1, (u64)combined, param_3 + 1);
  } else {
    u32 buf[8];
    check(reinterpret_cast<LexState*>(param_1), 0x3d);
    s64 count = FUN_00223228(param_1, (u64)buf);
    if (count == param_3) {
      FUN_003b3248(*(u32 *)(state + 0x1c), buf, 1);
      FUN_003b38f0(*(u32 *)(state + 0x1c), param_2 + 4, (u64)buf);
      return;
    }
    adjust_assign(reinterpret_cast<LexState*>(param_1),
                  (s32)param_3, (s32)count, reinterpret_cast<expdesc*>(buf));
    if (param_3 < count) {
      u32 node = *(u32 *)(state + 0x1c);
      *(u32 *)(node + 0x24) = *(u32 *)(node + 0x24) - (u32)(count - param_3);
    }
  }
  u32 node = *(u32 *)(state + 0x1c);
  u32 tailBuf[8];
  init_exp(reinterpret_cast<expdesc*>(tailBuf), static_cast<expkind>(0xb), (s32)(*(u32 *)(node + 0x24) - 1));
  FUN_003b38f0(node, param_2 + 4, (u64)tailBuf);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223c38);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223da0(s32 param_1, u64 param_2)
{
  s32 *p = (s32 *)param_2;
  FUN_00223ad0(param_1, param_2);
  if (p[0] == 1) {
    p[0] = 3;
  }
  FUN_003b3bc8(*(s32 *)(param_1 + 0x1c), param_2);
  FUN_003b2ed0(*(s32 *)(param_1 + 0x1c), p[3]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223da0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00223e00(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  luaX_next(reinterpret_cast<LexState*>(state));
  u32 savedIndex = (u32)FUN_003b2a20(node);
  u32 currentIndex = (u32)FUN_003b2b50(node);
  u32 nodeBuf[8];
  FUN_00223ad0(param_1, (u64)nodeBuf);
  if (nodeBuf[0] == 4) {
    nodeBuf[0] = 2;
  }
  u32 savedOpcode = *(u32 *)(state + 4);
  FUN_003b3c80(node, nodeBuf);
  FUN_003b2f10(node, &nodeBuf[4], *(u32 *)(node + 0x20));
  *(s32 *)(node + 0x20) = -1;
  s32 moved = *(s32 *)(node + 0x18) - (s32)currentIndex;
  if (moved > 100) {
    FUN_002f1f90(param_1, D_004AD220);
  }
  u64 savedEntries[106];
  if (moved > 0) {
    u8 *table = (u8 *)*(u32 *)(*(u32 *)node + 0x0c);
    for (s32 i = 0; i < moved; ++i) {
      savedEntries[i] = *(u64 *)(table + (currentIndex + i) * 8);
    }
  }
  *(s32 *)(node + 0x18) = (s32)currentIndex;
  u32 restoreBuf[8];
  enterblock(reinterpret_cast<FuncState*>(node),
             reinterpret_cast<BlockCnt*>(restoreBuf), 1);
  check(reinterpret_cast<LexState*>(param_1), 0x103);
  u32 newIndex = (u32)FUN_003b2b50(node);
  FUN_00223b40(param_1);
  FUN_003b2ed0(node, savedIndex);
  s32 adjustment = *(s32 *)(node + 0x18) - (s32)currentIndex;
  if ((s32)nodeBuf[3] != -1) {
    nodeBuf[3] += adjustment;
  }
  if ((s32)nodeBuf[4] != -1) {
    nodeBuf[4] += adjustment;
  }
  for (s32 i = 0; i < moved; ++i) {
    FUN_003b42b8(node, savedEntries[i], savedOpcode);
  }
  check_match(reinterpret_cast<LexState*>(param_1), 0x106, 0x115, (s32)param_2);
  leaveblock(reinterpret_cast<FuncState*>(node));
  FUN_003b2e90(node, nodeBuf[3], newIndex);
  FUN_003b2ed0(node, nodeBuf[4]);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00223e00);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224010(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *p = *(u8 **)(state + 0x1C);
  u64 saved = FUN_003b2b50(p);
  u32 nodeBuf[8];
  u32 outBuf[8];
  enterblock(reinterpret_cast<FuncState*>(p),
             reinterpret_cast<BlockCnt*>(nodeBuf), 1);
  luaX_next(reinterpret_cast<LexState*>(state));
  FUN_00223b40(param_1);
  check_match(reinterpret_cast<LexState*>(param_1), 0x114, 0x110, (s32)param_2);
  FUN_00223da0((s32)param_1, (u64)outBuf);
  FUN_003b2e90(p, *(u32 *)((u8 *)outBuf + 0x10), saved);
  leaveblock(reinterpret_cast<FuncState*>(p));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224010);
#endif
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
u32 FUN_002240b8(u8 * param_1)
{
  u32 buf[8];
  FUN_00223ad0((u64)param_1, (u64)buf);
  FUN_003b3728(*(u32 *)(param_1 + 0x1C), buf);
  return buf[0];
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002240b8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002240f8(u64 param_1, u64 param_2, u64 param_3, u64 param_4, s64 param_5)
{
  u8 *node = *(u8 **)((u8 *)param_1 + 0x1c);
  u32 buf[8];
  adjustlocalvars(reinterpret_cast<LexState*>(param_1), (s32)param_4);
  check(reinterpret_cast<LexState*>(param_1), 0x103);
  enterblock(reinterpret_cast<FuncState*>(node),
             reinterpret_cast<BlockCnt*>(buf), 1);
  u64 saved = FUN_003b2b50(node);
  FUN_00223b40(param_1);
  FUN_003b2ed0(node, (u32)(saved - 1));
  u64 result;
  if (param_5 == 0) {
    result = FUN_003b43b0(node, 0x1d, param_2, 0, (s32)param_4 - 3);
  } else {
    result = FUN_003b43f0(node, 0x1c, param_2, 0x1fffe);
  }
  FUN_003b4298(node, param_3);
  if (param_5 == 0) {
    result = FUN_003b2a20(node);
  }
  FUN_003b2e90(node, result, saved);
  leaveblock(reinterpret_cast<FuncState*>(node));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002240f8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224220(u64 param_1, u64 param_2, u64 param_3)
{
  u8 *state = (u8 *)param_1;
  u32 node = *(u32 *)(state + 0x1c);
  u32 saved = *(u32 *)(node + 0x24);
  new_localvar(reinterpret_cast<LexState*>(param_1), reinterpret_cast<TString*>(param_2), 0);
  new_localvarstr(reinterpret_cast<LexState*>(param_1),
                  reinterpret_cast<const char*>(D_004AD240), 1);
  new_localvarstr(reinterpret_cast<LexState*>(param_1),
                  reinterpret_cast<const char*>(D_004AD250), 2);
  check(reinterpret_cast<LexState*>(param_1), 0x3d);
  FUN_002240b8(state);
  check(reinterpret_cast<LexState*>(param_1), 0x2c);
  FUN_002240b8(state);
  u32 value;
  if (testnext(reinterpret_cast<LexState*>(state), 0x2c) == 0) {
    u64 computed = FUN_003b31e0(1.0f, node);
    FUN_003b43f0(node, 1, *(u32 *)(node + 0x24), computed);
    FUN_003b3008(node, 1);
    value = *(u32 *)(node + 0x24);
  } else {
    FUN_002240b8(state);
    value = *(u32 *)(node + 0x24);
  }
  FUN_003b43b0(node, 0xd, value - 3, value - 3, value - 1);
  FUN_003b2a20(node);
  FUN_002240f8(param_1, (u64)saved, param_3, 3, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224220);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224350(u64 param_1, u64 param_2)
{
  u8 *node = *(u8 **)((u8 *)param_1 + 0x1c);
  u32 saved = *(u32 *)(node + 0x24);
  u32 buf[8];
  new_localvarstr(reinterpret_cast<LexState*>(param_1),
                  reinterpret_cast<const char*>(D_004AD260), 0);
  new_localvarstr(reinterpret_cast<LexState*>(param_1),
                  reinterpret_cast<const char*>(D_004AD270), 1);
  new_localvar(reinterpret_cast<LexState*>(param_1), reinterpret_cast<TString*>(param_2), 2);
  s32 count = 3;
  while (testnext(reinterpret_cast<LexState*>(param_1), 0x2c) != 0) {
    u64 value = reinterpret_cast<u64>(str_checkname(reinterpret_cast<LexState*>(param_1)));
    new_localvar(reinterpret_cast<LexState*>(param_1), reinterpret_cast<TString*>(value), count);
    ++count;
  }
  check(reinterpret_cast<LexState*>(param_1), 0x10b);
  u32 savedState = *(u32 *)((u8 *)param_1 + 4);
  s32 extra = (s32)FUN_00223228(param_1, (u64)buf);
  adjust_assign(reinterpret_cast<LexState*>(param_1), count, extra,
                reinterpret_cast<expdesc*>(buf));
  FUN_003b2fa0(node, 3);
  FUN_003b43f0(node, 0x1e, saved, 0x1fffe);
  FUN_002240f8(param_1, saved, savedState, count, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224350);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224474);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224478(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u32 node = *(u32 *)(state + 0x1c);
  u32 buf[8];
  enterblock(reinterpret_cast<FuncState*>(node),
             reinterpret_cast<BlockCnt*>(buf), 0);
  luaX_next(reinterpret_cast<LexState*>(state));
  u64 value = reinterpret_cast<u64>(str_checkname(reinterpret_cast<LexState*>(param_1)));
  s32 opcode = *(s32 *)(state + 0xc);
  if (opcode == 0x3d) {
    FUN_00224220(param_1, value, param_2);
  } else if (opcode == 0x2c || opcode == 0x10b) {
    FUN_00224350(param_1, value);
  } else {
    FUN_002f1f90(param_1, D_004AD280);
  }
  check_match(reinterpret_cast<LexState*>(param_1), 0x106, 0x108, (s32)param_2);
  leaveblock(reinterpret_cast<FuncState*>(node));
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224478);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224560(u64 param_1, u64 param_2)
{
  luaX_next(reinterpret_cast<LexState*>(param_1));
  FUN_00223da0((s32)param_1, param_2);
  check(reinterpret_cast<LexState*>(param_1), 0x112);
  FUN_00223b40(param_1);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224560);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002245b0(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  u8 *node = *(u8 **)(state + 0x1c);
  u32 buf[8];
  s32 result = -1;
  FUN_00224560(param_1, (u64)buf);
  s32 opcode = *(s32 *)(state + 0xc);
  if (opcode == 0x105) {
    do {
      u64 count = FUN_003b2a20(node);
      FUN_003b2f10(node, &result, count);
      FUN_003b2ed0(node, buf[4]);
      FUN_00224560(param_1, (u64)buf);
    } while (*(s32 *)(state + 0xc) == 0x105);
    opcode = *(s32 *)(state + 0xc);
  }
  if (opcode == 0x104) {
    u64 count = FUN_003b2a20(node);
    FUN_003b2f10(node, &result, count);
    FUN_003b2ed0(node, buf[4]);
    luaX_next(reinterpret_cast<LexState*>(state));
    FUN_00223b40(param_1);
  } else {
    FUN_003b2f10(node, &result, buf[4]);
  }
  FUN_003b2ed0(node, (u32)result);
  check_match(reinterpret_cast<LexState*>(param_1), 0x106, 0x10a, (s32)param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002245b0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002246d8(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 *node = *(s32 **)(state + 0x1c);
  u32 value = reinterpret_cast<u32>(str_checkname(reinterpret_cast<LexState*>(param_1)));
  new_localvar(reinterpret_cast<LexState*>(param_1), reinterpret_cast<TString*>(value), 0);
  u32 buf0[8];
  u32 buf1[8];
  init_exp(reinterpret_cast<expdesc*>(buf0), static_cast<expkind>(5), (s32)*(u32 *)((u8 *)node + 0x24));
  FUN_003b3008(node, 1);
  adjustlocalvars(reinterpret_cast<LexState*>(param_1), 1);
  FUN_00223168(param_1, (u64)buf1, 0, (u64)*(u32 *)(state + 4));
  FUN_003b38f0(node, buf0, buf1);
  s32 index = *(s32 *)((u8 *)node + 0x34) - 1;
  u32 tableOffset = *(u32 *)((u8 *)node + index * 4 + 0x2B8);
  u8 *entries = (u8 *)*(u32 *)(*(u32 *)node + 0x18);
  *(u32 *)(entries + tableOffset * 0xC + 4) = *(u32 *)((u8 *)node + 0x18);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002246d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002247a0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 count = 0;
  do {
    u32 value = reinterpret_cast<u32>(str_checkname(reinterpret_cast<LexState*>(param_1)));
    new_localvar(reinterpret_cast<LexState*>(param_1), reinterpret_cast<TString*>(value), count);
    ++count;
  } while (testnext(reinterpret_cast<LexState*>(state), 0x2C) != 0);
  u32 buf[8];
  s32 extra = 0;
  if (testnext(reinterpret_cast<LexState*>(state), 0x3D) != 0) {
    extra = FUN_00223228(param_1, (u64)buf);
  } else {
    buf[0] = 0;
    extra = 0;
  }
  adjust_assign(reinterpret_cast<LexState*>(param_1), count, extra,
                reinterpret_cast<expdesc*>(buf));
  adjustlocalvars(reinterpret_cast<LexState*>(param_1), count);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002247a0);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u8 FUN_00224840(u64 param_1, u64 param_2)
{
  u8 *state = (u8 *)param_1;
  singlevar(reinterpret_cast<LexState*>(param_1),
            reinterpret_cast<expdesc*>(param_2), 1);
  if (*(s32 *)(state + 0xC) == 0x2E) {
    do {
      FUN_00222b18(param_1, param_2);
    } while (*(s32 *)(state + 0xC) == 0x2E);
  }
  if (*(s32 *)(state + 0xC) == 0x3A) {
    FUN_00222b18(param_1, param_2);
    return 1;
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224840);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002248d8(u64 param_1, u64 param_2)
{
  u32 buf0[8];
  u32 buf1[8];
  luaX_next(reinterpret_cast<LexState*>(param_1));
  u8 result = FUN_00224840(param_1, (u64)buf0);
  FUN_00223168(param_1, (u64)buf1, (s64)result, param_2);
  FUN_003b38f0(*(u32 *)((u8 *)param_1 + 0x1c), buf0, buf1);
  FUN_003b4298(*(u32 *)((u8 *)param_1 + 0x1c), param_2);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002248d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224950(u64 param_1)
{
  s32 buf[8];
  u32 node = *(u32 *)((u8 *)param_1 + 0x1c);
  FUN_002234f8(param_1, (u64)buf);
  if (buf[0] == 0xc) {
    FUN_003b3248(node, buf, 0);
  } else {
    s32 tmp = 0;
    FUN_00223c38(param_1, (u64)&tmp, 1);
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224950);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_002249c8(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  u32 *node = *(u32 **)(state + 0x1c);
  luaX_next(reinterpret_cast<LexState*>(state));
  s32 action;
  s32 index;
  if (FUN_00223af0(*(s32 *)(state + 0xc)) != 0 || *(s32 *)(state + 0xc) == 0x3b) {
    action = 0;
    index = 0;
  } else {
    u32 buf[8];
    action = (s32)FUN_00223228(param_1, (u64)buf);
    if (*(u32 *)buf == 0xc) {
      FUN_003b3248(node, buf, 0xffffffffffffffff);
      if (action == 1) {
        u64 *slot = (u64 *)(*(s32 *)(*node + 0xc) + buf[1] * 8);
        *slot = (*slot & 0xffffffffffffffc0ULL) | 0x1a;
      }
      index = (s32)node[0xd];
      action = -1;
    } else if (action == 1) {
      index = (s32)FUN_003b3788(node, buf);
    } else {
      FUN_003b3728(node, buf);
      index = (s32)node[0xd];
    }
  }
  FUN_003b43b0(node, 0x1b, index, action + 1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002249c8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224ad0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 *node = *(s32 **)(state + 0x1c);
  u8 *p = *(u8 **)((u8 *)node + 0x14);
  u32 flags = 0;
  luaX_next(reinterpret_cast<LexState*>(state));
  while (p != NULL && *(u32 *)(p + 0x10) == 0) {
    flags |= *(u32 *)(p + 0xC);
    p = *(u8 **)p;
  }
  if (p == NULL) {
    FUN_002f1f90(param_1, D_004AD298);
  }
  if (flags != 0) {
    FUN_003b43b0(node, 0x21, *(u32 *)(p + 8), 0, 0);
  }
  u32 count = FUN_003b2a20(node);
  FUN_003b2f10(node, p + 4, count);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224ad0);
#endif
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224B88);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
u32 FUN_00224b90(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  u32 value = *(u32 *)(state + 4);
  switch (*(u32 *)(state + 0xc)) {
    case 0x102:
      FUN_00224ad0(param_1);
      return 1;
    case 0x103:
      luaX_next(reinterpret_cast<LexState*>(state));
      FUN_00223b40(param_1);
      check_match(reinterpret_cast<LexState*>(param_1), 0x106, 0x103, value);
      return 0;
    case 0x108:
      FUN_00224478(param_1, (u64)value);
      return 0;
    case 0x109:
      FUN_002248d8(param_1, (u64)value);
      return 0;
    case 0x10a:
      FUN_002245b0(param_1, (u64)value);
      return 0;
    case 0x10c:
      luaX_next(reinterpret_cast<LexState*>(state));
      if (testnext(reinterpret_cast<LexState*>(state), 0x109) != 0) {
        FUN_002246d8(param_1);
      } else {
        FUN_002247a0(param_1);
      }
      return 0;
    case 0x110:
      FUN_00224010(param_1, (u64)value);
      return 0;
    case 0x111:
      FUN_002249c8(param_1);
      return 1;
    case 0x115:
      FUN_00223e00(param_1, (u64)value);
      return 0;
    default:
      FUN_00224950(param_1);
      return 0;
  }
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224b90);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
void FUN_00224ce0(u64 param_1)
{
  u8 *state = (u8 *)param_1;
  s32 result = 0;
  s32 count = *(s32 *)(state + 0x30) + 1;
  *(s32 *)(state + 0x30) = count;
  if (count >= 201) {
    FUN_002f1f90(param_1, D_004AD1F8);
  }
  while (true) {
    if (result != 0) {
      break;
    }
    if (FUN_00223af0(*(s32 *)(state + 0xC)) != 0) {
      break;
    }
    result = (s32)FUN_00224b90(param_1);
    testnext(reinterpret_cast<LexState*>(state), 0x3B);
    u8 *p = *(u8 **)(state + 0x1C);
    *(u32 *)(p + 0x24) = *(u32 *)(p + 0x34);
  }
  *(s32 *)(state + 0x30) = *(s32 *)(state + 0x30) - 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224ce0);
#endif
void FUN_00224d80(s32 param_1, u32 param_2)
{
  *(u32 *)(param_1 + 0xc) = param_2;
  return;
}
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224D88);
__asm__(".balign 8\n");
#ifdef NON_MATCHING
s32 FUN_00224d90(s32 param_1, u64 param_2)
{
  s64 lVar1;
  s32 iVar2;
  s32 iVar3;
  s32 iVar4;
  
  iVar4 = 0;
  iVar2 = *(s32 *)(param_1 + 0xc);
  if (0 < *(s32 *)(iVar2 + 0x10148)) {
    iVar3 = 0;
    do {
      lVar1 = StrCaseCmp(*(s32 *)(iVar2 + 0x10140) + iVar3,param_2);
      if (lVar1 == 0) {
        return *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + iVar3;
      }
      iVar2 = *(s32 *)(param_1 + 0xc);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x30;
    } while (iVar4 < *(s32 *)(iVar2 + 0x10148));
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224d90);
#endif
#ifdef NON_MATCHING
s32 FUN_00224e48(s32 param_1, u64 param_2)
{
  s32 iVar1;
  s64 lVar2;
  
  lVar2 = FUN_00224d90(param_1, param_2);
  if (lVar2 == 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = ((s32)lVar2 - *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140)) * -0x55555555 >> 4;
  }
  return iVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224e48);
#endif
s32 FUN_00224ea0(s32 param_1, u64 param_2, s32 param_3)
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
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", func_00224F40);
s32 FUN_00224f48(s32 param_1, s32 param_2)
{
  return *(s32 *)(param_1 + 0xc) + param_2 * 0x34;
}
u64 FUN_00224f60(s32 param_1, s32 param_2, u64 param_3)
{
  return FUN_001cfa90(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1014c) + param_2 * 0x14,param_3);
  
}
u64 FUN_00224f98(s32 param_1, s32 param_2, u64 param_3)
{
  return FUN_001cf9d0(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x1014c) + param_2 * 0x14,param_3);
  
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_00224fd0(u64 param_1, s32 param_2, u64 param_3, u64 param_4)
{
  s32 *piVar1;
  s32 *piVar2;
  s32 iVar3;
  u64 uVar4;
  s32 *piVar5;
  
  uVar4 = FUN_00224f60(param_1,param_3,param_4);
  piVar5 = (s32 *)uVar4;
  piVar1 = *(s32 **)(param_2 + 0x18);
  if ((piVar5[2] & 0x20U) == 0) {
    FUN_0018ec98(0,uVar4);
  }
  else {
    for (piVar2 = (s32 *)*piVar1; piVar2 != (s32 *)0x0; piVar2 = (s32 *)*piVar2) {
      if ((piVar2[2] & 0x20U) != 0) {
        if (piVar2 != (s32 *)0x0) {
          FUN_0018ec48(uVar4);
          piVar5[2] = piVar5[2] | 1;
          goto LAB_00225064;
        }
        break;
      }
    }
    FUN_0018ec98(0,uVar4);
  }
LAB_00225064:
  piVar5[0x10] = 1;
  if (*piVar1 != 0) {
    *(s32 **)(*piVar1 + 4) = piVar5;
  }
  iVar3 = *piVar1;
  piVar5[1] = (s32)piVar1;
  *piVar5 = iVar3;
  *piVar1 = (s32)piVar5;
  return uVar4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00224fd0);
#endif
#ifdef NON_MATCHING
u64 FUN_002250a0(u64 param_1, s32 param_2, s64 param_3, u64 param_4, u64 param_5)
{
  s32 *piVar1;
  s32 iVar2;
  u64 uVar3;
  s32 *piVar4;
  
  uVar3 = FUN_00224f60(param_1,param_4,param_5);
  piVar4 = (s32 *)uVar3;
  piVar1 = *(s32 **)(param_2 + 0x18);
  if (((piVar4[2] & 0x20U) == 0) || (param_3 == 0)) {
    FUN_0018ec98(0,uVar3);
  }
  else {
    FUN_0018ec48(uVar3,param_3);
    piVar4[2] = piVar4[2] | 1;
  }
  if (*piVar1 != 0) {
    *(s32 **)(*piVar1 + 4) = piVar4;
  }
  iVar2 = *piVar1;
  piVar4[1] = (s32)piVar1;
  *piVar4 = iVar2;
  *piVar1 = (s32)piVar4;
  piVar4[0x10] = 1;
  return uVar3;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002250a0);
#endif
#ifdef NON_MATCHING
u64 FUN_00225148(f32 param_1, u64 param_2, s32 param_3, u64 param_4, s16 param_5)
{
  s16 sVar1;
  u32 *puVar2;
  u32 uVar3;
  bool bVar4;
  bool bVar5;
  s32 iVar6;
  u32 uVar7;
  u32 *puVar8;
  u32 *puVar9;
  u32 *puVar10;
  f32 fVar11;
  
  puVar8 = (u32 *)0x0;
  bVar5 = false;
  puVar10 = (u32 *)0x0;
  puVar2 = *(u32 **)(param_3 + 0x18);
  iVar6 = FUN_00224f98(param_2,param_4,param_5);
  uVar3 = *(u32 *)(iVar6 + 8);
  iVar6 = FUN_00224f98(param_2,param_4,param_5);
  bVar4 = (*(u32 *)(iVar6 + 8) & 0x10) != 0;
  iVar6 = FUN_00224f98(param_2,param_4,param_5);
  if ((*(u32 *)(iVar6 + 8) & 0x100000) == 0) {
    puVar2 = (u32 *)*puVar2;
    while (puVar2 != (u32 *)0x0) {
      if ((uVar3 & 0x20) == 0) {
        sVar1 = *(s16 *)(puVar2 + 0xc);
      }
      else {
        if ((puVar2[2] & 0x20) != 0) {
          puVar10 = puVar2;
        }
        sVar1 = *(s16 *)(puVar2 + 0xc);
      }
      puVar9 = puVar2;
      if (sVar1 == param_5) {
LAB_002252a0:
        puVar2 = (u32 *)*puVar2;
        puVar8 = puVar9;
      }
      else if ((puVar2[2] & 0x100000) == 0) {
        if (((puVar2[2] & 0x10) != 0) == bVar4) {
          if (0.0f < *(f32*)&puVar2[4]) {
            fVar11 = -param_1 * *(f32*)&puVar2[4];
            if (fVar11 < *(f32*)&puVar2[9]) {
              *(f32*)&puVar2[9] = fVar11;
              goto LAB_00225290;
            }
            if (!bVar4) {
              *(f32*)&puVar2[9] = fVar11;
              goto LAB_00225290;
            }
            uVar7 = puVar2[2];
          }
          else {
            puVar2[9] = 0xbf800000;
LAB_00225290:
            uVar7 = puVar2[2];
          }
          bVar5 = true;
          puVar2[2] = uVar7 | 4;
          puVar9 = puVar8;
          goto LAB_002252a0;
        }
        puVar2 = (u32 *)*puVar2;
      }
      else {
        puVar2 = (u32 *)*puVar2;
      }
    }
  }
  if (puVar8 == (u32 *)0x0) {
    puVar8 = (u32 *)FUN_002250a0(param_2,param_3,(s64)puVar10,param_4,param_5);
    if (bVar5) {
      *(f32*)&puVar8[9] = param_1;
    }
    else {
      if (!bVar4) {
        puVar8[4] = 0x3f800000;
        return (u64)puVar8;
      }
      *(f32*)&puVar8[9] = param_1;
    }
    *(f32*)&puVar8[4] = 0;
  }
  else {
    *(f32*)&puVar8[9] = (1.0f - *(f32*)&puVar8[4]) * param_1;
    if (((puVar8[2] & 1) == 0) && ((f32)puVar8[10] == *(f32 *)(puVar8[8] + 0x20))) {
      FUN_0018ec98(0,puVar8);
    }
  }
  return (u64)puVar8;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225148);
#endif
#ifdef NON_MATCHING
void FUN_00225378(u64 param_1)
{
  s32 iVar1;
  s64 lVar2;
  u64 uVar3;
  s32 iVar4;
  u32 uVar5;
  s32 iVar6;
  u32 uVar7;
  
  iVar6 = (s32)param_1;
  iVar1 = *(s32 *)(iVar6 + 0xc);
  uVar7 = 0;
  if (*(s32 *)(iVar1 + 0x10130) != 0) {
    do {
      *(u32 *)(uVar7 * 0x14 + *(s32 *)(iVar1 + 0x1014c) + 0x10) = uVar7;
      lVar2 = FUN_00224d90(param_1,*(s32 *)(iVar6 + 0xc) + uVar7 * 0x34 + 0x18);
      if (lVar2 == 0) {
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      else if (*(s32 *)((s32)lVar2 + 0x14) == 0) {
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      else if (*(s32 *)(uVar7 * 0x14 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c)) == 0) {
        if (ms_numModelInfos < 9) {
          iVar1 = 0;
        }
        else {
          iVar1 = *(s32 *)(ms_modelInfoPtrs + 0x20);
        }
        uVar5 = 0;
        (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x24) + 0x1c))(iVar1);
        uVar3 = (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x24) + 0x14))(iVar1);
        FUN_00178648(uVar3);
        iVar1 = uVar7 * 0x14;
        *(u32 *)(iVar1 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + 0xc) =
             *(u32 *)(*(s32 *)(iVar6 + 0xc) + uVar7 * 0x34 + 0x2c);
        iVar4 = *(s32 *)(iVar6 + 0xc) + uVar7 * 0x34;
        FUN_001cf610(*(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + iVar1,iVar4 + 0x18,uVar3,
                     *(u32 *)(iVar4 + 0x30));
        if (*(s32 *)(iVar1 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + 8) != 0) {
          iVar1 = *(s32 *)(iVar6 + 0xc);
          while( true ) {
            iVar1 = FUN_001cf9d0(*(s32 *)(iVar1 + 0x1014c) + uVar7 * 0x14,
                                 *(u32 *)
                                  ((*(s32 *)(iVar1 + uVar7 * 0x34 + 0x2c) + uVar5) * 0x38 + iVar1 +
                                  0x28a0));
            iVar4 = *(s32 *)(*(s32 *)(iVar6 + 0xc) + uVar7 * 0x34 + 0x2c) + uVar5;
            uVar5 = uVar5 + 1;
            *(u32 *)(iVar1 + 8) =
                 *(u32 *)(iVar1 + 8) | *(u32 *)(iVar4 * 0x38 + *(s32 *)(iVar6 + 0xc) + 0x28d4);
            if (*(u32 *)(uVar7 * 0x14 + *(s32 *)(*(s32 *)(iVar6 + 0xc) + 0x1014c) + 8) <= uVar5)
            break;
            iVar1 = *(s32 *)(iVar6 + 0xc);
          }
        }
        lVar2 = FUN_0019b320(uVar3);
        if (lVar2 != 0) {
          RpClumpForAllAtomics(uVar3,0x3c2d30,0);
        }
        FUN_002c0178(uVar3);
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      else {
        iVar1 = *(s32 *)(iVar6 + 0xc);
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < *(u32 *)(iVar1 + 0x10130));
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225378);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00225600);
#endif
#ifdef NON_MATCHING
void FUN_00225610(u64 param_1, s64 param_2)
{
  s16 sVar1;
  s32 *piVar2;
  s32 iVar3;
  s32 *piVar4;
  s64 lVar5;
  s32 *piVar6;
  u32 uVar7;
  s32 iVar8;
  s32 iVar9;
  s32 iVar10;
  s16 sVar11;
  
  iVar10 = (s32)param_1;
  iVar9 = *(s32 *)(*(s32 *)(iVar10 + 0xc) + 0x10140) + (s32)param_2 * 0x30;
  lVar5 = FUN_00224e48(param_1,0x4ad368);
  sVar11 = -1;
  if (param_2 == lVar5) {
    sVar11 = 3;
  }
  lVar5 = FUN_00224e48(param_1,0x4ad370);
  if (param_2 == lVar5) {
    sVar11 = 5;
  }
  lVar5 = FUN_00224e48(param_1,0x4ad378);
  if (param_2 == lVar5) {
    sVar11 = 4;
  }
  lVar5 = FUN_00224e48(param_1,0x4ad380);
  piVar2 = ms_pPedPool;
  if (param_2 == lVar5) {
    sVar11 = 6;
  }
  iVar8 = 0;
  if (0 < ((s32*)ms_pPedPool)[2]) {
    do {
      iVar3 = 0;
      if (((-1 < iVar8) && (iVar3 = 0, iVar8 < piVar2[2])) &&
         (iVar3 = 0, (*(u8 *)(piVar2[1] + iVar8) & 0x80) == 0)) {
        iVar3 = *piVar2 + iVar8 * 0xd20;
      }
      iVar8 = iVar8 + 1;
      if (iVar3 == 0) {
LAB_0022576c:
        iVar3 = piVar2[2];
      }
      else if (*(s32 *)(iVar3 + 0x50) == 0) {
        iVar3 = piVar2[2];
      }
      else {
        piVar4 = (s32 *)FUN_001566e0();
        if (piVar4 != (s32 *)0x0) {
          sVar1 = *(s16 *)((s32)piVar4 + 0x32);
          while( true ) {
            piVar6 = (s32 *)0x0;
            if (sVar1 == sVar11) {
              piVar6 = piVar4;
            }
            piVar4 = (s32 *)*piVar4;
            if (piVar6 != (s32 *)0x0) {
              FUN_0018ed00();
            }
            if (piVar4 == (s32 *)0x0) break;
            sVar1 = *(s16 *)((s32)piVar4 + 0x32);
          }
          goto LAB_0022576c;
        }
        iVar3 = piVar2[2];
      }
    } while (iVar8 < iVar3);
  }
  iVar8 = *(s32 *)(iVar10 + 0xc);
  uVar7 = 0;
  if (*(s32 *)(iVar8 + 0x10130) != 0) {
    iVar3 = 0;
    do {
      if (*(s32 *)(iVar3 + *(s32 *)(iVar8 + 0x1014c)) == iVar9) {
        FUN_001cf848();
        iVar8 = *(s32 *)(iVar10 + 0xc);
      }
      else {
        iVar8 = *(s32 *)(iVar10 + 0xc);
      }
      uVar7 = uVar7 + 1;
      iVar3 = iVar3 + 0x14;
    } while (uVar7 < *(u32 *)(iVar8 + 0x10130));
  }
  uVar7 = 0;
  if (*(s32 *)(iVar9 + 0x24) != 0) {
    if (*(s32 *)(iVar9 + 0x20) != 0) {
      iVar8 = *(s32 *)(iVar9 + 0x1c);
      while( true ) {
        iVar8 = iVar8 + uVar7;
        uVar7 = uVar7 + 1;
        FUN_002e5f50(*(s32 *)(*(s32 *)(iVar10 + 0xc) + 0x1013c) + iVar8 * 0x28,4);
        if (*(u32 *)(iVar9 + 0x20) <= uVar7) break;
        iVar8 = *(s32 *)(iVar9 + 0x1c);
      }
    }
    FUN_002e5f50(iVar9 + 0x24,4);
    HeapFree(0x51f420,*(u32 *)(iVar9 + 0x24));
  }
  *(u16 *)(iVar9 + 0x18) = 0;
  *(u32 *)(iVar9 + 0x24) = 0;
  *(u32 *)(iVar9 + 0x14) = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225610);
#endif
void FUN_00225888(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  *(s16 *)(iVar1 + 0x18) = *(s16 *)(iVar1 + 0x18) + 1;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
void FUN_002258b8(s32 param_1, u64 param_2)
{
  s16 sVar1;
  s32 iVar2;
  
  iVar2 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + (s32)param_2 * 0x30;
  sVar1 = *(s16 *)(iVar2 + 0x18);
  *(s16 *)(iVar2 + 0x18) = sVar1 + -1;
  if (sVar1 == 1) {
    FUN_003cbc88(param_2);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002258b8);
#endif
void FUN_00225910(s32 param_1, s32 param_2)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  *(s16 *)(iVar1 + 0x18) = *(s16 *)(iVar1 + 0x18) + -1;
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u16 FUN_00225940(s32 param_1, s32 param_2)
{
  return *(u16 *)(*(s32 *)(*(s32 *)(param_1 + 0xc) + 0x10140) + param_2 * 0x30 + 0x18);
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225940);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00225968);
#endif
#ifdef NON_MATCHING
u32 FUN_00225978(u64 param_1, s32 param_2, s16 param_3)
{
  s16 sVar1;
  s32 *piVar2;
  
  piVar2 = *(s32 **)(param_2 + 0x18);
  if (piVar2 != (s32 *)0x0) {
    sVar1 = (s16)piVar2[0xc];
    while( true ) {
      if (sVar1 == param_3) {
        return 1;
      }
      piVar2 = (s32 *)*piVar2;
      if (piVar2 == (s32 *)0x0) break;
      sVar1 = *(s16 *)(piVar2 + 0xc);
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225978);
#endif
#ifdef NON_MATCHING
void FUN_002259a8(u64 param_1, s32 param_2, s32 * param_3, u32 param_4)
{
  u64 *puVar1;
  u64 *puVar2;
  s32 iVar3;
  u64 uVar4;
  u64 uVar5;
  u64 uVar6;
  u32 uVar7;
  s32 iVar8;
  
  uVar7 = 0;
  iVar8 = *(s32 *)(*(s32 *)((s32)param_1 + 0xc) + 0x10140) + param_2 * 0x30;
  if (*(s32 *)(iVar8 + 0x20) != 0) {
    iVar3 = *(s32 *)(iVar8 + 0x1c);
    while( true ) {
      iVar3 = iVar3 + uVar7;
      puVar1 = (u64 *)*param_3;
      uVar7 = uVar7 + 1;
      param_3 = param_3 + 1;
      puVar2 = (u64 *)(*(s32 *)(*(s32 *)((s32)param_1 + 0xc) + 0x1013c) + iVar3 * 0x28);
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      uVar6 = puVar1[3];
      *puVar2 = *puVar1;
      puVar2[1] = uVar4;
      puVar2[2] = uVar5;
      puVar2[3] = uVar6;
      puVar2[4] = puVar1[4];
      FUN_002e5e88(puVar2,4,1);
      if (*(u32 *)(iVar8 + 0x20) <= uVar7) break;
      iVar3 = *(s32 *)(iVar8 + 0x1c);
    }
  }
  FUN_00225378(param_1);
  *(u32 *)(iVar8 + 0x24) = param_4;
  *(u32 *)(iVar8 + 0x14) = 1;
  FUN_002e5e88(iVar8 + 0x24,4,1);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002259a8);
#endif
struct S00486EA0 {
  u32 unk0;
  f32 unk4;
};
#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register-only diff: v0 vs a0)
f32 FUN_00225af0(s32 param_1)
{
  return ((S00486EA0 *)&D_00486EA0)[param_1].unk4;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225af0);
#endif
#ifdef NON_MATCHING
void FUN_00225b08(u64 _a0, u64 _a1)
{
  u32 *puVar1;
  s32 iVar2;
  
  iVar2 = 7;
  puVar1 = &D_005079C4;
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + -0x110;
  } while (-1 < iVar2);
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b08);
#endif
#ifdef NON_MATCHING
void FUN_00225b38(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u32 *puVar2;
  
  iVar1 = D_00505C04;
  puVar2 = D_00505C00;
  while( true ) {
    if (iVar1 != 0) {
      FUN_00226060((u64)puVar2);
    }
    if (0x507dff < (s32)(puVar2 + 0x110)) break;
    iVar1 = puVar2[0x111];
    puVar2 = puVar2 + 0x110;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b38);
#endif
#ifdef NON_MATCHING
void FUN_00225b90(u64 _a0, u64 _a1)
{
  s32 iVar1;
  u32 *puVar2;
  
  iVar1 = D_00505C04;
  puVar2 = D_00505C00;
  while( true ) {
    if (iVar1 != 0) {
      FUN_00227348((s32)puVar2);
    }
    if (0x507dff < (s32)(puVar2 + 0x110)) break;
    iVar1 = puVar2[0x111];
    puVar2 = puVar2 + 0x110;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225b90);
#endif
#ifdef NON_MATCHING
u32 * FUN_00225be8(s32 param_1)
{
  s32 iVar1;
  u32 *puVar2;
  
  puVar2 = D_00505C00;
  iVar1 = D_00505C10;
  while( true ) {
    if (iVar1 == param_1) {
      return puVar2;
    }
    if (0x507dff < (s32)(puVar2 + 0x110)) break;
    iVar1 = puVar2[0x114];
    puVar2 = puVar2 + 0x110;
  }
  return (u32 *)0x0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225be8);
#endif
#ifdef NON_MATCHING
u32 FUN_00225c20(s32 param_1, u32 param_2, u32 * param_3, u32 param_4, s64 param_5)
{
  s32 iVar1;
  s32 iVar2;
  f32 *pfVar3;
  s32 iVar4;
  u32 *puVar5;
  u32 uVar6;
  u32 uVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fStack_54;
  
  iVar2 = D_00505C04;
  puVar5 = D_00505C00;
  while ((iVar2 == 0 || (puVar5[4] != param_1))) {
    if (0x507dff < (s32)(puVar5 + 0x110)) {
      iVar2 = 0;
      puVar5 = D_00505C00;
      iVar4 = 0;
      while (iVar2 = iVar2 + 1, puVar5[1] != 0) {
        puVar5 = puVar5 + 0x110;
        iVar4 = iVar4 + 0x440;
        if (7 < iVar2) {
          return 0;
        }
      }
      puVar5[4] = param_1;
      *puVar5 = param_2;
      puVar5[8] = *param_3;
      puVar5[9] = param_3[1];
      puVar5[10] = param_3[2];
      uVar7 = param_3[3];
      puVar5[0x108] = param_4;
      puVar5[0xb] = uVar7;
      FUN_002276a8((s32)puVar5);
      if (param_5 == 0) {
        puVar5[5] = 0;
      }
      else {
        puVar5[5] = m_snTimeInMilliseconds + 20000;
      }
      uVar6 = 1;
      iVar2 = 0x10;
      pfVar3 = (f32 *)(&D_00505C30 + iVar4);
      do {
        fVar8 = (f32)FUN_00225af0(*(u32 *)((s32)D_00505C00 + iVar4));
        if ((uVar6 & 1) == 0) {
          fVar9 = pfVar3[-3];
          fVar8 = pfVar3[-4] - fVar8 * 0.03125f;
        }
        else {
          fVar9 = pfVar3[-3];
          fVar8 = pfVar3[-4] + fVar8 * 0.03125f;
        }
        pfVar3[1] = fVar9;
        *pfVar3 = fVar8;
        pfVar3[2] = pfVar3[-2];
        pfVar3[3] = fStack_54;
        iVar1 = iVar2 + iVar4;
        uVar6 = uVar6 + 1;
        *(u32 *)(iVar1 + 0x505e20) = 0;
        pfVar3 = pfVar3 + 4;
        iVar2 = iVar2 + 0x10;
        *(u32 *)(iVar1 + 0x505e24) = 0;
        *(u32 *)(iVar1 + 0x505e28) = 0;
        *(f32 *)(iVar1 + 0x505e2c) = fStack_54;
      } while ((s32)uVar6 < 0x20);
      puVar5[1] = 1;
LAB_00225e20:
      FUN_00227560(puVar5);
      return 1;
    }
    iVar2 = puVar5[0x111];
    puVar5 = puVar5 + 0x110;
  }
  puVar5[8] = *param_3;
  puVar5[9] = param_3[1];
  puVar5[10] = param_3[2];
  uVar7 = param_3[3];
  puVar5[0x88] = 0;
  puVar5[0xb] = uVar7;
  puVar5[0x8a] = 0;
  *(f32*)&puVar5[0x8b] = fStack_54;
  puVar5[2] = 1;
  puVar5[0x89] = 0;
  goto LAB_00225e20;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225c20);
#endif
#ifdef NON_MATCHING
void FUN_00225e70(s32 param_1, u32 * param_2)
{
  s32 iVar1;
  u32 *puVar2;
  
  puVar2 = D_00505C00;
  iVar1 = D_00505C04;
  while ((iVar1 == 0 || (puVar2[4] != param_1))) {
    if (0x507dff < (s32)(puVar2 + 0x110)) {
      return;
    }
    iVar1 = puVar2[0x111];
    puVar2 = puVar2 + 0x110;
  }
  puVar2[0x88] = *param_2;
  puVar2[0x89] = param_2[1];
  puVar2[0x8a] = param_2[2];
  puVar2[0x8b] = param_2[3];
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225e70);
#endif
#ifdef NON_MATCHING
u32 FUN_00225ed0(f32 param_1, s32 param_2, f32 * param_3)
{
  u32 *puVar1;
  s32 iVar2;
  s32 iVar3;
  f32 fVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fStack_24;
  
  puVar1 = D_00505C00;
  iVar3 = 0;
  while ((puVar1[1] == 0 || (puVar1[4] != param_2))) {
    puVar1 = puVar1 + 0x110;
    iVar3 = iVar3 + 0x440;
    if (0x507dff < (s32)puVar1) {
      return 0;
    }
  }
  param_1 = (f32)((s32)param_1 * (u32)(0.0f < param_1));
  fVar8 = (f32)((s32)param_1 * (u32)(param_1 < 0.999f) | (u32)(param_1 >= 0.999f) * 0x3f7fbe77) *
          31.0f;
  iVar5 = (s32)fVar8;
  iVar2 = iVar5 * 0x10 + iVar3;
  fVar8 = fVar8 - (f32)iVar5;
  fVar10 = *(f32 *)((s32)&D_00505C28 + iVar2);
  fVar11 = *(f32 *)((s32)&D_00505C20 + iVar2);
  iVar3 = (iVar5 + 1) * 0x10 + iVar3;
  fVar6 = *(f32 *)((s32)&D_00505C24 + iVar2);
  fVar4 = 1.0f - fVar8;
  fVar7 = *(f32 *)((s32)&D_00505C28 + iVar3);
  fVar9 = *(f32 *)((s32)&D_00505C20 + iVar3);
  fVar12 = *(f32 *)((s32)&D_00505C24 + iVar3);
  param_3[3] = fStack_24;
  param_3[2] = fVar4 * fVar10 + fVar8 * fVar7;
  *param_3 = fVar4 * fVar11 + fVar8 * fVar9;
  param_3[1] = fVar4 * fVar6 + fVar8 * fVar12;
  return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00225ed0);
#endif
#ifdef NON_MATCHING
u64 FUN_00226000(u64 param_1)
{
  bool bVar1;
  s32 iVar2;
  
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  *(u32 *)((s32)param_1 + 0x424) = 0;
  *(u32 *)((s32)param_1 + 0x428) = 0;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226000);
#endif
#ifdef NON_MATCHING
void FUN_00226060(u64 param_1)
{
  f32 *pfVar1;
  s32 *piVar2;
  s32 iVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fStack_74;
  
  if (0.0f < ms_fTimeStep) {
    fVar5 = (f32)PowF(0.85f);
    piVar2 = (s32 *)param_1;
    if ((piVar2[2] == 0) && ((u32)piVar2[5] < m_snTimeInMilliseconds)) {
      piVar2[0x8a] = (s32)((f32)piVar2[0x8a] - ms_fTimeStep * 0.0015f);
      fVar6 = ms_fTimeStep * (f32)piVar2[0x8a];
      fVar4 = ms_fTimeStep * (f32)piVar2[0x89];
      piVar2[8] = (s32)((f32)piVar2[8] + ms_fTimeStep * (f32)piVar2[0x88]);
      piVar2[9] = (s32)((f32)piVar2[9] + fVar4);
      piVar2[10] = (s32)((f32)piVar2[10] + fVar6);
    }
    pfVar1 = (f32 *)(piVar2 + 0xc);
    iVar3 = 0x1e;
    do {
      iVar3 = iVar3 + -1;
      fVar4 = *pfVar1;
      fVar9 = ms_fTimeStep * pfVar1[0x81];
      fVar11 = pfVar1[2];
      fVar10 = pfVar1[1];
      fVar6 = fVar11 + fVar5 * ms_fTimeStep * pfVar1[0x82];
      *pfVar1 = fVar4 + fVar5 * ms_fTimeStep * pfVar1[0x80];
      pfVar1[1] = fVar10 + fVar5 * fVar9;
      pfVar1[2] = fVar6;
      pfVar1[2] = fVar6 - ms_fTimeStep * 0.05f;
      fVar9 = (f32)FUN_00225af0(*piVar2);
      fVar8 = *pfVar1 - pfVar1[-4];
      fVar7 = pfVar1[1] - pfVar1[-3];
      fVar6 = pfVar1[2] - pfVar1[-2];
      pfVar1[3] = fStack_74;
      fVar9 = (fVar9 * 0.03125f) / sqrtf(fVar8 * fVar8 + fVar7 * fVar7 + fVar6 * fVar6);
      fVar6 = pfVar1[-2] + fVar9 * fVar6;
      fVar8 = pfVar1[-4] + fVar9 * fVar8;
      fVar7 = pfVar1[-3] + fVar9 * fVar7;
      pfVar1[2] = fVar6;
      *pfVar1 = fVar8;
      pfVar1[1] = fVar7;
      fVar9 = 1.0f / ms_fTimeStep;
      pfVar1[0x83] = fStack_74;
      pfVar1[0x82] = fVar9 * (fVar6 - fVar11);
      pfVar1[0x80] = fVar9 * (fVar8 - fVar4);
      pfVar1[0x81] = fVar9 * (fVar7 - fVar10);
      pfVar1 = pfVar1 + 4;
    } while (-1 < iVar3);
    if (*piVar2 < 2) {
      iVar3 = piVar2[2];
    }
    else {
      FUN_00226360(param_1);
      iVar3 = piVar2[2];
    }
    if (iVar3 == 0) {
      if ((f32)piVar2[10] < 0.0f) {
        FUN_00227700((u32*)param_1);
        piVar2[2] = 0;
      }
      else {
        piVar2[2] = 0;
      }
    }
    else {
      piVar2[2] = 0;
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226060);
#endif
#ifdef NON_MATCHING
void FUN_00226360(u64 param_1)
{
  s64 lVar1;
  s32 iVar2;
  u64 uVar3;
  f32 *pfVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fStack_190;
  f32 fStack_18c;
  f32 fStack_188;
  f32 fStack_184;
  f32 fStack_180;
  f32 fStack_17c;
  f32 fStack_178;
  f32 fStack_174;
  f32 fStack_170;
  f32 fStack_16c;
  f32 fStack_168;
  f32 fStack_164;
  f32 fStack_160;
  f32 fStack_15c;
  f32 fStack_158;
  f32 fStack_154;
  f32 fStack_150;
  f32 fStack_14c;
  f32 fStack_148;
  f32 fStack_144;
  f32 fStack_140;
  f32 fStack_13c;
  f32 fStack_138;
  f32 fStack_134;
  f32 fStack_130;
  f32 fStack_12c;
  u64 uStack_128;
  f32 fStack_120;
  f32 fStack_11c;
  f32 fStack_118;
  f32 fStack_114;
  f32 fStack_110;
  f32 fStack_10c;
  f32 fStack_108;
  u32 uStack_104;
  f32 fStack_100;
  f32 fStack_fc;
  f32 fStack_f8;
  f32 fStack_f4;
  f32 fStack_f0;
  f32 fStack_ec;
  f32 fStack_e8;
  f32 fStack_e0;
  f32 fStack_dc;
  f32 fStack_d8;
  u32 uStack_d4;
  f32 fStack_d0;
  f32 fStack_cc;
  f32 fStack_c8;
  f32 fStack_c4;
  f32 fStack_c0;
  f32 fStack_bc;
  f32 fStack_b8;
  f32 fStack_b4;
  f32 fStack_b0;
  f32 fStack_ac;
  f32 fStack_a8;
  f32 fStack_a4;
  f32 fStack_a0;
  f32 fStack_9c;
  f32 fStack_98;
  f32 fStack_94;
  u32 uStack_90;
  u64 uStack_88;
  f32 fStack_80;
  f32 fStack_7c;
  f32 fStack_78;
  f32 fStack_74;
  f32 fStack_70;
  f32 fStack_6c;
  f32 fStack_68;
  f32 fStack_64;
  f32 fStack_60;
  f32 fStack_5c;
  f32 fStack_58;
  f32 fStack_54;
  f32 fStack_50;
  f32 fStack_4c;
  f32 fStack_48;
  f32 fStack_44;
  u32 uStack_40;
  u64 uStack_38;
  
  iVar5 = (s32)param_1;
  fVar6 = *(f32 *)(iVar5 + 0x430);
  pfVar4 = *(f32 **)(iVar5 + 0x428);
  fVar6 = (f32)((s32)fVar6 * (u32)(0.01f < fVar6) | (u32)(0.01f >= fVar6) * 0x3c23d70a);
  *(u32 *)(iVar5 + 0x430) = (s32)fVar6 * (u32)(fVar6 < 0.9f) | (u32)(fVar6 >= 0.9f) * 0x3f666666;
  fVar8 = D_00486ECC;
  fVar6 = D_00486EC8;
  if (pfVar4 == (f32 *)0x0) {
    pfVar4 = *(f32 **)(iVar5 + 0x424);
    *(u64 *)(pfVar4 + 0x12) = *(u64 *)(pfVar4 + 0x12) & 0xfffffffffffffdffULL | 0x200;
  }
  else {
    *(u8 *)((s32)pfVar4 + 0x135) = 0;
    fVar7 = pfVar4[0x34];
    *(u64 *)(*(s32 *)(iVar5 + 0x428) + 0x48) =
         *(u64 *)(*(s32 *)(iVar5 + 0x428) + 0x48) & 0xfffffffffffffdffULL | 0x200;
    fVar6 = fVar6 + fVar7 * 0.00083333335f * fVar8;
    fVar6 = (f32)((s32)fVar6 * (u32)(fVar6 < 0.5f) | (u32)(fVar6 >= 0.5f) * 0x3f000000);
    *(u64 *)(*(s32 *)(iVar5 + 0x424) + 0x48) =
         *(u64 *)(*(s32 *)(iVar5 + 0x424) + 0x48) & 0xfffffffffffffdffULL;
  }
  if (pfVar4 != (f32 *)0x0) {
    fStack_180 = pfVar4[0xc];
    fStack_17c = pfVar4[0xd];
    fStack_178 = pfVar4[0xe];
    fStack_174 = pfVar4[0xf];
    if (*(f32 **)(iVar5 + 0x428) == pfVar4) {
      fVar8 = (f32)FUN_002277d8((s32)pfVar4);
      fStack_158 = (f32)FUN_00227800(*(u32 *)(iVar5 + 0x424));
      fStack_158 = fVar8 - fStack_158;
      fStack_160 = 0.0f;
      fStack_15c = 0.0f;
      fStack_180 = pfVar4[8] * fStack_158 + pfVar4[0xc];
      fStack_17c = pfVar4[9] * fStack_158 + pfVar4[0xd];
      fStack_174 = fStack_144;
      fStack_178 = pfVar4[10] * fStack_158 + pfVar4[0xe];
      fStack_150 = fStack_180;
      fStack_14c = fStack_17c;
      fStack_148 = fStack_178;
    }
    fStack_170 = fStack_180;
    fStack_16c = fStack_17c;
    fStack_168 = fStack_178;
    fStack_164 = fStack_174;
    lVar1 = FUN_00227828((u32*)param_1,&fStack_170,&fStack_190);
    if (lVar1 != 0) {
      fStack_170 = fStack_190 - fStack_180;
      fStack_16c = fStack_18c - fStack_17c;
      fStack_168 = fStack_188 - fStack_178;
      fStack_158 = pfVar4[0xe] + fStack_168;
      fStack_160 = pfVar4[0xc] + fStack_170;
      fStack_15c = pfVar4[0xd] + fStack_16c;
      CPlaceable_SetPosn(fStack_160,fStack_15c,fStack_158,(u64)pfVar4);
      fStack_120 = fStack_190 - *(f32 *)(iVar5 + 0x20);
      fStack_154 = pfVar4[0x53];
      fStack_140 = *(f32 *)(iVar5 + 0x20) - fStack_190;
      iVar2 = *(s32 *)(iVar5 + 0x420);
      fStack_14c = fStack_18c;
      fStack_144 = fStack_184;
      fStack_150 = fStack_190;
      fStack_148 = fStack_188;
      fStack_13c = *(f32 *)(iVar5 + 0x24) - fStack_18c;
      fStack_138 = *(f32 *)(iVar5 + 0x28) - fStack_188;
      fVar8 = *(f32 *)(iVar2 + 0x70) + *(f32 *)(iVar2 + 0x90);
      fVar7 = *(f32 *)(iVar2 + 0x74) + *(f32 *)(iVar2 + 0x94);
      fVar9 = *(f32 *)(iVar2 + 0x78) + *(f32 *)(iVar2 + 0x98);
      uStack_104 = uStack_d4;
      fStack_d8 = fVar8 * fStack_13c - fVar7 * fStack_140;
      fStack_dc = -fVar8 * fStack_138 + fVar9 * fStack_140;
      fStack_e0 = fVar7 * fStack_138 - fVar9 * fStack_13c;
      fStack_130 = fStack_e0 + *(f32 *)(iVar2 + 0x140) + *(f32 *)(iVar2 + 0x80);
      fVar8 = fStack_d8 + *(f32 *)(iVar2 + 0x148) + *(f32 *)(iVar2 + 0x88);
      fStack_12c = fStack_dc + *(f32 *)(iVar2 + 0x144) + *(f32 *)(iVar2 + 0x84);
      fStack_160 = pfVar4[0x50] - fStack_130;
      fStack_158 = pfVar4[0x52] - fVar8;
      uStack_128 = ((u64)*(u32*)&fVar8);
      fStack_15c = pfVar4[0x51] - fStack_12c;
      fStack_11c = fStack_18c - *(f32 *)(iVar5 + 0x24);
      fStack_118 = fStack_188 - *(f32 *)(iVar5 + 0x28);
      fVar7 = fStack_120 * fStack_120 + fStack_11c * fStack_11c + fStack_118 * fStack_118;
      if (fVar7 <= 0.0f) {
        fStack_120 = 1.0f;
      }
      else {
        fVar7 = 1.0f / sqrtf(fVar7);
        fStack_118 = fStack_118 * fVar7;
        fStack_120 = fStack_120 * fVar7;
        fStack_11c = fStack_11c * fVar7;
      }
      fVar7 = fStack_120 * fStack_160 + fStack_11c * fStack_15c + fStack_118 * fStack_158;
      if (0.0f < fVar7) {
        fStack_158 = fStack_158 - fVar7 * fStack_118;
        fStack_160 = fStack_160 - fVar7 * fStack_120;
        fStack_15c = fStack_15c - fVar7 * fStack_11c;
      }
      fStack_160 = fStack_160 + fStack_130;
      fStack_15c = fStack_15c + fStack_12c;
      fStack_158 = fStack_158 + fVar8;
      fStack_e8 = 1.0f - fVar6;
      fStack_10c = fStack_15c - pfVar4[0x51];
      fStack_110 = fStack_160 - pfVar4[0x50];
      fStack_108 = fStack_158 - pfVar4[0x52];
      fStack_ec = fStack_e8 * fStack_10c;
      fStack_f0 = fStack_e8 * fStack_110;
      fStack_e8 = fStack_e8 * fStack_108;
      fStack_f8 = pfVar4[0x52] + fStack_e8;
      fStack_fc = pfVar4[0x51] + fStack_ec;
      fStack_100 = pfVar4[0x50] + fStack_f0;
      SetFrictionMoveSpeed(pfVar4,&fStack_100);
      fStack_f0 = fVar6 * fStack_110;
      fStack_ec = fVar6 * fStack_10c;
      iVar2 = *(s32 *)(iVar5 + 0x420);
      fStack_e8 = fVar6 * fStack_108;
      fStack_100 = *(f32 *)(iVar2 + 0x140) - fStack_f0;
      fStack_f8 = *(f32 *)(iVar2 + 0x148) - fStack_e8;
      fStack_fc = *(f32 *)(iVar2 + 0x144) - fStack_ec;
      SetFrictionMoveSpeed(iVar2,&fStack_100);
      if (*(s32 *)(iVar5 + 0x428) == 0) {
        fVar8 = -fStack_120;
        fVar7 = -fStack_11c;
        fVar6 = -fStack_118;
        fStack_f0 = fStack_11c * pfVar4[6] + fVar6 * pfVar4[5];
        fStack_ec = fVar8 * pfVar4[6] - fVar6 * pfVar4[4];
        fStack_d8 = fVar8 * fStack_ec - fVar7 * fStack_f0;
        fStack_e8 = fStack_120 * pfVar4[5] + fVar7 * pfVar4[4];
        fStack_dc = fStack_120 * fStack_e8 + fVar6 * fStack_f0;
        fStack_e0 = fVar7 * fStack_e8 - fVar6 * fStack_ec;
        *pfVar4 = fStack_f0;
        pfVar4[1] = fStack_ec;
        pfVar4[2] = fStack_e8;
        pfVar4[4] = fStack_e0;
        pfVar4[5] = fStack_dc;
        pfVar4[6] = fStack_d8;
        pfVar4[8] = fVar8;
        pfVar4[9] = fVar7;
        pfVar4[10] = fVar6;
      }
      else {
        uStack_88 = uStack_88 & 0xfffffffffffffffeULL;
        fVar6 = -fStack_120;
        fStack_d0 = *pfVar4;
        fStack_cc = pfVar4[1];
        fStack_c8 = pfVar4[2];
        fStack_c4 = pfVar4[3];
        fVar7 = -fStack_11c;
        fVar8 = -fStack_118;
        fStack_c0 = pfVar4[4];
        fStack_bc = pfVar4[5];
        fStack_b8 = pfVar4[6];
        fStack_b4 = pfVar4[7];
        fStack_b0 = pfVar4[8];
        fStack_ac = pfVar4[9];
        fStack_a8 = pfVar4[10];
        fStack_a4 = pfVar4[0xb];
        fStack_a0 = pfVar4[0xc];
        fStack_9c = pfVar4[0xd];
        fStack_98 = pfVar4[0xe];
        fStack_94 = pfVar4[0xf];
        fStack_f0 = fStack_11c * pfVar4[6] + fVar8 * pfVar4[5];
        fStack_ec = fVar6 * pfVar4[6] - fVar8 * pfVar4[4];
        fStack_d8 = fVar6 * fStack_ec - fVar7 * fStack_f0;
        fStack_e8 = fStack_120 * pfVar4[5] + fVar7 * pfVar4[4];
        fStack_dc = fStack_120 * fStack_e8 + fVar8 * fStack_f0;
        fStack_e0 = fVar7 * fStack_e8 - fVar8 * fStack_ec;
        *pfVar4 = fStack_f0;
        pfVar4[1] = fStack_ec;
        pfVar4[2] = fStack_e8;
        pfVar4[4] = fStack_e0;
        pfVar4[5] = fStack_dc;
        pfVar4[6] = fStack_d8;
        pfVar4[8] = fVar6;
        pfVar4[9] = fVar7;
        pfVar4[10] = fVar8;
        uStack_38 = uStack_38 & 0xfffffffffffffffeULL;
        fStack_80 = *pfVar4;
        fStack_7c = pfVar4[1];
        fStack_78 = pfVar4[2];
        fStack_74 = pfVar4[3];
        fStack_70 = pfVar4[4];
        fStack_6c = pfVar4[5];
        fStack_68 = pfVar4[6];
        fStack_64 = pfVar4[7];
        fStack_60 = pfVar4[8];
        fStack_5c = pfVar4[9];
        fStack_58 = pfVar4[10];
        fStack_54 = pfVar4[0xb];
        fStack_50 = pfVar4[0xc];
        fStack_4c = pfVar4[0xd];
        fStack_48 = pfVar4[0xe];
        fStack_44 = pfVar4[0xf];
        *pfVar4 = fStack_80 * 0.1f + fStack_d0 * 0.9f;
        pfVar4[1] = fStack_7c * 0.1f + fStack_cc * 0.9f;
        pfVar4[2] = fStack_78 * 0.1f + fStack_c8 * 0.9f;
        pfVar4[4] = fStack_70 * 0.1f + fStack_c0 * 0.9f;
        pfVar4[5] = fStack_6c * 0.1f + fStack_bc * 0.9f;
        pfVar4[6] = fStack_68 * 0.1f + fStack_b8 * 0.9f;
        pfVar4[8] = fStack_60 * 0.1f + fStack_b0 * 0.9f;
        pfVar4[9] = fStack_5c * 0.1f + fStack_ac * 0.9f;
        pfVar4[10] = fStack_58 * 0.1f + fStack_a8 * 0.9f;
        uStack_40 = 0;
        uStack_90 = 0;
      }
      fStack_f8 = -fStack_118;
      fStack_fc = -fStack_11c;
      fStack_100 = -fStack_120;
      if ((f32 *)((u32*)pfVar4)[0x10] == (f32 *)0x0) {
        uVar3 = *(u64 *)(pfVar4 + 0x12);
      }
      else {
        *(f32 *)((u32*)pfVar4)[0x10] = *pfVar4;
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 4) = pfVar4[1];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 8) = pfVar4[2];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x10) = pfVar4[4];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x14) = pfVar4[5];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x18) = pfVar4[6];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x20) = pfVar4[8];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x24) = pfVar4[9];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x28) = pfVar4[10];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x30) = pfVar4[0xc];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x34) = pfVar4[0xd];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x38) = pfVar4[0xe];
        uVar3 = *(u64 *)(pfVar4 + 0x12);
      }
      if ((uVar3 & 0x80000000800ULL) != 0) {
        *(u64 *)(pfVar4 + 0x12) = uVar3 & 0xfffffffffffff7ffULL;
        CPhysical_AddToMovingList(pfVar4);
      }
    }
    pfVar4 = *(f32 **)(iVar5 + 0x428);
    if (pfVar4 == (f32 *)0x0) {
LAB_00226ee4:
      iVar2 = *(s32 *)(iVar5 + 0x424);
    }
    else {
      fStack_130 = 0.0f;
      uStack_128 = uStack_128 & 0xfffffffffffffffeULL;
      fStack_170 = *pfVar4;
      fStack_16c = pfVar4[1];
      fStack_168 = pfVar4[2];
      fStack_164 = pfVar4[3];
      fStack_160 = pfVar4[4];
      fStack_15c = pfVar4[5];
      fStack_158 = pfVar4[6];
      fStack_154 = pfVar4[7];
      fStack_150 = pfVar4[8];
      fStack_14c = pfVar4[9];
      fStack_148 = pfVar4[10];
      fStack_144 = pfVar4[0xb];
      fStack_140 = pfVar4[0xc];
      fStack_13c = pfVar4[0xd];
      fStack_138 = pfVar4[0xe];
      fStack_134 = pfVar4[0xf];
      SetFrictionMoveSpeed(*(u32 *)(iVar5 + 0x424),pfVar4 + 0x50);
      iVar2 = *(s32 *)(iVar5 + 0x428);
      fVar6 = (f32)FUN_002277d8(iVar2);
      fStack_108 = (f32)FUN_00227800(*(u32 *)(iVar5 + 0x424));
      fStack_108 = fVar6 - fStack_108;
      pfVar4 = *(f32 **)(iVar5 + 0x424);
      fStack_110 = 0.0f;
      fStack_10c = 0.0f;
      fStack_140 = *(f32 *)(iVar2 + 0x20) * fStack_108 + *(f32 *)(iVar2 + 0x30);
      fStack_13c = *(f32 *)(iVar2 + 0x24) * fStack_108 + *(f32 *)(iVar2 + 0x34);
      fStack_114 = fStack_f4;
      fStack_138 = *(f32 *)(iVar2 + 0x28) * fStack_108 + *(f32 *)(iVar2 + 0x38);
      fStack_134 = fStack_f4;
      *pfVar4 = fStack_170;
      pfVar4[1] = fStack_16c;
      pfVar4[2] = fStack_168;
      pfVar4[3] = fStack_164;
      pfVar4[4] = fStack_160;
      pfVar4[5] = fStack_15c;
      pfVar4[6] = fStack_158;
      pfVar4[7] = fStack_154;
      pfVar4[8] = fStack_150;
      pfVar4[9] = fStack_14c;
      pfVar4[10] = fStack_148;
      pfVar4[0xb] = fStack_144;
      pfVar4[0xc] = fStack_140;
      pfVar4[0xd] = fStack_13c;
      pfVar4[0xe] = fStack_138;
      pfVar4[0xf] = fStack_f4;
      if ((f32 *)((u32*)pfVar4)[0x10] != (f32 *)0x0) {
        *(f32 *)((u32*)pfVar4)[0x10] = *pfVar4;
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 4) = pfVar4[1];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 8) = pfVar4[2];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x10) = pfVar4[4];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x14) = pfVar4[5];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x18) = pfVar4[6];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x20) = pfVar4[8];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x24) = pfVar4[9];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x28) = pfVar4[10];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x30) = pfVar4[0xc];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x34) = pfVar4[0xd];
        *(f32 *)((s32)((u32*)pfVar4)[0x10] + 0x38) = pfVar4[0xe];
      }
      fStack_120 = fStack_140;
      fStack_11c = fStack_13c;
      fStack_118 = fStack_138;
      fStack_100 = fStack_140;
      fStack_fc = fStack_13c;
      fStack_f8 = fStack_138;
      if ((uStack_128 & 1) == 0) goto LAB_00226ee4;
      if (fStack_130 != 0.0f) {
        DestroyRwMatrix();
        goto LAB_00226ee4;
      }
      iVar2 = *(s32 *)(iVar5 + 0x424);
    }
    if (iVar2 == 0) {
      iVar2 = *(s32 *)(iVar5 + 0x428);
      goto LAB_00226f2c;
    }
    if ((*(u64 *)(iVar2 + 0x48) & 0x80000000800ULL) != 0) {
      *(u64 *)(iVar2 + 0x48) = *(u64 *)(iVar2 + 0x48) & 0xfffffffffffff7ffULL;
      CPhysical_AddToMovingList(*(u32 *)(iVar5 + 0x424));
    }
  }
  iVar2 = *(s32 *)(iVar5 + 0x428);
LAB_00226f2c:
  if (iVar2 == 0) {
    if (*(s32 *)(iVar5 + 0x42c) == 0) {
      FUN_00227008((u32*)param_1);
      FUN_00227e80((u32*)param_1);
    }
    else {
      *(s32 *)(iVar5 + 0x42c) = *(s32 *)(iVar5 + 0x42c) + -1;
    }
  }
  else {
    if ((*(u64 *)(iVar2 + 0x48) >> 0x35 & 1) == 0) {
      FUN_00227770(param_1);
      iVar2 = *(s32 *)(iVar5 + 0x428);
    }
    else {
      iVar2 = *(s32 *)(iVar5 + 0x428);
    }
    if (iVar2 != 0) {
      if ((*(u64 *)(iVar2 + 0x48) & 0x200000) == 0) {
        iVar5 = *(s32 *)(iVar5 + 0x428);
      }
      else {
        FUN_00227770(param_1);
        iVar5 = *(s32 *)(iVar5 + 0x428);
      }
      if ((((iVar5 != 0) && ((*(u64 *)(iVar5 + 0x48) & 0xe) == 4)) &&
          (*(s32 *)(iVar5 + 0x354) == 6)) && (*(s32 *)(iVar5 + 900) != 0)) {
        FUN_00227770(param_1);
      }
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00226360);
#endif
#ifdef NON_MATCHING
void FUN_00227008(u32 * param_1)
{
  s32 *piVar1;
  s32 iVar2;
  s32 iVar3;
  f32 fVar4;
  f32 fVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  
  piVar1 = ms_pVehiclePool;
  iVar2 = ((s32*)ms_pVehiclePool)[2];
  do {
    do {
      iVar2 = iVar2 + -1;
      if (iVar2 == -1) {
        return;
      }
      iVar3 = 0;
      if (((-1 < iVar2) && (iVar2 < piVar1[2])) && ((*(u8 *)(piVar1[1] + iVar2) & 0x80) == 0)) {
        iVar3 = *piVar1 + iVar2 * 0x8c0;
      }
    } while ((((iVar3 == 0) || ((*(u64 *)(iVar3 + 0x48) >> 0x35 & 1) == 0)) ||
             ((*(s32 *)(iVar3 + 0x354) != 0 && (*(s32 *)(iVar3 + 0x354) != 6)))) ||
            ((*(u64 *)(iVar3 + 0x48) & 0x200000) != 0));
    fVar4 = (f32)param_1[0x84];
    fVar6 = (f32)param_1[0x85];
    fVar5 = (f32)param_1[0x86];
    fVar7 = (f32)FUN_002277d8(iVar3);
    fVar9 = 0.0f;
    fVar4 = (*(f32 *)(iVar3 + 0x20) * fVar7 + *(f32 *)(iVar3 + 0x30)) - fVar4;
    fVar6 = (*(f32 *)(iVar3 + 0x24) * fVar7 + *(f32 *)(iVar3 + 0x34)) - fVar6;
    fVar7 = *(f32 *)(iVar3 + 0x28) * fVar7 + *(f32 *)(iVar3 + 0x38);
    fVar8 = fVar7 - fVar5;
  } while (1.5f <= sqrtf(fVar4 * fVar4 + fVar6 * fVar6 + fVar8 * fVar8));
  param_1[0x10a] = iVar3;
  CEntity_RegisterReference(iVar3,param_1 + 0x10a);
  *(u64 *)(param_1[0x10a] + 0xe8) = *(u64 *)(param_1[0x10a] + 0xe8) | 0x2000000000000000ULL;
  if (((s64)(*(u64 *)(iVar3 + 0x48) << 0x1c) >> 0x20 & 0x1fU) == 2) {
    *(u64 *)(iVar3 + 0x48) = *(u64 *)(iVar3 + 0x48) & 0xfffffffffffffe0fULL | 0x30;
    iVar2 = param_1[0x10a];
  }
  else {
    iVar2 = param_1[0x10a];
  }
  fVar4 = (f32)FUN_002277d8(iVar3);
  CPlaceable_SetPosn(*(f32 *)(iVar2 + 0x20) * fVar4 + *(f32 *)(iVar2 + 0x30),
               *(f32 *)(iVar2 + 0x24) * fVar4 + *(f32 *)(iVar2 + 0x34),
               *(f32 *)(iVar2 + 0x28) * fVar4 + *(f32 *)(iVar2 + 0x38),param_1[0x109]);
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffdffULL;
  fVar5 = fVar5 - fVar7;
  if (fVar9 < fVar5) {
    fVar4 = (f32)FUN_00225af0(*param_1);
    fVar4 = ((f32)param_1[0x10c] - fVar5 / fVar4) - (fVar4 * 0.03125f) / fVar4;
    param_1[0x10c] = (u32)(fVar4 < 0.01f) * 0x3c23d70a | (s32)fVar4 * (u32)(fVar4 >= 0.01f);
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227008);
#endif
#ifdef NON_MATCHING
void FUN_00227348(s32 param_1)
{
  u32 *puVar1;
  s64 lVar2;
  s32 iVar3;
  u32 uVar4;
  u32 uVar5;
  
  lVar2 = CCamera_IsSphereVisible(20.0f,0x6f44d0,param_1 + 0x120,0x6f4f70);
  if (lVar2 != 0) {
    puVar1 = TempBufferRenderVertices;
    iVar3 = 0x1f;
    do {
      *(u8 *)(puVar1 + 5) = 0x80;
      iVar3 = iVar3 + -1;
      *(u8 *)((s32)puVar1 + 0x15) = 0x80;
      *(u8 *)((s32)puVar1 + 0x16) = 0x80;
      *(u8 *)((s32)puVar1 + 0x17) = 100;
      uVar4 = *(u32 *)(param_1 + 0x24);
      uVar5 = *(u32 *)(param_1 + 0x28);
      *puVar1 = *(u32 *)(param_1 + 0x20);
      param_1 = param_1 + 0x10;
      puVar1[1] = uVar4;
      puVar1[2] = uVar5;
      puVar1 = puVar1 + 6;
    } while (-1 < iVar3);
    RwRenderStateSet(10,1);
    RwRenderStateSet(8,5);
    RwRenderStateSet(9,6);
    RwRenderStateSet(1,0);
    lVar2 = RwIm3DTransform(0x709650,0x20,0,0x18);
    if (lVar2 != 0) {
      RwIm3DRenderIndexedPrimitive(2,0x486ed0,0x3e);
      RwIm3DEnd();
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227348);
#endif
#ifdef NON_MATCHING
u32 FUN_00227448(u64 param_1)
{
  s32 iVar1;
  s64 lVar2;
  u32 *puVar3;
  f32 uStack_30;
  f32 uStack_2c;
  f32 uStack_28;
  u32 uStack_24;
  
  lVar2 = CStreaming_HasModelLoaded(9);
  if (lVar2 != 0) {
    puVar3 = (u32 *)param_1;
    uStack_30 = *puVar3;
    uStack_2c = puVar3[1];
    uStack_28 = puVar3[2];
    uStack_24 = puVar3[3];
    lVar2 = FUN_00225c20(D_00486F50 + 100,1,(u32*)&uStack_30,0,1);
    if (lVar2 != 0) {
      iVar1 = FUN_002b2908(6,3,param_1,0,1);
      *(u32 *)(iVar1 + 0x930) = 1;
      *(u64 *)(iVar1 + 0x48) = *(u64 *)(iVar1 + 0x48) & 0xfffffffffffffdffULL;
      *(u32 *)(iVar1 + 0x934) = D_00486F50 + 100;
      if (gAnimManager == 0) {
        CAnimManager_Alloc(0);
      }
      CAnimManager_BlendAnimation(4.0f,gAnimManager,*(u32 *)(iVar1 + 0x50),0,0xa7);
      D_00486F50 = D_00486F50 + 1 & 0xff;
      return 1;
    }
  }
  return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227448);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00227558);
#endif
#ifdef NON_MATCHING
void FUN_00227560(u32 * param_1)
{
  s32 iVar1;
  u64 uVar2;
  s64 lVar3;
  u16 uVar4;
  
  if (param_1[0x109] != 0) {
    return;
  }
  iVar1 = *param_1;
  if (iVar1 == 3) {
    uVar4 = *(u16 *)(D_0048A040 + 0x8c);
  }
  else if (iVar1 < 4) {
    if (iVar1 != 2) {
      return;
    }
    uVar4 = *(u16 *)(D_0048A040 + 0x90);
  }
  else {
    if (iVar1 != 4) {
      return;
    }
    uVar4 = *(u16 *)(D_0048A040 + 0x8e);
  }
  uVar2 = FUN_00131380(0x1f0);
  lVar3 = FUN_00130f40(uVar2,uVar4,1);
  param_1[0x109] = (s32)lVar3;
  if (lVar3 != 0) {
    CEntity_RegisterReference(lVar3,param_1 + 0x109);
  }
  CPlaceable_SetPosn(param_1[0x84],param_1[0x85],param_1[0x86],param_1[0x109]);
  *(u8 *)(param_1[0x109] + 0x1dc) = 5;
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffdffULL | 0x200
  ;
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffe0fULL | 0x30;
  CWorld_Add(param_1[0x109]);
  *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffff7ffULL;
  CPhysical_AddToMovingList(param_1[0x109]);
  param_1[0x10b] = 0;
  param_1[0x10a] = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227560);
#endif
#ifdef NON_MATCHING
void FUN_002276a8(s32 param_1)
{
  u32 uStack_4;
  
  *(u32 *)(param_1 + 0x220) = 0;
  *(u32 *)(param_1 + 0x224) = 0;
  *(u32 *)(param_1 + 0x228) = 0;
  *(u32 *)(param_1 + 0x22c) = uStack_4;
  *(u32 *)(param_1 + 0x430) = 0x3f000000;
  *(u32 *)(param_1 + 8) = 1;
  *(u32 *)(param_1 + 0xc) = 0;
  *(u32 *)(param_1 + 0x424) = 0;
  *(u32 *)(param_1 + 0x428) = 0;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002276a8);
#endif
#ifdef NON_MATCHING
void FUN_00227700(u32 * param_1)
{
  s32 iVar1;
  
  *param_1 = 0;
  if (param_1[0x10a] == 0) {
    iVar1 = param_1[0x109];
  }
  else {
    FUN_00227770();
    iVar1 = param_1[0x109];
  }
  if (iVar1 == 0) {
    param_1[1] = 0;
  }
  else {
    CWorld_Remove(iVar1,1);
    iVar1 = param_1[0x109];
    if (iVar1 == 0) {
      param_1[0x109] = 0;
    }
    else {
      (**(u64 (**)(...))(*(s32 *)(iVar1 + 0x5c) + 0x10))(iVar1,3);
      param_1[0x109] = 0;
    }
    param_1[1] = 0;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227700);
#endif
#ifdef NON_MATCHING
void FUN_00227770(s32 param_1)
{
  s32 iVar1;
  
  iVar1 = *(s32 *)(param_1 + 0x428);
  if (iVar1 == 0) {
    iVar1 = *(s32 *)(param_1 + 0x424);
  }
  else {
    *(u64 *)(iVar1 + 0xe8) = *(u64 *)(iVar1 + 0xe8) & 0xdfffffffffffffffULL;
    *(u32 *)(param_1 + 0x428) = 0;
    iVar1 = *(s32 *)(param_1 + 0x424);
  }
  *(u64 *)(iVar1 + 0x48) = *(u64 *)(iVar1 + 0x48) & 0xfffffffffffffdffULL | 0x200;
  *(u32 *)(param_1 + 0x42c) = 0x3c;
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227770);
#endif
f32 FUN_002277d8(s32 param_1)
{
  return *(f32 *)
          (*(s32 *)(*(s32 *)(*(s16 *)(param_1 + 0x56) * 4 + ms_modelInfoPtrs) + 0x14) + 0x28);
}
f32 FUN_00227800(s32 param_1)
{
  return *(f32 *)
          (*(s32 *)(*(s32 *)(*(s16 *)(param_1 + 0x56) * 4 + ms_modelInfoPtrs) + 0x14) + 0x18);
}
#ifdef NON_MATCHING
u32 FUN_00227828(u32 * param_1, f32 * param_2, f32 * param_3)
{
  bool bVar1;
  u32 uVar2;
  f32 *pfVar3;
  s32 iVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  f32 fStack_80;
  f32 fStack_7c;
  f32 fStack_78;
  f32 fStack_64;
  f32 fStack_54;
  
  fVar8 = (f32)FUN_00225af0(*param_1);
  fVar10 = (f32)param_1[8];
  fStack_80 = *param_2 - fVar10;
  fVar6 = (f32)param_1[9];
  fVar8 = fVar8 * 0.03125f;
  fStack_7c = param_2[1] - fVar6;
  fVar7 = (f32)param_1[10];
  fStack_78 = param_2[2] - fVar7;
  *(f32*)&param_1[0x84] = *param_2;
  fVar9 = sqrtf(fStack_80 * fStack_80 + fStack_7c * fStack_7c + fStack_78 * fStack_78);
  *(f32*)&param_1[0x85] = param_2[1];
  *(f32*)&param_1[0x86] = param_2[2];
  *(f32*)&param_1[0x87] = param_2[3];
  if (fVar9 < fVar8 * 31.0f) {
    iVar5 = 1;
    do {
      iVar4 = 0x1f;
      pfVar3 = (f32 *)(param_1 + 0x80);
      do {
        fVar7 = *pfVar3;
        fVar6 = pfVar3[1];
        fVar9 = pfVar3[2];
        if (fVar8 < sqrtf((pfVar3[4] - *pfVar3) * (pfVar3[4] - *pfVar3) +
                         (pfVar3[5] - pfVar3[1]) * (pfVar3[5] - pfVar3[1]) +
                         (pfVar3[6] - pfVar3[2]) * (pfVar3[6] - pfVar3[2]))) {
          fVar10 = fVar8 / sqrtf((pfVar3[4] - *pfVar3) * (pfVar3[4] - *pfVar3) +
                                (pfVar3[5] - pfVar3[1]) * (pfVar3[5] - pfVar3[1]) +
                                (pfVar3[6] - pfVar3[2]) * (pfVar3[6] - pfVar3[2]));
          fVar13 = pfVar3[4] + fVar10 * (*pfVar3 - pfVar3[4]);
          fVar11 = pfVar3[5] + fVar10 * (pfVar3[1] - pfVar3[5]);
          fVar10 = pfVar3[6] + fVar10 * (pfVar3[2] - pfVar3[6]);
          *pfVar3 = fVar13;
          pfVar3[1] = fVar11;
          pfVar3[2] = fVar10;
          pfVar3[3] = fStack_54;
          fVar12 = 1.0f / ms_fTimeStep;
          pfVar3[0x80] = fVar12 * (fVar13 - fVar7);
          pfVar3[0x81] = fVar12 * (fVar11 - fVar6);
          pfVar3[0x82] = fVar12 * (fVar10 - fVar9);
          pfVar3[0x83] = fStack_54;
        }
        else {
          pfVar3 = (f32 *)(param_1 + 4);
          iVar4 = 0;
        }
        iVar4 = iVar4 + -1;
        pfVar3 = pfVar3 + -4;
      } while (1 < iVar4);
      pfVar3 = (f32 *)(param_1 + 0xc);
      iVar4 = 0x1d;
      do {
        fVar9 = *pfVar3 - pfVar3[-4];
        fVar10 = pfVar3[1] - pfVar3[-3];
        fVar7 = pfVar3[2] - pfVar3[-2];
        fVar6 = sqrtf(fVar9 * fVar9 + fVar10 * fVar10 + fVar7 * fVar7);
        if (fVar8 < fVar6) {
          fVar6 = fVar8 / fVar6;
          pfVar3[3] = fStack_54;
          pfVar3[2] = pfVar3[-2] + fVar6 * fVar7;
          *pfVar3 = pfVar3[-4] + fVar6 * fVar9;
          pfVar3[1] = pfVar3[-3] + fVar6 * fVar10;
        }
        iVar4 = iVar4 + -1;
        pfVar3 = pfVar3 + 4;
      } while (-1 < iVar4);
      bVar1 = iVar5 < 6;
      iVar5 = iVar5 + 1;
    } while (bVar1);
    pfVar3 = (f32 *)(param_1 + 0x80);
    iVar5 = 0x1f;
    do {
      fVar13 = pfVar3[4];
      fVar12 = pfVar3[5];
      fVar6 = fVar13 - *pfVar3;
      fVar10 = fVar12 - pfVar3[1];
      fVar7 = pfVar3[6];
      fVar9 = fVar7 - pfVar3[2];
      fVar6 = sqrtf(fVar6 * fVar6 + fVar10 * fVar10 + fVar9 * fVar9);
      if (fVar6 <= fVar8) break;
      fVar6 = fVar8 / fVar6;
      pfVar3[3] = fStack_54;
      iVar5 = iVar5 + -1;
      pfVar3[2] = fVar7 + fVar6 * (pfVar3[2] - fVar7);
      *pfVar3 = fVar13 + fVar6 * (*pfVar3 - fVar13);
      pfVar3[1] = fVar12 + fVar6 * (pfVar3[1] - fVar12);
      pfVar3 = pfVar3 + -4;
    } while (1 < iVar5);
    uVar2 = 0;
  }
  else {
    fVar9 = (fVar8 * 31.0f) / fVar9;
    pfVar3 = (f32 *)(param_1 + 0xc);
    iVar5 = 1;
    param_3[3] = fStack_64;
    *param_3 = fVar10 + fVar9 * fStack_80;
    param_3[2] = fVar7 + fVar9 * fStack_78;
    param_3[1] = fVar6 + fVar9 * fStack_7c;
    do {
      fVar9 = fStack_80 * fStack_80 + fStack_7c * fStack_7c + fStack_78 * fStack_78;
      if (fVar9 <= 0.0f) {
        fStack_80 = 1.0f;
      }
      else {
        fVar9 = 1.0f / sqrtf(fVar9);
        fStack_78 = fStack_78 * fVar9;
        fStack_80 = fStack_80 * fVar9;
        fStack_7c = fStack_7c * fVar9;
      }
      fVar9 = (f32)iVar5;
      iVar5 = iVar5 + 1;
      fStack_80 = fStack_80 * fVar8;
      fStack_7c = fStack_7c * fVar8;
      pfVar3[3] = fStack_64;
      fStack_78 = fStack_78 * fVar8;
      *pfVar3 = fVar10 + fVar9 * fStack_80;
      pfVar3[1] = fVar6 + fVar9 * fStack_7c;
      pfVar3[2] = fVar7 + fVar9 * fStack_78;
      pfVar3 = pfVar3 + 4;
    } while (iVar5 < 0x20);
    uVar2 = 1;
  }
  return uVar2;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227828);
#endif
#ifdef NON_MATCHING
void FUN_00227e80(u32 * param_1)
{
  s32 iVar1;
  f32 *pfVar2;
  s32 *piVar3;
  u64 uVar4;
  s32 iVar5;
  f32 fVar6;
  f32 fVar7;
  f32 fVar8;
  f32 fVar9;
  f32 fVar10;
  f32 fVar11;
  f32 fVar12;
  f32 fVar13;
  f32 fVar14;
  f32 fVar15;
  
  piVar3 = ms_pObjectPool;
  if (param_1[0x10a] == 0) {
    iVar1 = ms_pObjectPool[2];
    do {
      do {
        iVar1 = iVar1 + -1;
        if (iVar1 == -1) {
          return;
        }
        iVar5 = 0;
        if (((-1 < iVar1) && (iVar1 < piVar3[2])) && ((*(u8 *)(piVar3[1] + iVar1) & 0x80) == 0)) {
          iVar5 = *piVar3 + iVar1 * 0x220;
        }
      } while (((iVar5 == 0) || ((*(u64 *)(iVar5 + 0x48) >> 0x35 & 1) == 0)) ||
              (iVar5 == param_1[0x109]));
      fVar9 = (f32)FUN_002277d8(iVar5);
      fVar12 = *(f32 *)(iVar5 + 0x20);
      fVar6 = *(f32 *)(iVar5 + 0x30);
      fVar15 = (f32)param_1[0x84];
      fVar7 = *(f32 *)(iVar5 + 0x24);
      fVar13 = *(f32 *)(iVar5 + 0x34);
      fVar14 = *(f32 *)(iVar5 + 0x28) * fVar9 + *(f32 *)(iVar5 + 0x38);
      fVar10 = (f32)param_1[0x85];
      fVar8 = (f32)param_1[0x86];
      fVar11 = (f32)FUN_00227800(param_1[0x109]);
      pfVar2 = (f32 *)param_1[0x109];
      fVar8 = fVar8 + pfVar2[2] * 0.0f + pfVar2[6] * 0.0f + pfVar2[10] * fVar11;
      fVar6 = (fVar12 * fVar9 + fVar6) -
              (fVar15 + *pfVar2 * 0.0f + pfVar2[4] * 0.0f + pfVar2[8] * fVar11);
      fVar7 = (fVar7 * fVar9 + fVar13) -
              (fVar10 + pfVar2[1] * 0.0f + pfVar2[5] * 0.0f + pfVar2[9] * fVar11);
      fVar9 = fVar14 - fVar8;
    } while (1.5f <= sqrtf(fVar6 * fVar6 + fVar7 * fVar7 + fVar9 * fVar9));
    param_1[0x10a] = iVar5;
    if (iVar5 != 0) {
      CEntity_RegisterReference(iVar5,param_1 + 0x10a);
    }
    *(u64 *)(param_1[0x10a] + 0xe8) = *(u64 *)(param_1[0x10a] + 0xe8) | 0x2000000000000000ULL;
    iVar1 = param_1[0x10a];
    fVar6 = (f32)FUN_002277d8(iVar5);
    fVar7 = (f32)FUN_00227800(param_1[0x109]);
    fVar6 = fVar6 - fVar7;
    CPlaceable_SetPosn(*(f32 *)(iVar1 + 0x20) * fVar6 + *(f32 *)(iVar1 + 0x30),
                 *(f32 *)(iVar1 + 0x24) * fVar6 + *(f32 *)(iVar1 + 0x34),
                 *(f32 *)(iVar1 + 0x28) * fVar6 + *(f32 *)(iVar1 + 0x38),param_1[0x109]);
    *(u64 *)(param_1[0x109] + 0x48) = *(u64 *)(param_1[0x109] + 0x48) & 0xfffffffffffffdffULL;
    uVar4 = *(u64 *)(param_1[0x10a] + 0x48);
    if ((uVar4 & 0x80000000800ULL) != 0) {
      *(u64 *)(param_1[0x10a] + 0x48) = uVar4 & 0xfffffffffffff7ffULL;
      CPhysical_AddToMovingList(param_1[0x10a]);
    }
    *(u64 *)(param_1[0x10a] + 0x48) =
         *(u64 *)(param_1[0x10a] + 0x48) & 0xfffffffffffffe0fULL | 0x30;
    *(u64 *)(param_1[0x10a] + 0x48) =
         *(u64 *)(param_1[0x10a] + 0x48) & 0xfffffffffffffdffULL | 0x200;
    FUN_00132318(iVar5);
    fVar8 = fVar8 - fVar14;
    if (0.0f < fVar8) {
      fVar6 = (f32)FUN_00225af0(*param_1);
      fVar7 = (f32)FUN_00225af0(*param_1);
      fVar6 = ((f32)param_1[0x10c] - fVar8 / fVar6) - (fVar7 * 0.03125f) / fVar6;
      param_1[0x10c] = (u32)(fVar6 < 0.01f) * 0x3c23d70a | (s32)fVar6 * (u32)(fVar6 >= 0.01f);
    }
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00227e80);
#endif
void FUN_00228328(s64 param_1, s64 param_2)
{
  u32 *puVar1;
  s32 iVar2;
  
  if ((param_2 == 0xffff) && (param_1 != 0)) {
    iVar2 = 7;
    puVar1 = D_00505C00;
    do {
      iVar2 = iVar2 + -1;
      FUN_00226000((u64)puVar1);
      puVar1 = puVar1 + 0x110;
    } while (iVar2 != -1);
  }
  return;
}
void FUN_00228388(u64 _a0, u64 _a1)
{
  FUN_00228328(1,0xffff);
  return;
}
__asm__(".balign 8\n");
#ifdef NON_MATCHING
u64 FUN_002283a8(u64 param_1)
{
  u16 *puVar1;
  
  puVar1 = (u16 *)param_1;
  *puVar1 = 0;
  *(u32 *)(puVar1 + 2) = 0;
  *(u32 *)(puVar1 + 4) = 0;
  *(u32 *)(puVar1 + 8) = 0;
  return param_1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002283a8);
#endif
#ifdef NON_MATCHING
u16 FUN_002283c8(u32 param_1, u16 * param_2, u64 param_3, u64 param_4, u64 param_5)
{
  u16 uVar1;
  u32 *puVar2;
  u32 uVar3;
  u32 uVar4;
  u32 *puVar5;
  s32 iVar6;
  u64 uVar7;
  s32 *piVar8;
  u32 *puVar9;
  u16 *puVar10;
  s32 iStack_5c;
  s32 aiStack_58 [2];
  
  puVar10 = param_2 + 2;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1 & 0x7fff;
  uVar7 = AllocMemory(0x40);
  uVar3 = FUN_00228648(param_1,uVar7,uVar1,(u32*)param_3,(u32*)param_4,param_5);
  puVar9 = *(u32 **)(param_2 + 4);
  if (puVar9 == *(u32 **)(param_2 + 8)) {
    aiStack_58[0] = 1;
    iStack_5c = *(s32 *)(param_2 + 4) - *(s32 *)(param_2 + 2) >> 2;
    piVar8 = aiStack_58;
    if (iStack_5c != 0) {
      piVar8 = &iStack_5c;
    }
    uVar4 = (iStack_5c + *piVar8) * 4;
    if (iStack_5c + *piVar8 == 0) {
      puVar5 = (u32 *)0x0;
      uVar4 = 0;
    }
    else if (uVar4 < 0x101) {
      puVar5 = (u32 *)StlPoolAlloc(uVar4);
    }
    else {
      puVar5 = (u32 *)AllocMemory(uVar4);
    }
    puVar2 = *(u32 **)puVar10;
    if (puVar9 == puVar2) {
      puVar9 = puVar5;
    }
    else {
      iVar6 = MemMoveBytes(puVar5,puVar2,(s32)puVar9 - (s32)puVar2);
      puVar9 = (u32 *)(iVar6 + ((s32)puVar9 - (s32)puVar2));
    }
    iVar6 = aiStack_58[0];
    if (aiStack_58[0] == 0) {
      iVar6 = *(s32 *)(param_2 + 8);
    }
    else {
      do {
        iVar6 = iVar6 + -1;
        *puVar9 = uVar3;
        puVar9 = puVar9 + 1;
      } while (iVar6 != 0);
      iVar6 = *(s32 *)(param_2 + 8);
    }
    if (*(s32 *)puVar10 != 0) {
      if ((u32)((iVar6 - *(s32 *)puVar10 >> 2) << 2) < 0x101) {
        StlPoolFree();
      }
      else {
        FreeMemory();
      }
    }
    *(u32 **)puVar10 = puVar5;
    *(u32 *)(param_2 + 8) = uVar4 + (s32)puVar5;
    *(u32 **)(param_2 + 4) = puVar9;
  }
  else {
    if (puVar9 != (u32 *)0x0) {
      *puVar9 = uVar3;
    }
    *(s32 *)(param_2 + 4) = *(s32 *)(param_2 + 4) + 4;
  }
  return uVar1;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002283c8);
#endif
#ifdef NON_MATCHING
void FUN_002285a8(s32 param_1, u64 param_2)
{
  u16 *puVar1;
  u32 *puVar2;
  s32 iVar3;
  u32 *puVar4;
  u32 *puVar5;
  
  puVar5 = *(u32 **)(param_1 + 4);
  if (puVar5 != *(u32 **)(param_1 + 8)) {
    puVar1 = (u16 *)*puVar5;
    while (*puVar1 != param_2) {
      puVar5 = puVar5 + 1;
      if (puVar5 == *(u32 **)(param_1 + 8)) {
        return;
      }
      puVar1 = (u16 *)*puVar5;
    }
    FreeMemory();
    puVar2 = *(u32 **)(param_1 + 8);
    puVar4 = puVar5 + 1;
    if (puVar4 == puVar2) {
      iVar3 = *(s32 *)(param_1 + 8);
    }
    else {
      if (puVar2 != puVar4) {
        MemMoveBytes(puVar5,puVar4,(s32)puVar2 - (s32)puVar4);
      }
      iVar3 = *(s32 *)(param_1 + 8);
    }
    *(s32 *)(param_1 + 8) = iVar3 + -4;
  }
  return;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_002285a8);
INCLUDE_ASM("asm/nonmatchings/tasks", func_00228640);
#endif
#ifdef NON_MATCHING
u64 FUN_00228648(u32 param_1, u64 param_2, u16 param_3, u32 * param_4, u32 * param_5, u32 param_6)
{
  u16 *puVar1;
  u32 uVar2;
  
  puVar1 = (u16 *)param_2;
  *puVar1 = param_3;
  *(u32 *)(puVar1 + 8) = *param_4;
  *(u32 *)(puVar1 + 10) = param_4[1];
  *(u32 *)(puVar1 + 0xc) = param_4[2];
  *(u32 *)(puVar1 + 0xe) = param_4[3];
  *(u32 *)(puVar1 + 0x10) = *param_5;
  *(u32 *)(puVar1 + 0x12) = param_5[1];
  *(u32 *)(puVar1 + 0x14) = param_5[2];
  *(u32 *)(puVar1 + 0x16) = param_5[3];
  *(u32 *)(puVar1 + 0x18) = param_1;
  *(char *)(puVar1 + 0x1a) = (char)((u32)param_6 >> 0x10);
  *(char *)((s32)puVar1 + 0x35) = (char)((u32)param_6 >> 8);
  *(char *)(puVar1 + 0x1b) = (char)param_6;
  if (*(f32 *)(puVar1 + 0xc) <= -100.0f) {
    uVar2 = CWorld_FindGroundZForCoord(*(u32 *)(puVar1 + 8),*(u32 *)(puVar1 + 10));
    *(u32 *)(puVar1 + 0xc) = uVar2;
  }
  return param_2;
}
#else
INCLUDE_ASM("asm/nonmatchings/tasks", FUN_00228648);
INCLUDE_ASM("asm/nonmatchings/tasks", func_002286F8);
#endif