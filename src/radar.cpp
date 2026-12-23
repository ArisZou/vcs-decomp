#include "common.h"
#include "CVector.h"
#include "waypoints.h"
#include "CAutomobile.h"
#include "CPed.h"
#include "CObject.h"
#include "CRect.h"
#include "CModelInfo.h"
#include "CCamera.h"
#include "CSpecialCarEntity.h"
#include "CStats.h"

extern "C" {

extern u32 gRadar_00481924 __asm__("D_00481924");
extern s32 gRadar_00481928 __asm__("D_00481928");
extern void* ms_pPedPool __asm__("D_00487A94");
extern void* ms_pVehiclePool __asm__("D_00487A98");
extern void* ms_pObjectPool __asm__("D_00487AA4");
extern u32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
extern u32 CGame_currArea __asm__("D_00489F7C");
extern void* gTextObject __asm__("D_0048A2A0");
extern CEmpireMgr* gpEmpireMgr __asm__("D_0048F050");
extern void* TheHud __asm__("D_0048F374");
extern void* gpMenuPrefs __asm__("D_0048F3D0");
extern CRadar* gRadar __asm__("D_0048F548");
extern u8 gRadar_0048F550[] __asm__("D_0048F550");
extern s32 gRadar_0049A730 __asm__("D_0049A730");
extern f32 gRadar_0049A760 __asm__("D_0049A760");
extern f32 gRadar_0049A764 __asm__("D_0049A764");
extern f32 gRadar_0049A788 __asm__("D_0049A788");
extern f32 gRadar_0049A78C __asm__("D_0049A78C");
extern f32 gRadar_0049A790 __asm__("D_0049A790");
extern const char gRadar_0049A478[] __asm__("D_0049A478");
extern const char gRadar_0049A480[] __asm__("D_0049A480");
extern const char gRadar_0049A488[] __asm__("D_0049A488");
extern const char gRadar_0049A490[] __asm__("D_0049A490");
extern const char gRadar_0049A498[] __asm__("D_0049A498");
extern const char gRadar_0049A4A0[] __asm__("D_0049A4A0");
extern const char gRadar_0049A4A8[] __asm__("D_0049A4A8");
extern const char gRadar_0049A4B0[] __asm__("D_0049A4B0");
extern const char gRadar_0049A4B8[] __asm__("D_0049A4B8");
extern const char gRadar_0049A4C0[] __asm__("D_0049A4C0");
extern const char gRadar_0049A4C8[] __asm__("D_0049A4C8");
extern const char gRadar_0049A4D0[] __asm__("D_0049A4D0");
extern const char gRadar_0049A4D8[] __asm__("D_0049A4D8");
extern const char gRadar_0049A4E0[] __asm__("D_0049A4E0");
extern const char gRadar_0049A4E8[] __asm__("D_0049A4E8");
extern const char gRadar_0049A4F0[] __asm__("D_0049A4F0");
extern const char gRadar_0049A4F8[] __asm__("D_0049A4F8");
extern const char gRadar_0049A500[] __asm__("D_0049A500");
extern const char gRadar_0049A508[] __asm__("D_0049A508");
extern const char gRadar_0049A510[] __asm__("D_0049A510");
extern const char gRadar_0049A518[] __asm__("D_0049A518");
extern const char gRadar_0049A520[] __asm__("D_0049A520");
extern const char gRadar_0049A528[] __asm__("D_0049A528");
extern const char gRadar_0049A530[] __asm__("D_0049A530");
extern const char gRadar_0049A538[] __asm__("D_0049A538");
extern const char gRadar_0049A540[] __asm__("D_0049A540");
extern const char gRadar_0049A548[] __asm__("D_0049A548");
extern const char gRadar_0049A550[] __asm__("D_0049A550");
extern const char gRadar_0049A558[] __asm__("D_0049A558");
extern const char gRadar_0049A560[] __asm__("D_0049A560");
extern const char gRadar_0049A568[] __asm__("D_0049A568");
extern const char gRadar_0049A570[] __asm__("D_0049A570");
extern const char gRadar_0049A578[] __asm__("D_0049A578");
extern const char gRadar_0049A580[] __asm__("D_0049A580");
extern const char gRadar_0049A798[] __asm__("D_0049A798");
extern const char gRadar_0049A7A0[] __asm__("D_0049A7A0");
extern const char gRadar_0049A7A8[] __asm__("D_0049A7A8");
extern const char gRadar_0049A7B0[] __asm__("D_0049A7B0");
extern const char gRadar_0049A7C0[] __asm__("D_0049A7C0");
extern const char gRadar_0049A7D0[] __asm__("D_0049A7D0");
extern const char gRadar_0049A7E0[] __asm__("D_0049A7E0");
extern const char gRadar_0049A7E8[] __asm__("D_0049A7E8");
extern const char gRadar_0049A7F0[] __asm__("D_0049A7F0");
extern u8 gRadar_0049A808[] __asm__("D_0049A808");
extern u32 gRadar_0049A810 __asm__("D_0049A810");
extern u32 gRadar_0049A818 __asm__("D_0049A818");
extern u32 gRadar_0049A820 __asm__("D_0049A820");
extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u8 gRadar_004CD120 __asm__("D_004CD120");
extern u8 CHud_m_HideRadar __asm__("D_004CD121");
extern CRadarSprite* gRadar_004D3D88[] __asm__("D_004D3D88");
extern f32 gRadar_004D3E68 __asm__("D_004D3E68");
extern f32 gRadar_004D3E6C __asm__("D_004D3E6C");
extern f32 gRadar_004D3E70 __asm__("D_004D3E70");
extern f32 gRadar_004D3E74 __asm__("D_004D3E74");
extern f32 gRadar_004D3E78 __asm__("D_004D3E78");
extern u8 gRadar_004D3E80[] __asm__("D_004D3E80");
extern u8 gRadar_004D3EA0[] __asm__("D_004D3EA0");
extern f32 TheCamera_m_matrix_up_x __asm__("D_006F44E0");
extern f32 TheCamera_m_matrix_up_y __asm__("D_006F44E4");
extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
extern u32 gRadar_006F44EC __asm__("D_006F44EC");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern u16 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 TheCamera_Cams[] __asm__("D_006F4540");
extern u8 gRadar_006F4590[] __asm__("D_006F4590");
extern u8 gRadar_006F45B0[] __asm__("D_006F45B0");
extern u32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
extern u32 gRadar_006F4D18 __asm__("D_006F4D18");
extern u32 gRadar_006EDF00 __asm__("D_006EDF00");
extern void* gRadar_006EDD90[] __asm__("D_006EDD90");
extern void* gRadar_006EDD94[] __asm__("D_006EDD94");
extern void* GsState __asm__("D_006EDCA0");
extern u8 gRadar_0072A510 __asm__("D_0072A510");
extern u8 gRadar_00746578 __asm__("D_00746578");

extern const char gRadar_0049A138[] __asm__("D_0049A138");
extern const char gRadar_0049A140[] __asm__("D_0049A140");
extern const char gRadar_0049A150[] __asm__("D_0049A150");
extern const char gRadar_0049A158[] __asm__("D_0049A158");
extern const char gRadar_0049A168[] __asm__("D_0049A168");
extern const char gRadar_0049A170[] __asm__("D_0049A170");
extern const char gRadar_0049A180[] __asm__("D_0049A180");
extern const char gRadar_0049A190[] __asm__("D_0049A190");
extern const char gRadar_0049A1A0[] __asm__("D_0049A1A0");
extern const char gRadar_0049A1A8[] __asm__("D_0049A1A8");
extern const char gRadar_0049A1B0[] __asm__("D_0049A1B0");
extern const char gRadar_0049A1C0[] __asm__("D_0049A1C0");
extern const char gRadar_0049A1D0[] __asm__("D_0049A1D0");
extern const char gRadar_0049A1E0[] __asm__("D_0049A1E0");
extern const char gRadar_0049A1E8[] __asm__("D_0049A1E8");
extern const char gRadar_0049A1F8[] __asm__("D_0049A1F8");
extern const char gRadar_0049A208[] __asm__("D_0049A208");
extern const char gRadar_0049A218[] __asm__("D_0049A218");
extern const char gRadar_0049A220[] __asm__("D_0049A220");
extern const char gRadar_0049A228[] __asm__("D_0049A228");
extern const char gRadar_0049A238[] __asm__("D_0049A238");
extern const char gRadar_0049A248[] __asm__("D_0049A248");
extern const char gRadar_0049A258[] __asm__("D_0049A258");
extern const char gRadar_0049A268[] __asm__("D_0049A268");
extern const char gRadar_0049A278[] __asm__("D_0049A278");
extern const char gRadar_0049A288[] __asm__("D_0049A288");
extern const char gRadar_0049A298[] __asm__("D_0049A298");
extern const char gRadar_0049A2A8[] __asm__("D_0049A2A8");
extern const char gRadar_0049A2B8[] __asm__("D_0049A2B8");
extern const char gRadar_0049A2C8[] __asm__("D_0049A2C8");
extern const char gRadar_0049A2D8[] __asm__("D_0049A2D8");
extern const char gRadar_0049A2F0[] __asm__("D_0049A2F0");
extern const char gRadar_0049A308[] __asm__("D_0049A308");
extern const char gRadar_0049A318[] __asm__("D_0049A318");
extern const char gRadar_0049A328[] __asm__("D_0049A328");
extern const char gRadar_0049A338[] __asm__("D_0049A338");
extern const char gRadar_0049A348[] __asm__("D_0049A348");
extern const char gRadar_0049A358[] __asm__("D_0049A358");
extern const char gRadar_0049A368[] __asm__("D_0049A368");
extern const char gRadar_0049A378[] __asm__("D_0049A378");
extern const char gRadar_0049A388[] __asm__("D_0049A388");
extern const char gRadar_0049A398[] __asm__("D_0049A398");
extern const char gRadar_0049A3A8[] __asm__("D_0049A3A8");
extern const char gRadar_0049A3B8[] __asm__("D_0049A3B8");
extern const char gRadar_0049A3C8[] __asm__("D_0049A3C8");
extern const char gRadar_0049A3D8[] __asm__("D_0049A3D8");
extern const char gRadar_0049A3E8[] __asm__("D_0049A3E8");
extern const char gRadar_0049A3F8[] __asm__("D_0049A3F8");
extern const char gRadar_0049A408[] __asm__("D_0049A408");
extern const char gRadar_0049A418[] __asm__("D_0049A418");
extern const char gRadar_0049A428[] __asm__("D_0049A428");
extern const char gRadar_0049A438[] __asm__("D_0049A438");
extern const char gRadar_0049A448[] __asm__("D_0049A448");
extern const char gRadar_0049A458[] __asm__("D_0049A458");
extern const char gRadar_0049A468[] __asm__("D_0049A468");

void RadarFn_0016c4b0(f32 size, f32 pulseFraction, f32 brightness, u32 id, u16 type,
                  CVectorPad* pos, u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod,
                  s16 rotateRate, CVectorPad* dir, u8 forcePos, u8 active);
void RadarFn_0016eb38(f32 size, f32 pulseFraction, u32 id, u16 type, CVectorPad* pos,
                  u8 r, u8 g, u8 b, u8 a, u16 pulsePeriod, s32 unk);
void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
void Timer2_SetScissorRect(s32, s32, s32, s32) __asm__("FUN_00175408");
void* RadarFn_0019b2e8(void*) __asm__("FUN_0019b2e8");
void* GetAnimHierarchyFromSkinClump(void*) __asm__("FUN_0019b478");
s32 IsPedInVehicle(void*) __asm__("FUN_00219d50");
void RadarFn_0021fa38(void*, void*, s32, s32) __asm__("FUN_0021fa38");
void* FindPlayerSpeed(void) __asm__("FUN_0024a238");
s32 FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
void* FindPlayerPed(void) __asm__("FUN_0024a430");
void* FindPlayerCentreOfWorld(void) __asm__("FUN_0024a4d0");
f32 RadarFn_0024a568(void) __asm__("FUN_0024a568");
void* RpHAnimHierarchyGetMatrixArray(void*) __asm__("FUN_0024e878");
s32 RpHAnimIDGetIndex(void*, u32) __asm__("FUN_0024e880");
s32 CTheScripts_IsPlayerOnAMission(void) __asm__("FUN_00255da8");
s32 RadarFn_002af118(void*) __asm__("FUN_002af118");
s32 MenuPrefs_GetWidescreen(void*) __asm__("FUN_002af658");
void* AllocMemory(s32) __asm__("FUN_002bd148");
void CRect_Ctor(void*) __asm__("FUN_002bf1a8");
void CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
void* RadarFn_002e4ac8(void*, s32) __asm__("FUN_002e4ac8");
s32 RadarFn_002e4ae0(void*, void*) __asm__("FUN_002e4ae0");
f32 RadarFn_002e4c20(void*) __asm__("FUN_002e4c20");
u32 RadarFn_002e4cb8(void*) __asm__("FUN_002e4cb8");
void RadarFn_002fbe08(s32, void*, s32) __asm__("FUN_002fbe08");
u32 FloatToInt(f32) __asm__("FUN_0030c984");
void GsState_SetFlags(void*, s32, s32) __asm__("FUN_00317e20");
f32 RadarFn_0031f270(void*) __asm__("FUN_0031f270");
f32 RadarFn_0031f2c0(void*) __asm__("FUN_0031f2c0");
f32 RadarFn_0031f2d0(void*) __asm__("FUN_0031f2d0");
f32 RadarFn_0031f2e0(void*) __asm__("FUN_0031f2e0");
s32 RadarFn_0031f3a8(void*) __asm__("FUN_0031f3a8");
u8 RadarFn_0031f3e0(void*) __asm__("FUN_0031f3e0");
void* RadarFn_00324a50(void*, void*, s32) __asm__("FUN_00324a50");
void SetRGBA(void*, u8, u8, u8, u8) __asm__("FUN_003287d8");
f32 CGeneral_GetAngleBetweenPoints(f32, f32, f32, f32) __asm__("FUN_003690b0");
f32 NormaliseAngle(f32) __asm__("FUN_00369178");
s32 CCamera_GetLookDirection(void*) __asm__("FUN_003774a8");
s32 CSprite_CalcScreenCoors(void*, void*, void*, void*, s32) __asm__("FUN_0039fc48");
void CSprite_RenderBufferedOneXLUSprite(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8) __asm__("FUN_003a03a8");
void RadarFn_003a0d08(f32, f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8, s32) __asm__("FUN_003a0d08");
s32 CTxdStore_FindTxdSlot(const char*) __asm__("FUN_003a5830");
void CTxdStore_SetCurrentTxd(s32) __asm__("FUN_003a5ad8");
void CTxdStore_PushCurrentTxd(void) __asm__("FUN_003a5b40");
void CTxdStore_PopCurrentTxd(void) __asm__("FUN_003a5b68");
void CSprite2d_ctor(void*) __asm__("FUN_003dfb58");
void CSprite2d_SetTexture(void*, const char*) __asm__("FUN_003dfbc8");
void CSprite2d_Draw(void*, void*, void*) __asm__("FUN_003dff20");
void RadarFn_003dff80(f32, f32, f32, f32, f32, f32, f32, f32, void*, void*, void*) __asm__("FUN_003dff80");
void RadarFn_003e0028(f32, f32, f32, f32, f32, f32, f32, f32, void*, void*) __asm__("FUN_003e0028");
void RadarFn_003e00a8(f32, f32, f32, f32, f32, f32, f32, f32, void*) __asm__("FUN_003e00a8");
void RadarFn_003e0720(s32, void*, void*, void*) __asm__("FUN_003e0720");
void RadarFn_003e0820(s32, void*) __asm__("FUN_003e0820");
void CSprite2d_DrawRect(void*, void*, s32) __asm__("FUN_003e0b10");
void Font_Reset(void) __asm__("FUN_003f3c30");
void Font_PrintString(void*, s32, s32) __asm__("FUN_003f3d10");
void Font_SetStyle(s32) __asm__("FUN_003f4000");
void Font_SetColor(void*) __asm__("FUN_003f4020");
void Font_SetScale(f32) __asm__("FUN_003f40b0");
void* RadarFn_003fb1a8(void*, const char*) __asm__("FUN_003fb1a8");
void* CText_Construct(void*) __asm__("FUN_003fb340");
void RadarFn_00408f10(void*, s32) __asm__("FUN_00408f10");
f32 ceilf(f32) __asm__("FUN_0044a008");
f32 GameCos(f32) __asm__("FUN_0044a0e0");
f32 FloorF(f32) __asm__("FUN_0044a1e8");
f32 GameSin(f32) __asm__("FUN_0044a2d0");
f32 Acos(f32) __asm__("FUN_0044a448");
f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
void FormatString(void*, const char*, ...) __asm__("FUN_0045f378");
void* StlPoolAlloc(s32) __asm__("FUN_0046fc98");
void StlPoolFree(void*, s32) __asm__("FUN_0046fcf0");
void CEmpireMgr_Alloc(void) __asm__("FUN_0046ffb8");
void CHud_Alloc(void) __asm__("FUN_00470cf8");
void RGBA_Make(void*, u8, u8, u8, u8) __asm__("FUN_00470e40");
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void CRadar_Alloc(void) __asm__("FUN_00471a48");
void* CPedPool_GetAt(void*, s32) __asm__("FUN_00471788");
void* CVehiclePool_GetAt(void*, s32) __asm__("FUN_004717d0");
void* CObjectPool_GetAt(void*, s32) __asm__("FUN_00471818");

void CRadar_SetMapSectionTex(CRadar* radar, void** tex) __asm__("FUN_00110a88");
u32 CRadar_GetNewUniqueBlipIndex(CRadar* radar, u32 index) __asm__("FUN_00110e30");
s32 CRadar_GetActualBlipArrayIndex(CRadar* radar, s32 blipIndex) __asm__("FUN_00110e78");
u32 RadarFn_00110e30(u8* radar, u32 idx) __asm__("FUN_00110e30");
s32 RadarFn_00110e78(u8* radar, s32 blipIndex) __asm__("FUN_00110e78");
f32 RadarFn_001145e8(u8* radar, f32* point) __asm__("FUN_001145e8");
u8 CRadar_CalculateBlipAlpha(CRadar* radar, f32 dist) __asm__("FUN_00114678");
void CRadar_TransformRadarPointToScreenSpace(CRadar* radar, f32* out, f32* in) __asm__("FUN_00114758");
void CRadar_TransformScreenPointToRadarSpace(CRadar* radar, f32* out, f32* in) __asm__("FUN_00114978");
void RadarFn_00114ab0(u8* radar) __asm__("FUN_00114ab0");
void CRadar_TransformRealWorldPointToRadarSpace(CRadar* radar, f32* out, f32* in, f32 scale) __asm__("FUN_00114c98");
void CRadar_TransformRadarPointToRealWorldSpace(CRadar* radar, f32* out, f32* in, f32 scale) __asm__("FUN_00114d80");
void CRadar_TransformRealWorldToTexCoordSpace(CRadar* radar, f32* out, f32* in, s32 x, s32 y) __asm__("FUN_00114e68");
u32 CRadar_SetCoordBlip(CRadar* radar, u32 type, f32* pos, u32 color, u64 display) __asm__("FUN_00114f00");
void CRadar_ShowRadarTraceWithHeight(CRadar* radar, f32 x, f32 y, u32 size, u8 r, u8 g, u8 b, u8 a, u8 mode) __asm__("FUN_00115788");
void CRadar_ShowRadarMarker(CRadar* radar, CVectorPad* pos, u32 color, f32 radius) __asm__("FUN_00116860");
u32 CRadar_GetRadarTraceColour(void* radar, u32 color, u32 bright) __asm__("FUN_00116928");
s32 CRadar_SetEntityBlip(CRadar* radar, u32 type, s32 handle, u32 color, u64 display) __asm__("FUN_001151e0");
u32 CRadar_SetFriendlyCoordBlip(CRadar* radar, CVectorPad* pos) __asm__("FUN_00115030");
void CRadar_SetFriendlyBlipsOutsideRadius(CRadar* radar, f32 radius) __asm__("FUN_001156a8");
void CRadar_SetEntityHasBlip(u8* radar, s32 idx, u8 flag) __asm__("FUN_00116a00");
void CRadar_DrawRotatingRadarSprite(CRadar* radar, CRadarSprite* sprite, f32 x, f32 y, f32 angle, u8 a, u8 r, u8 g, u8 b) __asm__("FUN_00116ac8");
void CRadar_DrawRadarSprite(CRadar* radar, f32 x, f32 y, u16 sprite, u8 a, u8 r, u8 g, u8 b) __asm__("FUN_00116cd8");
void CRadar_DrawYouAreHereSprite(CRadar* radar, f32 x, f32 y, f32 angle) __asm__("FUN_00116e08");
void CRadar_GetTextureCorners(s32 x, s32 y, f32* out) __asm__("FUN_00117118");
void CRadar_DrawRadarSection(CRadar* radar, u32 x, s32 y) __asm__("FUN_001171a8");
void CRadar_DrawRadarMask(CRadar* radar) __asm__("FUN_00117660");
void CRadar_DrawRadarMap(CRadar* radar) __asm__("FUN_001178f8");
void CRadar_ResetRadarTrails(CRadar* radar) __asm__("FUN_00118148");
void CRadar_SaveRadarTrails(CRadar* radar, void* buf, u32* size) __asm__("FUN_001181a8");
void CRadar_LoadRadarTrails(CRadar* radar, void* buf) __asm__("FUN_00118288");
void CRadar_DrawEmpireSites(CRadar* radar, f32 x, f32 y, f32 scale, s32 sx, s32 sy, s32 sw, s32 sh, u32 textColor, s32 showCursor) __asm__("FUN_00118360");
void CRadar_DrawEmpireSiteIcon(CRadar* radar, f32* pos, u32 color) __asm__("FUN_001197c0");
void CRadar_InitialiseSpritePointers(s32 bInit, s32 spriteIndex) __asm__("FUN_00119e00");

CRadar* CRadar_Construct(CRadar* radar) __asm__("FUN_001104a0");
void CRadar_Initialise(CRadar* radar) __asm__("FUN_00110928");
void CRadar_LoadTextures(CRadar* radar) __asm__("FUN_00110a90");
void CRadar_InitFrontEndMap(CRadar* radar) __asm__("FUN_00111130");
void CRadar_DrawCoordBlip(CRadar* radar, s32 idx) __asm__("FUN_001112c0");
void CRadar_DrawEntityBlip(CRadar* radar, s32 idx) __asm__("FUN_00111c30");
s32 CRadar_DrawLegend(CRadar* radar, s32 x, s32 y, u64 spriteAndColor) __asm__("FUN_00112498");
void CRadar_DrawBlips(CRadar* radar) __asm__("FUN_00113418");
void CRadar_Draw3dMarkers(CRadar* radar) __asm__("FUN_00113d50");

struct sRadarBuildingInfo {
    u8 m_pad00[0x10];
    s32 m_nUnk10; // 0x10
};

#ifdef NON_MATCHING
CRadar* CRadar_Construct(CRadar* radar) {
    radar->m_pVTable = gRadar_0048F550;
    radar->m_nMapLegendCounter = 1;
    CSprite2d_ctor(&radar->m_RadarSprites[0]);
    CSprite2d_ctor(&radar->m_RadarSprites[1]);
    CSprite2d_ctor(&radar->m_RadarSprites[2]);
    CSprite2d_ctor(&radar->m_RadarSprites[3]);
    CSprite2d_ctor(&radar->m_RadarSprites[4]);
    CSprite2d_ctor(&radar->m_RadarSprites[5]);
    CSprite2d_ctor(&radar->m_RadarSprites[6]);
    CSprite2d_ctor(&radar->m_RadarSprites[7]);
    CSprite2d_ctor(&radar->m_RadarSprites[8]);
    CSprite2d_ctor(&radar->m_RadarSprites[9]);
    CSprite2d_ctor(&radar->m_RadarSprites[10]);
    CSprite2d_ctor(&radar->m_RadarSprites[11]);
    CSprite2d_ctor(&radar->m_RadarSprites[12]);
    CSprite2d_ctor(&radar->m_RadarSprites[13]);
    CSprite2d_ctor(&radar->m_RadarSprites[14]);
    CSprite2d_ctor(&radar->m_RadarSprites[15]);
    CSprite2d_ctor(&radar->m_RadarSprites[16]);
    CSprite2d_ctor(&radar->m_RadarSprites[17]);
    CSprite2d_ctor(&radar->m_RadarSprites[18]);
    CSprite2d_ctor(&radar->m_RadarSprites[19]);
    CSprite2d_ctor(&radar->m_RadarSprites[20]);
    CSprite2d_ctor(&radar->m_RadarSprites[21]);
    CSprite2d_ctor(&radar->m_RadarSprites[22]);
    CSprite2d_ctor(&radar->m_RadarSprites[23]);
    CSprite2d_ctor(&radar->m_RadarSprites[24]);
    CSprite2d_ctor(&radar->m_RadarSprites[25]);
    CSprite2d_ctor(&radar->m_RadarSprites[26]);
    CSprite2d_ctor(&radar->m_RadarSprites[27]);
    CSprite2d_ctor(&radar->m_RadarSprites[28]);
    CSprite2d_ctor(&radar->m_RadarSprites[29]);
    CSprite2d_ctor(&radar->m_RadarSprites[30]);
    CSprite2d_ctor(&radar->m_RadarSprites[31]);
    CSprite2d_ctor(&radar->m_RadarSprites[32]);
    CSprite2d_ctor(&radar->m_RadarSprites[33]);
    CSprite2d_ctor(&radar->m_RadarSprites[34]);
    CSprite2d_ctor(&radar->m_RadarSprites[35]);
    CSprite2d_ctor(&radar->m_RadarSprites[36]);
    CSprite2d_ctor(&radar->m_RadarSprites[37]);
    CSprite2d_ctor(&radar->m_RadarSprites[38]);
    CSprite2d_ctor(&radar->m_RadarSprites[39]);
    CSprite2d_ctor(&radar->m_RadarSprites[40]);
    CSprite2d_ctor(&radar->m_RadarSprites[41]);
    CSprite2d_ctor(&radar->m_RadarSprites[42]);
    CSprite2d_ctor(&radar->m_RadarSprites[43]);
    CSprite2d_ctor(&radar->m_RadarSprites[44]);
    CSprite2d_ctor(&radar->m_RadarSprites[45]);
    CSprite2d_ctor(&radar->m_RadarSprites[46]);
    CSprite2d_ctor(&radar->m_RadarSprites[47]);
    CSprite2d_ctor(&radar->m_RadarSprites[48]);
    CSprite2d_ctor(&radar->m_RadarSprites[49]);
    CSprite2d_ctor(&radar->m_RadarSprites[50]);
    CSprite2d_ctor(&radar->m_RadarSprites[51]);
    CSprite2d_ctor(&radar->m_RadarSprites[52]);
    CSprite2d_ctor(&radar->m_RadarSprites[53]);
    radar->m_bFrontendOpen = 0;
    radar->m_fMapCentreX = 0.0f;
    radar->m_fMapCentreY = 0.0f;
    radar->m_fMapZoom = 0.0f;
    radar->m_pMapEntityList = NULL;
    sRadarMapEntry* node = static_cast<sRadarMapEntry*>(StlPoolAlloc(sizeof(sRadarMapEntry)));
    node->m_pNext = node;
    node->m_pPrev = node;
    radar->m_pMapEntityList = node;
    radar->m_apMapSectionTex = NULL;
    return radar;
}

void CRadar_Initialise(CRadar* radar) {
    for (s32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        trace->m_BlipIndex = 1;
        CRadar_SetEntityHasBlip(reinterpret_cast<u8*>(radar), i, 0);
        trace->m_eBlipType = 0;
        trace->m_nSprite = 0;
        trace->m_nLegend = 0xFF;
        trace->m_nFlags &= ~0xFDU;
    }
    radar->m_fCustomRadarRange = 0.0f;
    radar->m_nRadarAlpha = 0;
    radar->m_bHudMessageActive = 0;
    radar->m_fRadarRange = 256.0f;
    radar->m_bDrawPlayerMarker = 1;
    radar->m_aMapSectionCache[3] = 0xFF;
    radar->m_aMapSectionCache[0] = 0xFF;
    radar->m_aMapSectionCache[1] = 0xFF;
    radar->m_aMapSectionCache[2] = 0xFF;
    CRadar_ResetRadarTrails(radar);
    radar->m_vecRadarOrigin.x = 0.0f;
    radar->m_vecRadarOrigin.y = 0.0f;
    radar->m_vecRadarOrigin.z = 0.0f;
    radar->m_vecRadarOriginPrev.x = 0.0f;
    radar->m_vecRadarOriginPrev.y = 0.0f;
    radar->m_vecRadarOriginPrev.z = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001104a0);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00110928);
#endif

#ifdef NON_MATCHING
void CRadar_SetMapSectionTex(CRadar* radar, void** tex) {
    radar->m_apMapSectionTex = tex;
}
#else
extern "C" {
    void RadarFn_00110a88(u8* radar, u32 val) __asm__("FUN_00110a88");
    u32 RadarFn_00110e30(u8* radar, u32 idx) __asm__("FUN_00110e30");
    s32 RadarFn_00110e78(u8* radar, s32 blipIndex) __asm__("FUN_00110e78");
    void CRadar_SetRadarRange(u8* radar, f32 range) __asm__("FUN_00111128");
    void CRadar_EmptyStub(void) __asm__("FUN_001112b8");
    s32 CRadar_SetShortRangeCoordBlip(u8* radar, u32 type, f32* pos, u32 color, u64 display) __asm__("FUN_00115150");
    void CRadar_ClearBlipForEntity(u8* radar, s32 type, s32 handle) __asm__("FUN_001152e8");
    void CRadar_ClearBlip(u8* radar, s32 blipIndex) __asm__("FUN_001153b0");
    void CRadar_ClearAllBlips(u8* radar) __asm__("FUN_00115430");
    void RadarFn_001154c8(u8* radar, s32 blipIndex, u32 color) __asm__("FUN_001154c8");
    void RadarFn_00115518(u8* radar, s32 blipIndex, s32 bright) __asm__("FUN_00115518");
    void RadarFn_00115590(u8* radar, s32 blipIndex, s32 display) __asm__("FUN_00115590");
    void RadarFn_001155e8(u8* radar, s32 blipIndex, u32 scale) __asm__("FUN_001155e8");
    void CRadar_SetBlipSprite(u8* radar, s32 blipIndex, s32 sprite) __asm__("FUN_00115650");
    void CRadar_SetEntityHasBlip(u8* radar, s32 idx, u8 flag) __asm__("FUN_00116a00");
    void CRadar_NullSub(void) __asm__("FUN_00117110");
    void RadarFn_0011a438(void) __asm__("FUN_0011a438");
}

void RadarFn_00110a88(u8* radar, u32 val) {
    *(u32*)(radar + 0x1B18) = val;
}
#endif

#ifdef NON_MATCHING
void CRadar_LoadTextures(CRadar* radar) {
    CTxdStore_PushCurrentTxd();
    s32 slot = CTxdStore_FindTxdSlot(gRadar_0049A138);
    CTxdStore_SetCurrentTxd(slot);
    CSprite2d_SetTexture(&radar->m_RadarSprites[0], gRadar_0049A140);
    CSprite2d_SetTexture(&radar->m_RadarSprites[1], gRadar_0049A150);
    CSprite2d_SetTexture(&radar->m_RadarSprites[2], gRadar_0049A158);
    CSprite2d_SetTexture(&radar->m_RadarSprites[3], gRadar_0049A168);
    CSprite2d_SetTexture(&radar->m_RadarSprites[4], gRadar_0049A170);
    CSprite2d_SetTexture(&radar->m_RadarSprites[5], gRadar_0049A180);
    CSprite2d_SetTexture(&radar->m_RadarSprites[6], gRadar_0049A190);
    CSprite2d_SetTexture(&radar->m_RadarSprites[7], gRadar_0049A1A0);
    CSprite2d_SetTexture(&radar->m_RadarSprites[8], gRadar_0049A1A8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[9], gRadar_0049A1B0);
    CSprite2d_SetTexture(&radar->m_RadarSprites[10], gRadar_0049A1C0);
    CSprite2d_SetTexture(&radar->m_RadarSprites[11], gRadar_0049A1D0);
    CSprite2d_SetTexture(&radar->m_RadarSprites[12], gRadar_0049A1E0);
    CSprite2d_SetTexture(&radar->m_RadarSprites[13], gRadar_0049A1E8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[14], gRadar_0049A1F8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[15], gRadar_0049A208);
    CSprite2d_SetTexture(&radar->m_RadarSprites[16], gRadar_0049A218);
    CSprite2d_SetTexture(&radar->m_RadarSprites[17], gRadar_0049A220);
    CSprite2d_SetTexture(&radar->m_RadarSprites[18], gRadar_0049A228);
    CSprite2d_SetTexture(&radar->m_RadarSprites[19], gRadar_0049A238);
    CSprite2d_SetTexture(&radar->m_RadarSprites[20], gRadar_0049A248);
    CSprite2d_SetTexture(&radar->m_RadarSprites[21], gRadar_0049A258);
    CSprite2d_SetTexture(&radar->m_RadarSprites[22], gRadar_0049A268);
    CSprite2d_SetTexture(&radar->m_RadarSprites[23], gRadar_0049A278);
    CSprite2d_SetTexture(&radar->m_RadarSprites[24], gRadar_0049A288);
    CSprite2d_SetTexture(&radar->m_RadarSprites[25], gRadar_0049A298);
    CSprite2d_SetTexture(&radar->m_RadarSprites[26], gRadar_0049A2A8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[27], gRadar_0049A2B8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[28], gRadar_0049A2C8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[29], gRadar_0049A2D8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[30], gRadar_0049A2F0);
    CSprite2d_SetTexture(&radar->m_RadarSprites[31], gRadar_0049A308);
    CSprite2d_SetTexture(&radar->m_RadarSprites[32], gRadar_0049A318);
    CSprite2d_SetTexture(&radar->m_RadarSprites[33], gRadar_0049A328);
    CSprite2d_SetTexture(&radar->m_RadarSprites[34], gRadar_0049A338);
    CSprite2d_SetTexture(&radar->m_RadarSprites[35], gRadar_0049A348);
    CSprite2d_SetTexture(&radar->m_RadarSprites[36], gRadar_0049A358);
    CSprite2d_SetTexture(&radar->m_RadarSprites[37], gRadar_0049A368);
    CSprite2d_SetTexture(&radar->m_RadarSprites[38], gRadar_0049A378);
    CSprite2d_SetTexture(&radar->m_RadarSprites[39], gRadar_0049A388);
    CSprite2d_SetTexture(&radar->m_RadarSprites[40], gRadar_0049A398);
    CSprite2d_SetTexture(&radar->m_RadarSprites[41], gRadar_0049A3A8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[42], gRadar_0049A3B8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[43], gRadar_0049A3C8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[44], gRadar_0049A3D8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[45], gRadar_0049A3E8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[46], gRadar_0049A3F8);
    CSprite2d_SetTexture(&radar->m_RadarSprites[47], gRadar_0049A408);
    CSprite2d_SetTexture(&radar->m_RadarSprites[48], gRadar_0049A418);
    CSprite2d_SetTexture(&radar->m_RadarSprites[49], gRadar_0049A428);
    CSprite2d_SetTexture(&radar->m_RadarSprites[50], gRadar_0049A438);
    CSprite2d_SetTexture(&radar->m_RadarSprites[51], gRadar_0049A448);
    CSprite2d_SetTexture(&radar->m_RadarSprites[52], gRadar_0049A458);
    CSprite2d_SetTexture(&radar->m_RadarSprites[53], gRadar_0049A468);
    CTxdStore_PopCurrentTxd();
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00110a90);
#endif

#ifdef NON_MATCHING
u32 CRadar_GetNewUniqueBlipIndex(CRadar* radar, u32 index) {
    sRadarTrace* trace = &radar->m_RadarTrace[index];
    if (trace->m_BlipIndex < 0xFFFE) {
        trace->m_BlipIndex++;
    } else {
        trace->m_BlipIndex = 1;
    }
    return index | (static_cast<u32>(trace->m_BlipIndex) << 16);
}

s32 CRadar_GetActualBlipArrayIndex(CRadar* radar, s32 blipIndex) {
    if (blipIndex != -1) {
        u32 index = static_cast<u32>(blipIndex) & 0xFFFF;
        u32 counter = static_cast<u32>(blipIndex) >> 16;
        if (counter != radar->m_RadarTrace[index].m_BlipIndex) {
            return -1;
        }
        return static_cast<s32>(index);
    }
    return -1;
}
#else
u32 RadarFn_00110e30(u8* radar, u32 idx) {
    if (*(u16*)(radar + idx * 0x30 + 0x2AA) < 0xFFFE) {
        (*(u16*)(radar + idx * 0x30 + 0x2AA))++;
    } else {
        *(u16*)(radar + idx * 0x30 + 0x2AA) = 1;
    }
    return idx | ((u32)*(u16*)(radar + idx * 0x30 + 0x2AA) << 16);
}

s32 RadarFn_00110e78(u8* radar, s32 blipIndex) {
    if (blipIndex != -1) {
        u32 idx = (u32)blipIndex & 0xFFFF;
        return ((u32)blipIndex >> 16 != *(u16*)(radar + idx * 0x30 + 0x2AA)) ? -1 : (s32)idx;
    }
    return -1;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void RadarFn_00110eb0(u8* radar) {
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    radar[0x1AD0] = RadarFn_0031f3e0(TheHud);
    if (TheCamera_m_WideScreenOn == 1) {
        return;
    }
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    if (RadarFn_0031f3a8(TheHud) == 0) {
        return;
    }
    RadarFn_00114ab0(radar);
    if (*(f32*)(radar + 0x1ACC) > 0.0f) {
        *(f32*)(radar + 0x1AC8) = *(f32*)(radar + 0x1ACC);
    } else if (FindPlayerVehicle() == 0) {
        *(f32*)(radar + 0x1AC8) = 96.0f;
    } else {
        f32* vel = (f32*)FindPlayerSpeed();
        f32 speed;
        __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(speed) : "f"(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]));
        if (speed < 0.3f) {
            *(f32*)(radar + 0x1AC8) = 96.0f;
        } else if (speed >= 0.9f) {
            *(f32*)(radar + 0x1AC8) = 256.0f;
        } else {
            *(f32*)(radar + 0x1AC8) = (speed - 0.3f) * 160.0f * (1.0f / 0.6f) + 96.0f;
        }
    }
    if (gRadar_006F4D18 == 0) {
        f32* pos = (f32*)FindPlayerCentreOfWorld();
        gRadar_004D3E68 = pos[0];
        gRadar_004D3E6C = pos[1];
    } else {
        gRadar_004D3E68 = TheCamera_m_matrix_pos_x;
        gRadar_004D3E6C = TheCamera_m_matrix_pos_y;
        *(f32*)(radar + 0x1AC8) = 256.0f;
    }
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (RadarFn_002af118(gpMenuPrefs) != 1) {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        if (*(s32*)((u8*)TheHud + 0x2C20) != 1) {
            if (TheHud == NULL) {
                CHud_Alloc();
            }
            if (*(s32*)((u8*)TheHud + 0x2C24) != 1) {
                CRadar_DrawRadarMap(reinterpret_cast<CRadar*>(radar));
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00110eb0);
#endif

#ifdef NON_MATCHING
void CRadar_SetRadarRange(CRadar* radar, f32 range) __asm__("FUN_00111128");
void CRadar_SetRadarRange(CRadar* radar, f32 range) {
    radar->m_fCustomRadarRange = range;
}
#else
void CRadar_SetRadarRange(u8* radar, f32 range) {
    *(f32*)(radar + 0x1ACC) = range;
}
#endif

#ifdef NON_MATCHING
void CRadar_InitFrontEndMap(CRadar* radar) {
    CRGBA col;
    RadarFn_00114ab0(reinterpret_cast<u8*>(radar));
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    radar->m_nRadarAlpha = RadarFn_0031f3e0(TheHud);
    gRadar_004D3E68 = 0.0f;
    gRadar_004D3E6C = 0.0f;
    radar->m_fRadarRange = 1000.0f;
    for (u32 i = 0; i < 75; i++) {
        radar->m_MapLegend[i].m_nSprite = 0;
        SetRGBA(&col, 0, 0, 0, radar->m_nRadarAlpha);
        radar->m_MapLegend[i].m_Color = col;
    }
    radar->m_nMapLegendCounter = 1;
    SetRGBA(&col, 0, 0, 0, radar->m_nRadarAlpha);
    radar->m_ArrowBlipColour1 = col;
    SetRGBA(&col, 0, 0, 0, radar->m_nRadarAlpha);
    radar->m_ArrowBlipColour2 = col;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00111130);
#endif

#ifdef NON_MATCHING
void CRadar_EmptyStub(void) __asm__("FUN_001112b8");
void CRadar_EmptyStub(void) {
}
#else
void CRadar_EmptyStub(void) {
}
#endif

#ifdef NON_MATCHING
void CRadar_DrawCoordBlip(CRadar* radar, s32 idx) {
    u8* radarBase = reinterpret_cast<u8*>(radar);
    sRadarTrace* trace = &radar->m_RadarTrace[idx];
    if (trace->m_eBlipType == 5 && CTheScripts_IsPlayerOnAMission() != 0) {
        return;
    }
    u32 col = CRadar_GetRadarTraceColour(radar, trace->m_nColor, static_cast<u32>(trace->m_bDim));
    u32 display = static_cast<u32>(trace->m_eBlipDisplay);
    if ((display == 3 || display == 1) && gRadar_004CD120 != 0) {
        CRadar_ShowRadarMarker(radar, &trace->m_vecPos, col, trace->m_fRadius);
        trace->m_fRadius -= 0.1f;
        if (trace->m_fRadius < 1.0f) {
            trace->m_fRadius = 5.0f;
        }
    }
    if (display != 2 && display != 3) {
        return;
    }
    CVectorPad pos = trace->m_vecPos;
    CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
    f32 px = playerPos->x;
    f32 py = playerPos->y;
    f32 pz = playerPos->z;
    const CVectorPad& origin = radar->m_vecRadarOrigin;
    if ((origin.x != 0.0f || origin.y != 0.0f || origin.z != 0.0f) && FindPlayerPed() != NULL) {
        if (radar->m_bFrontendOpen == 0) {
            if (trace->m_bFriendly) {
                pos.x -= origin.x - px;
                pos.y -= origin.y - py;
                pos.z -= origin.z - pz;
            }
        } else if (!trace->m_bFriendly) {
            f32 dx, dy, dz;
            const CVectorPad& prevOrigin = radar->m_vecRadarOriginPrev;
            if (prevOrigin.x == 0.0f && prevOrigin.y == 0.0f && prevOrigin.z == 0.0f) {
                dx = origin.x - px;
                dy = origin.y - py;
                dz = origin.z - pz;
            } else {
                dx = origin.x - prevOrigin.x;
                dy = origin.y - prevOrigin.y;
                dz = origin.z - prevOrigin.z;
            }
            pos.x += dx;
            pos.y += dy;
            pos.z -= dz;
        }
    }
    f32 radarPt[2];
    f32 screenPt[2];
    CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, &pos.x, 1.0f);
    f32 dist = RadarFn_001145e8(radarBase, radarPt);
    f32 ang = CGeneral_GetAngleBetweenPoints(0.0f, 0.0f, pos.x - px, pos.y - py);
    u8 alpha = 0xFF;
    if (ang >= -170.0f && ang <= 170.0f && trace->m_nSprite != 0x10) {
        alpha = CRadar_CalculateBlipAlpha(radar, dist);
    }
    CRadar_TransformRadarPointToScreenSpace(radar, screenPt, radarPt);
    if (!trace->m_bShortRange || dist <= 1.0f || radar->m_bFrontendOpen != 0) {
        u8 sprite = trace->m_nSprite;
        if (sprite == 0) {
            u8 mode = 2;
            if (pz < pos.z - 2.0f) {
                mode = 0;
            } else if (pz > pos.z + 4.0f) {
                mode = 1;
            }
            CRadar_ShowRadarTraceWithHeight(radar, screenPt[0], screenPt[1], trace->m_nScale,
                                            static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                                            static_cast<u8>(col >> 8), 0xFF, mode);
            if (radar->m_bFrontendOpen != 0) {
                bool found = false;
                u32 rgb = col >> 8;
                for (u32 i = 0; i < 75; i++) {
                    sRadarLegendEntry* entry = &radar->m_MapLegend[i];
                    if (entry->m_nSprite == -1) {
                        u32 lrgb = (static_cast<u32>(entry->m_Color.r) << 16) |
                                   (static_cast<u32>(entry->m_Color.g) << 8) |
                                   static_cast<u32>(entry->m_Color.b);
                        if (rgb == lrgb ||
                            (CRadar_GetRadarTraceColour(radar, trace->m_nColor, !trace->m_bDim) >> 8) == lrgb) {
                            found = true;
                        }
                    }
                }
                if (!found) {
                    CRGBA lcol;
                    SetRGBA(&lcol, static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                                 static_cast<u8>(col >> 8), radar->m_nRadarAlpha);
                    radar->m_ArrowBlipColour1 = lcol;
                    u16 cnt = radar->m_nMapLegendCounter;
                    radar->m_MapLegend[cnt].m_nSprite = -1;
                    radar->m_MapLegend[cnt].m_Color = radar->m_ArrowBlipColour1;
                    radar->m_nMapLegendCounter = cnt + 1;
                }
            }
        } else if (sprite == 0x10) {
            CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, alpha,
                         static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                         static_cast<u8>(col >> 8));
        } else if (static_cast<u8>(sprite - 0x1D) < 3) {
            if (radar->m_bFrontendOpen == 0) {
                CRGBA eCol;
                SetRGBA(&eCol, 0xFF, 0xFF, 0xFF, 0xFF);
                if (gpEmpireMgr == NULL) {
                    CEmpireMgr_Alloc();
                }
                s32 bldg = RadarFn_002e4ae0(gpEmpireMgr, &pos);
                if (bldg >= 0) {
                    if (gpEmpireMgr == NULL) {
                        CEmpireMgr_Alloc();
                    }
                    void* b = RadarFn_002e4ac8(gpEmpireMgr, bldg);
                    u32 bc = RadarFn_002e4cb8(b);
                    eCol.r = static_cast<u8>(bc);
                    eCol.g = static_cast<u8>(bc >> 8);
                    eCol.b = static_cast<u8>(bc >> 16);
                    eCol.a = static_cast<u8>(bc >> 24);
                }
                CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, alpha, eCol.r, eCol.g, eCol.b);
                if (bldg >= 0) {
                    if (gpEmpireMgr == NULL) {
                        CEmpireMgr_Alloc();
                    }
                    sRadarBuildingInfo* b = static_cast<sRadarBuildingInfo*>(RadarFn_002e4ac8(gpEmpireMgr, bldg));
                    if (b->m_nUnk10 == 3) {
                        CRGBA32 tcol;
                        SetRGBA(&tcol, 0xFF, 0xFF, 0xFF, 0xFF);
                        CRadar_DrawEmpireSiteIcon(radar, &pos.x, tcol.color32);
                    }
                }
            }
        } else {
            CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, alpha, 0xFF, 0xFF, 0xFF);
        }
    }
}

void CRadar_DrawEntityBlip(CRadar* radar, s32 idx) {
    u8* radarBase = reinterpret_cast<u8*>(radar);
    sRadarTrace* trace = &radar->m_RadarTrace[idx];
    CEntity* entity = NULL;
    bool isMissionEntity = false;

    switch (trace->m_eBlipType) {
    case 2: {
        CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, trace->m_nEntityHandle));
        if (ped != NULL) {
            entity = ped->IsInVehicle() ? static_cast<CEntity*>(ped->m_pMyVehicle) : static_cast<CEntity*>(ped);
            isMissionEntity = (ped->CharCreatedBy == 2);
        }
        break;
    }
    case 1: {
        CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, trace->m_nEntityHandle));
        if (vehicle == NULL) {
            return;
        }
        entity = vehicle;
        isMissionEntity = (vehicle->m_nVehicleCreatedBy == 2);
        break;
    }
    case 3: {
        CObject* object = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, trace->m_nEntityHandle));
        if (object == NULL) {
            return;
        }
        entity = object;
        isMissionEntity = (object->ObjectCreatedBy == 2);
        break;
    }
    default:
        break;
    }
    if (entity == NULL) {
        return;
    }

    CVectorPad pos = entity->GetPosition();
    const CVectorPad& origin = radar->m_vecRadarOrigin;
    if ((origin.x != 0.0f || origin.y != 0.0f || origin.z != 0.0f) && FindPlayerPed() != NULL) {
        if (!isMissionEntity || radar->m_bFrontendOpen == 0) {
            if (trace->m_bFriendly) {
                CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
                pos.x -= origin.x - playerPos->x;
                pos.y -= origin.y - playerPos->y;
                pos.z -= origin.z - playerPos->z;
            }
        } else {
            f32 dx, dy, dz;
            const CVectorPad& prevOrigin = radar->m_vecRadarOriginPrev;
            if (prevOrigin.x == 0.0f && prevOrigin.y == 0.0f && prevOrigin.z == 0.0f) {
                CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
                dx = origin.x - playerPos->x;
                dy = origin.y - playerPos->y;
                dz = origin.z - playerPos->z;
            } else {
                dx = origin.x - prevOrigin.x;
                dy = origin.y - prevOrigin.y;
                dz = origin.z - prevOrigin.z;
            }
            pos.x += dx;
            pos.y += dy;
            pos.z -= dz;
        }
    }

    u32 col = 0;
    if (trace->m_eBlipType != 6) {
        col = CRadar_GetRadarTraceColour(radar, trace->m_nColor, trace->m_bDim);
    }
    u32 display = trace->m_eBlipDisplay;
    if ((display == 3 || display == 1) && gRadar_004CD120 != 0) {
        CRadar_ShowRadarMarker(radar, &pos, col, trace->m_fRadius);
        trace->m_fRadius -= 0.1f;
        if (trace->m_fRadius < 1.0f) {
            trace->m_fRadius = 5.0f;
        }
    }
    if ((display - 2) < 2) {
        f32 radarPt[2];
        f32 screenPt[2];
        CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, &pos.x, 1.0f);
        f32 dist = RadarFn_001145e8(radarBase, radarPt);
        u8 alpha = CRadar_CalculateBlipAlpha(radar, dist);
        CRadar_TransformRadarPointToScreenSpace(radar, screenPt, radarPt);
        if (!trace->m_bShortRange || dist <= 1.0f || radar->m_bFrontendOpen != 0) {
            u8 sprite = trace->m_nSprite;
            if (sprite == 0) {
                CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
                f32 pz = playerPos->z;
                if (entity->m_bFlag52) {
                    pos.z = pz;
                }
                u8 mode = 2;
                if (pz < pos.z - 2.0f) {
                    mode = 0;
                } else if (pz > pos.z + 4.0f) {
                    mode = 1;
                }
                CRadar_ShowRadarTraceWithHeight(radar, screenPt[0], screenPt[1], trace->m_nScale,
                                                static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                                                static_cast<u8>(col >> 8), 0xFF, mode);
                if (radar->m_bFrontendOpen != 0) {
                    bool found = false;
                    u32 rgb = col >> 8;
                    for (u32 i = 0; i < 75; i++) {
                        sRadarLegendEntry* entry = &radar->m_MapLegend[i];
                        if (entry->m_nSprite == -2) {
                            u32 lrgb = (static_cast<u32>(entry->m_Color.r) << 16) |
                                       (static_cast<u32>(entry->m_Color.g) << 8) |
                                       static_cast<u32>(entry->m_Color.b);
                            if (rgb == lrgb ||
                                (CRadar_GetRadarTraceColour(radar, trace->m_nColor, !trace->m_bDim) >> 8) == lrgb) {
                                found = true;
                            }
                        }
                    }
                    if (!found) {
                        CRGBA lcol;
                        SetRGBA(&lcol, static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                                     static_cast<u8>(col >> 8), radar->m_nRadarAlpha);
                        radar->m_ArrowBlipColour2 = lcol;
                        u16 cnt = radar->m_nMapLegendCounter;
                        radar->m_MapLegend[cnt].m_nSprite = -2;
                        radar->m_MapLegend[cnt].m_Color = radar->m_ArrowBlipColour2;
                        radar->m_nMapLegendCounter = cnt + 1;
                    }
                }
            } else if (sprite == 0x10) {
                CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, alpha,
                             static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                             static_cast<u8>(col >> 8));
            } else {
                CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, alpha, 0xFF, 0xFF, 0xFF);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001112c0);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00111c30);
#endif

#ifdef NON_MATCHING
static void* GetRadarText(const char* key) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    return RadarFn_003fb1a8(gTextObject, key);
}

s32 CRadar_DrawLegend(CRadar* radar, s32 x, s32 y, u64 spriteAndColor) {
    s16 sprite = static_cast<s16>(spriteAndColor & 0xFFFF);
    CRGBA drawCol;
    u32 rgba = 0;

    if (sprite >= 0) {
        if (sprite == 0x10) {
            SetRGBA(&drawCol, 0xFF, 0, 0, radar->m_nRadarAlpha);
        } else {
            SetRGBA(&drawCol, 0xFF, 0xFF, 0xFF, radar->m_nRadarAlpha);
        }
        CRect rect;
        CRect_Init((f32)x, (f32)y, (f32)(x + 12), (f32)(y + 12), &rect);
        CSprite2d_Draw(gRadar_004D3D88[sprite], &rect, &drawCol);
    } else {
        u8 r = static_cast<u8>(spriteAndColor >> 32);
        u8 g = static_cast<u8>(spriteAndColor >> 40);
        u8 b = static_cast<u8>(spriteAndColor >> 48);
        u8 a = static_cast<u8>(spriteAndColor >> 56);
        drawCol.r = r;
        drawCol.g = g;
        drawCol.b = b;
        drawCol.a = a;
        rgba = (static_cast<u32>(r) << 24) | (static_cast<u32>(g) << 16) |
               (static_cast<u32>(b) << 8) | 0xFF;

        if (sprite == -1 && radar->m_bLegendBlueBlipShown != 0) {
            if (rgba == 0x484DFFFF || rgba == 0x7FFF) {
                return 0;
            }
        }
        if (sprite == -2) {
            if (radar->m_bLegendRedBlipShown != 0 && (rgba == 0xFF484DFF || rgba == 0x7F0000FF)) {
                return 0;
            }
            if (radar->m_bLegendGreenBlipShown != 0 && (rgba == 0x5FA06AFF || rgba == 0x7F00FF)) {
                return 0;
            }
            if (radar->m_bLegendBlueBlipShown != 0 && (rgba == 0x484DFFFF || rgba == 0x7FFF)) {
                return 0;
            }
        }

        if (600 < static_cast<u32>(m_snTimeInMillisecondsPauseMode - gRadar_00481924)) {
            gRadar_00481924 = m_snTimeInMillisecondsPauseMode;
            if (gRadar_00481928 == 2) {
                gRadar_00481928 = 0;
            } else {
                gRadar_00481928++;
            }
        }

        if (gRadar_00481928 == 1) {
            CRGBA blkCol;
            SetRGBA(&blkCol, 0, 0, 0, radar->m_nRadarAlpha);
            RadarFn_003e00a8((f32)(x + 8), (f32)(y + 13), (f32)(x + 8), (f32)(y + 13),
                         (f32)(x + 14), (f32)(y + 2), (f32)(x + 2), (f32)(y + 2), &blkCol);
            RadarFn_003e00a8((f32)(x + 8), (f32)(y + 11), (f32)(x + 8), (f32)(y + 11),
                         (f32)(x + 12), (f32)(y + 3), (f32)(x + 4), (f32)(y + 3), &drawCol);
            y++;
        } else if (gRadar_00481928 == 0) {
            CRGBA blkCol;
            SetRGBA(&blkCol, 0, 0, 0, radar->m_nRadarAlpha);
            RadarFn_003e00a8((f32)(x + 14), (f32)(y + 12), (f32)(x + 2), (f32)(y + 12),
                         (f32)(x + 8), (f32)(y + 1), (f32)(x + 8), (f32)(y + 1), &blkCol);
            RadarFn_003e00a8((f32)(x + 12), (f32)(y + 11), (f32)(x + 4), (f32)(y + 11),
                         (f32)(x + 8), (f32)(y + 3), (f32)(x + 8), (f32)(y + 3), &drawCol);
            y++;
        } else if (gRadar_00481928 == 2) {
            CRect rect;
            CRGBA blkCol;
            CRect_Init((f32)(x + 4), (f32)(y + 3), (f32)(x + 12), (f32)(y + 11), &rect);
            SetRGBA(&blkCol, 0, 0, 0, radar->m_nRadarAlpha);
            CSprite2d_DrawRect(&rect, &blkCol, 1);
            CRect_Init((f32)(x + 5), (f32)(y + 4), (f32)(x + 11), (f32)(y + 10), &rect);
            CSprite2d_DrawRect(&rect, &drawCol, 1);
            y++;
        }
    }

    void* text = NULL;
    switch (sprite) {
    case -2:
        if (rgba == 0xFF484DFF || rgba == 0x7F0000FF) {
            text = GetRadarText(gRadar_0049A578);
            radar->m_bLegendRedBlipShown = 1;
        } else if (rgba == 0x5FA06AFF || rgba == 0x7F00FF) {
            text = GetRadarText(gRadar_0049A580);
            radar->m_bLegendGreenBlipShown = 1;
        } else if (rgba == 0x484DFFFF || rgba == 0x7FFF) {
            text = GetRadarText(gRadar_0049A570);
            radar->m_bLegendBlueBlipShown = 1;
        }
        break;
    case -1:
        text = GetRadarText(gRadar_0049A568);
        if (rgba == 0x484DFFFF || rgba == 0x7FFF) {
            text = GetRadarText(gRadar_0049A570);
            radar->m_bLegendBlueBlipShown = 1;
        }
        break;
    case 2:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
        text = GetRadarText(gRadar_0049A478);
        break;
    case 4: text = GetRadarText(gRadar_0049A480); break;
    case 5: text = GetRadarText(gRadar_0049A488); break;
    case 6: text = GetRadarText(gRadar_0049A490); break;
    case 7: text = GetRadarText(gRadar_0049A498); break;
    case 8: text = GetRadarText(gRadar_0049A4A0); break;
    case 9: text = GetRadarText(gRadar_0049A4A8); break;
    case 10: text = GetRadarText(gRadar_0049A4B0); break;
    case 11: text = GetRadarText(gRadar_0049A4B8); break;
    case 12: text = GetRadarText(gRadar_0049A4C0); break;
    case 16: text = GetRadarText(gRadar_0049A4C8); break;
    case 29:
    case 32:
    case 33:
    case 34:
        text = GetRadarText(gRadar_0049A4D0);
        break;
    case 30: text = GetRadarText(gRadar_0049A4D8); break;
    case 31: text = GetRadarText(gRadar_0049A4E0); break;
    case 35: text = GetRadarText(gRadar_0049A4E8); break;
    case 36: text = GetRadarText(gRadar_0049A4F0); break;
    case 37: text = GetRadarText(gRadar_0049A4F8); break;
    case 38: text = GetRadarText(gRadar_0049A500); break;
    case 39: text = GetRadarText(gRadar_0049A508); break;
    case 40: text = GetRadarText(gRadar_0049A510); break;
    case 41: text = GetRadarText(gRadar_0049A518); break;
    case 42: text = GetRadarText(gRadar_0049A520); break;
    case 43: text = GetRadarText(gRadar_0049A528); break;
    case 44: text = GetRadarText(gRadar_0049A530); break;
    case 45: text = GetRadarText(gRadar_0049A538); break;
    case 46: text = GetRadarText(gRadar_0049A540); break;
    case 47: text = GetRadarText(gRadar_0049A548); break;
    case 48: text = GetRadarText(gRadar_0049A550); break;
    case 49: text = GetRadarText(gRadar_0049A558); break;
    case 50: text = GetRadarText(gRadar_0049A560); break;
    default:
        break;
    }

    if (text != NULL) {
        Font_PrintString(text, x + 0xF, y);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00112498);

INCLUDE_ASM("asm/nonmatchings/radar", func_00112A64);
#endif

#ifdef NON_MATCHING
void CRadar_DrawBlips(CRadar* radar) {
    u8* radarBase = reinterpret_cast<u8*>(radar);
    if (TheCamera_m_WideScreenOn == 1) {
        return;
    }
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    if (RadarFn_0031f3a8(TheHud) == 0) {
        return;
    }
    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(0xB, 0);

    f32 zero[2];
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    f32 screenPt[2];
    CRadar_TransformRadarPointToScreenSpace(radar, screenPt, zero);
    f32 angle = RadarFn_0024a568();
    if (radar->m_bFrontendOpen == 0) {
        CRGBA col;
        SetRGBA(&col, 0xFF, 0xFF, 0xFF, radar->m_nRadarAlpha);
        CPed* pPlayer = static_cast<CPed*>(FindPlayerPed());
        if (pPlayer->m_nPlayerMarkerEnabled != 0) {
            if (*reinterpret_cast<s16*>(TheCamera_Cams + static_cast<u32>(TheCamera_ActiveCam) * 0x270) != 1) {
                CRadar_DrawRotatingRadarSprite(radar, radar->m_RadarSprites, screenPt[0], screenPt[1],
                             angle - (gRadar_004D3E78 + 3.1415927f), radar->m_nRadarAlpha,
                             col.r, col.g, col.b);
            } else {
                CRadar_DrawRotatingRadarSprite(radar, radar->m_RadarSprites, screenPt[0], screenPt[1],
                             angle + 3.1415927f, radar->m_nRadarAlpha, col.r, col.g, col.b);
            }
        }
        f32 northWorld[2] = { gRadar_004D3E68, gRadar_004D3E6C + radar->m_fRadarRange * 1.4142135f };
        f32 northRadar[2];
        CRadar_TransformRealWorldPointToRadarSpace(radar, northRadar, northWorld, 1.0f);
        RadarFn_001145e8(radarBase, northRadar);
        CRadar_TransformRadarPointToScreenSpace(radar, screenPt, northRadar);
        CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], 3, radar->m_nRadarAlpha, 0xFF, 0xFF, 0xFF);
    }

    for (s32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (!trace->m_bInUse || trace->m_bUnused0) {
            continue;
        }
        u8 sprite = trace->m_nSprite;
        switch (trace->m_eBlipType) {
        case 1:
        case 2:
        case 3:
        case 6:
            if (sprite == 7 && (CHud_m_HideRadar == 0 || radar->m_bFrontendOpen == 0)) {
                CRadar_DrawEntityBlip(radar, i);
            }
            break;
        case 4:
        case 5:
            if ((sprite == 9 || sprite == 0x1D) &&
                (sprite != 0x1D || radar->m_bFrontendOpen == 0) &&
                (CHud_m_HideRadar == 0 || radar->m_bFrontendOpen == 0)) {
                CRadar_DrawCoordBlip(radar, i);
            }
            break;
        default:
            break;
        }
    }
    for (s32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (!trace->m_bInUse || trace->m_bUnused0) {
            continue;
        }
        u8 sprite = trace->m_nSprite;
        if (sprite != 5 && sprite != 6 && sprite != 8 && sprite != 0x1D && sprite != 4) {
            continue;
        }
        switch (trace->m_eBlipType) {
        case 1:
        case 2:
        case 3:
        case 6:
            if (CHud_m_HideRadar == 0 || radar->m_bFrontendOpen == 0) {
                CRadar_DrawEntityBlip(radar, i);
            }
            break;
        case 4:
        case 5:
            if (CHud_m_HideRadar == 0 || radar->m_bFrontendOpen == 0) {
                CRadar_DrawCoordBlip(radar, i);
            }
            break;
        default:
            break;
        }
    }
    for (s32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (!trace->m_bInUse || trace->m_bUnused0) {
            continue;
        }
        switch (trace->m_eBlipType) {
        case 4:
        case 5: {
            u8 sprite = trace->m_nSprite;
            if (sprite == 5 || sprite == 6 || sprite == 8 || sprite == 7 ||
                sprite == 9 || sprite == 0x1D || sprite == 4) {
                break;
            }
            if (CHud_m_HideRadar == 0 || radar->m_bFrontendOpen == 0) {
                CRadar_DrawCoordBlip(radar, i);
            }
            break;
        }
        default:
            break;
        }
    }
    for (s32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (!trace->m_bInUse || trace->m_bUnused0) {
            continue;
        }
        switch (trace->m_eBlipType) {
        case 1:
        case 2:
        case 3:
        case 6: {
            u8 sprite = trace->m_nSprite;
            if (sprite == 5 || sprite == 6 || sprite == 8 || sprite == 7 || sprite == 4) {
                break;
            }
            if (CHud_m_HideRadar == 0 || radar->m_bFrontendOpen == 0) {
                CRadar_DrawEntityBlip(radar, i);
            }
            break;
        }
        default:
            break;
        }
    }

    CRect bounds;
    CRect_Ctor(&bounds);
    f32 extent = radar->m_fRadarRange * 1.4142135f;
    bounds.left = gRadar_004D3E68 - extent;
    bounds.top = gRadar_004D3E6C + extent;
    bounds.right = gRadar_004D3E68 + extent;
    bounds.bottom = gRadar_004D3E6C - extent;

    if (radar->m_bFrontendOpen == 0) {
        return;
    }

    const CVectorPad& origin = radar->m_vecRadarOrigin;
    const CVectorPad& prevOrigin = radar->m_vecRadarOriginPrev;
    f32 pt[2];
    f32 radarPt[2];
    if (origin.x == 0.0f && origin.y == 0.0f && origin.z == 0.0f) {
        if (CHud_m_HideRadar == 0) {
            CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
            pt[0] = playerPos->x;
            pt[1] = playerPos->y;
            CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, pt, 1.0f);
        } else {
            pt[0] = -1302.53f;
            pt[1] = 1332.85f;
            CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, pt, 1.0f);
        }
    } else if (prevOrigin.x == 0.0f && prevOrigin.y == 0.0f && prevOrigin.z == 0.0f) {
        pt[0] = origin.x;
        pt[1] = origin.y;
        CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, pt, 1.0f);
    } else {
        CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
        pt[0] = origin.x + playerPos->x - prevOrigin.x;
        pt[1] = origin.y + playerPos->y - prevOrigin.y;
        CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, pt, 1.0f);
    }
    RadarFn_001145e8(radarBase, radarPt);
    CRadar_TransformRadarPointToScreenSpace(radar, screenPt, radarPt);

    CPed* pPlayer = static_cast<CPed*>(FindPlayerPed());
    if (pPlayer == NULL || radar->m_bDrawPlayerMarker == 0) {
        return;
    }
    CPed* pPlayerDir = static_cast<CPed*>(FindPlayerPed());
    f32 dir = 0.0f;
    if (-pPlayerDir->m_matrix.up.x != 0.0f || pPlayerDir->m_matrix.up.y != 0.0f) {
        dir = CVectorAtan2(-pPlayerDir->m_matrix.up.x, pPlayerDir->m_matrix.up.y);
    }
    CRadar_DrawYouAreHereSprite(radar, screenPt[0], screenPt[1], dir);
}

void CRadar_Draw3dMarkers(CRadar* radar) {
    u8* radarBase = reinterpret_cast<u8*>(radar);
    for (u32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (!trace->m_bInUse || trace->m_bUnused0) {
            continue;
        }
        u32 display = trace->m_eBlipDisplay;
        u32 markerId = i | (static_cast<u32>(trace->m_BlipIndex) << 16);
        switch (trace->m_eBlipType) {
        case 1: {
            CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, trace->m_nEntityHandle));
            if (vehicle != NULL && (display == 3 || display == 1)) {
                CVectorPad pos = vehicle->GetPosition();
                pos.z += CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex]
                             ->GetColModel()->m_boundBox.m_vecMax.z * 1.2f + 2.5f;
                u32 col = (trace->m_nColor == 0) ? gRadar_0049A810 : gRadar_0049A818;
                u32 markerType = (CGame_currArea != 0) ? 2 : 1;
                RadarFn_0016c4b0(2.5f, 0.2f, 0.0f, markerId, markerType, &pos,
                             static_cast<u8>(col), static_cast<u8>(col >> 8),
                             static_cast<u8>(col >> 16), radar->m_nRadarAlpha,
                             0x400, 5, NULL, 0, 0);
            }
            break;
        }
        case 2: {
            CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, trace->m_nEntityHandle));
            CEntity* entity = NULL;
            bool inVehicle = false;
            if (ped != NULL) {
                entity = ped;
                if (ped->IsInVehicle()) {
                    entity = ped->m_pMyVehicle;
                    inVehicle = (entity != NULL);
                }
            }
            if (display == 3 || display == 1) {
                f32 height = (CGame_currArea == 0) ? 1.5f : 0.5f;
                f32 heightOffset = (CGame_currArea == 0) ? 1.0f : 0.8f;
                CVectorPad pos = entity->GetPosition();
                pos.z += height + heightOffset;
                u32 col = (trace->m_nColor == 0) ? gRadar_0049A810 : gRadar_0049A818;
                if (ped != NULL && (ped->m_nPedState == 0x3F || ped->m_nPedState == 0x3D ||
                                    ped->m_nPedState == 0x34 || ped->m_nPedState == 0x35)) {
                    void* anim = GetAnimHierarchyFromSkinClump(ped->m_pRwObject);
                    s32 bone = RpHAnimIDGetIndex(anim, ped->m_pFrames[1]->m_nBoneId);
                    CMatrix* matrices = static_cast<CMatrix*>(RpHAnimHierarchyGetMatrixArray(anim));
                    pos.x = matrices[bone].pos.x;
                    pos.y = matrices[bone].pos.y;
                } else if (inVehicle) {
                    pos.z = entity->GetPosition().z +
                            CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex]
                                ->GetColModel()->m_boundBox.m_vecMax.z * 1.2f + height;
                }
                u32 markerType = (CGame_currArea != 0) ? 2 : 1;
                RadarFn_0016c4b0(height, 0.2f, 0.0f, markerId, markerType, &pos,
                             static_cast<u8>(col), static_cast<u8>(col >> 8),
                             static_cast<u8>(col >> 16), radar->m_nRadarAlpha,
                             0x400, 5, NULL, 0, 0);
            }
            break;
        }
        case 3: {
            CObject* object = static_cast<CObject*>(CObjectPool_GetAt(ms_pObjectPool, trace->m_nEntityHandle));
            if (display == 4) {
                CVectorPad pos = object->GetPosition();
                f32 out[3];
                f32 width = 0.0f;
                f32 height = 0.0f;
                if (CSprite_CalcScreenCoors(&pos, out, &width, &height, 1) != 0) {
                    RwRenderStateSet(6, 0);
                    RwRenderStateSet(4, 0);
                    RwRenderStateSet(10, 1);
                    RwRenderStateSet(8, 5);
                    RwRenderStateSet(9, 6);
                    RwRenderStateSet(1, *static_cast<s32*>(gRadar_006EDD94[0]));
                    u32 col = CRadar_GetRadarTraceColour(radar, trace->m_nColor, (trace->m_nFlags >> 1) & 1);
                    CSprite_RenderBufferedOneXLUSprite(out[0], out[1], out[2], 10.0f, 10.0f, 1.0f / out[2],
                                 static_cast<u8>(col >> 24), static_cast<u8>(col >> 16),
                                 static_cast<u8>(col >> 8), 0xFF, 0xFF);
                    RwRenderStateSet(10, 0);
                    RwRenderStateSet(6, 1);
                    RwRenderStateSet(4, 1);
                }
            }
            if (display == 3 || display == 1) {
                f32 height = (CGame_currArea == 0) ? 1.0f : 0.5f;
                CVectorPad pos = object->GetPosition();
                pos.z += CModelInfo::ms_modelInfoPtrs[object->m_nModelIndex]
                             ->GetColModel()->m_boundBox.m_vecMax.z + height;
                if (CGame_currArea == 0) {
                    pos.z += 0.5f;
                }
                s32 colorIdx = trace->m_nColor;
                u32 col = (colorIdx == 0) ? gRadar_0049A810
                                          : (colorIdx == 2 ? gRadar_0049A818 : gRadar_0049A820);
                u32 markerType = (CGame_currArea != 0) ? 2 : 1;
                RadarFn_0016c4b0(height, 0.2f, 0.0f, markerId, markerType, &pos,
                             static_cast<u8>(col), static_cast<u8>(col >> 8),
                             static_cast<u8>(col >> 16), radar->m_nRadarAlpha,
                             0x400, 5, NULL, 0, 0);
            }
            break;
        }
        case 5:
            if (CTheScripts_IsPlayerOnAMission() == 0 && (display == 3 || display == 1)) {
                u8 alpha = static_cast<u8>(static_cast<f32>(radar->m_nRadarAlpha) * 0.8941177f);
                RadarFn_0016eb38(2.0f, 0.2f, markerId, 6, &trace->m_vecPos,
                             gRadar_0049A808[0], gRadar_0049A808[1], gRadar_0049A808[2],
                             alpha, 0x800, 0);
            }
            break;
        default:
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00113418);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00113d50);
#endif

#ifdef NON_MATCHING
f32 RadarFn_001145e8(u8* radar, f32* point) {
    if (radar[0x1AD9] != 0) {
        f32 dist;
        __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(dist) : "f"(point[0] * point[0] + point[1] * point[1]));
        return dist;
    }
    f32 x = point[0];
    f32 y = point[1];
    f32 dist;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(dist) : "f"(x * x + y * y));
    if (dist > 1.0f) {
        f32 inv = 1.0f / dist;
        point[0] = x * inv;
        point[1] = y * inv;
    }
    return dist;
}

u8 CRadar_CalculateBlipAlpha(CRadar* radar, f32 dist) {
    if (radar->m_bFrontendOpen != 0) {
        return 0xFF;
    }
    if (dist <= 1.0f) {
        return 0xFF;
    }
    if (dist > 10.0f) {
        return 0x80;
    }
    f32 t = (dist - 1.0f) * (1.0f / 9.0f);
    u8 alpha = static_cast<u8>(static_cast<s32>(t * 128.0f) +
                               static_cast<s32>((1.0f - t) * 255.0f));
    return static_cast<u8>(static_cast<f32>(alpha) *
                           (static_cast<f32>(radar->m_nRadarAlpha) * (1.0f / 255.0f)));
}

void CRadar_TransformRadarPointToScreenSpace(CRadar* radar, f32* out, f32* in) {
    if (radar->m_bFrontendOpen != 0) {
        f32 scale = radar->m_fMapZoom * 0.56f;
        f32 dx = in[0] - (-0.42561f);
        if (gpMenuPrefs == NULL) {
            MenuPrefs_Initialise();
        }
        if (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) {
            dx *= 1.3333334f;
        }
        out[0] = (radar->m_fMapCentreX - 240.0f) + 240.0f + dx * scale;
        out[1] = (radar->m_fMapCentreY - 114.0f) + 114.0f -
                 (in[1] - (-0.11660001f)) * 0.56f * radar->m_fMapZoom;
    } else {
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        f32 x = RadarFn_0031f2d0(TheHud);
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        f32 width = RadarFn_0031f270(TheHud);
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        f32 widthIn = RadarFn_0031f270(TheHud);
        out[0] = x + width * 0.5f + in[0] * widthIn * 0.5f;
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        f32 y = RadarFn_0031f2e0(TheHud);
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        f32 height = RadarFn_0031f2c0(TheHud);
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        f32 heightIn = RadarFn_0031f2c0(TheHud);
        out[1] = (y + height * 0.5f) - in[1] * heightIn * 0.5f;
    }
}

void CRadar_TransformScreenPointToRadarSpace(CRadar* radar, f32* out, f32* in) {
    f32 scale = radar->m_fMapZoom * 0.56f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) {
        scale *= 1.3333334f;
    }
    out[0] = (in[0] - ((radar->m_fMapCentreX - 240.0f) + 240.0f)) / scale + (-0.42561f);
    out[1] = (((radar->m_fMapCentreY - 114.0f) + 114.0f) - in[1]) / (radar->m_fMapZoom * 0.56f) + (-0.11660001f);
}

void RadarFn_00114ab0(u8* radar) {
    if (radar[0x1AD9] != 0) {
        gRadar_004D3E70 = 0.0f;
        gRadar_004D3E74 = 1.0f;
        return;
    }
    f32 dx = TheCamera_m_matrix_up_x;
    f32 dy = TheCamera_m_matrix_up_y;
    if (CCamera_GetLookDirection(&TheCamera_m_matrix_up_x - 4) != 3) {
        u32 idx = (u32)TheCamera_ActiveCam * 0x270;
        u8* cam = TheCamera_Cams + idx;
        if (*(s16*)cam == 0x10) {
            f32* mtx = *(f32**)(gRadar_006F45B0 + idx);
            dx = mtx[4];
            dy = mtx[5];
            f32 dz = mtx[6];
            f32 lenSq = dx * dx + dy * dy + dz * dz;
            if (lenSq <= 0.0f) {
                dx = 1.0f;
            } else {
                f32 len;
                __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(len) : "f"(lenSq));
                f32 inv = 1.0f / len;
                dx *= inv;
                dy *= inv;
            }
        } else {
            f32* tgt = *(f32**)(gRadar_006F45B0 + idx);
            f32* src = (f32*)(gRadar_006F4590 + idx);
            dx = tgt[12] - src[0];
            dy = tgt[13] - src[1];
        }
    }
    f32 angle = 0.0f;
    if (-dx != 0.0f || dy != 0.0f) {
        angle = CVectorAtan2(-dx, dy);
    }
    gRadar_004D3E78 = angle;
    gRadar_004D3E70 = GameSin(angle);
    gRadar_004D3E74 = GameCos(gRadar_004D3E78);
}

void CRadar_TransformRealWorldPointToRadarSpace(CRadar* radar, f32* out, f32* in, f32 scale) {
    f32 cx = (scale == 1.0f) ? gRadar_004D3E68 : (gRadar_004D3E68 - 1.5f);
    f32 cy = (scale == 1.0f) ? gRadar_004D3E6C : (gRadar_004D3E6C - 5.0f);
    f32 invRange = 1.0f / radar->m_fRadarRange;
    f32 rx = (in[0] * scale - cx) * invRange;
    f32 ry = (in[1] * scale - cy) * invRange;
    out[0] = gRadar_004D3E74 * rx + gRadar_004D3E70 * ry;
    out[1] = -gRadar_004D3E70 * rx + gRadar_004D3E74 * ry;
}

void CRadar_TransformRadarPointToRealWorldSpace(CRadar* radar, f32* out, f32* in, f32 scale) {
    f32 x = gRadar_004D3E74 * in[0] - gRadar_004D3E70 * in[1];
    f32 y = gRadar_004D3E70 * in[0] + gRadar_004D3E74 * in[1];
    x *= radar->m_fRadarRange;
    y *= radar->m_fRadarRange;
    if (scale == 1.0f) {
        x += gRadar_004D3E68;
        y += gRadar_004D3E6C;
    } else {
        x += gRadar_004D3E68 - 1.5f;
        y += gRadar_004D3E6C - 5.0f;
    }
    out[0] = x / scale;
    out[1] = y / scale;
}

void CRadar_TransformRealWorldToTexCoordSpace(CRadar* radar, f32* out, f32* in, s32 x, s32 y) {
    (void)radar;
    out[0] = in[0] - (f32)(x * 500 - 2000);
    out[0] = (out[0] * (1.0f / 500.0f) * 127.0f + 0.5f) * (1.0f / 128.0f);
    out[1] = (((f32)((8 - y) * 500 - 2000) - in[1]) * (1.0f / 500.0f) * 127.0f + 0.5f) *
             (1.0f / 128.0f);
}

u32 CRadar_SetCoordBlip(CRadar* radar, u32 type, f32* pos, u32 color, u64 display) {
    u32 idx = 0;
    while (idx < 75 && radar->m_RadarTrace[idx].m_bInUse) {
        idx++;
    }
    if (idx < 75) {
        sRadarTrace* trace = &radar->m_RadarTrace[idx];
        trace->m_eBlipType = type;
        trace->m_nColor = color;
        trace->m_bDim = true;
        trace->m_bInUse = true;
        trace->m_bUnused0 = false;
        trace->m_bShortRange = false;
        trace->m_bFriendly = false;
        trace->m_fRadius = 1.0f;
        trace->m_vecPos.x = pos[0];
        trace->m_vecPos.y = pos[1];
        trace->m_vecPos.z = pos[2];
        trace->m_vecPos.pad = pos[3];
        trace->m_nScale = 1;
        trace->m_nSprite = 0;
        trace->m_nEntityHandle = 0;
        trace->m_eBlipDisplay = display;
        return RadarFn_00110e30(reinterpret_cast<u8*>(radar), idx);
    }
    return 0xFFFFFFFF;
}

u32 CRadar_SetFriendlyCoordBlip(CRadar* radar, CVectorPad* pos) {
    u32 idx = 0;
    while (idx < 75 && radar->m_RadarTrace[idx].m_bInUse) {
        idx++;
    }
    if (idx < 75) {
        sRadarTrace* trace = &radar->m_RadarTrace[idx];
        trace->m_eBlipType = 4;
        trace->m_nColor = 0;
        trace->m_bDim = true;
        trace->m_bInUse = true;
        trace->m_bUnused0 = false;
        trace->m_bShortRange = false;
        trace->m_bFriendly = true;
        trace->m_fRadius = 1.0f;
        trace->m_vecPos = *pos;
        trace->m_nSprite = 0x10;
        trace->m_nScale = 1;
        trace->m_nEntityHandle = 0;
        trace->m_eBlipDisplay = 2;
        return RadarFn_00110e30(reinterpret_cast<u8*>(radar), idx);
    }
    return 0xFFFFFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001145e8);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114678);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114758);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114978);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114ab0);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114c98);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114d80);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114e68);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00114f00);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00115030);
#endif

#ifdef NON_MATCHING
s32 CRadar_SetShortRangeCoordBlip(CRadar* radar, u32 type, CVectorPad* pos, u32 color, u64 display) __asm__("FUN_00115150");
s32 CRadar_SetShortRangeCoordBlip(CRadar* radar, u32 type, CVectorPad* pos, u32 color, u64 display) {
    CVectorPad localPos = *pos;
    s32 blip = CRadar_SetCoordBlip(radar, type, &localPos.x, color, display);
    if (blip != -1) {
        s32 idx = radar->GetBlipIndex(blip);
        radar->m_RadarTrace[idx].m_bShortRange = 1;
        return blip;
    }
    return -1;
}
#else
s32 CRadar_SetShortRangeCoordBlip(u8* radar, u32 type, f32* pos, u32 color, u64 display) {
    f32 tmp[4];
    tmp[0] = pos[0];
    tmp[1] = pos[1];
    tmp[2] = pos[2];
    tmp[3] = pos[3];
    s32 blip = (s32)CRadar_SetCoordBlip(reinterpret_cast<CRadar*>(radar), type, tmp, color, display);
    if (blip != -1) {
        s32 idx = RadarFn_00110e78(radar, blip);
        *(u64*)(radar + idx * 0x30 + 0x2A0) |= 8ULL;
        return blip;
    }
    return -1;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 CRadar_SetEntityBlip(CRadar* radar, u32 type, s32 handle, u32 color, u64 display) {
    u32 idx = 0;
    while (idx < 75 && radar->m_RadarTrace[idx].m_bInUse) {
        idx++;
    }
    if (idx < 75) {
        sRadarTrace* trace = &radar->m_RadarTrace[idx];
        trace->m_nScale = 1;
        trace->m_eBlipType = type;
        trace->m_nColor = color;
        trace->m_nEntityHandle = handle;
        trace->m_nSprite = 0;
        trace->m_bDim = true;
        trace->m_bInUse = true;
        trace->m_bUnused0 = false;
        trace->m_bShortRange = false;
        trace->m_bFriendly = false;
        trace->m_fRadius = 1.0f;
        trace->m_eBlipDisplay = display;
        return static_cast<s32>(RadarFn_00110e30(reinterpret_cast<u8*>(radar), idx));
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001151e0);
#endif

#ifdef NON_MATCHING
void CRadar_ClearBlipForEntity(CRadar* radar, s32 type, s32 handle) __asm__("FUN_001152e8");
void CRadar_ClearBlipForEntity(CRadar* radar, s32 type, s32 handle) {
    for (u32 i = 0; i < 75; i++) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (trace->m_eBlipType == type && trace->m_nEntityHandle == handle) {
            CRadar_SetEntityHasBlip(reinterpret_cast<u8*>(radar), static_cast<s32>(i), 0);
            trace->m_eBlipType = 0;
            trace->m_nSprite = 0;
            trace->m_bInUse = false;
            trace->m_bFriendly = false;
            trace->m_eBlipDisplay = 0;
        }
    }
}
#else
void CRadar_ClearBlipForEntity(u8* radar, s32 type, s32 handle) {
    for (u32 i = 0; i < 75; i++) {
        u8* trace = radar + i * 0x30;
        if (*(s32*)(trace + 0x284) == type && *(s32*)(trace + 0x288) == handle) {
            CRadar_SetEntityHasBlip(radar, (s32)i, 0);
            u64 flags = *(u64*)(trace + 0x2A0);
            *(s32*)(trace + 0x284) = 0;
            trace[0x2A9] = 0;
            flags &= ~0x4ULL;
            flags &= ~0x10ULL;
            flags &= ~0xE0ULL;
            *(u64*)(trace + 0x2A0) = flags;
        }
    }
}
#endif

#ifdef NON_MATCHING
void CRadar_ClearBlip(CRadar* radar, s32 blipIndex) __asm__("FUN_001153b0");
void CRadar_ClearBlip(CRadar* radar, s32 blipIndex) {
    s32 idx = radar->GetBlipIndex(blipIndex);
    if (idx != -1) {
        CRadar_SetEntityHasBlip(reinterpret_cast<u8*>(radar), idx, 0);
        sRadarTrace* trace = &radar->m_RadarTrace[idx];
        trace->m_nSprite = 0;
        trace->m_eBlipType = 0;
        trace->m_bInUse = false;
        trace->m_bFriendly = false;
        trace->m_eBlipDisplay = 0;
    }
}
#else
void CRadar_ClearBlip(u8* radar, s32 blipIndex) {
    s32 idx = RadarFn_00110e78(radar, blipIndex);
    if (idx != -1) {
        CRadar_SetEntityHasBlip(radar, idx, 0);
        u8* trace = radar + idx * 0x30;
        u64 flags = *(u64*)(trace + 0x2A0);
        trace[0x2A9] = 0;
        *(s32*)(trace + 0x284) = 0;
        flags &= ~0x4ULL;
        flags &= ~0x10ULL;
        flags &= ~0xE0ULL;
        *(u64*)(trace + 0x2A0) = flags;
    }
}
#endif

#ifdef NON_MATCHING
void CRadar_ClearAllBlips(CRadar* radar) __asm__("FUN_00115430");
void CRadar_ClearAllBlips(CRadar* radar) {
    for (s32 i = 0; i < 75; i++) {
        CRadar_SetEntityHasBlip(reinterpret_cast<u8*>(radar), i, 0);
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        trace->m_eBlipType = 0;
        trace->m_nSprite = 0;
        trace->m_bInUse = false;
        trace->m_bFriendly = false;
        trace->m_eBlipDisplay = 0;
    }
}
#else
void CRadar_ClearAllBlips(u8* radar) {
    for (s32 i = 0; i < 75; i++) {
        CRadar_SetEntityHasBlip(radar, i, 0);
        u8* trace = radar + i * 0x30;
        u64 flags = *(u64*)(trace + 0x2A0);
        *(s32*)(trace + 0x284) = 0;
        trace[0x2A9] = 0;
        flags &= ~0x4ULL;
        flags &= ~0x10ULL;
        flags &= ~0xE0ULL;
        *(u64*)(trace + 0x2A0) = flags;
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"

void CRadar::ChangeBlipColour(s32 blip, s32 colour) {
    s32 idx = GetBlipIndex(blip);
    if (idx != -1) {
        m_RadarTrace[idx].m_nColor = colour;
    }
}

void CRadar::ChangeBlipBrightness(s32 blip, s32 bright) {
    s32 idx = GetBlipIndex(blip);
    if (idx != -1) {
        if (bright == 1) {
            m_RadarTrace[idx].m_bDim = 0;
        } else {
            m_RadarTrace[idx].m_bDim = 1;
        }
    }
}

void CRadar::ChangeBlipDisplay(s32 blip, s32 display) {
    s32 idx = GetBlipIndex(blip);
    if (m_bFrontendOpen) {
        display = 1;
    }
    if (idx != -1) {
        m_RadarTrace[idx].m_nScale = (u8)display;
    }
}

extern "C" {
#else
void RadarFn_001154c8(u8* radar, s32 blipIndex, u32 color) {
    s32 idx = RadarFn_00110e78(radar, blipIndex);
    if (idx != -1) {
        *(u32*)(radar + idx * 0x30 + 0x280) = color;
    }
}
__asm__(".balign 8\n");

void RadarFn_00115518(u8* radar, s32 blipIndex, s32 bright) {
    s32 idx = RadarFn_00110e78(radar, blipIndex);
    if (idx != -1) {
        if (bright == 1) {
            *(u64*)(radar + idx * 0x30 + 0x2A0) &= ~2ULL;
        } else {
            *(u64*)(radar + idx * 0x30 + 0x2A0) |= 2ULL;
        }
    }
}

void RadarFn_00115590(u8* radar, s32 blipIndex, s32 display) {
    s32 idx = RadarFn_00110e78(radar, blipIndex);
    if (radar[0x1AD9] != 0) {
        display = 1;
    }
    if (idx != -1) {
        radar[idx * 0x30 + 0x2A8] = (u8)display;
    }
}
#endif

void RadarFn_001155e8(u8* radar, s32 blipIndex, u32 scale) {
    s32 idx = RadarFn_00110e78(radar, blipIndex);
    if (idx != -1) {
        u64* flags = (u64*)(radar + idx * 0x30 + 0x2A0);
        *flags = (*flags & ~0xE0ULL) | ((u64)(scale & 7) << 5);
    }
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void CRadar_SetBlipSprite(CRadar* radar, s32 blipIndex, s32 sprite) __asm__("FUN_00115650");
void CRadar_SetBlipSprite(CRadar* radar, s32 blipIndex, s32 sprite) {
    s32 idx = radar->GetBlipIndex(blipIndex);
    if (idx != -1) {
        radar->m_RadarTrace[idx].m_nSprite = static_cast<u8>(sprite);
    }
}
#else
void CRadar_SetBlipSprite(u8* radar, s32 blipIndex, s32 sprite) {
    s32 idx = RadarFn_00110e78(radar, blipIndex);
    if (idx != -1) {
        radar[idx * 0x30 + 0x2A9] = (u8)sprite;
    }
}
#endif
__asm__(".balign 8\n");

INCLUDE_ASM("asm/nonmatchings/radar", func_001156A0);

#ifdef NON_MATCHING
void CRadar_SetFriendlyBlipsOutsideRadius(CRadar* radar, f32 radius) {
    for (s32 i = 74; i >= 0; i--) {
        sRadarTrace* trace = &radar->m_RadarTrace[i];
        if (trace->m_eBlipType != 0) {
            if (radius == 0.0f) {
                trace->m_bFriendly = true;
            } else {
                CVectorPad* playerPos = static_cast<CVectorPad*>(FindPlayerCentreOfWorld());
                f32 dx = trace->m_vecPos.x - playerPos->x;
                f32 dy = trace->m_vecPos.y - playerPos->y;
                f32 dz = trace->m_vecPos.z - playerPos->z;
                if (dx * dx + dy * dy + dz * dz >= radius * radius) {
                    trace->m_bFriendly = true;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001156a8);
#endif

#ifdef NON_MATCHING
void CRadar_ShowRadarTraceWithHeight(CRadar* radar, f32 x, f32 y, u32 size, u8 r, u8 g, u8 b, u8 a, u8 mode) {
    u32 w = FloatToInt(static_cast<f32>(size) * 0.85f);
    f32 heightF = static_cast<f32>(size) * 0.85f;
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) {
        heightF *= 1.3333334f;
    }
    u32 h = FloatToInt(heightF);
    if (TheHud == NULL) {
        CHud_Alloc();
    }
    if (RadarFn_0031f3a8(TheHud) == 1 && TheCamera_m_WideScreenOn == 0 &&
        (radar->m_bFrontendOpen == 0 || (m_snTimeInMillisecondsPauseMode % 700) > 0x15E)) {
        CRGBA col;
        CRect rect;
        switch (mode) {
        case 0:
            SetRGBA(&col, 0, 0, 0, a);
            RadarFn_003e00a8(x + static_cast<f32>(h) + 3.0f, y + static_cast<f32>(w) + 2.0f,
                         x - static_cast<f32>(h) - 3.0f, y + static_cast<f32>(w) + 2.0f, x,
                         y - static_cast<f32>(w) - 3.0f, x, y - static_cast<f32>(w) - 3.0f, &col);
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
            RadarFn_003e00a8(x + static_cast<f32>(h) + 1.0f, y + static_cast<f32>(w) + 1.0f,
                         x - static_cast<f32>(h) - 1.0f, y + static_cast<f32>(w) + 1.0f, x,
                         y - static_cast<f32>(w) - 1.0f, x, y - static_cast<f32>(w) - 1.0f, &col);
            SetRGBA(&col, r, g, b, a);
            RadarFn_003e00a8(x + static_cast<f32>(h) + 1.0f, y + static_cast<f32>(w) + 1.0f,
                         x - static_cast<f32>(h) - 1.0f, y + static_cast<f32>(w) + 1.0f, x,
                         y - static_cast<f32>(w) - 1.0f, x, y - static_cast<f32>(w) - 1.0f, &col);
            break;
        case 1:
            SetRGBA(&col, 0, 0, 0, a);
            RadarFn_003e00a8(x, y + static_cast<f32>(w) + 3.0f, x, y + static_cast<f32>(w) + 3.0f,
                         x + static_cast<f32>(h) + 3.0f, y - static_cast<f32>(w) - 2.0f,
                         x - static_cast<f32>(h) - 3.0f, y - static_cast<f32>(w) - 2.0f, &col);
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
            RadarFn_003e00a8(x, y + static_cast<f32>(w) + 1.0f, x, y + static_cast<f32>(w) + 1.0f,
                         x + static_cast<f32>(h) + 1.0f, y - static_cast<f32>(w) - 1.0f,
                         x - static_cast<f32>(h) - 1.0f, y - static_cast<f32>(w) - 1.0f, &col);
            SetRGBA(&col, r, g, b, a);
            RadarFn_003e00a8(x, y + static_cast<f32>(w) + 1.0f, x, y + static_cast<f32>(w) + 1.0f,
                         x + static_cast<f32>(h) + 1.0f, y - static_cast<f32>(w) - 1.0f,
                         x - static_cast<f32>(h) - 1.0f, y - static_cast<f32>(w) - 1.0f, &col);
            break;
        case 2:
            CRect_Init(x - static_cast<f32>(h) - 1.0f, y - static_cast<f32>(w) - 1.0f,
                         x + static_cast<f32>(h) + 1.0f, y + static_cast<f32>(w) + 1.0f, &rect);
            SetRGBA(&col, 0, 0, 0, a);
            CSprite2d_DrawRect(&rect, &col, 1);
            CRect_Init(x - static_cast<f32>(h), y - static_cast<f32>(w),
                         x + static_cast<f32>(h), y + static_cast<f32>(w), &rect);
            SetRGBA(&col, 0xFF, 0xFF, 0xFF, 0xFF);
            CSprite2d_DrawRect(&rect, &col, 1);
            CRect_Init(x - static_cast<f32>(h), y - static_cast<f32>(w),
                         x + static_cast<f32>(h), y + static_cast<f32>(w), &rect);
            SetRGBA(&col, r, g, b, a);
            CSprite2d_DrawRect(&rect, &col, 1);
            break;
        }
    }
}

void CRadar_ShowRadarMarker(CRadar* radar, CVectorPad* pos, u32 color, f32 radius) {
    (void)radar;
    (void)color;
    // The retail routine computes the debug marker line endpoints from the
    // camera matrix but does not submit them for drawing.
    const f32 scaledRadius = radius * 0.85f;
    const CVectorPad& cameraRight = TheCamera.m_matrix.right;
    volatile f32 outerX = pos->x - cameraRight.x * (scaledRadius * 1.4f);
    volatile f32 outerY = pos->y - cameraRight.y * (scaledRadius * 1.4f);
    volatile f32 outerZ = pos->z - cameraRight.z * (scaledRadius * 1.4f);
    volatile f32 innerX = pos->x - cameraRight.x * (scaledRadius * 0.5f);
    volatile f32 innerY = pos->y - cameraRight.y * (scaledRadius * 0.5f);
    volatile f32 innerZ = pos->z - cameraRight.z * (scaledRadius * 0.5f);
    (void)outerX;
    (void)outerY;
    (void)outerZ;
    (void)innerX;
    (void)innerY;
    (void)innerZ;
}

u32 CRadar_GetRadarTraceColour(void* radar, u32 color, u32 bright) {
    (void)radar;
    switch (color) {
        case 0: return bright ? 0xFF484DFF : 0x7F0000FF;
        case 1: return bright ? 0x5FA06AFF : 0x007F00FF;
        case 2: return bright ? 0x484DFFFF : 0x00007FFF;
        case 3: return bright ? 0xE1E1E1FF : 0x7F7F7FFF;
        case 4: return bright ? 0xFFFF00FF : 0x7F7F00FF;
        case 5: return bright ? 0xFFA5C9FF : 0x6E103CFF;
        case 6: return bright ? 0x1EFFFFFF : 0x005858FF;
        case 7: return 0x6E103CFF;
        default: return color;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00115788);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00116860);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00116928);

INCLUDE_ASM("asm/nonmatchings/radar", func_00116958);
#endif

#ifdef NON_MATCHING
void CRadar_SetEntityHasBlip(CRadar* radar, s32 idx, u8 flag) __asm__("FUN_00116a00");
void CRadar_SetEntityHasBlip(CRadar* radar, s32 idx, u8 flag) {
    sRadarTrace* trace = &radar->m_RadarTrace[idx];
    CEntity* entity = NULL;
    switch (trace->m_eBlipType) {
        case 1:
            entity = static_cast<CEntity*>(CVehiclePool_GetAt(ms_pVehiclePool, trace->m_nEntityHandle));
            break;
        case 2:
            entity = static_cast<CEntity*>(CPedPool_GetAt(ms_pPedPool, trace->m_nEntityHandle));
            break;
        case 3:
            entity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, trace->m_nEntityHandle));
            break;
        default:
            return;
    }
    if (entity != NULL) {
        entity->m_bFlag22 = flag & 1;
    }
}
#else
void CRadar_SetEntityHasBlip(u8* radar, s32 idx, u8 flag) {
    u8* trace = radar + idx * 0x30;
    s32 type = *(s32*)(trace + 0x284);
    u8* ent = NULL;
    switch (type) {
        case 1:
            ent = (u8*)CVehiclePool_GetAt(ms_pVehiclePool, *(s32*)(trace + 0x288));
            break;
        case 2:
            ent = (u8*)CPedPool_GetAt(ms_pPedPool, *(s32*)(trace + 0x288));
            break;
        case 3:
            ent = (u8*)CObjectPool_GetAt(ms_pObjectPool, *(s32*)(trace + 0x288));
            break;
        default:
            return;
    }
    if (ent != NULL) {
        u64* flags = (u64*)(ent + 0x48);
        *flags = (*flags & ~(1ULL << 22)) | ((u64)(flag & 1) << 22);
    }
}
#endif

#ifdef NON_MATCHING
void CRadar_DrawRotatingRadarSprite(CRadar* radar, CRadarSprite* sprite, f32 x, f32 y, f32 angle, u8 a, u8 r, u8 g, u8 b) {
    (void)radar;
    f32 pts[8];
    f32 cx = 0.0f;
    f32 cy = 1.0f;
    for (s32 i = 0; i < 4; i++) {
        f32 a2 = (angle - 0.7853982f) + static_cast<f32>(i) * 1.5707964f;
        f32 s = GameCos(a2);
        f32 c = GameSin(a2);
        pts[i * 2 + 0] = x + (s * cx + c * cy) * static_cast<f32>(gRadar_0049A730);
        f32 c2 = GameSin(a2);
        f32 s2 = GameCos(a2);
        pts[i * 2 + 1] = y + (-c2 * cx + s2 * cy) * static_cast<f32>(gRadar_0049A730);
    }
    CRGBA col;
    SetRGBA(&col, r, g, b, a);
    RadarFn_003e0028(pts[6], pts[7], pts[4], pts[5], pts[0], pts[1], pts[2], pts[3], sprite, &col);
}

void CRadar_DrawRadarSprite(CRadar* radar, f32 x, f32 y, u16 sprite, u8 a, u8 r, u8 g, u8 b) {
    CRect rect;
    CRGBA col;
    CRect_Init(x - 6.0f, y - 6.0f, x + 6.0f, y + 6.0f, &rect);
    SetRGBA(&col, r, g, b, a);
    CSprite2d_Draw(gRadar_004D3D88[sprite], &rect, &col);
    if (radar->m_bFrontendOpen != 0) {
        bool found = false;
        for (u32 i = 0; i < 75; i++) {
            if (radar->m_MapLegend[i].m_nSprite == static_cast<s16>(sprite)) {
                found = true;
            }
        }
        if (!found) {
            u16 cnt = radar->m_nMapLegendCounter;
            radar->m_MapLegend[cnt].m_nSprite = static_cast<s16>(sprite);
            radar->m_nMapLegendCounter = cnt + 1;
        }
    }
}

void CRadar_DrawYouAreHereSprite(CRadar* radar, f32 x, f32 y, f32 angle) {
    CRect rect;
    CRGBA col1;
    CRGBA col2;
    f32 a = NormaliseAngle(angle - 1.1780972f);
    if (a < 0.0f) {
        a += 6.2831855f;
    }
    u32 dir = static_cast<u32>(static_cast<s32>(7.0f - a * 1.2732395f)) & 0xFF;
    if (a > 5.8904862f) {
        dir = 7;
    }
    switch (dir) {
        case 0: y += 14.0f; break;
        case 1: y += 8.88f; x -= 8.88f; break;
        case 2: x -= 14.0f; break;
        case 3: y -= 8.88f; x -= 8.88f; break;
        case 4: y -= 14.0f; break;
        case 5: y -= 8.88f; x += 8.88f; break;
        case 6: x += 14.0f; break;
        case 7: y += 8.88f; x += 8.88f; break;
    }
    if (static_cast<u32>(m_snTimeInMillisecondsPauseMode % 700) < 0x15F) {
        CRect_Init(x - 16.0f + 1.0f, y - 16.0f + 1.0f, x + 16.0f + 1.0f, y + 16.0f + 1.0f, &rect);
        SetRGBA(&col1, 0, 0, 0, radar->m_nRadarAlpha);
        CSprite2d_Draw(gRadar_004D3D88[dir + 0x15], &rect, &col1);
        CRect_Init(x - 16.0f, y - 16.0f, x + 16.0f, y + 16.0f, &rect);
        SetRGBA(&col2, 0xFF, 0xFF, 0xFF, radar->m_nRadarAlpha);
        CSprite2d_Draw(gRadar_004D3D88[dir + 0x15], &rect, &col2);
    }
    u16 cnt = radar->m_nMapLegendCounter;
    radar->m_MapLegend[cnt].m_nSprite = static_cast<s16>(dir + 0x15);
    radar->m_nMapLegendCounter = cnt + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00116ac8);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00116cd8);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00116e08);
#endif

INCLUDE_ASM("asm/nonmatchings/radar", func_00117108);

#ifdef NON_MATCHING
void CRadar_NullSub(void) __asm__("FUN_00117110");
void CRadar_NullSub(void) {
}
#else
void CRadar_NullSub(void) {
}
#endif

#ifdef NON_MATCHING
void CRadar_GetTextureCorners(s32 x, s32 y, f32* out) {
    f32 bottom = static_cast<f32>((3 - y) * 500);
    f32 left = static_cast<f32>((x - 4) * 500);
    f32 right = static_cast<f32>((x - 3) * 500);
    f32 top = static_cast<f32>((3 - y) * 500 + 500);
    out[0] = left;
    out[1] = bottom;
    out[2] = right;
    out[3] = bottom;
    out[4] = right;
    out[5] = top;
    out[6] = left;
    out[7] = top;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00117118);
#endif

INCLUDE_ASM("asm/nonmatchings/radar", func_00117198);

#ifdef NON_MATCHING
void CRadar_DrawRadarSection(CRadar* radar, u32 x, s32 y) {
    f32 worldPts[8];
    f32 radarPts[8];
    f32 screenPts[8];
    f32 texPts[8];
    void** tex = NULL;
    CRadar_GetTextureCorners(static_cast<s32>(x), y, worldPts);
    if (CHud_m_HideRadar == 0) {
        s32 slot = static_cast<s32>((x & 1) + ((static_cast<u32>(y) & 1) * 2));
        u8* pTex = gRadar_004D3EA0 + slot * 0x2200;
        u32 section = (x < 8 && y >= 0 && y < 8) ? static_cast<u32>(y) * 8 + x : 0;
        if (radar->m_aMapSectionCache[slot] != section || RadarFn_0019b2e8(pTex) == NULL ||
            *static_cast<s32*>(RadarFn_0019b2e8(pTex)) == 0) {
            if (static_cast<s8>(radar->m_aMapSectionCache[slot]) != -1) {
                tex = static_cast<void**>(RadarFn_0019b2e8(pTex));
                if (*tex != NULL && *static_cast<s32*>(*tex) != 0) {
                    RadarFn_00408f10(tex, 0);
                }
            }
            radar->m_aMapSectionCache[slot] = static_cast<u8>(section);
            u8* pRaster = gRadar_004D3E80 + slot * 0x2200;
            RadarFn_0021fa38(pRaster, radar->m_apMapSectionTex[section], 0x2200, 0);
            struct { void* a; u32 b; void* c; } tmp = { &gRadar_00746578, 0, NULL };
            tmp.c = RadarFn_00324a50(&tmp, pRaster, 0);
        }
        if (pTex != NULL) {
            tex = static_cast<void**>(RadarFn_0019b2e8(pTex));
        }
        if (tex == NULL) {
            return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        CRadar_TransformRealWorldPointToRadarSpace(radar, &radarPts[i * 2], &worldPts[i * 2], 0.9921875f);
    }
    for (s32 i = 0; i < 4; i++) {
        f32 tmp[2];
        CRadar_TransformRadarPointToRealWorldSpace(radar, tmp, &radarPts[i * 2], 0.9921875f);
        CRadar_TransformRealWorldToTexCoordSpace(radar, &texPts[i * 2], tmp, static_cast<s32>(x), y);
        CRadar_TransformRadarPointToScreenSpace(radar, &screenPts[i * 2], &radarPts[i * 2]);
        screenPts[i * 2 + 0] = static_cast<f32>(static_cast<s32>(screenPts[i * 2 + 0] * 1.3333334f * 16.0f)) * 0.0625f;
        screenPts[i * 2 + 1] = static_cast<f32>(static_cast<s32>(screenPts[i * 2 + 1] * 1.6470588f * 16.0f)) * 0.0625f;
    }
    CRGBA col;
    if (CHud_m_HideRadar == 0) {
        RwRenderStateSet(1, *static_cast<s32*>(*tex));
        SetRGBA(&col, 0xFF, 0xFF, 0xFF, radar->m_nRadarAlpha);
        RadarFn_003e0720(4, screenPts, texPts, &col);
    } else {
        RwRenderStateSet(1, 0);
        SetRGBA(&col, 0xCC, 0xCC, 0xCC, radar->m_nRadarAlpha);
        RadarFn_003e0720(4, screenPts, texPts, &col);
    }
    RadarFn_002fbe08(5, &gRadar_0072A510, 4);
}

void CRadar_DrawRadarMask(CRadar* radar) {
    f32 corners[8] = { 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f };
    f32 fan[16];
    RwRenderStateSet(1, 0);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(0xB, 0);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(5, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(10, 1);
    for (s32 i = 0; i < 4; i++) {
        f32 in[2] = { corners[i * 2], corners[i * 2 + 1] };
        CRadar_TransformRadarPointToScreenSpace(radar, &fan[0], in);
        fan[0] *= 1.3333334f;
        fan[1] *= 1.6470588f;
        for (s32 j = 0; j < 7; j++) {
            f32 a = static_cast<f32>(j) * 0.2617994f;
            in[0] = GameCos(a) * corners[i * 2];
            in[1] = GameSin(a) * corners[i * 2 + 1];
            CRadar_TransformRadarPointToScreenSpace(radar, &fan[(j + 1) * 2], in);
            fan[(j + 1) * 2 + 0] *= 1.3333334f;
            fan[(j + 1) * 2 + 1] *= 1.6470588f;
        }
        RadarFn_003e0820(8, fan);
        RadarFn_002fbe08(5, &gRadar_0072A510, 8);
    }
}

void CRadar_DrawRadarMap(CRadar* radar) {
    CRect rect;
    GsState_SetFlags(&GsState, 1, 1);
    if (TheHud == NULL) { CHud_Alloc(); }
    f32 rx = RadarFn_0031f2d0(TheHud);
    if (TheHud == NULL) { CHud_Alloc(); }
    f32 ry = RadarFn_0031f2e0(TheHud);
    if (TheHud == NULL) { CHud_Alloc(); }
    f32 rx2 = RadarFn_0031f2d0(TheHud);
    if (TheHud == NULL) { CHud_Alloc(); }
    f32 rw = RadarFn_0031f270(TheHud);
    if (TheHud == NULL) { CHud_Alloc(); }
    f32 ry2 = RadarFn_0031f2e0(TheHud);
    if (TheHud == NULL) { CHud_Alloc(); }
    f32 rh = RadarFn_0031f2c0(TheHud);
    CRect_Init(rx, ry, rx2 + rw, ry2 + rh, &rect);
    CRadar_DrawRadarMask(radar);
    f32 radarExtentPts[8] = { 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f };
    f32 minTileX = gRadar_0049A760, maxTileX = gRadar_0049A764;
    f32 minTileY = gRadar_0049A760, maxTileY = gRadar_0049A764;
    for (s32 i = 0; i < 4; i++) {
        f32 worldPt[2];
        CRadar_TransformRadarPointToRealWorldSpace(radar, worldPt, &radarExtentPts[i * 2], 1.0f);
        f32 tileX = worldPt[0] * 0.002f + 4.0f;
        f32 tileY = 4.0f - worldPt[1] * 0.002f;
        if (tileX > maxTileX) maxTileX = tileX;
        if (tileX < minTileX) minTileX = tileX;
        if (tileY > maxTileY) maxTileY = tileY;
        if (tileY < minTileY) minTileY = tileY;
    }
    f32 floorMinX = FloorF(minTileX);
    f32 floorMaxX = FloorF(maxTileX);
    f32 floorMinY = FloorF(minTileY);
    f32 floorMaxY = FloorF(maxTileY);
    if (floorMinX == floorMaxX && (minTileX - FloorF(minTileX)) < (ceilf(maxTileX) - maxTileX)) {
        floorMinX -= 1.0f;
    }
    if (floorMinY == floorMaxY && (minTileY - FloorF(minTileY)) < (ceilf(maxTileY) - maxTileY)) {
        floorMinY -= 1.0f;
    }
    RwRenderStateSet(0xB, 0);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(5, 1);
    RwRenderStateSet(4, 1);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(10, 0);
    RwRenderStateSet(2, 1);
    RwRenderStateSet(3, 0);
    f32 radarMin[2] = { -1.0f, -1.0f };
    f32 radarMax[2] = { 1.0f, 1.0f };
    f32 screenMin[2];
    f32 screenMax[2];
    CRadar_TransformRadarPointToScreenSpace(radar, screenMin, radarMin);
    CRadar_TransformRadarPointToScreenSpace(radar, screenMax, radarMax);
    Timer2_SetScissorRect(static_cast<s32>(screenMin[0]), static_cast<s32>(screenMax[1]),
                 static_cast<s32>(screenMax[0] - screenMin[0] - 1.0f),
                 static_cast<s32>(screenMin[1] - screenMax[1] - 1.0f));
    s32 tileX = static_cast<s32>(floorMinX);
    s32 tileY = static_cast<s32>(floorMinY);
    CRadar_DrawRadarSection(radar, tileX, tileY);
    CRadar_DrawRadarSection(radar, tileX + 1, tileY);
    CRadar_DrawRadarSection(radar, tileX, tileY + 1);
    CRadar_DrawRadarSection(radar, tileX + 1, tileY + 1);
    Timer2_SetScissorRect(0, 0, 640, 448);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(6, 0);
    GsState_SetFlags(&GsState, 1, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001171a8);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00117660);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_001178f8);
#endif

INCLUDE_ASM("asm/nonmatchings/radar", func_00117E20);

#ifdef NON_MATCHING
s32 CRadar_ReturnZero(void) __asm__("FUN_00117e28");
s32 CRadar_ReturnZero(void) {
    return 0;
}

u32 CRadar_RemoveMapEntity(CRadar* radar, s8 type, u32 id) __asm__("FUN_00117e38");
u32 CRadar_RemoveMapEntity(CRadar* radar, s8 type, u32 id) {
    sRadarMapEntry* head = radar->m_pMapEntityList;
    sRadarMapEntry* current = head->m_pNext;
    while (current != head) {
        sRadarMapEntry* next = current->m_pNext;
        CSpecialCarEntity* entity = static_cast<CSpecialCarEntity*>(current->m_pObject);
        CSpecialCarAttachment* attachment = entity->m_pAttachedEntity;
        if (type == static_cast<s8>(attachment->m_aFlagBytes[3]) &&
            id == attachment->m_nUnk08) {
            sRadarMapEntry* listHead = radar->m_pMapEntityList;
            sRadarMapEntry* entry = listHead->m_pNext;
            while (entry != listHead) {
                sRadarMapEntry* nextEntry = entry->m_pNext;
                if (current->m_pObject == entry->m_pObject) {
                    sRadarMapEntry* prev = entry->m_pPrev;
                    prev->m_pNext = nextEntry;
                    nextEntry->m_pPrev = prev;
                    if (entry != NULL) {
                        StlPoolFree(entry, 0xC);
                    }
                }
                entry = nextEntry;
            }
        }
        current = next;
    }
    return 0;
}

void CRadar_DrawRadarTrail(CRadar* radar, s32 index, u16 sprite) __asm__("FUN_00117f90");
void CRadar_DrawRadarTrail(CRadar* radar, s32 index, u16 sprite) {
    f32 sentinel = gRadar_0049A788;
    sRadarTrailPoint* point = &radar->m_aRadarTrailPoints[index][0];
    for (s32 i = 0; i <= 100; i++, point++) {
        if (point->x == sentinel && point->y == sentinel) {
            break;
        }
        f32 worldPt[2] = { point->x, point->y };
        f32 radarPt[2];
        f32 screenPt[2];
        CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, worldPt, 1.0f);
        CRadar_TransformRadarPointToScreenSpace(radar, screenPt, radarPt);
        CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, 0xFF, 0xFF, 0xFF, 0xFF);
    }
}

void CRadar_AppendRadarTrailPoint(CRadar* radar, s32 index, const sRadarTrailPoint* pos) __asm__("FUN_001180a0");
void CRadar_AppendRadarTrailPoint(CRadar* radar, s32 index, const sRadarTrailPoint* pos) {
    f32 sentinel = gRadar_0049A78C;
    sRadarTrailPoint* point = &radar->m_aRadarTrailPoints[index][0];
    while (!(point->x == sentinel && point->y == sentinel)) {
        point++;
    }
    point->x = pos->x;
    point->y = pos->y;
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00117e28);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00117e38);

INCLUDE_ASM("asm/nonmatchings/radar", func_00117F80);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00117f90);

INCLUDE_ASM("asm/nonmatchings/radar", func_00118098);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_001180a0);
#endif

#ifdef NON_MATCHING
void CRadar_ResetRadarTrails(CRadar* radar) {
    f32 sentinel = gRadar_0049A790;
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 99; j >= 0; j--) {
            radar->m_aRadarTrailPoints[i][j].x = sentinel;
            radar->m_aRadarTrailPoints[i][j].y = sentinel;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", func_00118144);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00118148);
#endif

#ifdef NON_MATCHING
void CRadar_SaveRadarTrails(CRadar* radar, void* buf, u32* size) {
    *size = 0x960;
    sRadarTrailPoint* src = &radar->m_aRadarTrailPoints[0][0];
    sRadarTrailPoint* dst = static_cast<sRadarTrailPoint*>(buf);
    for (s32 i = 0; i < 3 * 100; i++) {
        dst[i] = src[i];
    }
}

void CRadar_LoadRadarTrails(CRadar* radar, void* buf) {
    sRadarTrailPoint* dst = &radar->m_aRadarTrailPoints[0][0];
    sRadarTrailPoint* src = static_cast<sRadarTrailPoint*>(buf);
    for (s32 i = 0; i < 3 * 100; i++) {
        dst[i] = src[i];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001181a8);

INCLUDE_ASM("asm/nonmatchings/radar", FUN_00118288);
#endif

#ifdef NON_MATCHING
void CRadar_DrawEmpireSites(CRadar* radar, f32 x, f32 y, f32 scale, s32 sx, s32 sy, s32 sw, s32 sh, u32 textColor, s32 showCursor) {
    x += (f32)(sw / 2);
    y += (f32)(sh / 2);
    s32 hovered = -1;
    s32 hoverGang = 0;
    f32 hx = 0.0f, hy = 0.0f;
    if (gpEmpireMgr == NULL) {
        CEmpireMgr_Alloc();
    }
    if (gpEmpireMgr->m_nTotalSites <= 0) {
        return;
    }
    for (s32 i = 0; ; i++) {
        if (gpEmpireMgr == NULL) { CEmpireMgr_Alloc(); }
        if (i >= gpEmpireMgr->m_nTotalSites) {
            break;
        }
        if (gpEmpireMgr == NULL) { CEmpireMgr_Alloc(); }
        CEmpireSite* site = static_cast<CEmpireSite*>(RadarFn_002e4ac8(gpEmpireMgr, i));
        f32 radarPt[2];
        f32 screenPt[2];
        CRadar_TransformRealWorldPointToRadarSpace(radar, radarPt, &site->m_vecPos.x, 1.0f);
        CRadar_TransformRadarPointToScreenSpace(radar, screenPt, radarPt);
        u32 siteColor = RadarFn_002e4cb8(site);
        CRGBA col;
        col.r = (u8)siteColor;
        col.g = (u8)(siteColor >> 8);
        col.b = (u8)(siteColor >> 16);
        col.a = (u8)(siteColor >> 24);
        u16 sprite = (site->m_nState == 5) ? 0x1F : ((site->m_bHasWorkshop != 0) ? 0x1E : 0x1D);
        CRadar_DrawRadarSprite(radar, screenPt[0], screenPt[1], sprite, col.a, col.r, col.g, col.b);

        f32 barX = screenPt[0] + 8.0f;
        f32 barY = screenPt[1] - 2.0f;
        if (gpMenuPrefs == NULL) { MenuPrefs_Initialise(); }
        f32 barW = (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) ? 4.0f : 3.0f;
        CRect rect;
        CRGBA rectCol;
        CRect_Init(barX - 1.0f, barY + 9.0f, barX + barW + 1.0f, barY - 9.0f, &rect);
        SetRGBA(&rectCol, 0, 0, 0, 0x7F);
        CSprite2d_DrawRect(&rect, &rectCol, 1);

        CRect_Init(barX, barY + 8.0f, barX + barW, barY - 8.0f, &rect);
        SetRGBA(&rectCol, 0xFF, 0, 0, 0xB4);
        CSprite2d_DrawRect(&rect, &rectCol, 1);

        f32 health = RadarFn_002e4c20(site);
        CRect_Init(barX, barY - 8.0f, barX + barW, (barY - 8.0f) + (1.0f - health) * 17.0f, &rect);
        SetRGBA(&rectCol, 0x46, 0x1E, 0x1E, 0xB4);
        CSprite2d_DrawRect(&rect, &rectCol, 1);

        if (site->m_nState == 3) {
            CRGBA32 iconCol;
            SetRGBA(&iconCol, 0xFF, 0xFF, 0xFF, 0xFF);
            CRadar_DrawEmpireSiteIcon(radar, screenPt, iconCol.color32);
        }
        if (showCursor != 0) {
            if (gpMenuPrefs == NULL) { MenuPrefs_Initialise(); }
            f32 tol = (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) ? 16.0f : 12.0f;
            if (screenPt[0] >= x - tol && screenPt[0] <= x + tol &&
                screenPt[1] >= y - 12.0f && screenPt[1] <= y + 12.0f) {
                hx = screenPt[0];
                hy = screenPt[1];
                hoverGang = site->m_nOwnerId;
                hovered = i;
            }
        }
    }
    Timer2_SetScissorRect(sx, sy, sw, sh);
    CRadar_DrawBlips(radar);
    if (hovered >= 0) {
        CRGBA boxCol;
        CRGBA textCol;
        SetRGBA(&boxCol, 0xFF, 0x8B, 0xC2, 0xB4);
        if (gpMenuPrefs == NULL) { MenuPrefs_Initialise(); }
        f32 tol = (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) ? 16.0f : 12.0f;
        f32 w4 = (MenuPrefs_GetWidescreen(gpMenuPrefs) == 0) ? 5.3333335f : 4.0f;
        CRect rect;
        CRect_Init(hx - tol - 4.0f, hy - 16.0f, hx - tol, hy - 8.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx + tol + 4.0f, hy - 16.0f, hx + tol, hy - 8.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx - tol - 4.0f, hy + 16.0f, hx - tol, hy + 8.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx + tol + 4.0f, hy + 16.0f, hx + tol, hy + 8.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx - tol, hy - 16.0f, hx - tol + w4, hy - 12.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx + tol, hy - 16.0f, hx + tol - w4, hy - 12.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx - tol, hy + 16.0f, hx - tol + w4, hy + 12.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        CRect_Init(hx + tol, hy + 16.0f, hx + tol - w4, hy + 12.0f, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);

        s32 halfW = sw / 2;
        s32 halfH = sh / 2;
        y -= (f32)halfH;
        SetRGBA(&textCol, 100, 100, 100, 0xBE);
        f32 boxX1 = (f32)(halfW + 0x28);
        f32 boxX2 = (f32)(halfW + 0xE6);
        f32 boxY1, boxY2, triY1, triY2;
        if (x - (f32)halfW <= 0.0f || y <= 0.0f) {
            boxY1 = (f32)(halfH + 0x28);
            boxY2 = (f32)(halfH + 0x6D);
            triY1 = hy + 16.0f;
            triY2 = boxY1;
        } else {
            boxY1 = (f32)(halfH - 0x28);
            boxY2 = (f32)(halfH - 0x6D);
            triY1 = hy - 16.0f;
            triY2 = boxY2;
        }
        CRect_Init(boxX1, boxY1, boxX2, boxY2, &rect);
        CSprite2d_DrawRect(&rect, &boxCol, 1);
        if (x - (f32)halfW >= 0.0f || y <= 0.0f) {
            RadarFn_003e00a8(hx + tol + 4.0f, triY1, boxX2, boxY1, boxX1, boxY1, boxX1, boxY1, &boxCol);
        } else {
            RadarFn_003e00a8(hx + tol + 4.0f, triY1, boxX1, boxY1, boxX1, boxY2, boxX1, boxY2, &boxCol);
        }
        Font_SetStyle(1);
        Font_Reset();
        Font_SetScale(scale);
        CRGBA fontCol;
        RGBA_Make(&fontCol, (u8)textColor, (u8)(textColor >> 16), (u8)(textColor >> 8), (u8)(textColor >> 24));
        Font_SetColor(&fontCol);
        if (gpEmpireMgr == NULL) { CEmpireMgr_Alloc(); }
        CEmpireSite* site = static_cast<CEmpireSite*>(RadarFn_002e4ac8(gpEmpireMgr, hovered));
        u8 rank = gpEmpireMgr->m_aSiteRank[site->m_nOwnerId];
        s32 level = site->m_nLevel;
        bool active = (site->m_nState != 5);
        char rankStr[16];
        char levelStr[16];
        char gangStr[16];
        if (rank < 10) {
            FormatString(rankStr, (rank < 9) ? gRadar_0049A7B0 : gRadar_0049A7A8, rank + 1);
            FormatString(levelStr, gRadar_0049A7C0, level + 1);
        } else {
            FormatString(rankStr, gRadar_0049A798);
            FormatString(levelStr, gRadar_0049A7A0);
        }
        FormatString(gangStr, gRadar_0049A7D0, hoverGang);
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        s32 tx = (s32)boxX1;
        s32 ty = (s32)triY2;
        Font_PrintString(RadarFn_003fb1a8(gTextObject, gRadar_0049A7E0), tx + 10, ty + 5);
        Font_PrintString(RadarFn_003fb1a8(gTextObject, rankStr), tx + 0x5A, ty + 5);
        Font_PrintString(RadarFn_003fb1a8(gTextObject, gRadar_0049A7E8), tx + 10, ty + 0x14);
        Font_PrintString(RadarFn_003fb1a8(gTextObject, active ? gangStr : gRadar_0049A7A0), tx + 0x5A, ty + 0x14);
        Font_PrintString(RadarFn_003fb1a8(gTextObject, gRadar_0049A7F0), tx + 10, ty + 0x23);
        Font_PrintString(RadarFn_003fb1a8(gTextObject, active ? levelStr : gRadar_0049A7A0), tx + 0x5A, ty + 0x23);
        Timer2_SetScissorRect(sx, sy, sw, sh);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00118360);
#endif

#ifdef NON_MATCHING
void CRadar_DrawEmpireSiteIcon(CRadar* radar, f32* pos, u32 color) {
    u32 time = (radar->m_bFrontendOpen == 0) ? m_snTimeInMilliseconds : m_snTimeInMillisecondsPauseMode;
    u32 idx = ((time & 0x1FF) >> 7) + 0x1F;
    if (idx > 0x1F) {
        CRGBA32 col;
        col.color32 = color;
        CRect rect;
        CRect_Init(pos[0] - 4.0f - 8.0f, pos[1] - 8.0f, pos[0] - 4.0f, pos[1] + 8.0f, &rect);
        RadarFn_003dff80(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, gRadar_004D3D88[idx], &rect, &col);
        CRect_Init(pos[0] + 4.0f, pos[1] - 8.0f, pos[0] + 4.0f + 8.0f, pos[1] + 8.0f, &rect);
        RadarFn_003dff80(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, gRadar_004D3D88[idx], &rect, &col);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_001197c0);
#endif

#ifdef NON_MATCHING
void RadarFn_00119918(u8* radar, f32 radius) {
    RwRenderStateSet(6, 0);
    RwRenderStateSet(4, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 5);
    RwRenderStateSet(9, 6);
    for (s32 i = 0; i < 75; i++) {
        u8* trace = radar + i * 0x30;
        u64 flags = *(u64*)(trace + 0x2A0);
        if ((flags & 4) && *(s32*)(trace + 0x284) != 0 && (flags & 0xE0) != 0) {
            s32 type = *(s32*)(trace + 0x284);
            f32 pos[4];
            bool ok = false;
            if (type == 2) {
                u8* ped = (u8*)CPedPool_GetAt(ms_pPedPool, *(s32*)(trace + 0x288));
                if (ped != NULL) {
                    u8* ent = (IsPedInVehicle(ped) != 0) ? *(u8**)(ped + 0x480) : ped;
                    pos[0] = *(f32*)(ent + 0x30);
                    pos[1] = *(f32*)(ent + 0x34);
                    pos[2] = *(f32*)(ent + 0x38);
                    pos[3] = *(f32*)(ent + 0x3C);
                    ok = true;
                }
            } else if (type == 1) {
                u8* veh = (u8*)CVehiclePool_GetAt(ms_pVehiclePool, *(s32*)(trace + 0x288));
                if (veh != NULL) {
                    pos[0] = *(f32*)(veh + 0x30);
                    pos[1] = *(f32*)(veh + 0x34);
                    pos[2] = *(f32*)(veh + 0x38);
                    pos[3] = *(f32*)(veh + 0x3C);
                    ok = true;
                }
            }
            if (ok) {
                if (-(TheCamera_m_matrix_up_x * pos[0] + TheCamera_m_matrix_up_y * pos[1] + TheCamera_m_matrix_up_z * pos[2]) <
                    -(TheCamera_m_matrix_up_x * TheCamera_m_matrix_pos_x + TheCamera_m_matrix_up_y * TheCamera_m_matrix_pos_y + TheCamera_m_matrix_up_z * TheCamera_m_matrix_pos_z)) {
                    RwRenderStateSet(1, *(s32*)gRadar_006EDD90);
                    f32 out[3];
                    f32 w = 0.0f, h = 0.0f;
                    CSprite_CalcScreenCoors(pos, out, &w, &h, 1);
                    out[0] -= 320.0f;
                    out[1] -= 224.0f;
                    f32 d2 = out[0] * out[0] + out[1] * out[1];
                    f32 dist;
                    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(dist) : "f"(d2));
                    if (dist > radius) {
                        if (d2 <= 0.0f) {
                            out[0] = 1.0f;
                        } else {
                            f32 inv = 1.0f / dist;
                            out[0] *= inv;
                            out[1] *= inv;
                        }
                        f32 ang = Acos(-out[0]) + 3.1415927f;
                        if (out[1] < 0.0f) {
                            ang = -ang;
                        }
                        u16 alpha = 0xFF;
                        if (dist > 300.0f) {
                            alpha = 0x80;
                        } else if (dist > radius + 100.0f) {
                            alpha = (u16)FloatToInt((1.0f - (dist - (radius + 100.0f)) / (300.0f - (radius + 100.0f))) * 127.0f + 128.0f);
                        }
                        u32 col = CRadar_GetRadarTraceColour(radar, *(u32*)(trace + 0x280), (u32)((flags >> 1) & 1));
                        RadarFn_003a0d08(out[0] * radius + 320.0f, out[1] * radius + 224.0f, 12.0f, 8.0f, 8.0f,
                                     1.0f / 12.0f, ang, (u8)(col >> 24), (u8)(col >> 16), (u8)(col >> 8), (u8)alpha, (u8)alpha, 0);
                    }
                }
            }
        }
    }
    RwRenderStateSet(10, 0);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(4, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00119918);
#endif

#ifdef NON_MATCHING
void CRadar_InitialiseSpritePointers(s32 bInit, s32 spriteIndex) {
    if (spriteIndex == 0xFFFF && bInit != 0) {
        gRadar_004D3D88[0] = NULL;
        #define SET_RADAR_SPRITE(i) \
            if (gRadar == NULL) { CRadar_Alloc(); } \
            gRadar_004D3D88[(i) + 1] = &gRadar->m_RadarSprites[i]
        SET_RADAR_SPRITE(0);  SET_RADAR_SPRITE(1);  SET_RADAR_SPRITE(2);  SET_RADAR_SPRITE(3);
        SET_RADAR_SPRITE(4);  SET_RADAR_SPRITE(5);  SET_RADAR_SPRITE(6);  SET_RADAR_SPRITE(7);
        SET_RADAR_SPRITE(8);  SET_RADAR_SPRITE(9);  SET_RADAR_SPRITE(10); SET_RADAR_SPRITE(11);
        SET_RADAR_SPRITE(12); SET_RADAR_SPRITE(13); SET_RADAR_SPRITE(14); SET_RADAR_SPRITE(15);
        SET_RADAR_SPRITE(16); SET_RADAR_SPRITE(17); SET_RADAR_SPRITE(18); SET_RADAR_SPRITE(19);
        SET_RADAR_SPRITE(20); SET_RADAR_SPRITE(21); SET_RADAR_SPRITE(22); SET_RADAR_SPRITE(23);
        SET_RADAR_SPRITE(24); SET_RADAR_SPRITE(25); SET_RADAR_SPRITE(26); SET_RADAR_SPRITE(27);
        SET_RADAR_SPRITE(28); SET_RADAR_SPRITE(29); SET_RADAR_SPRITE(30); SET_RADAR_SPRITE(31);
        SET_RADAR_SPRITE(32); SET_RADAR_SPRITE(33); SET_RADAR_SPRITE(34); SET_RADAR_SPRITE(35);
        SET_RADAR_SPRITE(36); SET_RADAR_SPRITE(37); SET_RADAR_SPRITE(38); SET_RADAR_SPRITE(39);
        SET_RADAR_SPRITE(40); SET_RADAR_SPRITE(41); SET_RADAR_SPRITE(42); SET_RADAR_SPRITE(43);
        SET_RADAR_SPRITE(44); SET_RADAR_SPRITE(45); SET_RADAR_SPRITE(46); SET_RADAR_SPRITE(47);
        SET_RADAR_SPRITE(48); SET_RADAR_SPRITE(49); SET_RADAR_SPRITE(50); SET_RADAR_SPRITE(51);
        SET_RADAR_SPRITE(52); SET_RADAR_SPRITE(53);
        #undef SET_RADAR_SPRITE
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/radar", FUN_00119e00);
#endif

void RadarFn_0011a438(void) {
    CRadar_InitialiseSpritePointers(1, 0xFFFF);
}

}
