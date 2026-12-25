#include "common.h"
#include "CPhysical.h"
#include "CarGen.h"
#include "CRunningScript.h"
#include "CEntity.h"
#include "CAutomobile.h"
#include "CCutsceneMgr.h"
#include "CBike.h"
#include "CCamera.h"
#include "CPlayerInfo.h"
#include "CModelInfo.h"
#include "CPed.h"
#include "CPool.h"
#include "CHud.h"
#include "CWeapon.h"
#include "CWorld.h"

enum {
    ANIM_STD_VAN_OPEN_DOOR_REAR_LHS = 0xAE,
    ANIM_STD_VAN_OPEN_DOOR_REAR_RHS = 0xB2,
};

extern "C" {
    extern u32 m_snTimeInMilliseconds __asm__("D_004CD104");
    extern f32 ms_fTimeStep __asm__("D_004CD110");
    extern s32 D_004CD618;
    extern u8 D_004CD61C;
    extern u8 D_004CD61D;
    extern s32 D_004CD620;
    extern u8 PlayerInFocus __asm__("D_004CD128");
    extern s32 CCarCtrl_NumRandomCars __asm__("D_0048A96C");
    extern s32 CCarCtrl_NumMissionCars __asm__("D_0048A974");
    extern s32 CCarCtrl_NumParkedCars __asm__("D_0048A978");
    extern s32 CPedType_ms_apPedType __asm__("D_0048A038");
    extern s32 CPedStats_ms_apPedStats __asm__("D_004CD320");
    extern s32 ScriptParams[] __asm__("D_0050DEF8");
    extern f32 D_0050DEFC;
    extern CVectorPad D_0051F700;
    extern u8 D_0050CB10[];
    extern void* ms_pVehiclePool __asm__("D_00487A98");
    extern s16 D_004883AC;
    extern u8 D_0051F710[];
    extern s32 TheHud __asm__("D_0048F374");
    extern u8 D_0050AB75;
    extern u8 CUserDisplay_OnscnTimer[] __asm__("D_0050AA18");
    extern s32 CTheScripts_ScriptSpace __asm__("D_0048741C");
    extern s32 gGarageMessageStartTime __asm__("D_00487434");
    extern s32 gGarageMessageEndTime __asm__("D_00487438");
    extern u8 DMAudio[] __asm__("D_00520D60");
    extern CCarGenerator D_00749168[200];
    extern CCutsceneMgr* gGameState __asm__("D_0048F820");
    extern s32 D_0048A168;
    extern s32 D_0048A678;
    extern u8 D_004CD3FA;
    extern u16 CTheScripts_NumberOfIntroTextLinesThisFrame __asm__("D_004CD3F8");
    extern u8 CTheScripts_IntroTextLines[] __asm__("D_0050D010");
    extern u8* D_00489250;
    extern void* ms_pPedPool __asm__("D_00487A94");
    extern void* ms_pObjectPool __asm__("D_00487AA4");
    extern u32 gpFrontendSource __asm__("D_0048FCB0");
    extern s32 D_004BE560[][2];
    extern s32 D_004BE2E0[];
    extern s32 D_004BE2F0[];
    extern s32 D_0050DF08;
    extern void* gTextObject __asm__("D_0048A2A0");
    extern void* gpMenuPrefs __asm__("D_0048F3D0");
    extern u8* gpModelIndices __asm__("D_0048A040");
    extern void* TheZones __asm__("D_00488C60");
    extern u8 D_004BE350[];

    void CRunningScript_CollectParameters(CRunningScript* script, u32* pIp, s16 count, s32* params) __asm__("FUN_00254b90");
    CWeapon* CWeapon_Construct(CWeapon* weap, s32 type, s32 ammo) __asm__("FUN_002c0ce8");
    void CWeapon_FireInstantHit(CWeapon* weap, CVehicle* ent, CVectorPad* pos, void* veh, void* p1, void* p2) __asm__("FUN_002c3e48");
    void CWeapon_AddGunshell(f32 scale, CVehicle* ent, CVectorPad* pos, CVector* dir) __asm__("FUN_002c5ab0");
    CRect* CRect_Ctor(CRect* r) __asm__("FUN_002bf1a8");
    CRect* CRect_Init(CRect* r, f32 left, f32 bottom, f32 right, f32 top) __asm__("FUN_002bf1d8");
    void GetScreenCoordsIfVisible(CRunningScript* script, const CVectorPad* pt, s32* out0, s32* out1, s32* out2, s32* out3) __asm__("FUN_0025b6c8");
    f32 Asin(f32 x) __asm__("FUN_0044a548");
    f32 CVectorAtan2(f32 y, f32 x) __asm__("FUN_0044a648");
    void CPhysical_AddToMovingList(CEntity* entity) __asm__("FUN_00347c28");
    void CWorld_Remove(CEntity* entity, s32 flag) __asm__("FUN_0018fa50");
    void CWorld_Add(CEntity* entity) __asm__("FUN_0018f8f8");
    s32 CWaterLevel_GetWaterLevel(f32 x, f32 y, f32 z, f32* outZ, s32 unk) __asm__("FUN_0026ee50");
    void CRopes_RegisterRope(CVehicle* veh, s32 id, CVectorPad* pos, CVehicle* target, s32 flag) __asm__("FUN_00225c20");
    s32 FUN_002af0f8(void* p);
    void CMessages_AddToPreviousBriefArray(void* text, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) __asm__("FUN_003af768");
    void MenuPrefs_Initialise(void) __asm__("FUN_00470fa8");
    bool CStuckCarCheck_IsCarStuck(void* self, s32 carHandle, CRunningScript* script) __asm__("FUN_00254b40");
    s32 AddPedsInVehicleToCollective(s32 a, s32 b, CRunningScript* script) __asm__("FUN_0025ab70");
    void CRunningScript_StoreParameters(CRunningScript* script, u32* pIp, s16 count) __asm__("FUN_00254f70");
    void CMissionCleanup_AddEntityToList(void* p, s32 handle, s32 type, void* param) __asm__("FUN_00253d80");
    CVectorPad* FindPlayerSpeed(void) __asm__("FUN_0024a238");
    f32* FindPlayerCentreOfWorldForPlayer(s32 idx);
    s32 COcclusion_IsPositionOccluded(f32 scale, CVectorPad* pos) __asm__("FUN_003fd528");
    s32 CCarCtrl_JoinCarWithRoadSystemGotoCoors(CVehicle* veh, const CVectorPad* pos, s32 flag) __asm__("FUN_0043b858");
    void CloseAllDoors(void* p) __asm__("FUN_00152908");
    void FUN_00152398(void* p);
    void OpenVehicleDoorsByLevel(void* p) __asm__("FUN_002eb058");
    void SetFrictionMoveSpeed(CVehicle* veh, const CVectorPad* speed) __asm__("FUN_003562c0");
    s32 CWorld_ProcessVerticalLine(f32 z, const CVectorPad* pos, void* outColPoint, void* outEntity, s32 b1, s32 b2, s32 b3, s32 b4, s32 b5, s32 seeThrough, void* poly, s32 ignore) __asm__("FUN_001921a0");
    void FUN_003af028(void* text, s32 a, s32 b);
    void FUN_003af240(void* text, s32 a, s32 b);
    void FUN_003af160(void* text, s32 a, u16 b, s32 c, s32 d);
    void CMessages_AddBigMessage(void* text, s32 a, u16 b) __asm__("FUN_003af508");
    void FUN_003af608(void* text, s32 a, u16 b);
    bool IsVehicleDoingStunt(CVehicle* veh, s32 checkStoppie) __asm__("FUN_003d8fe0");
    s64 CommandDetachCarDoor(CRunningScript* script) __asm__("FUN_003d9218");
    s64 CommandGetCarNextPathNodeCoords(CRunningScript* script) __asm__("FUN_003d9378");
#ifndef NON_MATCHING
    s32 FUN_00255168(CRunningScript* script, u32* pIp, s16 count);
#endif
    void CStuckCarCheck_RemoveCarFromCheck(void* p, s32 v) __asm__("FUN_00254ab0");
    void CStuckCarCheck_AddCarToCheck(f32 radius, void* self, s32 carHandle, u32 checkTime, CRunningScript* script) __asm__("FUN_002549b0");
    void FUN_00396ac0(void* p, s32 v);
    void FUN_00396b20(void* p, s32 v);
    void SetEmpireMapEntryAnimations(void* p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) __asm__("FUN_002f0128");
    void FUN_0011bc48(void* p, s32 a, s32 b, s32 c, s32 d);
    void* CVehiclePool_GetAt(void* pool, s32 handle) __asm__("FUN_004717d0");
    void ExtinguishCarFire(void* veh) __asm__("FUN_003ea548");
    void SetRGBA(CRGBA* col, u8 r, u8 g, u8 b, u8 a) __asm__("FUN_003287d8");
    CPlayerInfo* CPlayerPed_GetPlayerInfoForThisPlayerPed(void* ped) __asm__("FUN_00237fb0");
    s32 CPool_GetPedIndex(void* pool, void* item) __asm__("FUN_004701b8");
    void* CObjectPool_GetAt(void* pool, s32 handle) __asm__("FUN_00471818");
    s32 CPool_GetObjectIndex(void* pool, void* item) __asm__("FUN_00472e20");
    void* GetBoatField424(CVehicle* veh) __asm__("FUN_003f3370");
    void* GetBoatField428(void* veh) __asm__("FUN_003f3348");
    s32 CPool_GetIndex(void* pool, void* item) __asm__("FUN_00478928");
    void ComputePathSlotPoint(void* autoPilot, s32 nodeIndex, f32* out) __asm__("FUN_002d13d0");
    void CWorld_ClearCarsFromArea(f32 x1, f32 y1, f32 z1, f32 x2, f32 y2, f32 z2) __asm__("FUN_001988a8");
    void FrontendSource_Alloc(void) __asm__("FUN_00473e30");
    s32 Audio_ScaleToUnits(void* self, s32 value) __asm__("FUN_002fae30");
    void Audio_SetTrack(void* self, u8 value, s32 param3) __asm__("FUN_002fac60");
    void CarAI_TellOccupantsToLeaveCar(void* p) __asm__("FUN_0042ad80");
    void FUN_0042afd8(CVehicle* veh, void* target);
    void FUN_00137d70(void* p);
    void FUN_00152070(void* p);
    void PopBootUsingPhysics(void* p) __asm__("FUN_00152338");
    void CVisibilityPlugins_SetClumpAlpha(s32 a, s32 b) __asm__("FUN_0036ed60");
    void* FUN_0011b680(void);
    void FUN_0011b980(void* p, s32 a, s32 b, void* c);
    s32 FUN_0011b3f0(void* p, s32 a, void* b);
    void FUN_0011be20(void* p, s32 v);
    void FUN_0011bef0(void* p, s32 a, void* b, s32 c);
    void FUN_0011b6c8(void* p, s32 v, s32 t);
    void FUN_0011c158(void* p, s32 v);
    void FUN_0011b490(void* p, s32 v);
    void FUN_003af3d0(void);
    void FUN_003af468(void);
    void FUN_003af4a0(void);
    void cDMAudio_ChangeMusicMode(void* mgr, s32 mode) __asm__("FUN_002fa908");
    void CHud_Alloc(void) __asm__("FUN_00470cf8");
    void CHud_ClearBigMessages(void* mgr, s32 a, s32 b) __asm__("FUN_0031ca18");
    void CHud_ResetMessages(s32 v) __asm__("FUN_0031c968");
    void SetUnk2C14(u8* hud, s32 val) __asm__("FUN_0031f450");
    s32 GetUnk2C14(u8* hud) __asm__("FUN_0031f448");
    void PlayFrontEndSound(void* mgr, s32 soundId, s32 flag) __asm__("FUN_002fa808");
    s32 AddPedsInAreaToCollective(s32 unk, CRunningScript* script, f32 x, f32 y, f32 z, f32 radius) __asm__("FUN_0025a930");
    s32 CheckMissionZonePair(CRunningScript* script, s32 weapon, s32 classId) __asm__("FUN_00258e60");
    s32 StrCmp(const char* a, const char* b) __asm__("FUN_0045d41c");
    void FUN_0011bae0(void* p, s32 id, s32 type, const CVector* pos, f32 radius);
    void SetHideRadar(u8* hud, s32 val) __asm__("FUN_0031f458");
    void CHud_SetHelpMessage(u8* hud, s32 msg, s32 param_3, s32 param_4, s32 param_5) __asm__("FUN_0031c180");
    u32 Audio_StopMusic(void* self) __asm__("FUN_002fac20");
    void LocateGroupCommand(void* self, s32 a, void* b) __asm__("FUN_00258ed0");
    void LocateGroupCharCommand(void* self, s32 a, void* b) __asm__("FUN_002592b0");
    void LocateGroupCarCommand(void* self, s32 a, void* b) __asm__("FUN_002596e8");
    void CollectiveInAreaCheckCommand(void* self, s32 a, void* b) __asm__("FUN_00259af8");
    s32 Timer2_GetProgressTier(void) __asm__("FUN_002fa2c0");
    s32 IsPedInVehicle(void* ped) __asm__("FUN_00219d50");
    void FUN_003b08b8(void* text1, s32 arg1, u16 arg2, void* text2);
    void* FUN_0011b608(void* manager, s32 group, s32 index);
    u32 FUN_003d9470(void);
    s64 FUN_003d47e0(CRunningScript*);
    s64 FUN_003d4fc0(CRunningScript*);
    s64 FUN_003d51f8(CRunningScript*);
    s64 FUN_003d5240(CRunningScript*);
    s64 FUN_003d58d0(CRunningScript*);
    s64 FUN_003d5a68(CRunningScript*);
    s64 FUN_003d5c50(CRunningScript*);
    s64 FUN_003d6478(CRunningScript*);
    s64 FUN_003d8b38(CRunningScript*);
    s64 FUN_003d8f90(CRunningScript*);
    void FUN_003d9418(CCarGenerator*);
    void FUN_003d9430(CCarGenerator*);
    void FUN_003da400(void);
    void FUN_003da438(s32);
    void FUN_003da460(s32);
    s64 FUN_003dab38(void);
    s64 FUN_003dc440(void);
    s64 FUN_003df4b8(CRunningScript*);
    s64 FUN_003df588(CRunningScript*);
    s64 FUN_003df5c8(CRunningScript*);
    s64 FUN_003df600(CRunningScript*);
    s64 FUN_003db100(CRunningScript*);
    s64 FUN_003ddb98(CRunningScript*);
    s64 FUN_003de898(CRunningScript*);
    s64 FUN_003ddbf8(CRunningScript*);
    s64 FUN_003ddce0(CRunningScript*);
    s64 FUN_003ddd28(CRunningScript*);
    s64 FUN_003ddd78(CRunningScript*);
    s64 FUN_003ddfb0(CRunningScript*);
    s64 FUN_003de610(CRunningScript*);
    s64 FUN_003de660(CRunningScript*);
    s64 FUN_003de990(CRunningScript*);
    s64 FUN_003deae0(CRunningScript*);
    s64 FUN_003deb28(CRunningScript*);
    s64 FUN_003df1c8(void*, s32);
    s64 FUN_003df1e8(void*, s32);
    s64 FUN_003df208(void*, s32);
    s64 FUN_003df228(void*, s32);
    s64 FUN_003df3e8(void);
    s32 FindPlayerTrain(void) __asm__("FUN_0024a3e0");
    void CGameState_Alloc(void) __asm__("FUN_00472cf8");
    void CWorld_SetAllCarsCanBeDamaged(s32 toggle) __asm__("FUN_00198c78");
    void CWorld_ExtinguishAllCarFiresInArea(f32 radius, const CVector* pos) __asm__("FUN_00198d20");
    f32 CWorld_FindGroundZForCoord(f32 x, f32 y) __asm__("FUN_00196778");
    void* AllocMemory(s32 size) __asm__("FUN_002bd148");
    void* CText_Construct(void* mem) __asm__("FUN_003fb340");
    void* Text_Get(void* text, s32 key) __asm__("FUN_003fb1a8");
    void FUN_003b0130(void* text, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
    void FUN_003b03d0(void* text, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
    void FUN_003b02b8(void* text, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, u8 arg9);
    void FUN_003b05b0(void* text, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
    void FUN_003b0700(void* text, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
    s32 IsPosInCurrentZone(void* pos) __asm__("FUN_0010d458");
    void FUN_0011c040(void* p, s32 a, const CVector* pos, s32 mode, f32 heading);
    void* CVehicle_GetPassenger(CVehicle* veh, s32 seat) __asm__("FUN_003f3968");
    void FUN_00137d68(f32 val, CAutomobile* self);
    s32 FUN_0011b3a0(void* p, s32 a, void* b, s32* out1, s32* out2);
    f32 RandFloat01(void) __asm__("FUN_004080b8");
    void CPhysical_ApplyTurnForce(f32 fx, f32 fy, f32 fz, f32 px, f32 py, f32 pz, CPhysical* self) __asm__("FUN_00347e78");
    void DMAudio_PlayOneShot(f32 x, f32 y, void* audio, s32 audioEntityId, s32 soundId) __asm__("FUN_002fa458");
    void FUN_003b0990(void* text);
    void FUN_003b0c80(void* text);
    void StrCpy(char* dst, const char* src) __asm__("FUN_0045d568");
    void CDamageManager_SetDoorStatus(void* dm, s32 door, s32 status) __asm__("FUN_003f47b0");
    void CAutomobile_SetDoorDamage(CAutomobile* self, s32 nodeId, s32 door, bool noFlying) __asm__("FUN_00137ff8");
    void SetPanelDamage(CAutomobile* self, s32 nodeId, s32 panel, bool noFlying) __asm__("FUN_00137ee0");
    void FUN_0047aac8(void* p, f32 x, f32 y, f32 z);
    void SetComponentVisibility(void* veh, void* frame, s32 state) __asm__("FUN_003f2340");
    CVectorPad FindPlayerCoors(void) __asm__("FUN_0024a150");
    s32 CarGen_CheckIfWithinRangeOfAnyPlayers(CCarGenerator* gen) __asm__("FUN_003da070");
    void FUN_003da278(void);
    s32 FUN_003da360(f32, f32, f32, f32, s32, s32, s32, u8, u8, u8, u16, u16);
    void FUN_003968e8(void*, s32, u16, s32, s32, s64, s32, s32);
    void FUN_002d1e68(void*, u8);
    void* CPedPool_GetAt(void*, s32) __asm__("FUN_00471788");
    void FUN_0011b5a8(void*, void*);
    void FUN_0011b510(void*, s32, void*);
    void FUN_0011c1f8(void*, s32, s32, s32, f32);
    void FUN_0011b840(void*, s32, s32, void*);
    bool FUN_0011c2f8(void*, s32);
    s32 ActivateNearestEmpireMapEntry(u8*, f32, f32) __asm__("FUN_002efeb0");
    void FUN_003967a8(void*, s32, s32, s32);
    void FUN_00396b88(void*, s32, s32);
    void TellHeliToGoToCoors(void*, u8, f32, f32, f32) __asm__("FUN_00137c78");
    void TellPlaneToGoToCoors(void*, u8, f32, f32, f32) __asm__("FUN_00137d80");
    s64 FUN_003d34d8(CRunningScript*);
    s64 FUN_003d50a8(CRunningScript*);
    s64 FUN_003d5618(CRunningScript*);
    s64 FUN_003d5920(CRunningScript*);
    s64 FUN_003d5a08(CRunningScript*);
    s64 FUN_003d5b78(CRunningScript*);
    s64 FUN_003d65a8(CRunningScript*);
    s64 FUN_003d6990(CRunningScript*);
    s64 FUN_003d7cd0(CRunningScript*);
    s64 FUN_003d9320(CRunningScript*);
    s64 FUN_003dc488(CRunningScript*);
    s64 FUN_003ddac0(CRunningScript*);
    s64 FUN_003ddb18(CRunningScript*);
    s64 FUN_003de000(CRunningScript*);
    s64 FUN_003de6b0(CRunningScript*);
    s64 FUN_003dedd8(CRunningScript*);
    s64 FUN_003dee40(CRunningScript*);
    s64 FUN_003df248(CRunningScript*);
    s64 FUN_003df318(CRunningScript*);
    s64 FUN_003df380(CRunningScript*);
    s64 FUN_003df410(CRunningScript*);
    s64 FUN_003df4f8(CRunningScript*);
    s64 FUN_003df658(CRunningScript*);
    s64 FUN_003df7f8(CRunningScript*);
    extern s32 D_0050AA08[];
    extern u8 D_004BE1D0[];
    extern u8 D_004BE248[];
    extern u8 D_004BE290[];
    extern u8* gPedTypeMgr __asm__("D_0048F04C");
    extern u8 CTheScripts_MissionCleanUp[] __asm__("D_0050C970");
    void CHud_SetUnk18(u8* hud, s32 val) __asm__("FUN_0031c170");
    void CPlaceName_Display(void* p) __asm__("FUN_0023afb0");
    s32 CHud_GetZoneName(u8* hud) __asm__("FUN_0031f3b8");
    void CHud_SetLastZoneName(u8* hud, s32 val) __asm__("FUN_0031f3c0");
    void FormatString(char* dst, const char* fmt, ...) __asm__("FUN_0045f378");
    u32 FUN_00395e08(void* modelInfo, u32 colour);
    u32 FUN_00395ed0(void* modelInfo, u32 colour);
    u32 FUN_00395f98(void* modelInfo, u32 colour);
    u32 FUN_00396060(void* modelInfo, u32 colour);
    void CMessages_InsertNumberInString(void* text, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u16* dst) __asm__("FUN_003af9b8");
    void CAutomobile_SetBumperDamage(CAutomobile* self, s32 nodeId, s32 panel, bool noFlying) __asm__("FUN_00137e28");
    void CPedType_Alloc(void) __asm__("FUN_0046ff70");
    u32 GetRandomNumber(void) __asm__("FUN_00408058");
    s64 Mul64(u32 a, s32 b) __asm__("FUN_00443bc8");
    s32 CStreaming_Call3c9080(s32 idx) __asm__("FUN_003cc0e8");
    s32 CTheZones_GetLevelFromPosition(void* zones, const CVectorPad* pos) __asm__("FUN_00367880");
    void CTheZones_GetZoneInfoForTimeOfDay(void* zones, CVectorPad* pos, void* outZone) __asm__("FUN_00368260");
    s32 CCarCtrl_ChooseCarRating(void* zone) __asm__("FUN_00432788");
    s32 CCarCtrl_ChooseCarModel(s32 rating) __asm__("FUN_00432a38");
    s32 CStreaming_HasModelLoaded(s32 model) __asm__("FUN_003cba78");
    void CStreaming_RequestModel(s32 model, s32 flags, void* name) __asm__("FUN_003cb900");
    f32 CWorld_FindGroundZFor3DCoord(f32 x, f32 y, f32 z, s32* found) __asm__("FUN_001967f8");
    void* CVehicle_NewFromPool(s32 size) __asm__("FUN_003e68e0");
    void* CBike_Construct(void* mem, s32 model, s32 createdBy) __asm__("FUN_00335298");
    void* CAutomobile_Construct(void* mem, s32 model, s32 createdBy, s32 flag) __asm__("FUN_001337f0");
    void* CEmpireAircraft_Construct(void* mem, s32 model, s32 createdBy) __asm__("FUN_002e62e8");
    void* FUN_003f4c68(void* mem, s32 model, s32 createdBy);
    void* CBmx_Construct(void* mem, s32 model, s32 createdBy) __asm__("FUN_0024ebc8");
    void* CHeli_Construct(void* mem, s32 model, s32 createdBy) __asm__("FUN_00401b58");
    void* FUN_0019c200(void* mem, s32 model, s32 createdBy);
    void CTheScripts_ClearSpaceForMissionEntity(const CVectorPad* pos, CEntity* entity, CRunningScript* script) __asm__("FUN_0025a428");
    void CCarCtrl_JoinCarWithRoadSystem(CVehicle* veh) __asm__("FUN_0043b580");
    s32 CarGen_CheckForBlockage(CCarGenerator* gen, s32 modelIndex) __asm__("FUN_003d9e08");
}

struct VehicleColourTableMgr {
    u8 m_pad00[0x0C];
    u8* m_pColourTable;
};

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_ChangeCarColour(CRunningScript* script) __asm__("FUN_003d2970");
s64 ScriptCmd_ChangeCarColour(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    s32 color1 = ScriptParams[1];
    s32 color2 = ScriptParams[2];
    char errorBuf[256];
    if (color1 >= 0x100 || color2 >= 0x100) {
        FormatString(errorBuf, reinterpret_cast<const char*>(D_004BE1D0), 0x100);
    }

    if (gPedTypeMgr == NULL) {
        CPedType_Alloc();
    }
    VehicleColourTableMgr* mgr = reinterpret_cast<VehicleColourTableMgr*>(gPedTypeMgr);
    u8* entry1 = mgr->m_pColourTable + (color1 + 0x80) * 3;
    CRGBA primaryColor;
    SetRGBA(&primaryColor, entry1[0], entry1[1], entry1[2], 0xFF);
    vehicle->m_aColIndices1[0] = primaryColor.r;
    vehicle->m_aColIndices1[1] = primaryColor.g;
    vehicle->m_aColIndices1[2] = primaryColor.b;
    vehicle->m_aColIndices1[3] = primaryColor.a;

    if (gPedTypeMgr == NULL) {
        CPedType_Alloc();
    }
    mgr = reinterpret_cast<VehicleColourTableMgr*>(gPedTypeMgr);
    u8* entry2 = mgr->m_pColourTable + (color2 + 0x80) * 3;
    CRGBA secondaryColor;
    SetRGBA(&secondaryColor, entry2[0], entry2[1], entry2[2], 0xFF);
    vehicle->m_aColIndices2[0] = secondaryColor.r;
    vehicle->m_aColIndices2[1] = secondaryColor.g;
    vehicle->m_aColIndices2[2] = secondaryColor.b;
    vehicle->m_aColIndices2[3] = secondaryColor.a;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2970);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s64 ScriptCmd_ArmCarWithBomb(CRunningScript* script) __asm__("FUN_003d2af8");
s64 ScriptCmd_ArmCarWithBomb(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* veh = (CAutomobile*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->m_nBombType = (u8)ScriptParams[1] & 7;
    veh->m_pBombRigger = FindPlayerPed();
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2af8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarFixedColour(CRunningScript* script) __asm__("FUN_003d2b80");
s64 ScriptCmd_SetCarFixedColour(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->m_bFixedColour = (ScriptParams[1] == 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2b80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d2c00(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_BOAT);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2c00);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarOnlyDamagedByPlayer(CRunningScript* script) __asm__("FUN_003d2cd8");
s64 ScriptCmd_SetCarOnlyDamagedByPlayer(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        veh->m_nFlags &= ~0x40000000ULL;
    } else {
        veh->m_nFlags |= 0x40000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2cd8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarProofs(CRunningScript* script) __asm__("FUN_003d2d58");
s64 ScriptCmd_SetCarProofs(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        veh->m_nFlags &= ~0x4000000ULL;
    } else {
        veh->m_nFlags |= 0x4000000ULL;
    }
    if (ScriptParams[2] == 0) {
        veh->m_nFlags &= ~0x8000000ULL;
    } else {
        veh->m_nFlags |= 0x8000000ULL;
    }
    if (ScriptParams[3] == 0) {
        veh->m_nFlags &= ~0x40000ULL;
    } else {
        veh->m_nFlags |= 0x40000ULL;
    }
    if (ScriptParams[4] == 0) {
        veh->m_nFlags &= ~0x10000000ULL;
    } else {
        veh->m_nFlags |= 0x10000000ULL;
    }
    if (ScriptParams[5] == 0) {
        veh->m_nFlags &= ~0x20000000ULL;
    } else {
        veh->m_nFlags |= 0x20000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2d58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_IsCarInWater(CRunningScript* script) __asm__("FUN_003d2e98");
s64 ScriptCommand_IsCarInWater(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    bool isInWater = (vehicle != NULL) && (vehicle->m_bIsInWater != 0);
    script->UpdateCompareFlag(isInWater);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2e98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_CarGotoCoordinatesAccurate(CRunningScript* script) __asm__("FUN_003d2f80");
s64 ScriptCommand_CarGotoCoordinatesAccurate(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 x = *reinterpret_cast<f32*>(&ScriptParams[1]);
    f32 y = *reinterpret_cast<f32*>(&ScriptParams[2]);
    f32 z = *reinterpret_cast<f32*>(&ScriptParams[3]);
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    z += vehicle->GetDistanceFromCentreOfMassToBaseOfModel();
    if (vehicle->AutoPilot.m_nCarMission >= MISSION_GOTOCOORDS_ACCURATE &&
        vehicle->AutoPilot.m_nCarMission < MISSION_GOTO_COORDS_STRAIGHT_ACCURATE + 1) {
        f32 dx = vehicle->AutoPilot.m_vecDestinationCoors.x - x;
        f32 dy = vehicle->AutoPilot.m_vecDestinationCoors.y - y;
        f32 dz = vehicle->AutoPilot.m_vecDestinationCoors.z - z;
        if (dx * dx + dy * dy + dz * dz < 0.1f * 0.1f) {
            return 0;
        }
    }
    CVectorPad dest;
    dest.x = x;
    dest.y = y;
    dest.z = z;
    vehicle->AutoPilot.m_nCarMission = (CCarCtrl_JoinCarWithRoadSystemGotoCoors(vehicle, &dest, 0) != 0)
        ? MISSION_GOTO_COORDS_STRAIGHT_ACCURATE
        : MISSION_GOTOCOORDS_ACCURATE;
    vehicle->m_nFlags = (vehicle->m_nFlags & ~0x1F1ULL) | 0x30ULL;
    vehicle->m_bEngineOn = true;
    if (vehicle->AutoPilot.m_nCruiseSpeed < 2) {
        vehicle->AutoPilot.m_nCruiseSpeed = 1;
    }
    vehicle->AutoPilot.m_nAntiReverseTimer = m_snTimeInMilliseconds;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d2f80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_IsCarOnScreen(CRunningScript* script) __asm__("FUN_003d3150");
s64 ScriptCommand_IsCarOnScreen(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CBaseModelInfo* model = CModelInfo::ms_modelInfoPtrs[vehicle->m_nModelIndex];
    CColModel* colModel = model->GetColModel();
    const CVector& center = colModel->m_boundSphere.m_vecCenter;
    CVectorPad pos;
    pos.x = vehicle->m_matrix.right.x * center.x +
            vehicle->m_matrix.up.x * center.y +
            vehicle->m_matrix.at.x * center.z +
            vehicle->m_matrix.pos.x;
    pos.y = vehicle->m_matrix.right.y * center.x +
            vehicle->m_matrix.up.y * center.y +
            vehicle->m_matrix.at.y * center.z +
            vehicle->m_matrix.pos.y;
    pos.z = vehicle->m_matrix.right.z * center.x +
            vehicle->m_matrix.up.z * center.y +
            vehicle->m_matrix.at.z * center.z +
            vehicle->m_matrix.pos.z;
    bool visible = TheCamera.IsSphereVisible(colModel->m_boundSphere.m_fRadius, &pos,
                                             &TheCamera.m_cameraMatrix);
    script->UpdateCompareFlag(visible);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3150);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_BoatGotoCoords(CRunningScript* script) __asm__("FUN_003d3330");
s64 ScriptCommand_BoatGotoCoords(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 x = *reinterpret_cast<f32*>(&ScriptParams[1]);
    f32 y = *reinterpret_cast<f32*>(&ScriptParams[2]);
    f32 z = *reinterpret_cast<f32*>(&ScriptParams[3]);
    if (z == -100.0f || z <= -250.0f) {
        CWaterLevel_GetWaterLevel(x, y, z, &z, 0);
    }
    vehicle->AutoPilot.m_vecDestinationCoors.x = x;
    vehicle->AutoPilot.m_nCarMission = MISSION_GOTOCOORDS_ASTHECROWSWIMS;
    vehicle->AutoPilot.m_vecDestinationCoors.y = y;
    vehicle->AutoPilot.m_vecDestinationCoors.z = z;
    vehicle->m_nEntityStatus = STATUS_PHYSICS;
    vehicle->m_bEngineOn = true;
    if (vehicle->AutoPilot.m_nCruiseSpeed < 2) {
        vehicle->AutoPilot.m_nCruiseSpeed = 1;
    }
    vehicle->AutoPilot.m_nAntiReverseTimer = m_snTimeInMilliseconds;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3330);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s64 ScriptCommand_BoatStop(CRunningScript* script) __asm__("FUN_003d3450");
s64 ScriptCommand_BoatStop(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    vehicle->AutoPilot.m_nCarMission = MISSION_NONE;
    vehicle->m_bEngineOn = false;
    vehicle->m_nEntityStatus = STATUS_PHYSICS;
    vehicle->AutoPilot.m_nCruiseSpeed = 0;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3450);
#endif

#ifdef NON_MATCHING
s64 ScriptCommand_SetBoatCruiseSpeed(CRunningScript* script) __asm__("FUN_003d34d8");
s64 ScriptCommand_SetBoatCruiseSpeed(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    vehicle->AutoPilot.m_nCruiseSpeed =
        static_cast<s8>(static_cast<s32>(*reinterpret_cast<f32*>(&ScriptParams[1])));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d34d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s64 Command_GetCarSpeed(CRunningScript* script) __asm__("FUN_003d3538");
s64 Command_GetCarSpeed(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 speedX = vehicle->m_vecFrictionMoveSpeed.x;
    f32 speedY = vehicle->m_vecFrictionMoveSpeed.y;
    f32 speedZ = vehicle->m_vecFrictionMoveSpeed.z;
    f32 speed = CVectorSqrt(speedX * speedX + speedY * speedY + speedZ * speedZ) * 50.0f;
    f32 forwardDot = speedX * vehicle->m_matrix.up.x + speedY * vehicle->m_matrix.up.y +
                     speedZ * vehicle->m_matrix.up.z;
    if (forwardDot < 0.0f) {
        speed = -speed;
    }
    *reinterpret_cast<f32*>(&ScriptParams[0]) = speed;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3538);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s64 Command_GetCarForwardX(CRunningScript* script) __asm__("FUN_003d3628");
s64 Command_GetCarForwardX(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 forwardX = vehicle->m_matrix.up.x;
    f32 forwardY = vehicle->m_matrix.up.y;
    *reinterpret_cast<f32*>(&ScriptParams[0]) =
        forwardX / CVectorSqrt(forwardX * forwardX + forwardY * forwardY);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3628);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s64 Command_GetCarForwardY(CRunningScript* script) __asm__("FUN_003d36c0");
s64 Command_GetCarForwardY(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 forwardX = vehicle->m_matrix.up.x;
    f32 forwardY = vehicle->m_matrix.up.y;
    *reinterpret_cast<f32*>(&ScriptParams[0]) =
        forwardY / CVectorSqrt(forwardX * forwardX + forwardY * forwardY);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d36c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ProcessHasCarBeenDamagedByWeapon(CRunningScript* script) __asm__("FUN_003d3758");
s64 ProcessHasCarBeenDamagedByWeapon(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    s32 weapon = ScriptParams[1];
    bool flag = false;
    if (entity != NULL) {
        if (static_cast<u32>(weapon - 0x31) < 2U) {
            flag = CheckMissionZonePair(script, entity->m_nLastWeaponDamaged, weapon) != 0;
        } else {
            flag = entity->m_nLastWeaponDamaged == weapon;
        }
    }
    script->UpdateCompareFlag(flag);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3758);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s64 ProcessSetBikeFlag420(CRunningScript* script) __asm__("FUN_003d3868");
s64 ProcessSetBikeFlag420(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CBike* bike = static_cast<CBike*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0)
        bike->BikeFlags420() &= ~0x400000000ULL;
    else
        bike->BikeFlags420() |= 0x400000000ULL;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3868);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ProcessGetRandomCarOfTypeInArea(CRunningScript* script) __asm__("FUN_003d38f0");
s64 ProcessGetRandomCarOfTypeInArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    CPool* pool = static_cast<CPool*>(ms_pVehiclePool);
    s32 handle = -1;
    for (s32 i = pool->m_nSize - 1; i != -1 && handle == -1; i--) {
        CVehicle* veh = static_cast<CVehicle*>(pool->GetSlotRaw(i, 0x8C0));
        if (veh == NULL) {
            continue;
        }
        if (veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_CAR ||
            veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_BIKE) {
            if (!veh->m_bIsLawEnforcer &&
                (veh->m_nModelIndex == ScriptParams[4] || ScriptParams[4] < 0) &&
                veh->m_nVehicleCreatedBy == RANDOM_VEHICLE &&
                veh->IsWithinArea(*reinterpret_cast<f32*>(&ScriptParams[0]),
                                  *reinterpret_cast<f32*>(&ScriptParams[1]),
                                  *reinterpret_cast<f32*>(&ScriptParams[2]),
                                  *reinterpret_cast<f32*>(&ScriptParams[3]))) {
                handle = CPool_GetIndex(ms_pVehiclePool, veh);
                veh->m_nVehicleCreatedBy = MISSION_VEHICLE;
                CCarCtrl_NumMissionCars++;
                CCarCtrl_NumRandomCars--;
                if (script->m_bIsMissionScript != 0) {
                    CMissionCleanup_AddEntityToList(CTheScripts_MissionCleanUp, handle, 1, script);
                }
            }
        }
    }
    ScriptParams[0] = handle;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d38f0);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_CarSetTarget(CRunningScript* script) __asm__("FUN_003d3ae0");
s64 ScriptCmd_CarSetTarget(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CVehicle* target = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    FUN_0042afd8(veh, target);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3ae0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarBigWheels(CRunningScript* script) __asm__("FUN_003d3b58");
s64 ScriptCmd_SetCarBigWheels(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0)
        veh->m_bBigWheels = 0;
    else
        veh->m_bBigWheels = 1;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3b58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarEntityFlag19(CRunningScript* script) __asm__("FUN_003d3be0");
s64 ScriptCmd_SetCarEntityFlag19(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0)
        veh->m_nFlags &= ~0x80000ULL;
    else
        veh->m_nFlags |= 0x80000ULL;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3be0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d3c60(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] != 0) {
        cDMAudio_ChangeMusicMode(DMAudio, 1);
    } else {
        cDMAudio_ChangeMusicMode(DMAudio, 0);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3c60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 Script_SwitchCarSiren(CRunningScript* script) __asm__("FUN_003d3cc8");
s64 Script_SwitchCarSiren(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->m_bSirenOrAlarm = (ScriptParams[1] != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3cc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 Script_SetCarWaterTight(CRunningScript* script) __asm__("FUN_003d3d48");
s64 Script_SetCarWaterTight(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    if (veh->m_vehType == 0 || veh->m_vehType == 6) {
        veh->m_bWaterTight = (ScriptParams[1] != 0);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3d48);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 Script_TurnCarToFaceCoord(CRunningScript* script) __asm__("FUN_003d3df8");
s64 Script_TurnCarToFaceCoord(CRunningScript* script) {
    const f32 kTwoPi = 6.2831855f;
    const f32 kHalfPi = 1.5707964f;
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    union {
        s32 i;
        f32 f;
    } targetX, targetY;
    targetX.i = ScriptParams[1];
    targetY.i = ScriptParams[2];
    f32 angle = CVectorAtan2(
        veh->m_matrix.pos.y - targetY.f,
        veh->m_matrix.pos.x - targetX.f);
    if (angle < 0.0f) {
        angle += kTwoPi;
    }
    angle += kHalfPi;
    if (angle > kTwoPi) {
        angle -= kTwoPi;
    }
    veh->SetHeading(angle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3df8);
#endif

#ifdef NON_MATCHING
s64 FUN_003d3f20(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CEntity* veh = (CEntity*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->m_nEntityStatus = ScriptParams[1] & 0x1F;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3f20);
#endif

#ifdef NON_MATCHING
s64 FUN_003d3f98(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->m_bTakeLessDamage = (ScriptParams[1] != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d3f98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 Command_ClearAreaOfCars(CRunningScript* script) __asm__("FUN_003d4030");
s64 Command_ClearAreaOfCars(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    f32* params = reinterpret_cast<f32*>(ScriptParams);
    f32 x1 = params[0];
    f32 y1 = params[1];
    f32 z1 = params[2];
    f32 x2 = params[3];
    f32 y2 = params[4];
    f32 z2 = params[5];
    if (x2 < x1) {
        f32 tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y2 < y1) {
        f32 tmp = y1;
        y1 = y2;
        y2 = tmp;
    }
    if (z2 < z1) {
        f32 tmp = z1;
        z1 = z2;
        z2 = tmp;
    }
    CWorld_ClearCarsFromArea(x1, y1, z1, x2, y2, z2);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4030);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 Command_CreateRandomCarForCarPark(CRunningScript* script) __asm__("FUN_003d40d8");
s64 Command_CreateRandomCarForCarPark(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    if (CCarCtrl_NumRandomCars >= 30) {
        return 0;
    }

    u16 attempts = 0;
    s32 cursor = static_cast<s32>((Mul64(GetRandomNumber(), 20) << 1) >> 32);
    bool bCheckPlane = true;
    s32 model = -1;
    do {
        model = CStreaming_Call3c9080(cursor);
        if (bCheckPlane && model != -1) {
            if (CModelInfo::IsPlaneModel(model)) {
                bCheckPlane = false;
                model = -1;
            }
        }
        if (model != -1) {
            if ((!CModelInfo::IsCarModel(model) && !CModelInfo::IsPlaneModel(model)) ||
                model == 0xD1) {
                model = -1;
            } else {
                switch (model) {
                case -0x3C0:
                case 0xAC:
                case 0xAF:
                case 0xB0:
                case 0xB4:
                case 0xC0:
                case 0xC3:
                case 0xC4:
                case 0xC7:
                case 0xC9:
                case 0xCB:
                case 0xCE:
                case 0xD2:
                case 0xD3:
                case 0xD4:
                case 0xDF:
                case 0xE0:
                case 0xE2:
                case 0xE5:
                case 0xFD:
                case 0xFE:
                case 0x10E:
                case 0x10F:
                case 0x110:
                case 0x114:
                    break;
                default:
                    model = -1;
                    break;
                }
            }
        }

        attempts++;
        cursor++;
        if (cursor >= 20) {
            cursor = 0;
        }
        if (attempts < 20 && model == -1) {
            continue;
        }
        break;
    } while (true);

    if (model == -1) {
        return 0;
    }

    CVehicle* veh;
    if (CModelInfo::IsPlaneModel(model)) {
        CBike* bike = static_cast<CBike*>(CBike_Construct(CVehicle_NewFromPool(0x6C0), model, RANDOM_VEHICLE));
        bike->BikeFlags64() |= 0x200000000ULL;
        veh = bike;
    } else {
        veh = static_cast<CVehicle*>(CAutomobile_Construct(CVehicle_NewFromPool(0x820), model, RANDOM_VEHICLE, 1));
    }

    f32* params = reinterpret_cast<f32*>(ScriptParams);
    f32 x = params[0];
    f32 y = params[1];
    f32 z = params[2] + veh->GetHeightAboveRoad();
    f32 angle = params[3];
    CVectorPad pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    veh->SetPosn(x, y, z);
    veh->SetHeading(angle * 0.017453294f);
    CTheScripts_ClearSpaceForMissionEntity(&pos, veh, script);

    veh->m_bIsLocked = 0;
    veh->m_nFlags = (veh->m_nFlags & ~0x1F0ULL) | 0x40ULL;
    veh->m_nFlags268 |= 0x20ULL;
    CCarCtrl_JoinCarWithRoadSystem(veh);

    veh->AutoPilot.m_aPathNodeInfo[0].m_nLane = 0;
    veh->AutoPilot.m_nCruiseSpeed = 9;
    veh->AutoPilot.m_fMaxTrafficSpeed = 9.0f;
    veh->AutoPilot.m_nCarMission = MISSION_NONE;
    veh->AutoPilot.m_nTempAction = TEMPACT_NONE;
    veh->AutoPilot.m_nDrivingStyle = DRIVINGSTYLE_STOP_FOR_CARS;
    veh->AutoPilot.m_nextPathNode.m_nLane = 0;
    veh->AutoPilot.m_aPathNodeInfo[2].m_nLane = 0;
    veh->AutoPilot.m_aPathNodeInfo[1].m_nLane = 0;
    veh->m_bEngineOn = 0;

    veh->m_nZoneLevel = static_cast<s8>(CTheZones_GetLevelFromPosition(TheZones, &pos));
    CWorld_Add(veh);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d40d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d4688(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->m_bIsDamaged);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4688);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d4768(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CStuckCarCheck_AddCarToCheck(*(f32*)&ScriptParams[1], (void*)D_0050CB10, ScriptParams[0], ScriptParams[2], script);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4768);
#endif

s64 FUN_003d47e0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CStuckCarCheck_RemoveCarFromCheck(D_0050CB10, ScriptParams[0]);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 Command_IsCarStuck(CRunningScript* script) __asm__("FUN_003d4828");
s64 Command_IsCarStuck(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    bool bStuck = CStuckCarCheck_IsCarStuck(D_0050CB10, ScriptParams[0], script);
    script->UpdateCompareFlag(bStuck);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4828);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarNotDamagedUpsideDown(CRunningScript* script) __asm__("FUN_003d4908");
s64 ScriptCmd_SetCarNotDamagedUpsideDown(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    veh->m_bNotDamagedUpsideDown = (ScriptParams[1] != 0) ? 1 : 0;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4908);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d4990(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CRunningScript_StoreParameters(script, &script->m_nIp, 2);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4990);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetTrafficModeAndClearRadius(CRunningScript* script) __asm__("FUN_003d4a00");
s64 ScriptCmd_SetTrafficModeAndClearRadius(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0) {
        CWorld_SetAllCarsCanBeDamaged(0);
        CVectorPad pos = FindPlayerCoors();
        CWorld_ExtinguishAllCarFiresInArea(4000.0f, reinterpret_cast<const CVector*>(&pos));
    } else {
        CWorld_SetAllCarsCanBeDamaged(1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4a00);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetCarCanBeDamaged(CRunningScript* script) __asm__("FUN_003d4a70");
s64 ScriptCmd_SetCarCanBeDamaged(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        ExtinguishCarFire(veh);
        veh->m_bCanBeDamaged = false;
    } else {
        veh->m_bCanBeDamaged = true;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4a70);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_GetOffsetFromCarInWorldCoords(CRunningScript* script) __asm__("FUN_003d4b38");
s64 ScriptCmd_GetOffsetFromCarInWorldCoords(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32* scriptParamsFloat = reinterpret_cast<f32*>(ScriptParams);
    f32 offsetX = scriptParamsFloat[1];
    f32 offsetY = scriptParamsFloat[2];
    f32 offsetZ = scriptParamsFloat[3];
    const CMatrix& mat = vehicle->m_matrix;
    f32 worldX = mat.right.x * offsetX + mat.up.x * offsetY + mat.at.x * offsetZ + mat.pos.x;
    f32 worldY = mat.right.y * offsetX + mat.up.y * offsetY + mat.at.y * offsetZ + mat.pos.y;
    f32 worldZ = mat.right.z * offsetX + mat.up.z * offsetY + mat.at.z * offsetZ + mat.pos.z;
    scriptParamsFloat[0] = worldX;
    scriptParamsFloat[1] = worldY;
    scriptParamsFloat[2] = worldZ;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4b38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarZoneParam(CRunningScript* script) __asm__("FUN_003d4cb0");
s64 ScriptCmd_SetCarZoneParam(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 zoneIndex = ScriptParams[1];
    if (zoneIndex != -1) {
        zoneIndex = Audio_ScaleToUnits(DMAudio, zoneIndex);
        ScriptParams[1] = zoneIndex;
    }
    if (gpFrontendSource == 0) {
        FrontendSource_Alloc();
    }
    Audio_SetTrack(DMAudio, static_cast<u8>(ScriptParams[0]), zoneIndex);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4cb0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarTraction(CRunningScript* script) __asm__("FUN_003d4d40");
s64 ScriptCmd_SetCarTraction(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32* scriptParamsFloat = reinterpret_cast<f32*>(ScriptParams);
    f32 traction = scriptParamsFloat[1];
    if (vehicle->m_vehType == 6) {
        static_cast<CBike*>(vehicle)->m_fTraction = traction;
    } else {
        static_cast<CAutomobile*>(vehicle)->m_fTraction = traction;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4d40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetCarStayInCurrentLevel(CRunningScript* script) __asm__("FUN_003d4db8");
s64 ScriptCmd_SetCarStayInCurrentLevel(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->AutoPilot.m_nFlags &= ~0x40000ULL;
    } else {
        vehicle->AutoPilot.m_nFlags |= 0x40000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4db8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_IsCarPassengerSeatFree(CRunningScript* script) __asm__("FUN_003d4e50");
s64 ScriptCmd_IsCarPassengerSeatFree(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    bool isSeatFree = false;
    if (ScriptParams[1] < static_cast<s32>(vehicle->m_nMaxPassengers)) {
        isSeatFree = CVehicle_GetPassenger(vehicle, ScriptParams[1]) == NULL;
    }
    script->UpdateCompareFlag(isSeatFree);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4e50);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_GetCarModel(CRunningScript* script) __asm__("FUN_003d4f48");
s64 ScriptCmd_GetCarModel(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CEntity* vehicle = static_cast<CEntity*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    ScriptParams[0] = vehicle->m_nModelIndex;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4f48);
#endif

#ifdef NON_MATCHING
s64 FUN_003d4fc0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CarAI_TellOccupantsToLeaveCar(p);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d4fc0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandSetCarStayInFastLane(CRunningScript* script) __asm__("FUN_003d5010");
s64 CommandSetCarStayInFastLane(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    vehicle->AutoPilot.m_bStayInFastLane = (ScriptParams[1] == 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5010);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandClearCarLastWeaponDamage(CRunningScript* script) __asm__("FUN_003d50a8");
s64 CommandClearCarLastWeaponDamage(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    if (vehicle != NULL) {
        vehicle->m_nLastWeaponDamaged = -1;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d50a8);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandGetDriverOfCar(CRunningScript* script) __asm__("FUN_003d5100");
s64 CommandGetDriverOfCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    if (vehicle->m_pDriver == NULL) {
        ScriptParams[0] = -1;
    } else {
        ScriptParams[0] = CPool_GetPedIndex(ms_pPedPool, vehicle->m_pDriver);
    }
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5100);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarTempAction(CRunningScript* script) __asm__("FUN_003d5188");
s64 CommandSetCarTempAction(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CAutoPilot& autoPilot = vehicle->AutoPilot;
    autoPilot.m_nTempAction = static_cast<u8>(ScriptParams[1]);
    autoPilot.m_nTimeTempAction = m_snTimeInMilliseconds + static_cast<u32>(ScriptParams[2]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5188);
#endif

s64 FUN_003d51f8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    D_004883AC = (s16)*(f32*)&ScriptParams[0];
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandSetCarRouteSeed(CRunningScript* script) __asm__("FUN_003d5240");
s64 CommandSetCarRouteSeed(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    vehicle->m_nRouteSeed = static_cast<s16>(ScriptParams[1]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5240);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandSetCarAutomobileFlag47(CRunningScript* script) __asm__("FUN_003d5298");
s64 CommandSetCarAutomobileFlag47(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* vehicle = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->m_nAutomobileFlags &= ~0x800000000000ULL;
    } else {
        vehicle->m_nAutomobileFlags |= 0x800000000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5298);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_IsCarOnFire(CRunningScript* script) __asm__("FUN_003d5328");
s64 ScriptCmd_IsCarOnFire(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    bool isOnFire = (vehicle->m_pCarFire != NULL);
    if (vehicle->m_vehType == 0 &&
        static_cast<CAutomobile*>(vehicle)->m_damageManager.GetEngineStatus() >= ENGINE_STATUS_ON_FIRE) {
        isOnFire = true;
    }
    if (vehicle->m_fHealth < 250.0f) {
        isOnFire = true;
    }
    script->UpdateCompareFlag(isOnFire);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5328);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_IsCarTyreBurst(CRunningScript* script) __asm__("FUN_003d5450");
s64 ScriptCmd_IsCarTyreBurst(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    bool isBurst = false;
    if (vehicle->m_vehType == 6) {
        CBike* bike = static_cast<CBike*>(vehicle);
        if (ScriptParams[1] == 4) {
            for (s32 wheel = 0; wheel < 2; wheel++) {
                if (bike->m_anWheelStatus[wheel] == WHEEL_STATUS_BURST) {
                    isBurst = true;
                }
            }
        } else {
            if (ScriptParams[1] == 2) {
                ScriptParams[1] = 0;
            } else if (ScriptParams[1] == 3) {
                ScriptParams[1] = 1;
            }
            isBurst = bike->m_anWheelStatus[ScriptParams[1]] == WHEEL_STATUS_BURST;
        }
    } else {
        CAutomobile* car = static_cast<CAutomobile*>(vehicle);
        if (ScriptParams[1] == 4) {
            for (s32 wheel = 0; wheel < 4; wheel++) {
                if (car->m_damageManager.GetWheelStatus(wheel) == WHEEL_STATUS_BURST) {
                    isBurst = true;
                }
            }
        } else {
            isBurst = car->m_damageManager.GetWheelStatus(ScriptParams[1]) == WHEEL_STATUS_BURST;
        }
    }
    script->UpdateCompareFlag(isBurst);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5450);
#endif

#ifdef NON_MATCHING
s64 FUN_003d5618(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    void* p = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    TellHeliToGoToCoors(p, (u8)ScriptParams[4], *(f32*)&ScriptParams[1], *(f32*)&ScriptParams[2], *(f32*)&ScriptParams[3]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5618);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarForwardSpeed(CRunningScript* script) __asm__("FUN_003d5680");
s64 ScriptCmd_SetCarForwardSpeed(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 speedScale = D_0050DEFC * (1.0f / 60.0f);
    CVectorPad speed;
    speed.x = speedScale * vehicle->m_matrix.up.x;
    speed.y = speedScale * vehicle->m_matrix.up.y;
    speed.z = speedScale * vehicle->m_matrix.up.z;
    SetFrictionMoveSpeed(vehicle, &speed);
    tHandlingData* handling = static_cast<tHandlingData*>(vehicle->m_pHandlingData);
    if ((handling->m_nModelFlags & 0x2000000) != 0 && vehicle->m_vehType == 0) {
        static_cast<CAutomobile*>(vehicle)->m_aWheelSkidUnk[1] = 0.22f;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5680);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarFlag268Bit7(CRunningScript* script) __asm__("FUN_003d5758");
s64 CommandSetCarFlag268Bit7(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        veh->m_nFlags268 &= ~0x80ULL;
    } else {
        veh->m_nFlags268 |= 0x80ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5758);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarHeadingNormalized(CRunningScript* script) __asm__("FUN_003d57d8");
s64 CommandSetCarHeadingNormalized(CRunningScript* script) {
    const f32 degToRad = 0.017453294f;
    const f32 twoPi = 6.2831855f;
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 angle = (D_0050DEFC - 90.0f) * degToRad;
    while (angle < 0.0f) {
        angle += twoPi;
    }
    while (angle > twoPi) {
        angle -= twoPi;
    }
    FUN_00137d68(angle, veh);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d57d8);
#endif

#ifdef NON_MATCHING
s64 FUN_003d58d0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    FUN_00137d70(p);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d58d0);
#endif

#ifdef NON_MATCHING
s64 FUN_003d5920(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    void* p = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    TellPlaneToGoToCoors(p, (u8)ScriptParams[4], *(f32*)&ScriptParams[1], *(f32*)&ScriptParams[2], *(f32*)&ScriptParams[3]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5920);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarFlag268Bit8(CRunningScript* script) __asm__("FUN_003d5988");
s64 CommandSetCarFlag268Bit8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        veh->m_nFlags268 &= ~0x100ULL;
    } else {
        veh->m_nFlags268 |= 0x100ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5988);
#endif

#ifdef NON_MATCHING
s64 FUN_003d5a08(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    u8* p = (u8*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    FUN_002d1e68(p + 0x180, (u8)ScriptParams[1]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5a08);
#endif

#ifdef NON_MATCHING
s64 FUN_003d5a68(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    FUN_00152070(p);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5a68);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_BurstCarTyre(CRunningScript* script) __asm__("FUN_003d5ab8");
s64 ScriptCmd_BurstCarTyre(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (vehicle->m_vehType == 6) {
        if (ScriptParams[1] == 2) {
            ScriptParams[1] = 0;
        } else if (ScriptParams[1] == 3) {
            ScriptParams[1] = 1;
        }
    }
    vehicle->BurstTyre(static_cast<u8>(ScriptParams[1]), 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5ab8);
#endif

#ifdef NON_MATCHING
s64 FUN_003d5b78(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    D_00489250[6] = (s8)ScriptParams[1];
    D_00489250[7] = (s8)ScriptParams[2];
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5b78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_UpdateVehicleTypeState(CRunningScript* script) __asm__("FUN_003d5bd0");
s64 ScriptCmd_UpdateVehicleTypeState(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    s32 vehType = vehicle->m_vehType;
    if (vehType == 0) {
        CloseAllDoors(vehicle);
        FUN_00152398(vehicle);
    } else if (vehType == 4) {
        OpenVehicleDoorsByLevel(vehicle);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5bd0);
#endif

#ifdef NON_MATCHING
s64 FUN_003d5c50(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    PopBootUsingPhysics(p);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5c50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetVehicleFrozen(CRunningScript* script) __asm__("FUN_003d5ca0");
s64 ScriptCmd_SetVehicleFrozen(CRunningScript* script) {
    typedef void (*VehicleVtblFn)(CVehicle*);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->m_nPhysicalFlags &= 0xBFFFFFFBFFFFFFFFULL;
        if (IsPosInCurrentZone(&vehicle->m_matrix.pos) == 0) {
            vehicle->m_nFlags &= 0xFFEFFFFFFFFFFFFFULL;
            VehicleVtblFn* vtable = static_cast<VehicleVtblFn*>(vehicle->m_vtable);
            vtable[0x58 / 4](vehicle);
        }
    } else {
        vehicle->m_nPhysicalFlags |= 0x4000000400000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5ca0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_HasCarBeenDamagedByChar(CRunningScript* script) __asm__("FUN_003d5da0");
s64 ScriptCommand_HasCarBeenDamagedByChar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CPed* ped = (CPed*)CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    bool damaged = false;
    if (vehicle != NULL && vehicle->m_pLastDamageEntity != NULL) {
        damaged = vehicle->m_pLastDamageEntity == ped;
        if (IsPedInVehicle(ped) != 0) {
            if (vehicle->m_pLastDamageEntity == ped->m_pMyVehicle) {
                damaged = true;
            }
        }
    }
    script->UpdateCompareFlag(damaged);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5da0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_HasCarBeenDamagedByCar(CRunningScript* script) __asm__("FUN_003d5ee0");
s64 ScriptCommand_HasCarBeenDamagedByCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CVehicle* otherVehicle = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    bool damaged = false;
    if (vehicle != NULL && vehicle->m_pLastDamageEntity != NULL) {
        damaged = vehicle->m_pLastDamageEntity == otherVehicle;
    }
    script->UpdateCompareFlag(damaged);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5ee0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_StoreClampedAreaOrValue(CRunningScript* script) __asm__("FUN_003d5fe8");
s64 ScriptCommand_StoreClampedAreaOrValue(CRunningScript* script) {
    u32 result = Audio_StopMusic(DMAudio);
    if (result < 9 || result == 0x6F) {
        ScriptParams[0] = result;
    } else {
        ScriptParams[0] = -1;
    }
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d5fe8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandGetRandomCarOfTypeInArea(CRunningScript* script) __asm__("FUN_003d6058");
s64 CommandGetRandomCarOfTypeInArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    s32 handle = -1;
    CPool* pool = CPools::GetVehiclePool();
    for (s32 i = pool->m_nSize - 1; i != -1 && handle == -1; i--) {
        CVehicle* veh = pool->GetSlot<CVehicle>(i, 0x8C0);
        if (veh == NULL) {
            continue;
        }
        if (veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_CAR ||
            veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_BIKE) {
            if ((veh->m_nModelIndex == ScriptParams[4] || ScriptParams[4] < 0) &&
                veh->m_nVehicleCreatedBy == 1 &&
                veh->IsWithinArea(*(f32*)&ScriptParams[0], *(f32*)&ScriptParams[1],
                                  *(f32*)&ScriptParams[2], *(f32*)&ScriptParams[3])) {
                handle = CPool_GetIndex(pool, veh);
            }
        }
    }
    ScriptParams[0] = handle;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6058);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarTyresCanBurst(CRunningScript* script) __asm__("FUN_003d61e0");
s64 CommandSetCarTyresCanBurst(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(CPools::GetVehiclePool(), ScriptParams[0]);
    if (ScriptParams[1] == 0)
        veh->m_nFlags268 |= 0x800ULL;
    else
        veh->m_nFlags268 &= ~0x800ULL;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d61e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandFireCarGun(CRunningScript* script) __asm__("FUN_003d6260");
s64 CommandFireCarGun(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(CPools::GetVehiclePool(), ScriptParams[0]);
    if ((veh->m_nGunFiringTime + 0x96) < m_snTimeInMilliseconds) {
        CWeapon weapon;
        CWeapon_Construct(&weapon, 0x25, 5000);
        CVectorPad pos = veh->m_matrix * D_0051F700 +
                         veh->m_vecFrictionMoveSpeed * ms_fTimeStep;
        CWeapon_FireInstantHit(&weapon, veh, &pos, 0, 0, 0);
        CVector dir;
        dir.x = 0.0f;
        dir.y = 0.1f;
        CWeapon_AddGunshell(0.025f, veh, &pos, &dir);
        DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, veh->m_audioEntityId, 0x37);
        veh->m_nGunFiringTime = m_snTimeInMilliseconds;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6260);
#endif

#ifdef NON_MATCHING
s64 Command_ClearCarLastDamageEntity(CRunningScript* script) __asm__("FUN_003d6478");
s64 Command_ClearCarLastDamageEntity(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (vehicle != NULL) {
        vehicle->m_pLastDamageEntity = NULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6478);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_IsCarHandleValid(CRunningScript* script) __asm__("FUN_003d64c8");
s64 ScriptCmd_IsCarHandleValid(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    bool isValid = (vehicle != NULL) &&
                   (static_cast<u32>(ScriptParams[0] >> 8) - 1U) < 0x27U;
    script->UpdateCompareFlag(isValid);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d64c8);
#endif

#ifdef NON_MATCHING
s64 FUN_003d65a8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] != 0) {
        D_0048A168 = 1;
    } else {
        D_0048A168 = 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d65a8);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_FreezeCarPosition(CRunningScript* script) __asm__("FUN_003d6600");
s64 ScriptCmd_FreezeCarPosition(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->m_nPhysicalFlags &= 0xBFFFFFFBFFFFFFFFULL;
        if (IsPosInCurrentZone(&vehicle->m_matrix.pos) == 0) {
            vehicle->m_nFlags &= 0xFFEFFFFFFFFFFFFFULL;
            typedef void (*RemoveFn)(CVehicle*);
            RemoveFn fn = (RemoveFn)(reinterpret_cast<void**>(vehicle->m_vtable)[0x58 / 4]);
            fn(vehicle);
        }
    } else {
        vehicle->m_nPhysicalFlags |= 0x4000000400000000ULL;
        if (script->m_bIsMissionScript != 0) {
            CWorld_Remove(vehicle, 2);
            vehicle->m_nFlags |= 0x80000000000ULL;
            CWorld_Add(vehicle);
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6600);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetCarCollision(CRunningScript* script) __asm__("FUN_003d6748");
s64 ScriptCmd_SetCarCollision(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->m_nPhysicalFlags |= 0x200000000000ULL;
        if (vehicle->m_bFlag43) {
            vehicle->m_bFlag43 = 0;
            if (!vehicle->m_bFlag11) {
                CPhysical_AddToMovingList(vehicle);
            }
        }
    } else {
        vehicle->m_nPhysicalFlags &= ~0x200000000000ULL;
        if (script->m_bIsMissionScript != 0) {
            CWorld_Remove(vehicle, 2);
            vehicle->m_bFlag43 = 1;
            CWorld_Add(vehicle);
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6748);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_MarkCarsInAreaAsNoLongerNeeded(CRunningScript* script) __asm__("FUN_003d6860");
s64 ScriptCmd_MarkCarsInAreaAsNoLongerNeeded(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x1 = *reinterpret_cast<f32*>(&ScriptParams[0]);
    f32 y1 = *reinterpret_cast<f32*>(&ScriptParams[1]);
    f32 x2 = *reinterpret_cast<f32*>(&ScriptParams[2]);
    f32 y2 = *reinterpret_cast<f32*>(&ScriptParams[3]);
    CPool* pool = static_cast<CPool*>(ms_pVehiclePool);
    for (s32 i = pool->m_nSize - 1; i >= 0; i--) {
        CVehicle* vehicle = static_cast<CVehicle*>(pool->GetSlotRaw(i, 0x8C0));
        if (vehicle != NULL && vehicle->IsWithinArea(x1, y1, x2, y2)) {
            vehicle->m_nCreatedBy = RANDOM_VEHICLE;
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6860);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_SetCarRwObjectState(CRunningScript* script) __asm__("FUN_003d6990");
s64 ScriptCmd_SetCarRwObjectState(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<s32>(vehicle->m_pRwObject), ScriptParams[1]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6990);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_ClearCarBomb(CRunningScript* script) __asm__("FUN_003d69f0");
s64 ScriptCommand_ClearCarBomb(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (veh->m_vehType == 0 && veh->m_nBombType != 0) {
        veh->m_pBombRigger = NULL;
        veh->m_nBombType = 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d69f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_IsVehicleModelInRange(CRunningScript* script) __asm__("FUN_003d6a78");
s64 ScriptCommand_IsVehicleModelInRange(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    u16 model = static_cast<u16>(veh->m_nModelIndex);
    bool flag = model > 0xA9 && model < 0xFC4D;
    script->UpdateCompareFlag(flag);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6a78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d6b60(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->m_vehType == 6);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6b60);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d6c30(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->m_vehType == 5);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6c30);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d6d00(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->m_vehType == 4);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6d00);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d6dd0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CBike* bike = (CBike*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag((bike->BikeFlags420() & 0x100000000ULL) != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6dd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d6eb0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->m_bIsBeingCarJacked != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6eb0);
#endif

#ifdef NON_MATCHING
s64 ScriptCommand_ApplyPedImpactToVehicle(CRunningScript* script) __asm__("FUN_003d6f90");
s64 ScriptCommand_ApplyPedImpactToVehicle(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CPed* ped = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[1]));
    f32 random = RandFloat01();
    f32 impulseZ = (random * (-1.2f - -0.8f) + -0.8f) * ped->m_fMass;
    CPhysical_ApplyTurnForce(
        0.0f, 0.0f, impulseZ,
        ped->m_matrix.pos.x - veh->m_matrix.pos.x,
        ped->m_matrix.pos.y - veh->m_matrix.pos.y,
        0.0f, veh);
    DMAudio_PlayOneShot(0.0f, 1.0f, DMAudio, veh->m_audioEntityId, 0x17);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d6f90);
#endif

#ifdef NON_MATCHING
extern "C" s64 Script_GetRandomCarInArea(CRunningScript* script) __asm__("FUN_003d7088");
s64 Script_GetRandomCarInArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CPool* pool = static_cast<CPool*>(ms_pVehiclePool);
    s32 handle = -1;
    for (s32 i = pool->m_nSize - 1; i != -1 && handle == -1; i--) {
        CVehicle* veh = static_cast<CVehicle*>(pool->GetSlotRaw(i, 0x8C0));
        if (veh != NULL) {
            f32* area = reinterpret_cast<f32*>(ScriptParams);
            if (veh->IsWithinArea(area[0], area[1], area[2], area[3])) {
                handle = CPool_GetIndex(ms_pVehiclePool, veh);
            }
        }
    }
    ScriptParams[0] = handle;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7088);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s64 Script_GetCarLastDamageEntity(CRunningScript* script) __asm__("FUN_003d71d0");
s64 Script_GetCarLastDamageEntity(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (veh != NULL) {
        if (veh->m_pLastDamageEntity == NULL) {
            ScriptParams[0] = -1;
        } else {
            ScriptParams[0] = CPool_GetIndex(ms_pVehiclePool, veh->m_pLastDamageEntity);
            veh->m_pLastDamageEntity = NULL;
        }
    }
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d71d0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
extern "C" s64 Script_WreckCar(CRunningScript* script) __asm__("FUN_003d7270");
s64 Script_WreckCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    veh->m_fHealth = 0.0f;
    veh->m_nFlags = (veh->m_nFlags & ~0x1F1ULL) | 0x200050ULL;
    if (veh->m_vehType == 0) {
        CAutomobile* car = static_cast<CAutomobile*>(veh);
        car->m_damageManager.FuckCarCompletely();
        if (veh->m_nModelIndex != -0x3AF) {
            CAutomobile_SetBumperDamage(car, 0xC, 5, false);
            CAutomobile_SetBumperDamage(car, 0xD, 6, false);
            CAutomobile_SetDoorDamage(car, 0x12, 0, false);
            CAutomobile_SetDoorDamage(car, 0x13, 1, false);
            CAutomobile_SetDoorDamage(car, 0xA, 2, false);
            CAutomobile_SetDoorDamage(car, 0x8, 3, false);
            CAutomobile_SetDoorDamage(car, 0xB, 4, false);
            CAutomobile_SetDoorDamage(car, 0x9, 5, false);
        }
        veh->m_fHealth = 0.0f;
        veh->m_nBombTimer = 0;
        car->m_nAutomobileFlags &= 0xFFFFF0FFFFFFFFFFULL;
    }
    veh->m_nFlags268 &= ~0x200000ULL;
    veh->m_nFlags260 &= ~0x500000000000ULL;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7270);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_SetCarVelocity(CRunningScript* script) __asm__("FUN_003d7418");
s64 ScriptCommand_SetCarVelocity(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    const f32* params = reinterpret_cast<const f32*>(ScriptParams);
    veh->m_vecMoveSpeed = CVectorPad(params[1] * 0.02f, params[2] * 0.02f, params[3] * 0.02f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7418);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_ApplyVelocityToCar(CRunningScript* script) __asm__("FUN_003d74c0");
s64 ScriptCommand_ApplyVelocityToCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    const f32* params = reinterpret_cast<const f32*>(ScriptParams);
    reinterpret_cast<CPhysical*>(veh)->SetFrictionMoveSpeed(params[1] * 0.02f, params[2] * 0.02f, params[3] * 0.02f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d74c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_GetCarOrientation(CRunningScript* script) __asm__("FUN_003d7540");
s64 ScriptCommand_GetCarOrientation(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));

    f32 pitchInput = veh->m_matrix.up.z;
    if (pitchInput < -1.0f) {
        pitchInput = -1.0f;
    } else if (pitchInput > 1.0f) {
        pitchInput = 1.0f;
    }
    f32 pitch = Asin(pitchInput) * 57.295776f;

    f32 yaw = 0.0f;
    if (-veh->m_matrix.up.x != 0.0f || veh->m_matrix.up.y != 0.0f) {
        yaw = CVectorAtan2(-veh->m_matrix.up.x, veh->m_matrix.up.y);
    }
    yaw *= 57.295776f;

    f32 roll = 0.0f;
    if (-veh->m_matrix.right.z != 0.0f || veh->m_matrix.at.z != 0.0f) {
        roll = CVectorAtan2(-veh->m_matrix.right.z, veh->m_matrix.at.z);
    }
    roll *= 57.295776f;

    if (roll < 0.0f) {
        roll += 360.0f;
    } else if (roll > 360.0f) {
        roll -= 360.0f;
    }
    if (pitch < 0.0f) {
        pitch += 360.0f;
    } else if (pitch > 360.0f) {
        pitch -= 360.0f;
    }
    if (yaw < 0.0f) {
        yaw += 360.0f;
    } else if (yaw > 360.0f) {
        yaw -= 360.0f;
    }

    f32* outParams = reinterpret_cast<f32*>(ScriptParams);
    outParams[0] = roll;
    outParams[1] = pitch;
    outParams[2] = yaw;
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7540);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d7798(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    FUN_0047aac8(veh,
        *(f32*)&ScriptParams[2] * 0.017453294f,
        *(f32*)&ScriptParams[1] * 0.017453294f,
        *(f32*)&ScriptParams[3] * 0.017453294f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7798);
#endif

#ifdef NON_MATCHING
s64 OpenCarRearDoors(CRunningScript* script) __asm__("FUN_003d7830");
s64 OpenCarRearDoors(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CAutomobile* veh = (CAutomobile*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->ProcessOpenDoor(CAR_DOOR_RR, ANIM_STD_VAN_OPEN_DOOR_REAR_RHS, 1.0f);
    veh->ProcessOpenDoor(CAR_DOOR_LR, ANIM_STD_VAN_OPEN_DOOR_REAR_LHS, 1.0f);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7830);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 GetRandomCarInArea(CRunningScript* script) __asm__("FUN_003d78c0");
s64 GetRandomCarInArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    s32 handle = -1;
    CPool* pool = (CPool*)ms_pVehiclePool;
    for (s32 i = pool->m_nSize - 1; i != -1 && handle == -1; i--) {
        CVehicle* veh = (CVehicle*)pool->GetSlotRaw(i, 0x8C0);
        if (veh == NULL) {
            continue;
        }
        if (veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_CAR ||
            veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_BIKE) {
            if (veh->m_fHealth != 0.0f) {
                if ((veh->m_nModelIndex == ScriptParams[4] || ScriptParams[4] < 0) &&
                    veh->m_nVehicleCreatedBy == 1 &&
                    veh->IsWithinArea(*(f32*)&ScriptParams[0], *(f32*)&ScriptParams[1],
                                      *(f32*)&ScriptParams[2], *(f32*)&ScriptParams[3])) {
                    handle = CPool_GetIndex(pool, veh);
                }
            }
        }
    }
    ScriptParams[0] = handle;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d78c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 PopCarBoot(CRunningScript* script) __asm__("FUN_003d7a68");
s64 PopCarBoot(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CAutomobile* veh = (CAutomobile*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CDamageManager_SetDoorStatus(&veh->m_damageManager, DOOR_BOOT, DOOR_STATUS_SMASHED);
    CAutomobile_SetDoorDamage(veh, CAR_BOOT, DOOR_BOOT, true);
    CDamageManager_SetDoorStatus(&veh->m_damageManager, DOOR_BOOT, DOOR_STATUS_MISSING);
    CAutomobile_SetDoorDamage(veh, CAR_BOOT, DOOR_BOOT, true);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7a68);
#endif

#ifdef NON_MATCHING
s64 FUN_003d7b08(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    if (veh->GetVehicleAppearance() == VEHICLE_APPEARANCE_HELI) {
        ((CAutomobile*)veh)->m_aWheelSkidUnk[1] = 0.22f;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7b08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetCarFlags268Bit16(CRunningScript* script) __asm__("FUN_003d7b78");
s64 ScriptCmd_SetCarFlags268Bit16(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->m_nFlags268 &= ~0x10000ULL;
    } else {
        vehicle->m_nFlags268 |= 0x10000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7b78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003d7bf8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(veh->m_bSirenOrAlarm);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7bf8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetCarHealth(CRunningScript* script) __asm__("FUN_003d7cd0");
s64 ScriptCmd_SetCarHealth(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 health = static_cast<f32>(ScriptParams[1]);
    vehicle->m_fHealth = health;
    vehicle->m_fMaxHealth = health;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7cd0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_GetCarHealth(CRunningScript* script) __asm__("FUN_003d7d38");
s64 ScriptCmd_GetCarHealth(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    ScriptParams[0] = static_cast<s32>(vehicle->m_fMaxHealth);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7d38);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s64 ScriptCmd_SetCarFlag268Bit23(CRunningScript* script) __asm__("FUN_003d7db0");
s64 ScriptCmd_SetCarFlag268Bit23(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        vehicle->m_nFlags268 &= ~0x800000ULL;
    } else {
        vehicle->m_nFlags268 |= 0x800000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7db0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_DamageCarRandomly(CRunningScript* script) __asm__("FUN_003d7e30");
s64 ScriptCmd_DamageCarRandomly(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* vehicle = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    for (s32 nodeId = 5; nodeId <= 17; nodeId++) {
        if (RandFloat01() <= 0.6f) {
            vehicle->m_damageManager.ApplyDamage(nodeId, 128.0f, D_0050DEFC);
            switch (nodeId) {
            case 5:
                CAutomobile_SetDoorDamage(vehicle, 0x12, 0, true);
                break;
            case 6:
                CAutomobile_SetDoorDamage(vehicle, 0x13, 1, true);
                break;
            case 7:
                CAutomobile_SetDoorDamage(vehicle, 0x0A, 2, true);
                break;
            case 8:
                CAutomobile_SetDoorDamage(vehicle, 0x08, 3, true);
                break;
            case 9:
                CAutomobile_SetDoorDamage(vehicle, 0x0B, 4, true);
                break;
            case 10:
                CAutomobile_SetDoorDamage(vehicle, 0x09, 5, true);
                break;
            case 11:
                SetPanelDamage(vehicle, 0x0F, 0, true);
                break;
            case 12:
                SetPanelDamage(vehicle, 0x0E, 1, true);
                break;
            case 13:
                SetPanelDamage(vehicle, 0x11, 2, true);
                break;
            case 14:
                SetPanelDamage(vehicle, 0x10, 3, true);
                break;
            case 15:
                SetPanelDamage(vehicle, 0x14, 4, true);
                break;
            case 16:
                SetPanelDamage(vehicle, 0x0C, 5, true);
                break;
            case 17:
                SetPanelDamage(vehicle, 0x0D, 6, true);
                break;
            }
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7e30);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_HasCarFlag268Bit25(CRunningScript* script) __asm__("FUN_003d7ff8");
s64 ScriptCmd_HasCarFlag268Bit25(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    bool flag = (vehicle->m_nFlags268 & 0x2000000ULL) != 0;
    if (flag) {
        vehicle->m_nFlags268 &= ~0x2000000ULL;
    }
    script->UpdateCompareFlag(flag);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d7ff8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_GetCarScreenBounds(CRunningScript* script) __asm__("FUN_003d80f0");
s64 ScriptCmd_GetCarScreenBounds(CRunningScript* script) {
    CRect rect;
    CRect_Ctor(&rect);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[veh->m_nModelIndex]->GetColModel();
    CVectorPad localCenter(colModel->m_boundSphere.m_vecCenter.x,
                           colModel->m_boundSphere.m_vecCenter.y,
                           colModel->m_boundSphere.m_vecCenter.z);
    CVectorPad worldCenter = veh->m_matrix * localCenter;
    f32 radius = colModel->m_boundSphere.m_fRadius;
    CRect_Init(&rect, worldCenter.x - radius, worldCenter.z + radius,
                 worldCenter.x + radius, worldCenter.z - radius);

    CVectorPad pt;
    s32 x1, x2, y1, y2, dummy;
    pt = CVectorPad(rect.left, worldCenter.y, worldCenter.z);
    GetScreenCoordsIfVisible(script, &pt, &x1, &dummy, &dummy, &dummy);
    pt = CVectorPad(rect.right, worldCenter.y, worldCenter.z);
    GetScreenCoordsIfVisible(script, &pt, &dummy, &x2, &dummy, &dummy);
    pt = CVectorPad(worldCenter.x, worldCenter.y, rect.top);
    GetScreenCoordsIfVisible(script, &pt, &dummy, &dummy, &y1, &dummy);
    pt = CVectorPad(worldCenter.x, worldCenter.y, rect.bottom);
    GetScreenCoordsIfVisible(script, &pt, &dummy, &dummy, &dummy, &y2);

    ScriptParams[0] = x1;
    ScriptParams[1] = x2;
    ScriptParams[2] = y1;
    ScriptParams[3] = y2;
    CRunningScript_StoreParameters(script, &script->m_nIp, 4);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d80f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetCarColour1(CRunningScript* script) __asm__("FUN_003d83c8");
s64 ScriptCmd_SetCarColour1(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 colourIndex = ScriptParams[1];
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CVehicleModelInfo* model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    char buf[256];
    if (colourIndex >= (s32)model->m_numColours) {
        model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
        FormatString(buf, (const char*)D_004BE248, (s32)model->m_numColours, colourIndex);
    }

    model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    CRGBA32 col1;
    col1.color32 = FUN_00395e08(model, (u32)colourIndex & 0xFF);
    veh->m_aColIndices1[0] = col1.r;
    veh->m_aColIndices1[1] = col1.g;
    veh->m_aColIndices1[2] = col1.b;
    veh->m_aColIndices1[3] = col1.a;

    model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    CRGBA32 col2;
    col2.color32 = FUN_00395ed0(model, (u32)colourIndex & 0xFF);
    veh->m_aColIndices2[0] = col2.r;
    veh->m_aColIndices2[1] = col2.g;
    veh->m_aColIndices2[2] = col2.b;
    veh->m_aColIndices2[3] = col2.a;

    veh->m_currentColour1 = (s8)colourIndex;
    veh->m_currentColour2 = -1;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d83c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetCarColour2(CRunningScript* script) __asm__("FUN_003d8588");
s64 ScriptCmd_SetCarColour2(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 colourIndex = ScriptParams[1];
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CVehicleModelInfo* model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    char buf[256];
    if (colourIndex >= (s32)model->m_numScriptColours) {
        model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
        FormatString(buf, (const char*)D_004BE290, (s32)model->m_numScriptColours, colourIndex);
    }

    model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    CRGBA32 col1;
    col1.color32 = FUN_00395f98(model, (u32)colourIndex & 0xFF);
    veh->m_aColIndices1[0] = col1.r;
    veh->m_aColIndices1[1] = col1.g;
    veh->m_aColIndices1[2] = col1.b;
    veh->m_aColIndices1[3] = col1.a;

    model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    CRGBA32 col2;
    col2.color32 = FUN_00396060(model, (u32)colourIndex & 0xFF);
    veh->m_aColIndices2[0] = col2.r;
    veh->m_aColIndices2[1] = col2.g;
    veh->m_aColIndices2[2] = col2.b;
    veh->m_aColIndices2[3] = col2.a;

    veh->m_currentColour2 = (s8)colourIndex;
    veh->m_currentColour1 = -1;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8588);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_GetCarColour1(CRunningScript* script) __asm__("FUN_003d8748");
s64 ScriptCmd_GetCarColour1(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    ScriptParams[0] = veh->m_currentColour1;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8748);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_GetCarColour2(CRunningScript* script) __asm__("FUN_003d87c0");
s64 ScriptCmd_GetCarColour2(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    ScriptParams[0] = veh->m_currentColour2;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d87c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_GetNumCarColours(CRunningScript* script) __asm__("FUN_003d8838");
s64 ScriptCmd_GetNumCarColours(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CVehicleModelInfo* model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    ScriptParams[0] = model->m_numColours;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8838);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_GetNumCarColours(CRunningScript* script) __asm__("FUN_003d88d0");
s64 ScriptCommand_GetNumCarColours(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    CVehicleModelInfo* model = (CVehicleModelInfo*)CModelInfo::GetModelInfo(veh->m_nModelIndex);
    ScriptParams[0] = model->m_numScriptColours;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d88d0);
#endif

#ifdef NON_MATCHING
s64 ScriptCommand_PopCarBonnet(CRunningScript* script) __asm__("FUN_003d8968");
s64 ScriptCommand_PopCarBonnet(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CAutomobile* veh = (CAutomobile*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    if (veh->m_damageManager.GetDoorStatus(DOOR_BONNET) != 0 &&
        veh->m_aCarNodes[CAR_BONNET] != NULL) {
        veh->m_damageManager.SetDoorStatus(DOOR_BONNET, DOOR_STATUS_MISSING);
        SetComponentVisibility(veh, veh->m_aCarNodes[CAR_BONNET], 0);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8968);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_TriggerCarEffectAtOffset(CRunningScript* script) __asm__("FUN_003d8a00");
s64 ScriptCommand_TriggerCarEffectAtOffset(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    veh->m_nUnk360 = ScriptParams[1];
    if (veh->m_nUnk360 != 0) {
        CVectorPad pos = veh->m_matrix * veh->m_vecUnk370;
        CRopes_RegisterRope(veh, veh->m_nUnk360, &pos, veh, 0);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8a00);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_ClearCarUnk360(CRunningScript* script) __asm__("FUN_003d8b38");
s64 ScriptCmd_ClearCarUnk360(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    vehicle->m_nUnk360 = 0;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8b38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_GetObjectAttachedToCar(CRunningScript* script) __asm__("FUN_003d8b80");
s64 ScriptCmd_GetObjectAttachedToCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CEntity* entity = static_cast<CEntity*>(GetBoatField428(vehicle));
    if (entity == NULL || !entity->IsObject()) {
        ScriptParams[0] = -1;
    } else {
        ScriptParams[0] = CPool_GetObjectIndex(ms_pObjectPool, entity);
    }
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8b80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_GetVehicleAttachedToCar(CRunningScript* script) __asm__("FUN_003d8c38");
s64 ScriptCmd_GetVehicleAttachedToCar(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CEntity* entity = static_cast<CEntity*>(GetBoatField428(vehicle));
    if (entity == NULL || !entity->IsVehicle()) {
        ScriptParams[0] = -1;
    } else {
        ScriptParams[0] = CPool_GetIndex(ms_pVehiclePool, entity);
    }
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8c38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCharFlag53(CRunningScript* script) __asm__("FUN_003d8cf8");
s64 CommandSetCharFlag53(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CObjectPool_GetAt(ms_pObjectPool, ScriptParams[0]));
    entity->m_bFlag53 = (ScriptParams[1] != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8cf8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarFlag53(CRunningScript* script) __asm__("FUN_003d8d88");
s64 CommandSetCarFlag53(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    vehicle->m_bFlag53 = (ScriptParams[1] != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8d88);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetCarUnk370(CRunningScript* script) __asm__("FUN_003d8e18");
s64 CommandSetCarUnk370(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    union {
        s32 i;
        f32 f;
    } paramX, paramY, paramZ;
    paramX.i = ScriptParams[1];
    paramY.i = ScriptParams[2];
    paramZ.i = ScriptParams[3];
    vehicle->m_vecUnk370.x = paramX.f;
    vehicle->m_vecUnk370.y = paramY.f;
    vehicle->m_vecUnk370.z = paramZ.f;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8e18);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandGetVehiclePoolItem(CRunningScript* script) __asm__("FUN_003d8e88");
s64 CommandGetVehiclePoolItem(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* vehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    ScriptParams[0] = CPool_GetObjectIndex(ms_pObjectPool, GetBoatField424(vehicle));
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8e88);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s64 CommandSetBikeFlag33(CRunningScript* script) __asm__("FUN_003d8f10");
s64 CommandSetBikeFlag33(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CBike* bike = static_cast<CBike*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    if (ScriptParams[1] == 0) {
        bike->BikeFlags64() &= ~0x200000000ULL;
    } else {
        bike->BikeFlags64() |= 0x200000000ULL;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8f10);
#endif

#ifdef NON_MATCHING
s64 CommandResetVehicleRwObject(CRunningScript* script) __asm__("FUN_003d8f90");
s64 CommandResetVehicleRwObject(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CEntity* entity = static_cast<CEntity*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    CVisibilityPlugins_SetClumpAlpha(reinterpret_cast<s32>(entity->m_pRwObject), 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8f90);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
bool IsVehicleDoingStunt(CVehicle* veh, s32 checkStoppie) {
    if (veh == NULL)
        return false;
    s32 vehType = veh->m_vehType;
    if (vehType != 6 && vehType != 8)
        return false;
    if (((veh->m_nFlags >> 28) & 0x1F) == STATUS_WRECKED)
        return false;
    CPlayerInfo* playerInfo = CPlayerPed_GetPlayerInfoForThisPlayerPed(FindPlayerPed());
    u32 stuntValue = (checkStoppie == 0) ? (u32)playerInfo->m_nLastTimeCarSpentOnTwoWheels
                                         : *(u32*)&playerInfo->m_nDistanceTravelledOnStoppie;
    return stuntValue > 50;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d8fe0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d9068(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(IsVehicleDoingStunt(veh, 1));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9068);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 FUN_003d9140(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CVehicle* veh = (CVehicle*)CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]);
    script->UpdateCompareFlag(IsVehicleDoingStunt(veh, 0));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9140);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandDetachCarDoor(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CAutomobile* veh = static_cast<CAutomobile*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    s32 doorIndex = ScriptParams[1];
    s32 vehType = veh->m_vehType;
    if (vehType == 0 || vehType == 4 || vehType == 5) {
        CDamageManager_SetDoorStatus(&veh->m_damageManager, D_004BE2E0[doorIndex], DOOR_STATUS_MISSING);
        SetComponentVisibility(veh, veh->m_aCarNodes[D_004BE2F0[doorIndex]], 0);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9218);
#endif

#ifdef NON_MATCHING
s64 FUN_003d9320(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] != 0) {
        D_0048A678 = 0;
    } else {
        D_0048A678 = 1;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9320);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandGetCarNextPathNodeCoords(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* veh = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[0]));
    f32 pos[3];
    ComputePathSlotPoint(&veh->AutoPilot, ScriptParams[1], pos);
    f32* outParams = reinterpret_cast<f32*>(ScriptParams);
    outParams[0] = pos[0];
    outParams[1] = pos[1];
    outParams[2] = pos[2];
    CRunningScript_StoreParameters(script, &script->m_nIp, 3);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9378);
#endif

#ifdef NON_MATCHING
void FUN_003d9418(CCarGenerator* gen) {
    gen->m_nUsesRemaining = 0;
    D_004CD618--;
}

void FUN_003d9430(CCarGenerator* gen) {
    gen->m_nUsesRemaining = 0xFFFF;
    gen->m_nTimer = FUN_003d9470();
    D_004CD618++;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9418);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9430);
#endif

#ifdef NON_MATCHING
u32 CCarGenerator_CalcNextGen(void) __asm__("FUN_003d9470");
u32 CCarGenerator_CalcNextGen(void) {
    return m_snTimeInMilliseconds + 4;
}
#else
u32 FUN_003d9470(void) {
    return m_snTimeInMilliseconds + 4;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCarGenerator::DoInternalProcessing)
void CCarGenerator::DoInternalProcessing() {
    if (CCarCtrl_NumParkedCars > 9) {
        return;
    }

    s32 model = m_nModelIndex;
    if (model < 0) {
        if (model == -1 || CStreaming_HasModelLoaded(-model) == 0) {
            CVectorPad playerPos = FindPlayerCoors();
            u8 zone[0x50];
            CTheZones_GetZoneInfoForTimeOfDay(TheZones, &playerPos, zone);
            s32 rating = CCarCtrl_ChooseCarRating(zone);
            s32 chosen = CCarCtrl_ChooseCarModel(rating);
            if (chosen < 0) {
                return;
            }
            m_nModelIndex = -chosen;
            model = chosen;
        } else {
            model = -m_nModelIndex;
        }
        if (CarGen_CheckForBlockage(this, model) != 0) {
            m_nTimer += 4;
            return;
        }
    } else {
        if (CarGen_CheckForBlockage(this, model) != 0) {
            m_nTimer += 4;
            return;
        }
        CStreaming_RequestModel(m_nModelIndex, 0xC, D_004BE350);
        model = m_nModelIndex;
    }

    if (CStreaming_HasModelLoaded(model) == 0) {
        return;
    }

    CVehicle* pVehicle;
    f32 z = m_vecPosZ;
    if (CModelInfo::IsBoatModel(model)) {
        pVehicle = (CVehicle*)FUN_0019c200(CVehicle_NewFromPool(0x4A0), model, PARKED_VEHICLE);
        if (z == -100.0f || z <= -250.0f) {
            z = CWorld_FindGroundZForCoord(m_vecPosX, m_vecPosY);
        }
        pVehicle->m_bExtendedRange = 1;
    } else {
        CVehicleModelInfo* modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(model);
        bool groundFound = true;
        if ((modelInfo->m_nVehicleFlags & 0x40) == 0) {
            if (z == -100.0f || z <= -250.0f) {
                CVectorPad pos;
                pos.x = m_vecPosX;
                pos.y = m_vecPosY;
                pos.z = 1000.0f;
                CColPoint colPoint;
                CEntity* hitEntity = NULL;
                groundFound = CWorld_ProcessVerticalLine(-1000.0f, &pos, &colPoint, &hitEntity,
                                            1, 0, 0, 0, 0, 0, NULL, 0) != 0;
                if (!groundFound) {
                    return;
                }
                z = colPoint.m_vecPosition.z;
            } else {
                s32 found = 0;
                z = CWorld_FindGroundZFor3DCoord(m_vecPosX, m_vecPosY, z, &found);
                groundFound = found != 0;
            }
        }
        if (!groundFound) {
            return;
        }

        modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(model);
        switch (modelInfo->m_vehicleType) {
        case 4:
            pVehicle = (CVehicle*)CEmpireAircraft_Construct(CVehicle_NewFromPool(0x8C0), model, PARKED_VEHICLE);
            break;
        case 5:
            pVehicle = (CVehicle*)FUN_003f4c68(CVehicle_NewFromPool(0x8B0), model, PARKED_VEHICLE);
            break;
        case 6: {
            CBike* pBike = (CBike*)CBike_Construct(CVehicle_NewFromPool(0x6C0), model, PARKED_VEHICLE);
            pBike->BikeFlags64() |= 0x200000000ULL;
            pVehicle = pBike;
            break;
        }
        case 8: {
            CBmx* pBmx = (CBmx*)CBmx_Construct(CVehicle_NewFromPool(0x6F0), model, PARKED_VEHICLE);
            pBmx->BikeFlags64() |= 0x200000000ULL;
            pVehicle = pBmx;
            break;
        }
        case 9:
            pVehicle = (CVehicle*)CHeli_Construct(CVehicle_NewFromPool(0x860), model, PARKED_VEHICLE);
            break;
        default:
            pVehicle = (CVehicle*)CAutomobile_Construct(CVehicle_NewFromPool(0x820), model, PARKED_VEHICLE, 1);
            break;
        }
        pVehicle->GetDistanceFromCentreOfMassToBaseOfModel();
        pVehicle->m_bLightsOn = 0;
    }

    pVehicle->SetIsStatic(false);
    pVehicle->m_bEngineOn = 0;
    f32 height = pVehicle->GetDistanceFromCentreOfMassToBaseOfModel();
    f32 x = m_vecPosX;
    f32 y = m_vecPosY;
    pVehicle->m_matrix.pos.x = x;
    pVehicle->m_matrix.pos.y = y;
    pVehicle->m_matrix.pos.z = z + height;

    CVectorPad savedPos = pVehicle->m_matrix.pos;
    pVehicle->m_matrix.SetRotate(0.0f, 0.0f, m_fAngle * 0.017453294f);
    pVehicle->m_matrix.pos = savedPos;
    pVehicle->m_nEntityStatus = STATUS_ABANDONED;
    pVehicle->m_nDoorLock = CARLOCK_UNLOCKED;
    CWorld_Add(pVehicle);

    s32 rnd = (s32)((Mul64(GetRandomNumber(), 100) << 1) >> 32);
    if (rnd < m_nAlarm) {
        pVehicle->m_nAlarmState = 0xFFFF;
    }
    rnd = (s32)((Mul64(GetRandomNumber(), 100) << 1) >> 32);
    if (rnd < m_nDoorlock) {
        pVehicle->m_nDoorLock = CARLOCK_LOCKED;
    }

    if (m_nColor1 >= 0) {
        CVehicleModelInfo* modelInfo =
            (CVehicleModelInfo*)CModelInfo::GetModelInfo(pVehicle->m_nModelIndex);
        CRGBA32 col1;
        col1.color32 = FUN_00395e08(modelInfo, m_nColor1);
        pVehicle->m_aColIndices1[0] = col1.r;
        pVehicle->m_aColIndices1[1] = col1.g;
        pVehicle->m_aColIndices1[2] = col1.b;
        pVehicle->m_aColIndices1[3] = col1.a;

        modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(pVehicle->m_nModelIndex);
        CRGBA32 col2;
        col2.color32 = FUN_00395ed0(modelInfo, m_nColor1);
        pVehicle->m_aColIndices2[0] = col2.r;
        pVehicle->m_aColIndices2[1] = col2.g;
        pVehicle->m_aColIndices2[2] = col2.b;
        pVehicle->m_aColIndices2[3] = col2.a;

        pVehicle->m_currentColour1 = m_nColor1;
        pVehicle->m_currentColour2 = -1;
    } else if (m_nColor2 >= 0) {
        CVehicleModelInfo* modelInfo =
            (CVehicleModelInfo*)CModelInfo::GetModelInfo(pVehicle->m_nModelIndex);
        CRGBA32 col1;
        col1.color32 = FUN_00395f98(modelInfo, m_nColor2);
        pVehicle->m_aColIndices1[0] = col1.r;
        pVehicle->m_aColIndices1[1] = col1.g;
        pVehicle->m_aColIndices1[2] = col1.b;
        pVehicle->m_aColIndices1[3] = col1.a;

        modelInfo = (CVehicleModelInfo*)CModelInfo::GetModelInfo(pVehicle->m_nModelIndex);
        CRGBA32 col2;
        col2.color32 = FUN_00396060(modelInfo, m_nColor2);
        pVehicle->m_aColIndices2[0] = col2.r;
        pVehicle->m_aColIndices2[1] = col2.g;
        pVehicle->m_aColIndices2[2] = col2.b;
        pVehicle->m_aColIndices2[3] = col2.a;

        pVehicle->m_currentColour1 = -1;
        pVehicle->m_currentColour2 = m_nColor2;
    }

    CVisibilityPlugins_SetClumpAlpha((s32)pVehicle->m_pRwObject, 0);
    m_nVehicleHandle = CPool_GetIndex(CPools::GetVehiclePool(), pVehicle);
    m_nTimer = FUN_003d9470();
    if (m_nUsesRemaining == 0) {
        D_004CD618--;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9480);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCarGenerator::Process)
void CCarGenerator::Process() {
    if (m_nVehicleHandle == -1) {
        if ((D_004CD61C != 0 || m_nTimer <= m_snTimeInMilliseconds) &&
            m_nUsesRemaining != 0 &&
            CarGen_CheckIfWithinRangeOfAnyPlayers(this)) {
            DoInternalProcessing();
        }
        if (m_nVehicleHandle == -1) {
            return;
        }
    }
    CVehicle* pVehicle = (CVehicle*)CVehiclePool_GetAt(CPools::GetVehiclePool(), m_nVehicleHandle);
    if (pVehicle != NULL) {
        if (pVehicle->m_nEntityStatus == STATUS_PLAYER) {
            m_bIsBlocking = 1;
            m_nTimer += 60000;
            m_nVehicleHandle = -1;
            pVehicle->m_bExtendedRange = 0;
            if (m_nModelIndex < 0) {
                m_nModelIndex = -1;
            }
        }
    } else {
        m_nVehicleHandle = -1;
    }
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9c90);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (CCarGenerator::Setup)
void CCarGenerator::Setup(f32 x, f32 y, f32 z, f32 angle,
                          s32 modelId, s32 color1, s32 color2,
                          u8 forceSpawn, u8 alarm, u8 doorlock,
                          u16 minDelay, u16 maxDelay) {
    m_vecPosX = x;
    m_vecPosY = y;
    m_vecPosZ = z;
    m_fAngle = angle;
    m_nModelIndex = modelId;
    m_nColor1 = color1;
    m_nColor2 = color2;
    m_bForceSpawn = forceSpawn;
    m_nAlarm = alarm;
    m_nDoorlock = doorlock;
    m_nMinDelay = minDelay;
    m_nMaxDelay = maxDelay;
    m_nVehicleHandle = -1;
    m_bIsBlocking = 0;
    m_nUsesRemaining = 0;
    m_nTimer = m_snTimeInMilliseconds + 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9db0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CarGen_CheckForBlockage(CCarGenerator* gen, s32 modelIndex) {
    CColModel* colModel = CModelInfo::ms_modelInfoPtrs[modelIndex]->GetColModel();
    CVectorPad pos;
    pos.x = gen->m_vecPosX;
    pos.y = gen->m_vecPosY;
    pos.z = gen->m_vecPosZ;
    s16 count;
    CEntity* entities[8];
    CWorld::FindObjectsKindaColliding(&pos, colModel->m_boundSphere.m_fRadius, 1,
                                      &count, 8, entities, 0, 1, 1, 0, 0);
    for (s32 i = 0; i < count; i++) {
        CEntity* ent = entities[i];
        f32 entZ = ent->m_matrix.pos.z;
        CColModel* entCol = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
        if (gen->m_vecPosZ + colModel->m_boundBox.m_vecMin.z <
                entZ + entCol->m_boundBox.m_vecMax.z + 1.0f &&
            (entZ + entCol->m_boundBox.m_vecMin.z) - 1.0f <
                gen->m_vecPosZ + colModel->m_boundBox.m_vecMax.z) {
            gen->m_bIsBlocking = 1;
            return 1;
        }
    }
    pos.z = 100.0f - colModel->m_boundBox.m_vecMin.z;
    CWorld::FindObjectsKindaColliding(&pos, colModel->m_boundSphere.m_fRadius, 1,
                                      &count, 8, entities, 0, 1, 1, 0, 0);
    for (s32 i = 0; i < count; i++) {
        CEntity* ent = entities[i];
        f32 entZ = ent->m_matrix.pos.z;
        CColModel* entCol = CModelInfo::ms_modelInfoPtrs[ent->m_nModelIndex]->GetColModel();
        if (pos.z + colModel->m_boundBox.m_vecMin.z <
                entZ + entCol->m_boundBox.m_vecMax.z + 1.0f &&
            (entZ + entCol->m_boundBox.m_vecMin.z) - 1.0f <
                pos.z + colModel->m_boundBox.m_vecMax.z) {
            gen->m_bIsBlocking = 1;
            return 1;
        }
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003d9e08);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s32 CarGen_CheckIfWithinRangeOfAnyPlayers(CCarGenerator* gen) {
    f32* playerCentre = FindPlayerCentreOfWorldForPlayer(static_cast<s32>(PlayerInFocus));
    f32 dirX = playerCentre[0] - gen->m_vecPosX;
    f32 dirY = playerCentre[1] - gen->m_vecPosY;
    f32 distance = CVectorSqrt(dirX * dirX + dirY * dirY);
    bool canBeRemoved = false;
    if (gen->m_nModelIndex > 0) {
        CVehicleModelInfo* model = reinterpret_cast<CVehicleModelInfo*>(CModelInfo::GetModelInfo(gen->m_nModelIndex));
        if (model->m_vehicleType == 1 &&
            distance < 165.0f * TheCamera.GenerationDistMultiplier) {
            CVectorPad pos;
            pos.x = gen->m_vecPosX;
            pos.y = gen->m_vecPosY;
            pos.z = gen->m_vecPosZ;
            if (TheCamera.IsSphereVisible(0.0f, &pos, &TheCamera.m_cameraMatrix) &&
                COcclusion_IsPositionOccluded(0.0f, &pos) == 0) {
                canBeRemoved = true;
            }
        }
    }
    if (distance >= 110.0f * TheCamera.GenerationDistMultiplier && !canBeRemoved) {
        if (gen->m_bIsBlocking) {
            gen->m_bIsBlocking = 0;
        }
        return 0;
    }
    if (D_004CD61C != 0) {
        return 1;
    }
    if (gen->m_bIsBlocking) {
        return 0;
    }
    if (distance < 20.0f && !gen->m_bForceSpawn) {
        return 0;
    }
    CVectorPad* speed = FindPlayerSpeed();
    return (dirX * speed->x + dirY * speed->y) <= 0.0f;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da070);
#endif

#ifdef NON_MATCHING
void CTheCarGenerators_Process(void) __asm__("FUN_003da278");
void CTheCarGenerators_Process(void) {
    if (FindPlayerTrain()) {
        return;
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_bLoaded != 0) {
        return;
    }
    D_004CD61D++;
    if (D_004CD61D == 4) {
        D_004CD61D = 0;
    }
    for (s32 i = D_004CD61D; i < D_004CD620; i += 4) {
        D_00749168[i].Process();
    }
    if (D_004CD61C != 0) {
        D_004CD61C--;
    }
}
#else
void FUN_003da278(void) {
    if (FindPlayerTrain()) {
        return;
    }
    if (gGameState == NULL) {
        CGameState_Alloc();
    }
    if (gGameState->m_bLoaded != 0) {
        return;
    }
    D_004CD61D++;
    if (D_004CD61D == 4) {
        D_004CD61D = 0;
    }
    for (s32 i = D_004CD61D; i < D_004CD620; i += 4) {
        D_00749168[i].Process();
    }
    if (D_004CD61C != 0) {
        D_004CD61C--;
    }
}
#endif

s32 FUN_003da360(f32 x, f32 y, f32 z, f32 angle,
                 s32 modelId, s32 color1, s32 color2,
                 u8 forceSpawn, u8 alarm, u8 doorlock,
                 u16 minDelay, u16 maxDelay) {
    if (D_004CD620 < 200) {
        D_00749168[D_004CD620].Setup(x, y, z, angle,
                                     modelId, color1, color2,
                                     forceSpawn, alarm, doorlock,
                                     minDelay, maxDelay);
        D_004CD620++;
    }
    return D_004CD620 - 1;
}

#ifdef NON_MATCHING
void CTheCarGenerators_Init(void) __asm__("FUN_003da400");
void CTheCarGenerators_Init(void) {
    D_004CD620 = 0;
    D_004CD618 = 0;
    D_004CD61D = 0;
    D_004CD61C = 0;
}
#else
void FUN_003da400(void) {
    D_004CD620 = 0;
    D_004CD618 = 0;
    D_004CD61D = 0;
    D_004CD61C = 0;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", func_003DA428);

#ifdef NON_MATCHING
extern "C" void SetCarGenGlobal48A038(s32 value) __asm__("FUN_003da438");
extern "C" void SetCarGenGlobal48A038(s32 value) {
    CPedType_ms_apPedType = value;
}
#else
void FUN_003da438(s32 v) {
    CPedType_ms_apPedType = v;
}
#endif

#ifdef NON_MATCHING
extern "C" void CarGen_NoOp_003da448(void) __asm__("FUN_003da448");
extern "C" void CarGen_NoOp_003da448(void) {
}
#else
extern "C" void FUN_003da448(void) {
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", func_003DA450);

#ifdef NON_MATCHING
extern "C" void SetCarGenGlobal4CD320(s32 value) __asm__("FUN_003da460");
extern "C" void SetCarGenGlobal4CD320(s32 value) {
    CPedStats_ms_apPedStats = value;
}
#else
void FUN_003da460(s32 v) {
    CPedStats_ms_apPedStats = v;
}
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", func_003DA470);

struct CNavGrid {
    u32 m_aNodeLinkBits[0x61]; // 0x000..0x183
    u8 m_pad184[3];            // 0x184..0x186
    u8 m_nGridSize;            // 0x187
    u8 m_nCellScale;           // 0x188
    u8 m_pad189[7];            // 0x189..0x18F
    CVectorPad m_vecOrigin;    // 0x190..0x19F
};

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
extern "C" s32 NavGrid_GetNeighborNode(CNavGrid* grid, s16 node, s32 direction, s16* neighbor) __asm__("FUN_003da480");
extern "C" s32 NavGrid_GetNeighborNode(CNavGrid* grid, s16 node, s32 direction, s16* neighbor) {
    s32 gridSize = grid->m_nGridSize;
    s32 row = static_cast<s32>(node) / gridSize + D_004BE560[direction][0];
    s32 col = static_cast<s32>(node) % gridSize + D_004BE560[direction][1];
    *neighbor = static_cast<s16>(row * gridSize + col);
    if (row < 0 || row >= gridSize)
        return 0;
    if (col < 0 || col >= gridSize)
        return 0;
    return 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da480);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
CVectorPad* NavGrid_GetNodePos(CVectorPad* out, CNavGrid* grid, s16 node) __asm__("FUN_003da510");
CVectorPad* NavGrid_GetNodePos(CVectorPad* out, CNavGrid* grid, s16 node) {
    s32 gridSize = grid->m_nGridSize;
    s32 center = (gridSize - 1) / 2;
    f32 cellSize = (f32)grid->m_nCellScale;
    *out = grid->m_vecOrigin;
    out->x += (f32)((s32)node / gridSize - center) * cellSize;
    out->y += (f32)((s32)node % gridSize - center) * cellSize;
    return out;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da510);
#endif

#ifdef NON_MATCHING
s32 FUN_003da5e8(CNavGrid* grid, s16 node, s32 direction, s16* neighbor) {
    if (NavGrid_GetNeighborNode(grid, node, direction, neighbor) == 0)
        return 0;
    u32 bits = grid->m_aNodeLinkBits[node / 3];
    bits = (bits >> ((node % 3) * 10)) & 0xFF;
    return (bits >> direction) & 1;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da5e8);
#endif

#ifdef NON_MATCHING
s32 IsModelAnimAllowed(u32 animId, s32 checkExtra) __asm__("FUN_003da678");
s32 IsModelAnimAllowed(u32 animId, s32 checkExtra) {
    if (animId < 0xAA)
        return 0;
    if (*(u16*)gpModelIndices < animId)
        return 0;
    if (checkExtra != 0) {
        switch (animId) {
        case 0xAE:
        case 0xB7:
        case 0xC1:
        case 0xE3:
            if (Timer2_GetProgressTier() > 0)
                return 1;
            break;
        case 0xB8:
        case 0xEA:
            if (Timer2_GetProgressTier() > 2)
                return 1;
            break;
        case 0xCF:
        case 0xE2:
            if (Timer2_GetProgressTier() >= 0)
                return 1;
            break;
        }
    }
    switch (animId) {
    case 0xAB:
    case 0xBF:
    case 0xC3:
    case 0xCC:
    case 0xE7:
    case 0x10D:
    case 0x10E:
    case 0x112:
    case 0x114:
        if (Timer2_GetProgressTier() >= 2)
            return 1;
        return 0;
    case 0xAF:
    case 0xB6:
    case 0xC8:
    case 0xCA:
    case 0xCD:
    case 0xCE:
    case 0xD2:
    case 0xD4:
    case 0xE8:
    case 0xEF:
    case 0xFC:
    case 0xFE:
    case 0x111:
        if (Timer2_GetProgressTier() >= 0)
            return 1;
        break;
    case 0xB0:
    case 0xB4:
    case 0xBA:
    case 0xBE:
    case 0xD1:
    case 0xE0:
    case 0xE5:
    case 0xE6:
    case 0xEB:
    case 0x100:
    case 0x103:
    case 0x109:
    case 0x10B:
        if (Timer2_GetProgressTier() > 0)
            return 1;
        break;
    case 0xB1:
    case 0xC0:
    case 0xC5:
    case 0xC7:
    case 0xC9:
    case 0xD3:
    case 0xDF:
    case 0xEC:
    case 0xEE:
    case 0xF3:
    case 0x110:
        if (Timer2_GetProgressTier() > 3)
            return 1;
        break;
    case 0xBB:
    case 0xC4:
    case 0xF5:
    case 0xFD:
    case 0xFF:
    case 0x10A:
    case 0x10F:
        if (Timer2_GetProgressTier() >= 3)
            return 1;
        return 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da678);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_ShowTextWithOffset(CRunningScript* script) __asm__("FUN_003da7c8");
s64 ScriptCmd_ShowTextWithOffset(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CMessages_AddBigMessage(text, ScriptParams[0], (u16)(ScriptParams[1] - 1));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da7c8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 Cmd_PrintText_003da8a8(CRunningScript* script) __asm__("FUN_003da8a8");
s64 Cmd_PrintText_003da8a8(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    FUN_003af028(text, ScriptParams[0], (u16)ScriptParams[1]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da8a8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 Cmd_PrintText_003da980(CRunningScript* script) __asm__("FUN_003da980");
s64 Cmd_PrintText_003da980(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    FUN_003af160(text, ScriptParams[0], (u16)ScriptParams[1], 0, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003da980);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 Cmd_PrintText_003daa60(CRunningScript* script) __asm__("FUN_003daa60");
s64 Cmd_PrintText_003daa60(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    FUN_003af240(text, ScriptParams[0], (u16)ScriptParams[1]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003daa60);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_ClearAllPrints(void) __asm__("FUN_003dab38");
s64 ScriptCmd_ClearAllPrints(void) {
    FUN_003af3d0();
    return 0;
}
#else
s64 FUN_003dab38(void) {
    FUN_003af3d0();
    return 0;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptPrintBig(CRunningScript* script) __asm__("FUN_003dab58");
s64 ScriptPrintBig(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_003b05b0(text, ScriptParams[1], (u16)(ScriptParams[2] - 1), ScriptParams[0],
                 -1, -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dab58);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptPrint(CRunningScript* script) __asm__("FUN_003dac50");
s64 ScriptPrint(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_003b0130(text, ScriptParams[1], (u16)ScriptParams[2], ScriptParams[0],
                 -1, -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dac50);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptPrintNow(CRunningScript* script) __asm__("FUN_003dad40");
s64 ScriptPrintNow(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_003b02b8(text, ScriptParams[1], (u16)ScriptParams[2], ScriptParams[0],
                 -1, -1, -1, -1, -1, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dad40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintText3Args(CRunningScript* script) __asm__("FUN_003dae38");
s64 ScriptCmd_PrintText3Args(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_003b03d0(text, ScriptParams[1], (u16)ScriptParams[2], ScriptParams[0],
                 -1, -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dae38);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintText2Args(CRunningScript* script) __asm__("FUN_003daf28");
s64 ScriptCmd_PrintText2Args(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    FUN_003af608(text, ScriptParams[0], (u16)(ScriptParams[1] - 1));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003daf28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintText3ArgsStyled(CRunningScript* script) __asm__("FUN_003db008");
s64 ScriptCmd_PrintText3ArgsStyled(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_003b0700(text, ScriptParams[1], (u16)(ScriptParams[2] - 1), ScriptParams[0],
                 -1, -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db008);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_Wait(CRunningScript* script) __asm__("FUN_003db100");
s64 ScriptCmd_Wait(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    script->m_nWakeTime = m_snTimeInMilliseconds + ScriptParams[0];
    if (ScriptParams[1] != 0) {
        script->m_bSkipWakeTime = 1;
    }
    return 1;
}
#else
s64 FUN_003db100(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    u8* self = (u8*)script;
    *(u32*)(self + 0x200) = m_snTimeInMilliseconds + ScriptParams[0];
    if (ScriptParams[1] != 0)
        *(u8*)(self + 0x20B) = 1;
    return 1;
}
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintWith2Numbers(CRunningScript* script) __asm__("FUN_003db170");
s64 ScriptCmd_PrintWith2Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    FUN_003b0130(text, ScriptParams[2], (u16)ScriptParams[3], ScriptParams[0],
                 ScriptParams[1], -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db170);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintBigWith2Numbers(CRunningScript* script) __asm__("FUN_003db260");
s64 ScriptCmd_PrintBigWith2Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    FUN_003b02b8(text, ScriptParams[2], (u16)ScriptParams[3], ScriptParams[0],
                 ScriptParams[1], -1, -1, -1, -1, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db260);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintWith2NumbersNow(CRunningScript* script) __asm__("FUN_003db358");
s64 ScriptCmd_PrintWith2NumbersNow(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    FUN_003b03d0(text, ScriptParams[2], (u16)ScriptParams[3], ScriptParams[0],
                 ScriptParams[1], -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db358);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintWith3Numbers(CRunningScript* script) __asm__("FUN_003db448");
s64 ScriptCmd_PrintWith3Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    s32 number1 = ScriptParams[0];
    s32 number2 = ScriptParams[1];
    s32 number3 = ScriptParams[2];
    s32 time = ScriptParams[3];
    u16 style = (u16)ScriptParams[4];
    FUN_003b0130(text, time, style, number1, number2, number3, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db448);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintBigWith3Numbers(CRunningScript* script) __asm__("FUN_003db538");
s64 ScriptCmd_PrintBigWith3Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    s32 number1 = ScriptParams[0];
    s32 number2 = ScriptParams[1];
    s32 number3 = ScriptParams[2];
    s32 time = ScriptParams[3];
    u16 style = (u16)ScriptParams[4];
    FUN_003b02b8(text, time, style, number1, number2, number3, -1, -1, -1, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db538);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintWith4Numbers(CRunningScript* script) __asm__("FUN_003db630");
s64 ScriptCmd_PrintWith4Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    s32 number1 = ScriptParams[0];
    s32 number2 = ScriptParams[1];
    s32 number3 = ScriptParams[2];
    s32 number4 = ScriptParams[3];
    s32 time = ScriptParams[4];
    u16 style = (u16)ScriptParams[5];
    FUN_003b0130(text, time, style, number1, number2, number3, number4, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db630);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandPrintWith6Numbers(CRunningScript* script) __asm__("FUN_003db720");
s64 CommandPrintWith6Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey = 0;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    CRunningScript_CollectParameters(script, &script->m_nIp, 8, ScriptParams);
    s32 num1 = ScriptParams[0];
    s32 num2 = ScriptParams[1];
    s32 num3 = ScriptParams[2];
    s32 num4 = ScriptParams[3];
    s32 num5 = ScriptParams[4];
    s32 num6 = ScriptParams[5];
    s32 time = ScriptParams[6];
    u16 style = static_cast<u16>(ScriptParams[7]);
    FUN_003b0130(text, time, style, num1, num2, num3, num4, num5, num6);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db720);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandDisplayText(CRunningScript* script) __asm__("FUN_003db810");
s64 CommandDisplayText(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey = 0;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    u16* text = static_cast<u16*>(Text_Get(gTextObject, textKey));
    if (CTheScripts_NumberOfIntroTextLinesThisFrame < 20) {
        intro_text_line* introLines = reinterpret_cast<intro_text_line*>(CTheScripts_IntroTextLines);
        intro_text_line& line = introLines[CTheScripts_NumberOfIntroTextLinesThisFrame];
        f32* floatParams = reinterpret_cast<f32*>(ScriptParams);
        line.m_fAtX = floatParams[0];
        line.m_fAtY = floatParams[1];
        line.m_bTextBeforeFade = false;
        s32 len = 0;
        if (*text != 0) {
            u16* cursor = text;
            do {
                cursor++;
                len++;
            } while (*cursor != 0);
        }
        if (len >= 64) {
            text[63] = 0;
            len = 63;
        }
        for (s32 i = 0; i < len; i++) {
            line.m_Text[i] = text[i];
        }
        for (s32 i = len; i < 64; i++) {
            line.m_Text[i] = 0;
        }
        CTheScripts_NumberOfIntroTextLinesThisFrame++;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003db810);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 CommandSetTextScale(CRunningScript* script) __asm__("FUN_003dba28");
s64 CommandSetTextScale(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    intro_text_line* introLines = reinterpret_cast<intro_text_line*>(CTheScripts_IntroTextLines);
    intro_text_line& line = introLines[CTheScripts_NumberOfIntroTextLinesThisFrame];
    f32* floatParams = reinterpret_cast<f32*>(ScriptParams);
    line.m_fScaleX = floatParams[0];
    line.m_fScaleY = floatParams[1];
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dba28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_SetIntroTextColor(CRunningScript* script) __asm__("FUN_003dbaa0");
s64 ScriptCommand_SetIntroTextColor(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    CRGBA color;
    SetRGBA(&color,
                 static_cast<u8>(ScriptParams[0]),
                 static_cast<u8>(ScriptParams[1]),
                 static_cast<u8>(ScriptParams[2]),
                 static_cast<u8>(ScriptParams[3]));
    intro_text_line* lines = reinterpret_cast<intro_text_line*>(CTheScripts_IntroTextLines);
    lines[CTheScripts_NumberOfIntroTextLinesThisFrame].m_sColor = color;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbaa0);
#endif

#ifdef NON_MATCHING
s64 FUN_003dbb60(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0)
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bJustify = false;
    else
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bJustify = true;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbb60);
#endif

#ifdef NON_MATCHING
s64 FUN_003dbbf0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0)
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bCentered = false;
    else
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bCentered = true;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbbf0);
#endif

__asm__(".balign 8\n");
#ifdef NON_MATCHING
s64 ScriptCommand_SetIntroTextWrapX(CRunningScript* script) __asm__("FUN_003dbc80");
s64 ScriptCommand_SetIntroTextWrapX(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    intro_text_line* lines = reinterpret_cast<intro_text_line*>(CTheScripts_IntroTextLines);
    intro_text_line& line = lines[CTheScripts_NumberOfIntroTextLinesThisFrame];
    line.m_fWrapX = *reinterpret_cast<const f32*>(&ScriptParams[0]);
    if (line.m_fWrapX > 480.0f) {
        line.m_fWrapX = 480.0f;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbc80);
#endif

#ifdef NON_MATCHING
s64 FUN_003dbd08(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0)
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bBackground = false;
    else
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bBackground = true;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbd08);
#endif

#ifdef NON_MATCHING
s64 FUN_003dbd98(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0)
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bTextProportional = false;
    else
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bTextProportional = true;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbd98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_PrintWithNumber(CRunningScript* script) __asm__("FUN_003dbe28");
s64 ScriptCommand_PrintWithNumber(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey = 0;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    s32 number = ScriptParams[0];
    s32 number2 = ScriptParams[1];
    s32 duration = ScriptParams[2];
    u16 style = static_cast<u16>(ScriptParams[3] - 1);
    FUN_003b05b0(text, duration, style, number, number2, -1, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbe28);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_PrintWith3Numbers(CRunningScript* script) __asm__("FUN_003dbf20");
s64 ScriptCommand_PrintWith3Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    s32 number1 = ScriptParams[0];
    s32 number2 = ScriptParams[1];
    s32 number3 = ScriptParams[2];
    s32 duration = ScriptParams[3];
    u16 style = static_cast<u16>(ScriptParams[4] - 1);
    FUN_003b05b0(text, duration, style, number1, number2, number3, -1, -1, -1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dbf20);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_PrintWithString(CRunningScript* script) __asm__("FUN_003dc018");
s64 ScriptCommand_PrintWithString(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKeys[2];
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKeys[0]);
    if (textKeys[0] != 0) {
        textKeys[0] += CTheScripts_ScriptSpace;
    }
    void* text1 = Text_Get(gTextObject, textKeys[0]);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKeys[1]);
    if (textKeys[1] != 0) {
        textKeys[1] += CTheScripts_ScriptSpace;
    }
    void* text2 = Text_Get(gTextObject, textKeys[1]);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    s32 duration = ScriptParams[0];
    u16 style = static_cast<u16>(ScriptParams[1]);
    FUN_003b08b8(text1, duration, style, text2);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc018);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCommand_ClearThisPrint(CRunningScript* script) __asm__("FUN_003dc160");
s64 ScriptCommand_ClearThisPrint(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    FUN_003b0990(Text_Get(gTextObject, textKey));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc160);
#endif

#ifdef NON_MATCHING
s64 Script_Cmd_SetHelpMessage(CRunningScript* script) __asm__("FUN_003dc1f0");
s64 Script_Cmd_SetHelpMessage(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey = 0;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    FUN_003b0c80(Text_Get(gTextObject, textKey));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc1f0);
#endif

#ifdef NON_MATCHING
s64 FUN_003dc280(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0)
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bRightJustify = false;
    else
        ((intro_text_line*)CTheScripts_IntroTextLines)[CTheScripts_NumberOfIntroTextLinesThisFrame].m_bRightJustify = true;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc280);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 Script_Cmd_SetHudMessage(CRunningScript* script) __asm__("FUN_003dc310");
s64 Script_Cmd_SetHudMessage(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey = 0;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 0, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc310);
#endif

#ifdef NON_MATCHING
s64 Script_Cmd_ClearHudMessage(void) __asm__("FUN_003dc3d0");
s64 Script_Cmd_ClearHudMessage(void) {
    if (TheHud == 0) {
        CHud_Alloc();
    }
    SetUnk2C14((u8*)TheHud, 0);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, 0, 0, 0, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc3d0);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_ClearSmallPrints(void) __asm__("FUN_003dc440");
s64 ScriptCmd_ClearSmallPrints(void) {
    FUN_003af468();
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_ResetMessages(TheHud);
    return 0;
}
#else
s64 FUN_003dc440(void) {
    FUN_003af468();
    if (TheHud == 0)
        CHud_Alloc();
    CHud_ResetMessages(TheHud);
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 FUN_003dc488(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0) {
        D_004CD3FA = 1;
    } else {
        D_004CD3FA = 2;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc488);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandDisplayTextWithNumber(CRunningScript* script) __asm__("FUN_003dc4d8");
s64 CommandDisplayTextWithNumber(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    intro_text_line* introTextLines = reinterpret_cast<intro_text_line*>(CTheScripts_IntroTextLines);
    intro_text_line& line = introTextLines[CTheScripts_NumberOfIntroTextLinesThisFrame];
    line.m_fAtX = *reinterpret_cast<f32*>(&ScriptParams[0]);
    line.m_fAtY = *reinterpret_cast<f32*>(&ScriptParams[1]);
    line.m_bTextBeforeFade = false;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (CTheScripts_NumberOfIntroTextLinesThisFrame < 0x14) {
        CMessages_InsertNumberInString(text, ScriptParams[0], -1, -1, -1, -1, -1,
                     introTextLines[CTheScripts_NumberOfIntroTextLinesThisFrame].m_Text);
        CTheScripts_NumberOfIntroTextLinesThisFrame++;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc4d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandDisplayTextWith2Numbers(CRunningScript* script) __asm__("FUN_003dc660");
s64 CommandDisplayTextWith2Numbers(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKey);
    intro_text_line* introTextLines = reinterpret_cast<intro_text_line*>(CTheScripts_IntroTextLines);
    intro_text_line& line = introTextLines[CTheScripts_NumberOfIntroTextLinesThisFrame];
    line.m_fAtX = *reinterpret_cast<f32*>(&ScriptParams[0]);
    line.m_fAtY = *reinterpret_cast<f32*>(&ScriptParams[1]);
    line.m_bTextBeforeFade = false;
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (CTheScripts_NumberOfIntroTextLinesThisFrame < 0x14) {
        CMessages_InsertNumberInString(text, ScriptParams[0], ScriptParams[1], -1, -1, -1, -1,
                     introTextLines[CTheScripts_NumberOfIntroTextLinesThisFrame].m_Text);
        CTheScripts_NumberOfIntroTextLinesThisFrame++;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc660);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 CommandPrintHelpForever(CRunningScript* script) __asm__("FUN_003dc7f0");
s64 CommandPrintHelpForever(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    s32 message = reinterpret_cast<s32>(Text_Get(gTextObject, textKey));
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage(reinterpret_cast<u8*>(TheHud), message, 0, 1, 1);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    s32 currentMessage = GetUnk2C14(reinterpret_cast<u8*>(TheHud));
    if (message != currentMessage) {
        if (TheHud == 0) {
            CHud_Alloc();
        }
        SetUnk2C14(reinterpret_cast<u8*>(TheHud), message);
        PlayFrontEndSound(DMAudio, 0xB4, 0);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc7f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_ClearPrints(void) __asm__("FUN_003dc900");
s64 ScriptCmd_ClearPrints(void) {
    FUN_003af4a0();
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_ClearBigMessages((void*)TheHud, 2, 2);
    gGarageMessageEndTime = gGarageMessageStartTime;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc900);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_PrintHelp(CRunningScript* script) __asm__("FUN_003dc960");
s64 ScriptCmd_PrintHelp(CRunningScript* script) {
    if (TheHud == 0) {
        CHud_Alloc();
    }
    SetHideRadar((u8*)TheHud, 1);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 0, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dc960);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_PrintHelpForever(CRunningScript* script) __asm__("FUN_003dca48");
s64 ScriptCmd_PrintHelpForever(CRunningScript* script) {
    if (TheHud == 0) {
        CHud_Alloc();
    }
    SetHideRadar((u8*)TheHud, 1);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 1, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dca48);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_PrintMessageQueued(CRunningScript* script) __asm__("FUN_003dcb30");
s64 ScriptCmd_PrintMessageQueued(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (FUN_002af0f8(gpMenuPrefs) == 0) {
        CMessages_AddToPreviousBriefArray(text, -1, -1, -1, -1, -1, -1, 0);
    } else {
        FUN_003af160(text, ScriptParams[0], (u16)ScriptParams[1], 0, 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dcb30);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_PrintMessageNow(CRunningScript* script) __asm__("FUN_003dcc68");
s64 ScriptCmd_PrintMessageNow(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gpMenuPrefs == NULL) {
        MenuPrefs_Initialise();
    }
    if (FUN_002af0f8(gpMenuPrefs) == 0) {
        CMessages_AddToPreviousBriefArray(text, -1, -1, -1, -1, -1, -1, 0);
    } else {
        FUN_003af160(text, ScriptParams[0], (u16)ScriptParams[1], 1, 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dcc68);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_PrintMessage(CRunningScript* script) __asm__("FUN_003dcda0");
s64 ScriptCmd_PrintMessage(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    FUN_003af160(text, ScriptParams[0], (u16)ScriptParams[1], 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dcda0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ProcessPrintWithNumber(CRunningScript* script) __asm__("FUN_003dce80");
s64 ProcessPrintWithNumber(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    FUN_003b02b8(text, ScriptParams[1], (u16)ScriptParams[2], ScriptParams[0],
                 -1, -1, -1, -1, -1, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dce80);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ProcessPrintWith2Numbers(CRunningScript* script) __asm__("FUN_003dcf78");
s64 ProcessPrintWith2Numbers(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    FUN_003b02b8(text, ScriptParams[2], (u16)ScriptParams[3], ScriptParams[0], ScriptParams[1],
                 -1, -1, -1, -1, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dcf78);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ProcessPrintHelp(CRunningScript* script) __asm__("FUN_003dd070");
s64 ProcessPrintHelp(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd070);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_PrintHelpQueued(CRunningScript* script) __asm__("FUN_003dd130");
s64 ScriptCmd_PrintHelpQueued(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 1, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd130);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_PrintHelpNow(CRunningScript* script) __asm__("FUN_003dd1f0");
s64 ScriptCmd_PrintHelpNow(CRunningScript* script) {
    if (TheHud == 0) {
        CHud_Alloc();
    }
    SetHideRadar((u8*)TheHud, 1);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, key);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd1f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_PrintTextWithFlag(CRunningScript* script) __asm__("FUN_003dd2d8");
s64 ScriptCommand_PrintTextWithFlag(CRunningScript* script) {
    if (TheHud == 0) {
        CHud_Alloc();
    }
    SetHideRadar((u8*)TheHud, 1);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKeyOffset;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKeyOffset);
    if (textKeyOffset != 0) {
        textKeyOffset += CTheScripts_ScriptSpace;
    }
    void* text = Text_Get(gTextObject, textKeyOffset);
    if (TheHud == 0) {
        CHud_Alloc();
    }
    CHud_SetHelpMessage((u8*)TheHud, (s32)text, 0, 1, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd2d8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_CompareStrings(CRunningScript* script) __asm__("FUN_003dd3c0");
s64 ScriptCommand_CompareStrings(CRunningScript* script) {
    s32 firstStrOffset;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &firstStrOffset);
    if (firstStrOffset != 0) {
        firstStrOffset += CTheScripts_ScriptSpace;
    }
    s32 secondStrOffset;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &secondStrOffset);
    if (secondStrOffset != 0) {
        secondStrOffset += CTheScripts_ScriptSpace;
    }
    script->UpdateCompareFlag(StrCmp((const char*)firstStrOffset, (const char*)secondStrOffset) == 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd3c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCommand_FormatIntInString(CRunningScript* script) __asm__("FUN_003dd4c8");
s64 ScriptCommand_FormatIntInString(CRunningScript* script) {
    s32 bufferOffset;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &bufferOffset);
    if (bufferOffset != 0) {
        bufferOffset += CTheScripts_ScriptSpace;
    }
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    s32 value = ScriptParams[0];
    s32 width = ScriptParams[1];
    s32 charOffset = ScriptParams[2];
    char* cursor = (char*)(bufferOffset + width + charOffset);
    while (width > 0) {
        *--cursor = (char)(value % 10) + '0';
        value /= 10;
        width--;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd4c8);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_CallWithTwoTextKeys(CRunningScript* script) __asm__("FUN_003dd5a0");
s64 ScriptCmd_CallWithTwoTextKeys(CRunningScript* script) {
    s32 key1;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key1);
    const char* textKey1 = (key1 != 0) ? (const char*)(key1 + CTheScripts_ScriptSpace) : NULL;

    s32 key2;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key2);
    const char* textKey2 = (key2 != 0) ? (const char*)(key2 + CTheScripts_ScriptSpace) : NULL;

    StrCpy((char*)textKey1, (char*)textKey2);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd5a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_GetTextLength(CRunningScript* script) __asm__("FUN_003dd630");
s64 ScriptCmd_GetTextLength(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }

    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }

    u16* str = static_cast<u16*>(Text_Get(gTextObject, key));
    s32 length = 0;
    while (*str != 0) {
        str++;
        length++;
    }
    ScriptParams[0] = length;

    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd630);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetHudZoneText(CRunningScript* script) __asm__("FUN_003dd710");
s64 ScriptCmd_SetHudZoneText(CRunningScript* script) {
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }

    s32 key;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &key);
    if (key != 0) {
        key += CTheScripts_ScriptSpace;
    }

    void* text = Text_Get(gTextObject, key);
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);

    CHud* hud = reinterpret_cast<CHud*>(TheHud);
    if (ScriptParams[0] != 0) {
        if (hud == NULL) {
            CHud_Alloc();
        }
        CHud_SetUnk18(reinterpret_cast<u8*>(TheHud), reinterpret_cast<s32>(text));
        CPlaceName_Display(D_0050AA08);
        hud = reinterpret_cast<CHud*>(TheHud);
        if (hud == NULL) {
            CHud_Alloc();
            hud = reinterpret_cast<CHud*>(TheHud);
        }
        hud->m_nVehicleState = 1;
    } else {
        if (hud == NULL) {
            CHud_Alloc();
        }
        CHud_SetUnk18(reinterpret_cast<u8*>(TheHud), 0);
        CPlaceName_Display(D_0050AA08);
        hud = reinterpret_cast<CHud*>(TheHud);
        if (hud == NULL) {
            CHud_Alloc();
            hud = reinterpret_cast<CHud*>(TheHud);
        }
        s32 val = CHud_GetZoneName(reinterpret_cast<u8*>(hud));
        CHud_SetLastZoneName(reinterpret_cast<u8*>(hud), val);
        hud = reinterpret_cast<CHud*>(TheHud);
        if (hud == NULL) {
            CHud_Alloc();
            hud = reinterpret_cast<CHud*>(TheHud);
        }
        hud->m_nVehicleState = 3;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd710);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_DisplayText(CRunningScript* script) __asm__("FUN_003dd8b0");
s64 ScriptCmd_DisplayText(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    if (gTextObject == NULL) {
        gTextObject = CText_Construct(AllocMemory(5000));
    }
    s32 textKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &textKey);
    if (textKey != 0) {
        textKey += CTheScripts_ScriptSpace;
    }
    u16* text = (u16*)Text_Get(gTextObject, textKey);
    if (CTheScripts_NumberOfIntroTextLinesThisFrame < 0x14) {
        intro_text_line* introLines = (intro_text_line*)CTheScripts_IntroTextLines;
        intro_text_line* line = &introLines[CTheScripts_NumberOfIntroTextLinesThisFrame];
        line->m_fAtX = *(f32*)&ScriptParams[0];
        line->m_fAtY = *(f32*)&ScriptParams[1];
        line->m_bTextBeforeFade = true;
        s32 len = 0;
        if (*text != 0) {
            u16* cursor = text;
            do {
                cursor++;
                len++;
            } while (*cursor != 0);
        }
        if (len >= 0x40) {
            text[0x3F] = 0;
            len = 0x3F;
        }
        u16* dst = introLines[CTheScripts_NumberOfIntroTextLinesThisFrame].m_Text;
        for (s32 i = 0; i < len; i++) {
            dst[i] = text[i];
        }
        dst = introLines[CTheScripts_NumberOfIntroTextLinesThisFrame].m_Text;
        for (s32 i = len; i < 0x40; i++) {
            dst[i] = 0;
        }
        CTheScripts_NumberOfIntroTextLinesThisFrame++;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dd8b0);
#endif

#ifdef NON_MATCHING
s64 FUN_003ddac0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CTheScripts_IntroTextLines[CTheScripts_NumberOfIntroTextLinesThisFrame * 0xA8 + 0x18] = (u8)ScriptParams[0];
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003ddac0);
#endif

s64 FUN_003ddb18(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    ScriptParams[0] = ActivateNearestEmpireMapEntry(D_0051F710, *(f32*)&ScriptParams[0], *(f32*)&ScriptParams[1]);
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

s64 FUN_003ddb98(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    SetEmpireMapEntryAnimations(D_0051F710, ScriptParams[0], 0, 0, 0, 0, 0, 0);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003ddbf8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    ((s32*)(D_0051F710 + (ScriptParams[0] << 6)))[16] = 9;
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003ddbf8);
#endif

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", func_003DDC48);

s64 FUN_003ddce0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011be20(p, ScriptParams[0]);
    return 0;
}

s64 FUN_003ddd28(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b6c8(p, ScriptParams[0], 1);
    return 0;
}

s64 FUN_003ddd78(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b6c8(p, ScriptParams[0], 3);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipCoordinates(CRunningScript* script) __asm__("FUN_003dddc8");
s64 ScriptCmd_SetBlipCoordinates(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    s32 id = ScriptParams[0];
    f32 x = *(f32*)&ScriptParams[1];
    f32 y = *(f32*)&ScriptParams[2];
    f32 z = *(f32*)&ScriptParams[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    void* manager = FUN_0011b680();
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    FUN_0011b980(manager, id, 4, &pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dddc8);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetBlipArea(CRunningScript* script) __asm__("FUN_003ddea0");
s64 ScriptCmd_SetBlipArea(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    s32 id = ScriptParams[0];
    f32 x1 = *(f32*)&ScriptParams[1];
    f32 y1 = *(f32*)&ScriptParams[2];
    f32 x2 = *(f32*)&ScriptParams[3];
    f32 y2 = *(f32*)&ScriptParams[4];
    f32 minX = x1, maxX = x2;
    if (x2 < x1) {
        minX = x2;
        maxX = x1;
    }
    f32 minY = y1, maxY = y2;
    if (y2 < y1) {
        minY = y2;
        maxY = y1;
    }
    f32 midX = (minX + maxX) * 0.5f;
    f32 midY = (minY + maxY) * 0.5f;
    f32 z = CWorld_FindGroundZForCoord(midX, midY);
    f32 halfWidth = midX - minX;
    f32 halfHeight = midY - minY;
    f32 radius = (halfWidth > halfHeight) ? halfWidth : halfHeight;
    void* manager = FUN_0011b680();
    CVector center;
    center.x = midX;
    center.y = midY;
    center.z = z;
    FUN_0011bae0(manager, id, 4, &center, radius);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003ddea0);
#endif

s64 FUN_003ddfb0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b6c8(p, ScriptParams[0], 6);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetBlipEntityType8(CRunningScript* script) __asm__("FUN_003de000");
s64 ScriptCmd_SetBlipEntityType8(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 8, ped);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de000);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityType9(CRunningScript* script) __asm__("FUN_003de070");
s64 ScriptCmd_SetBlipEntityType9(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 9, ped);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de070);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityTypeB(CRunningScript* script) __asm__("FUN_003de0e0");
s64 ScriptCmd_SetBlipEntityTypeB(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0xB, ped);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de0e0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityTypeC(CRunningScript* script) __asm__("FUN_003de150");
s64 ScriptCmd_SetBlipEntityTypeC(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0xC, ped);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de150);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityType10(CRunningScript* script) __asm__("FUN_003de1c0");
s64 ScriptCmd_SetBlipEntityType10(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x10, vehicle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de1c0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityType11(CRunningScript* script) __asm__("FUN_003de230");
s64 ScriptCmd_SetBlipEntityType11(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x11, vehicle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de230);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityType12(CRunningScript* script) __asm__("FUN_003de2a0");
s64 ScriptCmd_SetBlipEntityType12(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x12, vehicle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de2a0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetBlipEntityType15(CRunningScript* script) __asm__("FUN_003de310");
s64 ScriptCmd_SetBlipEntityType15(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* object = CObjectPool_GetAt(ms_pObjectPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x15, object);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de310);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_AddVehicleTarget(CRunningScript* script) __asm__("FUN_003de380");
s64 ScriptCmd_AddVehicleTarget(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* vehicle = CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x16, vehicle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de380);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_AddAreaTarget(CRunningScript* script) __asm__("FUN_003de3f0");
s64 ScriptCmd_AddAreaTarget(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 5, ScriptParams);
    f32 x1 = reinterpret_cast<const f32&>(ScriptParams[1]);
    f32 y1 = reinterpret_cast<const f32&>(ScriptParams[2]);
    f32 x2 = reinterpret_cast<const f32&>(ScriptParams[3]);
    f32 y2 = reinterpret_cast<const f32&>(ScriptParams[4]);
    f32 minX = x1;
    f32 maxX = x2;
    if (x2 < x1) {
        minX = x2;
        maxX = x1;
    }
    f32 minY = y1;
    f32 maxY = y2;
    if (y2 < y1) {
        minY = y2;
        maxY = y1;
    }
    f32 midX = (minX + maxX) * 0.5f;
    f32 midY = (minY + maxY) * 0.5f;
    f32 groundZ = CWorld_FindGroundZForCoord(midX, midY);
    f32 halfWidth = midX - minX;
    f32 halfHeight = midY - minY;
    f32 radius = (halfWidth > halfHeight) ? halfWidth : halfHeight;
    void* manager = FUN_0011b680();
    CVector center;
    center.x = midX;
    center.y = midY;
    center.z = groundZ;
    FUN_0011bae0(manager, ScriptParams[0], 0x18, &center, radius);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de3f0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_AddPointTarget(CRunningScript* script) __asm__("FUN_003de500");
s64 ScriptCmd_AddPointTarget(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    f32 x = reinterpret_cast<const f32&>(ScriptParams[1]);
    f32 y = reinterpret_cast<const f32&>(ScriptParams[2]);
    f32 groundZ = CWorld_FindGroundZForCoord(x, y);
    void* manager = FUN_0011b680();
    CVector position;
    position.x = x;
    position.y = y;
    position.z = groundZ;
    FUN_0011b980(manager, ScriptParams[0], 0x18, &position);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de500);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_AssignPedTask(CRunningScript* script) __asm__("FUN_003de598");
s64 ScriptCmd_AssignPedTask(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    CPed* targetPed = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[1]));
    void* manager = FUN_0011b680();
    FUN_0011bef0(manager, ScriptParams[0], targetPed, ScriptParams[2]);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de598);
#endif

s64 FUN_003de610(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b6c8(p, ScriptParams[0], 0x23);
    return 0;
}

s64 FUN_003de660(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b6c8(p, ScriptParams[0], 0x10);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_AssignTaskWithVehicle(CRunningScript* script) __asm__("FUN_003de6b0");
s64 ScriptCmd_AssignTaskWithVehicle(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CVehicle* targetVehicle = static_cast<CVehicle*>(CVehiclePool_GetAt(ms_pVehiclePool, ScriptParams[1]));
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x29, targetVehicle);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de6b0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_AssignTaskWithPed(CRunningScript* script) __asm__("FUN_003de720");
s64 ScriptCmd_AssignTaskWithPed(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* targetPed = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[1]));
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0xD, targetPed);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de720);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SendEventWithPed2E(CRunningScript* script) __asm__("FUN_003de790");
s64 ScriptCmd_SendEventWithPed2E(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    CPed* targetPed = static_cast<CPed*>(CPedPool_GetAt(ms_pPedPool, ScriptParams[1]));
    void* manager = FUN_0011b680();
    FUN_0011b840(manager, ScriptParams[0], 0x2E, targetPed);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de790);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SendEventWithGroundPos31(CRunningScript* script) __asm__("FUN_003de800");
s64 ScriptCmd_SendEventWithGroundPos31(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    union { s32 i; f32 f; } xBits, yBits;
    xBits.i = ScriptParams[1];
    yBits.i = ScriptParams[2];
    f32 x = xBits.f;
    f32 y = yBits.f;
    f32 z = CWorld_FindGroundZForCoord(x, y);
    void* manager = FUN_0011b680();
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    FUN_0011b980(manager, ScriptParams[0], 0x31, &pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de800);
#endif

s64 FUN_003de898(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011bc48(p, ScriptParams[0], 0x1E, (s16)ScriptParams[1], (s16)ScriptParams[2]);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SendEventWithGroundPos19(CRunningScript* script) __asm__("FUN_003de8f8");
s64 ScriptCmd_SendEventWithGroundPos19(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    union { s32 i; f32 f; } xBits, yBits;
    xBits.i = ScriptParams[1];
    yBits.i = ScriptParams[2];
    f32 x = xBits.f;
    f32 y = yBits.f;
    f32 z = CWorld_FindGroundZForCoord(x, y);
    void* manager = FUN_0011b680();
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    FUN_0011b980(manager, ScriptParams[0], 0x19, &pos);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de8f8);
#endif

s64 FUN_003de990(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b6c8(p, ScriptParams[0], 0x20);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_AddGangZone(CRunningScript* script) __asm__("FUN_003de9e0");
s64 ScriptCmd_AddGangZone(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 6, ScriptParams);
    f32 x = *(f32*)&ScriptParams[1];
    f32 y = *(f32*)&ScriptParams[2];
    f32 z = *(f32*)&ScriptParams[3];
    if (z == -100.0f || z <= -250.0f) {
        z = CWorld_FindGroundZForCoord(x, y);
    }
    s32 mode = 2;
    if ((&D_0050DF08)[1] == 1) {
        mode = 4;
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    void* manager = FUN_0011b680();
    FUN_0011c040(manager, ScriptParams[0], &pos, mode, *(f32*)&D_0050DF08);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003de9e0);
#endif

s64 FUN_003deae0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011c158(p, ScriptParams[0]);
    return 0;
}

s64 FUN_003deb28(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011b490(p, ScriptParams[0]);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
struct CGangManager {
    struct Entry {
        s32 m_nStat;
        u8 m_pad04[0x18];
    };
    u8 m_pad00[0x108];
    Entry m_aGangs[1];
};

s64 ScriptCmd_GetGangStat(CRunningScript* script) __asm__("FUN_003deb70");
s64 ScriptCmd_GetGangStat(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    CGangManager* manager = static_cast<CGangManager*>(FUN_0011b680());
    s32 gangIndex = ScriptParams[0];
    ScriptParams[0] = manager->m_aGangs[gangIndex].m_nStat;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003deb70);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_IsPedInGangZone(CRunningScript* script) __asm__("FUN_003debf0");
s64 ScriptCmd_IsPedInGangZone(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    s32 out[2];
    s32 result = FUN_0011b3a0(manager, ScriptParams[0], ped, &out[0], &out[1]);
    script->UpdateCompareFlag(result != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003debf0);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_IsPedInGangZoneEx(CRunningScript* script) __asm__("FUN_003dece8");
s64 ScriptCmd_IsPedInGangZoneEx(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    s32 result = FUN_0011b3f0(manager, ScriptParams[0], ped);
    script->UpdateCompareFlag(result != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dece8);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_AddPedToGangZone(CRunningScript* script) __asm__("FUN_003dedd8");
s64 ScriptCmd_AddPedToGangZone(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[1]);
    void* manager = FUN_0011b680();
    FUN_0011b510(manager, ScriptParams[0], ped);
    return 0;
}

s64 ScriptCmd_RemovePedFromGangZone(CRunningScript* script) __asm__("FUN_003dee40");
s64 ScriptCmd_RemovePedFromGangZone(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* ped = CPedPool_GetAt(ms_pPedPool, ScriptParams[0]);
    void* manager = FUN_0011b680();
    FUN_0011b5a8(manager, ped);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dedd8);

__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dee40);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_CheckAreaAtGroundCoord(CRunningScript* script) __asm__("FUN_003dee98");
s64 ScriptCmd_CheckAreaAtGroundCoord(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 4, ScriptParams);
    f32 x = *(f32*)&ScriptParams[1];
    f32 y = *(f32*)&ScriptParams[2];
    f32 z = CWorld_FindGroundZForCoord(x, y);
    f32 radius = *(f32*)&ScriptParams[3];
    s32 result = AddPedsInAreaToCollective(ScriptParams[0], script, x, y, z, radius);
    script->UpdateCompareFlag(result != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dee98);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 FUN_003defa0(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    s32 result = AddPedsInVehicleToCollective(ScriptParams[0], ScriptParams[1], script);
    script->UpdateCompareFlag(result != 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003defa0);
#endif

#ifdef NON_MATCHING
struct CGangZoneEntry {
    u8 m_pad00[0x18];
    s32 m_nPedCount;
};

struct CGangZoneManager {
    u8 m_pad00[0xF0];
    CGangZoneEntry m_aZones[1];
};

s64 ScriptCmd_AreAllGangZonePedsReady(CRunningScript* script) __asm__("FUN_003df078");
s64 ScriptCmd_AreAllGangZonePedsReady(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    bool allReady = true;
    CGangZoneManager* manager = static_cast<CGangZoneManager*>(FUN_0011b680());
    s32 zoneIndex = ScriptParams[0];
    s32 count = manager->m_aZones[zoneIndex].m_nPedCount;
    for (s32 i = 0; i < count; i++) {
        CPed* ped = static_cast<CPed*>(FUN_0011b608(manager, zoneIndex, i));
        if (!ped->IsPed())
            continue;
        if (IsPedInVehicle(ped) == 0) {
            allReady = false;
            break;
        }
    }
    script->UpdateCompareFlag(allReady);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df078);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_LocateGroup(CRunningScript* script, s32 opcode) __asm__("FUN_003df1c8");
s64 ScriptCmd_LocateGroup(CRunningScript* script, s32 opcode) {
    LocateGroupCommand(script, opcode, &script->m_nIp);
    return 0;
}
#else
s64 FUN_003df1c8(void* self, s32 arg) {
    LocateGroupCommand(self, arg, (u8*)self + 0x10);
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_LocateGroupChar(CRunningScript* script, s32 opcode) __asm__("FUN_003df1e8");
s64 ScriptCmd_LocateGroupChar(CRunningScript* script, s32 opcode) {
    LocateGroupCharCommand(script, opcode, &script->m_nIp);
    return 0;
}
#else
s64 FUN_003df1e8(void* self, s32 arg) {
    LocateGroupCharCommand(self, arg, (u8*)self + 0x10);
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_LocateGroupCar(CRunningScript* script, s32 opcode) __asm__("FUN_003df208");
s64 ScriptCmd_LocateGroupCar(CRunningScript* script, s32 opcode) {
    LocateGroupCarCommand(script, opcode, &script->m_nIp);
    return 0;
}
#else
s64 FUN_003df208(void* self, s32 arg) {
    LocateGroupCarCommand(self, arg, (u8*)self + 0x10);
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_LocateGroupObj(CRunningScript* script, s32 opcode) __asm__("FUN_003df228");
s64 ScriptCmd_LocateGroupObj(CRunningScript* script, s32 opcode) {
    CollectiveInAreaCheckCommand(script, opcode, &script->m_nIp);
    return 0;
}
#else
s64 FUN_003df228(void* self, s32 arg) {
    CollectiveInAreaCheckCommand(self, arg, (u8*)self + 0x10);
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 FUN_003df248(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    void* p = FUN_0011b680();
    script->UpdateCompareFlag(FUN_0011c2f8(p, ScriptParams[0]));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df248);
#endif

s64 FUN_003df318(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011c1f8(p, ScriptParams[0], ScriptParams[1], 1, (f32)ScriptParams[2]);
    return 0;
}

s64 FUN_003df380(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    void* p = FUN_0011b680();
    FUN_0011c1f8(p, ScriptParams[0], ScriptParams[1], 2, (f32)ScriptParams[2]);
    return 0;
}

#ifdef NON_MATCHING
s64 ScriptCmd_SetGangManagerActive(void) __asm__("FUN_003df3e8");
s64 ScriptCmd_SetGangManagerActive(void) {
    struct CGangManagerState {
        s32 m_bActive;
    };
    CGangManagerState* manager = static_cast<CGangManagerState*>(FUN_0011b680());
    manager->m_bActive = 1;
    return 0;
}
#else
s64 FUN_003df3e8(void) {
    *(s32*)FUN_0011b680() = 1;
    return 0;
}
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_SetEntryActive(CRunningScript* script) __asm__("FUN_003df410");
s64 ScriptCmd_SetEntryActive(CRunningScript* script) {
    s32 entryIndex = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] == 0) {
        FUN_003967a8(CUserDisplay_OnscnTimer, entryIndex, 0, 0);
    } else {
        FUN_003967a8(CUserDisplay_OnscnTimer, entryIndex, 0, 1);
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df410);
#endif

s64 FUN_003df4b8(CRunningScript* script) {
#ifdef NON_MATCHING
    s32 ret = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2));
#else
    s32 ret = FUN_00255168(script, &script->m_nIp, 2);
#endif
    FUN_00396ac0(CUserDisplay_OnscnTimer, ret - CTheScripts_ScriptSpace);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003df4f8(CRunningScript* script) {
    s32 ret = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2));
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    FUN_003968e8(CUserDisplay_OnscnTimer, ret - CTheScripts_ScriptSpace, (s16)ScriptParams[0], 0, 0, -1, 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df4f8);
#endif

s64 FUN_003df588(CRunningScript* script) {
#ifdef NON_MATCHING
    s32 ret = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2));
#else
    s32 ret = FUN_00255168(script, &script->m_nIp, 2);
#endif
    FUN_00396b20(CUserDisplay_OnscnTimer, ret - CTheScripts_ScriptSpace);
    return 0;
}

s64 FUN_003df5c8(CRunningScript* script) {
    ScriptParams[0] = m_snTimeInMilliseconds;
    CRunningScript_StoreParameters(script, &script->m_nIp, 1);
    return 0;
}

#ifdef NON_MATCHING
s64 FUN_003df600(CRunningScript* script) {
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    if (ScriptParams[0] != 0) {
        D_0050AB75 = 1;
    } else {
        D_0050AB75 = 0;
    }
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df600);
#endif

#ifdef NON_MATCHING
s64 ScriptCmd_SetEntryActiveWithParam(CRunningScript* script) __asm__("FUN_003df658");
s64 ScriptCmd_SetEntryActiveWithParam(CRunningScript* script) {
    s32 entryIndex = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    s32 isEnabled = (ScriptParams[0] != 0);
    s32 targetIndex;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &targetIndex);
    if (targetIndex != 0) {
        targetIndex = CTheScripts_ScriptSpace + targetIndex;
    }
    FUN_003967a8(CUserDisplay_OnscnTimer, entryIndex, targetIndex, isEnabled);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df658);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetEntryParamsBasic(CRunningScript* script) __asm__("FUN_003df720");
s64 ScriptCmd_SetEntryParamsBasic(CRunningScript* script) {
    s32 entryIndex = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    u16 type = static_cast<u16>(ScriptParams[0]);
    s32 targetKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &targetKey);
    if (targetKey != 0) {
        targetKey += CTheScripts_ScriptSpace;
    }
    FUN_003968e8(CUserDisplay_OnscnTimer, entryIndex, type, targetKey, 0, -1, 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df720);
#endif

s64 FUN_003df7f8(CRunningScript* script) {
#ifdef NON_MATCHING
    s32 idx = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
#else
    s32 idx = FUN_00255168(script, &script->m_nIp, 2) - CTheScripts_ScriptSpace;
#endif
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, ScriptParams);
    FUN_00396b88(CUserDisplay_OnscnTimer, idx, ScriptParams[0] != 0);
    return 0;
}

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90 (register/scheduling diff only)
s64 ScriptCmd_SetEntryParamsWithId(CRunningScript* script) __asm__("FUN_003df878");
s64 ScriptCmd_SetEntryParamsWithId(CRunningScript* script) {
    s32 entryIndex = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    u16 type = static_cast<u16>(ScriptParams[1]);
    s32 targetKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &targetKey);
    if (targetKey != 0) {
        targetKey += CTheScripts_ScriptSpace;
    }
    FUN_003968e8(CUserDisplay_OnscnTimer, entryIndex, type, targetKey, 0, ScriptParams[0], 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df878);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetEntryParamsFull(CRunningScript* script) __asm__("FUN_003df960");
s64 ScriptCmd_SetEntryParamsFull(CRunningScript* script) {
    s32 entryIndex = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
    CRunningScript_CollectParameters(script, &script->m_nIp, 3, ScriptParams);
    u16 type = static_cast<u16>(ScriptParams[1]);
    s32 secondaryKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &secondaryKey);
    if (secondaryKey != 0) {
        secondaryKey += CTheScripts_ScriptSpace;
    }
    s32 primaryKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &primaryKey);
    if (primaryKey != 0) {
        primaryKey += CTheScripts_ScriptSpace;
    }
    FUN_003968e8(CUserDisplay_OnscnTimer, entryIndex, type, primaryKey, 0, ScriptParams[0], secondaryKey,
                 static_cast<u16>(ScriptParams[2]));
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003df960);
#endif

#ifdef NON_MATCHING
// Logic-verified against SLUS_215.90
s64 ScriptCmd_SetEntryParamsWithIndex(CRunningScript* script) __asm__("FUN_003dfa68");
s64 ScriptCmd_SetEntryParamsWithIndex(CRunningScript* script) {
    s32 entryIndex = reinterpret_cast<s32>(script->GetPointerToScriptVariable(&script->m_nIp, 2)) - CTheScripts_ScriptSpace;
    CRunningScript_CollectParameters(script, &script->m_nIp, 2, ScriptParams);
    u16 type = static_cast<u16>(ScriptParams[0]);
    s32 targetKey;
    CRunningScript_CollectParameters(script, &script->m_nIp, 1, &targetKey);
    if (targetKey != 0) {
        targetKey += CTheScripts_ScriptSpace;
    }
    FUN_003968e8(CUserDisplay_OnscnTimer, entryIndex, type, targetKey, static_cast<u16>(ScriptParams[1] - 1),
                 -1, 0, 0);
    return 0;
}
#else
__asm__(".balign 8\n");
INCLUDE_ASM("asm/nonmatchings/cargen", FUN_003dfa68);
#endif
