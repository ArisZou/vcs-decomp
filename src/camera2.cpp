#include "common.h"
#include "CVector.h"
#include "CEntity.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CPlayerInfo.h"
#include "CPool.h"
#include "CCamera.h"
#include "CHud.h"
#include "CModelInfo.h"
#include "CCollision.h"
#include "CWorld.h"
#include "General.h"
#include "CRunningScript.h"

static inline f32 sqrtf_ps2(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline void CopyVec4(CVectorPad& dst, const CVectorPad& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.pad = src.pad;
}

static inline void NormaliseVec(CVectorPad& v) {
    f32 len2 = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len2 <= 0.0f) {
        v.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline CVectorPad TransformPoint(const CMatrix& mat, const CVectorPad& pt) {
    CVectorPad out;
    out.x = mat.right.x * pt.x + mat.up.x * pt.y + mat.at.x * pt.z + mat.pos.x;
    out.y = mat.right.y * pt.x + mat.up.y * pt.y + mat.at.y * pt.z + mat.pos.y;
    out.z = mat.right.z * pt.x + mat.up.z * pt.y + mat.at.z * pt.z + mat.pos.z;
    out.pad = pt.pad;
    return out;
}

extern "C" {

extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
extern f32 ms_fTimeStep __asm__("D_004CD110");
extern u32 m_FrameCounter __asm__("D_004CD124");
extern u8 PlayerInFocus __asm__("D_004CD128");
extern f32 gCamera2_004CD12C __asm__("D_004CD12C");
extern f32 gCamera2_004CD130 __asm__("D_004CD130");
extern u32 CWorld_pIgnoreEntity __asm__("D_004CD184");
extern s32 CWeapon_bPhotographHasBeenTaken __asm__("D_00481CF8");
extern u32 ms_modelInfoPtrs __asm__("D_00486518");
extern f32 CDraw_ms_fFOV __asm__("D_00487484");
extern u8 gCamera2_0048748C __asm__("D_0048748C");
extern u8 gCamera2_0048748D __asm__("D_0048748D");
extern u8 gCamera2_0048748E __asm__("D_0048748E");
extern u8 gCamera2_0048748F __asm__("D_0048748F");
extern CPool* ms_pVehiclePool __asm__("D_00487A98");
extern f32 gCamera2_00488EA8 __asm__("D_00488EA8");
extern s32 gCamera2_00488EAC __asm__("D_00488EAC");
extern s32 gCamera2_00488EB0 __asm__("D_00488EB0");
extern s32 gCamera2_00488EC8[] __asm__("D_00488EC8");
extern s32 gCamera2_00488F08[] __asm__("D_00488F08");
extern s32 gCamera2_00488F38[] __asm__("D_00488F38");
extern s32 gCamera2_00488F58[] __asm__("D_00488F58");
extern s32 gCamera2_00488F70 __asm__("D_00488F70");
extern u32 gCamera2_00488F78 __asm__("D_00488F78");
extern s32 gCamera2_00488F94 __asm__("D_00488F94");
extern u32 gCamera2_00488F98 __asm__("D_00488F98");
extern s32 gCamera2_00488F9C __asm__("D_00488F9C");
extern u32 gCamera2_00488FA0 __asm__("D_00488FA0");
extern s32 gCamera2_00488FA4 __asm__("D_00488FA4");
extern u32 gCamera2_00488FA8 __asm__("D_00488FA8");
extern s32 gCamera2_00488FAC __asm__("D_00488FAC");
extern u32 gCamera2_00488FB0 __asm__("D_00488FB0");
extern f32 gCamera2_00488FB4 __asm__("D_00488FB4");
extern f32 gCamera2_00488FB8 __asm__("D_00488FB8");
extern u32 gCamera2_00488FBC __asm__("D_00488FBC");
extern f32 gCamera2_00488FC0 __asm__("D_00488FC0");
extern f32 gCamera2_00488FC4 __asm__("D_00488FC4");
extern u32 gCamera2_00488FC8 __asm__("D_00488FC8");
extern f32 g_ObbeCamVerticalHitZ __asm__("D_00488FCC");
extern f32 g_ObbeCamGroundZ __asm__("D_00488FD0");
extern f32 g_ObbeCamEntityTopZ __asm__("D_00488FD4");
extern u32 gCamera2_00488FD8 __asm__("D_00488FD8");
extern s32 gCamera2_00488FDC __asm__("D_00488FDC");
extern s32 gCamera2_00488FE0 __asm__("D_00488FE0");
extern s32 gCamera2_00488FE8 __asm__("D_00488FE8");
extern s32 gCamera2_00488FEC __asm__("D_00488FEC");
extern s32 gCamera2_00488FF0 __asm__("D_00488FF0");
extern s32 gCamera2_00488FF4 __asm__("D_00488FF4");
extern s32 gCamera2_00489000 __asm__("D_00489000");
extern s32 gCamera2_00489004 __asm__("D_00489004");
extern s32 gCamera2_00489008 __asm__("D_00489008");
extern f32 gCamera2_00489010[] __asm__("D_00489010");
extern f32 gCamera2_00489038[] __asm__("D_00489038");
extern s32 gCamera2_00489060[] __asm__("D_00489060");
extern s32 gCamera2_00489064 __asm__("D_00489064");
extern s32 gCamera2_00489068 __asm__("D_00489068");
extern s32 gCamera2_0048906C __asm__("D_0048906C");
extern s32 gCamera2_00489078 __asm__("D_00489078");
extern s32 gCamera2_0048907C __asm__("D_0048907C");
extern s32 gCamera2_00489080 __asm__("D_00489080");
extern s32 gCamera2_00489084 __asm__("D_00489084");
extern f32 gCamera2_00489088 __asm__("D_00489088");
extern f32 gCamera2_0048908C __asm__("D_0048908C");
extern s32 gCamera2_00489090 __asm__("D_00489090");
extern s32 gCamera2_00489094 __asm__("D_00489094");
extern f32 gCamera2_00489098 __asm__("D_00489098");
extern f32 gCamera2_0048909C __asm__("D_0048909C");
extern f32 gCamera2_004890A0 __asm__("D_004890A0");
extern f32 gCamera2_004890A4 __asm__("D_004890A4");
extern f32 gCamera2_004890A8 __asm__("D_004890A8");
extern f32 gCamera2_004890AC __asm__("D_004890AC");
extern f32 gCamera2_004890B0 __asm__("D_004890B0");
extern f32 gCamera2_004890B4 __asm__("D_004890B4");
extern f32 gCamera2_004890B8 __asm__("D_004890B8");
extern f32 gCamera2_004890BC __asm__("D_004890BC");
extern f32 gCamera2_004890C0 __asm__("D_004890C0");
extern s32 gCamera2_004890C4 __asm__("D_004890C4");
extern f32 gCamera2_004890C8 __asm__("D_004890C8");
extern f32 gCamera2_004890CC __asm__("D_004890CC");
extern f32 gCamera2_004890D4 __asm__("D_004890D4");
extern f32 gCamera2_004890D8 __asm__("D_004890D8");
extern f32 gCamera2_004890DC __asm__("D_004890DC");
extern f32 gCamera2_004890E0 __asm__("D_004890E0");
extern s32 gCamera2_004890E4 __asm__("D_004890E4");
extern f32 gCamera2_004890E8 __asm__("D_004890E8");
extern f32 gCamera2_004890EC __asm__("D_004890EC");
extern u32 gCamera2_004890F0 __asm__("D_004890F0");
extern f32 gCamera2_004890F4 __asm__("D_004890F4");
extern f32 gCamera2_004890F8 __asm__("D_004890F8");
extern f32 gCamera2_004890FC __asm__("D_004890FC");
extern f32 gCamera2_00489100 __asm__("D_00489100");
extern s32 gCamera2_00489104 __asm__("D_00489104");
extern f32 gCamera2_00489108 __asm__("D_00489108");
extern f32 gCamera2_0048910C __asm__("D_0048910C");
extern f32 gCamera2_00489110 __asm__("D_00489110");
extern f32 gCamera2_00489114 __asm__("D_00489114");
extern f32 gCamera2_00489118 __asm__("D_00489118");
extern f32 gCamera2_0048911C __asm__("D_0048911C");
extern f32 gCamera2_00489120 __asm__("D_00489120");
extern s32 gCamera2_00489124 __asm__("D_00489124");
extern f32 gCamera2_00489128 __asm__("D_00489128");
extern s32 gCamera2_0048912C __asm__("D_0048912C");
extern f32 gCamera2_00489130 __asm__("D_00489130");
extern f32 gCamera2_00489134 __asm__("D_00489134");
extern f32 gCamera2_00489138 __asm__("D_00489138");
extern f32 gCamera2_0048913C __asm__("D_0048913C");
extern f32 gCamera2_00489140 __asm__("D_00489140");
extern f32 gCamera2_00489144 __asm__("D_00489144");
extern s32 gCamera2_00489148 __asm__("D_00489148");
extern s32 gCamera2_0048914C __asm__("D_0048914C");
extern f32 gCamera2_00489150 __asm__("D_00489150");
extern f32 gCamera2_00489154 __asm__("D_00489154");
extern f32 gCamera2_00489158 __asm__("D_00489158");
extern s32 gCamera2_0048915C __asm__("D_0048915C");
extern u16* gpModelIndices __asm__("D_0048A040");
extern u8* gCamera2_0048F374 __asm__("D_0048F374");
extern CHud* TheHud __asm__("D_0048F374");
extern f32 gCamera2_004B9288[] __asm__("D_004B9288");
extern f32 gCamera2_004B92A0[] __asm__("D_004B92A0");
extern f32 gCamera2_004B92B8[] __asm__("D_004B92B8");
extern u32 gCamera2_004E4910[] __asm__("D_004E4910");
extern CPlayerInfo D_004E4910_PlayerInfo[] __asm__("D_004E4910");
extern u32 ScriptParams[] __asm__("D_0050DEF8");
extern u8 Scene_camera[] __asm__("D_0051E490");
extern u8 DMAudio[] __asm__("D_00520D60");
extern CVectorPad g_ObbeCamGroundQueryPos __asm__("D_006F43F0");
extern s32 g_ObbeCamGroundQueryPosValid __asm__("D_006F4400");
extern f32 g_ObbeCamFixedAnchorPos __asm__("D_006F4410");
extern f32 gCamera2_006F4414 __asm__("D_006F4414");
extern f32 gCamera2_006F4418 __asm__("D_006F4418");
extern u32 gCamera2_006F441C __asm__("D_006F441C");
extern s32 gCamera2_006F4420 __asm__("D_006F4420");
extern f32 gCamera2_006F4430 __asm__("D_006F4430");
extern f32 gCamera2_006F4434 __asm__("D_006F4434");
extern f32 gCamera2_006F4438 __asm__("D_006F4438");
extern u32 gCamera2_006F443C __asm__("D_006F443C");
extern s32 gCamera2_006F4440 __asm__("D_006F4440");
extern s32 gCamera2_006F4444 __asm__("D_006F4444");
extern s32 gCamera2_006F4448 __asm__("D_006F4448");
extern f32 gCamera2_006F4450 __asm__("D_006F4450");
extern f32 gCamera2_006F4454 __asm__("D_006F4454");
extern f32 gCamera2_006F4458 __asm__("D_006F4458");
extern u32 gCamera2_006F445C __asm__("D_006F445C");
extern f32 gCamera2_006F4460 __asm__("D_006F4460");
extern f32 gCamera2_006F4464 __asm__("D_006F4464");
extern f32 gCamera2_006F4468 __asm__("D_006F4468");
extern u32 gCamera2_006F446C __asm__("D_006F446C");
extern s32 gCamera2_006F4470 __asm__("D_006F4470");
extern s32 gCamera2_006F4474 __asm__("D_006F4474");
extern s32 gCamera2_006F4478 __asm__("D_006F4478");
extern f32 g_ObbeCamFlyByPos __asm__("D_006F4480");
extern f32 gCamera2_006F4484 __asm__("D_006F4484");
extern f32 gCamera2_006F4488 __asm__("D_006F4488");
extern u32 gCamera2_006F448C __asm__("D_006F448C");
extern s32 gCamera2_006F4490 __asm__("D_006F4490");
extern f32 gCamera2_006F4494 __asm__("D_006F4494");
extern s32 gCamera2_006F4498 __asm__("D_006F4498");
extern s32 gCamera2_006F449C __asm__("D_006F449C");
extern s32 gCamera2_006F44A0 __asm__("D_006F44A0");
extern f32 gCamera2_006F44A4 __asm__("D_006F44A4");
extern s32 gCamera2_006F44A8 __asm__("D_006F44A8");
extern s32 gCamera2_006F44AC __asm__("D_006F44AC");
extern f32 gCamera2_006F44B0 __asm__("D_006F44B0");
extern f32 gCamera2_006F44B4 __asm__("D_006F44B4");
extern s32 gCamera2_006F44B8 __asm__("D_006F44B8");
extern s32 gCamera2_006F44BC __asm__("D_006F44BC");
extern s32 gCamera2_006F44C0 __asm__("D_006F44C0");
extern s32 gCamera2_006F44C4 __asm__("D_006F44C4");
extern u8 TheCamera_ActiveCam __asm__("D_006F4520");
extern u8 TheCamera_Cams[] __asm__("D_006F4540");
extern u32 gCamera2_006F4D64 __asm__("D_006F4D64");
extern u8 g_ObbeCamNoise[] __asm__("D_006F5120");
extern u32 g_ObbeCamFixedData[] __asm__("D_006F5540");
extern f32 gCamera2_006F5544 __asm__("D_006F5544");
extern f32 gCamera2_006F5548 __asm__("D_006F5548");
extern u32 gCamera2_006F554C __asm__("D_006F554C");
extern f32 gCamera2_006F5550 __asm__("D_006F5550");
extern f32 gCamera2_006F5554 __asm__("D_006F5554");
extern f32 gCamera2_006F5558 __asm__("D_006F5558");
extern u32 gCamera2_006F555C __asm__("D_006F555C");
extern f32 gCamera2_006F5560 __asm__("D_006F5560");
extern f32 gCamera2_006F5564 __asm__("D_006F5564");
extern f32 gCamera2_006F5568 __asm__("D_006F5568");
extern f32 gCamera2_006F556C __asm__("D_006F556C");
extern f32 gCamera2_006F5570 __asm__("D_006F5570");
extern f32 gCamera2_006F5574 __asm__("D_006F5574");
extern f32 gCamera2_006F5578 __asm__("D_006F5578");
extern f32 gCamera2_006F557C __asm__("D_006F557C");
extern f32 gCamera2_006F5580 __asm__("D_006F5580");
extern u32 gCamera2_006F5584 __asm__("D_006F5584");
extern s32 gCamera2_006F5588 __asm__("D_006F5588");
extern s32 gCamera2_006F558C __asm__("D_006F558C");
extern f32 gCamera2_006F55A0 __asm__("D_006F55A0");
extern f32 gCamera2_006F55A4 __asm__("D_006F55A4");
extern f32 gCamera2_006F55A8 __asm__("D_006F55A8");
extern u32 gCamera2_006F55AC __asm__("D_006F55AC");
extern s32 gCamera2_006F55B0 __asm__("D_006F55B0");
extern s32 gCamera2_006F55B4 __asm__("D_006F55B4");
extern s32 gCamera2_006F55B8 __asm__("D_006F55B8");
extern s32 gCamera2_006F55BC __asm__("D_006F55BC");
extern f32 gCamera2_006F55C0 __asm__("D_006F55C0");
extern f32 gCamera2_006F55C4 __asm__("D_006F55C4");
extern f32 gCamera2_006F55C8 __asm__("D_006F55C8");
extern f32 gCamera2_006F55CC __asm__("D_006F55CC");
extern f32 gCamera2_006F55D0 __asm__("D_006F55D0");
extern s32 gCamera2_006F55D8 __asm__("D_006F55D8");
extern u32 gCamera2_006F55DC __asm__("D_006F55DC");
extern f32 gCamera2_006F55E0 __asm__("D_006F55E0");
extern s32 gCamera2_006F55E4 __asm__("D_006F55E4");
extern s32 gCamera2_006F55E8 __asm__("D_006F55E8");
extern s32 gCamera2_006F55EC __asm__("D_006F55EC");
extern f32 gCamera2_006F55F0 __asm__("D_006F55F0");
extern s32 gCamera2_006F55F4 __asm__("D_006F55F4");
extern f32 g_ObbeCamStoredFOV __asm__("D_006F5600");
extern f32 g_ObbeCamSceneValue __asm__("D_006F5604");
extern CVectorPad g_ObbeCamSource __asm__("D_006F50E0");
extern CVectorPad g_ObbeCamUp __asm__("D_006F50F0");
extern CVectorPad g_ObbeCamRight __asm__("D_006F5100");
extern CVectorPad g_ObbeCamFront __asm__("D_006F5110");

void RwCameraSetNearClipPlane(f32, void*) __asm__("FUN_0018f3b0");
void* Camera2Fn_0018f3f0(void*) __asm__("FUN_0018f3f0");
void* Camera2Fn_0018f440(void*) __asm__("FUN_0018f440");
f32 RwCameraGetNearClipPlane(void*) __asm__("FUN_0018f448");
s32 CWorld_GetIsLineOfSightClear(void*, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_0018fc88");
s32 CWorld_ProcessLineOfSight(void*, void*, void*, void*, s32, s32, s32, s32) __asm__("FUN_001908c0");
s32 CWorld_ProcessVerticalLine(f32, void*, void*, void*, s32, s32, s32, s32, s32) __asm__("FUN_001921a0");
f32 CWorld_FindGroundZFor3DCoord(f32, f32, f32, s32*) __asm__("FUN_001967f8");
f32 Camera2Fn_00196898(f32, f32, f32, s32*) __asm__("FUN_00196898");
void CWorld_FindObjectsInRange(f32, const CVector*, s32, s16*, s16, CEntity**, s32, s32, s32, s32, s32, s32) __asm__("FUN_00194858");
s32 CWorld_TestSphereAgainstWorld(f32, void*, s32, s32, s32, s32, s32, s32, s32) __asm__("FUN_00197908");
void InitCMBlur(CMBlur* blur) __asm__("FUN_001abaa8");
void Camera2Fn_001ace40(void*, void*) __asm__("FUN_001ace40");
void Camera2Fn_001ad5c8(void*, void*) __asm__("FUN_001ad5c8");
void* RwFrameGetLTM(void*) __asm__("FUN_001b50b0");
void* Camera2Fn_00218990(u32) __asm__("FUN_00218990");
CVehicle* FindPlayerVehicle(void) __asm__("FUN_0024a2d0");
CPed* FindPlayerPed(void) __asm__("FUN_0024a430");
CEntity* CPed_GetSeekTarget(CPed* ped) __asm__("FUN_00218990");
void FindPlayerCoors(CVectorPad*) __asm__("FUN_0024a150");
CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
void* Camera2Fn_0024a2d0(void) __asm__("FUN_0024a2d0");
void* FindPlayerEntity(void) __asm__("FUN_0024a350");
void* Camera2Fn_0024a430(void) __asm__("FUN_0024a430");
void Camera2Fn_00254b90(void*, void*, s32, void*) __asm__("FUN_00254b90");
void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s32 count, u32* params) __asm__("FUN_00254b90");
s32 CWaterLevel_GetWaterLevel(f32, f32, f32, void*, s32) __asm__("FUN_0026ee50");
s32 GetWaterLevelNoWaves(f32, f32, f32, f32*) __asm__("FUN_0026f108");
void Camera2Fn_00292b48(void*) __asm__("FUN_00292b48");
void DestroyRwMatrix(void*) __asm__("FUN_002c04c8");
void Camera2Fn_002fa628(void*, u32) __asm__("FUN_002fa628");
void Camera2Fn_002fa668(void*, u32) __asm__("FUN_002fa668");
void CColSphere_Set(f32, void*, void*, s32, s32) __asm__("FUN_0031a1e0");
void Camera2Fn_0031f3b0(void*, s32) __asm__("FUN_0031f3b0");
s32 Camera2Fn_0031f3b8(void*) __asm__("FUN_0031f3b8");
void Camera2Fn_0031f3c0(void*, s32) __asm__("FUN_0031f3c0");
void Camera2Fn_003659a8(s16, u32) __asm__("FUN_003659a8");
void Camera2Fn_003659d0(s16, u32, u32) __asm__("FUN_003659d0");
void Camera2Fn_003659f8(s16, u32, u32) __asm__("FUN_003659f8");
void Camera2Fn_00365a20(s16, u8) __asm__("FUN_00365a20");
void Camera2Fn_00365a60(s16, f32) __asm__("FUN_00365a60");
void Camera2Fn_00365b18(s16, u16, u16) __asm__("FUN_00365b18");
f32 NormaliseAngle(f32) __asm__("FUN_00369178");
void CEntity_RegisterReference(CEntity*, CEntity**) __asm__("FUN_0036d480");
void CleanUpOldReference(CEntity*, CEntity**) __asm__("FUN_0036d4f8");
s32 Camera2Fn_00377560(void*, s32, void*) __asm__("FUN_00377560");
void Camera2Fn_003775d0(void*) __asm__("FUN_003775d0");
s32 Camera2Fn_00377938(void*, s32, u32) __asm__("FUN_00377938");
void Camera2Fn_0037c9c8(void*, s16) __asm__("FUN_0037c9c8");
void Camera2Fn_0037dda0(void*, void*, s16, s16, s32) __asm__("FUN_0037dda0");
s32 Camera2Fn_0037e210(void*, s32) __asm__("FUN_0037e210");
void InitPlaceableBase(CCamera* camera) __asm__("FUN_003a6070");
void CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
s32 GetVehicleAppearance(void) __asm__("FUN_003e6938");
s32 CAutomobile_CanPedOpenLocks(CVehicle*, CPed*) __asm__("FUN_003e9930");
u32 GetRandomNumber(void) __asm__("FUN_00408058");
f32 RandFloat01(void) __asm__("FUN_004080b8");
s32 Camera2Fn_00443bc8(u32, s32) __asm__("FUN_00443bc8");
f32 GameCos(f32) __asm__("FUN_0044a0e0");
f32 GameSin(f32) __asm__("FUN_0044a2d0");
f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
void ZeroMemory(void*, s32, s32) __asm__("FUN_0045cfb8");
void CHud_Alloc(void) __asm__("FUN_00470cf8");
u32* Camera2Fn_00472818(void*, void*) __asm__("FUN_00472818");

void StoreObbeCamState(u8* param_1) __asm__("FUN_00381db8");
f32 GetGroundHeightAtCameraPos(u8* cam, s32 mode) __asm__("FUN_00381818");
void GetObbeCamTargetData(u8* cam, void** outEnt1, void** outEnt2, u32* outPos, u32* outPrevPos,
                  u32* outUp, u32* outRight, u32* outFront, f32* outMoveSpeed, f32* outMoveMag,
                  f32* outTurnSpeed, f32* outTurnMag, s32 p13);
void InitObbeCamNoise(u8* p) __asm__("FUN_00381f08");
void ResetObbeCamNoise(f32* param_1) __asm__("FUN_00382018");
void AdvanceObbeCamNoise(f32 param_1, f32* param_2) __asm__("FUN_003820c0");
void SetObbeCamView(f32, f32, f32, f32, u8*, f32*, f32*) __asm__("FUN_003825a8");
void RandomizeObbeCamFixedParams(u8* param_1) __asm__("FUN_00382e30");
void ResetObbeCamFixedData(u8* param_1) __asm__("FUN_00382f08");
void InitObbeCamFixedData(u8* param_1) __asm__("FUN_00382f40");
s32 CheckObbeCam20(u8* cam) __asm__("FUN_00383028");
s32 CheckObbeCam21(u8* cam, s32 flag) __asm__("FUN_00383ca8");
s32 CheckObbeCam22(u8* cam, s32 flag) __asm__("FUN_003846c8");
s32 CheckObbeCam26(u8* cam) __asm__("FUN_00385b10");
s32 CheckObbeCam27(u8* cam) __asm__("FUN_003861d8");
s32 CheckObbeCam28(u8* cam) __asm__("FUN_003868c0");
s32 CheckObbeCamFrame(f32 t, CCam* cam, s32 mode, CVectorPad* camPos, CVectorPad* targetPos,
                      s32 checkLos) __asm__("FUN_00386d10");

} // extern "C"

static inline void SetIgnoredCollisionEntity(CEntity* entity) {
    CWorld_pIgnoreEntity = reinterpret_cast<u32>(entity);
}

#ifdef NON_MATCHING
struct CameraMatrixTemp {
    CMatrix matrix;         // 0x00..0x3F
    void* pAttachedMatrix;  // 0x40
    u32 m_unused44;         // 0x44
    u64 m_nFlags;           // 0x48..0x4F
};

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::CalculateDerivedValues(void) {
    CameraMatrixTemp inverse;
    inverse.pAttachedMatrix = NULL;
    inverse.m_unused44 = 0;
    inverse.m_nFlags = 0;
    Camera2Fn_00472818(&m_matrix, &inverse);

    CameraMatrixTemp result;
    result.matrix = inverse.matrix;
    result.pAttachedMatrix = inverse.pAttachedMatrix;
    result.m_unused44 = inverse.m_unused44;
    result.m_nFlags = inverse.m_nFlags;
    if ((inverse.m_nFlags & 1) && inverse.pAttachedMatrix != NULL) {
        DestroyRwMatrix(inverse.pAttachedMatrix);
        result.pAttachedMatrix = NULL;
    }
    m_cameraMatrix = result.matrix;

    if (m_pCameraMatrixRw != NULL) {
        CMatrix* attached = m_pCameraMatrixRw;
        attached->right.x = m_cameraMatrix.right.x;
        attached->right.y = m_cameraMatrix.right.y;
        attached->right.z = m_cameraMatrix.right.z;
        attached->up.x = m_cameraMatrix.up.x;
        attached->up.y = m_cameraMatrix.up.y;
        attached->up.z = m_cameraMatrix.up.z;
        attached->at.x = m_cameraMatrix.at.x;
        attached->at.y = m_cameraMatrix.at.y;
        attached->at.z = m_cameraMatrix.at.z;
        attached->pos.x = m_cameraMatrix.pos.x;
        attached->pos.y = m_cameraMatrix.pos.y;
        attached->pos.z = m_cameraMatrix.pos.z;
    }
    if ((result.m_nFlags & 1) && result.pAttachedMatrix != NULL) {
        DestroyRwMatrix(result.pAttachedMatrix);
    }

    const f32 matrixPad = m_cameraMatrix.right.pad;
    f32 halfFov = CDraw_ms_fFOV * 0.008726389f;
    f32 c = GameCos(halfFov);
    f32 s = GameSin(halfFov);
    m_vecFrustumNormals[0].x = c;
    m_vecFrustumNormals[0].y = -s;
    m_vecFrustumNormals[0].z = 0.0f;
    m_vecFrustumNormals[0].pad = matrixPad;
    m_vecFrustumNormals[1].x = -c;
    m_vecFrustumNormals[1].y = -s;
    m_vecFrustumNormals[1].z = 0.0f;
    m_vecFrustumNormals[1].pad = matrixPad;

    c = GameCos(halfFov * 0.7f);
    s = GameSin(halfFov * 0.7f);
    m_vecFrustumNormals[2].x = 0.0f;
    m_vecFrustumNormals[2].y = -s;
    m_vecFrustumNormals[2].z = -c;
    m_vecFrustumNormals[2].pad = matrixPad;
    m_vecFrustumNormals[3].x = 0.0f;
    m_vecFrustumNormals[3].y = -s;
    m_vecFrustumNormals[3].z = c;
    m_vecFrustumNormals[3].pad = matrixPad;

    if (m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f) {
        m_matrix.up.x = 0.0001f;
    } else if (m_matrix.up.x == 0.0f && m_matrix.up.y == 0.0f) {
        Orientation = 0.0f;
    } else {
        Orientation = CVectorAtan2(m_matrix.up.y, m_matrix.up.x);
    }

    CamFrontXNorm = m_matrix.up.x;
    CamFrontYNorm = m_matrix.up.y;
    f32 len = sqrtf_ps2(CamFrontXNorm * CamFrontXNorm + CamFrontYNorm * CamFrontYNorm);
    if (len == 0.0f) {
        CamFrontXNorm = 1.0f;
    } else {
        CamFrontXNorm = m_matrix.up.x / len;
        CamFrontYNorm = m_matrix.up.y / len;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037b2c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::ProcessFade(void) {
    if (m_bFading == 0) {
        m_bFadeActive = 0;
        return;
    }
    f32 targetFade;
    bool reachedTarget;
    if (m_iFadingDirection == 1) { // FADE_IN
        if (m_fTimeToFadeOut == 0.0f) {
            m_fFLOATingFade = 0.0f;
        } else {
            m_fFLOATingFade -= (ms_fTimeStep * 0.02f * 255.0f) / m_fTimeToFadeOut;
            CStreaming_LoadAllRequestedModels(1);
        }
        targetFade = 0.0f;
        reachedTarget = (m_fFLOATingFade <= 0.0f);
    } else {
        if (m_iFadingDirection != 0) {
            gCamera2_0048748F = (u8)(s32)m_fFLOATingFade;
            return;
        }
        if (m_fTimeToFadeOut == 0.0f) {
            m_fFLOATingFade = 255.0f;
        } else {
            m_fFLOATingFade += (ms_fTimeStep * 0.02f * 255.0f) / m_fTimeToFadeOut;
        }
        targetFade = 255.0f;
        reachedTarget = (255.0f <= m_fFLOATingFade);
    }
    if (reachedTarget) {
        m_fFLOATingFade = targetFade;
        m_bFading = 0;
    }
    gCamera2_0048748F = (u8)(s32)m_fFLOATingFade;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037b620);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::ProcessMusicFade(void) {
    if (m_bMusicFading == 0) {
        if (m_bMusicFadeFinished == 0) {
            return;
        }
        m_bIgnoreFadingStuffForMusic = 1;
        m_bMusicFadeFinished = 0;
        Camera2Fn_002fa628(DMAudio, 0x7F);
        Camera2Fn_002fa668(DMAudio, 0x7F);
        return;
    }
    f32 targetFade;
    bool reachedTarget;
    f32 fadeValue;
    if (m_iMusicFadingDirection == 1) { // FADE_IN
        if (m_fTimeToFadeMusic == 0.0f) {
            m_fFLOATingFadeMusic = 0.0f;
        } else {
            m_fFLOATingFadeMusic -= (ms_fTimeStep * 0.02f * 255.0f) / m_fTimeToFadeMusic;
        }
        targetFade = 0.0f;
        reachedTarget = (m_fFLOATingFadeMusic <= 0.0f);
    } else {
        if (m_iFadingDirection != 0) {
            fadeValue = m_fFLOATingFadeMusic;
            goto apply_volume;
        }
        if (m_fTimeToFadeMusic == 0.0f) {
            m_fFLOATingFadeMusic = 255.0f;
        } else {
            m_fFLOATingFadeMusic += (ms_fTimeStep * 0.02f * 255.0f) / m_fTimeToFadeMusic;
        }
        targetFade = 255.0f;
        reachedTarget = (255.0f <= m_fFLOATingFadeMusic);
    }
    if (reachedTarget) {
        m_fFLOATingFadeMusic = targetFade;
        m_bMusicFading = 0;
    }
    fadeValue = m_fFLOATingFadeMusic;
apply_volume:
    u32 volume = (u32)(s32)(127.0f - fadeValue * 0.49803925f) & 0xFF;
    Camera2Fn_002fa628(DMAudio, volume);
    Camera2Fn_002fa668(DMAudio, volume);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037b778);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::ProcessObbeCinemaCameraCar(void) {
    s32 tries = 0;
    if (gCamera2_00488F78 == 0) {
        gCamera2_00488F70 = 1;
        gCamera2_00488F94 = -1;
    } else {
        if (Camera2Fn_00377938(this, gCamera2_00488EC8[gCamera2_00488F94], gCamera2_00488F98) == 0) {
            m_iModeObbeCamIsInForCar = gCamera2_00488F94;
            gCamera2_00488F78 = 1;
            return;
        }
    }
    while (true) {
        gCamera2_00488F94 = (gCamera2_00488F94 + 1) % 14;
        if (Camera2Fn_0037e210(this, gCamera2_00488EC8[gCamera2_00488F94]) != 0 || tries > 14) {
            break;
        }
        tries++;
    }
    gCamera2_00488F98 = m_snTimeInMilliseconds;
    if (tries > 13) {
        gCamera2_00488F94 = 14;
        Camera2Fn_0037e210(this, gCamera2_00488EC8[14]);
    }
    m_iModeObbeCamIsInForCar = gCamera2_00488F94;
    gCamera2_00488F78 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037b938);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::ProcessObbeCinemaCameraBoat(void) {
    s32 tries = 0;
    if (gCamera2_00488F78 == 0) {
        gCamera2_00488F70 = 1;
        gCamera2_00488F9C = -1;
    } else {
        if (Camera2Fn_00377938(this, gCamera2_00488F08[gCamera2_00488F9C], gCamera2_00488FA0) == 0) {
            m_iModeObbeCamIsInForCar = gCamera2_00488F9C;
            gCamera2_00488F78 = 1;
            return;
        }
    }
    while (true) {
        gCamera2_00488F9C = (gCamera2_00488F9C + 1) % 10;
        if (Camera2Fn_0037e210(this, gCamera2_00488F08[gCamera2_00488F9C]) != 0 || tries > 10) {
            break;
        }
        tries++;
    }
    gCamera2_00488FA0 = m_snTimeInMilliseconds;
    if (tries > 9) {
        gCamera2_00488F9C = 10;
        Camera2Fn_0037e210(this, gCamera2_00488F08[10]);
    }
    m_iModeObbeCamIsInForCar = gCamera2_00488F9C;
    gCamera2_00488F78 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037bab8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::ProcessObbeCinemaCameraHeli(void) {
    s32 tries = 0;
    if (gCamera2_00488F78 == 0) {
        gCamera2_00488F70 = 1;
        gCamera2_00488FA4 = -1;
    } else {
        if (Camera2Fn_00377938(this, gCamera2_00488F38[gCamera2_00488FA4], gCamera2_00488FA8) == 0) {
            m_iModeObbeCamIsInForCar = gCamera2_00488FA4;
            gCamera2_00488F78 = 1;
            return;
        }
    }
    gCamera2_00488FA4++;
    if (gCamera2_00488FA4 > 6) {
        gCamera2_00488FA4 = 0;
    }
    while (true) {
        if (Camera2Fn_0037e210(this, gCamera2_00488F38[gCamera2_00488FA4]) != 0 || tries > 7) {
            break;
        }
        gCamera2_00488FA4++;
        if (gCamera2_00488FA4 > 6) {
            gCamera2_00488FA4 = 0;
        }
        tries++;
    }
    if (tries < 7) {
        gCamera2_00488FA8 = m_snTimeInMilliseconds;
    } else {
        gCamera2_00488FA4 = 7;
        if (Cams[ActiveCam].Mode != CCam::MODE_CAM_ON_A_STRING) {
            Camera2Fn_0037e210(this, 0x1D);
            gCamera2_00488FA8 = m_snTimeInMilliseconds;
        }
    }
    m_iModeObbeCamIsInForCar = gCamera2_00488FA4;
    gCamera2_00488F78 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037bc38);
#endif

#ifdef NON_MATCHING
void CCamera::ProcessObbeCinemaCameraPed(void) {
    if (gCamera2_00488F78 == 0) {
        gCamera2_00488FAC = -1;
    } else {
        if (IsItTimeForNewcam(gCamera2_00488F58[gCamera2_00488FAC], gCamera2_00488FB0) == 0) {
            gCamera2_00488F78 = 1;
            return;
        }
    }
    do {
        gCamera2_00488FAC = (gCamera2_00488FAC + 1) % 5;
    } while (Camera2Fn_0037e210(this, gCamera2_00488F58[gCamera2_00488FAC]) == 0);
    gCamera2_00488FB0 = m_snTimeInMilliseconds;
    gCamera2_00488F78 = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037bdc0);
#endif

#ifdef NON_MATCHING
void CCamera::ProcessWideScreenOn(void) {
    m_fWideScreenReductionAmount = 0.0f;
    if (m_bWantsToSwitchWidescreenOff == 0) {
        return;
    }
    m_bWantsToSwitchWidescreenOff = 0;
    m_WideScreenOn = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037bef0);
#endif

#ifdef NON_MATCHING
void CCamera::RenderMotionBlur(void) {
    Camera2Fn_001ace40(&m_Blur, m_pRwCamera);
}
#else
extern "C" {
extern "C" {
    void Camera2Fn_0037bf10(u8* cam) __asm__("FUN_0037bf10");
    void Camera2Fn_0037c2a0(u8* cam, f32* vec) __asm__("FUN_0037c2a0");
    void Camera2Fn_0037c3a8(u8* cam, f32* v1, f32* v2) __asm__("FUN_0037c3a8");
    void Camera2Fn_0037c3f8(u8* cam, u8 r, u8 g, u8 b) __asm__("FUN_0037c3f8");
    void Camera2Fn_0037c478(f32 val, u8* cam) __asm__("FUN_0037c478");
    void Camera2Fn_0037c488(u8* cam, s16 mode) __asm__("FUN_0037c488");
    s32 Camera2Fn_0037c568(u8* cam) __asm__("FUN_0037c568");
    void Camera2Fn_0037c5b0(f32 p1, f32 p2, u8* cam, u32 p4) __asm__("FUN_0037c5b0");
    void Camera2Fn_0037c6d0(u8* cam, void* p2) __asm__("FUN_0037c6d0");
    void Camera2Fn_0037c7b8(u8* cam) __asm__("FUN_0037c7b8");
    void Camera2Fn_0037c800(u8* cam) __asm__("FUN_0037c800");
    void Camera2Fn_0037dea8(u8* cam, f32* vec, s16 switchType, s32 p4) __asm__("FUN_0037dea8");
    s32 IsCameraUnderwater(void) __asm__("FUN_0037e198");
    void Camera2Fn_00381478(u8* cam, f32* vec) __asm__("FUN_00381478");
    f32 GetObbeCamHeightAboveGround(u8* cam) __asm__("FUN_00381ab0");
    s32 ClearObbeCamStateA(void) __asm__("FUN_00385aa0");
    s32 ClearObbeCamStateB(void) __asm__("FUN_00385ab0");
    void Camera2Fn_00387020(void) __asm__("FUN_00387020");
    s32 Camera2Fn_00387040(u8* L) __asm__("FUN_00387040");
    s32 Camera2Fn_00387090(u8* L) __asm__("FUN_00387090");
    s32 Camera2Fn_003870e0(u8* L) __asm__("FUN_003870e0");
    s32 ScriptSetZoneFlag(u8* L) __asm__("FUN_00387130");
    s32 ScriptSetZoneParams(u8* L) __asm__("FUN_003871d8");
    s32 ScriptSetZoneFloatParam(u8* L) __asm__("FUN_00387228");
}

void Camera2Fn_0037bf10(u8* cam) {
    Camera2Fn_001ace40(cam + 0xBD8, *(void**)(cam + 0x7F4));
}
} // extern "C"
#endif

#ifdef NON_MATCHING
void CCamera::Restore(void) {
    m_bLookingAtVector = 0;
    m_bUseNearClipScript = 0;
    m_fPositionAlongSpline = 0.0f;
    m_bStartingSpline = 0;
    m_bScriptParametersSetForInterPol = 0;
    WhoIsInControlOfTheCamera = 0; // CAMCONTROL_GAME
    m_iTypeOfSwitch = 1; // INTERPOLATION
    m_iModeObbeCamIsInForCar = 0x1E; // OBBE_INVALID
    m_bLookingAtPlayer = 1;

    if (FindPlayerVehicle() == NULL) {
        m_iModeToGoTo = CCam::MODE_FOLLOWPED;
        m_pTargetEntity = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed;
    } else {
        m_iModeToGoTo = CCam::MODE_CAM_ON_A_STRING;
        m_pTargetEntity = FindPlayerVehicle();
    }

    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3D) { // PED_ENTER_CAR
        m_iModeToGoTo = CCam::MODE_CAM_ON_A_STRING;
        m_pTargetEntity = CPed_GetSeekTarget(D_004E4910_PlayerInfo[PlayerInFocus].m_pPed);
    }
    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3B || // PED_CARJACK
        D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x38) { // PED_OPEN_DOOR
        m_iModeToGoTo = CCam::MODE_CAM_ON_A_STRING;
        m_pTargetEntity = CPed_GetSeekTarget(D_004E4910_PlayerInfo[PlayerInFocus].m_pPed);
    }
    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3F) { // PED_EXIT_CAR
        m_iModeToGoTo = CCam::MODE_FOLLOWPED;
        m_pTargetEntity = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed;
    }

    m_fAvoidTheGeometryProbsTimer = 0.0f;
    m_bCameraJustRestored = 1;
    m_bEnable1rstPersonCamCntrlsScript = 0;
    m_bAllow1rstPersonWeaponsCamera = 0;
    m_bUseScriptZoomValuePed = 0;
    m_bUseScriptZoomValueCar = 0;
    m_bStartInterScript = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037bf30);
#endif

#ifdef NON_MATCHING
void CCamera::RestoreWithJumpCut(void) {
    m_bLookingAtVector = 0;
    WhoIsInControlOfTheCamera = 0; // CAMCONTROL_GAME
    m_fPositionAlongSpline = 0.0f;
    m_bStartingSpline = 0;
    m_bUseNearClipScript = 0;
    m_bScriptParametersSetForInterPol = 0;
    m_bEnable1rstPersonCamCntrlsScript = 0;
    m_bAllow1rstPersonWeaponsCamera = 0;
    m_iTypeOfSwitch = 2; // JUMP_CUT
    m_iModeObbeCamIsInForCar = 0x1E; // OBBE_INVALID
    m_bCameraJustRestored = 1;
    m_bRestoreByJumpCut = 1;
    m_bLookingAtPlayer = 1;

    if (FindPlayerVehicle() == NULL) {
        m_iModeToGoTo = CCam::MODE_FOLLOWPED;
        m_pTargetEntity = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed;
    } else {
        m_iModeToGoTo = CCam::MODE_CAM_ON_A_STRING;
        m_pTargetEntity = FindPlayerVehicle();
    }

    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3D) { // PED_ENTER_CAR
        m_iModeToGoTo = CCam::MODE_CAM_ON_A_STRING;
        m_pTargetEntity = CPed_GetSeekTarget(D_004E4910_PlayerInfo[PlayerInFocus].m_pPed);
    }
    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3B || // PED_CARJACK
        D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x38) { // PED_OPEN_DOOR
        m_iModeToGoTo = CCam::MODE_CAM_ON_A_STRING;
        m_pTargetEntity = CPed_GetSeekTarget(D_004E4910_PlayerInfo[PlayerInFocus].m_pPed);
    }
    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3F) { // PED_EXIT_CAR
        m_iModeToGoTo = CCam::MODE_FOLLOWPED;
        m_pTargetEntity = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed;
    }
    m_bUseScriptZoomValueCar = 0;
    m_bUseScriptZoomValuePed = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c0e8);
#endif

#ifdef NON_MATCHING
void CCamera::SetTargetPosition(const CVectorPad& pos) {
    CopyVec4(m_vecUnk830, pos);
}
#else
extern "C" {
void Camera2Fn_0037c2a0(u8* cam, f32* vec) {
    f32* dst = (f32*)(cam + 0x830);
    dst[0] = vec[0];
    dst[1] = vec[1];
    dst[2] = vec[2];
    dst[3] = vec[3];
}
} // extern "C"
#endif

#ifdef NON_MATCHING
void CCamera::SetCameraDirectlyInFrontForFollowPed_CamOnAString(void) {
    m_bCamDirectlyInFront = 1;
    CPed* player = FindPlayerPed();
    if (player != NULL) {
        f32 angle = CVectorAtan2(player->GetForward().y, player->GetForward().x);
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        m_PedOrientForBehindOrInFront = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c2c8);
#endif

#ifdef NON_MATCHING
void CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString(void) {
    m_bCamDirectlyBehind = 1;
    CPed* player = FindPlayerPed();
    if (player != NULL) {
        f32 angle = CVectorAtan2(player->GetForward().y, player->GetForward().x);
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        m_PedOrientForBehindOrInFront = angle;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c338);
#endif

#ifdef NON_MATCHING
void CCamera::SetCamPositionForFixedMode(const CVectorPad& pos, const CVectorPad& up) {
    CopyVec4(m_vecFixedModeSource, pos);
    CopyVec4(m_vecFixedModeUpOffSet, up);
    m_bGarageFixedCamPositionSet = 0;
}
#else
extern "C" {
void Camera2Fn_0037c3a8(u8* cam, f32* v1, f32* v2) {
    f32* p1 = (f32*)(cam + 0x990);
    f32* p2 = (f32*)(cam + 0x9A0);
    p1[0] = v1[0];
    p1[1] = v1[1];
    p1[2] = v1[2];
    p1[3] = v1[3];
    p2[0] = v2[0];
    p2[1] = v2[1];
    p2[2] = v2[2];
    p2[3] = v2[3];
    *(u32*)(cam + 0xAF8) = 0;
}
} // extern "C"
#endif

#ifdef NON_MATCHING
void CCamera::SetFadeColour(u8 r, u8 g, u8 b) {
    if (!m_bFading && (f32)gCamera2_0048748F != 255.0f) {
        m_bFadeToBlack = 0;
        if (r == 2 && g == 2 && b == 2) {
            m_bFadeToBlack = 1;
        }
        gCamera2_0048748C = r;
        gCamera2_0048748D = g;
        gCamera2_0048748E = b;
    }
}

void CCamera::SetNearClipScript(f32 nearClip) {
    m_fNearClipScript = nearClip;
    m_bUseNearClipScript = 1;
}

void CCamera::SetNewPlayerWeaponMode(s16 mode) {
    if (CWeapon_bPhotographHasBeenTaken != 1) {
        m_PlayerWeaponMode_Mode = mode;
        if (!m_bPlayerIsInGarage &&
            Cams[ActiveCam].Mode != CCam::MODE_FIXED &&
            (mode == CCam::MODE_SNIPER || mode == CCam::MODE_ROCKETLAUNCHER ||
             mode == CCam::MODE_CAMERA || mode == 0x2F || mode == CCam::MODE_M16_1STPERSON)) {
            CPed* player = FindPlayerPed();
            if (player == NULL || !player->m_bForceFreeAim) {
                if (TheHud == NULL) {
                    CHud_Alloc();
                }
                TheHud->m_nUnk2C24 = 2;
            }
        }
    }
}
#else
extern "C" {

void Camera2Fn_0037c3f8(u8* cam, u8 r, u8 g, u8 b) {
    if (*(u8*)(cam + 0xAF0) == 0 && (f32)gCamera2_0048748F != 255.0f) {
        *(u32*)(cam + 0x7CC) = 0;
        if (r == 2 && g == 2 && b == 2) {
            *(u32*)(cam + 0x7CC) = 1;
        }
        gCamera2_0048748C = r;
        gCamera2_0048748D = g;
        gCamera2_0048748E = b;
    }
}

void Camera2Fn_0037c478(f32 val, u8* cam) {
    *(f32*)(cam + 0x928) = val;
    *(u32*)(cam + 0x894) = 1;
}

void Camera2Fn_0037c488(u8* cam, s16 mode) {
    s32 m = (s32)mode;
    if (CWeapon_bPhotographHasBeenTaken != 1) {
        *(s16*)(cam + 0x7F0) = mode;
        if (*(s32*)(cam + 0x874) == 0 &&
            *(s16*)((u32)cam[0x50] * 0x270 + cam + 0x70) != 0xF &&
            ((u32)(m - 7) < 2 || m == 0x2E || m == 0x2F || m == 0x22)) {
            void* ped = Camera2Fn_0024a430();
            if (ped == NULL || (*(u64*)((u8*)Camera2Fn_0024a430() + 0xCC8) & 0x20000000000000ULL) == 0) {
                if (gCamera2_0048F374 == NULL) {
                    CHud_Alloc();
                }
                *(u32*)(gCamera2_0048F374 + 0x2C24) = 2;
            }
        }
    }
}
} // extern "C"
#endif

#ifdef NON_MATCHING
bool CCamera::Using1stPersonWeaponMode(void) {
    s16 mode = m_PlayerWeaponMode_Mode;
    return mode == CCam::MODE_SNIPER ||
           mode == CCam::MODE_M16_1STPERSON ||
           mode == CCam::MODE_ROCKETLAUNCHER ||
           mode == CCam::MODE_HELICANNON_1STPERSON ||
           mode == 0x2F ||
           mode == CCam::MODE_CAMERA;
}

void CCamera::SetParametersForScriptInterpolation(f32 stopMovingPercent, f32 catchUpPercent, u32 time) {
    m_fScriptTimeForInterPolation = time;
    m_bScriptParametersSetForInterPol = 1;
    m_fScriptPercentageInterToStopMoving = stopMovingPercent * 0.01f;
    m_fScriptPercentageInterToCatchUp = catchUpPercent * 0.01f;
}
#else
extern "C" {

s32 Camera2Fn_0037c568(u8* cam) {
    s16 mode = *(s16*)(cam + 0x7F0);
    if (mode == 7 || mode == 0x22 || mode == 8 || mode == 0x2D || mode == 0x2F || mode == 0x2E) {
        return 1;
    }
    return 0;
}

void Camera2Fn_0037c5b0(f32 p1, f32 p2, u8* cam, u32 p4) {
    *(u32*)(cam + 0xBC4) = p4;
    *(u32*)(cam + 0xB00) = 1;
    *(f32*)(cam + 0xBBC) = p1 * 0.01f;
    *(f32*)(cam + 0xBC0) = p2 * 0.01f;
}
__asm__("nop\n");

} // extern "C"
#endif

extern "C" {

#ifdef NON_MATCHING
} // extern "C"

void CCamera::SetPercentAlongCutScene(f32 percent) {
    if (Cams[ActiveCam].Mode == CCam::MODE_FLYBY) {
        Cams[ActiveCam].m_fTimeElapsedFloat =
            percent * (f32)Cams[ActiveCam].m_uiFinishTime * 0.01f;
        return;
    }
    CCam& otherCam = Cams[(ActiveCam + 1) & 1];
    if (otherCam.Mode == CCam::MODE_FLYBY) {
        otherCam.m_fTimeElapsedFloat =
            percent * (f32)otherCam.m_uiFinishTime * 0.01f;
    }
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c5e0);
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::SetRwCamera(void* pRwCamera) {
    m_pRwCamera = pRwCamera;
    CMatrix* frameMat = (CMatrix*)Camera2Fn_0018f3f0(pRwCamera);
    if (m_placeable.m_pMatrix != NULL && m_placeable.m_bOwnsMatrix) {
        DestroyRwMatrix(m_placeable.m_pMatrix);
    }
    m_placeable.m_pMatrix = frameMat;
    m_placeable.m_bOwnsMatrix = 0;

    m_placeable.m_matrix.right.x = frameMat->right.x;
    m_placeable.m_matrix.right.y = frameMat->right.y;
    m_placeable.m_matrix.right.z = frameMat->right.z;

    m_placeable.m_matrix.up.x = frameMat->up.x;
    m_placeable.m_matrix.up.y = frameMat->up.y;
    m_placeable.m_matrix.up.z = frameMat->up.z;

    m_placeable.m_matrix.at.x = frameMat->at.x;
    m_placeable.m_matrix.at.y = frameMat->at.y;
    m_placeable.m_matrix.at.z = frameMat->at.z;

    m_placeable.m_matrix.pos.x = frameMat->pos.x;
    m_placeable.m_matrix.pos.y = frameMat->pos.y;
    m_placeable.m_matrix.pos.z = frameMat->pos.z;

    Camera2Fn_001ad5c8(&m_Blur, m_pRwCamera);
}

void CCamera::SetWideScreenOn() {
    m_WideScreenOn = 1;
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    Camera2Fn_0031f3b0(gCamera2_0048F374, 0);
}

void CCamera::SetWideScreenOff() {
    m_bWantsToSwitchWidescreenOff = (m_WideScreenOn == 1) ? 1 : 0;
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    Camera2Fn_0031f3b0(gCamera2_0048F374, 1);
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    u8* hud = gCamera2_0048F374;
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    s32 val = Camera2Fn_0031f3b8(gCamera2_0048F374);
    Camera2Fn_0031f3c0(hud, val);
}

extern "C" {
#else
void Camera2Fn_0037c6d0(u8* cam, void* p2) {
    *(void**)(cam + 0x7F4) = p2;
    CPlaceable* m = (CPlaceable*)(cam + 0xB10);
    f32* mat = (f32*)Camera2Fn_0018f3f0(p2);
    if (m->m_pMatrix != NULL) {
        if (m->m_bOwnsMatrix) {
            DestroyRwMatrix(m->m_pMatrix);
        }
    }
    m->m_pMatrix = (CMatrix*)mat;
    m->m_bOwnsMatrix = 0;
    f32* dst = (f32*)m;
    dst[0] = mat[0];
    dst[1] = mat[1];
    dst[2] = mat[2];
    dst[4] = mat[4];
    dst[5] = mat[5];
    dst[6] = mat[6];
    dst[8] = mat[8];
    dst[9] = mat[9];
    dst[10] = mat[10];
    dst[12] = mat[12];
    dst[13] = mat[13];
    dst[14] = mat[14];
    Camera2Fn_001ad5c8(cam + 0xBD8, *(void**)(cam + 0x7F4));
}
__asm__(".balign 8\n");

void Camera2Fn_0037c7b8(u8* cam) {
    *(u32*)(cam + 0x844) = 1;
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    Camera2Fn_0031f3b0(gCamera2_0048F374, 0);
}

void Camera2Fn_0037c800(u8* cam) {
    if (*(s32*)(cam + 0x844) == 1) {
        *(u32*)(cam + 0x8BC) = 1;
    } else {
        *(u32*)(cam + 0x8BC) = 0;
    }
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    Camera2Fn_0031f3b0(gCamera2_0048F374, 1);
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    u8* ptr = gCamera2_0048F374;
    if (gCamera2_0048F374 == NULL) {
        CHud_Alloc();
    }
    s32 val = Camera2Fn_0031f3b8(gCamera2_0048F374);
    Camera2Fn_0031f3c0(ptr, val);
}
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::SetZoomValueFollowPedScript(s16 dist) {
    switch (dist) {
    case 0:
        m_fPedZoomValueScript = 0.0f;
        break;
    case 1:
        m_fPedZoomValueScript = 2.5f;
        break;
    case 2:
        m_fPedZoomValueScript = 3.5f;
        break;
    default:
        break;
    }
    m_bUseScriptZoomValuePed = 1;
}

extern "C" {
#else
void Camera2Fn_0037c898(u8*, s16) __asm__("FUN_0037c898");
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c898);
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::SetZoomValueCamStringScript(s16 dist) {
    CEntity* target = Cams[ActiveCam].CamTargetEntity;
    if (!target->IsVehicle()) {
        SetZoomValueFollowPedScript(dist);
        return;
    }
    s32 appearance = static_cast<CVehicle*>(target)->GetVehicleAppearance();
    s32 vehArrPos = 0;
    GetArrPosForVehicleType(appearance, &vehArrPos);
    f32* zoomValues = NULL;
    switch (dist) {
    case 0:
        zoomValues = gCamera2_004B9288;
        break;
    case 1:
        zoomValues = gCamera2_004B92A0;
        break;
    case 2:
        zoomValues = gCamera2_004B92B8;
        break;
    default:
        break;
    }
    if (zoomValues != NULL) {
        m_fCarZoomValueScript = zoomValues[vehArrPos];
    }
    m_bUseScriptZoomValueCar = 1;
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c8e8);
#endif

#ifdef NON_MATCHING
} // extern "C"

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
void CCamera::StartTransition(s16 newMode) {
    s16 oldMode = Cams[ActiveCam].Mode;

    m_fFractionInterToStopMoving = 0.25f;
    m_fFractionInterToStopCatchUp = 0.75f;
    m_bUseTransitionBeta = 0;

    if ((u16)(Cams[ActiveCam].Mode - CCam::MODE_SNIPER) < 2 ||
        Cams[ActiveCam].Mode == CCam::MODE_M16_1STPERSON ||
        Cams[ActiveCam].Mode == CCam::MODE_SNIPER_RUNABOUT ||
        Cams[ActiveCam].Mode == CCam::MODE_ROCKETLAUNCHER_RUNABOUT ||
        Cams[ActiveCam].Mode == CCam::MODE_M16_1STPERSON_RUNABOUT ||
        Cams[ActiveCam].Mode == CCam::MODE_FIGHT_CAM_RUNABOUT ||
        Cams[ActiveCam].Mode == CCam::MODE_HELICANNON_1STPERSON ||
        Cams[ActiveCam].Mode == CCam::MODE_CAMERA ||
        Cams[ActiveCam].Mode == 0x2F ||
        Cams[ActiveCam].Mode == CCam::MODE_1STPERSON_RUNABOUT) {
        CEntity* target = static_cast<CEntity*>(m_pTargetEntity);
        if (target->IsPed()) {
            f32 angle = CVectorAtan2(Cams[ActiveCam].Front.y, Cams[ActiveCam].Front.x);
            if (angle < 0.0f) {
                angle += 6.2831855f;
            }
            f32 rot = angle - 1.5707964f;
            CPed* ped = static_cast<CPed*>(target);
            ped->m_fRotationCur = rot;
            ped->m_fRotationDest = rot;
        }
    }

    CopyVec4(Cams[ActiveCam].m_cvecCamFixedModeVector, m_vecFixedModeVector);
    if (Cams[ActiveCam].CamTargetEntity != NULL) {
        Cams[ActiveCam].CamTargetEntity->CleanUpOldReference(&Cams[ActiveCam].CamTargetEntity);
    }
    Cams[ActiveCam].CamTargetEntity = static_cast<CEntity*>(m_pTargetEntity);
    if (Cams[ActiveCam].CamTargetEntity != NULL) {
        Cams[ActiveCam].CamTargetEntity->RegisterReference(&Cams[ActiveCam].CamTargetEntity);
    }
    CopyVec4(Cams[ActiveCam].m_cvecCamFixedModeSource, m_vecFixedModeSource);
    CopyVec4(Cams[ActiveCam].m_cvecCamFixedModeUpOffSet, m_vecFixedModeUpOffSet);
    Cams[ActiveCam].m_bCamLookingAtVector = m_bLookingAtVector;

    switch (newMode) {
    case CCam::MODE_BEHINDCAR:
    case CCam::MODE_BEHINDBOAT:
        Cams[ActiveCam].BetaSpeed = 0.0f;
        break;

    case CCam::MODE_FOLLOWPED: {
        f32 betaOffset = 0.9599311f;
        if (m_bJustCameOutOfGarage != 0) {
            f32 angle = CVectorAtan2(Cams[ActiveCam].Front.y, Cams[ActiveCam].Front.x);
            if (angle < 0.0f) {
                angle += 6.2831855f;
            }
            Cams[ActiveCam].Beta = angle + 3.1415927f;
            Cams[ActiveCam].m_fTransitionBeta = 0.0f;
        }
        if (m_bTargetJustCameOffTrain != 0) {
            m_bCamDirectlyBehind = 1;
        }
        if (Cams[ActiveCam].Mode == CCam::MODE_CAM_ON_A_STRING) {
            m_bUseTransitionBeta = 1;
            f32 camBeta = CVectorAtan2(Cams[ActiveCam].Front.y, Cams[ActiveCam].Front.x);
            if (camBeta < 0.0f) {
                camBeta += 6.2831855f;
            }
            f32 delta = CGeneral::LimitRadianAngle(0.0f);
            if (delta < 0.0f) {
                delta = -delta;
            }
            if (delta > 1.5707964f) {
                Cams[ActiveCam].m_fTransitionBeta = camBeta + betaOffset;
            } else {
                Cams[ActiveCam].m_fTransitionBeta = camBeta + 3.1415927f + betaOffset;
            }
        }
        break;
    }

    case CCam::MODE_SNIPER:
    case CCam::MODE_ROCKETLAUNCHER:
    case CCam::MODE_M16_1STPERSON:
    case CCam::MODE_SNIPER_RUNABOUT:
    case CCam::MODE_ROCKETLAUNCHER_RUNABOUT:
    case CCam::MODE_1STPERSON_RUNABOUT:
    case CCam::MODE_M16_1STPERSON_RUNABOUT:
    case CCam::MODE_FIGHT_CAM_RUNABOUT:
    case CCam::MODE_HELICANNON_1STPERSON:
    case CCam::MODE_CAMERA:
    case 0x2F: {
        f32 fx, fy;
        CVehicle* playerVehicle = FindPlayerVehicle();
        if (playerVehicle != NULL) {
            const CVectorPad& forward = playerVehicle->GetForward();
            fx = forward.x;
            fy = forward.y;
        } else {
            CPed* playerPed = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed;
            fx = playerPed->m_matrix.up.x;
            fy = playerPed->m_matrix.up.y;
        }
        f32 beta = 0.0f;
        if (fx != 0.0f || fy != 0.0f) {
            beta = CVectorAtan2(fx, fy);
        }
        Cams[ActiveCam].Beta = beta;
        Cams[ActiveCam].Alpha = 0.0f;
        break;
    }

    case CCam::MODE_CAM_ON_A_STRING:
        if (m_bLookingAtPlayer == 1 && m_bJustCameOutOfGarage == 0) {
            m_bUseTransitionBeta = 1;
            f32 angle = CVectorAtan2(Cams[ActiveCam].Front.y, Cams[ActiveCam].Front.x);
            if (angle < 0.0f) {
                angle += 6.2831855f;
            }
            Cams[ActiveCam].m_fTransitionBeta = angle;
        }
        break;

    case CCam::MODE_PED_DEAD_BABY:
        Cams[ActiveCam].Alpha = 0.2617994f;
        break;
    }

    s16 curMode = Cams[ActiveCam].Mode;
    f32 savedBeta = Cams[ActiveCam].Beta;
    if ((curMode == CCam::MODE_FOLLOWPED && newMode == CCam::MODE_CAM_ON_A_STRING) ||
        (curMode == CCam::MODE_CAM_ON_A_STRING && newMode == CCam::MODE_FOLLOWPED)) {
        Cams[ActiveCam].Mode = newMode;
    } else {
        Cams[ActiveCam].Init();
        Cams[ActiveCam].Mode = newMode;
        Cams[ActiveCam].Beta = savedBeta;
    }

    bool switchPedMode = false;
    m_uiTransitionDuration = 1350;
    if (newMode == CCam::MODE_SYPHON && oldMode == CCam::MODE_SYPHON_CRIM_IN_FRONT) {
        m_uiTransitionDuration = 1800;
    } else if (newMode == CCam::MODE_CAM_ON_A_STRING &&
               (oldMode == CCam::MODE_SYPHON_CRIM_IN_FRONT || oldMode == CCam::MODE_FOLLOWPED ||
                oldMode == CCam::MODE_SYPHON || oldMode == CCam::MODE_SPECIAL_FIXED_FOR_SYPHON)) {
        m_fFractionInterToStopMoving = 0.1f;
        m_fFractionInterToStopCatchUp = 0.9f;
        m_uiTransitionDuration = 750;
    } else if (newMode != CCam::MODE_CAM_ON_A_STRING && oldMode == CCam::MODE_SPECIAL_FIXED_FOR_SYPHON) {
        m_fFractionInterToStopMoving = gCamera2_00488FB4;
        m_fFractionInterToStopCatchUp = gCamera2_00488FB8;
        m_uiTransitionDuration = gCamera2_00488FBC;
    } else if (oldMode == CCam::MODE_FIXED) {
        m_fFractionInterToStopMoving = 0.05f;
        m_fFractionInterToStopCatchUp = 0.95f;
    } else if (m_bPlayerWasOnBike != 0 && newMode == CCam::MODE_FOLLOWPED && oldMode == CCam::MODE_CAM_ON_A_STRING) {
        m_uiTransitionDuration = 800;
        m_fFractionInterToStopMoving = 0.02f;
        m_fFractionInterToStopCatchUp = 0.98f;
    } else if ((newMode == CCam::MODE_CAM_ON_A_STRING || newMode == CCam::MODE_BEHINDBOAT) &&
               ((u32)(oldMode - CCam::MODE_SNIPER_RUNABOUT) < 3 ||
                oldMode == CCam::MODE_FIGHT_CAM_RUNABOUT || oldMode == 0x2F ||
                oldMode == CCam::MODE_CAMERA)) {
        m_uiTransitionDuration = 1;
        m_fFractionInterToStopCatchUp = 1.0f;
        m_fFractionInterToStopMoving = 0.0f;
    } else if (newMode == CCam::MODE_SYPHON) {
        switchPedMode = true;
        m_fFractionInterToStopMoving = gCamera2_00488FC0;
        m_fFractionInterToStopCatchUp = gCamera2_00488FC4;
        m_uiTransitionDuration = gCamera2_00488FC8;
    } else if ((newMode == CCam::MODE_FOLLOWPED || newMode == CCam::MODE_SYPHON_CRIM_IN_FRONT ||
                newMode == CCam::MODE_SYPHON || newMode == CCam::MODE_SPECIAL_FIXED_FOR_SYPHON) &&
               (oldMode == CCam::MODE_SYPHON_CRIM_IN_FRONT || oldMode == CCam::MODE_FOLLOWPED ||
                oldMode == CCam::MODE_SYPHON || oldMode == CCam::MODE_SPECIAL_FIXED_FOR_SYPHON)) {
        switchPedMode = true;
        m_fFractionInterToStopMoving = 0.1f;
        m_fFractionInterToStopCatchUp = 0.9f;
        m_uiTransitionDuration = 350;
    }

    m_uiTransitionState = 1;
    m_uiTimeTransitionStart = m_snTimeInMilliseconds;
    if (m_vecDoingSpecialInterPolation != 0) {
        CopyVec4(m_cvecStartingSourceForInterPol, SourceDuringInter);
        CopyVec4(m_cvecStartingTargetForInterPol, TargetDuringInter);
        CopyVec4(m_cvecStartingUpForInterPol, UpDuringInter);
        m_fStartingAlphaForInterPol = m_fAlphaDuringInterPol;
    } else {
        CopyVec4(m_cvecStartingSourceForInterPol, Cams[ActiveCam].Source);
        CopyVec4(m_cvecStartingTargetForInterPol, Cams[ActiveCam].m_cvecTargetCoorsForFudgeInter);
        CopyVec4(m_cvecStartingUpForInterPol, Cams[ActiveCam].Up);
        m_fStartingAlphaForInterPol = Cams[ActiveCam].m_fTrueAlpha;
    }

    Cams[ActiveCam].m_bCamLookingAtVector = m_bLookingAtVector;
    CopyVec4(Cams[ActiveCam].m_cvecCamFixedModeVector, m_vecFixedModeVector);
    CopyVec4(Cams[ActiveCam].m_cvecCamFixedModeSource, m_vecFixedModeSource);
    CopyVec4(Cams[ActiveCam].m_cvecCamFixedModeUpOffSet, m_vecFixedModeUpOffSet);
    Cams[ActiveCam].Mode = newMode;
    Cams[ActiveCam].CamTargetEntity = (CEntity*)m_pTargetEntity;
    m_uiTransitionState = 1;
    m_uiTimeTransitionStart = m_snTimeInMilliseconds;
    m_fStartingFOVForInterPol = Cams[ActiveCam].FOV;
    CopyVec4(m_cvecSourceSpeedAtStartInter, Cams[ActiveCam].m_cvecSourceSpeedOverOneFrame);
    CopyVec4(m_cvecTargetSpeedAtStartInter, Cams[ActiveCam].m_cvecTargetSpeedOverOneFrame);
    CopyVec4(m_cvecUpSpeedAtStartInter, Cams[ActiveCam].m_cvecUpOverOneFrame);
    m_fFOVSpeedAtStartInter = Cams[ActiveCam].m_fFovSpeedOverOneFrame;
    Cams[ActiveCam].ResetStatics = 1;

    if (m_bLookingAtPlayer == 0) {
        if (m_bScriptParametersSetForInterPol == 1) {
            m_fFractionInterToStopMoving = m_fScriptPercentageInterToStopMoving;
            m_fFractionInterToStopCatchUp = m_fScriptPercentageInterToCatchUp;
            m_uiTransitionDuration = m_fScriptTimeForInterPolation;
        }
        m_uiTransitionDurationTargetCoors = m_uiTransitionDuration;
        m_fFractionInterToStopMovingTarget = m_fFractionInterToStopMoving;
        m_fFractionInterToStopCatchUpTarget = m_fFractionInterToStopCatchUp;
    } else {
        m_uiTransitionDurationTargetCoors = switchPedMode ? 350 : 600;
        m_fFractionInterToStopMovingTarget = 0.0f;
        m_fFractionInterToStopCatchUpTarget = 1.0f;
    }
}

extern "C" {

void Camera2Fn_0037c9c8(void* cam, s16 newMode) {
    ((CCamera*)cam)->StartTransition(newMode);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037c9c8);

INCLUDE_ASM("asm/nonmatchings/camera2", func_0037D2C0);
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::StoreValuesDuringInterPol(CVectorPad& source, CVectorPad& target,
                                        CVectorPad& up, f32& fov) {
    (void)fov;
    SourceDuringInter = source;
    TargetDuringInter = target;
    UpDuringInter = up;

    f32 dx = source.x - TargetDuringInter.x;
    f32 dy = source.y - TargetDuringInter.y;
    f32 dz = source.z - TargetDuringInter.z;

    f32 beta = CVectorAtan2(dy, dx);
    if (beta < 0.0f) {
        beta += 6.2831855f;
    }
    m_fBetaDuringInterPol = beta;

    f32 alpha = CVectorAtan2(dz, sqrtf_ps2(dx * dx + dy * dy));
    if (alpha < 0.0f) {
        alpha += 6.2831855f;
    }
    m_fAlphaDuringInterPol = alpha;
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037d598);
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::UpdateWaterHeight(void) {
    s16 mode = Cams[ActiveCam].Mode;
    f32 scale;
    if ((mode == CCam::MODE_1STPERSON || mode == CCam::MODE_SNIPER ||
         mode == CCam::MODE_SNIPER_RUNABOUT || mode == CCam::MODE_ROCKETLAUNCHER_RUNABOUT ||
         mode == CCam::MODE_1STPERSON_RUNABOUT || mode == CCam::MODE_M16_1STPERSON_RUNABOUT ||
         mode == CCam::MODE_FIGHT_CAM_RUNABOUT || mode == CCam::MODE_HELICANNON_1STPERSON ||
         mode == CCam::MODE_CAMERA || mode == 0x2F ||
         mode == CCam::MODE_M16_1STPERSON || mode == CCam::MODE_ROCKETLAUNCHER) &&
        static_cast<CEntity*>(m_pTargetEntity)->IsPed()) {
        scale = 0.5f;
    } else {
        scale = 5.0f;
    }

    CVectorPad pos = GetPosition() + GetForward() * scale;
    s32 rem = (s32)(m_FrameCounter % 12);
    if (rem == 0) {
        SoundDistUpAsReadOld = SoundDistUpAsRead;
        CColPoint colPoint;
        CEntity* entity = NULL;
        if (CWorld::ProcessVerticalLine(pos.z + 20.0f, &pos, &colPoint, &entity,
                                        1, 0, 0, 0, 1, 0, NULL, 0) == 0) {
            SoundDistUpAsRead = 20.0f;
        } else {
            SoundDistUpAsRead = colPoint.m_vecPosition.z - pos.z;
        }
    }
    f32 t = (f32)(rem + 1) * 0.16666667f;
    SoundDistUp = SoundDistUpAsRead * t + SoundDistUpAsReadOld * (1.0f - t);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037d6f0);
#endif

#ifdef NON_MATCHING
void CCamera::UpdateTargetEntity(void) {
    bool obbeCam = false;
    bool enteringCar = false;
    bool cantOpen = true;
    m_bPlayerWasOnBike = 0;

    CEntity* target = static_cast<CEntity*>(m_pTargetEntity);
    if (target != NULL && target->IsVehicle()) {
        if (static_cast<CVehicle*>(target)->m_vehType == 6) {
            m_bPlayerWasOnBike = 1;
        }
    }

    if (WhoIsInControlOfTheCamera == 3) { // CAMCONTROL_OBBE
        obbeCam = true;
        if ((u32)(m_iModeObbeCamIsInForCar - 7) < 2) { // OBBE_COPCAR / OBBE_COPCAR_WHEEL
            CPed* ped = FindPlayerPed();
            obbeCam = (ped->m_nPedState == 0x41); // PED_ARRESTED
            if (FindPlayerVehicle() == NULL) {
                m_pTargetEntity = FindPlayerPed();
            }
        }
    }

    if (m_bLookingAtPlayer == 0) {
        if (obbeCam && m_uiTransitionState == 0) {
            goto update_target;
        }
        if (m_pTargetEntity != NULL && m_bTargetJustBeenOnTrain == 0) {
            goto check_41;
        }
    } else {
        if (m_uiTransitionState != 0) {
            if (m_pTargetEntity != NULL && m_bTargetJustBeenOnTrain == 0) {
                goto check_41;
            }
        }
    }

update_target:
    if (FindPlayerVehicle() == NULL) {
        CPed* ped = FindPlayerPed();
        m_pTargetEntity = ped;
        if (ped != NULL) {
            s32 state = FindPlayerPed()->m_nPedState;
            if (state == 0x3D || // PED_ENTER_CAR
                FindPlayerPed()->m_nPedState == 0x3B || // PED_CARJACK
                FindPlayerPed()->m_nPedState == 0x38) { // PED_OPEN_DOOR
                enteringCar = true;
            }
            if (!enteringCar) {
                CCam& cam = Cams[ActiveCam];
                if (static_cast<CEntity*>(m_pTargetEntity) != cam.CamTargetEntity) {
                    cam.CamTargetEntity = static_cast<CEntity*>(m_pTargetEntity);
                }
            }
        }
    } else {
        m_pTargetEntity = FindPlayerVehicle();
    }

    cantOpen = true;
    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed != NULL) {
        if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_pMyVehicle != NULL) {
            CVehicle* ent = FindPlayerPed()->m_pMyVehicle;
            if (CAutomobile_CanPedOpenLocks(ent, FindPlayerPed()) != 0) {
                cantOpen = false;
            }
        } else {
            CPed* ped = FindPlayerPed();
            if (ped->m_carInObjective != NULL) {
                s32 state = FindPlayerPed()->m_nPedState;
                if (state == 0x3D || FindPlayerPed()->m_nPedState == 0x3B ||
                    FindPlayerPed()->m_nPedState == 0x38) {
                    CVehicle* ent = FindPlayerPed()->m_carInObjective;
                    if (CAutomobile_CanPedOpenLocks(ent, FindPlayerPed()) != 0) {
                        cantOpen = false;
                    }
                }
            }
        }
    }

    if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed != NULL) {
        if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3D &&
            !cantOpen && !enteringCar && CarZoomIndicator != 0.0f) {
            m_pTargetEntity = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_pMyVehicle;
            if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_pMyVehicle == NULL) {
                m_pTargetEntity = FindPlayerPed();
            }
        }

        s32 state = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState;
        if ((state == 0x3B || state == 0x38) && !cantOpen) {
            if (!enteringCar && CarZoomIndicator != 0.0f) {
                m_pTargetEntity = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_pMyVehicle;
            }
            if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_pMyVehicle == NULL) {
                m_pTargetEntity = FindPlayerPed();
            }
        }

        if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3F) { // PED_EXIT_CAR
            m_pTargetEntity = FindPlayerPed();
        }
        if (D_004E4910_PlayerInfo[PlayerInFocus].m_pPed->m_nPedState == 0x3C) { // PED_DRAG_FROM_CAR
            m_pTargetEntity = FindPlayerPed();
        }
    }

check_41:
    if (FindPlayerPed() != NULL &&
        static_cast<CEntity*>(m_pTargetEntity)->IsVehicle() &&
        CarZoomIndicator == 0.0f &&
        FindPlayerPed()->m_nPedState == 0x41) { // PED_ARRESTED
        m_pTargetEntity = FindPlayerPed();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037d928);
#endif

#ifdef NON_MATCHING
void CCamera::TakeControl(CEntity* target, s16 mode, s16 typeOfSwitch, s32 controller) {
    bool doSwitch = true;
    if ((u32)(controller - 2) < 2 && WhoIsInControlOfTheCamera == 1) { // CAMCONTROL_SCRIPT
        doSwitch = false;
    }
    if (doSwitch) {
        WhoIsInControlOfTheCamera = controller;
        if (target == NULL) {
            if (FindPlayerVehicle() == NULL) {
                target = D_004E4910_PlayerInfo[PlayerInFocus].m_pPed;
            } else {
                target = FindPlayerVehicle();
            }
        } else if (mode == CCam::MODE_NONE) {
            CEntity* oldTarget = static_cast<CEntity*>(m_pTargetEntity);
            if (oldTarget->IsPed()) {
                mode = CCam::MODE_FOLLOWPED;
            } else if (oldTarget->IsVehicle()) {
                mode = CCam::MODE_CAM_ON_A_STRING;
            } else {
                mode = CCam::MODE_NONE;
            }
        }
        m_iModeToGoTo = mode;
        m_iTypeOfSwitch = typeOfSwitch;
        m_bLookingAtVector = 0;
        m_bLookingAtPlayer = 0;
        m_bStartInterScript = 1;
        m_pTargetEntity = target;
        FindPlayerPed();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037dda0);
#endif

#ifdef NON_MATCHING
extern "C" {
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::TakeControlNoEntity(const CVectorPad& fixedModeVector, s16 typeOfSwitch, s32 whoIsInControlOfTheCamera) {
    bool canTakeControl = true;
    if ((u32)(whoIsInControlOfTheCamera - 2) < 2 && WhoIsInControlOfTheCamera == 1) {
        canTakeControl = false;
    }
    if (canTakeControl) {
        WhoIsInControlOfTheCamera = whoIsInControlOfTheCamera;
        m_iModeToGoTo = CCam::MODE_FIXED;
        m_bLookingAtVector = 1;
        m_bLookingAtPlayer = 0;
        CopyVec4(m_vecFixedModeVector, fixedModeVector);
        m_iTypeOfSwitch = typeOfSwitch;
        m_bStartInterScript = 1;
    }
}

extern "C" {
#else
void Camera2Fn_0037dea8(u8* cam, f32* vec, s16 switchType, s32 p4) {
    bool ok = true;
    if ((u32)(p4 - 2) < 2 && *(s32*)(cam + 0x840) == 1) {
        ok = false;
    }
    if (ok) {
        *(s32*)(cam + 0x840) = p4;
        *(u16*)(cam + 0xBD0) = 0xF;
        *(u32*)(cam + 0x88C) = 1;
        *(u32*)(cam + 0x888) = 0;
        f32* dst = (f32*)(cam + 0x980);
        dst[0] = vec[0];
        dst[1] = vec[1];
        dst[2] = vec[2];
        dst[3] = vec[3];
        *(s16*)(cam + 0xBD4) = switchType;
        *(u32*)(cam + 0x898) = 1;
    }
}
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::TakeControlWithSpline(s16 typeOfSwitch) {
    m_iModeToGoTo = CCam::MODE_FLYBY;
    m_bStartInterScript = 1;
    m_iTypeOfSwitch = typeOfSwitch;
    m_bLookingAtPlayer = 0;
    m_bLookingAtVector = 0;
    m_bCutsceneFinished = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037df20);
#endif

#ifdef NON_MATCHING
void CCamera::ProcessHighSpeedEffects(void) {
    if (WhoIsInControlOfTheCamera != 3 &&
        TheCamera.Cams[TheCamera.ActiveCam].Mode != CCam::MODE_1STPERSON &&
        FindPlayerVehicle() != NULL) {
        CVehicle* veh = FindPlayerVehicle();
        CVectorPad& speed = veh->m_vecFrictionMoveSpeed;
        f32 spd = sqrtf_ps2(speed.x * speed.x + speed.y * speed.y + speed.z * speed.z);
        if (gCamera2_00488EA8 < spd &&
            FindPlayerVehicle()->m_vehType != 1 &&
            FindPlayerVehicle()->m_vehType != 3 &&
            FindPlayerVehicle()->m_vehType != 4 &&
            FindPlayerVehicle()->m_vehType != 5 &&
            FindPlayerVehicle()->m_vehType != 7) {
            f32 clamped = (spd >= 1.0f) ? 1.0f : spd;
            s32 val = (s32)(((clamped - gCamera2_00488EA8) / (1.0f - gCamera2_00488EA8)) * (f32)gCamera2_00488EAC);
            if (val < 0) {
                val = 0;
            }
            m_Blur.m_imotionBlurAddAlpha = val;
            if (FindPlayerVehicle()->m_vehType == 6) {
                return;
            }
            f32 scale = ((spd - gCamera2_00488EA8) / (1.0f - gCamera2_00488EA8)) / (f32)gCamera2_00488EB0;
            u32 rnd = CGeneral::GetRandomNumber();
            m_matrix.pos.x += (f32)(s32)((rnd & 0xF) - 7) * scale;
            m_matrix.pos.y += (f32)(s32)(((rnd & 0xF0) >> 4) - 7) * scale;
            m_matrix.pos.z += (f32)(s32)(((rnd & 0xF00) >> 8) - 7) * scale;
            return;
        }
    }
    m_Blur.m_imotionBlurAddAlpha = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037df48);
#endif

#ifdef NON_MATCHING
extern "C" {
#endif

#ifdef NON_MATCHING
s32 IsCameraUnderwater(void) __asm__("FUN_0037e198");

s32 IsCameraUnderwater(void) {
    const CVectorPad& pos = TheCamera.Cams[TheCamera.ActiveCam].Source;
    f32 waterLevel[4];
    if (CWaterLevel_GetWaterLevel(pos.x, pos.y, pos.z, waterLevel, 1) == 0) {
        return 0;
    }
    if (waterLevel[0] < pos.z) {
        return 0;
    }
    return 1;
}
#else
s32 IsCameraUnderwater(void) {
    u8* cam = (u8*)&TheCamera;
    u32 idx = (u32)cam[0x50] * 0x270;
    f32 z[4];
    u8* c = cam + 0x90;
    f32* pos = (f32*)(c + idx);
    if (CWaterLevel_GetWaterLevel(pos[0], pos[1], pos[2], z, 1) == 0) {
        return 0;
    }
    if (z[0] < pos[2]) {
        return 0;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCamera::TryToStartNewCamMode(s32 obbeMode); merges split tail fragment Camera2Fn_0037E2C0.
enum {
    OBBE_WHEEL = 0,
    OBBE_1,
    OBBE_2,
    OBBE_3,
    OBBE_1STPERSON,
    OBBE_5,
    OBBE_ONSTRING,
    OBBE_COPCAR,
    OBBE_COPCAR_WHEEL,
    OBBE_9,
    OBBE_10,
    OBBE_11,
    OBBE_12,
    OBBE_13,
    OBBE_14,
    OBBE_15,
    OBBE_16,
    OBBE_17,
    OBBE_18,
    OBBE_19,
    OBBE_20,
    OBBE_21,
    OBBE_22,
    OBBE_23,
    OBBE_24,
    OBBE_25,
    OBBE_26,
    OBBE_27,
    OBBE_28,
    OBBE_ONSTRING_HELI,
    OBBE_INVALID = 0x1E
};

enum {
    CAM_SWITCH_INTERPOLATION = 1,
    CAM_SWITCH_JUMP_CUT = 2
};

enum {
    CAMCONTROL_GAME = 0,
    CAMCONTROL_SCRIPT = 1,
    CAMCONTROL_OBBE = 3
};

void FindPlayerCoors(CVectorPad* out) __asm__("FUN_0024a150");
CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
CEntity* FindPlayerEntity(void) __asm__("FUN_0024a350");
s32 GetWaterLevelNoWaves(f32 x, f32 y, f32 z, f32* outWaterLevel) __asm__("FUN_0026f108");
s32 IsCameraUnderwater(void) __asm__("FUN_0037e198");
s32 CheckObbeCam20(CCam* cam) __asm__("FUN_00383028");
s32 CheckObbeCam21(CCam* cam, s32 flag) __asm__("FUN_00383ca8");
s32 CheckObbeCam22(CCam* cam, s32 flag) __asm__("FUN_003846c8");
s32 CheckObbeCam26(CCam* cam) __asm__("FUN_00385b10");
s32 CheckObbeCam27(CCam* cam) __asm__("FUN_003861d8");
s32 CheckObbeCam28(CCam* cam) __asm__("FUN_003868c0");

static inline void Normalise2D(CVectorPad& v) {
    v.z = 0.0f;
    f32 lenSq = v.x * v.x + v.y * v.y;
    if (lenSq > 0.0f) {
        f32 inv = 1.0f / sqrtf_ps2(lenSq);
        v.x *= inv;
        v.y *= inv;
    } else {
        v.x = 1.0f;
    }
}

static inline bool IsPlayerBoatOrPlaneNotSkimmer(const CCamera* cam) {
    CVehicle* veh = FindPlayerVehicle();
    if (veh != NULL) {
        if ((veh->m_vehType == 1 || veh->m_vehType == 2) &&
            static_cast<CEntity*>(cam->m_pTargetEntity)->m_nModelIndex != 0x116) { // MI_SKIMMER
            return true;
        }
    }
    return false;
}

static inline void AdjustCamZGroundOrRoof(CVectorPad& camPos, f32 offset) {
    s32 foundGround;
    f32 ground = CWorld::FindGroundZFor3DCoord(camPos.x, camPos.y, camPos.z + 5.0f, &foundGround);
    if (foundGround != 0) {
        camPos.z = ground + offset;
    } else {
        ground = CWorld::FindRoofZFor3DCoord(camPos.x, camPos.y, camPos.z - 5.0f, &foundGround);
        if (foundGround != 0) {
            camPos.z = ground + offset;
        }
    }
}

static inline void AdjustCamZRoofOrWater(CVectorPad& camPos, bool checkGround) {
    s32 found = 0;
    f32 ground = checkGround
        ? CWorld::FindGroundZFor3DCoord(camPos.x, camPos.y, camPos.z, &found)
        : CWorld::FindRoofZFor3DCoord(camPos.x, camPos.y, camPos.z, &found);
    if (found != 0) {
        if (!checkGround || camPos.z < ground) {
            camPos.z = ground + 0.5f;
        }
    } else if (GetWaterLevelNoWaves(camPos.x, camPos.y, camPos.z, &ground) != 0) {
        f32 waterOffset = 1.0f;
        CVehicle* veh = FindPlayerVehicle();
        if (veh != NULL) {
            s32 type = veh->m_vehType;
            if (type == 1 || type == 2) {
                waterOffset = -2.0f;
            }
        }
        if (camPos.z < ground + waterOffset) {
            camPos.z = ground + waterOffset;
        }
    }
}

static inline void RotateSpeed2D(CVectorPad& speed, f32 angleOffset) {
    f32 angle = CVectorAtan2(speed.y, speed.x);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    angle += angleOffset;
    speed.x += GameCos(angle);
    speed.y += GameSin(angle);
    Normalise2D(speed);
}

} // extern "C"

s32 CCamera::TryToStartNewCamMode(s32 obbeMode) {
    CVectorPad playerPos;
    CVectorPad camPos;
    CVectorPad playerSpeed;
    CVectorPad zeroVec;
    s32 i;

    switch (obbeMode) {
    case OBBE_WHEEL: {
        CVehicle* vehicle = FindPlayerVehicle();
        if (vehicle == NULL) {
            return 0;
        }
        s32 type = vehicle->m_vehType;
        if ((type == 1 || type == 2) &&
            static_cast<CEntity*>(m_pTargetEntity)->m_nModelIndex != 0x116) { // MI_SKIMMER
            return 0;
        }
        if (vehicle->m_nModelIndex == 0xF6) { // MI_RHINO
            return 0;
        }
        CVectorPad offset(-1.4f, -2.3f, 0.3f);
        CVehicle* playerVehicle = FindPlayerVehicle();
        CVectorPad target = Multiply3x3(playerVehicle->m_matrix, offset);
        playerVehicle = FindPlayerVehicle();
        target.x += playerVehicle->m_matrix.pos.x;
        target.y += playerVehicle->m_matrix.pos.y;
        target.z += playerVehicle->m_matrix.pos.z;
        if (CWorld::GetIsLineOfSightClear(&vehicle->m_matrix.pos, &target, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        TakeControl(vehicle, CCam::MODE_WHEELCAM, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_1: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 20.0f * playerSpeed.x;
        camPos.y += 20.0f * playerSpeed.y;
        camPos.z += 20.0f * playerSpeed.z;
        camPos.x += 3.0f * playerSpeed.y;
        camPos.y += -3.0f * playerSpeed.x;
        if (IsPlayerBoatOrPlaneNotSkimmer(this)) {
            return 0;
        }
        AdjustCamZGroundOrRoof(camPos, 1.5f);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos;
        FindPlayerCoors(&curPos);
        f32 dx = curPos.x - camPos.x;
        f32 dy = curPos.y - camPos.y;
        f32 dz = curPos.z - camPos.z;
        if (dx * dx + dy * dy > 40.0f) {
            CVectorPad* spd = FindPlayerSpeed();
            if (spd->x * dx + spd->y * dy + spd->z * 0.0f > 0.0f) {
                return 0;
            }
        }
        if (dx * dx + dy * dy + dz * dz < 2.5f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_2: {
        if (IsPlayerBoatOrPlaneNotSkimmer(this)) {
            return 0;
        }
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 16.0f * playerSpeed.x;
        camPos.y += 16.0f * playerSpeed.y;
        camPos.z += 16.0f * playerSpeed.z;
        camPos.x += 2.5f * playerSpeed.y;
        camPos.y += -2.5f * playerSpeed.x;
        AdjustCamZGroundOrRoof(camPos, 0.5f);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos;
        FindPlayerCoors(&curPos);
        f32 dx = curPos.x - camPos.x;
        f32 dy = curPos.y - camPos.y;
        f32 dz = curPos.z - camPos.z;
        if (dx * dx + dy * dy > 29.0f) {
            CVectorPad* spd = FindPlayerSpeed();
            if (spd->x * dx + spd->y * dy + spd->z * 0.0f > 0.0f) {
                return 0;
            }
        }
        if (dx * dx + dy * dy + dz * dz < 2.0f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_3: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 30.0f * playerSpeed.x;
        camPos.y += 30.0f * playerSpeed.y;
        camPos.z += 30.0f * playerSpeed.z;
        camPos.x += 8.0f * playerSpeed.y;
        camPos.y += -8.0f * playerSpeed.x;
        camPos.z += 16.0f;
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_1STPERSON:
        TakeControl(FindPlayerEntity(), CCam::MODE_1STPERSON, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    case OBBE_5: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 30.0f * playerSpeed.x;
        camPos.y += 30.0f * playerSpeed.y;
        camPos.z += 30.0f * playerSpeed.z;
        camPos.x += -6.0f * playerSpeed.y;
        camPos.y += 6.0f * playerSpeed.x;
        AdjustCamZGroundOrRoof(camPos, 3.5f);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVehicle* playerVehicle = FindPlayerVehicle();
        if (playerVehicle != NULL &&
            (playerVehicle->m_vehType == 1 || playerVehicle->m_vehType == 2)) {
            camPos.z += 2.0f;
            if (camPos.z < 8.0f) {
                camPos.z = 8.0f;
            }
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_ONSTRING:
        TakeControl(FindPlayerEntity(), CCam::MODE_CAM_ON_A_STRING, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    case OBBE_COPCAR: {
        if (FindPlayerPed()->m_nWantedLevel <= 0) {
            return 0;
        }
        if (FindPlayerVehicle() == NULL) {
            return 0;
        }
        if (IsPlayerBoatOrPlaneNotSkimmer(this)) {
            return 0;
        }
        CPool* pool = CPools::GetVehiclePool();
        i = pool->GetSize() - 1;
        while (i != -1) {
            CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
            if (veh != NULL && veh->m_vehType == 0 &&
                veh != FindPlayerVehicle() &&
                veh->m_bIsLawEnforcer &&
                veh->m_nEntityStatus == STATUS_PHYSICS) {
                FindPlayerCoors(&playerPos);
                f32 dx = veh->m_matrix.pos.x - playerPos.x;
                FindPlayerCoors(&playerPos);
                f32 dy = veh->m_matrix.pos.y - playerPos.y;
                CVectorPad curPos;
                FindPlayerCoors(&curPos);
                f32 ddx = curPos.x - veh->m_matrix.pos.x;
                f32 ddy = curPos.y - veh->m_matrix.pos.y;
                f32 ddz = curPos.z - veh->m_matrix.pos.z;
                if (ddx * ddx + ddy * ddy + ddz * ddz < 30.0f) {
                    CVehicle* playerVehicle = FindPlayerVehicle();
                    if (dx * playerVehicle->m_matrix.up.x + dy * playerVehicle->m_matrix.up.y < 0.0f) {
                        playerVehicle = FindPlayerVehicle();
                        if (veh->m_matrix.up.x * playerVehicle->m_matrix.up.x +
                            veh->m_matrix.up.y * playerVehicle->m_matrix.up.y > 0.8f) {
                            TakeControl(veh, CCam::MODE_CAM_ON_A_STRING, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
                            return 1;
                        }
                    }
                }
            }
            i--;
        }
        return 0;
    }
    case OBBE_COPCAR_WHEEL: {
        if (FindPlayerPed()->m_nWantedLevel <= 0) {
            return 0;
        }
        if (FindPlayerVehicle() == NULL) {
            return 0;
        }
        if (IsPlayerBoatOrPlaneNotSkimmer(this)) {
            return 0;
        }
        CPool* pool = CPools::GetVehiclePool();
        i = pool->GetSize() - 1;
        CVectorPad offset(-1.4f, -2.3f, 0.3f);
        while (i != -1) {
            CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
            if (veh != NULL && veh->m_vehType == 0 &&
                veh != FindPlayerVehicle() &&
                veh->m_bIsLawEnforcer) {
                FindPlayerCoors(&playerPos);
                f32 dx = veh->m_matrix.pos.x - playerPos.x;
                FindPlayerCoors(&playerPos);
                f32 dy = veh->m_matrix.pos.y - playerPos.y;
                CVectorPad curPos;
                FindPlayerCoors(&curPos);
                f32 ddx = curPos.x - veh->m_matrix.pos.x;
                f32 ddy = curPos.y - veh->m_matrix.pos.y;
                f32 ddz = curPos.z - veh->m_matrix.pos.z;
                if (ddx * ddx + ddy * ddy + ddz * ddz < 30.0f) {
                    CVehicle* playerVehicle = FindPlayerVehicle();
                    if (dx * playerVehicle->m_matrix.up.x + dy * playerVehicle->m_matrix.up.y < 0.0f) {
                        playerVehicle = FindPlayerVehicle();
                        if (veh->m_matrix.up.x * playerVehicle->m_matrix.up.x +
                            veh->m_matrix.up.y * playerVehicle->m_matrix.up.y > 0.8f) {
                            CVectorPad target = Multiply3x3(veh->m_matrix, offset);
                            target.x += veh->m_matrix.pos.x;
                            target.y += veh->m_matrix.pos.y;
                            target.z += veh->m_matrix.pos.z;
                            if (CWorld::GetIsLineOfSightClear(&veh->m_matrix.pos, &target, 1, 0, 0, 0, 0, 0) != 0) {
                                TakeControl(veh, CCam::MODE_WHEELCAM, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
                                return 1;
                            }
                        }
                    }
                }
            }
            i--;
        }
        return 0;
    }
    case OBBE_9: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 15.0f * playerSpeed.x;
        camPos.y += 15.0f * playerSpeed.y;
        camPos.z += 15.0f * playerSpeed.z;
        camPos.x += 2.0f;
        camPos.y += 1.0f;
        AdjustCamZGroundOrRoof(camPos, 0.5f);
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_10: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 5.0f * playerSpeed.x;
        camPos.y += 5.0f * playerSpeed.y;
        camPos.z += 5.0f * playerSpeed.z;
        camPos.x += 2.0f;
        camPos.y += 1.0f;
        camPos.z += 0.5f;
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_11: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 20.0f * playerSpeed.x;
        camPos.y += 20.0f * playerSpeed.y;
        camPos.z += 20.0f * playerSpeed.z;
        camPos.x += 2.0f;
        camPos.y += 1.0f;
        camPos.z += 20.0f;
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_12: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 5.0f * playerSpeed.x;
        camPos.y += 5.0f * playerSpeed.y;
        camPos.z += 5.0f * playerSpeed.z;
        camPos.x += 2.0f;
        camPos.y += 1.0f;
        camPos.z += 10.5f;
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_13:
        TakeControl(FindPlayerEntity(), CCam::MODE_TOPDOWN, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    case OBBE_14: {
        CVehicle* vehicle = FindPlayerVehicle();
        if (vehicle == NULL) {
            return 0;
        }
        CVectorPad offset(-1.4f, -2.3f, 0.3f);
        CVehicle* playerVehicle = FindPlayerVehicle();
        CVectorPad target = Multiply3x3(playerVehicle->m_matrix, offset);
        playerVehicle = FindPlayerVehicle();
        target.x += playerVehicle->m_matrix.pos.x;
        target.y += playerVehicle->m_matrix.pos.y;
        target.z += playerVehicle->m_matrix.pos.z;
        s32 type = vehicle->m_vehType;
        if (type != 1 && type != 2) {
            if (CWorld::GetIsLineOfSightClear(&vehicle->m_matrix.pos, &target, 1, 0, 0, 0, 0, 0) == 0) {
                return 0;
            }
        }
        TakeControl(vehicle, CCam::MODE_WHEELCAM, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_15: {
        if (FindPlayerVehicle() == NULL) {
            return 0;
        }
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        camPos.x += 34.0f * playerSpeed.x;
        camPos.y += 34.0f * playerSpeed.y;
        camPos.z = playerSpeed.z * 34.0f + 0.5f;
        CVehicle* playerVehicle = FindPlayerVehicle();
        if (playerVehicle->m_vehType == 1 || playerVehicle->m_vehType == 2) {
            camPos.z += 1.0f;
        }
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos1, curPos2;
        FindPlayerCoors(&curPos1);
        f32 dx = curPos1.x - camPos.x;
        f32 dy = curPos1.y - camPos.y;
        f32 dz = curPos1.z - camPos.z;
        FindPlayerCoors(&curPos2);
        f32 dx2 = curPos2.x - camPos.x;
        f32 dy2 = curPos2.y - camPos.y;
        f32 dist = sqrtf_ps2(dx * dx + dy * dy + dz * dz);
        if (dist > 44.0f) {
            CVectorPad* spd = FindPlayerSpeed();
            if (spd->x * dx2 + spd->y * dy2 > 0.0f) {
                return 0;
            }
        }
        if (dist < 3.0f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_16: {
        if (FindPlayerVehicle() == NULL) {
            return 0;
        }
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        RotateSpeed2D(playerSpeed, 1.0471976f);
        camPos.x += 30.0f * playerSpeed.x;
        camPos.y += 30.0f * playerSpeed.y;
        camPos.z = playerSpeed.z * 30.0f - 5.5f;
        AdjustCamZRoofOrWater(camPos, false);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos;
        FindPlayerCoors(&curPos);
        f32 dx = curPos.x - camPos.x;
        f32 dy = curPos.y - camPos.y;
        f32 dz = curPos.z - camPos.z;
        f32 dist = sqrtf_ps2(dx * dx + dy * dy + dz * dz);
        if (dist > 50.0f || dist < 3.0f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_17: {
        if (FindPlayerVehicle() == NULL) {
            return 0;
        }
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        playerSpeed = *FindPlayerSpeed();
        Normalise2D(playerSpeed);
        RotateSpeed2D(playerSpeed, 2.5307274f);
        camPos.x += 25.0f * playerSpeed.x;
        camPos.y += 25.0f * playerSpeed.y;
        camPos.z = playerSpeed.z * 25.0f - 1.0f;
        AdjustCamZRoofOrWater(camPos, false);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos;
        FindPlayerCoors(&curPos);
        f32 dx = curPos.x - camPos.x;
        f32 dy = curPos.y - camPos.y;
        f32 dz = curPos.z - camPos.z;
        f32 dist = sqrtf_ps2(dx * dx + dy * dy + dz * dz);
        if (dist > 50.0f) {
            CVectorPad* spd = FindPlayerSpeed();
            if (spd->x * dx + spd->y * dy > 0.0f) {
                return 0;
            }
        }
        if (dist < 2.0f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_18: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        CVehicle* playerVehicle = FindPlayerVehicle();
        if (playerVehicle != NULL &&
            (playerVehicle->m_vehType == 1 || playerVehicle->m_vehType == 2)) {
            camPos.z += 23.0f;
        } else {
            camPos.z -= 23.0f;
        }
        playerSpeed = *FindPlayerSpeed();
        RotateSpeed2D(playerSpeed, 2.5307274f);
        camPos.x += 15.0f * playerSpeed.x;
        camPos.y += 15.0f * playerSpeed.y;
        camPos.z += 15.0f * playerSpeed.z;
        AdjustCamZRoofOrWater(camPos, true);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos;
        FindPlayerCoors(&curPos);
        f32 dx = curPos.x - camPos.x;
        f32 dy = curPos.y - camPos.y;
        f32 dz = curPos.z - camPos.z;
        f32 dist = sqrtf_ps2(dx * dx + dy * dy + dz * dz);
        if (dist > 57.0f || dist < 1.0f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_19: {
        FindPlayerCoors(&playerPos);
        camPos = playerPos;
        CVehicle* playerVehicle = FindPlayerVehicle();
        if (playerVehicle != NULL &&
            (playerVehicle->m_vehType == 1 || playerVehicle->m_vehType == 2)) {
            camPos.z += 4.0f;
        } else {
            camPos.z -= 1.0f;
        }
        playerSpeed = *FindPlayerSpeed();
        RotateSpeed2D(playerSpeed, 0.4886922f);
        camPos.x += 12.5f * playerSpeed.x;
        camPos.y += 12.5f * playerSpeed.y;
        camPos.z += 12.5f * playerSpeed.z;
        AdjustCamZRoofOrWater(camPos, true);
        FindPlayerCoors(&playerPos);
        if (CWorld::GetIsLineOfSightClear(&playerPos, &camPos, 1, 0, 0, 0, 0, 0) == 0) {
            return 0;
        }
        CVectorPad curPos;
        FindPlayerCoors(&curPos);
        f32 dx = curPos.x - camPos.x;
        f32 dy = curPos.y - camPos.y;
        f32 dz = curPos.z - camPos.z;
        f32 dist = sqrtf_ps2(dx * dx + dy * dy + dz * dz);
        if (dist > 36.0f || dist < 2.0f) {
            return 0;
        }
        zeroVec = CVectorPad(0.0f, 0.0f, 0.0f);
        SetCamPositionForFixedMode(camPos, zeroVec);
        TakeControl(FindPlayerEntity(), CCam::MODE_FIXED, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    }
    case OBBE_20:
        if (CheckObbeCam20(&Cams[ActiveCam]) == 0) {
            return 0;
        }
        TakeControl(FindPlayerEntity(), 0x30, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return IsCameraUnderwater() == 0;
    case OBBE_21:
        if (CheckObbeCam21(&Cams[ActiveCam], 1) == 0) {
            return 0;
        }
        TakeControl(FindPlayerEntity(), 0x31, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return IsCameraUnderwater() == 0;
    case OBBE_22:
        if (CheckObbeCam22(&Cams[ActiveCam], 1) == 0) {
            return 0;
        }
        TakeControl(FindPlayerEntity(), 0x32, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return IsCameraUnderwater() == 0;
    case OBBE_26:
        if (CheckObbeCam26(&Cams[ActiveCam]) == 0) {
            return 0;
        }
        TakeControl(FindPlayerEntity(), 0x36, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return IsCameraUnderwater() == 0;
    case OBBE_27:
        if (CheckObbeCam27(&Cams[ActiveCam]) == 0) {
            return 0;
        }
        TakeControl(FindPlayerEntity(), 0x37, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return IsCameraUnderwater() == 0;
    case OBBE_28:
        if (CheckObbeCam28(&Cams[ActiveCam]) == 0) {
            return 0;
        }
        TakeControl(FindPlayerEntity(), 0x38, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return IsCameraUnderwater() == 0;
    case OBBE_ONSTRING_HELI:
        TakeControl(FindPlayerEntity(), CCam::MODE_CAM_ON_A_STRING, CAM_SWITCH_JUMP_CUT, CAMCONTROL_OBBE);
        return 1;
    default:
        return 0;
    }
}

extern "C" {
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_0037e210);

INCLUDE_ASM("asm/nonmatchings/camera2", func_0037E2C0);
#endif

#ifdef NON_MATCHING
} // extern "C"

void CCamera::SetAimingTargetCoors(const CVectorPad& target) {
    CopyVec4(m_cvecAimingTargetCoors, target);
}

extern "C" {
#else
void Camera2Fn_00381478(u8* cam, f32* vec) {
    f32* dst = (f32*)(cam + 0x970);
    dst[0] = vec[0];
    dst[1] = vec[1];
    dst[2] = vec[2];
    dst[3] = vec[3];
}
#endif

#ifdef NON_MATCHING
struct RwCameraViewData {
    u8 m_pad00[0x20];
    CMatrix m_viewMatrix;        // 0x20..0x5F
    u8 m_pad60[0x08];            // 0x60..0x67
    f32 m_fRecipViewWindowX;     // 0x68
    f32 m_fRecipViewWindowY;     // 0x6C
};

struct CObbeCamNoise {
    CVectorPad m_vecAngle;           // 0x00..0x0F
    CVectorPad m_vecMaxAngle;        // 0x10..0x1F
    CVectorPad m_vecNoiseSpeed;      // 0x20..0x2F
    CVectorPad m_vecAngularVelocity; // 0x30..0x3F
    CVectorPad m_vecVelocityScale;   // 0x40..0x4F
    CMatrix m_matrix;                // 0x50..0x8F
    u32 m_nState90;                  // 0x90
    u32 m_nPad94;                    // 0x94
    u64 m_nFlags98;                  // 0x98..0x9F
    f32 m_fMinScale;                 // 0xA0
    f32 m_fMaxScale;                 // 0xA4
    s32 m_nJitterDivisor;            // 0xA8
    f32 m_fJitterMagnitude;          // 0xAC
};

struct CObbeCamFixedData {
    CVectorPad m_vecCandidatePosA;    // 0x00..0x0F
    CVectorPad m_vecCandidatePosB;    // 0x10..0x1F
    f32 m_fForwardOffset;             // 0x20
    f32 m_fBackwardOffset;            // 0x24
    f32 m_fHeightOffset;              // 0x28
    f32 m_fLateralOffset;             // 0x2C
    f32 m_fIntroFovFraction;          // 0x30
    f32 m_fInitialFov;                // 0x34
    f32 m_fCruiseFov;                 // 0x38
    f32 m_fChaseSpeedScale;           // 0x3C
    f32 m_fRollSpeed;                 // 0x40
    f32 m_fNearClip;                  // 0x44
    s32 m_bStopped;                   // 0x48
    s32 m_nStopFramesRemaining;       // 0x4C
    s32 m_nStopFrames;                // 0x50
    u8 m_pad54[0x0C];                 // 0x54..0x5F
    CVectorPad m_vecStoppedPos;       // 0x60..0x6F
    s32 m_nCandidateAttempts;         // 0x70
    s32 m_bRecoveryActive;            // 0x74
    s32 m_nCollisionCounterMax;       // 0x78
    s32 m_nCollisionCounter;          // 0x7C
    f32 m_fMinTargetDist;             // 0x80
    f32 m_fMaxTargetDist;             // 0x84
    f32 m_fFovDistancePenalty;        // 0x88
    f32 m_fMinCameraDistance;         // 0x8C
    f32 m_fCandidateRadius;           // 0x90
    f32 m_fFovRange;                  // 0x94
    s32 m_bCollisionDetected;         // 0x98
    s32 m_bSkipIntroFovBlend;         // 0x9C
    f32 m_fFovBlendStart;             // 0xA0
    s32 m_bFovBlendActive;            // 0xA4
    s32 m_nFovBlendStartTime;         // 0xA8
    s32 m_nFovBlendEndTime;           // 0xAC
    f32 m_fFovBlendStartFraction;     // 0xB0
    s32 m_nFovBlendDurationMs;        // 0xB4
    u8 m_padB8[0x08];                 // 0xB8..0xBF
};

extern CObbeCamNoise g_ObbeCamNoise[] __asm__("D_006F5120");
extern CObbeCamFixedData g_ObbeCamFixedData __asm__("D_006F5540");
extern CVectorPad g_ObbeCamFixedAnchorPos __asm__("D_006F4410");
extern CVectorPad g_ObbeCamFlyByPos __asm__("D_006F4480");

void UpdateRwCameraMatrices(CCamera* camera) __asm__("FUN_003814a0");
f32 GetGroundHeightAtCameraPos(CCamera* camera, s32 mode) __asm__("FUN_00381818");
void GetObbeCamTargetData(CCam* cam, CEntity** outEntity1, CEntity** outEntity2,
                          CVectorPad* outTargetPos, CVectorPad* outPrevCamPos,
                          CVectorPad* outUp, CVectorPad* outRight, CVectorPad* outFront,
                          CVectorPad* outMoveSpeed, f32* outMoveSpeedMag,
                          CVectorPad* outTurnSpeed, f32* outTurnSpeedMag,
                          void* outBoundSphere) __asm__("FUN_00381af0");
void StoreObbeCamState(CCam* cam) __asm__("FUN_00381db8");
void InitObbeCamNoise(CObbeCamNoise* noise) __asm__("FUN_00381f08");
void ResetObbeCamNoise(CObbeCamNoise* noise) __asm__("FUN_00382018");
void AdvanceObbeCamNoise(f32 t, CObbeCamNoise* noise) __asm__("FUN_003820c0");
void SetObbeCamView(f32 roll, f32 fov, f32 nearClip, f32 scale, CCam* cam,
                    const CVectorPad* pos, const CVectorPad* target) __asm__("FUN_003825a8");
void RandomizeObbeCamFixedParams(CObbeCamFixedData* data) __asm__("FUN_00382e30");
void ResetObbeCamFixedData(CObbeCamFixedData* data) __asm__("FUN_00382f08");
void InitObbeCamFixedData(CObbeCamFixedData* data) __asm__("FUN_00382f40");

void UpdateRwCameraMatrices(CCamera* camera) {
    void* frame = Camera2Fn_0018f440(camera->m_pRwCamera);
    CMatrix* frameMatrix = static_cast<CMatrix*>(RwFrameGetLTM(frame));
    RwCameraViewData* rwCamera = static_cast<RwCameraViewData*>(camera->m_pRwCamera);
    f32 h = rwCamera->m_fRecipViewWindowX * -0.5f;
    f32 rx = frameMatrix->right.x * h + frameMatrix->at.x * 0.5f;
    f32 ry = frameMatrix->right.y * h + frameMatrix->at.y * 0.5f;
    f32 rz = frameMatrix->right.z * h + frameMatrix->at.z * 0.5f;
    rwCamera->m_viewMatrix.right.x = rx;
    rwCamera->m_viewMatrix.up.x = ry;
    rwCamera->m_viewMatrix.at.x = rz;
    rwCamera->m_viewMatrix.pos.x =
        -(frameMatrix->pos.x * rx + frameMatrix->pos.y * ry + frameMatrix->pos.z * rz);
    f32 v = static_cast<RwCameraViewData*>(camera->m_pRwCamera)->m_fRecipViewWindowY * -0.5f;
    rx = frameMatrix->up.x * v + frameMatrix->at.x * 0.5f;
    ry = frameMatrix->up.y * v + frameMatrix->at.y * 0.5f;
    rz = frameMatrix->up.z * v + frameMatrix->at.z * 0.5f;
    rwCamera->m_viewMatrix.right.y = rx;
    rwCamera->m_viewMatrix.up.y = ry;
    rwCamera->m_viewMatrix.at.y = rz;
    rwCamera->m_viewMatrix.pos.y =
        -(frameMatrix->pos.x * rx + frameMatrix->pos.y * ry + frameMatrix->pos.z * rz);
    rwCamera->m_viewMatrix.right.z = frameMatrix->at.x;
    rwCamera->m_viewMatrix.up.z = frameMatrix->at.y;
    rwCamera->m_viewMatrix.at.z = frameMatrix->at.z;
    rwCamera->m_viewMatrix.pos.z =
        -(frameMatrix->pos.x * frameMatrix->at.x +
          frameMatrix->pos.y * frameMatrix->at.y +
          frameMatrix->pos.z * frameMatrix->at.z);
    CMatrix* cmat = camera->m_placeable.m_pMatrix;
    camera->m_placeable.m_matrix.right.x = cmat->right.x;
    camera->m_placeable.m_matrix.right.y = cmat->right.y;
    camera->m_placeable.m_matrix.right.z = cmat->right.z;
    camera->m_placeable.m_matrix.up.x = cmat->up.x;
    camera->m_placeable.m_matrix.up.y = cmat->up.y;
    camera->m_placeable.m_matrix.up.z = cmat->up.z;
    camera->m_placeable.m_matrix.at.x = cmat->at.x;
    camera->m_placeable.m_matrix.at.y = cmat->at.y;
    camera->m_placeable.m_matrix.at.z = cmat->at.z;
    camera->m_placeable.m_matrix.pos.x = cmat->pos.x;
    camera->m_placeable.m_matrix.pos.y = cmat->pos.y;
    camera->m_placeable.m_matrix.pos.z = cmat->pos.z;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003814a0);
#endif

#ifdef NON_MATCHING
s32 Camera2Fn_003816f8(f32 radius, u8* cam, void* pos, void* mat) {
    f32 out[4];
    __asm__ __volatile__(
        "ldr $8, 0(%1)\n\t"
        "ldl $8, 7(%1)\n\t"
        "lw $9, 8(%1)\n\t"
        "pcpyld $10, $9, $8\n\t"
        "qmtc2.ni $10, $vf1\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "lqc2 $vf3, 0x10(%2)\n\t"
        "lqc2 $vf4, 0x20(%2)\n\t"
        "lqc2 $vf5, 0x30(%2)\n\t"
        ".word 0x4BC111BC\n\t"
        ".word 0x4BC118BD\n\t"
        ".word 0x4BC120BE\n\t"
        "vmaddw.xyz $vf6, $vf5, $vf0w\n\t"
        "sqc2 $vf6, 0(%0)\n\t"
        : : "r"(out), "r"(pos), "r"(mat) : "$8", "$9", "$10", "memory"
    );
    f32 y = out[1];
    if (y + radius < gCamera2_004CD130) return 0;
    if (y - radius > gCamera2_004CD12C) return 0;
    f32 x = out[0];
    if (x * *(f32*)(cam + 0xB60) + y * *(f32*)(cam + 0xB64) > radius) return 0;
    if (x * *(f32*)(cam + 0xB70) + y * *(f32*)(cam + 0xB74) > radius) return 0;
    f32 z = out[2];
    if (y * *(f32*)(cam + 0xB84) + z * *(f32*)(cam + 0xB88) > radius) return 0;
    if (y * *(f32*)(cam + 0xB94) + z * *(f32*)(cam + 0xB98) > radius) return 0;
    return 1;
}
#else
__asm__(
    ".globl FUN_003816f8\n"
    "FUN_003816f8:\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".word 0x27BDFFF0\n"
    ".word 0x6CA80000\n"
    ".word 0x68A80007\n"
    ".word 0x8CA90008\n"
    ".word 0x71285389\n"
    ".word 0x48AA0800\n"
    ".word 0xD8C20000\n"
    ".word 0xD8C30010\n"
    ".word 0xD8C40020\n"
    ".word 0xD8C50030\n"
    ".word 0x4BC111BC\n"
    ".word 0x4BC118BD\n"
    ".word 0x4BC120BE\n"
    ".word 0x4BC0298B\n"
    ".word 0xFBA60000\n"
    ".word 0xC7A20004\n"
    "lui        $2, %hi(D_004CD130)\n"
    "lwc1       $f1, %lo(D_004CD130)($2)\n"
    ".word 0x460C1000\n"
    ".word 0x46010034\n"
    ".word 0x00000000\n"
    "bc1t       .L00381810\n"
    ".word 0x0000102D\n"
    ".word 0x460C1001\n"
    "lui        $2, %hi(D_004CD12C)\n"
    "lwc1       $f1, %lo(D_004CD12C)($2)\n"
    ".word 0x46000834\n"
    ".word 0x00000000\n"
    "bc1t       .L00381810\n"
    ".word 0x0000102D\n"
    ".word 0xC7A30000\n"
    ".word 0xC4810B60\n"
    ".word 0xC4800B64\n"
    ".word 0x46011842\n"
    ".word 0x46001002\n"
    ".word 0x46000840\n"
    ".word 0x46016034\n"
    ".word 0x00000000\n"
    "bc1t       .L00381810\n"
    ".word 0x00000000\n"
    ".word 0xC4810B70\n"
    ".word 0xC4800B74\n"
    ".word 0x46011842\n"
    ".word 0x46001002\n"
    ".word 0x46000840\n"
    ".word 0x46016034\n"
    ".word 0x00000000\n"
    "bc1t       .L00381810\n"
    ".word 0xC7A30008\n"
    ".word 0x24820B80\n"
    ".word 0xC4410008\n"
    ".word 0xC4400004\n"
    ".word 0x46011842\n"
    ".word 0x46001002\n"
    ".word 0x46010000\n"
    ".word 0x46006034\n"
    ".word 0x00000000\n"
    "bc1t       .L00381810\n"
    ".word 0x0000102D\n"
    ".word 0x24830B90\n"
    ".word 0xC4610008\n"
    ".word 0xC4600004\n"
    ".word 0x46011842\n"
    ".word 0x46001002\n"
    ".word 0x46010000\n"
    ".word 0x46006034\n"
    ".word 0x00000000\n"
    "bc1t       .L00381810\n"
    ".word 0x00000000\n"
    ".word 0x24020001\n"
    ".L00381810:\n"
    ".word 0x03E00008\n"
    ".word 0x27BD0010\n"
    ".set pop\n"
);
#endif

#ifdef NON_MATCHING
f32 GetGroundHeightAtCameraPos(CCamera* camera, s32 mode) {
    if (g_ObbeCamGroundQueryPosValid == 0) {
        g_ObbeCamGroundQueryPos.z = 0.0f;
        g_ObbeCamGroundQueryPosValid = 1;
        g_ObbeCamGroundQueryPos.x = 0.0f;
        g_ObbeCamGroundQueryPos.y = 0.0f;
    }
    CVectorPad pos = camera->m_matrix.pos;
    f32 dx = g_ObbeCamGroundQueryPos.x - pos.x;
    f32 dy = g_ObbeCamGroundQueryPos.y - pos.y;
    f32 dz = g_ObbeCamGroundQueryPos.z - pos.z;
    if ((dx < 0.0f ? -dx : dx) > 20.0f ||
        (dy < 0.0f ? -dy : dy) > 20.0f ||
        (dz < 0.0f ? -dz : dz) > 20.0f) {
        pos.z = 1000.0f;
        CColPoint colPoint;
        CEntity* entity;
        if (CWorld_ProcessVerticalLine(-1000.0f, &pos, &colPoint, &entity, 1, 0, 0, 0, 1) != 0) {
            g_ObbeCamVerticalHitZ = colPoint.m_vecPosition.z;
            CColModel* colModel =
                CModelInfo::ms_modelInfoPtrs[entity->m_nModelIndex]->GetColModel();
            g_ObbeCamEntityTopZ = entity->m_matrix.pos.z + colModel->m_boundBox.m_vecMax.z;
            if (colModel->m_boundBox.m_vecMax.x - colModel->m_boundBox.m_vecMin.x > 120.0f ||
                colModel->m_boundBox.m_vecMax.y - colModel->m_boundBox.m_vecMin.y > 120.0f) {
                g_ObbeCamGroundZ = g_ObbeCamVerticalHitZ;
            } else {
                g_ObbeCamGroundZ = entity->m_matrix.pos.z + colModel->m_boundBox.m_vecMin.z;
            }
            if (g_ObbeCamGroundZ < 0.0f) {
                g_ObbeCamGroundZ = 0.0f;
            }
        }
        g_ObbeCamGroundQueryPos = camera->m_matrix.pos;
    }
    if (mode == 2) {
        return g_ObbeCamEntityTopZ;
    }
    if (mode == 1) {
        return g_ObbeCamVerticalHitZ;
    }
    return g_ObbeCamGroundZ;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00381818);
#endif

f32 GetGroundHeightAtCameraPos(u8* cam, s32 mode) __asm__("FUN_00381818");
#ifdef NON_MATCHING
f32 GetObbeCamHeightAboveGround(CCamera* cam) __asm__("FUN_00381ab0");

f32 GetObbeCamHeightAboveGround(CCamera* cam) {
    f32 groundZ = GetGroundHeightAtCameraPos((u8*)cam, 0);
    return cam->Cams[cam->ActiveCam].Source.z - groundZ;
}
#else
f32 GetObbeCamHeightAboveGround(u8* cam) {
    f32 z = GetGroundHeightAtCameraPos(cam, 0);
    return *(f32*)((u32)cam[0x50] * 0x270 + cam + 0x98) - z;
}
#endif

#ifdef NON_MATCHING
void GetObbeCamTargetData(CCam* cam, CEntity** outEntity1, CEntity** outEntity2,
                          CVectorPad* outTargetPos, CVectorPad* outPrevCamPos,
                          CVectorPad* outUp, CVectorPad* outRight, CVectorPad* outFront,
                          CVectorPad* outMoveSpeed, f32* outMoveSpeedMag,
                          CVectorPad* outTurnSpeed, f32* outTurnSpeedMag,
                          void* outBoundSphere) {
    CEntity* entity = cam->CamTargetEntity;
    *outEntity1 = entity;
    *outEntity2 = entity;
    *outTargetPos = entity->m_matrix.pos;
    *outPrevCamPos = g_ObbeCamSource;

    CEntity* target = *outEntity2;
    *outUp = target->m_matrix.at;
    *outRight = target->m_matrix.right;
    *outFront = target->m_matrix.up;

    CPhysical* physical = static_cast<CPhysical*>(target);
    CVectorPad moveSpeed = physical->m_vecFrictionMoveSpeed;
    *outMoveSpeed = moveSpeed;
    *outMoveSpeedMag = sqrtf_ps2(moveSpeed.x * moveSpeed.x +
                                 moveSpeed.y * moveSpeed.y +
                                 moveSpeed.z * moveSpeed.z);

    CVectorPad turnSpeed = physical->m_vecMoveSpeed;
    *outTurnSpeed = turnSpeed;
    *outTurnSpeedMag = sqrtf_ps2(turnSpeed.x * turnSpeed.x +
                                 turnSpeed.y * turnSpeed.y +
                                 turnSpeed.z * turnSpeed.z);

    CEntity* sphereEntity = *outEntity2;
    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[sphereEntity->m_nModelIndex];
    CColModel* colModel = modelInfo->GetColModel();
    const CMatrix& matrix = sphereEntity->m_matrix;
    const CVector& boundCenter = colModel->m_boundSphere.m_vecCenter;
    CVectorPad worldCenter;
    worldCenter.x = matrix.right.x * boundCenter.x +
                    matrix.up.x * boundCenter.y +
                    matrix.at.x * boundCenter.z +
                    matrix.pos.x;
    worldCenter.y = matrix.right.y * boundCenter.x +
                    matrix.up.y * boundCenter.y +
                    matrix.at.y * boundCenter.z +
                    matrix.pos.y;
    worldCenter.z = matrix.right.z * boundCenter.x +
                    matrix.up.z * boundCenter.y +
                    matrix.at.z * boundCenter.z +
                    matrix.pos.z;
    CColSphere_Set(colModel->m_boundSphere.m_fRadius, outBoundSphere, &worldCenter, 0, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00381af0);
#endif

#ifdef NON_MATCHING
void StoreObbeCamState(CCam* cam) {
    g_ObbeCamUp = cam->Up;
    g_ObbeCamRight = CrossProduct(cam->Front, cam->Up);
    g_ObbeCamFront = cam->Front;
    g_ObbeCamStoredFOV = cam->FOV;
    g_ObbeCamSceneValue = RwCameraGetNearClipPlane(Scene_camera);
    g_ObbeCamSource = cam->Source;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00381db8);
#endif

#ifdef NON_MATCHING
void InitObbeCamNoise(CObbeCamNoise* noise) {
    noise->m_vecMaxAngle = CVectorPad(0.02f, 0.02f, 0.01f);
    noise->m_vecNoiseSpeed = CVectorPad(0.0002f, 0.0002f, 0.0001f);
    noise->m_vecVelocityScale = CVectorPad(1.3f, 1.3f, 1.4f);
    noise->m_fMinScale = 0.3f;
    noise->m_fMaxScale = 1.0f;
    noise->m_nJitterDivisor = 20;
    noise->m_fJitterMagnitude = 0.001f;
    ResetObbeCamNoise(noise);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00381f08);
#endif

#ifdef NON_MATCHING
void ResetObbeCamNoise(CObbeCamNoise* noise) {
    noise->m_vecAngle = CVectorPad(0.0f, 0.0f, 0.0f);
    noise->m_vecAngularVelocity.x = noise->m_vecNoiseSpeed.x * RandFloat01();
    noise->m_vecAngularVelocity.y = noise->m_vecNoiseSpeed.y * RandFloat01();
    noise->m_vecAngularVelocity.z = noise->m_vecNoiseSpeed.z * RandFloat01();
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00382018);
#endif

#ifdef NON_MATCHING
void AdvanceObbeCamNoise(f32 t, CObbeCamNoise* noise) {
    f32 base = noise->m_fMinScale;
    f32 diff = noise->m_fMaxScale - base;
    f32 ax = noise->m_vecAngle.x / noise->m_vecMaxAngle.x;
    f32 ay = noise->m_vecAngle.y / noise->m_vecMaxAngle.y;
    f32 az = noise->m_vecAngle.z / noise->m_vecMaxAngle.z;
    f32 sx = base + (ax < 0.0f ? -ax : ax) * diff;
    f32 sy = base + (ay < 0.0f ? -ay : ay) * diff;
    f32 sz = base + (az < 0.0f ? -az : az) * diff;
    if ((noise->m_vecAngle.x > 0.0f && noise->m_vecAngularVelocity.x > 0.0f) ||
        (noise->m_vecAngle.x < 0.0f && noise->m_vecAngularVelocity.x < 0.0f)) {
        sx *= noise->m_vecVelocityScale.x;
    }
    if ((noise->m_vecAngle.y > 0.0f && noise->m_vecAngularVelocity.y > 0.0f) ||
        (noise->m_vecAngle.y < 0.0f && noise->m_vecAngularVelocity.y < 0.0f)) {
        sy *= noise->m_vecVelocityScale.y;
    }
    if ((noise->m_vecAngle.z > 0.0f && noise->m_vecAngularVelocity.z > 0.0f) ||
        (noise->m_vecAngle.z < 0.0f && noise->m_vecAngularVelocity.z < 0.0f)) {
        sz *= noise->m_vecVelocityScale.z;
    }
    f32 dx = noise->m_vecNoiseSpeed.x * RandFloat01() * sx;
    f32 dy = noise->m_vecNoiseSpeed.y * RandFloat01() * sy;
    f32 dz = noise->m_vecNoiseSpeed.z * RandFloat01() * sz;
    if (noise->m_vecAngle.x > 0.0f) dx = -dx;
    if (noise->m_vecAngle.y > 0.0f) dy = -dy;
    if (noise->m_vecAngle.z > 0.0f) dz = -dz;
    noise->m_vecAngularVelocity.x += dx;
    noise->m_vecAngularVelocity.y += dy;
    noise->m_vecAngularVelocity.z += dz;
    u32 rnd = GetRandomNumber();
    if (Camera2Fn_00443bc8(rnd, noise->m_nJitterDivisor - 1) == 0) {
        f32 mag = noise->m_fJitterMagnitude;
        noise->m_vecAngularVelocity.x += -mag + (mag * 2.0f) * RandFloat01();
        noise->m_vecAngularVelocity.y += -mag + (mag * 2.0f) * RandFloat01();
        noise->m_vecAngularVelocity.z += -mag + (mag * 2.0f) * RandFloat01();
    }
    noise->m_vecAngle.x += noise->m_vecAngularVelocity.x;
    noise->m_vecAngle.y += noise->m_vecAngularVelocity.y;
    noise->m_vecAngle.z += noise->m_vecAngularVelocity.z;
    if (noise->m_vecAngle.x > noise->m_vecMaxAngle.x) noise->m_vecAngle.x = noise->m_vecMaxAngle.x;
    else if (noise->m_vecAngle.x < -noise->m_vecMaxAngle.x) noise->m_vecAngle.x = -noise->m_vecMaxAngle.x;
    if (noise->m_vecAngle.y > noise->m_vecMaxAngle.y) noise->m_vecAngle.y = noise->m_vecMaxAngle.y;
    else if (noise->m_vecAngle.y < -noise->m_vecMaxAngle.y) noise->m_vecAngle.y = -noise->m_vecMaxAngle.y;
    if (noise->m_vecAngle.z > noise->m_vecMaxAngle.z) noise->m_vecAngle.z = noise->m_vecMaxAngle.z;
    else if (noise->m_vecAngle.z < -noise->m_vecMaxAngle.z) noise->m_vecAngle.z = -noise->m_vecMaxAngle.z;

    f32 sx0 = GameCos(noise->m_vecAngle.x * t);
    f32 cx0 = GameSin(noise->m_vecAngle.x * t);
    f32 sy0 = GameCos(noise->m_vecAngle.y * t);
    f32 cy0 = GameSin(noise->m_vecAngle.y * t);
    f32 sz0 = GameCos(noise->m_vecAngle.z * t);
    f32 cz0 = GameSin(noise->m_vecAngle.z * t);
    noise->m_matrix.right.x = sz0 * sy0 - cz0 * cx0 * cy0;
    noise->m_matrix.up.z = cx0;
    noise->m_matrix.at.z = sx0 * sy0;
    noise->m_matrix.right.z = -sx0 * cy0;
    noise->m_matrix.up.y = sz0 * sx0;
    noise->m_matrix.right.y = cz0 * sy0 + sz0 * cx0 * cy0;
    noise->m_matrix.at.x = sz0 * cy0 + cz0 * cx0 * sy0;
    noise->m_matrix.at.y = cz0 * cy0 - sz0 * cx0 * sy0;
    noise->m_matrix.up.x = -cz0 * sx0;
    noise->m_matrix.pos.z = 0.0f;
    noise->m_matrix.pos.x = 0.0f;
    noise->m_matrix.pos.y = 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003820c0);
#endif

#ifdef NON_MATCHING
void SetObbeCamView(f32 roll, f32 fov, f32 nearClip, f32 noiseScale, CCam* cam,
                    const CVectorPad* pos, const CVectorPad* target) {
    CObbeCamNoise* noise = &g_ObbeCamNoise[0];
    f32 fx = target->x - pos->x;
    f32 fy = target->y - pos->y;
    f32 fz = target->z - pos->z;
    cam->Front.x = fx;
    cam->Front.y = fy;
    cam->Front.z = fz;
    f32 len2 = fx * fx + fy * fy + fz * fz;
    if (len2 <= 0.0f) {
        cam->Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        cam->Front.x = fx * inv;
        cam->Front.y = fy * inv;
        cam->Front.z = fz * inv;
    }
    cam->Source.x = pos->x;
    cam->Source.y = pos->y;
    cam->Source.z = pos->z;
    cam->Source.pad = pos->pad;
    cam->Up.x = GameSin(roll);
    cam->Up.y = 0.0f;
    f32 sRoll = GameCos(roll);
    cam->Up.z = sRoll;

    f32 rx = cam->Front.y * sRoll;
    f32 ry = -cam->Front.x * cam->Up.z + cam->Front.z * cam->Up.x;
    f32 rz = cam->Front.x * cam->Up.y - cam->Front.y * cam->Up.x;
    len2 = rx * rx + ry * ry + rz * rz;
    if (len2 <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }
    cam->Up.x = ry * cam->Front.z - rz * cam->Front.y;
    cam->Up.z = rx * cam->Front.y - ry * cam->Front.x;
    cam->Up.y = -rx * cam->Front.z + rz * cam->Front.x;
    if (cam->Front.x == 0.0f && cam->Front.y == 0.0f) {
        cam->Front.y = 0.0001f;
        cam->Front.x = 0.0001f;
    }
    rx = cam->Front.y * cam->Up.z - cam->Front.z * cam->Up.y;
    ry = -cam->Front.x * cam->Up.z + cam->Front.z * cam->Up.x;
    rz = cam->Front.x * cam->Up.y - cam->Front.y * cam->Up.x;
    len2 = rx * rx + ry * ry + rz * rz;
    if (len2 <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }
    cam->Up.x = ry * cam->Front.z - rz * cam->Front.y;
    cam->Up.z = rx * cam->Front.y - ry * cam->Front.x;
    cam->Up.y = -rx * cam->Front.z + rz * cam->Front.x;

    cam->FOV = fov;
    RwCameraSetNearClipPlane(nearClip, Scene_camera);
    StoreObbeCamState(cam);
    gCamera2_00488FD8 = m_FrameCounter;
    AdvanceObbeCamNoise(noiseScale, noise);
    f32 r2 = noise->m_vecAngle.z * noiseScale;

    fx = cam->Front.x;
    fy = cam->Front.y;
    fz = cam->Front.z;
    f32 ny = noise->m_matrix.up.x * fx + noise->m_matrix.up.y * fy + noise->m_matrix.up.z * fz;
    f32 nz = noise->m_matrix.at.x * fx + noise->m_matrix.at.y * fy + noise->m_matrix.at.z * fz;
    f32 nx = noise->m_matrix.right.x * fx + noise->m_matrix.right.y * fy + noise->m_matrix.right.z * fz;
    cam->Front.x = nx;
    cam->Front.y = ny;
    cam->Front.z = nz;
    len2 = nx * nx + ny * ny + nz * nz;
    if (len2 <= 0.0f) {
        cam->Front.x = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        cam->Front.x = nx * inv;
        cam->Front.y = ny * inv;
        cam->Front.z = nz * inv;
    }
    cam->Source.x = pos->x;
    cam->Source.y = pos->y;
    cam->Source.z = pos->z;
    cam->Source.pad = pos->pad;
    cam->Up.x = GameSin(r2);
    sRoll = GameCos(r2);
    cam->Up.z = sRoll;
    cam->Up.y = 0.0f;

    rx = cam->Front.y * sRoll;
    ry = -cam->Front.x * sRoll + cam->Front.z * cam->Up.x;
    rz = -(cam->Front.y * cam->Up.x);
    len2 = rx * rx + ry * ry + rz * rz;
    if (len2 <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }
    cam->Up.x = ry * cam->Front.z - rz * cam->Front.y;
    cam->Up.y = -rx * cam->Front.z + rz * cam->Front.x;
    cam->Up.z = rx * cam->Front.y - ry * cam->Front.x;
    if (cam->Front.x == 0.0f && cam->Front.y == 0.0f) {
        cam->Front.y = 0.0001f;
        cam->Front.x = 0.0001f;
    }
    rx = cam->Front.y * cam->Up.z - cam->Front.z * cam->Up.y;
    ry = -cam->Front.x * cam->Up.z + cam->Front.z * cam->Up.x;
    rz = cam->Front.x * cam->Up.y - cam->Front.y * cam->Up.x;
    len2 = rx * rx + ry * ry + rz * rz;
    if (len2 <= 0.0f) {
        rx = 1.0f;
    } else {
        f32 inv = 1.0f / sqrtf_ps2(len2);
        rx *= inv;
        ry *= inv;
        rz *= inv;
    }
    cam->Up.x = ry * cam->Front.z - rz * cam->Front.y;
    cam->Up.y = -rx * cam->Front.z + rz * cam->Front.x;
    cam->Up.z = rx * cam->Front.y - ry * cam->Front.x;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003825a8);
#endif

#ifdef NON_MATCHING
void RandomizeObbeCamFixedParams(CObbeCamFixedData* data) {
    data->m_fForwardOffset *= RandFloat01() * 1.4f + 0.1f;
    data->m_fBackwardOffset *= RandFloat01() * 0.5f + 0.5f;
    data->m_fHeightOffset *= RandFloat01() * 0.5f + 0.5f;
    data->m_fLateralOffset *= RandFloat01() * 0.5f + 0.5f;
    data->m_fIntroFovFraction *= RandFloat01() * 1.5f + 0.5f;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00382e30);
#endif

#ifdef NON_MATCHING
void ResetObbeCamFixedData(CObbeCamFixedData* data) {
    data->m_nCollisionCounter = data->m_nCollisionCounterMax;
    data->m_nStopFramesRemaining = data->m_nStopFrames;
    data->m_fFovRange = data->m_fInitialFov - data->m_fCruiseFov;
    data->m_bFovBlendActive = 0;
    data->m_bStopped = 0;
    data->m_bRecoveryActive = 0;
    data->m_bCollisionDetected = 0;
    data->m_bSkipIntroFovBlend = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00382f08);
#endif

#ifdef NON_MATCHING
void InitObbeCamFixedData(CObbeCamFixedData* data) {
    data->m_fBackwardOffset = 30.0f;
    data->m_fHeightOffset = 55.0f;
    data->m_fLateralOffset = 50.0f;
    data->m_fIntroFovFraction = 0.05f;
    data->m_fInitialFov = 70.0f;
    data->m_fCruiseFov = 22.0f;
    data->m_fChaseSpeedScale = 1.0f;
    data->m_nStopFrames = 30;
    data->m_nCandidateAttempts = 8;
    data->m_nCollisionCounterMax = 10;
    data->m_fMinTargetDist = 60.0f;
    data->m_fMaxTargetDist = 110.0f;
    data->m_fFovDistancePenalty = 10.0f;
    data->m_fMinCameraDistance = 5.0f;
    data->m_fCandidateRadius = 12.0f;
    data->m_fFovBlendStartFraction = 0.75f;
    data->m_nFovBlendDurationMs = 4000;
    data->m_fForwardOffset = 50.0f;
    data->m_fRollSpeed = 0.0f;
    data->m_fNearClip = 10.0f;
    ResetObbeCamFixedData(data);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00382f40);
#endif

#ifdef NON_MATCHING
s32 Process_ObbeCamFixed(CCam* cam) __asm__("FUN_00383028");

// CCam fixed mode 0x30 (OBBE slot 0x14): procedural fixed camera that picks
// randomized candidate positions around the target vehicle and blends between them.
s32 Process_ObbeCamFixed(CCam* cam) {
    CObbeCamFixedData& data = g_ObbeCamFixedData;

    gCamera2_006F4D64 = 0;
    GetRandomNumber();
    CEntity* target = cam->CamTargetEntity;
    if (target == NULL || !target->IsVehicle()) {
        return 0;
    }

    CEntity* ent1;
    CEntity* ent2;
    CVectorPad pos;
    CVectorPad prevPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    CVectorPad moveSpeed;
    f32 moveMag;
    CVectorPad turnSpeed;
    f32 turnMag;
    GetObbeCamTargetData(cam, &ent1, &ent2, &pos, &prevPos, &up, &right, &front,
                         &moveSpeed, &moveMag, &turnSpeed, &turnMag, NULL);

    s32 curTime = m_snTimeInMilliseconds;
    if (gCamera2_00489084 != 0x30 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00488FDC = m_snTimeInMilliseconds;
        gCamera2_00488FE0 = m_snTimeInMilliseconds + gCamera2_00488FE8;
        gCamera2_00489084 = 0x30;
        gCamera2_00489060[0] = 0;
        InitObbeCamFixedData(&data);
        ResetObbeCamFixedData(&data);
        RandomizeObbeCamFixedParams(&data);
        ResetObbeCamNoise(&g_ObbeCamNoise[0]);

        s32 found = 0;
        for (s32 i = 0; i < data.m_nCandidateAttempts; i++) {
            f32 dx = data.m_fForwardOffset * front.x;
            f32 dy = data.m_fForwardOffset * front.y;
            f32 dz = data.m_fForwardOffset * front.z;
            data.m_vecCandidatePosA.x = pos.x + dx;
            data.m_vecCandidatePosA.y = pos.y + dy;
            data.m_vecCandidatePosA.z = pos.z + dz + data.m_fHeightOffset;
            data.m_vecCandidatePosB.x = pos.x - data.m_fBackwardOffset * front.x;
            data.m_vecCandidatePosB.y = pos.y - data.m_fBackwardOffset * front.y;
            data.m_vecCandidatePosB.z =
                pos.z - data.m_fBackwardOffset * front.z + data.m_fHeightOffset;

            f32 s1 = (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) ? -1.0f : 1.0f;
            f32 s2 = (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) ? -1.0f : 1.0f;
            data.m_vecCandidatePosB.y += s1 * data.m_fLateralOffset * right.y;
            data.m_vecCandidatePosB.x += s1 * data.m_fLateralOffset * right.x;
            data.m_vecCandidatePosA.y += s2 * data.m_fLateralOffset * right.y;
            data.m_vecCandidatePosA.x += s2 * data.m_fLateralOffset * right.x;

            CVectorPad testPos = data.m_vecCandidatePosB;
            if (CWorld_TestSphereAgainstWorld(data.m_fCandidateRadius, &testPos, 0, 1, 1, 0, 0, 0, 0) == 0) {
                CColPoint colPoint;
                CEntity* hitEntity;
                s32 hit = CWorld_ProcessLineOfSight(&pos, &data.m_vecCandidatePosB, &colPoint, &hitEntity,
                                       1, 1, 0, 0);
                CWorld_pIgnoreEntity = 0;
                if (hit != 1) {
                    found = 1;
                    break;
                }
            }
        }
        if (found == 0) {
            ResetObbeCamFixedData(&data);
            gCamera2_00489060[0] = 1;
            return 0;
        }
        data.m_bSkipIntroFovBlend = (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0);
        data.m_bFovBlendActive = (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0);
    }
    if (gCamera2_00489060[0] != 0) {
        return 0;
    }

    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);
    prevPos.x = data.m_vecCandidatePosB.x +
                t * (data.m_vecCandidatePosA.x - data.m_vecCandidatePosB.x);
    prevPos.y = data.m_vecCandidatePosB.y +
                t * (data.m_vecCandidatePosA.y - data.m_vecCandidatePosB.y);
    prevPos.z = data.m_vecCandidatePosB.z +
                t * (data.m_vecCandidatePosA.z - data.m_vecCandidatePosB.z);

    pos.x += front.x + data.m_fChaseSpeedScale * moveMag * front.x;
    pos.y += front.y + data.m_fChaseSpeedScale * moveMag * front.y;
    pos.z += front.z + data.m_fChaseSpeedScale * moveMag * front.z;

    f32 dx = pos.x - prevPos.x;
    f32 dy = pos.y - prevPos.y;
    f32 dist2d = sqrtf_ps2(dx * dx + dy * dy);
    if (dist2d < data.m_fMinCameraDistance) {
        f32 inv = 1.0f / dist2d;
        prevPos.y = pos.y - (dy * inv) * data.m_fMinCameraDistance;
        prevPos.x = pos.x - (dx * inv) * data.m_fMinCameraDistance;
    }

    f32 fov = data.m_fCruiseFov;
    if (t < data.m_fIntroFovFraction && data.m_bSkipIntroFovBlend == 0) {
        f32 c = GameSin((270.0f - t * (1.0f / data.m_fIntroFovFraction) * 180.0f) *
                             0.017453294f);
        fov = data.m_fInitialFov + (c + 1.0f) * (data.m_fCruiseFov - data.m_fInitialFov) * 0.5f;
    }

    f32 ddx = prevPos.x - pos.x;
    f32 ddy = prevPos.y - pos.y;
    f32 ddz = prevPos.z - pos.z;
    f32 d3 = sqrtf_ps2(ddx * ddx + ddy * ddy + ddz * ddz);
    f32 sub = 0.0f;
    if (data.m_fMinTargetDist < d3) {
        f32 u = (d3 - data.m_fMinTargetDist) / (data.m_fMaxTargetDist - data.m_fMinTargetDist);
        if (u < 0.0f) {
            u = 0.0f;
        } else if (u >= 1.0f) {
            u = 1.0f;
        }
        sub = (GameSin((270.0f - u * 180.0f) * 0.017453294f) + 1.0f) *
              data.m_fFovDistancePenalty * 0.5f;
    }
    fov -= sub;

    f32 roll = t * data.m_fRollSpeed;
    if (data.m_bRecoveryActive == 0 &&
        CWorld_TestSphereAgainstWorld(gCamera2_00489088, &prevPos, 0, 1, 1, 0, 0, 0, 0) == 0) {
        // No recovery needed.
    } else {
        if (gCamera2_006F4420 == 0) {
            gCamera2_006F4420 = 1;
        }
        if (data.m_bRecoveryActive == 0) {
            gCamera2_00489090 = 100;
            g_ObbeCamFixedAnchorPos = prevPos;
            data.m_bRecoveryActive = 1;
        }
        if (gCamera2_00489090 < 0) {
            gCamera2_00489060[0] = 1;
            gCamera2_00489090--;
            return 0;
        }
        prevPos.x = g_ObbeCamFixedAnchorPos.x +
                    gCamera2_0048908C * (prevPos.x - g_ObbeCamFixedAnchorPos.x);
        prevPos.y = g_ObbeCamFixedAnchorPos.y +
                    gCamera2_0048908C * (prevPos.y - g_ObbeCamFixedAnchorPos.y);
        prevPos.z = g_ObbeCamFixedAnchorPos.z +
                    gCamera2_0048908C * (prevPos.z - g_ObbeCamFixedAnchorPos.z);
        gCamera2_00489090--;
    }

    if (data.m_bStopped == 0) {
        CColPoint colPoint;
        CEntity* hitEntity;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &prevPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        CWorld_pIgnoreEntity = 0;
        if (hit == 1) {
            data.m_bCollisionDetected = 1;
            if (data.m_bFovBlendActive == 0) {
                s32 thr = data.m_nCollisionCounterMax;
                if (thr < 0) {
                    thr += 3;
                }
                if (data.m_nCollisionCounter < (thr >> 2)) {
                    data.m_bFovBlendActive = 1;
                    data.m_nFovBlendEndTime = curTime + data.m_nFovBlendDurationMs;
                    data.m_nFovBlendStartTime = curTime;
                    data.m_fFovBlendStart = fov;
                }
            }
            data.m_nCollisionCounter--;
            if (data.m_nCollisionCounter == -1) {
                data.m_vecStoppedPos = pos;
                data.m_bStopped = 1;
            }
        } else {
            data.m_nCollisionCounter++;
            if (data.m_nCollisionCounter > data.m_nCollisionCounterMax) {
                data.m_nCollisionCounter = data.m_nCollisionCounterMax;
            }
        }
    } else {
        data.m_nStopFramesRemaining--;
        pos = data.m_vecStoppedPos;
        if (data.m_nStopFramesRemaining == -1) {
            gCamera2_00489060[0] = 1;
            return 0;
        }
    }

    if (data.m_bFovBlendActive == 0 && data.m_fFovBlendStartFraction <= t) {
        data.m_bFovBlendActive = 1;
        data.m_nFovBlendEndTime = curTime + data.m_nFovBlendDurationMs;
        data.m_nFovBlendStartTime = curTime;
        data.m_fFovBlendStart = fov;
    }
    if (data.m_bFovBlendActive != 0) {
        f32 u = ((f32)curTime - (f32)data.m_nFovBlendStartTime) /
                ((f32)data.m_nFovBlendEndTime - (f32)data.m_nFovBlendStartTime);
        if (u < 0.0f) {
            u = 0.0f;
        } else if (u >= 1.0f) {
            u = 1.0f;
        }
        fov = data.m_fFovBlendStart +
              (GameSin((270.0f - u * 180.0f) * 0.017453294f) + 1.0f) *
                  (data.m_fInitialFov - data.m_fFovBlendStart) * 0.5f;
    }

    if (CheckObbeCamFrame(t, cam, 0x14, &prevPos, &pos, 0) == 0) {
        SetObbeCamView(roll, fov, data.m_fNearClip, 1.0f, cam, &prevPos, &pos);
        return 1;
    }
    gCamera2_00489060[0] = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00383028);
#endif

#ifdef NON_MATCHING
s32 IsLampPostModel(u32 modelId) __asm__("FUN_00383c18");

s32 IsLampPostModel(u32 modelId) {
    const u16* modelIndices = gpModelIndices;
    return modelId == modelIndices[0x0A / 2] || modelId == modelIndices[0x0C / 2] ||
           modelId == modelIndices[0x0E / 2] || modelId == modelIndices[0xB8 / 2] ||
           modelId == modelIndices[0xE2 / 2] || modelId == modelIndices[0x12 / 2] ||
           modelId == modelIndices[0x14 / 2] || modelId == modelIndices[0xE8 / 2] ||
           modelId == modelIndices[0x06 / 2] || modelId == modelIndices[0x08 / 2];
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00383c18);
#endif

#ifdef NON_MATCHING
} // extern "C"

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam fixed mode 0x31 (OBBE slot 0x15): lamppost-mounted cinematic camera tracking a vehicle.
s32 CCam::Process_ObbeLampPost(s32 flag) {
    (void)flag;
    gCamera2_006F4D64 = 0;
    if (CamTargetEntity == NULL || !CamTargetEntity->IsVehicle()) {
        gCamera2_006F4D64 = 0;
        return 0;
    }

    void* ent1;
    void* ent2;
    CVectorPad pos;
    CVectorPad prevPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    f32 moveSpeed[4];
    f32 moveMag;
    f32 turnSpeed[4];
    f32 turnMag;
    u8 scratch[16];
    GetObbeCamTargetData((u8*)this, &ent1, &ent2, (u32*)&pos, (u32*)&prevPos, (u32*)&up, (u32*)&right,
                 (u32*)&front, moveSpeed, &moveMag, turnSpeed, &turnMag, (s32)scratch);

    s32 curTime = m_snTimeInMilliseconds;
    if (gCamera2_006F4440 == 0) {
        gCamera2_006F4440 = 1;
    }
    if (gCamera2_006F4448 == 0) {
        gCamera2_006F4448 = 1;
        gCamera2_006F4444 = gCamera2_00489094;
    }

    if (gCamera2_00489084 != 0x31 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00489084 = 0x31;
        gCamera2_006F4444 = gCamera2_00489094;
        gCamera2_00489060[1] = 0;
        gCamera2_00488FE0 = curTime + gCamera2_00488FEC;
        gCamera2_00488FDC = curTime;
        ResetObbeCamNoise((f32*)g_ObbeCamNoise);

        f32 minDist = 10000.0f;
        CVectorPad searchPos;
        searchPos.x = pos.x + gCamera2_00489098 * front.x;
        searchPos.y = pos.y + gCamera2_00489098 * front.y;
        searchPos.z = pos.z + gCamera2_00489098 * front.z;

        s16 count;
        CEntity* entities[15];
        CWorld_FindObjectsInRange(gCamera2_00489098, (const CVector*)&searchPos, 1, &count, 15, entities, 0, 0, 0, 1, 1, 0);

        CEntity* bestEnt = NULL;
        for (s16 i = 0; i < count; i++) {
            CEntity* ent = entities[i];
            if (ent->m_matrix.at.z > 0.9f && IsLampPostModel(ent->m_nModelIndex) != 0) {
                f32 dx = ent->m_matrix.pos.x - pos.x;
                f32 dy = ent->m_matrix.pos.y - pos.y;
                f32 dist2d = sqrtf_ps2(dx * dx + dy * dy);
                if (dist2d < minDist && gCamera2_0048909C < dist2d) {
                    CBaseModelInfo* mi = ((CBaseModelInfo**)ms_modelInfoPtrs)[ent->m_nModelIndex];
                    CColModel* colModel = (CColModel*)mi->m_pColModel;
                    CVectorPad maxPt;
                    CopyVec4(maxPt, colModel->m_boundBox.m_vecMax);

                    CVectorPad lampPos = TransformPoint(ent->m_matrix, maxPt);
                    lampPos.pad = 0.0f;
                    CColModel* colModel2 = (CColModel*)((CBaseModelInfo**)ms_modelInfoPtrs)[ent->m_nModelIndex]->m_pColModel;
                    lampPos.z -= colModel2->m_boundBox.m_vecMax.z;
                    lampPos.z += colModel2->m_boundBox.m_vecMin.z * 0.5f;

                    CVectorPad dir;
                    dir.x = lampPos.x - pos.x;
                    dir.y = lampPos.y - pos.y;
                    dir.z = lampPos.z - pos.z;
                    NormaliseVec(dir);
                    dir.x += pos.x;
                    dir.y += pos.y;
                    dir.z += pos.z;

                    if (gCamera2_004890A0 > 0.0f && CWorld_GetIsLineOfSightClear(&lampPos, &dir, 1, 0, 0, 0, 0, 1) != 0) {
                        bestEnt = ent;
                        minDist = dist2d;
                        f32* savedPos = &gCamera2_006F4430;
                        savedPos[0] = lampPos.x;
                        savedPos[1] = lampPos.y;
                        savedPos[2] = lampPos.z;
                        ((u32*)savedPos)[3] = *(u32*)&lampPos.pad;
                        CopyVec4(prevPos, lampPos);
                    }
                }
            }
        }
        if (bestEnt == NULL) {
            gCamera2_00489060[1] = 1;
            return 0;
        }
    }

    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);
    if (gCamera2_00489060[1] == 0) {
        f32* savedPos = &gCamera2_006F4430;
        CVectorPad dir;
        dir.x = pos.x - savedPos[0];
        dir.y = pos.y - savedPos[1];
        dir.z = pos.z - savedPos[2];
        NormaliseVec(dir);
        prevPos.x = savedPos[0] + gCamera2_004890A4 * dir.x;
        prevPos.y = savedPos[1] + gCamera2_004890A4 * dir.y;
        prevPos.z = savedPos[2] + gCamera2_004890A4 * dir.z;
        *(u32*)&prevPos.pad = ((u32*)savedPos)[3];
    }

    f32 dx = pos.x - prevPos.x;
    f32 dy = pos.y - prevPos.y;
    f32 dz = pos.z - prevPos.z;
    f32 r = sqrtf_ps2(dx * dx + dy * dy + dz * dz) / gCamera2_004890A8;
    if (r < 0.0f) {
        r = 0.0f;
    } else if (r >= 1.0f) {
        r = 1.0f;
    }
    f32 fov = gCamera2_004890AC + (GameSin((270.0f - r * 180.0f) * 0.017453294f) + 1.0f) *
                               (gCamera2_004890B0 - gCamera2_004890AC) * 0.5f;
    if (t < gCamera2_004890B4) {
        f32 u = t / gCamera2_004890B4;
        if (u < 0.0f) {
            u = 0.0f;
        } else if (u >= 1.0f) {
            u = 1.0f;
        }
        fov = gCamera2_004890B8 + (GameSin((270.0f - u * 180.0f) * 0.017453294f) + 1.0f) *
                               (fov - gCamera2_004890B8) * 0.5f;
    }

    if (CheckObbeCamFrame(t, this, 0x15, &prevPos, &pos, 0) != 0) {
        gCamera2_00489060[1] = 1;
        return 0;
    }

    {
        u8 col[64];
        u8 entTmp[16];
        CWorld_pIgnoreEntity = (u32)ent1;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &prevPos, col, entTmp, 1, 1, 0, 0);
        CWorld_pIgnoreEntity = 0;
        if (hit == 1) {
            gCamera2_006F4444--;
            if (gCamera2_006F4444 == -1) {
                gCamera2_00489060[1] = 1;
                return 0;
            }
        } else {
            s32 old = gCamera2_006F4444;
            gCamera2_006F4444 = old + 1;
            if (gCamera2_00489094 < old) {
                gCamera2_006F4444 = gCamera2_00489094;
            }
        }
    }

    f32 p4 = sqrtf_ps2(moveSpeed[0] * moveSpeed[0] + moveSpeed[1] * moveSpeed[1] + moveSpeed[2] * moveSpeed[2]) *
             gCamera2_004890BC;
    if (p4 < gCamera2_004890C0) {
        p4 = gCamera2_004890C0;
    }
    if (p4 < 0.0f) {
        p4 = 0.0f;
    } else if (p4 > 1.0f) {
        p4 = 1.0f;
    }
    SetObbeCamView(0.0f, fov, fov * -0.13857143f + 10.0f, p4, (u8*)this, (f32*)&prevPos, (f32*)&pos);
    return 1;
}

extern "C" {

s32 CheckObbeCam21(u8* cam, s32 flag) {
    return ((CCam*)cam)->Process_ObbeLampPost(flag);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00383ca8);
#endif
#ifdef NON_MATCHING
} // extern "C"

// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam fixed mode 0x32 (OBBE slot 0x16): camera sweeping between two lampposts tracking a vehicle.
s32 CCam::Process_ObbeTwoLampPosts(s32 flag) {
    (void)flag;
    gCamera2_006F4D64 = 0;
    if (CamTargetEntity == NULL || !CamTargetEntity->IsVehicle()) {
        gCamera2_006F4D64 = 0;
        return 0;
    }

    void* ent1;
    void* ent2;
    CVectorPad pos;
    CVectorPad prevPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    f32 moveSpeed[4];
    f32 moveMag;
    f32 turnSpeed[4];
    f32 turnMag;
    u8 scratch[16];
    GetObbeCamTargetData((u8*)this, &ent1, &ent2, (u32*)&pos, (u32*)&prevPos, (u32*)&up, (u32*)&right,
                 (u32*)&front, moveSpeed, &moveMag, turnSpeed, &turnMag, (s32)scratch);

    s32 curTime = m_snTimeInMilliseconds;
    if (gCamera2_006F4470 == 0) {
        gCamera2_006F4470 = 1;
    }
    if (gCamera2_006F4478 == 0) {
        gCamera2_006F4478 = 1;
        gCamera2_006F4474 = gCamera2_004890C4;
    }

    if (gCamera2_00489084 != 0x32 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00489060[2] = 0;
        gCamera2_00489084 = 0x32;
        gCamera2_00488FDC = curTime;
        gCamera2_006F4474 = gCamera2_004890C4;
        gCamera2_00488FE0 = curTime + ((s32*)&gCamera2_00488FE8)[2];
        ResetObbeCamNoise((f32*)g_ObbeCamNoise);

        u8 tmpBuf[16];
        ZeroMemory(tmpBuf, 0, 8);

        CVectorPad off1;
        off1.x = gCamera2_004890C8 * front.x;
        off1.y = gCamera2_004890C8 * front.y;
        off1.z = gCamera2_004890C8 * front.z;
        CVectorPad search1;
        search1.x = pos.x + gCamera2_004890D4 * off1.x;
        search1.y = pos.y + gCamera2_004890D4 * off1.y;
        search1.z = pos.z + gCamera2_004890D4 * off1.z;
        s16 rawCount1;
        CEntity* rawEnts1[127];
        CWorld_FindObjectsInRange(gCamera2_004890C8, (const CVector*)&search1, 1, &rawCount1, 127, rawEnts1, 0, 0, 0, 1, 1, 0);

        CVectorPad off2;
        off2.x = gCamera2_004890CC * front.x;
        off2.y = gCamera2_004890CC * front.y;
        off2.z = gCamera2_004890CC * front.z;
        CVectorPad search2;
        search2.x = pos.x - gCamera2_004890D8 * off2.x;
        search2.y = pos.y - gCamera2_004890D8 * off2.y;
        search2.z = pos.z - gCamera2_004890D8 * off2.z;
        s16 rawCount2;
        CEntity* rawEnts2[127];
        CWorld_FindObjectsInRange(gCamera2_004890CC, (const CVector*)&search2, 1, &rawCount2, 127, rawEnts2, 0, 0, 0, 1, 1, 0);

        s32 count1 = 0;
        CEntity* ents1[127];
        for (s32 i = 0; i < rawCount1; i++) {
            if (rawEnts1[i]->m_matrix.at.z > 0.9f && IsLampPostModel(rawEnts1[i]->m_nModelIndex) != 0) {
                ents1[count1++] = rawEnts1[i];
            }
        }

        s32 count2 = 0;
        CEntity* ents2[127];
        for (s32 i = 0; i < rawCount2; i++) {
            if (rawEnts2[i]->m_matrix.at.z > 0.9f && IsLampPostModel(rawEnts2[i]->m_nModelIndex) != 0) {
                ents2[count2++] = rawEnts2[i];
            }
        }

        bool found = false;
        for (s32 i = 0; i < count1 && !found; i++) {
            CEntity* e1 = ents1[i];
            if (e1->m_matrix.at.z > 0.9f && IsLampPostModel(e1->m_nModelIndex) != 0) {
                CBaseModelInfo* mi1 = ((CBaseModelInfo**)ms_modelInfoPtrs)[e1->m_nModelIndex];
                CColModel* col1 = (CColModel*)mi1->m_pColModel;
                CVectorPad maxPt1;
                CopyVec4(maxPt1, col1->m_boundBox.m_vecMax);

                CVectorPad p1 = TransformPoint(e1->m_matrix, maxPt1);
                p1.pad = 0.0f;

                CColModel* col1b = (CColModel*)((CBaseModelInfo**)ms_modelInfoPtrs)[e1->m_nModelIndex]->m_pColModel;
                f32 zSpan1 = (col1b->m_boundBox.m_vecMax.z - col1b->m_boundBox.m_vecMin.z * 0.5f) - 1.0f;
                p1.z -= zSpan1 * RandFloat01() + 1.0f;

                CVectorPad towardsCar;
                towardsCar.x = p1.x - pos.x;
                towardsCar.y = p1.y - pos.y;
                towardsCar.z = p1.z - pos.z;
                NormaliseVec(towardsCar);
                towardsCar.x += pos.x;
                towardsCar.y += pos.y;
                towardsCar.z += pos.z;

                if (gCamera2_004890DC > 0.0f && i < count2) {
                    for (s32 j = i + 1; j < count2 && !found; j++) {
                        CEntity* e2 = ents2[j];
                        if (e2->m_matrix.at.z > 0.9f && IsLampPostModel(e2->m_nModelIndex) != 0) {
                            CBaseModelInfo* mi1b = ((CBaseModelInfo**)ms_modelInfoPtrs)[e1->m_nModelIndex];
                            CColModel* col1c = (CColModel*)mi1b->m_pColModel;
                            CVectorPad maxPt2;
                            CopyVec4(maxPt2, col1c->m_boundBox.m_vecMax);

                            CVectorPad p2 = TransformPoint(e2->m_matrix, maxPt2);
                            p2.pad = 0.0f;

                            CColModel* col1d = (CColModel*)((CBaseModelInfo**)ms_modelInfoPtrs)[e1->m_nModelIndex]->m_pColModel;
                            f32 zSpan2 = (col1d->m_boundBox.m_vecMax.z - col1d->m_boundBox.m_vecMin.z * 0.5f) - 1.0f;
                            p2.z -= zSpan2 * RandFloat01() + 1.0f;

                            if (CWorld_GetIsLineOfSightClear(&p1, &p2, 1, 0, 0, 0, 0, 1) != 0 &&
                                CWorld_GetIsLineOfSightClear(&p2, &towardsCar, 1, 0, 0, 0, 0, 1) != 0) {
                                found = true;
                                f32* gp1 = &gCamera2_006F4450;
                                gp1[0] = p1.x;
                                gp1[1] = p1.y;
                                gp1[2] = p1.z;
                                ((u32*)gp1)[3] = *(u32*)&p1.pad;
                                gp1[4] = p2.x;
                                gp1[5] = p2.y;
                                gp1[6] = p2.z;
                                ((u32*)gp1)[7] = *(u32*)&p2.pad;
                                CopyVec4(prevPos, p1);
                            }
                        }
                    }
                }
            }
        }
        if (!found) {
            gCamera2_00489060[2] = 1;
            return 0;
        }
    }

    f32* gp1 = &gCamera2_006F4450;
    f32* gp2 = &gCamera2_006F4460;
    CVectorPad dir;
    dir.x = gp2[0] - gp1[0];
    dir.y = gp2[1] - gp1[1];
    dir.z = gp2[2] - gp1[2];
    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);
    NormaliseVec(dir);

    CVectorPad step;
    step.x = gCamera2_004890E0 * dir.x;
    step.y = gCamera2_004890E0 * dir.y;
    step.z = gCamera2_004890E0 * dir.z;
    CVectorPad endPt;
    endPt.x = gp1[0] + step.x * 2.0f;
    endPt.y = gp1[1] + step.y * 2.0f;
    endPt.z = gp1[2] + step.z * 2.0f;
    CVectorPad startPt;
    startPt.x = gp2[0] - step.x;
    startPt.y = gp2[1] - step.y;
    startPt.z = gp2[2] - step.z;

    f32 sweepPos[4];
    if (gCamera2_00489060[2] == 0) {
        f32 ang = (270.0f - t * 180.0f) * 0.017453294f;
        prevPos.x = startPt.x + (GameSin(ang) + 1.0f) * (endPt.x - startPt.x) * 0.5f;
        prevPos.y = startPt.y + (GameSin(ang) + 1.0f) * (endPt.y - startPt.y) * 0.5f;
        prevPos.z = startPt.z + (GameSin(ang) + 1.0f) * (endPt.z - startPt.z) * 0.5f;
        sweepPos[0] = prevPos.x;
        sweepPos[1] = prevPos.y;
        sweepPos[2] = prevPos.z;
    }

    if (CheckObbeCamFrame(t, this, 0x16, &prevPos, &pos, 0) != 0) {
        gCamera2_00489060[2] = 1;
        return 0;
    }

    {
        u8 entTmp[16];
        CWorld_pIgnoreEntity = (u32)ent1;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &prevPos, sweepPos, entTmp, 1, 1, 0, 0);
        CWorld_pIgnoreEntity = 0;
        if (hit == 1) {
            gCamera2_006F4474--;
            if (gCamera2_006F4474 == -1) {
                gCamera2_00489060[2] = 1;
                return 0;
            }
        } else {
            s32 old = gCamera2_006F4474;
            gCamera2_006F4474 = old + 1;
            if (gCamera2_004890C4 < old) {
                gCamera2_006F4474 = gCamera2_004890C4;
            }
        }
    }

    SetObbeCamView(0.0f, 70.0f, 0.3f, 0.0f, (u8*)this, (f32*)&prevPos, (f32*)&pos);
    return 1;
}

extern "C" {

s32 CheckObbeCam22(u8* cam, s32 flag) {
    return ((CCam*)cam)->Process_ObbeTwoLampPosts(flag);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003846c8);
#endif
#ifdef NON_MATCHING
s32 Process_ObbeFlyBy(CCam* cam) __asm__("FUN_003853f8");

// CCam fixed "fly-by" mode 0x33 (OBBE slot 0x17): picks a random LOS-clear camera spot near the player.
s32 Process_ObbeFlyBy(CCam* cam) {
    gCamera2_006F4D64 = 0;
    CEntity* target = cam->CamTargetEntity;
    if (target == NULL || !target->IsVehicle()) {
        return 0;
    }

    CEntity* ent1;
    CEntity* ent2;
    CVectorPad pos;
    CVectorPad camPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    CVectorPad moveSpeed;
    f32 moveMag;
    CVectorPad turnSpeed;
    f32 turnMag;
    CSphere boundSphere;
    GetObbeCamTargetData(cam, &ent1, &ent2, &pos, &camPos, &up, &right, &front,
                         &moveSpeed, &moveMag, &turnSpeed, &turnMag, &boundSphere);

    s32 curTime = m_snTimeInMilliseconds;
    if (gCamera2_006F4490 == 0) {
        gCamera2_006F4490 = 1;
    }
    if (gCamera2_00489084 != 0x33 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00489084 = 0x33;
        gCamera2_00488FE0 = curTime + gCamera2_00488FF4;
        gCamera2_00489060[3] = 0;
        gCamera2_00488FDC = curTime;
        s32 blocked = 0;
        for (s32 i = 0; i < gCamera2_004890E4; i++) {
            CColPoint colPoint;
            CEntity* hitEntity;
            camPos = pos;
            camPos.z = pos.z - gCamera2_004890E8;
            f32 half = gCamera2_004890EC * 0.5f;
            camPos.x += half + (gCamera2_004890EC - half) * RandFloat01();
            half = gCamera2_004890EC * 0.5f;
            camPos.y += half + (gCamera2_004890EC - half) * RandFloat01();
            CWorld_pIgnoreEntity = (u32)ent1;
            blocked = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0) ^ 1;
            CWorld_pIgnoreEntity = 0;
            if (blocked == 0) {
                g_ObbeCamFlyByPos = colPoint.m_vecPosition;
                g_ObbeCamFlyByPos.z += 2.0f;
                break;
            }
        }
        if (blocked != 0) {
            gCamera2_00489060[3] = 1;
            return 0;
        }
        gCamera2_004890F0 = (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0);
    }

    camPos = g_ObbeCamFlyByPos;
    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);
    f32 dx = g_ObbeCamFlyByPos.x - pos.x;
    f32 dy = g_ObbeCamFlyByPos.y - pos.y;
    f32 fov = 70.0f;
    if (sqrtf_ps2(dx * dx + dy * dy) < 5.0f) {
        gCamera2_00489060[3] = 1;
        return 0;
    }
    if (gCamera2_004890F0 != 0) {
        f32 ex = pos.x - g_ObbeCamFlyByPos.x;
        f32 ey = pos.y - g_ObbeCamFlyByPos.y;
        f32 ez = pos.z - g_ObbeCamFlyByPos.z;
        f32 r = sqrtf_ps2(ex * ex + ey * ey + ez * ez) / gCamera2_004890F4;
        if (0.0f <= r) {
            if (r >= 1.0f) {
                r = 1.0f;
            }
        } else {
            r = 0.0f;
        }
        fov = gCamera2_004890F8 + (GameSin((270.0f - r * 180.0f) * 0.017453294f) + 1.0f) *
                               (gCamera2_004890FC - gCamera2_004890F8) * 0.5f;
        if (t < gCamera2_00489100) {
            if (gCamera2_006F4498 == 0) {
                gCamera2_006F4494 = gCamera2_004890F8;
                gCamera2_006F4498 = 1;
            }
            f32 u = t / gCamera2_00489100;
            if (0.0f <= u) {
                if (u >= 1.0f) {
                    u = 1.0f;
                }
            } else {
                u = 0.0f;
            }
            fov = gCamera2_006F4494 + (GameSin((270.0f - u * 180.0f) * 0.017453294f) + 1.0f) *
                                   (fov - gCamera2_006F4494) * 0.5f;
        }
    }

    {
        CColPoint colPoint;
        CEntity* hitEntity;
        CWorld_pIgnoreEntity = (u32)ent1;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        CWorld_pIgnoreEntity = 0;
        if (gCamera2_006F44A0 == 0) {
            gCamera2_006F44A0 = 1;
            gCamera2_006F449C = gCamera2_00489104;
        }
        if (hit == 1) {
            gCamera2_006F449C--;
            if (gCamera2_006F449C == -1) {
                gCamera2_00489060[3] = 1;
                return 0;
            }
        } else {
            s32 old = gCamera2_006F449C;
            gCamera2_006F449C = old + 1;
            if (gCamera2_00489104 < old) {
                gCamera2_006F449C = gCamera2_00489104;
            }
        }
    }

    if (CheckObbeCamFrame(t, cam, 0x17, &camPos, &pos, 0) == 0) {
        SetObbeCamView(0.0f, fov, fov * -0.13857143f + 10.0f, 1.0f, cam, &camPos, &pos);
        return 1;
    }
    gCamera2_00489060[3] = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003853f8);
#endif

#ifdef NON_MATCHING
s32 ClearObbeCamStateA(void) __asm__("FUN_00385aa0");

s32 ClearObbeCamStateA(void) {
    gCamera2_006F4D64 = 0;
    return 0;
}
#else
s32 ClearObbeCamStateA(void) {
    gCamera2_006F4D64 = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ClearObbeCamStateB(void) __asm__("FUN_00385ab0");

s32 ClearObbeCamStateB(void) {
    gCamera2_006F4D64 = 0;
    return 0;
}
#else
s32 ClearObbeCamStateB(void) {
    gCamera2_006F4D64 = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
f32 ComputeObbeSinAngle(f32 currentTime, f32 startTime, f32 endTime, f32 cycles)
    __asm__("FUN_00385ac0");

extern "C" f32 GameSin(f32 angle);
f32 ComputeObbeSinAngle(f32 currentTime, f32 startTime, f32 endTime, f32 cycles) {
    return GameSin(((currentTime - startTime) / (endTime - startTime)) * cycles *
                        360.0f * 0.017453294f);
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00385ac0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam fixed mode 0x36 (OBBE slot 0x1A): orbiting side camera around the player.
s32 CheckObbeCam26(CCam* cam) {
    TheCamera.m_bUseNearClipScript = 0;
    CEntity* target = cam->CamTargetEntity;
    if (target == NULL || !target->IsVehicle()) {
        return 0;
    }

    CEntity* ent1;
    CEntity* ent2;
    CVectorPad pos;
    CVectorPad camPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    CVectorPad moveSpeed;
    f32 moveMag;
    CVectorPad turnSpeed;
    f32 turnMag;
    CSphere boundSphere;
    GetObbeCamTargetData(cam, &ent1, &ent2, &pos, &camPos, &up, &right, &front,
                         &moveSpeed, &moveMag, &turnSpeed, &turnMag, &boundSphere);

    s32 curTime = m_snTimeInMilliseconds;
    if (pos.z < gCamera2_0048910C) {
        gCamera2_00489078 = 1;
        return 0;
    }

    if (gCamera2_00489084 != 0x36 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00488FE0 = curTime + gCamera2_00489000;
        gCamera2_00489084 = 0x36;
        SetIgnoredCollisionEntity(ent1);
        gCamera2_00488FDC = curTime;
        gCamera2_00489060[6] = 0;

        CColPoint colPoint;
        CEntity* hitEntity;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        SetIgnoredCollisionEntity(NULL);
        if (hit != 0) {
            gCamera2_00489060[6] = 1;
            return 0;
        }

        gCamera2_006F44A4 = 1.0f;
        if (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) {
            gCamera2_006F44A4 = -gCamera2_006F44A4;
        }
        if (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) {
            gCamera2_00489108 = -1.0f;
        }
    } else if (GetObbeCamHeightAboveGround((CCamera*)cam) < gCamera2_00489110) {
        gCamera2_00489078 = 1;
        return 0;
    }

    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);

    CVectorPad frontN = front;
    NormaliseVec(frontN);
    CVectorPad rightN = right;
    NormaliseVec(rightN);
    rightN *= gCamera2_00489108;

    f32 s = t - 0.5f;
    f32 qx = s * (gCamera2_00489128 * up.x);
    f32 qy = s * (gCamera2_00489128 * up.y);
    f32 qz = s * (gCamera2_00489128 * up.z);

    CVectorPad base;
    base.x = pos.x + gCamera2_00489114 * frontN.x + gCamera2_00489118 * rightN.x +
             gCamera2_0048911C * up.x + gCamera2_006F44A4 * qx;
    base.y = pos.y + gCamera2_00489114 * frontN.y + gCamera2_00489118 * rightN.y +
             gCamera2_0048911C * up.y + gCamera2_006F44A4 * qy;
    base.z = pos.z + gCamera2_00489114 * frontN.z + gCamera2_00489118 * rightN.z +
             gCamera2_0048911C * up.z + gCamera2_006F44A4 * qz;

    f32 ang = ComputeObbeSinAngle((f32)curTime, (f32)gCamera2_00488FDC, (f32)gCamera2_00488FE0,
                                  (f32)gCamera2_00489124);
    camPos.x = base.x + ang * (gCamera2_00489120 * up.x);
    camPos.y = base.y + ang * (gCamera2_00489120 * up.y);
    camPos.z = base.z + ang * (gCamera2_00489120 * up.z);

    {
        CColPoint colPoint;
        CEntity* hitEntity;
        SetIgnoredCollisionEntity(ent1);
        s32 hit = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        SetIgnoredCollisionEntity(NULL);
        if (gCamera2_006F44AC == 0) {
            gCamera2_006F44AC = 1;
            gCamera2_006F44A8 = gCamera2_0048912C;
        }
        if (hit == 1) {
            gCamera2_006F44A8--;
            if (gCamera2_006F44A8 == -1) {
                gCamera2_00489060[6] = 1;
                return 0;
            }
        } else {
            s32 old = gCamera2_006F44A8;
            gCamera2_006F44A8 = old + 1;
            if (gCamera2_0048912C < old) {
                gCamera2_006F44A8 = gCamera2_0048912C;
            }
        }
    }

    if (CheckObbeCamFrame(t, cam, 0x1A, &camPos, &pos, 0) == 0) {
        SetObbeCamView(0.0f, 70.0f, 5.0f, 1.0f, cam, &camPos, &pos);
        return 1;
    }
    gCamera2_00489060[6] = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00385b10);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam fixed mode 0x37 (OBBE slot 0x1B): sweeping chase camera with randomized side/direction.
s32 CheckObbeCam27(CCam* cam) {
    gCamera2_006F4D64 = 0;
    CEntity* target = cam->CamTargetEntity;
    if (target == NULL || !target->IsVehicle()) {
        return 0;
    }

    CEntity* ent1;
    CEntity* ent2;
    CVectorPad pos;
    CVectorPad camPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    CVectorPad moveSpeed;
    f32 moveMag;
    CVectorPad turnSpeed;
    f32 turnMag;
    CSphere boundSphere;
    GetObbeCamTargetData(cam, &ent1, &ent2, &pos, &camPos, &up, &right, &front,
                         &moveSpeed, &moveMag, &turnSpeed, &turnMag, &boundSphere);

    s32 curTime = m_snTimeInMilliseconds;
    if (pos.z < gCamera2_00489134) {
        gCamera2_0048907C = 1;
        return 0;
    }

    if (gCamera2_00489084 != 0x37 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00489084 = 0x37;
        gCamera2_00488FE0 = curTime + gCamera2_00489004;
        SetIgnoredCollisionEntity(ent1);
        gCamera2_00489060[7] = 0;
        gCamera2_00488FDC = curTime;

        CColPoint colPoint;
        CEntity* hitEntity;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        SetIgnoredCollisionEntity(NULL);
        if (hit != 0) {
            gCamera2_00489060[7] = 1;
            return 0;
        }

        gCamera2_006F44B0 = 1.0f;
        if (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) {
            gCamera2_006F44B0 = -gCamera2_006F44B0;
        }
        gCamera2_006F44B4 = 1.0f;
        if (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) {
            gCamera2_006F44B4 = -gCamera2_006F44B4;
        }
        if (Camera2Fn_00443bc8(GetRandomNumber(), 2) == 0) {
            gCamera2_00489130 = -1.0f;
        }
    }

    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);

    CVectorPad frontN = front;
    NormaliseVec(frontN);
    CVectorPad rightN = right;
    NormaliseVec(rightN);

    f32 sFront = (t * -2.0f + 1.0f) * gCamera2_006F44B4;
    frontN *= sFront;
    f32 sRight = (1.0f - t) * gCamera2_00489130;
    rightN *= sRight;

    CVectorPad offFront = gCamera2_00489138 * frontN;
    CVectorPad offRight = gCamera2_0048913C * rightN;
    CVectorPad offUp = gCamera2_00489140 * up;
    camPos.x = pos.x + offFront.x + offRight.x + offUp.x;
    camPos.y = pos.y + offFront.y + offRight.y + offUp.y;
    camPos.z = pos.z + offFront.z + offRight.z + offUp.z;

    f32 ang = ComputeObbeSinAngle((f32)curTime, (f32)gCamera2_00488FDC, (f32)gCamera2_00488FE0,
                                  (f32)gCamera2_00489148);
    CVectorPad dUp = gCamera2_00489144 * up;
    camPos.x += ang * dUp.x;
    camPos.y += ang * dUp.y;
    camPos.z += ang * dUp.z;

    {
        CColPoint colPoint;
        CEntity* hitEntity;
        SetIgnoredCollisionEntity(ent1);
        u32 los = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0) ^ 1;
        SetIgnoredCollisionEntity(NULL);
        if (gCamera2_006F44BC == 0) {
            gCamera2_006F44BC = 1;
            gCamera2_006F44B8 = gCamera2_0048914C;
        }
        if (los == 0) {
            gCamera2_006F44B8--;
            if (gCamera2_006F44B8 == -1) {
                gCamera2_00489060[7] = 1;
                return 0;
            }
        } else {
            s32 old = gCamera2_006F44B8;
            gCamera2_006F44B8 = old + 1;
            if (gCamera2_0048914C < old) {
                gCamera2_006F44B8 = gCamera2_0048914C;
            }
        }
    }

    if (CheckObbeCamFrame(t, cam, 0x1B, &camPos, &pos, 0) == 0) {
        SetObbeCamView(0.0f, 70.0f, 5.0f, 1.0f, cam, &camPos, &pos);
        return 1;
    }
    gCamera2_00489060[7] = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003861d8);
#endif
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
// CCam fixed mode 0x38 (OBBE slot 0x1C): chase camera placed relative to the target's collision box.
s32 CheckObbeCam28(CCam* cam) {
    gCamera2_006F4D64 = 0;
    CEntity* target = cam->CamTargetEntity;
    if (target == NULL || !target->IsVehicle()) {
        return 0;
    }

    CEntity* ent1;
    CEntity* ent2;
    CVectorPad pos;
    CVectorPad camPos;
    CVectorPad up;
    CVectorPad right;
    CVectorPad front;
    CVectorPad moveSpeed;
    f32 moveMag;
    CVectorPad turnSpeed;
    f32 turnMag;
    CSphere boundSphere;
    GetObbeCamTargetData(cam, &ent1, &ent2, &pos, &camPos, &up, &right, &front,
                         &moveSpeed, &moveMag, &turnSpeed, &turnMag, &boundSphere);

    s32 curTime = m_snTimeInMilliseconds;
    if (pos.z < gCamera2_00489150) {
        gCamera2_00489080 = 1;
        return 0;
    }

    if (gCamera2_00489084 != 0x38 || gCamera2_00488FD8 < (u32)m_FrameCounter - 1U) {
        gCamera2_00488FE0 = curTime + gCamera2_00489008;
        gCamera2_00489084 = 0x38;
        SetIgnoredCollisionEntity(ent1);
        gCamera2_00489060[8] = 0;
        gCamera2_00488FDC = curTime;

        CColPoint colPoint;
        CEntity* hitEntity;
        s32 hit = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        SetIgnoredCollisionEntity(NULL);
        if (hit != 0) {
            gCamera2_00489060[8] = 1;
            return 0;
        }
    }

    CColModel* colModel =
        CModelInfo::ms_modelInfoPtrs[ent1->m_nModelIndex]->GetColModel();
    f32 height = colModel->m_boundBox.m_vecMax.y - colModel->m_boundBox.m_vecMin.y;
    gCamera2_00489154 = height;
    CVectorPad off = gCamera2_00489154 * front;
    CVectorPad off2 = gCamera2_00489158 * up;
    f32 t = (f32)(curTime - gCamera2_00488FDC) / (f32)(gCamera2_00488FE0 - gCamera2_00488FDC);

    camPos.x = pos.x + off.x + off2.x;
    camPos.y = pos.y + off.y + off2.y;
    camPos.z = pos.z + off.z + off2.z;

    {
        CColPoint colPoint;
        CEntity* hitEntity;
        SetIgnoredCollisionEntity(ent1);
        s32 hit = CWorld_ProcessLineOfSight(&pos, &camPos, &colPoint, &hitEntity, 1, 1, 0, 0);
        SetIgnoredCollisionEntity(NULL);
        if (gCamera2_006F44C4 == 0) {
            gCamera2_006F44C4 = 1;
            gCamera2_006F44C0 = gCamera2_0048915C;
        }
        if (hit == 1) {
            gCamera2_006F44C0--;
            if (gCamera2_006F44C0 == -1) {
                gCamera2_00489060[8] = 1;
                return 0;
            }
        } else {
            s32 old = gCamera2_006F44C0;
            gCamera2_006F44C0 = old + 1;
            if (gCamera2_0048915C < old) {
                gCamera2_006F44C0 = gCamera2_0048915C;
            }
        }
    }

    if (CheckObbeCamFrame(t, cam, 0x1C, &camPos, &pos, 0) == 0) {
        SetObbeCamView(0.0f, 70.0f, 5.0f, 1.0f, cam, &camPos, &pos);
        return 1;
    }
    gCamera2_00489060[8] = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_003868c0);
#endif

#ifdef NON_MATCHING
s32 CheckObbeCamFrame(f32 t, CCam* cam, s32 mode, CVectorPad* camPos, CVectorPad* targetPos,
                      s32 checkLos) {
    (void)t;
    s32 idx = mode - 0x14;
    if (gCamera2_00489060[idx] == 0) {
        bool inRange = false;
        f32 dist = sqrtf_ps2((targetPos->x - camPos->x) * (targetPos->x - camPos->x) +
                             (targetPos->y - camPos->y) * (targetPos->y - camPos->y) +
                             (targetPos->z - camPos->z) * (targetPos->z - camPos->z));
        if (gCamera2_00489010[idx] <= dist && dist <= gCamera2_00489038[idx]) {
            inRange = true;
        }

        u32 los = 1;
        if (checkLos != 0) {
            SetIgnoredCollisionEntity(cam->CamTargetEntity);
            CColPoint colPoint;
            CEntity* hitEntity;
            los = CWorld_ProcessLineOfSight(targetPos, camPos, &colPoint, &hitEntity, 1, 1, 0, 0) ^ 1;
            SetIgnoredCollisionEntity(NULL);
        }
        if (mode > 0x1C) {
            return 0;
        }
        if (mode < 0x14) {
            return 0;
        }
        if (!inRange) {
            return 1;
        }
        if (los == 0) {
            return 1;
        }
        if (m_snTimeInMilliseconds <= (u32)gCamera2_00488FE0) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00386d10);
#endif

void InitCameraSystem(s32 enabled, s32 command) __asm__("FUN_00386ea0");

#ifdef NON_MATCHING
void InitCameraSystem(s32 enabled, s32 command) {
    if (command == 0xFFFF && enabled != 0) {
        InitPlaceableBase(&TheCamera);
        for (s32 i = 2; i >= 0; i--) {
            TheCamera.Cams[i].Init();
        }
        TheCamera.m_nCameraMatrixFlags &= ~1ULL;
        TheCamera.m_pCameraMatrixRw = NULL;
        TheCamera.m_placeable.m_nFlags &= ~1ULL;
        TheCamera.m_placeable.m_pMatrix = NULL;
        InitCMBlur(&TheCamera.m_Blur);
        TheCamera.Init();
        for (s32 i = 5; i >= 0; i--) {
            g_ObbeCamNoise[i].m_nState90 = 0;
            g_ObbeCamNoise[i].m_nFlags98 &= ~1ULL;
            InitObbeCamNoise(&g_ObbeCamNoise[i]);
        }
        InitObbeCamFixedData(&g_ObbeCamFixedData);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00386ea0);
#endif

void Camera2Fn_00387020(void) {
    InitCameraSystem(1, 0xFFFF);
}

s32 ScriptSetTableEntryPair12(CRunningScript* script) __asm__("FUN_00387040");
#ifdef NON_MATCHING
s32 ScriptSetTableEntryPair12(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    Camera2Fn_003659d0(static_cast<s16>(ScriptParams[0]), ScriptParams[1], ScriptParams[2]);
    return 0;
}
#else
s32 Camera2Fn_00387040(u8* L) {
    Camera2Fn_00254b90(L, L + 0x10, 3, ScriptParams);
    Camera2Fn_003659d0((s16)ScriptParams[0], ScriptParams[1], ScriptParams[2]);
    return 0;
}
#endif

s32 ScriptSetTableEntryField0(CRunningScript* script) __asm__("FUN_00387090");
#ifdef NON_MATCHING
s32 ScriptSetTableEntryField0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    Camera2Fn_003659a8(static_cast<s16>(ScriptParams[0]), ScriptParams[1]);
    return 0;
}
#else
s32 Camera2Fn_00387090(u8* L) {
    Camera2Fn_00254b90(L, L + 0x10, 2, ScriptParams);
    Camera2Fn_003659a8((s16)ScriptParams[0], ScriptParams[1]);
    return 0;
}
#endif

s32 ScriptSetTableEntryPair45(CRunningScript* script) __asm__("FUN_003870e0");
#ifdef NON_MATCHING
s32 ScriptSetTableEntryPair45(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    Camera2Fn_003659f8(static_cast<s16>(ScriptParams[0]), ScriptParams[1], ScriptParams[2]);
    return 0;
}
#else
s32 Camera2Fn_003870e0(u8* L) {
    Camera2Fn_00254b90(L, L + 0x10, 3, ScriptParams);
    Camera2Fn_003659f8((s16)ScriptParams[0], ScriptParams[1], ScriptParams[2]);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptSetZoneFlag(CRunningScript* script) __asm__("FUN_00387130");
s32 ScriptSetZoneFlag(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    Camera2Fn_00365a20(static_cast<s16>(ScriptParams[0]), static_cast<u8>(ScriptParams[1]));
    return 0;
}
#else
s32 ScriptSetZoneFlag(u8* L) {
    Camera2Fn_00254b90(L, L + 0x10, 2, ScriptParams);
    Camera2Fn_00365a20((s16)ScriptParams[0], (u8)ScriptParams[1]);
    return 0;
}
__asm__(".balign 8\n");
#endif

s32 ScriptSetNavigationArrow(CRunningScript* script) __asm__("FUN_00387180");

#ifdef NON_MATCHING
s32 ScriptSetNavigationArrow(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    // The three float target coordinates are collected but unused by the original stub.
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/camera2", FUN_00387180);
#endif

#ifdef NON_MATCHING
s32 ScriptSetZoneParams(CRunningScript* script) __asm__("FUN_003871d8");
s32 ScriptSetZoneParams(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    Camera2Fn_00365b18(static_cast<s16>(ScriptParams[0]), static_cast<u16>(ScriptParams[1]), static_cast<u16>(ScriptParams[2]));
    return 0;
}
#else
s32 ScriptSetZoneParams(u8* L) {
    Camera2Fn_00254b90(L, L + 0x10, 3, ScriptParams);
    Camera2Fn_00365b18((s16)ScriptParams[0], (u16)ScriptParams[1], (u16)ScriptParams[2]);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptSetZoneFloatParam(CRunningScript* script) __asm__("FUN_00387228");
s32 ScriptSetZoneFloatParam(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    union {
        s32 i;
        f32 f;
    } value;
    value.i = ScriptParams[1];
    Camera2Fn_00365a60(static_cast<s16>(ScriptParams[0]), value.f);
    return 0;
}
#else
s32 ScriptSetZoneFloatParam(u8* L) {
    Camera2Fn_00254b90(L, L + 0x10, 2, ScriptParams);
    Camera2Fn_00365a60((s16)ScriptParams[0], *(f32*)&ScriptParams[1]);
    return 0;
}
__asm__(".balign 8\n");
#endif

} // extern "C"
