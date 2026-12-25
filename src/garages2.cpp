#include "common.h"
#include "CPhysical.h"
#include "CEntity.h"
#include "CPed.h"
#include "CAutomobile.h"
#include "CTheZones.h"

static inline f32 Sqrt(f32 x) {
    f32 res;
    __asm__("nop\n\tnop\n\tsqrt.s\t%0,%1" : "=f"(res) : "f"(x));
    return res;
}

struct CRunningScriptCompareView {
    u8 pad00[0x206];     // 0x000..0x205
    u16 m_nAndOrState;   // 0x206
    u8 pad208;           // 0x208
    u8 m_bCondResult;    // 0x209
    u8 m_bIsMission;     // 0x20A
    u8 pad20B;           // 0x20B
    u8 m_bNotFlag;       // 0x20C
};

static inline void UpdateCompareFlag(u8* script, bool flag) {
    CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
    if (runningScript->m_bNotFlag != 0) {
        flag = !flag;
    }
    u16 andOrState = runningScript->m_nAndOrState;
    if (andOrState == 0) {
        runningScript->m_bCondResult = flag;
    } else {
        runningScript->m_nAndOrState = andOrState - 1;
        if (andOrState < 9) {
            runningScript->m_bCondResult = (runningScript->m_bCondResult != 0) && flag;
        } else {
            runningScript->m_bCondResult = (runningScript->m_bCondResult != 0) || flag;
            if (runningScript->m_nAndOrState < 0x15) {
                runningScript->m_nAndOrState = 0;
            }
        }
    }
}

#define REG_DMAC_CTRL (*(volatile u32*)0x1000E000)
#define REG_DMAC_STAT (*(volatile u32*)0x1000E010)

#define PARAM_I(n) (ScriptParams[n])
#define PARAM_U(n) (*(u32*)&ScriptParams[n])
#define PARAM_F(n) (*(f32*)&ScriptParams[n])
#define CollectParameters(script, count) CRunningScript_CollectParameters(script, (u32*)((u8*)(script) + 0x10), count, ScriptParams)
#define StoreParameters(script, count) CRunningScript_StoreParameters(script, (u32*)((u8*)(script) + 0x10), count)
#define GetPed(h) ((u8*)CPedPool_GetAt(ms_pPedPool, h))
#define GetVehicle(h) ((u8*)CVehiclePool_GetAt(ms_pVehiclePool, h))
#define GetObject(h) ((u8*)CObjectPool_GetAt(ms_pObjectPool, h))

extern "C" {
    extern u8 _gp[];
    extern u8 D_002F18C0[];
    extern s32 ms_modelInfoPtrs __asm__("D_00486518");
    extern s32 gMoviePlayerBuffer __asm__("D_00486B08");
    extern s32 CTheScripts_ScriptSpace __asm__("D_0048741C");
    extern s32* ms_pPedPool __asm__("D_00487A94");
    extern s32* ms_pVehiclePool __asm__("D_00487A98");
    extern s32* ms_pObjectPool __asm__("D_00487AA4");
    extern f32 D_00487FF8;
    extern s32 CPopulation_m_AllRandomPedsThisType __asm__("D_00487FFC");
    extern s16 D_004883AE;
    extern s32 TheZones __asm__("D_00488C60");
    extern s32 CPedType_ms_apPedType __asm__("D_0048A038");
    extern s32 gTextObject __asm__("D_0048A2A0");
    extern s32 D_0048A5D0;
    extern f32 D_0048A5D8[];
    extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
    extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
    extern s32 CCarCtrl_NumParkedCars __asm__("D_0048A978");
    extern s32 gAnimManager __asm__("D_0048F048");
    extern s32 gpMenuPrefs __asm__("D_0048F3D0");
    extern s32 gGameState __asm__("D_0048F820");
    extern u8 D_00491EB8[];
    extern const char D_004C7C60[];
    extern const char D_004C7CA0[];
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern s32 ms_numModelInfos __asm__("D_004CD10C");
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern f32 Foggyness __asm__("D_004CD14C");
    extern s32 D_004CD340;
    extern u8 D_004CD3BD;
    extern s32 D_004CD3C0;
    extern s32 D_004CD3E0;
    extern u8 gPlayers[] __asm__("D_004E4910");
    extern s32 D_004FE70C;
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    extern s32 ScriptParams[16] __asm__("D_0050DEF8");
    extern u8 GsBuffer[] __asm__("D_00520F90");
    extern u64* D_00520FA8;
    extern s32 D_00672F40;
    extern s32 D_00672F44;
    extern u8 D_00673094[];
    extern s32 D_006730AC;
    extern f32 TheCamera_m_matrix_pos_x[3] __asm__("D_006F4500");
    extern u8 D_007169F0[];
    extern f32 D_007171F0[];
    extern u8 D_007173F0[];
    extern u8 D_007173F8[];
    extern u32 D_0074D470[];

    s32 CreateThread(void*);
    void TerminateThread(s32);
    void DeleteThread(s32);
    void RotateThreadReadyQueue(s32);
    s32 AddIntcHandler(s32, s32, s32);
    void RemoveIntcHandler(s32, s32);
    s32 AddDmacHandler(s32, s32, s32);
    void RemoveDmacHandler(s32, s32);
    void FlushCache(s32);

    void UpdateZoneStreaming(void*, s32) __asm__("FUN_0010d138");
    s32 IsPosInCurrentZone(void*) __asm__("FUN_0010d458");
    void CPed_Say(void*, s32) __asm__("FUN_00174a90");
    void RwRenderStateSet(s32, s32) __asm__("FUN_00175198");
    void FUN_00178750(s32);
    void RemoveRwObjectAnims(void*) __asm__("FUN_00178750");
    s32 RpAnimBlendClumpGetAssociation(s32, s32) __asm__("FUN_001787e8");
    void FUN_0017a2b0(void*, s32, s32, s32, s32, s32, void*, void*);
    void Rect_Set(f32, f32, f32, f32, void*) __asm__("FUN_0017a818");
    void FUN_00181ed8(void*);
    void CWorld_Add(void*) __asm__("FUN_0018f8f8");
    void CWorld_Remove(void*, s32) __asm__("FUN_0018fa50");
    s32 CWorld_GetIsLineOfSightClear(void*, void*, s32, s32, s32, s32, s32, s32) __asm__("FUN_0018fc88");
    s32 CWorld_ProcessVerticalLine(f32, void*, void*, void*, s32, s32, s32, s32, s32, s32, void*, s32) __asm__("FUN_001921a0");
    f32 CWorld_FindGroundZForCoord(f32, f32) __asm__("FUN_00196778");
    f32 CWorld_FindGroundZFor3DCoord(f32, f32, f32, s32*) __asm__("FUN_001967f8");
    void CWorld_RemoveReferencesToDeletedObject(void*) __asm__("FUN_00196940");
    void CWorld_ClearPedsFromArea(f32, f32, f32, f32, f32, f32) __asm__("FUN_00198ae0");
    s32 CWorld_IsWanderPathClear(s32, void*, void*, s32) __asm__("FUN_00199600");
    void AddAnExtraDirectionalLight(f32, f32, f32, void*) __asm__("FUN_001a6b80");
    void RemoveExtraDirectionalLights(void) __asm__("FUN_001a6ce0");
    void FUN_001aaa38(void*, void*, void*);
    void CPed_InflictDamage(f32, void*, s32, s32, s32, s32, s32) __asm__("FUN_001d7940");
    s32 CPickups_ModelForWeapon(void) __asm__("FUN_001ddfc8");
    void CPed_CreateDeadPedPickupCoors(void*, void*, void*, void*) __asm__("FUN_001e1af0");
    void FUN_001e37c0(void);
    void FUN_001e3860(void);
    s32 FUN_001e78f0(void*, void*);
    void FUN_001e7b70(void*);
    s32 FUN_001e7bc0(void*, s32, s32);
    void FUN_001ec578(void*, void*, s32, s32);
    void FUN_001ec628(void*);
    void FUN_001ec760(void*);
    void FUN_001ec780(void*);
    s32 FUN_001ec8f8(void*);
    void FUN_001ec910(void*);
    void FUN_001ecd30(s32);
    void FUN_001ecd98(s32);
    void* AllocFromPool(s32) __asm__("FUN_001eec40");
    void SetPedStats(void*, s32) __asm__("FUN_001eedf0");
    s32 CPed_OurPedCanSeeThisOne(void*, void*, s32) __asm__("FUN_001ef4c0");
    void SetMoveState(void*, s32) __asm__("FUN_001ef918");
    void SetStoredMoveState(void*, s32) __asm__("FUN_001ef928");
    void CPed_RestartNonPartialAnims(void*) __asm__("FUN_001eff60");
    void CPed_SetLookFlag(void*, void*, s32, s32, s32) __asm__("FUN_001f0d68");
    void CPed_ClearLookFlag(void*) __asm__("FUN_001f0e48");
    void CPed_ClearAimFlag(void*) __asm__("FUN_001f13d0");
    void SetPedAttackEntity(void*, void*) __asm__("FUN_001fa430");
    s32 IsPedInControl(void*) __asm__("FUN_001fd9e0");
    void CPed_RemoveWeaponModel(void*, s32) __asm__("FUN_001ffc90");
    s32 CPed_GiveWeapon(void*, s32, s32, s32) __asm__("FUN_001ffe90");
    void CPed_SetWeaponSlot(void*, s32) __asm__("FUN_00200168");
    void GrantAmmo(void*, s32, s32) __asm__("FUN_00200268");
    void FUN_00200358(void*, s32, s32);
    void CPed_ClearWeapons(void*) __asm__("FUN_00200440");
    void ReplaceWeaponWhenExitingVehicle(void*) __asm__("FUN_002005c8");
    void CPed_SetLookTimer(void*, s32) __asm__("FUN_00203a70");
    void FUN_00209cd0(void*, void*, s32);
    void CPed_SetDie(f32, s32, void*, s32, s32) __asm__("FUN_0020a3b8");
    void SetDead(void*) __asm__("FUN_0020a818");
    void FUN_0020aab0(void*, void*, s32);
    void FUN_0020b0e0(void*);
    void FUN_0020b1c0(void*);
    s32 IsPedPlayer(void*) __asm__("FUN_0020c310");
    void ClearWaitState(void*) __asm__("FUN_0020eb78");
    void CPed_SetWaitState(void*, s32, void*, s32, s32) __asm__("FUN_0020ed50");
    void WarpPedIntoCar(void*, void*) __asm__("FUN_00212fd0");
    void WarpPedIntoCarAsPassenger(void*, void*) __asm__("FUN_00213308");
    void AttachPedToEntity(f32, void*, void*, void*, s32, s32) __asm__("FUN_00213738");
    void FUN_00213d98(void*);
    void Undress(void*) __asm__("FUN_00214900");
    void ResetModelAndState(void*) __asm__("FUN_00214a08");
    void CPed_AddAnimation(void*, s32, s32, s32) __asm__("FUN_00215928");
    void FUN_00217af8(void*, void*, s32);
    void ClearNextPathNode(void*) __asm__("FUN_00218750");
    void* GetThreatEntity(void*) __asm__("FUN_00218b38");
    void CPed_SetLastPedState(void*, s32) __asm__("FUN_002190c0");
    void SetPedState(void*, s32) __asm__("FUN_00219340");
    void CPed_SetVehicleAnim(void*, s32) __asm__("FUN_00219418");
    u8* CPed_GetVehicleAnim(void*) __asm__("FUN_00219438");
    void CPed_SetCharCreatedBy(void*, s32) __asm__("FUN_00219590");
    void CPed_SetMyVehicle(void*, void*) __asm__("FUN_002195d8");
    void SetInVehicle(void*, s32) __asm__("FUN_00219cb8");
    s32 IsPedInVehicle(void*) __asm__("FUN_00219d50");
    void CAnimManager_BlendAnimation(f32, s32, s32, s32, s32) __asm__("FUN_00225148");
    u8* CPlayerPed_GetPlayerInfoForThisPlayerPed(void*) __asm__("FUN_00237fb0");
    void CPlayerInfo_GetPos(void*, void*) __asm__("FUN_0024a0d8");
    void FindPlayerCoors(void*) __asm__("FUN_0024a150");
    u8* FindPlayerPed(void) __asm__("FUN_0024a430");
    void* FUN_0024aca0(void);
    void PoolList_GetNode(void*, u16) __asm__("FUN_0024b080");
    void CMissionCleanup_AddEntityToList(s32, s32, s32, void*) __asm__("FUN_00253d80");
    void CMissionCleanup_RemoveEntityFromList(void*, s32, s32, void*, s32) __asm__("FUN_00253de0");
    s32 CRunningScript_CollectParameters(void*, u32*, s16, s32*) __asm__("FUN_00254b90");
    void CRunningScript_StoreParameters(void*, u32*, s16) __asm__("FUN_00254f70");
    void CharInAreaCheckCommand(void*, s32, void*) __asm__("FUN_00258258");
    s32 CheckMissionZonePair(void*, u8) __asm__("FUN_00258e60");
    void CTheScripts_ClearSpaceForMissionEntity(void*, void*, void*) __asm__("FUN_0025a428");
    void HighlightImportantArea(f32, f32, f32, f32, f32, s32) __asm__("FUN_0025a810");
    s32 IsPedStopped(void*, void*) __asm__("FUN_0025acc0");
    void RemoveThisPed(void*) __asm__("FUN_0025add8");
    void CleanUpThisPed(void*, s32, void*) __asm__("FUN_0025aee0");
    s32 ThisIsAValidRandomCop(void*, s16, f32, f32, f32, f32, f32) __asm__("FUN_0025b5b8");
    s32 ThisIsAValidRandomPed(void*, s32, f32, f32, f32) __asm__("FUN_0025b668");
    void GetScreenCoordsIfVisible(void*, void*, void*, void*, void*, void*) __asm__("FUN_0025b6c8");
    void CFrontendWidget(void*) __asm__("FUN_00279ab8");
    void FUN_00279b20(void*, s32);
    s32 FUN_00279ba0(void*);
    void FUN_0027b5d8(void*);
    void CPad_UpdatePads(void) __asm__("FUN_00284390");
    u8* GetPad(s32) __asm__("FUN_002852a8");
    s32 FUN_00287430(void*);
    void FUN_00288c80(void*, u32, s32, s32);
    void FUN_00288cc8(void*);
    s32 FUN_00288ce0(void*);
    s32 FUN_002ae958(s32, s32, s32);
    void FUN_002aef38(s32, s32, s32);
    s32 CPopulation_ChooseCivilianOccupation(u16) __asm__("FUN_002b35b0");
    CPed* CPopulation_AddPedInCar(CVehicle* vehicle, bool isDriver) __asm__("FUN_002b3ca0");
    void* AllocMemory(s32) __asm__("FUN_002bd148");
    void* OperatorNewArray(s32) __asm__("FUN_002bd178");
    void FreeMemory(void*) __asm__("FUN_002bd1a8");
    void CRect_Ctor(void*) __asm__("FUN_002bf1a8");
    void CRect_Init(f32, f32, f32, f32, void*) __asm__("FUN_002bf1d8");
    void FUN_002c0ec0(void*);
    void CWeapon_Shutdown(CWeapon* weapon) __asm__("FUN_002c0ec0");
    bool CWeapon_IsType2Handed(CWeapon*) __asm__("FUN_002cea98");
    void* InitSpecialEntity(void*, s32, s32) __asm__("FUN_002d85c8");
    void FUN_002f13d0(void);
    void CTimer_Update(void) __asm__("FUN_002f4960");
    void CTimer_Stop(void) __asm__("FUN_002f4d30");
    void Timer2_SetRenderFlagDirty(void*) __asm__("FUN_002f7370");
    void Audio_SetPedStatus(s32, void*, s32) __asm__("FUN_002facf0");
    void FUN_002fdea8(void*);
    void QuitEnteringCar(void*) __asm__("FUN_003021c0");
    void CPed_SetDuck(void*, s32, s32) __asm__("FUN_0030a150");
    void CPed_ClearDuck(void*, s32) __asm__("FUN_0030a468");
    void SetPedInCarAnims(void*, void*, s32) __asm__("FUN_0030aac8");
    void StopDrivingAnims(void*, s32) __asm__("FUN_0030ae08");
    u32 FloatToInt(f32) __asm__("FUN_0030c984");
    s32 PowerUpDualString_Construct(void*, s32, void*, void*) __asm__("FUN_003156a0");
    void DispatchPowerUpCommand(s32) __asm__("FUN_003157e0");
    void FUN_0031a398(s32, s32, s32, s32, s32, s32, s32, s32);
    void FUN_0031a4a0(s32, s32, s32, s32, s32);
    void FUN_0031a508(s32);
    s32 FUN_0031a548(void*);
    void FUN_0031a550(void*, s32);
    s32 FUN_0031a5d0(void*);
    s32 FUN_0031a6a8(void*);
    void FUN_0031a6f0(void);
    void* ConstructCopPed(void*, s32, s32) __asm__("FUN_00324d08");
    void SetRGBA(void*, u8, u8, u8, u8) __asm__("FUN_003287d8");
    void GetVehicleColourPalette(void*, s32, void*) __asm__("FUN_00329458");
    void GetVehicleSecondaryColourPalette(void*, s32, void*) __asm__("FUN_00329540");
    void Vec4fAdd(void*, void*, void*) __asm__("FUN_0032e388");
    void FUN_0032e440(void*);
    void Vec4f_Scale(f32, void*, void*) __asm__("FUN_0032e530");
    void CPhysical_AddToMovingList(void*) __asm__("FUN_00347c28");
    s32 GetHasCollidedWith(void*, void*) __asm__("FUN_0034aa58");
    void SetFrictionMoveSpeed(void*, void*) __asm__("FUN_003562c0");
    void FUN_00365800(s32, s32);
    void FUN_00365bd0(s32);
    void FUN_00365be8(s32);
    s32 FUN_00365bf0(void*, void*);
    void FUN_00365c20(void*, s32);
    s32 FUN_00365c68(void*, void*);
    void FUN_00365cb0(void*, s32);
    u16 CTheZones_FindZoneByLabel(s32, s32, s32) __asm__("FUN_003675c0");
    u8 CTheZones_GetLevelFromPosition(s32, void*) __asm__("FUN_00367880");
    s32 FUN_00368230(s32, u16);
    void CTheZones_GetZoneInfoForTimeOfDay(s32, void*, void*) __asm__("FUN_00368260");
    void FUN_0036ed60(s32, s32);
    s32 CCamera_IsSphereVisible(s32, s32, void*, s32) __asm__("FUN_003816f8");
    s32 TiXmlFirstChildByName(s32, void*) __asm__("FUN_00387ad0");
    s32 FUN_00387c38(s32, void*);
    s32 TiXmlGetAttribute(s32, const void*) __asm__("FUN_00387e40");
    void CPed_RestorePreviousState(void*) __asm__("FUN_00392f10");
    void FUN_0039cd88(s32, s32, s32, s32, void*);
    s32 CSprite_CalcScreenCoors(void*, void*, void*, void*, s32) __asm__("FUN_0039fc48");
    void CSprite_FlushSpriteBuffer(void) __asm__("FUN_0039fde8");
    void CSprite_RenderBufferedOneXLUSprite_Rotate_Aspect(f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32) __asm__("FUN_003a07d8");
    void CPlaceable_SetHeading(f32, void*) __asm__("FUN_003a60c8");
    s32 FUN_003a61b0(f32, f32, f32, f32, void*);
    s32 FUN_003a6238(f32, f32, f32, f32, f32, f32, void*);
    void FUN_003ab740(s16);
    void AddScriptPath(u16, void*) __asm__("FUN_003ab898");
    u8* CMenuManager_GetFocusPage(void*) __asm__("FUN_003b5ba8");
    void SetPedObjectiveWithTarget(void*, s32, void*) __asm__("FUN_003bb670");
    void CPed_RestorePreviousObjective(void*) __asm__("FUN_003bc8f8");
    f32 GetDistanceFromCentreOfMassToBaseOfModel(void*) __asm__("FUN_003c4b08");
    void CStreaming_LoadAllRequestedModels(s32) __asm__("FUN_003cba50");
    s32 FUN_003d0370(void*);
    s32 FUN_003e15e0(void*);
    s32 FUN_003e1870(void*);
    s32 FUN_003e20a0(void*);
    s32 FUN_003e26d8(void*);
    void MakeXmlTokenString(void*, s32, s32) __asm__("FUN_003e29f8");
    void FUN_003e2ce8(s32, s32, s32, s32, s32);
    void FUN_003e3570(s32);
    void FUN_003e35d8(void);
    s32 GetVehicleAppearance(void*) __asm__("FUN_003e6938");
    void FUN_003e87c0(void*, void*);
    void FUN_003e8930(void*, void*, u8);
    void CVehicle_RemovePassenger(void*, void*) __asm__("FUN_003e8ab8");
    void RemoveDriver(void*) __asm__("FUN_003e8f50");
    s32 IsVehicleDriver(void*, void*) __asm__("FUN_003e9520");
    s32 CVehicle_IsLawEnforcementVehicle(void*) __asm__("FUN_003ea160");
    void CVehicle_SetDriver(void*, void*) __asm__("FUN_003f3918");
    void* CVehicle_GetPassenger(void*, s32) __asm__("FUN_003f3968");
    void Font_Reset(void) __asm__("FUN_003f3c30");
    void Font_PrintStringInternal(s32, s32, s32, void*, void*, s32) __asm__("FUN_003f3d88");
    void Font_SetStyle(s32) __asm__("FUN_003f4000");
    void Font_SetColor(void*) __asm__("FUN_003f4020");
    void* Font_GetColor(void) __asm__("FUN_003f4040");
    void Font_DrawRect(void*) __asm__("FUN_003f4050");
    void Font_SetScale(f32) __asm__("FUN_003f40b0");
    void Font_SetJustify(s32) __asm__("FUN_003f41e0");
    s32 Text_Get(s32, void*) __asm__("FUN_003fb1a8");
    s32 CText_Construct(void*) __asm__("FUN_003fb340");
    CPedAttractorManager* GetPedAttractorManager(void) __asm__("FUN_003fe718");
    s32 CPedAttractorManager_DeRegisterPed(void* manager, void* ped,
                                           s32 attractor, s32 flag) __asm__("FUN_003ffee8");
    void* FUN_003fe718(void);
    CWeaponInfo* GetWeaponInfoForType(s32) __asm__("FUN_00407120");
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void* FUN_00408f90(void*, s32);
    void FUN_0040f280(s32, s32);
    void FUN_00412010(s32, s32);
    void CCarCtrl_RemoveFromInterestingVehicleList(void*) __asm__("FUN_0043b4e0");
    f32 DoubleToFloat(void*) __asm__("FUN_004453a8");
    void sceGsResetPath(void) __asm__("FUN_00447548");
    void FUN_00447670(s32, s32, s32, s32);
    void FUN_00447ae0(s32, s32, s32, s32, s32, s32, s32);
    void FUN_004486b0(s32);
    f32 GameCos(f32) __asm__("FUN_0044a0e0");
    f32 GameSin(f32) __asm__("FUN_0044a2d0");
    f32 CVectorAtan2(f32, f32) __asm__("FUN_0044a648");
    s32 FUN_0044ed60(s32);
    s32 FUN_0044f040(void);
    s32 FUN_0044f068(void);
    void FUN_00452dc8(void);
    s32 FUN_00456ce8(void*, s32, s32, void*, s32);
    void FUN_0045c1d8(void);
    void FUN_0045c298(s32, s32, s32);
    void MemCpy(void*, s32, s32) __asm__("FUN_0045ce10");
    void* MemMoveBytes(void*, void*, s32) __asm__("FUN_0045cebc");
    s32 StrLen(s32) __asm__("FUN_0045d680");
    void FormatString(void*, const char*, u32, s32) __asm__("FUN_0045f378");
    s32 ParseDoubleStr(s32) __asm__("FUN_004605d0");
    s32 ParseIntStr(s32) __asm__("FUN_004605f0");
    void FUN_00467f10(s32);
    void FUN_00467f78(s32);
    void FUN_00467fe0(s32);
    void FUN_00468048(s32);
    void DelayThread(s32) __asm__("FUN_00468318");
    void FUN_004683e0(s32, s32);
    void sceSifInitRpc(s32) __asm__("FUN_0046a530");
    void FUN_0046cb70(void);
    void* StlPoolAlloc(u32) __asm__("FUN_0046fc98");
    void StlPoolFree(void*) __asm__("FUN_0046fcf0");
    void CAnimManager_Alloc(void) __asm__("FUN_0046fe00");
    s32 CPool_GetPedIndex(s32*, void*) __asm__("FUN_004701b8");
    void RGBA_Make(void*, u8, u8, u8, u8) __asm__("FUN_00470e40");
    void ThrowStringLengthError(void*) __asm__("FUN_00470f88");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    void InitFXString(void*, s32, void*) __asm__("FUN_00471070");
    void* CMenuManager_GetInstance(void) __asm__("FUN_00471400");
    void* CPedPool_GetAt(s32*, s32) __asm__("FUN_00471788");
    void* CVehiclePool_GetAt(s32*, s32) __asm__("FUN_004717d0");
    void* CObjectPool_GetAt(s32*, s32) __asm__("FUN_00471818");
    void CPlaceable_SetPosn(f32, f32, f32, void*) __asm__("FUN_00472688");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void DPRINT(const char*) __asm__("FUN_00473dc8");
    u32 GsBuffer_GetFreeSpace(void*) __asm__("FUN_00478628");
    s32 CPool_GetIndex(s32*, void*) __asm__("FUN_00478928");
}

extern "C" {

#ifdef NON_MATCHING
void ReleaseFirstSlot(u16* slots) __asm__("FUN_0040d618");
void ReleaseFirstSlot(u16* slots) {
    void* mgr = FUN_0024aca0();
    PoolList_GetNode(mgr, slots[0]);
}
#else
void FUN_0040d618(u16* param_1) {
    void* mgr = FUN_0024aca0();
    PoolList_GetNode(mgr, *param_1);
}
#endif

#ifdef NON_MATCHING
void ReleaseSecondSlot(u16* slots) __asm__("FUN_0040d648");
void ReleaseSecondSlot(u16* slots) {
    void* mgr = FUN_0024aca0();
    PoolList_GetNode(mgr, slots[1]);
}
#else
void FUN_0040d648(u16* param_1) {
    void* mgr = FUN_0024aca0();
    PoolList_GetNode(mgr, param_1[1]);
}
#endif

#ifdef NON_MATCHING
struct PlayerVehicleStateView {
    u8 pad00[0x354];
    s32 m_nState;
};

struct PlayerPedPosView {
    u8 pad00[0x38];
    f32 m_fPosZ;
    u8 pad3C[0x444];
    PlayerVehicleStateView* m_pVehicle;
};

void ClampPosZToPlayer(CVector* pos) __asm__("FUN_0040d678");
void ClampPosZToPlayer(CVector* pos) {
    PlayerPedPosView* ped = reinterpret_cast<PlayerPedPosView*>(FindPlayerPed());
    f32 targetZ = (ped->m_fPosZ - 1.04f) + 0.3f;
    PlayerVehicleStateView* vehicle = ped->m_pVehicle;
    if (vehicle == NULL || vehicle->m_nState == 0) {
        if (pos->z < targetZ - 1.0f || pos->z > targetZ + 1.0f) {
            pos->z = targetZ;
        }
    }
}
#else
void FUN_0040d678(u8* param_1) {
    u8* ped = FindPlayerPed();
    f32 target = (*(f32*)(ped + 0x38) - 1.04f) + 0.3f;
    u8* veh = *(u8**)(ped + 0x480);
    if (veh == NULL || *(s32*)(veh + 0x354) == 0) {
        f32* pz = (f32*)(param_1 + 8);
        if (*pz < target - 1.0f || *pz > target + 1.0f) {
            *pz = target;
        }
    }
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", func_0040D710);

#ifdef NON_MATCHING
struct VirtualDispatchView {
    u8 pad00[0x08];
    void (**m_vtable)(void*);
};

void CallVtableSlot8(VirtualDispatchView* obj) __asm__("FUN_0040d718");
void CallVtableSlot8(VirtualDispatchView* obj) {
    obj->m_vtable[8](obj);
}
#else
void FUN_0040d718(u8* param_1) {
    void** vtbl = *(void***)(param_1 + 8);
    ((void (*)(void*))vtbl[8])(param_1);
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void NoOpStub(void) __asm__("FUN_0040d740");
void NoOpStub(void) {
}
#else
void FUN_0040d740(void) {
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", func_0040D748);

#ifdef NON_MATCHING
f32 GetDefaultOffsetZ(void) __asm__("FUN_0040d750");
f32 GetDefaultOffsetZ(void) {
    return 0.3f;
}
#else
f32 FUN_0040d750(void) {
    return 0.3f;
}
#endif

#ifdef NON_MATCHING
struct SlotFlagsView {
    u16 m_aSlots[2];
    s32 m_nFlags;
};

void ClearSlotFlagsAndReset(SlotFlagsView* view) __asm__("FUN_0040d768");
void ClearSlotFlagsAndReset(SlotFlagsView* view) {
    view->m_nFlags &= ~0x02;
    view->m_nFlags &= ~0x04;
    view->m_nFlags &= ~0x08;
    view->m_nFlags &= ~0x10;
    view->m_nFlags &= ~0x20;
    view->m_aSlots[0] = 0xFFFF;
    view->m_aSlots[1] = 0xFFFF;
}
#else
void FUN_0040d768(u16* param_1) {
    s32* q = (s32*)(param_1 + 2);
    *q &= -3;
    *q &= -5;
    *q &= -9;
    *q &= -0x11;
    *q &= -0x21;
    param_1[0] = 0xFFFF;
    param_1[1] = 0xFFFF;
}
#endif

#ifdef NON_MATCHING
void* CallVtableSlot3(void* obj, VirtualDispatchView* dispatch) __asm__("FUN_0040d7a8");
void* CallVtableSlot3(void* obj, VirtualDispatchView* dispatch) {
    dispatch->m_vtable[3](obj);
    return obj;
}
#else
void* FUN_0040d7a8(void* param_1, u8* param_2) {
    void** vtbl = *(void***)(param_2 + 8);
    ((void (*)(void*))vtbl[3])(param_1);
    return param_1;
}
#endif

#ifdef NON_MATCHING
void CMoviePlayer_Init(void) __asm__("FUN_0040d7d8");
void CMoviePlayer_Init(void) {
    FUN_001e37c0();
    sceSifInitRpc(0);
    FUN_0046cb70();
    sceGsResetPath();
    FUN_004486b0(1);
    FUN_00447670(0, 1, 2, 1);
    FUN_003e2ce8(0, 0, 0, 0x280, 0x1E0);
    FUN_00447ae0(gMoviePlayerBuffer + 0x6730C0, 0, 0x280, 0xF0, 0, 0, 1);
    FlushCache(0);
    FUN_00452dc8();
    FUN_0045c1d8();
    FUN_0045c298(1, 0x8000, 0);
}
#else
void FUN_0040d7d8(void) {
    FUN_001e37c0();
    sceSifInitRpc(0);
    FUN_0046cb70();
    sceGsResetPath();
    FUN_004486b0(1);
    FUN_00447670(0, 1, 2, 1);
    FUN_003e2ce8(0, 0, 0, 0x280, 0x1E0);
    FUN_00447ae0(gMoviePlayerBuffer + 0x6730C0, 0, 0x280, 0xF0, 0, 0, 1);
    FlushCache(0);
    FUN_00452dc8();
    FUN_0045c1d8();
    FUN_0045c298(1, 0x8000, 0);
}
#endif

#ifdef NON_MATCHING
void CMoviePlayer_Shutdown(void) __asm__("FUN_0040d898");
void CMoviePlayer_Shutdown(void) {
    FUN_001e3860();
}
#else
void FUN_0040d898(void) {
    FUN_001e3860();
}
#endif

void FUN_0040dd30(void* param_1);
s32 FUN_0040d930(void* param_1, u8* param_2, u8* param_3, u32 param_4, s32 param_5);
void FUN_0040e008(void);

#ifdef NON_MATCHING
void CMoviePlayer_Play(const char* path, u32 arg2, s32 skipAfterFrames) __asm__("FUN_0040d8b8");
void CMoviePlayer_Play(const char* path, u32 arg2, s32 skipAfterFrames) {
    FUN_0040dd30(const_cast<char*>(path));
    FUN_0040d930(
        reinterpret_cast<void*>(gMoviePlayerBuffer + 0x672F80),
        reinterpret_cast<u8*>(gMoviePlayerBuffer + 0x58FF00),
        reinterpret_cast<u8*>(gMoviePlayerBuffer + 0x672F48),
        arg2,
        skipAfterFrames);
    FUN_0040e008();
}
#else
void FUN_0040d8b8(void* param_1, u32 param_2, s32 param_3) {
    FUN_0040dd30(param_1);
    FUN_0040d930((void*)(gMoviePlayerBuffer + 0x672F80), (u8*)(gMoviePlayerBuffer + 0x58FF00), (u8*)(gMoviePlayerBuffer + 0x672F48), param_2, param_3);
    FUN_0040e008();
}
#endif

#ifdef NON_MATCHING
void MoviePlayer_OnSoftReset(void) __asm__("FUN_0040d928");
void MoviePlayer_OnSoftReset(void) {
}
#else
void FUN_0040d928(void) {
}
#endif

void FUN_0040d928(void);

void FUN_0040dc30(void);
s32 MoviePlayer_IsAudioReady(void) __asm__("FUN_0040dc50");
void FUN_0040e138(void);

#ifdef NON_MATCHING
namespace {
struct MoviePadState {
    u8 pad0[0x0A];
    s16 button0A;
    u8 pad0C[0x02];
    s16 button0E;
    u8 pad10[0x1A];
    s16 startHeld;
    u8 pad2C[0x2E];
    s16 crossPrev;
};

struct MovieFileStream {
    u32 field0;
    s32 size;
};

struct MovieStreamBuffer {
    u8 data[0x50008];
    s32 flags;
};

struct MovieThreadParam {
    s32 status;
    void* entry;
    void* stack;
    s32 stackSize;
    void* gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
};

const u32 kMovieBufBaseOffset = 0x840;
const u32 kMovieVoBufOffset = 0x32A840;
const u32 kMovieWorkBufOffset = 0x3C44C0;
const u32 kMovieRingBufOffset = 0x3C5500;
const u32 kMovieYieldStackOffset = 0x58F700;
const u32 kMovieStreamBufOffset = 0x58FF00;
const u32 kMovieAudioBufOffset = 0x5DFF40;
const u32 kMovieMpegBufOffset = 0x5EBF40;
const u32 kMovieMpegStackOffset = 0x66BF40;
const u32 kMovieDmaBufOffset = 0x66FF40;
const u32 kMovieMpegThreadIdOffset = 0x672F40;
const u32 kMovieYieldThreadIdOffset = 0x672F44;
const u32 kMovieFileStreamOffset = 0x672F48;
const u32 kMovieMpegObjOffset = 0x672F80;
const u32 kMovieDmacHandlerOffset = 0x673030;
const u32 kMovieIntcHandlerOffset = 0x673034;
const u32 kMovieAudioObjOffset = 0x673038;
const u32 kMovieAudioEnabledOffset = 0x6730AC;

inline s32& MovieGlobalInt(u32 offset) {
    return *reinterpret_cast<s32*>(static_cast<u32>(gMoviePlayerBuffer) + offset);
}

inline s32 MovieGlobalAddr(u32 offset) {
    return gMoviePlayerBuffer + static_cast<s32>(offset);
}

inline void* MovieGlobalPtr(u32 offset) {
    return reinterpret_cast<void*>(MovieGlobalAddr(offset));
}
} // namespace

s32 MoviePlayer_Play(void* mpeg, u8* streamBuf, u8* fileStream, u32 allowSkip, s32 skipOffset) __asm__("FUN_0040d930");
s32 MoviePlayer_Play(void* mpeg, u8* streamBuf, u8* fileStream, u32 allowSkip, s32 skipOffset) {
    MovieFileStream* stream = reinterpret_cast<MovieFileStream*>(fileStream);
    MovieStreamBuffer* ring = reinterpret_cast<MovieStreamBuffer*>(streamBuf);
    bool playbackStarted = false;
    s32 bytesRemaining = stream->size;
    s32 keepPlaying = 1;
    s32 skipThreshold = (skipOffset != 0) ? skipOffset : bytesRemaining;
    skipThreshold = bytesRemaining - skipThreshold;
    s32 readRemaining = bytesRemaining;
    s32 bufPtrs[2];

    while (keepPlaying == 1 && bytesRemaining > 4 && FUN_0031a548(mpeg) != 3) {
        CPad_UpdatePads();
        MoviePadState* pad = reinterpret_cast<MoviePadState*>(GetPad(0));
        if (pad->button0A != 0) {
            pad = reinterpret_cast<MoviePadState*>(GetPad(0));
            if (pad->button0E != 0) {
                pad = reinterpret_cast<MoviePadState*>(GetPad(0));
                if (pad->startHeld != 0) {
                    MoviePadState* activePad = reinterpret_cast<MoviePadState*>(GetPad(0));
                    if (FUN_00287430(activePad) != 0) {
                        FUN_0040d928();
                    }
                }
            }
        }
        if (allowSkip != 0 || (allowSkip = static_cast<u32>(bytesRemaining < skipThreshold), allowSkip != 0)) {
            MoviePadState* padState = reinterpret_cast<MoviePadState*>(GetPad(0));
            bool crossPressed = (padState->startHeld != 0) && (padState->crossPrev == 0);
            if (crossPressed) {
                keepPlaying = 0;
                FUN_001ecd30(0);
                FUN_001ecd98(0);
                FUN_0031a550(mpeg, 1);
            }
        }
        s32 freeSpace = FUN_00365bf0(ring, &bufPtrs[0]);
        if (readRemaining > 0 && freeSpace > 0xFFFF) {
            s32 bytesRead = FUN_001e7bc0(stream, bufPtrs[0], 0x10000);
            readRemaining -= bytesRead;
            FUN_00365c20(ring, bytesRead);
        }
        FUN_0040dc30();
        s32 availBytes = FUN_00365c68(ring, &bufPtrs[1]);
        if (availBytes > 0) {
            s32 bytesSent = FUN_00456ce8(mpeg, bufPtrs[1], availBytes, ring, ring->flags);
            bytesRemaining -= bytesSent;
            FUN_00365cb0(ring, bytesSent);
        }
        FUN_0040e138();
        if (!playbackStarted && FUN_00288ce0(D_00673094 + gMoviePlayerBuffer) != 0 && MoviePlayer_IsAudioReady() != 0) {
            FUN_003e3570(1);
            playbackStarted = true;
            if (MovieGlobalInt(kMovieAudioEnabledOffset) != 0) {
                FUN_001ec760(MovieGlobalPtr(kMovieAudioObjOffset));
                playbackStarted = true;
            }
        }
    }
    while (FUN_0031a5d0(mpeg) == 0) {
        FUN_0040dc30();
    }
    while (FUN_0031a6a8(mpeg) == 0 && FUN_0031a548(mpeg) != 3) {
        FUN_0040dc30();
    }
    FUN_003e35d8();
    if (MovieGlobalInt(kMovieAudioEnabledOffset) != 0) {
        FUN_001ec780(MovieGlobalPtr(kMovieAudioObjOffset));
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040d930);
#endif

INCLUDE_ASM("asm/nonmatchings/garages2", func_0040DC28);

void FUN_0040dc30(void) {
    RotateThreadReadyQueue(1);
}

#ifdef NON_MATCHING
s32 MoviePlayer_IsAudioReady(void) {
    if (*(s32*)((u8*)&D_006730AC + gMoviePlayerBuffer) == 0) {
        return 1;
    }
    return FUN_001ec8f8((void*)(gMoviePlayerBuffer + 0x673038));
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040dc50);
#endif

#ifdef NON_MATCHING
void MoviePlayer_WaitForDiscReady(void) __asm__("FUN_0040dc98");
void MoviePlayer_WaitForDiscReady(void) {
    while (true) {
        while (true) {
            s32 discState = FUN_0044f068();
            s32 driveStatus = FUN_0044ed60(1);
            if (discState != 1 && driveStatus != 6) break;
            DelayThread(1000);
        }
        FUN_0044ed60(0);
        if (FUN_0044f040() == 0x14) break;
        DelayThread(1000);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040dc98);
#endif

void FUN_0040e110(void);

#ifdef NON_MATCHING
void MoviePlayer_Init(void* movieFile) __asm__("FUN_0040dd30");
void MoviePlayer_Init(void* movieFile) {
    MovieThreadParam threadParam;
    REG_DMAC_CTRL |= 3;
    REG_DMAC_STAT = 4;

    s32 streamBuf = MovieGlobalAddr(kMovieStreamBufOffset);
    s32 mpegObj = MovieGlobalAddr(kMovieMpegObjOffset);
    void* audioObj = MovieGlobalPtr(kMovieAudioObjOffset);

    FUN_00365bd0(streamBuf);
    FUN_0031a398(mpegObj, MovieGlobalAddr(kMovieRingBufOffset), 0x1CA200,
                 MovieGlobalAddr(kMovieMpegBufOffset), MovieGlobalAddr(kMovieWorkBufOffset), 0x100,
                 MovieGlobalAddr(kMovieDmaBufOffset), 0x200);
    FUN_001ec578(audioObj, MovieGlobalPtr(kMovieAudioBufOffset), 0xC000, 0x6000);
    FUN_0031a4a0(mpegObj, 0, 0, 0x174C88, streamBuf);
    if (MovieGlobalInt(kMovieAudioEnabledOffset) != 0) {
        FUN_0031a4a0(mpegObj, 2, 0, 0x174DC8, streamBuf);
    }

    u32 uncachedBuf = ((static_cast<u32>(gMoviePlayerBuffer) + kMovieBufBaseOffset) & 0x0FFFFFFF) | 0x20000000;
    FUN_00288c80(D_00673094 + gMoviePlayerBuffer, uncachedBuf, MovieGlobalAddr(kMovieVoBufOffset), 2);

    threadParam.stack = MovieGlobalPtr(kMovieYieldStackOffset);
    threadParam.entry = (void*)FUN_0040e110;
    threadParam.stackSize = 0x800;
    threadParam.initPriority = 1;
    threadParam.gpReg = _gp;
    threadParam.option = 0;
    s32 yieldThreadId = CreateThread(&threadParam);
    MovieGlobalInt(kMovieYieldThreadIdOffset) = yieldThreadId;
    FUN_004683e0(yieldThreadId, 0);

    threadParam.stack = MovieGlobalPtr(kMovieMpegStackOffset);
    threadParam.entry = (void*)FUN_0031a6f0;
    threadParam.stackSize = 0x4000;
    threadParam.initPriority = 1;
    threadParam.gpReg = _gp;
    threadParam.option = 0;
    s32 mpegThreadId = CreateThread(&threadParam);
    MovieGlobalInt(kMovieMpegThreadIdOffset) = mpegThreadId;
    FUN_004683e0(mpegThreadId, mpegObj);

    while (FUN_001e78f0(MovieGlobalPtr(kMovieFileStreamOffset), movieFile) == 0) {
        MoviePlayer_WaitForDiscReady();
    }

    MovieGlobalInt(kMovieIntcHandlerOffset) = AddIntcHandler(2, 0x3E3318, 0);
    FUN_00467f78(2);
    MovieGlobalInt(kMovieDmacHandlerOffset) = AddDmacHandler(2, 0x3E3518, 0);
    FUN_00468048(2);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040dd30);
#endif

INCLUDE_ASM("asm/nonmatchings/garages2", func_0040E000);

#ifdef NON_MATCHING
void MoviePlayer_Shutdown(void) __asm__("FUN_0040e008");
void MoviePlayer_Shutdown(void) {
    FUN_00365be8(MovieGlobalAddr(kMovieStreamBufOffset));
    FUN_00288cc8(D_00673094 + gMoviePlayerBuffer);

    s32 mpegThreadId = MovieGlobalInt(kMovieMpegThreadIdOffset);
    TerminateThread(mpegThreadId);
    DeleteThread(mpegThreadId);

    s32 yieldThreadId = MovieGlobalInt(kMovieYieldThreadIdOffset);
    TerminateThread(yieldThreadId);
    DeleteThread(yieldThreadId);

    FUN_00467fe0(2);
    RemoveDmacHandler(2, MovieGlobalInt(kMovieDmacHandlerOffset));
    FUN_00467f10(2);
    RemoveIntcHandler(2, MovieGlobalInt(kMovieIntcHandlerOffset));

    FUN_0031a508(MovieGlobalAddr(kMovieMpegObjOffset));
    FUN_001ec628(MovieGlobalPtr(kMovieAudioObjOffset));
    FUN_001e7b70(MovieGlobalPtr(kMovieFileStreamOffset));
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040e008);
#endif

#ifdef NON_MATCHING
void MoviePlayer_YieldThread(void) __asm__("FUN_0040e110");
void MoviePlayer_YieldThread(void) {
    do {
        FUN_0040dc30();
    } while (true);
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040e110);
#endif

#ifdef NON_MATCHING
void MoviePlayer_NullStub(void) __asm__("FUN_0040e130");
void MoviePlayer_NullStub(void) {
}
#else
void FUN_0040e130(void) {
}
#endif

#ifdef NON_MATCHING
void MoviePlayer_UpdateAudio(void) __asm__("FUN_0040e138");
void MoviePlayer_UpdateAudio(void) {
    FUN_001ec910(reinterpret_cast<void*>(gMoviePlayerBuffer + 0x673038));
}
#else
void FUN_0040e138(void) {
    FUN_001ec910((void*)(gMoviePlayerBuffer + 0x673038));
}
#endif

#ifdef NON_MATCHING
void ClearPointLightArray(void) __asm__("FUN_0040e168");
void ClearPointLightArray(void) {
    u32* lightFlags = D_0074D470;
    f32* lightPositions = D_007171F0;
    for (s32 i = 0; i < 32; i++) {
        lightPositions[0] = 0.0f;
        lightPositions[1] = 0.0f;
        lightPositions[2] = 0.0f;
        *lightFlags = 0;
        lightPositions += 4;
        lightFlags++;
        D_0048A5D0 = 0;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040e168);
#endif

struct PointLightEntry {
    f32 pos[4];
    u32 dir[4];
    f32 range;
    f32 r;
    f32 g;
    f32 b;
    u8 type;
    u8 flags;
    u8 pad32[2];
    u32 extra;
    u8 pad38[8];
};

#ifdef NON_MATCHING
void CPointLights_AddLight(f32 range, f32 r, f32 g, f32 b, u8 type,
                   const f32* pos, const u32* dir, u8 flags, u32 extra) __asm__("FUN_0040e1d0");
void CPointLights_AddLight(f32 range, f32 r, f32 g, f32 b, u8 type,
                   const f32* pos, const u32* dir, u8 flags, u32 extra) {
    const f32 maxDist = 22.0f;
    const f32 falloffStart = 16.5f;
    const f32 invMaxDist = 0.045454547f;
    s32 idx = D_004CD340;
    f32 dx = pos[0] - TheCamera_m_matrix_pos_x[0];
    if (dx < maxDist && dx > -maxDist) {
        f32 dy = pos[1] - TheCamera_m_matrix_pos_x[1];
        if (dy < maxDist && dy > -maxDist && D_004CD340 < 32) {
            f32 dz = pos[2] - TheCamera_m_matrix_pos_x[2];
            f32 dist = Sqrt(dx * dx + dy * dy + dz * dz);
            if (dist < maxDist) {
                PointLightEntry* entry = reinterpret_cast<PointLightEntry*>(D_007169F0) + idx;
                entry->type = type;
                entry->flags = flags;
                entry->pos[0] = pos[0];
                entry->pos[1] = pos[1];
                entry->pos[2] = pos[2];
                entry->pos[3] = pos[3];
                entry->dir[0] = dir[0];
                entry->dir[1] = dir[1];
                entry->dir[2] = dir[2];
                entry->dir[3] = dir[3];
                entry->range = range;
                entry->extra = extra;
                if (dist < falloffStart) {
                    entry->b = b;
                    entry->r = r;
                    entry->g = g;
                } else {
                    f32 scale = 1.0f - (dist * invMaxDist - 0.75f) * 4.0f;
                    entry->b = b * scale;
                    entry->r = r * scale;
                    entry->g = g * scale;
                }
                D_004CD340++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040e1d0);
#endif

enum PointLightType {
    LIGHT_POINT = 0,
    LIGHT_DIRECTIONAL = 1,
    LIGHT_DARKEN = 2,
    LIGHT_FOGONLY_ALWAYS = 3,
    LIGHT_FOGONLY = 4
};

enum PointLightFogType {
    FOG_NONE = 0,
    FOG_NORMAL = 1,
    FOG_ALWAYS = 2
};

struct RegisteredPointLight {
    f32 pos[4];
    f32 dir[4];
    f32 radius;
    f32 red;
    f32 green;
    f32 blue;
    u8 type;
    u8 fogType;
    u8 pad32[2];
    u32 extra;
    u8 pad38[8];
};

struct CutsceneMgrState {
    u8 pad0[0x1C];
    s32 isRunning;
};

#ifdef NON_MATCHING
f32 CPointLights_GenerateLightsAffectingObject(const f32* objCoors) __asm__("FUN_0040e380");
f32 CPointLights_GenerateLightsAffectingObject(const f32* objCoors) {
    f32 ret = 1.0f;
    if (D_004CD340 > 0) {
        s32 i = 0;
        const RegisteredPointLight* lights = reinterpret_cast<const RegisteredPointLight*>(D_007169F0);
        do {
            const RegisteredPointLight* light = &lights[i];
            if (light->type != LIGHT_FOGONLY_ALWAYS && light->type != LIGHT_FOGONLY) {
                f32 dir[3];
                dir[0] = light->pos[0] - objCoors[0];
                dir[1] = light->pos[1] - objCoors[1];
                dir[2] = light->pos[2] - objCoors[2];
                f32 radius = light->radius;
                f32 distance = Sqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                if (distance < radius) {
                    if (light->type == LIGHT_DARKEN) {
                        ret *= distance / radius;
                    } else {
                        f32 distNorm = distance / radius;
                        f32 intensity;
                        if (distNorm < 0.5f) {
                            intensity = 1.0f;
                        } else {
                            f32 fade = distNorm - 0.5f;
                            intensity = 1.0f - (fade + fade);
                        }
                        if (distance != 0.0f) {
                            f32 invDist = 1.0f / distance;
                            dir[2] *= invDist;
                            dir[0] *= invDist;
                            dir[1] *= invDist;
                            if (light->type == LIGHT_DIRECTIONAL) {
                                f32 dot = -(dir[0] * light->dir[0] + dir[1] * light->dir[1] + dir[2] * light->dir[2]) - 0.5f;
                                dot += dot;
                                if (dot <= 0.0f) {
                                    dot = 0.0f;
                                }
                                intensity *= dot;
                            }
                            if (intensity > 0.0f) {
                                f32 halfIntensity = intensity * 0.5f;
                                AddAnExtraDirectionalLight(light->red * halfIntensity,
                                             light->green * halfIntensity,
                                             light->blue * halfIntensity,
                                             dir);
                            }
                        }
                    }
                }
            }
            i++;
        } while (i < D_004CD340);
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040e380);
#endif

#ifdef NON_MATCHING
void CPointLights_Process(void) __asm__("FUN_0040e5e0");
void CPointLights_Process(void) {
    RemoveExtraDirectionalLights();
}
#else
void FUN_0040e5e0(void) {
    RemoveExtraDirectionalLights();
}
#endif

s32 CPointLights_ProcessVerticalLineUsingCache(const f32* coors, f32* groundZ) __asm__("FUN_0040f0f0");

#ifdef NON_MATCHING
void CPointLights_RenderFogEffect(void) __asm__("FUN_0040e600");
void CPointLights_RenderFogEffect(void) {
    const f32 fogAreaLength = 12.0f;
    const f32 fogAreaWidth = 5.0f;
    const f32 fogAreaRadius = 9.0f;
    const f32 maxCamDist = 22.0f;
    const f32 halfMaxCamDist = 11.0f;

    if (gGameState == 0) {
        CGameState_Alloc();
    }
    CutsceneMgrState* cutsceneMgr = reinterpret_cast<CutsceneMgrState*>(gGameState);
    if (cutsceneMgr->isRunning != 0) {
        return;
    }

    RwRenderStateSet(6, 0);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(8, 2);
    RwRenderStateSet(9, 2);
    RwRenderStateSet(1, D_004FE70C);

    if (D_004CD340 > 0) {
        s16 i = 0;
        const RegisteredPointLight* lights = reinterpret_cast<const RegisteredPointLight*>(D_007169F0);
        do {
            const RegisteredPointLight* light = &lights[i];
            if (light->fogType == FOG_NORMAL || light->fogType == FOG_ALWAYS) {
                f32 fogginess = (light->fogType == FOG_NORMAL) ? Foggyness : 1.0f;
                if (fogginess != 0.0f) {
                    if (light->type == LIGHT_DIRECTIONAL) {
                        f32 x0 = light->pos[0];
                        f32 y0 = light->pos[1];
                        f32 z0 = light->pos[2];
                        f32 endX = x0 + light->dir[0] * fogAreaLength;
                        f32 endY = y0 + light->dir[1] * fogAreaLength;
                        f32 minX = endX < x0 ? endX : x0;
                        f32 maxX = endX < x0 ? x0 : endX;
                        f32 minY = endY < y0 ? endY : y0;
                        f32 maxY = endY < y0 ? y0 : endY;
                        s16 startXi = static_cast<s16>(minX - fogAreaWidth);
                        s16 endXi = static_cast<s16>(maxX + fogAreaWidth) + 4;
                        s16 xi = startXi - (startXi % 4);
                        for (; xi <= endXi; xi += 4) {
                            s16 startYi = static_cast<s16>(minY - fogAreaWidth);
                            s16 endYi = static_cast<s16>(maxY + fogAreaWidth) + 4;
                            s16 yi = startYi - (startYi % 4);
                            for (; yi <= endYi; yi += 4) {
                                u32 randBits = static_cast<u32>(yi ^ xi) >> 2;
                                if ((randBits & 1) != 0) {
                                    f32 fx = static_cast<f32>(xi);
                                    f32 fy = static_cast<f32>(yi);
                                    f32 dx = fx - x0;
                                    f32 dy = fy - y0;
                                    f32 dot2d = dx * light->dir[0] + dy * light->dir[1];
                                    if (dot2d > 0.0f && dot2d < fogAreaLength &&
                                        (dx * dx + dy * dy - dot2d * dot2d) < 25.0f) {
                                        f32 rayStart[4];
                                        rayStart[0] = fx;
                                        rayStart[1] = fy;
                                        rayStart[2] = z0 + 10.0f;
                                        f32 colPoint[12];
                                        s32 hitEntity;
                                        if (CWorld_ProcessVerticalLine(rayStart[2] - 20.0f, rayStart, colPoint, &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0)) {
                                            f32 pz = colPoint[2] + 1.3f;
                                            f32 dz = pz - z0;
                                            f32 dot3d = dx * light->dir[0] + dy * light->dir[1] + dz * light->dir[2];
                                            if (dot3d > 0.0f && dot3d < fogAreaLength) {
                                                f32 distSq = dx * dx + dy * dy + dz * dz;
                                                f32 lineDistSq = distSq - dot3d * dot3d;
                                                if (lineDistSq < 25.0f) {
                                                    f32 lineDist = Sqrt(lineDistSq);
                                                    f32 intensity = ((fogginess * dot3d * 158.0f) / Sqrt(distSq)) *
                                                                    (1.0f - dot3d * dot3d * 0.006944445f) *
                                                                    (1.0f - lineDist * lineDist * 0.040000003f);
                                                    f32 fogCoors[3] = { fx, fy, pz };
                                                    f32 screenCoors[3];
                                                    f32 spriteW;
                                                    f32 spriteH;
                                                    if (CSprite_CalcScreenCoors(fogCoors, screenCoors, &spriteW, &spriteH, 1)) {
                                                        f32 size = D_0048A5D8[(randBits & 0xF) >> 1];
                                                        f32 rotation = static_cast<f32>(m_snTimeInMilliseconds & 0x1FFF) * 0.0007666016f;
                                                        CSprite_RenderBufferedOneXLUSprite_Rotate_Aspect(screenCoors[0], screenCoors[1], screenCoors[2],
                                                                     size * spriteW, size * spriteH, 1.0f / screenCoors[2],
                                                                     rotation,
                                                                     static_cast<s32>(intensity * light->red) & 0xFF,
                                                                     static_cast<s32>(intensity * light->green) & 0xFF,
                                                                     static_cast<s32>(intensity * light->blue) & 0xFF,
                                                                     static_cast<s16>(intensity), 0xFF);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if (light->type == LIGHT_POINT ||
                               light->type == LIGHT_FOGONLY ||
                               light->type == LIGHT_FOGONLY_ALWAYS) {
                        f32 pos[4];
                        pos[0] = light->pos[0];
                        pos[1] = light->pos[1];
                        pos[2] = light->pos[2];
                        pos[3] = light->pos[3];
                        f32 groundZ;
                        if (CPointLights_ProcessVerticalLineUsingCache(pos, &groundZ)) {
                            f32 x0 = light->pos[0];
                            f32 y0 = light->pos[1];
                            s16 startXi = static_cast<s16>(x0 - fogAreaRadius);
                            s16 endXi = static_cast<s16>(x0 + fogAreaRadius) + 2;
                            s16 xi = startXi - (startXi % 2);
                            for (; xi <= endXi; xi += 2) {
                                s16 startYi = static_cast<s16>(y0 - fogAreaRadius);
                                s16 endYi = static_cast<s16>(y0 + fogAreaRadius) + 2;
                                s16 yi = startYi - (startYi % 2);
                                for (; yi <= endYi; yi += 2) {
                                    s32 absX = xi < 0 ? -xi : xi;
                                    s32 absY = yi < 0 ? -yi : yi;
                                    u32 randBits = static_cast<u32>(absX ^ absY) >> 1;
                                    if ((randBits & 1) != 0) {
                                        f32 fx = static_cast<f32>(xi);
                                        f32 fy = static_cast<f32>(yi);
                                        f32 dx = fx - x0;
                                        f32 dy = fy - y0;
                                        f32 lightDist = Sqrt(dx * dx + dy * dy);
                                        if (lightDist < fogAreaRadius) {
                                            f32 camDx = fx - TheCamera_m_matrix_pos_x[0];
                                            f32 camDy = fy - TheCamera_m_matrix_pos_x[1];
                                            f32 camDist = Sqrt(camDx * camDx + camDy * camDy);
                                            if (camDist < maxCamDist) {
                                                f32 fade = (camDist < halfMaxCamDist)
                                                               ? 1.0f
                                                               : (1.0f - (camDist - halfMaxCamDist) * 0.09090909f);
                                                f32 intensity = fade * fogginess *
                                                                (1.0f - lightDist * lightDist * 0.012345679f) * 132.0f;
                                                f32 fogCoors[3] = { fx, fy, groundZ + 1.6f };
                                                f32 screenCoors[3];
                                                f32 spriteW;
                                                f32 spriteH;
                                                if (CSprite_CalcScreenCoors(fogCoors, screenCoors, &spriteW, &spriteH, 1)) {
                                                    f32 size = D_0048A5D8[(randBits & 0xF) >> 1];
                                                    f32 rotation = static_cast<f32>(m_snTimeInMilliseconds & 0x3FFF) * 0.0003833008f;
                                                    CSprite_RenderBufferedOneXLUSprite_Rotate_Aspect(screenCoors[0], screenCoors[1], screenCoors[2],
                                                                 size * spriteW, size * spriteH, 1.0f / screenCoors[2],
                                                                 rotation,
                                                                 static_cast<s32>(intensity * light->red) & 0xFF,
                                                                 static_cast<s32>(intensity * light->green) & 0xFF,
                                                                 static_cast<s32>(intensity * light->blue) & 0xFF,
                                                                 static_cast<s16>(intensity), 0xFF);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                CSprite_FlushSpriteBuffer();
            }
            i++;
        } while (i < D_004CD340);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040e600);
#endif

#ifdef NON_MATCHING
s32 CPointLights_ProcessVerticalLineUsingCache(const f32* coors, f32* groundZ) {
    f32* cachedGroundZ = reinterpret_cast<f32*>(D_0074D470);
    f32* cachedCoors = D_007171F0;
    for (s32 i = 0; i < 32; i++) {
        if (cachedCoors[0] == coors[0] && cachedCoors[1] == coors[1] && cachedCoors[2] == coors[2]) {
            *groundZ = cachedGroundZ[i];
            return 1;
        }
        cachedCoors += 4;
    }

    f32 colPoint[12];
    s32 hitEntity;
    if (CWorld_ProcessVerticalLine(coors[2] - 20.0f, const_cast<f32*>(coors), colPoint, &hitEntity, 1, 0, 0, 0, 1, 0, NULL, 0) == 0) {
        return 0;
    }

    s32 idx = D_0048A5D0;
    D_007171F0[idx * 4 + 0] = coors[0];
    D_007171F0[idx * 4 + 1] = coors[1];
    D_007171F0[idx * 4 + 2] = coors[2];
    D_007171F0[idx * 4 + 3] = coors[3];
    cachedGroundZ[idx] = colPoint[2];
    D_0048A5D0 = (idx + 1) % 32;
    *groundZ = colPoint[2];
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f0f0);
#endif

#ifdef NON_MATCHING
void LightBuffer_Sync(s32 enable, s32 lightIndex) __asm__("FUN_0040f280");
void LightBuffer_Sync(s32 enable, s32 lightIndex) {
    if (lightIndex == 0xFFFF && enable != 0) {
        s32 count = 0x1E;
        do {
            count--;
        } while (count >= 0);
        count = 0x1E;
        do {
            count--;
        } while (count >= 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f280);
#endif

#ifdef NON_MATCHING
void LightSet_ResetAll(void) __asm__("FUN_0040f2e8");
void LightSet_ResetAll(void) {
    FUN_0040f280(1, 0xFFFF);
}
#else
void FUN_0040f2e8(void) {
    FUN_0040f280(1, 0xFFFF);
}
#endif

struct LightSet {
    f32 dirX[4];
    f32 dirY[4];
    f32 dirZ[4];
    f32 color[4][4];
    f32 ambient[4];
    f32 extraColor[4];
    s32 isDirty;
};

void LightSet_SetDirection(LightSet* lightSet, s32 index, const f32* direction) __asm__("FUN_0040f428");
#ifdef NON_MATCHING
void LightSet_SetColor(LightSet* lightSet, s32 index, u8 r, u8 g, u8 b) __asm__("FUN_0040f4b8");
#else
void FUN_0040f4b8(u8* param_1, s32 param_2, u8 param_3, u8 param_4, u8 param_5);
#endif
void LightSet_SetAmbient(LightSet* lightSet, u8 r, u8 g, u8 b) __asm__("FUN_0040f530");

#ifdef NON_MATCHING
LightSet* LightSet_Init(LightSet* lightSet) __asm__("FUN_0040f308");
LightSet* LightSet_Init(LightSet* lightSet) {
    f32 zeroDir[4];
    lightSet->isDirty = 0;
    for (u32 i = 0; i < 4; i++) {
        FUN_0039cd88(0, 0, 0, 0, zeroDir);
        LightSet_SetDirection(lightSet, i, zeroDir);
        LightSet_SetColor(lightSet, i, 0, 0, 0);
    }
    LightSet_SetAmbient(lightSet, 0, 0, 0);
    return lightSet;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f308);
#endif

#ifdef NON_MATCHING
void LightSet_Destroy(LightSet* lightSet, u32 flags) __asm__("FUN_0040f400");
void LightSet_Destroy(LightSet* lightSet, u32 flags) {
    if (flags & 1) {
        FreeMemory(lightSet);
    }
}
#else
void FUN_0040f400(void* param_1, u32 param_2) {
    if (param_2 & 1) {
        FreeMemory(param_1);
    }
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
void LightSet_SetDirection(LightSet* lightSet, s32 index, const f32* direction) {
    f32 normalized[4];
    normalized[0] = direction[0];
    normalized[1] = direction[1];
    normalized[2] = direction[2];
    normalized[3] = direction[3];
    FUN_0032e440(normalized);
    lightSet->dirX[index] = -normalized[0];
    lightSet->dirY[index] = -normalized[1];
    lightSet->dirZ[index] = -normalized[2];
    Timer2_SetRenderFlagDirty(lightSet);
    lightSet->isDirty = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f428);
#endif

#ifdef NON_MATCHING
void LightSet_SetColor(LightSet* lightSet, s32 index, u8 r, u8 g, u8 b) {
    lightSet->color[index][0] = (f32)r;
    lightSet->color[index][1] = (f32)g;
    lightSet->color[index][2] = (f32)b;
    lightSet->color[index][3] = 0.0f;
    Timer2_SetRenderFlagDirty(lightSet);
    lightSet->isDirty = 1;
}
#else
void FUN_0040f4b8(u8* param_1, s32 param_2, u8 param_3, u8 param_4, u8 param_5) {
    u8* p = param_1 + param_2 * 0x10;
    *(f32*)(p + 0x30) = (f32)param_3;
    *(f32*)(p + 0x34) = (f32)param_4;
    *(f32*)(p + 0x38) = (f32)param_5;
    *(u32*)(p + 0x3C) = 0;
    Timer2_SetRenderFlagDirty(param_1);
    *(s32*)(param_1 + 0x90) = 1;
}
#endif

#ifdef NON_MATCHING
void LightSet_SetAmbient(LightSet* lightSet, u8 r, u8 g, u8 b) {
    lightSet->ambient[3] = 0.0f;
    lightSet->ambient[0] = (f32)r;
    lightSet->ambient[1] = (f32)g;
    lightSet->ambient[2] = (f32)b;
    Timer2_SetRenderFlagDirty(lightSet);
    lightSet->isDirty = 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f530);
#endif

#ifdef NON_MATCHING
void LightSet_SetExtraColor(LightSet* lightSet, u8 r, u8 g, u8 b) __asm__("FUN_0040f5a0");
void LightSet_SetExtraColor(LightSet* lightSet, u8 r, u8 g, u8 b) {
    lightSet->extraColor[0] = (f32)r;
    lightSet->extraColor[1] = (f32)g;
    lightSet->extraColor[2] = (f32)b;
}
#else
void FUN_0040f5a0(u8* param_1, u8 param_2, u8 param_3, u8 param_4) {
    *(f32*)(param_1 + 0x80) = (f32)param_2;
    *(f32*)(param_1 + 0x84) = (f32)param_3;
    *(f32*)(param_1 + 0x88) = (f32)param_4;
}
#endif

u32 LightSet_WriteVuPacket(u32 vuAddr, LightSet* lightSet) __asm__("FUN_0040f6c8");
#ifdef NON_MATCHING
u32 LightSet_WriteVuPacketIfDirty(u32 vuAddr, LightSet* lightSet) __asm__("FUN_0040f798");
#else
u32 FUN_0040f798(u32 param_1, u8* param_2);
#endif

#ifdef NON_MATCHING
void LightSet_AttachPipe(u32 vuOffset, void* atomic, s32 useAltPipe) __asm__("FUN_0040f5e0");
void LightSet_AttachPipe(u32 vuOffset, void* atomic, s32 useAltPipe) {
    struct PipeInfo {
        void* start;
        u32 a;
        u32 b;
    } pipeInfo;
    struct PipeCallbackCtx {
        u32 pad;
        u32 (*writeCb)(u32, LightSet*);
        u32 (*dirtyCb)(u32, LightSet*);
        u32 vuOffset;
        u32 zero;
    } ctx;
    pipeInfo.b = 0xFFFFFFFF;
    pipeInfo.a = 0xFFFFFFFF;
    ctx.writeCb = LightSet_WriteVuPacket;
    ctx.dirtyCb = LightSet_WriteVuPacketIfDirty;
    ctx.pad = 0;
    ctx.zero = 0;
    ctx.vuOffset = vuOffset;
    if (useAltPipe == 0) {
        pipeInfo.start = (void*)FUN_002f13d0;
        FUN_0017a2b0(atomic, 0x2F13D0, 0x2F18C0, 0x495DF0, 0x495EB0, 0x48A5F8, &pipeInfo, &ctx);
    } else {
        pipeInfo.start = D_002F18C0;
        FUN_0017a2b0(atomic, 0x2F18C0, 0x2F1D10, 0x495DF0, 0x495EB0, 0x48A608, &pipeInfo, &ctx);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f5e0);
#endif

#ifdef NON_MATCHING
u32 LightSet_WriteVuPacket(u32 vuAddr, LightSet* lightSet) {
    D_00520FA8[0] = 0x10000009;
    D_00520FA8[1] = ((u64)(vuAddr | 0x6C090000) << 32) | 0x10000000;
    u64* packetDst = D_00520FA8 + 2;
    D_00520FA8 = packetDst;
    u32 space = GsBuffer_GetFreeSpace(GsBuffer);
    u64* dst = NULL;
    if (space > 0x8F) {
        D_00520FA8 += 0x12;
        dst = packetDst;
    }
    const u32* src = reinterpret_cast<const u32*>(lightSet);
    const u32* end = reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(lightSet) + 0x80);
    do {
        u32* out = reinterpret_cast<u32*>(dst);
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
        out[4] = src[4];
        out[5] = src[5];
        out[6] = src[6];
        out[7] = src[7];
        src += 8;
        dst += 4;
    } while (src != end);
    u32* out = reinterpret_cast<u32*>(dst);
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
    lightSet->isDirty = 0;
    return 9;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f6c8);
#endif

#ifdef NON_MATCHING
u32 LightSet_WriteVuPacketIfDirty(u32 vuAddr, LightSet* lightSet) {
    if (lightSet->isDirty != 0) {
        return LightSet_WriteVuPacket(vuAddr, lightSet);
    }
    return 0;
}
#else
u32 FUN_0040f798(u32 param_1, u8* param_2) {
    if (*(s32*)(param_2 + 0x90) != 0) {
        return LightSet_WriteVuPacket(param_1, reinterpret_cast<LightSet*>(param_2));
    }
    return 0;
}
#endif

struct PedFormationNode {
    f32 matrix[12];
    f32 pos[4];
    u8 pad_40[0x268];
    s32 formationType;
    u8 pad_2AC[0x5F4];
    PedFormationNode* leader;
    u8 pad_8A4[0x20];
    s32 taskState;
};

struct NoiseField {
    u32 shiftX;
    u32 shiftY;
    u32** layers[2];
    u32 currIdx;
    u32 nextIdx;
    f32 timer0;
    f32 timer1;
    f32 period;
    f32 blend;
    u32 maskX;
    u32 maskY;
    u32 randFn;
};

#ifdef NON_MATCHING
void PedAI_SetFormationType(PedFormationNode* ped, s32 formationType) __asm__("FUN_0040f7c0");
void PedAI_SetFormationType(PedFormationNode* ped, s32 formationType) {
    s32 cur = ped->formationType;
    if (cur >= 8 || cur < 0) {
        DPRINT("Unknown formation type, PedAI.cpp");
    }
    ped->formationType = formationType;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f7c0);
#endif

#ifdef NON_MATCHING
f32* PedAI_GetFormationPosition(f32* outPos, PedFormationNode* ped) __asm__("FUN_0040f810");
f32* PedAI_GetFormationPosition(f32* outPos, PedFormationNode* ped) {
    PedFormationNode* leader = ped->leader;
    if (leader == NULL) {
        outPos[0] = ped->pos[0];
        outPos[1] = ped->pos[1];
        outPos[2] = ped->pos[2];
        outPos[3] = ped->pos[3];
        return outPos;
    }
    if (leader->taskState == 0x3A) {
        if (leader->leader == NULL) {
            ped->leader = NULL;
            outPos[0] = ped->pos[0];
            outPos[1] = ped->pos[1];
            outPos[2] = ped->pos[2];
            outPos[3] = ped->pos[3];
            return outPos;
        }
        ped->leader = leader->leader;
        leader = ped->leader;
    }
    f32 leaderX = leader->pos[0];
    f32 leaderY = leader->pos[1];
    f32 leaderZ = leader->pos[2];
    f32 spacing = (RandFloat01() * 0.25f + 1.0f) * 1.75f;
    f32 offsetX = spacing;
    f32 offsetY = spacing;
    switch (ped->formationType) {
        default:
            offsetX = 0.0f;
            offsetY = 0.0f;
            break;
        case 1:
            offsetY = -offsetY;
            offsetX = 0.0f;
            break;
        case 2:
            offsetX = -offsetX;
            offsetY = offsetX;
            break;
        case 3:
            offsetY = -offsetY;
            break;
        case 4:
            offsetX = -offsetX;
            break;
        case 5:
            break;
        case 6:
            offsetY = 0.0f;
            offsetX = -offsetX;
            break;
        case 7:
            offsetY = 0.0f;
            break;
        case 8:
            offsetX = 0.0f;
            break;
    }
    const f32* m = ped->leader->matrix;
    outPos[0] = m[0] * offsetX + m[4] * offsetY + m[8] * 0.0f + leaderX;
    outPos[1] = m[1] * offsetX + m[5] * offsetY + m[9] * 0.0f + leaderY;
    outPos[2] = m[2] * offsetX + m[6] * offsetY + m[10] * 0.0f + leaderZ;
    return outPos;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040f810);
#endif

void FUN_00410228(u32* param_1);

#ifdef NON_MATCHING
NoiseField* NoiseField_Init(f32 period, NoiseField* field, u32 shiftX, u32 shiftY, u32 randFn) __asm__("FUN_0040fb70");
NoiseField* NoiseField_Init(f32 period, NoiseField* field, u32 shiftX, u32 shiftY, u32 randFn) {
    field->period = period;
    field->maskX = (1u << (shiftX & 0x1F)) - 1;
    field->maskY = (1u << (shiftY & 0x1F)) - 1;
    field->randFn = randFn;
    field->shiftX = shiftX;
    field->shiftY = shiftY;
    for (u32 layer = 0; layer < 2; layer++) {
        u32** rows = (u32**)OperatorNewArray(((1u << (field->shiftX & 0x1F)) + 1) * 4);
        field->layers[layer] = rows;
        u32 x = 0;
        do {
            s32 countY = 1 << (field->shiftY & 0x1F);
            rows[x] = (u32*)OperatorNewArray((countY + 1) * 0x10);
            x++;
        } while ((x >> (field->shiftX & 0x1F)) == 0);
        rows[x] = rows[0];
    }
    FUN_00410228((u32*)field);
    return field;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040fb70);
#endif

struct NoiseVec4 {
    u32 v[4];
};

void NoiseField_SampleOctave(f32 x, f32 y, NoiseField* field, u32* outA, u32* outB, s32 octave) __asm__("FUN_0040ffc0");
void* NoiseField_Sample(f32 x, f32 y, void* outVec, NoiseField* field) __asm__("FUN_0040fcc8");
void NoiseField_Update(f32 deltaTime, NoiseField* field) __asm__("FUN_0040feb8");

#ifdef NON_MATCHING
void* NoiseField_Sample(f32 x, f32 y, void* outVec, NoiseField* field) {
    NoiseVec4 octaveA[4];
    NoiseVec4 octaveB[4];
    for (u32 octave = 0; octave < 3; octave++) {
        NoiseField_SampleOctave(x, y, field, octaveA[octave].v, octaveB[octave].v, octave);
    }
    f32 weights[4] = { 1.0f, 0.5f, 0.25f, 0.0f };
    NoiseVec4 blended[2];
    NoiseVec4 weightedCurr;
    NoiseVec4 weightedNext;
    FUN_001aaa38(blended[0].v, octaveA[0].v, weights);
    FUN_001aaa38(blended[1].v, octaveB[0].v, weights);
    Vec4f_Scale(1.0f - field->blend, weightedCurr.v, blended[field->currIdx].v);
    Vec4f_Scale(field->blend, weightedNext.v, blended[field->nextIdx].v);
    Vec4fAdd(outVec, weightedCurr.v, weightedNext.v);
    return outVec;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040fcc8);
#endif

void FUN_00410290(u32* param_1, s32 param_2);

#ifdef NON_MATCHING
void NoiseField_Update(f32 deltaTime, NoiseField* field) {
    u32 refreshMask = 0;
    f32 nextTimer = field->timer1 - deltaTime;
    field->timer1 = nextTimer;
    field->timer0 -= deltaTime;
    if (nextTimer < 0.0f) {
        u32 currIdx = field->currIdx;
        u32 nextIdx = field->nextIdx;
        f32 prevTimer;
        do {
            prevTimer = nextTimer;
            nextIdx ^= 1;
            nextTimer = prevTimer + field->period;
            refreshMask |= 1 << (nextIdx & 0x1F);
            currIdx ^= 1;
        } while (nextTimer < 0.0f);
        field->nextIdx = nextIdx;
        field->currIdx = currIdx;
        field->timer0 = prevTimer;
        field->timer1 = nextTimer;
    }
    field->blend = -field->timer0 / (field->timer1 - field->timer0);
    if (refreshMask & 1) {
        FUN_00410290((u32*)field, 0);
    }
    if (refreshMask & 2) {
        FUN_00410290((u32*)field, 1);
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040feb8);
#endif

#ifdef NON_MATCHING
void NoiseField_Reset(NoiseField* field) __asm__("FUN_00410228");
void NoiseField_SetPeriod(f32 period, NoiseField* field) __asm__("FUN_0040ff90");
void NoiseField_SetPeriod(f32 period, NoiseField* field) {
    if (field->period != period) {
        field->period = period;
        NoiseField_Reset(field);
    }
}
#else
void FUN_0040ff90(f32 param_1, u8* param_2) {
    if (*(f32*)(param_2 + 0x20) != param_1) {
        *(f32*)(param_2 + 0x20) = param_1;
        FUN_00410228((u32*)param_2);
    }
}
#endif

f32 FUN_004101d8(f32 param_1);

#ifdef NON_MATCHING
void NoiseField_SampleOctave(f32 x, f32 y, NoiseField* field, u32* outA, u32* outB, s32 octave) {
    x *= (f32)(1 << ((field->shiftX + octave) & 0x1F));
    y *= (f32)(1 << ((field->shiftY + octave) & 0x1F));
    f32 floorX = FUN_004101d8(x);
    f32 floorY = FUN_004101d8(y);
    u32 ix = FloatToInt(floorX);
    u32 iy = FloatToInt(floorY);
    f32 dx = x - floorX;
    f32 dy = y - floorY;
    f32 weights[4];
    f32 invY = 1.0f - dy;
    weights[0] = (1.0f - dx) * invY;
    weights[1] = dx * invY;
    weights[2] = dx * dy;
    weights[3] = dx * dy;
    u32 rowIdx = ix & field->maskX;
    u32 colIdx = iy & field->maskY;
    NoiseVec4 mat[4];

    NoiseVec4** row0 = reinterpret_cast<NoiseVec4**>(&field->layers[0][rowIdx]);
    NoiseVec4* cell00 = &row0[0][colIdx];
    NoiseVec4* cell10 = &row0[1][colIdx];
    mat[0] = cell00[0];
    mat[1] = cell10[0];
    mat[2] = cell00[1];
    mat[3] = cell10[1];
    FUN_001aaa38(outA, mat[0].v, weights);

    NoiseVec4** row1 = reinterpret_cast<NoiseVec4**>(&field->layers[1][rowIdx]);
    cell00 = &row1[0][colIdx];
    cell10 = &row1[1][colIdx];
    mat[0] = cell00[0];
    mat[1] = cell10[0];
    mat[2] = cell00[1];
    mat[3] = cell10[1];
    FUN_001aaa38(outB, mat[0].v, weights);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0040ffc0);
#endif

#ifdef NON_MATCHING
f32 NoiseField_Floor(f32 value) __asm__("FUN_004101d8");
f32 NoiseField_Floor(f32 value) {
    union { f32 f; u32 u; } bits;
    bits.f = value;
    if (value < 1.0f) {
        return 0.0f;
    }
    u32 shift = (bits.u >> 23) + 1;
    bits.u &= ~(0x7FFFFF >> shift);
    return bits.f;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004101d8);
#endif

#ifdef NON_MATCHING
void NoiseField_Reset(NoiseField* field) __asm__("FUN_00410228");
void NoiseField_Reset(NoiseField* field) {
    for (u32 layer = 0; layer < 2; layer++) {
        FUN_00410290(reinterpret_cast<u32*>(field), layer);
    }
    field->nextIdx = 1;
    field->timer1 = field->period;
    field->currIdx = 0;
    field->timer0 = 0.0f;
}
#else
void FUN_00410228(u32* param_1) {
    for (u32 i = 0; i < 2; i++) {
        FUN_00410290(param_1, i);
    }
    param_1[5] = 1;
    ((f32*)param_1)[7] = ((f32*)param_1)[8];
    param_1[4] = 0;
    param_1[6] = 0;
}
#endif

#ifdef NON_MATCHING
void NoiseField_FillLayer(NoiseField* field, s32 layerIdx) __asm__("FUN_00410290");
void NoiseField_FillLayer(NoiseField* field, s32 layerIdx) {
    u32** rows = field->layers[layerIdx];
    f32 (*nextRand)(void) = reinterpret_cast<f32 (*)(void)>(field->randFn);
    u32 x = 0;
    do {
        f32* row = reinterpret_cast<f32*>(rows[x]);
        f32* dst = row;
        u32 y = 0;
        do {
            dst[0] = nextRand();
            dst[1] = nextRand();
            dst[2] = nextRand();
            dst[3] = nextRand();
            dst += 4;
            y++;
        } while ((y >> (field->shiftY & 0x1F)) == 0);
        row[y * 4 + 0] = row[0];
        row[y * 4 + 1] = row[1];
        row[y * 4 + 2] = row[2];
        row[y * 4 + 3] = row[3];
        x++;
    } while ((x >> (field->shiftX & 0x1F)) == 0);
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00410290);
#endif

INCLUDE_ASM("asm/nonmatchings/garages2", func_00410378);

struct GaragesList {
    u32 begin;
    u32 end;
    u32 reserved;
    u32 capacity;
};

struct GaragesNode {
    u8 base[0x10];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    u8 base20[0x08];
    void* vtable;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u8 label[0x10];
    u32 unk48;
    u32 unk4C;
    u32 color;
    u32 unk54;
    f32 paramA;
    f32 paramB;
    u32 unk60;
    u32 unk64;
    u16 unk68;
    u16 pad6A;
    GaragesList lists[7];
};

#ifdef NON_MATCHING
GaragesNode* GaragesNode_Init(GaragesNode* node) __asm__("FUN_00410380");
GaragesNode* GaragesNode_Init(GaragesNode* node) {
    u8 scratch[32];
    CFrontendWidget(node);
    node->unk2C = 0;
    node->unk30 = 0;
    node->unk34 = 0;
    node->vtable = D_00491EB8;
    InitFXString(node->label, 0x4C7AE0, scratch);
    node->unk48 = 0;
    node->unk4C = 0;
    SetRGBA(&node->color, 0xFF, 0xFF, 0xFF, 0xFF);
    node->paramA = 0.5f;
    node->paramB = 0.7f;
    node->unk68 = 1;
    node->unk60 = 0;
    node->unk64 = 1;
    for (s32 i = 0; i < 7; i++) {
        node->lists[i].begin = 0;
        node->lists[i].end = 0;
        node->lists[i].capacity = 0;
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00410380);
#endif

#ifdef NON_MATCHING
struct GaragesListItem {
    u8 pad00[0x24];
    void (**vtable)(GaragesListItem*, s32);
};

void GaragesNode_Destroy(GaragesNode* node, s32 flags) __asm__("FUN_00410448");
void GaragesNode_Destroy(GaragesNode* node, s32 flags) {
    node->vtable = D_00491EB8;
    for (s32 i = 0; i < 7; i++) {
        GaragesList* list = &node->lists[i];
        u32 count = (list->end - list->begin) >> 2;
        for (u32 j = 0; j < count; j++) {
            GaragesListItem** items = (GaragesListItem**)list->begin;
            GaragesListItem* item = items[j];
            if (item != NULL) {
                item->vtable[2](item, 3);
            }
        }
        list->end = list->begin;
    }
    for (s32 i = 6; i >= 0; i--) {
        GaragesList* list = &node->lists[i];
        if (list->begin != 0) {
            if ((list->capacity - list->begin) < 0x101) {
                StlPoolFree((void*)list->begin);
            } else {
                FreeMemory((void*)list->begin);
            }
        }
    }
    u32* labelVec = (u32*)node->label;
    u32 strBuf = labelVec[0];
    if (strBuf != 0) {
        if ((labelVec[3] - strBuf) < 0x101) {
            StlPoolFree((void*)strBuf);
        } else {
            FreeMemory((void*)strBuf);
        }
    }
    FUN_00279b20(node, flags);
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00410448);
#endif

void FUN_00411d88(u8* param_1);
void FUN_00411f08(u8* param_1);

#ifdef NON_MATCHING
void GaragesNode_Render(GaragesNode* node) __asm__("FUN_00410608");
void GaragesNode_Render(GaragesNode* node) {
    if (node->unk34 != 0) {
        FUN_00411d88(reinterpret_cast<u8*>(node));
        FUN_00411f08(reinterpret_cast<u8*>(node));
    }
}
#else
void FUN_00410608(u8* param_1) {
    if (*(s32*)(param_1 + 0x34) != 0) {
        FUN_00411d88(param_1);
        FUN_00411f08(param_1);
    }
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
void GaragesNode_RenderColored(GaragesNode* node) __asm__("FUN_00410648");
void GaragesNode_RenderColored(GaragesNode* node) {
    if (node->unk34 != 0) {
        FUN_00411d88((u8*)node);
        u32 color = node->unk54;
        u8 colBuf[16];
        RGBA_Make(colBuf, (u8)color, (u8)(color >> 8), (u8)(color >> 16), (u8)(color >> 24));
        Font_SetColor(colBuf);
        FUN_00411f08((u8*)node);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00410648);
#endif

#ifdef NON_MATCHING
s32 GaragesNode_AddListItem(GaragesNode* node, s32 listIndex, void* arg1, void* arg2, void* arg3) __asm__("FUN_004106b0");
s32 GaragesNode_AddListItem(GaragesNode* node, s32 listIndex, void* arg1, void* arg2, void* arg3) {
    void* mem = AllocMemory(0x28);
    s32 item = PowerUpDualString_Construct(mem, (s32)arg1, arg2, arg3);
    GaragesList* list = &node->lists[listIndex];
    u32 count = (list->end - list->begin) >> 2;
    s32* items = (s32*)list->begin;
    for (u32 i = 0; i < count; i++) {
        if (items[i] == item) {
            return 1;
        }
    }
    s32* end = (s32*)list->end;
    if (end == (s32*)list->capacity) {
        s32 cur = end - items;
        s32 add = cur != 0 ? cur : 1;
        u32 newCap = (cur + add) * 4;
        s32* newBuf = NULL;
        if (newCap != 0) {
            newBuf = newCap < 0x101 ? (s32*)StlPoolAlloc(newCap) : (s32*)AllocMemory(newCap);
        }
        s32* dst = newBuf;
        if (end != items) {
            u32 copyBytes = (u32)((u8*)end - (u8*)items);
            dst = (s32*)((u8*)MemMoveBytes(newBuf, items, copyBytes) + copyBytes);
        }
        *dst++ = item;
        if (list->begin != 0) {
            if ((list->capacity - list->begin) < 0x101) {
                StlPoolFree((void*)list->begin);
            } else {
                FreeMemory((void*)list->begin);
            }
        }
        list->begin = (u32)newBuf;
        list->capacity = (u32)newBuf + newCap;
        list->end = (u32)dst;
    } else {
        if (end != NULL) {
            *end = item;
        }
        list->end += 4;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004106b0);
#endif

#ifdef NON_MATCHING
void GaragesNode_ClearList(GaragesNode* node, s32 listIndex) __asm__("FUN_004108c8");
void GaragesNode_ClearList(GaragesNode* node, s32 listIndex) {
    GaragesList* list = &node->lists[listIndex];
    u32 count = (list->end - list->begin) >> 2;
    for (u32 i = 0; i < count; i++) {
        GaragesListItem** items = (GaragesListItem**)list->begin;
        GaragesListItem* item = items[i];
        if (item != NULL) {
            item->vtable[2](item, 3);
        }
    }
    list->end = list->begin;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004108c8);
#endif

struct CMenuPageView {
    u8 pad00[0x3C];
    void* m_pFocusedWidget; // 0x3C
};

struct CMenuWidget {
    u8 pad00[0x2C];
    s32 m_nOptionId; // 0x2C
};

#ifdef NON_MATCHING
s32 MenuWidget_IsFocused(CMenuWidget* widget) __asm__("FUN_004109a0");
s32 MenuWidget_IsFocused(CMenuWidget* widget) {
    void* manager = CMenuManager_GetInstance();
    CMenuPageView* page = reinterpret_cast<CMenuPageView*>(CMenuManager_GetFocusPage(manager));
    return page->m_pFocusedWidget == widget;
}

void MenuWidget_SetOptionValue(CMenuWidget* widget, s32 value) __asm__("FUN_004109d8");
void MenuWidget_SetOptionValue(CMenuWidget* widget, s32 value) {
    if (widget->m_nOptionId != 0) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        FUN_002aef38(gpMenuPrefs, widget->m_nOptionId, value);
    }
}

s32 MenuWidget_GetOptionValue(CMenuWidget* widget, s32 arg) __asm__("FUN_00410a40");
s32 MenuWidget_GetOptionValue(CMenuWidget* widget, s32 arg) {
    if (widget->m_nOptionId == 0) {
        return -1;
    }
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    return FUN_002ae958(gpMenuPrefs, widget->m_nOptionId, arg);
}
#else
s32 FUN_004109a0(u8* param_1) {
    void* p = CMenuManager_GetInstance();
    u8* v = CMenuManager_GetFocusPage(p);
    return *(u8**)(v + 0x3C) == param_1;
}

void FUN_004109d8(u8* param_1, s32 param_2) {
    if (*(s32*)(param_1 + 0x2C) != 0) {
        if (gpMenuPrefs == 0) {
            MenuPrefs_Initialise();
        }
        FUN_002aef38(gpMenuPrefs, *(s32*)(param_1 + 0x2C), param_2);
    }
}

s32 FUN_00410a40(u8* param_1, s32 param_2) {
    if (*(s32*)(param_1 + 0x2C) == 0) {
        return -1;
    }
    if (gpMenuPrefs == 0) {
        MenuPrefs_Initialise();
    }
    return FUN_002ae958(gpMenuPrefs, *(s32*)(param_1 + 0x2C), param_2);
}
#endif

static inline void FreeStr(u8* s[4]) {
    if (s[0] != NULL) {
        if ((u32)(s[2] - s[0]) < 0x101) {
            StlPoolFree(s[0]);
        } else {
            FreeMemory(s[0]);
        }
    }
}

static inline void AssignCStr(u8* s[4], const char* cstr) {
    u32 len = StrLen((s32)cstr);
    u32 curLen = (u32)(s[1] - s[0]);
    if (curLen < len) {
        if (curLen != 0) {
            MemCpy(s[0], (s32)cstr, curLen);
        }
        const char* rest = cstr + curLen;
        u32 rem = len - curLen;
        if (rem != 0) {
            if ((u32)(s[2] - s[0]) - 1 < curLen + rem) {
                u32 add = rem > curLen ? rem : curLen;
                u32 cap = curLen + add + 1;
                u8* nb = cap < 0x101 ? (u8*)StlPoolAlloc(cap) : (u8*)AllocMemory(cap);
                u8* dst = nb;
                if (curLen != 0) {
                    dst = (u8*)MemMoveBytes(nb, s[0], curLen) + curLen;
                }
                dst = (u8*)MemMoveBytes(dst, (void*)rest, rem) + rem;
                *dst = 0;
                FreeStr(s);
                s[0] = nb;
                s[1] = dst;
                s[2] = nb + cap;
            } else {
                if (rem > 1) {
                    MemMoveBytes(s[1] + 1, (void*)(rest + 1), rem - 1);
                }
                s[1][rem] = 0;
                s[1][0] = *rest;
                s[1] += rem;
            }
        }
    } else {
        if (len != 0) {
            MemCpy(s[0], (s32)cstr, len);
        }
        u8* p = s[0] + len;
        if (p != s[1]) {
            MemMoveBytes(p, s[1], 1);
            s[1] -= (s[1] - p);
        }
    }
}

#ifdef NON_MATCHING
s32 GaragesNode_LoadFromXml(GaragesNode* node, s32 xmlRoot) __asm__("FUN_00410ab0");
s32 GaragesNode_LoadFromXml(GaragesNode* node, s32 xmlRoot) {
    if (FUN_00279ba0(node) == 0) {
        return 0;
    }
    u8* str1[4];
    u8* str2[4];
    u8* tmp[4];
    u8 dummy[16];
    MakeXmlTokenString(str1, 0x8E, 0);
    s32 eventNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    while (eventNode != 0) {
        MakeXmlTokenString(str1, 0xB4, 0);
        s32 typeAttr = TiXmlGetAttribute(eventNode, str1[0]);
        FreeStr(str1);
        InitFXString(str1, typeAttr, dummy);
        s32 listIndex = FUN_003e15e0(str1);
        FreeStr(str1);
        MakeXmlTokenString(str1, 0x8F, 0);
        s32 child = TiXmlFirstChildByName(eventNode, str1[0]);
        FreeStr(str1);
        if (child != 0) {
            do {
                InitFXString(str1, 0x4C7AE0, dummy);
                InitFXString(str2, 0x4C7AE0, dummy);
                MakeXmlTokenString(tmp, 0xAD, 0);
                s32 idAttr = TiXmlGetAttribute(child, tmp[0]);
                FreeStr(tmp);
                InitFXString(tmp, idAttr, dummy);
                s32 itemId = FUN_003e1870(tmp);
                FreeStr(tmp);
                s32 label1 = TiXmlGetAttribute(child, (const void*)0x4C7B60);
                if (label1 != 0) {
                    AssignCStr(str1, (const char*)label1);
                }
                s32 label2 = TiXmlGetAttribute(child, (const void*)0x4C7B68);
                if (label2 != 0) {
                    AssignCStr(str2, (const char*)label2);
                }
                GaragesNode_AddListItem(node, listIndex, (void*)itemId, str1, str2);
                MakeXmlTokenString(tmp, 0x8F, 0);
                child = FUN_00387c38(child, tmp[0]);
                FreeStr(tmp);
                FreeStr(str2);
                FreeStr(str1);
            } while (child != 0);
        }
        MakeXmlTokenString(str1, 0x8E, 0);
        eventNode = FUN_00387c38(eventNode, str1[0]);
        FreeStr(str1);
    }
    MakeXmlTokenString(str1, 0x90, 0);
    s32 textNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (textNode != 0) {
        MakeXmlTokenString(str1, 0xAD, 0);
        s32 keyAttr = TiXmlGetAttribute(textNode, str1[0]);
        FreeStr(str1);
        if (keyAttr != 0) {
            InitFXString(str1, keyAttr, dummy);
            node->unk2C = FUN_003e20a0(str1);
            FreeStr(str1);
        }
        s32 subAttr = TiXmlGetAttribute(textNode, (const void*)0x4C7B70);
        if (subAttr != 0) {
            InitFXString(str1, subAttr, dummy);
            node->unk30 = FUN_003e26d8(str1);
            FreeStr(str1);
        }
    }
    MakeXmlTokenString(str1, 0x91, 0);
    s32 visibleNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (visibleNode != 0) {
        MakeXmlTokenString(str1, 0xAD, 0);
        s32 valAttr = TiXmlGetAttribute(visibleNode, str1[0]);
        s32 val = ParseIntStr(valAttr);
        FreeStr(str1);
        node->unk34 = (u32)(val != 0);
    }
    MakeXmlTokenString(str1, 0x92, 0);
    s32 offsetNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (offsetNode != 0) {
        node->unk48 = ParseIntStr(TiXmlGetAttribute(offsetNode, (const void*)0x4C7B78));
        node->unk4C = ParseIntStr(TiXmlGetAttribute(offsetNode, (const void*)0x4C7B80));
    }
    MakeXmlTokenString(str1, 0x93, 0);
    s32 labelNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (labelNode != 0) {
        MakeXmlTokenString(str1, 0xAD, 0);
        s32 valAttr = TiXmlGetAttribute(labelNode, str1[0]);
        FreeStr(str1);
        if (valAttr != 0) {
            InitFXString(str1, valAttr, dummy);
            AssignCStr((u8**)node->label, (const char*)str1[0]);
            FreeStr(str1);
        }
    }
    MakeXmlTokenString(str1, 0x94, 0);
    s32 colorNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (colorNode != 0) {
        u8 rgba[4];
        SetRGBA(rgba,
            (u8)ParseIntStr(TiXmlGetAttribute(colorNode, (const void*)0x4C7B88)),
            (u8)ParseIntStr(TiXmlGetAttribute(colorNode, (const void*)0x4C7B90)),
            (u8)ParseIntStr(TiXmlGetAttribute(colorNode, (const void*)0x4C7B98)),
            (u8)ParseIntStr(TiXmlGetAttribute(colorNode, (const void*)0x4C7BA0)));
        node->color = *(u32*)rgba;
    }
    MakeXmlTokenString(str1, 0x95, 0);
    s32 altColorNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (altColorNode != 0) {
        u8 rgba[4];
        SetRGBA(rgba,
            (u8)ParseIntStr(TiXmlGetAttribute(altColorNode, (const void*)0x4C7B88)),
            (u8)ParseIntStr(TiXmlGetAttribute(altColorNode, (const void*)0x4C7B90)),
            (u8)ParseIntStr(TiXmlGetAttribute(altColorNode, (const void*)0x4C7B98)),
            (u8)ParseIntStr(TiXmlGetAttribute(altColorNode, (const void*)0x4C7BA0)));
        node->unk54 = *(u32*)rgba;
    }
    MakeXmlTokenString(str1, 0x96, 0);
    s32 scaleNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (scaleNode != 0) {
        f32 scaleX = 0.5f;
        f32 scaleY = 0.7f;
        s32 xAttr = TiXmlGetAttribute(scaleNode, (const void*)0x4C7BA8);
        if (xAttr != 0) scaleX = DoubleToFloat((void*)ParseDoubleStr(xAttr));
        s32 yAttr = TiXmlGetAttribute(scaleNode, (const void*)0x4C7BB0);
        if (yAttr != 0) scaleY = DoubleToFloat((void*)ParseDoubleStr(yAttr));
        node->paramA = scaleX;
        node->paramB = scaleY;
    }
    MakeXmlTokenString(str1, 0x97, 0);
    s32 fontNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (fontNode != 0) {
        s16 fontStyle = 1;
        MakeXmlTokenString(str1, 0xAD, 0);
        s32 valAttr = TiXmlGetAttribute(fontNode, str1[0]);
        FreeStr(str1);
        if (valAttr != 0) {
            MakeXmlTokenString(tmp, 0xAD, 0);
            fontStyle = (s16)ParseIntStr(TiXmlGetAttribute(fontNode, tmp[0]));
            FreeStr(tmp);
        }
        node->unk68 = (u16)fontStyle;
    }
    MakeXmlTokenString(str1, 0x98, 0);
    s32 alignNode = TiXmlFirstChildByName(xmlRoot, str1[0]);
    FreeStr(str1);
    if (alignNode != 0) {
        s32 hAttr = TiXmlGetAttribute(alignNode, (const void*)0x4C7BB8);
        if (hAttr != 0) node->unk60 = ParseIntStr(hAttr);
        s32 vAttr = TiXmlGetAttribute(alignNode, (const void*)0x4C7BC8);
        if (vAttr != 0) node->unk64 = ParseIntStr(vAttr);
    }
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00410ab0);
#endif

#ifdef NON_MATCHING
void GaragesNode_SetupFont(GaragesNode* node) __asm__("FUN_00411d88");
void GaragesNode_SetupFont(GaragesNode* node) {
    Font_SetStyle(node->unk68);
    Font_Reset();
    u8 rect[16];
    Rect_Set((f32)node->x, (f32)node->y,
                 (f32)(node->x + node->w),
                 (f32)(node->y + node->h), rect);
    Font_DrawRect(rect);
    u32 c = node->color;
    u8 col[16];
    RGBA_Make(col, (u8)c, (u8)(c >> 8), (u8)(c >> 16), (u8)(c >> 24));
    Font_SetColor(col);
    Font_SetScale(node->paramB);
    if (node->unk60 == 2) {
        Font_SetJustify(4);
    } else if (node->unk60 == 1) {
        Font_SetJustify(2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00411d88);
#endif

#ifdef NON_MATCHING
struct MenuInputActionVec {
    s32* begin;
    s32* end;
    u32 reserved[2];
};

struct MenuInputNode {
    u8 pad00[0x6C];
    MenuInputActionVec actions[1];
};

extern "C" void MenuNode_ExecuteInputActions(MenuInputNode* node, s32 dir) __asm__("FUN_00411e70");
void MenuNode_ExecuteInputActions(MenuInputNode* node, s32 dir) {
    MenuInputActionVec* vec = &node->actions[dir];
    u32 count = (u32)(vec->end - vec->begin);
    for (u32 i = 0; i < count; i++) {
        DispatchPowerUpCommand(vec->begin[i]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00411e70);
#endif

#ifdef NON_MATCHING
struct MenuTextNode {
    u8 pad00[0x10];
    s32 posX;       // 0x10
    s32 posY;       // 0x14
    s32 width;      // 0x18
    s32 height;     // 0x1C
    u8 pad20[0x18]; // 0x20..0x37
    void* text;     // 0x38
    u8 pad3C[0x0C]; // 0x3C..0x47
    s32 offsetX;    // 0x48
    s32 offsetY;    // 0x4C
    u8 pad50[0x18]; // 0x50..0x67
    u16 fontStyle;  // 0x68
};

extern "C" void MenuTextNode_Draw(MenuTextNode* node) __asm__("FUN_00411f08");
void MenuTextNode_Draw(MenuTextNode* node) {
    Font_SetStyle(node->fontStyle);
    Font_SetJustify(4);
    f32 x = (f32)(node->posX + node->offsetX);
    f32 y = (f32)(node->posY + node->offsetY);
    u8 rect[16];
    Rect_Set(x - (f32)node->width, y, x, y + (f32)node->height, rect);
    u8* currentColor = (u8*)Font_GetColor();
    u8 color[4];
    color[0] = currentColor[0];
    color[1] = currentColor[1];
    color[2] = currentColor[2];
    color[3] = currentColor[3];
    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 formattedText = Text_Get(gTextObject, node->text);
    Font_PrintStringInternal(formattedText, node->posX + node->offsetX,
                 node->posY + node->offsetY, color, rect, 0);
}
#else
void FUN_00411f08(u8* param_1) {
    Font_SetStyle(*(u16*)(param_1 + 0x68));
    Font_SetJustify(4);
    f32 x = (f32)(*(s32*)(param_1 + 0x10) + *(s32*)(param_1 + 0x48));
    f32 y = (f32)(*(s32*)(param_1 + 0x14) + *(s32*)(param_1 + 0x4C));
    u8 rect[16];
    Rect_Set(x - (f32)*(s32*)(param_1 + 0x18), y, x, y + (f32)*(s32*)(param_1 + 0x1C), rect);
    u8* pcol = (u8*)Font_GetColor();
    u8 col[4];
    col[0] = pcol[0]; col[1] = pcol[1]; col[2] = pcol[2]; col[3] = pcol[3];
    if (gTextObject == 0) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 text = Text_Get(gTextObject, *(void**)(param_1 + 0x38));
    Font_PrintStringInternal(text, *(s32*)(param_1 + 0x10) + *(s32*)(param_1 + 0x48),
                 *(s32*)(param_1 + 0x14) + *(s32*)(param_1 + 0x4C), col, rect, 0);
}
#endif

#ifdef NON_MATCHING
extern "C" void MenuColors_ResetIfAll(s32 enable, s32 mask) __asm__("FUN_00412010");
void MenuColors_ResetIfAll(s32 enable, s32 mask) {
    if (mask == 0xFFFF && enable != 0) {
        SetRGBA(D_007173F0, 0xFF, 0xFF, 0xFF, 0xFF);
        SetRGBA(D_007173F8, 0xFF, 0xFF, 0xFF, 0xFF);
    }
}
#else
void FUN_00412010(s32 param_1, s32 param_2) {
    if (param_2 == 0xFFFF && param_1 != 0) {
        SetRGBA(D_007173F0, 0xFF, 0xFF, 0xFF, 0xFF);
        SetRGBA(D_007173F8, 0xFF, 0xFF, 0xFF, 0xFF);
    }
}
#endif

#ifdef NON_MATCHING
extern "C" void MenuColors_ResetAll(void) __asm__("FUN_00412068");
void MenuColors_ResetAll(void) {
    MenuColors_ResetIfAll(1, 0xFFFF);
}
#else
void FUN_00412068(void) {
    FUN_00412010(1, 0xFFFF);
}
#endif

#ifdef NON_MATCHING
struct ScriptPed {
    u8 pad00[0x48];
    u64 entityFlags;
    u8 pad50[0xE8];
    u8 currArea;
    u8 pad139[0x8F];
    u64 pedFlags1;
    u64 pedFlags2;
    u8 pad1D8[0x378];
    s32 pedType;
};

struct ScriptState {
    u8 pad00[0x10];
    s32 ip;
    u8 pad14[0x1F6];
    u8 isMissionScript;
};

extern "C" void Ped_SetScriptTypeFlags(ScriptPed* ped) __asm__("FUN_00412088");
void Ped_SetScriptTypeFlags(ScriptPed* ped) {
    switch (ped->pedType) {
        case 8:
        case 9:
        case 0xC:
        case 0xD:
        case 0xF:
            ped->pedFlags2 |= 0x800000000000ULL;
            break;
    }
}
#define FUN_00412088(ped) Ped_SetScriptTypeFlags((ScriptPed*)(ped))
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00412088);
#endif

static inline void* CreatePedForScript(s32 pedType, s32 modelId) {
    if (pedType == 0xB) {
        if (modelId == 6) pedType = 4;
    } else if (pedType > 0xB) {
        if (pedType == 0xD) {
            if (modelId == 0x11) pedType = modelId;
        } else if (pedType < 0xD) {
            if (modelId == 0x10) pedType = modelId;
        } else if (pedType == 0x77) {
            if (modelId == 6) pedType = modelId;
        }
    } else if (pedType == 9) {
        if (modelId == 6) pedType = 2;
    } else if (pedType == 8) {
        if (modelId == 6) pedType = 0;
    } else if (pedType >= 10) {
        if (modelId == 6) pedType = 1;
    }
    if (pedType < 0xB && modelId == 6) {
        return ConstructCopPed(AllocFromPool(0x950), pedType, 0);
    }
    if ((u32)(modelId - 0x10) < 2) {
        return FUN_00408f90(AllocFromPool(0x920), pedType);
    }
    return InitSpecialEntity(AllocFromPool(0x960), modelId, pedType);
}

static inline void ResetPedRotationAndSetPos(u8* ped, f32 x, f32 y, f32 z) {
    CPlaceable_SetPosn(x, y, z, ped);
    f32* m = (f32*)ped;
    f32 px = m[12], py = m[13], pz = m[14];
    f32 sx = GameCos(0.0f), cx = GameSin(0.0f);
    f32 sy = GameCos(0.0f), cy = GameSin(0.0f);
    f32 sz = GameCos(0.0f), cz = GameSin(0.0f);
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    m[6] = cx;
    m[1] = cz * sy + sz * cx * cy;
    m[0] = sz * sy - cz * cx * cy;
    m[4] = -cz * sx;
    m[8] = sz * cy + cz * cx * sy;
    m[9] = cz * cy - sz * cx * sy;
    m[2] = -sx * cy;
    m[10] = sx * sy;
    m[5] = sz * sx;
    m[12] = px; m[13] = py; m[14] = pz;
}

#ifdef NON_MATCHING
extern "C" s32 ProcessCreateCharCommand(u8* script) __asm__("FUN_004120d8");
s32 ProcessCreateCharCommand(u8* script) {
    ScriptState* state = (ScriptState*)script;
    CollectParameters(script, 5);
    ScriptPed* ped = (ScriptPed*)CreatePedForScript(PARAM_I(1), PARAM_I(0));
    CPed_SetCharCreatedBy(ped, 2);
    ped->pedFlags1 &= ~0x0200000000040000ULL;
    ped->pedFlags2 &= ~0x0000000010000000ULL;
    f32 pos[4];
    pos[0] = PARAM_F(2);
    pos[1] = PARAM_F(3);
    pos[2] = PARAM_F(4);
    if (pos[2] == -100.0f || pos[2] <= -250.0f) {
        pos[2] = CWorld_FindGroundZForCoord(pos[0], pos[1]);
    }
    pos[2] += 1.0f;
    ResetPedRotationAndSetPos((u8*)ped, pos[0], pos[1], pos[2]);
    CTheScripts_ClearSpaceForMissionEntity(pos, ped, script);
    if (state->isMissionScript != 0) {
        ped->entityFlags |= 0x80000000000ULL;
    }
    CWorld_Add(ped);
    ped->currArea = CTheZones_GetLevelFromPosition(TheZones, pos);
    Ped_SetScriptTypeFlags(ped);
    PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, ped);
    StoreParameters(script, 1);
    if (state->isMissionScript != 0) {
        CMissionCleanup_AddEntityToList(0x50C970, PARAM_I(0), 2, script);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004120d8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_DeleteChar(u8* script) __asm__("FUN_00412540");
s32 ScriptCmd_DeleteChar(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped == NULL) {
        return 0;
    }
    if (IsPedPlayer(ped) != 0) {
        return 0;
    }
    RemoveThisPed(ped);
    CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
    if (runningScript->m_bIsMission != 0) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
    }
    return 0;
}
#else
s32 FUN_00412540(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped == NULL) {
        return 0;
    }
    if (IsPedPlayer(ped) != 0) {
        return 0;
    }
    RemoveThisPed(ped);
    if (script[0x20A] != 0) {
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
namespace {
struct ScriptEntityView {
    u8 pad00[0x30];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad3C[0x20];
    void** vtable;
    u8 pad60[0x88];
    u64 entityFlags;
};

struct ScriptPedView {
    u8 pad00[0x30];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad3C[0x20];
    void** vtable;
    u8 pad60[0x88];
    u64 entityFlags;
    u8 padF0[0x1B4];
    u8* leader;
    s32 followMode;
    u8 pad2AC[0x1D4];
    u8* vehicle;
    u8 pad484[0x274];
    u8* followers[32];
    u8 pad778[0x02];
    u16 numFollowers;
    u8 pad77C[0x124];
    u8* objectivePed;
    s32 objectiveState;
    u8 pad8A8[0x1C];
    s32 pedState;
};

struct ScriptPlayerInfoView {
    u8 pad00[0xE0];
    u8 playerState;
};

struct ScriptVehicleView {
    u8 pad00[0x260];
    union {
        u64 flags;
        struct {
            u8 pad260[4];
            u8 createdBy;
        } info;
    } status;
};

inline void SetEntityPosition(void* entity, f32* pos) {
    ScriptEntityView* view = reinterpret_cast<ScriptEntityView*>(entity);
    ((void (*)(void*, f32*))view->vtable[15])(entity, pos);
}
} // namespace

extern "C" s32 ScriptCmd_GetCharCoordinates(u8* script) __asm__("FUN_004125e0");
s32 ScriptCmd_GetCharCoordinates(u8* script) {
    CollectParameters(script, 1);
    ScriptPedView* ped = reinterpret_cast<ScriptPedView*>(GetPed(PARAM_I(0)));
    ScriptEntityView* entity = reinterpret_cast<ScriptEntityView*>(ped);
    if (IsPedInVehicle(reinterpret_cast<u8*>(ped)) != 0 && ped->vehicle != NULL) {
        entity = reinterpret_cast<ScriptEntityView*>(ped->vehicle);
    }
    PARAM_F(0) = entity->posX;
    PARAM_F(1) = entity->posY;
    PARAM_F(2) = entity->posZ;
    StoreParameters(script, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004125e0);
#endif

#ifdef NON_MATCHING
extern "C" void Script_SetCharCoordinates(f32 x, f32 y, f32 z, u8* script, u8* ped, s32 unused, s32 noOffset) __asm__("FUN_004126b0");
void Script_SetCharCoordinates(f32 x, f32 y, f32 z, u8* script, u8* ped, s32 unused, s32 noOffset) {
    ScriptPedView* pedView = reinterpret_cast<ScriptPedView*>(ped);
    u8* vehicle = NULL;
    if (IsPedInVehicle(ped) != 0) {
        vehicle = pedView->vehicle;
    }
    if (vehicle != NULL) {
        if (noOffset == 0) {
            z += GetDistanceFromCentreOfMassToBaseOfModel(vehicle);
        }
        f32 pos[4] = { x, y, z, 0.0f };
        SetEntityPosition(vehicle, pos);
        CTheScripts_ClearSpaceForMissionEntity(pos, vehicle, script);
        return;
    }
    if (noOffset == 0) {
        z += GetDistanceFromCentreOfMassToBaseOfModel(ped);
    }
    f32 pos[4] = { x, y, z, 0.0f };
    SetEntityPosition(ped, pos);
    CTheScripts_ClearSpaceForMissionEntity(pos, ped, script);
    if (pedView->numFollowers != 0) {
        const u64 kSkipTeleportFlag = 0x4000000000000000ULL;
        const s32 kObjectiveFollowInFormation = 0xF;
        for (s32 i = 0; i < (s32)pedView->numFollowers; i++) {
            u8* follower = pedView->followers[i];
            ScriptPedView* followerView = reinterpret_cast<ScriptPedView*>(follower);
            if (IsPedPlayer(ped) == 0) {
                if (followerView->leader == ped && ((followerView->entityFlags & kSkipTeleportFlag) == 0)) {
                    f32 followerPos[4] = { x, y, z, 0.0f };
                    SetEntityPosition(follower, followerPos);
                    FUN_0027b5d8(follower);
                }
            } else if (followerView->objectivePed == ped &&
                       followerView->objectiveState == kObjectiveFollowInFormation &&
                       ((followerView->entityFlags & kSkipTeleportFlag) == 0)) {
                f32 followerPos[4];
                PedAI_GetFormationPosition(followerPos, (PedFormationNode*)follower);
                CTheScripts_ClearSpaceForMissionEntity(followerPos, follower, script);
                s32 foundGround = 0;
                f32 groundZ = CWorld_FindGroundZFor3DCoord(followerPos[0], followerPos[1], followerPos[2] + 1.0f, &foundGround);
                if (foundGround != 0) {
                    followerPos[2] = groundZ + 1.0f;
                    if (CWorld_GetIsLineOfSightClear(followerPos, &pedView->posX, 1, 0, 0, 1, 0, 0) != 0) {
                        SetEntityPosition(follower, followerPos);
                    }
                }
            } else if (followerView->leader == ped && ((followerView->entityFlags & kSkipTeleportFlag) == 0)) {
                f32 followerPos[4];
                if (followerView->followMode == 0) {
                    followerPos[0] = pedView->posX + followerView->posX;
                    followerPos[1] = pedView->posY + followerView->posY;
                    followerPos[2] = pedView->posZ + followerView->posZ;
                } else {
                    PedAI_GetFormationPosition(followerPos, (PedFormationNode*)follower);
                }
                CTheScripts_ClearSpaceForMissionEntity(followerPos, follower, script);
                s32 foundGround = 0;
                f32 groundZ = CWorld_FindGroundZFor3DCoord(followerPos[0], followerPos[1], followerPos[2] + 1.0f, &foundGround);
                if (foundGround != 0) {
                    followerPos[2] = groundZ + 1.0f;
                    if (CWorld_GetIsLineOfSightClear(followerPos, &pedView->posX, 1, 0, 0, 1, 0, 0) != 0) {
                        SetEntityPosition(follower, followerPos);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004126b0);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptCmd_SetCharCoordinates(u8* script) __asm__("FUN_00412ae0");
s32 ScriptCmd_SetCharCoordinates(u8* script) {
    CollectParameters(script, 4);
    u8* ped = GetPed(PARAM_I(0));
    f32 x = PARAM_F(1);
    f32 y = PARAM_F(2);
    f32 z = PARAM_F(3);
    f32 pos[4] = { x, y, z, 0.0f };
    UpdateZoneStreaming(pos, 0);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    Script_SetCharCoordinates(x, y, z, script, ped, (s32)(script + 0x20F), 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00412ae0);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptCmd_SetCharCoordinatesNoOffset(u8* script) __asm__("FUN_00412be0");
s32 ScriptCmd_SetCharCoordinatesNoOffset(u8* script) {
    CollectParameters(script, 4);
    u8* ped = GetPed(PARAM_I(0));
    f32 x = PARAM_F(1);
    f32 y = PARAM_F(2);
    f32 z = PARAM_F(3);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    Script_SetCharCoordinates(x, y, z, script, ped, (s32)(script + 0x20F), 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00412be0);
#endif

#ifdef NON_MATCHING
s32 Script_IsCharDead(u8* script) __asm__("FUN_00412cc0");
s32 Script_IsCharDead(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    bool isDead = false;
    if (ped != NULL) {
        if (IsPedPlayer(ped) == 0) {
            ScriptPedView* pedView = reinterpret_cast<ScriptPedView*>(ped);
            if (pedView->pedState != 0x3A && pedView->pedState != 0x39) {
                isDead = true;
            }
        } else {
            ScriptPlayerInfoView* playerInfo = reinterpret_cast<ScriptPlayerInfoView*>(CPlayerPed_GetPlayerInfoForThisPlayerPed(ped));
            isDead = (playerInfo->playerState != 1);
        }
    }
    UpdateCompareFlag(script, isDead);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00412cc0);
#endif

#ifdef NON_MATCHING
s32 Script_LocateCharAnyMeans2D(u8* script) __asm__("FUN_00412dd8");
s32 Script_LocateCharAnyMeans2D(u8* script) {
    ScriptState* state = reinterpret_cast<ScriptState*>(script);
    CollectParameters(script, 6);
    ScriptPedView* ped = reinterpret_cast<ScriptPedView*>(GetPed(PARAM_I(0)));
    void* entity = ped;
    if (IsPedInVehicle(ped) != 0) {
        u8* vehicle = ped->vehicle;
        if (FUN_003d0370(vehicle) == 0 && vehicle != NULL) {
            entity = vehicle;
        }
    }
    bool found = FUN_003a61b0(PARAM_F(1), PARAM_F(2), PARAM_F(3), PARAM_F(4), entity) != 0;
    UpdateCompareFlag(script, found);
    if (PARAM_I(5) != 0) {
        HighlightImportantArea(PARAM_F(1), PARAM_F(2), PARAM_F(3), PARAM_F(4), -100.0f, reinterpret_cast<s32>(script + state->ip));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00412dd8);
#endif

#ifdef NON_MATCHING
s32 Script_LocateCharAnyMeans3D(u8* script) __asm__("FUN_00412f40");
s32 Script_LocateCharAnyMeans3D(u8* script) {
    ScriptState* state = reinterpret_cast<ScriptState*>(script);
    CollectParameters(script, 8);
    ScriptPedView* ped = reinterpret_cast<ScriptPedView*>(GetPed(PARAM_I(0)));
    void* entity = ped;
    if (IsPedInVehicle(ped) != 0) {
        u8* vehicle = ped->vehicle;
        if (FUN_003d0370(vehicle) == 0 && vehicle != NULL) {
            entity = vehicle;
        }
    }
    bool found = FUN_003a6238(PARAM_F(1), PARAM_F(2), PARAM_F(3), PARAM_F(4), PARAM_F(5), PARAM_F(6), entity) != 0;
    UpdateCompareFlag(script, found);
    if (PARAM_I(7) != 0) {
        HighlightImportantArea(PARAM_F(1), PARAM_F(2), PARAM_F(4), PARAM_F(5), (PARAM_F(3) + PARAM_F(6)) * 0.5f, reinterpret_cast<s32>(script + state->ip));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00412f40);
#endif

#ifdef NON_MATCHING
s32 Script_StoreCarCharIsIn(u8* script) __asm__("FUN_004130c0");
s32 Script_StoreCarCharIsIn(u8* script) {
    ScriptState* state = reinterpret_cast<ScriptState*>(script);
    CollectParameters(script, 1);
    ScriptPedView* ped = reinterpret_cast<ScriptPedView*>(GetPed(PARAM_I(0)));
    ScriptVehicleView* veh = NULL;
    if (IsPedInVehicle(ped) != 0) {
        veh = reinterpret_cast<ScriptVehicleView*>(ped->vehicle);
    }
    s32 vehHandle = CPool_GetIndex(ms_pVehiclePool, veh);
    if (vehHandle != D_004CD3C0 && state->isMissionScript != 0) {
        ScriptVehicleView* oldVeh = reinterpret_cast<ScriptVehicleView*>(GetVehicle(D_004CD3C0));
        if (oldVeh != NULL) {
            CCarCtrl_RemoveFromInterestingVehicleList(oldVeh);
            if (oldVeh->status.info.createdBy == 2 && D_004CD3BD != 0) {
                oldVeh->status.info.createdBy = 1;
                oldVeh->status.flags &= ~0x80000000000ULL;
                CCarCtrl_NumRandomCars++;
                CCarCtrl_NumMissionCars--;
                CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, D_004CD3C0, 1, script, 0);
            }
        }
        u8 createdBy = veh->status.info.createdBy;
        D_004CD3C0 = vehHandle;
        if (createdBy == 2 || createdBy == 4) {
            D_004CD3BD = 0;
        } else if (createdBy == 1) {
            veh->status.info.createdBy = 2;
            CCarCtrl_NumRandomCars--;
            D_004CD3BD = 1;
            CCarCtrl_NumMissionCars++;
            CMissionCleanup_AddEntityToList(reinterpret_cast<s32>(CTheScripts_MissionCleanUp), D_004CD3C0, 1, script);
        } else if (createdBy == 3) {
            veh->status.info.createdBy = 2;
            CCarCtrl_NumParkedCars--;
            D_004CD3BD = 1;
            CCarCtrl_NumMissionCars++;
            CMissionCleanup_AddEntityToList(reinterpret_cast<s32>(CTheScripts_MissionCleanUp), D_004CD3C0, 1, script);
        }
    }
    PARAM_I(0) = D_004CD3C0;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004130c0);
#endif

#ifdef NON_MATCHING
s32 CmdIsCharInCar(u8* script) __asm__("FUN_00413310");
s32 CmdIsCharInCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CVehicle* vehicle = reinterpret_cast<CVehicle*>(GetVehicle(PARAM_I(1)));
    CVehicle* pedVehicle = NULL;
    if (IsPedInVehicle(reinterpret_cast<u8*>(ped)) != 0) {
        pedVehicle = ped->m_pMyVehicle;
    }
    UpdateCompareFlag(script, pedVehicle != NULL && pedVehicle == vehicle);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413310);
#endif

#ifdef NON_MATCHING
s32 CmdIsCharInModel(u8* script) __asm__("FUN_00413420");
s32 CmdIsCharInModel(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CVehicle* pedVehicle = NULL;
    if (IsPedInVehicle(reinterpret_cast<u8*>(ped)) != 0) {
        pedVehicle = ped->m_pMyVehicle;
    }
    bool inModel = false;
    if (pedVehicle != NULL) {
        inModel = (reinterpret_cast<CEntity*>(pedVehicle)->m_nModelIndex == PARAM_I(1));
    }
    UpdateCompareFlag(script, inModel);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413420);
#endif

#ifdef NON_MATCHING
s32 CmdIsCharInAnyCar(u8* script) __asm__("FUN_00413520");
s32 CmdIsCharInAnyCar(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    bool inAnyCar = false;
    if (IsPedInVehicle(reinterpret_cast<u8*>(ped)) != 0) {
        inAnyCar = (ped->m_pMyVehicle != NULL);
    }
    UpdateCompareFlag(script, inAnyCar);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413520);
#endif

s32 FUN_00413600(u8* script) {
    CollectParameters(script, 3);
    u8* ped = GetPed(PARAM_I(0));
    GrantAmmo(ped, PARAM_I(1), PARAM_I(2));
    return 0;
}

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharDead(u8* script) __asm__("FUN_00413660");
s32 ScriptCmd_IsCharDead(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    bool isDead = true;
    if (ped != NULL) {
        if (IsPedPlayer(ped) == 0) {
            s32 pedState = ped->m_nPedState;
            if (pedState != CPed::PED_DEAD && pedState != CPed::PED_DIE && ped->m_objective != 0x26) {
                isDead = false;
            }
        } else {
            u8* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(ped);
            isDead = (playerInfo[0xE0] == 1);
        }
    }
    UpdateCompareFlag(script, isDead);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413660);
#endif

#ifdef NON_MATCHING
namespace {
struct ScriptPedFlags2ACView {
    u8 pad00[0x2AC];
    u32 m_nFlags2AC;
};

struct ScriptVehicleCreateView : public CEntity {
    u8 pad60[0x215 - sizeof(CEntity)];
    u8 m_nLockState;         // 0x215
    u8 pad216[0x260 - 0x216];
    u64 m_nVehicleFlags;     // 0x260
    u8 pad268[0x354 - 0x268];
    s32 m_nVehicleClass;     // 0x354
};
} // namespace

s32 ScriptCmd_SetPedFlags2AC(u8* script) __asm__("FUN_00413780");
s32 ScriptCmd_SetPedFlags2AC(u8* script) {
    CollectParameters(script, 2);
    ScriptPedFlags2ACView* ped = reinterpret_cast<ScriptPedFlags2ACView*>(GetPed(PARAM_I(0)));
    ped->m_nFlags2AC |= PARAM_U(1);
    return 0;
}
#else
s32 FUN_00413780(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(u32*)(ped + 0x2AC) |= PARAM_U(1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_CreateCharInsideCar(u8* script) __asm__("FUN_004137e8");
s32 ScriptCmd_CreateCharInsideCar(u8* script) {
    CollectParameters(script, 3);
    ScriptVehicleCreateView* vehicle = reinterpret_cast<ScriptVehicleCreateView*>(GetVehicle(PARAM_I(0)));
    CPed* ped = static_cast<CPed*>(CreatePedForScript(PARAM_I(2), PARAM_I(1)));
    if (ped == NULL) {
        PARAM_I(0) = -1;
        StoreParameters(script, 1);
        return 0;
    }
    CPed_SetCharCreatedBy(ped, 2);
    ped->m_nPedFlags &= ~0x0000000010000000ULL;
    u64 pedFlags = ped->m_nPedFlags0;
    ped->m_nPedFlags0 = pedFlags & ~0x0200000000040000ULL;
    if (vehicle->m_nVehicleFlags & 0x2000000000000ULL) {
        ped->m_nPedFlags0 = pedFlags & ~0x02000000000C0000ULL;
    }
    CVectorPad pos = vehicle->GetPosition();
    ResetPedRotationAndSetPos(reinterpret_cast<u8*>(ped), pos.x, pos.y, pos.z);
    CPed_SetMyVehicle(ped, vehicle);
    CVehicle_SetDriver(vehicle, ped);
    SetInVehicle(ped, 1);
    SetPedState(ped, CPed::PED_DRIVING);
    vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
    if (vehicle->m_nVehicleClass != 1 && vehicle->m_nVehicleClass != 2) {
        vehicle->m_nLockState = 1;
    }
    vehicle->m_nVehicleFlags |= 0x100000000000ULL;
    ped->m_nFlags &= ~0x200ULL;
    SetPedInCarAnims(ped, vehicle, 1);
    ped->m_nZoneLevel = CTheZones_GetLevelFromPosition(TheZones, &pos.x);
    CWorld_Add(ped);
    FUN_00412088(ped);
    PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, ped);
    StoreParameters(script, 1);
    CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
    if (runningScript->m_bIsMission != 0) {
        CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, PARAM_I(0), 2, script);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004137e8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharInZone(u8* script) __asm__("FUN_00413cd0");
s32 ScriptCmd_IsCharInZone(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CollectParameters(script, 1);
    s32 zoneOffset = PARAM_I(0);
    if (zoneOffset != 0) {
        zoneOffset = CTheScripts_ScriptSpace + zoneOffset;
    }
    u16 zoneIndex = CTheZones_FindZoneByLabel(TheZones, zoneOffset, 0);
    CEntity* entity = ped;
    if (IsPedInVehicle(ped) != 0 && ped->m_pMyVehicle != NULL) {
        entity = reinterpret_cast<CEntity*>(ped->m_pMyVehicle);
    }
    CVectorPad pos = entity->GetPosition();
    s32 zone = FUN_00368230(TheZones, zoneIndex);
    UpdateCompareFlag(script, ((CTheZones*)TheZones)->PointLiesWithinZone((const CVectorPad*)&pos.x, (CZone*)zone) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413cd0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetCharHeading(u8* script) __asm__("FUN_00413e60");
s32 ScriptCmd_GetCharHeading(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CEntity* entity = ped;
    if (IsPedInVehicle(ped) != 0 && ped->m_pMyVehicle != NULL) {
        entity = reinterpret_cast<CEntity*>(ped->m_pMyVehicle);
    }
    f32 x = entity->m_matrix.up.x;
    f32 y = entity->m_matrix.up.y;
    f32 angle = 0.0f;
    if (-x != 0.0f || y != 0.0f) {
        angle = CVectorAtan2(-x, y);
    }
    f32 degrees = angle * 57.295776f;
    if (degrees < 0.0f) {
        degrees += 360.0f;
    }
    if (degrees > 360.0f) {
        degrees -= 360.0f;
    }
    PARAM_F(0) = degrees;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413e60);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharHeading(u8* script) __asm__("FUN_00413fa0");
s32 ScriptCmd_SetCharHeading(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CVehicle* vehicle = NULL;
    if (IsPedInVehicle(ped) != 0) {
        vehicle = ped->m_pMyVehicle;
    }
    if (vehicle == NULL) {
        f32 radians = PARAM_F(1) * 0.017453294f;
        ped->m_fRotationDest = radians;
        ped->m_fRotationCur = radians;
        CPlaceable_SetHeading(radians, ped);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00413fa0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharTouchingObject(u8* script) __asm__("FUN_00414038");
s32 ScriptCmd_IsCharTouchingObject(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    void* obj = GetObject(PARAM_I(1));
    CEntity* entity = ped;
    if (IsPedInVehicle(ped) != 0 && ped->m_pMyVehicle != NULL) {
        entity = reinterpret_cast<CEntity*>(ped->m_pMyVehicle);
    }
    UpdateCompareFlag(script, GetHasCollidedWith(entity, obj) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00414038);
#endif

s32 FUN_00414150(u8* script) {
    CollectParameters(script, 3);
    u8* ped = GetPed(PARAM_I(0));
    FUN_00200358(ped, PARAM_I(1), PARAM_I(2));
    return 0;
}

#ifdef NON_MATCHING
s32 IsCharHealthGreater(u8* script) __asm__("FUN_004141b0");
s32 IsCharHealthGreater(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    UpdateCompareFlag(script, ped->m_fHealth > (f32)PARAM_I(1));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004141b0);
#endif

#ifdef NON_MATCHING
s32 ProcessScriptCommand4142A8(u8* script, s32 command) __asm__("FUN_004142a8");
s32 ProcessScriptCommand4142A8(u8* script, s32 command) {
    CharInAreaCheckCommand(script, command, script + 0x10);
    return 0;
}
#else
s32 FUN_004142a8(u8* script, s32 param_2) {
    CharInAreaCheckCommand(script, param_2, script + 0x10);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 GiveWeaponToChar(u8* script) __asm__("FUN_004142c8");
s32 GiveWeaponToChar(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 slot = ped->GiveWeapon(PARAM_I(1), PARAM_I(2), 1);
    CPed_SetWeaponSlot(ped, slot);
    bool inVehicle = false;
    if (ped->IsPedInVehicle() != 0) {
        inVehicle = (ped->m_pMyVehicle != NULL);
    }
    if ((ped->m_nPedFlags2 & 0x100000000ULL) == 0) {
        if (ped->IsPedInVehicle() != 0 && ped->m_pMyVehicle != NULL &&
            IsVehicleDriver(ped->m_pMyVehicle, ped) != 0) {
            CWeapon& activeWeapon = ped->m_Weapons[ped->m_nActiveWeaponSlot];
            CWeaponInfo* info = GetWeaponInfoForType(activeWeapon.m_eWeaponType);
            ped->RemoveWeaponModel(info->m_nModelId);
        } else if (!inVehicle && ped->IsPedPlayer() == 0) {
            CWeapon& activeWeapon = ped->m_Weapons[ped->m_nActiveWeaponSlot];
            GetWeaponInfoForType(activeWeapon.m_eWeaponType);
            bool twoHanded = CWeapon_IsType2Handed(&activeWeapon);
            ped->SetVehicleAnim(NULL);
            ped->RestartNonPartialAnims();
            RemoveRwObjectAnims(ped->m_pRwObject);
            s32 animGroup = twoHanded ? 0x21 : 0;
            ped->m_animGroup = animGroup;
            ped->AddAnimation(ped->m_pRwObject, animGroup, 6);
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004142c8);
#endif

#ifdef NON_MATCHING
s32 SetCurrentCharWeapon(u8* script) __asm__("FUN_00414488");
s32 SetCurrentCharWeapon(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 weaponType = PARAM_I(1);
    if (weaponType == 0) {
        CPed_SetWeaponSlot(ped, 0);
        if (ped->m_nPedState != CPed::PED_DRIVING) {
            RpAnimBlendClumpGetAssociation(reinterpret_cast<s32>(ped->m_pRwObject), 6);
            if (ped->m_animGroup != 0) {
                CPed_SetVehicleAnim(ped, 0);
                CPed_RestartNonPartialAnims(ped);
                FUN_00178750(reinterpret_cast<s32>(ped->m_pRwObject));
                ped->m_animGroup = 0;
                CPed_AddAnimation(ped, reinterpret_cast<s32>(ped->m_pRwObject), 0, 6);
            }
        }
    } else {
        for (u32 slot = 0; slot < 10; slot++) {
            if (ped->m_Weapons[slot].m_eWeaponType == weaponType) {
                CPed_SetWeaponSlot(ped, slot);
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00414488);
#endif

#ifdef NON_MATCHING
s32 TurnCharToFaceCoord(u8* script) __asm__("FUN_004145a0");
s32 TurnCharToFaceCoord(u8* script) {
    CollectParameters(script, 4);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CEntity* entity = ped;
    CVehicle* vehicle = NULL;
    if (IsPedInVehicle(ped) != 0 && ped->m_pMyVehicle != NULL) {
        vehicle = ped->m_pMyVehicle;
        entity = reinterpret_cast<CEntity*>(vehicle);
    }
    const f32 TWO_PI = 6.2831855f;
    const f32 HALF_PI = 1.5707964f;
    f32 dx = entity->m_matrix.pos.x - PARAM_F(1);
    f32 dy = entity->m_matrix.pos.y - PARAM_F(2);
    f32 angle = CVectorAtan2(dy, dx);
    if (angle < 0.0f) {
        angle += TWO_PI;
    }
    angle += HALF_PI;
    if (angle > TWO_PI) {
        angle -= TWO_PI;
    }
    if (vehicle == NULL) {
        ped->m_fRotationCur = angle;
        ped->m_fRotationDest = angle;
        CPlaceable_SetHeading(angle, ped);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004145a0);
#endif

#ifdef NON_MATCHING
s32 MarkCharAsNoLongerNeeded(u8* script) __asm__("FUN_00414718");
s32 MarkCharAsNoLongerNeeded(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL) {
        CleanUpThisPed(ped, 0, script);
        CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
        if (runningScript->m_bIsMission != 0) {
            CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
        }
    }
    return 0;
}
#else
s32 FUN_00414718(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL) {
        CleanUpThisPed(ped, 0, script);
        if (script[0x20A] != 0) {
            CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptReleaseChar(u8* script) __asm__("FUN_004147a0");
s32 ScriptReleaseChar(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL) {
        CPed_SetCharCreatedBy(ped, 2);
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
    }
    return 0;
}
#else
s32 FUN_004147a0(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL) {
        CPed_SetCharCreatedBy(ped, 2);
        CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CreateCharInCar(u8* script) __asm__("FUN_00414820");
s32 CreateCharInCar(u8* script) {
    CollectParameters(script, 4);
    u8* vehicle = GetVehicle(PARAM_I(0));
    CPed* ped = reinterpret_cast<CPed*>(CreatePedForScript(PARAM_I(2), PARAM_I(1)));
    if (ped == NULL) {
        PARAM_I(0) = -1;
        StoreParameters(script, 1);
        return 0;
    }
    CPed_SetCharCreatedBy(ped, 2);
    ped->m_nPedFlags &= ~0x0000000010000000ULL;
    u64 flags = ped->m_nPedFlags0;
    ped->m_nPedFlags0 = flags & ~0x0200000000040000ULL;
    if (*reinterpret_cast<u64*>(vehicle + 0x260) & 0x2000000000000ULL) {
        ped->m_nPedFlags0 = flags & ~0x02000000000C0000ULL;
    }
    f32 pos[4];
    pos[0] = *reinterpret_cast<f32*>(vehicle + 0x30);
    pos[1] = *reinterpret_cast<f32*>(vehicle + 0x34);
    pos[2] = *reinterpret_cast<f32*>(vehicle + 0x38);
    pos[3] = *reinterpret_cast<f32*>(vehicle + 0x3C);
    ResetPedRotationAndSetPos(reinterpret_cast<u8*>(ped), pos[0], pos[1], pos[2]);
    ped->m_nZoneLevel = CTheZones_GetLevelFromPosition(TheZones, pos);
    CWorld_Add(ped);
    s32 seat = PARAM_I(3);
    if (seat < 0) {
        FUN_003e87c0(vehicle, ped);
    } else {
        FUN_003e8930(vehicle, ped, static_cast<u8>(seat));
    }
    CPed_SetMyVehicle(ped, vehicle);
    SetInVehicle(ped, 1);
    SetPedState(ped, CPed::PED_DRIVING);
    ped->m_nFlags &= ~0x200ULL;
    SetPedInCarAnims(ped, vehicle, 0);
    FUN_00412088(ped);
    PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, ped);
    StoreParameters(script, 1);
    if (script[0x20A] != 0) {
        CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, PARAM_I(0), 2, script);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00414820);
#endif

#ifdef NON_MATCHING
s32 ScriptAssignCharTargetObjective(u8* script) __asm__("FUN_00414ce8");
s32 ScriptAssignCharTargetObjective(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* targetPed = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    SetPedObjectiveWithTarget(ped, 0x1D, targetPed);
    return 0;
}
#else
s32 FUN_00414ce8(u8* script) {
    CollectParameters(script, 2);
    u8* ped1 = GetPed(PARAM_I(0));
    u8* ped2 = GetPed(PARAM_I(1));
    SetPedObjectiveWithTarget(ped1, 0x1D, ped2);
    return 0;
}
#endif

s32 FUN_00414d60(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    FUN_00181ed8(ped);
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_00414db0(u8* script) {
    CollectParameters(script, 4);
    f32 pos[4] = { PARAM_F(1), PARAM_F(2), PARAM_F(3), 0.0f };
    AddScriptPath((u16)PARAM_I(0), pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00414db0);
#endif

#ifdef NON_MATCHING
s32 ScriptClearCharFearFlags(u8* script) __asm__("FUN_00414e18");
s32 ScriptClearCharFearFlags(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_fearFlags = 0;
    SetPedAttackEntity(ped, NULL);
    return 0;
}
#else
s32 FUN_00414e18(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    *(u32*)(ped + 0x2AC) = 0;
    SetPedAttackEntity(ped, NULL);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptTurnCharToFaceChar(u8* script) __asm__("FUN_00414e70");
s32 ScriptTurnCharToFaceChar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped1 = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* ped2 = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    CEntity* entity1 = ped1;
    CVehicle* vehicle1 = NULL;
    if (IsPedInVehicle(ped1) != 0 && ped1->m_pMyVehicle != NULL) {
        vehicle1 = ped1->m_pMyVehicle;
        entity1 = reinterpret_cast<CEntity*>(vehicle1);
    }
    CEntity* entity2 = ped2;
    if (IsPedInVehicle(ped2) != 0 && ped2->m_pMyVehicle != NULL) {
        entity2 = reinterpret_cast<CEntity*>(ped2->m_pMyVehicle);
    }
    f32 dx = entity1->m_matrix.pos.x - entity2->m_matrix.pos.x;
    f32 dy = entity1->m_matrix.pos.y - entity2->m_matrix.pos.y;
    f32 angle = CVectorAtan2(dy, dx);
    const f32 twoPi = 6.2831855f;
    const f32 halfPi = 1.5707964f;
    if (angle < 0.0f) {
        angle += twoPi;
    }
    angle += halfPi;
    if (angle > twoPi) {
        angle -= twoPi;
    }
    if (vehicle1 == NULL) {
        ped1->m_fRotationCur = angle;
        ped1->m_fRotationDest = angle;
        CPlaceable_SetHeading(angle, ped1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00414e70);
#endif

#ifdef NON_MATCHING
s32 ScriptSetCharHealthOrKill(u8* script) __asm__("FUN_00415038");
s32 ScriptSetCharHealthOrKill(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 health = PARAM_I(1);
    if (health == 0) {
        if (IsPedInVehicle(ped) == 0 || ped->m_pMyVehicle == NULL) {
            CPed_SetDie(4.0f, 0, ped, 0x10, 0);
        } else {
            SetDead(ped);
            if (IsPedPlayer(ped) == 0) {
                ped->CEntity::FlagToDestroyWhenNextProcessed();
            }
        }
    } else {
        ped->m_fHealth = (f32)health;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00415038);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetCharHealth(u8* script) __asm__("FUN_00415118");
s32 ScriptCmd_GetCharHealth(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    PARAM_I(0) = static_cast<s32>(ped->m_fHealth);
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_00415118(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    PARAM_I(0) = (s32)*(f32*)(ped + 0x4E4);
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharLookAtChar(u8* script) __asm__("FUN_00415190");
s32 ScriptCmd_SetCharLookAtChar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* target = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    CPed_SetLookFlag(ped, target, 1, 1, 0);
    CPed_SetLookTimer(ped, 60000);
    ped->m_nPedFlags0 |= 0x40ULL;
    return 0;
}
#else
s32 FUN_00415190(u8* script) {
    CollectParameters(script, 2);
    u8* ped1 = GetPed(PARAM_I(0));
    u8* ped2 = GetPed(PARAM_I(1));
    CPed_SetLookFlag(ped1, ped2, 1, 1, 0);
    CPed_SetLookTimer(ped1, 60000);
    *(u64*)(ped1 + 0x1C8) |= 0x40ULL;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptClearCharLookOrAim(u8* script) __asm__("FUN_00415230");
s32 ScriptClearCharLookOrAim(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nPedFlags0 &= ~0x40ULL;
    CPed_ClearLookFlag(ped);
    ped->m_nPedFlags0 &= ~0x20ULL;
    if (ped->m_nPedState == CPed::PED_LOOK_HEADING || ped->m_nPedState == CPed::PED_LOOK_ENTITY) {
        CPed_RestorePreviousState(ped);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00415230);
#endif

s32 FUN_004152c0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    SetPedStats(ped, PARAM_I(1));
    return 0;
}

#ifdef NON_MATCHING
s32 ScriptCmd_SetAnimGroupForChar(u8* script) __asm__("FUN_00415320");
s32 ScriptCmd_SetAnimGroupForChar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_animGroup = PARAM_I(1);
    ped->m_nPedFlags &= ~0x0010000000000000ULL;
    return 0;
}
#else
s32 FUN_00415320(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(s32*)(ped + 0x308) = PARAM_I(1);
    *(u64*)(ped + 0x1D0) &= ~0x0010000000000000ULL;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharRespondsToThreats(u8* script) __asm__("FUN_004153a8");
s32 ScriptCmd_SetCharRespondsToThreats(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bRespondsToThreats = (PARAM_I(1) != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004153a8);
#endif

#ifdef NON_MATCHING
s32 FUN_00415438(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    UpdateCompareFlag(script, IsPedStopped(ped, script) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00415438);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharFlag30(u8* script) __asm__("FUN_00415510");
s32 ScriptCmd_SetCharFlag30(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const u64 kFlag30 = 0x40000000ULL;
    if (PARAM_I(1) != 0) {
        ped->m_nFlags |= kFlag30;
    } else {
        ped->m_nFlags &= ~kFlag30;
    }
    return 0;
}
#else
s32 FUN_00415510(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x48) |= 0x40000000ULL;
    } else {
        *(u64*)(ped + 0x48) &= ~0x40000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharProofs(u8* script) __asm__("FUN_00415590");
s32 ScriptCmd_SetCharProofs(u8* script) {
    CollectParameters(script, 6);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const u64 kBulletProof = 0x04000000ULL;
    const u64 kFireProof = 0x08000000ULL;
    const u64 kExplosionProof = 0x00040000ULL;
    const u64 kCollisionProof = 0x10000000ULL;
    const u64 kMeleeProof = 0x20000000ULL;
    if (PARAM_I(1) == 0) ped->m_nFlags &= ~kBulletProof; else ped->m_nFlags |= kBulletProof;
    if (PARAM_I(2) == 0) ped->m_nFlags &= ~kFireProof; else ped->m_nFlags |= kFireProof;
    if (PARAM_I(3) == 0) ped->m_nFlags &= ~kExplosionProof; else ped->m_nFlags |= kExplosionProof;
    if (PARAM_I(4) == 0) ped->m_nFlags &= ~kCollisionProof; else ped->m_nFlags |= kCollisionProof;
    if (PARAM_I(5) == 0) ped->m_nFlags &= ~kMeleeProof; else ped->m_nFlags |= kMeleeProof;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00415590);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharOnScreen(u8* script) __asm__("FUN_004156d0");
s32 ScriptCmd_IsCharOnScreen(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    s32 modelInfo = reinterpret_cast<s32*>(ms_modelInfoPtrs)[modelIndex];
    s32 colModel = *reinterpret_cast<s32*>(modelInfo + 0x14);
    const f32* offset = reinterpret_cast<const f32*>(colModel);
    const f32* mat = reinterpret_cast<const f32*>(ped);
    f32 center[4];
    center[0] = mat[0] * offset[0] + mat[4] * offset[1] + mat[8] * offset[2] + mat[12];
    center[1] = mat[1] * offset[0] + mat[5] * offset[1] + mat[9] * offset[2] + mat[13];
    center[2] = mat[2] * offset[0] + mat[6] * offset[1] + mat[10] * offset[2] + mat[14];
    bool isVisible = CCamera_IsSphereVisible(*reinterpret_cast<s32*>(colModel + 0xC), 0x6F44D0, center, 0x6F4F70) != 0;
    UpdateCompareFlag(script, isVisible);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004156d0);
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_IsCharInAreaInCar2D(u8* script) __asm__("FUN_004158b0");
s32 ProcessCommand_IsCharInAreaInCar2D(u8* script) {
    CollectParameters(script, 6);
    s32 pedHandle = PARAM_I(0);
    f32 x1 = PARAM_F(1);
    f32 y1 = PARAM_F(2);
    f32 x2 = PARAM_F(3);
    f32 y2 = PARAM_F(4);
    s32 drawHighlight = PARAM_I(5);

    CPed* ped = (CPed*)GetPed(pedHandle);
    bool inArea = false;
    if ((ped->m_nPedFlags0 & 0x800000ULL) != 0) {
        inArea = FUN_003a61b0(x1, y1, x2, y2, ped) != 0;
    }
    UpdateCompareFlag(script, inArea);
    if (drawHighlight != 0) {
        s32 ipOffset = *reinterpret_cast<s32*>(script + 0x10);
        HighlightImportantArea(x1, y1, x2, y2, -100.0f, reinterpret_cast<s32>(script + ipOffset));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004158b0);
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_IsCurrentCharWeapon(u8* script) __asm__("FUN_004159f8");
s32 ProcessCommand_IsCurrentCharWeapon(u8* script) {
    CollectParameters(script, 2);
    s32 pedHandle = PARAM_I(0);
    s32 weaponType = PARAM_I(1);

    u8* ped = GetPed(pedHandle);
    s8 currentWeaponSlot = static_cast<s8>(ped[0x789]);
    s32 currentWeaponType = *reinterpret_cast<s32*>(ped + currentWeaponSlot * 0x1C + 0x578);
    UpdateCompareFlag(script, currentWeaponType == weaponType);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004159f8);
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_GetRandomCharInArea(u8* script) __asm__("FUN_00415ae8");
s32 ProcessCommand_GetRandomCharInArea(u8* script) {
    CollectParameters(script, 7);
    f32 x1 = PARAM_F(0);
    f32 y1 = PARAM_F(1);
    f32 x2 = PARAM_F(2);
    f32 y2 = PARAM_F(3);
    f32 checkCivilian = PARAM_F(4);
    f32 checkGang = PARAM_F(5);
    f32 checkCriminal = PARAM_F(6);

    s32 foundHandle = -1;
    f32 playerPos[4];
    FindPlayerCoors(playerPos);

    s32 poolSize = ms_pPedPool[2];
    u8* poolFlags = reinterpret_cast<u8*>(ms_pPedPool[1]);
    u8* poolStorage = reinterpret_cast<u8*>(ms_pPedPool[0]);

    for (s32 i = poolSize - 1; i >= 0 && foundHandle == -1; i--) {
        CPed* ped = NULL;
        if (i < poolSize && (poolFlags[i] & 0x80) == 0) {
            ped = reinterpret_cast<CPed*>(poolStorage + i * 0xD20);
        }
        if (ped != NULL &&
            CPool_GetPedIndex(ms_pPedPool, ped) != D_004CD3E0 &&
            *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x8F4) == 1 &&
            IsPedInControl(ped) != 0 &&
            (*reinterpret_cast<u64*>(reinterpret_cast<u8*>(ped) + 0x48) & 0x100000000ULL) == 0 &&
            static_cast<s64>(ped->m_nPedFlags0) >= 0 &&
            *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x8CC) == 0 &&
            ThisIsAValidRandomPed(script, *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x550),
                         checkCivilian, checkGang, checkCriminal) != 0 &&
            FUN_003a61b0(x1, y1, x2, y2, ped) != 0) {
            f32 pedZ = *reinterpret_cast<f32*>(reinterpret_cast<u8*>(ped) + 0x38);
            if (pedZ >= playerPos[2] - 5.0f && pedZ <= playerPos[2] + 5.0f) {
                foundHandle = CPool_GetPedIndex(ms_pPedPool, ped);
                D_004CD3E0 = foundHandle;
                CPed_SetCharCreatedBy(ped, 2);
                ped->m_nPedFlags0 &= ~0x40000ULL;
                if (script[0x20A] != 0) {
                    CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, foundHandle, 2, script);
                }
            }
        }
    }

    PARAM_I(0) = foundHandle;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00415ae8);
#endif

#ifdef NON_MATCHING
s32 ScriptFindRandomCharInZone(u8* script) __asm__("FUN_00415d68");
s32 ScriptFindRandomCharInZone(u8* script) {
    CollectParameters(script, 1);
    s32 zoneOffset = PARAM_I(0);
    if (zoneOffset != 0) {
        zoneOffset = CTheScripts_ScriptSpace + zoneOffset;
    }
    u16 zoneIndex = CTheZones_FindZoneByLabel(TheZones, zoneOffset, 0);
    s32 zone = FUN_00368230(TheZones, zoneIndex);
    CollectParameters(script, 3);

    s32 foundHandle = -1;
    f32 playerPos[4];
    FindPlayerCoors(playerPos);

    s32 pedCount = ms_pPedPool[2];
    const u64 kEntityFlag32 = 0x100000000ULL;
    const f32 kMaxZDiff = 5.0f;
    for (s32 i = pedCount - 1; i >= 0 && foundHandle == -1; i--) {
        CPed* ped = NULL;
        if (i < ms_pPedPool[2] && !(reinterpret_cast<u8*>(ms_pPedPool[1])[i] & 0x80)) {
            ped = reinterpret_cast<CPed*>(ms_pPedPool[0] + i * 0xD20);
        }
        u8* pedBytes = reinterpret_cast<u8*>(ped);
        if (ped != NULL &&
            CPool_GetPedIndex(ms_pPedPool, ped) != D_004CD3E0 &&
            *reinterpret_cast<s32*>(pedBytes + 0x8F4) == CPed::RANDOM_CHAR &&
            IsPedInControl(ped) != 0 &&
            (ped->m_nFlags & kEntityFlag32) == 0 &&
            !ped->bFadeOut &&
            *reinterpret_cast<s32*>(pedBytes + 0x8CC) == 0 &&
            ThisIsAValidRandomPed(script, *reinterpret_cast<s32*>(pedBytes + 0x550), PARAM_F(0), PARAM_F(1), PARAM_F(2)) != 0 &&
            !ped->bIsLeader &&
            *reinterpret_cast<s32*>(pedBytes + 0x2A4) == 0) {
            f32 pedPos[4];
            pedPos[0] = *reinterpret_cast<f32*>(pedBytes + 0x30);
            pedPos[1] = *reinterpret_cast<f32*>(pedBytes + 0x34);
            pedPos[2] = *reinterpret_cast<f32*>(pedBytes + 0x38);
            pedPos[3] = *reinterpret_cast<f32*>(pedBytes + 0x3C);
            if (((CTheZones*)TheZones)->PointLiesWithinZone((const CVectorPad*)pedPos, (CZone*)zone) != 0 &&
                pedPos[2] >= playerPos[2] - kMaxZDiff &&
                pedPos[2] <= playerPos[2] + kMaxZDiff) {
                foundHandle = CPool_GetPedIndex(ms_pPedPool, ped);
                D_004CD3E0 = foundHandle;
                CPed_SetCharCreatedBy(ped, CPed::MISSION_CHAR);
                ped->bRespondsToThreats = 0;
                if (reinterpret_cast<CRunningScriptCompareView*>(script)->m_bIsMission != 0) {
                    CMissionCleanup_AddEntityToList(reinterpret_cast<s32>(CTheScripts_MissionCleanUp), foundHandle, CPed::MISSION_CHAR, script);
                }
            }
        }
    }

    PARAM_I(0) = foundHandle;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00415d68);
#endif

#ifdef NON_MATCHING
s32 ScriptCheckCharFlag23(u8* script) __asm__("FUN_00416068");
s32 ScriptCheckCharFlag23(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    UpdateCompareFlag(script, (ped->m_nPedFlags0 & 0x800000ULL) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416068);
#endif

#ifdef NON_MATCHING
s32 ScriptSetCharAccuracy(u8* script) __asm__("FUN_00416140");
s32 ScriptSetCharAccuracy(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    f32 scaledValue = (f32)(u8)PARAM_I(1) * 1.25f;
    if (scaledValue >= 100.0f) {
        scaledValue = 100.0f;
    }
    ped[0x78E] = (u8)(s32)scaledValue;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416140);
#endif

#ifdef NON_MATCHING
s32 ScriptIsCharModel(u8* script) __asm__("FUN_004161c8");
s32 ScriptIsCharModel(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    UpdateCompareFlag(script, ped->m_nModelIndex == PARAM_I(1));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004161c8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharIsRunning(u8* script) __asm__("FUN_004162a8");
s32 ScriptCmd_SetCharIsRunning(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bIsRunning = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_004162a8(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1C8) |= 0x4000ULL;
    } else {
        *(u64*)(ped + 0x1C8) &= ~0x4000ULL;
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 CommandIsCharDamagedByWeapon(u8* script) __asm__("FUN_00416328");
s32 CommandIsCharDamagedByWeapon(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    bool damaged = false;
    if (ped != NULL) {
        s32 weaponType = PARAM_I(1);
        if (static_cast<u32>(weaponType - 0x31) < 2) {
            damaged = CheckMissionZonePair(script, static_cast<u8>(ped->m_nLastWeaponDamaged)) != 0;
        } else {
            damaged = (ped->m_nLastWeaponDamaged == weaponType);
        }
    }
    UpdateCompareFlag(script, damaged);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416328);
#endif

#ifdef NON_MATCHING
s32 CommandIsCharInPlayersGroup(u8* script) __asm__("FUN_00416438");
s32 CommandIsCharInPlayersGroup(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* leader = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    bool inGroup = false;
    if (ped->m_leader == leader && (ped->m_nPedFlags & 0x2000000ULL) == 0) {
        inGroup = true;
    }
    UpdateCompareFlag(script, inGroup);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416438);
#endif

s32 FUN_00416548(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    CPed_InflictDamage(1000.0f, ped, 0, 0x1E, 6, 0, 0);
    return 0;
}

#ifdef NON_MATCHING
s32 CommandSetCharPedFlag27(u8* script) __asm__("FUN_004165b0");
s32 CommandSetCharPedFlag27(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags0 &= ~0x8000000ULL;
    } else {
        ped->m_nPedFlags0 |= 0x8000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004165b0);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharEntityFlags(u8* script) __asm__("FUN_00416630");
s32 CommandSetCharEntityFlags(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nFlags = (ped->m_nFlags & ~0x80000ULL) | 0x8000000000000ULL;
    } else {
        ped->m_nFlags = (ped->m_nFlags & ~0x8000000000000ULL) | 0x80000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416630);
#endif

#ifdef NON_MATCHING
s32 CommandMarkCharAsNoLongerNeeded(u8* script) __asm__("FUN_004166e0");
s32 CommandMarkCharAsNoLongerNeeded(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL) {
        if (IsPedPlayer(ped) == 0 && ped->CharCreatedBy == 2) {
            if (IsPedInVehicle(ped) == 0 || ped->m_pMyVehicle == NULL) {
                CPed_SetCharCreatedBy(ped, 1);
                ped->m_nPedFlags0 = (ped->m_nPedFlags0 & ~0x1000000000000ULL) | 0x40000ULL;
                FUN_00181ed8(ped);
                ped->m_nPedFlags0 |= 0x8000000000000000ULL;
                CWorld_RemoveReferencesToDeletedObject(ped);
            } else {
                RemoveThisPed(ped);
            }
        }
        if (IsPedPlayer(ped) == 0 && script[0x20A] != 0) {
            CMissionCleanup_RemoveEntityFromList(CTheScripts_MissionCleanUp, PARAM_I(0), 2, script, 0);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004166e0);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharKindaStayInSamePlace(u8* script) __asm__("FUN_00416820");
s32 CommandSetCharKindaStayInSamePlace(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags0 &= ~0x20000000000ULL;
    } else {
        ped->m_nPedFlags0 |= 0x20000000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416820);
#endif

#ifdef NON_MATCHING
s32 ScriptCommand_UndressAndDressChar(u8* script) __asm__("FUN_004168c0");
s32 ScriptCommand_UndressAndDressChar(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));

    CollectParameters(script, 1);
    s32 strOffset = PARAM_I(0);
    u8* text = strOffset != 0 ? reinterpret_cast<u8*>(CTheScripts_ScriptSpace + strOffset) : NULL;

    for (u8 i = 0; text[i] != 0; i++) {
        if (static_cast<u8>(text[i] - 'A') < 26) {
            text[i] += 0x20;
        }
    }

    Undress(ped);
    CTimer_Stop();
    CStreaming_LoadAllRequestedModels(0);
    CTimer_Update();
    ResetModelAndState(ped);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004168c0);
#endif

#ifdef NON_MATCHING
s32 ScriptCommand_AddArmourToChar(u8* script) __asm__("FUN_004169c0");
s32 ScriptCommand_AddArmourToChar(u8* script) {
    struct PedArmourView {
        u8 pad00[0x4E8];
        f32 armour;
    };
    struct PlayerInfoMaxArmourView {
        u8 pad00[0x175];
        u8 maxArmour;
    };

    CollectParameters(script, 2);
    PedArmourView* ped = reinterpret_cast<PedArmourView*>(GetPed(PARAM_I(0)));
    f32 newArmour = ped->armour + static_cast<f32>(PARAM_I(1));
    f32 maxArmour = 100.0f;

    if (IsPedPlayer(reinterpret_cast<u8*>(ped)) != 0) {
        PlayerInfoMaxArmourView* info =
            reinterpret_cast<PlayerInfoMaxArmourView*>(CPlayerPed_GetPlayerInfoForThisPlayerPed(reinterpret_cast<u8*>(ped)));
        maxArmour = static_cast<f32>(info->maxArmour);
    }

    if (newArmour > maxArmour) {
        newArmour = maxArmour;
    }
    if (newArmour < 0.0f) {
        newArmour = 0.0f;
    }
    ped->armour = newArmour;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004169c0);
#endif

#ifdef NON_MATCHING
s32 ScriptCommand_SetCharCoordinates(u8* script) __asm__("FUN_00416a80");
s32 ScriptCommand_SetCharCoordinates(u8* script) {
    struct VehicleView {
        u8 pad00[0x48];
        u64 entityFlags;        // 0x48
        u8 pad50[0x0C];
        void** vtable;          // 0x5C
        u8 pad60[0x10];
        f32 turnSpeed[4];       // 0x70
        u8 pad80[0x197];
        u8 field217;            // 0x217
        u8 pad218[0x1C];
        u8 doorDamageMask;      // 0x234
        u8 isBigVehicle;        // 0x235
        u8 pad236[0x2A];
        u64 vehicleFlags;       // 0x260
        u8 pad268[0xEC];
        s32 vehicleType;        // 0x354
        u8 pad358[0x2C];
        u8* driver;             // 0x384
    };
    struct PedView {
        u8 pad00[0x48];
        u64 entityFlags;        // 0x48
        s32 rwObject;           // 0x50
        u8 pad54[0x08];
        void** vtable;          // 0x5C
        u8 pad60[0x168];
        u64 pedFlags0;          // 0x1C8
        u8 pad1D0[0x138];
        s32 field308;           // 0x308
        u8 pad30C[0x174];
        VehicleView* vehicle;   // 0x480
        u8 pad484[0x440];
        s32 carState;           // 0x8C4
        u8 pad8C8[0x2A];
        u16 targetDoor;         // 0x8F2
    };
    struct TaskView {
        u8 pad00[0x24];
        f32 timer;              // 0x24
    };

    enum {
        DOOR_NONE = 0,
        DOOR_BACK_RIGHT = 8,
        DOOR_BACK_LEFT = 9,
        DOOR_FRONT_LEFT = 10,
        DOOR_FRONT_RIGHT = 11,
        DOOR_BIKE_ALT = 0x14,
        VEHICLE_TYPE_BIKE = 6,
    };

    CollectParameters(script, 4);
    u8* pedRaw = GetPed(PARAM_I(0));
    PedView* ped = reinterpret_cast<PedView*>(pedRaw);
    f32 posX = PARAM_F(1);
    f32 posY = PARAM_F(2);
    f32 posZ = PARAM_F(3);

    if (posZ == -100.0f || posZ <= -250.0f) {
        posZ = CWorld_FindGroundZForCoord(posX, posY);
    }

    if (IsPedInVehicle(pedRaw) != 0 && ped->vehicle != NULL) {
        VehicleView* veh = ped->vehicle;
        if (veh->vehicleFlags & 0x2000000000000ULL) {
            ped->pedFlags0 |= 0x80000ULL;
        }
        if (veh->driver == pedRaw) {
            RemoveDriver(veh);
            veh->entityFlags = (veh->entityFlags & ~0x1F0ULL) | 0x40ULL;
            veh->vehicleFlags &= ~0x100000000000ULL;
            veh->field217 = 0;
            reinterpret_cast<CPhysical*>(veh)->SetFrictionMoveSpeed(0.0f, 0.0f, -0.00001f);
            veh->turnSpeed[0] = 0.0f;
            veh->turnSpeed[1] = 0.0f;
            veh->turnSpeed[2] = 0.0f;
        } else {
            CVehicle_RemovePassenger(veh, pedRaw);
        }

        u16 door = ped->targetDoor;
        if (door != DOOR_NONE) {
            s32 doorId = 2;
            if (door == DOOR_BACK_LEFT) {
                doorId = 5;
            } else if (door == DOOR_FRONT_LEFT) {
                doorId = 2;
            } else if (door == DOOR_FRONT_RIGHT) {
                doorId = 4;
            } else if (door == DOOR_BACK_RIGHT) {
                doorId = 3;
            }

            bool doDamage = (ped->carState == 0x3F || ped->carState == 0x3C);
            if (!doDamage) {
                typedef s32 (*IsDoorMissingFn)(void*, s32);
                if (((IsDoorMissingFn)veh->vtable[38])(veh, doorId) == 0) {
                    doDamage = true;
                }
            }

            if (doDamage) {
                u8 mask = 0;
                if (veh->vehicleType == VEHICLE_TYPE_BIKE) {
                    s16 signedDoor = static_cast<s16>(ped->targetDoor);
                    if (signedDoor == DOOR_FRONT_LEFT || signedDoor == DOOR_BACK_RIGHT || signedDoor == DOOR_BIKE_ALT) {
                        mask = 5;
                    } else if (signedDoor == DOOR_FRONT_RIGHT || signedDoor == DOOR_BACK_LEFT) {
                        mask = 10;
                    }
                } else {
                    if (door == DOOR_BACK_LEFT) {
                        mask = 8;
                    } else if (door == DOOR_FRONT_LEFT) {
                        mask = veh->isBigVehicle != 0 ? 1 : 3;
                    } else if (door == DOOR_FRONT_RIGHT) {
                        mask = veh->isBigVehicle != 0 ? 2 : 3;
                    } else if (door == DOOR_BACK_RIGHT) {
                        mask = 4;
                    }
                }
                veh->doorDamageMask &= ~mask;
                typedef void (*OpenDoorFn)(s32, void*, s16, s32);
                ((OpenDoorFn)veh->vtable[35])(0, veh, static_cast<s16>(ped->targetDoor), 0xAD);
            }
        }
    }

    StopDrivingAnims(pedRaw, 1);
    SetInVehicle(pedRaw, 0);
    SetPedState(pedRaw, 1);
    CPed_SetLastPedState(pedRaw, 0);
    CPed_SetMyVehicle(pedRaw, NULL);
    ped->entityFlags = (ped->entityFlags & ~0x200ULL) | 0x200ULL;

    f32 zeroVel[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    SetFrictionMoveSpeed(pedRaw, zeroVel);
    ReplaceWeaponWhenExitingVehicle(pedRaw);

    TaskView* task = reinterpret_cast<TaskView*>(CPed_GetVehicleAnim(pedRaw));
    if (task != NULL) {
        task->timer = -1000.0f;
    }

    CPed_SetVehicleAnim(pedRaw, 0);
    CPed_RestartNonPartialAnims(pedRaw);
    SetMoveState(pedRaw, 0);

    if (gAnimManager == 0) {
        CAnimManager_Alloc();
    }
    CAnimManager_BlendAnimation(1000.0f, gAnimManager, ped->rwObject, ped->field308, 6);

    f32 baseOffset = GetDistanceFromCentreOfMassToBaseOfModel(pedRaw);
    f32 targetPos[4] = { posX, posY, posZ + baseOffset, 0.0f };
    typedef void (*TeleportFn)(void*, f32*);
    ((TeleportFn)ped->vtable[15])(pedRaw, targetPos);
    CTheScripts_ClearSpaceForMissionEntity(targetPos, pedRaw, script);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416a80);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ComparePeds(u8* script) __asm__("FUN_00416f08");
s32 ScriptCmd_ComparePeds(u8* script) {
    CollectParameters(script, 2);
    u8* ped1 = GetPed(PARAM_I(0));
    u8* ped2 = GetPed(PARAM_I(1));
    UpdateCompareFlag(script, CPed_OurPedCanSeeThisOne(ped1, ped2, 1) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00416f08);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_WarpCharIntoCar(u8* script) __asm__("FUN_00417008");
s32 ScriptCmd_WarpCharIntoCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    void* vehicle = GetVehicle(PARAM_I(1));
    SetPedObjectiveWithTarget(ped, 0x12, vehicle);
    WarpPedIntoCar(ped, vehicle);
    CPed_RestorePreviousObjective(ped);
    return 0;
}
#else
s32 FUN_00417008(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    u8* veh = GetVehicle(PARAM_I(1));
    SetPedObjectiveWithTarget(ped, 0x12, veh);
    WarpPedIntoCar(ped, veh);
    CPed_RestorePreviousObjective(ped);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GiveWeaponToChar(u8* script) __asm__("FUN_00417098");
s32 ScriptCmd_GiveWeaponToChar(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 weaponType = PARAM_I(1);
    s32 ammo = PARAM_I(2);
    if (ped != NULL) {
        if (ammo < 0) {
            CPed_SetWaitState(ped, weaponType, NULL, 0, 0);
        } else {
            CPed_SetWaitState(ped, weaponType, &ammo, 0, 0);
        }
    }
    return 0;
}
#else
s32 FUN_00417098(u8* script) {
    CollectParameters(script, 3);
    u8* ped = GetPed(PARAM_I(0));
    s32 ammo = PARAM_I(2);
    if (ped != NULL) {
        if (ammo < 0) {
            CPed_SetWaitState(ped, PARAM_I(1), NULL, 0, 0);
        } else {
            CPed_SetWaitState(ped, PARAM_I(1), &ammo, 0, 0);
        }
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
struct CZoneInfoScriptView {
    u8 m_pad00[0x46];        // 0x00..0x45
    u16 m_nPedGroup;         // 0x46
    u8 m_pad48[0x08];        // 0x48..0x4F
};

struct CPedModelInfoScriptView {
    u8 m_pad00[0x24];        // 0x00..0x23
    void** m_vtable;         // 0x24
    u8 m_pad28[0x0C];        // 0x28..0x33
    s32 m_nPedType;          // 0x34
    u8 m_pad38[0x0F];        // 0x38..0x46
    u8 m_nVariationCount1;   // 0x47
    u8 m_nVariationCount2;   // 0x48

    inline bool IsLoaded() {
        typedef s32 (*IsLoadedFn)(CPedModelInfoScriptView*);
        return ((IsLoadedFn)m_vtable[7])(this) != 0;
    }
};

static inline CPedModelInfoScriptView* GetPedModelInfo(s32 modelId) {
    if (static_cast<u32>(modelId) >= static_cast<u32>(ms_numModelInfos)) {
        return NULL;
    }
    CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
    return modelInfoPtrs[modelId];
}

s32 ScriptCmd_CreateRandomChar(u8* script) __asm__("FUN_00417130");
s32 ScriptCmd_CreateRandomChar(u8* script) {
    CollectParameters(script, 3);
    CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
    f32 playerPos[4];
    CPlayerInfo_GetPos(playerPos, gPlayers + static_cast<u32>(PlayerInFocus) * 100);
    CZoneInfoScriptView zoneData;
    CTheZones_GetZoneInfoForTimeOfDay(TheZones, playerPos, &zoneData);
    s32 pedType = PEDTYPE_COP;
    s32 modelId;
    u16 tries = 0;
    do {
        modelId = CPopulation_ChooseCivilianOccupation(zoneData.m_nPedGroup);
        CPedModelInfoScriptView* modelInfo = GetPedModelInfo(modelId);
        if (modelInfo->IsLoaded()) {
            pedType = modelInfo->m_nPedType;
        }
        tries++;
    } while (static_cast<u32>(pedType - PEDTYPE_CIVMALE) > 1 && tries < 5);
    CPedModelInfoScriptView* finalModelInfo = GetPedModelInfo(modelId);
    if (!finalModelInfo->IsLoaded()) {
        modelId = 0x0E;
        pedType = GetPedModelInfo(modelId)->m_nPedType;
    }
    CPed* ped = reinterpret_cast<CPed*>(InitSpecialEntity(AllocFromPool(0x960), modelId, pedType));
    if (ped == NULL) {
        PARAM_I(0) = -1;
        StoreParameters(script, 1);
        return 0;
    }
    CPed_SetCharCreatedBy(ped, CPed::MISSION_CHAR);
    ped->m_nPedFlags0 &= ~0x0200000000040000ULL;
    ped->m_nPedFlags &= ~0x0000000010000000ULL;
    f32 pos[4];
    pos[0] = PARAM_F(0);
    pos[1] = PARAM_F(1);
    pos[2] = PARAM_F(2);
    if (pos[2] == -100.0f || pos[2] <= -250.0f) {
        pos[2] = CWorld_FindGroundZForCoord(pos[0], pos[1]);
    }
    pos[2] += 1.0f;
    ResetPedRotationAndSetPos(reinterpret_cast<u8*>(ped), pos[0], pos[1], pos[2]);
    CTheScripts_ClearSpaceForMissionEntity(pos, ped, script);
    ped->m_nZoneLevel = CTheZones_GetLevelFromPosition(TheZones, pos);
    if (runningScript->m_bIsMission != 0) {
        ped->m_nFlags |= 0x80000000000ULL;
    }
    CWorld_Add(ped);
    FUN_00412088(ped);
    PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, ped);
    StoreParameters(script, 1);
    if (runningScript->m_bIsMission != 0) {
        CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, PARAM_I(0), 2, script);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00417130);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharCantBeDraggedOut(u8* script) __asm__("FUN_004175e8");
s32 ScriptCmd_SetCharCantBeDraggedOut(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->bDontDragMeOutCar = 1;
    } else {
        ped->bDontDragMeOutCar = 0;
    }
    return 0;
}
#else
s32 FUN_004175e8(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1C8) |= 0x4000000000000ULL;
    } else {
        *(u64*)(ped + 0x1C8) &= ~0x4000000000000ULL;
    }
    return 0;
}
__asm__(".balign 8\n");
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_IsCharNotUsingSpecialWeapon(u8* script) __asm__("FUN_00417680");
s32 ScriptCmd_IsCharNotUsingSpecialWeapon(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    s32 pedType = ped->m_nPedType;
    UpdateCompareFlag(script, pedType != PEDTYPE_PROSTITUTE && pedType != PEDTYPE_CIVFEMALE);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00417680);
#endif

s32 FUN_00417768(u8* script) {
    CollectParameters(script, 1);
    FUN_003ab740((s16)PARAM_I(0));
    return 0;
}

#ifdef NON_MATCHING
s32 ScriptCmd_StoreCarCharIsInNoSave(u8* script) __asm__("FUN_004177a8");
s32 ScriptCmd_StoreCarCharIsInNoSave(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    CVehicle* vehicle = NULL;
    if (IsPedInVehicle(ped) != 0) {
        vehicle = ped->m_pMyVehicle;
    }
    PARAM_I(0) = CPool_GetIndex(ms_pVehiclePool, vehicle);
    StoreParameters(script, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004177a8);
#endif

s32 FUN_00417848(u8* script) {
    CollectParameters(script, 1);
    D_00487FF8 = PARAM_F(0);
    return 0;
}

s32 FUN_00417888(u8* script) {
    CollectParameters(script, 1);
    CPopulation_m_AllRandomPedsThisType = PARAM_I(0);
    return 0;
}

#ifdef NON_MATCHING
s32 FUN_004178c8(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    UpdateCompareFlag(script, IsPedInControl(ped) != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004178c8);
#endif

s32 FUN_00417998(u8* script) {
    CollectParameters(script, 2);
    *(u32*)(*(s32*)(PARAM_I(0) * 4 + CPedType_ms_apPedType) + 4) |= PARAM_U(1);
    return 0;
}

s32 FUN_00417a00(u8* script) {
    CollectParameters(script, 2);
    *(u32*)(*(s32*)(PARAM_I(0) * 4 + CPedType_ms_apPedType) + 4) &= ~PARAM_U(1);
    return 0;
}

s32 FUN_00417a70(u8* script) {
    CollectParameters(script, 1);
    *(u32*)(*(s32*)(PARAM_I(0) * 4 + CPedType_ms_apPedType) + 4) = 0;
    return 0;
}

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharsToChat(u8* script) __asm__("FUN_00417ac0");
s32 ScriptCmd_SetCharsToChat(u8* script) {
    CollectParameters(script, 3);
    CPed* ped1 = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* ped2 = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    ped1->SetChat(ped2, PARAM_U(2));
    ped2->SetChat(ped1, PARAM_U(2));
    return 0;
}
#else
s32 FUN_00417ac0(u8* script) {
    CollectParameters(script, 3);
    u8* ped1 = GetPed(PARAM_I(0));
    u8* ped2 = GetPed(PARAM_I(1));
    FUN_0020aab0(ped1, ped2, PARAM_I(2));
    FUN_0020aab0(ped2, ped1, PARAM_I(2));
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharMoney(u8* script) __asm__("FUN_00417b50");
s32 ScriptCmd_SetCharMoney(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nPedMoney = static_cast<u16>(PARAM_I(1));
    ped->bMoneyHasBeenSet = 1;
    return 0;
}
#else
s32 FUN_00417b50(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(s16*)(ped + 0x77E) = (s16)PARAM_I(1);
    *(u64*)(ped + 0x1D0) |= 0x400000ULL;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SetCharUsePedNodeSeek(u8* script) __asm__("FUN_00417bc0");
s32 SetCharUsePedNodeSeek(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->bUsePedNodeSeek = 0;
        ped->m_pathFind.m_nUnk19 = 0x1E;
        ped->m_pathFind.m_nUnk18 = 0x0F;
    } else {
        ClearNextPathNode(ped);
        ped->bUsePedNodeSeek = 1;
        ped->m_pathFind.m_nUnk19 = 0x0F;
        ped->m_pathFind.m_nUnk18 = 2;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00417bc0);
#endif

#ifdef NON_MATCHING
s32 SetCharAvoidanceUpdateEnabled(u8* script) __asm__("FUN_00417c68");
s32 SetCharAvoidanceUpdateEnabled(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bAvoidanceUpdateEnabled = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_00417c68(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1C8) |= 0x80000000ULL;
    } else {
        *(u64*)(ped + 0x1C8) &= ~0x80000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SetCharPathAvoidanceEnabled(u8* script) __asm__("FUN_00417cf0");
s32 SetCharPathAvoidanceEnabled(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bPathAvoidanceEnabled = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_00417cf0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1C8) |= 0x100000000ULL;
    } else {
        *(u64*)(ped + 0x1C8) &= ~0x100000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SetCharAvoidance(u8* script) __asm__("FUN_00417d78");
s32 SetCharAvoidance(u8* script) {
    CollectParameters(script, 4);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->bUsePedNodeSeek = 0;
        ped->m_pathFind.m_nUnk19 = 0x1E;
        ped->m_pathFind.m_nUnk18 = 0x0F;
    } else {
        ClearNextPathNode(ped);
        ped->bUsePedNodeSeek = 1;
        ped->m_pathFind.m_nUnk19 = 0x0F;
        ped->m_pathFind.m_nUnk18 = 2;
    }
    ped->bPathAvoidanceEnabled = (PARAM_I(2) != 0);
    ped->bAvoidanceUpdateEnabled = (PARAM_I(3) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00417d78);
#endif

#ifdef NON_MATCHING
s32 SetCharAvoidanceVisionEnabled(u8* script) __asm__("FUN_00417ea0");
s32 SetCharAvoidanceVisionEnabled(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bAvoidanceVisionEnabled = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_00417ea0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1C8) |= 0x200000000ULL;
    } else {
        *(u64*)(ped + 0x1C8) &= ~0x200000000ULL;
    }
    return 0;
}
#endif

s32 FUN_00417f28(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) == 0xF) {
        CPed_Say(ped, 0x92);
    }
    return 0;
}
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 SetAreaBoundsCommand(u8* script) __asm__("FUN_00417f98");
s32 SetAreaBoundsCommand(u8* script) {
    CollectParameters(script, 6);
    f32 x1 = PARAM_F(0);
    f32 y1 = PARAM_F(1);
    f32 z1 = PARAM_F(2);
    f32 x2 = PARAM_F(3);
    f32 y2 = PARAM_F(4);
    f32 z2 = PARAM_F(5);
    f32 minX = x2 < x1 ? x2 : x1;
    f32 maxX = x2 < x1 ? x1 : x2;
    f32 minY = y2 < y1 ? y2 : y1;
    f32 maxY = y2 < y1 ? y1 : y2;
    f32 minZ = z2 < z1 ? z2 : z1;
    f32 maxZ = z2 < z1 ? z1 : z2;
    CWorld_ClearPedsFromArea(minX, minY, minZ, maxX, maxY, maxZ);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00417f98);
#endif

#ifdef NON_MATCHING
s32 Script_WarpCharIntoCarAsPassenger(u8* script) __asm__("FUN_00418040");
s32 Script_WarpCharIntoCarAsPassenger(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    u8* vehicle = GetVehicle(PARAM_I(1));
    if (PARAM_I(2) < 0) {
        WarpPedIntoCarAsPassenger(ped, vehicle);
    } else {
        WarpPedIntoCarAsPassenger(ped, vehicle);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418040);
#endif

#ifdef NON_MATCHING
s32 Script_GetCharInCarPassengerSeat(u8* script) __asm__("FUN_004180c8");
s32 Script_GetCharInCarPassengerSeat(u8* script) {
    CollectParameters(script, 2);
    u8* vehicle = GetVehicle(PARAM_I(0));
    void* passenger = CVehicle_GetPassenger(vehicle, PARAM_I(1));
    if (passenger == NULL) {
        PARAM_I(0) = -1;
    } else {
        passenger = CVehicle_GetPassenger(vehicle, PARAM_I(1));
        PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, passenger);
    }
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004180c8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharIsChrisCriminal(u8* script) __asm__("FUN_00418180");
s32 ScriptCmd_SetCharIsChrisCriminal(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bChrisCriminal = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_00418180(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x80ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x80ULL;
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 Script_SetPedFlag200(u8* script) __asm__("FUN_00418200");
s32 Script_SetPedFlag200(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags |= 0x200ULL;
    } else {
        ped->m_nPedFlags &= ~0x200ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418200);
#endif

#ifdef NON_MATCHING
s32 ProcessCommandIsCharInCar(u8* script) __asm__("FUN_00418280");
s32 ProcessCommandIsCharInCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    CVehicle* vehicle = (CVehicle*)GetVehicle(PARAM_I(1));
    bool inCar = false;
    if (ped->m_nPedState == CPed::PED_DRIVING && ped->m_objective != 0x10) {
        inCar = (ped->m_pMyVehicle == vehicle);
    }
    UpdateCompareFlag(script, inCar);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418280);
#endif

#ifdef NON_MATCHING
s32 ProcessCommandIsCharInAnyCar(u8* script) __asm__("FUN_00418398");
s32 ProcessCommandIsCharInAnyCar(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    bool inAnyCar = false;
    if (ped->m_nPedState == CPed::PED_DRIVING) {
        inAnyCar = (ped->m_objective != 0x10);
    }
    UpdateCompareFlag(script, inAnyCar);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418398);
#endif

#ifdef NON_MATCHING
s32 ProcessCommandIsCharOnFoot(u8* script) __asm__("FUN_00418480");
s32 ProcessCommandIsCharOnFoot(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    bool onFoot = false;
    if (ped->IsInVehicle() == 0) {
        s32 objective = ped->m_objective;
        onFoot = (objective != 0x11 && objective != 0x12);
    }
    UpdateCompareFlag(script, onFoot);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418480);
#endif

#ifdef NON_MATCHING
extern "C" s32 ProcessCommandIsCharPointingGunAtChar(u8* script) __asm__("FUN_00418578");
s32 ProcessCommandIsCharPointingGunAtChar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    CPed* targetPed = (CPed*)GetPed(PARAM_I(1));
    CEntity* target = ped->m_pPointGunAt;
    bool pointingAt = false;
    if (target != NULL && target->IsPed()) {
        pointingAt = (target == targetPed);
    }
    UpdateCompareFlag(script, pointingAt);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418578);
#endif

#ifdef NON_MATCHING
extern "C" s32 ProcessCommandIsCharPointingGunAtObject(u8* script) __asm__("FUN_00418698");
s32 ProcessCommandIsCharPointingGunAtObject(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    CEntity* obj = (CEntity*)GetObject(PARAM_I(1));
    CEntity* target = ped->m_pPointGunAt;
    bool pointingAt = false;
    if (target != NULL && target->IsObject()) {
        pointingAt = (target == obj);
    }
    UpdateCompareFlag(script, pointingAt);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418698);
#endif

#ifdef NON_MATCHING
extern "C" s32 ProcessCommandAttachCharToCar(u8* script) __asm__("FUN_004187b8");
s32 ProcessCommandAttachCharToCar(u8* script) {
    CollectParameters(script, 8);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    CEntity* veh = (CEntity*)GetVehicle(PARAM_I(1));
    f32 offset[4] = { PARAM_F(2), PARAM_F(3), PARAM_F(4), 0.0f };
    AttachPedToEntity(PARAM_F(6) * 0.017453294f, ped, veh, offset, PARAM_I(5), PARAM_I(7));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004187b8);
#endif

#ifdef NON_MATCHING
s32 ProcessCommandDetachCharFromCar(u8* script) __asm__("FUN_00418860");
s32 ProcessCommandDetachCharFromCar(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL && ped->m_attachedTo != NULL) {
        ped->DettachPedFromEntity();
        ped->bIsAimingGun = 0;
        if (ped->IsPedPlayer() != 0) {
            ped->m_fMaxVerticalCamAngle = 0.0f;
            ped->m_fMinVerticalCamAngle = 0.0f;
        }
    }
    return 0;
}
#else
s32 FUN_00418860(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL && *(s32*)(ped + 0x858) != 0) {
        FUN_00213d98(ped);
        *(u64*)(ped + 0x1C8) &= ~0x100ULL;
        if (IsPedPlayer(ped) != 0) {
            *(u32*)(ped + 0xCB4) = 0;
            *(u32*)(ped + 0xCB0) = 0;
        }
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 Script_SetCharHeading(u8* script) __asm__("FUN_004188f0");
s32 Script_SetCharHeading(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL && *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x858) != 0 &&
        IsPedPlayer(ped) != 0) {
        const f32 headingRad = PARAM_F(1) * 0.017453294f;
        *reinterpret_cast<f32*>(reinterpret_cast<u8*>(ped) + 0xCB0) = headingRad;
        *reinterpret_cast<f32*>(reinterpret_cast<u8*>(ped) + 0xCB4) = headingRad;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004188f0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ClearCharLastWeaponDamage(u8* script) __asm__("FUN_00418990");
s32 ScriptCmd_ClearCharLastWeaponDamage(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL) {
        ped->m_nLastWeaponDamaged = -1;
    }
    return 0;
}
#else
s32 FUN_00418990(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL) {
        *(s8*)(ped + 0x5B) = -1;
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 Script_GetRandomCopInArea(u8* script) __asm__("FUN_004189e8");
s32 Script_GetRandomCopInArea(u8* script) {
    CollectParameters(script, 9);
    s32 foundHandle = -1;
    f32 playerPos[4];
    FindPlayerCoors(playerPos);
    const s32 poolSize = ms_pPedPool[2];
    for (s32 slot = poolSize - 1; slot >= 0 && foundHandle == -1; slot--) {
        u8* pedBytes = NULL;
        if (slot < ms_pPedPool[2] && !(*reinterpret_cast<u8*>(ms_pPedPool[1] + slot) & 0x80)) {
            pedBytes = reinterpret_cast<u8*>(ms_pPedPool[0] + slot * 0xD20);
        }
        if (pedBytes != NULL && CPool_GetPedIndex(ms_pPedPool, pedBytes) != D_004CD3E0 &&
            *reinterpret_cast<s32*>(pedBytes + 0x550) == PEDTYPE_COP &&
            ThisIsAValidRandomCop(script, *reinterpret_cast<s16*>(pedBytes + 0x56), PARAM_F(4), PARAM_F(5),
                         PARAM_F(6), PARAM_F(7), PARAM_F(8)) != 0 &&
            *reinterpret_cast<s32*>(pedBytes + 0x8F4) == CPed::RANDOM_CHAR) {
            const s32 pedState = *reinterpret_cast<s32*>(pedBytes + 0x8C4);
            if (IsPedInControl(pedBytes) != 0 || pedState == CPed::PED_DRIVING || pedState == 0x29) {
                CPed* ped = reinterpret_cast<CPed*>(pedBytes);
                if ((*reinterpret_cast<u64*>(pedBytes + 0x48) & 0x100000000ULL) == 0 &&
                    *reinterpret_cast<s64*>(&ped->m_nPedFlags0) >= 0 &&
                    (ped->m_nPedFlags0 & 0x2000000000000ULL) == 0 &&
                    *reinterpret_cast<s32*>(pedBytes + 0x2A4) == 0 &&
                    FUN_003a61b0(PARAM_F(0), PARAM_F(1), PARAM_F(2), PARAM_F(3), pedBytes) != 0 &&
                    ped->m_matrix.pos.z >= playerPos[2] - 10.0f &&
                    ped->m_matrix.pos.z <= playerPos[2] + 10.0f) {
                    foundHandle = CPool_GetPedIndex(ms_pPedPool, pedBytes);
                    D_004CD3E0 = foundHandle;
                    CPed_SetCharCreatedBy(pedBytes, CPed::MISSION_CHAR);
                    ped->m_nPedFlags0 &= ~0x40000ULL;
                    if (script[0x20A] != 0) {
                        CMissionCleanup_AddEntityToList(reinterpret_cast<s32>(CTheScripts_MissionCleanUp), foundHandle, 2, script);
                    }
                }
            }
        }
    }
    PARAM_I(0) = foundHandle;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004189e8);
#endif

#ifdef NON_MATCHING
s32 Script_GetNumberOfFollowers(u8* script) __asm__("FUN_00418c88");
s32 Script_GetNumberOfFollowers(u8* script) {
    CollectParameters(script, 1);
    CPed* leader = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    u32 followerCount = 0;
    for (s32 slot = ms_pPedPool[2] - 1; slot >= 0; slot--) {
        u8* pedBytes = NULL;
        if (slot < ms_pPedPool[2] && !(*reinterpret_cast<u8*>(ms_pPedPool[1] + slot) & 0x80)) {
            pedBytes = reinterpret_cast<u8*>(ms_pPedPool[0] + slot * 0xD20);
        }
        if (pedBytes != NULL && *reinterpret_cast<CPed**>(pedBytes + 0x2A4) == leader) {
            followerCount = (followerCount + 1) & 0xFF;
        }
    }
    PARAM_U(0) = followerCount;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418c88);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetCurrentCharWeapon(u8* script) __asm__("FUN_00418d80");
s32 ScriptCmd_GetCurrentCharWeapon(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    PARAM_I(0) = ped->GetWeapon()->m_eWeaponType;
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_00418d80(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    PARAM_I(0) = *(s32*)(ped + (s8)ped[0x789] * 0x1C + 0x578);
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_IsCharInAnyCarState2(u8* script) __asm__("FUN_00418e08");
s32 ProcessCommand_IsCharInAnyCarState2(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    bool result = false;
    if (IsPedInVehicle(ped) != 0) {
        CVehicle* vehicle = ped->m_pMyVehicle;
        if (vehicle != NULL) {
            result = (GetVehicleAppearance(vehicle) == 2);
        }
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418e08);
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_HasCharKilledModelInList(u8* script) __asm__("FUN_00418f10");
s32 ProcessCommand_HasCharKilledModelInList(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 model = PARAM_I(1);
    bool result = false;
    for (u32 i = 0; i < ped->m_nNumNearPeds; i++) {
        CPed* target = ped->m_apNearPeds[i];
        if (target->m_fHealth <= 0.0f && target->m_nPedType == model) {
            if (CPed_OurPedCanSeeThisOne(ped, target, 0) != 0) {
                result = true;
            }
        }
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00418f10);
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_SetMinClampedShort(u8* script) __asm__("FUN_00419078");
s32 ProcessCommand_SetMinClampedShort(u8* script) {
    CollectParameters(script, 1);
    s16 value = (s16)PARAM_F(0);
    if (value < 1) {
        value = 1;
    }
    D_004883AE = value;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419078);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharCeaseAttackTimer(u8* script) __asm__("FUN_004190d8");
s32 ScriptCmd_SetCharCeaseAttackTimer(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_ceaseAttackTimer = PARAM_I(1);
    return 0;
}
#else
s32 FUN_004190d8(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(s32*)(ped + 0x6F0) = PARAM_I(1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 FUN_00419130(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    Audio_SetPedStatus(0x520D60, ped, PARAM_I(1) == 0 ? 1 : 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419130);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_RemoveAllCharWeapons(u8* script) __asm__("FUN_004191b8");
s32 ScriptCmd_RemoveAllCharWeapons(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped->IsPedPlayer() == 0) {
        ped->SetVehicleAnim(NULL);
        ped->RestartNonPartialAnims();
        RemoveRwObjectAnims(ped->m_pRwObject);
        ped->m_animGroup = 0;
        ped->AddAnimation(ped->m_pRwObject, 0, 6);
    }
    ped->ClearWeapons();
    ped->bIsAimingGun = 0;
    return 0;
}
#else
s32 FUN_004191b8(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (IsPedPlayer(ped) == 0) {
        CPed_SetVehicleAnim(ped, 0);
        CPed_RestartNonPartialAnims(ped);
        FUN_00178750(*(s32*)(ped + 0x50));
        *(s32*)(ped + 0x308) = 0;
        CPed_AddAnimation(ped, *(s32*)(ped + 0x50), 0, 6);
    }
    CPed_ClearWeapons(ped);
    *(u64*)(ped + 0x1C8) &= ~0x100ULL;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_RemoveCharWeaponInSlot(u8* script) __asm__("FUN_00419258");
s32 ScriptCmd_RemoveCharWeaponInSlot(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped->IsPedPlayer() == 0) {
        ped->SetVehicleAnim(NULL);
        ped->RestartNonPartialAnims();
        RemoveRwObjectAnims(ped->m_pRwObject);
        ped->m_animGroup = 0;
        ped->AddAnimation(ped->m_pRwObject, 0, 6);
    }
    CWeapon_Shutdown(&ped->m_Weapons[PARAM_I(1)]);
    return 0;
}
#else
s32 FUN_00419258(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (IsPedPlayer(ped) == 0) {
        CPed_SetVehicleAnim(ped, 0);
        CPed_RestartNonPartialAnims(ped);
        FUN_00178750(*(s32*)(ped + 0x50));
        *(s32*)(ped + 0x308) = 0;
        CPed_AddAnimation(ped, *(s32*)(ped + 0x50), 0, 6);
    }
    FUN_002c0ec0(ped + (PARAM_I(1) * 0x1C + 0x574));
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ProcessCommand_HasCharGotWeapon(u8* script) __asm__("FUN_00419308");
s32 ProcessCommand_HasCharGotWeapon(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 weaponType = PARAM_I(1);
    bool hasWeapon = false;
    for (u32 i = 0; i < 10; i++) {
        if (ped->m_Weapons[i].m_eWeaponType == weaponType) {
            hasWeapon = true;
            break;
        }
    }
    UpdateCompareFlag(script, hasWeapon);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419308);
#endif

#ifdef NON_MATCHING
s32 Script_GetCharCoordinates(u8* script) __asm__("FUN_00419428");
s32 Script_GetCharCoordinates(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    f32 x, y, z;
    CPed_CreateDeadPedPickupCoors(ped, &x, &y, &z);
    PARAM_F(0) = x;
    PARAM_F(1) = y;
    PARAM_F(2) = z;
    StoreParameters(script, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419428);
#endif

#ifdef NON_MATCHING
s32 Script_IsCharFlagSetE8(u8* script) __asm__("FUN_004194d0");
s32 Script_IsCharFlagSetE8(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    bool hasFlag = false;
    if (ped != NULL && (*reinterpret_cast<u64*>(ped + 0xE8) & 0x10000000000ULL) != 0) {
        hasFlag = true;
    }
    UpdateCompareFlag(script, hasFlag);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004194d0);
#endif

#ifdef NON_MATCHING
s32 Script_GetCharWeaponInSlot(u8* script) __asm__("FUN_004195b8");
s32 Script_GetCharWeaponInSlot(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    s32 slotIndex = PARAM_I(1);
    u8* weaponSlot = ped + slotIndex * 0x1C;
    PARAM_I(0) = *reinterpret_cast<s32*>(weaponSlot + 0x55C);
    PARAM_I(1) = *reinterpret_cast<s32*>(weaponSlot + 0x568);
    PARAM_I(2) = CPickups_ModelForWeapon();
    StoreParameters(script, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004195b8);
#endif

#ifdef NON_MATCHING
s32 ProcessGetOffsetFromCharInWorldCoords(u8* script) __asm__("FUN_00419660");
s32 ProcessGetOffsetFromCharInWorldCoords(u8* script) {
    CollectParameters(script, 4);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const f32 offsetX = PARAM_F(1);
    const f32 offsetY = PARAM_F(2);
    const f32 offsetZ = PARAM_F(3);
    const CMatrix& mat = ped->m_matrix;
    PARAM_F(0) = mat.right.x * offsetX + mat.up.x * offsetY + mat.at.x * offsetZ + mat.pos.x;
    PARAM_F(1) = mat.right.y * offsetX + mat.up.y * offsetY + mat.at.y * offsetZ + mat.pos.y;
    PARAM_F(2) = mat.right.z * offsetX + mat.up.z * offsetY + mat.at.z * offsetZ + mat.pos.z;
    StoreParameters(script, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419660);
#endif

#ifdef NON_MATCHING
s32 ProcessCheckAndClearCharFlag(u8* script) __asm__("FUN_004197d8");
s32 ProcessCheckAndClearCharFlag(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const u64 flagMask = 0x800000ULL;
    const bool isSet = (ped->m_nPedFlags & flagMask) != 0;
    if (isSet) {
        ped->m_nPedFlags &= ~flagMask;
    }
    UpdateCompareFlag(script, isSet);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004197d8);
#endif

#ifdef NON_MATCHING
s32 ProcessSetCharFlagAndReset(u8* script) __asm__("FUN_004198d0");
s32 ProcessSetCharFlagAndReset(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const u64 physFlagMask = 0x4000000000000000ULL;
    u64* physFlags = reinterpret_cast<u64*>(reinterpret_cast<u8*>(ped) + 0xE8);
    if (PARAM_I(1) == 0) {
        *physFlags &= ~physFlagMask;
        if (IsPosInCurrentZone(&ped->m_matrix.pos) == 0) {
            ped->m_bFlag52 = 0;
            typedef void (*PedResetFn)(CPed*);
            reinterpret_cast<PedResetFn*>(ped->m_vtable)[22](ped);
        }
    } else {
        *physFlags |= physFlagMask;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_004198d0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharDrownsInWater(u8* script) __asm__("FUN_004199b0");
s32 ScriptCmd_SetCharDrownsInWater(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->bDrownsInWater = 1;
    } else {
        ped->bDrownsInWater = 0;
    }
    return 0;
}
#else
s32 FUN_004199b0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x1000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x1000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetCharArmour(u8* script) __asm__("FUN_00419a30");
s32 ScriptCmd_GetCharArmour(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    PARAM_I(0) = static_cast<s32>(ped->m_fArmour);
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_00419a30(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    PARAM_I(0) = (s32)*(f32*)(ped + 0x4E8);
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptSetCharCrouch(u8* script) __asm__("FUN_00419aa8");
s32 ScriptSetCharCrouch(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        CPed_ClearDuck(ped, 1);
        ped->bCrouchWhenShooting = 0;
    } else {
        ped->bCrouchWhenShooting = 1;
        CPed_SetDuck(ped, PARAM_I(2), 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419aa8);
#endif

s32 FUN_00419b58(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    FUN_002fdea8(ped);
    return 0;
}

#ifdef NON_MATCHING
extern "C" s32 ScriptAttachCharToObject(u8* script) __asm__("FUN_00419ba8");
s32 ScriptAttachCharToObject(u8* script) {
    CollectParameters(script, 8);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CEntity* obj = reinterpret_cast<CEntity*>(GetObject(PARAM_I(1)));
    f32 offset[4] = { PARAM_F(2), PARAM_F(3), PARAM_F(4), 0.0f };
    f32 angleRad = PARAM_F(6) * 0.017453294f;
    AttachPedToEntity(angleRad, ped, obj, offset, static_cast<u16>(PARAM_I(5)), PARAM_I(7));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419ba8);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptSetCharPedFlag28(u8* script) __asm__("FUN_00419c50");
s32 ScriptSetCharPedFlag28(u8* script) {
    CollectParameters(script, 3);
    CPed* targetPed = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    CPlayerPed_GetPlayerInfoForThisPlayerPed(targetPed);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(2) == 0) {
        ped->m_nPedFlags &= ~0x10000000ULL;
    } else {
        ped->m_nPedFlags |= 0x10000000ULL;
        ped->m_fearFlags &= ~1U;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419c50);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptIsCharObjective38(u8* script) __asm__("FUN_00419d00");
s32 ScriptIsCharObjective38(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    UpdateCompareFlag(script, ped->m_objective == 0x26);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419d00);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptSetCharPedFlag1DE(u8* script) __asm__("FUN_00419dd0");
s32 ScriptSetCharPedFlag1DE(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    u16 bit = static_cast<u16>((1 << (PARAM_U(1) & 0x1F)) & 0xFF);
    if (PARAM_I(2) == 0) {
        ped->m_nPedFlags2Word1DE &= ~bit;
    } else {
        ped->m_nPedFlags2Word1DE |= bit;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419dd0);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptIsCharTargetCharOrCar(u8* script) __asm__("FUN_00419e58");
s32 ScriptIsCharTargetCharOrCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped1 = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* ped2 = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    bool result = false;
    if (ped1 != NULL && ped1->m_nField748 != 0) {
        void* target = reinterpret_cast<void*>(ped1->m_nField748);
        result = (target == ped2);
        if (IsPedInVehicle(ped2) != 0 && target == ped2->m_pMyVehicle) {
            result = true;
        }
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419e58);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptIsCharTargetCar(u8* script) __asm__("FUN_00419f98");
s32 ScriptIsCharTargetCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    void* vehicle = GetVehicle(PARAM_I(1));
    bool result = false;
    if (ped != NULL && ped->m_nField748 != 0) {
        result = (reinterpret_cast<void*>(ped->m_nField748) == vehicle);
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_00419f98);
#endif

#ifdef NON_MATCHING
extern "C" s32 ScriptIsCharInState44(u8* script) __asm__("FUN_0041a0a0");
s32 ScriptIsCharInState44(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    bool result = false;
    if (ped != NULL) {
        result = (ped->m_nPedState == 0x44);
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041a0a0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharStayInCarWhenJacked(u8* script) __asm__("FUN_0041a180");
s32 ScriptCmd_SetCharStayInCarWhenJacked(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->bStayInCarOnJack = 1;
    } else {
        ped->bStayInCarOnJack = 0;
    }
    return 0;
}
#else
s32 FUN_0041a180(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x80000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x80000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharAnsweringMobile(u8* script) __asm__("FUN_0041a208");
s32 ScriptCmd_SetCharAnsweringMobile(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->SetAnswerMobile();
    } else {
        ped->ClearAnswerMobile();
    }
    return 0;
}
#else
s32 FUN_0041a208(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        FUN_0020b0e0(ped);
    } else {
        FUN_0020b1c0(ped);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharInPlayersGroupCanFight(u8* script) __asm__("FUN_0041a280");
s32 ScriptCmd_SetCharInPlayersGroupCanFight(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bDontFight = (PARAM_I(1) == 0);
    return 0;
}
#else
s32 FUN_0041a280(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) &= ~0x100000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) |= 0x100000000ULL;
    }
    return 0;
}
#endif

s32 FUN_0041a308(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    ClearWaitState(ped);
    return 0;
}

#ifdef NON_MATCHING
extern "C" s32 ScriptIsCharOrCarNearCar(u8* script) __asm__("FUN_0041a358");
s32 ScriptIsCharOrCarNearCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    void* vehicle = GetVehicle(PARAM_I(1));
    void* entity = ped;
    if (IsPedInVehicle(ped) != 0 && ped->m_pMyVehicle != NULL) {
        entity = ped->m_pMyVehicle;
    }
    UpdateCompareFlag(script, GetHasCollidedWith(entity, vehicle) != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041a358);
#endif

#ifdef NON_MATCHING
s32 CmdIsPedOfModelNearChar3D(u8* script) __asm__("FUN_0041a470");
s32 CmdIsPedOfModelNearChar3D(u8* script) {
    CollectParameters(script, 6);
    CEntity* targetPed = (CEntity*)GetPed(PARAM_I(0));
    const CVectorPad& pos = targetPed->m_matrix.pos;
    f32 x1 = pos.x - PARAM_F(1);
    f32 x2 = pos.x + PARAM_F(1);
    f32 y1 = pos.y - PARAM_F(2);
    f32 y2 = pos.y + PARAM_F(2);
    f32 z1 = pos.z - PARAM_F(3);
    f32 z2 = pos.z + PARAM_F(3);
    s32 model1 = PARAM_I(4);
    s32 model2 = PARAM_I(5);
    bool found = false;
    s32 poolSize = ms_pPedPool[2];
    for (s32 i = poolSize - 1; i >= 0 && !found; i--) {
        CPed* ped = NULL;
        if (i < poolSize && !(*(u8*)(ms_pPedPool[1] + i) & 0x80)) {
            ped = (CPed*)(ms_pPedPool[0] + i * 0xD20);
        }
        if (ped != NULL && (ped->m_nModelIndex == model1 || ped->m_nModelIndex == model2)) {
            if (FUN_003a6238(x1, y1, z1, x2, y2, z2, ped) != 0) {
                found = true;
            }
        }
    }
    UpdateCompareFlag(script, found);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041a470);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharCanBeShotInVehicle(u8* script) __asm__("FUN_0041a698");
s32 ScriptCmd_SetCharCanBeShotInVehicle(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->bCanBeShotInVehicle = 1;
    } else {
        ped->bCanBeShotInVehicle = 0;
    }
    return 0;
}
#else
s32 FUN_0041a698(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x400000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x400000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ClearCharLastDamageEntity(u8* script) __asm__("FUN_0041a720");
s32 ScriptCmd_ClearCharLastDamageEntity(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL) {
        ped->m_pLastDamageEntity = NULL;
    }
    return 0;
}
#else
s32 FUN_0041a720(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL) {
        *(u32*)(ped + 0x748) = 0;
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 CmdCreateRandomCharAsDriver(u8* script) __asm__("FUN_0041a770");
s32 CmdCreateRandomCharAsDriver(u8* script) {
    CollectParameters(script, 1);
    CVehicle* vehicle = reinterpret_cast<CVehicle*>(GetVehicle(PARAM_I(0)));
    CPed* ped = CPopulation_AddPedInCar(vehicle, true);
    if (ped == NULL) {
        PARAM_I(0) = -1;
        StoreParameters(script, 1);
        return 0;
    }
    CPed_SetCharCreatedBy(ped, 2);
    ped->m_nPedFlags &= ~0x0000000010000000ULL;
    u64 pedFlags = ped->m_nPedFlags0;
    ped->m_nPedFlags0 = pedFlags & ~0x0200000000040000ULL;
    if (vehicle->m_nFlags260 & 0x2000000000000ULL) {
        ped->m_nPedFlags0 = pedFlags & ~0x02000000000C0000ULL;
    }
    CVectorPad pos = vehicle->GetPosition();
    CPed_SetMyVehicle(ped, vehicle);
    SetInVehicle(ped, 1);
    SetPedState(ped, CPed::PED_DRIVING);
    SetPedInCarAnims(ped, vehicle, 1);
    CVehicle_SetDriver(vehicle, ped);
    vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F0ULL) | 0x30ULL;
    if (vehicle->m_vehType != 1 && vehicle->m_vehType != 2) {
        vehicle->AutoPilot.m_nCarMission = 0;
    }
    vehicle->m_nFlags260 |= 0x100000000000ULL;
    ped->m_nZoneLevel = CTheZones_GetLevelFromPosition(TheZones, &pos.x);
    FUN_00412088(ped);
    PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, ped);
    StoreParameters(script, 1);
    CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
    if (runningScript->m_bIsMission != 0) {
        CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, PARAM_I(0), 2, script);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041a770);
#endif

#ifdef NON_MATCHING
s32 CmdCreateRandomCharAsPassenger(u8* script) __asm__("FUN_0041a9a8");
s32 CmdCreateRandomCharAsPassenger(u8* script) {
    CollectParameters(script, 2);
    CVehicle* vehicle = reinterpret_cast<CVehicle*>(GetVehicle(PARAM_I(0)));
    CPed* ped = CPopulation_AddPedInCar(vehicle, false);
    if (ped == NULL) {
        PARAM_I(0) = -1;
        StoreParameters(script, 1);
        return 0;
    }
    CPed_SetCharCreatedBy(ped, 2);
    ped->m_nPedFlags &= ~0x0000000010000000ULL;
    u64 pedFlags = ped->m_nPedFlags0;
    ped->m_nPedFlags0 = pedFlags & ~0x0200000000040000ULL;
    if (vehicle->m_nFlags260 & 0x2000000000000ULL) {
        ped->m_nPedFlags0 = pedFlags & ~0x02000000000C0000ULL;
    }
    CVectorPad pos = vehicle->GetPosition();
    ped->m_nZoneLevel = CTheZones_GetLevelFromPosition(TheZones, &pos.x);
    s32 seat = PARAM_I(1);
    if (seat < 0) {
        vehicle->AddPassenger(ped);
    } else {
        vehicle->AddPassenger(ped, static_cast<u8>(seat));
    }
    CPed_SetMyVehicle(ped, vehicle);
    SetInVehicle(ped, 1);
    SetPedState(ped, CPed::PED_DRIVING);
    SetPedInCarAnims(ped, vehicle, 0);
    FUN_00412088(ped);
    PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, ped);
    StoreParameters(script, 1);
    CRunningScriptCompareView* runningScript = reinterpret_cast<CRunningScriptCompareView*>(script);
    if (runningScript->m_bIsMission != 0) {
        CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, PARAM_I(0), 2, script);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041a9a8);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharIgnoreThreatsBehindObjects(u8* script) __asm__("FUN_0041abc8");
s32 ScriptCmd_SetCharIgnoreThreatsBehindObjects(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bIgnoreThreatsBehindObjects = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_0041abc8(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x8000000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x8000000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharNeverTargetted(u8* script) __asm__("FUN_0041ac50");
s32 ScriptCmd_SetCharNeverTargetted(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bNeverEverTargetThisPed = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_0041ac50(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x10000000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x10000000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharCrouchWhenThreatened(u8* script) __asm__("FUN_0041acd8");
s32 ScriptCmd_SetCharCrouchWhenThreatened(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bCrouchWhenScared = (PARAM_I(1) != 0);
    return 0;
}
#else
s32 FUN_0041acd8(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D0) |= 0x20000000000ULL;
    } else {
        *(u64*)(ped + 0x1D0) &= ~0x20000000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CmdIsCharInAnyCarNotModelDB(u8* script) __asm__("FUN_0041ad60");
s32 CmdIsCharInAnyCarNotModelDB(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    bool inCar = false;
    if (IsPedInVehicle(ped) != 0) {
        CEntity* vehicle = *(CEntity**)(ped + 0x480);
        if (vehicle != NULL && CVehicle_IsLawEnforcementVehicle(vehicle) != 0) {
            inCar = (vehicle->m_nModelIndex != 0xDB);
        }
    }
    UpdateCompareFlag(script, inCar);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ad60);
#endif

#ifdef NON_MATCHING
s32 FUN_0041ae70(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    UpdateCompareFlag(script, ped != NULL);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ae70);
#endif

#ifdef NON_MATCHING
s32 ProcessCheckCharWaitState(u8* script) __asm__("FUN_0041af38");
s32 ProcessCheckCharWaitState(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    UpdateCompareFlag(script, ped->m_nWaitState == 0xC);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041af38);
#endif

#ifdef NON_MATCHING
s32 ProcessSetCharStayInSamePlace(u8* script) __asm__("FUN_0041b008");
s32 ProcessSetCharStayInSamePlace(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    if (PARAM_I(1) == 0) {
        ped->bStopAndShoot = false;
        ped->bKindaStayInSamePlace = false;
        CPed_SetLastPedState(ped, 0);
    } else {
        ped->bKindaStayInSamePlace = false;
        ped->bStopAndShoot = true;
        ped->bKindaStayInSamePlace = true;
        CPed_SetLastPedState(ped, 0);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b008);
#endif

#ifdef NON_MATCHING
s32 ProcessClearCharTasksImmediately(u8* script) __asm__("FUN_0041b0e0");
s32 ProcessClearCharTasksImmediately(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    if (ped != NULL && ped->m_nPedState != CPed::PED_DRIVING && ped->m_nPedState != 0x16) {
        CPed_SetVehicleAnim(ped, 0);
        CPed_RestartNonPartialAnims(ped);
        if (ped->m_nPedState == 0x3D || ped->m_nPedState == 0x3B) {
            QuitEnteringCar(ped);
        }
        FUN_00178750((s32)ped->m_pRwObject);
        SetPedState(ped, 1);
        SetMoveState(ped, 1);
        CPed_SetLastPedState(ped, 0);
        ped->bIsInTheAir = false;
        ped->bIsLanding = false;
        CPed_ClearAimFlag(ped);
        CPed_ClearLookFlag(ped);
        ped->bIsPointingGunAt = false;
        if (IsPedPlayer(ped) == 0) {
            SetStoredMoveState(ped, 1);
        } else {
            ped->m_fMoveSpeed = 0.0f;
        }
        CPed_AddAnimation(ped, (s32)ped->m_pRwObject, ped->m_animGroup, 6);
        ped->bIsPedDieAnimPlaying = false;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b0e0);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ClearCharIceCreamPurchase(u8* script) __asm__("FUN_0041b220");
s32 ScriptCmd_ClearCharIceCreamPurchase(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped->m_attractor != NULL) {
        CPedAttractorManager* manager = GetPedAttractorManager();
        CPedAttractorManager_DeRegisterPed(manager, ped, reinterpret_cast<s32>(ped->m_attractor), 0);
    }
    return 0;
}
#else
s32 FUN_0041b220(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    if (*(s32*)(ped + 0x53C) != 0) {
        void* fire = FUN_003fe718();
        CPedAttractorManager_DeRegisterPed(fire, ped, *(s32*)(ped + 0x53C), 0);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CommandHasCharAlreadyUsedAttractor(u8* script) __asm__("FUN_0041b290");
s32 CommandHasCharAlreadyUsedAttractor(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    UpdateCompareFlag(script, ped->bHasAlreadyUsedAttractor != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b290);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharFrozen(u8* script) __asm__("FUN_0041b368");
s32 CommandSetCharFrozen(u8* script) {
    const u64 kEntityFlagFrozen = 0x80000000000ULL;
    const u64 kEntityFlagStatic = 0x800ULL;
    const u64 kPhysicalFlagUnk45 = 0x200000000000ULL;

    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        u64 entityFlags = ped->m_nFlags;
        ped->m_nPhysicalFlags |= kPhysicalFlagUnk45;
        if (entityFlags & kEntityFlagFrozen) {
            ped->m_nFlags = entityFlags & ~kEntityFlagFrozen;
            if ((entityFlags & kEntityFlagStatic) == 0) {
                CPhysical_AddToMovingList(ped);
            }
        }
    } else {
        ped->m_nPhysicalFlags &= ~kPhysicalFlagUnk45;
        if (script[0x20A] != 0) {
            CWorld_Remove(ped, 2);
            ped->m_nFlags |= kEntityFlagFrozen;
            CWorld_Add(ped);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b368);
#endif

#ifdef NON_MATCHING
s32 CommandHasCharPedFlag45(u8* script) __asm__("FUN_0041b480");
s32 CommandHasCharPedFlag45(u8* script) {
    const u64 kPedFlagUnk45 = 0x200000000000ULL;

    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    UpdateCompareFlag(script, (ped->m_nPedFlags & kPedFlagUnk45) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b480);
#endif

#ifdef NON_MATCHING
s32 CommandGetRandomCharInAreaOffsetNoSave(u8* script) __asm__("FUN_0041b560");
s32 CommandGetRandomCharInAreaOffsetNoSave(u8* script) {
    const u64 kEntityFlagInVehicle = 0x100000000ULL;
    const u64 kPedFlag0RespondsToThreats = 0x40000ULL;
    const u64 kPedFlag0IsLeader = 0x2000000000000ULL;
    const u64 kPedFlagHasUsedAttractor = 0x10000ULL;

    CollectParameters(script, 7);
    f32 x1 = PARAM_F(0);
    f32 y1 = PARAM_F(1);
    f32 x2 = PARAM_F(2);
    f32 y2 = PARAM_F(3);
    s32 foundHandle = -1;
    f32 playerPos[4];
    FindPlayerCoors(playerPos);
    for (s32 i = ms_pPedPool[2] - 1; i >= 0 && foundHandle == -1; i--) {
        CPed* ped = NULL;
        if (i < ms_pPedPool[2] && !(*(u8*)(ms_pPedPool[1] + i) & 0x80)) {
            ped = reinterpret_cast<CPed*>(ms_pPedPool[0] + i * 0xD20);
        }
        if (ped != NULL &&
            CPool_GetPedIndex(ms_pPedPool, ped) != D_004CD3E0 &&
            ped->CharCreatedBy == 1 &&
            IsPedInControl(ped) != 0 &&
            (ped->m_nFlags & kEntityFlagInVehicle) == 0 &&
            static_cast<s64>(ped->m_nPedFlags0) >= 0 &&
            ped->m_nWaitState == 0 &&
            (ped->m_nPedFlags & kPedFlagHasUsedAttractor) == 0 &&
            *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x53C) == 0 &&
            ThisIsAValidRandomPed(script, *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x550),
                         PARAM_F(4), PARAM_F(5), PARAM_F(6)) != 0 &&
            (ped->m_nPedFlags0 & kPedFlag0IsLeader) == 0 &&
            ped->m_leader == NULL &&
            FUN_003a61b0(x1, y1, x2, y2, ped) != 0) {
            f32 pedZ = ped->m_matrix.pos.z;
            if (pedZ >= playerPos[2] - 5.0f && pedZ <= playerPos[2] + 5.0f) {
                foundHandle = CPool_GetPedIndex(ms_pPedPool, ped);
                D_004CD3E0 = foundHandle;
                CPed_SetCharCreatedBy(ped, 2);
                ped->m_nPedFlags0 &= ~kPedFlag0RespondsToThreats;
                if (script[0x20A] != 0) {
                    CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, foundHandle, 2, script);
                }
            }
        }
    }
    PARAM_I(0) = foundHandle;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b560);
#endif

s32 FUN_0041b828(u8* script) {
    CollectParameters(script, 2);
    FUN_00365800(PARAM_I(0) + 7, PARAM_I(1) != 0);
    return 0;
}

#ifdef NON_MATCHING
s32 CommandSetCharStayInArea(u8* script) __asm__("FUN_0041b880");
s32 CommandSetCharStayInArea(u8* script) {
    const u64 kPedFlagsAreaHostageMask = 0x0040000004000000ULL;

    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags &= ~kPedFlagsAreaHostageMask;
    } else {
        ped->m_nPedFlags |= kPedFlagsAreaHostageMask;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b880);
#endif

#ifdef NON_MATCHING
s32 CommandHasCharAnim99(u8* script) __asm__("FUN_0041b930");
s32 CommandHasCharAnim99(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    UpdateCompareFlag(script, RpAnimBlendClumpGetAssociation(reinterpret_cast<s32>(ped->m_pRwObject), 0x99) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041b930);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharFlag1D0Bit48(u8* script) __asm__("FUN_0041ba08");
s32 CommandSetCharFlag1D0Bit48(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags |= 0x1000000000000ULL;
    } else {
        ped->m_nPedFlags &= ~0x1000000000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ba08);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharFlag1D0Bit49(u8* script) __asm__("FUN_0041ba98");
s32 CommandSetCharFlag1D0Bit49(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags &= ~0x2000000000000ULL;
    } else {
        ped->m_nPedFlags |= 0x2000000000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ba98);
#endif

#ifdef NON_MATCHING
s32 CommandGetRandomCharInZone(u8* script) __asm__("FUN_0041bb28");
s32 CommandGetRandomCharInZone(u8* script) {
    CollectParameters(script, 4);
    f32 x1 = PARAM_F(0);
    f32 y1 = PARAM_F(1);
    f32 x2 = PARAM_F(2);
    f32 y2 = PARAM_F(3);
    s32 pedHandle = -1;
    f32 playerPos[4];
    FindPlayerCoors(playerPos);
    s32 poolSize = ms_pPedPool[2];
    for (s32 i = poolSize - 1; i >= 0 && pedHandle == -1; i--) {
        CPed* ped = NULL;
        if (i < ms_pPedPool[2] && !(reinterpret_cast<u8*>(ms_pPedPool[1])[i] & 0x80)) {
            ped = reinterpret_cast<CPed*>(ms_pPedPool[0] + i * 0xD20);
        }
        if (ped != NULL && (ped->m_nFlags & 0x100000000ULL) == 0 &&
            IsPedPlayer(ped) == 0 && static_cast<s64>(ped->m_nPedFlags0) >= 0 &&
            *reinterpret_cast<s32*>(reinterpret_cast<u8*>(ped) + 0x8CC) == 0 &&
            FUN_003a61b0(x1, y1, x2, y2, ped) != 0 &&
            *reinterpret_cast<f32*>(reinterpret_cast<u8*>(ped) + 0x38) >= playerPos[2] - 5.0f &&
            *reinterpret_cast<f32*>(reinterpret_cast<u8*>(ped) + 0x38) <= playerPos[2] + 5.0f) {
            pedHandle = CPool_GetPedIndex(ms_pPedPool, ped);
            D_004CD3E0 = pedHandle;
            CPed_SetCharCreatedBy(ped, 2);
            ped->m_nPedFlags0 &= ~0x40000ULL;
            if (script[0x20A] != 0) {
                CMissionCleanup_AddEntityToList(reinterpret_cast<s32>(CTheScripts_MissionCleanUp), pedHandle, 2, script);
            }
        }
    }
    PARAM_I(0) = pedHandle;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041bb28);
#endif

#ifdef NON_MATCHING
s32 Script_GetRandomCharInArea(u8* script) __asm__("FUN_0041bd68");
s32 Script_GetRandomCharInArea(u8* script) {
    CollectParameters(script, 4);
    f32 x1 = PARAM_F(0);
    f32 y1 = PARAM_F(1);
    f32 x2 = PARAM_F(2);
    f32 y2 = PARAM_F(3);
    s32 pedHandle = -1;
    f32 playerPos[4];
    FindPlayerCoors(playerPos);

    s32 poolSize = ms_pPedPool[2];
    u8* flags = (u8*)ms_pPedPool[1];
    u8* pool = (u8*)ms_pPedPool[0];
    for (s32 i = poolSize - 1; i >= 0 && pedHandle == -1; i--) {
        CPed* ped = NULL;
        if (i < poolSize && !(flags[i] & 0x80)) {
            ped = (CPed*)(pool + i * 0xD20);
        }
        if (ped != NULL && !ped->bRemoveFromWorld &&
            IsPedPlayer(ped) == 0 && !ped->bFadeOut &&
            ped->m_nWaitState == 0 && IsPedInVehicle(ped) == 0 &&
            ped->IsWithinArea(x1, y1, x2, y2) &&
            ped->GetPosition().z >= playerPos[2] - 5.0f &&
            ped->GetPosition().z <= playerPos[2] + 5.0f) {
            pedHandle = CPool_GetPedIndex(ms_pPedPool, ped);
            D_004CD3E0 = pedHandle;
            CPed_SetCharCreatedBy(ped, 2);
            ped->bRespondsToThreats = 0;
            if (script[0x20A] != 0) {
                CMissionCleanup_AddEntityToList((s32)CTheScripts_MissionCleanUp, pedHandle, 2, script);
            }
        }
    }

    PARAM_I(0) = pedHandle;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041bd68);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharStayFlag(u8* script) __asm__("FUN_0041bfb8");
s32 Script_SetCharStayFlag(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    const u64 kFlagBit = 0x20000000000000ULL;
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags |= kFlagBit;
    } else {
        ped->m_nPedFlags &= ~kFlagBit;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041bfb8);
#endif

#ifdef NON_MATCHING
s32 Script_IsCharDucking(u8* script) __asm__("FUN_0041c048");
s32 Script_IsCharDucking(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    UpdateCompareFlag(script, ped->bIsDucking != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c048);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharDiveFromCar(u8* script) __asm__("FUN_0041c128");
s32 Script_SetCharDiveFromCar(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CVehicle* vehicle = reinterpret_cast<CVehicle*>(GetVehicle(PARAM_I(1)));
    ped->bRespondsToThreats = 1;
    ped->SetEvasiveDive(vehicle, 1);
    return 0;
}
#else
s32 FUN_0041c128(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    u8* veh = GetVehicle(PARAM_I(1));
    *(u64*)(ped + 0x1C8) |= 0x40000ULL;
    FUN_00209cd0(ped, veh, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_GetCharPointingGunAt(u8* script) __asm__("FUN_0041c1b0");
s32 Script_GetCharPointingGunAt(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    PARAM_I(0) = -1;
    if (ped != NULL) {
        CEntity* target = ped->m_pPointGunAt;
        if (target != NULL && target->IsPed()) {
            PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, target);
        }
    }
    StoreParameters(script, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c1b0);
#endif

#ifdef NON_MATCHING
s32 Script_GetCharTargetPed(u8* script) __asm__("FUN_0041c260");
s32 Script_GetCharTargetPed(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    PARAM_I(0) = -1;
    if (ped != NULL) {
        CEntity* target = (CEntity*)GetThreatEntity(ped);
        if (target != NULL && target->IsPed()) {
            PARAM_I(0) = CPool_GetPedIndex(ms_pPedPool, target);
        }
    }
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c260);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharMaxHealth(u8* script) __asm__("FUN_0041c330");
s32 Script_SetCharMaxHealth(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    f32 health = static_cast<f32>(PARAM_I(1));
    ped->m_fHealth = health;
    ped->m_fField828 = health;
    return 0;
}
#else
s32 FUN_0041c330(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    f32 v = (f32)PARAM_I(1);
    *(f32*)(ped + 0x828) = v;
    *(f32*)(ped + 0x4E4) = v;
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 Script_SetCharShootTimer(u8* script) __asm__("FUN_0041c398");
s32 Script_SetCharShootTimer(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nTimerMin4F0 = static_cast<u32>(PARAM_I(1));
    return 0;
}
#else
s32 FUN_0041c398(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(s32*)(ped + 0x4F0) = PARAM_I(1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_SetCharAttackTimer(u8* script) __asm__("FUN_0041c3f0");
s32 Script_SetCharAttackTimer(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nTimerMax4F4 = static_cast<u32>(PARAM_I(1));
    return 0;
}
#else
s32 FUN_0041c3f0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(s32*)(ped + 0x4F4) = PARAM_I(1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlag55(u8* script) __asm__("FUN_0041c448");
s32 Script_SetPedFlag55(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const u64 kFlag55 = 1ULL << 55;
    ped->m_nPedFlags = (ped->m_nPedFlags & ~kFlag55) | ((static_cast<u64>(PARAM_U(1)) & 1ULL) << 55);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c448);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharFlag1D0Bit52(u8* script) __asm__("FUN_0041c4d8");
s32 Script_SetCharFlag1D0Bit52(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nPedFlags |= 0x0010000000000000ULL;
    return 0;
}
#else
s32 FUN_0041c4d8(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    *(u64*)(ped + 0x1D0) |= 0x10000000000000ULL;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_SetCharWaitStateRepeat(u8* script) __asm__("FUN_0041c538");
s32 Script_SetCharWaitStateRepeat(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 ammo = PARAM_I(2);
    if (ped != NULL) {
        if (ammo < 0) {
            CPed_SetWaitState(ped, PARAM_I(1), NULL, 1, 0);
        } else {
            CPed_SetWaitState(ped, PARAM_I(1), &ammo, 1, 0);
        }
    }
    return 0;
}
#else
s32 FUN_0041c538(u8* script) {
    CollectParameters(script, 3);
    u8* ped = GetPed(PARAM_I(0));
    s32 ammo = PARAM_I(2);
    if (ped != NULL) {
        if (ammo < 0) {
            CPed_SetWaitState(ped, PARAM_I(1), NULL, 1, 0);
        } else {
            CPed_SetWaitState(ped, PARAM_I(1), &ammo, 1, 0);
        }
    }
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 Script_SetPedFlag57(u8* script) __asm__("FUN_0041c5d0");
s32 Script_SetPedFlag57(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const u64 kFlag57 = 1ULL << 57;
    if (PARAM_I(2) == 0) {
        ped->m_nPedFlags &= ~kFlag57;
    } else {
        ped->m_nPedFlags = (ped->m_nPedFlags & ~kFlag57) | ((static_cast<u64>(PARAM_I(2)) & 1ULL) << 57);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c5d0);
#endif

#ifdef NON_MATCHING
s32 Script_IsPedInZone(u8* script) __asm__("FUN_0041c688");
s32 Script_IsPedInZone(u8* script) {
    CollectParameters(script, 5);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    f32 pos[3] = { PARAM_F(1), PARAM_F(2), PARAM_F(3) };
    UpdateCompareFlag(script, CWorld_IsWanderPathClear(PARAM_I(4), reinterpret_cast<u8*>(ped) + 0x30, pos, 4) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c688);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharScriptValue(u8* script) __asm__("FUN_0041c788");
s32 Script_SetCharScriptValue(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nField8B0 = PARAM_I(1);
    return 0;
}
#else
s32 FUN_0041c788(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(s32*)(ped + 0x8B0) = PARAM_I(1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_GetCharScriptValue(u8* script) __asm__("FUN_0041c7e0");
s32 Script_GetCharScriptValue(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    PARAM_I(0) = ped->m_nField8B0;
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_0041c7e0(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    PARAM_I(0) = *(s32*)(ped + 0x8B0);
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptGetRandomCharInCube(u8* script) __asm__("FUN_0041c858");
s32 ScriptGetRandomCharInCube(u8* script) {
    CollectParameters(script, 8);
    f32 x1 = PARAM_F(0);
    f32 y1 = PARAM_F(1);
    f32 z1 = PARAM_F(2);
    f32 x2 = PARAM_F(3);
    f32 y2 = PARAM_F(4);
    f32 z2 = PARAM_F(5);
    s32 model1 = PARAM_I(6);
    s32 model2 = PARAM_I(7);
    bool found = false;
    CPed* foundPed = NULL;
    s32 poolSize = ms_pPedPool[2];
    for (s32 i = poolSize - 1; i >= 0 && !found; i--) {
        CPed* ped = NULL;
        u8* flags = (u8*)ms_pPedPool[1];
        if (i < poolSize && (flags[i] & 0x80) == 0) {
            ped = (CPed*)(ms_pPedPool[0] + i * 0xD20);
        }
        if (ped != NULL &&
            ped->CharCreatedBy == CPed::RANDOM_CHAR &&
            IsPedInControl(ped) != 0 &&
            (ped->m_nFlags & 0x100000000ULL) == 0 &&
            (s64)ped->m_nPedFlags0 >= 0 &&
            (ped->m_nModelIndex == model1 || ped->m_nModelIndex == model2) &&
            FUN_003a6238(x1, y1, z1, x2, y2, z2, ped) != 0) {
            D_004CD3E0 = i;
            CPed_SetCharCreatedBy(ped, CPed::MISSION_CHAR);
            ped->bRespondsToThreats = 0;
            if (script[0x20A] != 0) {
                s32 handle = CPool_GetPedIndex(ms_pPedPool, ped);
                CMissionCleanup_AddEntityToList(0x50C970, handle, 2, script);
            }
            foundPed = ped;
            found = true;
        }
    }
    PARAM_I(0) = found ? CPool_GetPedIndex(ms_pPedPool, foundPed) : -1;
    StoreParameters(script, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041c858);
#endif

#ifdef NON_MATCHING
s32 ScriptCheckCharArmour(u8* script) __asm__("FUN_0041ca98");
s32 ScriptCheckCharArmour(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    UpdateCompareFlag(script, ped->m_fArmour > (f32)PARAM_I(1));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ca98);
#endif

#ifdef NON_MATCHING
s32 ScriptCheckCharPedType(u8* script) __asm__("FUN_0041cb90");
s32 ScriptCheckCharPedType(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    UpdateCompareFlag(script, ped->m_nPedType == PARAM_I(1));
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041cb90);
#endif

#ifdef NON_MATCHING
s32 ScriptGetCharForwardX(u8* script) __asm__("FUN_0041cc70");
s32 ScriptGetCharForwardX(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    f32 x = ped->m_matrix.up.x;
    f32 y = ped->m_matrix.up.y;
    PARAM_F(0) = x / Sqrt(x * x + y * y);
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041cc70);
#endif

#ifdef NON_MATCHING
s32 ScriptGetCharForwardY(u8* script) __asm__("FUN_0041cd08");
s32 ScriptGetCharForwardY(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    f32 x = ped->m_matrix.up.x;
    f32 y = ped->m_matrix.up.y;
    PARAM_F(0) = y / Sqrt(x * x + y * y);
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041cd08);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharFreeAimFlag(u8* script) __asm__("FUN_0041cda0");
s32 Script_SetCharFreeAimFlag(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL) {
        u64 flag = PARAM_U(1);
        ped->m_nPedFlags2 = (ped->m_nPedFlags2 & ~8ULL) | ((flag & 1ULL) << 3);
    }
    return 0;
}
#else
s32 FUN_0041cda0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (ped != NULL) {
        u64 t = PARAM_U(1);
        *(u64*)(ped + 0x1D8) = (*(u64*)(ped + 0x1D8) & ~8ULL) | ((t & 1ULL) << 3);
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptIsCharHandsUp(u8* script) __asm__("FUN_0041ce18");
s32 ScriptIsCharHandsUp(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    s32 waitState = ped->m_nWaitState;
    UpdateCompareFlag(script, waitState == 0x11 || waitState == 0x12);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ce18);
#endif

#ifdef NON_MATCHING
extern "C" s32 Script_GetCharPos(u8* script) __asm__("FUN_0041cf00");
s32 Script_GetCharPos(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    const CVectorPad& pos = ped->GetPosition();
    PARAM_F(0) = pos.x;
    PARAM_F(1) = pos.y;
    PARAM_F(2) = pos.z;
    StoreParameters(script, 3);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041cf00);
#endif

#ifdef NON_MATCHING
s32 Script_GetCharVariationCount(u8* script) __asm__("FUN_0041cf98");
s32 Script_GetCharVariationCount(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    CPedModelInfoScriptView* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
        modelInfo = modelInfoPtrs[modelIndex];
    }
    PARAM_U(0) = modelInfo->m_nVariationCount1;
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_0041cf98(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    s16 mi = *(s16*)(ped + 0x56);
    u8* modelInfo = mi < ms_numModelInfos ? *(u8**)(mi * 4 + ms_modelInfoPtrs) : NULL;
    PARAM_U(0) = modelInfo[0x47];
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_SetCharColourVariation(u8* script) __asm__("FUN_0041d030");
s32 Script_SetCharColourVariation(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    CPedModelInfoScriptView* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
        modelInfo = modelInfoPtrs[modelIndex];
    }
    GetVehicleColourPalette(modelInfo, PARAM_I(1), ped->m_aPedColors);
    return 0;
}
#else
s32 FUN_0041d030(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    s16 mi = *(s16*)(ped + 0x56);
    void* modelInfo = mi < ms_numModelInfos ? *(void**)(mi * 4 + ms_modelInfoPtrs) : NULL;
    GetVehicleColourPalette(modelInfo, PARAM_I(1), ped + 0x4FC);
    return 0;
}
#endif

#ifdef NON_MATCHING
extern "C" s32 Script_IsCharWalking(u8* script) __asm__("FUN_0041d0b8");
s32 Script_IsCharWalking(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s32 moveState = ped->m_nMoveState;
    bool result = false;
    const CVectorPad& vel = ped->m_vecFrictionMoveSpeed;
    f32 speedSqr = vel.x * vel.x + vel.y * vel.y + vel.z * vel.z;
    if (moveState == CPed::PEDMOVE_WALK || moveState == CPed::PEDMOVE_THROWN || speedSqr > 0.0f) {
        if (moveState < CPed::PEDMOVE_JOG) {
            s32 pedState = ped->m_nPedState;
            if (pedState != CPed::PED_JUMP &&
                pedState != CPed::PED_CLIMB &&
                pedState != CPed::PED_FALL &&
                IsPedInVehicle(ped) == 0) {
                result = true;
            }
        }
    }
    UpdateCompareFlag(script, result);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041d0b8);
#endif

#ifdef NON_MATCHING
extern "C" s32 Script_GetCharScreenBoundingBox(u8* script) __asm__("FUN_0041d230");
s32 Script_GetCharScreenBoundingBox(u8* script) {
    f32 rect[4];
    CRect_Ctor(rect);
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CMatrix& mat = ped->m_matrix;
    s16 modelIndex = ped->m_nModelIndex;
    u8** modelInfoTable = reinterpret_cast<u8**>(ms_modelInfoPtrs);
    u8* colModel = *reinterpret_cast<u8**>(modelInfoTable[modelIndex] + 0x14);
    CVector* colOffset = reinterpret_cast<CVector*>(colModel);
    f32 cx = mat.right.x * colOffset->x + mat.up.x * colOffset->y + mat.at.x * colOffset->z + mat.pos.x;
    f32 cy = mat.right.y * colOffset->x + mat.up.y * colOffset->y + mat.at.y * colOffset->z + mat.pos.y;
    f32 cz = mat.right.z * colOffset->x + mat.up.z * colOffset->y + mat.at.z * colOffset->z + mat.pos.z;
    f32 radius = *reinterpret_cast<f32*>(colModel + 0xC);
    f32 tmp[4] = { cx, cy, cz, 0.0f };
    CRect_Init(cx - radius, cz + radius, cx + radius, cz - radius, tmp);
    rect[0] = tmp[0];
    rect[1] = tmp[1];
    rect[2] = tmp[2];
    rect[3] = tmp[3];
    f32 pt[4] = { rect[0], cy, cz, 0.0f };
    s32 x1, x2, y1, y2, dummy;
    GetScreenCoordsIfVisible(script, pt, &x1, &dummy, &dummy, &dummy);
    pt[0] = rect[2];
    pt[1] = cy;
    pt[2] = cz;
    GetScreenCoordsIfVisible(script, pt, &dummy, &x2, &dummy, &dummy);
    pt[0] = cx;
    pt[1] = cy;
    pt[2] = rect[1];
    GetScreenCoordsIfVisible(script, pt, &dummy, &dummy, &y1, &dummy);
    pt[0] = cx;
    pt[1] = cy;
    pt[2] = rect[3];
    GetScreenCoordsIfVisible(script, pt, &dummy, &dummy, &dummy, &y2);
    PARAM_I(0) = x1;
    PARAM_I(1) = x2;
    PARAM_I(2) = y1;
    PARAM_I(3) = y2;
    StoreParameters(script, 4);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041d230);
#endif

#ifdef NON_MATCHING
s32 Script_SetCharBleeding(u8* script) __asm__("FUN_0041d508");
s32 Script_SetCharBleeding(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    u64 type = PARAM_U(1);
    ped->m_nPedFlags2 = (ped->m_nPedFlags2 & ~0x3000ULL) | ((type & 3ULL) << 12);
    ped->m_nDeathTime = PARAM_I(2);
    return 0;
}
#else
s32 FUN_0041d508(u8* script) {
    CollectParameters(script, 3);
    u8* ped = GetPed(PARAM_I(0));
    u64 t = PARAM_U(1);
    *(u64*)(ped + 0x1D8) = (*(u64*)(ped + 0x1D8) & ~0x3000ULL) | ((t & 3ULL) << 12);
    *(s32*)(ped + 0x6E8) = PARAM_I(2);
    return 0;
}
#endif
__asm__(".balign 8\n");

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharAttackTargetPed(u8* script) __asm__("FUN_0041d588");
s32 ScriptCmd_SetCharAttackTargetPed(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CPed* targetPed = reinterpret_cast<CPed*>(GetPed(PARAM_I(1)));
    SetPedAttackEntity(ped, targetPed);
    return 0;
}
#else
s32 FUN_0041d588(u8* script) {
    CollectParameters(script, 2);
    u8* ped1 = GetPed(PARAM_I(0));
    u8* ped2 = GetPed(PARAM_I(1));
    SetPedAttackEntity(ped1, ped2);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetCharAttackTargetVehicle(u8* script) __asm__("FUN_0041d600");
s32 ScriptCmd_SetCharAttackTargetVehicle(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CEntity* vehicle = reinterpret_cast<CEntity*>(GetVehicle(PARAM_I(1)));
    SetPedAttackEntity(ped, vehicle);
    return 0;
}
#else
s32 FUN_0041d600(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    void* veh = GetVehicle(PARAM_I(1));
    SetPedAttackEntity(ped, veh);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ChangeCharColourSet(u8* script) __asm__("FUN_0041d670");
s32 ScriptCmd_ChangeCharColourSet(u8* script) {
    CollectParameters(script, 2);
    s32 set = PARAM_I(1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    CPedModelInfoScriptView* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
        modelInfo = modelInfoPtrs[modelIndex];
    }
    if (static_cast<s32>(modelInfo->m_nVariationCount1) <= set) {
        char buffer[256];
        FormatString(buffer, D_004C7C60, modelInfo->m_nVariationCount1, set);
    }
    GetVehicleColourPalette(modelInfo, set, ped->m_aPedColors);
    ped->m_sub8EC.m_nVariation1 = static_cast<s8>(set);
    ped->m_sub8EC.m_nVariation2 = -1;
    return 0;
}
#else
s32 FUN_0041d670(u8* script) {
    CollectParameters(script, 2);
    s32 set = PARAM_I(1);
    u8* ped = GetPed(PARAM_I(0));
    s16 mi = *(s16*)(ped + 0x56);
    u8* modelInfo = mi < ms_numModelInfos ? *(u8**)(mi * 4 + ms_modelInfoPtrs) : NULL;
    if ((s32)modelInfo[0x47] <= set) {
        char buf[256];
        FormatString(buf, D_004C7C60, modelInfo[0x47], set);
    }
    GetVehicleColourPalette(modelInfo, set, ped + 0x4FC);
    ped[0x8F0] = (u8)set;
    *(s8*)(ped + 0x8F1) = -1;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_ChangeCharScriptColourSet(u8* script) __asm__("FUN_0041d740");
s32 ScriptCmd_ChangeCharScriptColourSet(u8* script) {
    CollectParameters(script, 2);
    s32 set = PARAM_I(1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    CPedModelInfoScriptView* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
        modelInfo = modelInfoPtrs[modelIndex];
    }
    if (static_cast<s32>(modelInfo->m_nVariationCount2) <= set) {
        char buffer[256];
        FormatString(buffer, D_004C7CA0, modelInfo->m_nVariationCount2, set);
    }
    GetVehicleSecondaryColourPalette(modelInfo, set, ped->m_aPedColors);
    ped->m_sub8EC.m_nVariation2 = static_cast<s8>(set);
    ped->m_sub8EC.m_nVariation1 = -1;
    return 0;
}
#else
s32 FUN_0041d740(u8* script) {
    CollectParameters(script, 2);
    s32 set = PARAM_I(1);
    u8* ped = GetPed(PARAM_I(0));
    s16 mi = *(s16*)(ped + 0x56);
    u8* modelInfo = mi < ms_numModelInfos ? *(u8**)(mi * 4 + ms_modelInfoPtrs) : NULL;
    if ((s32)modelInfo[0x48] <= set) {
        char buf[256];
        FormatString(buf, D_004C7CA0, modelInfo[0x48], set);
    }
    GetVehicleSecondaryColourPalette(modelInfo, set, ped + 0x4FC);
    ped[0x8F1] = (u8)set;
    *(s8*)(ped + 0x8F0) = -1;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CommandGetCharVariation1(u8* script) __asm__("FUN_0041d810");
s32 CommandGetCharVariation1(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    PARAM_I(0) = ped->m_sub8EC.m_nVariation1;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041d810);
#endif

#ifdef NON_MATCHING
s32 CommandGetCharVariation2(u8* script) __asm__("FUN_0041d888");
s32 CommandGetCharVariation2(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    PARAM_I(0) = ped->m_sub8EC.m_nVariation2;
    StoreParameters(script, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041d888);
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetCharColourCount(u8* script) __asm__("FUN_0041d900");
s32 ScriptCmd_GetCharColourCount(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    CPedModelInfoScriptView* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
        modelInfo = modelInfoPtrs[modelIndex];
    }
    PARAM_U(0) = modelInfo->m_nVariationCount1;
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_0041d900(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    s16 mi = *(s16*)(ped + 0x56);
    u8* modelInfo = mi < ms_numModelInfos ? *(u8**)(mi * 4 + ms_modelInfoPtrs) : NULL;
    PARAM_U(0) = modelInfo[0x47];
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_GetCharScriptColourCount(u8* script) __asm__("FUN_0041d998");
s32 ScriptCmd_GetCharScriptColourCount(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    s16 modelIndex = ped->m_nModelIndex;
    CPedModelInfoScriptView* modelInfo = NULL;
    if (modelIndex < ms_numModelInfos) {
        CPedModelInfoScriptView** modelInfoPtrs = reinterpret_cast<CPedModelInfoScriptView**>(ms_modelInfoPtrs);
        modelInfo = modelInfoPtrs[modelIndex];
    }
    PARAM_U(0) = modelInfo->m_nVariationCount2;
    StoreParameters(script, 1);
    return 0;
}
#else
s32 FUN_0041d998(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    s16 mi = *(s16*)(ped + 0x56);
    u8* modelInfo = mi < ms_numModelInfos ? *(u8**)(mi * 4 + ms_modelInfoPtrs) : NULL;
    PARAM_U(0) = modelInfo[0x48];
    StoreParameters(script, 1);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CommandSetCharFlag9(u8* script) __asm__("FUN_0041da30");
s32 CommandSetCharFlag9(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = (CPed*)GetPed(PARAM_I(0));
    ped->m_bFlag9 = (PARAM_I(1) != 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041da30);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharFlag11(u8* script) __asm__("FUN_0041daa8");
s32 CommandSetCharFlag11(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->bPedFlags2Bit11 = (PARAM_I(1) & 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041daa8);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharMaxVerticalCamAngle(u8* script) __asm__("FUN_0041db20");
s32 CommandSetCharMaxVerticalCamAngle(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL && ped->m_attachedTo != NULL && ped->IsPlayer()) {
        ped->m_fMaxVerticalCamAngle = PARAM_F(1) * 0.017453294f;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041db20);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharMinVerticalCamAngle(u8* script) __asm__("FUN_0041dbb8");
s32 CommandSetCharMinVerticalCamAngle(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL && ped->m_attachedTo != NULL && ped->IsPlayer()) {
        ped->m_fMinVerticalCamAngle = PARAM_F(1) * 0.017453294f;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041dbb8);
#endif

#ifdef NON_MATCHING
s32 CommandClearCharLeadership(u8* script) __asm__("FUN_0041dc50");
s32 CommandClearCharLeadership(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    for (s32 i = 0; i < ped->m_nNumNearPeds; i++) {
        CPed* nearPed = ped->m_apNearPeds[i];
        if (nearPed->m_leader == ped) {
            nearPed->ClearLeader();
        }
    }
    return 0;
}
#else
s32 FUN_0041dc50(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    for (s32 i = 0; i < (s32)*(u16*)(ped + 0x77A); i++) {
        u8* f = *(u8**)(ped + 0x6F8 + i * 4);
        if (*(u8**)(f + 0x2A4) == ped) {
            FUN_00181ed8(f);
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SetCharDontCullInVehicle(u8* script) __asm__("FUN_0041dce8");
s32 SetCharDontCullInVehicle(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (ped != NULL) {
        ped->bDontCullPedInVehicle = (PARAM_U(1) & 1) != 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041dce8);
#endif

#ifdef NON_MATCHING
void CVisibilityPlugins_SetClumpAlpha(void* clump, s32 alpha) __asm__("FUN_0036ed60");
s32 CommandMakeCharInvisible(u8* script) __asm__("FUN_0041dd60");
s32 CommandMakeCharInvisible(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CVisibilityPlugins_SetClumpAlpha(ped->m_pRwObject, 0);
    return 0;
}
#else
s32 FUN_0041dd60(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    FUN_0036ed60(*(s32*)(ped + 0x50), 0);
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SetCharFlag79CBit(u8* script) __asm__("FUN_0041ddb0");
s32 SetCharFlag79CBit(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nField79C |= static_cast<u16>(1u << (PARAM_U(1) & 0x1Fu));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ddb0);
#endif

#ifdef NON_MATCHING
s32 CommandSetCharCanBeAttackedByGang(u8* script) __asm__("FUN_0041de20");
s32 CommandSetCharCanBeAttackedByGang(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nField79C &= static_cast<u16>(~(1u << PARAM_U(1)));
    return 0;
}
#else
s32 FUN_0041de20(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    *(u16*)(ped + 0x79C) &= ~(u16)(1 << PARAM_U(1));
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 CommandClearCharGangAttackedFlags(u8* script) __asm__("FUN_0041de90");
s32 CommandClearCharGangAttackedFlags(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    ped->m_nField79C = 0;
    return 0;
}
#else
s32 FUN_0041de90(u8* script) {
    CollectParameters(script, 1);
    u8* ped = GetPed(PARAM_I(0));
    *(u16*)(ped + 0x79C) = 0;
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 SetCharPedFlags2Bit29(u8* script) __asm__("FUN_0041ded8");
s32 SetCharPedFlags2Bit29(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags2 &= ~0x20000000ULL;
    } else {
        ped->m_nPedFlags2 |= 0x20000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041ded8);
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlag6F0Bit33(u8* script) __asm__("FUN_0041df58");
s32 Script_SetPedFlag6F0Bit33(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, PARAM_I(0)));
    if (ped != NULL) {
        if (PARAM_I(1) == 0) {
            ped->m_nFlags6F0 &= ~0x200000000ULL;
        } else {
            ped->m_nFlags6F0 |= 0x200000000ULL;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041df58);
#endif

#ifdef NON_MATCHING
void UpdatePedDriveByTarget(CPed* ped, CEntity* target, s32 hasTarget) __asm__("FUN_00217af8");
s32 CommandCharAttackEntityUsingFlyby(u8* script) __asm__("FUN_0041dfe0");
s32 CommandCharAttackEntityUsingFlyby(u8* script) {
    CollectParameters(script, 4);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    CEntity* target;
    if (PARAM_I(1) != 0) {
        target = reinterpret_cast<CEntity*>(GetVehicle(PARAM_I(2)));
    } else {
        target = reinterpret_cast<CEntity*>(GetPed(PARAM_I(2)));
    }
    UpdatePedDriveByTarget(ped, target, PARAM_I(3));
    return 0;
}
#else
s32 FUN_0041dfe0(u8* script) {
    CollectParameters(script, 4);
    u8* ped = GetPed(PARAM_I(0));
    void* target;
    if (PARAM_I(1) != 0) {
        target = GetVehicle(PARAM_I(2));
    } else {
        target = GetPed(PARAM_I(2));
    }
    FUN_00217af8(ped, target, PARAM_I(3));
    return 0;
}
#endif

s32 FUN_0041e088(u8* script) {
    CollectParameters(script, 4);
    GetPed(PARAM_I(0));
    return 0;
}

#ifdef NON_MATCHING
s32 CommandSetCharPedFlags2Bit34(u8* script) __asm__("FUN_0041e0d0");
s32 CommandSetCharPedFlags2Bit34(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->m_nPedFlags2 |= 0x400000000ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x400000000ULL;
    }
    return 0;
}
#else
s32 FUN_0041e0d0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D8) |= 0x400000000ULL;
    } else {
        *(u64*)(ped + 0x1D8) &= ~0x400000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_IsCharOnFire(u8* script) __asm__("FUN_0041e158");
s32 Script_IsCharOnFire(u8* script) {
    CollectParameters(script, 1);
    CPed* ped = reinterpret_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, PARAM_I(0)));
    UpdateCompareFlag(script, ped->m_pFire != NULL);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041e158);
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlags2Bit35(u8* script) __asm__("FUN_0041e228");
s32 Script_SetPedFlags2Bit35(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, PARAM_I(0)));
    if (PARAM_I(1) == 0) {
        ped->m_nPedFlags2 &= ~0x800000000ULL;
    } else {
        ped->m_nPedFlags2 |= 0x800000000ULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041e228);
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlags2Bit37(u8* script) __asm__("FUN_0041e2a8");
s32 Script_SetPedFlags2Bit37(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->m_nPedFlags2 |= 0x2000000000ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x2000000000ULL;
    }
    return 0;
}
#else
s32 FUN_0041e2a8(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D8) |= 0x2000000000ULL;
    } else {
        *(u64*)(ped + 0x1D8) &= ~0x2000000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlags2Bit36(u8* script) __asm__("FUN_0041e330");
s32 Script_SetPedFlags2Bit36(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->m_nPedFlags2 |= 0x1000000000ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x1000000000ULL;
    }
    return 0;
}
#else
s32 FUN_0041e330(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D8) |= 0x1000000000ULL;
    } else {
        *(u64*)(ped + 0x1D8) &= ~0x1000000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 ScriptCmd_SetPedCarFlags(u8* script) __asm__("FUN_0041e3b8");
s32 ScriptCmd_SetPedCarFlags(u8* script) {
    CollectParameters(script, 3);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    GetVehicle(PARAM_I(1));
    s32 flagValue = PARAM_I(2);
    if (flagValue >= 0 && flagValue < 3) {
        ped->m_nPedFlags2 = (ped->m_nPedFlags2 & ~(0x3ULL << 38)) | ((u64)(flagValue & 3) << 38);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/garages2", FUN_0041e3b8);
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlags2Bit40(u8* script) __asm__("FUN_0041e458");
s32 Script_SetPedFlags2Bit40(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->m_nPedFlags2 |= 0x10000000000ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x10000000000ULL;
    }
    return 0;
}
#else
s32 FUN_0041e458(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D8) |= 0x10000000000ULL;
    } else {
        *(u64*)(ped + 0x1D8) &= ~0x10000000000ULL;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
s32 Script_SetPedFlags2Bit41(u8* script) __asm__("FUN_0041e4e0");
s32 Script_SetPedFlags2Bit41(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->m_nPedFlags2 |= 0x20000000000ULL;
    } else {
        ped->m_nPedFlags2 &= ~0x20000000000ULL;
    }
    return 0;
}
#else
s32 FUN_0041e4e0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1D8) |= 0x20000000000ULL;
    } else {
        *(u64*)(ped + 0x1D8) &= ~0x20000000000ULL;
    }
    return 0;
}
#endif

s32 FUN_0041e568(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    ped[0x793] = (u8)PARAM_I(1);
    return 0;
}

#ifdef NON_MATCHING
s32 Script_SetPedFlags1E0Bit0(u8* script) __asm__("FUN_0041e5c0");
s32 Script_SetPedFlags1E0Bit0(u8* script) {
    CollectParameters(script, 2);
    CPed* ped = reinterpret_cast<CPed*>(GetPed(PARAM_I(0)));
    if (PARAM_I(1) != 0) {
        ped->m_nFlags1E0 |= 1ULL;
    } else {
        ped->m_nFlags1E0 &= ~1ULL;
    }
    return 0;
}
#else
s32 FUN_0041e5c0(u8* script) {
    CollectParameters(script, 2);
    u8* ped = GetPed(PARAM_I(0));
    if (PARAM_I(1) != 0) {
        *(u64*)(ped + 0x1E0) |= 1ULL;
    } else {
        *(u64*)(ped + 0x1E0) &= ~1ULL;
    }
    return 0;
}
#endif

__asm__(".balign 16\n");
INCLUDE_ASM("asm/nonmatchings/garages2", func_0041E648);

}
