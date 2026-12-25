#include "common.h"
#include "CPhysical.h"
#include "CCamera.h"
#include "CRunningScript.h"
#include "CVector.h"
#include "CPool.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CPlayerInfo.h"
#include "CWeather.h"
#include "CTimer.h"
#include "CWorld.h"

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

static inline f32 Abs(f32 x) {
    return x < 0.0f ? -x : x;
}

static inline f32 MinF(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 MaxF(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline f32 ClampF(f32 v, f32 lo, f32 hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

struct CRunningScriptCompare {
    u8 pad_000[0x206];
    u16 m_nAndOrState;      // 0x206
    u8 pad_208;
    u8 m_bCondResult;       // 0x209
    u8 pad_20A[2];
    u8 m_bNotFlag;          // 0x20C
};

static inline void UpdateCompareFlag(u8* script, bool flag) {
    CRunningScriptCompare* rs = (CRunningScriptCompare*)script;
    if (rs->m_bNotFlag != 0) {
        flag = !flag;
    }
    u16 op = rs->m_nAndOrState;
    if (op == 0) {
        rs->m_bCondResult = flag ? 1 : 0;
    } else {
        rs->m_nAndOrState = op - 1;
        if (op < 9) {
            rs->m_bCondResult = (rs->m_bCondResult != 0) ? (flag ? 1 : 0) : 0;
        } else {
            rs->m_bCondResult = (rs->m_bCondResult == 0) ? (flag ? 1 : 0) : 1;
            if (rs->m_nAndOrState < 0x15) {
                rs->m_nAndOrState = 0;
            }
        }
    }
}

extern "C" {
    extern s32 gModelInfo __asm__("D_00481960");
    extern u8** ms_modelInfoPtrs __asm__("D_00486518");
    extern u8 D_00486F78;
    extern u8 D_00487400[8];
    extern s32 CTheScripts_ScriptSpace __asm__("D_0048741C");
    extern u8 D_00487468;
    extern s32* gThePaths __asm__("D_00487490");
    extern CPool* ms_pPedPool __asm__("D_00487A94");
    extern CPool* ms_pVehiclePool __asm__("D_00487A98");
    extern CPool* ms_pObjectPool __asm__("D_00487AA4");
    extern s32 D_00488050;
    extern s32 gObjectData __asm__("D_00488054");
    extern s16 D_004883AE;
    extern void* TheZones __asm__("D_00488C60");
    extern s32 CGame_nastyGame __asm__("D_00489F80");
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern f32 D_0048A150;
    extern u32 D_0048A17C;
    extern u32 D_0048A180;
    extern u32 D_0048A64C;
    extern s32 D_0048A65C;
    extern s32 D_0048A99C;
    extern s32 TheHud __asm__("D_0048F374");
    extern s32 D_0048F548;
    extern s32 gGameState __asm__("D_0048F820");
    extern u8 D_00490840[];
    extern char D_004B2C30[];
    extern u8 D_004B2CC8[];
    extern f32 D_004B2E68;
    extern const char D_004B2F38[];
    extern const char D_004B2F48[];
    extern f32 D_004C32DC;
    extern f32 D_004C32E0;
    extern f32 D_004C32E8;
    extern s32 D_004C32EC;
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8 CHud_m_HideRadar __asm__("D_004CD121");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern f32 Rain __asm__("D_004CD144");
    extern s32 CGameLogic_pShortCutTaxi __asm__("D_004CD358");
    extern s32 SafeHouseVisits __asm__("D_004CD480");
    extern s32 D_004CD558;
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern u8 CPlayerInfo_m_nMoney[] __asm__("D_004E49CC");
    extern u8 D_004E49E0[];
    extern u8 D_004E49E4[];
    extern u8 D_004E49E8[];
    extern u8 D_004E49EC[];
    extern u8 CPickups_aPickUps[] __asm__("D_004EA740");
    extern u8 D_004EA778;
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern u8 gFireManager[] __asm__("D_0051D7D0");
    extern u8 D_0051E290[];
    extern u8 D_0051E498[];
    extern u32 D_0051F750[];
    extern s32 D_0051E4B0;
    extern u8 D_0051E4D0;
    extern u8 D_0051E4D8;
    extern u8 D_0051F710[];
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern u8 D_006EDEC0[];
    extern s32 D_006EE018;
    extern u32 D_006F452C;
    extern u8 TheCamera_m_PlayerWeaponMode_Mode[] __asm__("D_006F4CC0");
    extern u8 gScriptCommandNames[] __asm__("D_0072A590");
    extern u8 CTheScripts_UsedObjectArray[] __asm__("D_0072A990");
    extern s32 D_00740C08;

    f32 lua_tonumber(void*, s32) __asm__("FUN_00109b90");
    s32 lua_toboolean(void*, s32) __asm__("FUN_00109be8");
    void lua_pushboolean(void*, s32) __asm__("FUN_0010a148");
    s32 IsPosInCurrentZone(void*) __asm__("FUN_0010d458");
    void FUN_001156a8(s32, s32);
    void CPed_Say(s32, s32) __asm__("FUN_00174a90");
    s32 FUN_00174fe0(s32);
    s32 FUN_00175000(s32);
    s32 FUN_00175050(void);
    void FUN_001753f0(void);
    void FUN_001753f8(void);
    void FUN_00175400(void);
    void FUN_00181ed8(s32);
    s32 FUN_0018ee48(void);
    void FUN_0018f450(s32, s32, s32);
    void CWorld_Remove(s32, s32) __asm__("FUN_0018fa50");
    void CWorld_FindObjectsInRange(f32, void*, s32, s16*, s32, s32*, s32, s32, s32) __asm__("FUN_00194858");
    f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
    void CWorld_StopAllLawEnforcersInTheirTracks(void) __asm__("FUN_00199a20");
    s32 IsCarModel(s32) __asm__("FUN_001a7e08");
    s32 IsPlaneModel(s32) __asm__("FUN_001a8100");
    void ClearDrunkBlur(void*) __asm__("FUN_001ad600");
    void SetPointGunAt(s32, s32, s32) __asm__("FUN_001d0198");
    void FUN_001d6e00(u32, s32, s32, s32, void*, s32);
    s32 CPickups_GenerateNewOne(void*, s32, u8, s32, s32, s32, s32) __asm__("FUN_001ddb38");
    s32 CPickups_IsPickUpPickedUp(s32) __asm__("FUN_001de078");
    void CPickups_RemovePickUp(s32) __asm__("FUN_001de0b8");
    s32 CPickups_WeaponForModel(s16) __asm__("FUN_001ddfe8");
    void CPickups_GetActualPickupIndex(s32) __asm__("FUN_001e2ce0");
    void FUN_001ed840(s32);
    void RemoveFromVehicle(s32) __asm__("FUN_001ee730");
    void DestroyPed(s32, s32) __asm__("FUN_001ee918");
    void FreeToPool(s32) __asm__("FUN_001eec70");
    void FUN_001eeca0(s32, s16);
    s32 CPed_OurPedCanSeeThisOne(s32, s32, s32) __asm__("FUN_001ef4c0");
    s32 IsLineOfSightClearTo(s32, s32, s32) __asm__("FUN_001ef590");
    void SetMoveState(s32, ...) __asm__("FUN_001ef918");
    void FUN_001f0b28(s32);
    void FUN_001f0bb0(s32);
    void FUN_001f0cb0(f32, s32, s32, s32, s32);
    void CPed_SetLookFlag(s32, s32, s32, s32, s32) __asm__("FUN_001f0d68");
    void FUN_001f16d0(s32);
    void FUN_001f4bf0(s32);
    s32 IsPedInControl(s32) __asm__("FUN_001fd9e0");
    void CRadar_Alloc(void) __asm__("FUN_00471a48");
    void ResetToIdle(s32) __asm__("FUN_00201dc0");
    void CPed_ResetPedState(s32) __asm__("FUN_00201ef0");
    void FUN_00201fd0(s32);
    void FUN_002038b0(s32);
    void CPed_SetLookTimer(s32, s32) __asm__("FUN_00203a70");
    void FUN_00203e90(u32, s32, void*);
    s32 FUN_00204c40(s32);
    void CPed_SetFleePos(s32, void*, s32) __asm__("FUN_00205a68");
    void CPed_SetFlee(s32, s32, s32) __asm__("FUN_00205c20");
    void CPed_SetWanderPath(s32, s32) __asm__("FUN_00206568");
    void FUN_00206ce8(s32);
    s32 FUN_0020ae78(s32);
    s32 FUN_0020afe0(s32);
    s32 IsPedPlayer(s32) __asm__("FUN_0020c310");
    s32 CPed_IsGangMember(s32) __asm__("FUN_0020c320");
    s32 IsPedPointerValid(s32) __asm__("FUN_0020c348");
    void CPed_RestoreHeadingRate(s32) __asm__("FUN_00210720");
    void FUN_00210a78(s32);
    s32 FUN_00213648(s32);
    void SetPedSeekPos(s32, s32) __asm__("FUN_00218500");
    void ClearNextPathNode(s32) __asm__("FUN_00218750");
    s32 CPed_HasNextPathNode(s32) __asm__("FUN_00218758");
    s32 CPed_GetSeekTarget(s32) __asm__("FUN_00218990");
    s32 GetThreatEntity(s32) __asm__("FUN_00218b38");
    void GetPedEventOrThreat(void*, s32) __asm__("FUN_00218b40");
    void SetPedState(s32, s32) __asm__("FUN_00219340");
    s32 IsPedInVehicle(s32) __asm__("FUN_00219d50");
    void PushLuaVector3Ptr(void*, void*) __asm__("FUN_0021a2b0");
    void ReadLuaVector3(void*, void*, s32, s32) __asm__("FUN_0021a2d8");
    s32 AppEventHandler(void) __asm__("FUN_0021f950");
    s32 SetWeaponCameraMode(s32) __asm__("FUN_00235c70");
    void SetWantedLevel(s32, s32) __asm__("FUN_002379c0");
    void CPed_SetWantedLevelNoDrop(s32, s32) __asm__("FUN_002379e0");
    void StartFreeAim(s32) __asm__("FUN_002394d8");
    s32 CanIKReachThisTarget(s32, void*, s32, s32) __asm__("FUN_0023a5a8");
    void ClearFreeAim(s32) __asm__("FUN_0023adc0");
    s32 IsPlayerInRemoteMode(s32) __asm__("FUN_00248d28");
    void CPlayerInfo_GetPos(void*, s32) __asm__("FUN_0024a0d8");
    void* FindPlayerCentreOfWorld(void) __asm__("FUN_0024a4d0");
    void SetPlayerFailedCriticalMission(s32) __asm__("FUN_0024a880");
    void CPlayerInfo_MakePlayerSafe(s32, s32) __asm__("FUN_0024a940");
    void CGameLogic_SetUpShortCut(s32, s32, void*, void*) __asm__("FUN_0024d658");
    void CGameLogic_ClearShortCut(void) __asm__("FUN_0024d728");
    void CGameLogic_AddShortCutPointAfterDeath(s32, void*) __asm__("FUN_0024e168");
    void CGameLogic_AddShortCutDropOffPointForMission(s32, void*) __asm__("FUN_0024e1d0");
    void CGameLogic_RemoveShortCutDropOffPointForMission(void) __asm__("FUN_0024e210");
    void CMissionCleanup_RemoveEntityFromList(void*, s32, s32, void*, s32) __asm__("FUN_00253de0");
#ifndef NON_MATCHING
    void FUN_00254b90(void*, void*, s32, void*);
#endif
    s32 CRunningScript_CollectNextParameterWithoutIncreasingPC(void*, s32) __asm__("FUN_00254dc8");
    void CRunningScript_StoreParameters(void*, void*, s32) __asm__("FUN_00254f70");
    void CTheScripts_RestorePlayerWeapons(void) __asm__("FUN_00255e70");
    void FUN_00266738(s32, s32, u32, u32, u32, u32, u32, u32);
    s32 FindNthNodeClosestToCoors(u32, void*, void*, s32, s32, s32, s32, s32) __asm__("FUN_00268cf0");
    void GetCarPathLinkNodes(void*, s32, void*, void*) __asm__("FUN_0026a2b0");
    void SwitchCarRoadsInArea(f32, f32, f32, f32, f32, f32, void*, u16) __asm__("FUN_0026a388");
    void FindNodeCoorsForScript(void*, void*, s32) __asm__("FUN_0026b200");
    s32 SpawnPlayerPreviewObject(f32, f32, f32, f32, s32) __asm__("FUN_00274740");
    void SetPlayerActionState(s32) __asm__("FUN_002749b8");
    s32 FUN_00283900(s32, s32);
    s32 GetPad(s32) __asm__("FUN_002852a8");
    s32 CDarkel_FrenzyOnGoing(void) __asm__("FUN_002a9e08");
    void ResetModelsKilledByPlayer(void) __asm__("FUN_002aa820");
    s32 QueryModelsKilledByPlayer(s32) __asm__("FUN_002aa850");
    void CFireManager_ExtinguishAllFires(void*) __asm__("FUN_002bf0e0");
    void CWeapon_Update(s32, s32, s32) __asm__("FUN_002ce018");
    s32 CWeapon_IsTypeMelee(s32) __asm__("FUN_002cea70");
    void CExplosion_AddExplosion(s32, s32, s32, void*, s32, s32, s32, s32) __asm__("FUN_002e1140");
    s32 FindNearestEmpireMapEntry(void*, void*) __asm__("FUN_002ef5e8");
    void DMAudio_PlayOneShot(s32, u32, void*, s32, s32) __asm__("FUN_002fa458");
    void Audio_SetState20E8(void*, u8, s32) __asm__("FUN_002fad18");
    void Timer2_SetFrameBuffer(s32, s32, s32, s32, s32, u32) __asm__("FUN_002f71a0");
    void Timer2_SetZBuffer(s32, s32, s32, s32) __asm__("FUN_002f72c8");
    void Timer2_FlushTexGsRegs(void) __asm__("FUN_002f7908");
    void CPed_SetDuck(s32, s32, s32) __asm__("FUN_0030a150");
    s32 FloatToInt(f32) __asm__("FUN_0030c984");
    f32 FUN_003181d0(void*, void*, void*, void*, void*);
    f32 FUN_00318528(void*, void*, void*, void*);
    void FUN_00318870(f32, f32, void*, void*, void*, void*, void*, void*, s32, s32);
    void CHud_SetItemToFlash(s32, s32) __asm__("FUN_0031f3f0");
    void CPhysical_ApplyTurnForce(s32, s32, f32, f32, f32, s32, s32) __asm__("FUN_00347e78");
    s32 CKeyGen_GetUppercaseKey(void*) __asm__("FUN_00366480");
    void* CTheZones_FindInfoZoneForPosition(void*, void*) __asm__("FUN_00367bb0");
    f32 NormaliseAngle(f32) __asm__("FUN_00369178");
    void CEntity_RegisterReference(s32, void*) __asm__("FUN_0036d480");
    void CleanUpOldReference(s32, void*) __asm__("FUN_0036d4f8");
    s32 WaterLevel_GetCurrentDisplayXOffset(void) __asm__("FUN_00370b18");
    s32 WaterLevel_GetDisplayXOffset(void) __asm__("FUN_00370b60");
    s32 WaterLevel_GetDisplayWidth(void) __asm__("FUN_00370b70");
    s32 WaterLevel_GetDisplayHeight(void) __asm__("FUN_00370b80");
    s32 WaterLevel_GetDisplayField58(void) __asm__("FUN_00370b90");
    s32 WaterLevel_GetDisplayFlags(void) __asm__("FUN_00370ba0");
    void SetWaterColorAndLevel(s32, void*) __asm__("FUN_00371730");
    void CCamera_Restore(void*) __asm__("FUN_0037bf30");
    void FUN_0037c488(void*, s32, s32, s32);
    s32 Using1stPersonWeaponMode(void*) __asm__("FUN_0037c568");
    void SetZoomValueCamStringScript(void*, s32) __asm__("FUN_0037c8e8");
    void TakeControl(void*, s32, s32, s32, s32) __asm__("FUN_0037dda0");
    s32 FUN_0038e168(s32, void*);
    void CPed_RestorePreviousState(s32) __asm__("FUN_00392f10");
    void CWanted_SetMaximumWantedLevel(s32) __asm__("FUN_003aace0");
    void SetSaveHeader(void*, s32, s32) __asm__("FUN_003ae8f8");
    s32 CMenuManager_GetIsMenuActive(s32) __asm__("FUN_003b5130");
    void CPed_SetObjectiveTimer(s32, s32) __asm__("FUN_003bb3d8");
    void SetPedObjectiveWithTarget(s32, s32, s32) __asm__("FUN_003bb670");
    s32 CEntity_IsVisible(s32) __asm__("FUN_003c42c0");
    s32 IsSpecialEntityOfTypeOne(s32) __asm__("FUN_003c44a8");
    void CStreaming_LoadRequestedModel(s32, void*, s32) __asm__("FUN_003cb968");
    s32 GetVehicleAppearance(s32) __asm__("FUN_003e6938");
    s32 CVehicle_IsUpsideDown(s32) __asm__("FUN_003e9878");
    s32 IsOnItsSide(s32) __asm__("FUN_003e98c8");
    s32 CanPedEnterCar(s32) __asm__("FUN_003e99d0");
    s32 CVehicle_IsLawEnforcementVehicle(s32) __asm__("FUN_003ea160");
    s32 CVehicle_HasRoof(s32) __asm__("FUN_003ea5d0");
    s32 CAutomobile_GetNumPassengers(s32) __asm__("FUN_003f39f0");
    s32 GetPedAttractorManager(void) __asm__("FUN_003fe718");
    void CPedAttractorManager_RegisterPedWithAttractor(s32, s32, s32, s32) __asm__("FUN_003ffdb0");
    s32 CPedAttractorManager_HasEmptySlot(s32, s32) __asm__("FUN_00401338");
    s32 CPedAttractorManager_IsApproachable(s32, s32, s32, s32) __asm__("FUN_00401458");
    void FUN_004016a8(s32, s32, void*);
    s32 GetWeaponInfoForType(s32) __asm__("FUN_00407120");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void CCarCtrl_ShouldIgnoreDisabledPathNodes(s32) __asm__("FUN_004300e0");
    void CCarCtrl_PickNextNodeAccordingStrategy(s32, s32, s32, ...) __asm__("FUN_00435fb8");
    void CCarCtrl_JoinCarWithRoadSystem(s32) __asm__("FUN_0043b580");
    void CCarCtrl_SetMaxNumberOfCars(s32) __asm__("FUN_0043c948");
    void CCarCtrl_SetGenerateCarsToggle(s32) __asm__("FUN_0043c958");
    s32 Mul64(u32, s32) __asm__("FUN_00443bc8");
    f32 Acos(f32) __asm__("FUN_0044a448");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    s32 StrCmp(s32, void*) __asm__("FUN_0045d41c");
    void StrCpy(void*, s32) __asm__("FUN_0045d568");
    void* StlPoolAlloc(s32) __asm__("FUN_0046fc98");
    void FUN_00470150(s32);
    void CHud_Alloc(s32) __asm__("FUN_00470cf8");
    s32 CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    s32 CVehiclePool_GetAt(CPool*, s32) __asm__("FUN_004717d0");
    s32 CObjectPool_GetAt(CPool*, s32) __asm__("FUN_00471818");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    s32 Get2dEffectStore(void) __asm__("FUN_00476898");
    s32 CPool_GetIndex(CPool*, ...) __asm__("FUN_00478928");
    void FUN_00479958(s32, s32);

    s32 func_002D6368();
    void func_002D6470();
    void func_002D64B8();
    void func_002D6568();
    void func_002D6578();
}

extern "C" {

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D08C8);
INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D0AC0);
INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D0AD0);
INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D0AE0);
INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D0AF0);

#ifdef NON_MATCHING
void ClearRenderBuffers(u64 clearFlags, u64 colorMask, s32 depthClear) __asm__("FUN_002d0fa0");
void ClearRenderBuffers(u64 clearFlags, u64 colorMask, s32 depthClear) {
    s32 zBits = WaterLevel_GetCurrentDisplayXOffset();
    s32 width = WaterLevel_GetDisplayWidth();
    s32 height = WaterLevel_GetDisplayHeight();
    s32 zBuffer = WaterLevel_GetDisplayXOffset();
    s32 frameBits = WaterLevel_GetDisplayField58();
    s32 frameBuffer = WaterLevel_GetDisplayFlags();
    if ((clearFlags & 1) != 0) {
        Timer2_SetZBuffer(0, zBuffer << 11, frameBuffer, depthClear);
        Timer2_SetFrameBuffer(0, zBits << 11, width, height, frameBits, (u32)(~colorMask));
    }
    if ((clearFlags & 2) != 0) {
        Timer2_SetZBuffer(1, zBuffer << 11, frameBuffer, depthClear);
        Timer2_SetFrameBuffer(1, zBits << 11, width, height, frameBits, (u32)(~colorMask));
    }
    Timer2_FlushTexGsRegs();
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d0fa0);
#endif

#ifdef NON_MATCHING
void ClearScreenRect(u32 rgba) __asm__("FUN_002d10b0");
void ClearScreenRect(u32 rgba) {
    s32 width = WaterLevel_GetDisplayWidth();
    s32 height = WaterLevel_GetDisplayHeight();
    FUN_00266738(width, height,
                 rgba >> 24, (rgba >> 16) & 0xFF, (rgba >> 8) & 0xFF, rgba & 0xFF,
                 0x800 - ((u32)width >> 1), 0x800 - ((u32)height >> 1));
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d10b0);
#endif

#ifdef NON_MATCHING
struct PathSlot {
    u16 field_00;
    u16 field_02;
    u8 field_04;
    u8 field_05;
};

struct PathController {
    u8 pad_00[0x20];
    PathSlot slots[4];   // 0x20..0x37
    u32 field_38;        // 0x38
    u16 field_3C;        // 0x3C
    u8 field_3E;         // 0x3E
    u8 pad_3F;
    u32 vec_40[3];       // 0x40..0x4B
    u32 pad_4C;
    u32 vec_50[3];       // 0x50..0x5B
    u32 pad_5C;
    u32 vec_60[3];       // 0x60..0x6B
    u32 pad_6C;
    s32 startTime;       // 0x70
    s32 durationMs;      // 0x74
    u32 lastTimeA;       // 0x78
    u32 lastTimeB;       // 0x7C
    u32 lastTimeC;       // 0x80
    f32 distance;        // 0x84
    f32 speed;           // 0x88
    f32 scale;           // 0x8C
    f32 progress;        // 0x90
    u8 field_94;         // 0x94
    u8 field_95;         // 0x95
    u8 field_96;         // 0x96
    u8 field_97;         // 0x97
    union {
        struct {
            u8 state0;   // 0x98
            u8 state1;   // 0x99
        };
        u64 flags;       // 0x98..0x9F
    };
};

PathController* InitPathController(PathController* ctrl) __asm__("FUN_002d1120");
PathController* InitPathController(PathController* ctrl) {
    for (s32 i = 0; i < 4; i++) {
        ctrl->slots[i].field_00 = 0;
        ctrl->slots[i].field_02 = 0;
        ctrl->slots[i].field_04 = 0;
        ctrl->slots[i].field_05 = 0;
    }
    ctrl->field_38 = 0;
    ctrl->field_3C = 0;
    ctrl->field_3E = 0;
    ctrl->vec_40[0] = 0;
    ctrl->vec_40[2] = 0;
    ctrl->vec_40[1] = 0;
    ctrl->vec_50[0] = 0;
    ctrl->vec_50[2] = 0;
    ctrl->vec_50[1] = 0;
    ctrl->vec_60[0] = 0;
    ctrl->vec_60[2] = 0;
    ctrl->vec_60[1] = 0;
    ctrl->state1 = 10;
    ctrl->state0 = 0;
    ctrl->durationMs = 1000;
    ctrl->speed = 10.0f;
    ctrl->scale = 1.0f;
    ctrl->startTime = 0;
    ctrl->distance = 0.0f;
    ctrl->flags &= ~0x1F0000ULL;
    ctrl->progress = 0.0f;
    ctrl->field_94 = 0;
    ctrl->field_95 = 0;
    ctrl->field_96 = 0;
    ctrl->field_97 = 10;
    u32 now = m_snTimeInMilliseconds;
    ctrl->lastTimeB = now;
    ctrl->lastTimeC = now;
    ctrl->lastTimeA = now;
    return ctrl;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1120);
#endif

#ifdef NON_MATCHING
void SetPathControllerSpeed(f32 speed, PathController* ctrl) __asm__("FUN_002d1230");
void SetPathControllerSpeed(f32 speed, PathController* ctrl) {
    f32 clampedSpeed = MaxF(speed, 0.01f);
    f32 distance = ctrl->distance;
    u32 now = m_snTimeInMilliseconds;
    s32 oldDuration = ctrl->durationMs;
    ctrl->speed = clampedSpeed;
    ctrl->durationMs = (s32)((distance / clampedSpeed) * 1000.0f);
    ctrl->startTime = (s32)((f32)m_snTimeInMilliseconds - (((f32)now - (f32)ctrl->startTime) / (f32)oldDuration) * (f32)ctrl->durationMs);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1230);
#endif

#ifdef NON_MATCHING
struct PathQueue {
    u32 entries[15]; // 0x00..0x3B
    s16 count;       // 0x3C
};

void ShiftPathQueue(PathQueue* queue) __asm__("FUN_002d1320");
void ShiftPathQueue(PathQueue* queue) {
    s16 newCount = queue->count - 1;
    queue->count = newCount;
    if (newCount > 0) {
        for (s32 i = 0; i < queue->count; i++) {
            queue->entries[i] = queue->entries[i + 1];
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1320);
#endif

#ifdef NON_MATCHING
void AdvancePathControllerSlots(PathController* ctrl) __asm__("FUN_002d1370");
void AdvancePathControllerSlots(PathController* ctrl) {
    ctrl->startTime += ctrl->durationMs;
    ctrl->slots[0] = ctrl->slots[1];
    ctrl->slots[1] = ctrl->slots[2];
    ctrl->slots[2] = ctrl->slots[3];
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1370);
#endif

#ifdef NON_MATCHING
struct PathNode {
    s16 x;    // 0x00
    s16 y;    // 0x02
    s8 z;     // 0x04
    u8 width; // 0x05
};

struct PathLinkQuery {
    u8 pad_00[4];
    PathNode* nodeA; // 0x04
    PathNode* nodeB; // 0x08
};

struct PathLinkBuffer {
    u8 data[60]; // 0x00..0x3B
    f32 extra;   // 0x3C
};

void ComputePathSlotPoint(PathController* ctrl, s32 slotIdx, f32* outPoint) __asm__("FUN_002d13d0");
void ComputePathSlotPoint(PathController* ctrl, s32 slotIdx, f32* outPoint) {
    PathLinkQuery query;
    PathLinkBuffer linkBuf;

    PathSlot* slot = &ctrl->slots[slotIdx];
    s32 linkAddr = gThePaths[1] + (s16)slot->field_02 * 4;
    GetCarPathLinkNodes(gThePaths, linkAddr, linkBuf.data, &query);

    u16 linkFlags = *(u16*)(linkAddr + 2);
    f32 laneOffset;
    if ((linkFlags & 7) == 0) {
        laneOffset = ((f32)(s8)slot->field_05 + (f32)(s8)slot->field_05 + (1.0f - (f32)((linkFlags >> 3) & 7))) * 2.5f;
    } else if ((linkFlags & 0x38) != 0) {
        u8 maxWidth = query.nodeB->width;
        if (maxWidth < query.nodeA->width) {
            maxWidth = query.nodeA->width;
        }
        laneOffset = ((f32)(s8)slot->field_05 + (f32)(s8)slot->field_05 + 1.0f) * 2.5f + (f32)maxWidth * 0.0625f;
    } else {
        laneOffset = ((f32)(s8)slot->field_05 + (f32)(s8)slot->field_05 + (1.0f - (f32)(linkFlags & 7))) * 2.5f;
    }

    PathNode* nodeA = query.nodeA;
    PathNode* nodeB = query.nodeB;
    f32 ax = (f32)nodeA->x * 0.125f;
    f32 ay = (f32)nodeA->y * 0.125f;
    f32 az = (f32)nodeA->z;
    if (nodeA->z < 0) {
        az -= 100.0f;
    }
    f32 bx = (f32)nodeB->x * 0.125f;
    f32 by = (f32)nodeB->y * 0.125f;
    f32 bz = (f32)nodeB->z;
    if (nodeB->z < 0) {
        bz -= 100.0f;
    }

    outPoint[3] = linkBuf.extra;
    f32 midX = (ax + bx) * 0.5f;
    f32 midY = (ay + by) * 0.5f;
    f32 dx = bx - ax;
    f32 dy = ay - by;
    outPoint[0] = midX;
    outPoint[2] = (az + bz) * 0.5f;
    outPoint[1] = midY;
    s8 dirSign = (s8)slot->field_04;
    outPoint[2] = 0.0f;
    f32 scale = (laneOffset * (f32)dirSign) / Sqrt(dy * dy + dx * dx);
    outPoint[1] = midY + dx * scale;
    outPoint[0] = midX + dy * scale;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d13d0);
#endif

#ifdef NON_MATCHING
void SamplePathController(f32 t, PathController* ctrl, s32 outParam) __asm__("FUN_002d16a8");
void SamplePathController(f32 t, PathController* ctrl, s32 outParam) {
    CVectorPad pts[4];
    t = ClampF(t, 0.0f, 1.2f);
    for (s32 i = 0; i < 4; i++) {
        ComputePathSlotPoint(ctrl, i, &pts[i].x);
    }
    FUN_00318870(t, ctrl->distance, &pts[0], &pts[1], &pts[2], &pts[3],
                 ctrl->vec_50, ctrl->vec_60, ctrl->durationMs, outParam);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d16a8);
#endif

#ifdef NON_MATCHING
void UpdatePathControllerBounds(PathController* ctrl) __asm__("FUN_002d17e8");
void UpdatePathControllerBounds(PathController* ctrl) {
    CVectorPad pts[4];
    for (s32 i = 0; i < 4; i++) {
        ComputePathSlotPoint(ctrl, i, &pts[i].x);
    }
    ctrl->distance = FUN_00318528(&pts[0], &pts[1], &pts[2], &pts[3]);
    CVectorPad* dirA = reinterpret_cast<CVectorPad*>(ctrl->vec_50);
    CVectorPad* dirB = reinterpret_cast<CVectorPad*>(ctrl->vec_60);
    dirA->x = pts[2].x - pts[0].x;
    dirA->y = pts[2].y - pts[0].y;
    dirA->z = pts[2].z - pts[0].z;
    dirA->pad = pts[3].pad;
    dirB->x = pts[3].x - pts[1].x;
    dirB->y = pts[3].y - pts[1].y;
    dirB->z = pts[3].z - pts[1].z;
    dirB->pad = pts[3].pad;
    dirA->z = 0.0f;
    dirB->z = 0.0f;
    f32 lenSqA = dirA->MagnitudeSqr();
    if (lenSqA <= 0.0f) {
        dirA->x = 1.0f;
    } else {
        f32 inv = 1.0f / Sqrt(lenSqA);
        dirA->x *= inv;
        dirA->y *= inv;
        dirA->z *= inv;
    }
    f32 lenSqB = dirB->MagnitudeSqr();
    if (lenSqB <= 0.0f) {
        dirB->x = 1.0f;
    } else {
        f32 inv = 1.0f / Sqrt(lenSqB);
        dirB->x *= inv;
        dirB->y *= inv;
        dirB->z *= inv;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d17e8);
#endif

#ifdef NON_MATCHING
struct SWeaponArcRef {
    u32 m_uLow;
    u16 m_uHigh;
};

struct SWeaponArcEntity {
    u8 m_pad00[0x30];
    CVectorPad m_vecPos;
};

struct SWeaponArcState {
    u8 m_pad00[0x20];
    u32 m_startLow;             // 0x20
    u16 m_startHigh;            // 0x24
    u16 m_currentLow0;          // 0x26
    u16 m_currentLow1;          // 0x28
    u16 m_currentHigh;          // 0x2A
    u32 m_endLow;               // 0x2C
    u16 m_endHigh;              // 0x30
    u8 m_pad32[0x3E];
    s32 m_nStartTime;           // 0x70
    s32 m_nDuration;            // 0x74
    u8 m_pad78[0x0C];
    f32 m_fLength;              // 0x84
    f32 m_fSpeed;               // 0x88
    f32 m_fUnk8C;               // 0x8C
    f32 m_fProgress;            // 0x90
};

extern "C" {
    void FUN_002d13d0(SWeaponArcState* state, s32 slotIdx, f32* outPoint);
    void FUN_002d17e8(SWeaponArcState* state);
    void SetWeaponArcEnd(SWeaponArcState* state, const SWeaponArcRef* endRef, SWeaponArcEntity* entity) __asm__("FUN_002d1a20");
    void InitWeaponArc(SWeaponArcState* state, const SWeaponArcRef* startRef, const SWeaponArcRef* endRef, SWeaponArcEntity* entity, s32 flags) __asm__("FUN_002d1bc0");
    void SyncWeaponArcStartTime(SWeaponArcState* state) __asm__("FUN_002d1d90");
}
#endif

#ifdef NON_MATCHING
void SetWeaponArcEnd(SWeaponArcState* state, const SWeaponArcRef* endRef, SWeaponArcEntity* entity) {
    CVectorPad pos;
    CVectorPad pts[4];
    state->m_endLow = endRef->m_uLow;
    state->m_endHigh = endRef->m_uHigh;
    CCarCtrl_PickNextNodeAccordingStrategy((s32)entity, 1, 3);
    FUN_002d17e8(state);
    state->m_nDuration = (s32)((state->m_fLength / state->m_fSpeed) * 1000.0f);
    pos = entity->m_vecPos;
    for (s32 i = 0; i < 4; i++) {
        FUN_002d13d0(state, i, (f32*)&pts[i]);
    }
    f32 progress = FUN_003181d0(&pts[0], &pts[1], &pts[2], &pts[3], &pos);
    state->m_nStartTime = (s32)((f32)m_snTimeInMilliseconds - (f32)state->m_nDuration * progress);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1a20);
#endif

#ifdef NON_MATCHING
void InitWeaponArc(SWeaponArcState* state, const SWeaponArcRef* startRef, const SWeaponArcRef* endRef, SWeaponArcEntity* entity, s32 flags) {
    CVectorPad pos;
    CVectorPad pts[4];
    state->m_startLow = startRef->m_uLow;
    state->m_startHigh = startRef->m_uHigh;
    state->m_currentLow0 = (u16)startRef->m_uLow;
    state->m_currentLow1 = (u16)(startRef->m_uLow >> 16);
    state->m_currentHigh = startRef->m_uHigh;
    state->m_endLow = endRef->m_uLow;
    state->m_endHigh = endRef->m_uHigh;
    CCarCtrl_PickNextNodeAccordingStrategy((s32)entity, 1, 3, flags);
    FUN_002d17e8(state);
    state->m_nDuration = (s32)((state->m_fLength / state->m_fSpeed) * 1000.0f);
    pos = entity->m_vecPos;
    for (s32 i = 0; i < 4; i++) {
        FUN_002d13d0(state, i, (f32*)&pts[i]);
    }
    f32 progress = FUN_003181d0(&pts[0], &pts[1], &pts[2], &pts[3], &pos);
    state->m_nStartTime = (s32)((f32)m_snTimeInMilliseconds - (f32)state->m_nDuration * progress);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1bc0);
#endif

#ifdef NON_MATCHING
// Logic-verified against ee-gcc2.95.3 (register/scheduling diff only)
void SyncWeaponArcStartTime(SWeaponArcState* state) {
    state->m_nStartTime = (s32)((f32)m_snTimeInMilliseconds - (f32)state->m_nDuration * state->m_fProgress);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1d90);
#endif

#ifdef NON_MATCHING
struct CAutoPilotTarget {
    u8 pad_00[0x38];
    s32 m_pTargetEntity;    // 0x38
    u8 pad_3C[4];
    CVectorPad m_vecDestination; // 0x40
};

void SetAutoPilotTargetEntity(CAutoPilotTarget* ap, s32 veh, s32 entity) __asm__("FUN_002d1df0");
void SetAutoPilotTargetEntity(CAutoPilotTarget* ap, s32 veh, s32 entity) {
    if (ap->m_pTargetEntity != 0) {
        CleanUpOldReference(ap->m_pTargetEntity, &ap->m_pTargetEntity);
    }
    ap->m_pTargetEntity = entity;
    if (entity != 0) {
        CEntity_RegisterReference(entity, &ap->m_pTargetEntity);
    }
}

void SetAutoPilotDestination(CAutoPilotTarget* ap, s32 veh, const CVectorPad* pos) __asm__("FUN_002d1e40");
void SetAutoPilotDestination(CAutoPilotTarget* ap, s32 veh, const CVectorPad* pos) {
    ap->m_vecDestination.x = pos->x;
    ap->m_vecDestination.y = pos->y;
    ap->m_vecDestination.z = pos->z;
    ap->m_vecDestination.pad = pos->pad;
}
#else
void FUN_002d1df0(u8* param_1, s32 param_2, s32 param_3) {
    if (*(s32*)(param_1 + 0x38) != 0) {
        CleanUpOldReference(*(s32*)(param_1 + 0x38), param_1 + 0x38);
    }
    *(s32*)(param_1 + 0x38) = param_3;
    if (param_3 != 0) {
        CEntity_RegisterReference(param_3, param_1 + 0x38);
    }
}

void FUN_002d1e40(u8* param_1, s32 param_2, CVectorPad* param_3) {
    CVectorPad* dst = (CVectorPad*)(param_1 + 0x40);
    dst->x = param_3->x;
    dst->y = param_3->y;
    dst->z = param_3->z;
    dst->pad = param_3->pad;
}

#endif

#ifdef NON_MATCHING
struct CWeaponByteHolder {
    u8 m_pad00[0x3E];
    u8 m_nValue; // 0x3E
};

void SetWeaponByte(CWeaponByteHolder* obj, u8 value) __asm__("FUN_002d1e68");
void SetWeaponByte(CWeaponByteHolder* obj, u8 value) {
    obj->m_nValue = value;
}
#else
void FUN_002d1e68(u8* param_1, u8 param_2) {
    param_1[0x3E] = param_2;
}
#endif

#ifdef NON_MATCHING
struct CWindSource {
    CVectorPad pos;
    s32 type;
    u32 pad[3];
};

static void AddWindSource(const CVectorPad* pos, u32 type) __asm__("FUN_002d1e70");
static void AddWindSource(const CVectorPad* pos, u32 type) {
    s32 count = D_00488050;
    if (count < 16) {
        const f32* camPos = (const f32*)(reinterpret_cast<u8*>(&TheCamera) + 0x30);
        f32 dx = pos->x - camPos[0];
        f32 dy = pos->y - camPos[1];
        f32 dz = pos->z - camPos[2];
        if (Sqrt(dx * dx + dy * dy + dz * dz) < 100.0f) {
            CWindSource* sources = (CWindSource*)D_0051E290;
            sources[count].pos = *pos;
            sources[count].type = type;
            D_00488050 = count + 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1e70);
#endif

#ifdef NON_MATCHING
static bool ApplyWindSources(const CVector* pos, f32* outWindX, f32* outWindY) __asm__("FUN_002d1f38");
static bool ApplyWindSources(const CVector* pos, f32* outWindX, f32* outWindY) {
    f32 windY = 0.0f;
    bool affected = false;
    f32 windX = 0.0f;
    if (D_00488050 > 0) {
        const CWindSource* source = (const CWindSource*)D_0051E290;
        for (s32 i = D_00488050; i != 0; i--, source++) {
            if (source->type != 0 && source->type == 1) {
                f32 heightDiff = Abs((pos->z + 15.0f) - source->pos.z);
                if (heightDiff < 40.0f) {
                    f32 dx = pos->x - source->pos.x;
                    f32 dy = pos->y - source->pos.y;
                    f32 dz = pos->z - source->pos.z;
                    f32 dist = Sqrt(dx * dx + dy * dy + dz * dz);
                    if (dist < 50.0f) {
                        f32 strength;
                        if (dist < 20.0f) {
                            strength = 1.0f;
                        } else {
                            strength = 1.0f - (dist - 20.0f) * 0.033333335f;
                        }
                        affected = true;
                        strength = strength * 0.5f * (1.0f - heightDiff * 0.025f);
                        windY = (dy * strength) / dist;
                        windX = (dx * strength) / dist;
                    }
                }
            }
        }
    }
    if (affected) {
        u32 randVal = GetRandomNumber();
        f32 jitter = (f32)((s32)((randVal & 0x1F) - 0x10)) * 0.0035f + 1.0f;
        *outWindX += windX * jitter;
        *outWindY += windY * jitter;
    }
    return affected;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d1f38);
#endif

#ifdef NON_MATCHING
static void ResetWindSlots(s32 enable, s32 slotId) __asm__("FUN_002d2178");
static void ResetWindSlots(s32 enable, s32 slotId) {
    if (slotId == 0xFFFF && enable != 0) {
        s32 i = 14;
        do {
            i--;
        } while (i != -1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2178);
#endif

void FUN_002d2178(s32, s32);

#ifdef NON_MATCHING
void ResetWeaponEffects(void) __asm__("FUN_002d21b8");
void ResetWeaponEffects(void) {
    FUN_002d2178(1, 0xFFFF);
}
#else
void FUN_002d21b8(void) {
    FUN_002d2178(1, 0xFFFF);
}
#endif
__asm__("nop\nnop\n");

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D21E0);

struct CPedScriptObj {
    s32 m_nOwner; // 0x00
    u8 m_pad04[0xB8];
    s32 m_nValue; // 0xBC
};

#ifdef NON_MATCHING
s32 ScriptCmd_AddPedObjValue(u8* script) __asm__("FUN_002d2798");
s32 ScriptCmd_AddPedObjValue(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    s32 updatedValue = obj->m_nValue + scriptParams[1];
    obj->m_nValue = updatedValue;
    if (updatedValue < 0) {
        obj->m_nValue = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2798);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsPedObjValueGreaterThan(u8* script) __asm__("FUN_002d2810");
s32 ScriptCmd_IsPedObjValueGreaterThan(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    UpdateCompareFlag(script, scriptParams[1] < obj->m_nValue);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2810);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetPedObjValue(u8* script) __asm__("FUN_002d28f8");
s32 ScriptCmd_GetPedObjValue(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    scriptParams[0] = obj->m_nValue;
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d28f8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_CreatePedObjVehicle(u8* script) __asm__("FUN_002d2978");
s32 ScriptCmd_CreatePedObjVehicle(u8* script) {
    static const f32 kDegToRad = 0.017453294f;
    s32* scriptParams = ScriptParams;
    f32* scriptParamsF = reinterpret_cast<f32*>(ScriptParams);
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 5, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    f32 x = scriptParamsF[1];
    f32 y = scriptParamsF[2];
    f32 z = scriptParamsF[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 veh = SpawnPlayerPreviewObject(x, y, z, scriptParamsF[4] * kDegToRad, 0xFC51);
    scriptParams[0] = CPool_GetIndex(ms_pVehiclePool, veh);
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2978);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedObjParamA(u8* script) __asm__("FUN_002d2a90");
s32 ScriptCmd_SetPedObjParamA(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    SetWantedLevel(obj->m_nOwner, scriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2a90);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedObjParamB(u8* script) __asm__("FUN_002d2af8");
s32 ScriptCmd_SetPedObjParamB(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    CPed_SetWantedLevelNoDrop(obj->m_nOwner, scriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2af8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_CheckPedObjCounter(u8* script) __asm__("FUN_002d2b60");
s32 ScriptCmd_CheckPedObjCounter(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    const s32* ownerCounter = reinterpret_cast<const s32*>(
        reinterpret_cast<const u8*>(obj->m_nOwner) + 0x920
    );
    UpdateCompareFlag(script, scriptParams[1] < *ownerCounter);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2b60);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ResetPedObjParamA(u8* script) __asm__("FUN_002d2c48");
s32 ScriptCmd_ResetPedObjParamA(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, scriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( scriptParams[0]));
    CPedScriptObj* obj = reinterpret_cast<CPedScriptObj*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    SetWantedLevel(obj->m_nOwner, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2c48);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetScriptFlag20D(u8* script) __asm__("FUN_002d2ca0");
s32 ScriptCmd_SetScriptFlag20D(u8* script) {
    s32* scriptParams = ScriptParams;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, scriptParams);
    script[0x20D] = (scriptParams[0] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2ca0);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D2CF8);

#ifdef NON_MATCHING
struct PedObjStateView {
    u8 pad_00[0xE0];
    s8 state; // 0xE0
};

struct PlayerPedStateView {
    u8 pad_00[0x480];
    s32 vehicle;      // 0x480
    u8 pad_484[0x3D4];
    s32 moveState;    // 0x858
    u8 pad_85C[0x68];
    s32 pedState;     // 0x8C4
    u8 pad_8C8[0x400];
    u64 flags;        // 0xCC8
};

struct CamFlagsView {
    u8 pad_00[0x96];
    u16 flags; // 0x96
};

static inline bool IsPlayerPedInVehicle(s32 playerPed) {
    PlayerPedStateView* ped = (PlayerPedStateView*)playerPed;
    return ((ped->flags & 0x8000000000000ULL) != 0) &&
           (ped->vehicle != 0) &&
           (IsPedInVehicle(playerPed) != 0);
}

s32 ProcessScriptCheckPedObjState(u8* script) __asm__("FUN_002d2d80");
s32 ProcessScriptCheckPedObjState(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedObjStateView* obj = (PedObjStateView*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    UpdateCompareFlag(script, obj->state == 2);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2d80);
#endif

#ifdef NON_MATCHING
bool CanResetPlayerPedCamera(void) __asm__("FUN_002d2e58");
bool CanResetPlayerPedCamera(void) {
    PlayerPedStateView* playerPed = (PlayerPedStateView*)FindPlayerPed();
    if (playerPed->pedState < 0x29) {
        if (IsPedInVehicle(reinterpret_cast<s32>(FindPlayerPed())) == 0) {
            playerPed = (PlayerPedStateView*)FindPlayerPed();
            if (playerPed->pedState != 0x11) {
                s32 playerPedPtr = reinterpret_cast<s32>(FindPlayerPed());
                if (!IsPlayerPedInVehicle(playerPedPtr)) {
                    playerPed = (PlayerPedStateView*)FindPlayerPed();
                    return playerPed->moveState == 0;
                }
            }
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2e58);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptSetPedObjFlag(u8* script) __asm__("FUN_002d2f08");
s32 ProcessScriptSetPedObjFlag(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 obj = reinterpret_cast<s32>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    if (FindPlayerPed() != 0) {
        CPed_RestoreHeadingRate(reinterpret_cast<s32>(FindPlayerPed()));
    }
    if (ScriptParams[1] == 0) {
        if (IsPlayerPedInVehicle(reinterpret_cast<s32>(FindPlayerPed()))) {
            CamFlagsView* cam = (CamFlagsView*)GetPad(0);
            cam->flags |= 0x20;
        } else {
            CPlayerInfo_MakePlayerSafe(obj, 1);
        }
        if (CanResetPlayerPedCamera()) {
            ResetToIdle(reinterpret_cast<s32>(FindPlayerPed()));
        }
    } else {
        if (IsPlayerPedInVehicle(reinterpret_cast<s32>(FindPlayerPed()))) {
            CamFlagsView* cam = (CamFlagsView*)GetPad(0);
            cam->flags &= 0xFFDF;
        } else {
            CPlayerInfo_MakePlayerSafe(obj, 0);
        }
        if (CanResetPlayerPedCamera() && ((PlayerPedStateView*)FindPlayerPed())->pedState != 0x16) {
            ResetToIdle(reinterpret_cast<s32>(FindPlayerPed()));
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d2f08);
#endif

#ifdef NON_MATCHING
struct PedObjTargetView {
    u8 pad_00[0x918];
    u64 flags918;
    s32 value920;
};

struct PedObjTargetHandle {
    PedObjTargetView* target;
};

s32 ProcessScriptGetPedObjTargetValue(u8* script) __asm__("FUN_002d30b8");
s32 ProcessScriptGetPedObjTargetValue(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedObjTargetHandle* handle = (PedObjTargetHandle*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    ScriptParams[0] = handle->target->value920;
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d30b8);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptTriggerState3aace0(u8* script) __asm__("FUN_002d3138");
s32 ProcessScriptTriggerState3aace0(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    CWanted_SetMaximumWantedLevel(ScriptParams[0]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3138);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptSetPedObjTargetFlag(u8* script) __asm__("FUN_002d3178");
s32 ProcessScriptSetPedObjTargetFlag(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedObjTargetHandle* handle = (PedObjTargetHandle*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    PedObjTargetView* target = handle->target;
    if (ScriptParams[1] == 0) {
        target->flags918 &= ~0x1000000000000ULL;
    } else {
        target->flags918 |= 0x1000000000000ULL;
        CWorld_StopAllLawEnforcersInTheirTracks();
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3178);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCameraFlagA4(u8* script) __asm__("FUN_002d3228");
s32 ScriptCmd_SetCameraFlagA4(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 cam = GetPad(0);
    u8* camFlag = reinterpret_cast<u8*>(cam) + 0xA4;
    *camFlag = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3228);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_CheckCharState(u8* script) __asm__("FUN_002d3290");
s32 ScriptCmd_CheckCharState(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 pedData = reinterpret_cast<s32>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    UpdateCompareFlag(script, IsPlayerInRemoteMode(pedData) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3290);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharCoordAndTrigger(u8* script) __asm__("FUN_002d3368");
s32 ScriptCmd_SetCharCoordAndTrigger(u8* script) {
    CVector pos;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 4, ScriptParams);
    f32* paramFloats = reinterpret_cast<f32*>(ScriptParams);
    pos.x = paramFloats[0];
    pos.y = paramFloats[1];
    pos.z = paramFloats[2];
    if (pos.z == -100.0f || pos.z <= -250.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y);
    }
    SetWaterColorAndLevel(ScriptParams[3], &pos.x);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 pedData = reinterpret_cast<s32>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    SetPlayerFailedCriticalMission(pedData);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3368);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_CallNoArgs(void) __asm__("FUN_002d3450");
s32 ScriptCmd_CallNoArgs(void) {
    ResetModelsKilledByPlayer();
    return 0;
}
#else
s32 FUN_002d3450(void) {
    ResetModelsKilledByPlayer();
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ConvertScriptParam(u8* script) __asm__("FUN_002d3470");
s32 ScriptCmd_ConvertScriptParam(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    ScriptParams[0] = QueryModelsKilledByPlayer(ScriptParams[0]);
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
s32 FUN_002d3470(u8* script) {
    FUN_00254b90(script, script + 0x10, 1, ScriptParams);
    ScriptParams[0] = QueryModelsKilledByPlayer(ScriptParams[0]);
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
struct W2VehicleModelInfo {
    u8 pad0[0x56];
    s16 m_modelIndex; // 0x56
};

struct W2PedVehicleInfo {
    u8 pad0[0x480];
    W2VehicleModelInfo* m_pVehicle; // 0x480
};

struct W2PedExtFlags {
    u8 pad0[0x168];
    s32 m_flag168; // 0x168
    s32 m_flag16C; // 0x16C
};

s32 ScriptCmd_IsCharInSpecialVehicle(u8* script) __asm__("FUN_002d34d8");
s32 ScriptCmd_IsCharInSpecialVehicle(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    bool inSpecialVehicle = false;
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    if (IsPedInVehicle(ped) != 0) {
        W2VehicleModelInfo* vehicle = ((W2PedVehicleInfo*)ped)->m_pVehicle;
        if (vehicle != NULL) {
            s16 model = vehicle->m_modelIndex;
            if (model == 0xE2 || model == 0xB7 || model == -0x3BF || model == -0x3A9) {
                inSpecialVehicle = true;
            }
        }
    }
    UpdateCompareFlag(script, inSpecialVehicle);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d34d8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_LoadAndLowerString(u8* script) __asm__("FUN_002d3600");
s32 ScriptCmd_LoadAndLowerString(u8* script) {
    s32 strOffset;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, &strOffset);
    u8* str = (strOffset == 0) ? (u8*)NULL : (u8*)(CTheScripts_ScriptSpace + strOffset);
    u32 idx = 0;
    if (*str != 0) {
        u8* ch = str;
        do {
            if ((u8)(*ch - 'A') < 26) {
                *ch += 0x20;
            }
            idx = (idx + 1) & 0xFF;
            ch = str + idx;
        } while (str[idx] != 0);
    }
    if (script[0x20A] == 0) {
        CStreaming_LoadRequestedModel(ScriptParams[0], str, 0x84);
    } else {
        CStreaming_LoadRequestedModel(ScriptParams[0], str, 6);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3600);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedFlag168(u8* script) __asm__("FUN_002d36e0");
s32 ScriptCmd_SetPedFlag168(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    W2PedExtFlags* pedExt = (W2PedExtFlags*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    pedExt->m_flag168 = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d36e0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedFlag16C(u8* script) __asm__("FUN_002d3758");
s32 ScriptCmd_SetPedFlag16C(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    W2PedExtFlags* pedExt = (W2PedExtFlags*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    pedExt->m_flag16C = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3758);
#endif

#ifdef NON_MATCHING
struct W2PedOwnerFlags918 {
    u8 pad0[0x918];
    u64 m_flags918;
};

struct W2PedExtOwner {
    W2PedOwnerFlags918* m_owner;
};

s32 ScriptCmd_SetPedOwnerFlag918(u8* script) __asm__("FUN_002d37d0");
s32 ScriptCmd_SetPedOwnerFlag918(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    W2PedExtOwner* pedExt = (W2PedExtOwner*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    W2PedOwnerFlags918* owner = pedExt->m_owner;
    if (ScriptParams[1] == 0) {
        owner->m_flags918 &= ~0x2000000000000ULL;
    } else {
        owner->m_flags918 |= 0x2000000000000ULL;
        CWorld_StopAllLawEnforcersInTheirTracks();
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d37d0);
#endif

#ifdef NON_MATCHING
struct W2PlayerPed914 {
    u8 pad0[0x914];
    f32 m_value914;
};

s32 ScriptCmd_SetPlayerPedFloat914(u8* script) __asm__("FUN_002d3880");
s32 ScriptCmd_SetPlayerPedFloat914(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    W2PlayerPed914* ped = (W2PlayerPed914*)FindPlayerPed();
    ped->m_value914 = *(f32*)ScriptParams;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3880);
#endif

#ifdef NON_MATCHING
struct W2PlayerPedMoveSpeed {
    u8 pad0[0x70];
    CVectorPad m_vecMoveSpeed;
};

s32 ScriptCmd_StopPlayerPedMovement(void) __asm__("FUN_002d38c8");
s32 ScriptCmd_StopPlayerPedMovement(void) {
    if (FindPlayerPed() != 0) {
        if (IsPedInVehicle(reinterpret_cast<s32>(FindPlayerPed())) == 0) {
            SafeHouseVisits++;
            D_0048A65C = 1;
            reinterpret_cast<CPhysical*>(FindPlayerPed())->SetFrictionMoveSpeed(0.0f, 0.0f, 0.0f);
            W2PlayerPedMoveSpeed* ped = (W2PlayerPedMoveSpeed*)FindPlayerPed();
            ped->m_vecMoveSpeed.x = 0.0f;
            ped->m_vecMoveSpeed.y = 0.0f;
            ped->m_vecMoveSpeed.z = 0.0f;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d38c8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_CheckGlobalFlag48A65C(u8* script) __asm__("FUN_002d3978");
s32 ScriptCmd_CheckGlobalFlag48A65C(u8* script) {
    s32 entity = CMenuManager_GetInstance();
    bool result = (CMenuManager_GetIsMenuActive(entity) == 0 && D_0048A65C == 0);
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3978);
#endif

#ifdef NON_MATCHING
struct W2PedStateCheck {
    u8 pad0[0x1C8];
    u64 m_flags1C8;
    u8 pad1D0[0x4E4 - 0x1D0];
    f32 m_health;
    u8 pad4E8[0x8C4 - 0x4E8];
    s32 m_nPedState;
};

s32 ScriptCmd_IsPedInNormalState(u8* script) __asm__("FUN_002d3a40");
s32 ScriptCmd_IsPedInNormalState(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    W2PedStateCheck* ped = (W2PedStateCheck*)reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 pedState = ped->m_nPedState;
    bool inNormalState = false;
    if ((pedState < 4 || pedState > 0x27 || pedState == 0x24) &&
        (pedState < 0x2B || pedState > 0x30) &&
        (pedState < 0x34 || pedState >= 0x42)) {
        if ((ped->m_flags1C8 & 0x3000) == 0 && ped->m_health > 0.0f) {
            inNormalState = true;
        }
    }
    if (pedState == 0x37) {
        inNormalState = true;
    }
    UpdateCompareFlag(script, inNormalState);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3a40);
#endif

#ifdef NON_MATCHING
struct W2CamFlags96 {
    u8 pad0[0x96];
    u16 m_nFlags96;
};

struct W2State48F820 {
    u8 pad0[0x20];
    s32 m_nFlag20;
};

s32 ScriptCmd_SetPedFlagAndState(u8* script) __asm__("FUN_002d3ba8");
s32 ScriptCmd_SetPedFlagAndState(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 obj = reinterpret_cast<s32>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    W2CamFlags96* cam = (W2CamFlags96*)GetPad(ScriptParams[0]);
    cam->m_nFlags96 |= 0x80;
    CPlayerInfo_MakePlayerSafe(obj, 1);
    if (gGameState == 0) {
        CGameState_Alloc();
    }
    ((W2State48F820*)gGameState)->m_nFlag20 = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3ba8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedCameraParam(u8* script) __asm__("FUN_002d3c50");
s32 ScriptCmd_SetPedCameraParam(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    s32 cam = GetPad(0);
    FUN_00283900(cam, ScriptParams[1]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3c50);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D3CC0);

#ifdef NON_MATCHING
struct W2PedObjFlags {
    u8 pad00[0x178];
    s32 m_nFlag178; // 0x178
    s32 m_nFlag17C; // 0x17C
};

s32 ScriptCmd_SetPedObjFlag178(u8* script) __asm__("FUN_002d3d00");
s32 ScriptCmd_SetPedObjFlag178(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    W2PedObjFlags* obj = (W2PedObjFlags*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    obj->m_nFlag178 = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3d00);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedObjFlag17C(u8* script) __asm__("FUN_002d3d78");
s32 ScriptCmd_SetPedObjFlag17C(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    W2PedObjFlags* obj = (W2PedObjFlags*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    obj->m_nFlag17C = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3d78);
#endif

struct W2WeaponSlot {
    u32 m_nUnk00;       // 0x00
    s32 m_nWeaponType;  // 0x04
    u32 m_nUnk08;       // 0x08
    u32 m_nUnk0C;       // 0x0C
    s32 m_nAmmoTotal;   // 0x10
    u32 m_nUnk14;       // 0x14
    u32 m_nUnk18;       // 0x18
};

struct W2PlayerInfoVehicle {
    u32 m_nUnk00;       // 0x00
    s32 m_pVehicle;     // 0x04
    u8 m_pad[0x188];    // 0x08..0x18F (stride 0x190)
};

#ifdef NON_MATCHING
s32 ScriptCmd_GetPedWeaponAmmo(u8* script) __asm__("FUN_002d3df0");
s32 ScriptCmd_GetPedWeaponAmmo(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 weaponType = ScriptParams[1];
    ScriptParams[0] = 0;
    W2WeaponSlot* slot = (W2WeaponSlot*)(ped + 0x574);
    for (s32 i = 9; i >= 0; i--, slot++) {
        if (slot->m_nWeaponType == weaponType) {
            ScriptParams[0] = slot->m_nAmmoTotal;
        }
    }
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3df0);
#endif

#ifdef NON_MATCHING
struct W2CamFlags {
    u8 pad0[0x96];
    u16 m_flags; // 0x96
};

s32 ScriptCmd_ClearCamFlag(void) __asm__("FUN_002d3e90");
s32 ScriptCmd_ClearCamFlag(void) {
    W2CamFlags* cam = reinterpret_cast<W2CamFlags*>(GetPad(0));
    cam->m_flags &= 0xFFFE;
    return 0;
}
#else
s32 FUN_002d3e90(void) {
    s32 cam = GetPad(0);
    *(u16*)(cam + 0x96) &= 0xFFFE;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedCoordAndHeading(u8* script) __asm__("FUN_002d3ec0");
s32 ScriptCmd_SetPedCoordAndHeading(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 6, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    f32* fParams = (f32*)ScriptParams;
    f32 x = fParams[1];
    f32 y = fParams[2];
    f32 z = fParams[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    f32 headingRad = fParams[4] * 0.017453294f;
    SpawnPlayerPreviewObject(x, y, z, headingRad, (u16)ScriptParams[5]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3ec0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetPlayerVehicleHandle(u8* script) __asm__("FUN_002d3fa8");
s32 ScriptCmd_GetPlayerVehicleHandle(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    W2PlayerInfoVehicle* players = (W2PlayerInfoVehicle*)gPlayers;
    s32 vehicle = players[ScriptParams[0]].m_pVehicle;
    if (vehicle == 0) {
        ScriptParams[0] = -1;
    } else {
        ScriptParams[0] = CPool_GetIndex(ms_pVehiclePool, vehicle);
    }
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d3fa8);
#endif

#ifdef NON_MATCHING
s32 ScriptSetFlagInverted(u8* script) __asm__("FUN_002d4038");
s32 ScriptSetFlagInverted(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    D_0048A17C = (ScriptParams[0] == 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4038);
#endif

#ifdef NON_MATCHING
struct CPedStateData {
    u8 m_pad[0x480];
    s32 m_pStateObj;
};

struct CPedStateWrapper {
    CPedStateData* m_pData;
};

static inline bool IsPedInState(s32 pedHandle, s32 expectedState) {
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( pedHandle));
    CPedStateWrapper* wrapper = reinterpret_cast<CPedStateWrapper*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    if (IsPedInVehicle(reinterpret_cast<s32>(wrapper->m_pData)) != 0) {
        s32 stateObj = wrapper->m_pData->m_pStateObj;
        if (stateObj != 0) {
            return GetVehicleAppearance(stateObj) == expectedState;
        }
    }
    return false;
}

s32 ScriptIsPedState4(u8* script) __asm__("FUN_002d4090");
s32 ScriptIsPedState4(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    UpdateCompareFlag(script, IsPedInState(ScriptParams[0], 4));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4090);
#endif

#ifdef NON_MATCHING
s32 ScriptIsPedState3(u8* script) __asm__("FUN_002d41a0");
s32 ScriptIsPedState3(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    UpdateCompareFlag(script, IsPedInState(ScriptParams[0], 3));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d41a0);
#endif

#ifdef NON_MATCHING
s32 ScriptIsPedState5(u8* script) __asm__("FUN_002d42b0");
s32 ScriptIsPedState5(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    UpdateCompareFlag(script, IsPedInState(ScriptParams[0], 5));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d42b0);
#endif

struct PedStateEntity {
    u8 pad_00[0x480];
    s32 stateObj; // 0x480
};

struct PedScriptInfo {
    PedStateEntity* entity; // 0x000
    u8 pad_04[0x150];
    s32 field_154; // 0x154
};

#ifdef NON_MATCHING
s32 ScriptClearPedField154(u8* script) __asm__("FUN_002d43c0");
s32 ScriptClearPedField154(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedScriptInfo* info = (PedScriptInfo*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    info->field_154 = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d43c0);
#endif

#ifdef NON_MATCHING
s32 ScriptGetPedField154(u8* script) __asm__("FUN_002d4410");
s32 ScriptGetPedField154(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedScriptInfo* info = (PedScriptInfo*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    ScriptParams[0] = info->field_154;
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4410);
#endif

#ifdef NON_MATCHING
s32 ScriptIsPedInStateType3Or5(u8* script) __asm__("FUN_002d4490");
s32 ScriptIsPedInStateType3Or5(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    bool result = false;
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedScriptInfo* info = (PedScriptInfo*)reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    if (IsPedInVehicle((s32)info->entity) != 0) {
        s32 stateObj = info->entity->stateObj;
        if (stateObj != 0) {
            s32 stateType = GetVehicleAppearance(stateObj);
            if (stateType == 5 || stateType == 3) {
                result = true;
            }
        }
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4490);
#endif

#ifdef NON_MATCHING
s32 ScriptSetFlag48A180FromInverseParam(u8* script) __asm__("FUN_002d45c0");
s32 ScriptSetFlag48A180FromInverseParam(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    D_0048A180 = (ScriptParams[0] == 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d45c0);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D4618);

#ifdef NON_MATCHING
s32 ScriptPedTriggerEvent2FAD18(u8* script) __asm__("FUN_002d46f0");
s32 ScriptPedTriggerEvent2FAD18(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 3, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    Audio_SetState20E8(DMAudio, (u8)ScriptParams[1], ScriptParams[2]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d46f0);
#endif

#ifdef NON_MATCHING
struct ScriptModelInfoHeader {
    u8 pad_00[0x08];
    s32 m_nameHash;
};

struct ScriptPedEntity {
    u8 pad_00[0x56];
    s16 m_modelIndex;
    u8 pad_58[0x48C];
    f32 m_stat4E4;      // 0x4E4
    f32 m_stat4E8;      // 0x4E8
    u8 pad_4EC[0x7DC];
    u64 m_stateFlags64; // 0xCC8 (byte 0xCCA is m_stateCCA)
};

struct ScriptPedWrapper {
    ScriptPedEntity* m_ped;
    u8 pad_04[0x170];
    u8 m_stat174;       // 0x174
    u8 m_stat175;       // 0x175
    u8 pad_176[0x0A];
    s32 m_flag180;      // 0x180
};

s32 ScriptIsPedModelNameHash(u8* script) __asm__("FUN_002d4760");
s32 ScriptIsPedModelNameHash(u8* script) {
    s32 strOffset;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, &strOffset);
    u8* name = (strOffset == 0) ? NULL : (u8*)(CTheScripts_ScriptSpace + strOffset);
    u32 idx = 0;
    if (*name != 0) {
        u8* cursor = name;
        do {
            if ((u8)(*cursor - 'A') < 26) {
                *cursor += 'a' - 'A';
            }
            idx = (idx + 1) & 0xFF;
            cursor = name + idx;
        } while (name[idx] != 0);
    }
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    ScriptPedWrapper* pedObj = (ScriptPedWrapper*)reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed();
    s16 modelIdx = pedObj->m_ped->m_modelIndex;
    ScriptModelInfoHeader* modelInfo =
        (modelIdx < ms_numModelInfos) ? (ScriptModelInfoHeader*)ms_modelInfoPtrs[modelIdx] : NULL;
    s32 nameHash = CKeyGen_GetUppercaseKey(name);
    UpdateCompareFlag(script, nameHash == modelInfo->m_nameHash);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4760);
#endif

#ifdef NON_MATCHING
s32 ScriptSetPedFlag180(u8* script) __asm__("FUN_002d48f8");
s32 ScriptSetPedFlag180(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[1]));
    ScriptPedWrapper* pedObj = (ScriptPedWrapper*)reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed();
    pedObj->m_flag180 = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d48f8);
#endif

#ifdef NON_MATCHING
s32 ScriptSetPedStateCCA(u8* script) __asm__("FUN_002d4968");
s32 ScriptSetPedStateCCA(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    ScriptPedWrapper* pedObj = (ScriptPedWrapper*)reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed();
    u8* stateCCA = (u8*)&pedObj->m_ped->m_stateFlags64 + 2;
    *stateCCA = (u8)ScriptParams[1];
    pedObj->m_ped->m_stateFlags64 &= ~0x10000000000ULL;
    if (*stateCCA == 0) {
        ClearDrunkBlur(TheCamera_m_PlayerWeaponMode_Mode + 0x3E8);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4968);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd2D4A10(u8* script) __asm__("FUN_002d4a10");
s32 ScriptCmd2D4A10(u8* script) {
    CVector vec1;
    CVector vec2;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 8, ScriptParams);
    f32* floatParams = reinterpret_cast<f32*>(ScriptParams);
    vec1.x = floatParams[0];
    vec1.y = floatParams[1];
    vec1.z = floatParams[2];
    vec2.x = floatParams[4];
    vec2.y = floatParams[5];
    vec2.z = floatParams[6];
    CGameLogic_SetUpShortCut(ScriptParams[3], ScriptParams[7], &vec1, &vec2);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4a10);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ResetTwoSystems(void) __asm__("FUN_002d4a98");
s32 ScriptCmd_ResetTwoSystems(void) {
    CGameLogic_ClearShortCut();
    CGameLogic_RemoveShortCutDropOffPointForMission();
    return 0;
}
#else
s32 FUN_002d4a98(void) {
    CGameLogic_ClearShortCut();
    CGameLogic_RemoveShortCutDropOffPointForMission();
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptAddPedStat174(u8* script) __asm__("FUN_002d4ac0");
s32 ScriptAddPedStat174(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    ScriptPedWrapper* pedObj = static_cast<ScriptPedWrapper*>(
        reinterpret_cast<void*>(reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed()));
    u8 newValue = static_cast<u8>(pedObj->m_stat174 + static_cast<u8>(ScriptParams[1]));
    pedObj->m_stat174 = newValue;
    pedObj->m_ped->m_stat4E4 = static_cast<f32>(newValue);
    if (TheHud == 0) {
        CHud_Alloc(0);
    }
    CHud_SetItemToFlash(TheHud, 4);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4ac0);
#endif

#ifdef NON_MATCHING
s32 ScriptAddPedStat175(u8* script) __asm__("FUN_002d4b70");
s32 ScriptAddPedStat175(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    ScriptPedWrapper* pedObj = static_cast<ScriptPedWrapper*>(
        reinterpret_cast<void*>(reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed()));
    u8 newValue = static_cast<u8>(pedObj->m_stat175 + static_cast<u8>(ScriptParams[1]));
    pedObj->m_stat175 = newValue;
    pedObj->m_ped->m_stat4E8 = static_cast<f32>(newValue);
    if (TheHud == 0) {
        CHud_Alloc(0);
    }
    CHud_SetItemToFlash(TheHud, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4b70);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D4C20);

#ifdef NON_MATCHING
s32 ScriptCmd_SetBool004CD121(u8* script) __asm__("FUN_002d4cd0");
s32 ScriptCmd_SetBool004CD121(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    CHud_m_HideRadar = ScriptParams[0] != 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4cd0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsPedInNamedArea(u8* script) __asm__("FUN_002d4d28");
s32 ScriptCmd_IsPedInNamedArea(u8* script) {
    CVectorPad queryPos, pedPos;
    s32 strOffset;
    s64 targetHash;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32 pedEntity = reinterpret_cast<s32>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, &strOffset);
    s32 strPtr = (strOffset == 0) ? 0 : (CTheScripts_ScriptSpace + strOffset);
    targetHash = 0;
    StrCpy(&targetHash, strPtr);
    CPlayerInfo_GetPos(&pedPos, pedEntity);
    queryPos = pedPos;
    s64* areaHash = (s64*)CTheZones_FindInfoZoneForPosition(TheZones, &queryPos);
    UpdateCompareFlag(script, *areaHash == targetHash);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4d28);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ApplyAtPosition(u8* script) __asm__("FUN_002d4e90");
s32 ScriptCmd_ApplyAtPosition(u8* script) {
    CVector pos;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 4, ScriptParams);
    pos.x = *(f32*)&ScriptParams[0];
    pos.y = *(f32*)&ScriptParams[1];
    pos.z = *(f32*)&ScriptParams[2];
    CGameLogic_AddShortCutPointAfterDeath(ScriptParams[3], &pos);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4e90);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetCoord(u8* script) __asm__("FUN_002d4ef8");
s32 ProcessScriptCommandSetCoord(u8* script) {
    CVector pos;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 4, ScriptParams);
    f32* floatParams = reinterpret_cast<f32*>(ScriptParams);
    pos.x = floatParams[0];
    pos.y = floatParams[1];
    pos.z = floatParams[2];
    CGameLogic_AddShortCutDropOffPointForMission(ScriptParams[3], &pos);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4ef8);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandIsPedInCurrentVehicle(u8* script) __asm__("FUN_002d4f60");
s32 ProcessScriptCommandIsPedInCurrentVehicle(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    bool isInVehicle = false;
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    s32* pedObj = reinterpret_cast<s32*>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    if (IsPedInVehicle(*pedObj) != 0) {
        s32 vehicle = *reinterpret_cast<s32*>(*pedObj + 0x480);
        isInVehicle = (vehicle != 0 && vehicle == CGameLogic_pShortCutTaxi);
    }
    UpdateCompareFlag(script, isInVehicle);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d4f60);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetGlobalFloat(u8* script) __asm__("FUN_002d5068");
s32 ProcessScriptCommandSetGlobalFloat(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    D_0048A150 = *reinterpret_cast<const f32*>(&ScriptParams[0]);
    return 0;
}
#else
s32 FUN_002d5068(u8* script) {
    FUN_00254b90(script, script + 0x10, 1, ScriptParams);
    D_0048A150 = *(f32*)&ScriptParams[0];
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandCheckPedFlag(u8* script) __asm__("FUN_002d50a8");
s32 ProcessScriptCommandCheckPedFlag(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed();
    UpdateCompareFlag(script, Using1stPersonWeaponMode(&TheCamera) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d50a8);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetPlayerRemoteVehicle(u8* script) __asm__("FUN_002d5188");
s32 ProcessScriptCommandSetPlayerRemoteVehicle(u8* script) {
    struct RemoteVehicle {
        u8 pad_00[0x48];
        u64 m_nStatus;
        u8 pad_50[0x364];
        u8 m_nRemoteFlags;
    };
    struct PlayerPedFlags {
        u8 pad_00[0x260];
        u64 m_nFlags;
    };

    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    RemoteVehicle* vehicle = reinterpret_cast<RemoteVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    vehicle->m_nStatus = (vehicle->m_nStatus & ~0x1F0ULL) | 0xC0ULL;
    D_0048A17C = 1;
    CPlayerInfo* playerInfo = reinterpret_cast<CPlayerInfo*>(gPlayers) + PlayerInFocus;
    playerInfo->m_pRemoteVehicle = reinterpret_cast<CVehicle*>(vehicle);
    if (playerInfo->m_pRemoteVehicle != NULL) {
        CEntity_RegisterReference(reinterpret_cast<s32>(playerInfo->m_pRemoteVehicle),
                     reinterpret_cast<s32*>(&playerInfo->m_pRemoteVehicle));
    }
    CPlayerInfo* currentPlayer = reinterpret_cast<CPlayerInfo*>(gPlayers) + PlayerInFocus;
    s32 vehicleType = GetVehicleAppearance(reinterpret_cast<s32>(currentPlayer->m_pRemoteVehicle));
    s32 remoteMode = (ScriptParams[1] == 0) ? 2 : 1;
    if (vehicleType == 5 || vehicleType == 3) {
        TakeControl(&TheCamera, reinterpret_cast<s32>(vehicle), 0x12, remoteMode, 1);
        SetZoomValueCamStringScript(&TheCamera, 0);
    } else {
        TakeControl(&TheCamera, reinterpret_cast<s32>(vehicle), 0x10, remoteMode, 1);
        vehicle->m_nRemoteFlags |= 1;
    }
    if (script[0x20A] != 0) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, ScriptParams[0], 1, script, 0);
    }
    if (FindPlayerVehicle() != 0) {
        PlayerPedFlags* playerPed = reinterpret_cast<PlayerPedFlags*>(FindPlayerVehicle());
        playerPed->m_nFlags &= ~0x4000000000000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5188);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandResetRemoteVehicle(void) __asm__("FUN_002d53a8");
s32 ProcessScriptCommandResetRemoteVehicle(void) {
    struct PlayerPedFlags {
        u8 pad_00[0x260];
        u64 m_nFlags;
    };

    if (FindPlayerVehicle() != 0) {
        PlayerPedFlags* playerPed = reinterpret_cast<PlayerPedFlags*>(FindPlayerVehicle());
        playerPed->m_nFlags = (playerPed->m_nFlags & ~0x4000000000000000ULL) | 0x4000000000000000ULL;
    }
    SetPlayerActionState(0);
    CPlayerInfo* playerInfo = reinterpret_cast<CPlayerInfo*>(gPlayers) + PlayerInFocus;
    playerInfo->m_nTimeLastHealthLoss = 0;
    playerInfo->m_pRemoteVehicle = NULL;
    CCamera_Restore(&TheCamera);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d53a8);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetCameraFlag(u8* script) __asm__("FUN_002d5450");
s32 ProcessScriptCommandSetCameraFlag(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    D_006F452C = (ScriptParams[0] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5450);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandCheckCameraFlag(u8* script) __asm__("FUN_002d54a8");
s32 ProcessScriptCommandCheckCameraFlag(u8* script) {
    struct CameraFlags {
        u8 pad_00[0x96];
        u16 m_nFlags;
    };

    CameraFlags* cam = reinterpret_cast<CameraFlags*>(GetPad(0));
    UpdateCompareFlag(script, (cam->m_nFlags & 0x20) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d54a8);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D5558);

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetGlobalByte(u8* script) __asm__("FUN_002d55e8");
s32 ProcessScriptCommandSetGlobalByte(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    D_00487468 = static_cast<u8>(ScriptParams[0]);
    return 0;
}
#else
s32 FUN_002d55e8(u8* script) {
    FUN_00254b90(script, script + 0x10, 1, ScriptParams);
    D_00487468 = (u8)ScriptParams[0];
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetCameraParams(u8* script) __asm__("FUN_002d5628");
s32 ProcessScriptCommandSetCameraParams(u8* script) {
    struct CameraParams {
        u8 pad_00[0xCC];
        s32 m_param0;
        s32 m_param1;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    CameraParams* cam = reinterpret_cast<CameraParams*>(GetPad(0));
    cam->m_param0 = ScriptParams[0];
    cam = reinterpret_cast<CameraParams*>(GetPad(0));
    cam->m_param1 = ScriptParams[1];
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5628);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandCopyScriptString(u8* script) __asm__("FUN_002d5688");
s32 ProcessScriptCommandCopyScriptString(u8* script) {
    s32 strOffset;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, &strOffset);
    const u8* src = (strOffset == 0) ? NULL : reinterpret_cast<const u8*>(CTheScripts_ScriptSpace + strOffset);
    for (s32 i = 0; i < 8; i++) {
        D_00487400[i] = src[i];
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5688);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandSetPlayerWeaponAmmo(u8* script) __asm__("FUN_002d56f8");
s32 ProcessScriptCommandSetPlayerWeaponAmmo(u8* script) {
    struct WeaponSlot {
        u8 pad_00[0x0C];
        s32 m_ammo;
        u8 pad_10[0x0C];
    };
    struct PlayerPedWeaponView {
        u8 pad_00[0x574];
        WeaponSlot m_weapons[13];
        u8 pad_6E0[0xA9];
        s8 m_currentWeapon;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    PlayerPedWeaponView* ped = reinterpret_cast<PlayerPedWeaponView*>(FindPlayerPed());
    WeaponSlot* slot = &ped->m_weapons[ped->m_currentWeapon];
    if (slot != NULL && ScriptParams[0] != 0) {
        slot->m_ammo = ScriptParams[0];
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d56f8);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandGetPedField68C(u8* script) __asm__("FUN_002d5760");
s32 ProcessScriptCommandGetPedField68C(u8* script) {
    struct PedObjectView {
        u8 pad_00[0x68C];
        s32 m_field68C;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedObjectView** obj = reinterpret_cast<PedObjectView**>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    ScriptParams[0] = (*obj)->m_field68C;
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5760);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedTargetIgnoreFlag(u8* script) __asm__("FUN_002d57e0");
s32 ScriptCmd_SetPedTargetIgnoreFlag(u8* script) {
    struct TargetVtable {
        u8 m_pad00[0x58];
        void (*m_resetState)(void*);
    };
    struct TargetPedView {
        u8 m_pad00[0x30];
        u8 m_subObject30[0x18];
        u64 m_flags48;
        u8 m_pad50[0x0C];
        TargetVtable* m_vtable;
        u8 m_pad60[0x88];
        u64 m_flagsE8;
        u8 m_padF0[0x1B4];
        s32 m_targetPed2A4;
        u8 m_pad2A8[0x5F8];
        s32 m_targetPed8A0;
        s32 m_state8A4;
    };

    const u64 kIgnoreFlag = 0x4000000000000000ULL;
    const u64 kActiveFlag = 0x10000000000000ULL;

    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 targetPed = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    if (IsPedPlayer(targetPed) != 0) {
        s32 poolSize = ms_pPedPool->m_nSize;
        for (s32 i = 0; i < poolSize; i++) {
            TargetPedView* candidate = static_cast<TargetPedView*>(ms_pPedPool->GetSlotRaw(i, 0xD20));
            if (candidate != NULL && IsPedPointerValid(reinterpret_cast<s32>(candidate)) != 0 &&
                (candidate->m_targetPed2A4 == targetPed ||
                 (candidate->m_targetPed8A0 == targetPed && candidate->m_state8A4 == 0xF))) {
                if (ScriptParams[1] == 0) {
                    candidate->m_flagsE8 &= ~kIgnoreFlag;
                    if (IsPosInCurrentZone(candidate->m_subObject30) == 0) {
                        candidate->m_flags48 &= ~kActiveFlag;
                        candidate->m_vtable->m_resetState(candidate);
                    }
                } else {
                    candidate->m_flagsE8 |= kIgnoreFlag;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d57e0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedFlagCC8(u8* script) __asm__("FUN_002d59a0");
s32 ScriptCmd_SetPedFlagCC8(u8* script) {
    struct PedFlagView {
        u8 m_pad00[0xCC8];
        u64 m_flagsCC8;
    };

    const u64 kFlagBit = 0x10000000000000ULL;

    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 ped = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PedFlagView** obj = reinterpret_cast<PedFlagView**>(reinterpret_cast<CPlayerPed*>(ped)->GetPlayerInfoForThisPlayerPed());
    PedFlagView* pedObj = *obj;
    if (ScriptParams[1] != 0) {
        pedObj->m_flagsCC8 |= kFlagBit;
    } else {
        pedObj->m_flagsCC8 &= ~kFlagBit;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d59a0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetRadarMarkerPos(u8* script) __asm__("FUN_002d5a38");
s32 ScriptCmd_SetRadarMarkerPos(u8* script) {
    struct RadarStateView {
        u8 m_pad00[0x1AF0];
        CVectorPad m_markerPos;
    };

    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0) {
        if (D_0048F548 == 0) {
            CRadar_Alloc();
        }
        RadarStateView* radar = reinterpret_cast<RadarStateView*>(D_0048F548);
        radar->m_markerPos.x = 0.0f;
        radar->m_markerPos.y = 0.0f;
        radar->m_markerPos.z = 0.0f;
    } else {
        if (D_0048F548 == 0) {
            CRadar_Alloc();
        }
        RadarStateView* radar = reinterpret_cast<RadarStateView*>(D_0048F548);
        CVectorPad* pos = reinterpret_cast<CVectorPad*>(FindPlayerCentreOfWorld());
        radar->m_markerPos = *pos;
        if (D_0048F548 == 0) {
            CRadar_Alloc();
        }
        FUN_001156a8(0, D_0048F548);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5a38);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPlayerFlag170(u8* script) __asm__("FUN_002d5b50");
s32 ScriptCmd_SetPlayerFlag170(u8* script) {
    struct PlayerInfoFlagStub {
        u8 pad_00[0x170];
        u32 m_nFlag170;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    PlayerInfoFlagStub* playerInfo = (PlayerInfoFlagStub*)(gPlayers + PlayerInFocus * 400);
    playerInfo->m_nFlag170 = (ScriptParams[0] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5b50);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPosWithFlags(u8* script) __asm__("FUN_002d5bb0");
s32 ScriptCmd_SetPosWithFlags(u8* script) {
    CVector pos;
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 5, ScriptParams);
    f32* params = (f32*)ScriptParams;
    pos.x = params[0];
    pos.y = params[1];
    pos.z = params[2];
    SetSaveHeader(&pos, ScriptParams[3] != 0, ScriptParams[4]);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5bb0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPlayerForceFreeAiming(u8* script) __asm__("FUN_002d5c20");
s32 ScriptCmd_SetPlayerForceFreeAiming(u8* script) {
    struct PedAimFlagsStub {
        u8 pad_00[0xCC8];
        u64 m_nFlagsCC8;
    };
    struct PlayerPedRefStub {
        PedAimFlagsStub* m_pPed;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    PlayerPedRefStub* playerRef = (PlayerPedRefStub*)reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed();
    PedAimFlagsStub* ped = playerRef->m_pPed;
    const u64 forceFreeAimFlag = 0x20000000000000ULL;
    if (ScriptParams[1] == 0) {
        ped->m_nFlagsCC8 &= ~forceFreeAimFlag;
        ClearFreeAim((s32)playerRef->m_pPed);
    } else {
        ped->m_nFlagsCC8 |= forceFreeAimFlag;
        if (SetWeaponCameraMode((s32)playerRef->m_pPed) == 0) {
            StartFreeAim((s32)playerRef->m_pPed);
            FUN_0037c488(&TheCamera, 0xB, 0, 0);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5c20);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharHoldingHeavyWeapon(u8* script) __asm__("FUN_002d5d08");
s32 ScriptCmd_IsCharHoldingHeavyWeapon(u8* script) {
    struct WeaponSlotStub {
        s32 m_eWeaponType;
        u8 pad_04[0x18];
    };
    struct PedWeaponStub {
        u8 pad_00[0x578];
        WeaponSlotStub m_aWeapons[13];
        u8 pad_6E4[0xA5];
        s8 m_nCurrentWeapon;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    s32 pedHandle = reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    reinterpret_cast<CPlayerPed*>(pedHandle)->GetPlayerInfoForThisPlayerPed();
    PedWeaponStub* ped = (PedWeaponStub*)pedHandle;
    bool result = false;
    if (*TheCamera_m_PlayerWeaponMode_Mode == 7) {
        s32 weaponType = ped->m_aWeapons[ped->m_nCurrentWeapon].m_eWeaponType;
        if (weaponType == 0x1E || weaponType == 0x1F) {
            result = true;
        }
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5d08);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharFlagsAndLock(u8* script) __asm__("FUN_002d5e20");
s32 ScriptCmd_SetCharFlagsAndLock(u8* script) {
    struct PedFlagsStub {
        u8 pad_00[0x48];
        u64 m_nFlags48;
        u8 pad_50[0xC78];
        u64 m_nFlagsCC8;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 2, ScriptParams);
    PedFlagsStub* ped = (PedFlagsStub*)reinterpret_cast<s32>(ms_pPedPool->GetPedAt( ScriptParams[0]));
    const u64 mask48 = 0x7C040000ULL;
    const u64 maskCC8 = 0x100000000000ULL;
    if (ScriptParams[1] == 0) {
        ped->m_nFlags48 |= mask48;
    } else {
        ped->m_nFlags48 &= ~mask48;
    }
    if (ScriptParams[1] & 1) {
        ped->m_nFlagsCC8 |= maskCC8;
    } else {
        ped->m_nFlagsCC8 &= ~maskCC8;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5e20);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetTargetPosition(u8* script) __asm__("FUN_002d5f50");
s32 ScriptCmd_SetTargetPosition(u8* script) {
    struct TargetStateStub {
        u8 pad_00[0x1B00];
        CVectorPad m_vecTargetPos;
    };
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 3, ScriptParams);
    f32* params = (f32*)ScriptParams;
    CVectorPad pos(params[0], params[1], params[2]);
    if (D_0048F548 == 0) {
        CRadar_Alloc();
    }
    TargetStateStub* state = (TargetStateStub*)D_0048F548;
    state->m_vecTargetPos = pos;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d5f50);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommandResetState(void) __asm__("FUN_002d6000");
s32 ProcessScriptCommandResetState(void) {
    CTheScripts_RestorePlayerWeapons();
    return 0;
}
#else
s32 FUN_002d6000(void) {
    CTheScripts_RestorePlayerWeapons();
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_StoreStateAndCall254F70(u8* script) __asm__("FUN_002d6020");
s32 ScriptCmd_StoreStateAndCall254F70(u8* script) {
    ScriptParams[0] = D_00740C08;
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
#else
s32 FUN_002d6020(u8* script) {
    ScriptParams[0] = D_00740C08;
    CRunningScript_StoreParameters(script, script + 0x10, 1);
    return 0;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
namespace {
struct Weapon2ScriptObj {
    u8 pad00[0x164];
    s32 m_bFlag164; // 0x164
};

struct Weapon2State1AF0 {
    u8 pad00[0x1AF0];
    CVectorPad m_vec1AF0; // 0x1AF0
};

extern "C" {
    void CRunningScript_CollectParameters(u8* script, u8* paramPtr, s32 count, s32* outParams) __asm__("FUN_00254b90");
    s32 CPedPool_GetAt(CPool* pool, s32 handle) __asm__("FUN_00471788");
    Weapon2ScriptObj* CPlayerPed_GetPlayerInfoForThisPlayerPed(s32 ped) __asm__("FUN_00237fb0");
    void Weapon2ApplyStateFloat(f32 value, Weapon2State1AF0* state) __asm__("FUN_001156a8");
    extern Weapon2State1AF0* gRadar __asm__("D_0048F548");
}
} // namespace

s32 ScriptCmd_SetPedSubObjFlag164(u8* script) __asm__("FUN_002d6058");
s32 ScriptCmd_SetPedSubObjFlag164(u8* script) {
    s32* scriptParams = ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 2, scriptParams);
    s32 ped = CPedPool_GetAt(ms_pPedPool, scriptParams[0]);
    Weapon2ScriptObj* subObj = CPlayerPed_GetPlayerInfoForThisPlayerPed(ped);
    subObj->m_bFlag164 = (scriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6058);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetState1AF0Vector(u8* script) __asm__("FUN_002d60d0");
s32 ScriptCmd_SetState1AF0Vector(u8* script) {
    s32* scriptParams = ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 3, scriptParams);
    f32* floatParams = reinterpret_cast<f32*>(scriptParams);
    CVectorPad pos;
    pos.x = floatParams[0];
    pos.y = floatParams[1];
    pos.z = floatParams[2];
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    gRadar->m_vec1AF0 = pos;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d60d0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ApplyStateFloat(u8* script) __asm__("FUN_002d6180");
s32 ScriptCmd_ApplyStateFloat(u8* script) {
    s32* scriptParams = ScriptParams;
    CRunningScript_CollectParameters(script, script + 0x10, 1, scriptParams);
    f32 value = *reinterpret_cast<f32*>(scriptParams);
    if (gRadar == NULL) {
        CRadar_Alloc();
    }
    Weapon2ApplyStateFloat(value, gRadar);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6180);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ClearState4CD558(void) __asm__("func_002D61E8");
s32 ScriptCmd_ClearState4CD558(void) {
    D_004CD558 = 0;
    return 0;
}
#else
s32 func_002D61E8(void) {
    D_004CD558 = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
struct WeaponTargetVehicle {
    u8 pad00[0x354];
    s32 m_nVehicleType; // 0x354
};

struct WeaponTargetTask {
    u8 pad00[0x0C];
    s32 m_pTarget; // 0x0C
};

struct WeaponTargetEntity;

struct WeaponTargetVTable {
    u8 pad00[0x70];
    WeaponTargetTask* (*GetTask)(WeaponTargetEntity* self); // 0x70
};

struct WeaponTargetEntity {
    u8 pad00[0x30];
    CVector m_vecPos;                 // 0x30
    u8 pad3C[0x0C];
    u64 m_nFlags;                     // 0x48
    u8 pad50[0x0C];
    WeaponTargetVTable* m_pVTable;    // 0x5C
    u8 pad60[0x244];
    s32 m_pOwner;                     // 0x2A4
    u8 pad2A8[0x1D8];
    WeaponTargetVehicle* m_pVehicle;  // 0x480
    u8 pad484[0x39C];
    s32 m_pTargetPed;                 // 0x820
    u8 pad824[0x7C];
    s32 m_pThreatEntity;              // 0x8A0
    s32 m_nThreatType;                // 0x8A4
    u8 pad8A8[0x1C];
    s32 m_nActionState;               // 0x8C4
    u8 pad8C8[0x2C];
    s32 m_nState;                     // 0x8F4
};

struct WeaponTargetInfo {
    u8 pad00[0x08];
    WeaponTargetEntity* m_pEntity; // 0x08
};

struct WeaponPlayerForward {
    f32 x;
    f32 y;
};

extern "C" s32 IsTargetInFrontBand(const WeaponTargetInfo* target) __asm__("FUN_002d61f8");
s32 IsTargetInFrontBand(const WeaponTargetInfo* target) {
    const f32 targetX = target->m_pEntity->m_vecPos.x;
    const f32 targetY = target->m_pEntity->m_vecPos.y;
    const WeaponTargetEntity* playerPosX = (const WeaponTargetEntity*)FindPlayerPed();
    const WeaponTargetEntity* playerPosY = (const WeaponTargetEntity*)FindPlayerPed();
    const f32 px = playerPosX->m_vecPos.x;
    const f32 py = playerPosY->m_vecPos.y;
    const WeaponPlayerForward* fwdXPtr = (const WeaponPlayerForward*)FindPlayerPed();
    const WeaponPlayerForward* fwdYPtr = (const WeaponPlayerForward*)FindPlayerPed();
    const f32 rx = fwdXPtr->x;
    const f32 ry = fwdYPtr->y;
    const f32 halfWidth = 0.15f;
    if ((targetX - (px - rx * halfWidth)) * rx + (targetY - (py - ry * halfWidth)) * ry <= 0.0f) {
        return 0;
    }
    if ((targetX - (px + rx * halfWidth)) * -rx + (targetY - (py + ry * halfWidth)) * -ry <= 0.0f) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d61f8);
#endif

s32 FUN_002d6370(s32 param_1);
s32 FUN_002d63b0(s32 param_1);
s32 FUN_002d6598(s32 param_1);

#ifdef NON_MATCHING
extern "C" s32 IsTargetHostileOrAttackingPlayer(const WeaponTargetInfo* target) __asm__("FUN_002d6318");
s32 IsTargetHostileOrAttackingPlayer(const WeaponTargetInfo* target) {
    const s32 targetAddr = (s32)target;
    if (FUN_002d6370(targetAddr) != 0) {
        if (FUN_002d63b0(targetAddr) != 0) return 1;
        if (FUN_002d6598(targetAddr) != 0) return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6318);
#endif

#ifdef NON_MATCHING
s32 TargetPredicateAlwaysFalse(void) __asm__("func_002D6368");
s32 TargetPredicateAlwaysFalse(void) {
    return 0;
}
#else
s32 func_002D6368(void) {
    return 0;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 IsTargetPedState2(const WeaponTargetInfo* target) __asm__("FUN_002d6370");
s32 IsTargetPedState2(const WeaponTargetInfo* target) {
    const WeaponTargetEntity* entity = target->m_pEntity;
    if ((entity->m_nFlags & 0xE) == 6 && entity->m_nState == 2) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6370);
#endif

#ifdef NON_MATCHING
extern "C" s32 IsTargetAttackingOrHostilePed(const WeaponTargetInfo* target) __asm__("FUN_002d63b0");
s32 IsTargetAttackingOrHostilePed(const WeaponTargetInfo* target) {
    WeaponTargetEntity* entity = target->m_pEntity;
    if ((entity->m_nFlags & 0xE) != 6) {
        return 0;
    }
    if (entity->m_pTargetPed == reinterpret_cast<s32>(FindPlayerPed())) {
        return 1;
    }
    if (entity->m_nActionState == 0x29) {
        return 1;
    }
    if (entity->m_nThreatType < 10 && entity->m_nThreatType >= 8) {
        if (entity->m_pThreatEntity == reinterpret_cast<s32>(FindPlayerPed())) {
            return 1;
        }
    }
    WeaponTargetTask* task = entity->m_pVTable->GetTask(entity);
    return (task->m_pTarget == reinterpret_cast<s32>(FindPlayerPed())) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d63b0);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D6470);

#ifdef NON_MATCHING
extern "C" s32 IsTargetInSpecialVehicle(const WeaponTargetInfo* target) __asm__("FUN_002d64f8");
s32 IsTargetInSpecialVehicle(const WeaponTargetInfo* target) {
    WeaponTargetEntity* entity = target->m_pEntity;
    if ((entity->m_nFlags & 0xE) == 6 && IsPedInVehicle((s32)entity) != 0) {
        if (entity->m_pVehicle != NULL && entity->m_pVehicle->m_nVehicleType == 6) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d64f8);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D6568);

#ifdef NON_MATCHING
extern "C" s32 IsTargetAttackerHostileToPlayer(const WeaponTargetInfo* target) __asm__("FUN_002d6598");
s32 IsTargetAttackerHostileToPlayer(const WeaponTargetInfo* target) {
    WeaponTargetEntity* entity = target->m_pEntity;
    if ((entity->m_nFlags & 0xE) == 6) {
        WeaponTargetEntity* attacker = (WeaponTargetEntity*)GetThreatEntity((s32)entity);
        if (attacker != NULL && (attacker->m_nFlags & 0xE) == 6) {
            if (IsPedPlayer((s32)attacker) == 0) {
                if (attacker->m_pOwner == reinterpret_cast<s32>(FindPlayerPed())) {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6598);
#endif

#ifdef NON_MATCHING
struct TargetCandidatePed {
    u8 pad_00[0x8B0];
    s32 m_nPriority;
};

struct TargetCandidate {
    u8 pad_00[0x08];
    TargetCandidatePed* m_pTarget;
};

struct TargetPriorityEntry {
    s32 m_nPriority;
    void* m_pPredicate;
};

struct PlayerTargetData {
    u8 pad_00[0x1774];
    void* m_pTargetList;
    TargetPriorityEntry m_aPriorities[10];
};

struct PlayerPedTargetCtx {
    u8 pad_00[0xCEC];
    PlayerTargetData* m_pTargetData;
};

struct PlayerTargetOwner {
    u8 pad_00[0xD14];
    TargetCandidatePed* m_pCurrentTarget;
};

extern "C" {
    s32 IsTargetExcludedFromLockOn(TargetCandidate* candidate) __asm__("FUN_002d6650");
    void InitTargetPriorityTable(PlayerPedTargetCtx* ped) __asm__("FUN_002d66c8");
    void SortTargetPriorityTable(PlayerPedTargetCtx* ped) __asm__("FUN_002d6828");
}

s32 IsTargetExcludedFromLockOn(TargetCandidate* candidate) {
    if (FUN_002d63b0((s32)candidate) == 0 &&
        candidate->m_pTarget->m_nPriority < 1 &&
        FUN_002d6598((s32)candidate) == 0) {
        if (CGame_nastyGame != 0) {
            return 1;
        }
        PlayerTargetOwner* owner = (PlayerTargetOwner*)FindPlayerPed();
        if (owner->m_pCurrentTarget != candidate->m_pTarget) {
            return 1;
        }
    }
    return 0;
}

extern "C" s32 FUN_002d6650(s32);
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6650);
#endif

#ifdef NON_MATCHING
void InitTargetPriorityTable(PlayerPedTargetCtx* ped) {
    PlayerTargetData* table = ped->m_pTargetData;
    table->m_aPriorities[0].m_nPriority = 7;
    table->m_aPriorities[1].m_nPriority = 8;
    table->m_aPriorities[2].m_nPriority = 6;
    table->m_aPriorities[3].m_nPriority = 5;
    table->m_aPriorities[4].m_nPriority = 9;
    table->m_aPriorities[5].m_nPriority = 2;
    table->m_aPriorities[6].m_nPriority = 3;
    table->m_aPriorities[7].m_nPriority = 1;
    table->m_aPriorities[8].m_nPriority = 0;
    table->m_aPriorities[9].m_nPriority = 4;

    table->m_aPriorities[0].m_pPredicate = (void*)IsTargetInFrontBand;
    table->m_aPriorities[1].m_pPredicate = (void*)IsTargetHostileOrAttackingPlayer;
    table->m_aPriorities[2].m_pPredicate = (void*)func_002D6368;
    table->m_aPriorities[3].m_pPredicate = (void*)IsTargetPedState2;
    table->m_aPriorities[4].m_pPredicate = (void*)IsTargetAttackingOrHostilePed;
    table->m_aPriorities[5].m_pPredicate = (void*)func_002D6470;
    table->m_aPriorities[6].m_pPredicate = (void*)func_002D64B8;
    table->m_aPriorities[7].m_pPredicate = (void*)IsTargetInSpecialVehicle;
    table->m_aPriorities[8].m_pPredicate = (void*)func_002D6568;
    table->m_aPriorities[9].m_pPredicate = (void*)func_002D6578;

    SortTargetPriorityTable(ped);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d66c8);
#endif

#ifdef NON_MATCHING
void SortTargetPriorityTable(PlayerPedTargetCtx* ped) {
    bool sorted;
    do {
        sorted = true;
        PlayerTargetData* table = ped->m_pTargetData;
        for (s32 i = 0; i < 9; i++) {
            if (table->m_aPriorities[i].m_nPriority < table->m_aPriorities[i + 1].m_nPriority) {
                TargetPriorityEntry tmp = table->m_aPriorities[i];
                table->m_aPriorities[i] = table->m_aPriorities[i + 1];
                table->m_aPriorities[i + 1] = tmp;
                sorted = false;
            }
        }
    } while (!sorted);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6828);
#endif

#ifdef NON_MATCHING
struct WeaponSlotEntry {
    u8 pad00[0x04];
    s32 m_nType;    // 0x04
    u8 pad08[0x14];
}; // size 0x1C

struct AutoAimWeaponInfo {
    u8 pad00[0x08];
    f32 m_fRange;   // 0x08
};

struct AutoAimTargetEntity;

struct AutoAimPedVTable {
    u8 pad00[0x7C];
    void (*SetTarget)(void* self, AutoAimTargetEntity* target); // 0x7C
};

struct AutoAimTargetEntity {
    u8 pad00[0x30];
    CVectorPad m_vecPos;            // 0x30
    u8 pad40[0x08];
    u64 m_nFlags;                   // 0x48
    u8 pad50[0x0C];
    AutoAimPedVTable* m_pVTable;    // 0x5C
    u8 pad60[0x170];
    u64 m_nFlags2;                  // 0x1D0
    u8 pad1D8[0x39C];
    WeaponSlotEntry m_aWeapons[13]; // 0x574 (each 0x1C)
    u8 pad6E0[0xA9];
    s8 m_nCurrentWeapon;            // 0x789
    u8 pad78A[0x126];
    s32 m_nTargetPriority;          // 0x8B0
    u8 pad8B4[0x438];
    PlayerTargetData* m_pTargetData; // 0xCEC
};

struct AutoAimTargetInfo {
    u8 pad00[0x08];
    AutoAimTargetEntity* m_pEntity; // 0x08
    f32 m_fDist;                    // 0x0C
    u8 pad10[0x04];
    f32 m_fAngle;                   // 0x14
};

struct AutoAimTargetNode {
    AutoAimTargetNode* m_pNext;     // 0x00
    AutoAimTargetNode* m_pPrev;     // 0x04
    AutoAimTargetInfo m_info;       // 0x08
};

typedef s32 (*TargetPredicateFn)(AutoAimTargetInfo* info);

AutoAimTargetEntity* FindBestAutoAimTarget(f32 maxAngle, f32 maxDist, AutoAimTargetEntity* ped, s32* outPriority) __asm__("FUN_002d6a70");
AutoAimTargetEntity* FindCloseAutoAimTarget(f32 maxAngle, f32 maxDist, AutoAimTargetEntity* ped, s32* outPriority) __asm__("FUN_002d6c80");

s32 SelectAutoAimTarget(AutoAimTargetEntity* ped) __asm__("FUN_002d68c8");
s32 SelectAutoAimTarget(AutoAimTargetEntity* ped) {
    s32 dummy;
    s32 prioritySlot;
    s32 weaponType = ped->m_aWeapons[ped->m_nCurrentWeapon].m_nType;
    if (weaponType < 0x13 || weaponType > 0x23) {
        AutoAimWeaponInfo* weaponInfo = (AutoAimWeaponInfo*)GetWeaponInfoForType(weaponType);
        f32 range = weaponInfo->m_fRange;
        AutoAimTargetEntity* target = FindCloseAutoAimTarget(1.5707964f, 5.0f, ped, &prioritySlot);
        if (target == NULL) {
            target = FindBestAutoAimTarget(3.1415927f, range, ped, &prioritySlot);
            if (target == NULL) {
                return 0;
            }
        }
        ped->m_pVTable->SetTarget(ped, target);
        D_00486F78 = 1;
        return 1;
    } else {
        AutoAimWeaponInfo* weaponInfo = (AutoAimWeaponInfo*)GetWeaponInfoForType(weaponType);
        AutoAimTargetEntity* target = FindBestAutoAimTarget(3.1415927f, weaponInfo->m_fRange, ped, &dummy);
        if (target != NULL) {
            ped->m_pVTable->SetTarget(ped, target);
            D_00486F78 = 1;
            SetPointGunAt((s32)ped, (s32)target, 1);
            if ((target->m_nFlags & 0xE) == 6 && (target->m_nFlags2 & 0x10000000000ULL) == 0) {
                CPed_Say((s32)ped, 0x74);
            }
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d68c8);
#endif

#ifdef NON_MATCHING
AutoAimTargetEntity* FindBestAutoAimTarget(f32 maxAngle, f32 maxDist, AutoAimTargetEntity* ped, s32* outPriority) {
    AutoAimTargetEntity* best = NULL;
    f32 bestScore = 999999.0f;
    s32 priority = 0;
    do {
        AutoAimTargetNode* head = (AutoAimTargetNode*)ped->m_pTargetData->m_pTargetList;
        for (AutoAimTargetNode* node = head->m_pNext; node != head; node = node->m_pNext) {
            bool valid = false;
            AutoAimTargetEntity* entity = node->m_info.m_pEntity;
            if (node->m_info.m_fDist < maxDist &&
                node->m_info.m_fAngle < maxAngle &&
                CPed_OurPedCanSeeThisOne((s32)ped, (s32)entity, 1) != 0) {
                CVectorPad pos = entity->m_vecPos;
                WeaponSlotEntry* weapon = &ped->m_aWeapons[ped->m_nCurrentWeapon];
                if (CanIKReachThisTarget((s32)ped, &pos, (s32)weapon, 1) != 0) {
                    TargetPriorityEntry* entry = &ped->m_pTargetData->m_aPriorities[priority];
                    if ((entity->m_nFlags & 0xE) == 6 && entry->m_nPriority <= entity->m_nTargetPriority) {
                        valid = true;
                    } else {
                        TargetPredicateFn predicate = (TargetPredicateFn)entry->m_pPredicate;
                        if (predicate(&node->m_info) != 0) {
                            valid = true;
                        }
                    }
                }
            }
            if (valid) {
                f32 score = node->m_info.m_fAngle * node->m_info.m_fDist;
                if (score < bestScore) {
                    best = node->m_info.m_pEntity;
                    *outPriority = priority;
                    bestScore = score;
                }
            }
        }
        priority++;
    } while (best == NULL && priority < 10);
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6a70);
#endif

#ifdef NON_MATCHING
AutoAimTargetEntity* FindCloseAutoAimTarget(f32 maxAngle, f32 maxDist, AutoAimTargetEntity* ped, s32* outPriority) {
    AutoAimTargetEntity* best = NULL;
    AutoAimTargetNode* head = (AutoAimTargetNode*)ped->m_pTargetData->m_pTargetList;
    for (AutoAimTargetNode* node = head->m_pNext; node != head; node = node->m_pNext) {
        f32 dist = node->m_info.m_fDist;
        if (dist < maxDist && node->m_info.m_fAngle < maxAngle) {
            best = node->m_info.m_pEntity;
            for (s32 i = 0; i <= 9; i++) {
                if ((best->m_nFlags & 0xE) == 6) {
                    TargetPriorityEntry* entry = &ped->m_pTargetData->m_aPriorities[i];
                    TargetPredicateFn predicate = (TargetPredicateFn)entry->m_pPredicate;
                    if (entry->m_nPriority <= best->m_nTargetPriority || predicate(&node->m_info) != 0) {
                        *outPriority = i;
                    }
                }
                maxDist = dist;
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6c80);
#endif

s32 FUN_002d7240(s32 param_1);
void FUN_002d7198(s32 param_1);

struct CWeapon2EntityFlags {
    u8 m_pad0[0x48];
    u64 m_nFlags; // 0x48
};

struct CWeapon2TargetNode {
    CWeapon2TargetNode* m_pNext;     // 0x00
    CWeapon2TargetNode* m_pPrev;     // 0x04
    s32 m_targetData[2];             // 0x08
    CWeapon2EntityFlags* m_pEntity;  // 0x10
    s32 m_pad14[3];                  // 0x14
    s32 m_bFilteredOut;              // 0x20
};

struct CWeapon2TargetList {
    u8 m_pad0[0x1774];
    CWeapon2TargetNode* m_pHead; // 0x1774
};

struct CWeapon2Ped;

struct CWeapon2PedVTable {
    u8 m_pad0[0x7C];
    void (*m_pfnSetTarget)(CWeapon2Ped* ped, CWeapon2EntityFlags* target); // 0x7C
};

struct CWeapon2Ped {
    u8 m_pad0[0x5C];
    CWeapon2PedVTable* m_pVTable;           // 0x5C
    u8 m_pad60[0x820 - 0x60];
    CWeapon2EntityFlags* m_pCurrentTarget;  // 0x820
    u8 m_pad824[0x8C4 - 0x824];
    s32 m_nPedState;                        // 0x8C4
    u8 m_pad8C8[0xCEC - 0x8C8];
    CWeapon2TargetList* m_pTargetList;      // 0xCEC
    u8 m_padCF0[0xD14 - 0xCF0];
    CWeapon2EntityFlags* m_pFallbackTarget; // 0xD14
};

s32 CycleLockOnTarget(CWeapon2Ped* ped, s32 direction) __asm__("FUN_002d6dc0");
s32 HasValidUnfilteredTarget(CWeapon2Ped* ped) __asm__("FUN_002d7018");
void FilterInvalidLockOnTargets(CWeapon2Ped* ped) __asm__("FUN_002d70f0");

#ifdef NON_MATCHING
s32 CycleLockOnTarget(CWeapon2Ped* ped, s32 direction) {
    FUN_002d7240((s32)ped);
    if (HasValidUnfilteredTarget(ped) != 0) {
        if (ped->m_nPedState == 0x11) {
            FilterInvalidLockOnTargets(ped);
        } else {
            FUN_002d7198((s32)ped);
        }
    }
    CWeapon2TargetList* targetList = ped->m_pTargetList;
    CWeapon2TargetNode* head = targetList->m_pHead;
    u32 count = 0;
    for (CWeapon2TargetNode* p = head->m_pNext; p != head; p = p->m_pNext) {
        count++;
    }
    if (count > 1) {
        for (CWeapon2TargetNode* node = head->m_pNext; node != head; node = node->m_pNext) {
            if (ped->m_pCurrentTarget == node->m_pEntity ||
                (CGame_nastyGame == 0 && ped->m_pFallbackTarget == node->m_pEntity)) {
                bool wrapped = false;
                if (direction == 0) {
                    while (true) {
                        node = node->m_pNext;
                        if (node == head) {
                            if (wrapped) {
                                return 0;
                            }
                            node = head->m_pNext;
                            wrapped = true;
                        }
                        CWeapon2EntityFlags* target = node->m_pEntity;
                        if (IsLineOfSightClearTo((s32)ped, (s32)target, 1) != 0 && node->m_bFilteredOut != 1) {
                            ped->m_pVTable->m_pfnSetTarget(ped, target);
                            D_00486F78 = 1;
                            SetPointGunAt((s32)ped, (s32)target, 1);
                            return 1;
                        }
                    }
                } else if (direction == 1) {
                    while (true) {
                        if (node == head->m_pNext) {
                            if (wrapped) {
                                return 0;
                            }
                            node = head;
                            wrapped = true;
                        }
                        node = node->m_pPrev;
                        CWeapon2EntityFlags* target = node->m_pEntity;
                        if (IsLineOfSightClearTo((s32)ped, (s32)target, 1) != 0 && node->m_bFilteredOut != 1) {
                            ped->m_pVTable->m_pfnSetTarget(ped, target);
                            D_00486F78 = 1;
                            SetPointGunAt((s32)ped, (s32)target, 1);
                            return 1;
                        }
                    }
                } else {
                    ped->m_pVTable->m_pfnSetTarget(ped, NULL);
                    D_00486F78 = 1;
                    SetPointGunAt((s32)ped, 0, 1);
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d6dc0);
#endif

#ifdef NON_MATCHING
s32 HasValidUnfilteredTarget(CWeapon2Ped* ped) {
    CWeapon2TargetNode* head = ped->m_pTargetList->m_pHead;
    for (CWeapon2TargetNode* node = head->m_pNext; node != head; node = node->m_pNext) {
        CWeapon2EntityFlags* entity = node->m_pEntity;
        if ((entity->m_nFlags & 0xE) == 6 &&
            FUN_002d6650((s32)node->m_targetData) == 0 &&
            entity != ped->m_pCurrentTarget) {
            if (CGame_nastyGame != 0 || entity != ped->m_pFallbackTarget) {
                return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7018);
#endif

#ifdef NON_MATCHING
void FilterInvalidLockOnTargets(CWeapon2Ped* ped) {
    CWeapon2TargetNode* head = ped->m_pTargetList->m_pHead;
    for (CWeapon2TargetNode* node = head->m_pNext; node != head; node = node->m_pNext) {
        if ((node->m_pEntity->m_nFlags & 0xE) == 6) {
            if (FUN_002d6650((s32)node->m_targetData) != 0) {
                node->m_bFilteredOut = 1;
            }
        } else {
            node->m_bFilteredOut = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d70f0);
#endif

void FilterInvalidLockOnTargetsAlt(CWeapon2Ped* ped) __asm__("FUN_002d7198");

#ifdef NON_MATCHING
void FilterInvalidLockOnTargetsAlt(CWeapon2Ped* ped) {
    CWeapon2TargetNode* head = ped->m_pTargetList->m_pHead;
    for (CWeapon2TargetNode* node = head->m_pNext; node != head; node = node->m_pNext) {
        if ((node->m_pEntity->m_nFlags & 0xE) == 6) {
            if (FUN_002d6650((s32)node->m_targetData) != 0) {
                node->m_bFilteredOut = 1;
            }
        } else {
            node->m_bFilteredOut = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7198);
#endif

struct CWeapon2LockOnWeaponInfo {
    u8 m_pad0[0x08];
    f32 m_fRange; // 0x08
};

struct CWeapon2LockOnVehicle {
    u8 m_pad0[0x354];
    s32 m_nVehicleType; // 0x354
};

struct CWeapon2LockOnEntity {
    u8 m_pad0[0x10];
    f32 m_fForwardX; // 0x10
    f32 m_fForwardY; // 0x14
    u8 m_pad18[0x30 - 0x18];
    f32 m_fPosX;     // 0x30
    f32 m_fPosY;     // 0x34
};

struct CWeapon2LockOnObject {
    u8 m_pad0[0x1E0];
    u64 m_nObjectFlags; // 0x1E0
};

struct CWeapon2LockOnCandidateNode {
    CWeapon2LockOnCandidateNode* m_pNext; // 0x00
    CWeapon2LockOnCandidateNode* m_pPrev; // 0x04
    f32 m_fDirX;                          // 0x08
    f32 m_fDirY;                          // 0x0C
    CWeapon2LockOnEntity* m_pEntity;      // 0x10
    f32 m_fDist;                          // 0x14
    f32 m_fAngleY;                        // 0x18
    f32 m_fAngleToForward;                // 0x1C
    s32 m_bFilteredOut;                   // 0x20
};

struct CWeapon2LockOnList {
    u8 m_pad0[0x1770];
    u8 m_listHeader[0x04];              // 0x1770 (6000)
    CWeapon2LockOnCandidateNode* m_pHead; // 0x1774
};

struct CWeapon2LockOnWeapon {
    s32 m_eWeaponType; // 0x00
    u8 m_pad04[0x18];
};

struct CWeapon2LockOnPed {
    u8 m_pad0[0x10];
    f32 m_fForwardX;                          // 0x10
    f32 m_fForwardY;                          // 0x14
    u8 m_pad18[0x30 - 0x18];
    f32 m_fPosX;                              // 0x30
    f32 m_fPosY;                              // 0x34
    u8 m_pad38[0x1D0 - 0x38];
    u64 m_nPedFlags;                          // 0x1D0
    u8 m_pad1D8[0x2A4 - 0x1D8];
    CWeapon2LockOnPed* m_pOwner;              // 0x2A4
    u8 m_pad2A8[0x480 - 0x2A8];
    CWeapon2LockOnVehicle* m_pVehicle;        // 0x480
    u8 m_pad484[0x578 - 0x484];
    CWeapon2LockOnWeapon m_aWeapons[10];      // 0x578
    u8 m_pad690[0x6F8 - 0x690];
    CWeapon2LockOnPed* m_apNearPeds[32];      // 0x6F8
    u8 m_pad778[0x77A - 0x778];
    u16 m_nNumNearPeds;                       // 0x77A
    u8 m_pad77C[0x789 - 0x77C];
    s8 m_nCurrentWeaponSlot;                  // 0x789
    u8 m_pad78A[0x820 - 0x78A];
    CWeapon2LockOnPed* m_pCurrentTarget;      // 0x820
    u8 m_pad824[0x8C4 - 0x824];
    s32 m_nPedState;                          // 0x8C4
    u8 m_pad8C8[0xC78 - 0x8C8];
    s32 m_anTargetObjects[4];                 // 0xC78
    u8 m_padC88[0xCEC - 0xC88];
    CWeapon2LockOnList* m_pTargetList;        // 0xCEC
    u8 m_padCF0[0xD14 - 0xCF0];
    CWeapon2LockOnPed* m_pFallbackTarget;     // 0xD14
};

s32 BuildLockOnTargetList(CWeapon2LockOnPed* ped) __asm__("FUN_002d7240");
void AddLockOnTargetCandidate(f32 maxRange, CWeapon2LockOnPed* shooter, CWeapon2LockOnEntity* candidate) __asm__("FUN_002d7628");

#ifdef NON_MATCHING
static inline void TryAddPedLockOnCandidate(f32 range, CWeapon2LockOnPed* shooter, CWeapon2LockOnPed* candidate) {
    s32 state = candidate->m_nPedState;
    CWeapon2LockOnPed* preferredTarget = (CGame_nastyGame == 0) ? shooter->m_pFallbackTarget : shooter->m_pCurrentTarget;
    if ((state == 0x39 || state == 0x3A) && candidate != preferredTarget) {
        return;
    }
    if (CGame_nastyGame == 0 && (state == 0x2D || state == 0x30 || state == 0x2E)) {
        return;
    }
    CWeapon2LockOnPed* currentTarget = shooter->m_pCurrentTarget;
    if (IsPedInVehicle((s32)candidate) == 0 ||
        (candidate->m_pVehicle != NULL && candidate->m_pVehicle->m_nVehicleType == 6)) {
        if (candidate->m_pOwner == shooter && (candidate->m_nPedFlags & 0x200000000000000ULL) == 0) {
            // Skip own ped unless flagged
        } else if ((candidate->m_nPedFlags & 0x10000000000ULL) == 0) {
            AddLockOnTargetCandidate(range, shooter, (CWeapon2LockOnEntity*)candidate);
            return;
        }
    }
    if (candidate == currentTarget) {
        AddLockOnTargetCandidate(range, shooter, (CWeapon2LockOnEntity*)candidate);
    }
}

s32 BuildLockOnTargetList(CWeapon2LockOnPed* ped) {
    FUN_00470150((s32)ped->m_pTargetList->m_listHeader);
    CWeapon2LockOnWeaponInfo* weaponInfo =
        (CWeapon2LockOnWeaponInfo*)GetWeaponInfoForType(ped->m_aWeapons[ped->m_nCurrentWeaponSlot].m_eWeaponType);
    f32 range = weaponInfo->m_fRange;
    if (range < (f32)D_004883AE * 30.0f) {
        u32 nearPedCount = ped->m_nNumNearPeds;
        for (u32 i = 0; i < nearPedCount; i++) {
            TryAddPedLockOnCandidate(range, ped, ped->m_apNearPeds[i]);
        }
    } else {
        for (s32 i = ms_pPedPool->m_nSize - 1; i >= 0; i--) {
            CWeapon2LockOnPed* candidate = ms_pPedPool->GetSlot<CWeapon2LockOnPed>(i, 0xD20);
            if (candidate == NULL || candidate == ped) {
                continue;
            }
            TryAddPedLockOnCandidate(range, ped, candidate);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        CWeapon2LockOnObject* obj = (CWeapon2LockOnObject*)CObjectPool_GetAt(ms_pObjectPool, ped->m_anTargetObjects[i]);
        if (obj != NULL && (obj->m_nObjectFlags & 0x200000ULL) == 0) {
            AddLockOnTargetCandidate(range, ped, (CWeapon2LockOnEntity*)obj);
        }
    }
    FUN_00479958((s32)ped->m_pTargetList->m_listHeader, 0);
    CWeapon2LockOnCandidateNode* head = ped->m_pTargetList->m_pHead;
    return (head->m_pNext != head) ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7240);
#endif

#ifdef NON_MATCHING
void AddLockOnTargetCandidate(f32 maxRange, CWeapon2LockOnPed* shooter, CWeapon2LockOnEntity* candidate) {
    f32 dx = candidate->m_fPosX - shooter->m_fPosX;
    f32 dy = candidate->m_fPosY - shooter->m_fPosY;
    f32 distSq = dx * dx + dy * dy;
    f32 dist = Sqrt(distSq);
    if (dist <= maxRange) {
        f32 nx = 1.0f;
        f32 ny = dy;
        if (distSq > 0.0f) {
            f32 inv = 1.0f / dist;
            ny = dy * inv;
            nx = dx * inv;
        }
        f32 forwardDot = ClampF(nx * shooter->m_fForwardX + ny * shooter->m_fForwardY, -1.0f, 1.0f);
        f32 angleToForward = Acos(forwardDot);
        f32 northDot = ClampF(ny, -1.0f, 1.0f);
        f32 angleY = Acos(northDot);
        if (nx < 0.0f) {
            angleY = -angleY;
        }
        CWeapon2LockOnCandidateNode* head = shooter->m_pTargetList->m_pHead;
        CWeapon2LockOnCandidateNode* node = (CWeapon2LockOnCandidateNode*)StlPoolAlloc(0x24);
        if (node != (CWeapon2LockOnCandidateNode*)-8) {
            node->m_fDirX = nx;
            node->m_fDirY = ny;
            node->m_pEntity = candidate;
            node->m_fDist = dist;
            node->m_fAngleY = angleY;
            node->m_fAngleToForward = angleToForward;
            node->m_bFilteredOut = 0;
        }
        CWeapon2LockOnCandidateNode* prev = head->m_pPrev;
        node->m_pNext = head;
        node->m_pPrev = prev;
        prev->m_pNext = node;
        head->m_pPrev = node;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7628);
#endif

#ifdef NON_MATCHING
void Weapon2_Call18F450(s32 arg) __asm__("FUN_002d7850");
void Weapon2_Call18F450(s32 arg) {
    FUN_0018f450(arg, 0, 0);
}
#else
void FUN_002d7850(s32 param_1) {
    FUN_0018f450(param_1, 0, 0);
}
#endif

#ifdef NON_MATCHING
bool Weapon2_IsActive18EE48(void) __asm__("FUN_002d7870");
bool Weapon2_IsActive18EE48(void) {
    return FUN_0018ee48() != 0;
}
#else
bool FUN_002d7870(void) {
    return FUN_0018ee48() != 0;
}
#endif

s32 FUN_002d78e0(s32 param_1, s32 param_2);

#ifdef NON_MATCHING
s32 RsEventHandlerCase1(s32 param) __asm__("FUN_002d7890");
s32 RsEventHandlerCase1(s32 param) {
    FUN_002d78e0(2, param);
    return 1;
}
#else
s32 FUN_002d7890(s32 param_1) {
    FUN_002d78e0(2, param_1);
    return 1;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
bool RsEventHandlerCase21(s32 param) __asm__("FUN_002d78b8");
bool RsEventHandlerCase21(s32 param) {
    return StrCmp(param, D_004B2C30) == 0;
}
#else
bool FUN_002d78b8(s32 param_1) {
    return StrCmp(param_1, D_004B2C30) == 0;
}
__asm__("nop\n");
#endif

struct RsGlobalType {
    const void* appName;    // 0x00
    s32 maximumWidth;       // 0x04
    s32 maximumHeight;      // 0x08
    s32 width;              // 0x0C
    s32 height;             // 0x10
    s32 maxFPS;             // 0x14
    s32 quit;               // 0x18 (D_0051E4B0)
    s32 pad1C;              // 0x1C
    s32 keyboard;           // 0x20
    s32 mouse;              // 0x24
    s32 pad;                // 0x28
    s32 field_2C;           // 0x2C
    s32 field_30;           // 0x30
    s32 field_34;           // 0x34
};

void RsRwTerminate(void) __asm__("FUN_002d79c0");
s32 RsEventHandler(s32 event, s32 param) __asm__("FUN_002d78e0");
s32 RsRwInitialize(s32 param) __asm__("FUN_002d79f0");
s32 RsInitialize(void) __asm__("FUN_002d7aa0");

#ifdef NON_MATCHING
s32 RsEventHandler(s32 event, s32 param) {
    s32 result = AppEventHandler();
    if (event == 0x1A) {
        D_0051E4B0 = 1;
    }
    if (result == 2) {
        switch (event) {
        case 1:
            return RsEventHandlerCase1(param) != 0;
        case 3:
            return result;
        case 8:
        case 0x13:
        case 0x15:
            return 1;
        case 0x11:
            return RsRwInitialize(param) != 0;
        case 0x12:
            RsRwTerminate();
            return 1;
        case 0x14:
            return RsInitialize() != 0;
        case 0x21:
            return RsEventHandlerCase21(param) != 0;
        default:
            return result;
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d78e0);
#endif

#ifdef NON_MATCHING
void RsRwTerminate(void) __asm__("FUN_002d79c0");
void RsRwTerminate(void) {
    FUN_001753f0();
    FUN_001753f8();
    FUN_00175400();
}
#else
void FUN_002d79c0(void) {
    FUN_001753f0();
    FUN_001753f8();
    FUN_00175400();
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
s32 RsRwInitialize(s32 param) {
    if (FUN_00174fe0(0) != 0) {
        RsEventHandler(3, 0);
        if (RsEventHandler(7, 0) != 0) {
            if (RsEventHandler(4, 0) == 0) {
                return 0;
            }
            if (FUN_00175000(1) != 0) {
                if (RsEventHandler(0x13, param) != 0 && FUN_00175050() != 0) {
                    RsEventHandler(8, 0);
                    return 1;
                }
                FUN_001753f8();
            }
            FUN_00175400();
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d79f0);
#endif

#ifdef NON_MATCHING
s32 RsInitialize(void) {
    RsGlobalType* rsGlobal = (RsGlobalType*)D_0051E498;
    rsGlobal->appName = D_004B2CC8;
    rsGlobal->width = 480;
    rsGlobal->height = 272;
    rsGlobal->maxFPS = 30;
    rsGlobal->field_2C = 1;
    rsGlobal->field_30 = 0;
    rsGlobal->maximumWidth = 480;
    rsGlobal->maximumHeight = 272;
    rsGlobal->quit = 0;
    rsGlobal->keyboard = 0;
    rsGlobal->pad = 0;
    rsGlobal->mouse = 0;
    rsGlobal->field_34 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7aa0);
#endif

#ifdef NON_MATCHING
namespace {
struct CPickupScriptState {
    u8 pad_00[0x10];
    s32 m_nIp; // 0x10
};

struct CUsedObjectEntry {
    u8 pad_00[0x18];
    s32 m_nModelIndex; // 0x18
};

struct CGameModelIndices {
    u8 pad_00[0x50];
    s16 m_nMoneyPickupModel; // 0x50
    u8 pad_52[0x5C];
    s16 m_nAssetPickupModel; // 0xAE
};

struct CPickupObject {
    u8 pad_00[0x56];
    s16 m_nModelIndex; // 0x56
};

struct CPickupEntry {
    CVector m_vecPos;        // 0x00
    u8 pad_0C[0x14];
    CPickupObject* m_pObject; // 0x20
    u8 pad_24[0x10];
    s16 m_nPickupType;       // 0x34
    u8 pad_36[0x02];
    u8 m_bActive;            // 0x38
    u8 pad_39[0x07];
}; // size 0x40

union CScriptParam {
    s32 i;
    f32 f;
};

static inline CScriptParam* GetScriptParams() {
    return (CScriptParam*)ScriptParams;
}

static inline s32 ResolvePickupModel(s32 model) {
    if (model < 0) {
        const CUsedObjectEntry* usedObjects = (const CUsedObjectEntry*)CTheScripts_UsedObjectArray;
        return usedObjects[-model].m_nModelIndex;
    }
    return model;
}
} // namespace

s32 Command_CreatePickup(u8* script) __asm__("FUN_002d7b00");
s32 Command_CreatePickup(u8* script) {
    CVector pos;
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();

    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 5, params);
    s32 model = ResolvePickupModel(params[0].i);
    pos.x = params[2].f;
    pos.y = params[3].f;
    pos.z = params[4].f;
    if (pos.z == -100.0f || pos.z <= -250.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y) + 0.5f;
    }
    CPickups_GetActualPickupIndex(CRunningScript_CollectNextParameterWithoutIncreasingPC(runningScript, runningScript->m_nIp));
    params[0].i = CPickups_GenerateNewOne(&pos, model, (u8)params[1].i, 0, 0, 0, 0);
    CRunningScript_StoreParameters(runningScript, &runningScript->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7b00);
#endif

#ifdef NON_MATCHING
s32 FUN_002d7c48(u8* script) {
    reinterpret_cast<CRunningScript*>(script)->CollectParameters(&reinterpret_cast<CRunningScript*>(script)->m_nIp, 1, ScriptParams);
    UpdateCompareFlag(script, CPickups_IsPickUpPickedUp(ScriptParams[0]) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7c48);
#endif

#ifdef NON_MATCHING
s32 Command_RemovePickup(u8* script) __asm__("FUN_002d7d08");
s32 Command_RemovePickup(u8* script) {
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();
    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 1, params);
    CPickups_RemovePickUp(params[0].i);
    return 0;
}
#else
s32 FUN_002d7d08(u8* script) {
    FUN_00254b90(script, script + 0x10, 1, ScriptParams);
    CPickups_RemovePickUp(ScriptParams[0]);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Command_CreateMoneyPickup(u8* script) __asm__("FUN_002d7d48");
s32 Command_CreateMoneyPickup(u8* script) {
    CVector pos;
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();
    const CGameModelIndices* modelIndices = (const CGameModelIndices*)gpModelIndices;

    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 4, params);
    pos.x = params[0].f;
    pos.y = params[1].f;
    pos.z = params[2].f;
    if (pos.z == -100.0f || pos.z <= -250.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y) + 0.5f;
    }
    CPickups_GetActualPickupIndex(CRunningScript_CollectNextParameterWithoutIncreasingPC(runningScript, runningScript->m_nIp));
    s16 moneyModel = modelIndices->m_nMoneyPickupModel;
    params[0].i = CPickups_GenerateNewOne(&pos, moneyModel, 8, params[3].i, 0, 0, 0);
    CRunningScript_StoreParameters(runningScript, &runningScript->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7d48);
#endif

#ifdef NON_MATCHING
s32 Command_CreatePickupWithAmmo(u8* script) __asm__("FUN_002d7e70");
s32 Command_CreatePickupWithAmmo(u8* script) {
    CVector pos;
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();

    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 6, params);
    s32 model = ResolvePickupModel(params[0].i);
    pos.x = params[3].f;
    pos.y = params[4].f;
    pos.z = params[5].f;
    if (pos.z == -100.0f || pos.z <= -250.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y) + 0.5f;
    }
    CPickups_GetActualPickupIndex(CRunningScript_CollectNextParameterWithoutIncreasingPC(runningScript, runningScript->m_nIp));
    params[0].i = CPickups_GenerateNewOne(&pos, model, (u8)params[1].i, params[2].i, 0, 0, 0);
    CRunningScript_StoreParameters(runningScript, &runningScript->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7e70);
#endif

#ifdef NON_MATCHING
s32 Command_IsPickupNearPoint(u8* script) __asm__("FUN_002d7fb8");
s32 Command_IsPickupNearPoint(u8* script) {
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();
    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 4, params);

    CVector targetPos;
    targetPos.x = params[0].f;
    targetPos.y = params[1].f;
    targetPos.z = params[2].f;
    f32 radius = params[3].f;

    bool found = false;
    CPickupEntry* pickups = (CPickupEntry*)CPickups_aPickUps;
    for (u32 i = 0; i < 0x150 && !found; i++) {
        if (pickups[i].m_bActive != 0) {
            CVector delta = pickups[i].m_vecPos - targetPos;
            if (Sqrt(delta.MagnitudeSqr()) < radius) {
                found = true;
            }
        }
    }
    UpdateCompareFlag(script, found);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d7fb8);
#endif

#ifdef NON_MATCHING
s32 Command_CreateAssetPickup(u8* script) __asm__("FUN_002d8180");
s32 Command_CreateAssetPickup(u8* script) {
    CVector pos;
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();
    const CGameModelIndices* modelIndices = (const CGameModelIndices*)gpModelIndices;

    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 5, params);
    pos.x = params[0].f;
    pos.y = params[1].f;
    pos.z = params[2].f;
    if (pos.z == -100.0f || pos.z <= -250.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y) + 0.5f;
    }
    CPickups_GetActualPickupIndex(CRunningScript_CollectNextParameterWithoutIncreasingPC(runningScript, runningScript->m_nIp));
    s16 assetModel = modelIndices->m_nAssetPickupModel;
    params[0].i = CPickups_GenerateNewOne(&pos, assetModel, 0xC, params[3].i, params[4].i, 0, 0);
    CRunningScript_StoreParameters(runningScript, &runningScript->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d8180);
#endif

#ifdef NON_MATCHING
s32 Command_GetPickupModelNearPoint(u8* script) __asm__("FUN_002d82a8");
s32 Command_GetPickupModelNearPoint(u8* script) {
    CPickupScriptState* runningScript = (CPickupScriptState*)script;
    CScriptParam* params = GetScriptParams();
    s32 result = -1;

    reinterpret_cast<CRunningScript*>(runningScript)->CollectParameters(reinterpret_cast<u32*>(&runningScript->m_nIp), 4, params);
    CVector targetPos;
    targetPos.x = params[0].f;
    targetPos.y = params[1].f;
    targetPos.z = params[2].f;
    f32 radius = params[3].f;

    bool found = false;
    CPickupEntry* pickups = (CPickupEntry*)CPickups_aPickUps;
    for (u32 i = 0; i < 0x150 && !found; i++) {
        if (pickups[i].m_bActive != 0 && pickups[i].m_nPickupType == 4) {
            CVector delta = pickups[i].m_vecPos - targetPos;
            if (Sqrt(delta.MagnitudeSqr()) < radius && pickups[i].m_pObject != NULL) {
                found = true;
                result = CPickups_WeaponForModel(pickups[i].m_pObject->m_nModelIndex);
            }
        }
    }
    params[0].i = result;
    CRunningScript_StoreParameters(runningScript, &runningScript->m_nIp, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d82a8);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D8438);

#ifdef NON_MATCHING
struct VehicleHandlingEntry {
    f32 field_00; // 0x00 -> entity + 0xD0
    f32 field_04; // 0x04 -> entity + 0xD4
    f32 field_08; // 0x08 -> entity + 0xDC
    f32 field_0C; // 0x0C -> entity + 0xE0
    f32 field_10; // 0x10 -> entity + 0x158
    f32 field_14; // 0x14 -> entity + 0x1C8
    f32 field_18; // 0x18 -> entity + 0x1CC
    u8  field_1C; // 0x1C -> entity + 0x1D9
    u8  field_1D; // 0x1D -> entity + 0x1DA
    u8  flags_1E; // 0x1E -> entity + 0x1E0 bit 27
    u8  field_1F; // 0x1F -> entity + 0x1E0
    u8  field_20; // 0x20 -> entity + 0x1E1
    u8  pad_21[3];
};

struct VehicleModelInfoRef {
    u8  pad_00[0x1A];
    s16 handlingId; // 0x1A
};

struct VehicleHandlingTarget {
    u8  pad_00[0x48];
    u64 flags_48;   // 0x48
    u8  pad_50[0x80];
    f32 field_D0;   // 0xD0
    f32 field_D4;   // 0xD4
    u8  pad_D8[0x04];
    f32 field_DC;   // 0xDC
    f32 field_E0;   // 0xE0
    u8  pad_E4[0x04];
    u64 flags_E8;   // 0xE8
    u8  pad_F0[0x68];
    f32 field_158;  // 0x158
    u8  pad_15C[0x6C];
    f32 field_1C8;  // 0x1C8
    f32 field_1CC;  // 0x1CC
    u8  pad_1D0[0x09];
    u8  field_1D9;  // 0x1D9
    u8  field_1DA;  // 0x1DA
    u8  pad_1DB[0x05];
    u64 flags_1E0;  // 0x1E0 (low bytes overwritten by field_1E0/field_1E1)
};

void ApplyVehicleModelHandling(s32 modelIndex, VehicleHandlingTarget* target) __asm__("FUN_002d8448");
void ApplyVehicleModelHandling(s32 modelIndex, VehicleHandlingTarget* target) {
    VehicleModelInfoRef* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        modelInfo = reinterpret_cast<VehicleModelInfoRef*>(ms_modelInfoPtrs[modelIndex]);
    }
    if (modelInfo->handlingId != -1) {
        const VehicleHandlingEntry* handling =
            reinterpret_cast<const VehicleHandlingEntry*>(gObjectData + modelInfo->handlingId * 0x24);
        target->field_D0 = handling->field_00;
        target->field_D4 = handling->field_04;
        target->field_DC = handling->field_08;
        target->field_E0 = handling->field_0C;
        target->field_158 = handling->field_10;
        target->field_1C8 = handling->field_14;
        target->field_1CC = handling->field_18;
        target->field_1D9 = handling->field_1C;
        target->field_1DA = handling->field_1D;
        if (handling->flags_1E & 1) {
            target->flags_1E0 |= 0x8000000ULL;
        } else {
            target->flags_1E0 &= ~0x8000000ULL;
        }
        u8* targetBytes = reinterpret_cast<u8*>(target);
        targetBytes[0x1E0] = handling->field_1F;
        targetBytes[0x1E1] = handling->field_20;
        if (handling->field_00 >= 99998.0f) {
            target->flags_48 |= 0x40000ULL;
            target->flags_E8 = (target->flags_E8 & ~0x200000000ULL) | 0xC00000000ULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d8448);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002D85C0);

#ifdef NON_MATCHING
struct SpecialEntity {
    u8  pad_00[0x5C];
    u8* vtable;         // 0x5C
    u8  pad_60[0x698];
    s32 field_6F8[10];  // 0x6F8..0x71C
    u8  pad_720[0x1E0];
    s32 isType12;       // 0x900
    s32 field_904;      // 0x904
    s32 field_908;      // 0x908
    s32 field_90C;      // 0x90C
    s32 modelSlots[16]; // 0x910..0x94C
    s32 randomFlag;     // 0x950
    s32 field_954;      // 0x954
};

SpecialEntity* InitSpecialEntity(SpecialEntity* self, s32 entityType, s16 modelIndex) __asm__("FUN_002d85c8");
SpecialEntity* InitSpecialEntity(SpecialEntity* self, s32 entityType, s16 modelIndex) {
    FUN_001ed840(reinterpret_cast<s32>(self));
    self->vtable = D_00490840;
    if (modelIndex == 0) {
        modelIndex = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(FindPlayerPed()) + 0x56);
    }
    FUN_001eeca0(reinterpret_cast<s32>(self), modelIndex);
    for (s32 i = 9; i >= 0; i--) {
        self->field_6F8[i] = 0;
    }
    self->isType12 = (entityType == 0x12) ? 1 : 0;
    self->field_904 = 0;
    self->field_90C = 0;
    self->field_908 = 0;
    for (s32 i = 0; i < 16; i++) {
        u16 maxIdx = *reinterpret_cast<u16*>(gpModelIndices);
        u32 randVal = GetRandomNumber();
        s32 idx = Mul64(randVal, maxIdx - 0xA9) + 0xAA;
        if (IsCarModel(idx) == 0 && IsPlaneModel(idx) == 0) {
            self->modelSlots[i] = -0x3C0;
        } else {
            self->modelSlots[i] = idx;
        }
    }
    self->randomFlag = (RandFloat01() < D_004C32E8) ? 1 : 0;
    self->field_954 = 0;
    return self;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d85c8);
#endif

#ifdef NON_MATCHING
void DestroySpecialEntity(SpecialEntity* self, u64 deleteFlags) __asm__("FUN_002d8728");
void DestroySpecialEntity(SpecialEntity* self, u64 deleteFlags) {
    self->vtable = D_00490840;
    RemoveFromVehicle(reinterpret_cast<s32>(self));
    DestroyPed(reinterpret_cast<s32>(self), 0);
    if ((deleteFlags & 1) != 0) {
        FreeToPool(reinterpret_cast<s32>(self));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d8728);
#endif

#ifdef NON_MATCHING
namespace {

enum eCivilianPedState {
    CIV_PED_WANDER_RANGE = 4,
    CIV_PED_WANDER_PATH = 5,
    CIV_PED_SEEK_POS = 6,
    CIV_PED_SEEK_ENTITY = 7,
    CIV_PED_FACE_PHONE = 0x12,
    CIV_PED_MAKE_CALL = 0x13,
    CIV_PED_MUG = 0x15,
    CIV_PED_SOLICIT = 0x1C,
    CIV_PED_UNKNOWN = 0x25,
    CIV_PED_DRIVING = 0x37,
    CIV_PED_DYING = 0x39,
    CIV_PED_DEAD = 0x3A,
    CIV_PED_DROWNING = 0x44
};

enum eCivilianObjective {
    CIV_OBJ_NONE = 0,
    CIV_OBJ_GUARD_SPOT = 4,
    CIV_OBJ_GOTO_CHAR_ON_FOOT = 8,
    CIV_OBJ_KILL_CHAR_ON_FOOT = 9,
    CIV_OBJ_GOTO_AREA_ON_FOOT = 0x0C,
    CIV_OBJ_FOLLOW_CHAR_IN_FORMATION = 0x0F,
    CIV_OBJ_LEAVE_CAR = 0x10,
    CIV_OBJ_AIM_GUN_AT = 0x16,
    CIV_OBJ_RUN_TO_AREA = 0x18,
    CIV_OBJ_SPRINT_TO_AREA = 0x19,
    CIV_OBJ_KILL_CHAR_ANY_MEANS = 0x27,
    CIV_OBJ_USE_ATTRACTOR_28 = 0x28,
    CIV_OBJ_USE_ATTRACTOR_2B = 0x2B,
    CIV_OBJ_USE_ATTRACTOR_2C = 0x2C,
    CIV_OBJ_USE_ATTRACTOR_2D = 0x2D,
    CIV_OBJ_USE_ATTRACTOR_31 = 0x31,
    CIV_OBJ_USE_ATTRACTOR_35 = 0x35
};

enum eCivilianThreatFlag {
    CIV_THREAT_GUN = 0x100000,
    CIV_THREAT_EXPLOSION = 0x800000,
    CIV_THREAT_DEAD_PEDS = 0x2000000
};

enum eCivilianEventType {
    CIV_EVENT_DEAD_PED = 6,
    CIV_EVENT_EXPLOSION = 0x0D
};

enum eCivilianCrimeType {
    CIV_CRIME_POSSESSION_GUN = 1
};

enum eCivilianPedFlags {
    CIV_FLAG_WAS_POSTPONED = 0x10000ULL,
    CIV_TASK_FLAG_NO_AI = 0x400000000ULL,
    CIV_FLAG2_IGNORE_MELEE_CHECK = 0x2000000000ULL
};

struct CPhoneInfoData {
    u8 m_pad00[0x10];
    CPhoneSlot m_aPhones[1]; // 0x10 + idx * 0x40 -> state at +0x40
};

struct CSwitchRoadsInAreaCmd {
    u16 m_nType;
    u8 m_nId;
    u8 m_nPad03;
    CVector m_vecMin; // 0x04..0x0F
    CVector m_vecMax; // 0x10..0x1B
    u16 m_nFlags;     // 0x1C..0x1D
    u16 m_nPad1E;
};

struct CClearVehiclesInAreaCmd {
    u16 m_nType;
    u8 m_nId;
    u8 m_nPad03;
    CVector m_vecPos; // 0x04..0x0F
    f32 m_fRadius;    // 0x10..0x13
};

struct CPedTaskInfo {
    u8 m_pad00[0x28];
    u64 m_nFlags; // 0x28
    u8 m_pad30[0x10];
}; // 0x40 bytes

struct CPedTaskInfoTable {
    u8 m_pad00[0x08];
    CPedTaskInfo* m_pEntries; // 0x08
};

static inline bool IsCivilianAttractorOrAreaObjective(s32 objective) {
    return objective == CIV_OBJ_RUN_TO_AREA ||
           objective == CIV_OBJ_SPRINT_TO_AREA ||
           objective == CIV_OBJ_USE_ATTRACTOR_31 ||
           objective == CIV_OBJ_KILL_CHAR_ANY_MEANS ||
           objective == CIV_OBJ_USE_ATTRACTOR_28 ||
           objective == CIV_OBJ_USE_ATTRACTOR_2B ||
           objective == CIV_OBJ_USE_ATTRACTOR_2C ||
           objective == CIV_OBJ_USE_ATTRACTOR_2D ||
           objective == CIV_OBJ_USE_ATTRACTOR_35;
}

static inline bool IsEntityPed(const CEntity* entity) {
    return ((entity->m_nFlags >> 1) & 7) == 3;
}

static inline f32 DistanceSqr2D(f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 dx = x1 - x2;
    f32 dy = y1 - y2;
    return dx * dx + dy * dy;
}

static inline CPed* FindPlayerPedLocal() {
    return reinterpret_cast<CPed*>(FindPlayerPed());
}

} // namespace

class CCivilianPed : public CPed {
public:
    void ProcessControl() __asm__("FUN_002d8788");
    s32 IsAttractedTo(s32 attractorType) __asm__("FUN_002d91b8");
    void LookForInterestingNodes() __asm__("FUN_002d9210");
    void LookForDesiredCar() __asm__("FUN_002d9860");
    s32 IsVehicleModelDesired(s32 modelIndex) __asm__("FUN_002d9ce8");
    void CivilianAI() __asm__("FUN_002d9d18");
    s32 RunToReportCrime(s32 crimeToReport) __asm__("FUN_002daa08");

    inline void ScanForDelayedResponseThreats() {
        FUN_001f0b28(reinterpret_cast<s32>(this));
    }
    inline void CheckThreatValidity() {
        FUN_001f0bb0(reinterpret_cast<s32>(this));
    }
    inline CEntity* GetThreatEntity() {
        return reinterpret_cast<CEntity*>(::GetThreatEntity(reinterpret_cast<s32>(this)));
    }
    inline void GetEventOrThreatPosition(CVector2D* outPos) {
        GetPedEventOrThreat(outPos, reinterpret_cast<s32>(this));
    }
    inline void SetLookFlag(CEntity* entity, s32 checkAngle, s32 arg3 = 0, s32 arg4 = 0) {
        CPed_SetLookFlag(reinterpret_cast<s32>(this), reinterpret_cast<s32>(entity), checkAngle, arg3, arg4);
    }
    inline void SetLookFlag(f32 angle, s32 checkAngle, s32 arg3 = 0, s32 arg4 = 0) {
        FUN_001f0cb0(angle, reinterpret_cast<s32>(this), checkAngle, arg3, arg4);
    }
    inline void SetLookTimer(s32 time) {
        CPed_SetLookTimer(reinterpret_cast<s32>(this), time);
    }
    inline void SetDuck(s32 time, s32 arg) {
        CPed_SetDuck(reinterpret_cast<s32>(this), time, arg);
    }
    inline void SetInvestigateEvent(s32 eventType, CVectorPad* pos, f32 radius, s32 time) {
        u32 radiusBits = *reinterpret_cast<u32*>(&radius);
        FUN_001d6e00(radiusBits, 0, reinterpret_cast<s32>(this), eventType, pos, time);
    }
    inline void SetPedObjectiveWithTarget(s32 objective, CEntity* target) {
        ::SetPedObjectiveWithTarget(reinterpret_cast<s32>(this), objective, reinterpret_cast<s32>(target));
    }
    inline void ClearThreatOrStartFleePath() {
        ClearNextPathNode(reinterpret_cast<s32>(this));
    }
};

void CCivilianPed::ProcessControl() {
    CColPoint foundCol;

    static_cast<CPed*>(this)->ProcessControl();
    if ((m_nFlags & CIV_FLAG_WAS_POSTPONED) != 0) {
        return;
    }
    if (DyingOrDead()) {
        return;
    }

    CWeapon_Update(reinterpret_cast<s32>(GetWeapon()), m_audioEntityId, 0);

    switch (m_nPedState) {
    case CIV_PED_WANDER_RANGE:
    case CIV_PED_WANDER_PATH:
        if (IsVisible()) {
            ScanForInterestingStuff();
        }
        break;
    case CIV_PED_SEEK_ENTITY:
        if (CPed_GetSeekTarget(reinterpret_cast<s32>(this)) != 0) {
            s32 seekTarget = CPed_GetSeekTarget(reinterpret_cast<s32>(this));
            SetPedSeekPos(reinterpret_cast<s32>(this), seekTarget + 0x30);
            goto seek_pos;
        }
        RestorePreviousState();
        break;
    case CIV_PED_SEEK_POS:
    seek_pos:
        if (Seek()) {
            if (IsCivilianAttractorOrAreaObjective(m_objective) &&
                CPed_HasNextPathNode(reinterpret_cast<s32>(this)) != 0) {
                ClearNextPathNode(reinterpret_cast<s32>(this));
                break;
            }
            if (m_nField790 == 1) {
                CPhoneInfoData* phoneInfo = reinterpret_cast<CPhoneInfoData*>(D_0051F710);
                CPhoneSlot& phone = phoneInfo->m_aPhones[m_nPhoneId];
                if (phone.m_nState == 0) {
                    phone.m_nState = 1;
                    SetPedState(CIV_PED_FACE_PHONE);
                } else {
                    RestorePreviousState();
                    m_nPhoneId = -1;
                }
                break;
            }
            if (m_objective == CIV_OBJ_KILL_CHAR_ON_FOOT ||
                m_objective == CIV_OBJ_GOTO_CHAR_ON_FOOT) {
                break;
            }
            if (m_pedInObjective != NULL && m_objective == CIV_OBJ_FOLLOW_CHAR_IN_FORMATION) {
                f32 moveDist = Sqrt(m_fTargetMoveSpeedX * m_fTargetMoveSpeedX +
                                    m_fTargetMoveSpeedY * m_fTargetMoveSpeedY);
                if (moveDist == 0.0f && m_pedInObjective->m_nMoveState == 1) {
                    m_fRotationDest = m_pedInObjective->m_fRotationCur;
                }
                break;
            }
            if (m_objective == CIV_OBJ_GOTO_AREA_ON_FOOT &&
                m_pedInObjective != NULL &&
                m_pedInObjective->m_nMoveState != 1) {
                SetMoveState(m_pedInObjective->m_nMoveState);
                break;
            }
            if (IsCivilianAttractorOrAreaObjective(m_objective)) {
                ResetPedState();
                break;
            }
            RestorePreviousState();
        }
        break;
    case CIV_PED_FACE_PHONE:
        if (FacePhone()) {
            SetPedState(CIV_PED_MAKE_CALL);
        }
        break;
    case CIV_PED_MAKE_CALL:
        if (MakePhonecall()) {
            SetWanderPath(static_cast<s8>(GetRandomNumber() & 7));
        }
        break;
    case CIV_PED_MUG:
        Mug();
        break;
    case CIV_PED_SOLICIT:
        Solicit();
        break;
    case CIV_PED_UNKNOWN: {
        s32 pedsInSameState = 0;
        Idle();
        if (m_nPedType > 6 && m_nPedType < 0x10) {
            for (u32 i = 0; i < m_nNumNearPeds; i++) {
                CPed* nearPed = m_apNearPeds[i];
                if (nearPed->m_nPedType == m_nPedType && nearPed->m_nPedState == CIV_PED_UNKNOWN) {
                    pedsInSameState++;
                }
            }
            if (pedsInSameState < 5) {
                for (u32 i = 0; i < m_nNumNearPeds; i++) {
                    CPed* nearPed = m_apNearPeds[i];
                    if (nearPed->m_nPedType == m_nPedType && nearPed->m_nPedState == CIV_PED_WANDER_PATH) {
                        nearPed->SetPedState(CIV_PED_UNKNOWN);
                        if (nearPed->m_nPedType < 7 || nearPed->m_nPedType > 0xF) {
                            u32 randVal = GetRandomNumber();
                            nearPed->SetObjectiveTimer(Mul64(randVal, 3000) + 6000);
                        }
                    }
                }
            }
        }
        break;
    }
    case CIV_PED_DRIVING: {
        typedef void (*DrivingFn)(CPed*);
        reinterpret_cast<DrivingFn*>(m_vtable)[0x84 / 4](this);
        CPlayerInfo* players = reinterpret_cast<CPlayerInfo*>(gPlayers);
        CPlayerInfo& player = players[PlayerInFocus];
        if (m_nPedType != PEDTYPE_PROSTITUTE || player.m_pHooker != this) {
            break;
        }
        if (CTimer::m_snTimeInMilliseconds > player.m_nNextSexFrequencyUpdateTime) {
            CVehicle* veh = m_pMyVehicle;
            if (m_nPedState == CIV_PED_DRIVING &&
                veh->m_pDriver != NULL &&
                veh->m_pDriver->IsPlayer() &&
                veh->m_pDriver->m_nPedState == CIV_PED_DRIVING) {
                CEntity* foundEntLocal = NULL;
                CWorld::ProcessVerticalLine(-100.0f, &veh->m_matrix.pos, &foundCol, &foundEntLocal,
                                            1, 0, 0, 0, 0, 0, NULL, 0);
                f32 speedSq = veh->m_vecFrictionMoveSpeed.x * veh->m_vecFrictionMoveSpeed.x +
                              veh->m_vecFrictionMoveSpeed.y * veh->m_vecFrictionMoveSpeed.y +
                              veh->m_vecFrictionMoveSpeed.z * veh->m_vecFrictionMoveSpeed.z;
                if (speedSq >= 0.0001f ||
                    foundCol.m_nSurfaceTypeB == SURFACE_DEFAULT ||
                    foundCol.m_nSurfaceTypeB == SURFACE_TARMAC ||
                    foundCol.m_nSurfaceTypeB == SURFACE_PAVEMENT) {
                    player.m_nNextSexFrequencyUpdateTime = CTimer::m_snTimeInMilliseconds + 3000;
                    if (player.m_nSexFrequency - 251 < 749) {
                        player.m_nSexFrequency = 250;
                    } else {
                        player.m_nSexFrequency = 1200;
                    }
                } else if (CVehicle_HasRoof(reinterpret_cast<s32>(this)) == 0) {
                    bWanderPathAfterExitingCar = true;
                    player.m_pHooker = NULL;
                    veh->m_pDriver->m_fHealth = 125.0f;
                    FUN_00181ed8(reinterpret_cast<s32>(this));
                    ::SetPedObjectiveWithTarget(reinterpret_cast<s32>(this), CIV_OBJ_LEAVE_CAR, reinterpret_cast<s32>(veh));
                    veh->m_pDriver->Say(0x7E);
                } else {
                    f32 randVal = RandFloat01();
                    veh->ApplyTurnForce(0.0f, 0.0f,
                                        (randVal * -0.40000004f - 0.8f) * m_fMass,
                                        m_matrix.pos.x - veh->m_matrix.pos.x,
                                        m_matrix.pos.y - veh->m_matrix.pos.y,
                                        0.0f);
                    DMAudio_PlayOneShot(0, 0x3F800000, DMAudio, veh->m_audioEntityId, 0x17);
                    veh->m_pDriver->Say(0x7F);
                    Say(0x7F);
                    if (player.m_nMoney < 10 || player.m_nSexFrequency < 251) {
                        bWanderPathAfterExitingCar = true;
                        player.m_pHooker = NULL;
                        FUN_00181ed8(reinterpret_cast<s32>(this));
                        ::SetPedObjectiveWithTarget(reinterpret_cast<s32>(this), CIV_OBJ_LEAVE_CAR, reinterpret_cast<s32>(veh));
                        veh->m_pDriver->Say(0x7E);
                    } else {
                        u32 freq = player.m_nSexFrequency;
                        player.m_nNextSexFrequencyUpdateTime = CTimer::m_snTimeInMilliseconds + freq;
                        u32 nextFreq = (freq > 349) ? (freq - 30) : (freq - 10);
                        player.m_nSexFrequency = (nextFreq > 249) ? nextFreq : 250;
                        CPed* driver = veh->m_pDriver;
                        f32 newHealth = MinF(driver->m_fHealth + 1.0f, 125.0f);
                        driver->m_fHealth = static_cast<f32>(static_cast<s32>(newHealth));
                        if (player.m_nSexFrequency == 250) {
                            player.m_nNextSexFrequencyUpdateTime = CTimer::m_snTimeInMilliseconds + 3000;
                        }
                    }
                }
            } else {
                bWanderPathAfterExitingCar = true;
                player.m_pHooker = NULL;
                FUN_00181ed8(reinterpret_cast<s32>(this));
                ::SetPedObjectiveWithTarget(reinterpret_cast<s32>(this), CIV_OBJ_LEAVE_CAR, reinterpret_cast<s32>(veh));
            }
        }
        if (player.m_nNextSexMoneyUpdateTime < CTimer::m_snTimeInMilliseconds) {
            if (player.m_nMoney < 2) {
                player.m_nSexFrequency = 250;
            } else {
                s32 remaining = player.m_nMoney - 1;
                if (remaining < 0) {
                    remaining = 0;
                }
                player.m_nMoney = remaining;
                if (player.m_pHooker != NULL) {
                    player.m_pHooker->m_nPedMoney += 1;
                }
            }
            player.m_nNextSexMoneyUpdateTime = CTimer::m_snTimeInMilliseconds + 1000;
        }
        break;
    }
    }

    if (IsPedInControl()) {
        CPedHostInfo* hostInfo = GetPedHostInfo();
        s32 animGroupId = hostInfo->GetAnimGroupId();
        CPedTaskInfoTable* taskTable = reinterpret_cast<CPedTaskInfoTable*>(gModelInfo);
        if ((taskTable->m_pEntries[animGroupId].m_nFlags & CIV_TASK_FLAG_NO_AI) == 0) {
            CivilianAI();
        }
    }
    if (CharCreatedBy == 1) {
        LookForDesiredCar();
        LookForInterestingNodes();
    }
    if (m_nField56C < CTimer::m_snTimeInMilliseconds) {
        m_nField568 = 0;
        m_nField56C = 0;
    }
    if (Sqrt(m_fTargetMoveSpeedX * m_fTargetMoveSpeedX +
             m_fTargetMoveSpeedY * m_fTargetMoveSpeedY) > 0.0f) {
        Avoid();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d8788);
#endif

#ifdef NON_MATCHING
s32 CCivilianPed::IsAttractedTo(s32 attractorType) {
    if (attractorType >= 0) {
        if (attractorType < ATTRACTOR_SHELTER) {
            return 1;
        }
        if (attractorType == ATTRACTOR_SHELTER && CWeather::Rain >= 0.2f) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d91b8);
#endif

extern "C" s32 FUN_002d91b8(s32 ped, s32 attractorType);

#ifdef NON_MATCHING
namespace {

struct CAttractorSectorNode {
    CEntity* m_pEntity;
    CAttractorSectorNode* m_pPrev;
    CAttractorSectorNode* m_pNext;
};

struct CAttractorSector {
    CAttractorSectorNode* m_pBuildings;     // 0x00
    CAttractorSectorNode* m_pPad04;         // 0x04
    CAttractorSectorNode* m_pPad08;         // 0x08
    CAttractorSectorNode* m_pObjects;       // 0x0C
    u8 m_pad10[0x0C];                       // 0x10..0x1B
    CAttractorSectorNode* m_pVehicles;      // 0x1C
};

struct CAttractorModelInfo {
    u8 m_pad00[0x11];                       // 0x00..0x10
    u8 m_nNum2dEffects;                     // 0x11
    u8 m_pad12[0x06];                       // 0x12..0x17
    s16 m_n2dEffectOffset;                  // 0x18
};

struct CAttractor2dEffect {
    u8 m_pad00[0x14];                       // 0x00..0x13
    s8 m_nType;                             // 0x14
    u8 m_pad15[0x1B];                       // 0x15..0x2F
    u8 m_nAttractorType;                    // 0x30
    u8 m_pad31[0x0F];                       // 0x31..0x3F
};

struct CCivDesiredCarVehicle {
    u8 m_pad00[0x30];                       // 0x00..0x2F
    CVector m_vecPos;                       // 0x30..0x3B
    u8 m_pad3C[0x0C];                       // 0x3C..0x47
    u64 m_nFlags;                           // 0x48..0x4F
    u8 m_pad50[0x06];                       // 0x50..0x55
    s16 m_nModelIndex;                      // 0x56..0x57
    u8 m_pad58[0x04];                       // 0x58..0x5B
    void** m_vtable;                        // 0x5C..0x5F
    u8 m_pad60[0x1B5];                      // 0x60..0x214
    u8 m_nAction;                           // 0x215
    u8 m_pad216;                            // 0x216
    u8 m_nMission;                          // 0x217
    u8 m_pad218[0x18];                      // 0x218..0x22F
    u64 m_nDoorLockFlags;                   // 0x230..0x237
    u8 m_pad238[0x1C];                      // 0x238..0x253
    s32 m_nDriverFlags;                     // 0x254..0x257
    u8 m_pad258[0x08];                      // 0x258..0x25F
    u64 m_nCarFlags;                        // 0x260..0x267
    u8 m_pad268[0x14];                      // 0x268..0x27B
    f32 m_fHealth;                          // 0x27C..0x27F
    u8 m_pad280[0xD4];                      // 0x280..0x353
    s32 m_nDriver;                          // 0x354..0x357
    u8 m_pad358[0x2C];                      // 0x358..0x383
    s32 m_nNumPassengers;                   // 0x384..0x387 (900)

    inline s8 GetCreatedBy() const {
        return static_cast<s8>((m_nCarFlags >> 32) & 0xFF);
    }
    inline s32 HasAvailableSeat() {
        typedef s32 (*HasSeatFn)(CCivDesiredCarVehicle*);
        return (*reinterpret_cast<HasSeatFn*>(&m_vtable[0xB8 / 4]))(this);
    }
};

struct CCivPedExt {
    u8 m_pad00[0x30];                       // 0x00..0x2F
    CVector m_vecPos;                       // 0x30..0x3B
    u8 m_pad3C[0x18C];                      // 0x3C..0x1C7
    u64 m_nPedFlags0;                       // 0x1C8..0x1CF
    u64 m_nPedFlags;                        // 0x1D0..0x1D7
    u8 m_pad1D8[0xCC];                      // 0x1D8..0x2A3
    s32 m_nPedAttractor;                    // 0x2A4..0x2A7
    u8 m_pad2A8[0x1D8];                     // 0x2A8..0x47F
    CCivDesiredCarVehicle* m_pDesiredCar;   // 0x480..0x483
    CCivDesiredCarVehicle* m_pMyVehicle;    // 0x484..0x487
    u8 m_pad488[0x41C];                     // 0x488..0x8A3
    s32 m_nObjective;                       // 0x8A4..0x8A7
    u8 m_pad8A8[0x1C];                      // 0x8A8..0x8C3
    s32 m_nPedState;                        // 0x8C4..0x8C7
    u8 m_pad8C8[0x38];                      // 0x8C8..0x8FF
    s32 m_bWantsDesiredCar;                 // 0x900..0x903
    s32 m_nDesiredCarScanTimer;             // 0x904..0x907
    s32 m_bIgnoreOccupiedCars;              // 0x908..0x90B
    s32 m_bEnteringDesiredCar;              // 0x90C..0x90F
    s32 m_aDesiredVehicleModels[16];        // 0x910..0x94F
    s32 m_bForceAttractorScan;              // 0x950..0x953
    s32 m_nAttractorScanTimer;              // 0x954..0x957
};

} // namespace

void CCivilianPed::LookForInterestingNodes() {
    CCivPedExt* ped = reinterpret_cast<CCivPedExt*>(this);
    s32 selfAddr = reinterpret_cast<s32>(this);
    CVector attractorPos;

    if ((Rain < 0.2f && ped->m_bForceAttractorScan == 0) || FUN_00213648(selfAddr) != 0) {
        return;
    }
    if (D_004C32EC != ped->m_nAttractorScanTimer) {
        ped->m_nAttractorScanTimer += 1;
        return;
    }
    ped->m_nAttractorScanTimer = 0;

    if ((ped->m_nPedFlags & 0x10000ULL) != 0 ||
        ::IsPedInControl(selfAddr) == 0 ||
        ped->m_nObjective != 0 ||
        ped->m_nPedAttractor != 0 ||
        (ped->m_nPedFlags0 & 0x2000000000000ULL) != 0 ||
        ped->m_nPedState == 9) {
        return;
    }

    s32 minY = static_cast<s32>((ped->m_vecPos.y - D_004C32DC) * 0.0125f + 25.0f);
    s32 maxY = static_cast<s32>((ped->m_vecPos.y + D_004C32DC) * 0.0125f + 25.0f);
    s32 minX = static_cast<s32>((ped->m_vecPos.x - D_004C32DC) * 0.0125f + 30.0f);
    s32 maxX = static_cast<s32>((ped->m_vecPos.x + D_004C32DC) * 0.0125f + 30.0f);
    if (minY < 0) minY = 0;
    if (minY > 0x31) minY = 0x31;
    if (maxY < 0) maxY = 0;
    if (maxY > 0x31) maxY = 0x31;
    if (minX < 0) minX = 0;
    if (minX > 0x31) minX = 0x31;
    if (maxX < 0) maxX = 0;
    if (maxX > 0x31) maxX = 0x31;

    f32 bestDistSq = D_004C32E0 * D_004C32E0;
    CEntity* bestEntity = NULL;
    CAttractor2dEffect* bestEffect = NULL;

    for (s32 sectorY = minY; sectorY <= maxY; sectorY++) {
        for (s32 sectorX = minX; sectorX <= maxX; sectorX++) {
            CAttractorSector* sector = reinterpret_cast<CAttractorSector*>(CWorld_GetSector(sectorX, sectorY));
            for (s32 listIdx = 0; listIdx < 2; listIdx++) {
                CAttractorSectorNode* node = (listIdx == 0) ? sector->m_pBuildings : sector->m_pObjects;
                while (node != NULL) {
                    CEntity* entity = node->m_pEntity;
                    node = node->m_pNext;
                    u64 entityFlags = entity->m_nFlags;
                    bool skip = ((entityFlags & 0xE) == 8) &&
                                (((entityFlags & 0x80000000800ULL) == 0) ||
                                 ((*reinterpret_cast<u64*>(reinterpret_cast<u8*>(entity) + 0x1E0) & 0x200000ULL) != 0));
                    if (!skip) {
                        s16 modelIdx = entity->m_nModelIndex;
                        CAttractorModelInfo* modelInfo = (modelIdx < ms_numModelInfos)
                            ? reinterpret_cast<CAttractorModelInfo*>(ms_modelInfoPtrs[modelIdx])
                            : NULL;
                        u8 numEffects = modelInfo->m_nNum2dEffects;
                        for (s32 effectIdx = 0; effectIdx < static_cast<s32>(numEffects); effectIdx++) {
                            CAttractor2dEffect* effect = NULL;
                            if (modelInfo->m_n2dEffectOffset >= 0) {
                                effect = reinterpret_cast<CAttractor2dEffect*>(
                                    Get2dEffectStore() + (modelInfo->m_n2dEffectOffset + effectIdx) * 0x40);
                            }
                            if (effect->m_nType == 3 && IsAttractedTo(effect->m_nAttractorType) != 0) {
                                FUN_004016a8(reinterpret_cast<s32>(effect), reinterpret_cast<s32>(entity), &attractorPos);
                                f32 dx = ped->m_vecPos.x - attractorPos.x;
                                f32 dy = ped->m_vecPos.y - attractorPos.y;
                                f32 dz = ped->m_vecPos.z - attractorPos.z;
                                f32 distSq = dx * dx + dy * dy + dz * dz;
                                if (distSq < bestDistSq) {
                                    s32 manager = GetPedAttractorManager();
                                    if (CPedAttractorManager_HasEmptySlot(manager, reinterpret_cast<s32>(effect)) != 0 &&
                                        CPedAttractorManager_IsApproachable(reinterpret_cast<s32>(effect), reinterpret_cast<s32>(entity), 0, selfAddr) != 0) {
                                        bestDistSq = distSq;
                                        bestEntity = entity;
                                        bestEffect = effect;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (bestEffect != NULL) {
        CPedAttractorManager_RegisterPedWithAttractor(GetPedAttractorManager(), selfAddr, reinterpret_cast<s32>(bestEffect), reinterpret_cast<s32>(bestEntity));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d9210);
#endif

#ifdef NON_MATCHING
void CCivilianPed::LookForDesiredCar() {
    CCivPedExt* ped = reinterpret_cast<CCivPedExt*>(this);
    s32 selfAddr = reinterpret_cast<s32>(this);

    if (ped->m_bWantsDesiredCar == 0) {
        return;
    }
    if (ped->m_bEnteringDesiredCar != 0 && ::IsPedInVehicle(selfAddr) != 0) {
        CCivDesiredCarVehicle* vehicle = ped->m_pMyVehicle;
        if (vehicle == ped->m_pDesiredCar) {
            ped->m_bEnteringDesiredCar = 0;
            vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30;
            ped->m_pDesiredCar->m_nAction = 1;
            ped->m_pDesiredCar->m_nMission = 10;
            ped->m_pDesiredCar->m_nCarFlags |= 0x100000000000ULL;
            return;
        }
    }
    if ((ped->m_nPedFlags & 0x20000ULL) != 0) {
        return;
    }
    if (ped->m_nDesiredCarScanTimer != 8) {
        ped->m_nDesiredCarScanTimer += 1;
        return;
    }
    ped->m_nDesiredCarScanTimer = 0;

    if (::IsPedInControl(selfAddr) == 0 || ped->m_nObjective != 0) {
        return;
    }

    s32 minY = static_cast<s32>((ped->m_vecPos.y - 10.0f) * 0.0125f + 25.0f);
    s32 maxY = static_cast<s32>((ped->m_vecPos.y + 10.0f) * 0.0125f + 25.0f);
    s32 minX = static_cast<s32>((ped->m_vecPos.x - 10.0f) * 0.0125f + 30.0f);
    s32 maxX = static_cast<s32>((ped->m_vecPos.x + 10.0f) * 0.0125f + 30.0f);
    if (minY < 0) minY = 0;
    if (minY > 0x31) minY = 0x31;
    if (maxY < 0) maxY = 0;
    if (maxY > 0x31) maxY = 0x31;
    if (minX < 0) minX = 0;
    if (minX > 0x31) minX = 0x31;
    if (maxX < 0) maxX = 0;
    if (maxX > 0x31) maxX = 0x31;

    f32 bestDistSq = D_004B2E68;
    CCivDesiredCarVehicle* bestVehicle = NULL;

    for (s32 sectorY = minY; sectorY <= maxY; sectorY++) {
        for (s32 sectorX = minX; sectorX <= maxX; sectorX++) {
            CAttractorSector* sector = reinterpret_cast<CAttractorSector*>(CWorld_GetSector(sectorX, sectorY));
            CAttractorSectorNode* node = sector->m_pVehicles;
            while (node != NULL) {
                CCivDesiredCarVehicle* vehicle = reinterpret_cast<CCivDesiredCarVehicle*>(node->m_pEntity);
                node = node->m_pNext;
                if (vehicle == NULL || vehicle->m_nDriver != 0) {
                    continue;
                }
                s8 createdBy = vehicle->GetCreatedBy();
                if ((createdBy != 1 && createdBy != 3) ||
                    IsVehicleModelDesired(vehicle->m_nModelIndex) == 0 ||
                    CVehicle_IsLawEnforcementVehicle(reinterpret_cast<s32>(vehicle)) != 0) {
                    continue;
                }
                if (ped->m_bIgnoreOccupiedCars == 0) {
                    if (vehicle->m_nNumPassengers != 0 || CAutomobile_GetNumPassengers(reinterpret_cast<s32>(vehicle)) != 0) {
                        continue;
                    }
                }
                if ((vehicle->m_nDoorLockFlags & 0xFFFFFF0000ULL) == 0 &&
                    vehicle->m_nDriverFlags == 0 &&
                    vehicle->m_fHealth > 800.0f &&
                    CVehicle_IsUpsideDown(reinterpret_cast<s32>(vehicle)) == 0 &&
                    IsOnItsSide(reinterpret_cast<s32>(vehicle)) == 0 &&
                    CanPedEnterCar(reinterpret_cast<s32>(vehicle)) != 0) {
                    f32 dx = ped->m_vecPos.x - vehicle->m_vecPos.x;
                    f32 dy = ped->m_vecPos.y - vehicle->m_vecPos.y;
                    f32 dz = ped->m_vecPos.z - vehicle->m_vecPos.z;
                    f32 distSq = dx * dx + dy * dy + dz * dz;
                    if (distSq < 100.0f && distSq < bestDistSq && vehicle->HasAvailableSeat() != 0) {
                        bestDistSq = distSq;
                        bestVehicle = vehicle;
                    }
                }
            }
        }
    }

    if (bestVehicle != NULL) {
        ped->m_bEnteringDesiredCar = 1;
        ped->m_nPedFlags |= 0x20000ULL;
        CCarCtrl_JoinCarWithRoadSystem(reinterpret_cast<s32>(bestVehicle));
        ::SetPedObjectiveWithTarget(selfAddr, 0x12, reinterpret_cast<s32>(bestVehicle));
        CPed_SetObjectiveTimer(selfAddr, 10000);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d9860);
#endif

#ifdef NON_MATCHING
s32 CCivilianPed::IsVehicleModelDesired(s32 modelIndex) {
    CCivPedExt* ped = reinterpret_cast<CCivPedExt*>(this);
    for (s32 i = 0; i < 16; i++) {
        if (modelIndex == ped->m_aDesiredVehicleModels[i]) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d9ce8);
#endif

#ifdef NON_MATCHING
void CCivilianPed::CivilianAI() {
    CVector2D eventPos;
    CVector2D eventDiff;
    CVectorPad investigatePos;

    if (CTimer::m_snTimeInMilliseconds <= m_fleeTimer ||
        (m_objective != CIV_OBJ_NONE && !bRespondsToThreats)) {
        if (m_objective == CIV_OBJ_GUARD_SPOT) {
            return;
        }
        if ((m_objective == CIV_OBJ_GOTO_CHAR_ON_FOOT ||
             m_objective == CIV_OBJ_KILL_CHAR_ON_FOOT) &&
            m_pedInObjective != NULL &&
            m_pedInObjective->IsPlayer()) {
            return;
        }
        if (CTimer::m_snTimeInMilliseconds <= m_lookTimer) {
            return;
        }
        ScanForDelayedResponseThreats();
        CheckThreatValidity();
        u32 threatFlag = m_nThreatFlags;
        if (threatFlag == 0 || CTimer::m_snTimeInMilliseconds <= m_nThreatCheckTimer) {
            return;
        }
        m_nThreatFlags = 0;
        m_nThreatCheckTimer = 0;
        if (threatFlag == CIV_THREAT_GUN) {
            CEntity* threatEntity = GetThreatEntity();
            if (threatEntity == NULL) {
                return;
            }
            SetLookFlag(threatEntity, 1);
            SetLookTimer(500);
        } else if (threatFlag == CIV_THREAT_EXPLOSION) {
            CVector2D secondEventPos;
            GetEventOrThreatPosition(&eventDiff);
            GetEventOrThreatPosition(&secondEventPos);
            f32 angle = CVectorAtan2(m_matrix.pos.x - eventDiff.x,
                                     secondEventPos.y - m_matrix.pos.y);
            SetLookFlag(angle, 1);
            SetLookTimer(500);
        }
        return;
    }

    ScanForDelayedResponseThreats();
    CheckThreatValidity();
    u32 threatFlag = m_nThreatFlags;
    if (threatFlag == 0 || CTimer::m_snTimeInMilliseconds <= m_nThreatCheckTimer) {
        return;
    }
    m_nThreatFlags = 0;
    m_nThreatCheckTimer = 0;

    if (threatFlag == CIV_THREAT_EXPLOSION) {
        GetEventOrThreatPosition(&eventPos);
        eventDiff.x = eventPos.x - m_matrix.pos.x;
        GetEventOrThreatPosition(&eventPos);
        eventDiff.y = eventPos.y - m_matrix.pos.y;
        f32 distSqr = eventDiff.x * eventDiff.x + eventDiff.y * eventDiff.y;
        if (CharCreatedBy == MISSION_CHAR && bCrouchWhenScared && distSqr < 400.0f) {
            SetDuck(10000, 1);
            return;
        }
        if (distSqr < 400.0f) {
            CVector2D secondEventPos;
            bMakeFleeScream = true;
            GetEventOrThreatPosition(&eventPos);
            SetFlee(eventPos, 2000);
            GetEventOrThreatPosition(&eventPos);
            GetEventOrThreatPosition(&secondEventPos);
            f32 angle = CVectorAtan2(m_matrix.pos.x - eventPos.x,
                                     secondEventPos.y - m_matrix.pos.y);
            SetLookFlag(angle, 1);
            SetLookTimer(500);
            return;
        }
        if (bGonnaInvestigateEvent && distSqr < 1600.0f) {
            if (CharCreatedBy != MISSION_CHAR && !IsGangMember()) {
                GetEventOrThreatPosition(&eventPos);
                investigatePos.x = eventPos.x;
                investigatePos.y = eventPos.y;
                SetInvestigateEvent(CIV_EVENT_EXPLOSION, &investigatePos, 6.0f, 30000);
            }
            return;
        }
        if (distSqr < 1600.0f) {
            f32 eventHeading = NormaliseAngle(CVectorAtan2(-eventDiff.x, eventDiff.y));
            if (eventHeading < 0.0f) {
                eventHeading += 6.2831855f;
            }
            SetWanderPath(static_cast<s8>(static_cast<s32>(
                static_cast<f32>(static_cast<s8>(static_cast<s32>(eventHeading))) * 0.125f)));
        }
        return;
    }

    if (threatFlag == CIV_THREAT_DEAD_PEDS) {
        if (m_pThreatEntity == NULL) {
            return;
        }
        CPed* deadPed = static_cast<CPed*>(m_pThreatEntity);
        eventDiff.x = deadPed->m_matrix.pos.x;
        eventDiff.y = deadPed->m_matrix.pos.y;
        f32 distSqr = DistanceSqr2D(eventDiff.x, eventDiff.y, m_matrix.pos.x, m_matrix.pos.y);
        if (CharCreatedBy == MISSION_CHAR && bCrouchWhenScared && distSqr < 25.0f) {
            SetDuck(10000, 1);
            return;
        }
        if (deadPed->m_nPedState == CIV_PED_DROWNING ||
            (IsGangMember() && m_nPedType == deadPed->m_nPedType)) {
            if (distSqr < 25.0f) {
                SetFlee(deadPed, 2000);
                bUsePedNodeSeek = true;
                ClearThreatOrStartFleePath();
                SetMoveState(PEDMOVE_RUN);
            }
            return;
        }
        if (!IsGangMember() && distSqr <= 25.0f) {
            SetFlee(deadPed, 5000);
            bUsePedNodeSeek = true;
            ClearThreatOrStartFleePath();
            SetMoveState(PEDMOVE_RUN);
            return;
        }
        bool investigateDeadPed = true;
        CEntity* killer = static_cast<CCivilianPed*>(deadPed)->GetThreatEntity();
        if (killer != NULL && IsEntityPed(killer)) {
            f32 killerDistSqr = DistanceSqr2D(killer->m_matrix.pos.x, killer->m_matrix.pos.y,
                                              deadPed->m_matrix.pos.x, deadPed->m_matrix.pos.y);
            if (killerDistSqr < 100.0f) {
                investigateDeadPed = false;
            }
        }
        if (investigateDeadPed) {
            investigatePos.x = eventDiff.x;
            investigatePos.y = eventDiff.y;
            SetInvestigateEvent(CIV_EVENT_DEAD_PED, &investigatePos, 1.0f, 20000);
        }
        return;
    }

    if (threatFlag == CIV_THREAT_GUN) {
        CEntity* threatEntity = GetThreatEntity();
        if (threatEntity == NULL || !IsEntityPed(threatEntity)) {
            return;
        }
        CPed* threatPed = static_cast<CPed*>(threatEntity);
        f32 distSqr = DistanceSqr2D(threatPed->m_matrix.pos.x, threatPed->m_matrix.pos.y,
                                    m_matrix.pos.x, m_matrix.pos.y);
        if (CharCreatedBy == MISSION_CHAR && bCrouchWhenScared) {
            SetDuck(10000, 1);
        } else if (m_pedStats->m_lawfulness < m_pedStats->m_fear) {
            if (distSqr < 900.0f) {
                SetFlee(threatPed, 10000);
                bUsePedNodeSeek = true;
                bMakeFleeScream = true;
                ClearThreatOrStartFleePath();
                SetMoveState(PEDMOVE_SPRINT);
            } else {
                SetFlee(threatPed, 5000);
                bUsePedNodeSeek = true;
                bMakeFleeScream = false;
                ClearThreatOrStartFleePath();
                SetMoveState(PEDMOVE_RUN);
            }
        } else if (m_pedStats->m_fear < m_pedStats->m_temper) {
            if (m_objective == CIV_OBJ_NONE && !GetWeapon()->IsTypeMelee()) {
                if (threatPed->IsPlayer() && IsGangMember() && bCanAttackPlayerWithCops) {
                    SetPedObjectiveWithTarget(CIV_OBJ_GOTO_CHAR_ON_FOOT, threatPed);
                } else if (threatPed->IsPlayer() && FindPlayerPedLocal()->m_nCurrentCops != 0) {
                    SetFlee(threatPed, 5000);
                    bUsePedNodeSeek = true;
                    ClearThreatOrStartFleePath();
                    SetMoveState((distSqr < 900.0f) ? PEDMOVE_RUN : PEDMOVE_WALK);
                } else {
                    SetPedObjectiveWithTarget(CIV_OBJ_GOTO_CHAR_ON_FOOT, threatPed);
                }
            } else {
                SetFlee(threatPed, 5000);
                bUsePedNodeSeek = true;
                ClearThreatOrStartFleePath();
                if (distSqr < 400.0f) {
                    SetMoveState(PEDMOVE_RUN);
                    bMakeFleeScream = true;
                } else {
                    SetMoveState(PEDMOVE_WALK);
                }
            }
        } else if (!threatPed->IsPlayer() || !RunToReportCrime(CIV_CRIME_POSSESSION_GUN)) {
            if (distSqr < 900.0f) {
                SetFlee(threatPed, 10000);
                bUsePedNodeSeek = true;
                bMakeFleeScream = true;
                ClearThreatOrStartFleePath();
            } else {
                eventDiff.x = threatPed->m_matrix.pos.x;
                eventDiff.y = threatPed->m_matrix.pos.y;
                SetFlee(eventDiff, 5000);
                bUsePedNodeSeek = true;
                ClearThreatOrStartFleePath();
                SetMoveState(PEDMOVE_WALK);
            }
        }
        SetLookFlag(threatPed, 0);
        SetLookTimer(500);
        return;
    }

    CEntity* threatEntity = GetThreatEntity();
    if (threatEntity == NULL) {
        return;
    }
    if (!IsEntityPed(threatEntity)) {
        SetPedObjectiveWithTarget(CIV_OBJ_AIM_GUN_AT, threatEntity);
        return;
    }
    CPed* threatPed = static_cast<CPed*>(threatEntity);
    if ((100 - threatPed->m_pedStats->m_temper < m_pedStats->m_fear ||
         threatPed->m_nPedType == PEDTYPE_COP) &&
        !bKindaStayInSamePlace &&
        m_attachedTo == NULL) {
        SetFlee(threatPed, 10000);
        bUsePedNodeSeek = true;
        ClearThreatOrStartFleePath();
        SetMoveState(PEDMOVE_WALK);
        return;
    }
    if (CDarkel_FrenzyOnGoing() == 0 || (m_nPedFlags2 & CIV_FLAG2_IGNORE_MELEE_CHECK) == 0) {
        if (!threatPed->GetWeapon()->IsTypeMelee() && GetWeapon()->IsTypeMelee()) {
            return;
        }
    }
    if ((threatPed->m_nField79C & (1 << ((m_nPedType - 7) & 0x1F))) != 0) {
        return;
    }
    if ((threatPed->IsPlayer() && IsGangMember() && bCanAttackPlayerWithCops) ||
        !threatPed->IsPlayer() ||
        FindPlayerPedLocal()->m_nCurrentCops == 0) {
        SetPedObjectiveWithTarget(CIV_OBJ_GOTO_CHAR_ON_FOOT, threatPed);
        return;
    }
    if (m_objective == CIV_OBJ_KILL_CHAR_ON_FOOT || m_objective == CIV_OBJ_GOTO_CHAR_ON_FOOT) {
        SetFlee(threatPed, 10000);
        bUsePedNodeSeek = true;
        ClearThreatOrStartFleePath();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002d9d18);
#endif

#ifdef NON_MATCHING
s32 CCivilianPed::RunToReportCrime(s32 crimeToReport) {
    if (m_nPedState != CIV_PED_SEEK_POS) {
        CVectorPad pedPos = m_matrix.pos;
        CPhoneInfoData* phoneInfo = reinterpret_cast<CPhoneInfoData*>(D_0051F710);
        s32 phoneId = FindNearestEmpireMapEntry(phoneInfo, &pedPos);
        if (phoneId != -1 && phoneInfo->m_aPhones[phoneId].m_nState == 0) {
            m_nField790 = 1;
            SetMoveState(PEDMOVE_RUN);
            CVectorPad phonePos = phoneInfo->m_aPhones[phoneId].m_vecPos;
            SetSeek(phonePos, 0.3f);
            m_nCrimeToReportOnPhone = crimeToReport;
            m_nPhoneId = static_cast<s16>(phoneId);
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002daa08);
#endif

INCLUDE_ASM("asm/nonmatchings/weapon2", func_002DAB18);

#ifdef NON_MATCHING
void ProcessSwitchRoadsInArea(const CSwitchRoadsInAreaCmd* cmd) __asm__("FUN_002dab30");
void ProcessSwitchRoadsInArea(const CSwitchRoadsInAreaCmd* cmd) {
    f32 minX = cmd->m_vecMin.x;
    f32 minY = cmd->m_vecMin.y;
    f32 minZ = cmd->m_vecMin.z;
    f32 maxX = cmd->m_vecMax.x;
    f32 maxY = cmd->m_vecMax.y;
    f32 maxZ = cmd->m_vecMax.z;
    if (maxX < minX) {
        f32 tmp = minX;
        minX = maxX;
        maxX = tmp;
    }
    if (maxY < minY) {
        f32 tmp = minY;
        minY = maxY;
        maxY = tmp;
    }
    if (maxZ < minZ) {
        f32 tmp = minZ;
        minZ = maxZ;
        maxZ = tmp;
    }
    SwitchCarRoadsInArea(minX, maxX, minY, maxY, minZ, maxZ, gThePaths, cmd->m_nFlags & 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002dab30);
#endif

#ifdef NON_MATCHING
void ProcessClearVehiclesInArea(const CClearVehiclesInAreaCmd* cmd) __asm__("FUN_002dabe8");
void ProcessClearVehiclesInArea(const CClearVehiclesInAreaCmd* cmd) {
    CVector pos = cmd->m_vecPos;
    f32 radius = cmd->m_fRadius;
    if (pos.z <= -100.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y);
    }
    s32 entities[16];
    s16 numEntities;
    CWorld_FindObjectsInRange(radius, &pos, 1, &numEntities, 16, entities, 0, 1, 0);
    for (s32 i = 0; i < numEntities; i++) {
        CEntity* entity = reinterpret_cast<CEntity*>(entities[i]);
        if ((entity->m_nFlags & 0xE) == 4 &&
            *reinterpret_cast<s32*>(reinterpret_cast<u8*>(entity) + 0x384) != reinterpret_cast<s32>(FindPlayerPed())) {
            CWorld_Remove(entities[i], 1);
            if (entity != NULL) {
                typedef void (*DestroyFn)(CEntity*, s32);
                DestroyFn* vtable = *reinterpret_cast<DestroyFn**>(reinterpret_cast<u8*>(entity) + 0x5C);
                vtable[4](entity, 3);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002dabe8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmdSwitchRoadsInArea(void* script) __asm__("FUN_002dad18");
s32 ScriptCmdSwitchRoadsInArea(void* script) {
    CVector minPos;
    CVector maxPos;
    ReadLuaVector3(&minPos, script, 1, 1);
    ReadLuaVector3(&maxPos, script, 2, 1);
    s32 switchOn = lua_toboolean(script, 3);
    CSwitchRoadsInAreaCmd cmd;
    cmd.m_nType = 0x1E;
    cmd.m_nId = D_0051E4D0;
    cmd.m_vecMin = minPos;
    cmd.m_vecMax = maxPos;
    cmd.m_nFlags = (cmd.m_nFlags & 0xFFFE) | (switchOn != 0 ? 1 : 0);
    ProcessSwitchRoadsInArea(&cmd);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002dad18);
#endif

#ifdef NON_MATCHING
s32 ScriptCmdClearVehiclesInArea(void* script) __asm__("FUN_002dae10");
s32 ScriptCmdClearVehiclesInArea(void* script) {
    CVector pos;
    ReadLuaVector3(&pos, script, 1, 1);
    f32 radius = static_cast<f32>(lua_tonumber(script, 2));
    CClearVehiclesInAreaCmd cmd;
    cmd.m_nType = 0x14;
    cmd.m_nId = D_0051E4D8;
    cmd.m_vecPos = pos;
    cmd.m_fRadius = static_cast<f32>(static_cast<s32>(radius));
    ProcessClearVehiclesInArea(&cmd);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002dae10);
#endif

#ifdef NON_MATCHING
struct SAreaCheckEntity {
    u8 m_pad00[0x48];
    u64 m_nFlags;
    u8 m_pad50[0x110];
    s8* m_pSubObj;
};

s32 LuaIsAreaClear(void* luaState) __asm__("FUN_002daed0");
s32 LuaIsAreaClear(void* luaState) {
    CVector pos;
    ReadLuaVector3(&pos, luaState, 1, 1);
    f32 radius = lua_tonumber(luaState, 2);
    if (pos.z <= -100.0f) {
        pos.z = CWorld_FindGroundZForCoord(pos.x, pos.y);
    }

    s32 entities[32];
    s16 count = 0;
    s32 isClear = 1;

    CWorld_FindObjectsInRange(radius, &pos, 1, &count, 0x20, entities, 0, 1, 0);
    for (s32 i = 0; i < count; i++) {
        SAreaCheckEntity* entity = reinterpret_cast<SAreaCheckEntity*>(entities[i]);
        u64 flags = entity->m_nFlags;
        if ((flags & 0xE) == 4 || (flags & 0x1000000000000ULL) != 0) {
            isClear = 0;
        }
    }

    CWorld_FindObjectsInRange(radius, &pos, 1, &count, 0x20, entities, 0, 0, 1);
    for (s32 i = 0; i < count; i++) {
        if (IsSpecialEntityOfTypeOne(entities[i]) != 0 && entities[i] != 0) {
            SAreaCheckEntity* entity = reinterpret_cast<SAreaCheckEntity*>(entities[i]);
            s8* subObj = entity->m_pSubObj;
            u8* globalObj = *reinterpret_cast<u8**>(D_006EDEC0 + 0x74);
            if (subObj != 0 && subObj[3] != *reinterpret_cast<u16*>(globalObj + 0x3C)) {
                isClear = 0;
            }
        }
    }

    lua_pushboolean(luaState, isClear);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002daed0);
#endif

#ifdef NON_MATCHING
s32 LuaFindClosestNodePos(void* luaState) __asm__("FUN_002db0b8");
s32 LuaFindClosestNodePos(void* luaState) {
    CVectorPad pos;
    ReadLuaVector3(&pos, luaState, 1, 1);
    f32 nodeType = static_cast<f32>(lua_tonumber(luaState, 2));
    CVectorPad nodePos = pos;
    s32 node = FindNthNodeClosestToCoors(0x447A0000, gThePaths, &nodePos, 0, 0, 1, static_cast<s32>(nodeType), 0);
    FindNodeCoorsForScript(&nodePos, gThePaths, node);
    PushLuaVector3Ptr(luaState, &nodePos);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002db0b8);
#endif

#ifdef NON_MATCHING
s32 LuaSetGlobalValue_002db180(void* luaState) __asm__("FUN_002db180");
s32 LuaSetGlobalValue_002db180(void* luaState) {
    D_0048A99C = FloatToInt(lua_tonumber(luaState, 1));
    return 0;
}
#else
s32 FUN_002db180(void* param_1) {
    D_0048A99C = FloatToInt(lua_tonumber(param_1, 1));
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaDispatchIntValue_002db1b0(void* luaState) __asm__("FUN_002db1b0");
s32 LuaDispatchIntValue_002db1b0(void* luaState) {
    CCarCtrl_SetMaxNumberOfCars(FloatToInt(lua_tonumber(luaState, 1)));
    return 0;
}
#else
s32 FUN_002db1b0(void* param_1) {
    CCarCtrl_SetMaxNumberOfCars(FloatToInt(lua_tonumber(param_1, 1)));
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaSetInvertedFlag_002db1e0(void* luaState) __asm__("FUN_002db1e0");
s32 LuaSetInvertedFlag_002db1e0(void* luaState) {
    D_0048A64C = (lua_toboolean(luaState, 1) == 0) ? 1 : 0;
    return 0;
}
#else
s32 FUN_002db1e0(void* param_1) {
    D_0048A64C = (lua_toboolean(param_1, 1) == 0) ? 1 : 0;
    return 0;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
s32 LuaSetFlag_002db210(void* luaState) __asm__("FUN_002db210");
s32 LuaSetFlag_002db210(void* luaState) {
    CCarCtrl_SetGenerateCarsToggle(lua_toboolean(luaState, 1) != 0);
    return 0;
}
#else
s32 FUN_002db210(void* param_1) {
    CCarCtrl_SetGenerateCarsToggle(lua_toboolean(param_1, 1) != 0);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaCall_002db238(void) __asm__("FUN_002db238");
s32 LuaCall_002db238(void) {
    CFireManager_ExtinguishAllFires(gFireManager);
    return 0;
}
#else
s32 FUN_002db238(void) {
    CFireManager_ExtinguishAllFires(gFireManager);
    return 0;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
s32 LuaSpawnEffectAtPos_002db260(void* luaState) __asm__("FUN_002db260");
s32 LuaSpawnEffectAtPos_002db260(void* luaState) {
    CVectorPad pos;
    ReadLuaVector3(&pos, luaState, 1, 1);
    CExplosion_AddExplosion(0, 0, 0, &pos, 0, 1, 1, 0);
    return 0;
}
#else
s32 FUN_002db260(void* param_1) {
    CVectorPad pos;
    ReadLuaVector3(&pos, param_1, 1, 1);
    CExplosion_AddExplosion(0, 0, 0, &pos, 0, 1, 1, 0);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 LuaQueryPositionValue(void* luaState) __asm__("FUN_002db2b0");
s32 LuaQueryPositionValue(void* luaState) {
    CVectorPad pos;
    ReadLuaVector3(&pos, luaState, 1, 1);
    CVectorPad queryPos = pos;
    lua_pushboolean(luaState, FUN_0038e168(D_006EE018, &queryPos));
    return 1;
}
#else
s32 FUN_002db2b0(void* param_1) {
    CVectorPad pos;
    ReadLuaVector3(&pos, param_1, 1, 1);
    CVectorPad p = pos;
    lua_pushboolean(param_1, FUN_0038e168(D_006EE018, &p));
    return 1;
}
__asm__("nop\n");
#endif

#ifdef NON_MATCHING
void RegisterRoadVehicleCommands(s32 enable, s32 eventId) __asm__("FUN_002db328");
void RegisterRoadVehicleCommands(s32 enable, s32 eventId) {
    if (eventId == 0xFFFF && enable != 0) {
        D_0051E4D0 = 0x2E;
        D_0051E4D8 = 0x2F;
        const char** cmdTable = reinterpret_cast<const char**>(gScriptCommandNames);
        cmdTable[0xBC / 4] = D_004B2F48;
        cmdTable[0xB8 / 4] = D_004B2F38;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/weapon2", FUN_002db328);
#endif

#ifdef NON_MATCHING
void InitRoadVehicleCommands(void) __asm__("FUN_002db378");
void InitRoadVehicleCommands(void) {
    RegisterRoadVehicleCommands(1, 0xFFFF);
}
#else
void FUN_002db328(s32 param_1, s32 param_2);
void FUN_002db378(void) {
    FUN_002db328(1, 0xFFFF);
}
#endif

} // extern "C"
