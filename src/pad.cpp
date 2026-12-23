#include "common.h"

extern "C" {

extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern s32 CPad_bDisplayNoControllerMessage __asm__("D_004CD338");
extern s32 CPad_bObsoleteControllerMessage __asm__("D_004CD33C");
extern u32 gPad_00481CD8 __asm__("D_00481CD8");
extern s32 gPad_00487A58 __asm__("D_00487A58");
extern s32 CPad_bInvertLook4Pad __asm__("D_00487A5C");
extern u32 gPad_00487A60 __asm__("D_00487A60");
extern s16 gPad_00487A78 __asm__("D_00487A78");
extern u8 gPad_00487A7A __asm__("D_00487A7A");
extern u32 gPad_00487A7C __asm__("D_00487A7C");
extern s16 gPad_00487A80 __asm__("D_00487A80");
extern s16 gPad_00487A82 __asm__("D_00487A82");
extern s16 gPad_00487A84 __asm__("D_00487A84");
extern s16 gPad_00487A86 __asm__("D_00487A86");
extern u32 ms_pPedPool __asm__("D_00487A94");
extern u32 ms_pVehiclePool __asm__("D_00487A98");
extern u32 m_snTimeInMillisecondsPauseMode __asm__("D_00488280");
extern s32 CGame_currArea __asm__("D_00489F7C");
extern s32 gPad_00489F90 __asm__("D_00489F90");
extern s32 gPad_0048A9A4 __asm__("D_0048A9A4");
extern u8* gpMenuPrefs __asm__("D_0048F3D0");
extern u8* gGameState __asm__("D_0048F820");
extern u8 gPlayers[] __asm__("D_004E4910");
extern s32 ScriptParams __asm__("D_0050DEF8");
extern s32 gPad_0050DEFC __asm__("D_0050DEFC");
extern s32 gPad_0050DF00 __asm__("D_0050DF00");
extern s32 gPad_0050DF04 __asm__("D_0050DF04");
extern s32 gPad_0050DF08 __asm__("D_0050DF08");
extern s32 gPad_0050DF0C __asm__("D_0050DF0C");
extern u8 gPad_005147A8[] __asm__("D_005147A8");
extern u8 gPad_00514950[] __asm__("D_00514950");
extern u8 TheCamera[] __asm__("D_006F44D0");
extern f32 TheCamera_m_matrix_up_x __asm__("D_006F44E0");
extern f32 TheCamera_m_matrix_up_y __asm__("D_006F44E4");
extern f32 TheCamera_m_matrix_up_z __asm__("D_006F44E8");
extern f32 TheCamera_m_matrix_pos_x __asm__("D_006F4500");
extern f32 TheCamera_m_matrix_pos_y __asm__("D_006F4504");
extern f32 TheCamera_m_matrix_pos_z __asm__("D_006F4508");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 TheCamera_Cams[] __asm__("D_006F4540");
extern f32 gPad_006F4C98 __asm__("D_006F4C98");
extern f32 gPad_006F4CBC __asm__("D_006F4CBC");
extern s16 TheCamera_m_PlayerWeaponMode_Mode __asm__("D_006F4CC0");
extern s32 TheCamera_m_WideScreenOn __asm__("D_006F4D14");
extern u8* TheHud __asm__("D_0048F374");
extern void* gTextObject __asm__("D_0048A2A0");
extern u8 gPad_004B0A50[] __asm__("D_004B0A50");
extern u8 gPad_004B0C08[] __asm__("D_004B0C08");
extern s32 gPad_00486454 __asm__("D_00486454");
extern u8* gPad_004901A0 __asm__("D_004901A0");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern s32 gPad_004CD444 __asm__("D_004CD444");
extern s32 gPad_004CD438 __asm__("D_004CD438");
extern s32 gPad_00486DE4 __asm__("D_00486DE4");
extern s32 gPad_00489F78 __asm__("D_00489F78");
extern u8 gPad_00514958[] __asm__("D_00514958");
extern u8 func_00478F18[];
extern u32 gbFastTime __asm__("D_0048A618");
extern u32 gPad_00488000 __asm__("D_00488000");
extern u32 gPad_004883C0 __asm__("D_004883C0");
extern u32 gPad_004CD440 __asm__("D_004CD440");
extern u32 gPad_00486D8C __asm__("D_00486D8C");
extern u32 gPad_00486D90 __asm__("D_00486D90");
extern u32 gPad_00486D94 __asm__("D_00486D94");
extern u32 gPad_00486D98 __asm__("D_00486D98");
extern f32 ms_fTimeScale __asm__("D_004CD168");
extern u32 bWheelsOnlyCheat __asm__("D_0048A154");
extern u32 gPad_0048A158 __asm__("D_0048A158");
extern u32 bGripCheat __asm__("D_0048A15C");
extern u32 gPad_0048A160 __asm__("D_0048A160");
extern u32 gPad_0048A164 __asm__("D_0048A164");
extern u32 gPad_0048A168 __asm__("D_0048A168");
extern u32 bHoverCheat __asm__("D_0048A16C");
extern u32 gPad_0048A170 __asm__("D_0048A170");
extern u32 gPad_0048A174 __asm__("D_0048A174");
extern u32 gPad_0048A178 __asm__("D_0048A178");
extern u32 gPad_00489E78 __asm__("D_00489E78");
extern u32 gPad_00489E7C __asm__("D_00489E7C");
extern u32 gPad_0048A9B4 __asm__("D_0048A9B4");

extern u8 gPad_00481A70[] __asm__("D_00481A70");
extern u8 gPad_00481A80[] __asm__("D_00481A80");
extern u8 gPad_00481A90[] __asm__("D_00481A90");
extern u8 gPad_00481AA0[] __asm__("D_00481AA0");
extern u8 gPad_00481AB0[] __asm__("D_00481AB0");
extern u8 gPad_00481AC0[] __asm__("D_00481AC0");
extern u8 gPad_00481AD0[] __asm__("D_00481AD0");
extern u8 gPad_00481AE0[] __asm__("D_00481AE0");
extern u8 gPad_00481AF0[] __asm__("D_00481AF0");
extern u8 gPad_00481B00[] __asm__("D_00481B00");
extern u8 gPad_00481B10[] __asm__("D_00481B10");
extern u8 gPad_00481B20[] __asm__("D_00481B20");
extern u8 gPad_00481B30[] __asm__("D_00481B30");
extern u8 gPad_00481B40[] __asm__("D_00481B40");
extern u8 gPad_00481B50[] __asm__("D_00481B50");
extern u8 gPad_00481B60[] __asm__("D_00481B60");
extern u8 gPad_00481B70[] __asm__("D_00481B70");
extern u8 gPad_00481B80[] __asm__("D_00481B80");
extern u8 gPad_00481B90[] __asm__("D_00481B90");
extern u8 gPad_00481BA0[] __asm__("D_00481BA0");
extern u8 gPad_00481BB0[] __asm__("D_00481BB0");
extern u8 gPad_00481BC0[] __asm__("D_00481BC0");
extern u8 gPad_00481BD0[] __asm__("D_00481BD0");
extern u8 gPad_00481BE0[] __asm__("D_00481BE0");
extern u8 gPad_00481BF0[] __asm__("D_00481BF0");
extern u8 gPad_00481C00[] __asm__("D_00481C00");
extern u8 gPad_00481C10[] __asm__("D_00481C10");
extern u8 gPad_00481C20[] __asm__("D_00481C20");
extern u8 gPad_00481C30[] __asm__("D_00481C30");
extern u8 gPad_00481C40[] __asm__("D_00481C40");
extern u8 gPad_00481C50[] __asm__("D_00481C50");
extern u8 gPad_00481C60[] __asm__("D_00481C60");
extern u8 gPad_00481C70[] __asm__("D_00481C70");
extern u8 gPad_00481C80[] __asm__("D_00481C80");
extern u8 gPad_00481C90[] __asm__("D_00481C90");
extern u8 gPad_00481CA0[] __asm__("D_00481CA0");

f32 sqrtf(f32);
void Rect_Set(f32, f32, f32, f32, void*) __asm__("FUN_0017a818");
f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
void PadFn_0022c228(void*) __asm__("FUN_0022c228");
void* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
void* FindPlayerPed(void) __asm__("FUN_0024a430");
void CRunningScript_CollectParameters(void*, void*, s32, void*) __asm__("FUN_00254b90");
void CRunningScript_StoreParameters(void*, void*, s32) __asm__("FUN_00254f70");
s32 PadFn_002af440(void*) __asm__("FUN_002af440");
void* AllocMemory(s32) __asm__("FUN_002bd148");
void CRect_Init(s32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
s32 PadFn_002fcc68(s32) __asm__("FUN_002fcc68");
s32 FloatToInt(f32) __asm__("FUN_0030c984");
void CHud_SetHelpMessage(void*, void*, s32, s32, s32) __asm__("FUN_0031c180");
void SetRGBA(void*, u8, u8, u8, u8) __asm__("FUN_003287d8");
void PadFn_00376988(f32, void*) __asm__("FUN_00376988");
void CCamera_Fade(f32, void*, s16) __asm__("FUN_00376d90");
void CCamera_Restore(void*) __asm__("FUN_0037bf30");
void PadFn_0037c0e8(void*) __asm__("FUN_0037c0e8");
void PadFn_0037c2c8(void*) __asm__("FUN_0037c2c8");
void PadFn_0037c338(void*) __asm__("FUN_0037c338");
void PadFn_0037c3a8(void*, void*, void*) __asm__("FUN_0037c3a8");
void CCamera_SetFadeColour(void*, u8, u8, u8) __asm__("FUN_0037c3f8");
void PadFn_0037c478(f32, void*) __asm__("FUN_0037c478");
void PadFn_0037c5b0(f32, f32, void*, s32) __asm__("FUN_0037c5b0");
void PadFn_0037c898(void*, s16) __asm__("FUN_0037c898");
void PadFn_0037c8e8(void*, s16) __asm__("FUN_0037c8e8");
void PadFn_0037dda0(void*, void*, s16, s16, s32) __asm__("FUN_0037dda0");
void PadFn_0037dea8(void*, void*, s16, s32) __asm__("FUN_0037dea8");
s32 PadFn_00377400(void*) __asm__("FUN_00377400");
s32 CMenuManager_GetIsMenuActive(void*) __asm__("FUN_003b5130");
s32 PadFn_003b6900(void*) __asm__("FUN_003b6900");
void CSprite2d_DrawRect(void*, void*, s32) __asm__("FUN_003e0b10");
void PadFn_003e4260(void) __asm__("FUN_003e4260");
s32 GetVehicleAppearance(void*) __asm__("FUN_003e6938");
void Font_Reset(void) __asm__("FUN_003f3c30");
void Font_PrintString(void*, s32, s32) __asm__("FUN_003f3d10");
void Font_SetStyle(s32) __asm__("FUN_003f4000");
void Font_SetColor(void*) __asm__("FUN_003f4020");
void Font_DrawRect(void*) __asm__("FUN_003f4050");
void Font_SetScale(f32) __asm__("FUN_003f40b0");
s32 Font_GetRawHeight(void) __asm__("FUN_003f4110");
void Font_SetJustify(s32) __asm__("FUN_003f41e0");
s32 CFont_CountLines(void*, s32, void*, s32) __asm__("FUN_003f4308");
void* Text_Get(void*, void*) __asm__("FUN_003fb1a8");
void* CText_Construct(void*) __asm__("FUN_003fb340");
s32 PadFn_00449488(s32, s32, void*) __asm__("FUN_00449488");
s16 PadFn_00449500(s32, s32) __asm__("FUN_00449500");
s32 PadFn_00449638(s32, s32) __asm__("FUN_00449638");
s32 PadFn_00449698(s32, s32, s32, s32) __asm__("FUN_00449698");
s16 PadFn_004497b8(s32, s32, s32, s32) __asm__("FUN_004497b8");
s32 PadFn_004498f0(s32, s32, s32, s32) __asm__("FUN_004498f0");
void PadFn_004499a8(s16, s32, void*) __asm__("FUN_004499a8");
s32 PadFn_00449a70(s32, s32, void*) __asm__("FUN_00449a70");
s32 PadFn_00449bf8(s32, s32) __asm__("FUN_00449bf8");
s32 PadFn_00449c78(s32, s32) __asm__("FUN_00449c78");
void CHud_Alloc(void) __asm__("FUN_00470cf8");
void RGBA_Make(void*, u8, u8, u8, u8) __asm__("FUN_00470e40");
void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
void* CPedPool_GetAt(u32, s32) __asm__("FUN_00471788");
void* CVehiclePool_GetAt(u32, s32) __asm__("FUN_004717d0");
void CGameState_Alloc(void) __asm__("FUN_00472cf8");
void PadFn_00477660(void) __asm__("FUN_00477660");

void PadFn_002813f0(void) __asm__("FUN_002813f0");
void PadFn_00281680(void) __asm__("FUN_00281680");
void PadFn_002818f0(void) __asm__("FUN_002818f0");
void PadFn_00281b70(void) __asm__("FUN_00281b70");
void PadFn_00281c20(s32) __asm__("FUN_00281c20");
void PadFn_00282150(void) __asm__("FUN_00282150");
void PadFn_00282170(void) __asm__("FUN_00282170");
void PadFn_00282190(void) __asm__("FUN_00282190");
void PadFn_002822b8(void) __asm__("FUN_002822b8");
void PadFn_002823d0(void) __asm__("FUN_002823d0");
void PadFn_002824b0(void) __asm__("FUN_002824b0");
void PadFn_00282560(void) __asm__("FUN_00282560");
void PadFn_00282628(void) __asm__("FUN_00282628");
void PadFn_002826f8(void) __asm__("FUN_002826f8");
void PadFn_002827c8(void) __asm__("FUN_002827c8");
void PadFn_00282888(void) __asm__("FUN_00282888");
void PadFn_00282958(void) __asm__("FUN_00282958");
void PadFn_00282a10(void) __asm__("FUN_00282a10");
void PadFn_00282ab8(void) __asm__("FUN_00282ab8");
void PadFn_00282b60(void) __asm__("FUN_00282b60");
void PadFn_00282c08(void) __asm__("FUN_00282c08");
void PadFn_00282cb0(void) __asm__("FUN_00282cb0");
void PadFn_00282d58(void) __asm__("FUN_00282d58");
void PadFn_00282e08(void) __asm__("FUN_00282e08");
void PadFn_00282eb8(void) __asm__("FUN_00282eb8");
void PadFn_00282f68(void) __asm__("FUN_00282f68");
void PadFn_00283018(void) __asm__("FUN_00283018");
void PadFn_002830c8(void) __asm__("FUN_002830c8");
void PadFn_00283178(void) __asm__("FUN_00283178");
void PadFn_00283248(void) __asm__("FUN_00283248");
void PadFn_002832f0(void) __asm__("FUN_002832f0");
void PadFn_00283398(void) __asm__("FUN_00283398");
void PadFn_00283448(void) __asm__("FUN_00283448");
void PadFn_00283608(void) __asm__("FUN_00283608");

void CPad_ClearControllerState(s16*) __asm__("FUN_00283788");
void CPad_SetMode(u8*, s32) __asm__("FUN_002837f0");
s32 PadFn_00283b20(u8*, u8*) __asm__("FUN_00283b20");
void PadFn_00283c60(u8*, u8) __asm__("FUN_00283c60");
void PadFn_002842e8(s16*) __asm__("FUN_002842e8");
void PadFn_00284370(s16*) __asm__("FUN_00284370");
void CPad_UpdatePads(void) __asm__("FUN_00284390");
void PadFn_002843d8(u8*, s16) __asm__("FUN_002843d8");
u8* GetPad(s32) __asm__("FUN_002852a8");
void PadFn_00285258(u8*, s16) __asm__("FUN_00285258");
s32 PadFn_00285700(u8*) __asm__("FUN_00285700");
s32 PadFn_00285858(u8*) __asm__("FUN_00285858");
s32 PadFn_00285dd0(u8*) __asm__("FUN_00285dd0");
s32 PadFn_00285e08(u8*) __asm__("FUN_00285e08");
s32 PadFn_00285f20(u8*) __asm__("FUN_00285f20");
s16 PadFn_00286148(u8*) __asm__("FUN_00286148");
s32 PadFn_00286220(u8*) __asm__("FUN_00286220");
s32 PadFn_00286290(u8*) __asm__("FUN_00286290");
s32 PadFn_002872a8(void) __asm__("FUN_002872a8");
s32 PadFn_00287300(void) __asm__("FUN_00287300");
s32 PadFn_00287358(void) __asm__("FUN_00287358");
s32 PadFn_002873b0(void) __asm__("FUN_002873b0");
s16 PadFn_00287410(u8*) __asm__("FUN_00287410");
s16 PadFn_00287430(u8*) __asm__("FUN_00287430");
s16 PadFn_00287450(u8*) __asm__("FUN_00287450");
s16 PadFn_00287470(u8*) __asm__("FUN_00287470");
s32 PadFn_00287490(u8*) __asm__("FUN_00287490");
s32 PadFn_002874e0(u8*) __asm__("FUN_002874e0");
s32 PadFn_00287530(u8*) __asm__("FUN_00287530");
s32 PadFn_00287580(u8*) __asm__("FUN_00287580");
s16 PadFn_00287640(u8*) __asm__("FUN_00287640");
s16 PadFn_00287678(u8*) __asm__("FUN_00287678");

s32 PadFn_002838e8(u8* pad) __asm__("FUN_002838e8");
void PadFn_00283900(u8* pad, s32 mode) __asm__("FUN_00283900");
void PadFn_00283908(u8* pad, s16 duration, u8 strength) __asm__("FUN_00283908");
void PadFn_002839d0(f32 x, f32 y, f32 z, u8* pad, s16 duration, u8 strength) __asm__("FUN_002839d0");
void PadFn_00285070(void) __asm__("FUN_00285070");
void PadFn_002850b0(void) __asm__("FUN_002850b0");
void PadFn_002850d8(u8* pad, s32) __asm__("FUN_002850d8");
void PadFn_00285230(void) __asm__("FUN_00285230");
s32 PadFn_002852c0(u8* pad) __asm__("FUN_002852c0");
s32 PadFn_00285460(u8* pad) __asm__("FUN_00285460");
s32 PadFn_00285518(u8* pad) __asm__("FUN_00285518");
s32 PadFn_00285580(u8* pad) __asm__("FUN_00285580");
s32 PadFn_00285600(u8* pad) __asm__("FUN_00285600");
s16 PadFn_00285690(u8* pad) __asm__("FUN_00285690");
s16 PadFn_002857e8(u8* pad) __asm__("FUN_002857e8");
s32 PadFn_00285940(u8* pad) __asm__("FUN_00285940");
s32 PadFn_00285ab0(u8* pad) __asm__("FUN_00285ab0");
s32 PadFn_00285c20(u8* pad) __asm__("FUN_00285c20");
s32 PadFn_00285e80(u8* pad) __asm__("FUN_00285e80");
s32 PadFn_00285f40(u8* pad) __asm__("FUN_00285f40");
s32 PadFn_00285f70(u8* pad) __asm__("FUN_00285f70");
s32 PadFn_00285fa0(u8* pad) __asm__("FUN_00285fa0");
s16 PadFn_00286030(u8* pad) __asm__("FUN_00286030");
s32 PadFn_00286050(u8* pad) __asm__("FUN_00286050");
s32 PadFn_002860b0(u8* pad) __asm__("FUN_002860b0");
s32 PadFn_002860f0(u8* pad) __asm__("FUN_002860f0");
s32 PadFn_00286100(u8* pad) __asm__("FUN_00286100");
s32 PadFn_00286180(u8* pad) __asm__("FUN_00286180");
s16 PadFn_002861d0(u8* pad) __asm__("FUN_002861d0");
s32 PadFn_002861f0(u8* pad) __asm__("FUN_002861f0");
s32 PadFn_002862d8(u8* pad) __asm__("FUN_002862d8");
s32 PadFn_00286328(u8* pad) __asm__("FUN_00286328");
s32 PadFn_002863e0(u8* pad) __asm__("FUN_002863e0");
s32 PadFn_00286408(u8* pad) __asm__("FUN_00286408");
s32 PadFn_00286458(u8* pad) __asm__("FUN_00286458");
s32 PadFn_002864a8(u8* pad) __asm__("FUN_002864a8");
s32 PadFn_00286500(u8* pad) __asm__("FUN_00286500");
s32 PadFn_00286578(void) __asm__("FUN_00286578");
s32 PadFn_00286580(u8* pad) __asm__("FUN_00286580");
s32 PadFn_00286630(u8* pad) __asm__("FUN_00286630");
s32 PadFn_002866a8(u8* pad) __asm__("FUN_002866a8");
s32 PadFn_00286768(u8* pad) __asm__("FUN_00286768");
s32 PadFn_002867a8(u8* pad) __asm__("FUN_002867a8");
s32 PadFn_00286808(u8* pad) __asm__("FUN_00286808");
s32 PadFn_00286850(u8* pad) __asm__("FUN_00286850");
s32 PadFn_00286898(u8* pad) __asm__("FUN_00286898");
s32 PadFn_00286928(u8* pad) __asm__("FUN_00286928");
s32 PadFn_00286a20(u8* pad) __asm__("FUN_00286a20");
s16 PadFn_00286af0(u8* pad) __asm__("FUN_00286af0");
s16 PadFn_00286b20(u8* pad) __asm__("FUN_00286b20");
s32 PadFn_00286b78(u8* pad) __asm__("FUN_00286b78");
s32 PadFn_00286c08(u8* pad) __asm__("FUN_00286c08");
s32 PadFn_00286c48(u8* pad) __asm__("FUN_00286c48");
s32 PadFn_00286c88(u8* pad) __asm__("FUN_00286c88");
s32 PadFn_00286cc8(u8* pad) __asm__("FUN_00286cc8");
s32 PadFn_00286d08(u8* pad) __asm__("FUN_00286d08");
s32 PadFn_00286d18(u8* pad) __asm__("FUN_00286d18");
s32 PadFn_00286d28(u8* pad) __asm__("FUN_00286d28");
s32 PadFn_00286d78(u8* pad) __asm__("FUN_00286d78");
s32 PadFn_00286dc8(u8* pad) __asm__("FUN_00286dc8");
s32 PadFn_00286de8(u8* pad) __asm__("FUN_00286de8");
s32 PadFn_00286e30(u8* pad) __asm__("FUN_00286e30");
void PadFn_00286e58(u8* pad) __asm__("FUN_00286e58");
void PadFn_00286e90(void) __asm__("FUN_00286e90");
void PadFn_00287198(void) __asm__("FUN_00287198");
s16 PadFn_002875d0(u8* pad) __asm__("FUN_002875d0");
s16 PadFn_00287608(u8* pad) __asm__("FUN_00287608");
void PadFn_002876b0(s32 a, s32 b) __asm__("FUN_002876b0");
void PadFn_00287710(void) __asm__("FUN_00287710");
s32 PadFn_00287730(u8* script) __asm__("FUN_00287730");
s32 PadFn_00287788(u8* script) __asm__("FUN_00287788");
s32 PadFn_002877e0(u8* script) __asm__("FUN_002877e0");
s32 PadFn_00287850(u8* script) __asm__("FUN_00287850");
s32 PadFn_002878c0(void) __asm__("FUN_002878c0");
s32 PadFn_002878e8(u8* script) __asm__("FUN_002878e8");
s32 PadFn_00287970(u8* script) __asm__("FUN_00287970");
s32 PadFn_00287a48(u8* script) __asm__("FUN_00287a48");
s32 PadFn_00287aa0(u8* script) __asm__("FUN_00287aa0");
s32 PadFn_00287b30(u8* script) __asm__("FUN_00287b30");
s32 PadFn_00287bd8(void) __asm__("FUN_00287bd8");
s32 PadFn_00287c00(u8* script) __asm__("FUN_00287c00");
s32 PadFn_00287c88(void) __asm__("FUN_00287c88");
s32 PadFn_00287cb0(void) __asm__("FUN_00287cb0");
s32 PadFn_00287cd8(u8* script) __asm__("FUN_00287cd8");
s32 PadFn_00287d30(u8* script) __asm__("FUN_00287d30");
s32 PadFn_00287d78(u8* script) __asm__("FUN_00287d78");
s32 PadFn_00287dd8(u8* script) __asm__("FUN_00287dd8");
s32 PadFn_00287e50(u8* script) __asm__("FUN_00287e50");
s32 PadFn_00287eb8(u8* script) __asm__("FUN_00287eb8");
s32 PadFn_00287f30(u8* script) __asm__("FUN_00287f30");
s32 PadFn_00287f78(u8* script) __asm__("FUN_00287f78");
s32 PadFn_00287fd8(u8* script) __asm__("FUN_00287fd8");


void CPad_ClearControllerState(s16* s) {
    s[3] = 0;
    s[2] = 0;
    s[1] = 0;
    s[0] = 0;
    s[7] = 0;
    s[6] = 0;
    s[5] = 0;
    s[4] = 0;
    s[0xB] = 0;
    s[0xA] = 0;
    s[9] = 0;
    s[8] = 0;
    s[0x11] = 0;
    s[0x10] = 0;
    s[0x15] = 0;
    s[0x14] = 0;
    s[0x13] = 0;
    s[0x12] = 0;
    s[0x17] = 0;
    s[0x16] = 0;
    s[0xF] = 0;
    s[0xE] = 0;
    s[0xD] = 0;
    s[0xC] = 0;
}

#ifdef NON_MATCHING
void CPad_SetMode(u8* pad, s32 resetFlag) {
    *(s16*)pad = 0;
    CPad_ClearControllerState((s16*)(pad + 2));
    CPad_ClearControllerState((s16*)(pad + 0x32));
    *(s16*)(pad + 0x90) = 0;
    *(u8*)(pad + 0x99) = 0;
    *(s16*)(pad + 0x94) = 0;
    s16* p = (s16*)(pad + 0x76);
    for (s32 i = 9; i >= 0; i--) {
        p[-10] = 0;
        *p = 0;
        p++;
    }
    *(s32*)(pad + 0x8C) = 0;
    if (resetFlag != 0) {
        *(s16*)(pad + 0x96) = 0;
    }
    *(u8*)(pad + 0xA3) = 0;
    *(u8*)(pad + 0xA4) = 0;
    u8* a2 = pad + 0xA5;
    u8* a1 = pad + 0x9A;
    for (u8 i = 0; i < 8; i++) {
        a1[i] = 0;
    }
    *(u8*)(pad + 0xA2) = 0;
    u8* buf = a2 + 0xB;
    for (s32 i = 0xB; i >= 0; i--) {
        *buf = 0x20;
        buf--;
    }
    *(s32*)(pad + 0xC8) = -1;
    *(u32*)(pad + 0xB4) = m_snTimeInMilliseconds;
    *(s32*)(pad + 0xC4) = -10000;
    *(s32*)(pad + 0xB8) = 0;
    *(s32*)(pad + 0xBC) = 0;
    *(s32*)(pad + 0xC0) = -10000;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002837f0);
#endif

s32 PadFn_002838e8(u8* pad) {
    return m_snTimeInMilliseconds - *(u32*)(pad + 0xB4);
}

void PadFn_00283900(u8* pad, s32 mode) {
    *(s32*)(pad + 0x8C) = mode;
}

#ifdef NON_MATCHING
void PadFn_00283908(u8* pad, s16 duration, u8 strength) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (PadFn_002af440(gpMenuPrefs) != 0) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)(gGameState + 0x1C) == 0 && gPad_00489F90 == 0) {
            if (strength == 0) {
                *(u8*)(pad + 0x99) = 0;
                *(s16*)(pad + 0x94) = 0;
            } else if (*(s16*)(pad + 0x94) < duration) {
                *(u8*)(pad + 0x99) = strength;
                *(s16*)(pad + 0x94) = duration;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283908);
#endif

#ifdef NON_MATCHING
void PadFn_002839d0(f32 x, f32 y, f32 z, u8* pad, s16 duration, u8 strength) {
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (PadFn_002af440(gpMenuPrefs) != 0) {
        if (gGameState == NULL) {
            CGameState_Alloc();
        }
        if (*(s32*)(gGameState + 0x1C) == 0 && gPad_00489F90 == 0) {
            f32 dx = TheCamera_m_matrix_pos_x - x;
            f32 dy = TheCamera_m_matrix_pos_y - y;
            f32 dz = TheCamera_m_matrix_pos_z - z;
            if (sqrtf(dx * dx + dy * dy + dz * dz) < 70.0f) {
                if (strength == 0) {
                    *(u8*)(pad + 0x99) = 0;
                    *(s16*)(pad + 0x94) = 0;
                } else if (*(s16*)(pad + 0x94) < duration) {
                    *(u8*)(pad + 0x99) = strength;
                    *(s16*)(pad + 0x94) = duration;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002839d0);
#endif

INCLUDE_ASM("asm/nonmatchings/pad", func_00283B18);
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (jump table in rodata & split tail func_00283B6C)
s32 PadFn_00283b20(u8* keyBuf, u8* cheatStr) {
    static const s8 kCheatOffsets[12] = { -2, -5, -10, -1, -7, -6, -10, -11, -7, -9, -3, -8 };
    for (u32 i = 0; ; i++) {
        s8 ch = (s8)cheatStr[i];
        if (ch == 0) {
            return 0;
        }
        if (i >= 12) {
            return 1;
        }
        if ((s8)keyBuf[i] != (s32)ch + kCheatOffsets[i]) {
            return 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283b20);
INCLUDE_ASM("asm/nonmatchings/pad", func_00283B6C);
#endif

#ifdef NON_MATCHING
void PadFn_00283c60(u8* pad, u8 ch) {
    u8* keyBuf = pad + 0xA5;
    for (s32 i = 9; i >= 0; i--) {
        pad[0xA6 + i] = pad[0xA5 + i];
    }
    pad[0xA5] = ch;
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (*(s32*)(gGameState + 0x1C) != 0) {
        return;
    }
    if (PadFn_00283b20(keyBuf, gPad_00481A70) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002813f0();
    } else if (PadFn_00283b20(keyBuf, gPad_00481A80) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00281680();
    } else if (PadFn_00283b20(keyBuf, gPad_00481A90) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002818f0();
    } else if (PadFn_00283b20(keyBuf, gPad_00481AA0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002826f8();
    } else if (PadFn_00283b20(keyBuf, gPad_00481AB0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002827c8();
    } else if (PadFn_00283b20(keyBuf, gPad_00481AC0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00281c20(1);
    } else if (PadFn_00283b20(keyBuf, gPad_00481AD0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282888();
    } else if (PadFn_00283b20(keyBuf, gPad_00481AE0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282958();
    } else if (PadFn_00283b20(keyBuf, gPad_00481AF0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282a10();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B00) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282ab8();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B10) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282b60();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B20) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282c08();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B30) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282cb0();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B40) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282150();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B50) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282d58();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B60) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282190();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B70) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002822b8();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B80) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002823d0();
    } else if (PadFn_00283b20(keyBuf, gPad_00481B90) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002824b0();
    } else if (PadFn_00283b20(keyBuf, gPad_00481BA0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282560();
    } else if (PadFn_00283b20(keyBuf, gPad_00481BB0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282628();
    } else if (PadFn_00283b20(keyBuf, gPad_00481BC0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282e08();
    } else if (PadFn_00283b20(keyBuf, gPad_00481BD0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00283178();
    } else if (PadFn_00283b20(keyBuf, gPad_00481BE0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00283248();
    } else if (PadFn_00283b20(keyBuf, gPad_00481BF0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002832f0();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C00) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00283398();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C10) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282170();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C40) == 0 || PadFn_00283b20(keyBuf, gPad_00481C50) == 0) {
        pad[0xA5] = 0x20;
        gPad_00486454 ^= 1;
        if (TheHud == NULL) {
            CHud_Alloc();
        }
        if (gTextObject == NULL) {
            gTextObject = CText_Construct(AllocMemory(5000));
        }
        CHud_SetHelpMessage(TheHud, Text_Get(gTextObject, gPad_004B0A50), 1, 0, 1);
    } else if (PadFn_00283b20(keyBuf, gPad_00481C20) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00283448();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C30) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00283608();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C60) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282eb8();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C70) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00282f68();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C80) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00283018();
    } else if (PadFn_00283b20(keyBuf, gPad_00481C90) == 0) {
        pad[0xA5] = 0x20;
        PadFn_002830c8();
    } else if (PadFn_00283b20(keyBuf, gPad_00481CA0) == 0) {
        pad[0xA5] = 0x20;
        PadFn_00281b70();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00283c60);
#endif

#ifdef NON_MATCHING
void PadFn_002842e8(s16* val) {
    s16 v = *val - 0x80;
    s32 out = v + 0x2A;
    if ((u16)out < 0x55) {
        *val = 0;
        return;
    }
    if (v > 0) {
        out = v - 0x2A;
        if (out < 0) {
            out = 0;
        }
        *val = (out * 0x7F) / 0x55;
    } else {
        if (out > 0) {
            out = 0;
        }
        *val = (out * 0x7F) / 0x55;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002842e8);
#endif

#ifdef NON_MATCHING
void PadFn_00284370(s16* val) {
    s32 v = *val << 2;
    *val = (v <= 0xFF) ? v : 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00284370);
#endif

void CPad_UpdatePads(void) {
    PadFn_002843d8(GetPad(0), 0);
    CPad_ClearControllerState((s16*)(GetPad(1) + 2));
    CPad_ClearControllerState((s16*)(GetPad(1) + 0x32));
}

#ifdef NON_MATCHING
void PadFn_002843d8(u8* pad, s16 unk) {
    u8 rdata[20];
    *(u64*)(pad + 0x32) = *(u64*)(pad + 2);
    *(u64*)(pad + 0x3A) = *(u64*)(pad + 10);
    *(u64*)(pad + 0x42) = *(u64*)(pad + 0x12);
    *(u64*)(pad + 0x4A) = *(u64*)(pad + 0x1A);
    *(u64*)(pad + 0x52) = *(u64*)(pad + 0x22);
    *(u64*)(pad + 0x5A) = *(u64*)(pad + 0x2A);
    if (unk != 0) {
        return;
    }
    CPad_bObsoleteControllerMessage = 0;
    if (gPad_004901A0 == NULL) {
        PadFn_00477660();
    }
    PadFn_0022c228(gPad_004901A0);
    s16 state = PadFn_00449500(unk, 0);
    switch (*(s16*)(pad + 0x90)) {
        case 0:
            if (state == 6 || state == 2) {
                s16 id = PadFn_004497b8(unk, 0, 1, 0);
                if (id != 0) {
                    s16 id2 = PadFn_004497b8(unk, 0, 2, 0);
                    if (id2 > 0) {
                        id = id2;
                    }
                    if (id == 4) {
                        *(s16*)(pad + 0x90) = 0x28;
                    } else if (id == 7) {
                        *(s16*)(pad + 0x90) = 0x46;
                    } else {
                        *(s16*)(pad + 0x90) = 99;
                    }
                }
            }
            break;
        default:
            if (state != 7 && (state == 6 || state == 2)) {
                if (*(s16*)(pad + 0x94) != 0) {
                    if (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) == 0) {
                        s32 dec = FloatToInt(ms_fTimeStep * 20.0f);
                        s32 v = *(s16*)(pad + 0x94) - dec;
                        if (v < 0) v = 0;
                        *(s16*)(pad + 0x94) = (s16)v;
                    } else {
                        s32 v = *(u16*)(pad + 0x94) - ((s32)m_snTimeInMillisecondsPauseMode - *(u16*)(pad + 0xB4));
                        *(s16*)(pad + 0x94) = (s16)v;
                        if (*(s16*)(pad + 0x94) < 0) {
                            *(s16*)(pad + 0x94) = 0;
                        }
                    }
                    if (*(s16*)(pad + 0x94) == 0) {
                        gPad_00514950[0] = 0;
                        gPad_00514950[1] = 0;
                        PadFn_004499a8(unk, 0, gPad_00514950);
                    } else {
                        gPad_00514950[0] = 0;
                        gPad_00514950[1] = *(u8*)(pad + 0x99);
                        PadFn_004499a8(unk, 0, gPad_00514950);
                    }
                }
                if (PadFn_00449488(unk, 0, rdata) == 0) {
                    CPad_ClearControllerState((s16*)(pad + 2));
                } else if (rdata[0] != 0) {
                    u8 idx = *(u8*)(pad + 0xA2) + 1;
                    *(u8*)(pad + 0xA2) = idx;
                    if (idx > 7) {
                        *(u8*)(pad + 0xA2) = 0;
                    }
                    pad[0x9A + *(u8*)(pad + 0xA2)] = (u8)PadFn_00285e08(pad);
                    CPad_ClearControllerState((s16*)(pad + 2));
                    return;
                } else {
                    u16 buttons = ~(u16)((rdata[2] << 8) | rdata[3]);
                    if ((rdata[1] >> 4) == 7) {
                        if (gPad_004CD444 != 2 && PadFn_002fcc68((u8)unk) == 0) {
                            if ((rdata[1] & 0xF) == 9) {
                                *(s16*)(pad + 0x12) = rdata[10]; PadFn_00284370((s16*)(pad + 0x12));
                                *(s16*)(pad + 0x14) = rdata[11]; PadFn_00284370((s16*)(pad + 0x14));
                                *(s16*)(pad + 0x16) = rdata[9];  PadFn_00284370((s16*)(pad + 0x16));
                                *(s16*)(pad + 0x18) = rdata[8];  PadFn_00284370((s16*)(pad + 0x18));
                                *(s16*)(pad + 0x28) = rdata[12]; PadFn_00284370((s16*)(pad + 0x28));
                                *(s16*)(pad + 0x2A) = rdata[14]; PadFn_00284370((s16*)(pad + 0x2A));
                                *(s16*)(pad + 0x26) = rdata[15]; PadFn_00284370((s16*)(pad + 0x26));
                                *(s16*)(pad + 0x2C) = rdata[13]; PadFn_00284370((s16*)(pad + 0x2C));
                                *(s16*)(pad + 0x22) = (buttons & 0x800) ? 0xFF : 0;
                                *(s16*)(pad + 0x24) = (buttons & 0x100) ? 0xFF : 0;
                                *(s16*)(pad + 0x0A) = rdata[16];
                                *(s16*)(pad + 0x0C) = rdata[18];
                                *(s16*)(pad + 0x0E) = rdata[17];
                                *(s16*)(pad + 0x10) = rdata[19];
                                *(s16*)(pad + 0x2E) = (buttons & 0x200) ? 0xFF : 0;
                                *(s16*)(pad + 0x30) = (buttons & 0x400) ? 0xFF : 0;
                                *(s16*)(pad + 6) = rdata[4];
                                *(s16*)(pad + 8) = rdata[5];
                                *(s16*)(pad + 2) = rdata[6];
                                *(s16*)(pad + 4) = rdata[7];
                                PadFn_002842e8((s16*)(pad + 6));
                                PadFn_002842e8((s16*)(pad + 8));
                                PadFn_002842e8((s16*)(pad + 2));
                                PadFn_002842e8((s16*)(pad + 4));
                            } else {
                                *(s16*)(pad + 0x12) = (buttons & 0x1000) ? 0xFF : 0;
                                *(s16*)(pad + 0x14) = (buttons & 0x4000) ? 0xFF : 0;
                                *(s16*)(pad + 0x16) = (buttons & 0x8000) ? 0xFF : 0;
                                *(s16*)(pad + 0x18) = (buttons & 0x2000) ? 0xFF : 0;
                                *(s16*)(pad + 0x28) = (buttons & 0x0010) ? 0xFF : 0;
                                *(s16*)(pad + 0x2A) = (buttons & 0x0040) ? 0xFF : 0;
                                *(s16*)(pad + 0x26) = (buttons & 0x0080) ? 0xFF : 0;
                                *(s16*)(pad + 0x2C) = (buttons & 0x0020) ? 0xFF : 0;
                                *(s16*)(pad + 0x22) = (buttons & 0x0800) ? 0xFF : 0;
                                *(s16*)(pad + 0x24) = (buttons & 0x0100) ? 0xFF : 0;
                                *(s16*)(pad + 0x0A) = (buttons & 0x0004) ? 0xFF : 0;
                                *(s16*)(pad + 0x0C) = (buttons & 0x0001) ? 0xFF : 0;
                                *(s16*)(pad + 0x0E) = (buttons & 0x0008) ? 0xFF : 0;
                                *(s16*)(pad + 0x10) = (buttons & 0x0002) ? 0xFF : 0;
                                *(s16*)(pad + 0x2E) = (buttons & 0x0200) ? 0xFF : 0;
                                *(s16*)(pad + 0x30) = (buttons & 0x0400) ? 0xFF : 0;
                                *(s16*)(pad + 6) = rdata[4];
                                *(s16*)(pad + 8) = rdata[5];
                                *(s16*)(pad + 2) = rdata[6];
                                *(s16*)(pad + 4) = rdata[7];
                                PadFn_002842e8((s16*)(pad + 6));
                                PadFn_002842e8((s16*)(pad + 8));
                                PadFn_002842e8((s16*)(pad + 2));
                                PadFn_002842e8((s16*)(pad + 4));
                            }
                        }
                    } else {
                        CPad_ClearControllerState((s16*)(pad + 2));
                        if (*(s16*)(pad + 0x96) == 0) {
                            CPad_bObsoleteControllerMessage = 1;
                        }
                    }
                    if (*(s16*)(pad + 6) != 0 || *(s16*)(pad + 8) != 0 || *(s16*)(pad + 2) != 0 ||
                        *(s16*)(pad + 4) != 0 || *(s16*)(pad + 0x12) != 0 || *(s32*)(pad + 0x14) != 0 ||
                        *(s16*)(pad + 0x18) != 0 || *(s32*)(pad + 0x28) != 0 || *(s16*)(pad + 0x2C) != 0 ||
                        *(s16*)(pad + 0x26) != 0 || *(s16*)(pad + 0x22) != 0 || *(s16*)(pad + 0x24) != 0 ||
                        *(s16*)(pad + 10) != 0 || *(s32*)(pad + 0x0C) != 0 || *(s16*)(pad + 0x10) != 0 ||
                        *(s16*)(pad + 0x2E) != 0 || *(s16*)(pad + 0x30) != 0) {
                        *(u32*)(pad + 0xB4) = m_snTimeInMilliseconds;
                    }
                }
            }
            break;
        case 0x28:
            if (PadFn_004497b8(unk, 0, 4, -1) != 0) {
                *(s16*)(pad + 0x90) += 1;
            } else {
                *(s16*)(pad + 0x90) = 99;
                break;
            }
        case 0x29:
            if (PadFn_004498f0(unk, 0, 1, 3) == 1) {
                *(s16*)(pad + 0x90) += 1;
            }
            break;
        case 0x2A:
            if (PadFn_00449638(unk, 0) == 1) {
                *(s16*)(pad + 0x90) -= 1;
            }
            if (PadFn_00449638(unk, 0) == 0) {
                *(s16*)(pad + 0x90) = 0;
            }
            break;
        case 0x32:
            if (PadFn_004497b8(unk, 0, 4, -1) != 0) {
                *(s16*)(pad + 0x90) += 1;
            } else {
                *(s16*)(pad + 0x90) = 99;
                break;
            }
        case 0x33:
            if (PadFn_004498f0(unk, 0, 1, 3) == 1) {
                *(s16*)(pad + 0x90) += 1;
            }
            break;
        case 0x34:
            if (PadFn_00449638(unk, 0) == 1) {
                *(s16*)(pad + 0x90) -= 1;
            }
            if (PadFn_00449638(unk, 0) == 0) {
                *(s16*)(pad + 0x90) = 0x46;
            }
            break;
        case 0x46:
            *(s16*)(pad + 0x90) = (PadFn_00449bf8(unk, 0) == 1) ? 0x4C : 99;
            break;
        case 0x4C:
            if (PadFn_00449c78(unk, 0) == 1) {
                *(s16*)(pad + 0x90) += 1;
            }
            break;
        case 0x4D:
            if (PadFn_00449638(unk, 0) == 1) {
                *(s16*)(pad + 0x90) -= 1;
            }
            if (PadFn_00449638(unk, 0) == 0) {
                *(s16*)(pad + 0x90) = 0x50;
            }
            break;
        case 0x50:
            if (PadFn_00449698(unk, 0, -1, 0) == 0) {
                *(s16*)(pad + 0x90) = 99;
            }
            gPad_00514958[1] = 1;
            gPad_00514958[0] = 0;
            for (u16 i = 2; i < 6; i++) {
                gPad_00514958[i] = 0xFF;
            }
            if (PadFn_00449a70(unk, 0, gPad_00514958) != 0) {
                *(s16*)(pad + 0x90) += 1;
            }
            break;
        case 0x51:
            if (PadFn_00449500(unk, 0) != 5) {
                *(s16*)(pad + 0x90) = 99;
            }
            break;
    }
    gPad_004CD438 = CPad_bDisplayNoControllerMessage;
    if (state == 0) {
        CPad_bDisplayNoControllerMessage = 1;
        *(s16*)(pad + 0x90) = 0;
        if (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) == 0) {
            *(s32*)((u8*)CMenuManager_GetInstance() + 0x30) = 1;
        }
        if (PadFn_003b6900(CMenuManager_GetInstance()) != 0 || gPad_00486DE4 != 0) {
            *(s32*)((u8*)CMenuManager_GetInstance() + 0x30) = 0;
        }
    } else {
        CPad_bDisplayNoControllerMessage = 0;
    }
    if (CPad_bObsoleteControllerMessage != 0) {
        if (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) == 0) {
            *(s32*)((u8*)CMenuManager_GetInstance() + 0x30) = 1;
        }
        if (PadFn_003b6900(CMenuManager_GetInstance()) != 0 || gPad_00486DE4 != 0) {
            *(s32*)((u8*)CMenuManager_GetInstance() + 0x30) = 0;
        }
    }
    if (*(s16*)(pad + 6) != 0 || *(s16*)(pad + 8) != 0 || *(s16*)(pad + 2) != 0 ||
        *(s16*)(pad + 4) != 0 || *(s16*)(pad + 0x12) != 0 || *(s32*)(pad + 0x14) != 0 ||
        *(s16*)(pad + 0x18) != 0 || *(s32*)(pad + 0x28) != 0 || *(s16*)(pad + 0x2C) != 0 ||
        *(s16*)(pad + 0x26) != 0 || *(s16*)(pad + 0x22) != 0 || *(s16*)(pad + 0x24) != 0 ||
        *(s16*)(pad + 10) != 0 || *(s32*)(pad + 0x0C) != 0 || *(s16*)(pad + 0x10) != 0 ||
        *(s16*)(pad + 0x2E) != 0 || *(s16*)(pad + 0x30) != 0) {
        *(u32*)(pad + 0xB4) = (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) == 0) ? m_snTimeInMilliseconds : m_snTimeInMillisecondsPauseMode;
    }
    if (*(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0) {
        *(u32*)(pad + 0xC8) = (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) == 0) ? (u32)func_00478F18 : m_snTimeInMillisecondsPauseMode;
    }
    if (*(s16*)(pad + 0x2A) == 0 && *(s16*)(pad + 0x5A) != 0) {
        *(s32*)(pad + 0xC8) = -1;
    }
    u8 idx = *(u8*)(pad + 0xA2) + 1;
    *(u8*)(pad + 0xA2) = idx;
    if (idx > 7) {
        *(u8*)(pad + 0xA2) = 0;
    }
    pad[0x9A + *(u8*)(pad + 0xA2)] = (u8)PadFn_00285e08(pad);
    s16* arr2 = (s16*)(pad + 0x86);
    s16* arr1 = (s16*)(pad + 0x72);
    for (s32 i = 8; i >= 0; i--) {
        arr1[1] = *arr1;
        arr1--;
        arr2[1] = *arr2;
        arr2--;
    }
    if (CPad_bDisplayNoControllerMessage == 0) {
        gPad_00489F78 = 0;
    }
    if (*(u8*)(pad + 0xA3) != 0) {
        *(u8*)(pad + 0xA3) -= 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002843d8);
#endif

void PadFn_00285070(void) {
    CPad_UpdatePads();
    if (CPad_bObsoleteControllerMessage != 0) {
        *(u16*)(GetPad(0) + 0x90) = 0;
        CPad_bObsoleteControllerMessage = 0;
    }
}

void PadFn_002850d8(u8* pad, s32);

void PadFn_002850b0(void) {
    PadFn_002850d8(GetPad(0), 0);
}

static inline s32 justDown(s16 cur, s16 old) {
    return cur != 0 && old == 0;
}

static inline s32 justDownOff(u8* pad, s32 off) {
    return *(s16*)(pad + off) != 0 && *(s16*)(pad + off + 0x30) == 0;
}

void PadFn_002850d8(u8* pad, s32) {
    if (justDownOff(pad, 0x28)) {
        PadFn_00283c60(pad, 'T');
    }
    if (justDownOff(pad, 0x2C)) {
        PadFn_00283c60(pad, 'C');
    }
    if (justDownOff(pad, 0x2A)) {
        PadFn_00283c60(pad, 'X');
    }
    if (justDownOff(pad, 0x26)) {
        PadFn_00283c60(pad, 'S');
    }
    if (PadFn_00287490(pad) != 0) {
        PadFn_00283c60(pad, 'U');
    }
    if (PadFn_002874e0(pad) != 0) {
        PadFn_00283c60(pad, 'D');
    }
    if (PadFn_00287530(pad) != 0) {
        PadFn_00283c60(pad, 'L');
    }
    if (PadFn_00287580(pad) != 0) {
        PadFn_00283c60(pad, 'R');
    }
    if (justDownOff(pad, 0x0A)) {
        PadFn_00283c60(pad, '1');
    }
    if (justDownOff(pad, 0x0E)) {
        PadFn_00283c60(pad, '2');
    }
}

void PadFn_00285230(void) {
    PadFn_00285258(GetPad(0), 0);
}

void PadFn_00285258(u8* pad, s16 port) {
    *(s16*)(pad + 0x94) = 0;
    *(u8*)(pad + 0x99) = 0;
    if (*(u16*)(pad + 0x90) == 99) {
        gPad_00514950[0] = 0;
        gPad_00514950[1] = 0;
        PadFn_004499a8(port, 0, gPad_00514950);
    }
}

u8* GetPad(s32 idx) {
    return gPad_005147A8 + idx * 0xD4;
}

#ifdef NON_MATCHING
s32 PadFn_002852c0(u8* pad) {
    s32 x = PadFn_00285700(pad);
    if (gPad_00481CD8 == 0) {
        gPad_00487A78 = 0;
    } else {
        if (gPad_00487A78 == 0) {
            gPad_00487A78 = 1;
        }
        if (gPad_00487A78 > 0) {
            if (x < -0x20) {
                gPad_00487A78 = -1;
            } else {
                gPad_00487A78 += (s16)((s32)(gPad_00481CD8 + 1) >> 1);
            }
        } else if (gPad_00487A78 < 0) {
            if (x > 0x20) {
                gPad_00487A78 = 1;
            } else {
                gPad_00487A78 -= (s16)((s32)(gPad_00481CD8 + 1) >> 1);
            }
        }
        if (gPad_00487A78 < -0x60) {
            gPad_00487A78 = -0x60;
        }
        if (gPad_00487A78 > 0x60) {
            gPad_00487A78 = 0x60;
        }
    }
    if (*(s16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            *(s16*)(pad + 0x62) = (s16)x;
            break;
        case 2:
        case 3: {
            *(s16*)(pad + 0x62) = (s16)x;
            void* veh = FindPlayerVehicle();
            if (veh != NULL) {
                s32 type = GetVehicleAppearance(veh);
                if (type == 3 || (type == 5 && *(s16*)((u8*)veh + 0x56) != 0xC6)) {
                    break;
                }
            }
            if (*(s16*)(pad + 10) != 0) {
                return 0;
            }
            break;
        }
        default:
            return 0;
    }
    return (s16)(*(s16*)(pad + *(s32*)(pad + 0x8C) * 2 + 0x62) + gPad_00487A78);
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002852c0);
#endif

#ifdef NON_MATCHING
s32 PadFn_00285460(u8* pad) {
    if (*(s16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            return PadFn_00285858(pad);
        case 2:
        case 3: {
            void* veh = FindPlayerVehicle();
            if (veh != NULL) {
                s32 type = GetVehicleAppearance(veh);
                if (type == 3 || type == 5) {
                    return PadFn_00287678(pad);
                }
            }
            if (*(s16*)(pad + 10) != 0) {
                return 0;
            }
            return PadFn_00285858(pad);
        }
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285460);
#endif

s32 PadFn_00285518(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (PadFn_00285f20(pad) == 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return PadFn_00287678(pad);
        default:
            return 0;
    }
}

s32 PadFn_00285580(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    u8* veh = (u8*)FindPlayerVehicle();
    if (veh != NULL && *(s16*)(veh + 0x56) != 0xFB) {
        return 0;
    }
    return (s16)((PadFn_00287430(pad) - PadFn_00287410(pad)) / 2);
}

s32 PadFn_00285600(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 6);
        case 3:
            return (s16)((PadFn_00287470(pad) - PadFn_00287450(pad)) / 2);
        default:
            return 0;
    }
}

s16 PadFn_00285690(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0 || *(s16*)pad >= 7) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3: {
            *(s16*)(pad + 0x62) = (s16)PadFn_00285700(pad);
            struct PadView { u8 unk[0x62]; s16 arr[10]; u8 unk2[0x16]; s32 mode; };
            PadView* pv = (PadView*)pad;
            return pv->arr[pv->mode];
        }
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s32 PadFn_00285700(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 2: {
            s16 x = PadFn_00287640(pad);
            s32 d = (PadFn_00287470(pad) - PadFn_00287450(pad)) / 2;
            s32 ax = x < 0 ? -x : x;
            s32 ad = d < 0 ? -d : d;
            return (ax > ad) ? x : d;
        }
        case 1:
        case 3:
            return PadFn_00287640(pad);
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285700);
#endif

s16 PadFn_002857e8(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0 || *(s16*)pad >= 7) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3: {
            *(s16*)(pad + 0x76) = (s16)PadFn_00285858(pad);
            struct PadView { u8 unk[0x76]; s16 arr[10]; u8 unk2[0x2]; s32 mode; };
            PadView* pv = (PadView*)pad;
            return pv->arr[pv->mode];
        }
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s32 PadFn_00285858(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 2: {
            s16 y = PadFn_00287678(pad);
            s32 d = (PadFn_00287430(pad) - PadFn_00287410(pad)) / 2;
            s32 ay = y < 0 ? -y : y;
            s32 ad = d < 0 ? -d : d;
            return (ay > ad) ? y : d;
        }
        case 1:
        case 3:
            return PadFn_00287678(pad);
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285858);
#endif

#ifdef NON_MATCHING
s32 PadFn_00285940(u8* pad) {
    if (*(s16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (gPlayers[PlayerInFocus * 100 + 4] != 0 && *(s16*)(TheCamera_Cams + TheCamera_ActiveCam * 0x270) == 0x10) {
        return 0;
    }
    void* veh = FindPlayerVehicle();
    if (veh != NULL) {
        s32 type = GetVehicleAppearance(veh);
        if (type == 3 || (type == 5 && *(s16*)((u8*)veh + 0x56) != 0xC6)) {
            return *(s16*)(pad + 0x10) == 0 && *(s16*)(pad + 0x0C) != 0;
        }
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            if (justDownOff(pad, 0x0C)) {
                return 0;
            }
            if (*(s16*)(pad + 0x10) == 0 && *(s16*)(pad + 0x40) != 0) {
                return 0;
            }
            return *(s16*)(pad + 0x0C) != 0 && *(s16*)(pad + 0x10) == 0;
        case 2:
        case 3:
            if (*(s16*)(pad + 10) == 0) {
                return 0;
            }
            return PadFn_00287640(pad) < -10;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285940);
#endif

#ifdef NON_MATCHING
s32 PadFn_00285ab0(u8* pad) {
    if (*(s16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (gPlayers[PlayerInFocus * 100 + 4] != 0 && *(s16*)(TheCamera_Cams + TheCamera_ActiveCam * 0x270) == 0x10) {
        return 0;
    }
    void* veh = FindPlayerVehicle();
    if (veh != NULL) {
        s32 type = GetVehicleAppearance(veh);
        if (type == 3 || (type == 5 && *(s16*)((u8*)veh + 0x56) != 0xC6)) {
            return *(s16*)(pad + 0x10) != 0 && *(s16*)(pad + 0x0C) == 0;
        }
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            if (justDownOff(pad, 0x10)) {
                return 0;
            }
            if (*(s16*)(pad + 0x0C) == 0 && *(s16*)(pad + 0x3C) != 0) {
                return 0;
            }
            return *(s16*)(pad + 0x10) != 0 && *(s16*)(pad + 0x0C) == 0;
        case 2:
        case 3:
            if (*(s16*)(pad + 10) == 0) {
                return 0;
            }
            return PadFn_00287640(pad) > 10;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285ab0);
#endif

#ifdef NON_MATCHING
s32 PadFn_00285c20(u8* pad) {
    if (*(s16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (gPlayers[PlayerInFocus * 100 + 4] != 0 && *(s16*)(TheCamera_Cams + TheCamera_ActiveCam * 0x270) == 0x10) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            return (*(s16*)(pad + 0x0C) != 0 || *(s16*)(pad + 0x3C) != 0) &&
                   (*(s16*)(pad + 0x10) != 0 || *(s16*)(pad + 0x40) != 0);
        case 2:
        case 3: {
            void* veh = FindPlayerVehicle();
            if (veh != NULL) {
                s32 type = GetVehicleAppearance(veh);
                if (type == 3 || (type == 5 && *(s16*)((u8*)veh + 0x56) != 0xC6)) {
                    return (*(s16*)(pad + 10) != 0 || *(s16*)(pad + 0x3A) != 0) &&
                           (*(s16*)(pad + 0x0E) != 0 || *(s16*)(pad + 0x3E) != 0);
                }
            }
            if (*(s16*)(pad + 10) == 0) {
                return 0;
            }
            s16 x = PadFn_00287640(pad);
            if (x < 0) x = -x;
            if (x < 0x1E) {
                return PadFn_00287678(pad) > 10;
            }
            return 0;
        }
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285c20);
#endif

s32 PadFn_00285dd0(u8* pad) {
    if (CGame_currArea != 0) {
        return 0;
    }
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x30) != 0;
}

s32 PadFn_00285e08(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 3:
            return *(s16*)(pad + 0x2E) != 0;
        case 1:
            return *(s16*)(pad + 0x0A) != 0;
        case 2:
            return *(s16*)(pad + 0x0E) != 0;
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s32 PadFn_00285e80(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 3:
            return *(s16*)(pad + 0x2E) != 0 && *(s16*)(pad + 0x5E) == 0;
        case 1:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        case 2:
            return *(s16*)(pad + 0x0E) != 0 && *(s16*)(pad + 0x3E) == 0;
        default:
            return 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00285e80);
#endif

s32 PadFn_00285f20(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2C) != 0;
}

s32 PadFn_00285f40(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
}

s32 PadFn_00285f70(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2C) == 0 && *(s16*)(pad + 0x5C) != 0;
}

s32 PadFn_00285fa0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            return *(s16*)(pad + 0x0E);
        case 2:
        case 3: {
            u8* veh = (u8*)FindPlayerVehicle();
            if (veh != NULL && *(s16*)(veh + 0x56) == 0x113) {
                return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x26) != 0;
            }
            return *(s16*)(pad + 0x0E);
        }
        default:
            return 0;
    }
}

s16 PadFn_00286030(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x26);
}

s32 PadFn_00286050(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x26) != 0 && *(s16*)(pad + 0x56) == 0;
        default:
            return 0;
    }
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", func_002860A0);

s32 PadFn_002860b0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (*(u8*)(pad + 0x98) != 0) {
        return 0;
    }
    if (*(u8*)(pad + 0xA3) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x28) != 0;
}

s32 PadFn_002860f0(u8* pad) {
    return *(s16*)(pad + 0x28) != 0;
}

s32 PadFn_00286100(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0 || *(u8*)(pad + 0xA3) != 0 || *(u8*)(pad + 0x98) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x28) != 0 && *(s16*)(pad + 0x58) == 0;
}

s16 PadFn_00286148(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x2C);
        default:
            return 0;
    }
}

s32 PadFn_00286180(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
        default:
            return 0;
    }
}

s16 PadFn_002861d0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2A);
}

s32 PadFn_002861f0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0;
}

s32 PadFn_00286220(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 2:
        case 3:
            return *(s16*)(pad + 0x24) != 0 && *(s16*)(pad + 0x54) == 0;
        case 1:
            return PadFn_00287490(pad);
        default:
            return 0;
    }
}

s32 PadFn_00286290(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 2:
        case 3:
            return 0;
        case 1:
            return PadFn_002874e0(pad);
        default:
            return 0;
    }
}

s32 PadFn_002862d8(u8* pad) {
    s32 res = 0;
    if (PadFn_00286220(pad) != 0 || PadFn_00286290(pad) != 0) {
        res = 1;
    }
    return res;
}

#ifdef NON_MATCHING
s32 PadFn_00286328(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        case 1:
            return *(s16*)(pad + 0x24) != 0 && *(s16*)(pad + 0x54) == 0;
        case 2:
            return *(s16*)(pad + 0x2E) != 0 && *(s16*)(pad + 0x5E) == 0;
        case 3:
            return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286328);
#endif

s32 PadFn_002863e0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return 0;
        default:
            return 0;
    }
}

s32 PadFn_00286408(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x0C) != 0 && *(s16*)(pad + 0x3C) == 0;
        default:
            return 0;
    }
}

s32 PadFn_00286458(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x10) != 0 && *(s16*)(pad + 0x40) == 0;
        default:
            return 0;
    }
}

#ifdef NON_MATCHING
s32 PadFn_002864a8(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 0x0E) != 0;
        case 3:
            return *(s16*)(pad + 0x0A) != 0;
        default:
            return 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002864a8);
#endif

#ifdef NON_MATCHING
s32 PadFn_00286500(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 0x0E) != 0 && *(s16*)(pad + 0x3E) == 0;
        case 3:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286500);
#endif

s32 PadFn_00286578(void) {
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00286580(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (*(s16*)(pad + 0x2A) != 0) {
                s32 x = (s16)PadFn_00285690(pad);
                if (x < 0) x = (s16)-x;
                s32 y = (s16)PadFn_002857e8(pad);
                if (y < 0) y = (s16)-y;
                if (x + y >= 0x41) {
                    return 1;
                }
            }
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286580);
#endif

s32 PadFn_00286630(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (PadFn_00285dd0(pad) != 0) {
        u8* p = (u8*)FindPlayerPed();
        if (*(s32*)(p + 0x8C4) == 0x10 || *(s32*)((u8*)FindPlayerPed() + 0x8C4) == 0x11) {
            return 0;
        }
    }
    return *(s16*)(pad + 0x0A) != 0;
}

#ifdef NON_MATCHING
s32 PadFn_002866a8(u8* pad) {
    if (*(s16*)(pad + 0x96) != 0) {
        return 0;
    }
    void* veh = FindPlayerVehicle();
    if (veh != NULL) {
        s32 type = GetVehicleAppearance(veh);
        if (type == 3 || type == 5) {
            return PadFn_00287430(pad) != 0;
        }
    }
    u16 mode = *(u16*)(pad + 0x92);
    if (mode > 1 && mode < 4 && *(s16*)(pad + 10) != 0) {
        return PadFn_00287640(pad) < 10;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002866a8);
#endif

s32 PadFn_00286768(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x26) != 0;
        default:
            return 0;
    }
}

s32 PadFn_002867a8(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 3:
            return *(s16*)(pad + 0x2A) != 0;
        case 2:
            return *(s16*)(pad + 0x26) != 0;
        default:
            return 0;
    }
}

s32 PadFn_00286808(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (*(s16*)(pad + 0x0E) != 0) {
        s32 jd = (*(s16*)(pad + 0x0C) != 0 && *(s16*)(pad + 0x3C) == 0);
        if (jd) {
            return 1;
        }
    }
    return 0;
}

s32 PadFn_00286850(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (*(s16*)(pad + 0x0E) != 0) {
        s32 jd = (*(s16*)(pad + 0x10) != 0 && *(s16*)(pad + 0x40) == 0);
        if (jd) {
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00286898(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
            return *(s16*)(pad + 0x0A) != 0 && *(s16*)(pad + 0x3A) == 0;
        case 2:
            return *(s16*)(pad + 0x28) != 0 && *(s16*)(pad + 0x58) == 0;
        case 3:
            return *(s16*)(pad + 0x2C) != 0 && *(s16*)(pad + 0x5C) == 0;
        default:
            return 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286898);
#endif

#ifdef NON_MATCHING
s32 PadFn_00286928(u8* pad) {
    s16 x = PadFn_00287640(pad);
    s16 d = (s16)((PadFn_00287470(pad) - PadFn_00287450(pad)) / 2);
    if (TheCamera_m_PlayerWeaponMode_Mode == 0x2D || TheCamera_m_PlayerWeaponMode_Mode == 0xB) {
        f32 scale = *(f32*)(pad + 0xCC);
        x = (s16)(s32)((f32)x * scale);
        d = (s16)(s32)((f32)d * scale);
    }
    s32 ax = x < 0 ? -x : x;
    s32 ad = d < 0 ? -d : d;
    return (ax > ad) ? x : d;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286928);
#endif

#ifdef NON_MATCHING
s32 PadFn_00286a20(u8* pad) {
    s16 y;
    s32 d;
    if (gPad_00487A58 == 0) {
        y = PadFn_00287678(pad);
        d = PadFn_00287430(pad) - PadFn_00287410(pad);
    } else {
        y = -PadFn_00287678(pad);
        d = PadFn_00287410(pad) - PadFn_00287430(pad);
    }
    s16 sd = (s16)(d / 2);
    s32 ay = y < 0 ? -y : y;
    s32 ad = sd < 0 ? -sd : sd;
    return (ay > ad) ? y : sd;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286a20);
#endif

s16 PadFn_00286af0(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    return *(s16*)(GetPad(0) + 6);
}

s16 PadFn_00286b20(u8* pad) {
    if (*(u16*)(pad + 0x96) != 0) {
        return 0;
    }
    if (gPad_00487A58 != 0) {
        s32 v = *(s16*)(GetPad(0) + 8);
        return -v;
    }
    return *(s16*)(GetPad(0) + 8);
}

#ifdef NON_MATCHING
s32 PadFn_00286b78(u8* pad) {
    u32 t = *(u32*)(pad + 0xC8);
    if (CMenuManager_GetIsMenuActive(CMenuManager_GetInstance()) != 0) {
        if (m_snTimeInMillisecondsPauseMode - t > 0x140 && *(u32*)(pad + 0xC8) != 0xFFFFFFFF) {
            return 1;
        }
    } else {
        if ((u32)func_00478F18 - t > 0x140 && *(u32*)(pad + 0xC8) != 0xFFFFFFFF) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286b78);
#endif

s32 PadFn_00286c08(u8* pad) {
    if (PadFn_00287358() != 0 || PadFn_00287530(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 PadFn_00286c48(u8* pad) {
    if (PadFn_002873b0() != 0 || PadFn_00287580(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 PadFn_00286c88(u8* pad) {
    if (PadFn_002872a8() != 0 || PadFn_00287490(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 PadFn_00286cc8(u8* pad) {
    if (PadFn_00287300() != 0 || PadFn_002874e0(pad) != 0) {
        return 1;
    }
    return 0;
}

s32 PadFn_00286d08(u8* pad) {
    return *(s16*)(pad + 0x2A) != 0;
}

s32 PadFn_00286d18(u8* pad) {
    return *(s16*)(pad + 0x28) != 0;
}

s32 PadFn_00286d28(u8* pad) {
    if ((*(u16*)(GetPad(0) + 0x96) & 0x200) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0;
}

s32 PadFn_00286d78(u8* pad) {
    if ((*(u16*)(GetPad(0) + 0x96) & 0x200) != 0) {
        return 0;
    }
    return *(s16*)(pad + 0x28) == 0 && *(s16*)(pad + 0x58) != 0;
}

s32 PadFn_00286dc8(u8* pad) {
    return *(s16*)(pad + 0x2A) != 0 && *(s16*)(pad + 0x5A) == 0;
}

#ifdef NON_MATCHING
s32 PadFn_00286de8(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
            return *(s16*)(pad + 0x30) != 0;
        case 3:
            return *(s16*)(pad + 0x26) != 0;
        default:
            return 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286de8);
#endif

s32 PadFn_00286e30(u8* pad) {
    switch (*(u16*)(pad + 0x92)) {
        case 0:
        case 1:
        case 2:
        case 3:
            return *(s16*)(pad + 0x2E) != 0;
    }
}

void PadFn_00286e58(u8* pad) {
    *(s32*)(pad + 0xB8) = PadFn_00286148(pad);
    *(s32*)(pad + 0xBC) = 1;
}

#ifdef NON_MATCHING
void PadFn_00286e90(void) {
    u8 rect[16];
    u8 col[16];
    gPad_00487A60 = 0;
    if ((*(s16*)(GetPad(0) + 0x96) == 0 || *(s16*)(GetPad(0) + 0x96) == 0x20) &&
        (TheCamera_m_WideScreenOn == 0 || *(s16*)(GetPad(0) + 0x96) == 0x20)) {
        s32 changed = 0;
        if (CPad_bDisplayNoControllerMessage == 0 && CPad_bObsoleteControllerMessage == 0) {
            if (m_snTimeInMillisecondsPauseMode - gPad_00487A7C > 2000) {
                gPad_00487A7C = m_snTimeInMillisecondsPauseMode;
                changed = 1;
            }
        } else {
            changed = 1;
            gPad_00487A7C = m_snTimeInMillisecondsPauseMode;
        }
        if (changed) {
            if (CPad_bDisplayNoControllerMessage == 0 && CPad_bObsoleteControllerMessage == 0) {
                gPad_00487A7A = 0;
            } else {
                gPad_00487A7A = 1;
            }
        }
        gPad_00487A60 = (gPad_00487A7A != 0);
        if (gPad_00487A7A != 0 && gPad_00489F90 == 0) {
            CRect_Init(0, 76.0f, 480.0f, 196.0f, rect);
            SetRGBA(col, 0x32, 0x32, 0x32, 0xD2);
            CSprite2d_DrawRect(rect, col, 1);
            Font_SetScale(0.75f);
            Font_SetStyle(1);
            Font_Reset();
            Font_SetJustify(2);
            RGBA_Make(rect, 0xFF, 0xFF, 200, 200);
            Font_SetColor(rect);
            Rect_Set(20.0f, 0.0f, 460.0f, 272.0f, rect);
            Font_DrawRect(rect);
            if (gTextObject == NULL) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            void* msg = Text_Get(gTextObject, gPad_004B0C08);
            Rect_Set(20.0f, 0.0f, 460.0f, 272.0f, rect);
            s32 lines = CFont_CountLines(msg, 0, rect, 1);
            s32 h = Font_GetRawHeight();
            if (gTextObject == NULL) {
                gTextObject = CText_Construct(AllocMemory(5000));
            }
            msg = Text_Get(gTextObject, gPad_004B0C08);
            Font_PrintString(msg, 0xF0, (s32)(136.0f - (f32)(lines * h) * 0.5f));
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", func_00286E88);
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00286e90);
#endif

#ifdef NON_MATCHING
void PadFn_00287198(void) {
    PadFn_003e4260();
    gbFastTime = 0;
    gPad_00488000 = 0;
    gPad_004883C0 = 0;
    gPad_004CD440 = 0;
    gPad_00486D8C = 0;
    gPad_00486D90 = 0;
    gPad_00486D94 = 0;
    gPad_00486D98 = 0;
    ms_fTimeScale = 1.0f;
    bWheelsOnlyCheat = 0;
    gPad_0048A158 = 0;
    bGripCheat = 0;
    gPad_0048A160 = 0;
    gPad_0048A164 = 0;
    gPad_0048A168 = 0;
    bHoverCheat = 0;
    gPad_0048A170 = 0;
    gPad_0048A174 = 0;
    gPad_0048A178 = 0;
    gPad_00489E78 = 0;
    gPad_00489E7C = 0;
    gPad_0048A9B4 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287198);
#endif

s32 PadFn_002872a8(void) {
    s32 y = PadFn_00287678(GetPad(0));
    if (y < -15 && gPad_00487A80 > -6) {
        gPad_00487A80 = y;
        return 1;
    }
    gPad_00487A80 = y;
    return 0;
}

s32 PadFn_00287300(void) {
    s32 y = PadFn_00287678(GetPad(0));
    if (y > 15 && gPad_00487A82 < 6) {
        gPad_00487A82 = y;
        return 1;
    }
    gPad_00487A82 = y;
    return 0;
}

s32 PadFn_00287358(void) {
    s32 x = PadFn_00287640(GetPad(0));
    if (x < -15 && gPad_00487A84 > -6) {
        gPad_00487A84 = x;
        return 1;
    }
    gPad_00487A84 = x;
    return 0;
}

s32 PadFn_002873b0(void) {
    s32 x = PadFn_00287640(GetPad(0));
    if (x > 25 && gPad_00487A86 < 21) {
        gPad_00487A86 = x;
        return 1;
    }
    gPad_00487A86 = x;
    return 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", func_00287408);

s16 PadFn_00287410(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x1A);
    }
    return *(s16*)(pad + 0x12);
}

s16 PadFn_00287430(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x1C);
    }
    return *(s16*)(pad + 0x14);
}

s16 PadFn_00287450(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x1E);
    }
    return *(s16*)(pad + 0x16);
}

s16 PadFn_00287470(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x20);
    }
    return *(s16*)(pad + 0x18);
}

s32 PadFn_00287490(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x1A) != 0 && *(s16*)(pad + 0x4A) == 0;
    }
    return *(s16*)(pad + 0x12) != 0 && *(s16*)(pad + 0x42) == 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", func_002874D8);

s32 PadFn_002874e0(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x1C) != 0 && *(s16*)(pad + 0x4C) == 0;
    }
    return *(s16*)(pad + 0x14) != 0 && *(s16*)(pad + 0x44) == 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", func_00287528);

s32 PadFn_00287530(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x1E) != 0 && *(s16*)(pad + 0x4E) == 0;
    }
    return *(s16*)(pad + 0x16) != 0 && *(s16*)(pad + 0x46) == 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", func_00287578);

s32 PadFn_00287580(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return *(s16*)(pad + 0x20) != 0 && *(s16*)(pad + 0x50) == 0;
    }
    return *(s16*)(pad + 0x18) != 0 && *(s16*)(pad + 0x48) == 0;
}

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", func_002875C8);

s16 PadFn_002875d0(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return (s16)((*(s16*)(pad + 0x48) - *(s16*)(pad + 0x46)) / 2);
    }
    return *(s16*)(pad + 0x32);
}

s16 PadFn_00287608(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return (s16)((*(s16*)(pad + 0x44) - *(s16*)(pad + 0x42)) / 2);
    }
    return *(s16*)(pad + 0x34);
}

s16 PadFn_00287640(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return (s16)((*(s16*)(pad + 0x18) - *(s16*)(pad + 0x16)) / 2);
    }
    return *(s16*)(pad + 2);
}

s16 PadFn_00287678(u8* pad) {
    if (CPad_bInvertLook4Pad != 0) {
        return (s16)((*(s16*)(pad + 0x14) - *(s16*)(pad + 0x12)) / 2);
    }
    return *(s16*)(pad + 4);
}

void PadFn_002876b0(s32 a, s32 b) {
    if (b == 0xFFFF && a != 0) {
        u8* pad = gPad_005147A8;
        for (s32 i = 1; i != -1; i--) {
            CPad_SetMode(pad, 1);
            pad += 0xD4;
        }
    }
}

void PadFn_00287710(void) {
    PadFn_002876b0(1, 0xFFFF);
}

s32 PadFn_00287730(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 1, params);
    PadFn_00376988((f32)params[0] * 0.001f, TheCamera);
    return 0;
}

s32 PadFn_00287788(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 3, params);
    PadFn_0037dda0(TheCamera, NULL, (s16)params[1], (s16)params[2], 1);
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_002877e0(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 3, params);
    void* ent = CVehiclePool_GetAt(ms_pVehiclePool, params[0]);
    if (ent != NULL) {
        PadFn_0037dda0(TheCamera, ent, (s16)params[1], (s16)params[2], 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_002877e0);
#endif

#ifdef NON_MATCHING
s32 PadFn_00287850(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 3, params);
    void* ent = CPedPool_GetAt(ms_pPedPool, params[0]);
    if (ent != NULL) {
        PadFn_0037dda0(TheCamera, ent, (s16)params[1], (s16)params[2], 1);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287850);
#endif

s32 PadFn_002878c0(void) {
    CCamera_Restore(TheCamera);
    return 0;
}

s32 PadFn_002878e8(u8* script) {
    f32 pos[3];
    f32 target[3];
    f32* params = (f32*)&ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 6, params);
    pos[0] = params[0];
    pos[1] = params[1];
    pos[2] = params[2];
    target[0] = params[3];
    target[1] = params[4];
    target[2] = params[5];
    PadFn_0037c3a8(TheCamera, pos, target);
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00287970(u8* script) {
    f32 pos[3];
    f32* params = (f32*)&ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 4, params);
    pos[0] = params[0];
    f32 z = params[2];
    if (z == -100.0f || z <= -250.0f) {
        pos[1] = params[1];
        pos[2] = CWorld_FindGroundZForCoord(params[0], params[1]);
    } else {
        pos[2] = z;
        pos[1] = params[1];
    }
    PadFn_0037dea8(TheCamera, pos, (s16)((s32*)params)[3], 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287970);
#endif

s32 PadFn_00287a48(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 3, params);
    CCamera_SetFadeColour(TheCamera, (u8)params[0], (u8)params[1], (u8)params[2]);
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00287aa0(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 2, &ScriptParams);
    f32 speed = (f32)ScriptParams;
    if (speed <= 2.0f) {
        speed = 0.0f;
    } else {
        speed = speed * 0.001f;
    }
    CCamera_Fade(speed, TheCamera, (s16)((s32*)&ScriptParams)[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287aa0);
#endif

#ifdef NON_MATCHING
s32 PadFn_00287b30(u8* script) {
    s32 res = PadFn_00377400(TheCamera) != 0;
    if (script[0x20C] != 0) {
        res ^= 1;
    } else {
        res = res != 0;
    }
    if (*(u16*)(script + 0x206) == 0) {
        script[0x209] = res;
    } else {
        u16 timer = (*(u16*)(script + 0x206))--;
        if (timer < 9) {
            script[0x209] = (script[0x209] != 0) ? res : 0;
        } else {
            script[0x209] = (script[0x209] != 0) ? 1 : res;
            if (*(u16*)(script + 0x206) < 0x15) {
                *(u16*)(script + 0x206) = 0;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287b30);
#endif

s32 PadFn_00287bd8(void) {
    PadFn_0037c0e8(TheCamera);
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00287c00(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 1, params);
    u8* cam = TheCamera;
    if (*(s16*)(cam + 0x70 + cam[0x50] * 0x270) == 4) {
        PadFn_0037c898(cam, (s16)params[0]);
    } else if (*(s16*)(cam + 0x70 + cam[0x50] * 0x270) == 0x12) {
        PadFn_0037c8e8(cam, (s16)params[0]);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287c00);
#endif

s32 PadFn_00287c88(void) {
    PadFn_0037c2c8(TheCamera);
    return 0;
}

s32 PadFn_00287cb0(void) {
    PadFn_0037c338(TheCamera);
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00287cd8(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 1, params);
    if (params[0] != 0) {
        gPad_0048A9A4 = 1;
    } else {
        gPad_0048A9A4 = 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287cd8);
#endif

s32 PadFn_00287d30(u8* script) {
    f32* params = (f32*)&ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 1, params);
    PadFn_0037c478(params[0], TheCamera);
    return 0;
}

s32 PadFn_00287d78(u8* script) {
    f32* params = (f32*)&ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 2, params);
    PadFn_0037c5b0(params[0], 100.0f - params[0], TheCamera, ((s32*)params)[1]);
    return 0;
}

s32 PadFn_00287dd8(u8* script) {
    u8* cam = TheCamera;
    if (*(s16*)(cam + 0x70 + cam[0x50] * 0x270) == 4) {
        ScriptParams = (s32)*(f32*)(cam + 0x7EC);
    } else {
        ScriptParams = -1;
    }
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00287e50(u8* script) {
    s32* params = &ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 1, params);
    u8* cam = TheCamera;
    if (*(s16*)(cam + 0x70 + cam[0x50] * 0x270) == 4) {
        *(f32*)(cam + 0x7EC) = (f32)params[0];
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287e50);
#endif

s32 PadFn_00287eb8(u8* script) {
    u8* cam = TheCamera;
    if (*(s16*)(cam + 0x70 + cam[0x50] * 0x270) == 0x12) {
        ScriptParams = (s32)*(f32*)(cam + 0x7C8);
    } else {
        ScriptParams = -1;
    }
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}

s32 PadFn_00287f30(u8* script) {
    CRunningScript_CollectParameters(script, script + 0x10, 1, &ScriptParams);
    gPad_006F4C98 = (f32)ScriptParams;
    return 0;
}

#ifdef NON_MATCHING
s32 PadFn_00287f78(u8* script) {
    u8* cam = TheCamera;
    f32* params = (f32*)&ScriptParams;
    params[0] = *(f32*)(cam + 0x30);
    params[2] = *(f32*)(cam + 0x38);
    params[1] = *(f32*)(cam + 0x34);
    CRunningScript_StoreParameters(script, script + 0x10, 3);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287f78);
#endif

#ifdef NON_MATCHING
s32 PadFn_00287fd8(u8* script) {
    u8* cam = TheCamera;
    f32* params = (f32*)&ScriptParams;
    params[2] = *(f32*)(cam + 0x38) + *(f32*)(cam + 0x18);
    params[0] = *(f32*)(cam + 0x30) + *(f32*)(cam + 0x10);
    params[1] = *(f32*)(cam + 0x34) + *(f32*)(cam + 0x14);
    CRunningScript_StoreParameters(script, script + 0x10, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/pad", FUN_00287fd8);
#endif

} // extern "C"
